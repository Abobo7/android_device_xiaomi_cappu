#if defined(__LP64__)
#define LIB_DIR "/vendor/lib64"
#else
#define LIB_DIR "/vendor/lib"
#endif
extern void* dlopen(const char*, int);
extern void* dlsym(void*, const char*);
#define RTLD_NOW 2
#define RTLD_GLOBAL 0x00100
#define RTLD_LOCAL 0
__attribute__((visibility("hidden"))) void* g_gles1_tbl[145];
static void* g_real_handle = 0;
static const char* const g_names[] = {
    "glActiveTexture",
    "glAlphaFunc",
    "glAlphaFuncx",
    "glBindBuffer",
    "glBindTexture",
    "glBlendFunc",
    "glBufferData",
    "glBufferSubData",
    "glClear",
    "glClearColor",
    "glClearColorx",
    "glClearDepthf",
    "glClearDepthx",
    "glClearStencil",
    "glClientActiveTexture",
    "glClipPlanef",
    "glClipPlanex",
    "glColor4f",
    "glColor4ub",
    "glColor4x",
    "glColorMask",
    "glColorPointer",
    "glCompressedTexImage2D",
    "glCompressedTexSubImage2D",
    "glCopyTexImage2D",
    "glCopyTexSubImage2D",
    "glCullFace",
    "glDeleteBuffers",
    "glDeleteTextures",
    "glDepthFunc",
    "glDepthMask",
    "glDepthRangef",
    "glDepthRangex",
    "glDisable",
    "glDisableClientState",
    "glDrawArrays",
    "glDrawElements",
    "glEnable",
    "glEnableClientState",
    "glFinish",
    "glFlush",
    "glFogf",
    "glFogfv",
    "glFogx",
    "glFogxv",
    "glFrontFace",
    "glFrustumf",
    "glFrustumx",
    "glGenBuffers",
    "glGenTextures",
    "glGetBooleanv",
    "glGetBufferParameteriv",
    "glGetClipPlanef",
    "glGetClipPlanex",
    "glGetError",
    "glGetFixedv",
    "glGetFloatv",
    "glGetIntegerv",
    "glGetLightfv",
    "glGetLightxv",
    "glGetMaterialfv",
    "glGetMaterialxv",
    "glGetPointerv",
    "glGetString",
    "glGetTexEnvfv",
    "glGetTexEnviv",
    "glGetTexEnvxv",
    "glGetTexParameterfv",
    "glGetTexParameteriv",
    "glGetTexParameterxv",
    "glHint",
    "glIsBuffer",
    "glIsEnabled",
    "glIsTexture",
    "glLightModelf",
    "glLightModelfv",
    "glLightModelx",
    "glLightModelxv",
    "glLightf",
    "glLightfv",
    "glLightx",
    "glLightxv",
    "glLineWidth",
    "glLineWidthx",
    "glLoadIdentity",
    "glLoadMatrixf",
    "glLoadMatrixx",
    "glLogicOp",
    "glMaterialf",
    "glMaterialfv",
    "glMaterialx",
    "glMaterialxv",
    "glMatrixMode",
    "glMultMatrixf",
    "glMultMatrixx",
    "glMultiTexCoord4f",
    "glMultiTexCoord4x",
    "glNormal3f",
    "glNormal3x",
    "glNormalPointer",
    "glOrthof",
    "glOrthox",
    "glPixelStorei",
    "glPointParameterf",
    "glPointParameterfv",
    "glPointParameterx",
    "glPointParameterxv",
    "glPointSize",
    "glPointSizePointerOES",
    "glPointSizex",
    "glPolygonOffset",
    "glPolygonOffsetx",
    "glPopMatrix",
    "glPushMatrix",
    "glReadPixels",
    "glRotatef",
    "glRotatex",
    "glSampleCoverage",
    "glSampleCoveragex",
    "glScalef",
    "glScalex",
    "glScissor",
    "glShadeModel",
    "glStencilFunc",
    "glStencilMask",
    "glStencilOp",
    "glTexCoordPointer",
    "glTexEnvf",
    "glTexEnvfv",
    "glTexEnvi",
    "glTexEnviv",
    "glTexEnvx",
    "glTexEnvxv",
    "glTexImage2D",
    "glTexParameterf",
    "glTexParameterfv",
    "glTexParameteri",
    "glTexParameteriv",
    "glTexParameterx",
    "glTexParameterxv",
    "glTexSubImage2D",
    "glTranslatef",
    "glTranslatex",
    "glVertexPointer",
    "glViewport",
};
__attribute__((constructor)) static void init_table(void) {
    dlopen(LIB_DIR "/libshim_cappu.so", RTLD_NOW | RTLD_GLOBAL);
    g_real_handle = dlopen(LIB_DIR "/egl/libGLESv1_CM_mtk.so", RTLD_NOW | RTLD_LOCAL);
    if (!g_real_handle) return;
    for (int i = 0; i < 145; i++) {
        g_gles1_tbl[i] = dlsym(g_real_handle, g_names[i]);
    }
}
#if defined(__aarch64__)
__asm__(
    ".globl glActiveTexture\n\t.type glActiveTexture, %function\nglActiveTexture:\n\tadrp x16, g_gles1_tbl+0\n\tldr x16, [x16, :lo12:g_gles1_tbl+0]\n\tbr x16\n"
    ".globl glAlphaFunc\n\t.type glAlphaFunc, %function\nglAlphaFunc:\n\tadrp x16, g_gles1_tbl+8\n\tldr x16, [x16, :lo12:g_gles1_tbl+8]\n\tbr x16\n"
    ".globl glAlphaFuncx\n\t.type glAlphaFuncx, %function\nglAlphaFuncx:\n\tadrp x16, g_gles1_tbl+16\n\tldr x16, [x16, :lo12:g_gles1_tbl+16]\n\tbr x16\n"
    ".globl glBindBuffer\n\t.type glBindBuffer, %function\nglBindBuffer:\n\tadrp x16, g_gles1_tbl+24\n\tldr x16, [x16, :lo12:g_gles1_tbl+24]\n\tbr x16\n"
    ".globl glBindTexture\n\t.type glBindTexture, %function\nglBindTexture:\n\tadrp x16, g_gles1_tbl+32\n\tldr x16, [x16, :lo12:g_gles1_tbl+32]\n\tbr x16\n"
    ".globl glBlendFunc\n\t.type glBlendFunc, %function\nglBlendFunc:\n\tadrp x16, g_gles1_tbl+40\n\tldr x16, [x16, :lo12:g_gles1_tbl+40]\n\tbr x16\n"
    ".globl glBufferData\n\t.type glBufferData, %function\nglBufferData:\n\tadrp x16, g_gles1_tbl+48\n\tldr x16, [x16, :lo12:g_gles1_tbl+48]\n\tbr x16\n"
    ".globl glBufferSubData\n\t.type glBufferSubData, %function\nglBufferSubData:\n\tadrp x16, g_gles1_tbl+56\n\tldr x16, [x16, :lo12:g_gles1_tbl+56]\n\tbr x16\n"
    ".globl glClear\n\t.type glClear, %function\nglClear:\n\tadrp x16, g_gles1_tbl+64\n\tldr x16, [x16, :lo12:g_gles1_tbl+64]\n\tbr x16\n"
    ".globl glClearColor\n\t.type glClearColor, %function\nglClearColor:\n\tadrp x16, g_gles1_tbl+72\n\tldr x16, [x16, :lo12:g_gles1_tbl+72]\n\tbr x16\n"
    ".globl glClearColorx\n\t.type glClearColorx, %function\nglClearColorx:\n\tadrp x16, g_gles1_tbl+80\n\tldr x16, [x16, :lo12:g_gles1_tbl+80]\n\tbr x16\n"
    ".globl glClearDepthf\n\t.type glClearDepthf, %function\nglClearDepthf:\n\tadrp x16, g_gles1_tbl+88\n\tldr x16, [x16, :lo12:g_gles1_tbl+88]\n\tbr x16\n"
    ".globl glClearDepthx\n\t.type glClearDepthx, %function\nglClearDepthx:\n\tadrp x16, g_gles1_tbl+96\n\tldr x16, [x16, :lo12:g_gles1_tbl+96]\n\tbr x16\n"
    ".globl glClearStencil\n\t.type glClearStencil, %function\nglClearStencil:\n\tadrp x16, g_gles1_tbl+104\n\tldr x16, [x16, :lo12:g_gles1_tbl+104]\n\tbr x16\n"
    ".globl glClientActiveTexture\n\t.type glClientActiveTexture, %function\nglClientActiveTexture:\n\tadrp x16, g_gles1_tbl+112\n\tldr x16, [x16, :lo12:g_gles1_tbl+112]\n\tbr x16\n"
    ".globl glClipPlanef\n\t.type glClipPlanef, %function\nglClipPlanef:\n\tadrp x16, g_gles1_tbl+120\n\tldr x16, [x16, :lo12:g_gles1_tbl+120]\n\tbr x16\n"
    ".globl glClipPlanex\n\t.type glClipPlanex, %function\nglClipPlanex:\n\tadrp x16, g_gles1_tbl+128\n\tldr x16, [x16, :lo12:g_gles1_tbl+128]\n\tbr x16\n"
    ".globl glColor4f\n\t.type glColor4f, %function\nglColor4f:\n\tadrp x16, g_gles1_tbl+136\n\tldr x16, [x16, :lo12:g_gles1_tbl+136]\n\tbr x16\n"
    ".globl glColor4ub\n\t.type glColor4ub, %function\nglColor4ub:\n\tadrp x16, g_gles1_tbl+144\n\tldr x16, [x16, :lo12:g_gles1_tbl+144]\n\tbr x16\n"
    ".globl glColor4x\n\t.type glColor4x, %function\nglColor4x:\n\tadrp x16, g_gles1_tbl+152\n\tldr x16, [x16, :lo12:g_gles1_tbl+152]\n\tbr x16\n"
    ".globl glColorMask\n\t.type glColorMask, %function\nglColorMask:\n\tadrp x16, g_gles1_tbl+160\n\tldr x16, [x16, :lo12:g_gles1_tbl+160]\n\tbr x16\n"
    ".globl glColorPointer\n\t.type glColorPointer, %function\nglColorPointer:\n\tadrp x16, g_gles1_tbl+168\n\tldr x16, [x16, :lo12:g_gles1_tbl+168]\n\tbr x16\n"
    ".globl glCompressedTexImage2D\n\t.type glCompressedTexImage2D, %function\nglCompressedTexImage2D:\n\tadrp x16, g_gles1_tbl+176\n\tldr x16, [x16, :lo12:g_gles1_tbl+176]\n\tbr x16\n"
    ".globl glCompressedTexSubImage2D\n\t.type glCompressedTexSubImage2D, %function\nglCompressedTexSubImage2D:\n\tadrp x16, g_gles1_tbl+184\n\tldr x16, [x16, :lo12:g_gles1_tbl+184]\n\tbr x16\n"
    ".globl glCopyTexImage2D\n\t.type glCopyTexImage2D, %function\nglCopyTexImage2D:\n\tadrp x16, g_gles1_tbl+192\n\tldr x16, [x16, :lo12:g_gles1_tbl+192]\n\tbr x16\n"
    ".globl glCopyTexSubImage2D\n\t.type glCopyTexSubImage2D, %function\nglCopyTexSubImage2D:\n\tadrp x16, g_gles1_tbl+200\n\tldr x16, [x16, :lo12:g_gles1_tbl+200]\n\tbr x16\n"
    ".globl glCullFace\n\t.type glCullFace, %function\nglCullFace:\n\tadrp x16, g_gles1_tbl+208\n\tldr x16, [x16, :lo12:g_gles1_tbl+208]\n\tbr x16\n"
    ".globl glDeleteBuffers\n\t.type glDeleteBuffers, %function\nglDeleteBuffers:\n\tadrp x16, g_gles1_tbl+216\n\tldr x16, [x16, :lo12:g_gles1_tbl+216]\n\tbr x16\n"
    ".globl glDeleteTextures\n\t.type glDeleteTextures, %function\nglDeleteTextures:\n\tadrp x16, g_gles1_tbl+224\n\tldr x16, [x16, :lo12:g_gles1_tbl+224]\n\tbr x16\n"
    ".globl glDepthFunc\n\t.type glDepthFunc, %function\nglDepthFunc:\n\tadrp x16, g_gles1_tbl+232\n\tldr x16, [x16, :lo12:g_gles1_tbl+232]\n\tbr x16\n"
    ".globl glDepthMask\n\t.type glDepthMask, %function\nglDepthMask:\n\tadrp x16, g_gles1_tbl+240\n\tldr x16, [x16, :lo12:g_gles1_tbl+240]\n\tbr x16\n"
    ".globl glDepthRangef\n\t.type glDepthRangef, %function\nglDepthRangef:\n\tadrp x16, g_gles1_tbl+248\n\tldr x16, [x16, :lo12:g_gles1_tbl+248]\n\tbr x16\n"
    ".globl glDepthRangex\n\t.type glDepthRangex, %function\nglDepthRangex:\n\tadrp x16, g_gles1_tbl+256\n\tldr x16, [x16, :lo12:g_gles1_tbl+256]\n\tbr x16\n"
    ".globl glDisable\n\t.type glDisable, %function\nglDisable:\n\tadrp x16, g_gles1_tbl+264\n\tldr x16, [x16, :lo12:g_gles1_tbl+264]\n\tbr x16\n"
    ".globl glDisableClientState\n\t.type glDisableClientState, %function\nglDisableClientState:\n\tadrp x16, g_gles1_tbl+272\n\tldr x16, [x16, :lo12:g_gles1_tbl+272]\n\tbr x16\n"
    ".globl glDrawArrays\n\t.type glDrawArrays, %function\nglDrawArrays:\n\tadrp x16, g_gles1_tbl+280\n\tldr x16, [x16, :lo12:g_gles1_tbl+280]\n\tbr x16\n"
    ".globl glDrawElements\n\t.type glDrawElements, %function\nglDrawElements:\n\tadrp x16, g_gles1_tbl+288\n\tldr x16, [x16, :lo12:g_gles1_tbl+288]\n\tbr x16\n"
    ".globl glEnable\n\t.type glEnable, %function\nglEnable:\n\tadrp x16, g_gles1_tbl+296\n\tldr x16, [x16, :lo12:g_gles1_tbl+296]\n\tbr x16\n"
    ".globl glEnableClientState\n\t.type glEnableClientState, %function\nglEnableClientState:\n\tadrp x16, g_gles1_tbl+304\n\tldr x16, [x16, :lo12:g_gles1_tbl+304]\n\tbr x16\n"
    ".globl glFinish\n\t.type glFinish, %function\nglFinish:\n\tadrp x16, g_gles1_tbl+312\n\tldr x16, [x16, :lo12:g_gles1_tbl+312]\n\tbr x16\n"
    ".globl glFlush\n\t.type glFlush, %function\nglFlush:\n\tadrp x16, g_gles1_tbl+320\n\tldr x16, [x16, :lo12:g_gles1_tbl+320]\n\tbr x16\n"
    ".globl glFogf\n\t.type glFogf, %function\nglFogf:\n\tadrp x16, g_gles1_tbl+328\n\tldr x16, [x16, :lo12:g_gles1_tbl+328]\n\tbr x16\n"
    ".globl glFogfv\n\t.type glFogfv, %function\nglFogfv:\n\tadrp x16, g_gles1_tbl+336\n\tldr x16, [x16, :lo12:g_gles1_tbl+336]\n\tbr x16\n"
    ".globl glFogx\n\t.type glFogx, %function\nglFogx:\n\tadrp x16, g_gles1_tbl+344\n\tldr x16, [x16, :lo12:g_gles1_tbl+344]\n\tbr x16\n"
    ".globl glFogxv\n\t.type glFogxv, %function\nglFogxv:\n\tadrp x16, g_gles1_tbl+352\n\tldr x16, [x16, :lo12:g_gles1_tbl+352]\n\tbr x16\n"
    ".globl glFrontFace\n\t.type glFrontFace, %function\nglFrontFace:\n\tadrp x16, g_gles1_tbl+360\n\tldr x16, [x16, :lo12:g_gles1_tbl+360]\n\tbr x16\n"
    ".globl glFrustumf\n\t.type glFrustumf, %function\nglFrustumf:\n\tadrp x16, g_gles1_tbl+368\n\tldr x16, [x16, :lo12:g_gles1_tbl+368]\n\tbr x16\n"
    ".globl glFrustumx\n\t.type glFrustumx, %function\nglFrustumx:\n\tadrp x16, g_gles1_tbl+376\n\tldr x16, [x16, :lo12:g_gles1_tbl+376]\n\tbr x16\n"
    ".globl glGenBuffers\n\t.type glGenBuffers, %function\nglGenBuffers:\n\tadrp x16, g_gles1_tbl+384\n\tldr x16, [x16, :lo12:g_gles1_tbl+384]\n\tbr x16\n"
    ".globl glGenTextures\n\t.type glGenTextures, %function\nglGenTextures:\n\tadrp x16, g_gles1_tbl+392\n\tldr x16, [x16, :lo12:g_gles1_tbl+392]\n\tbr x16\n"
    ".globl glGetBooleanv\n\t.type glGetBooleanv, %function\nglGetBooleanv:\n\tadrp x16, g_gles1_tbl+400\n\tldr x16, [x16, :lo12:g_gles1_tbl+400]\n\tbr x16\n"
    ".globl glGetBufferParameteriv\n\t.type glGetBufferParameteriv, %function\nglGetBufferParameteriv:\n\tadrp x16, g_gles1_tbl+408\n\tldr x16, [x16, :lo12:g_gles1_tbl+408]\n\tbr x16\n"
    ".globl glGetClipPlanef\n\t.type glGetClipPlanef, %function\nglGetClipPlanef:\n\tadrp x16, g_gles1_tbl+416\n\tldr x16, [x16, :lo12:g_gles1_tbl+416]\n\tbr x16\n"
    ".globl glGetClipPlanex\n\t.type glGetClipPlanex, %function\nglGetClipPlanex:\n\tadrp x16, g_gles1_tbl+424\n\tldr x16, [x16, :lo12:g_gles1_tbl+424]\n\tbr x16\n"
    ".globl glGetError\n\t.type glGetError, %function\nglGetError:\n\tadrp x16, g_gles1_tbl+432\n\tldr x16, [x16, :lo12:g_gles1_tbl+432]\n\tbr x16\n"
    ".globl glGetFixedv\n\t.type glGetFixedv, %function\nglGetFixedv:\n\tadrp x16, g_gles1_tbl+440\n\tldr x16, [x16, :lo12:g_gles1_tbl+440]\n\tbr x16\n"
    ".globl glGetFloatv\n\t.type glGetFloatv, %function\nglGetFloatv:\n\tadrp x16, g_gles1_tbl+448\n\tldr x16, [x16, :lo12:g_gles1_tbl+448]\n\tbr x16\n"
    ".globl glGetIntegerv\n\t.type glGetIntegerv, %function\nglGetIntegerv:\n\tadrp x16, g_gles1_tbl+456\n\tldr x16, [x16, :lo12:g_gles1_tbl+456]\n\tbr x16\n"
    ".globl glGetLightfv\n\t.type glGetLightfv, %function\nglGetLightfv:\n\tadrp x16, g_gles1_tbl+464\n\tldr x16, [x16, :lo12:g_gles1_tbl+464]\n\tbr x16\n"
    ".globl glGetLightxv\n\t.type glGetLightxv, %function\nglGetLightxv:\n\tadrp x16, g_gles1_tbl+472\n\tldr x16, [x16, :lo12:g_gles1_tbl+472]\n\tbr x16\n"
    ".globl glGetMaterialfv\n\t.type glGetMaterialfv, %function\nglGetMaterialfv:\n\tadrp x16, g_gles1_tbl+480\n\tldr x16, [x16, :lo12:g_gles1_tbl+480]\n\tbr x16\n"
    ".globl glGetMaterialxv\n\t.type glGetMaterialxv, %function\nglGetMaterialxv:\n\tadrp x16, g_gles1_tbl+488\n\tldr x16, [x16, :lo12:g_gles1_tbl+488]\n\tbr x16\n"
    ".globl glGetPointerv\n\t.type glGetPointerv, %function\nglGetPointerv:\n\tadrp x16, g_gles1_tbl+496\n\tldr x16, [x16, :lo12:g_gles1_tbl+496]\n\tbr x16\n"
    ".globl glGetString\n\t.type glGetString, %function\nglGetString:\n\tadrp x16, g_gles1_tbl+504\n\tldr x16, [x16, :lo12:g_gles1_tbl+504]\n\tbr x16\n"
    ".globl glGetTexEnvfv\n\t.type glGetTexEnvfv, %function\nglGetTexEnvfv:\n\tadrp x16, g_gles1_tbl+512\n\tldr x16, [x16, :lo12:g_gles1_tbl+512]\n\tbr x16\n"
    ".globl glGetTexEnviv\n\t.type glGetTexEnviv, %function\nglGetTexEnviv:\n\tadrp x16, g_gles1_tbl+520\n\tldr x16, [x16, :lo12:g_gles1_tbl+520]\n\tbr x16\n"
    ".globl glGetTexEnvxv\n\t.type glGetTexEnvxv, %function\nglGetTexEnvxv:\n\tadrp x16, g_gles1_tbl+528\n\tldr x16, [x16, :lo12:g_gles1_tbl+528]\n\tbr x16\n"
    ".globl glGetTexParameterfv\n\t.type glGetTexParameterfv, %function\nglGetTexParameterfv:\n\tadrp x16, g_gles1_tbl+536\n\tldr x16, [x16, :lo12:g_gles1_tbl+536]\n\tbr x16\n"
    ".globl glGetTexParameteriv\n\t.type glGetTexParameteriv, %function\nglGetTexParameteriv:\n\tadrp x16, g_gles1_tbl+544\n\tldr x16, [x16, :lo12:g_gles1_tbl+544]\n\tbr x16\n"
    ".globl glGetTexParameterxv\n\t.type glGetTexParameterxv, %function\nglGetTexParameterxv:\n\tadrp x16, g_gles1_tbl+552\n\tldr x16, [x16, :lo12:g_gles1_tbl+552]\n\tbr x16\n"
    ".globl glHint\n\t.type glHint, %function\nglHint:\n\tadrp x16, g_gles1_tbl+560\n\tldr x16, [x16, :lo12:g_gles1_tbl+560]\n\tbr x16\n"
    ".globl glIsBuffer\n\t.type glIsBuffer, %function\nglIsBuffer:\n\tadrp x16, g_gles1_tbl+568\n\tldr x16, [x16, :lo12:g_gles1_tbl+568]\n\tbr x16\n"
    ".globl glIsEnabled\n\t.type glIsEnabled, %function\nglIsEnabled:\n\tadrp x16, g_gles1_tbl+576\n\tldr x16, [x16, :lo12:g_gles1_tbl+576]\n\tbr x16\n"
    ".globl glIsTexture\n\t.type glIsTexture, %function\nglIsTexture:\n\tadrp x16, g_gles1_tbl+584\n\tldr x16, [x16, :lo12:g_gles1_tbl+584]\n\tbr x16\n"
    ".globl glLightModelf\n\t.type glLightModelf, %function\nglLightModelf:\n\tadrp x16, g_gles1_tbl+592\n\tldr x16, [x16, :lo12:g_gles1_tbl+592]\n\tbr x16\n"
    ".globl glLightModelfv\n\t.type glLightModelfv, %function\nglLightModelfv:\n\tadrp x16, g_gles1_tbl+600\n\tldr x16, [x16, :lo12:g_gles1_tbl+600]\n\tbr x16\n"
    ".globl glLightModelx\n\t.type glLightModelx, %function\nglLightModelx:\n\tadrp x16, g_gles1_tbl+608\n\tldr x16, [x16, :lo12:g_gles1_tbl+608]\n\tbr x16\n"
    ".globl glLightModelxv\n\t.type glLightModelxv, %function\nglLightModelxv:\n\tadrp x16, g_gles1_tbl+616\n\tldr x16, [x16, :lo12:g_gles1_tbl+616]\n\tbr x16\n"
    ".globl glLightf\n\t.type glLightf, %function\nglLightf:\n\tadrp x16, g_gles1_tbl+624\n\tldr x16, [x16, :lo12:g_gles1_tbl+624]\n\tbr x16\n"
    ".globl glLightfv\n\t.type glLightfv, %function\nglLightfv:\n\tadrp x16, g_gles1_tbl+632\n\tldr x16, [x16, :lo12:g_gles1_tbl+632]\n\tbr x16\n"
    ".globl glLightx\n\t.type glLightx, %function\nglLightx:\n\tadrp x16, g_gles1_tbl+640\n\tldr x16, [x16, :lo12:g_gles1_tbl+640]\n\tbr x16\n"
    ".globl glLightxv\n\t.type glLightxv, %function\nglLightxv:\n\tadrp x16, g_gles1_tbl+648\n\tldr x16, [x16, :lo12:g_gles1_tbl+648]\n\tbr x16\n"
    ".globl glLineWidth\n\t.type glLineWidth, %function\nglLineWidth:\n\tadrp x16, g_gles1_tbl+656\n\tldr x16, [x16, :lo12:g_gles1_tbl+656]\n\tbr x16\n"
    ".globl glLineWidthx\n\t.type glLineWidthx, %function\nglLineWidthx:\n\tadrp x16, g_gles1_tbl+664\n\tldr x16, [x16, :lo12:g_gles1_tbl+664]\n\tbr x16\n"
    ".globl glLoadIdentity\n\t.type glLoadIdentity, %function\nglLoadIdentity:\n\tadrp x16, g_gles1_tbl+672\n\tldr x16, [x16, :lo12:g_gles1_tbl+672]\n\tbr x16\n"
    ".globl glLoadMatrixf\n\t.type glLoadMatrixf, %function\nglLoadMatrixf:\n\tadrp x16, g_gles1_tbl+680\n\tldr x16, [x16, :lo12:g_gles1_tbl+680]\n\tbr x16\n"
    ".globl glLoadMatrixx\n\t.type glLoadMatrixx, %function\nglLoadMatrixx:\n\tadrp x16, g_gles1_tbl+688\n\tldr x16, [x16, :lo12:g_gles1_tbl+688]\n\tbr x16\n"
    ".globl glLogicOp\n\t.type glLogicOp, %function\nglLogicOp:\n\tadrp x16, g_gles1_tbl+696\n\tldr x16, [x16, :lo12:g_gles1_tbl+696]\n\tbr x16\n"
    ".globl glMaterialf\n\t.type glMaterialf, %function\nglMaterialf:\n\tadrp x16, g_gles1_tbl+704\n\tldr x16, [x16, :lo12:g_gles1_tbl+704]\n\tbr x16\n"
    ".globl glMaterialfv\n\t.type glMaterialfv, %function\nglMaterialfv:\n\tadrp x16, g_gles1_tbl+712\n\tldr x16, [x16, :lo12:g_gles1_tbl+712]\n\tbr x16\n"
    ".globl glMaterialx\n\t.type glMaterialx, %function\nglMaterialx:\n\tadrp x16, g_gles1_tbl+720\n\tldr x16, [x16, :lo12:g_gles1_tbl+720]\n\tbr x16\n"
    ".globl glMaterialxv\n\t.type glMaterialxv, %function\nglMaterialxv:\n\tadrp x16, g_gles1_tbl+728\n\tldr x16, [x16, :lo12:g_gles1_tbl+728]\n\tbr x16\n"
    ".globl glMatrixMode\n\t.type glMatrixMode, %function\nglMatrixMode:\n\tadrp x16, g_gles1_tbl+736\n\tldr x16, [x16, :lo12:g_gles1_tbl+736]\n\tbr x16\n"
    ".globl glMultMatrixf\n\t.type glMultMatrixf, %function\nglMultMatrixf:\n\tadrp x16, g_gles1_tbl+744\n\tldr x16, [x16, :lo12:g_gles1_tbl+744]\n\tbr x16\n"
    ".globl glMultMatrixx\n\t.type glMultMatrixx, %function\nglMultMatrixx:\n\tadrp x16, g_gles1_tbl+752\n\tldr x16, [x16, :lo12:g_gles1_tbl+752]\n\tbr x16\n"
    ".globl glMultiTexCoord4f\n\t.type glMultiTexCoord4f, %function\nglMultiTexCoord4f:\n\tadrp x16, g_gles1_tbl+760\n\tldr x16, [x16, :lo12:g_gles1_tbl+760]\n\tbr x16\n"
    ".globl glMultiTexCoord4x\n\t.type glMultiTexCoord4x, %function\nglMultiTexCoord4x:\n\tadrp x16, g_gles1_tbl+768\n\tldr x16, [x16, :lo12:g_gles1_tbl+768]\n\tbr x16\n"
    ".globl glNormal3f\n\t.type glNormal3f, %function\nglNormal3f:\n\tadrp x16, g_gles1_tbl+776\n\tldr x16, [x16, :lo12:g_gles1_tbl+776]\n\tbr x16\n"
    ".globl glNormal3x\n\t.type glNormal3x, %function\nglNormal3x:\n\tadrp x16, g_gles1_tbl+784\n\tldr x16, [x16, :lo12:g_gles1_tbl+784]\n\tbr x16\n"
    ".globl glNormalPointer\n\t.type glNormalPointer, %function\nglNormalPointer:\n\tadrp x16, g_gles1_tbl+792\n\tldr x16, [x16, :lo12:g_gles1_tbl+792]\n\tbr x16\n"
    ".globl glOrthof\n\t.type glOrthof, %function\nglOrthof:\n\tadrp x16, g_gles1_tbl+800\n\tldr x16, [x16, :lo12:g_gles1_tbl+800]\n\tbr x16\n"
    ".globl glOrthox\n\t.type glOrthox, %function\nglOrthox:\n\tadrp x16, g_gles1_tbl+808\n\tldr x16, [x16, :lo12:g_gles1_tbl+808]\n\tbr x16\n"
    ".globl glPixelStorei\n\t.type glPixelStorei, %function\nglPixelStorei:\n\tadrp x16, g_gles1_tbl+816\n\tldr x16, [x16, :lo12:g_gles1_tbl+816]\n\tbr x16\n"
    ".globl glPointParameterf\n\t.type glPointParameterf, %function\nglPointParameterf:\n\tadrp x16, g_gles1_tbl+824\n\tldr x16, [x16, :lo12:g_gles1_tbl+824]\n\tbr x16\n"
    ".globl glPointParameterfv\n\t.type glPointParameterfv, %function\nglPointParameterfv:\n\tadrp x16, g_gles1_tbl+832\n\tldr x16, [x16, :lo12:g_gles1_tbl+832]\n\tbr x16\n"
    ".globl glPointParameterx\n\t.type glPointParameterx, %function\nglPointParameterx:\n\tadrp x16, g_gles1_tbl+840\n\tldr x16, [x16, :lo12:g_gles1_tbl+840]\n\tbr x16\n"
    ".globl glPointParameterxv\n\t.type glPointParameterxv, %function\nglPointParameterxv:\n\tadrp x16, g_gles1_tbl+848\n\tldr x16, [x16, :lo12:g_gles1_tbl+848]\n\tbr x16\n"
    ".globl glPointSize\n\t.type glPointSize, %function\nglPointSize:\n\tadrp x16, g_gles1_tbl+856\n\tldr x16, [x16, :lo12:g_gles1_tbl+856]\n\tbr x16\n"
    ".globl glPointSizePointerOES\n\t.type glPointSizePointerOES, %function\nglPointSizePointerOES:\n\tadrp x16, g_gles1_tbl+864\n\tldr x16, [x16, :lo12:g_gles1_tbl+864]\n\tbr x16\n"
    ".globl glPointSizex\n\t.type glPointSizex, %function\nglPointSizex:\n\tadrp x16, g_gles1_tbl+872\n\tldr x16, [x16, :lo12:g_gles1_tbl+872]\n\tbr x16\n"
    ".globl glPolygonOffset\n\t.type glPolygonOffset, %function\nglPolygonOffset:\n\tadrp x16, g_gles1_tbl+880\n\tldr x16, [x16, :lo12:g_gles1_tbl+880]\n\tbr x16\n"
    ".globl glPolygonOffsetx\n\t.type glPolygonOffsetx, %function\nglPolygonOffsetx:\n\tadrp x16, g_gles1_tbl+888\n\tldr x16, [x16, :lo12:g_gles1_tbl+888]\n\tbr x16\n"
    ".globl glPopMatrix\n\t.type glPopMatrix, %function\nglPopMatrix:\n\tadrp x16, g_gles1_tbl+896\n\tldr x16, [x16, :lo12:g_gles1_tbl+896]\n\tbr x16\n"
    ".globl glPushMatrix\n\t.type glPushMatrix, %function\nglPushMatrix:\n\tadrp x16, g_gles1_tbl+904\n\tldr x16, [x16, :lo12:g_gles1_tbl+904]\n\tbr x16\n"
    ".globl glReadPixels\n\t.type glReadPixels, %function\nglReadPixels:\n\tadrp x16, g_gles1_tbl+912\n\tldr x16, [x16, :lo12:g_gles1_tbl+912]\n\tbr x16\n"
    ".globl glRotatef\n\t.type glRotatef, %function\nglRotatef:\n\tadrp x16, g_gles1_tbl+920\n\tldr x16, [x16, :lo12:g_gles1_tbl+920]\n\tbr x16\n"
    ".globl glRotatex\n\t.type glRotatex, %function\nglRotatex:\n\tadrp x16, g_gles1_tbl+928\n\tldr x16, [x16, :lo12:g_gles1_tbl+928]\n\tbr x16\n"
    ".globl glSampleCoverage\n\t.type glSampleCoverage, %function\nglSampleCoverage:\n\tadrp x16, g_gles1_tbl+936\n\tldr x16, [x16, :lo12:g_gles1_tbl+936]\n\tbr x16\n"
    ".globl glSampleCoveragex\n\t.type glSampleCoveragex, %function\nglSampleCoveragex:\n\tadrp x16, g_gles1_tbl+944\n\tldr x16, [x16, :lo12:g_gles1_tbl+944]\n\tbr x16\n"
    ".globl glScalef\n\t.type glScalef, %function\nglScalef:\n\tadrp x16, g_gles1_tbl+952\n\tldr x16, [x16, :lo12:g_gles1_tbl+952]\n\tbr x16\n"
    ".globl glScalex\n\t.type glScalex, %function\nglScalex:\n\tadrp x16, g_gles1_tbl+960\n\tldr x16, [x16, :lo12:g_gles1_tbl+960]\n\tbr x16\n"
    ".globl glScissor\n\t.type glScissor, %function\nglScissor:\n\tadrp x16, g_gles1_tbl+968\n\tldr x16, [x16, :lo12:g_gles1_tbl+968]\n\tbr x16\n"
    ".globl glShadeModel\n\t.type glShadeModel, %function\nglShadeModel:\n\tadrp x16, g_gles1_tbl+976\n\tldr x16, [x16, :lo12:g_gles1_tbl+976]\n\tbr x16\n"
    ".globl glStencilFunc\n\t.type glStencilFunc, %function\nglStencilFunc:\n\tadrp x16, g_gles1_tbl+984\n\tldr x16, [x16, :lo12:g_gles1_tbl+984]\n\tbr x16\n"
    ".globl glStencilMask\n\t.type glStencilMask, %function\nglStencilMask:\n\tadrp x16, g_gles1_tbl+992\n\tldr x16, [x16, :lo12:g_gles1_tbl+992]\n\tbr x16\n"
    ".globl glStencilOp\n\t.type glStencilOp, %function\nglStencilOp:\n\tadrp x16, g_gles1_tbl+1000\n\tldr x16, [x16, :lo12:g_gles1_tbl+1000]\n\tbr x16\n"
    ".globl glTexCoordPointer\n\t.type glTexCoordPointer, %function\nglTexCoordPointer:\n\tadrp x16, g_gles1_tbl+1008\n\tldr x16, [x16, :lo12:g_gles1_tbl+1008]\n\tbr x16\n"
    ".globl glTexEnvf\n\t.type glTexEnvf, %function\nglTexEnvf:\n\tadrp x16, g_gles1_tbl+1016\n\tldr x16, [x16, :lo12:g_gles1_tbl+1016]\n\tbr x16\n"
    ".globl glTexEnvfv\n\t.type glTexEnvfv, %function\nglTexEnvfv:\n\tadrp x16, g_gles1_tbl+1024\n\tldr x16, [x16, :lo12:g_gles1_tbl+1024]\n\tbr x16\n"
    ".globl glTexEnvi\n\t.type glTexEnvi, %function\nglTexEnvi:\n\tadrp x16, g_gles1_tbl+1032\n\tldr x16, [x16, :lo12:g_gles1_tbl+1032]\n\tbr x16\n"
    ".globl glTexEnviv\n\t.type glTexEnviv, %function\nglTexEnviv:\n\tadrp x16, g_gles1_tbl+1040\n\tldr x16, [x16, :lo12:g_gles1_tbl+1040]\n\tbr x16\n"
    ".globl glTexEnvx\n\t.type glTexEnvx, %function\nglTexEnvx:\n\tadrp x16, g_gles1_tbl+1048\n\tldr x16, [x16, :lo12:g_gles1_tbl+1048]\n\tbr x16\n"
    ".globl glTexEnvxv\n\t.type glTexEnvxv, %function\nglTexEnvxv:\n\tadrp x16, g_gles1_tbl+1056\n\tldr x16, [x16, :lo12:g_gles1_tbl+1056]\n\tbr x16\n"
    ".globl glTexImage2D\n\t.type glTexImage2D, %function\nglTexImage2D:\n\tadrp x16, g_gles1_tbl+1064\n\tldr x16, [x16, :lo12:g_gles1_tbl+1064]\n\tbr x16\n"
    ".globl glTexParameterf\n\t.type glTexParameterf, %function\nglTexParameterf:\n\tadrp x16, g_gles1_tbl+1072\n\tldr x16, [x16, :lo12:g_gles1_tbl+1072]\n\tbr x16\n"
    ".globl glTexParameterfv\n\t.type glTexParameterfv, %function\nglTexParameterfv:\n\tadrp x16, g_gles1_tbl+1080\n\tldr x16, [x16, :lo12:g_gles1_tbl+1080]\n\tbr x16\n"
    ".globl glTexParameteri\n\t.type glTexParameteri, %function\nglTexParameteri:\n\tadrp x16, g_gles1_tbl+1088\n\tldr x16, [x16, :lo12:g_gles1_tbl+1088]\n\tbr x16\n"
    ".globl glTexParameteriv\n\t.type glTexParameteriv, %function\nglTexParameteriv:\n\tadrp x16, g_gles1_tbl+1096\n\tldr x16, [x16, :lo12:g_gles1_tbl+1096]\n\tbr x16\n"
    ".globl glTexParameterx\n\t.type glTexParameterx, %function\nglTexParameterx:\n\tadrp x16, g_gles1_tbl+1104\n\tldr x16, [x16, :lo12:g_gles1_tbl+1104]\n\tbr x16\n"
    ".globl glTexParameterxv\n\t.type glTexParameterxv, %function\nglTexParameterxv:\n\tadrp x16, g_gles1_tbl+1112\n\tldr x16, [x16, :lo12:g_gles1_tbl+1112]\n\tbr x16\n"
    ".globl glTexSubImage2D\n\t.type glTexSubImage2D, %function\nglTexSubImage2D:\n\tadrp x16, g_gles1_tbl+1120\n\tldr x16, [x16, :lo12:g_gles1_tbl+1120]\n\tbr x16\n"
    ".globl glTranslatef\n\t.type glTranslatef, %function\nglTranslatef:\n\tadrp x16, g_gles1_tbl+1128\n\tldr x16, [x16, :lo12:g_gles1_tbl+1128]\n\tbr x16\n"
    ".globl glTranslatex\n\t.type glTranslatex, %function\nglTranslatex:\n\tadrp x16, g_gles1_tbl+1136\n\tldr x16, [x16, :lo12:g_gles1_tbl+1136]\n\tbr x16\n"
    ".globl glVertexPointer\n\t.type glVertexPointer, %function\nglVertexPointer:\n\tadrp x16, g_gles1_tbl+1144\n\tldr x16, [x16, :lo12:g_gles1_tbl+1144]\n\tbr x16\n"
    ".globl glViewport\n\t.type glViewport, %function\nglViewport:\n\tadrp x16, g_gles1_tbl+1152\n\tldr x16, [x16, :lo12:g_gles1_tbl+1152]\n\tbr x16\n"
);
#elif defined(__arm__)
__asm__(
    ".arm\n"
    ".globl glActiveTexture\n\t.type glActiveTexture, %function\nglActiveTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #0]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glAlphaFunc\n\t.type glAlphaFunc, %function\nglAlphaFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #4]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glAlphaFuncx\n\t.type glAlphaFuncx, %function\nglAlphaFuncx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #8]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glBindBuffer\n\t.type glBindBuffer, %function\nglBindBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #12]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glBindTexture\n\t.type glBindTexture, %function\nglBindTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #16]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glBlendFunc\n\t.type glBlendFunc, %function\nglBlendFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #20]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glBufferData\n\t.type glBufferData, %function\nglBufferData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #24]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glBufferSubData\n\t.type glBufferSubData, %function\nglBufferSubData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #28]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClear\n\t.type glClear, %function\nglClear:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #32]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClearColor\n\t.type glClearColor, %function\nglClearColor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #36]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClearColorx\n\t.type glClearColorx, %function\nglClearColorx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #40]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClearDepthf\n\t.type glClearDepthf, %function\nglClearDepthf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #44]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClearDepthx\n\t.type glClearDepthx, %function\nglClearDepthx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #48]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClearStencil\n\t.type glClearStencil, %function\nglClearStencil:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #52]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClientActiveTexture\n\t.type glClientActiveTexture, %function\nglClientActiveTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #56]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClipPlanef\n\t.type glClipPlanef, %function\nglClipPlanef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #60]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glClipPlanex\n\t.type glClipPlanex, %function\nglClipPlanex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #64]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glColor4f\n\t.type glColor4f, %function\nglColor4f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #68]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glColor4ub\n\t.type glColor4ub, %function\nglColor4ub:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #72]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glColor4x\n\t.type glColor4x, %function\nglColor4x:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #76]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glColorMask\n\t.type glColorMask, %function\nglColorMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #80]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glColorPointer\n\t.type glColorPointer, %function\nglColorPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #84]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glCompressedTexImage2D\n\t.type glCompressedTexImage2D, %function\nglCompressedTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #88]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glCompressedTexSubImage2D\n\t.type glCompressedTexSubImage2D, %function\nglCompressedTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #92]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glCopyTexImage2D\n\t.type glCopyTexImage2D, %function\nglCopyTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #96]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glCopyTexSubImage2D\n\t.type glCopyTexSubImage2D, %function\nglCopyTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #100]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glCullFace\n\t.type glCullFace, %function\nglCullFace:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #104]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDeleteBuffers\n\t.type glDeleteBuffers, %function\nglDeleteBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #108]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDeleteTextures\n\t.type glDeleteTextures, %function\nglDeleteTextures:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #112]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDepthFunc\n\t.type glDepthFunc, %function\nglDepthFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #116]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDepthMask\n\t.type glDepthMask, %function\nglDepthMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #120]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDepthRangef\n\t.type glDepthRangef, %function\nglDepthRangef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #124]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDepthRangex\n\t.type glDepthRangex, %function\nglDepthRangex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #128]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDisable\n\t.type glDisable, %function\nglDisable:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #132]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDisableClientState\n\t.type glDisableClientState, %function\nglDisableClientState:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #136]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDrawArrays\n\t.type glDrawArrays, %function\nglDrawArrays:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #140]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glDrawElements\n\t.type glDrawElements, %function\nglDrawElements:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #144]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glEnable\n\t.type glEnable, %function\nglEnable:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #148]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glEnableClientState\n\t.type glEnableClientState, %function\nglEnableClientState:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #152]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFinish\n\t.type glFinish, %function\nglFinish:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #156]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFlush\n\t.type glFlush, %function\nglFlush:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #160]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFogf\n\t.type glFogf, %function\nglFogf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #164]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFogfv\n\t.type glFogfv, %function\nglFogfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #168]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFogx\n\t.type glFogx, %function\nglFogx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #172]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFogxv\n\t.type glFogxv, %function\nglFogxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #176]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFrontFace\n\t.type glFrontFace, %function\nglFrontFace:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #180]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFrustumf\n\t.type glFrustumf, %function\nglFrustumf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #184]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glFrustumx\n\t.type glFrustumx, %function\nglFrustumx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #188]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGenBuffers\n\t.type glGenBuffers, %function\nglGenBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #192]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGenTextures\n\t.type glGenTextures, %function\nglGenTextures:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #196]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetBooleanv\n\t.type glGetBooleanv, %function\nglGetBooleanv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #200]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetBufferParameteriv\n\t.type glGetBufferParameteriv, %function\nglGetBufferParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #204]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetClipPlanef\n\t.type glGetClipPlanef, %function\nglGetClipPlanef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #208]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetClipPlanex\n\t.type glGetClipPlanex, %function\nglGetClipPlanex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #212]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetError\n\t.type glGetError, %function\nglGetError:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #216]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetFixedv\n\t.type glGetFixedv, %function\nglGetFixedv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #220]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetFloatv\n\t.type glGetFloatv, %function\nglGetFloatv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #224]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetIntegerv\n\t.type glGetIntegerv, %function\nglGetIntegerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #228]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetLightfv\n\t.type glGetLightfv, %function\nglGetLightfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #232]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetLightxv\n\t.type glGetLightxv, %function\nglGetLightxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #236]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetMaterialfv\n\t.type glGetMaterialfv, %function\nglGetMaterialfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #240]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetMaterialxv\n\t.type glGetMaterialxv, %function\nglGetMaterialxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #244]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetPointerv\n\t.type glGetPointerv, %function\nglGetPointerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #248]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetString\n\t.type glGetString, %function\nglGetString:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #252]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexEnvfv\n\t.type glGetTexEnvfv, %function\nglGetTexEnvfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #256]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexEnviv\n\t.type glGetTexEnviv, %function\nglGetTexEnviv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #260]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexEnvxv\n\t.type glGetTexEnvxv, %function\nglGetTexEnvxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #264]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexParameterfv\n\t.type glGetTexParameterfv, %function\nglGetTexParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #268]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexParameteriv\n\t.type glGetTexParameteriv, %function\nglGetTexParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #272]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glGetTexParameterxv\n\t.type glGetTexParameterxv, %function\nglGetTexParameterxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #276]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glHint\n\t.type glHint, %function\nglHint:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #280]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glIsBuffer\n\t.type glIsBuffer, %function\nglIsBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #284]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glIsEnabled\n\t.type glIsEnabled, %function\nglIsEnabled:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #288]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glIsTexture\n\t.type glIsTexture, %function\nglIsTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #292]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightModelf\n\t.type glLightModelf, %function\nglLightModelf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #296]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightModelfv\n\t.type glLightModelfv, %function\nglLightModelfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #300]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightModelx\n\t.type glLightModelx, %function\nglLightModelx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #304]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightModelxv\n\t.type glLightModelxv, %function\nglLightModelxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #308]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightf\n\t.type glLightf, %function\nglLightf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #312]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightfv\n\t.type glLightfv, %function\nglLightfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #316]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightx\n\t.type glLightx, %function\nglLightx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #320]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLightxv\n\t.type glLightxv, %function\nglLightxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #324]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLineWidth\n\t.type glLineWidth, %function\nglLineWidth:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #328]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLineWidthx\n\t.type glLineWidthx, %function\nglLineWidthx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #332]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLoadIdentity\n\t.type glLoadIdentity, %function\nglLoadIdentity:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #336]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLoadMatrixf\n\t.type glLoadMatrixf, %function\nglLoadMatrixf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #340]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLoadMatrixx\n\t.type glLoadMatrixx, %function\nglLoadMatrixx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #344]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glLogicOp\n\t.type glLogicOp, %function\nglLogicOp:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #348]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMaterialf\n\t.type glMaterialf, %function\nglMaterialf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #352]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMaterialfv\n\t.type glMaterialfv, %function\nglMaterialfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #356]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMaterialx\n\t.type glMaterialx, %function\nglMaterialx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #360]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMaterialxv\n\t.type glMaterialxv, %function\nglMaterialxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #364]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMatrixMode\n\t.type glMatrixMode, %function\nglMatrixMode:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #368]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMultMatrixf\n\t.type glMultMatrixf, %function\nglMultMatrixf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #372]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMultMatrixx\n\t.type glMultMatrixx, %function\nglMultMatrixx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #376]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMultiTexCoord4f\n\t.type glMultiTexCoord4f, %function\nglMultiTexCoord4f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #380]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glMultiTexCoord4x\n\t.type glMultiTexCoord4x, %function\nglMultiTexCoord4x:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #384]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glNormal3f\n\t.type glNormal3f, %function\nglNormal3f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #388]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glNormal3x\n\t.type glNormal3x, %function\nglNormal3x:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #392]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glNormalPointer\n\t.type glNormalPointer, %function\nglNormalPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #396]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glOrthof\n\t.type glOrthof, %function\nglOrthof:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #400]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glOrthox\n\t.type glOrthox, %function\nglOrthox:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #404]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPixelStorei\n\t.type glPixelStorei, %function\nglPixelStorei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #408]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointParameterf\n\t.type glPointParameterf, %function\nglPointParameterf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #412]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointParameterfv\n\t.type glPointParameterfv, %function\nglPointParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #416]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointParameterx\n\t.type glPointParameterx, %function\nglPointParameterx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #420]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointParameterxv\n\t.type glPointParameterxv, %function\nglPointParameterxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #424]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointSize\n\t.type glPointSize, %function\nglPointSize:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #428]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointSizePointerOES\n\t.type glPointSizePointerOES, %function\nglPointSizePointerOES:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #432]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPointSizex\n\t.type glPointSizex, %function\nglPointSizex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #436]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPolygonOffset\n\t.type glPolygonOffset, %function\nglPolygonOffset:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #440]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPolygonOffsetx\n\t.type glPolygonOffsetx, %function\nglPolygonOffsetx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #444]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPopMatrix\n\t.type glPopMatrix, %function\nglPopMatrix:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #448]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glPushMatrix\n\t.type glPushMatrix, %function\nglPushMatrix:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #452]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glReadPixels\n\t.type glReadPixels, %function\nglReadPixels:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #456]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glRotatef\n\t.type glRotatef, %function\nglRotatef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #460]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glRotatex\n\t.type glRotatex, %function\nglRotatex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #464]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glSampleCoverage\n\t.type glSampleCoverage, %function\nglSampleCoverage:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #468]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glSampleCoveragex\n\t.type glSampleCoveragex, %function\nglSampleCoveragex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #472]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glScalef\n\t.type glScalef, %function\nglScalef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #476]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glScalex\n\t.type glScalex, %function\nglScalex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #480]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glScissor\n\t.type glScissor, %function\nglScissor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #484]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glShadeModel\n\t.type glShadeModel, %function\nglShadeModel:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #488]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glStencilFunc\n\t.type glStencilFunc, %function\nglStencilFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #492]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glStencilMask\n\t.type glStencilMask, %function\nglStencilMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #496]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glStencilOp\n\t.type glStencilOp, %function\nglStencilOp:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #500]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexCoordPointer\n\t.type glTexCoordPointer, %function\nglTexCoordPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #504]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnvf\n\t.type glTexEnvf, %function\nglTexEnvf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #508]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnvfv\n\t.type glTexEnvfv, %function\nglTexEnvfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #512]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnvi\n\t.type glTexEnvi, %function\nglTexEnvi:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #516]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnviv\n\t.type glTexEnviv, %function\nglTexEnviv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #520]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnvx\n\t.type glTexEnvx, %function\nglTexEnvx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #524]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexEnvxv\n\t.type glTexEnvxv, %function\nglTexEnvxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #528]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexImage2D\n\t.type glTexImage2D, %function\nglTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #532]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameterf\n\t.type glTexParameterf, %function\nglTexParameterf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #536]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameterfv\n\t.type glTexParameterfv, %function\nglTexParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #540]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameteri\n\t.type glTexParameteri, %function\nglTexParameteri:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #544]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameteriv\n\t.type glTexParameteriv, %function\nglTexParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #548]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameterx\n\t.type glTexParameterx, %function\nglTexParameterx:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #552]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexParameterxv\n\t.type glTexParameterxv, %function\nglTexParameterxv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #556]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTexSubImage2D\n\t.type glTexSubImage2D, %function\nglTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #560]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTranslatef\n\t.type glTranslatef, %function\nglTranslatef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #564]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glTranslatex\n\t.type glTranslatex, %function\nglTranslatex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #568]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glVertexPointer\n\t.type glVertexPointer, %function\nglVertexPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #572]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
    ".globl glViewport\n\t.type glViewport, %function\nglViewport:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #576]\n\tbx ip\n1:\t.word g_gles1_tbl - (0b + 8)\n"
);
#endif
