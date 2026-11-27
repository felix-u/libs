#define CW_USEDEFAULT ((int)0x80000000)

#define DECLARE_HANDLE(name) struct name##__ { int unused; }; typedef struct name##__ *name
DECLARE_HANDLE(DPI_AWARENESS_CONTEXT);
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 ((DPI_AWARENESS_CONTEXT)-4)

enum { // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-showwindow
    SW_SHOWDEFAULT = 10,
};

enum { // https://learn.microsoft.com/en-us/windows/win32/winmsg/window-styles
    WS_OVERLAPPED = 0x00000000L,
    WS_MAXIMIZEBOX = 0x00010000L,
    WS_MINIMIZEBOX = 0x00020000L,
    WS_THICKFRAME = 0x00040000L,
    WS_SYSMENU = 0x00080000L,
    WS_CAPTION = 0x00C00000L,

    WS_OVERLAPPEDWINDOW = (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX),

    WS_EX_APPWINDOW = 0x00040000L,
};

#define MAKEINTRESOURCEW(i) ((unsigned short *)((unsigned long long)((unsigned short)(i))))

#define WIN32__LOWORD(l) ((unsigned short)(((unsigned long long)(l)) & 0xffff))
#define WIN32__HIWORD(l) ((unsigned short)((((unsigned long long)(l)) >> 16) & 0xffff))
#define WIN32__GET_X_LPARAM(l) ((int)(short)WIN32__LOWORD(l))
#define WIN32__GET_Y_LPARAM(l) ((int)(short)WIN32__HIWORD(l))

typedef struct { long x, y; } POINT;
typedef struct { long left, top, right, bottom; } RECT;
typedef struct {
    POINT ptReserved;
    POINT ptMaxSize;
    POINT ptMaxPosition;
    POINT ptMinTrackSize;
    POINT ptMaxTrackSize;
} MINMAXINFO;

typedef struct {
    void *hwnd;
    unsigned message;
    unsigned long long wParam;
    long long lParam;
    unsigned long time;
    POINT pt;
    unsigned long lPrivate;
} MSG;

typedef struct {
    RECT rgrc[3];
    void *lppos;
} NCCALCSIZE_PARAMS;

typedef struct {
    unsigned long cbSize;
    unsigned long dwFlags;
    void *hwndTrack;
    unsigned long dwHoverTime;
} TRACKMOUSEEVENT;

typedef long long (*WNDPROC)(void *window_handle, unsigned message, unsigned long long wparam, long long lparam);
typedef struct {
    unsigned style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    void *hInstance;
    void *hIcon;
    void *hCursor;
    void *hbrBackground;
    const unsigned short *lpszMenuName;
    const unsigned short *lpszClassName;
} WNDCLASSW;

META(link "User32")
int            AdjustWindowRectExForDpi(RECT *rectangle, unsigned long style, int has_menu, unsigned long extended_style, unsigned dpi);
int            CloseClipboard(void);
void *         CreateWindowExW(unsigned long extended_style, const unsigned short *class_name, const unsigned short *window_name, unsigned long style, int x, int y, int width, int height, void *window_parent_handle, void *menu_handle, void *instance_handle, void *param);
long long      DefWindowProcW(void *window_handle, unsigned message, unsigned long long wparam, long long lparam);
int            DestroyWindow(void *window_handle);
long long      DispatchMessageW(const MSG *);
int            EmptyClipboard(void);
int            EnableMenuItem(void *menu_handle, unsigned item, unsigned flags);
void *         GetCapture(void);
unsigned       GetCaretBlinkTime(void);
void *         GetClipboardData(unsigned format);
int            GetCursorPos(POINT *point);
void *         GetDC(void *window_handle);
unsigned       GetDoubleClickTime(void);
unsigned       GetDpiForWindow(void *window_handle);
void *         GetSystemMenu(void *window_handle, int revert);
int            GetSystemMetricsForDpi(int index, unsigned dpi);
int            IsZoomed(void *window_handle);
void *         LoadCursorW(void *instance_handle, const unsigned short *cursor_name);
int            OpenClipboard(void *window_handle);
int            PeekMessageW(MSG *, void *window_handle, unsigned message_filter_min, unsigned message_filter_max, unsigned remove_message);
int            PostMessageW(void *window_handle, unsigned message, unsigned long long wparam, long long lparam);
void           PostQuitMessage(int exit_code);
unsigned short RegisterClassW(const WNDCLASSW *);
int            ReleaseCapture(void);
int            ReleaseDC(void *window_handle, void *device_context_handle);
int            ScreenToClient(void *window_handle, POINT *point);
void *         SetCapture(void *window_handle);
void *         SetClipboardData(unsigned format, void *memory_handle);
void *         SetCursor(void *cursor_handle);
int            SetMenuDefaultItem(void *menu_handle, unsigned item, unsigned by_position);
int            SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
int            SetWindowPos(void *window_handle, void *insert_after_handle, int x, int y, int width, int height, unsigned flags);
int            ShowWindow(void *window_handle, int show_command);
int            SystemParametersInfoW(unsigned action, unsigned parameter, void *value, unsigned update_flags);
int            TrackMouseEvent(TRACKMOUSEEVENT *event);
int            TrackPopupMenu(void *menu_handle, unsigned flags, int x, int y, int reserved, void *window_handle, const RECT *reserved_rectangle);
int            TranslateMessage(const MSG *);
int            WaitMessage(void);

