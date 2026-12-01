#if defined(__LP64__)
#define LIB_DIR "/vendor/lib64"
#else
#define LIB_DIR "/vendor/lib"
#endif
extern void* dlopen(const char*, int);
extern void* dlsym(void*, const char*);
extern int __android_log_print(int prio, const char* tag, const char* fmt, ...);
typedef void* EGLDisplay;
typedef void* EGLConfig;
typedef unsigned int EGLBoolean;
typedef int EGLint;
#define EGL_SURFACE_TYPE 0x3033
#define EGL_PBUFFER_BIT 0x0001
#define EGL_SAMPLE_BUFFERS 0x3032
#define EGL_SAMPLES 0x3031
#define EGL_NONE 0x3038
#define RTLD_NOW 2
#define RTLD_GLOBAL 0x00100
#define RTLD_LOCAL 0
__attribute__((visibility("hidden"))) void* g_egl_tbl[33];
static void* g_real_handle = 0;
static const char* const g_names[] = {
    "eglBindAPI",
    "eglBindTexImage",
    "eglChooseConfig",
    "eglCopyBuffers",
    "eglCreateContext",
    "eglCreatePbufferFromClientBuffer",
    "eglCreatePbufferSurface",
    "eglCreatePixmapSurface",
    "eglCreateWindowSurface",
    "eglDestroyContext",
    "eglDestroySurface",
    "eglGetConfigAttrib",
    "eglGetConfigs",
    "eglGetCurrentContext",
    "eglGetCurrentDisplay",
    "eglGetCurrentSurface",
    "eglGetDisplay",
    "eglGetError",
    "eglInitialize",
    "eglMakeCurrent",
    "eglQueryAPI",
    "eglQueryContext",
    "eglQueryString",
    "eglQuerySurface",
    "eglReleaseTexImage",
    "eglReleaseThread",
    "eglSurfaceAttrib",
    "eglSwapBuffers",
    "eglSwapInterval",
    "eglTerminate",
    "eglWaitClient",
    "eglWaitGL",
    "eglWaitNative",
};
__attribute__((constructor)) static void init_table(void) {
    dlopen(LIB_DIR "/libshim_cappu.so", RTLD_NOW | RTLD_GLOBAL);
    g_real_handle = dlopen(LIB_DIR "/egl/libEGL_mtk.so", RTLD_NOW | RTLD_LOCAL);
    if (!g_real_handle) return;
    for (int i = 0; i < 33; i++) {
        g_egl_tbl[i] = dlsym(g_real_handle, g_names[i]);
    }
}
#if defined(__aarch64__)
__asm__(
    ".globl eglBindAPI\n\t.type eglBindAPI, %function\neglBindAPI:\n\tadrp x16, g_egl_tbl+0\n\tldr x16, [x16, :lo12:g_egl_tbl+0]\n\tbr x16\n"
    ".globl eglBindTexImage\n\t.type eglBindTexImage, %function\neglBindTexImage:\n\tadrp x16, g_egl_tbl+8\n\tldr x16, [x16, :lo12:g_egl_tbl+8]\n\tbr x16\n"
    ".globl eglCopyBuffers\n\t.type eglCopyBuffers, %function\neglCopyBuffers:\n\tadrp x16, g_egl_tbl+24\n\tldr x16, [x16, :lo12:g_egl_tbl+24]\n\tbr x16\n"
    ".globl eglCreateContext\n\t.type eglCreateContext, %function\neglCreateContext:\n\tadrp x16, g_egl_tbl+32\n\tldr x16, [x16, :lo12:g_egl_tbl+32]\n\tbr x16\n"
    ".globl eglCreatePbufferFromClientBuffer\n\t.type eglCreatePbufferFromClientBuffer, %function\neglCreatePbufferFromClientBuffer:\n\tadrp x16, g_egl_tbl+40\n\tldr x16, [x16, :lo12:g_egl_tbl+40]\n\tbr x16\n"
    ".globl eglCreatePbufferSurface\n\t.type eglCreatePbufferSurface, %function\neglCreatePbufferSurface:\n\tadrp x16, g_egl_tbl+48\n\tldr x16, [x16, :lo12:g_egl_tbl+48]\n\tbr x16\n"
    ".globl eglCreatePixmapSurface\n\t.type eglCreatePixmapSurface, %function\neglCreatePixmapSurface:\n\tadrp x16, g_egl_tbl+56\n\tldr x16, [x16, :lo12:g_egl_tbl+56]\n\tbr x16\n"
    ".globl eglCreateWindowSurface\n\t.type eglCreateWindowSurface, %function\neglCreateWindowSurface:\n\tadrp x16, g_egl_tbl+64\n\tldr x16, [x16, :lo12:g_egl_tbl+64]\n\tbr x16\n"
    ".globl eglDestroyContext\n\t.type eglDestroyContext, %function\neglDestroyContext:\n\tadrp x16, g_egl_tbl+72\n\tldr x16, [x16, :lo12:g_egl_tbl+72]\n\tbr x16\n"
    ".globl eglDestroySurface\n\t.type eglDestroySurface, %function\neglDestroySurface:\n\tadrp x16, g_egl_tbl+80\n\tldr x16, [x16, :lo12:g_egl_tbl+80]\n\tbr x16\n"
    ".globl eglGetConfigAttrib\n\t.type eglGetConfigAttrib, %function\neglGetConfigAttrib:\n\tadrp x16, g_egl_tbl+88\n\tldr x16, [x16, :lo12:g_egl_tbl+88]\n\tbr x16\n"
    ".globl eglGetConfigs\n\t.type eglGetConfigs, %function\neglGetConfigs:\n\tadrp x16, g_egl_tbl+96\n\tldr x16, [x16, :lo12:g_egl_tbl+96]\n\tbr x16\n"
    ".globl eglGetCurrentContext\n\t.type eglGetCurrentContext, %function\neglGetCurrentContext:\n\tadrp x16, g_egl_tbl+104\n\tldr x16, [x16, :lo12:g_egl_tbl+104]\n\tbr x16\n"
    ".globl eglGetCurrentDisplay\n\t.type eglGetCurrentDisplay, %function\neglGetCurrentDisplay:\n\tadrp x16, g_egl_tbl+112\n\tldr x16, [x16, :lo12:g_egl_tbl+112]\n\tbr x16\n"
    ".globl eglGetCurrentSurface\n\t.type eglGetCurrentSurface, %function\neglGetCurrentSurface:\n\tadrp x16, g_egl_tbl+120\n\tldr x16, [x16, :lo12:g_egl_tbl+120]\n\tbr x16\n"
    ".globl eglGetDisplay\n\t.type eglGetDisplay, %function\neglGetDisplay:\n\tadrp x16, g_egl_tbl+128\n\tldr x16, [x16, :lo12:g_egl_tbl+128]\n\tbr x16\n"
    ".globl eglGetError\n\t.type eglGetError, %function\neglGetError:\n\tadrp x16, g_egl_tbl+136\n\tldr x16, [x16, :lo12:g_egl_tbl+136]\n\tbr x16\n"
    ".globl eglInitialize\n\t.type eglInitialize, %function\neglInitialize:\n\tadrp x16, g_egl_tbl+144\n\tldr x16, [x16, :lo12:g_egl_tbl+144]\n\tbr x16\n"
    ".globl eglMakeCurrent\n\t.type eglMakeCurrent, %function\neglMakeCurrent:\n\tadrp x16, g_egl_tbl+152\n\tldr x16, [x16, :lo12:g_egl_tbl+152]\n\tbr x16\n"
    ".globl eglQueryAPI\n\t.type eglQueryAPI, %function\neglQueryAPI:\n\tadrp x16, g_egl_tbl+160\n\tldr x16, [x16, :lo12:g_egl_tbl+160]\n\tbr x16\n"
    ".globl eglQueryContext\n\t.type eglQueryContext, %function\neglQueryContext:\n\tadrp x16, g_egl_tbl+168\n\tldr x16, [x16, :lo12:g_egl_tbl+168]\n\tbr x16\n"
    ".globl eglQueryString\n\t.type eglQueryString, %function\neglQueryString:\n\tadrp x16, g_egl_tbl+176\n\tldr x16, [x16, :lo12:g_egl_tbl+176]\n\tbr x16\n"
    ".globl eglQuerySurface\n\t.type eglQuerySurface, %function\neglQuerySurface:\n\tadrp x16, g_egl_tbl+184\n\tldr x16, [x16, :lo12:g_egl_tbl+184]\n\tbr x16\n"
    ".globl eglReleaseTexImage\n\t.type eglReleaseTexImage, %function\neglReleaseTexImage:\n\tadrp x16, g_egl_tbl+192\n\tldr x16, [x16, :lo12:g_egl_tbl+192]\n\tbr x16\n"
    ".globl eglReleaseThread\n\t.type eglReleaseThread, %function\neglReleaseThread:\n\tadrp x16, g_egl_tbl+200\n\tldr x16, [x16, :lo12:g_egl_tbl+200]\n\tbr x16\n"
    ".globl eglSurfaceAttrib\n\t.type eglSurfaceAttrib, %function\neglSurfaceAttrib:\n\tadrp x16, g_egl_tbl+208\n\tldr x16, [x16, :lo12:g_egl_tbl+208]\n\tbr x16\n"
    ".globl eglSwapBuffers\n\t.type eglSwapBuffers, %function\neglSwapBuffers:\n\tadrp x16, g_egl_tbl+216\n\tldr x16, [x16, :lo12:g_egl_tbl+216]\n\tbr x16\n"
    ".globl eglSwapInterval\n\t.type eglSwapInterval, %function\neglSwapInterval:\n\tadrp x16, g_egl_tbl+224\n\tldr x16, [x16, :lo12:g_egl_tbl+224]\n\tbr x16\n"
    ".globl eglTerminate\n\t.type eglTerminate, %function\neglTerminate:\n\tadrp x16, g_egl_tbl+232\n\tldr x16, [x16, :lo12:g_egl_tbl+232]\n\tbr x16\n"
    ".globl eglWaitClient\n\t.type eglWaitClient, %function\neglWaitClient:\n\tadrp x16, g_egl_tbl+240\n\tldr x16, [x16, :lo12:g_egl_tbl+240]\n\tbr x16\n"
    ".globl eglWaitGL\n\t.type eglWaitGL, %function\neglWaitGL:\n\tadrp x16, g_egl_tbl+248\n\tldr x16, [x16, :lo12:g_egl_tbl+248]\n\tbr x16\n"
    ".globl eglWaitNative\n\t.type eglWaitNative, %function\neglWaitNative:\n\tadrp x16, g_egl_tbl+256\n\tldr x16, [x16, :lo12:g_egl_tbl+256]\n\tbr x16\n"
);
#elif defined(__arm__)
__asm__(
    ".arm\n"
    ".globl eglBindAPI\n\t.type eglBindAPI, %function\neglBindAPI:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #0]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglBindTexImage\n\t.type eglBindTexImage, %function\neglBindTexImage:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #4]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCopyBuffers\n\t.type eglCopyBuffers, %function\neglCopyBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #12]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCreateContext\n\t.type eglCreateContext, %function\neglCreateContext:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #16]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCreatePbufferFromClientBuffer\n\t.type eglCreatePbufferFromClientBuffer, %function\neglCreatePbufferFromClientBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #20]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCreatePbufferSurface\n\t.type eglCreatePbufferSurface, %function\neglCreatePbufferSurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #24]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCreatePixmapSurface\n\t.type eglCreatePixmapSurface, %function\neglCreatePixmapSurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #28]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglCreateWindowSurface\n\t.type eglCreateWindowSurface, %function\neglCreateWindowSurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #32]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglDestroyContext\n\t.type eglDestroyContext, %function\neglDestroyContext:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #36]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglDestroySurface\n\t.type eglDestroySurface, %function\neglDestroySurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #40]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetConfigAttrib\n\t.type eglGetConfigAttrib, %function\neglGetConfigAttrib:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #44]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetConfigs\n\t.type eglGetConfigs, %function\neglGetConfigs:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #48]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetCurrentContext\n\t.type eglGetCurrentContext, %function\neglGetCurrentContext:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #52]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetCurrentDisplay\n\t.type eglGetCurrentDisplay, %function\neglGetCurrentDisplay:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #56]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetCurrentSurface\n\t.type eglGetCurrentSurface, %function\neglGetCurrentSurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #60]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetDisplay\n\t.type eglGetDisplay, %function\neglGetDisplay:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #64]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglGetError\n\t.type eglGetError, %function\neglGetError:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #68]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglInitialize\n\t.type eglInitialize, %function\neglInitialize:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #72]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglMakeCurrent\n\t.type eglMakeCurrent, %function\neglMakeCurrent:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #76]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglQueryAPI\n\t.type eglQueryAPI, %function\neglQueryAPI:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #80]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglQueryContext\n\t.type eglQueryContext, %function\neglQueryContext:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #84]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglQueryString\n\t.type eglQueryString, %function\neglQueryString:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #88]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglQuerySurface\n\t.type eglQuerySurface, %function\neglQuerySurface:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #92]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglReleaseTexImage\n\t.type eglReleaseTexImage, %function\neglReleaseTexImage:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #96]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglReleaseThread\n\t.type eglReleaseThread, %function\neglReleaseThread:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #100]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglSurfaceAttrib\n\t.type eglSurfaceAttrib, %function\neglSurfaceAttrib:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #104]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglSwapBuffers\n\t.type eglSwapBuffers, %function\neglSwapBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #108]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglSwapInterval\n\t.type eglSwapInterval, %function\neglSwapInterval:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #112]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglTerminate\n\t.type eglTerminate, %function\neglTerminate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #116]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglWaitClient\n\t.type eglWaitClient, %function\neglWaitClient:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #120]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglWaitGL\n\t.type eglWaitGL, %function\neglWaitGL:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #124]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
    ".globl eglWaitNative\n\t.type eglWaitNative, %function\neglWaitNative:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #128]\n\tbx ip\n1:\t.word g_egl_tbl - (0b + 8)\n"
);
#endif

