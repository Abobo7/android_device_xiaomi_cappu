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
__attribute__((visibility("hidden"))) void* g_gles2_tbl[352];
static void* g_real_handle = 0;
static const char* const g_names[] = {
    "glActiveShaderProgram",
    "glActiveTexture",
    "glAttachShader",
    "glBeginQuery",
    "glBeginTransformFeedback",
    "glBindAttribLocation",
    "glBindBuffer",
    "glBindBufferBase",
    "glBindBufferRange",
    "glBindFramebuffer",
    "glBindImageTexture",
    "glBindProgramPipeline",
    "glBindRenderbuffer",
    "glBindSampler",
    "glBindTexture",
    "glBindTransformFeedback",
    "glBindVertexArray",
    "glBindVertexBuffer",
    "glBlendBarrier",
    "glBlendColor",
    "glBlendEquation",
    "glBlendEquationSeparate",
    "glBlendEquationSeparatei",
    "glBlendEquationi",
    "glBlendFunc",
    "glBlendFuncSeparate",
    "glBlendFuncSeparatei",
    "glBlendFunci",
    "glBlitFramebuffer",
    "glBufferData",
    "glBufferSubData",
    "glCheckFramebufferStatus",
    "glClear",
    "glClearBufferfi",
    "glClearBufferfv",
    "glClearBufferiv",
    "glClearBufferuiv",
    "glClearColor",
    "glClearDepthf",
    "glClearStencil",
    "glClientWaitSync",
    "glColorMask",
    "glColorMaski",
    "glCompileShader",
    "glCompressedTexImage2D",
    "glCompressedTexImage3D",
    "glCompressedTexSubImage2D",
    "glCompressedTexSubImage3D",
    "glCopyBufferSubData",
    "glCopyImageSubData",
    "glCopyTexImage2D",
    "glCopyTexSubImage2D",
    "glCopyTexSubImage3D",
    "glCreateProgram",
    "glCreateShader",
    "glCreateShaderProgramv",
    "glCullFace",
    "glDebugMessageCallback",
    "glDebugMessageControl",
    "glDebugMessageInsert",
    "glDeleteBuffers",
    "glDeleteFramebuffers",
    "glDeleteProgram",
    "glDeleteProgramPipelines",
    "glDeleteQueries",
    "glDeleteRenderbuffers",
    "glDeleteSamplers",
    "glDeleteShader",
    "glDeleteSync",
    "glDeleteTextures",
    "glDeleteTransformFeedbacks",
    "glDeleteVertexArrays",
    "glDepthFunc",
    "glDepthMask",
    "glDepthRangef",
    "glDetachShader",
    "glDisable",
    "glDisableVertexAttribArray",
    "glDisablei",
    "glDispatchCompute",
    "glDispatchComputeIndirect",
    "glDrawArrays",
    "glDrawArraysIndirect",
    "glDrawArraysInstanced",
    "glDrawBuffers",
    "glDrawElements",
    "glDrawElementsBaseVertex",
    "glDrawElementsIndirect",
    "glDrawElementsInstanced",
    "glDrawElementsInstancedBaseVertex",
    "glDrawRangeElements",
    "glDrawRangeElementsBaseVertex",
    "glEnable",
    "glEnableVertexAttribArray",
    "glEnablei",
    "glEndQuery",
    "glEndTransformFeedback",
    "glFenceSync",
    "glFinish",
    "glFlush",
    "glFlushMappedBufferRange",
    "glFramebufferParameteri",
    "glFramebufferRenderbuffer",
    "glFramebufferTexture",
    "glFramebufferTexture2D",
    "glFramebufferTextureLayer",
    "glFrontFace",
    "glGenBuffers",
    "glGenFramebuffers",
    "glGenProgramPipelines",
    "glGenQueries",
    "glGenRenderbuffers",
    "glGenSamplers",
    "glGenTextures",
    "glGenTransformFeedbacks",
    "glGenVertexArrays",
    "glGenerateMipmap",
    "glGetActiveAttrib",
    "glGetActiveUniform",
    "glGetActiveUniformBlockName",
    "glGetActiveUniformBlockiv",
    "glGetActiveUniformsiv",
    "glGetAttachedShaders",
    "glGetAttribLocation",
    "glGetBooleani_v",
    "glGetBooleanv",
    "glGetBufferParameteri64v",
    "glGetBufferParameteriv",
    "glGetBufferPointerv",
    "glGetDebugMessageLog",
    "glGetError",
    "glGetFloatv",
    "glGetFragDataLocation",
    "glGetFramebufferAttachmentParameteriv",
    "glGetFramebufferParameteriv",
    "glGetGraphicsResetStatus",
    "glGetInteger64i_v",
    "glGetInteger64v",
    "glGetIntegeri_v",
    "glGetIntegerv",
    "glGetInternalformativ",
    "glGetMultisamplefv",
    "glGetObjectLabel",
    "glGetObjectPtrLabel",
    "glGetPointerv",
    "glGetProgramBinary",
    "glGetProgramInfoLog",
    "glGetProgramInterfaceiv",
    "glGetProgramPipelineInfoLog",
    "glGetProgramPipelineiv",
    "glGetProgramResourceIndex",
    "glGetProgramResourceLocation",
    "glGetProgramResourceName",
    "glGetProgramResourceiv",
    "glGetProgramiv",
    "glGetQueryObjectuiv",
    "glGetQueryiv",
    "glGetRenderbufferParameteriv",
    "glGetSamplerParameterIiv",
    "glGetSamplerParameterIuiv",
    "glGetSamplerParameterfv",
    "glGetSamplerParameteriv",
    "glGetShaderInfoLog",
    "glGetShaderPrecisionFormat",
    "glGetShaderSource",
    "glGetShaderiv",
    "glGetString",
    "glGetStringi",
    "glGetSynciv",
    "glGetTexLevelParameterfv",
    "glGetTexLevelParameteriv",
    "glGetTexParameterIiv",
    "glGetTexParameterIuiv",
    "glGetTexParameterfv",
    "glGetTexParameteriv",
    "glGetTransformFeedbackVarying",
    "glGetUniformBlockIndex",
    "glGetUniformIndices",
    "glGetUniformLocation",
    "glGetUniformfv",
    "glGetUniformiv",
    "glGetUniformuiv",
    "glGetVertexAttribIiv",
    "glGetVertexAttribIuiv",
    "glGetVertexAttribPointerv",
    "glGetVertexAttribfv",
    "glGetVertexAttribiv",
    "glGetnUniformfv",
    "glGetnUniformiv",
    "glGetnUniformuiv",
    "glHint",
    "glInvalidateFramebuffer",
    "glInvalidateSubFramebuffer",
    "glIsBuffer",
    "glIsEnabled",
    "glIsEnabledi",
    "glIsFramebuffer",
    "glIsProgram",
    "glIsProgramPipeline",
    "glIsQuery",
    "glIsRenderbuffer",
    "glIsSampler",
    "glIsShader",
    "glIsSync",
    "glIsTexture",
    "glIsTransformFeedback",
    "glIsVertexArray",
    "glLineWidth",
    "glLinkProgram",
    "glMapBufferRange",
    "glMemoryBarrier",
    "glMemoryBarrierByRegion",
    "glMinSampleShading",
    "glObjectLabel",
    "glObjectPtrLabel",
    "glPatchParameteri",
    "glPauseTransformFeedback",
    "glPixelStorei",
    "glPolygonOffset",
    "glPopDebugGroup",
    "glPrimitiveBoundingBox",
    "glProgramBinary",
    "glProgramParameteri",
    "glProgramUniform1f",
    "glProgramUniform1fv",
    "glProgramUniform1i",
    "glProgramUniform1iv",
    "glProgramUniform1ui",
    "glProgramUniform1uiv",
    "glProgramUniform2f",
    "glProgramUniform2fv",
    "glProgramUniform2i",
    "glProgramUniform2iv",
    "glProgramUniform2ui",
    "glProgramUniform2uiv",
    "glProgramUniform3f",
    "glProgramUniform3fv",
    "glProgramUniform3i",
    "glProgramUniform3iv",
    "glProgramUniform3ui",
    "glProgramUniform3uiv",
    "glProgramUniform4f",
    "glProgramUniform4fv",
    "glProgramUniform4i",
    "glProgramUniform4iv",
    "glProgramUniform4ui",
    "glProgramUniform4uiv",
    "glProgramUniformMatrix2fv",
    "glProgramUniformMatrix2x3fv",
    "glProgramUniformMatrix2x4fv",
    "glProgramUniformMatrix3fv",
    "glProgramUniformMatrix3x2fv",
    "glProgramUniformMatrix3x4fv",
    "glProgramUniformMatrix4fv",
    "glProgramUniformMatrix4x2fv",
    "glProgramUniformMatrix4x3fv",
    "glPushDebugGroup",
    "glReadBuffer",
    "glReadPixels",
    "glReadnPixels",
    "glReleaseShaderCompiler",
    "glRenderbufferStorage",
    "glRenderbufferStorageMultisample",
    "glResumeTransformFeedback",
    "glSampleCoverage",
    "glSampleMaski",
    "glSamplerParameterIiv",
    "glSamplerParameterIuiv",
    "glSamplerParameterf",
    "glSamplerParameterfv",
    "glSamplerParameteri",
    "glSamplerParameteriv",
    "glScissor",
    "glShaderBinary",
    "glShaderSource",
    "glStencilFunc",
    "glStencilFuncSeparate",
    "glStencilMask",
    "glStencilMaskSeparate",
    "glStencilOp",
    "glStencilOpSeparate",
    "glTexBuffer",
    "glTexBufferRange",
    "glTexImage2D",
    "glTexImage3D",
    "glTexStorage2D",
    "glTexStorage2DMultisample",
    "glTexStorage3D",
    "glTexStorage3DMultisample",
    "glTexSubImage2D",
    "glTexSubImage3D",
    "glTransformFeedbackVaryings",
    "glUniform1f",
    "glUniform1fv",
    "glUniform1i",
    "glUniform1iv",
    "glUniform1ui",
    "glUniform1uiv",
    "glUniform2f",
    "glUniform2fv",
    "glUniform2i",
    "glUniform2iv",
    "glUniform2ui",
    "glUniform2uiv",
    "glUniform3f",
    "glUniform3fv",
    "glUniform3i",
    "glUniform3iv",
    "glUniform3ui",
    "glUniform3uiv",
    "glUniform4f",
    "glUniform4fv",
    "glUniform4i",
    "glUniform4iv",
    "glUniform4ui",
    "glUniform4uiv",
    "glUniformBlockBinding",
    "glUniformMatrix2fv",
    "glUniformMatrix2x3fv",
    "glUniformMatrix2x4fv",
    "glUniformMatrix3fv",
    "glUniformMatrix3x2fv",
    "glUniformMatrix3x4fv",
    "glUniformMatrix4fv",
    "glUniformMatrix4x2fv",
    "glUniformMatrix4x3fv",
    "glUnmapBuffer",
    "glUseProgram",
    "glUseProgramStages",
    "glValidateProgram",
    "glValidateProgramPipeline",
    "glVertexAttrib1f",
    "glVertexAttrib1fv",
    "glVertexAttrib2f",
    "glVertexAttrib2fv",
    "glVertexAttrib3f",
    "glVertexAttrib3fv",
    "glVertexAttrib4f",
    "glVertexAttrib4fv",
    "glVertexAttribBinding",
    "glVertexAttribDivisor",
    "glVertexAttribFormat",
    "glVertexAttribI4i",
    "glVertexAttribI4iv",
    "glVertexAttribI4ui",
    "glVertexAttribI4uiv",
    "glVertexAttribIFormat",
    "glVertexAttribIPointer",
    "glVertexAttribPointer",
    "glVertexBindingDivisor",
    "glViewport",
    "glWaitSync",
};
static void init_eglimage_hooks(void);
__attribute__((constructor)) static void init_table(void) {
    dlopen(LIB_DIR "/libshim_cappu.so", RTLD_NOW | RTLD_GLOBAL);
    g_real_handle = dlopen(LIB_DIR "/egl/libGLESv2_mtk.so", RTLD_NOW | RTLD_LOCAL);
    if (!g_real_handle) return;
    for (int i = 0; i < 352; i++) {
        g_gles2_tbl[i] = dlsym(g_real_handle, g_names[i]);
    }
    init_eglimage_hooks();
}
#if defined(__aarch64__)
__asm__(
    ".globl glActiveShaderProgram\n\t.type glActiveShaderProgram, %function\nglActiveShaderProgram:\n\tadrp x16, g_gles2_tbl+0\n\tldr x16, [x16, :lo12:g_gles2_tbl+0]\n\tbr x16\n"
    ".globl glActiveTexture\n\t.type glActiveTexture, %function\nglActiveTexture:\n\tadrp x16, g_gles2_tbl+8\n\tldr x16, [x16, :lo12:g_gles2_tbl+8]\n\tbr x16\n"
    ".globl glAttachShader\n\t.type glAttachShader, %function\nglAttachShader:\n\tadrp x16, g_gles2_tbl+16\n\tldr x16, [x16, :lo12:g_gles2_tbl+16]\n\tbr x16\n"
    ".globl glBeginQuery\n\t.type glBeginQuery, %function\nglBeginQuery:\n\tadrp x16, g_gles2_tbl+24\n\tldr x16, [x16, :lo12:g_gles2_tbl+24]\n\tbr x16\n"
    ".globl glBeginTransformFeedback\n\t.type glBeginTransformFeedback, %function\nglBeginTransformFeedback:\n\tadrp x16, g_gles2_tbl+32\n\tldr x16, [x16, :lo12:g_gles2_tbl+32]\n\tbr x16\n"
    ".globl glBindAttribLocation\n\t.type glBindAttribLocation, %function\nglBindAttribLocation:\n\tadrp x16, g_gles2_tbl+40\n\tldr x16, [x16, :lo12:g_gles2_tbl+40]\n\tbr x16\n"
    ".globl glBindBuffer\n\t.type glBindBuffer, %function\nglBindBuffer:\n\tadrp x16, g_gles2_tbl+48\n\tldr x16, [x16, :lo12:g_gles2_tbl+48]\n\tbr x16\n"
    ".globl glBindBufferBase\n\t.type glBindBufferBase, %function\nglBindBufferBase:\n\tadrp x16, g_gles2_tbl+56\n\tldr x16, [x16, :lo12:g_gles2_tbl+56]\n\tbr x16\n"
    ".globl glBindBufferRange\n\t.type glBindBufferRange, %function\nglBindBufferRange:\n\tadrp x16, g_gles2_tbl+64\n\tldr x16, [x16, :lo12:g_gles2_tbl+64]\n\tbr x16\n"
    ".globl glBindFramebuffer\n\t.type glBindFramebuffer, %function\nglBindFramebuffer:\n\tadrp x16, g_gles2_tbl+72\n\tldr x16, [x16, :lo12:g_gles2_tbl+72]\n\tbr x16\n"
    ".globl glBindImageTexture\n\t.type glBindImageTexture, %function\nglBindImageTexture:\n\tadrp x16, g_gles2_tbl+80\n\tldr x16, [x16, :lo12:g_gles2_tbl+80]\n\tbr x16\n"
    ".globl glBindProgramPipeline\n\t.type glBindProgramPipeline, %function\nglBindProgramPipeline:\n\tadrp x16, g_gles2_tbl+88\n\tldr x16, [x16, :lo12:g_gles2_tbl+88]\n\tbr x16\n"
    ".globl glBindRenderbuffer\n\t.type glBindRenderbuffer, %function\nglBindRenderbuffer:\n\tadrp x16, g_gles2_tbl+96\n\tldr x16, [x16, :lo12:g_gles2_tbl+96]\n\tbr x16\n"
    ".globl glBindSampler\n\t.type glBindSampler, %function\nglBindSampler:\n\tadrp x16, g_gles2_tbl+104\n\tldr x16, [x16, :lo12:g_gles2_tbl+104]\n\tbr x16\n"
    ".globl glBindTexture\n\t.type glBindTexture, %function\nglBindTexture:\n\tadrp x16, g_gles2_tbl+112\n\tldr x16, [x16, :lo12:g_gles2_tbl+112]\n\tbr x16\n"
    ".globl glBindTransformFeedback\n\t.type glBindTransformFeedback, %function\nglBindTransformFeedback:\n\tadrp x16, g_gles2_tbl+120\n\tldr x16, [x16, :lo12:g_gles2_tbl+120]\n\tbr x16\n"
    ".globl glBindVertexArray\n\t.type glBindVertexArray, %function\nglBindVertexArray:\n\tadrp x16, g_gles2_tbl+128\n\tldr x16, [x16, :lo12:g_gles2_tbl+128]\n\tbr x16\n"
    ".globl glBindVertexBuffer\n\t.type glBindVertexBuffer, %function\nglBindVertexBuffer:\n\tadrp x16, g_gles2_tbl+136\n\tldr x16, [x16, :lo12:g_gles2_tbl+136]\n\tbr x16\n"
    ".globl glBlendBarrier\n\t.type glBlendBarrier, %function\nglBlendBarrier:\n\tadrp x16, g_gles2_tbl+144\n\tldr x16, [x16, :lo12:g_gles2_tbl+144]\n\tbr x16\n"
    ".globl glBlendColor\n\t.type glBlendColor, %function\nglBlendColor:\n\tadrp x16, g_gles2_tbl+152\n\tldr x16, [x16, :lo12:g_gles2_tbl+152]\n\tbr x16\n"
    ".globl glBlendEquation\n\t.type glBlendEquation, %function\nglBlendEquation:\n\tadrp x16, g_gles2_tbl+160\n\tldr x16, [x16, :lo12:g_gles2_tbl+160]\n\tbr x16\n"
    ".globl glBlendEquationSeparate\n\t.type glBlendEquationSeparate, %function\nglBlendEquationSeparate:\n\tadrp x16, g_gles2_tbl+168\n\tldr x16, [x16, :lo12:g_gles2_tbl+168]\n\tbr x16\n"
    ".globl glBlendEquationSeparatei\n\t.type glBlendEquationSeparatei, %function\nglBlendEquationSeparatei:\n\tadrp x16, g_gles2_tbl+176\n\tldr x16, [x16, :lo12:g_gles2_tbl+176]\n\tbr x16\n"
    ".globl glBlendEquationi\n\t.type glBlendEquationi, %function\nglBlendEquationi:\n\tadrp x16, g_gles2_tbl+184\n\tldr x16, [x16, :lo12:g_gles2_tbl+184]\n\tbr x16\n"
    ".globl glBlendFunc\n\t.type glBlendFunc, %function\nglBlendFunc:\n\tadrp x16, g_gles2_tbl+192\n\tldr x16, [x16, :lo12:g_gles2_tbl+192]\n\tbr x16\n"
    ".globl glBlendFuncSeparate\n\t.type glBlendFuncSeparate, %function\nglBlendFuncSeparate:\n\tadrp x16, g_gles2_tbl+200\n\tldr x16, [x16, :lo12:g_gles2_tbl+200]\n\tbr x16\n"
    ".globl glBlendFuncSeparatei\n\t.type glBlendFuncSeparatei, %function\nglBlendFuncSeparatei:\n\tadrp x16, g_gles2_tbl+208\n\tldr x16, [x16, :lo12:g_gles2_tbl+208]\n\tbr x16\n"
    ".globl glBlendFunci\n\t.type glBlendFunci, %function\nglBlendFunci:\n\tadrp x16, g_gles2_tbl+216\n\tldr x16, [x16, :lo12:g_gles2_tbl+216]\n\tbr x16\n"
    ".globl glBlitFramebuffer\n\t.type glBlitFramebuffer, %function\nglBlitFramebuffer:\n\tadrp x16, g_gles2_tbl+224\n\tldr x16, [x16, :lo12:g_gles2_tbl+224]\n\tbr x16\n"
    ".globl glBufferData\n\t.type glBufferData, %function\nglBufferData:\n\tadrp x16, g_gles2_tbl+232\n\tldr x16, [x16, :lo12:g_gles2_tbl+232]\n\tbr x16\n"
    ".globl glBufferSubData\n\t.type glBufferSubData, %function\nglBufferSubData:\n\tadrp x16, g_gles2_tbl+240\n\tldr x16, [x16, :lo12:g_gles2_tbl+240]\n\tbr x16\n"
    ".globl glCheckFramebufferStatus\n\t.type glCheckFramebufferStatus, %function\nglCheckFramebufferStatus:\n\tadrp x16, g_gles2_tbl+248\n\tldr x16, [x16, :lo12:g_gles2_tbl+248]\n\tbr x16\n"
    ".globl glClear\n\t.type glClear, %function\nglClear:\n\tadrp x16, g_gles2_tbl+256\n\tldr x16, [x16, :lo12:g_gles2_tbl+256]\n\tbr x16\n"
    ".globl glClearBufferfi\n\t.type glClearBufferfi, %function\nglClearBufferfi:\n\tadrp x16, g_gles2_tbl+264\n\tldr x16, [x16, :lo12:g_gles2_tbl+264]\n\tbr x16\n"
    ".globl glClearBufferfv\n\t.type glClearBufferfv, %function\nglClearBufferfv:\n\tadrp x16, g_gles2_tbl+272\n\tldr x16, [x16, :lo12:g_gles2_tbl+272]\n\tbr x16\n"
    ".globl glClearBufferiv\n\t.type glClearBufferiv, %function\nglClearBufferiv:\n\tadrp x16, g_gles2_tbl+280\n\tldr x16, [x16, :lo12:g_gles2_tbl+280]\n\tbr x16\n"
    ".globl glClearBufferuiv\n\t.type glClearBufferuiv, %function\nglClearBufferuiv:\n\tadrp x16, g_gles2_tbl+288\n\tldr x16, [x16, :lo12:g_gles2_tbl+288]\n\tbr x16\n"
    ".globl glClearColor\n\t.type glClearColor, %function\nglClearColor:\n\tadrp x16, g_gles2_tbl+296\n\tldr x16, [x16, :lo12:g_gles2_tbl+296]\n\tbr x16\n"
    ".globl glClearDepthf\n\t.type glClearDepthf, %function\nglClearDepthf:\n\tadrp x16, g_gles2_tbl+304\n\tldr x16, [x16, :lo12:g_gles2_tbl+304]\n\tbr x16\n"
    ".globl glClearStencil\n\t.type glClearStencil, %function\nglClearStencil:\n\tadrp x16, g_gles2_tbl+312\n\tldr x16, [x16, :lo12:g_gles2_tbl+312]\n\tbr x16\n"
    ".globl glClientWaitSync\n\t.type glClientWaitSync, %function\nglClientWaitSync:\n\tadrp x16, g_gles2_tbl+320\n\tldr x16, [x16, :lo12:g_gles2_tbl+320]\n\tbr x16\n"
    ".globl glColorMask\n\t.type glColorMask, %function\nglColorMask:\n\tadrp x16, g_gles2_tbl+328\n\tldr x16, [x16, :lo12:g_gles2_tbl+328]\n\tbr x16\n"
    ".globl glColorMaski\n\t.type glColorMaski, %function\nglColorMaski:\n\tadrp x16, g_gles2_tbl+336\n\tldr x16, [x16, :lo12:g_gles2_tbl+336]\n\tbr x16\n"
    ".globl glCompileShader\n\t.type glCompileShader, %function\nglCompileShader:\n\tadrp x16, g_gles2_tbl+344\n\tldr x16, [x16, :lo12:g_gles2_tbl+344]\n\tbr x16\n"
    ".globl glCompressedTexImage2D\n\t.type glCompressedTexImage2D, %function\nglCompressedTexImage2D:\n\tadrp x16, g_gles2_tbl+352\n\tldr x16, [x16, :lo12:g_gles2_tbl+352]\n\tbr x16\n"
    ".globl glCompressedTexImage3D\n\t.type glCompressedTexImage3D, %function\nglCompressedTexImage3D:\n\tadrp x16, g_gles2_tbl+360\n\tldr x16, [x16, :lo12:g_gles2_tbl+360]\n\tbr x16\n"
    ".globl glCompressedTexSubImage2D\n\t.type glCompressedTexSubImage2D, %function\nglCompressedTexSubImage2D:\n\tadrp x16, g_gles2_tbl+368\n\tldr x16, [x16, :lo12:g_gles2_tbl+368]\n\tbr x16\n"
    ".globl glCompressedTexSubImage3D\n\t.type glCompressedTexSubImage3D, %function\nglCompressedTexSubImage3D:\n\tadrp x16, g_gles2_tbl+376\n\tldr x16, [x16, :lo12:g_gles2_tbl+376]\n\tbr x16\n"
    ".globl glCopyBufferSubData\n\t.type glCopyBufferSubData, %function\nglCopyBufferSubData:\n\tadrp x16, g_gles2_tbl+384\n\tldr x16, [x16, :lo12:g_gles2_tbl+384]\n\tbr x16\n"
    ".globl glCopyImageSubData\n\t.type glCopyImageSubData, %function\nglCopyImageSubData:\n\tadrp x16, g_gles2_tbl+392\n\tldr x16, [x16, :lo12:g_gles2_tbl+392]\n\tbr x16\n"
    ".globl glCopyTexImage2D\n\t.type glCopyTexImage2D, %function\nglCopyTexImage2D:\n\tadrp x16, g_gles2_tbl+400\n\tldr x16, [x16, :lo12:g_gles2_tbl+400]\n\tbr x16\n"
    ".globl glCopyTexSubImage2D\n\t.type glCopyTexSubImage2D, %function\nglCopyTexSubImage2D:\n\tadrp x16, g_gles2_tbl+408\n\tldr x16, [x16, :lo12:g_gles2_tbl+408]\n\tbr x16\n"
    ".globl glCopyTexSubImage3D\n\t.type glCopyTexSubImage3D, %function\nglCopyTexSubImage3D:\n\tadrp x16, g_gles2_tbl+416\n\tldr x16, [x16, :lo12:g_gles2_tbl+416]\n\tbr x16\n"
    ".globl glCreateProgram\n\t.type glCreateProgram, %function\nglCreateProgram:\n\tadrp x16, g_gles2_tbl+424\n\tldr x16, [x16, :lo12:g_gles2_tbl+424]\n\tbr x16\n"
    ".globl glCreateShader\n\t.type glCreateShader, %function\nglCreateShader:\n\tadrp x16, g_gles2_tbl+432\n\tldr x16, [x16, :lo12:g_gles2_tbl+432]\n\tbr x16\n"
    ".globl glCreateShaderProgramv\n\t.type glCreateShaderProgramv, %function\nglCreateShaderProgramv:\n\tadrp x16, g_gles2_tbl+440\n\tldr x16, [x16, :lo12:g_gles2_tbl+440]\n\tbr x16\n"
    ".globl glCullFace\n\t.type glCullFace, %function\nglCullFace:\n\tadrp x16, g_gles2_tbl+448\n\tldr x16, [x16, :lo12:g_gles2_tbl+448]\n\tbr x16\n"
    ".globl glDebugMessageCallback\n\t.type glDebugMessageCallback, %function\nglDebugMessageCallback:\n\tadrp x16, g_gles2_tbl+456\n\tldr x16, [x16, :lo12:g_gles2_tbl+456]\n\tbr x16\n"
    ".globl glDebugMessageControl\n\t.type glDebugMessageControl, %function\nglDebugMessageControl:\n\tadrp x16, g_gles2_tbl+464\n\tldr x16, [x16, :lo12:g_gles2_tbl+464]\n\tbr x16\n"
    ".globl glDebugMessageInsert\n\t.type glDebugMessageInsert, %function\nglDebugMessageInsert:\n\tadrp x16, g_gles2_tbl+472\n\tldr x16, [x16, :lo12:g_gles2_tbl+472]\n\tbr x16\n"
    ".globl glDeleteBuffers\n\t.type glDeleteBuffers, %function\nglDeleteBuffers:\n\tadrp x16, g_gles2_tbl+480\n\tldr x16, [x16, :lo12:g_gles2_tbl+480]\n\tbr x16\n"
    ".globl glDeleteFramebuffers\n\t.type glDeleteFramebuffers, %function\nglDeleteFramebuffers:\n\tadrp x16, g_gles2_tbl+488\n\tldr x16, [x16, :lo12:g_gles2_tbl+488]\n\tbr x16\n"
    ".globl glDeleteProgram\n\t.type glDeleteProgram, %function\nglDeleteProgram:\n\tadrp x16, g_gles2_tbl+496\n\tldr x16, [x16, :lo12:g_gles2_tbl+496]\n\tbr x16\n"
    ".globl glDeleteProgramPipelines\n\t.type glDeleteProgramPipelines, %function\nglDeleteProgramPipelines:\n\tadrp x16, g_gles2_tbl+504\n\tldr x16, [x16, :lo12:g_gles2_tbl+504]\n\tbr x16\n"
    ".globl glDeleteQueries\n\t.type glDeleteQueries, %function\nglDeleteQueries:\n\tadrp x16, g_gles2_tbl+512\n\tldr x16, [x16, :lo12:g_gles2_tbl+512]\n\tbr x16\n"
    ".globl glDeleteRenderbuffers\n\t.type glDeleteRenderbuffers, %function\nglDeleteRenderbuffers:\n\tadrp x16, g_gles2_tbl+520\n\tldr x16, [x16, :lo12:g_gles2_tbl+520]\n\tbr x16\n"
    ".globl glDeleteSamplers\n\t.type glDeleteSamplers, %function\nglDeleteSamplers:\n\tadrp x16, g_gles2_tbl+528\n\tldr x16, [x16, :lo12:g_gles2_tbl+528]\n\tbr x16\n"
    ".globl glDeleteShader\n\t.type glDeleteShader, %function\nglDeleteShader:\n\tadrp x16, g_gles2_tbl+536\n\tldr x16, [x16, :lo12:g_gles2_tbl+536]\n\tbr x16\n"
    ".globl glDeleteSync\n\t.type glDeleteSync, %function\nglDeleteSync:\n\tadrp x16, g_gles2_tbl+544\n\tldr x16, [x16, :lo12:g_gles2_tbl+544]\n\tbr x16\n"
    ".globl glDeleteTextures\n\t.type glDeleteTextures, %function\nglDeleteTextures:\n\tadrp x16, g_gles2_tbl+552\n\tldr x16, [x16, :lo12:g_gles2_tbl+552]\n\tbr x16\n"
    ".globl glDeleteTransformFeedbacks\n\t.type glDeleteTransformFeedbacks, %function\nglDeleteTransformFeedbacks:\n\tadrp x16, g_gles2_tbl+560\n\tldr x16, [x16, :lo12:g_gles2_tbl+560]\n\tbr x16\n"
    ".globl glDeleteVertexArrays\n\t.type glDeleteVertexArrays, %function\nglDeleteVertexArrays:\n\tadrp x16, g_gles2_tbl+568\n\tldr x16, [x16, :lo12:g_gles2_tbl+568]\n\tbr x16\n"
    ".globl glDepthFunc\n\t.type glDepthFunc, %function\nglDepthFunc:\n\tadrp x16, g_gles2_tbl+576\n\tldr x16, [x16, :lo12:g_gles2_tbl+576]\n\tbr x16\n"
    ".globl glDepthMask\n\t.type glDepthMask, %function\nglDepthMask:\n\tadrp x16, g_gles2_tbl+584\n\tldr x16, [x16, :lo12:g_gles2_tbl+584]\n\tbr x16\n"
    ".globl glDepthRangef\n\t.type glDepthRangef, %function\nglDepthRangef:\n\tadrp x16, g_gles2_tbl+592\n\tldr x16, [x16, :lo12:g_gles2_tbl+592]\n\tbr x16\n"
    ".globl glDetachShader\n\t.type glDetachShader, %function\nglDetachShader:\n\tadrp x16, g_gles2_tbl+600\n\tldr x16, [x16, :lo12:g_gles2_tbl+600]\n\tbr x16\n"
    ".globl glDisable\n\t.type glDisable, %function\nglDisable:\n\tadrp x16, g_gles2_tbl+608\n\tldr x16, [x16, :lo12:g_gles2_tbl+608]\n\tbr x16\n"
    ".globl glDisableVertexAttribArray\n\t.type glDisableVertexAttribArray, %function\nglDisableVertexAttribArray:\n\tadrp x16, g_gles2_tbl+616\n\tldr x16, [x16, :lo12:g_gles2_tbl+616]\n\tbr x16\n"
    ".globl glDisablei\n\t.type glDisablei, %function\nglDisablei:\n\tadrp x16, g_gles2_tbl+624\n\tldr x16, [x16, :lo12:g_gles2_tbl+624]\n\tbr x16\n"
    ".globl glDispatchCompute\n\t.type glDispatchCompute, %function\nglDispatchCompute:\n\tadrp x16, g_gles2_tbl+632\n\tldr x16, [x16, :lo12:g_gles2_tbl+632]\n\tbr x16\n"
    ".globl glDispatchComputeIndirect\n\t.type glDispatchComputeIndirect, %function\nglDispatchComputeIndirect:\n\tadrp x16, g_gles2_tbl+640\n\tldr x16, [x16, :lo12:g_gles2_tbl+640]\n\tbr x16\n"
    ".globl glDrawArrays\n\t.type glDrawArrays, %function\nglDrawArrays:\n\tadrp x16, g_gles2_tbl+648\n\tldr x16, [x16, :lo12:g_gles2_tbl+648]\n\tbr x16\n"
    ".globl glDrawArraysIndirect\n\t.type glDrawArraysIndirect, %function\nglDrawArraysIndirect:\n\tadrp x16, g_gles2_tbl+656\n\tldr x16, [x16, :lo12:g_gles2_tbl+656]\n\tbr x16\n"
    ".globl glDrawArraysInstanced\n\t.type glDrawArraysInstanced, %function\nglDrawArraysInstanced:\n\tadrp x16, g_gles2_tbl+664\n\tldr x16, [x16, :lo12:g_gles2_tbl+664]\n\tbr x16\n"
    ".globl glDrawBuffers\n\t.type glDrawBuffers, %function\nglDrawBuffers:\n\tadrp x16, g_gles2_tbl+672\n\tldr x16, [x16, :lo12:g_gles2_tbl+672]\n\tbr x16\n"
    ".globl glDrawElements\n\t.type glDrawElements, %function\nglDrawElements:\n\tadrp x16, g_gles2_tbl+680\n\tldr x16, [x16, :lo12:g_gles2_tbl+680]\n\tbr x16\n"
    ".globl glDrawElementsBaseVertex\n\t.type glDrawElementsBaseVertex, %function\nglDrawElementsBaseVertex:\n\tadrp x16, g_gles2_tbl+688\n\tldr x16, [x16, :lo12:g_gles2_tbl+688]\n\tbr x16\n"
    ".globl glDrawElementsIndirect\n\t.type glDrawElementsIndirect, %function\nglDrawElementsIndirect:\n\tadrp x16, g_gles2_tbl+696\n\tldr x16, [x16, :lo12:g_gles2_tbl+696]\n\tbr x16\n"
    ".globl glDrawElementsInstanced\n\t.type glDrawElementsInstanced, %function\nglDrawElementsInstanced:\n\tadrp x16, g_gles2_tbl+704\n\tldr x16, [x16, :lo12:g_gles2_tbl+704]\n\tbr x16\n"
    ".globl glDrawElementsInstancedBaseVertex\n\t.type glDrawElementsInstancedBaseVertex, %function\nglDrawElementsInstancedBaseVertex:\n\tadrp x16, g_gles2_tbl+712\n\tldr x16, [x16, :lo12:g_gles2_tbl+712]\n\tbr x16\n"
    ".globl glDrawRangeElements\n\t.type glDrawRangeElements, %function\nglDrawRangeElements:\n\tadrp x16, g_gles2_tbl+720\n\tldr x16, [x16, :lo12:g_gles2_tbl+720]\n\tbr x16\n"
    ".globl glDrawRangeElementsBaseVertex\n\t.type glDrawRangeElementsBaseVertex, %function\nglDrawRangeElementsBaseVertex:\n\tadrp x16, g_gles2_tbl+728\n\tldr x16, [x16, :lo12:g_gles2_tbl+728]\n\tbr x16\n"
    ".globl glEnable\n\t.type glEnable, %function\nglEnable:\n\tadrp x16, g_gles2_tbl+736\n\tldr x16, [x16, :lo12:g_gles2_tbl+736]\n\tbr x16\n"
    ".globl glEnableVertexAttribArray\n\t.type glEnableVertexAttribArray, %function\nglEnableVertexAttribArray:\n\tadrp x16, g_gles2_tbl+744\n\tldr x16, [x16, :lo12:g_gles2_tbl+744]\n\tbr x16\n"
    ".globl glEnablei\n\t.type glEnablei, %function\nglEnablei:\n\tadrp x16, g_gles2_tbl+752\n\tldr x16, [x16, :lo12:g_gles2_tbl+752]\n\tbr x16\n"
    ".globl glEndQuery\n\t.type glEndQuery, %function\nglEndQuery:\n\tadrp x16, g_gles2_tbl+760\n\tldr x16, [x16, :lo12:g_gles2_tbl+760]\n\tbr x16\n"
    ".globl glEndTransformFeedback\n\t.type glEndTransformFeedback, %function\nglEndTransformFeedback:\n\tadrp x16, g_gles2_tbl+768\n\tldr x16, [x16, :lo12:g_gles2_tbl+768]\n\tbr x16\n"
    ".globl glFenceSync\n\t.type glFenceSync, %function\nglFenceSync:\n\tadrp x16, g_gles2_tbl+776\n\tldr x16, [x16, :lo12:g_gles2_tbl+776]\n\tbr x16\n"
    ".globl glFinish\n\t.type glFinish, %function\nglFinish:\n\tadrp x16, g_gles2_tbl+784\n\tldr x16, [x16, :lo12:g_gles2_tbl+784]\n\tbr x16\n"
    ".globl glFlush\n\t.type glFlush, %function\nglFlush:\n\tadrp x16, g_gles2_tbl+792\n\tldr x16, [x16, :lo12:g_gles2_tbl+792]\n\tbr x16\n"
    ".globl glFlushMappedBufferRange\n\t.type glFlushMappedBufferRange, %function\nglFlushMappedBufferRange:\n\tadrp x16, g_gles2_tbl+800\n\tldr x16, [x16, :lo12:g_gles2_tbl+800]\n\tbr x16\n"
    ".globl glFramebufferParameteri\n\t.type glFramebufferParameteri, %function\nglFramebufferParameteri:\n\tadrp x16, g_gles2_tbl+808\n\tldr x16, [x16, :lo12:g_gles2_tbl+808]\n\tbr x16\n"
    ".globl glFramebufferRenderbuffer\n\t.type glFramebufferRenderbuffer, %function\nglFramebufferRenderbuffer:\n\tadrp x16, g_gles2_tbl+816\n\tldr x16, [x16, :lo12:g_gles2_tbl+816]\n\tbr x16\n"
    ".globl glFramebufferTexture\n\t.type glFramebufferTexture, %function\nglFramebufferTexture:\n\tadrp x16, g_gles2_tbl+824\n\tldr x16, [x16, :lo12:g_gles2_tbl+824]\n\tbr x16\n"
    ".globl glFramebufferTexture2D\n\t.type glFramebufferTexture2D, %function\nglFramebufferTexture2D:\n\tadrp x16, g_gles2_tbl+832\n\tldr x16, [x16, :lo12:g_gles2_tbl+832]\n\tbr x16\n"
    ".globl glFramebufferTextureLayer\n\t.type glFramebufferTextureLayer, %function\nglFramebufferTextureLayer:\n\tadrp x16, g_gles2_tbl+840\n\tldr x16, [x16, :lo12:g_gles2_tbl+840]\n\tbr x16\n"
    ".globl glFrontFace\n\t.type glFrontFace, %function\nglFrontFace:\n\tadrp x16, g_gles2_tbl+848\n\tldr x16, [x16, :lo12:g_gles2_tbl+848]\n\tbr x16\n"
    ".globl glGenBuffers\n\t.type glGenBuffers, %function\nglGenBuffers:\n\tadrp x16, g_gles2_tbl+856\n\tldr x16, [x16, :lo12:g_gles2_tbl+856]\n\tbr x16\n"
    ".globl glGenFramebuffers\n\t.type glGenFramebuffers, %function\nglGenFramebuffers:\n\tadrp x16, g_gles2_tbl+864\n\tldr x16, [x16, :lo12:g_gles2_tbl+864]\n\tbr x16\n"
    ".globl glGenProgramPipelines\n\t.type glGenProgramPipelines, %function\nglGenProgramPipelines:\n\tadrp x16, g_gles2_tbl+872\n\tldr x16, [x16, :lo12:g_gles2_tbl+872]\n\tbr x16\n"
    ".globl glGenQueries\n\t.type glGenQueries, %function\nglGenQueries:\n\tadrp x16, g_gles2_tbl+880\n\tldr x16, [x16, :lo12:g_gles2_tbl+880]\n\tbr x16\n"
    ".globl glGenRenderbuffers\n\t.type glGenRenderbuffers, %function\nglGenRenderbuffers:\n\tadrp x16, g_gles2_tbl+888\n\tldr x16, [x16, :lo12:g_gles2_tbl+888]\n\tbr x16\n"
    ".globl glGenSamplers\n\t.type glGenSamplers, %function\nglGenSamplers:\n\tadrp x16, g_gles2_tbl+896\n\tldr x16, [x16, :lo12:g_gles2_tbl+896]\n\tbr x16\n"
    ".globl glGenTextures\n\t.type glGenTextures, %function\nglGenTextures:\n\tadrp x16, g_gles2_tbl+904\n\tldr x16, [x16, :lo12:g_gles2_tbl+904]\n\tbr x16\n"
    ".globl glGenTransformFeedbacks\n\t.type glGenTransformFeedbacks, %function\nglGenTransformFeedbacks:\n\tadrp x16, g_gles2_tbl+912\n\tldr x16, [x16, :lo12:g_gles2_tbl+912]\n\tbr x16\n"
    ".globl glGenVertexArrays\n\t.type glGenVertexArrays, %function\nglGenVertexArrays:\n\tadrp x16, g_gles2_tbl+920\n\tldr x16, [x16, :lo12:g_gles2_tbl+920]\n\tbr x16\n"
    ".globl glGenerateMipmap\n\t.type glGenerateMipmap, %function\nglGenerateMipmap:\n\tadrp x16, g_gles2_tbl+928\n\tldr x16, [x16, :lo12:g_gles2_tbl+928]\n\tbr x16\n"
    ".globl glGetActiveAttrib\n\t.type glGetActiveAttrib, %function\nglGetActiveAttrib:\n\tadrp x16, g_gles2_tbl+936\n\tldr x16, [x16, :lo12:g_gles2_tbl+936]\n\tbr x16\n"
    ".globl glGetActiveUniform\n\t.type glGetActiveUniform, %function\nglGetActiveUniform:\n\tadrp x16, g_gles2_tbl+944\n\tldr x16, [x16, :lo12:g_gles2_tbl+944]\n\tbr x16\n"
    ".globl glGetActiveUniformBlockName\n\t.type glGetActiveUniformBlockName, %function\nglGetActiveUniformBlockName:\n\tadrp x16, g_gles2_tbl+952\n\tldr x16, [x16, :lo12:g_gles2_tbl+952]\n\tbr x16\n"
    ".globl glGetActiveUniformBlockiv\n\t.type glGetActiveUniformBlockiv, %function\nglGetActiveUniformBlockiv:\n\tadrp x16, g_gles2_tbl+960\n\tldr x16, [x16, :lo12:g_gles2_tbl+960]\n\tbr x16\n"
    ".globl glGetActiveUniformsiv\n\t.type glGetActiveUniformsiv, %function\nglGetActiveUniformsiv:\n\tadrp x16, g_gles2_tbl+968\n\tldr x16, [x16, :lo12:g_gles2_tbl+968]\n\tbr x16\n"
    ".globl glGetAttachedShaders\n\t.type glGetAttachedShaders, %function\nglGetAttachedShaders:\n\tadrp x16, g_gles2_tbl+976\n\tldr x16, [x16, :lo12:g_gles2_tbl+976]\n\tbr x16\n"
    ".globl glGetAttribLocation\n\t.type glGetAttribLocation, %function\nglGetAttribLocation:\n\tadrp x16, g_gles2_tbl+984\n\tldr x16, [x16, :lo12:g_gles2_tbl+984]\n\tbr x16\n"
    ".globl glGetBooleani_v\n\t.type glGetBooleani_v, %function\nglGetBooleani_v:\n\tadrp x16, g_gles2_tbl+992\n\tldr x16, [x16, :lo12:g_gles2_tbl+992]\n\tbr x16\n"
    ".globl glGetBooleanv\n\t.type glGetBooleanv, %function\nglGetBooleanv:\n\tadrp x16, g_gles2_tbl+1000\n\tldr x16, [x16, :lo12:g_gles2_tbl+1000]\n\tbr x16\n"
    ".globl glGetBufferParameteri64v\n\t.type glGetBufferParameteri64v, %function\nglGetBufferParameteri64v:\n\tadrp x16, g_gles2_tbl+1008\n\tldr x16, [x16, :lo12:g_gles2_tbl+1008]\n\tbr x16\n"
    ".globl glGetBufferParameteriv\n\t.type glGetBufferParameteriv, %function\nglGetBufferParameteriv:\n\tadrp x16, g_gles2_tbl+1016\n\tldr x16, [x16, :lo12:g_gles2_tbl+1016]\n\tbr x16\n"
    ".globl glGetBufferPointerv\n\t.type glGetBufferPointerv, %function\nglGetBufferPointerv:\n\tadrp x16, g_gles2_tbl+1024\n\tldr x16, [x16, :lo12:g_gles2_tbl+1024]\n\tbr x16\n"
    ".globl glGetDebugMessageLog\n\t.type glGetDebugMessageLog, %function\nglGetDebugMessageLog:\n\tadrp x16, g_gles2_tbl+1032\n\tldr x16, [x16, :lo12:g_gles2_tbl+1032]\n\tbr x16\n"
    ".globl glGetError\n\t.type glGetError, %function\nglGetError:\n\tadrp x16, g_gles2_tbl+1040\n\tldr x16, [x16, :lo12:g_gles2_tbl+1040]\n\tbr x16\n"
    ".globl glGetFloatv\n\t.type glGetFloatv, %function\nglGetFloatv:\n\tadrp x16, g_gles2_tbl+1048\n\tldr x16, [x16, :lo12:g_gles2_tbl+1048]\n\tbr x16\n"
    ".globl glGetFragDataLocation\n\t.type glGetFragDataLocation, %function\nglGetFragDataLocation:\n\tadrp x16, g_gles2_tbl+1056\n\tldr x16, [x16, :lo12:g_gles2_tbl+1056]\n\tbr x16\n"
    ".globl glGetFramebufferAttachmentParameteriv\n\t.type glGetFramebufferAttachmentParameteriv, %function\nglGetFramebufferAttachmentParameteriv:\n\tadrp x16, g_gles2_tbl+1064\n\tldr x16, [x16, :lo12:g_gles2_tbl+1064]\n\tbr x16\n"
    ".globl glGetFramebufferParameteriv\n\t.type glGetFramebufferParameteriv, %function\nglGetFramebufferParameteriv:\n\tadrp x16, g_gles2_tbl+1072\n\tldr x16, [x16, :lo12:g_gles2_tbl+1072]\n\tbr x16\n"
    ".globl glGetGraphicsResetStatus\n\t.type glGetGraphicsResetStatus, %function\nglGetGraphicsResetStatus:\n\tadrp x16, g_gles2_tbl+1080\n\tldr x16, [x16, :lo12:g_gles2_tbl+1080]\n\tbr x16\n"
    ".globl glGetInteger64i_v\n\t.type glGetInteger64i_v, %function\nglGetInteger64i_v:\n\tadrp x16, g_gles2_tbl+1088\n\tldr x16, [x16, :lo12:g_gles2_tbl+1088]\n\tbr x16\n"
    ".globl glGetInteger64v\n\t.type glGetInteger64v, %function\nglGetInteger64v:\n\tadrp x16, g_gles2_tbl+1096\n\tldr x16, [x16, :lo12:g_gles2_tbl+1096]\n\tbr x16\n"
    ".globl glGetIntegeri_v\n\t.type glGetIntegeri_v, %function\nglGetIntegeri_v:\n\tadrp x16, g_gles2_tbl+1104\n\tldr x16, [x16, :lo12:g_gles2_tbl+1104]\n\tbr x16\n"
    ".globl glGetIntegerv\n\t.type glGetIntegerv, %function\nglGetIntegerv:\n\tadrp x16, g_gles2_tbl+1112\n\tldr x16, [x16, :lo12:g_gles2_tbl+1112]\n\tbr x16\n"
    ".globl glGetInternalformativ\n\t.type glGetInternalformativ, %function\nglGetInternalformativ:\n\tadrp x16, g_gles2_tbl+1120\n\tldr x16, [x16, :lo12:g_gles2_tbl+1120]\n\tbr x16\n"
    ".globl glGetMultisamplefv\n\t.type glGetMultisamplefv, %function\nglGetMultisamplefv:\n\tadrp x16, g_gles2_tbl+1128\n\tldr x16, [x16, :lo12:g_gles2_tbl+1128]\n\tbr x16\n"
    ".globl glGetObjectLabel\n\t.type glGetObjectLabel, %function\nglGetObjectLabel:\n\tadrp x16, g_gles2_tbl+1136\n\tldr x16, [x16, :lo12:g_gles2_tbl+1136]\n\tbr x16\n"
    ".globl glGetObjectPtrLabel\n\t.type glGetObjectPtrLabel, %function\nglGetObjectPtrLabel:\n\tadrp x16, g_gles2_tbl+1144\n\tldr x16, [x16, :lo12:g_gles2_tbl+1144]\n\tbr x16\n"
    ".globl glGetPointerv\n\t.type glGetPointerv, %function\nglGetPointerv:\n\tadrp x16, g_gles2_tbl+1152\n\tldr x16, [x16, :lo12:g_gles2_tbl+1152]\n\tbr x16\n"
    ".globl glGetProgramBinary\n\t.type glGetProgramBinary, %function\nglGetProgramBinary:\n\tadrp x16, g_gles2_tbl+1160\n\tldr x16, [x16, :lo12:g_gles2_tbl+1160]\n\tbr x16\n"
    ".globl glGetProgramInfoLog\n\t.type glGetProgramInfoLog, %function\nglGetProgramInfoLog:\n\tadrp x16, g_gles2_tbl+1168\n\tldr x16, [x16, :lo12:g_gles2_tbl+1168]\n\tbr x16\n"
    ".globl glGetProgramInterfaceiv\n\t.type glGetProgramInterfaceiv, %function\nglGetProgramInterfaceiv:\n\tadrp x16, g_gles2_tbl+1176\n\tldr x16, [x16, :lo12:g_gles2_tbl+1176]\n\tbr x16\n"
    ".globl glGetProgramPipelineInfoLog\n\t.type glGetProgramPipelineInfoLog, %function\nglGetProgramPipelineInfoLog:\n\tadrp x16, g_gles2_tbl+1184\n\tldr x16, [x16, :lo12:g_gles2_tbl+1184]\n\tbr x16\n"
    ".globl glGetProgramPipelineiv\n\t.type glGetProgramPipelineiv, %function\nglGetProgramPipelineiv:\n\tadrp x16, g_gles2_tbl+1192\n\tldr x16, [x16, :lo12:g_gles2_tbl+1192]\n\tbr x16\n"
    ".globl glGetProgramResourceIndex\n\t.type glGetProgramResourceIndex, %function\nglGetProgramResourceIndex:\n\tadrp x16, g_gles2_tbl+1200\n\tldr x16, [x16, :lo12:g_gles2_tbl+1200]\n\tbr x16\n"
    ".globl glGetProgramResourceLocation\n\t.type glGetProgramResourceLocation, %function\nglGetProgramResourceLocation:\n\tadrp x16, g_gles2_tbl+1208\n\tldr x16, [x16, :lo12:g_gles2_tbl+1208]\n\tbr x16\n"
    ".globl glGetProgramResourceName\n\t.type glGetProgramResourceName, %function\nglGetProgramResourceName:\n\tadrp x16, g_gles2_tbl+1216\n\tldr x16, [x16, :lo12:g_gles2_tbl+1216]\n\tbr x16\n"
    ".globl glGetProgramResourceiv\n\t.type glGetProgramResourceiv, %function\nglGetProgramResourceiv:\n\tadrp x16, g_gles2_tbl+1224\n\tldr x16, [x16, :lo12:g_gles2_tbl+1224]\n\tbr x16\n"
    ".globl glGetProgramiv\n\t.type glGetProgramiv, %function\nglGetProgramiv:\n\tadrp x16, g_gles2_tbl+1232\n\tldr x16, [x16, :lo12:g_gles2_tbl+1232]\n\tbr x16\n"
    ".globl glGetQueryObjectuiv\n\t.type glGetQueryObjectuiv, %function\nglGetQueryObjectuiv:\n\tadrp x16, g_gles2_tbl+1240\n\tldr x16, [x16, :lo12:g_gles2_tbl+1240]\n\tbr x16\n"
    ".globl glGetQueryiv\n\t.type glGetQueryiv, %function\nglGetQueryiv:\n\tadrp x16, g_gles2_tbl+1248\n\tldr x16, [x16, :lo12:g_gles2_tbl+1248]\n\tbr x16\n"
    ".globl glGetRenderbufferParameteriv\n\t.type glGetRenderbufferParameteriv, %function\nglGetRenderbufferParameteriv:\n\tadrp x16, g_gles2_tbl+1256\n\tldr x16, [x16, :lo12:g_gles2_tbl+1256]\n\tbr x16\n"
    ".globl glGetSamplerParameterIiv\n\t.type glGetSamplerParameterIiv, %function\nglGetSamplerParameterIiv:\n\tadrp x16, g_gles2_tbl+1264\n\tldr x16, [x16, :lo12:g_gles2_tbl+1264]\n\tbr x16\n"
    ".globl glGetSamplerParameterIuiv\n\t.type glGetSamplerParameterIuiv, %function\nglGetSamplerParameterIuiv:\n\tadrp x16, g_gles2_tbl+1272\n\tldr x16, [x16, :lo12:g_gles2_tbl+1272]\n\tbr x16\n"
    ".globl glGetSamplerParameterfv\n\t.type glGetSamplerParameterfv, %function\nglGetSamplerParameterfv:\n\tadrp x16, g_gles2_tbl+1280\n\tldr x16, [x16, :lo12:g_gles2_tbl+1280]\n\tbr x16\n"
    ".globl glGetSamplerParameteriv\n\t.type glGetSamplerParameteriv, %function\nglGetSamplerParameteriv:\n\tadrp x16, g_gles2_tbl+1288\n\tldr x16, [x16, :lo12:g_gles2_tbl+1288]\n\tbr x16\n"
    ".globl glGetShaderInfoLog\n\t.type glGetShaderInfoLog, %function\nglGetShaderInfoLog:\n\tadrp x16, g_gles2_tbl+1296\n\tldr x16, [x16, :lo12:g_gles2_tbl+1296]\n\tbr x16\n"
    ".globl glGetShaderPrecisionFormat\n\t.type glGetShaderPrecisionFormat, %function\nglGetShaderPrecisionFormat:\n\tadrp x16, g_gles2_tbl+1304\n\tldr x16, [x16, :lo12:g_gles2_tbl+1304]\n\tbr x16\n"
    ".globl glGetShaderSource\n\t.type glGetShaderSource, %function\nglGetShaderSource:\n\tadrp x16, g_gles2_tbl+1312\n\tldr x16, [x16, :lo12:g_gles2_tbl+1312]\n\tbr x16\n"
    ".globl glGetShaderiv\n\t.type glGetShaderiv, %function\nglGetShaderiv:\n\tadrp x16, g_gles2_tbl+1320\n\tldr x16, [x16, :lo12:g_gles2_tbl+1320]\n\tbr x16\n"
    ".globl glGetString\n\t.type glGetString, %function\nglGetString:\n\tadrp x16, g_gles2_tbl+1328\n\tldr x16, [x16, :lo12:g_gles2_tbl+1328]\n\tbr x16\n"
    ".globl glGetStringi\n\t.type glGetStringi, %function\nglGetStringi:\n\tadrp x16, g_gles2_tbl+1336\n\tldr x16, [x16, :lo12:g_gles2_tbl+1336]\n\tbr x16\n"
    ".globl glGetSynciv\n\t.type glGetSynciv, %function\nglGetSynciv:\n\tadrp x16, g_gles2_tbl+1344\n\tldr x16, [x16, :lo12:g_gles2_tbl+1344]\n\tbr x16\n"
    ".globl glGetTexLevelParameterfv\n\t.type glGetTexLevelParameterfv, %function\nglGetTexLevelParameterfv:\n\tadrp x16, g_gles2_tbl+1352\n\tldr x16, [x16, :lo12:g_gles2_tbl+1352]\n\tbr x16\n"
    ".globl glGetTexLevelParameteriv\n\t.type glGetTexLevelParameteriv, %function\nglGetTexLevelParameteriv:\n\tadrp x16, g_gles2_tbl+1360\n\tldr x16, [x16, :lo12:g_gles2_tbl+1360]\n\tbr x16\n"
    ".globl glGetTexParameterIiv\n\t.type glGetTexParameterIiv, %function\nglGetTexParameterIiv:\n\tadrp x16, g_gles2_tbl+1368\n\tldr x16, [x16, :lo12:g_gles2_tbl+1368]\n\tbr x16\n"
    ".globl glGetTexParameterIuiv\n\t.type glGetTexParameterIuiv, %function\nglGetTexParameterIuiv:\n\tadrp x16, g_gles2_tbl+1376\n\tldr x16, [x16, :lo12:g_gles2_tbl+1376]\n\tbr x16\n"
    ".globl glGetTexParameterfv\n\t.type glGetTexParameterfv, %function\nglGetTexParameterfv:\n\tadrp x16, g_gles2_tbl+1384\n\tldr x16, [x16, :lo12:g_gles2_tbl+1384]\n\tbr x16\n"
    ".globl glGetTexParameteriv\n\t.type glGetTexParameteriv, %function\nglGetTexParameteriv:\n\tadrp x16, g_gles2_tbl+1392\n\tldr x16, [x16, :lo12:g_gles2_tbl+1392]\n\tbr x16\n"
    ".globl glGetTransformFeedbackVarying\n\t.type glGetTransformFeedbackVarying, %function\nglGetTransformFeedbackVarying:\n\tadrp x16, g_gles2_tbl+1400\n\tldr x16, [x16, :lo12:g_gles2_tbl+1400]\n\tbr x16\n"
    ".globl glGetUniformBlockIndex\n\t.type glGetUniformBlockIndex, %function\nglGetUniformBlockIndex:\n\tadrp x16, g_gles2_tbl+1408\n\tldr x16, [x16, :lo12:g_gles2_tbl+1408]\n\tbr x16\n"
    ".globl glGetUniformIndices\n\t.type glGetUniformIndices, %function\nglGetUniformIndices:\n\tadrp x16, g_gles2_tbl+1416\n\tldr x16, [x16, :lo12:g_gles2_tbl+1416]\n\tbr x16\n"
    ".globl glGetUniformLocation\n\t.type glGetUniformLocation, %function\nglGetUniformLocation:\n\tadrp x16, g_gles2_tbl+1424\n\tldr x16, [x16, :lo12:g_gles2_tbl+1424]\n\tbr x16\n"
    ".globl glGetUniformfv\n\t.type glGetUniformfv, %function\nglGetUniformfv:\n\tadrp x16, g_gles2_tbl+1432\n\tldr x16, [x16, :lo12:g_gles2_tbl+1432]\n\tbr x16\n"
    ".globl glGetUniformiv\n\t.type glGetUniformiv, %function\nglGetUniformiv:\n\tadrp x16, g_gles2_tbl+1440\n\tldr x16, [x16, :lo12:g_gles2_tbl+1440]\n\tbr x16\n"
    ".globl glGetUniformuiv\n\t.type glGetUniformuiv, %function\nglGetUniformuiv:\n\tadrp x16, g_gles2_tbl+1448\n\tldr x16, [x16, :lo12:g_gles2_tbl+1448]\n\tbr x16\n"
    ".globl glGetVertexAttribIiv\n\t.type glGetVertexAttribIiv, %function\nglGetVertexAttribIiv:\n\tadrp x16, g_gles2_tbl+1456\n\tldr x16, [x16, :lo12:g_gles2_tbl+1456]\n\tbr x16\n"
    ".globl glGetVertexAttribIuiv\n\t.type glGetVertexAttribIuiv, %function\nglGetVertexAttribIuiv:\n\tadrp x16, g_gles2_tbl+1464\n\tldr x16, [x16, :lo12:g_gles2_tbl+1464]\n\tbr x16\n"
    ".globl glGetVertexAttribPointerv\n\t.type glGetVertexAttribPointerv, %function\nglGetVertexAttribPointerv:\n\tadrp x16, g_gles2_tbl+1472\n\tldr x16, [x16, :lo12:g_gles2_tbl+1472]\n\tbr x16\n"
    ".globl glGetVertexAttribfv\n\t.type glGetVertexAttribfv, %function\nglGetVertexAttribfv:\n\tadrp x16, g_gles2_tbl+1480\n\tldr x16, [x16, :lo12:g_gles2_tbl+1480]\n\tbr x16\n"
    ".globl glGetVertexAttribiv\n\t.type glGetVertexAttribiv, %function\nglGetVertexAttribiv:\n\tadrp x16, g_gles2_tbl+1488\n\tldr x16, [x16, :lo12:g_gles2_tbl+1488]\n\tbr x16\n"
    ".globl glGetnUniformfv\n\t.type glGetnUniformfv, %function\nglGetnUniformfv:\n\tadrp x16, g_gles2_tbl+1496\n\tldr x16, [x16, :lo12:g_gles2_tbl+1496]\n\tbr x16\n"
    ".globl glGetnUniformiv\n\t.type glGetnUniformiv, %function\nglGetnUniformiv:\n\tadrp x16, g_gles2_tbl+1504\n\tldr x16, [x16, :lo12:g_gles2_tbl+1504]\n\tbr x16\n"
    ".globl glGetnUniformuiv\n\t.type glGetnUniformuiv, %function\nglGetnUniformuiv:\n\tadrp x16, g_gles2_tbl+1512\n\tldr x16, [x16, :lo12:g_gles2_tbl+1512]\n\tbr x16\n"
    ".globl glHint\n\t.type glHint, %function\nglHint:\n\tadrp x16, g_gles2_tbl+1520\n\tldr x16, [x16, :lo12:g_gles2_tbl+1520]\n\tbr x16\n"
    ".globl glInvalidateFramebuffer\n\t.type glInvalidateFramebuffer, %function\nglInvalidateFramebuffer:\n\tadrp x16, g_gles2_tbl+1528\n\tldr x16, [x16, :lo12:g_gles2_tbl+1528]\n\tbr x16\n"
    ".globl glInvalidateSubFramebuffer\n\t.type glInvalidateSubFramebuffer, %function\nglInvalidateSubFramebuffer:\n\tadrp x16, g_gles2_tbl+1536\n\tldr x16, [x16, :lo12:g_gles2_tbl+1536]\n\tbr x16\n"
    ".globl glIsBuffer\n\t.type glIsBuffer, %function\nglIsBuffer:\n\tadrp x16, g_gles2_tbl+1544\n\tldr x16, [x16, :lo12:g_gles2_tbl+1544]\n\tbr x16\n"
    ".globl glIsEnabled\n\t.type glIsEnabled, %function\nglIsEnabled:\n\tadrp x16, g_gles2_tbl+1552\n\tldr x16, [x16, :lo12:g_gles2_tbl+1552]\n\tbr x16\n"
    ".globl glIsEnabledi\n\t.type glIsEnabledi, %function\nglIsEnabledi:\n\tadrp x16, g_gles2_tbl+1560\n\tldr x16, [x16, :lo12:g_gles2_tbl+1560]\n\tbr x16\n"
    ".globl glIsFramebuffer\n\t.type glIsFramebuffer, %function\nglIsFramebuffer:\n\tadrp x16, g_gles2_tbl+1568\n\tldr x16, [x16, :lo12:g_gles2_tbl+1568]\n\tbr x16\n"
    ".globl glIsProgram\n\t.type glIsProgram, %function\nglIsProgram:\n\tadrp x16, g_gles2_tbl+1576\n\tldr x16, [x16, :lo12:g_gles2_tbl+1576]\n\tbr x16\n"
    ".globl glIsProgramPipeline\n\t.type glIsProgramPipeline, %function\nglIsProgramPipeline:\n\tadrp x16, g_gles2_tbl+1584\n\tldr x16, [x16, :lo12:g_gles2_tbl+1584]\n\tbr x16\n"
    ".globl glIsQuery\n\t.type glIsQuery, %function\nglIsQuery:\n\tadrp x16, g_gles2_tbl+1592\n\tldr x16, [x16, :lo12:g_gles2_tbl+1592]\n\tbr x16\n"
    ".globl glIsRenderbuffer\n\t.type glIsRenderbuffer, %function\nglIsRenderbuffer:\n\tadrp x16, g_gles2_tbl+1600\n\tldr x16, [x16, :lo12:g_gles2_tbl+1600]\n\tbr x16\n"
    ".globl glIsSampler\n\t.type glIsSampler, %function\nglIsSampler:\n\tadrp x16, g_gles2_tbl+1608\n\tldr x16, [x16, :lo12:g_gles2_tbl+1608]\n\tbr x16\n"
    ".globl glIsShader\n\t.type glIsShader, %function\nglIsShader:\n\tadrp x16, g_gles2_tbl+1616\n\tldr x16, [x16, :lo12:g_gles2_tbl+1616]\n\tbr x16\n"
    ".globl glIsSync\n\t.type glIsSync, %function\nglIsSync:\n\tadrp x16, g_gles2_tbl+1624\n\tldr x16, [x16, :lo12:g_gles2_tbl+1624]\n\tbr x16\n"
    ".globl glIsTexture\n\t.type glIsTexture, %function\nglIsTexture:\n\tadrp x16, g_gles2_tbl+1632\n\tldr x16, [x16, :lo12:g_gles2_tbl+1632]\n\tbr x16\n"
    ".globl glIsTransformFeedback\n\t.type glIsTransformFeedback, %function\nglIsTransformFeedback:\n\tadrp x16, g_gles2_tbl+1640\n\tldr x16, [x16, :lo12:g_gles2_tbl+1640]\n\tbr x16\n"
    ".globl glIsVertexArray\n\t.type glIsVertexArray, %function\nglIsVertexArray:\n\tadrp x16, g_gles2_tbl+1648\n\tldr x16, [x16, :lo12:g_gles2_tbl+1648]\n\tbr x16\n"
    ".globl glLineWidth\n\t.type glLineWidth, %function\nglLineWidth:\n\tadrp x16, g_gles2_tbl+1656\n\tldr x16, [x16, :lo12:g_gles2_tbl+1656]\n\tbr x16\n"
    ".globl glLinkProgram\n\t.type glLinkProgram, %function\nglLinkProgram:\n\tadrp x16, g_gles2_tbl+1664\n\tldr x16, [x16, :lo12:g_gles2_tbl+1664]\n\tbr x16\n"
    ".globl glMapBufferRange\n\t.type glMapBufferRange, %function\nglMapBufferRange:\n\tadrp x16, g_gles2_tbl+1672\n\tldr x16, [x16, :lo12:g_gles2_tbl+1672]\n\tbr x16\n"
    ".globl glMemoryBarrier\n\t.type glMemoryBarrier, %function\nglMemoryBarrier:\n\tadrp x16, g_gles2_tbl+1680\n\tldr x16, [x16, :lo12:g_gles2_tbl+1680]\n\tbr x16\n"
    ".globl glMemoryBarrierByRegion\n\t.type glMemoryBarrierByRegion, %function\nglMemoryBarrierByRegion:\n\tadrp x16, g_gles2_tbl+1688\n\tldr x16, [x16, :lo12:g_gles2_tbl+1688]\n\tbr x16\n"
    ".globl glMinSampleShading\n\t.type glMinSampleShading, %function\nglMinSampleShading:\n\tadrp x16, g_gles2_tbl+1696\n\tldr x16, [x16, :lo12:g_gles2_tbl+1696]\n\tbr x16\n"
    ".globl glObjectLabel\n\t.type glObjectLabel, %function\nglObjectLabel:\n\tadrp x16, g_gles2_tbl+1704\n\tldr x16, [x16, :lo12:g_gles2_tbl+1704]\n\tbr x16\n"
    ".globl glObjectPtrLabel\n\t.type glObjectPtrLabel, %function\nglObjectPtrLabel:\n\tadrp x16, g_gles2_tbl+1712\n\tldr x16, [x16, :lo12:g_gles2_tbl+1712]\n\tbr x16\n"
    ".globl glPatchParameteri\n\t.type glPatchParameteri, %function\nglPatchParameteri:\n\tadrp x16, g_gles2_tbl+1720\n\tldr x16, [x16, :lo12:g_gles2_tbl+1720]\n\tbr x16\n"
    ".globl glPauseTransformFeedback\n\t.type glPauseTransformFeedback, %function\nglPauseTransformFeedback:\n\tadrp x16, g_gles2_tbl+1728\n\tldr x16, [x16, :lo12:g_gles2_tbl+1728]\n\tbr x16\n"
    ".globl glPixelStorei\n\t.type glPixelStorei, %function\nglPixelStorei:\n\tadrp x16, g_gles2_tbl+1736\n\tldr x16, [x16, :lo12:g_gles2_tbl+1736]\n\tbr x16\n"
    ".globl glPolygonOffset\n\t.type glPolygonOffset, %function\nglPolygonOffset:\n\tadrp x16, g_gles2_tbl+1744\n\tldr x16, [x16, :lo12:g_gles2_tbl+1744]\n\tbr x16\n"
    ".globl glPopDebugGroup\n\t.type glPopDebugGroup, %function\nglPopDebugGroup:\n\tadrp x16, g_gles2_tbl+1752\n\tldr x16, [x16, :lo12:g_gles2_tbl+1752]\n\tbr x16\n"
    ".globl glPrimitiveBoundingBox\n\t.type glPrimitiveBoundingBox, %function\nglPrimitiveBoundingBox:\n\tadrp x16, g_gles2_tbl+1760\n\tldr x16, [x16, :lo12:g_gles2_tbl+1760]\n\tbr x16\n"
    ".globl glProgramBinary\n\t.type glProgramBinary, %function\nglProgramBinary:\n\tadrp x16, g_gles2_tbl+1768\n\tldr x16, [x16, :lo12:g_gles2_tbl+1768]\n\tbr x16\n"
    ".globl glProgramParameteri\n\t.type glProgramParameteri, %function\nglProgramParameteri:\n\tadrp x16, g_gles2_tbl+1776\n\tldr x16, [x16, :lo12:g_gles2_tbl+1776]\n\tbr x16\n"
    ".globl glProgramUniform1f\n\t.type glProgramUniform1f, %function\nglProgramUniform1f:\n\tadrp x16, g_gles2_tbl+1784\n\tldr x16, [x16, :lo12:g_gles2_tbl+1784]\n\tbr x16\n"
    ".globl glProgramUniform1fv\n\t.type glProgramUniform1fv, %function\nglProgramUniform1fv:\n\tadrp x16, g_gles2_tbl+1792\n\tldr x16, [x16, :lo12:g_gles2_tbl+1792]\n\tbr x16\n"
    ".globl glProgramUniform1i\n\t.type glProgramUniform1i, %function\nglProgramUniform1i:\n\tadrp x16, g_gles2_tbl+1800\n\tldr x16, [x16, :lo12:g_gles2_tbl+1800]\n\tbr x16\n"
    ".globl glProgramUniform1iv\n\t.type glProgramUniform1iv, %function\nglProgramUniform1iv:\n\tadrp x16, g_gles2_tbl+1808\n\tldr x16, [x16, :lo12:g_gles2_tbl+1808]\n\tbr x16\n"
    ".globl glProgramUniform1ui\n\t.type glProgramUniform1ui, %function\nglProgramUniform1ui:\n\tadrp x16, g_gles2_tbl+1816\n\tldr x16, [x16, :lo12:g_gles2_tbl+1816]\n\tbr x16\n"
    ".globl glProgramUniform1uiv\n\t.type glProgramUniform1uiv, %function\nglProgramUniform1uiv:\n\tadrp x16, g_gles2_tbl+1824\n\tldr x16, [x16, :lo12:g_gles2_tbl+1824]\n\tbr x16\n"
    ".globl glProgramUniform2f\n\t.type glProgramUniform2f, %function\nglProgramUniform2f:\n\tadrp x16, g_gles2_tbl+1832\n\tldr x16, [x16, :lo12:g_gles2_tbl+1832]\n\tbr x16\n"
    ".globl glProgramUniform2fv\n\t.type glProgramUniform2fv, %function\nglProgramUniform2fv:\n\tadrp x16, g_gles2_tbl+1840\n\tldr x16, [x16, :lo12:g_gles2_tbl+1840]\n\tbr x16\n"
    ".globl glProgramUniform2i\n\t.type glProgramUniform2i, %function\nglProgramUniform2i:\n\tadrp x16, g_gles2_tbl+1848\n\tldr x16, [x16, :lo12:g_gles2_tbl+1848]\n\tbr x16\n"
    ".globl glProgramUniform2iv\n\t.type glProgramUniform2iv, %function\nglProgramUniform2iv:\n\tadrp x16, g_gles2_tbl+1856\n\tldr x16, [x16, :lo12:g_gles2_tbl+1856]\n\tbr x16\n"
    ".globl glProgramUniform2ui\n\t.type glProgramUniform2ui, %function\nglProgramUniform2ui:\n\tadrp x16, g_gles2_tbl+1864\n\tldr x16, [x16, :lo12:g_gles2_tbl+1864]\n\tbr x16\n"
    ".globl glProgramUniform2uiv\n\t.type glProgramUniform2uiv, %function\nglProgramUniform2uiv:\n\tadrp x16, g_gles2_tbl+1872\n\tldr x16, [x16, :lo12:g_gles2_tbl+1872]\n\tbr x16\n"
    ".globl glProgramUniform3f\n\t.type glProgramUniform3f, %function\nglProgramUniform3f:\n\tadrp x16, g_gles2_tbl+1880\n\tldr x16, [x16, :lo12:g_gles2_tbl+1880]\n\tbr x16\n"
    ".globl glProgramUniform3fv\n\t.type glProgramUniform3fv, %function\nglProgramUniform3fv:\n\tadrp x16, g_gles2_tbl+1888\n\tldr x16, [x16, :lo12:g_gles2_tbl+1888]\n\tbr x16\n"
    ".globl glProgramUniform3i\n\t.type glProgramUniform3i, %function\nglProgramUniform3i:\n\tadrp x16, g_gles2_tbl+1896\n\tldr x16, [x16, :lo12:g_gles2_tbl+1896]\n\tbr x16\n"
    ".globl glProgramUniform3iv\n\t.type glProgramUniform3iv, %function\nglProgramUniform3iv:\n\tadrp x16, g_gles2_tbl+1904\n\tldr x16, [x16, :lo12:g_gles2_tbl+1904]\n\tbr x16\n"
    ".globl glProgramUniform3ui\n\t.type glProgramUniform3ui, %function\nglProgramUniform3ui:\n\tadrp x16, g_gles2_tbl+1912\n\tldr x16, [x16, :lo12:g_gles2_tbl+1912]\n\tbr x16\n"
    ".globl glProgramUniform3uiv\n\t.type glProgramUniform3uiv, %function\nglProgramUniform3uiv:\n\tadrp x16, g_gles2_tbl+1920\n\tldr x16, [x16, :lo12:g_gles2_tbl+1920]\n\tbr x16\n"
    ".globl glProgramUniform4f\n\t.type glProgramUniform4f, %function\nglProgramUniform4f:\n\tadrp x16, g_gles2_tbl+1928\n\tldr x16, [x16, :lo12:g_gles2_tbl+1928]\n\tbr x16\n"
    ".globl glProgramUniform4fv\n\t.type glProgramUniform4fv, %function\nglProgramUniform4fv:\n\tadrp x16, g_gles2_tbl+1936\n\tldr x16, [x16, :lo12:g_gles2_tbl+1936]\n\tbr x16\n"
    ".globl glProgramUniform4i\n\t.type glProgramUniform4i, %function\nglProgramUniform4i:\n\tadrp x16, g_gles2_tbl+1944\n\tldr x16, [x16, :lo12:g_gles2_tbl+1944]\n\tbr x16\n"
    ".globl glProgramUniform4iv\n\t.type glProgramUniform4iv, %function\nglProgramUniform4iv:\n\tadrp x16, g_gles2_tbl+1952\n\tldr x16, [x16, :lo12:g_gles2_tbl+1952]\n\tbr x16\n"
    ".globl glProgramUniform4ui\n\t.type glProgramUniform4ui, %function\nglProgramUniform4ui:\n\tadrp x16, g_gles2_tbl+1960\n\tldr x16, [x16, :lo12:g_gles2_tbl+1960]\n\tbr x16\n"
    ".globl glProgramUniform4uiv\n\t.type glProgramUniform4uiv, %function\nglProgramUniform4uiv:\n\tadrp x16, g_gles2_tbl+1968\n\tldr x16, [x16, :lo12:g_gles2_tbl+1968]\n\tbr x16\n"
    ".globl glProgramUniformMatrix2fv\n\t.type glProgramUniformMatrix2fv, %function\nglProgramUniformMatrix2fv:\n\tadrp x16, g_gles2_tbl+1976\n\tldr x16, [x16, :lo12:g_gles2_tbl+1976]\n\tbr x16\n"
    ".globl glProgramUniformMatrix2x3fv\n\t.type glProgramUniformMatrix2x3fv, %function\nglProgramUniformMatrix2x3fv:\n\tadrp x16, g_gles2_tbl+1984\n\tldr x16, [x16, :lo12:g_gles2_tbl+1984]\n\tbr x16\n"
    ".globl glProgramUniformMatrix2x4fv\n\t.type glProgramUniformMatrix2x4fv, %function\nglProgramUniformMatrix2x4fv:\n\tadrp x16, g_gles2_tbl+1992\n\tldr x16, [x16, :lo12:g_gles2_tbl+1992]\n\tbr x16\n"
    ".globl glProgramUniformMatrix3fv\n\t.type glProgramUniformMatrix3fv, %function\nglProgramUniformMatrix3fv:\n\tadrp x16, g_gles2_tbl+2000\n\tldr x16, [x16, :lo12:g_gles2_tbl+2000]\n\tbr x16\n"
    ".globl glProgramUniformMatrix3x2fv\n\t.type glProgramUniformMatrix3x2fv, %function\nglProgramUniformMatrix3x2fv:\n\tadrp x16, g_gles2_tbl+2008\n\tldr x16, [x16, :lo12:g_gles2_tbl+2008]\n\tbr x16\n"
    ".globl glProgramUniformMatrix3x4fv\n\t.type glProgramUniformMatrix3x4fv, %function\nglProgramUniformMatrix3x4fv:\n\tadrp x16, g_gles2_tbl+2016\n\tldr x16, [x16, :lo12:g_gles2_tbl+2016]\n\tbr x16\n"
    ".globl glProgramUniformMatrix4fv\n\t.type glProgramUniformMatrix4fv, %function\nglProgramUniformMatrix4fv:\n\tadrp x16, g_gles2_tbl+2024\n\tldr x16, [x16, :lo12:g_gles2_tbl+2024]\n\tbr x16\n"
    ".globl glProgramUniformMatrix4x2fv\n\t.type glProgramUniformMatrix4x2fv, %function\nglProgramUniformMatrix4x2fv:\n\tadrp x16, g_gles2_tbl+2032\n\tldr x16, [x16, :lo12:g_gles2_tbl+2032]\n\tbr x16\n"
    ".globl glProgramUniformMatrix4x3fv\n\t.type glProgramUniformMatrix4x3fv, %function\nglProgramUniformMatrix4x3fv:\n\tadrp x16, g_gles2_tbl+2040\n\tldr x16, [x16, :lo12:g_gles2_tbl+2040]\n\tbr x16\n"
    ".globl glPushDebugGroup\n\t.type glPushDebugGroup, %function\nglPushDebugGroup:\n\tadrp x16, g_gles2_tbl+2048\n\tldr x16, [x16, :lo12:g_gles2_tbl+2048]\n\tbr x16\n"
    ".globl glReadBuffer\n\t.type glReadBuffer, %function\nglReadBuffer:\n\tadrp x16, g_gles2_tbl+2056\n\tldr x16, [x16, :lo12:g_gles2_tbl+2056]\n\tbr x16\n"
    ".globl glReadPixels\n\t.type glReadPixels, %function\nglReadPixels:\n\tadrp x16, g_gles2_tbl+2064\n\tldr x16, [x16, :lo12:g_gles2_tbl+2064]\n\tbr x16\n"
    ".globl glReadnPixels\n\t.type glReadnPixels, %function\nglReadnPixels:\n\tadrp x16, g_gles2_tbl+2072\n\tldr x16, [x16, :lo12:g_gles2_tbl+2072]\n\tbr x16\n"
    ".globl glReleaseShaderCompiler\n\t.type glReleaseShaderCompiler, %function\nglReleaseShaderCompiler:\n\tadrp x16, g_gles2_tbl+2080\n\tldr x16, [x16, :lo12:g_gles2_tbl+2080]\n\tbr x16\n"
    ".globl glRenderbufferStorage\n\t.type glRenderbufferStorage, %function\nglRenderbufferStorage:\n\tadrp x16, g_gles2_tbl+2088\n\tldr x16, [x16, :lo12:g_gles2_tbl+2088]\n\tbr x16\n"
    ".globl glRenderbufferStorageMultisample\n\t.type glRenderbufferStorageMultisample, %function\nglRenderbufferStorageMultisample:\n\tadrp x16, g_gles2_tbl+2096\n\tldr x16, [x16, :lo12:g_gles2_tbl+2096]\n\tbr x16\n"
    ".globl glResumeTransformFeedback\n\t.type glResumeTransformFeedback, %function\nglResumeTransformFeedback:\n\tadrp x16, g_gles2_tbl+2104\n\tldr x16, [x16, :lo12:g_gles2_tbl+2104]\n\tbr x16\n"
    ".globl glSampleCoverage\n\t.type glSampleCoverage, %function\nglSampleCoverage:\n\tadrp x16, g_gles2_tbl+2112\n\tldr x16, [x16, :lo12:g_gles2_tbl+2112]\n\tbr x16\n"
    ".globl glSampleMaski\n\t.type glSampleMaski, %function\nglSampleMaski:\n\tadrp x16, g_gles2_tbl+2120\n\tldr x16, [x16, :lo12:g_gles2_tbl+2120]\n\tbr x16\n"
    ".globl glSamplerParameterIiv\n\t.type glSamplerParameterIiv, %function\nglSamplerParameterIiv:\n\tadrp x16, g_gles2_tbl+2128\n\tldr x16, [x16, :lo12:g_gles2_tbl+2128]\n\tbr x16\n"
    ".globl glSamplerParameterIuiv\n\t.type glSamplerParameterIuiv, %function\nglSamplerParameterIuiv:\n\tadrp x16, g_gles2_tbl+2136\n\tldr x16, [x16, :lo12:g_gles2_tbl+2136]\n\tbr x16\n"
    ".globl glSamplerParameterf\n\t.type glSamplerParameterf, %function\nglSamplerParameterf:\n\tadrp x16, g_gles2_tbl+2144\n\tldr x16, [x16, :lo12:g_gles2_tbl+2144]\n\tbr x16\n"
    ".globl glSamplerParameterfv\n\t.type glSamplerParameterfv, %function\nglSamplerParameterfv:\n\tadrp x16, g_gles2_tbl+2152\n\tldr x16, [x16, :lo12:g_gles2_tbl+2152]\n\tbr x16\n"
    ".globl glSamplerParameteri\n\t.type glSamplerParameteri, %function\nglSamplerParameteri:\n\tadrp x16, g_gles2_tbl+2160\n\tldr x16, [x16, :lo12:g_gles2_tbl+2160]\n\tbr x16\n"
    ".globl glSamplerParameteriv\n\t.type glSamplerParameteriv, %function\nglSamplerParameteriv:\n\tadrp x16, g_gles2_tbl+2168\n\tldr x16, [x16, :lo12:g_gles2_tbl+2168]\n\tbr x16\n"
    ".globl glScissor\n\t.type glScissor, %function\nglScissor:\n\tadrp x16, g_gles2_tbl+2176\n\tldr x16, [x16, :lo12:g_gles2_tbl+2176]\n\tbr x16\n"
    ".globl glShaderBinary\n\t.type glShaderBinary, %function\nglShaderBinary:\n\tadrp x16, g_gles2_tbl+2184\n\tldr x16, [x16, :lo12:g_gles2_tbl+2184]\n\tbr x16\n"
    ".globl glShaderSource\n\t.type glShaderSource, %function\nglShaderSource:\n\tadrp x16, g_gles2_tbl+2192\n\tldr x16, [x16, :lo12:g_gles2_tbl+2192]\n\tbr x16\n"
    ".globl glStencilFunc\n\t.type glStencilFunc, %function\nglStencilFunc:\n\tadrp x16, g_gles2_tbl+2200\n\tldr x16, [x16, :lo12:g_gles2_tbl+2200]\n\tbr x16\n"
    ".globl glStencilFuncSeparate\n\t.type glStencilFuncSeparate, %function\nglStencilFuncSeparate:\n\tadrp x16, g_gles2_tbl+2208\n\tldr x16, [x16, :lo12:g_gles2_tbl+2208]\n\tbr x16\n"
    ".globl glStencilMask\n\t.type glStencilMask, %function\nglStencilMask:\n\tadrp x16, g_gles2_tbl+2216\n\tldr x16, [x16, :lo12:g_gles2_tbl+2216]\n\tbr x16\n"
    ".globl glStencilMaskSeparate\n\t.type glStencilMaskSeparate, %function\nglStencilMaskSeparate:\n\tadrp x16, g_gles2_tbl+2224\n\tldr x16, [x16, :lo12:g_gles2_tbl+2224]\n\tbr x16\n"
    ".globl glStencilOp\n\t.type glStencilOp, %function\nglStencilOp:\n\tadrp x16, g_gles2_tbl+2232\n\tldr x16, [x16, :lo12:g_gles2_tbl+2232]\n\tbr x16\n"
    ".globl glStencilOpSeparate\n\t.type glStencilOpSeparate, %function\nglStencilOpSeparate:\n\tadrp x16, g_gles2_tbl+2240\n\tldr x16, [x16, :lo12:g_gles2_tbl+2240]\n\tbr x16\n"
    ".globl glTexBuffer\n\t.type glTexBuffer, %function\nglTexBuffer:\n\tadrp x16, g_gles2_tbl+2248\n\tldr x16, [x16, :lo12:g_gles2_tbl+2248]\n\tbr x16\n"
    ".globl glTexBufferRange\n\t.type glTexBufferRange, %function\nglTexBufferRange:\n\tadrp x16, g_gles2_tbl+2256\n\tldr x16, [x16, :lo12:g_gles2_tbl+2256]\n\tbr x16\n"
    ".globl glTexImage2D\n\t.type glTexImage2D, %function\nglTexImage2D:\n\tadrp x16, g_gles2_tbl+2264\n\tldr x16, [x16, :lo12:g_gles2_tbl+2264]\n\tbr x16\n"
    ".globl glTexImage3D\n\t.type glTexImage3D, %function\nglTexImage3D:\n\tadrp x16, g_gles2_tbl+2272\n\tldr x16, [x16, :lo12:g_gles2_tbl+2272]\n\tbr x16\n"
    ".globl glTexStorage2D\n\t.type glTexStorage2D, %function\nglTexStorage2D:\n\tadrp x16, g_gles2_tbl+2280\n\tldr x16, [x16, :lo12:g_gles2_tbl+2280]\n\tbr x16\n"
    ".globl glTexStorage2DMultisample\n\t.type glTexStorage2DMultisample, %function\nglTexStorage2DMultisample:\n\tadrp x16, g_gles2_tbl+2288\n\tldr x16, [x16, :lo12:g_gles2_tbl+2288]\n\tbr x16\n"
    ".globl glTexStorage3D\n\t.type glTexStorage3D, %function\nglTexStorage3D:\n\tadrp x16, g_gles2_tbl+2296\n\tldr x16, [x16, :lo12:g_gles2_tbl+2296]\n\tbr x16\n"
    ".globl glTexStorage3DMultisample\n\t.type glTexStorage3DMultisample, %function\nglTexStorage3DMultisample:\n\tadrp x16, g_gles2_tbl+2304\n\tldr x16, [x16, :lo12:g_gles2_tbl+2304]\n\tbr x16\n"
    ".globl glTexSubImage2D\n\t.type glTexSubImage2D, %function\nglTexSubImage2D:\n\tadrp x16, g_gles2_tbl+2312\n\tldr x16, [x16, :lo12:g_gles2_tbl+2312]\n\tbr x16\n"
    ".globl glTexSubImage3D\n\t.type glTexSubImage3D, %function\nglTexSubImage3D:\n\tadrp x16, g_gles2_tbl+2320\n\tldr x16, [x16, :lo12:g_gles2_tbl+2320]\n\tbr x16\n"
    ".globl glTransformFeedbackVaryings\n\t.type glTransformFeedbackVaryings, %function\nglTransformFeedbackVaryings:\n\tadrp x16, g_gles2_tbl+2328\n\tldr x16, [x16, :lo12:g_gles2_tbl+2328]\n\tbr x16\n"
    ".globl glUniform1f\n\t.type glUniform1f, %function\nglUniform1f:\n\tadrp x16, g_gles2_tbl+2336\n\tldr x16, [x16, :lo12:g_gles2_tbl+2336]\n\tbr x16\n"
    ".globl glUniform1fv\n\t.type glUniform1fv, %function\nglUniform1fv:\n\tadrp x16, g_gles2_tbl+2344\n\tldr x16, [x16, :lo12:g_gles2_tbl+2344]\n\tbr x16\n"
    ".globl glUniform1i\n\t.type glUniform1i, %function\nglUniform1i:\n\tadrp x16, g_gles2_tbl+2352\n\tldr x16, [x16, :lo12:g_gles2_tbl+2352]\n\tbr x16\n"
    ".globl glUniform1iv\n\t.type glUniform1iv, %function\nglUniform1iv:\n\tadrp x16, g_gles2_tbl+2360\n\tldr x16, [x16, :lo12:g_gles2_tbl+2360]\n\tbr x16\n"
    ".globl glUniform1ui\n\t.type glUniform1ui, %function\nglUniform1ui:\n\tadrp x16, g_gles2_tbl+2368\n\tldr x16, [x16, :lo12:g_gles2_tbl+2368]\n\tbr x16\n"
    ".globl glUniform1uiv\n\t.type glUniform1uiv, %function\nglUniform1uiv:\n\tadrp x16, g_gles2_tbl+2376\n\tldr x16, [x16, :lo12:g_gles2_tbl+2376]\n\tbr x16\n"
    ".globl glUniform2f\n\t.type glUniform2f, %function\nglUniform2f:\n\tadrp x16, g_gles2_tbl+2384\n\tldr x16, [x16, :lo12:g_gles2_tbl+2384]\n\tbr x16\n"
    ".globl glUniform2fv\n\t.type glUniform2fv, %function\nglUniform2fv:\n\tadrp x16, g_gles2_tbl+2392\n\tldr x16, [x16, :lo12:g_gles2_tbl+2392]\n\tbr x16\n"
    ".globl glUniform2i\n\t.type glUniform2i, %function\nglUniform2i:\n\tadrp x16, g_gles2_tbl+2400\n\tldr x16, [x16, :lo12:g_gles2_tbl+2400]\n\tbr x16\n"
    ".globl glUniform2iv\n\t.type glUniform2iv, %function\nglUniform2iv:\n\tadrp x16, g_gles2_tbl+2408\n\tldr x16, [x16, :lo12:g_gles2_tbl+2408]\n\tbr x16\n"
    ".globl glUniform2ui\n\t.type glUniform2ui, %function\nglUniform2ui:\n\tadrp x16, g_gles2_tbl+2416\n\tldr x16, [x16, :lo12:g_gles2_tbl+2416]\n\tbr x16\n"
    ".globl glUniform2uiv\n\t.type glUniform2uiv, %function\nglUniform2uiv:\n\tadrp x16, g_gles2_tbl+2424\n\tldr x16, [x16, :lo12:g_gles2_tbl+2424]\n\tbr x16\n"
    ".globl glUniform3f\n\t.type glUniform3f, %function\nglUniform3f:\n\tadrp x16, g_gles2_tbl+2432\n\tldr x16, [x16, :lo12:g_gles2_tbl+2432]\n\tbr x16\n"
    ".globl glUniform3fv\n\t.type glUniform3fv, %function\nglUniform3fv:\n\tadrp x16, g_gles2_tbl+2440\n\tldr x16, [x16, :lo12:g_gles2_tbl+2440]\n\tbr x16\n"
    ".globl glUniform3i\n\t.type glUniform3i, %function\nglUniform3i:\n\tadrp x16, g_gles2_tbl+2448\n\tldr x16, [x16, :lo12:g_gles2_tbl+2448]\n\tbr x16\n"
    ".globl glUniform3iv\n\t.type glUniform3iv, %function\nglUniform3iv:\n\tadrp x16, g_gles2_tbl+2456\n\tldr x16, [x16, :lo12:g_gles2_tbl+2456]\n\tbr x16\n"
    ".globl glUniform3ui\n\t.type glUniform3ui, %function\nglUniform3ui:\n\tadrp x16, g_gles2_tbl+2464\n\tldr x16, [x16, :lo12:g_gles2_tbl+2464]\n\tbr x16\n"
    ".globl glUniform3uiv\n\t.type glUniform3uiv, %function\nglUniform3uiv:\n\tadrp x16, g_gles2_tbl+2472\n\tldr x16, [x16, :lo12:g_gles2_tbl+2472]\n\tbr x16\n"
    ".globl glUniform4f\n\t.type glUniform4f, %function\nglUniform4f:\n\tadrp x16, g_gles2_tbl+2480\n\tldr x16, [x16, :lo12:g_gles2_tbl+2480]\n\tbr x16\n"
    ".globl glUniform4fv\n\t.type glUniform4fv, %function\nglUniform4fv:\n\tadrp x16, g_gles2_tbl+2488\n\tldr x16, [x16, :lo12:g_gles2_tbl+2488]\n\tbr x16\n"
    ".globl glUniform4i\n\t.type glUniform4i, %function\nglUniform4i:\n\tadrp x16, g_gles2_tbl+2496\n\tldr x16, [x16, :lo12:g_gles2_tbl+2496]\n\tbr x16\n"
    ".globl glUniform4iv\n\t.type glUniform4iv, %function\nglUniform4iv:\n\tadrp x16, g_gles2_tbl+2504\n\tldr x16, [x16, :lo12:g_gles2_tbl+2504]\n\tbr x16\n"
    ".globl glUniform4ui\n\t.type glUniform4ui, %function\nglUniform4ui:\n\tadrp x16, g_gles2_tbl+2512\n\tldr x16, [x16, :lo12:g_gles2_tbl+2512]\n\tbr x16\n"
    ".globl glUniform4uiv\n\t.type glUniform4uiv, %function\nglUniform4uiv:\n\tadrp x16, g_gles2_tbl+2520\n\tldr x16, [x16, :lo12:g_gles2_tbl+2520]\n\tbr x16\n"
    ".globl glUniformBlockBinding\n\t.type glUniformBlockBinding, %function\nglUniformBlockBinding:\n\tadrp x16, g_gles2_tbl+2528\n\tldr x16, [x16, :lo12:g_gles2_tbl+2528]\n\tbr x16\n"
    ".globl glUniformMatrix2fv\n\t.type glUniformMatrix2fv, %function\nglUniformMatrix2fv:\n\tadrp x16, g_gles2_tbl+2536\n\tldr x16, [x16, :lo12:g_gles2_tbl+2536]\n\tbr x16\n"
    ".globl glUniformMatrix2x3fv\n\t.type glUniformMatrix2x3fv, %function\nglUniformMatrix2x3fv:\n\tadrp x16, g_gles2_tbl+2544\n\tldr x16, [x16, :lo12:g_gles2_tbl+2544]\n\tbr x16\n"
    ".globl glUniformMatrix2x4fv\n\t.type glUniformMatrix2x4fv, %function\nglUniformMatrix2x4fv:\n\tadrp x16, g_gles2_tbl+2552\n\tldr x16, [x16, :lo12:g_gles2_tbl+2552]\n\tbr x16\n"
    ".globl glUniformMatrix3fv\n\t.type glUniformMatrix3fv, %function\nglUniformMatrix3fv:\n\tadrp x16, g_gles2_tbl+2560\n\tldr x16, [x16, :lo12:g_gles2_tbl+2560]\n\tbr x16\n"
    ".globl glUniformMatrix3x2fv\n\t.type glUniformMatrix3x2fv, %function\nglUniformMatrix3x2fv:\n\tadrp x16, g_gles2_tbl+2568\n\tldr x16, [x16, :lo12:g_gles2_tbl+2568]\n\tbr x16\n"
    ".globl glUniformMatrix3x4fv\n\t.type glUniformMatrix3x4fv, %function\nglUniformMatrix3x4fv:\n\tadrp x16, g_gles2_tbl+2576\n\tldr x16, [x16, :lo12:g_gles2_tbl+2576]\n\tbr x16\n"
    ".globl glUniformMatrix4fv\n\t.type glUniformMatrix4fv, %function\nglUniformMatrix4fv:\n\tadrp x16, g_gles2_tbl+2584\n\tldr x16, [x16, :lo12:g_gles2_tbl+2584]\n\tbr x16\n"
    ".globl glUniformMatrix4x2fv\n\t.type glUniformMatrix4x2fv, %function\nglUniformMatrix4x2fv:\n\tadrp x16, g_gles2_tbl+2592\n\tldr x16, [x16, :lo12:g_gles2_tbl+2592]\n\tbr x16\n"
    ".globl glUniformMatrix4x3fv\n\t.type glUniformMatrix4x3fv, %function\nglUniformMatrix4x3fv:\n\tadrp x16, g_gles2_tbl+2600\n\tldr x16, [x16, :lo12:g_gles2_tbl+2600]\n\tbr x16\n"
    ".globl glUnmapBuffer\n\t.type glUnmapBuffer, %function\nglUnmapBuffer:\n\tadrp x16, g_gles2_tbl+2608\n\tldr x16, [x16, :lo12:g_gles2_tbl+2608]\n\tbr x16\n"
    ".globl glUseProgram\n\t.type glUseProgram, %function\nglUseProgram:\n\tadrp x16, g_gles2_tbl+2616\n\tldr x16, [x16, :lo12:g_gles2_tbl+2616]\n\tbr x16\n"
    ".globl glUseProgramStages\n\t.type glUseProgramStages, %function\nglUseProgramStages:\n\tadrp x16, g_gles2_tbl+2624\n\tldr x16, [x16, :lo12:g_gles2_tbl+2624]\n\tbr x16\n"
    ".globl glValidateProgram\n\t.type glValidateProgram, %function\nglValidateProgram:\n\tadrp x16, g_gles2_tbl+2632\n\tldr x16, [x16, :lo12:g_gles2_tbl+2632]\n\tbr x16\n"
    ".globl glValidateProgramPipeline\n\t.type glValidateProgramPipeline, %function\nglValidateProgramPipeline:\n\tadrp x16, g_gles2_tbl+2640\n\tldr x16, [x16, :lo12:g_gles2_tbl+2640]\n\tbr x16\n"
    ".globl glVertexAttrib1f\n\t.type glVertexAttrib1f, %function\nglVertexAttrib1f:\n\tadrp x16, g_gles2_tbl+2648\n\tldr x16, [x16, :lo12:g_gles2_tbl+2648]\n\tbr x16\n"
    ".globl glVertexAttrib1fv\n\t.type glVertexAttrib1fv, %function\nglVertexAttrib1fv:\n\tadrp x16, g_gles2_tbl+2656\n\tldr x16, [x16, :lo12:g_gles2_tbl+2656]\n\tbr x16\n"
    ".globl glVertexAttrib2f\n\t.type glVertexAttrib2f, %function\nglVertexAttrib2f:\n\tadrp x16, g_gles2_tbl+2664\n\tldr x16, [x16, :lo12:g_gles2_tbl+2664]\n\tbr x16\n"
    ".globl glVertexAttrib2fv\n\t.type glVertexAttrib2fv, %function\nglVertexAttrib2fv:\n\tadrp x16, g_gles2_tbl+2672\n\tldr x16, [x16, :lo12:g_gles2_tbl+2672]\n\tbr x16\n"
    ".globl glVertexAttrib3f\n\t.type glVertexAttrib3f, %function\nglVertexAttrib3f:\n\tadrp x16, g_gles2_tbl+2680\n\tldr x16, [x16, :lo12:g_gles2_tbl+2680]\n\tbr x16\n"
    ".globl glVertexAttrib3fv\n\t.type glVertexAttrib3fv, %function\nglVertexAttrib3fv:\n\tadrp x16, g_gles2_tbl+2688\n\tldr x16, [x16, :lo12:g_gles2_tbl+2688]\n\tbr x16\n"
    ".globl glVertexAttrib4f\n\t.type glVertexAttrib4f, %function\nglVertexAttrib4f:\n\tadrp x16, g_gles2_tbl+2696\n\tldr x16, [x16, :lo12:g_gles2_tbl+2696]\n\tbr x16\n"
    ".globl glVertexAttrib4fv\n\t.type glVertexAttrib4fv, %function\nglVertexAttrib4fv:\n\tadrp x16, g_gles2_tbl+2704\n\tldr x16, [x16, :lo12:g_gles2_tbl+2704]\n\tbr x16\n"
    ".globl glVertexAttribBinding\n\t.type glVertexAttribBinding, %function\nglVertexAttribBinding:\n\tadrp x16, g_gles2_tbl+2712\n\tldr x16, [x16, :lo12:g_gles2_tbl+2712]\n\tbr x16\n"
    ".globl glVertexAttribDivisor\n\t.type glVertexAttribDivisor, %function\nglVertexAttribDivisor:\n\tadrp x16, g_gles2_tbl+2720\n\tldr x16, [x16, :lo12:g_gles2_tbl+2720]\n\tbr x16\n"
    ".globl glVertexAttribFormat\n\t.type glVertexAttribFormat, %function\nglVertexAttribFormat:\n\tadrp x16, g_gles2_tbl+2728\n\tldr x16, [x16, :lo12:g_gles2_tbl+2728]\n\tbr x16\n"
    ".globl glVertexAttribI4i\n\t.type glVertexAttribI4i, %function\nglVertexAttribI4i:\n\tadrp x16, g_gles2_tbl+2736\n\tldr x16, [x16, :lo12:g_gles2_tbl+2736]\n\tbr x16\n"
    ".globl glVertexAttribI4iv\n\t.type glVertexAttribI4iv, %function\nglVertexAttribI4iv:\n\tadrp x16, g_gles2_tbl+2744\n\tldr x16, [x16, :lo12:g_gles2_tbl+2744]\n\tbr x16\n"
    ".globl glVertexAttribI4ui\n\t.type glVertexAttribI4ui, %function\nglVertexAttribI4ui:\n\tadrp x16, g_gles2_tbl+2752\n\tldr x16, [x16, :lo12:g_gles2_tbl+2752]\n\tbr x16\n"
    ".globl glVertexAttribI4uiv\n\t.type glVertexAttribI4uiv, %function\nglVertexAttribI4uiv:\n\tadrp x16, g_gles2_tbl+2760\n\tldr x16, [x16, :lo12:g_gles2_tbl+2760]\n\tbr x16\n"
    ".globl glVertexAttribIFormat\n\t.type glVertexAttribIFormat, %function\nglVertexAttribIFormat:\n\tadrp x16, g_gles2_tbl+2768\n\tldr x16, [x16, :lo12:g_gles2_tbl+2768]\n\tbr x16\n"
    ".globl glVertexAttribIPointer\n\t.type glVertexAttribIPointer, %function\nglVertexAttribIPointer:\n\tadrp x16, g_gles2_tbl+2776\n\tldr x16, [x16, :lo12:g_gles2_tbl+2776]\n\tbr x16\n"
    ".globl glVertexAttribPointer\n\t.type glVertexAttribPointer, %function\nglVertexAttribPointer:\n\tadrp x16, g_gles2_tbl+2784\n\tldr x16, [x16, :lo12:g_gles2_tbl+2784]\n\tbr x16\n"
    ".globl glVertexBindingDivisor\n\t.type glVertexBindingDivisor, %function\nglVertexBindingDivisor:\n\tadrp x16, g_gles2_tbl+2792\n\tldr x16, [x16, :lo12:g_gles2_tbl+2792]\n\tbr x16\n"
    ".globl glViewport\n\t.type glViewport, %function\nglViewport:\n\tadrp x16, g_gles2_tbl+2800\n\tldr x16, [x16, :lo12:g_gles2_tbl+2800]\n\tbr x16\n"
    ".globl glWaitSync\n\t.type glWaitSync, %function\nglWaitSync:\n\tadrp x16, g_gles2_tbl+2808\n\tldr x16, [x16, :lo12:g_gles2_tbl+2808]\n\tbr x16\n"
);
#elif defined(__arm__)
__asm__(
    ".arm\n"
    ".globl glActiveShaderProgram\n\t.type glActiveShaderProgram, %function\nglActiveShaderProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #0]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glActiveTexture\n\t.type glActiveTexture, %function\nglActiveTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #4]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glAttachShader\n\t.type glAttachShader, %function\nglAttachShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #8]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBeginQuery\n\t.type glBeginQuery, %function\nglBeginQuery:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #12]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBeginTransformFeedback\n\t.type glBeginTransformFeedback, %function\nglBeginTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #16]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindAttribLocation\n\t.type glBindAttribLocation, %function\nglBindAttribLocation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #20]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindBuffer\n\t.type glBindBuffer, %function\nglBindBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #24]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindBufferBase\n\t.type glBindBufferBase, %function\nglBindBufferBase:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #28]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindBufferRange\n\t.type glBindBufferRange, %function\nglBindBufferRange:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #32]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindFramebuffer\n\t.type glBindFramebuffer, %function\nglBindFramebuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #36]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindImageTexture\n\t.type glBindImageTexture, %function\nglBindImageTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #40]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindProgramPipeline\n\t.type glBindProgramPipeline, %function\nglBindProgramPipeline:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #44]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindRenderbuffer\n\t.type glBindRenderbuffer, %function\nglBindRenderbuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #48]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindSampler\n\t.type glBindSampler, %function\nglBindSampler:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #52]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindTexture\n\t.type glBindTexture, %function\nglBindTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #56]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindTransformFeedback\n\t.type glBindTransformFeedback, %function\nglBindTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #60]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindVertexArray\n\t.type glBindVertexArray, %function\nglBindVertexArray:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #64]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBindVertexBuffer\n\t.type glBindVertexBuffer, %function\nglBindVertexBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #68]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendBarrier\n\t.type glBlendBarrier, %function\nglBlendBarrier:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #72]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendColor\n\t.type glBlendColor, %function\nglBlendColor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #76]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendEquation\n\t.type glBlendEquation, %function\nglBlendEquation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #80]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendEquationSeparate\n\t.type glBlendEquationSeparate, %function\nglBlendEquationSeparate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #84]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendEquationSeparatei\n\t.type glBlendEquationSeparatei, %function\nglBlendEquationSeparatei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #88]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendEquationi\n\t.type glBlendEquationi, %function\nglBlendEquationi:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #92]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendFunc\n\t.type glBlendFunc, %function\nglBlendFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #96]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendFuncSeparate\n\t.type glBlendFuncSeparate, %function\nglBlendFuncSeparate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #100]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendFuncSeparatei\n\t.type glBlendFuncSeparatei, %function\nglBlendFuncSeparatei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #104]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlendFunci\n\t.type glBlendFunci, %function\nglBlendFunci:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #108]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBlitFramebuffer\n\t.type glBlitFramebuffer, %function\nglBlitFramebuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #112]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBufferData\n\t.type glBufferData, %function\nglBufferData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #116]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glBufferSubData\n\t.type glBufferSubData, %function\nglBufferSubData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #120]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCheckFramebufferStatus\n\t.type glCheckFramebufferStatus, %function\nglCheckFramebufferStatus:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #124]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClear\n\t.type glClear, %function\nglClear:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #128]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearBufferfi\n\t.type glClearBufferfi, %function\nglClearBufferfi:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #132]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearBufferfv\n\t.type glClearBufferfv, %function\nglClearBufferfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #136]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearBufferiv\n\t.type glClearBufferiv, %function\nglClearBufferiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #140]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearBufferuiv\n\t.type glClearBufferuiv, %function\nglClearBufferuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #144]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearColor\n\t.type glClearColor, %function\nglClearColor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #148]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearDepthf\n\t.type glClearDepthf, %function\nglClearDepthf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #152]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClearStencil\n\t.type glClearStencil, %function\nglClearStencil:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #156]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glClientWaitSync\n\t.type glClientWaitSync, %function\nglClientWaitSync:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #160]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glColorMask\n\t.type glColorMask, %function\nglColorMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #164]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glColorMaski\n\t.type glColorMaski, %function\nglColorMaski:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #168]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCompileShader\n\t.type glCompileShader, %function\nglCompileShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #172]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCompressedTexImage2D\n\t.type glCompressedTexImage2D, %function\nglCompressedTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #176]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCompressedTexImage3D\n\t.type glCompressedTexImage3D, %function\nglCompressedTexImage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #180]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCompressedTexSubImage2D\n\t.type glCompressedTexSubImage2D, %function\nglCompressedTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #184]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCompressedTexSubImage3D\n\t.type glCompressedTexSubImage3D, %function\nglCompressedTexSubImage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #188]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCopyBufferSubData\n\t.type glCopyBufferSubData, %function\nglCopyBufferSubData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #192]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCopyImageSubData\n\t.type glCopyImageSubData, %function\nglCopyImageSubData:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #196]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCopyTexImage2D\n\t.type glCopyTexImage2D, %function\nglCopyTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #200]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCopyTexSubImage2D\n\t.type glCopyTexSubImage2D, %function\nglCopyTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #204]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCopyTexSubImage3D\n\t.type glCopyTexSubImage3D, %function\nglCopyTexSubImage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #208]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCreateProgram\n\t.type glCreateProgram, %function\nglCreateProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #212]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCreateShader\n\t.type glCreateShader, %function\nglCreateShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #216]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCreateShaderProgramv\n\t.type glCreateShaderProgramv, %function\nglCreateShaderProgramv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #220]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glCullFace\n\t.type glCullFace, %function\nglCullFace:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #224]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDebugMessageCallback\n\t.type glDebugMessageCallback, %function\nglDebugMessageCallback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #228]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDebugMessageControl\n\t.type glDebugMessageControl, %function\nglDebugMessageControl:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #232]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDebugMessageInsert\n\t.type glDebugMessageInsert, %function\nglDebugMessageInsert:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #236]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteBuffers\n\t.type glDeleteBuffers, %function\nglDeleteBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #240]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteFramebuffers\n\t.type glDeleteFramebuffers, %function\nglDeleteFramebuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #244]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteProgram\n\t.type glDeleteProgram, %function\nglDeleteProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #248]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteProgramPipelines\n\t.type glDeleteProgramPipelines, %function\nglDeleteProgramPipelines:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #252]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteQueries\n\t.type glDeleteQueries, %function\nglDeleteQueries:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #256]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteRenderbuffers\n\t.type glDeleteRenderbuffers, %function\nglDeleteRenderbuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #260]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteSamplers\n\t.type glDeleteSamplers, %function\nglDeleteSamplers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #264]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteShader\n\t.type glDeleteShader, %function\nglDeleteShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #268]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteSync\n\t.type glDeleteSync, %function\nglDeleteSync:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #272]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteTextures\n\t.type glDeleteTextures, %function\nglDeleteTextures:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #276]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteTransformFeedbacks\n\t.type glDeleteTransformFeedbacks, %function\nglDeleteTransformFeedbacks:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #280]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDeleteVertexArrays\n\t.type glDeleteVertexArrays, %function\nglDeleteVertexArrays:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #284]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDepthFunc\n\t.type glDepthFunc, %function\nglDepthFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #288]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDepthMask\n\t.type glDepthMask, %function\nglDepthMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #292]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDepthRangef\n\t.type glDepthRangef, %function\nglDepthRangef:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #296]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDetachShader\n\t.type glDetachShader, %function\nglDetachShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #300]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDisable\n\t.type glDisable, %function\nglDisable:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #304]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDisableVertexAttribArray\n\t.type glDisableVertexAttribArray, %function\nglDisableVertexAttribArray:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #308]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDisablei\n\t.type glDisablei, %function\nglDisablei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #312]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDispatchCompute\n\t.type glDispatchCompute, %function\nglDispatchCompute:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #316]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDispatchComputeIndirect\n\t.type glDispatchComputeIndirect, %function\nglDispatchComputeIndirect:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #320]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawArrays\n\t.type glDrawArrays, %function\nglDrawArrays:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #324]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawArraysIndirect\n\t.type glDrawArraysIndirect, %function\nglDrawArraysIndirect:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #328]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawArraysInstanced\n\t.type glDrawArraysInstanced, %function\nglDrawArraysInstanced:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #332]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawBuffers\n\t.type glDrawBuffers, %function\nglDrawBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #336]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawElements\n\t.type glDrawElements, %function\nglDrawElements:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #340]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawElementsBaseVertex\n\t.type glDrawElementsBaseVertex, %function\nglDrawElementsBaseVertex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #344]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawElementsIndirect\n\t.type glDrawElementsIndirect, %function\nglDrawElementsIndirect:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #348]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawElementsInstanced\n\t.type glDrawElementsInstanced, %function\nglDrawElementsInstanced:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #352]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawElementsInstancedBaseVertex\n\t.type glDrawElementsInstancedBaseVertex, %function\nglDrawElementsInstancedBaseVertex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #356]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawRangeElements\n\t.type glDrawRangeElements, %function\nglDrawRangeElements:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #360]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glDrawRangeElementsBaseVertex\n\t.type glDrawRangeElementsBaseVertex, %function\nglDrawRangeElementsBaseVertex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #364]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glEnable\n\t.type glEnable, %function\nglEnable:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #368]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glEnableVertexAttribArray\n\t.type glEnableVertexAttribArray, %function\nglEnableVertexAttribArray:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #372]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glEnablei\n\t.type glEnablei, %function\nglEnablei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #376]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glEndQuery\n\t.type glEndQuery, %function\nglEndQuery:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #380]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glEndTransformFeedback\n\t.type glEndTransformFeedback, %function\nglEndTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #384]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFenceSync\n\t.type glFenceSync, %function\nglFenceSync:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #388]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFinish\n\t.type glFinish, %function\nglFinish:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #392]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFlush\n\t.type glFlush, %function\nglFlush:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #396]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFlushMappedBufferRange\n\t.type glFlushMappedBufferRange, %function\nglFlushMappedBufferRange:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #400]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFramebufferParameteri\n\t.type glFramebufferParameteri, %function\nglFramebufferParameteri:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #404]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFramebufferRenderbuffer\n\t.type glFramebufferRenderbuffer, %function\nglFramebufferRenderbuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #408]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFramebufferTexture\n\t.type glFramebufferTexture, %function\nglFramebufferTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #412]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFramebufferTexture2D\n\t.type glFramebufferTexture2D, %function\nglFramebufferTexture2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #416]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFramebufferTextureLayer\n\t.type glFramebufferTextureLayer, %function\nglFramebufferTextureLayer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #420]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glFrontFace\n\t.type glFrontFace, %function\nglFrontFace:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #424]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenBuffers\n\t.type glGenBuffers, %function\nglGenBuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #428]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenFramebuffers\n\t.type glGenFramebuffers, %function\nglGenFramebuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #432]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenProgramPipelines\n\t.type glGenProgramPipelines, %function\nglGenProgramPipelines:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #436]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenQueries\n\t.type glGenQueries, %function\nglGenQueries:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #440]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenRenderbuffers\n\t.type glGenRenderbuffers, %function\nglGenRenderbuffers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #444]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenSamplers\n\t.type glGenSamplers, %function\nglGenSamplers:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #448]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenTextures\n\t.type glGenTextures, %function\nglGenTextures:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #452]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenTransformFeedbacks\n\t.type glGenTransformFeedbacks, %function\nglGenTransformFeedbacks:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #456]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenVertexArrays\n\t.type glGenVertexArrays, %function\nglGenVertexArrays:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #460]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGenerateMipmap\n\t.type glGenerateMipmap, %function\nglGenerateMipmap:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #464]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetActiveAttrib\n\t.type glGetActiveAttrib, %function\nglGetActiveAttrib:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #468]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetActiveUniform\n\t.type glGetActiveUniform, %function\nglGetActiveUniform:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #472]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetActiveUniformBlockName\n\t.type glGetActiveUniformBlockName, %function\nglGetActiveUniformBlockName:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #476]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetActiveUniformBlockiv\n\t.type glGetActiveUniformBlockiv, %function\nglGetActiveUniformBlockiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #480]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetActiveUniformsiv\n\t.type glGetActiveUniformsiv, %function\nglGetActiveUniformsiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #484]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetAttachedShaders\n\t.type glGetAttachedShaders, %function\nglGetAttachedShaders:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #488]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetAttribLocation\n\t.type glGetAttribLocation, %function\nglGetAttribLocation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #492]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetBooleani_v\n\t.type glGetBooleani_v, %function\nglGetBooleani_v:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #496]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetBooleanv\n\t.type glGetBooleanv, %function\nglGetBooleanv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #500]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetBufferParameteri64v\n\t.type glGetBufferParameteri64v, %function\nglGetBufferParameteri64v:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #504]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetBufferParameteriv\n\t.type glGetBufferParameteriv, %function\nglGetBufferParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #508]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetBufferPointerv\n\t.type glGetBufferPointerv, %function\nglGetBufferPointerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #512]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetDebugMessageLog\n\t.type glGetDebugMessageLog, %function\nglGetDebugMessageLog:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #516]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetError\n\t.type glGetError, %function\nglGetError:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #520]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetFloatv\n\t.type glGetFloatv, %function\nglGetFloatv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #524]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetFragDataLocation\n\t.type glGetFragDataLocation, %function\nglGetFragDataLocation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #528]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetFramebufferAttachmentParameteriv\n\t.type glGetFramebufferAttachmentParameteriv, %function\nglGetFramebufferAttachmentParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #532]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetFramebufferParameteriv\n\t.type glGetFramebufferParameteriv, %function\nglGetFramebufferParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #536]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetGraphicsResetStatus\n\t.type glGetGraphicsResetStatus, %function\nglGetGraphicsResetStatus:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #540]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetInteger64i_v\n\t.type glGetInteger64i_v, %function\nglGetInteger64i_v:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #544]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetInteger64v\n\t.type glGetInteger64v, %function\nglGetInteger64v:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #548]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetIntegeri_v\n\t.type glGetIntegeri_v, %function\nglGetIntegeri_v:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #552]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetIntegerv\n\t.type glGetIntegerv, %function\nglGetIntegerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #556]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetInternalformativ\n\t.type glGetInternalformativ, %function\nglGetInternalformativ:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #560]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetMultisamplefv\n\t.type glGetMultisamplefv, %function\nglGetMultisamplefv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #564]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetObjectLabel\n\t.type glGetObjectLabel, %function\nglGetObjectLabel:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #568]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetObjectPtrLabel\n\t.type glGetObjectPtrLabel, %function\nglGetObjectPtrLabel:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #572]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetPointerv\n\t.type glGetPointerv, %function\nglGetPointerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #576]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramBinary\n\t.type glGetProgramBinary, %function\nglGetProgramBinary:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #580]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramInfoLog\n\t.type glGetProgramInfoLog, %function\nglGetProgramInfoLog:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #584]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramInterfaceiv\n\t.type glGetProgramInterfaceiv, %function\nglGetProgramInterfaceiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #588]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramPipelineInfoLog\n\t.type glGetProgramPipelineInfoLog, %function\nglGetProgramPipelineInfoLog:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #592]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramPipelineiv\n\t.type glGetProgramPipelineiv, %function\nglGetProgramPipelineiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #596]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramResourceIndex\n\t.type glGetProgramResourceIndex, %function\nglGetProgramResourceIndex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #600]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramResourceLocation\n\t.type glGetProgramResourceLocation, %function\nglGetProgramResourceLocation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #604]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramResourceName\n\t.type glGetProgramResourceName, %function\nglGetProgramResourceName:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #608]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramResourceiv\n\t.type glGetProgramResourceiv, %function\nglGetProgramResourceiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #612]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetProgramiv\n\t.type glGetProgramiv, %function\nglGetProgramiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #616]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetQueryObjectuiv\n\t.type glGetQueryObjectuiv, %function\nglGetQueryObjectuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #620]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetQueryiv\n\t.type glGetQueryiv, %function\nglGetQueryiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #624]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetRenderbufferParameteriv\n\t.type glGetRenderbufferParameteriv, %function\nglGetRenderbufferParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #628]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetSamplerParameterIiv\n\t.type glGetSamplerParameterIiv, %function\nglGetSamplerParameterIiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #632]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetSamplerParameterIuiv\n\t.type glGetSamplerParameterIuiv, %function\nglGetSamplerParameterIuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #636]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetSamplerParameterfv\n\t.type glGetSamplerParameterfv, %function\nglGetSamplerParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #640]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetSamplerParameteriv\n\t.type glGetSamplerParameteriv, %function\nglGetSamplerParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #644]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetShaderInfoLog\n\t.type glGetShaderInfoLog, %function\nglGetShaderInfoLog:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #648]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetShaderPrecisionFormat\n\t.type glGetShaderPrecisionFormat, %function\nglGetShaderPrecisionFormat:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #652]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetShaderSource\n\t.type glGetShaderSource, %function\nglGetShaderSource:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #656]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetShaderiv\n\t.type glGetShaderiv, %function\nglGetShaderiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #660]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetString\n\t.type glGetString, %function\nglGetString:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #664]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetStringi\n\t.type glGetStringi, %function\nglGetStringi:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #668]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetSynciv\n\t.type glGetSynciv, %function\nglGetSynciv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #672]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexLevelParameterfv\n\t.type glGetTexLevelParameterfv, %function\nglGetTexLevelParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #676]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexLevelParameteriv\n\t.type glGetTexLevelParameteriv, %function\nglGetTexLevelParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #680]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexParameterIiv\n\t.type glGetTexParameterIiv, %function\nglGetTexParameterIiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #684]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexParameterIuiv\n\t.type glGetTexParameterIuiv, %function\nglGetTexParameterIuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #688]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexParameterfv\n\t.type glGetTexParameterfv, %function\nglGetTexParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #692]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTexParameteriv\n\t.type glGetTexParameteriv, %function\nglGetTexParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #696]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetTransformFeedbackVarying\n\t.type glGetTransformFeedbackVarying, %function\nglGetTransformFeedbackVarying:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #700]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformBlockIndex\n\t.type glGetUniformBlockIndex, %function\nglGetUniformBlockIndex:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #704]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformIndices\n\t.type glGetUniformIndices, %function\nglGetUniformIndices:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #708]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformLocation\n\t.type glGetUniformLocation, %function\nglGetUniformLocation:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #712]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformfv\n\t.type glGetUniformfv, %function\nglGetUniformfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #716]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformiv\n\t.type glGetUniformiv, %function\nglGetUniformiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #720]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetUniformuiv\n\t.type glGetUniformuiv, %function\nglGetUniformuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #724]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetVertexAttribIiv\n\t.type glGetVertexAttribIiv, %function\nglGetVertexAttribIiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #728]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetVertexAttribIuiv\n\t.type glGetVertexAttribIuiv, %function\nglGetVertexAttribIuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #732]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetVertexAttribPointerv\n\t.type glGetVertexAttribPointerv, %function\nglGetVertexAttribPointerv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #736]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetVertexAttribfv\n\t.type glGetVertexAttribfv, %function\nglGetVertexAttribfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #740]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetVertexAttribiv\n\t.type glGetVertexAttribiv, %function\nglGetVertexAttribiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #744]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetnUniformfv\n\t.type glGetnUniformfv, %function\nglGetnUniformfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #748]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetnUniformiv\n\t.type glGetnUniformiv, %function\nglGetnUniformiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #752]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glGetnUniformuiv\n\t.type glGetnUniformuiv, %function\nglGetnUniformuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #756]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glHint\n\t.type glHint, %function\nglHint:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #760]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glInvalidateFramebuffer\n\t.type glInvalidateFramebuffer, %function\nglInvalidateFramebuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #764]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glInvalidateSubFramebuffer\n\t.type glInvalidateSubFramebuffer, %function\nglInvalidateSubFramebuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #768]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsBuffer\n\t.type glIsBuffer, %function\nglIsBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #772]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsEnabled\n\t.type glIsEnabled, %function\nglIsEnabled:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #776]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsEnabledi\n\t.type glIsEnabledi, %function\nglIsEnabledi:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #780]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsFramebuffer\n\t.type glIsFramebuffer, %function\nglIsFramebuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #784]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsProgram\n\t.type glIsProgram, %function\nglIsProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #788]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsProgramPipeline\n\t.type glIsProgramPipeline, %function\nglIsProgramPipeline:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #792]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsQuery\n\t.type glIsQuery, %function\nglIsQuery:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #796]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsRenderbuffer\n\t.type glIsRenderbuffer, %function\nglIsRenderbuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #800]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsSampler\n\t.type glIsSampler, %function\nglIsSampler:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #804]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsShader\n\t.type glIsShader, %function\nglIsShader:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #808]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsSync\n\t.type glIsSync, %function\nglIsSync:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #812]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsTexture\n\t.type glIsTexture, %function\nglIsTexture:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #816]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsTransformFeedback\n\t.type glIsTransformFeedback, %function\nglIsTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #820]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glIsVertexArray\n\t.type glIsVertexArray, %function\nglIsVertexArray:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #824]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glLineWidth\n\t.type glLineWidth, %function\nglLineWidth:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #828]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glLinkProgram\n\t.type glLinkProgram, %function\nglLinkProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #832]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glMapBufferRange\n\t.type glMapBufferRange, %function\nglMapBufferRange:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #836]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glMemoryBarrier\n\t.type glMemoryBarrier, %function\nglMemoryBarrier:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #840]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glMemoryBarrierByRegion\n\t.type glMemoryBarrierByRegion, %function\nglMemoryBarrierByRegion:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #844]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glMinSampleShading\n\t.type glMinSampleShading, %function\nglMinSampleShading:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #848]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glObjectLabel\n\t.type glObjectLabel, %function\nglObjectLabel:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #852]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glObjectPtrLabel\n\t.type glObjectPtrLabel, %function\nglObjectPtrLabel:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #856]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPatchParameteri\n\t.type glPatchParameteri, %function\nglPatchParameteri:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #860]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPauseTransformFeedback\n\t.type glPauseTransformFeedback, %function\nglPauseTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #864]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPixelStorei\n\t.type glPixelStorei, %function\nglPixelStorei:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #868]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPolygonOffset\n\t.type glPolygonOffset, %function\nglPolygonOffset:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #872]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPopDebugGroup\n\t.type glPopDebugGroup, %function\nglPopDebugGroup:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #876]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPrimitiveBoundingBox\n\t.type glPrimitiveBoundingBox, %function\nglPrimitiveBoundingBox:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #880]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramBinary\n\t.type glProgramBinary, %function\nglProgramBinary:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #884]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramParameteri\n\t.type glProgramParameteri, %function\nglProgramParameteri:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #888]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1f\n\t.type glProgramUniform1f, %function\nglProgramUniform1f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #892]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1fv\n\t.type glProgramUniform1fv, %function\nglProgramUniform1fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #896]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1i\n\t.type glProgramUniform1i, %function\nglProgramUniform1i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #900]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1iv\n\t.type glProgramUniform1iv, %function\nglProgramUniform1iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #904]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1ui\n\t.type glProgramUniform1ui, %function\nglProgramUniform1ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #908]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform1uiv\n\t.type glProgramUniform1uiv, %function\nglProgramUniform1uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #912]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2f\n\t.type glProgramUniform2f, %function\nglProgramUniform2f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #916]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2fv\n\t.type glProgramUniform2fv, %function\nglProgramUniform2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #920]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2i\n\t.type glProgramUniform2i, %function\nglProgramUniform2i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #924]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2iv\n\t.type glProgramUniform2iv, %function\nglProgramUniform2iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #928]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2ui\n\t.type glProgramUniform2ui, %function\nglProgramUniform2ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #932]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform2uiv\n\t.type glProgramUniform2uiv, %function\nglProgramUniform2uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #936]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3f\n\t.type glProgramUniform3f, %function\nglProgramUniform3f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #940]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3fv\n\t.type glProgramUniform3fv, %function\nglProgramUniform3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #944]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3i\n\t.type glProgramUniform3i, %function\nglProgramUniform3i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #948]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3iv\n\t.type glProgramUniform3iv, %function\nglProgramUniform3iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #952]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3ui\n\t.type glProgramUniform3ui, %function\nglProgramUniform3ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #956]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform3uiv\n\t.type glProgramUniform3uiv, %function\nglProgramUniform3uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #960]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4f\n\t.type glProgramUniform4f, %function\nglProgramUniform4f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #964]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4fv\n\t.type glProgramUniform4fv, %function\nglProgramUniform4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #968]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4i\n\t.type glProgramUniform4i, %function\nglProgramUniform4i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #972]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4iv\n\t.type glProgramUniform4iv, %function\nglProgramUniform4iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #976]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4ui\n\t.type glProgramUniform4ui, %function\nglProgramUniform4ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #980]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniform4uiv\n\t.type glProgramUniform4uiv, %function\nglProgramUniform4uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #984]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix2fv\n\t.type glProgramUniformMatrix2fv, %function\nglProgramUniformMatrix2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #988]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix2x3fv\n\t.type glProgramUniformMatrix2x3fv, %function\nglProgramUniformMatrix2x3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #992]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix2x4fv\n\t.type glProgramUniformMatrix2x4fv, %function\nglProgramUniformMatrix2x4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #996]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix3fv\n\t.type glProgramUniformMatrix3fv, %function\nglProgramUniformMatrix3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1000]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix3x2fv\n\t.type glProgramUniformMatrix3x2fv, %function\nglProgramUniformMatrix3x2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1004]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix3x4fv\n\t.type glProgramUniformMatrix3x4fv, %function\nglProgramUniformMatrix3x4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1008]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix4fv\n\t.type glProgramUniformMatrix4fv, %function\nglProgramUniformMatrix4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1012]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix4x2fv\n\t.type glProgramUniformMatrix4x2fv, %function\nglProgramUniformMatrix4x2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1016]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glProgramUniformMatrix4x3fv\n\t.type glProgramUniformMatrix4x3fv, %function\nglProgramUniformMatrix4x3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1020]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glPushDebugGroup\n\t.type glPushDebugGroup, %function\nglPushDebugGroup:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1024]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glReadBuffer\n\t.type glReadBuffer, %function\nglReadBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1028]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glReadPixels\n\t.type glReadPixels, %function\nglReadPixels:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1032]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glReadnPixels\n\t.type glReadnPixels, %function\nglReadnPixels:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1036]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glReleaseShaderCompiler\n\t.type glReleaseShaderCompiler, %function\nglReleaseShaderCompiler:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1040]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glRenderbufferStorage\n\t.type glRenderbufferStorage, %function\nglRenderbufferStorage:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1044]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glRenderbufferStorageMultisample\n\t.type glRenderbufferStorageMultisample, %function\nglRenderbufferStorageMultisample:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1048]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glResumeTransformFeedback\n\t.type glResumeTransformFeedback, %function\nglResumeTransformFeedback:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1052]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSampleCoverage\n\t.type glSampleCoverage, %function\nglSampleCoverage:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1056]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSampleMaski\n\t.type glSampleMaski, %function\nglSampleMaski:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1060]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameterIiv\n\t.type glSamplerParameterIiv, %function\nglSamplerParameterIiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1064]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameterIuiv\n\t.type glSamplerParameterIuiv, %function\nglSamplerParameterIuiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1068]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameterf\n\t.type glSamplerParameterf, %function\nglSamplerParameterf:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1072]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameterfv\n\t.type glSamplerParameterfv, %function\nglSamplerParameterfv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1076]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameteri\n\t.type glSamplerParameteri, %function\nglSamplerParameteri:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1080]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glSamplerParameteriv\n\t.type glSamplerParameteriv, %function\nglSamplerParameteriv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1084]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glScissor\n\t.type glScissor, %function\nglScissor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1088]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glShaderBinary\n\t.type glShaderBinary, %function\nglShaderBinary:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1092]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glShaderSource\n\t.type glShaderSource, %function\nglShaderSource:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1096]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilFunc\n\t.type glStencilFunc, %function\nglStencilFunc:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1100]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilFuncSeparate\n\t.type glStencilFuncSeparate, %function\nglStencilFuncSeparate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1104]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilMask\n\t.type glStencilMask, %function\nglStencilMask:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1108]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilMaskSeparate\n\t.type glStencilMaskSeparate, %function\nglStencilMaskSeparate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1112]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilOp\n\t.type glStencilOp, %function\nglStencilOp:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1116]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glStencilOpSeparate\n\t.type glStencilOpSeparate, %function\nglStencilOpSeparate:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1120]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexBuffer\n\t.type glTexBuffer, %function\nglTexBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1124]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexBufferRange\n\t.type glTexBufferRange, %function\nglTexBufferRange:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1128]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexImage2D\n\t.type glTexImage2D, %function\nglTexImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1132]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexImage3D\n\t.type glTexImage3D, %function\nglTexImage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1136]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexStorage2D\n\t.type glTexStorage2D, %function\nglTexStorage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1140]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexStorage2DMultisample\n\t.type glTexStorage2DMultisample, %function\nglTexStorage2DMultisample:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1144]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexStorage3D\n\t.type glTexStorage3D, %function\nglTexStorage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1148]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexStorage3DMultisample\n\t.type glTexStorage3DMultisample, %function\nglTexStorage3DMultisample:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1152]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexSubImage2D\n\t.type glTexSubImage2D, %function\nglTexSubImage2D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1156]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTexSubImage3D\n\t.type glTexSubImage3D, %function\nglTexSubImage3D:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1160]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glTransformFeedbackVaryings\n\t.type glTransformFeedbackVaryings, %function\nglTransformFeedbackVaryings:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1164]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1f\n\t.type glUniform1f, %function\nglUniform1f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1168]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1fv\n\t.type glUniform1fv, %function\nglUniform1fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1172]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1i\n\t.type glUniform1i, %function\nglUniform1i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1176]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1iv\n\t.type glUniform1iv, %function\nglUniform1iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1180]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1ui\n\t.type glUniform1ui, %function\nglUniform1ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1184]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform1uiv\n\t.type glUniform1uiv, %function\nglUniform1uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1188]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2f\n\t.type glUniform2f, %function\nglUniform2f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1192]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2fv\n\t.type glUniform2fv, %function\nglUniform2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1196]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2i\n\t.type glUniform2i, %function\nglUniform2i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1200]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2iv\n\t.type glUniform2iv, %function\nglUniform2iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1204]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2ui\n\t.type glUniform2ui, %function\nglUniform2ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1208]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform2uiv\n\t.type glUniform2uiv, %function\nglUniform2uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1212]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3f\n\t.type glUniform3f, %function\nglUniform3f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1216]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3fv\n\t.type glUniform3fv, %function\nglUniform3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1220]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3i\n\t.type glUniform3i, %function\nglUniform3i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1224]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3iv\n\t.type glUniform3iv, %function\nglUniform3iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1228]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3ui\n\t.type glUniform3ui, %function\nglUniform3ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1232]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform3uiv\n\t.type glUniform3uiv, %function\nglUniform3uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1236]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4f\n\t.type glUniform4f, %function\nglUniform4f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1240]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4fv\n\t.type glUniform4fv, %function\nglUniform4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1244]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4i\n\t.type glUniform4i, %function\nglUniform4i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1248]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4iv\n\t.type glUniform4iv, %function\nglUniform4iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1252]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4ui\n\t.type glUniform4ui, %function\nglUniform4ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1256]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniform4uiv\n\t.type glUniform4uiv, %function\nglUniform4uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1260]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformBlockBinding\n\t.type glUniformBlockBinding, %function\nglUniformBlockBinding:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1264]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix2fv\n\t.type glUniformMatrix2fv, %function\nglUniformMatrix2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1268]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix2x3fv\n\t.type glUniformMatrix2x3fv, %function\nglUniformMatrix2x3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1272]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix2x4fv\n\t.type glUniformMatrix2x4fv, %function\nglUniformMatrix2x4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1276]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix3fv\n\t.type glUniformMatrix3fv, %function\nglUniformMatrix3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1280]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix3x2fv\n\t.type glUniformMatrix3x2fv, %function\nglUniformMatrix3x2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1284]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix3x4fv\n\t.type glUniformMatrix3x4fv, %function\nglUniformMatrix3x4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1288]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix4fv\n\t.type glUniformMatrix4fv, %function\nglUniformMatrix4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1292]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix4x2fv\n\t.type glUniformMatrix4x2fv, %function\nglUniformMatrix4x2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1296]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUniformMatrix4x3fv\n\t.type glUniformMatrix4x3fv, %function\nglUniformMatrix4x3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1300]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUnmapBuffer\n\t.type glUnmapBuffer, %function\nglUnmapBuffer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1304]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUseProgram\n\t.type glUseProgram, %function\nglUseProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1308]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glUseProgramStages\n\t.type glUseProgramStages, %function\nglUseProgramStages:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1312]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glValidateProgram\n\t.type glValidateProgram, %function\nglValidateProgram:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1316]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glValidateProgramPipeline\n\t.type glValidateProgramPipeline, %function\nglValidateProgramPipeline:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1320]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib1f\n\t.type glVertexAttrib1f, %function\nglVertexAttrib1f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1324]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib1fv\n\t.type glVertexAttrib1fv, %function\nglVertexAttrib1fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1328]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib2f\n\t.type glVertexAttrib2f, %function\nglVertexAttrib2f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1332]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib2fv\n\t.type glVertexAttrib2fv, %function\nglVertexAttrib2fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1336]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib3f\n\t.type glVertexAttrib3f, %function\nglVertexAttrib3f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1340]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib3fv\n\t.type glVertexAttrib3fv, %function\nglVertexAttrib3fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1344]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib4f\n\t.type glVertexAttrib4f, %function\nglVertexAttrib4f:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1348]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttrib4fv\n\t.type glVertexAttrib4fv, %function\nglVertexAttrib4fv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1352]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribBinding\n\t.type glVertexAttribBinding, %function\nglVertexAttribBinding:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1356]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribDivisor\n\t.type glVertexAttribDivisor, %function\nglVertexAttribDivisor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1360]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribFormat\n\t.type glVertexAttribFormat, %function\nglVertexAttribFormat:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1364]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribI4i\n\t.type glVertexAttribI4i, %function\nglVertexAttribI4i:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1368]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribI4iv\n\t.type glVertexAttribI4iv, %function\nglVertexAttribI4iv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1372]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribI4ui\n\t.type glVertexAttribI4ui, %function\nglVertexAttribI4ui:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1376]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribI4uiv\n\t.type glVertexAttribI4uiv, %function\nglVertexAttribI4uiv:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1380]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribIFormat\n\t.type glVertexAttribIFormat, %function\nglVertexAttribIFormat:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1384]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribIPointer\n\t.type glVertexAttribIPointer, %function\nglVertexAttribIPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1388]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexAttribPointer\n\t.type glVertexAttribPointer, %function\nglVertexAttribPointer:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1392]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glVertexBindingDivisor\n\t.type glVertexBindingDivisor, %function\nglVertexBindingDivisor:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1396]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glViewport\n\t.type glViewport, %function\nglViewport:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1400]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
    ".globl glWaitSync\n\t.type glWaitSync, %function\nglWaitSync:\n\tldr ip, 1f\n0:\tadd ip, pc, ip\n\tldr ip, [ip, #1404]\n\tbx ip\n1:\t.word g_gles2_tbl - (0b + 8)\n"
);
#endif