META(link "Kernel32")
void *GlobalAlloc(unsigned flags, unsigned long long bytes);
void *GlobalFree(void *memory_handle);
void *GlobalLock(void *memory_handle);
int   GlobalUnlock(void *memory_handle);

META(link "Advapi32")
long RegGetValueW(void *key, const u16 *sub_key, const u16 *value_name, unsigned long flags, unsigned long *type, void *data, unsigned long *data_size);

META(link "Imm32")
typedef struct { unsigned long dwStyle; POINT ptCurrentPos; RECT rcArea; } COMPOSITIONFORM;
typedef struct { unsigned long dwIndex; unsigned long dwStyle; POINT ptCurrentPos; RECT rcArea; } CANDIDATEFORM;
int   ImmAssociateContextEx(void *window_handle, void *input_context, unsigned long flags);
void *ImmGetContext(void *window_handle);
long  ImmGetCompositionStringW(void *input_context, unsigned long index, void *buffer, unsigned long buffer_size);
int   ImmNotifyIME(void *input_context, unsigned long action, unsigned long index, unsigned long value);
int   ImmReleaseContext(void *window_handle, void *input_context);
int   ImmSetCandidateWindow(void *input_context, CANDIDATEFORM *candidate_form);
int   ImmSetCompositionWindow(void *input_context, COMPOSITIONFORM *composition_form);

META(link "Dwmapi")
enum { DWMWA_CLOAK = 13 };
long DwmSetWindowAttribute(void *window_handle, unsigned long attribute, const void *value, unsigned long value_size);

static void win32_preferences_read(App_Frame_Info *frame) {
    enum { RRF_RT_REG_DWORD = 0x00000010 };
    void *HKEY_CURRENT_USER = (void *)(i64)(i32)0x80000001;
    const u16 *personalize_key = u"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

    unsigned long apps_use_light_theme = 1;
    unsigned long size = sizeof apps_use_light_theme;
    RegGetValueW(HKEY_CURRENT_USER, personalize_key, u"AppsUseLightTheme", RRF_RT_REG_DWORD, 0, &apps_use_light_theme, &size);

    unsigned long enable_transparency = 1;
    size = sizeof enable_transparency;
    RegGetValueW(HKEY_CURRENT_USER, personalize_key, u"EnableTransparency", RRF_RT_REG_DWORD, 0, &enable_transparency, &size);

    enum { SPI_GETHIGHCONTRAST = 0x0042, HCF_HIGHCONTRASTON = 0x00000001 };
    struct { unsigned cbSize; unsigned long dwFlags; u16 *lpszDefaultScheme; } high_contrast = { .cbSize = sizeof high_contrast };
    SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof high_contrast, &high_contrast, 0);

    enum { SPI_GETCLIENTAREAANIMATION = 0x1042 };
    int client_area_animation = 1;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &client_area_animation, 0);

    App_Preferences preferences = 0;
    if (apps_use_light_theme == 0) preferences |= App_Preference_DARK;
    if (high_contrast.dwFlags & HCF_HIGHCONTRASTON) preferences |= App_Preference_HIGH_CONTRAST;
    if (!client_area_animation) preferences |= App_Preference_REDUCED_MOTION;
    if (enable_transparency == 0) preferences |= App_Preference_REDUCED_TRANSPARENCY;
    frame->preferences = preferences;

    unsigned INFINITE = 0xffffffff;
    unsigned caret_blink_milliseconds = GetCaretBlinkTime();
    frame->caret_blink_seconds = caret_blink_milliseconds == INFINITE ? 0 : (f32)caret_blink_milliseconds / 1000.f;
    frame->double_click_seconds = (f32)GetDoubleClickTime() / 1000.f;
}

