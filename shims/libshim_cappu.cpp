/*
 * Clean-room ABI & HAL1 callback/ANativeWindowBuffer compatibility shims for
 * Xiaomi Mi Pad 3 (cappu) Android 7.0 blobs running on LineageOS 17.1 (Android 10).
 */
#include <android/fdsan.h>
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
 * Three HAL1 <-> HIDL CameraDevice@1.0 bridges required by MediaTek MT8173 camera blobs:
 * 1. `PrvCbImgBuf::alloc` calls `camera_request_memory(fd, size, count, nullptr)` with NULL
 *    `user`; preserve the active `CameraDevice*` pointer registered via `set_callbacks`.
 * 2. `NSDisplayClient::StreamImgBuf` assumes `buffer_handle_t*` returned by
 *    `preview_stream_ops::dequeue_buffer` is `&ANativeWindowBuffer::handle` (offset +0x3c),
 *    whereas Android 10's `CameraDevice::sDequeueBuffer` returns a bare `buffer_handle_t*`
 *    inside `mCirculatingBuffers`. Embed each dequeued handle inside a generation-tracked
 *    `ANativeWindowBuffer` pool (`kAnwbPoolSize = 64`), invalidating `pool_gen` on
 *    `set_buffer_count`, `set_buffers_geometry`, `set_usage`, and `set_preview_window`
 *    (matching every caller of `CameraPreviewWindow::cleanUpCirculatingBuffers()`), and
 *    reclaiming stale-generation entries so long-running sessions never exhaust the pool.
 * 3. In Treble out-of-process HIDL `ICameraDeviceCallback::notifyCallback` (synchronous RPC),
 *    `AFthread` holds `CallBack3A::mLock` inside `CallBack3A::doNotifyCb(CAMERA_MSG_FOCUS_MOVE)`
 *    while calling `notifyCallback -> CameraClient::lockIfMessageWanted` (spinning for
 *    `CameraClient::mLock`), which AB-BA deadlocks whenever `cameraserver` concurrently calls
 *    `CameraClient::sendCommand(CAMERA_CMD_ENABLE_FOCUS_MOVE_MSG)` (holding `CameraClient::mLock`
 *    and waiting for `CallBack3A::mLock` in `CallBack3A::enableAFMove` — e.g. CameraX / ZXing /
 *    v2rayNG QR scanning). Dispatch non-shutter `notify_cb` integer messages asynchronously on
 *    a dedicated ordered FIFO worker thread so `AFthread` releases `CallBack3A::mLock`
 *    immediately without blocking on cross-process HIDL IPC.
 */
static constexpr int kAnwbPoolSize = 64;
static constexpr int kNotifyRingSize = 128;

static void shim_anwb_noop_ref(struct android_native_base_t*) {}

struct CappuAnwbEntry {
    ANativeWindowBuffer anwb;
    buffer_handle_t* orig_ph;
    uint32_t gen;
    bool used;
    bool dequeued;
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
    uint32_t open_epoch;
    int32_t enabled_msgs;
    CappuAnwbEntry anwb_pool[kAnwbPoolSize];
    bool in_use;
};

struct CappuNotifyEvent {
    int slot_idx;
    uint32_t epoch;
    int32_t msg_type;
    int32_t ext1;
    int32_t ext2;
};

static pthread_mutex_t g_cam_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_notify_cv = PTHREAD_COND_INITIALIZER;
static pthread_cond_t g_inflight_cv = PTHREAD_COND_INITIALIZER;
static pthread_once_t g_notify_once = PTHREAD_ONCE_INIT;

static CappuCamSlot g_cam_slots[4];
static CappuCamSlot* g_active_slot = nullptr;
static uint32_t g_epoch_counter = 1;

static CappuNotifyEvent g_notify_ring[kNotifyRingSize];
static int g_notify_head = 0;
static int g_notify_tail = 0;
static int g_notify_count = 0;
static int g_inflight_slot = -1;

static hw_module_methods_t g_wrapped_cam_methods;
static int (*g_orig_cam_open)(const struct hw_module_t* module, const char* id,
                              struct hw_device_t** device) = nullptr;

