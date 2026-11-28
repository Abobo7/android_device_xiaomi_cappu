#define _GNU_SOURCE
#include <stdint.h>
#include <string.h>
#include <link.h>
#include <hardware/hardware.h>
#include <hardware/hwcomposer.h>

extern int __android_log_print(int, const char*, const char*, ...);

static const hwc_procs_t* g_real_procs = 0;
static hwc_procs_t g_wrapped_procs;
static volatile int g_sf_vsync_enabled = 0;
static volatile int g_power_on = 1;

static int (*g_real_prepare)(struct hwc_composer_device_1* dev, size_t numDisplays, hwc_display_contents_1_t** displays) = 0;
static int (*g_real_eventControl)(struct hwc_composer_device_1* dev, int disp, int event, int enabled) = 0;
static int (*g_real_setPowerMode)(struct hwc_composer_device_1* dev, int disp, int mode) = 0;
static void (*g_real_registerProcs)(struct hwc_composer_device_1* dev, hwc_procs_t const* procs) = 0;

struct phdr_ctx {
    uintptr_t base;
};

static int find_hwc_cb(struct dl_phdr_info* info, size_t size, void* data) {
    (void)size;
    if (info->dlpi_name && strstr(info->dlpi_name, "hwcomposer.mt8173.so")) {
        ((struct phdr_ctx*)data)->base = (uintptr_t)info->dlpi_addr;
        return 1;
    }
    return 0;
}

static void wrapped_invalidate(const struct hwc_procs* procs) {
    (void)procs;
    if (g_real_procs && g_real_procs->invalidate) {
        g_real_procs->invalidate(g_real_procs);
    }
}

static void wrapped_vsync(const struct hwc_procs* procs, int disp, int64_t timestamp) {
    (void)procs;
    if (disp != 0 || __atomic_load_n(&g_sf_vsync_enabled, __ATOMIC_ACQUIRE)) {
        if (g_real_procs && g_real_procs->vsync) {
            g_real_procs->vsync(g_real_procs, disp, timestamp);
        }
    }
}

static void wrapped_hotplug(const struct hwc_procs* procs, int disp, int connected) {
    (void)procs;
    if (g_real_procs && g_real_procs->hotplug) {
        g_real_procs->hotplug(g_real_procs, disp, connected);
    }
}

/*
 * Force unified PowerVR GX6250 GPU composition into HWC_FRAMEBUFFER_TARGET:
 * Eliminates MT8173 HWC 1.4 mixed CLIENT+DEVICE synchronous stalls (22.9ms -> 0.22ms)
 * and eliminates CLIENT <-> DEVICE OVL transition flicker during window animations.
 */
static int wrapped_prepare(struct hwc_composer_device_1* dev, size_t numDisplays, hwc_display_contents_1_t** displays) {
    if (displays) {
        for (size_t d = 0; d < numDisplays; ++d) {
            hwc_display_contents_1_t* list = displays[d];
            if (!list) continue;
            for (size_t i = 0; i < list->numHwLayers; ++i) {
                if (list->hwLayers[i].compositionType != HWC_FRAMEBUFFER_TARGET) {
                    list->hwLayers[i].compositionType = HWC_FRAMEBUFFER;
                    list->hwLayers[i].flags |= HWC_SKIP_LAYER;
                }
            }
        }
    }
    return g_real_prepare(dev, numDisplays, displays);
}

static void wrapped_registerProcs(struct hwc_composer_device_1* dev, hwc_procs_t const* procs) {
    g_real_procs = procs;
    g_wrapped_procs.invalidate = wrapped_invalidate;
    g_wrapped_procs.vsync = wrapped_vsync;
    g_wrapped_procs.hotplug = wrapped_hotplug;
    g_real_registerProcs(dev, &g_wrapped_procs);
    if (g_real_eventControl && __atomic_load_n(&g_power_on, __ATOMIC_ACQUIRE)) {
        g_real_eventControl(dev, 0, HWC_EVENT_VSYNC, 1);
        __android_log_print(4, "HwcVsyncKeepAlive", "Armed continuous HW VSync + unified GPU composition on primary display");
    }
}

static int wrapped_eventControl(struct hwc_composer_device_1* dev, int disp, int event, int enabled) {
    if (disp == 0 && event == HWC_EVENT_VSYNC) {
        __atomic_store_n(&g_sf_vsync_enabled, enabled ? 1 : 0, __ATOMIC_RELEASE);
        if (__atomic_load_n(&g_power_on, __ATOMIC_ACQUIRE)) {
            return g_real_eventControl(dev, 0, HWC_EVENT_VSYNC, 1);
        }
        return 0;
    }
    return g_real_eventControl(dev, disp, event, enabled);
}

static int wrapped_setPowerMode(struct hwc_composer_device_1* dev, int disp, int mode) {
    if (disp == 0) {
        if (mode == HWC_POWER_MODE_OFF) {
            __atomic_store_n(&g_power_on, 0, __ATOMIC_RELEASE);
            if (g_real_eventControl) {
                g_real_eventControl(dev, 0, HWC_EVENT_VSYNC, 0);
            }
            return g_real_setPowerMode(dev, disp, mode);
        } else {
            int ret = g_real_setPowerMode(dev, disp, mode);
            __atomic_store_n(&g_power_on, 1, __ATOMIC_RELEASE);
            if (g_real_eventControl) {
                g_real_eventControl(dev, 0, HWC_EVENT_VSYNC, 1);
            }
            return ret;
        }
    }
    return g_real_setPowerMode(dev, disp, mode);
}

/* Intercepts HWCMediator::open(hwc_private_device*) via PLT in hwcomposer.mt8173.so */
__attribute__((visibility("default")))
void _ZN11HWCMediator4openEP18hwc_private_device(void* self, struct hwc_composer_device_1* dev) {
    struct phdr_ctx ctx = {0};
    dl_iterate_phdr(find_hwc_cb, &ctx);
    if (ctx.base) {
        void (*real_open)(void*, struct hwc_composer_device_1*) =
            (void (*)(void*, struct hwc_composer_device_1*))(ctx.base + 0x16680UL);
        real_open(self, dev);
        if (dev && dev->eventControl != wrapped_eventControl) {
            g_real_prepare = dev->prepare;
            g_real_eventControl = dev->eventControl;
            g_real_setPowerMode = dev->setPowerMode;
            g_real_registerProcs = dev->registerProcs;
            dev->prepare = wrapped_prepare;
            dev->eventControl = wrapped_eventControl;
            dev->setPowerMode = wrapped_setPowerMode;
            dev->registerProcs = wrapped_registerProcs;
            __android_log_print(4, "HwcVsyncKeepAlive", "Hooked HWCMediator::open (base=0x%lx, prepare+vsync)", (unsigned long)ctx.base);
        }
    }
}
