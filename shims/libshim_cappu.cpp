/*
 * Clean-room ABI & HAL1 callback/ANativeWindowBuffer compatibility shims for
 * Xiaomi Mi Pad 3 (cappu) Android 7.0 blobs running on LineageOS 17.1 (Android 10).
 */
#include <android/log.h>
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <string>
#include <hardware/hardware.h>
#include <hardware/camera.h>
#include <nativebase/nativebase.h>
#include <ui/GraphicBuffer.h>
#include <ui/GraphicBufferMapper.h>
#include <ui/Rect.h>
#include <utils/RefBase.h>
#include <utils/String8.h>

#if !defined(__LP64__)
static_assert(offsetof(ANativeWindowBuffer, handle) == 60,
              "32-bit ANativeWindowBuffer::handle must be at offset 0x3c");
#endif

namespace android {

class IBinder : public virtual RefBase {};
class IGraphicBufferProducer;
class IGraphicBufferConsumer;
class IGraphicBufferAlloc;

class CallStack {
public:
    CallStack();
    CallStack(const char* logtag, int32_t ignoreDepth);
    ~CallStack();
    void update(int32_t ignoreDepth, int32_t maxDepth);
    void log(const char* logtag, android_LogPriority priority, const char* prefix) const;
    String8 toString(const char* prefix) const;
};

CallStack::CallStack() {}
CallStack::CallStack(const char*, int32_t) {}
CallStack::~CallStack() {}
void CallStack::update(int32_t, int32_t) {}
void CallStack::log(const char*, android_LogPriority, const char*) const {}
String8 CallStack::toString(const char*) const {
    return String8("");
}

class CameraParameters {
public:
    static const char KEY_JPEG_FLIP[];
};
const char CameraParameters::KEY_JPEG_FLIP[] = "snapshot-picture-flip";

class SurfaceComposerClient {
public:
    static sp<IBinder> getBuiltInDisplay(int32_t id);
};

sp<IBinder> SurfaceComposerClient::getBuiltInDisplay(int32_t id) {
    using GetTokenFn = sp<IBinder> (*)();
    static GetTokenFn fn = nullptr;
    if (!fn) {
        void* h = dlopen("libgui.so", RTLD_NOW | RTLD_GLOBAL);
        if (h) {
            fn = reinterpret_cast<GetTokenFn>(dlsym(
                h, "_ZN7android21SurfaceComposerClient23getInternalDisplayTokenEv"));
        }
    }
    if (id == 0 && fn) {
        return fn();
    }
    return sp<IBinder>();
}

} // namespace android

namespace NSCam {
namespace Utils {
void dumpCallStack(const char*) {}
} // namespace Utils
} // namespace NSCam

