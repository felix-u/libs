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

META(link "Gdi32")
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

META(link "Opengl32")
typedef int (* PROC)(void);
void * wglCreateContext(void *hdc);
int wglDeleteContext(void *hglrc);
PROC   wglGetProcAddress(const char *name);
int    wglMakeCurrent(void *hdc, void *hglrc);

void *GetModuleHandleA(const char *module_name);
PROC  GetProcAddress(void *module, const char *procedure_name);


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
    GLES3_GPU gpu;
    void *device_context;
};

static bool gles3__context_is_lost(void) {
    return false;
}

static GLES3_GPU *gles3__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->gpu;
}

static bool wingles3_update_and_render(Platform *base) {
    Platform_Implementation *platform = (Platform_Implementation *)base;
    App_Frame_Info *frame = &platform->base.frame;

    bool frame_is_drawn = false;
    bool window_has_area = frame->window_size.x > 0 && frame->window_size.y > 0;
    if (window_has_area) {
        Scratch frame_scratch = scratch_begin(platform->base.frame_arena);
        gles3__begin_frame(&platform->base);
        base_platform_begin_frame(&platform->base);
        win32_camera_update(&platform->base);

        app_update_and_render(&platform->base);
        bool camera_needs_update = base_platform_camera_should_be_on(&platform->base) != platform->base.camera_is_turned_on;
        if (camera_needs_update) base_platform_request_frame(&platform->base);
        win32_cursor_update(&platform->base, false);
        win32_text_input_update(&platform->base, (calc_V2){ .x = 1.f, .y = 1.f });
        frame_is_drawn = gles3__end_frame(&platform->base);
        if (frame_is_drawn) {
            int ok = SwapBuffers(platform->device_context);
            ensure(ok);
        }
        win32_title_bar_update(&platform->base, (calc_V2){ .x = 1.f, .y = 1.f });

        app_frame_info_reset_end_of_frame(frame);
        scratch_end(frame_scratch);
    }
    return frame_is_drawn;
}



static Platform_Implementation *window_procedure__platform;
static i64 window_procedure__(void *window, u32 message, u64 w, i64 l) {
    Platform_Implementation *platform = window_procedure__platform;
    i64 result = win32_window_procedure(window, message, w, l, &platform->base, &platform->base.frame.window_size.x, &platform->base.frame.mouse_position_read_without_redraw_on_move.x);

    // TODO(felix): Live resize is 30-50 fps for me. Frames are ~1.2 ms, but SwapBuffers is 15-45 ms and grows with window area. vsync off with glFinish and DwmFlush didn't help. Nor did a pixel format without depth and stencil. Investigate once base supports profiling. We could try DirectComposition with a flip-model swap chain that presents the new size from WM_NCCALCSIZE.
    enum { WM_SIZE = 0x0005, WM_TIMER = 0x0113, WM_ENTERSIZEMOVE = 0x0231, WM_EXITSIZEMOVE = 0x0232 };
    enum { MOVE_OR_RESIZE_TIMER_ID = 1, USER_TIMER_MINIMUM = 0x0000000A };
    if (message == WM_ENTERSIZEMOVE) SetTimer(window, MOVE_OR_RESIZE_TIMER_ID, USER_TIMER_MINIMUM, 0);
    if (message == WM_EXITSIZEMOVE) KillTimer(window, MOVE_OR_RESIZE_TIMER_ID);
    bool is_move_or_resize_timer = message == WM_TIMER && w == MOVE_OR_RESIZE_TIMER_ID;
    bool frames_are_blocked_by_move_or_resize = message == WM_SIZE || message == WM_ENTERSIZEMOVE || is_move_or_resize_timer;
    bool should_render = frames_are_blocked_by_move_or_resize && platform->gpu.is_ready;
    if (should_render) wingles3_update_and_render(&platform->base);

    return result;
}