static void *win32__window;
static void *win32_create_window(const char *window_name, WNDPROC window_procedure) {
    enum { WINDOW_NAME_MAX_LENGTH = 256 };
    u16 window_name_utf16[WINDOW_NAME_MAX_LENGTH] = {0};
    utf_Conversion conversion = utf16_from_utf8(window_name_utf16, WINDOW_NAME_MAX_LENGTH - 1, window_name, cstring_length(window_name));
    window_name_utf16[conversion.destination_units_written] = 0;

    const u16 *class_name = window_name_utf16;
    WNDCLASSW window_class = {
        .lpfnWndProc = window_procedure,
        .lpszClassName = class_name,
    };
    {
        unsigned short ok = RegisterClassW(&window_class);
        ensure(ok != 0);
    }

    int ok = SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ensure(ok);

    int x = CW_USEDEFAULT, y = CW_USEDEFAULT, width = CW_USEDEFAULT, height = CW_USEDEFAULT;

    void *window = CreateWindowExW(WS_EX_APPWINDOW, class_name, window_name_utf16, WS_OVERLAPPEDWINDOW, x, y, width, height, 0, 0, 0, 0);
    ensure(window != 0);

    int is_cloaked = 1;
    DwmSetWindowAttribute(window, DWMWA_CLOAK, &is_cloaked, sizeof is_cloaked);

    enum { SWP_NOSIZE = 0x0001, SWP_NOMOVE = 0x0002, SWP_NOZORDER = 0x0004, SWP_NOACTIVATE = 0x0010, SWP_FRAMECHANGED = 0x0020 };
    SetWindowPos(window, 0, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

    ImmAssociateContextEx(window, 0, 0);

    win32__window = window;
    return window;
}

static void win32_window_uncloak(void *window) {
    int is_cloaked = 0;
    DwmSetWindowAttribute(window, DWMWA_CLOAK, &is_cloaked, sizeof is_cloaked);
}

static void win32_process_messages(bool *should_quit) {
    // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-peekmessagea
    enum { PM_REMOVE = 0x0001 };

    enum { WM_QUIT = 0x0012 };

    for (MSG message = {0}; PeekMessageW(&message, 0, 0, 0, PM_REMOVE);) {
        if (message.message == WM_QUIT) *should_quit = true;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

static bool win32__cursor_is_in_client_area;
static void win32_cursor_update(Platform *platform, bool always) {
    static Cursor_Shape win32__cursor_shape_set = Cursor_Shape_COUNT;
    enum {
        IDC_ARROW    = 32512,
        IDC_IBEAM    = 32513,
        IDC_SIZENWSE = 32642,
        IDC_SIZENESW = 32643,
        IDC_SIZEWE   = 32644,
        IDC_SIZENS   = 32645,
    };
    static const u16 cursor_ids[Cursor_Shape_COUNT] = {
        [Cursor_Shape_POINTER] = IDC_ARROW,
        [Cursor_Shape_RESIZE_X] = IDC_SIZEWE,
        [Cursor_Shape_RESIZE_Y] = IDC_SIZENS,
        [Cursor_Shape_RESIZE_DIAGONAL_DOWN] = IDC_SIZENWSE,
        [Cursor_Shape_RESIZE_DIAGONAL_UP] = IDC_SIZENESW,
        [Cursor_Shape_TEXT] = IDC_IBEAM,
    };

    Cursor_Shape shape = platform->cursor_shape;
    bool changes_cursor = win32__cursor_is_in_client_area && (always || shape != win32__cursor_shape_set);
    if (changes_cursor) {
        SetCursor(shape == Cursor_Shape_HIDDEN ? 0 : LoadCursorW(0, MAKEINTRESOURCEW(cursor_ids[shape])));
        win32__cursor_shape_set = shape;
    }
}

static RECT win32__ime_caret_rectangle;
static void win32__ime_windows_place(void *window) {
    void *context = ImmGetContext(window);
    if (context != 0) {
        enum { CFS_POINT = 0x0002, CFS_EXCLUDE = 0x0080 };
        RECT caret = win32__ime_caret_rectangle;
        POINT caret_top_left = { .x = caret.left, .y = caret.top };
        COMPOSITIONFORM composition_form = { .dwStyle = CFS_POINT, .ptCurrentPos = caret_top_left };
        ImmSetCompositionWindow(context, &composition_form);
        CANDIDATEFORM candidate_form = { .dwIndex = 0, .dwStyle = CFS_EXCLUDE, .ptCurrentPos = caret_top_left, .rcArea = caret };
        ImmSetCandidateWindow(context, &candidate_form);
        ImmReleaseContext(window, context);
    }
}

static void win32_text_input_update(Platform *platform, calc_V2 window_pixels_per_frame_pixel) {
    static App_Text_Input applied;
    App_Text_Input input = platform->text_input;
    App_Frame_Info *frame = &platform->frame;
    bool was_active = applied.field_id != 0;
    bool is_active = input.field_id != 0;
    bool field_changed = input.field_id != applied.field_id;

    if (field_changed && was_active) {
        void *context = ImmGetContext(win32__window);
        enum { NI_COMPOSITIONSTR = 0x0015, CPS_CANCEL = 0x0004 };
        if (context != 0) ImmNotifyIME(context, NI_COMPOSITIONSTR, CPS_CANCEL, 0);
        if (context != 0) ImmReleaseContext(win32__window, context);
        frame->composition_text_count = 0;
        frame->composition_caret = 0;
    }
    enum { IACE_DEFAULT = 0x0010 };
    if (is_active != was_active) ImmAssociateContextEx(win32__window, 0, is_active ? IACE_DEFAULT : 0);

    calc_V4 caret = input.caret_rectangle;
    RECT caret_rectangle = {
        .left = (long)floorf(caret.x * window_pixels_per_frame_pixel.x),
        .top = (long)floorf(caret.y * window_pixels_per_frame_pixel.y),
        .right = (long)ceilf(caret.z * window_pixels_per_frame_pixel.x),
        .bottom = (long)ceilf(caret.w * window_pixels_per_frame_pixel.y),
    };
    bool caret_moved = memcmp(&caret_rectangle, &win32__ime_caret_rectangle, sizeof caret_rectangle) != 0;
    win32__ime_caret_rectangle = caret_rectangle;
    if (is_active && (field_changed || caret_moved)) win32__ime_windows_place(win32__window);
    applied = input;
}

enum { WM_SYSCOMMAND = 0x0112 };
enum { SC_SIZE = 0xF000, SC_MOVE = 0xF010, SC_MINIMIZE = 0xF020, SC_MAXIMIZE = 0xF030, SC_CLOSE = 0xF060, SC_RESTORE = 0xF120 };

static void win32__mouse_position_from_cursor(void *window, const f32 window_size[2], f32 mouse_position[2]) {
    POINT cursor = {0};
    GetCursorPos(&cursor);
    ScreenToClient(window, &cursor);
    bool cursor_is_in_window = 0 <= cursor.x && (f32)cursor.x < window_size[0] && 0 <= cursor.y && (f32)cursor.y < window_size[1];
    mouse_position[0] = cursor_is_in_window ? (f32)cursor.x : -1.f;
    mouse_position[1] = cursor_is_in_window ? (f32)cursor.y : -1.f;
}

static calc_V2 win32__window_pixels_per_frame_pixel = { .x = 1.f, .y = 1.f };
static void win32_title_bar_update(Platform *platform, calc_V2 window_pixels_per_frame_pixel) {
    win32__window_pixels_per_frame_pixel = window_pixels_per_frame_pixel;
    unsigned long long command = 0;
    switch (platform->window_button_clicked) {
        case Window_Button_CLOSE: command = SC_CLOSE; break;
        case Window_Button_MAXIMISE: command = IsZoomed(win32__window) ? SC_RESTORE : SC_MAXIMIZE; break;
        case Window_Button_MINIMISE: command = SC_MINIMIZE; break;
        default: break;
    }
    bool capture_blocks_command = command != 0 && GetCapture() == win32__window;
    if (capture_blocks_command) ReleaseCapture();
    if (command != 0) PostMessageW(win32__window, WM_SYSCOMMAND, command, 0);
    platform->window_button_clicked = Window_Button_NONE;
}

static i64 win32_window_procedure(void *window, u32 message, u64 w, i64 l, Platform *platform, f32 window_size[2], f32 mouse_position[2]) {
    App_Frame_Info *frame = &platform->frame;

    enum {
        WM_DESTROY       = 0x0002,
        WM_SIZE          = 0x0005,
        WM_SETFOCUS      = 0x0007,
        WM_KILLFOCUS     = 0x0008,
        WM_CLOSE         = 0x0010,
        WM_SETTINGCHANGE = 0x001A,
        WM_SETCURSOR     = 0x0020,
        WM_GETMINMAXINFO = 0x0024,
        WM_DISPLAYCHANGE = 0x007E,
        WM_NCCALCSIZE    = 0x0083,
        WM_NCHITTEST     = 0x0084,
        WM_NCMOUSEMOVE   = 0x00A0,
        WM_NCLBUTTONDOWN = 0x00A1,
        WM_NCLBUTTONUP   = 0x00A2,
        WM_NCLBUTTONDBLCLK = 0x00A3,
        WM_NCRBUTTONDOWN = 0x00A4,
        WM_NCRBUTTONUP   = 0x00A5,
        WM_KEYDOWN       = 0x0100,
        WM_KEYUP         = 0x0101,
        WM_CHAR          = 0x0102,
        WM_SYSKEYDOWN    = 0x0104,
        WM_SYSKEYUP      = 0x0105,
        WM_MOUSEMOVE     = 0x0200,
        WM_MOUSEWHEEL    = 0x020a,
        WM_LBUTTONDOWN   = 0x0201,
        WM_LBUTTONUP     = 0x0202,
        WM_RBUTTONDOWN   = 0x0204,
        WM_RBUTTONUP     = 0x0205,
        WM_IME_STARTCOMPOSITION = 0x010D,
        WM_IME_ENDCOMPOSITION   = 0x010E,
        WM_IME_COMPOSITION      = 0x010F,
        WM_IME_SETCONTEXT       = 0x0281,
        WM_NCMOUSELEAVE  = 0x02A2,
        WM_DPICHANGED    = 0x02E0,
    };
    enum { HTCLIENT = 1, HTCAPTION = 2, HTMINBUTTON = 8, HTMAXBUTTON = 9, HTTOP = 12, HTCLOSE = 20 };
    enum { SM_CYSIZEFRAME = 33, SM_CXPADDEDBORDER = 92 };

    App_Key key = 0;
    bool is_key_message = message == WM_KEYDOWN || message == WM_KEYUP || message == WM_SYSKEYDOWN || message == WM_SYSKEYUP;
    if (is_key_message) switch (w) { // https://learn.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes
        case 0x08: key = App_Key_BACKSPACE; break;
        case 0x10: key = App_Key_SHIFT; break;
        case 0x11: key = App_Key_CONTROL; break;
        case 0x12: key = App_Key_ALT; break;
        case 0x21: key = App_Key_PAGE_UP; break;
        case 0x22: key = App_Key_PAGE_DOWN; break;
        case 0x23: key = App_Key_END; break;
        case 0x24: key = App_Key_HOME; break;
        case 0x0d: key = App_Key_RETURN; break;
        case 0x1b: key = App_Key_ESCAPE; break;
        case 0x09: key = App_Key_TAB; break;
        case 0x25: key = App_Key_LEFT; break;
        case 0x26: key = App_Key_UP; break;
        case 0x27: key = App_Key_RIGHT; break;
        case 0x28: key = App_Key_DOWN; break;
        case 0x2d: key = App_Key_INSERT; break;
        case 0x2e: key = App_Key_DELETE; break;
        case 0x5b: case 0x5c: key = App_Key_SUPER; break;
        case 0xbb: key = '='; break;
        case 0xe5: key = App_Key_NIL; break;
        case 0xbd: key = '-'; break;
        default: {
            bool is_same = ' ' <= w && w <= 'Z';
            if (is_same) {
                key = (App_Key)w;
                break;
            }

            bool is_function_key = 0x70 <= w && w <= 0x87;
            if (is_function_key) {
                key = (App_Key)(w - 0x70 + App_Key_F1);
                break;
            }

            static bool once = false;
            if (!once) {
                log_info("unimplemented translation from win32 keycode <0x%x> (logging ONCE for all keys)", w);
                once = true;
            }
        } break;
    }

    bool is_handled = false;
    i64 handled_result = 0;
    bool title_bar_is_drawn_by_app = platform->window_title_bar_is_drawn_by_app;
    bool is_title_bar_button_hit = w == HTMINBUTTON || w == HTMAXBUTTON || w == HTCLOSE;
    switch (message) {
        case WM_CLOSE: platform->should_quit = true; break;
        case WM_SETFOCUS: frame->window_is_focused = true; break;
        case WM_KILLFOCUS: {
            frame->window_is_focused = false;
            memset(frame->key_down, 0, sizeof frame->key_down);
        } break;
        case WM_IME_SETCONTEXT: {
            i64 ISC_SHOWUICOMPOSITIONWINDOW = 0x80000000;
            l &= ~ISC_SHOWUICOMPOSITIONWINDOW;
        } break;
        case WM_IME_STARTCOMPOSITION: {
            win32__ime_windows_place(window);
            is_handled = true;
        } break;
        case WM_IME_COMPOSITION: {
            enum { GCS_COMPSTR = 0x0008, GCS_CURSORPOS = 0x0080, GCS_RESULTSTR = 0x0800 };
            enum { UNIT_CAPACITY = APP_COMPOSITION_TEXT_CAPACITY };
            void *context = ImmGetContext(window);
            u16 units[UNIT_CAPACITY] = {0};
            bool has_result = context != 0 && !!(l & GCS_RESULTSTR);
            if (has_result) {
                long byte_count = ImmGetCompositionStringW(context, GCS_RESULTSTR, units, sizeof units);
                u32 unit_count = byte_count > 0 ? (u32)byte_count / sizeof(u16) : 0;
                char result_text[3 * UNIT_CAPACITY] = {0};
                utf_Conversion conversion = utf8_from_utf16(result_text, sizeof result_text, units, unit_count);
                app_input_event_push(frame, App_Key_NIL, result_text, (u32)conversion.destination_units_written);
            }
            bool has_composition = context != 0 && !!(l & GCS_COMPSTR);
            u32 composition_unit_count = 0;
            if (has_composition) {
                long byte_count = ImmGetCompositionStringW(context, GCS_COMPSTR, units, sizeof units);
                composition_unit_count = byte_count > 0 ? (u32)byte_count / sizeof(u16) : 0;
            }
            utf_Conversion composition = utf8_from_utf16(frame->composition_text, APP_COMPOSITION_TEXT_CAPACITY, units, composition_unit_count);
            frame->composition_text_count = (u16)composition.destination_units_written;
            bool has_caret = has_composition && !!(l & GCS_CURSORPOS);
            long caret_unit = has_caret ? ImmGetCompositionStringW(context, GCS_CURSORPOS, 0, 0) : (long)composition_unit_count;
            caret_unit = CLAMP(caret_unit, 0, (long)composition_unit_count);
            char caret_prefix[3 * UNIT_CAPACITY] = {0};
            utf_Conversion caret_conversion = utf8_from_utf16(caret_prefix, sizeof caret_prefix, units, (size_t)caret_unit);
            frame->composition_caret = (u16)MIN(caret_conversion.destination_units_written, frame->composition_text_count);
            if (context != 0) ImmReleaseContext(window, context);
            is_handled = true;
        } break;
        case WM_IME_ENDCOMPOSITION: {
            frame->composition_text_count = 0;
            frame->composition_caret = 0;
            is_handled = true;
        } break;
        case WM_DESTROY: PostQuitMessage(0); break;
        case WM_SETTINGCHANGE: win32_preferences_read(frame); break;
        case WM_DPICHANGED: {
            f32 dpi_1x = 96.f;
            frame->dpi_scale = (f32)GetDpiForWindow(window) / dpi_1x;
        } break;
        case WM_NCCALCSIZE: {
            if (title_bar_is_drawn_by_app && w != 0) {
                NCCALCSIZE_PARAMS *parameters = (NCCALCSIZE_PARAMS *)l;
                long window_top = parameters->rgrc[0].top;
                handled_result = DefWindowProcW(window, message, w, l);
                parameters->rgrc[0].top = window_top;
                if (IsZoomed(window)) {
                    unsigned dpi = GetDpiForWindow(window);
                    parameters->rgrc[0].top += GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
                }
                is_handled = true;
            }
        } break;
        case WM_NCHITTEST: {
            if (title_bar_is_drawn_by_app) {
                handled_result = DefWindowProcW(window, message, w, l);
                if (handled_result == HTCLIENT) {
                    POINT point_in_window = { .x = WIN32__GET_X_LPARAM(l), .y = WIN32__GET_Y_LPARAM(l) };
                    ScreenToClient(window, &point_in_window);
                    calc_V2 point = { .x = ((f32)point_in_window.x + 0.5f) / win32__window_pixels_per_frame_pixel.x, .y = ((f32)point_in_window.y + 0.5f) / win32__window_pixels_per_frame_pixel.y };
                    Window_Title_Bar *title_bar = &platform->window_title_bar;
                    unsigned dpi = GetDpiForWindow(window);
                    f32 resize_border_height = (f32)(GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi)) / win32__window_pixels_per_frame_pixel.y;
                    bool is_on_top_edge = point.y < resize_border_height && !IsZoomed(window);
                    if (calc_intersect_point_in_rectangle(point, title_bar->rectangle)) handled_result = is_on_top_edge ? HTTOP : HTCAPTION;
                    for (u8 client_index = 0; client_index < title_bar->client_rectangle_count; client_index += 1) {
                        if (calc_intersect_point_in_rectangle(point, title_bar->client_rectangles[client_index])) handled_result = HTCLIENT;
                    }
                    if (calc_intersect_point_in_rectangle(point, title_bar->button_minimise)) handled_result = HTMINBUTTON;
                    if (calc_intersect_point_in_rectangle(point, title_bar->button_maximise)) handled_result = HTMAXBUTTON;
                    if (calc_intersect_point_in_rectangle(point, title_bar->button_close)) handled_result = HTCLOSE;
                }
                is_handled = true;
            }
        } break;
        case WM_NCMOUSEMOVE: {
            POINT point = { .x = WIN32__GET_X_LPARAM(l), .y = WIN32__GET_Y_LPARAM(l) };
            ScreenToClient(window, &point);
            mouse_position[0] = (f32)point.x;
            mouse_position[1] = (f32)point.y;
            enum { TME_LEAVE = 0x00000002, TME_NONCLIENT = 0x00000010 };
            TRACKMOUSEEVENT track = { .cbSize = sizeof track, .dwFlags = TME_LEAVE | TME_NONCLIENT, .hwndTrack = window };
            TrackMouseEvent(&track);
        } break;
        case WM_NCMOUSELEAVE: {
            bool mouse_is_captured = GetCapture() == window;
            if (!mouse_is_captured) win32__mouse_position_from_cursor(window, window_size, mouse_position);
        } break;
        case WM_NCLBUTTONDOWN: case WM_NCLBUTTONDBLCLK: {
            bool is_title_bar_drag_hit = w == HTCAPTION || w == HTTOP;
            bool reaches_ui = title_bar_is_drawn_by_app && (is_title_bar_button_hit || is_title_bar_drag_hit);
            if (reaches_ui) {
                POINT point = { .x = WIN32__GET_X_LPARAM(l), .y = WIN32__GET_Y_LPARAM(l) };
                ScreenToClient(window, &point);
                mouse_position[0] = (f32)point.x;
                mouse_position[1] = (f32)point.y;
            }
            if (reaches_ui && is_title_bar_drag_hit) frame->mouse_clicked[App_Mouse_Button_LEFT] = true;
            if (reaches_ui && is_title_bar_button_hit) {
                App_Mouse_Button button = App_Mouse_Button_LEFT;
                frame->mouse_clicked[button] = !frame->mouse_down[button];
                frame->mouse_down[button] = true;
                SetCapture(window);
                is_handled = true;
            }
        } break;
        case WM_NCLBUTTONUP: {
            if (title_bar_is_drawn_by_app && is_title_bar_button_hit) {
                POINT point = { .x = WIN32__GET_X_LPARAM(l), .y = WIN32__GET_Y_LPARAM(l) };
                ScreenToClient(window, &point);
                mouse_position[0] = (f32)point.x;
                mouse_position[1] = (f32)point.y;
                frame->mouse_down[App_Mouse_Button_LEFT] = false;
                if (GetCapture() == window) ReleaseCapture();
                is_handled = true;
            }
        } break;
        case WM_NCRBUTTONDOWN: {
            if (title_bar_is_drawn_by_app && w == HTCAPTION) {
                POINT point = { .x = WIN32__GET_X_LPARAM(l), .y = WIN32__GET_Y_LPARAM(l) };
                ScreenToClient(window, &point);
                mouse_position[0] = (f32)point.x;
                mouse_position[1] = (f32)point.y;
                frame->mouse_clicked[App_Mouse_Button_RIGHT] = true;
                is_handled = true;
            }
        } break;
        case WM_NCRBUTTONUP: {
            if (title_bar_is_drawn_by_app && w == HTCAPTION) {
                void *menu = GetSystemMenu(window, false);
                if (menu != 0) {
                    enum { MF_BYCOMMAND = 0x0000, MF_ENABLED = 0x0000, MF_GRAYED = 0x0001 };
                    enum { TPM_RIGHTBUTTON = 0x0002, TPM_RETURNCMD = 0x0100 };
                    bool is_maximised = IsZoomed(window) != 0;
                    unsigned when_restored = MF_BYCOMMAND | (is_maximised ? MF_GRAYED : MF_ENABLED);
                    unsigned when_maximised = MF_BYCOMMAND | (is_maximised ? MF_ENABLED : MF_GRAYED);
                    EnableMenuItem(menu, SC_RESTORE, when_maximised);
                    EnableMenuItem(menu, SC_MOVE, when_restored);
                    EnableMenuItem(menu, SC_SIZE, when_restored);
                    EnableMenuItem(menu, SC_MINIMIZE, MF_BYCOMMAND | MF_ENABLED);
                    EnableMenuItem(menu, SC_MAXIMIZE, when_restored);
                    EnableMenuItem(menu, SC_CLOSE, MF_BYCOMMAND | MF_ENABLED);
                    SetMenuDefaultItem(menu, SC_CLOSE, false);
                    int command = TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD, WIN32__GET_X_LPARAM(l), WIN32__GET_Y_LPARAM(l), 0, window, 0);
                    if (command != 0) PostMessageW(window, WM_SYSCOMMAND, (unsigned long long)command, 0);
                }
                is_handled = true;
            }
        } break;
        case WM_GETMINMAXINFO: {
            calc_V2 min = platform->window_min_size_logical;
            bool has_min = min.x > 0 || min.y > 0;
            if (has_min) {
                unsigned dpi = GetDpiForWindow(window);
                f32 dpi_1x = 96.f;
                f32 dpi_scale = (f32)dpi / dpi_1x;
                RECT outer = { .right = (i32)ceilf(min.x * dpi_scale), .bottom = (i32)ceilf(min.y * dpi_scale) };
                int ok = AdjustWindowRectExForDpi(&outer, WS_OVERLAPPEDWINDOW, false, WS_EX_APPWINDOW, dpi);
                if (title_bar_is_drawn_by_app) outer.top = 0;
                MINMAXINFO *info = (MINMAXINFO *)l;
                if (ok) {
                    info->ptMinTrackSize.x = MAX(info->ptMinTrackSize.x, outer.right - outer.left);
                    info->ptMinTrackSize.y = MAX(info->ptMinTrackSize.y, outer.bottom - outer.top);
                }
            }
        } break;
        case WM_KEYDOWN: case WM_SYSKEYDOWN: {
            frame->key_pressed[key] = !frame->key_down[key];
            frame->key_down[key] = true;
            if (key != App_Key_NIL) app_input_event_push(frame, key, 0, 0);
        } break;
        case WM_CHAR: {
            static u16 high_surrogate;
            u16 unit = (u16)w;
            bool is_high_surrogate = unit >= 0xd800 && unit <= 0xdbff;
            bool is_low_surrogate = unit >= 0xdc00 && unit <= 0xdfff;
            bool is_control = unit < 0x20 || unit == 0x7f;
            u16 units[2] = { high_surrogate, unit };
            bool completes_pair = is_low_surrogate && high_surrogate != 0;
            bool is_text = !is_control && !is_high_surrogate && (!is_low_surrogate || completes_pair);
            if (is_text) {
                char utf8[4] = {0};
                utf_Conversion conversion = utf8_from_utf16(utf8, sizeof utf8, completes_pair ? units : &units[1], completes_pair ? 2 : 1);
                app_input_event_push(frame, App_Key_NIL, utf8, (u32)conversion.destination_units_written);
            }
            high_surrogate = is_high_surrogate ? unit : 0;
        } break;
        case WM_KEYUP: case WM_SYSKEYUP: {
            frame->key_down[key] = false;
        } break;
        case WM_LBUTTONDOWN: {
            App_Mouse_Button button = App_Mouse_Button_LEFT;
            frame->mouse_clicked[button] = !frame->mouse_down[button];
            frame->mouse_down[button] = true;
        } break;
        case WM_LBUTTONUP: {
            App_Mouse_Button button = App_Mouse_Button_LEFT;
            frame->mouse_down[button] = false;
            if (GetCapture() == window) ReleaseCapture();
        } break;
        case WM_MOUSEMOVE: {
            mouse_position[0] = (f32)WIN32__GET_X_LPARAM(l);
            mouse_position[1] = (f32)WIN32__GET_Y_LPARAM(l);
        } break;
        case WM_MOUSEWHEEL: {
            i16 delta = (i16)WIN32__HIWORD(w);
            frame->scroll += (f32)delta / 120.f;
        } break;
        case WM_RBUTTONDOWN: {
            App_Mouse_Button button = App_Mouse_Button_RIGHT;
            frame->mouse_clicked[button] = !frame->mouse_down[button];
            frame->mouse_down[button] = true;
        } break;
        case WM_RBUTTONUP: {
            App_Mouse_Button button = App_Mouse_Button_RIGHT;
            frame->mouse_down[button] = false;
        } break;
        case WM_SETCURSOR: {
            win32__cursor_is_in_client_area = WIN32__LOWORD(l) == HTCLIENT;
            win32_cursor_update(platform, true);
        } break;
        case WM_SIZE: {
            window_size[0] = (f32)WIN32__LOWORD(l);
            window_size[1] = (f32)WIN32__HIWORD(l);
            enum { SIZE_MAXIMIZED = 2 };
            frame->window_is_maximised = w == SIZE_MAXIMIZED;
            bool mouse_is_captured = GetCapture() == window;
            if (!mouse_is_captured) win32__mouse_position_from_cursor(window, window_size, mouse_position);
        } break;
        default: break;
    }

    bool is_alt_alone = (message == WM_SYSKEYDOWN || message == WM_SYSKEYUP) && w == 0x12;
    long long result = is_handled ? handled_result : is_alt_alone ? 0 : DefWindowProcW(window, message, w, l);
    return result;
}

static String platform_clipboard_text(Platform *platform, Arena *arena) {
    (void)platform;
    String text = {0};

    bool is_open = OpenClipboard(win32__window) != 0;
    enum { CF_UNICODETEXT = 13 };
    void *memory = is_open ? GetClipboardData(CF_UNICODETEXT) : 0;
    const u16 *units = memory != 0 ? GlobalLock(memory) : 0;
    if (units != 0) {
        u64 unit_count = 0;
        while (units[unit_count] != 0) unit_count += 1;

        u64 capacity = 3 * unit_count;
        char *bytes = arena_make(arena, capacity + 1, char);
        utf_Conversion conversion = utf8_from_utf16(bytes, capacity, units, unit_count);
        text = (String){ .data = bytes, .count = conversion.destination_units_written };

        GlobalUnlock(memory);
    }

    if (is_open) CloseClipboard();
    return text;
}

static void platform_clipboard_text_set(Platform *platform, String text) {
    (void)platform;

    u64 unit_capacity = text.count + 1;
    enum { CF_UNICODETEXT = 13, GMEM_MOVEABLE = 0x0002 };
    void *memory = GlobalAlloc(GMEM_MOVEABLE, unit_capacity * sizeof(u16));
    u16 *units = memory != 0 ? GlobalLock(memory) : 0;
    bool has_units = units != 0;
    if (has_units) {
        utf_Conversion conversion = utf16_from_utf8(units, unit_capacity - 1, text.data, text.count);
        units[conversion.destination_units_written] = 0;

        GlobalUnlock(memory);
    }

    bool is_open = has_units && OpenClipboard(win32__window) != 0;
    bool is_set = is_open && EmptyClipboard() != 0 && SetClipboardData(CF_UNICODETEXT, memory) != 0;
    if (is_open) CloseClipboard();
    if (memory != 0 && !is_set) GlobalFree(memory);
}

static void platform_window_dark_set(Platform *platform, bool is_dark) {
    (void)platform;
    enum { DWMWA_USE_IMMERSIVE_DARK_MODE = 20 };
    int value = is_dark;
    DwmSetWindowAttribute(win32__window, DWMWA_USE_IMMERSIVE_DARK_MODE, &value, sizeof value);
}
