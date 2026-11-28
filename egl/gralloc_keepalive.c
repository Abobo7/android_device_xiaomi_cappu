extern void* dlopen(const char*, int);
extern void* dlsym(void*, const char*);
extern int __android_log_print(int, const char*, const char*, ...);

struct hw_module_t;
struct hw_device_t;

typedef struct hw_module_methods_t {
    int (*open)(const struct hw_module_t* module, const char* id, struct hw_device_t** device);
} hw_module_methods_t;

typedef struct hw_module_t {
    unsigned int tag;
    unsigned short module_api_version;
    unsigned short hal_api_version;
    const char* id;
    const char* name;
    const char* author;
    hw_module_methods_t* methods;
    void* dso;
    unsigned long reserved[32 - 7];
} hw_module_t;

typedef struct hw_device_t {
    unsigned int tag;
    unsigned int version;
    hw_module_t* module;
    unsigned long reserved[12];
    int (*close)(struct hw_device_t* device);
} hw_device_t;

typedef struct alloc_device_t {
    hw_device_t common;
    int (*alloc)(struct alloc_device_t* dev, int w, int h, int format, int usage,
                 const void** handle, int* stride);
    int (*free)(struct alloc_device_t* dev, const void* handle);
} alloc_device_t;

static int (*g_real_open)(const hw_module_t*, const char*, hw_device_t**) = 0;
static hw_module_methods_t g_wrapped_methods;

static int wrapped_gralloc_open(const hw_module_t* module, const char* id, hw_device_t** device) {
    int ret = g_real_open(module, id, device);
    if (ret == 0 && device && *device && id && id[0] == 'g' && id[1] == 'p' && id[2] == 'u') {
        alloc_device_t* adev = (alloc_device_t*)(*device);
        const void* anchor = 0;
        int stride = 0;
        int ar = adev->alloc(adev, 16, 16, 1 /* RGBA_8888 */, 0x0b00, &anchor, &stride);
        __android_log_print(4, "GrallocKeepAlive", "Anchored PowerVR subchannel pipe: ret=%d handle=%p stride=%d", ar, anchor, stride);
    }
    return ret;
}

int hw_get_module(const char* id, const hw_module_t** module) {
    static int (*real_hgm)(const char*, const hw_module_t**) = 0;
    if (!real_hgm) {
        void* h = dlopen("libhardware.so", 2 /* RTLD_NOW */);
        if (h) real_hgm = dlsym(h, "hw_get_module");
    }
    if (!real_hgm) return -22;
    int ret = real_hgm(id, module);
    if (ret == 0 && id && id[0] == 'g' && id[1] == 'r' && id[2] == 'a' && module && *module && (*module)->methods) {
        if ((*module)->methods->open != wrapped_gralloc_open) {
            g_real_open = (*module)->methods->open;
            g_wrapped_methods = *((*module)->methods);
            g_wrapped_methods.open = wrapped_gralloc_open;
            ((hw_module_t*)(*module))->methods = &g_wrapped_methods;
        }
    }
    return ret;
}