static void* cappu_notify_worker(void*) {
    pthread_setname_np(pthread_self(), "CappuCamNotify");
    pthread_mutex_lock(&g_cam_lock);
    for (;;) {
        while (g_notify_count == 0) {
            pthread_cond_wait(&g_notify_cv, &g_cam_lock);
        }
        CappuNotifyEvent ev = g_notify_ring[g_notify_head];
        g_notify_head = (g_notify_head + 1) % kNotifyRingSize;
        --g_notify_count;

        if (ev.slot_idx < 0 || ev.slot_idx >= 4) {
            continue;
        }
        CappuCamSlot& slot = g_cam_slots[ev.slot_idx];
        if (!slot.in_use || slot.open_epoch != ev.epoch ||
            !slot.notify_cb || !slot.user) {
            continue;
        }
        if (ev.msg_type != CAMERA_MSG_ERROR &&
            (slot.enabled_msgs & ev.msg_type) == 0) {
            continue;
        }

        camera_notify_callback cb = slot.notify_cb;
        void* cb_user = slot.user;
        g_inflight_slot = ev.slot_idx;
        pthread_mutex_unlock(&g_cam_lock);

        cb(ev.msg_type, ev.ext1, ev.ext2, cb_user);

        pthread_mutex_lock(&g_cam_lock);
        g_inflight_slot = -1;
        pthread_cond_broadcast(&g_inflight_cv);
    }
    return nullptr;
}

static void init_notify_worker_once() {
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&tid, &attr, cappu_notify_worker, nullptr) != 0) {
        __android_log_print(ANDROID_LOG_ERROR, "CappuCamShim",
                            "Failed to spawn CappuCamNotify worker");
    }
    pthread_attr_destroy(&attr);
}

static buffer_handle_t* unwrap_preview_buf(CappuCamSlot* slot, buffer_handle_t* buf,
                                           bool mark_returned, bool* out_valid) {
    if (out_valid) *out_valid = false;
    if (!slot || !buf) return nullptr;
    for (int i = 0; i < kAnwbPoolSize; ++i) {
        if (slot->anwb_pool[i].used &&
            buf == const_cast<buffer_handle_t*>(&slot->anwb_pool[i].anwb.handle)) {
            if (mark_returned) {
                slot->anwb_pool[i].dequeued = false;
            }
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
    /* 1. Exact match in current pool generation */
    for (int i = 0; i < kAnwbPoolSize; ++i) {
        if (slot->anwb_pool[i].used &&
            slot->anwb_pool[i].gen == slot->pool_gen &&
            slot->anwb_pool[i].orig_ph == raw_ph) {
            idx = i;
            break;
        }
    }
    /* 2. Free or stale-generation slot */
    if (idx < 0) {
        for (int i = 0; i < kAnwbPoolSize; ++i) {
            if (!slot->anwb_pool[i].used ||
                slot->anwb_pool[i].gen != slot->pool_gen) {
                idx = i;
                break;
            }
        }
    }
    /* 3. Non-dequeued slot fallback (never clobber an in-flight buffer) */
    if (idx < 0) {
        for (int i = 0; i < kAnwbPoolSize; ++i) {
            if (!slot->anwb_pool[i].dequeued) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0) idx = 0;
    CappuAnwbEntry& e = slot->anwb_pool[idx];
    e.used = true;
    e.dequeued = true;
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
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, true, &valid);
    pthread_mutex_unlock(&g_cam_lock);
    if (!ow || !valid || !orig) return 0;
    return ow->enqueue_buffer(ow, orig);
}

static int shim_pw_cancel_buffer(struct preview_stream_ops* w, buffer_handle_t* buffer) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    bool valid = false;
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, true, &valid);
    pthread_mutex_unlock(&g_cam_lock);
    if (!ow || !valid || !orig) return 0;
    return ow->cancel_buffer(ow, orig);
}

static int shim_pw_lock_buffer(struct preview_stream_ops* w, buffer_handle_t* buffer) {
    CappuCamSlot* slot = reinterpret_cast<CappuWinWrap*>(w)->slot;
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    bool valid = false;
    buffer_handle_t* orig = unwrap_preview_buf(slot, buffer, false, &valid);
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
    pthread_mutex_lock(&g_cam_lock);
    preview_stream_ops_t* ow = slot->orig_win;
    slot->win_usage = usage;
    /* CameraDevice::sSetUsage calls cleanUpCirculatingBuffers(), invalidating old pointers. */
    ++slot->pool_gen;
    pthread_mutex_unlock(&g_cam_lock);
    return ow ? ow->set_usage(ow, usage) : 0;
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

static CappuCamSlot* find_slot_by_dev_locked(struct camera_device* dev, int* out_idx = nullptr) {
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && g_cam_slots[i].dev == dev) {
            if (out_idx) *out_idx = i;
            return &g_cam_slots[i];
        }
    }
    if (out_idx) *out_idx = -1;
    return nullptr;
}