typedef unsigned int GLenum;
typedef int GLint;
typedef int GLsizei;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef unsigned long size_t_u;
typedef int pthread_key_t_c;

extern int pthread_key_create(pthread_key_t_c*, void (*)(void*));
extern void* pthread_getspecific(pthread_key_t_c);
extern int pthread_setspecific(pthread_key_t_c, const void*);

static pthread_key_t_c g_eglimg_key;
static int g_key_ready = 0;

static void (*g_real_glBindTexture)(GLenum, GLuint) = 0;
static void (*g_real_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*) = 0;
static void (*g_real_glTexStorage2D)(GLenum, GLsizei, GLenum, GLsizei, GLsizei) = 0;
static void (*g_real_glTexSubImage2D)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*) = 0;
static void (*g_real_glGetIntegerv)(GLenum, GLint*) = 0;
static void (*g_real_glEGLImageTargetTexture2DOES)(GLenum, void*) = 0;

static void wrap_glBindTexture(GLenum target, GLuint texture) {
    if (target == 0x0DE1u && g_key_ready) pthread_setspecific(g_eglimg_key, (const void*)0);
    if (g_real_glBindTexture) g_real_glBindTexture(target, texture);
}

static void wrap_glTexImage2D(GLenum target, GLint level, GLint internalformat,
                              GLsizei width, GLsizei height, GLint border,
                              GLenum format, GLenum type, const void* pixels) {
    if (target == 0x0DE1u && g_key_ready) pthread_setspecific(g_eglimg_key, (const void*)0);
    if (g_real_glTexImage2D) g_real_glTexImage2D(target, level, internalformat, width, height, border, format, type, pixels);
}

