/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Clean-room 4-State Hybrid CPU/GPU Power HAL for Xiaomi Mi Pad 3 (cappu)
 * SoC: MediaTek MT8176 (4x Cortex-A53 @ 1.7GHz + 2x Cortex-A72 @ 2.1GHz)
 * GPU: PowerVR Rogue GX6250 (253.5 MHz - 598 MHz via MTK GED DVFS)
 */

#define _GNU_SOURCE
#define LOG_TAG "PowerHAL_cappu"

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <sched.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include <hardware/hardware.h>
#include <hardware/power.h>
#include <log/log.h>

#define LITTLE_CPUFREQ_DIR "/sys/devices/system/cpu/cpu0/cpufreq"
#define LITTLE_SCALING_MIN LITTLE_CPUFREQ_DIR "/scaling_min_freq"
#define LITTLE_SCALING_MAX LITTLE_CPUFREQ_DIR "/scaling_max_freq"
#define LITTLE_INTERACTIVE LITTLE_CPUFREQ_DIR "/interactive"
#define LITTLE_BOOSTPULSE  LITTLE_INTERACTIVE "/boostpulse"

#define BIG_CPUFREQ_DIR    "/sys/devices/system/cpu/cpu4/cpufreq"
#define BIG_SCALING_MIN    BIG_CPUFREQ_DIR "/scaling_min_freq"
#define BIG_SCALING_MAX    BIG_CPUFREQ_DIR "/scaling_max_freq"
#define BIG_INTERACTIVE    BIG_CPUFREQ_DIR "/interactive"
#define BIG_BOOSTPULSE     BIG_INTERACTIVE "/boostpulse"

#define HPS_ENABLED        "/proc/hps/enabled"
#define HPS_BASE_PERF      "/proc/hps/num_base_perf_serv"
#define HPS_LIMIT_POWER    "/proc/hps/num_limit_power_serv"
#define HPS_RUSH_BOOST     "/proc/hps/rush_boost_enabled"
#define HPS_INPUT_BOOST    "/proc/hps/input_boost_enabled"

/* GED custom_boost_gpu_freq / custom_upbound_gpu_freq ui32FreqLevel:
 * 0=253.5MHz, 1=299MHz, 2=396.5MHz (931mV), 3=455MHz, 4=598MHz */
#define GPUFREQ_OPP_FREQ   "/proc/gpufreq/gpufreq_opp_freq"
#define GPUFREQ_INPUT_BST  "/proc/gpufreq/gpufreq_input_boost"
#define GED_TIMER_EMU      "/sys/module/ged/parameters/g_gpu_timer_based_emu"
#define GED_BOOST_GPU_FREQ "/sys/kernel/debug/ged/hal/custom_boost_gpu_freq"
#define GED_MAX_GPU_FREQ   "/sys/kernel/debug/ged/hal/custom_upbound_gpu_freq"
#define FT5X46_WAKEUP_MODE "/sys/devices/soc/11007000.i2c/i2c-4/4-0038/wakeup_mode"

#define CAPPU_NS_PER_MS                  1000000LL
#define CAPPU_NS_PER_SEC                 1000000000LL
#define INTERACTION_DEFAULT_MS     120
#define INTERACTION_MIN_MS         80
#define INTERACTION_MAX_MS         500
#define INTERACTION_RATE_LIMIT_MS  40
#define LAUNCH_MAX_DURATION_MS     1500

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_cond;
static pthread_t g_worker_thread;
static bool g_initialized = false;

static bool g_interactive = true;
static bool g_low_power = false;
static bool g_sustained_perf = false;
static bool g_launch_active = false;

static int64_t g_last_cpu_boost_ns = 0;
static int64_t g_gpu_boost_until_ns = 0;
static int64_t g_launch_start_ns = 0;
static int64_t g_launch_until_ns = 0;
static int g_cur_gpu_boost_lvl = -1;

static int g_boostpulse_little_fd = -1;
static int g_boostpulse_big_fd = -1;

static int64_t now_monotonic_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * CAPPU_NS_PER_SEC + ts.tv_nsec;
}

static void ns_to_timespec(int64_t ns, struct timespec *ts) {
    ts->tv_sec = (time_t)(ns / CAPPU_NS_PER_SEC);
    ts->tv_nsec = (long)(ns % CAPPU_NS_PER_SEC);
}

static int sysfs_write_quiet(const char *path, const char *val) {
    int fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) return -errno;
    ssize_t len = (ssize_t)strlen(val);
    ssize_t ret = write(fd, val, (size_t)len);
    int saved_errno = errno;
    close(fd);
    return (ret == len) ? 0 : -saved_errno;
}

