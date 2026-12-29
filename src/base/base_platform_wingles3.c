#define BASE_PLATFORM_WINGLES3

#include "base/base_platform_gles3_common.c"
#include "base/base_platform_windows_common.c"

// https://learn.microsoft.com/en-us/windows/win32/api/wingdi/ns-wingdi-pixelformatdescriptor
typedef struct {
    unsigned short nSize;
    unsigned short nVersion;
    unsigned long  dwFlags;
    unsigned char  iPixelType;
    unsigned char  cColorBits;
    unsigned char  cRedBits;
    unsigned char  cRedShift;
    unsigned char  cGreenBits;
    unsigned char  cGreenShift;
    unsigned char  cBlueBits;
    unsigned char  cBlueShift;
    unsigned char  cAlphaBits;
    unsigned char  cAlphaShift;
    unsigned char  cAccumBits;
    unsigned char  cAccumRedBits;
    unsigned char  cAccumGreenBits;
    unsigned char  cAccumBlueBits;
    unsigned char  cAccumAlphaBits;
    unsigned char  cDepthBits;
    unsigned char  cStencilBits;
    unsigned char  cAuxBuffers;
    unsigned char  iLayerType;
    unsigned char  bReserved;
    unsigned long  dwLayerMask;
    unsigned long  dwVisibleMask;
    unsigned long  dwDamageMask;
} PIXELFORMATDESCRIPTOR;
enum {
    PFD_DRAW_TO_WINDOW = 0x00000004,
    PFD_SUPPORT_OPENGL = 0x00000020,
    PFD_DOUBLEBUFFER = 0x00000001,
    PFD_TYPE_RGBA = 0,
};

META(link = "Gdi32")
int ChoosePixelFormat(void *hdc, const PIXELFORMATDESCRIPTOR *);
int DescribePixelFormat(void *hdc, int pixel_format, unsigned bytes, PIXELFORMATDESCRIPTOR *);
int SetPixelFormat(void *hdc, int format, const PIXELFORMATDESCRIPTOR *);
int SwapBuffers(void *hdc);

// https://registry.khronos.org/OpenGL/api/GL/wglext.h

#define WGL_CONTEXT_DEBUG_BIT_ARB       0x00000001
#define WGL_CONTEXT_ES2_PROFILE_BIT_EXT 0x00000004
#define WGL_CONTEXT_MAJOR_VERSION_ARB   0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB   0x2092
#define WGL_CONTEXT_FLAGS_ARB           0x2094
#define WGL_CONTEXT_PROFILE_MASK_ARB    0x9126

META(link = "Opengl32")
void * wglCreateContext(void *hdc);
int wglDeleteContext(void *hglrc);
PROC   wglGetProcAddress(const char *name);
int    wglMakeCurrent(void *hdc, void *hglrc);

META(link = "Kernel32")
void *GetModuleHandleA(const char *module_name);


static void gles3_debug_message_callback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *user_parameter) {
    (void)source;
    (void)type;
    (void)id;
    (void)severity;
    (void)user_parameter;

    String string = {0};
    if (length == -1) string = string_from_cstring(message);
    else string = (String){ .data = message, .count = (u64)length };

    print("%S%s", string, string.data[string.count - 1] == '\n' ? "" : "\n");
}


struct Platform_Implementation {
    Platform base;
    GLES3_GPU gles3;
    void *device_context;
};

static bool gles3__context_is_lost(void) {
    return false;
}

static GLES3_GPU *gles3__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->gles3;
}