static void wrap_glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat,
                                GLsizei width, GLsizei height) {
    if (target == 0x0DE1u && g_key_ready) pthread_setspecific(g_eglimg_key, (const void*)0);
    if (g_real_glTexStorage2D) g_real_glTexStorage2D(target, levels, internalformat, width, height);
}

__attribute__((visibility("default")))
void glEGLImageTargetTexture2DOES(GLenum target, void* image) {
    if (!g_real_glEGLImageTargetTexture2DOES) {
        void* egl_h = dlopen(LIB_DIR "/egl/libEGL_mtk.so", RTLD_NOW | RTLD_LOCAL);
        if (egl_h) {
            void* (*gpa)(const char*) = dlsym(egl_h, "eglGetProcAddress");
            if (gpa) g_real_glEGLImageTargetTexture2DOES = gpa("glEGLImageTargetTexture2DOES");
        }
    }
    if (target == 0x0DE1u && g_key_ready) {
        pthread_setspecific(g_eglimg_key, image ? (const void*)1 : (const void*)0);
    }
    if (g_real_glEGLImageTargetTexture2DOES) g_real_glEGLImageTargetTexture2DOES(target, image);
}

static int calc_bpp(GLenum format, GLenum type) {
    if (type == 0x1401u) {
        if (format == 0x1908u || format == 0x80E1u) return 4;
        if (format == 0x1907u) return 3;
        if (format == 0x190Au || format == 0x8227u) return 2;
        if (format == 0x1909u || format == 0x1906u || format == 0x1903u) return 1;
    } else if (type == 0x8363u || type == 0x8033u || type == 0x8034u) {
        return 2;
    } else if (type == 0x140Bu || type == 0x8D61u) {
        if (format == 0x1908u) return 8;
    }
    return 0;
}