static int shim_cam_set_preview_window(struct camera_device* dev,
                                       struct preview_stream_ops* window) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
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

static void shim_cam_enable_msg_type(struct camera_device* dev, int32_t msg_type) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot) {
        slot->enabled_msgs |= msg_type;
    }
    auto fn = slot ? slot->orig_ops.enable_msg_type : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (fn) fn(dev, msg_type);
}

static void shim_cam_disable_msg_type(struct camera_device* dev, int32_t msg_type) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot) {
        slot->enabled_msgs &= ~msg_type;
    }
    auto fn = slot ? slot->orig_ops.disable_msg_type : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (fn) fn(dev, msg_type);
}

static int shim_cam_send_command(struct camera_device* dev, int32_t cmd,
                                 int32_t arg1, int32_t arg2) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot && cmd == CAMERA_CMD_ENABLE_FOCUS_MOVE_MSG) {
        if (arg1) {
            slot->enabled_msgs |= CAMERA_MSG_FOCUS_MOVE;
        } else {
            slot->enabled_msgs &= ~CAMERA_MSG_FOCUS_MOVE;
        }
    }
    auto fn = slot ? slot->orig_ops.send_command : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    return fn ? fn(dev, cmd, arg1, arg2) : -EINVAL;
}

static void shim_cam_stop_preview(struct camera_device* dev) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot) {
        slot->enabled_msgs &= ~(CAMERA_MSG_FOCUS | CAMERA_MSG_FOCUS_MOVE);
    }
    auto fn = slot ? slot->orig_ops.stop_preview : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (fn) fn(dev);
}

static void shim_cam_release(struct camera_device* dev) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot) {
        slot->enabled_msgs = 0;
        slot->open_epoch = ++g_epoch_counter;
    }
    auto fn = slot ? slot->orig_ops.release : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (fn) fn(dev);
}

static CappuCamSlot* resolve_cam_slot_locked(void* cookie, int* out_idx = nullptr) {
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && cookie == &g_cam_slots[i]) {
            if (out_idx) *out_idx = i;
            return &g_cam_slots[i];
        }
    }
    if (g_active_slot && g_active_slot->in_use && g_active_slot->user) {
        for (int i = 0; i < 4; ++i) {
            if (&g_cam_slots[i] == g_active_slot) {
                if (out_idx) *out_idx = i;
                return g_active_slot;
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        if (g_cam_slots[i].in_use && g_cam_slots[i].user) {
            if (out_idx) *out_idx = i;
            return &g_cam_slots[i];
        }
    }
    if (out_idx) *out_idx = -1;
    return nullptr;
}

static void shim_cam_notify_cb(int32_t msg_type, int32_t ext1, int32_t ext2, void* user) {
    pthread_once(&g_notify_once, init_notify_worker_once);

    pthread_mutex_lock(&g_cam_lock);
    int slot_idx = -1;
    CappuCamSlot* slot = resolve_cam_slot_locked(user, &slot_idx);
    if (!slot || !slot->notify_cb || !slot->user) {
        pthread_mutex_unlock(&g_cam_lock);
        return;
    }

    /* Keep shutter callback synchronous so SHUTTER precedes COMPRESSED_IMAGE. */
    if (msg_type == CAMERA_MSG_SHUTTER) {
        camera_notify_callback cb = slot->notify_cb;
        void* cb_user = slot->user;
        pthread_mutex_unlock(&g_cam_lock);
        cb(msg_type, ext1, ext2, cb_user);
        return;
    }

    if (msg_type != CAMERA_MSG_ERROR && (slot->enabled_msgs & msg_type) == 0) {
        pthread_mutex_unlock(&g_cam_lock);
        return;
    }

    /* Coalesce redundant back-to-back CAMERA_MSG_FOCUS_MOVE if ring is busy */
    if (g_notify_count >= kNotifyRingSize) {
        g_notify_head = (g_notify_head + 1) % kNotifyRingSize;
        --g_notify_count;
    }
    CappuNotifyEvent& ev = g_notify_ring[g_notify_tail];
    ev.slot_idx = slot_idx;
    ev.epoch = slot->open_epoch;
    ev.msg_type = msg_type;
    ev.ext1 = ext1;
    ev.ext2 = ext2;
    g_notify_tail = (g_notify_tail + 1) % kNotifyRingSize;
    ++g_notify_count;
    pthread_cond_signal(&g_notify_cv);
    pthread_mutex_unlock(&g_cam_lock);
}

static void shim_cam_data_cb(int32_t msg_type, const camera_memory_t* data,
                             unsigned int index, camera_frame_metadata_t* metadata, void* user) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = resolve_cam_slot_locked(user);
    camera_data_callback cb = slot ? slot->data_cb : nullptr;
    void* cb_user = slot ? slot->user : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (cb && cb_user) {
        cb(msg_type, data, index, metadata, cb_user);
    }
}

