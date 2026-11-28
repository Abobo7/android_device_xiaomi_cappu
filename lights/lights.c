/*
 * Clean-room Lights HAL for Xiaomi Mi Pad 3 (cappu / mt8173)
 *
 * Hardware topology:
 *  - Top-bezel white indicator LED driven by Kinetic KTD2026 (i2c 8-0030)
 *    channel LED1 (/sys/class/leds/green/{brightness,blink}, max_brightness=11,
 *    hardware PWM1 ramp breathing period=3.5s, trise=10, tfall=10).
 *  - Capacitive touch button backlight (/sys/class/leds/button-backlight/brightness, 0..255).
 *  - Dual-DSI LCD backlight (/sys/class/leds/lcd-backlight/brightness, 0..255).
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "lights.cappu"

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <hardware/hardware.h>
#include <hardware/lights.h>
#include <log/log.h>

#define LCD_LED_FILE        "/sys/class/leds/lcd-backlight/brightness"
#define LCD_BACKLIGHT_FILE  "/sys/class/backlight/lcd-backlight/brightness"
#define BUTTON_LED_FILE     "/sys/class/leds/button-backlight/brightness"
#define WHITE_LED_FILE      "/sys/class/leds/green/brightness"
#define WHITE_BLINK_FILE    "/sys/class/leds/green/blink"

#define KTD2026_MAX_LEVEL   11

enum indicator_mode {
    IND_MODE_OFF   = 0,
    IND_MODE_SOLID = 1,
    IND_MODE_BLINK = 2,
};

static pthread_once_t g_init = PTHREAD_ONCE_INIT;
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;

static struct light_state_t g_notification;
static struct light_state_t g_attention;
static struct light_state_t g_battery;

static int g_cur_ind_mode = -1;
static int g_cur_ind_level = -1;

static void init_globals(void) {
    pthread_mutex_init(&g_lock, NULL);
    memset(&g_notification, 0, sizeof(g_notification));
    memset(&g_attention, 0, sizeof(g_attention));
    memset(&g_battery, 0, sizeof(g_battery));
}

static int write_int(const char *path, int value) {
    int fd = open(path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) {
        fd = open(path, O_RDWR | O_CLOEXEC);
    }
    if (fd < 0) {
        ALOGE("write_int failed to open %s: %s", path, strerror(errno));
        return -errno;
    }
    char buf[20];
    int len = snprintf(buf, sizeof(buf), "%d\n", value);
    ssize_t amt = write(fd, buf, (size_t)len);
    int saved_err = (amt < 0) ? -errno : 0;
    close(fd);
    return saved_err;
}

static int rgb_to_brightness(const struct light_state_t *state) {
    uint32_t color = state->color & 0x00ffffffU;
    return (int)(((77U * ((color >> 16) & 0xffU)) +
                  (150U * ((color >> 8) & 0xffU)) +
                  (29U * (color & 0xffU))) >> 8);
}

static int rgb_to_ktd_level(const struct light_state_t *state) {
    uint32_t color = state->color & 0x00ffffffU;
    if (color == 0) {
        return 0;
    }
    uint32_t r = (color >> 16) & 0xffU;
    uint32_t g = (color >> 8) & 0xffU;
    uint32_t b = color & 0xffU;
    uint32_t peak = r;
    if (g > peak) peak = g;
    if (b > peak) peak = b;
    int scaled = (int)((peak * KTD2026_MAX_LEVEL + 127U) / 255U);
    if (scaled < 1) {
        scaled = 1;
    }
    if (scaled > KTD2026_MAX_LEVEL) {
        scaled = KTD2026_MAX_LEVEL;
    }
    return scaled;
}

/*
 * leds-ktd2026.c bitwise-ORs mode bits into shadow_reg[KTD2026_REG_LED_EN]
 * unless LED_EN_OFF (blink=0) is written synchronously first.
 */
static void apply_indicator_locked(int mode, int level) {
    if (mode == g_cur_ind_mode && (mode != IND_MODE_SOLID || level == g_cur_ind_level)) {
        return;
    }

    /* Synchronous reset of KTD2026 LED_EN channel bits to 00 (OFF). */
    write_int(WHITE_BLINK_FILE, 0);

    if (mode == IND_MODE_BLINK) {
        write_int(WHITE_BLINK_FILE, 1);
    } else if (mode == IND_MODE_SOLID && level > 0) {
        write_int(WHITE_LED_FILE, level);
    }

    g_cur_ind_mode = mode;
    g_cur_ind_level = (mode == IND_MODE_SOLID) ? level : 0;
}

