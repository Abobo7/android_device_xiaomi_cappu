/*
 * Clean-room ABI compatibility shims for Xiaomi Mi Pad 3 (cappu) Android 7.0 blobs on Android 10.
 */
#include <android/log.h>
#include <dlfcn.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <string>
#include <ui/GraphicBuffer.h>
#include <ui/GraphicBufferMapper.h>
#include <ui/Rect.h>
#include <utils/RefBase.h>
#include <utils/String8.h>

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

extern "C" {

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