static void shim_cam_data_cb_timestamp(int64_t timestamp, int32_t msg_type,
                                       const camera_memory_t* data, unsigned int index,
                                       void* user) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = resolve_cam_slot_locked(user);
    camera_data_timestamp_callback cb = slot ? slot->data_cb_timestamp : nullptr;
    void* cb_user = slot ? slot->user : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (cb && cb_user) {
        cb(timestamp, msg_type, data, index, cb_user);
    }
}

static camera_memory_t* shim_cam_get_memory(int fd, size_t buf_size,
                                            unsigned int num_bufs, void* user) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = resolve_cam_slot_locked(user);
    camera_request_memory cb = slot ? slot->get_memory : nullptr;
    void* cb_user = slot ? slot->user : nullptr;
    pthread_mutex_unlock(&g_cam_lock);
    if (!cb || !cb_user) {
        __android_log_print(ANDROID_LOG_ERROR, "CappuCamShim",
                            "sGetMemory called with no active CameraDevice slot!");
        return nullptr;
    }
    return cb(fd, buf_size, num_bufs, cb_user);
}

static void shim_cam_set_callbacks(struct camera_device* dev,
                                   camera_notify_callback notify_cb,
                                   camera_data_callback data_cb,
                                   camera_data_timestamp_callback data_cb_timestamp,
                                   camera_request_memory get_memory,
                                   void* user) {
    pthread_mutex_lock(&g_cam_lock);
    CappuCamSlot* slot = find_slot_by_dev_locked(dev);
    if (slot) {
        slot->notify_cb = notify_cb;
        slot->data_cb = data_cb;
        slot->data_cb_timestamp = data_cb_timestamp;
        slot->get_memory = get_memory;
        slot->user = user;
        g_active_slot = slot;
        pthread_mutex_unlock(&g_cam_lock);
        __android_log_print(ANDROID_LOG_INFO, "CappuCamShim",
                            "Registered async-notify HAL1 callbacks for dev=%p user=%p", dev, user);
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
            g_cam_slots[i].enabled_msgs = 0;
            g_cam_slots[i].open_epoch = ++g_epoch_counter;
            while (g_inflight_slot == i) {
                pthread_cond_wait(&g_inflight_cv, &g_cam_lock);
            }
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
                        g_cam_slots[i].open_epoch = ++g_epoch_counter;
                        g_cam_slots[i].dev = cam;
                        g_cam_slots[i].orig_ops_ptr = cam->ops;
                        g_cam_slots[i].orig_ops = *(cam->ops);
                        g_cam_slots[i].wrapped_ops = *(cam->ops);
                        g_cam_slots[i].wrapped_ops.set_callbacks = shim_cam_set_callbacks;
                        g_cam_slots[i].wrapped_ops.set_preview_window = shim_cam_set_preview_window;
                        g_cam_slots[i].wrapped_ops.enable_msg_type = shim_cam_enable_msg_type;
                        g_cam_slots[i].wrapped_ops.disable_msg_type = shim_cam_disable_msg_type;
                        g_cam_slots[i].wrapped_ops.send_command = shim_cam_send_command;
                        g_cam_slots[i].wrapped_ops.stop_preview = shim_cam_stop_preview;
                        g_cam_slots[i].wrapped_ops.release = shim_cam_release;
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

static void* get_libui_sym(const char* sym) {
    void* p = dlsym(RTLD_NEXT, sym);
    if (!p) {
        static void* h = nullptr;
        if (!h) h = dlopen("libui.so", RTLD_NOW);
        if (h) p = dlsym(h, sym);
    }
    return p;
}

static void* get_libbinder_sym(const char* sym) {
    void* p = dlsym(RTLD_NEXT, sym);
    if (!p) {
        static void* h = nullptr;
        if (!h) h = dlopen("libbinder.so", RTLD_NOW);
        if (h) p = dlsym(h, sym);
    }
    return p;
}

void _ZN7android13GraphicBufferC1Ejjij(void* self, uint32_t w, uint32_t h, int32_t format, uint32_t usage) {
    using Fn = void (*)(void*, uint32_t, uint32_t, int32_t, uint32_t, std::string);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libui_sym(
            "_ZN7android13GraphicBufferC1EjjijNSt3__112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE"));
    }
    if (fn) {
        fn(self, w, h, format, usage, std::string("cappu"));
    }
}

