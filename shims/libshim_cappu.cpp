/*
 * Clean-room ABI compatibility shims for Xiaomi Mi Pad 3 (cappu) Android 7.0 blobs on Android 10.
 * Verified via ELF dynsym analysis of V10.2.1.0.NCICNXM:
 *   1. libsrv_um.so (PowerVR DDK 1.7@4167538) references android::CallStack symbols moved out of libutils.so.
 *   2. libGLESv1_CM_mtk.so & libGLESv2_mtk.so reference TQMCleanUpBufferQueue.
 */
#include <stdint.h>

namespace android {

class String8 {
public:
    String8();
    explicit String8(const char* o);
};

class CallStack {
public:
    CallStack();
    CallStack(const char* logtag, int32_t ignoreDepth);
    ~CallStack();
    void update(int32_t ignoreDepth, int32_t maxDepth);
    String8 toString(const char* prefix) const;
};

CallStack::CallStack() {}
CallStack::CallStack(const char* /*logtag*/, int32_t /*ignoreDepth*/) {}
CallStack::~CallStack() {}
void CallStack::update(int32_t /*ignoreDepth*/, int32_t /*maxDepth*/) {}
String8 CallStack::toString(const char* /*prefix*/) const {
    return String8("");
}

} // namespace android

extern "C" {
void __attribute__((weak)) TQMCleanUpBufferQueue(void) {}
}