namespace {

/*
 * Two HAL1 -> HIDL CameraDevice@1.0 ABI bridges required by MediaTek MT8173 libcam.client.so:
 * 1. `PrvCbImgBuf::alloc` calls `camera_request_memory(fd, size, count, nullptr)` with NULL
 *    `user`; we preserve the active `CameraDevice*` pointer registered via `set_callbacks`.
 * 2. `NSDisplayClient::StreamImgBuf::StreamImgBuf` assumes `buffer_handle_t*` returned by
 *    `preview_stream_ops::dequeue_buffer` is `&ANativeWindowBuffer::handle` (at offset +0x3c)
 *    and calls `common.incRef` / `common.decRef` and reads `width`/`stride` from the enclosing
 *    `ANativeWindowBuffer`, whereas Android 10's `CameraDevice::sDequeueBuffer` returns a bare
 *    `buffer_handle_t*` inside a `std::map` node. Wrapping `preview_stream_ops_t` embeds each
 *    dequeued `buffer_handle_t` inside a valid `ANativeWindowBuffer` and maps it back on
 *    `enqueue_buffer` / `cancel_buffer` / `lock_buffer`.
 */
static void shim_anwb_noop_ref(struct android_native_base_t*) {}

struct CappuAnwbEntry {
    ANativeWindowBuffer anwb;
    buffer_handle_t* orig_ph;
    uint32_t gen;
    bool used;
};

struct CappuCamSlot;

struct CappuWinWrap {
    preview_stream_ops_t ops;
    CappuCamSlot* slot;
};

struct CappuCamSlot {
    camera_device_t* dev;
    camera_device_ops_t* orig_ops_ptr;
    camera_device_ops_t orig_ops;
    camera_device_ops_t wrapped_ops;
    int (*orig_close)(struct hw_device_t* device);
    camera_notify_callback notify_cb;
    camera_data_callback data_cb;
    camera_data_timestamp_callback data_cb_timestamp;
    camera_request_memory get_memory;
    void* user;
    preview_stream_ops_t* orig_win;
    CappuWinWrap win_wrap;
    int win_w;
    int win_h;
    int win_fmt;
    int win_usage;
    uint32_t pool_gen;
    CappuAnwbEntry anwb_pool[32];
    bool in_use;
};

static pthread_mutex_t g_cam_lock = PTHREAD_MUTEX_INITIALIZER;
static CappuCamSlot g_cam_slots[4];
static CappuCamSlot* g_active_slot = nullptr;
static hw_module_methods_t g_wrapped_cam_methods;
static int (*g_orig_cam_open)(const struct hw_module_t* module, const char* id,
                              struct hw_device_t** device) = nullptr;

static buffer_handle_t* unwrap_preview_buf(CappuCamSlot* slot, buffer_handle_t* buf, bool* out_valid) {
    if (out_valid) *out_valid = false;
    if (!slot || !buf) return nullptr;
    for (int i = 0; i < 32; ++i) {
        if (slot->anwb_pool[i].used &&
            buf == const_cast<buffer_handle_t*>(&slot->anwb_pool[i].anwb.handle)) {
            if (slot->anwb_pool[i].gen == slot->pool_gen && slot->anwb_pool[i].orig_ph) {
                if (out_valid) *out_valid = true;
                return slot->anwb_pool[i].orig_ph;
            }
            return nullptr;
        }
    }
    return nullptr;
}

static int shim_pw_dequeue_buffer(struct preview_stream_ops* w,
                                  buffer_handle_t** buffer, int* stride) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    buffer_handle_t* raw_ph = nullptr;
    int local_stride = 0;
    int* stride_ptr = stride ? stride : &local_stride;
    int ret = slot->orig_win->dequeue_buffer(slot->orig_win, &raw_ph, stride_ptr);
    if (ret != 0 || !raw_ph || !buffer) {
        if (buffer) *buffer = raw_ph;
        return ret;
    }
    pthread_mutex_lock(&g_cam_lock);
    int idx = -1;
    for (int i = 0; i < 32; ++i) {
        if (slot->anwb_pool[i].used && slot->anwb_pool[i].orig_ph == raw_ph) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        for (int i = 0; i < 32; ++i) {
            if (!slot->anwb_pool[i].used) {
                idx = i;
                slot->anwb_pool[i].used = true;
                break;
            }
        }
    }
    if (idx < 0) idx = 0;
    CappuAnwbEntry& e = slot->anwb_pool[idx];
    e.used = true;
    e.gen = slot->pool_gen;
    e.orig_ph = raw_ph;
    e.anwb.common.magic = ANDROID_NATIVE_BUFFER_MAGIC;
    e.anwb.common.version = sizeof(ANativeWindowBuffer);
    e.anwb.common.incRef = shim_anwb_noop_ref;
    e.anwb.common.decRef = shim_anwb_noop_ref;
    e.anwb.width = slot->win_w;
    e.anwb.height = slot->win_h;
    e.anwb.stride = *stride_ptr > 0 ? *stride_ptr : slot->win_w;
    e.anwb.format = slot->win_fmt;
    e.anwb.usage_deprecated = slot->win_usage;
    e.anwb.layerCount = 1;
    e.anwb.handle = *raw_ph;
    e.anwb.usage = static_cast<uint64_t>(static_cast<uint32_t>(slot->win_usage));
    *buffer = const_cast<buffer_handle_t*>(&e.anwb.handle);
    pthread_mutex_unlock(&g_cam_lock);
    return 0;
}

static int shim_pw_enqueue_buffer(struct preview_stream_ops* w, buffer_handle_t* buffer) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    bool valid = false;
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, &valid);
    pthread_mutex_unlock(&g_cam_lock);
    if (!ow || !valid || !orig) return 0;
    return ow->enqueue_buffer(ow, orig);
}

static int shim_pw_cancel_buffer(struct preview_stream_ops* w, buffer_handle_t* buffer) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    bool valid = false;
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, &valid);
    pthread_mutex_unlock(&g_cam_lock);
    if (!ow || !valid || !orig) return 0;
    return ow->cancel_buffer(ow, orig);
}