void _ZN7android13GraphicBufferC2Ejjij(void* self, uint32_t w, uint32_t h, int32_t format, uint32_t usage) {
    _ZN7android13GraphicBufferC1Ejjij(self, w, h, format, usage);
}

void _ZN7android13GraphicBufferC1EjjijjP13native_handleb(
    void* self, uint32_t w, uint32_t h, int32_t format,
    uint32_t usage, uint32_t stride, native_handle_t* handle, bool keepOwnership) {
    using Fn = void (*)(void*, uint32_t, uint32_t, int32_t, uint32_t, uint32_t, uint32_t, native_handle_t*, bool);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libui_sym("_ZN7android13GraphicBufferC1EjjijjjP13native_handleb"));
    }
    if (fn) {
        fn(self, w, h, format, 1, usage, stride, handle, keepOwnership);
    }
}

android::status_t _ZN7android13GraphicBuffer4lockEjPPv(void* self, uint32_t usage, void** vaddr) {
    using Fn = android::status_t (*)(void*, uint32_t, void**, int32_t*, int32_t*);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libui_sym("_ZN7android13GraphicBuffer4lockEjPPvPiS3_"));
    }
    return fn ? fn(self, usage, vaddr, nullptr, nullptr) : -19;
}

android::status_t _ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPv(
    void* self, buffer_handle_t handle, uint32_t usage, const android::Rect& bounds, void** vaddr) {
    using Fn = android::status_t (*)(void*, buffer_handle_t, uint32_t, const android::Rect&, void**, int32_t*, int32_t*);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libui_sym(
            "_ZN7android19GraphicBufferMapper4lockEPK13native_handlejRKNS_4RectEPPvPiS9_"));
    }
    return fn ? fn(self, handle, usage, bounds, vaddr, nullptr, nullptr) : -19;
}

#if defined(__LP64__)
void _ZN7android14MemoryHeapBaseC1Eimjj(void* self, int fd, size_t size, uint32_t flags, uint32_t offset) {
    using Fn = void (*)(void*, int, size_t, uint32_t, off_t);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libbinder_sym("_ZN7android14MemoryHeapBaseC1Eimjl"));
    }
    if (fn) fn(self, fd, size, flags, static_cast<off_t>(offset));
}
#else
void _ZN7android14MemoryHeapBaseC1Eijjj(void* self, int fd, size_t size, uint32_t flags, uint32_t offset) {
    using Fn = void (*)(void*, int, size_t, uint32_t, off_t);
    static Fn fn = nullptr;
    if (!fn) {
        fn = reinterpret_cast<Fn>(get_libbinder_sym("_ZN7android14MemoryHeapBaseC1Eijjl"));
    }
    if (fn) fn(self, fd, size, flags, static_cast<off_t>(offset));
}
uint8_t __cxa_type_match(void*, void*, bool, void**) {
    return 0;
}
#endif

void _ZN7android5FenceD1Ev(void* self) {
    int* fd_ptr = reinterpret_cast<int*>(reinterpret_cast<char*>(self) + sizeof(int32_t));
    int fd = *fd_ptr;
    if (fd >= 0) {
        *fd_ptr = -1;
        if (&android_fdsan_get_owner_tag != nullptr && android_fdsan_close_with_tag != nullptr) {
            uint64_t tag = android_fdsan_get_owner_tag(fd);
            android_fdsan_close_with_tag(fd, tag);
        } else {
            close(fd);
        }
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


// Fast-fail GuiExtClient::assertStateLocked() when legacy GuiExtService is absent,
// preventing 5s+5s Binder getService("GuiExtService") stalls inside MtkOmxVdec::SetupMetaIonHandle.
int32_t _ZNK7android12GuiExtClient17assertStateLockedEv(const void*) {
    return -19; // -ENODEV (NO_INIT)
}


#if defined(__arm__) && !defined(__LP64__)
__attribute__((visibility("hidden"))) void __aeabi_unwind_cpp_pr0() {}
__attribute__((visibility("hidden"))) void __aeabi_unwind_cpp_pr1() {}
__attribute__((visibility("hidden"))) void __aeabi_unwind_cpp_pr2() {}
#endif

} // extern "C"