static void wrap_glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset,
                                 GLsizei width, GLsizei height, GLenum format, GLenum type,
                                 const void* pixels) {
    if (!g_real_glTexSubImage2D) return;
    if (target == 0x0DE1u && level == 0 && width > 0 && height > 1 && pixels != 0 &&
        g_key_ready && pthread_getspecific(g_eglimg_key) != 0 && g_real_glGetIntegerv) {
        GLint unpack_buf = 0;
        g_real_glGetIntegerv(0x88EFu, &unpack_buf);
        if (unpack_buf == 0) {
            int bpp = calc_bpp(format, type);
            if (bpp > 0) {
                GLint align = 4, row_len = 0, skip_px = 0, skip_rows = 0;
                g_real_glGetIntegerv(0x0CF5u, &align);
                g_real_glGetIntegerv(0x0CF2u, &row_len);
                g_real_glGetIntegerv(0x0CF4u, &skip_px);
                g_real_glGetIntegerv(0x0CF3u, &skip_rows);
                size_t_u eff_w = (size_t_u)(row_len > 0 ? row_len : width);
                size_t_u raw_row = eff_w * (size_t_u)bpp;
                size_t_u a = (align > 1) ? (size_t_u)align : 1u;
                size_t_u row_bytes = (raw_row + a - 1u) & ~(a - 1u);
                const char* base = (const char*)pixels +
                                   (size_t_u)skip_rows * row_bytes +
                                   (size_t_u)skip_px * (size_t_u)bpp;
                for (GLsizei y = 0; y < height; y++) {
                    g_real_glTexSubImage2D(target, level, xoffset, yoffset + y, width, 1,
                                           format, type, base + (size_t_u)y * row_bytes);
                }
                return;
            }
        }
    }
    g_real_glTexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, pixels);
}