static int shim_pw_lock_buffer(struct preview_stream_ops* w, buffer_handle_t* buffer) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    bool valid = false;
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, &valid);
    pthread_mutex_unlock(&g_cam_lock);
    if (!ow || !valid || !orig) return 0;
    return ow->lock_buffer(ow, orig);
}

static int shim_pw_set_buffer_count(struct preview_stream_ops* w, int count) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    ++slot->pool_gen;
    pthread_mutex_unlock(&g_cam_lock);
    return ow ? ow->set_buffer_count(ow, count) : 0;
}

static int shim_pw_set_buffers_geometry(struct preview_stream_ops* w,
                                        int width, int height, int format) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    slot->win_w = width;
    slot->win_h = height;
    slot->win_fmt = format;
    ++slot->pool_gen;
    pthread_mutex_unlock(&g_cam_lock);
    return ow ? ow->set_buffers_geometry(ow, width, height, format) : 0;
}

static int shim_pw_set_crop(struct preview_stream_ops* w,
                            int left, int top, int right, int bottom) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    return slot->orig_win->set_crop(slot->orig_win, left, top, right, bottom);
}

static int shim_pw_set_usage(struct preview_stream_ops* w, int usage) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    slot->win_usage = usage;
    return slot->orig_win->set_usage(slot->orig_win, usage);
}

static int shim_pw_set_swap_interval(struct preview_stream_ops* w, int interval) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    return slot->orig_win->set_swap_interval(slot->orig_win, interval);
}

static int shim_pw_get_min_undequeued(const struct preview_stream_ops* w, int* count) {
    const CappuCamSlot* slot = reinterpret_cast<const CappuWinWrap*>(w)->slot;
    return slot->orig_win->get_min_undequeued_buffer_count(slot->orig_win, count);
}

static int shim_pw_set_timestamp(struct preview_stream_ops* w, int64_t timestamp) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    return slot->orig_win->set_timestamp(slot->orig_win, timestamp);
}

static int shim_cam_set_preview_window(struct camera_device* dev,
                                       struct preview_stream_ops* window) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = nullptr;
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && g_cam_slots[i].dev == dev) {
            slot = &g_cam_slots[i];
            break;
        }
    }
    if (!slot) {
        pthread_mutex_unlock(&g_cam_lock);
        return -EINVAL;
    }
    if (!window) {
        pthread_mutex_unlock(&g_cam_lock);
        int ret = slot->orig_ops.set_preview_window(dev, nullptr);
        pthread_mutex_lock(&g_cam_lock);
        slot->orig_win = nullptr;
        ++slot->pool_gen;
        pthread_mutex_unlock(&g_cam_lock);
        return ret;
    }
    if (slot->orig_win && slot->orig_win != window) {
        pthread_mutex_unlock(&g_cam_lock);
        slot->orig_ops.set_preview_window(dev, nullptr);
        pthread_mutex_lock(&g_cam_lock);
        ++slot->pool_gen;
    }
    slot->orig_win = window;
    slot->win_wrap.slot = slot;
    slot->win_wrap.ops.dequeue_buffer = shim_pw_dequeue_buffer;
    slot->win_wrap.ops.enqueue_buffer = shim_pw_enqueue_buffer;
    slot->win_wrap.ops.cancel_buffer = shim_pw_cancel_buffer;
    slot->win_wrap.ops.set_buffer_count = shim_pw_set_buffer_count;
    slot->win_wrap.ops.set_buffers_geometry = shim_pw_set_buffers_geometry;
    slot->win_wrap.ops.set_crop = shim_pw_set_crop;
    slot->win_wrap.ops.set_usage = shim_pw_set_usage;
    slot->win_wrap.ops.set_swap_interval = shim_pw_set_swap_interval;
    slot->win_wrap.ops.get_min_undequeued_buffer_count = shim_pw_get_min_undequeued;
    slot->win_wrap.ops.lock_buffer = shim_pw_lock_buffer;
    slot->win_wrap.ops.set_timestamp = shim_pw_set_timestamp;
    pthread_mutex_unlock(&g_cam_lock);
    return slot->orig_ops.set_preview_window(dev, &slot->win_wrap.ops);
}

static CappuCamSlot* resolve_cam_slot(void* cookie) {
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && cookie == &g_cam_slots[i]) {
            return &g_cam_slots[i];
        }
    }
    if (g_active_slot && g_active_slot->in_use && g_active_slot->user) {
        return g_active_slot;
    }
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && g_cam_slots[i].user) {
            return &g_cam_slots[i];
        }
    }
    return nullptr;
}