static void sysfs_write(const char *path, const char *val) {
    int rc = sysfs_write_quiet(path, val);
    if (rc < 0 && rc != -ENOENT) {
        ALOGW("write '%s' -> %s failed: %s", val, path, strerror(-rc));
    }
}

static void set_gpu_boost_locked(int level) {
    if (g_cur_gpu_boost_lvl == level) return;
    char buf[8];
    snprintf(buf, sizeof(buf), "%d", level);
    if (sysfs_write_quiet(GED_BOOST_GPU_FREQ, buf) == 0) {
        g_cur_gpu_boost_lvl = level;
    }
}

static void close_boostpulse_fds_locked(void) {
    if (g_boostpulse_little_fd >= 0) {
        close(g_boostpulse_little_fd);
        g_boostpulse_little_fd = -1;
    }
    if (g_boostpulse_big_fd >= 0) {
        close(g_boostpulse_big_fd);
        g_boostpulse_big_fd = -1;
    }
}

static void pulse_cpu_boost_locked(void) {
    if (g_boostpulse_little_fd < 0) {
        g_boostpulse_little_fd = open(LITTLE_BOOSTPULSE, O_WRONLY | O_CLOEXEC);
    }
    if (g_boostpulse_little_fd >= 0 && write(g_boostpulse_little_fd, "1", 1) < 0) {
        close(g_boostpulse_little_fd);
        g_boostpulse_little_fd = -1;
    }
    if (g_boostpulse_big_fd < 0) {
        g_boostpulse_big_fd = open(BIG_BOOSTPULSE, O_WRONLY | O_CLOEXEC);
    }
    if (g_boostpulse_big_fd >= 0 && write(g_boostpulse_big_fd, "1", 1) < 0) {
        close(g_boostpulse_big_fd);
        g_boostpulse_big_fd = -1;
    }
}

static void apply_cluster_ceilings_locked(void) {
    if (!g_interactive) {
        sysfs_write_quiet(LITTLE_SCALING_MIN, "507000");
        sysfs_write_quiet(LITTLE_SCALING_MAX, "1105000");
        sysfs_write_quiet(GED_MAX_GPU_FREQ, "2");
        return;
    }

    if (g_low_power) {
        sysfs_write_quiet(LITTLE_SCALING_MIN, "507000");
        sysfs_write_quiet(LITTLE_SCALING_MAX, "1300000");
        sysfs_write_quiet(BIG_SCALING_MIN, "507000");
        sysfs_write_quiet(BIG_SCALING_MAX, "1404000");
        sysfs_write_quiet(GED_MAX_GPU_FREQ, "2");
    } else if (g_sustained_perf) {
        sysfs_write_quiet(LITTLE_SCALING_MIN, "507000");
        sysfs_write_quiet(LITTLE_SCALING_MAX, "1508000");
        sysfs_write_quiet(BIG_SCALING_MIN, "507000");
        sysfs_write_quiet(BIG_SCALING_MAX, "1612000");
        sysfs_write_quiet(GED_MAX_GPU_FREQ, "3");
    } else {
        sysfs_write_quiet(LITTLE_SCALING_MAX, "1703000");
        sysfs_write_quiet(BIG_SCALING_MAX, "2106000");
        sysfs_write_quiet(LITTLE_SCALING_MIN, g_launch_active ? "1508000" : "507000");
        sysfs_write_quiet(BIG_SCALING_MIN, g_launch_active ? "1612000" : "507000");
        sysfs_write_quiet(GED_MAX_GPU_FREQ, "4");
    }
}

static void apply_stepped_interactive_locked(void) {
    sysfs_write_quiet(LITTLE_INTERACTIVE "/go_hispeed_load", "85");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/hispeed_freq", "1300000");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/target_loads",
                      "75 1105000:80 1300000:85 1508000:90");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/above_hispeed_delay",
                      "20000 1508000:40000");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/min_sample_time", "40000");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/timer_rate", "20000");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/timer_slack", "40000");
    sysfs_write_quiet(LITTLE_INTERACTIVE "/boostpulse_duration", "80000");

    sysfs_write_quiet(BIG_INTERACTIVE "/go_hispeed_load", "90");
    sysfs_write_quiet(BIG_INTERACTIVE "/hispeed_freq", "1404000");
    sysfs_write_quiet(BIG_INTERACTIVE "/target_loads",
                      "80 1001000:85 1404000:88 1807000:95");
    sysfs_write_quiet(BIG_INTERACTIVE "/above_hispeed_delay",
                      "20000 1404000:40000 1807000:60000");
    sysfs_write_quiet(BIG_INTERACTIVE "/min_sample_time", "40000");
    sysfs_write_quiet(BIG_INTERACTIVE "/timer_rate", "20000");
    sysfs_write_quiet(BIG_INTERACTIVE "/timer_slack", "60000");
    sysfs_write_quiet(BIG_INTERACTIVE "/boostpulse_duration", "80000");

    apply_cluster_ceilings_locked();
}