static int str_eq(const char* a, const char* b) {
    while (*a && *b) { if (*a != *b) return 0; a++; b++; }
    return *a == *b;
}

void* eglGetProcAddress(const char* procname) {
    static void* (*real_gpa)(const char*) = 0;
    static void* gles2_wrap = 0;
    if (!real_gpa && g_real_handle) real_gpa = dlsym(g_real_handle, "eglGetProcAddress");
    if (procname) {
        int intercept = 0;
        if (procname[0] == 'g' && procname[1] == 'l' && procname[2] == 'T' &&
            procname[3] == 'e' && procname[4] == 'x' && procname[5] == 'P') {
            intercept = 1;
        } else if (str_eq(procname, "glEGLImageTargetTexture2DOES") ||
                   str_eq(procname, "glTexSubImage2D") ||
                   str_eq(procname, "glBindTexture") ||
                   str_eq(procname, "glTexImage2D") ||
                   str_eq(procname, "glTexStorage2D")) {
            intercept = 1;
        }
        if (intercept) {
            if (!gles2_wrap) gles2_wrap = dlopen(LIB_DIR "/egl/libGLESv2_mt8173.so", RTLD_NOW | RTLD_LOCAL);
            if (gles2_wrap) {
                void* p = dlsym(gles2_wrap, procname);
                if (p) return p;
            }
        }
    }
    return real_gpa ? real_gpa(procname) : 0;
}