static void shim_cam_notify_cb(int32_t msg_type, int32_t ext1, int32_t ext2, void* user) {
    CappuCamSlot* slot = resolve_cam_slot(user);
    if (slot && slot->notify_cb && slot->user) {
        slot->notify_cb(msg_type, ext1, ext2, slot->user);
    }
}

static void shim_cam_data_cb(int32_t msg_type, const camera_memory_t* data,
                             unsigned int index, camera_frame_metadata_t* metadata, void* user) {
    CappuCamSlot* slot = resolve_cam_slot(user);
    if (slot && slot->data_cb && slot->user) {
        slot->data_cb(msg_type, data, index, metadata, slot->user);
    }
}

static void shim_cam_data_cb_timestamp(int64_t timestamp, int32_t msg_type,
                                       const camera_memory_t* data, unsigned int index,
                                       void* user) {
    CappuCamSlot* slot = resolve_cam_slot(user);
    if (slot && slot->data_cb_timestamp && slot->user) {
        slot->data_cb_timestamp(timestamp, msg_type, data, index, slot->user);
    }
}

static camera_memory_t* shim_cam_get_memory(int fd, size_t buf_size,
                                            unsigned int num_bufs, void* user) {
    CappuCamSlot* slot = resolve_cam_slot(user);
    if (!slot || !slot->get_memory || !slot->user) {
        __android_log_print(ANDROID_LOG_ERROR, "CappuCamShim",
                            "sGetMemory called with no active CameraDevice slot!");
        return nullptr;
    }
    return slot->get_memory(fd, buf_size, num_bufs, slot->user);
}

static void shim_cam_set_callbacks(struct camera_device* dev,
                                   camera_notify_callback notify_cb,
                                   camera_data_callback data_cb,
                                   camera_data_timestamp_callback data_cb_timestamp,
                                   camera_request_memory get_memory,
                                   void* user) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = nullptr;
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && g_cam_slots[i].dev == dev) {
            slot = &g_cam_slots[i];
            break;
        }
    }
    if (slot) {
        slot->notify_cb = notify_cb;
        slot->data_cb = data_cb;
        slot->data_cb_timestamp = data_cb_timestamp;
        slot->get_memory = get_memory;
        slot->user = user;
        g_active_slot = slot;
        pthread_mutex_unlock(&g_cam_lock);
        __android_log_print(ANDROID_LOG_INFO, "CappuCamShim",
                            "Registered safe HAL1 callbacks for dev=%p user=%p", dev, user);
        slot->orig_ops.set_callbacks(dev,
                                     shim_cam_notify_cb,
                                     shim_cam_data_cb,
                                     shim_cam_data_cb_timestamp,
                                     shim_cam_get_memory,
                                     slot);
        return;
    }
    pthread_mutex_unlock(&g_cam_lock);
}

static int shim_cam_close(struct hw_device_t* device) {
    pthread_mutex_lock(&g_cam_lock);
    int (*orig_close)(struct hw_device_t*) = nullptr;
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use &&
            reinterpret_cast<hw_device_t*>(g_cam_slots[i].dev) == device) {
            orig_close = g_cam_slots[i].orig_close;
            if (g_cam_slots[i].orig_ops_ptr) {
                g_cam_slots[i].dev->ops = g_cam_slots[i].orig_ops_ptr;
            }
            if (orig_close) {
                g_cam_slots[i].dev->common.close = orig_close;
            }
            if (g_active_slot == &g_cam_slots[i]) {
                g_active_slot = nullptr;
            }
            memset(&g_cam_slots[i], 0, sizeof(CappuCamSlot));
            break;
        }
    }
    pthread_mutex_unlock(&g_cam_lock);
    return orig_close ? orig_close(device) : 0;
}