static void restore_screen_on_topology_locked(void) {
    sysfs_write(HPS_ENABLED, "0");
    sysfs_write_quiet(HPS_RUSH_BOOST, "0");
    sysfs_write_quiet(HPS_INPUT_BOOST, "0");
    sysfs_write_quiet(HPS_LIMIT_POWER, "4 2");
    sysfs_write_quiet(HPS_BASE_PERF, "4 2");

    sysfs_write_quiet("/sys/devices/system/cpu/cpu1/online", "1");
    sysfs_write_quiet("/sys/devices/system/cpu/cpu2/online", "1");
    sysfs_write_quiet("/sys/devices/system/cpu/cpu3/online", "1");
    sysfs_write_quiet("/sys/devices/system/cpu/cpu4/online", "1");
    sysfs_write_quiet("/sys/devices/system/cpu/cpu5/online", "1");

    apply_stepped_interactive_locked();

    sysfs_write_quiet("/dev/cpuset/top-app/cpus", "0-5");
    sysfs_write_quiet("/dev/cpuset/foreground/cpus", "0-5");
    sysfs_write_quiet("/dev/cpuset/system-background/cpus", "0-3");
    sysfs_write_quiet("/dev/cpuset/background/cpus", "0-2");
    sysfs_write_quiet("/dev/cpuset/restricted/cpus", "0-3");

    sysfs_write_quiet(GED_TIMER_EMU, "0");
    sysfs_write_quiet(GPUFREQ_OPP_FREQ, "0");
    sysfs_write_quiet(GPUFREQ_INPUT_BST, "0");
}


/*
 * Linux 3.18 cpufreq_interactive quirk: boostpulse from cpu0-3 raises policy4
 * (DA9212 rail) to 1404 MHz / 875 mV without arming cpu4's idle slack timer if
 * HMP kept all threads on cpu0-3. Briefly hopping the worker onto cpu4 after
 * boost expiry triggers cpufreq_interactive_idle_end() so cpu4 steps down to
 * 507 MHz / 800 mV within 40 ms.
 */
static void nudge_big_cluster_idle_timer(void) {
    cpu_set_t set;
    for (int c = 4; c <= 5; c++) {
        CPU_ZERO(&set);
        CPU_SET(c, &set);
        if (sched_setaffinity(0, sizeof(set), &set) == 0) {
            sched_yield();
        }
    }
    CPU_ZERO(&set);
    for (int c = 0; c < 4; c++) {
        CPU_SET(c, &set);
    }
    sched_setaffinity(0, sizeof(set), &set);
}

static void release_launch_boost_locked(int64_t now_ns, const char *reason) {
    if (!g_launch_active) return;
    int64_t elapsed_ms = (now_ns - g_launch_start_ns) / CAPPU_NS_PER_MS;
    g_launch_active = false;
    g_launch_until_ns = 0;
    apply_cluster_ceilings_locked();

    if (g_interactive && !g_low_power && now_ns < g_gpu_boost_until_ns) {
        set_gpu_boost_locked(2);
    } else {
        set_gpu_boost_locked(0);
    }
    ALOGI("POWER_HINT_LAUNCH OFF (%s after %lld ms) -> dynamic idle",
          reason, (long long)elapsed_ms);
}