/*
 * PowerVR Rogue GX6250 (libEGL_mtk.so / libIMGegl.so) exposes 2x/4x/8x MSAA
 * only on EGL_WINDOW_BIT configs (surf=0x404), while EGL_PBUFFER_BIT configs
 * (surf=0x405) are single-sample (EGL_SAMPLES=0). Engines such as Flutter
 * Impeller OpenGLES query 4x MSAA on EGL_WINDOW_BIT (which succeeds) and then
 * reuse the same descriptor with EGL_PBUFFER_BIT without resetting MSAA,
 * causing eglChooseConfig to return 0 configs and crashing on null deref.
 * When an EGL_PBUFFER_BIT request with MSAA returns 0 configs, transparently
 * retry with EGL_SAMPLE_BUFFERS / EGL_SAMPLES stripped.
 */
__attribute__((visibility("default")))
EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint* attrib_list,
                           EGLConfig* configs, EGLint config_size,
                           EGLint* num_config) {
    typedef EGLBoolean (*pfn_eglChooseConfig)(EGLDisplay, const EGLint*, EGLConfig*, EGLint, EGLint*);
    pfn_eglChooseConfig real_choose = (pfn_eglChooseConfig)g_egl_tbl[2];
    if (!real_choose) return 0;

    EGLBoolean ret = real_choose(dpy, attrib_list, configs, config_size, num_config);
    if (ret && num_config && *num_config > 0) {
        return ret;
    }
    if (!attrib_list || !num_config) {
        return ret;
    }

    int wants_pbuffer = 0;
    int wants_msaa = 0;
    int count = 0;
    while (count < 120 && attrib_list[count] != EGL_NONE) {
        EGLint k = attrib_list[count];
        EGLint v = attrib_list[count + 1];
        if (k == EGL_SURFACE_TYPE && (v & EGL_PBUFFER_BIT)) {
            wants_pbuffer = 1;
        } else if ((k == EGL_SAMPLE_BUFFERS || k == EGL_SAMPLES) && v > 0) {
            wants_msaa = 1;
        }
        count += 2;
    }

    if (!wants_pbuffer || !wants_msaa || attrib_list[count] != EGL_NONE) {
        return ret;
    }

    EGLint stripped[128];
    int out = 0;
    for (int i = 0; i < count; i += 2) {
        EGLint k = attrib_list[i];
        if (k == EGL_SAMPLE_BUFFERS || k == EGL_SAMPLES) {
            continue;
        }
        stripped[out++] = k;
        stripped[out++] = attrib_list[i + 1];
    }
    stripped[out] = EGL_NONE;

    ret = real_choose(dpy, stripped, configs, config_size, num_config);
    if (ret && *num_config > 0) {
        static volatile int s_logged = 0;
        if (!__atomic_exchange_n(&s_logged, 1, __ATOMIC_RELAXED)) {
            __android_log_print(4, "EGLWrapperCappu",
                "Fallback matched %d single-sample EGL_PBUFFER_BIT config(s) for MSAA offscreen query",
                (int)(*num_config));
        }
    }
    return ret;
}