static int shim_cam_open(const struct hw_module_t* module, const char* id,
                         struct hw_device_t** device) {
    int ret = g_orig_cam_open(module, id, device);
    if (ret == 0 && device && *device) {
        uint16_t ver_major = ((*device)->version >> 8) & 0xff;
        if (ver_major <= 1) {
            camera_device_t* cam = reinterpret_cast<camera_device_t*>(*device);
            if (cam->ops && cam->ops->set_callbacks &&
                cam->ops->set_callbacks != shim_cam_set_callbacks) {
                pthread_mutex_lock(&g_cam_lock);
                for (int i = 0; i < 4; ++i) {
                    if (!g_cam_slots[i].in_use) {
                        memset(&g_cam_slots[i], 0, sizeof(CappuCamSlot));
                        g_cam_slots[i].in_use = true;
                        g_cam_slots[i].dev = cam;
                        g_cam_slots[i].orig_ops_ptr = cam->ops;
                        g_cam_slots[i].orig_ops = *(cam->ops);
                        g_cam_slots[i].wrapped_ops = *(cam->ops);
                        g_cam_slots[i].wrapped_ops.set_callbacks = shim_cam_set_callbacks;
                        g_cam_slots[i].wrapped_ops.set_preview_window = shim_cam_set_preview_window;
                        g_cam_slots[i].orig_close = cam->common.close;
                        cam->ops = &g_cam_slots[i].wrapped_ops;
                        cam->common.close = shim_cam_close;
                        g_active_slot = &g_cam_slots[i];
                        __android_log_print(ANDROID_LOG_INFO, "CappuCamShim",
                                            "Wrapped camera HAL1 id=%s ver=0x%x slot=%d",
                                            id ? id : "?", (*device)->version, i);
                        break;
                    }
                }
                pthread_mutex_unlock(&g_cam_lock);
            }
        }
    }
    return ret;
}

} // namespace