static void *power_boost_worker(void *arg) {
    (void)arg;
    pthread_mutex_lock(&g_lock);
    for (;;) {
        int64_t now_ns = now_monotonic_ns();
        int64_t next_deadline_ns = 0;

        if (g_launch_active) {
            if (now_ns >= g_launch_until_ns) {
                release_launch_boost_locked(now_ns, "timeout");
            } else {
                next_deadline_ns = g_launch_until_ns;
            }
        }

        if (g_gpu_boost_until_ns > 0) {
            if (now_ns >= g_gpu_boost_until_ns) {
                g_gpu_boost_until_ns = 0;
                if (!g_launch_active) {
                    set_gpu_boost_locked(0);
                    if (g_interactive) {
                        nudge_big_cluster_idle_timer();
                    }
                }
            } else if (next_deadline_ns == 0 || g_gpu_boost_until_ns < next_deadline_ns) {
                next_deadline_ns = g_gpu_boost_until_ns;
            }
        }

        if (next_deadline_ns == 0) {
            pthread_cond_wait(&g_cond, &g_lock);
        } else {
            struct timespec abstime;
            ns_to_timespec(next_deadline_ns, &abstime);
            pthread_cond_timedwait(&g_cond, &g_lock, &abstime);
        }
    }
    pthread_mutex_unlock(&g_lock);
    return NULL;
}

static void power_init(struct power_module *module) {
    (void)module;
    pthread_mutex_lock(&g_lock);
    if (!g_initialized) {
        pthread_condattr_t attr;
        pthread_condattr_init(&attr);
        pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
        pthread_cond_init(&g_cond, &attr);
        pthread_condattr_destroy(&attr);

        g_interactive = true;
        restore_screen_on_topology_locked();
        set_gpu_boost_locked(0);
        sysfs_write_quiet(FT5X46_WAKEUP_MODE, "0");

        if (pthread_create(&g_worker_thread, NULL, power_boost_worker, NULL) == 0) {
            pthread_detach(g_worker_thread);
        } else {
            ALOGE("Failed to spawn power_boost_worker thread");
        }

        g_initialized = true;
        ALOGI("cappu 4-state hybrid Power HAL initialized (4xA53 + 2xA72 + GX6250 dynamic DVFS)");
    }
    pthread_mutex_unlock(&g_lock);
}

static void power_set_interactive(struct power_module *module, int on) {
    (void)module;
    pthread_mutex_lock(&g_lock);
    bool want_on = (on != 0);
    if (g_interactive == want_on && g_initialized) {
        pthread_mutex_unlock(&g_lock);
        return;
    }
    g_interactive = want_on;

    if (!want_on) {
        g_launch_active = false;
        g_launch_until_ns = 0;
        g_gpu_boost_until_ns = 0;
        set_gpu_boost_locked(0);
        close_boostpulse_fds_locked();
        apply_cluster_ceilings_locked();

        sysfs_write_quiet("/dev/cpuset/top-app/cpus", "0");
        sysfs_write_quiet("/dev/cpuset/foreground/cpus", "0");
        sysfs_write_quiet("/dev/cpuset/system-background/cpus", "0");
        sysfs_write_quiet("/dev/cpuset/background/cpus", "0");
        sysfs_write_quiet("/dev/cpuset/restricted/cpus", "0");

        sysfs_write_quiet(HPS_RUSH_BOOST, "0");
        sysfs_write_quiet(HPS_INPUT_BOOST, "0");
        sysfs_write_quiet(HPS_BASE_PERF, "1 0");
        sysfs_write_quiet(HPS_LIMIT_POWER, "1 0");
        sysfs_write(HPS_ENABLED, "1");
        sysfs_write_quiet("/sys/devices/system/cpu/cpu1/online", "0");

        pthread_cond_signal(&g_cond);
        ALOGI("setInteractive(0): single-core deep-idle & SPM suspend ready (cpu0 507-1105MHz, cpu1-5 offline)");
    } else {
        restore_screen_on_topology_locked();
        if (!g_low_power) {
            int64_t now_ns = now_monotonic_ns();
            pulse_cpu_boost_locked();
            g_last_cpu_boost_ns = now_ns;
            set_gpu_boost_locked(2);
            g_gpu_boost_until_ns = now_ns + INTERACTION_DEFAULT_MS * CAPPU_NS_PER_MS;
            pthread_cond_signal(&g_cond);
        }
        ALOGI("setInteractive(1): 6 cores online, stepped interactive & cpusets 0-5 restored");
    }
    pthread_mutex_unlock(&g_lock);
}