static void init_eglimage_hooks(void) {
    if (pthread_key_create(&g_eglimg_key, 0) == 0) g_key_ready = 1;
    g_real_glBindTexture = g_gles2_tbl[14];
    g_real_glTexImage2D = g_gles2_tbl[283];
    g_real_glTexStorage2D = g_gles2_tbl[285];
    g_real_glTexSubImage2D = g_gles2_tbl[289];
    g_real_glGetIntegerv = dlsym(g_real_handle, "glGetIntegerv");
    g_gles2_tbl[14] = (void*)wrap_glBindTexture;
    g_gles2_tbl[283] = (void*)wrap_glTexImage2D;
    g_gles2_tbl[285] = (void*)wrap_glTexStorage2D;
    g_gles2_tbl[289] = (void*)wrap_glTexSubImage2D;
}

static inline int allow_tex_param(GLenum target, GLenum pname) {
    if (target == 0x8D65u) {
        return pname == 0x2801u || pname == 0x2800u || pname == 0x2802u || pname == 0x2803u;
    }
    return 1;
}

void glTexParameteri(GLenum t, GLenum p, GLint v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, GLint) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameteri"); if (fn) fn(t, p, v); }
void glTexParameterf(GLenum t, GLenum p, GLfloat v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, GLfloat) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterf"); if (fn) fn(t, p, v); }
void glTexParameteriv(GLenum t, GLenum p, const GLint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameteriv"); if (fn) fn(t, p, v); }
void glTexParameterfv(GLenum t, GLenum p, const GLfloat* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLfloat*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterfv"); if (fn) fn(t, p, v); }
void glTexParameterIiv(GLenum t, GLenum p, const GLint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIiv"); if (fn) fn(t, p, v); }
void glTexParameterIuiv(GLenum t, GLenum p, const GLuint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLuint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIuiv"); if (fn) fn(t, p, v); }
void glTexParameterIivEXT(GLenum t, GLenum p, const GLint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIivEXT"); if (fn) fn(t, p, v); }
void glTexParameterIuivEXT(GLenum t, GLenum p, const GLuint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLuint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIuivEXT"); if (fn) fn(t, p, v); }
void glTexParameterIivOES(GLenum t, GLenum p, const GLint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIivOES"); if (fn) fn(t, p, v); }
void glTexParameterIuivOES(GLenum t, GLenum p, const GLuint* v) { if (!allow_tex_param(t, p)) return; static void (*fn)(GLenum, GLenum, const GLuint*) = 0; if (!fn && g_real_handle) fn = dlsym(g_real_handle, "glTexParameterIuivOES"); if (fn) fn(t, p, v); }