static void win32_gpu_init(Platform *platform, void *window) {
    void *device_context = GetDC(window);
    ensure(device_context != 0);
    ((Platform_Implementation *)platform)->device_context = device_context;

    {
        PIXELFORMATDESCRIPTOR descriptor = {
            .nSize = sizeof descriptor,
            .nVersion = 1,
            .dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
            .iPixelType = PFD_TYPE_RGBA,
            .cColorBits = 24,
            .cDepthBits = 24,
            .cStencilBits = 8,
        };
        int format = ChoosePixelFormat(device_context, &descriptor);
        ensure(format != 0);

        int ok = DescribePixelFormat(device_context, format, sizeof descriptor, &descriptor);
        ensure(ok);

        ok = SetPixelFormat(device_context, format, &descriptor);
        ensure(ok);
    }

    typedef void *WGLCREATECONTEXTATTRIBSARBPROC(void *hdc, void *hglrc_share_context, const int *attribute_list);
    typedef int WGLSWAPINTERVALEXTPROC(int interval);
    WGLSWAPINTERVALEXTPROC *wglSwapIntervalEXT = 0;

    {
        void *legacy_context = wglCreateContext(device_context);
        ensure(legacy_context != 0);

        int ok = wglMakeCurrent(device_context, legacy_context);
        ensure(ok);

        typedef const char *WGLGETEXTENSIONSSTRINGARBPROC(void *hdc);
        WGLGETEXTENSIONSSTRINGARBPROC *wglGetExtensionsStringARB = (WGLGETEXTENSIONSSTRINGARBPROC *)wglGetProcAddress("wglGetExtensionsStringARB");
        ensure(wglGetExtensionsStringARB != 0);

        const char *extensions = wglGetExtensionsStringARB(device_context);
        ensure(extensions != 0);
        const char *extensions_end = extensions + cstring_length(extensions);
        WGLCREATECONTEXTATTRIBSARBPROC *wglCreateContextAttribsARB = 0;
        bool es_profile_supported = false;
        for (const char *start = extensions; start < extensions_end;) {
            const char *end = start;
            while (end < extensions_end && *end != ' ') end += 1;
            String extension = string_from_pointers(start, end);

            if (string_equals(extension, S("WGL_ARB_create_context"))) {
                wglCreateContextAttribsARB = (WGLCREATECONTEXTATTRIBSARBPROC *)wglGetProcAddress("wglCreateContextAttribsARB");
            } else if (string_equals(extension, S("WGL_EXT_swap_control"))) {
                wglSwapIntervalEXT = (WGLSWAPINTERVALEXTPROC *)wglGetProcAddress("wglSwapIntervalEXT");
            } else if (string_equals(extension, S("WGL_EXT_create_context_es_profile")) || string_equals(extension, S("WGL_EXT_create_context_es2_profile"))) {
                es_profile_supported = true;
            }

            start += 1;
            start += extension.count;
        }
        ensure(es_profile_supported);
        ensure(wglCreateContextAttribsARB != 0);
        ensure(wglSwapIntervalEXT != 0);

        int attributes[] = {
            WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
            WGL_CONTEXT_MINOR_VERSION_ARB, 0,
            WGL_CONTEXT_PROFILE_MASK_ARB,  WGL_CONTEXT_ES2_PROFILE_BIT_EXT,
            WGL_CONTEXT_FLAGS_ARB,         BUILD_DEBUG ? WGL_CONTEXT_DEBUG_BIT_ARB : 0,
            0,
        };

        void *render_context = wglCreateContextAttribsARB(device_context, 0, attributes);
        ensure(render_context != 0);

        ok = wglMakeCurrent(device_context, render_context);
        ensure(ok);
        (void)wglDeleteContext(legacy_context);

        void *opengl32 = GetModuleHandleA("opengl32.dll");
        ensure(opengl32 != 0);

        typedef struct {
            const char *name;
            PROC *procedure;
        } GLES3_Function;
        #define X(type, name) { #name, (PROC *)&name },
        static const GLES3_Function functions[] = { GLES3_FUNCTIONS };
        #undef X
        for (u64 function_index = 0; function_index < COUNT_OF(functions); function_index += 1) {
            const char *name = functions[function_index].name;
            PROC procedure = wglGetProcAddress(name);
            i64 procedure_value = (i64)procedure;
            bool is_not_from_driver = -1 <= procedure_value && procedure_value <= 3;
            if (is_not_from_driver) procedure = GetProcAddress(opengl32, name);
            ensure(procedure != 0);
            *functions[function_index].procedure = procedure;
        }

        // NOTE(felix): ChoosePixelFormat can't ask for a non-sRGB framebuffer. The driver can pick sRGB and then brighten every colour. This turns that off, so colours reach the window as written, as in WebGL2. The alternative is a dummy window for wglChoosePixelFormatARB, which costs about 30 ms at startup.
        glDisable(GL_FRAMEBUFFER_SRGB_EXT);

        if (BUILD_DEBUG) {
            glDebugMessageCallbackKHR(&gles3_debug_message_callback, 0);
            glEnable(GL_DEBUG_OUTPUT_KHR);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS_KHR);
        }
    }

    bool vsync = true;
    (void)wglSwapIntervalEXT(vsync ? 1 : 0);

    gles3__init(platform);
}

static void win32_gpu_present(Platform *platform) {
    int ok = SwapBuffers(((Platform_Implementation *)platform)->device_context);
    ensure(ok);
}

static void win32_gpu_prepare_frame(Platform *platform) {
    (void)platform;
}

static void win32_gpu_wait_for_present(Platform *platform) {
    (void)platform;
    META(link = "Dwmapi") long DwmFlush(void);
    (void)DwmFlush();
}

static void program(void) {
    static Platform_Implementation platform;
    win32_program(&platform.base);
}