static void power_hint(struct power_module *module, power_hint_t hint, void *data) {
    (void)module;
    int32_t param = (data != NULL) ? *(int32_t *)data : 0;

    pthread_mutex_lock(&g_lock);
    if (!g_initialized) {
        pthread_mutex_unlock(&g_lock);
        return;
    }

    int64_t now_ns = now_monotonic_ns();

    switch (hint) {
        case POWER_HINT_INTERACTION: {
            if (!g_interactive || g_low_power) break;
            int32_t dur_ms = (param > 0) ? param : INTERACTION_DEFAULT_MS;
            if (dur_ms < INTERACTION_MIN_MS) dur_ms = INTERACTION_MIN_MS;
            else if (dur_ms > INTERACTION_MAX_MS) dur_ms = INTERACTION_MAX_MS;

            if ((now_ns - g_last_cpu_boost_ns) >= INTERACTION_RATE_LIMIT_MS * CAPPU_NS_PER_MS) {
                pulse_cpu_boost_locked();
                g_last_cpu_boost_ns = now_ns;
            }

            int64_t new_deadline = now_ns + (int64_t)dur_ms * CAPPU_NS_PER_MS;
            bool was_unarmed = (g_gpu_boost_until_ns == 0);
            if (new_deadline > g_gpu_boost_until_ns) {
                g_gpu_boost_until_ns = new_deadline;
            }
            if (!g_launch_active) set_gpu_boost_locked(2);
            if (was_unarmed) pthread_cond_signal(&g_cond);
            break;
        }

        case POWER_HINT_LAUNCH: {
            if (param != 0) {
                if (!g_interactive || g_low_power) break;
                if (!g_launch_active) {
                    g_launch_start_ns = now_ns;
                    ALOGI("POWER_HINT_LAUNCH ON: A53>=1508MHz, A72>=1612MHz, GPU=598MHz");
                }
                g_launch_active = true;
                g_launch_until_ns = now_ns + LAUNCH_MAX_DURATION_MS * CAPPU_NS_PER_MS;
                apply_cluster_ceilings_locked();
                pulse_cpu_boost_locked();
                g_last_cpu_boost_ns = now_ns;
                set_gpu_boost_locked(4);
                pthread_cond_signal(&g_cond);
            } else {
                release_launch_boost_locked(now_ns, "first-frame");
            }
            break;
        }

        case POWER_HINT_LOW_POWER: {
            bool enable = (param != 0);
            if (g_low_power != enable) {
                g_low_power = enable;
                if (enable) {
                    g_launch_active = false;
                    g_launch_until_ns = 0;
                    g_gpu_boost_until_ns = 0;
                    set_gpu_boost_locked(0);
                }
                apply_cluster_ceilings_locked();
                pthread_cond_signal(&g_cond);
                ALOGI("POWER_HINT_LOW_POWER: %s", enable ? "ON" : "OFF");
            }
            break;
        }

        case POWER_HINT_SUSTAINED_PERFORMANCE: {
            bool enable = (param != 0);
            if (g_sustained_perf != enable) {
                g_sustained_perf = enable;
                apply_cluster_ceilings_locked();
                ALOGI("POWER_HINT_SUSTAINED_PERFORMANCE: %s", enable ? "ON" : "OFF");
            }
            break;
        }

        case POWER_HINT_VSYNC:
        case POWER_HINT_VIDEO_ENCODE:
        case POWER_HINT_VIDEO_DECODE:
        case POWER_HINT_VR_MODE:
        case POWER_HINT_DISABLE_TOUCH:
        default:
            break;
    }

    pthread_mutex_unlock(&g_lock);
}

static void power_set_feature(struct power_module *module, feature_t feature, int state) {
    (void)module;
    if (feature == POWER_FEATURE_DOUBLE_TAP_TO_WAKE) {
        const char *val = (state != 0) ? "1" : "0";
        sysfs_write(FT5X46_WAKEUP_MODE, val);
        ALOGI("POWER_FEATURE_DOUBLE_TAP_TO_WAKE -> %s", val);
    }
}

static ssize_t power_get_number_of_platform_modes(struct power_module *module) {
    (void)module;
    return 0;
}

static struct hw_module_methods_t power_module_methods = {
    .open = NULL,
};

struct power_module HAL_MODULE_INFO_SYM = {
    .common = {
        .tag = HARDWARE_MODULE_TAG,
        .module_api_version = POWER_MODULE_API_VERSION_0_5,
        .hal_api_version = HARDWARE_HAL_API_VERSION,
        .id = POWER_HARDWARE_MODULE_ID,
        .name = "Xiaomi Mi Pad 3 (cappu) MT8176 4-State Hybrid Power HAL",
        .author = "The LineageOS Project",
        .methods = &power_module_methods,
    },
    .init = power_init,
    .setInteractive = power_set_interactive,
    .powerHint = power_hint,
    .setFeature = power_set_feature,
    .get_platform_low_power_stats = NULL,
    .get_number_of_platform_modes = power_get_number_of_platform_modes,
    .get_voter_list = NULL,
};