static void program(void) {
    static Arena persistent_arena;
    static Arena frame_arena;

    static Platform_Implementation platform = { .base = {
        .window_name = BASE_APP_NAME,
        .persistent_arena = &persistent_arena,
        .frame_arena = &frame_arena,
    } };
    App_Frame_Info *frame = &platform.base.frame;

    app_start(&platform.base);
    base_platform_reserve_frame_arena(&platform.base);
    base_platform_start_lanes(&platform.base);

    window_procedure__platform = &platform;
    void *window = win32_create_window(platform.base.window_name, window_procedure__);
    ensure(window != 0);

    platform.device_context = GetDC(window);
    ensure(platform.device_context != 0);
    void *device_context = platform.device_context;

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
    WGLCREATECONTEXTATTRIBSARBPROC *wglCreateContextAttribsARB = 0;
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

        bool es_profile_supported = false;
        const char *extensions = wglGetExtensionsStringARB(device_context);
        ensure(extensions != 0);
        for (const char *start = extensions; *start != 0;) {
            const char *end = start;
            while (*end != 0 && *end != ' ') end += 1;
            String extension = string_from_pointers(start, end);

            if (string_equals(extension, S("WGL_ARB_create_context"))) {
                wglCreateContextAttribsARB = (WGLCREATECONTEXTATTRIBSARBPROC *)wglGetProcAddress("wglCreateContextAttribsARB");
            } else if (string_equals(extension, S("WGL_EXT_swap_control"))) {
                wglSwapIntervalEXT = (WGLSWAPINTERVALEXTPROC *)wglGetProcAddress("wglSwapIntervalEXT");
            } else if (string_equals(extension, S("WGL_EXT_create_context_es_profile")) || string_equals(extension, S("WGL_EXT_create_context_es2_profile"))) {
                es_profile_supported = true;
            }

            start = end + (*end == ' ');
        }
        ensure(es_profile_supported);
        ensure(wglCreateContextAttribsARB != 0);
        ensure(wglSwapIntervalEXT != 0);

        int attributes[] = {
            WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
            WGL_CONTEXT_MINOR_VERSION_ARB, 0,
            WGL_CONTEXT_PROFILE_MASK_ARB,  WGL_CONTEXT_ES2_PROFILE_BIT_EXT,

            #if BUILD_DEBUG
                WGL_CONTEXT_FLAGS_ARB, WGL_CONTEXT_DEBUG_BIT_ARB,
            #endif

            0,
        };

        void *render_context = wglCreateContextAttribsARB(device_context, 0, attributes);
        ensure(render_context != 0);

        ok = wglMakeCurrent(device_context, render_context);
        ensure(ok);
        wglDeleteContext(legacy_context);

        void *opengl32 = GetModuleHandleA("opengl32.dll");
        ensure(opengl32 != 0);

        #define X(type, name) { \
            PROC procedure = wglGetProcAddress(#name); \
            i64 procedure_value = (i64)procedure; \
            bool is_not_from_driver = -1 <= procedure_value && procedure_value <= 3; \
            if (is_not_from_driver) procedure = GetProcAddress(opengl32, #name); \
            ensure(procedure != 0); \
            name = (type)procedure; \
        }
        GLES3_FUNCTIONS
        #undef X

        // NOTE(felix): ChoosePixelFormat can't ask for a non-sRGB framebuffer. The driver can pick sRGB and then brighten every colour. This turns that off, so colours reach the window as written, as in WebGL2. The alternative is a dummy window for wglChoosePixelFormatARB, which costs about 30 ms at startup.
        glDisable(GL_FRAMEBUFFER_SRGB_EXT);

        if (BUILD_DEBUG) {
            glDebugMessageCallbackKHR(&gles3_debug_message_callback, 0);
            glEnable(GL_DEBUG_OUTPUT_KHR);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS_KHR);
        }
    }

    bool vsync = true;
    wglSwapIntervalEXT(vsync ? 1 : 0);

    gles3__init(&platform.base);
    frame->dpi_scale = (f32)GetDpiForWindow(window) / 96.f;
    win32_preferences_read(frame);

    ShowWindow(window, SW_SHOWDEFAULT);
    wingles3_update_and_render(&platform.base);
    win32_window_uncloak(window);

    Platform *base = &platform.base;
    atomic_store_u32(&base->frame_is_requested, 1);

    enum { QS_ALLINPUT = 0x04ff, MWMO_INPUTAVAILABLE = 0x0004 };
    enum { CREATE_WAITABLE_TIMER_HIGH_RESOLUTION = 0x00000002, TIMER_ALL_ACCESS = 0x001f0003 };
    enum { HUNDRED_NANOSECONDS_PER_SECOND = 10000000 };
    static const u32 INFINITE = UINT32_MAX;

    void *timer = CreateWaitableTimerExW(0, 0, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (timer == 0) timer = CreateWaitableTimerExW(0, 0, 0, TIMER_ALL_ACCESS);
    ensure(timer != 0);

    while (!base->should_quit) {
        f64 requested_timestamp = base->frame_requested_timestamp;
        bool window_has_area = frame->window_size.x > 0 && frame->window_size.y > 0;
        bool waits_for_timestamp = requested_timestamp != 0.0 && window_has_area && !frame->window_is_hidden;
        if (waits_for_timestamp) {
            f64 seconds_left = MAX(requested_timestamp - time_relative_timestamp(), 0);
            long long relative_due_time = -(long long)(seconds_left * (f64)HUNDRED_NANOSECONDS_PER_SECOND) - 1;
            int timer_ok = SetWaitableTimer(timer, &relative_due_time, 0, 0, 0, 0);
            ensure(timer_ok);
        }
        bool frame_is_requested = atomic_load_u32(&base->frame_is_requested) != 0;
        if (!frame_is_requested) MsgWaitForMultipleObjectsEx(waits_for_timestamp ? 1 : 0, &timer, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);

        Win32_Messages messages = win32_process_messages(&base->should_quit);
        bool mouse_moves_matter = messages.had_mouse_moves && !base_platform_mouse_is_resting(base);

        frame_is_requested = atomic_exchange_u32(&base->frame_is_requested, 0) != 0;
        requested_timestamp = base->frame_requested_timestamp;
        bool timed_frame_is_due = requested_timestamp != 0.0 && !frame->window_is_hidden && time_relative_timestamp() >= requested_timestamp;
        window_has_area = frame->window_size.x > 0 && frame->window_size.y > 0;
        bool renders = !base->should_quit && window_has_area && (messages.had_other_messages || mouse_moves_matter || frame_is_requested || timed_frame_is_due);
        if (renders) wingles3_update_and_render(base);

        if (BUILD_DEBUG) {
            requested_timestamp = base->frame_requested_timestamp;
            bool follow_up_is_requested = atomic_load_u32(&base->frame_is_requested) != 0 || (requested_timestamp != 0.0 && time_relative_timestamp() >= requested_timestamp);
            bool verifies = renders && !follow_up_is_requested;
            if (verifies) {
                f64 timestamp_before_verification = base->frame_requested_timestamp;
                bool picture_changed = wingles3_update_and_render(base);
                bool request_arrived = atomic_load_u32(&base->frame_is_requested) != 0 || (timestamp_before_verification != 0.0 && time_relative_timestamp() >= timestamp_before_verification);
                assert((!picture_changed || request_arrived) && "a frame changed the picture without requesting a follow-up frame");
            }
        }
    }
}