static void update_speaker_light_locked(void) {
    if ((g_notification.color & 0x00ffffffU) != 0) {
        bool timed = (g_notification.flashMode == LIGHT_FLASH_TIMED &&
                      g_notification.flashOnMS > 0 &&
                      g_notification.flashOffMS > 0);
        apply_indicator_locked(timed ? IND_MODE_BLINK : IND_MODE_SOLID,
                               rgb_to_ktd_level(&g_notification));
        return;
    }

    if ((g_attention.color & 0x00ffffffU) != 0) {
        bool timed = (g_attention.flashMode == LIGHT_FLASH_TIMED &&
                      g_attention.flashOnMS > 0 &&
                      g_attention.flashOffMS > 0);
        if (g_attention.flashMode == LIGHT_FLASH_HARDWARE) {
            timed = (g_attention.flashOnMS > 0);
        }
        apply_indicator_locked(timed ? IND_MODE_BLINK : IND_MODE_SOLID,
                               rgb_to_ktd_level(&g_attention));
        return;
    }

    if ((g_battery.color & 0x00ffffffU) != 0) {
        uint32_t r = (g_battery.color >> 16) & 0xffU;
        uint32_t g = (g_battery.color >> 8) & 0xffU;
        bool timed = (g_battery.flashMode == LIGHT_FLASH_TIMED &&
                      g_battery.flashOnMS > 0 &&
                      g_battery.flashOffMS > 0);
        /*
         * LineageBatteryLights emits:
         *  - Low (<15%):    0xFFFF0000 (R>0, G=0)
         *  - Charging <90%: 0xFFFFFF00 (R>0, G>0)
         *  - Full >=90%:    0xFF00FF00 (R=0, G>0)
         * Drive hardware PWM1 smooth breathing while charging (<90%) or pulsing low,
         * and switch to steady glow when charged (>=90% / full).
         */
        bool charging_breathe = timed || (r > 0 && (g == 0 || r >= g));
        apply_indicator_locked(charging_breathe ? IND_MODE_BLINK : IND_MODE_SOLID,
                               rgb_to_ktd_level(&g_battery));
        return;
    }

    apply_indicator_locked(IND_MODE_OFF, 0);
}

static int set_light_backlight(struct light_device_t *dev,
                               const struct light_state_t *state) {
    (void)dev;
    int brightness = rgb_to_brightness(state);
    pthread_mutex_lock(&g_lock);
    int err = write_int(LCD_LED_FILE, brightness);
    if (err != 0) {
        err = write_int(LCD_BACKLIGHT_FILE, brightness);
    }
    pthread_mutex_unlock(&g_lock);
    return err;
}

static int set_light_buttons(struct light_device_t *dev,
                             const struct light_state_t *state) {
    (void)dev;
    int on = ((state->color & 0x00ffffffU) != 0) ? rgb_to_brightness(state) : 0;
    if (on == 0 && (state->color & 0x00ffffffU) != 0) {
        on = 255;
    }
    pthread_mutex_lock(&g_lock);
    int err = write_int(BUTTON_LED_FILE, on);
    pthread_mutex_unlock(&g_lock);
    return err;
}

static int set_light_battery(struct light_device_t *dev,
                             const struct light_state_t *state) {
    (void)dev;
    pthread_mutex_lock(&g_lock);
    g_battery = *state;
    update_speaker_light_locked();
    pthread_mutex_unlock(&g_lock);
    return 0;
}

static int set_light_notifications(struct light_device_t *dev,
                                   const struct light_state_t *state) {
    (void)dev;
    pthread_mutex_lock(&g_lock);
    g_notification = *state;
    update_speaker_light_locked();
    pthread_mutex_unlock(&g_lock);
    return 0;
}

static int set_light_attention(struct light_device_t *dev,
                               const struct light_state_t *state) {
    (void)dev;
    pthread_mutex_lock(&g_lock);
    g_attention = *state;
    update_speaker_light_locked();
    pthread_mutex_unlock(&g_lock);
    return 0;
}

static int close_lights(struct hw_device_t *dev) {
    if (dev != NULL) {
        free(dev);
    }
    return 0;
}

static int open_lights(const struct hw_module_t *module, const char *name,
                       struct hw_device_t **device) {
    int (*set_light)(struct light_device_t *dev,
                     const struct light_state_t *state) = NULL;

    if (strcmp(LIGHT_ID_BACKLIGHT, name) == 0) {
        set_light = set_light_backlight;
    } else if (strcmp(LIGHT_ID_BUTTONS, name) == 0) {
        set_light = set_light_buttons;
    } else if (strcmp(LIGHT_ID_BATTERY, name) == 0) {
        set_light = set_light_battery;
    } else if (strcmp(LIGHT_ID_NOTIFICATIONS, name) == 0) {
        set_light = set_light_notifications;
    } else if (strcmp(LIGHT_ID_ATTENTION, name) == 0) {
        set_light = set_light_attention;
    } else {
        return -EINVAL;
    }

    pthread_once(&g_init, init_globals);

    struct light_device_t *dev = calloc(1, sizeof(struct light_device_t));
    if (dev == NULL) {
        return -ENOMEM;
    }

    dev->common.tag = HARDWARE_DEVICE_TAG;
    dev->common.version = 0;
    dev->common.module = (struct hw_module_t *)module;
    dev->common.close = close_lights;
    dev->set_light = set_light;

    *device = (struct hw_device_t *)dev;
    return 0;
}

static struct hw_module_methods_t lights_module_methods = {
    .open = open_lights,
};

struct hw_module_t HAL_MODULE_INFO_SYM = {
    .tag = HARDWARE_MODULE_TAG,
    .version_major = 1,
    .version_minor = 0,
    .id = LIGHTS_HARDWARE_MODULE_ID,
    .name = "Xiaomi Mi Pad 3 KTD2026 Lights Module",
    .author = "LineageOS Clean-Room",
    .methods = &lights_module_methods,
};