extern "C" {

__attribute__((visibility("default")))
int hw_get_module(const char* id, const struct hw_module_t** module) {
    using HwGetModuleFn = int (*)(const char*, const struct hw_module_t**);
    static HwGetModuleFn real_fn = nullptr;
    if (!real_fn) {
        real_fn = reinterpret_cast<HwGetModuleFn>(dlsym(RTLD_NEXT, "hw_get_module"));
        if (!real_fn) {
            void* h = dlopen("libhardware.so", RTLD_NOW);
            if (h) {
                real_fn = reinterpret_cast<HwGetModuleFn>(dlsym(h, "hw_get_module"));
            }
        }
    }
    if (!real_fn) {
        return -ENOENT;
    }
    int ret = real_fn(id, module);
    if (ret == 0 && id && strcmp(id, CAMERA_HARDWARE_MODULE_ID) == 0 && module && *module) {
        hw_module_t* mut_mod = const_cast<hw_module_t*>(*module);
        if (mut_mod->methods && mut_mod->methods->open &&
            mut_mod->methods->open != shim_cam_open) {
            g_orig_cam_open = mut_mod->methods->open;
            g_wrapped_cam_methods = *(mut_mod->methods);
            g_wrapped_cam_methods.open = shim_cam_open;
            mut_mod->methods = &g_wrapped_cam_methods;
            __android_log_print(ANDROID_LOG_INFO, "CappuCamShim",
                                "Hooked camera hw_module_t->methods->open");
        }
    }
    return ret;
}

void _ZNK7android9CallStack3logEPKciS2_(const void*, const char*, int, const char*) {}

extern void _ZN7android13GraphicBufferC1EjjijNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE(
    void* self, uint32_t w, uint32_t h, int32_t format, uint32_t usage, std::string requestorName);

void _ZN7android13GraphicBufferC1Ejjij(void* self, uint32_t w, uint32_t h, int32_t format, uint32_t usage) {
    _ZN7android13GraphicBufferC1EjjijNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE(
        self, w, h, format, usage, std::string("cappu"));
}

void _ZN7android13GraphicBufferC2Ejjij(void* self, uint32_t w, uint32_t h, int32_t format, uint32_t usage) {
    _ZN7android13GraphicBufferC1Ejjij(self, w, h, format, usage);
}

extern void _ZN7android13GraphicBufferC1EjjijjjP13native_handleb(
    void* self, uint32_t w, uint32_t h, int32_t format, uint32_t layerCount,
    uint32_t usage, uint32_t stride, native_handle_t* handle, bool keepOwnership);

void _ZN7android13GraphicBufferC1EjjijjP13native_handleb(
    void* self, uint32_t w, uint32_t h, int32_t format,
    uint32_t usage, uint32_t stride, native_handle_t* handle, bool keepOwnership) {
    _ZN7android13GraphicBufferC1EjjijjjP13native_handleb(
        self, w, h, format, 1, usage, stride, handle, keepOwnership);
}

extern android::status_t _ZN7android13GraphicBuffer4lockEjPPvPiS3_(
    void* self, uint32_t usage, void** vaddr, int32_t* outBpp, int32_t* outStride);

android::status_t _ZN7android13GraphicBuffer4lockEjPPv(void* self, uint32_t usage, void** vaddr) {
    return _ZN7android13GraphicBuffer4lockEjPPvPiS3_(self, usage, vaddr, nullptr, nullptr);
}

extern android::status_t _ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPvPiS9_(
    void* self, buffer_handle_t handle, uint32_t usage, const android::Rect& bounds,
    void** vaddr, int32_t* outBpp, int32_t* outStride);

android::status_t _ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPv(
    void* self, buffer_handle_t handle, uint32_t usage, const android::Rect& bounds, void** vaddr) {
    return _ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPvPiS9_(
        self, handle, usage, bounds, vaddr, nullptr, nullptr);
}

#if defined(__LP64__)
extern void _ZN7android14MemoryHeapBaseC1Eimjl(void* self, int fd, size_t size, uint32_t flags, off_t offset);
void _ZN7android14MemoryHeapBaseC1Eimjj(void* self, int fd, size_t size, uint32_t flags, uint32_t offset) {
    _ZN7android14MemoryHeapBaseC1Eimjl(self, fd, size, flags, static_cast<off_t>(offset));
}
#else
extern void _ZN7android14MemoryHeapBaseC1Eijjl(void* self, int fd, size_t size, uint32_t flags, off_t offset);
void _ZN7android14MemoryHeapBaseC1Eijjj(void* self, int fd, size_t size, uint32_t flags, uint32_t offset) {
    _ZN7android14MemoryHeapBaseC1Eijjl(self, fd, size, flags, static_cast<off_t>(offset));
}
uint8_t __cxa_type_match(void*, void*, bool, void**) {
    return 0;
}
#endif

void _ZN7android5FenceD1Ev(void* self) {
    int* fd_ptr = reinterpret_cast<int*>(reinterpret_cast<char*>(self) + sizeof(int32_t));
    if (*fd_ptr >= 0) {
        close(*fd_ptr);
        *fd_ptr = -1;
    }
}

void _ZN7android5FenceD2Ev(void* self) {
    _ZN7android5FenceD1Ev(self);
}

void _ZN7android11BufferQueue17createBufferQueueEPNS_2spINS_22IGraphicBufferProducerEEEPNS1_INS_22IGraphicBufferConsumerEEERKNS1_INS_19IGraphicBufferAllocEEE(
    android::sp<android::IGraphicBufferProducer>* outProducer,
    android::sp<android::IGraphicBufferConsumer>* outConsumer,
    const android::sp<android::IGraphicBufferAlloc>&) {
    using CreateBQFn = void (*)(android::sp<android::IGraphicBufferProducer>*,
                                android::sp<android::IGraphicBufferConsumer>*, bool);
    static CreateBQFn fn = nullptr;
    if (!fn) {
        void* h = dlopen("libgui.so", RTLD_NOW | RTLD_GLOBAL);
        if (h) {
            fn = reinterpret_cast<CreateBQFn>(dlsym(
                h, "_ZN7android11BufferQueue17createBufferQueueEPNS_2spINS_22IGraphicBufferProducerEEEPNS1_INS_22IGraphicBufferConsumerEEEb"));
        }
    }
    if (fn) {
        fn(outProducer, outConsumer, false);
    }
}


/*
 * In Android 10 Treble, vendor camera.provider@2.4-service cannot query legacy framework
 * /dev/binder "sensorservice" via android::SensorManager::waitForSensorService(), which
 * otherwise deadlocks 3ATHREAD inside NS3A::AfMgr::Start() -> SensorListenerImp::init().
 * Returning 0 (false) from SensorListenerImp::isSupport() takes the native clean fallback
 * path in SensorListenerImp::init() without blocking camera preview or AF state machines.
 */
uint8_t _ZN17SensorListenerImp9isSupportEv(void*) {
    return 0;
}

void TQMCleanUpBufferQueue(void) {}

struct xlog_record {
    const char* tag_str;
    const char* fmt_str;
    int prio;
};

int __xlog_buf_printf(int, const struct xlog_record* rec, ...) {
    if (!rec || !rec->fmt_str) return 0;
    va_list args;
    va_start(args, rec);
    int ret = __android_log_vprint(rec->prio, rec->tag_str ? rec->tag_str : "mtk", rec->fmt_str, args);
    va_end(args);
    return ret;
}

} // extern "C"
