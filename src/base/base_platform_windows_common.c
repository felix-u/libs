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
int                AdjustWindowRectExForDpi(RECT *rectangle, unsigned long style, int has_menu, unsigned long extended_style, unsigned dpi);
int                CloseClipboard(void);
void              *CreateWindowExW(unsigned long extended_style, const unsigned short *class_name, const unsigned short *window_name, unsigned long style, int x, int y, int width, int height, void *window_parent_handle, void *menu_handle, void *instance_handle, void *param);
long long          DefWindowProcW(void *window_handle, unsigned message, unsigned long long wparam, long long lparam);
int                DestroyWindow(void *window_handle);
long long          DispatchMessageW(const MSG *);
int                EmptyClipboard(void);
int                EnableMenuItem(void *menu_handle, unsigned item, unsigned flags);
void              *GetCapture(void);
unsigned           GetCaretBlinkTime(void);
void              *GetClipboardData(unsigned format);
int                GetCursorPos(POINT *point);
void              *GetDC(void *window_handle);
unsigned           GetDoubleClickTime(void);
unsigned           GetDpiForWindow(void *window_handle);
void              *GetSystemMenu(void *window_handle, int revert);
int                GetSystemMetricsForDpi(int index, unsigned dpi);
int                IsZoomed(void *window_handle);
int                KillTimer(void *window_handle, unsigned long long timer_id);
void              *LoadCursorW(void *instance_handle, const unsigned short *cursor_name);
unsigned long      MsgWaitForMultipleObjectsEx(unsigned long count, void *const *handles, unsigned long milliseconds, unsigned long wake_mask, unsigned long flags);
int                OpenClipboard(void *window_handle);
int                PeekMessageW(MSG *, void *window_handle, unsigned message_filter_min, unsigned message_filter_max, unsigned remove_message);
int                PostMessageW(void *window_handle, unsigned message, unsigned long long wparam, long long lparam);
void               PostQuitMessage(int exit_code);
unsigned short     RegisterClassW(const WNDCLASSW *);
int                ReleaseCapture(void);
int                ReleaseDC(void *window_handle, void *device_context_handle);
int                ScreenToClient(void *window_handle, POINT *point);
void              *SetCapture(void *window_handle);
void              *SetClipboardData(unsigned format, void *memory_handle);
void              *SetCursor(void *cursor_handle);
int                SetMenuDefaultItem(void *menu_handle, unsigned item, unsigned by_position);
int                SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
unsigned long long SetTimer(void *window_handle, unsigned long long timer_id, unsigned elapse_milliseconds, void *timer_function);
int                SetWindowPos(void *window_handle, void *insert_after_handle, int x, int y, int width, int height, unsigned flags);
int                ShowWindow(void *window_handle, int show_command);
int                SystemParametersInfoW(unsigned action, unsigned parameter, void *value, unsigned update_flags);
int                TrackMouseEvent(TRACKMOUSEEVENT *event);
int                TrackPopupMenu(void *menu_handle, unsigned flags, int x, int y, int reserved, void *window_handle, const RECT *reserved_rectangle);
int                TranslateMessage(const MSG *);
int                WaitMessage(void);

META(link "Kernel32")
void *CreateWaitableTimerExW(void *attributes, const u16 *name, unsigned long flags, unsigned long desired_access);
int   SetWaitableTimer(void *timer, const long long *due_time, long period, void *completion_routine, void *completion_argument, int resume);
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
    frame->hover_is_supported = true;

    enum { SPI_GETKEYBOARDSPEED = 0x000A, SPI_GETKEYBOARDDELAY = 0x0016 };
    enum { KEYBOARD_SPEED_MAX = 31, KEYBOARD_DELAY_MILLISECONDS_PER_STEP = 250 };
    unsigned keyboard_delay = 1;
    unsigned keyboard_speed = KEYBOARD_SPEED_MAX;
    SystemParametersInfoW(SPI_GETKEYBOARDDELAY, 0, &keyboard_delay, 0);
    SystemParametersInfoW(SPI_GETKEYBOARDSPEED, 0, &keyboard_speed, 0);
    f32 slowest_repeats_per_second = 2.5f;
    f32 fastest_repeats_per_second = 30.f;
    f32 repeats_per_second = slowest_repeats_per_second + (fastest_repeats_per_second - slowest_repeats_per_second) * (f32)MIN(keyboard_speed, KEYBOARD_SPEED_MAX) / (f32)KEYBOARD_SPEED_MAX;
    frame->key_repeat_delay_seconds = (f32)((keyboard_delay + 1) * KEYBOARD_DELAY_MILLISECONDS_PER_STEP) / 1000.f;
    frame->key_repeat_interval_seconds = 1.f / repeats_per_second;
}

typedef struct { unsigned long data1; unsigned short data2; unsigned short data3; unsigned char data4[8]; } GUID;

typedef struct {
    long          (*QueryInterface)(void *self, const GUID *interface_id, void **object);
    unsigned long (*AddRef)(void *self);
    unsigned long (*Release)(void *self);
} Win32_COM_Unknown_Methods;

typedef struct {
    Win32_COM_Unknown_Methods unknown;
    void *GetItem, *GetItemType, *CompareItem, *Compare;
    long (*GetUINT32)(void *self, const GUID *key, u32 *value);
    long (*GetUINT64)(void *self, const GUID *key, u64 *value);
    void *GetDouble, *GetGUID, *GetStringLength, *GetString;
    long (*GetAllocatedString)(void *self, const GUID *key, u16 **value, u32 *length);
    void *GetBlobSize, *GetBlob, *GetAllocatedBlob, *GetUnknown, *SetItem, *DeleteItem, *DeleteAllItems;
    long (*SetUINT32)(void *self, const GUID *key, u32 value);
    void *SetUINT64, *SetDouble;
    long (*SetGUID)(void *self, const GUID *key, const GUID *value);
    void *SetString, *SetBlob, *SetUnknown, *LockStore, *UnlockStore, *GetCount, *GetItemByIndex, *CopyAllItems;
} Win32_MF_Attributes_Methods;
_Static_assert(sizeof(Win32_MF_Attributes_Methods) == 33 * sizeof(void *), "IMFAttributes has 33 methods");
typedef struct { const Win32_MF_Attributes_Methods *methods; } Win32_MF_Attributes;

typedef struct {
    Win32_MF_Attributes_Methods attributes;
    long (*ActivateObject)(void *self, const GUID *interface_id, void **object);
} Win32_MF_Activate_Methods;
typedef struct { const Win32_MF_Activate_Methods *methods; } Win32_MF_Activate;

typedef struct {
    Win32_COM_Unknown_Methods unknown;
    long (*Lock)(void *self, u8 **buffer, unsigned long *max_length, unsigned long *current_length);
    long (*Unlock)(void *self);
} Win32_MF_Media_Buffer_Methods;
typedef struct { const Win32_MF_Media_Buffer_Methods *methods; } Win32_MF_Media_Buffer;

typedef struct {
    Win32_COM_Unknown_Methods unknown;
    long (*Lock2D)(void *self, u8 **scanline_0, long *pitch);
    long (*Unlock2D)(void *self);
} Win32_MF_2D_Buffer_Methods;
typedef struct { const Win32_MF_2D_Buffer_Methods *methods; } Win32_MF_2D_Buffer;

typedef struct {
    Win32_MF_Attributes_Methods attributes;
    void *GetSampleFlags, *SetSampleFlags, *GetSampleTime, *SetSampleTime, *GetSampleDuration, *SetSampleDuration, *GetBufferCount, *GetBufferByIndex;
    long (*ConvertToContiguousBuffer)(void *self, Win32_MF_Media_Buffer **buffer);
} Win32_MF_Sample_Methods;
typedef struct { const Win32_MF_Sample_Methods *methods; } Win32_MF_Sample;

typedef struct {
    Win32_COM_Unknown_Methods unknown;
    void *GetEvent, *BeginGetEvent, *EndGetEvent, *QueueEvent, *GetCharacteristics, *CreatePresentationDescriptor, *Start, *Stop, *Pause;
    long (*Shutdown)(void *self);
} Win32_MF_Media_Source_Methods;
typedef struct { const Win32_MF_Media_Source_Methods *methods; } Win32_MF_Media_Source;

typedef struct {
    Win32_COM_Unknown_Methods unknown;
    void *GetStreamSelection, *SetStreamSelection;
    long (*GetNativeMediaType)(void *self, unsigned long stream_index, unsigned long media_type_index, Win32_MF_Attributes **media_type);
    long (*GetCurrentMediaType)(void *self, unsigned long stream_index, Win32_MF_Attributes **media_type);
    long (*SetCurrentMediaType)(void *self, unsigned long stream_index, unsigned long *reserved, Win32_MF_Attributes *media_type);
    void *SetCurrentPosition;
    long (*ReadSample)(void *self, unsigned long stream_index, unsigned long control_flags, unsigned long *actual_stream_index, unsigned long *stream_flags, long long *timestamp, Win32_MF_Sample **sample);
} Win32_MF_Source_Reader_Methods;
typedef struct { const Win32_MF_Source_Reader_Methods *methods; } Win32_MF_Source_Reader;

enum { WIN32_CAMERA_SLOT_COUNT = 3, WIN32_CAMERA_SLOT_MASK = 3, WIN32_CAMERA_SLOT_IS_NEW = 4 };
typedef struct {
    Thread thread;
    bool thread_is_running;
    volatile u32 thread_has_ended;
    volatile u32 should_stop;
    volatile u32 status;
    volatile u32 ready_slot;
    u32 front_slot;
    u32 width;
    u32 height;
    bool is_front_facing;
    u8 *slot_pixels[WIN32_CAMERA_SLOT_COUNT];
    u64 slot_index[WIN32_CAMERA_SLOT_COUNT];
    Platform *platform;
} Win32_Camera;
static Win32_Camera win32__camera;

// TODO(felix): Link only when used, once metaprogram parses semantically.
META(link "Ole32")
long CoInitializeEx(void *reserved, unsigned long flags);
void CoTaskMemFree(void *memory);
void CoUninitialize(void);

META(link "Cfgmgr32")
typedef struct { GUID format_id; unsigned long property_id; } DEVPROPKEY;
unsigned long CM_Get_DevNode_PropertyW(unsigned long device_instance, const DEVPROPKEY *property_key, unsigned long *property_type, u8 *property_buffer, unsigned long *property_buffer_size, unsigned long flags);
unsigned long CM_Get_Device_Interface_PropertyW(const u16 *device_interface, const DEVPROPKEY *property_key, unsigned long *property_type, u8 *property_buffer, unsigned long *property_buffer_size, unsigned long flags);
unsigned long CM_Locate_DevNodeW(unsigned long *device_instance, const u16 *device_id, unsigned long flags);

META(link "Mf")
long MFEnumDeviceSources(Win32_MF_Attributes *attributes, Win32_MF_Activate ***devices, u32 *device_count);

META(link "Mfplat")
long MFCreateAttributes(Win32_MF_Attributes **attributes, u32 initial_size);
long MFCreateMediaType(Win32_MF_Attributes **media_type);
long MFShutdown(void);
long MFStartup(unsigned long version, unsigned long flags);

META(link "Mfreadwrite")
long MFCreateSourceReaderFromMediaSource(Win32_MF_Media_Source *source, Win32_MF_Attributes *attributes, Win32_MF_Source_Reader **reader);

static void win32__camera_thread(void *parameter) {
    Win32_Camera *camera = parameter;

    static const GUID IID_IMFMediaSource = { 0x279a808d, 0xaec7, 0x40c8, { 0x9c, 0x6b, 0xa6, 0xb4, 0x92, 0xc7, 0x8a, 0x66 } };
    static const GUID IID_IMF2DBuffer = { 0x7dc9d5f9, 0x9ed9, 0x44ec, { 0x9b, 0xbf, 0x06, 0x00, 0xbb, 0x58, 0x9f, 0xbb } };
    static const GUID MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE = { 0xc60ac5fe, 0x252a, 0x478f, { 0xa0, 0xef, 0xbc, 0x8f, 0xa5, 0xf7, 0xca, 0xd3 } };
    static const GUID MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_SYMBOLIC_LINK = { 0x58f0aad8, 0x22bf, 0x4f8a, { 0xbb, 0x3d, 0xd2, 0xc4, 0x97, 0x8c, 0x6e, 0x2f } };
    static const DEVPROPKEY DEVPKEY_Device_InstanceId = { { 0x78c34fc8, 0x104a, 0x4aca, { 0x9e, 0xa4, 0x52, 0x4d, 0x52, 0x99, 0x6e, 0x57 } }, 256 };
    static const DEVPROPKEY DEVPKEY_Device_PhysicalDeviceLocation = { { 0x540b947e, 0x8b40, 0x45bc, { 0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2 } }, 9 };
    static const GUID MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID = { 0x8ac3587a, 0x4ae7, 0x42d8, { 0x99, 0xe0, 0x0a, 0x60, 0x13, 0xee, 0xf9, 0x0f } };
    static const GUID MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING = { 0x0f81da2c, 0xb537, 0x4672, { 0xa8, 0xb2, 0xa6, 0x81, 0xb1, 0x73, 0x07, 0xa3 } };
    static const GUID MF_MT_MAJOR_TYPE = { 0x48eba18e, 0xf8c9, 0x4687, { 0xbf, 0x11, 0x0a, 0x74, 0xc9, 0xf9, 0x6a, 0x8f } };
    static const GUID MF_MT_SUBTYPE = { 0xf7e34c9a, 0x42e8, 0x4714, { 0xb7, 0x4b, 0xcb, 0x29, 0xd7, 0x2c, 0x35, 0xe5 } };
    static const GUID MF_MT_FRAME_SIZE = { 0x1652c33d, 0xd6b2, 0x4012, { 0xb8, 0x34, 0x72, 0x03, 0x08, 0x49, 0xa3, 0x7d } };
    static const GUID MF_MT_FRAME_RATE = { 0xc459a2e8, 0x3d2c, 0x4e44, { 0xb1, 0x32, 0xfe, 0xe5, 0x15, 0x6c, 0x7b, 0xb0 } };
    static const GUID MF_MT_DEFAULT_STRIDE = { 0x644b4e48, 0x1e02, 0x4516, { 0xb0, 0xeb, 0xc0, 0x1c, 0xa9, 0xd4, 0x9a, 0xc6 } };
    static const GUID MFMediaType_Video = { 0x73646976, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 } };
    static const GUID MFVideoFormat_RGB32 = { 0x00000016, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 } };
    enum {
        COINIT_MULTITHREADED = 0,
        MF_VERSION = 0x00020070,
        MFSTARTUP_LITE = 1,
        MF_SOURCE_READERF_ERROR = 0x1,
        MF_SOURCE_READERF_ENDOFSTREAM = 0x2,
        E_ACCESSDENIED = (int)0x80070005,
    };
    const unsigned long MF_SOURCE_READER_FIRST_VIDEO_STREAM = 0xfffffffc;

    bool ok = true;
    Camera_Status failure_status = Camera_Status_NOT_AVAILABLE;

    if (ok) ok = CoInitializeEx(0, COINIT_MULTITHREADED) >= 0;
    bool com_is_initialised = ok;
    if (ok) ok = MFStartup(MF_VERSION, MFSTARTUP_LITE) >= 0;
    bool media_foundation_is_started = ok;

    Win32_MF_Attributes *device_filter = 0;
    if (ok) ok = MFCreateAttributes(&device_filter, 1) >= 0;
    if (ok) ok = device_filter->methods->SetGUID(device_filter, &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID) >= 0;
    Win32_MF_Activate **devices = 0;
    u32 device_count = 0;
    if (ok) ok = MFEnumDeviceSources(device_filter, &devices, &device_count) >= 0;
    ok = ok && device_count > 0;

    Win32_MF_Media_Source *source = 0;
    if (ok) {
        long result = devices[0]->methods->ActivateObject(devices[0], &IID_IMFMediaSource, (void **)&source);
        if (result == E_ACCESSDENIED) failure_status = Camera_Status_PERMISSION_DENIED;
        ok = result >= 0;
    }

    u16 *symbolic_link = 0;
    u32 symbolic_link_length = 0;
    bool has_symbolic_link = ok && devices[0]->methods->attributes.GetAllocatedString(devices[0], &MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_SYMBOLIC_LINK, &symbolic_link, &symbolic_link_length) >= 0;
    bool is_front_facing = false;
    if (has_symbolic_link) {
        enum { CR_SUCCESS = 0, CM_LOCATE_DEVNODE_NORMAL = 0, MAX_DEVICE_ID_LEN = 200, ACPI_PLD_PANEL_FRONT = 4, ACPI_PLD_PANEL_BYTE = 8, ACPI_PLD_PANEL_SHIFT = 3, ACPI_PLD_PANEL_MASK = 7 };
        u16 instance_id[MAX_DEVICE_ID_LEN] = {0};
        unsigned long property_type = 0;
        unsigned long property_size = sizeof instance_id;
        bool is_located = CM_Get_Device_Interface_PropertyW(symbolic_link, &DEVPKEY_Device_InstanceId, &property_type, (u8 *)instance_id, &property_size, 0) == CR_SUCCESS;
        unsigned long device_instance = 0;
        is_located = is_located && CM_Locate_DevNodeW(&device_instance, instance_id, CM_LOCATE_DEVNODE_NORMAL) == CR_SUCCESS;
        u8 physical_location[64] = {0};
        property_size = sizeof physical_location;
        is_located = is_located && CM_Get_DevNode_PropertyW(device_instance, &DEVPKEY_Device_PhysicalDeviceLocation, &property_type, physical_location, &property_size, 0) == CR_SUCCESS;
        assert(!is_located || property_size > ACPI_PLD_PANEL_BYTE);
        u32 panel = ((u32)physical_location[ACPI_PLD_PANEL_BYTE] >> ACPI_PLD_PANEL_SHIFT) & ACPI_PLD_PANEL_MASK;
        is_front_facing = panel == ACPI_PLD_PANEL_FRONT;
        CoTaskMemFree(symbolic_link);
    }
    for (u32 i = 0; i < device_count; i += 1) devices[i]->methods->attributes.unknown.Release(devices[i]);
    if (devices != 0) CoTaskMemFree(devices);
    if (device_filter != 0) device_filter->methods->unknown.Release(device_filter);

    Win32_MF_Attributes *reader_attributes = 0;
    if (ok) ok = MFCreateAttributes(&reader_attributes, 1) >= 0;
    if (ok) ok = reader_attributes->methods->SetUINT32(reader_attributes, &MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, 1) >= 0;
    Win32_MF_Source_Reader *reader = 0;
    if (ok) ok = MFCreateSourceReaderFromMediaSource(source, reader_attributes, &reader) >= 0;
    if (reader_attributes != 0) reader_attributes->methods->unknown.Release(reader_attributes);

    u32 chosen_type_index = 0;
    u64 chosen_score = 0;
    bool types_ended = !ok;
    for (u32 type_index = 0; !types_ended; type_index += 1) {
        Win32_MF_Attributes *type = 0;
        types_ended = reader->methods->GetNativeMediaType(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, type_index, &type) < 0;
        if (!types_ended) {
            u64 frame_size = 0;
            u64 frame_rate = 0;
            type->methods->GetUINT64(type, &MF_MT_FRAME_SIZE, &frame_size);
            type->methods->GetUINT64(type, &MF_MT_FRAME_RATE, &frame_rate);
            type->methods->unknown.Release(type);

            u64 area = (frame_size >> 32) * (frame_size & 0xffffffff);
            u64 frame_rate_denominator = frame_rate & 0xffffffff;
            u64 frames_per_second = frame_rate_denominator != 0 ? (frame_rate >> 32) / frame_rate_denominator : 0;
            enum { SMOOTH_FRAMES_PER_SECOND = 24, FRAMES_PER_SECOND_MAX = 255, AREA_SHIFT = 8, IS_SMOOTH_SHIFT = 63 };
            u64 is_smooth = frames_per_second >= SMOOTH_FRAMES_PER_SECOND;
            u64 score = (is_smooth << IS_SMOOTH_SHIFT) | (area << AREA_SHIFT) | MIN(frames_per_second, FRAMES_PER_SECOND_MAX);
            if (score > chosen_score) {
                chosen_score = score;
                chosen_type_index = type_index;
            }
        }
    }
    ok = ok && chosen_score != 0;
    Win32_MF_Attributes *chosen_type = 0;
    if (ok) ok = reader->methods->GetNativeMediaType(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, chosen_type_index, &chosen_type) >= 0;
    if (ok) ok = reader->methods->SetCurrentMediaType(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, chosen_type) >= 0;
    if (chosen_type != 0) chosen_type->methods->unknown.Release(chosen_type);

    Win32_MF_Attributes *output_type = 0;
    if (ok) ok = MFCreateMediaType(&output_type) >= 0;
    if (ok) ok = output_type->methods->SetGUID(output_type, &MF_MT_MAJOR_TYPE, &MFMediaType_Video) >= 0;
    if (ok) ok = output_type->methods->SetGUID(output_type, &MF_MT_SUBTYPE, &MFVideoFormat_RGB32) >= 0;
    if (ok) ok = reader->methods->SetCurrentMediaType(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, output_type) >= 0;
    if (output_type != 0) output_type->methods->unknown.Release(output_type);

    Win32_MF_Attributes *current_type = 0;
    if (ok) ok = reader->methods->GetCurrentMediaType(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, &current_type) >= 0;
    u64 frame_size = 0;
    if (ok) ok = current_type->methods->GetUINT64(current_type, &MF_MT_FRAME_SIZE, &frame_size) >= 0;
    u32 width = (u32)(frame_size >> 32);
    u32 height = (u32)frame_size;
    u32 default_stride_bits = 0;
    bool has_default_stride = ok && current_type->methods->GetUINT32(current_type, &MF_MT_DEFAULT_STRIDE, &default_stride_bits) >= 0;
    i32 default_stride = has_default_stride ? (i32)default_stride_bits : (i32)(width * 4);
    if (current_type != 0) current_type->methods->unknown.Release(current_type);
    ok = ok && width > 0 && height > 0;

    Arena slot_arena = {0};
    u64 image_size = (u64)width * height * 4;
    if (ok) {
        for (u32 slot = 0; slot < WIN32_CAMERA_SLOT_COUNT; slot += 1) camera->slot_pixels[slot] = arena_make(&slot_arena, image_size, u8);
        camera->width = width;
        camera->height = height;
        camera->is_front_facing = is_front_facing;
    }

    if (!ok) atomic_store_u32(&camera->status, failure_status);
    if (!ok) base_platform_request_frame(camera->platform);

    u32 back_slot = 1;
    u64 image_index = 0;
    bool is_reading = ok;
    while (is_reading) {
        is_reading = !atomic_load_u32(&camera->should_stop);

        Win32_MF_Sample *sample = 0;
        if (is_reading) {
            unsigned long actual_stream_index = 0;
            unsigned long stream_flags = 0;
            long long timestamp = 0;
            long result = reader->methods->ReadSample(reader, MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, &actual_stream_index, &stream_flags, &timestamp, &sample);
            bool read_failed = result < 0 || !!(stream_flags & (MF_SOURCE_READERF_ERROR | MF_SOURCE_READERF_ENDOFSTREAM));
            if (read_failed) {
                atomic_store_u32(&camera->status, Camera_Status_NOT_AVAILABLE);
                base_platform_request_frame(camera->platform);
                is_reading = false;
            }
        }

        Win32_MF_Media_Buffer *buffer = 0;
        bool has_buffer = sample != 0 && sample->methods->ConvertToContiguousBuffer(sample, &buffer) >= 0;
        if (has_buffer) {
            Win32_MF_2D_Buffer *buffer_2d = 0;
            u8 *row_0 = 0;
            long pitch = 0;
            bool has_buffer_2d = buffer->methods->unknown.QueryInterface(buffer, &IID_IMF2DBuffer, (void **)&buffer_2d) >= 0;
            bool is_locked_2d = has_buffer_2d && buffer_2d->methods->Lock2D(buffer_2d, &row_0, &pitch) >= 0;

            u8 *data = 0;
            unsigned long data_length = 0;
            bool is_locked_1d = !is_locked_2d && buffer->methods->Lock(buffer, &data, 0, &data_length) >= 0;
            if (is_locked_1d) {
                pitch = default_stride;
                u64 pitch_size = (u64)(pitch < 0 ? -(i64)pitch : (i64)pitch);
                row_0 = pitch < 0 ? data + (u64)(height - 1) * pitch_size : data;
                ensure(data_length >= (u64)height * pitch_size && pitch_size >= (u64)width * 4);
            }

            if (row_0 != 0) {
                u8 *destination = camera->slot_pixels[back_slot];
                for (u32 y = 0; y < height; y += 1) {
                    const u32 *source_row = (const u32 *)(row_0 + (i64)y * pitch);
                    u32 *destination_row = (u32 *)(destination + (u64)y * width * 4);
                    for (u32 x = 0; x < width; x += 1) {
                        u32 bgrx = source_row[x];
                        destination_row[x] = 0xff000000u | ((bgrx >> 16) & 0xff) | (bgrx & 0xff00) | ((bgrx & 0xff) << 16);
                    }
                }

                image_index += 1;
                camera->slot_index[back_slot] = image_index;
                u32 previous_ready_slot = atomic_exchange_u32(&camera->ready_slot, back_slot | WIN32_CAMERA_SLOT_IS_NEW);
                back_slot = previous_ready_slot & WIN32_CAMERA_SLOT_MASK;
                if (image_index == 1) atomic_store_u32(&camera->status, Camera_Status_RUNNING);
                base_platform_request_frame(camera->platform);
            }

            if (is_locked_2d) buffer_2d->methods->Unlock2D(buffer_2d);
            if (is_locked_1d) buffer->methods->Unlock(buffer);
            if (buffer_2d != 0) buffer_2d->methods->unknown.Release(buffer_2d);
            buffer->methods->unknown.Release(buffer);
        }
        if (sample != 0) sample->methods->attributes.unknown.Release(sample);
    }

    if (reader != 0) reader->methods->unknown.Release(reader);
    if (source != 0) {
        source->methods->Shutdown(source);
        source->methods->unknown.Release(source);
    }
    if (media_foundation_is_started) MFShutdown();
    if (com_is_initialised) CoUninitialize();
    arena_free(&slot_arena);
    atomic_store_u32(&camera->thread_has_ended, 1);
    base_platform_request_frame(camera->platform);
}

static void win32_camera_update(Platform *platform) {
    Win32_Camera *camera = &win32__camera;
    App_Frame_Info *frame = &platform->frame;

    bool should_be_on = base_platform_camera_should_be_on(platform);
    platform->camera_is_turned_on = should_be_on;
    bool thread_has_ended = camera->thread_is_running && atomic_load_u32(&camera->thread_has_ended);
    bool joins = thread_has_ended && (!should_be_on || atomic_load_u32(&camera->should_stop));
    if (joins) {
        thread_join(&camera->thread);
        camera->thread_is_running = false;
    }

    if (!should_be_on && camera->thread_is_running) atomic_store_u32(&camera->should_stop, 1);

    bool starts = should_be_on && !camera->thread_is_running;
    if (starts) {
        camera->thread_has_ended = 0;
        camera->should_stop = 0;
        camera->status = Camera_Status_STARTING;
        camera->ready_slot = 2;
        camera->front_slot = 0;
        memset(camera->slot_index, 0, sizeof camera->slot_index);
        camera->platform = platform;
        camera->thread_is_running = thread_start(&camera->thread, win32__camera_thread, camera);
        if (!camera->thread_is_running) camera->status = Camera_Status_NOT_AVAILABLE;
    }

    bool is_stopping = camera->thread_is_running && atomic_load_u32(&camera->should_stop);
    Camera_Status status = should_be_on ? (Camera_Status)atomic_load_u32(&camera->status) : Camera_Status_OFF;
    if (should_be_on && is_stopping) status = Camera_Status_STARTING;
    bool image_is_new = status == Camera_Status_RUNNING && !!(atomic_load_u32(&camera->ready_slot) & WIN32_CAMERA_SLOT_IS_NEW);
    if (image_is_new) {
        u32 previous_ready_slot = atomic_exchange_u32(&camera->ready_slot, camera->front_slot);
        camera->front_slot = previous_ready_slot & WIN32_CAMERA_SLOT_MASK;
    }

    Camera_Image image = {0};
    bool has_image = status == Camera_Status_RUNNING;
    if (has_image) {
        assert(camera->slot_index[camera->front_slot] != 0);
        image = (Camera_Image){
            .pixels = camera->slot_pixels[camera->front_slot],
            .width = camera->width,
            .height = camera->height,
            .stride = camera->width * 4,
            .index = camera->slot_index[camera->front_slot],
            .is_front_facing = camera->is_front_facing,
        };
    }

    bool takes_still = platform->camera_still_is_requested && image_is_new;
    if (takes_still) base_platform_camera_still_copy(platform, image);

    frame->camera_status = status;
    frame->camera_image_to_show = image;
    frame->camera_image_as_cpu_readable_pixels = image;
    platform->camera_image_as_cpu_readable_pixels_is_requested = false;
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

static void base_platform__wake(Platform *platform) {
    (void)platform;
    enum { WM_NULL = 0x0000 };
    if (win32__window != 0) PostMessageW(win32__window, WM_NULL, 0, 0);
}

static void win32_window_uncloak(void *window) {
    int is_cloaked = 0;
    DwmSetWindowAttribute(window, DWMWA_CLOAK, &is_cloaked, sizeof is_cloaked);
}

typedef struct {
    bool had_mouse_moves;
    bool had_other_messages;
} Win32_Messages;

static Win32_Messages win32_process_messages(bool *should_quit) {
    // https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-peekmessagea
    enum { PM_REMOVE = 0x0001 };

    enum { WM_QUIT = 0x0012, WM_NCMOUSEMOVE = 0x00A0, WM_MOUSEMOVE = 0x0200 };

    Win32_Messages messages = {0};
    for (MSG message = {0}; PeekMessageW(&message, 0, 0, 0, PM_REMOVE);) {
        bool is_mouse_move = message.message == WM_MOUSEMOVE || message.message == WM_NCMOUSEMOVE;
        messages.had_mouse_moves = messages.had_mouse_moves || is_mouse_move;
        messages.had_other_messages = messages.had_other_messages || !is_mouse_move;
        if (message.message == WM_QUIT) *should_quit = true;
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return messages;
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
            enum { SIZE_MINIMIZED = 1, SIZE_MAXIMIZED = 2 };
            frame->window_is_hidden = w == SIZE_MINIMIZED;
            frame->window_is_maximised = w == SIZE_MAXIMIZED;
            if (!frame->window_is_hidden) {
                window_size[0] = (f32)WIN32__LOWORD(l);
                window_size[1] = (f32)WIN32__HIWORD(l);
            }
            bool mouse_is_captured = GetCapture() == window;
            if (!mouse_is_captured) win32__mouse_position_from_cursor(window, window_size, mouse_position);
        } break;
        default: break;
    }

    bool is_alt_alone = (message == WM_SYSKEYDOWN || message == WM_SYSKEYUP) && w == 0x12;
    long long result = is_handled ? handled_result : is_alt_alone ? 0 : DefWindowProcW(window, message, w, l);
    return result;
}

static Platform_Result os_clipboard_set(OS_Clipboard_Content content) {
    enum { CF_DIB = 8, CF_UNICODETEXT = 13, GMEM_MOVEABLE = 0x0002 };
    u32 format = 0;
    void *memory = 0;

    switch (content.type) {
        case OS_Clipboard_Content_Type_TEXT_UTF8: {
            format = CF_UNICODETEXT;
            u64 unit_capacity = content.bytes.count + 1;
            memory = GlobalAlloc(GMEM_MOVEABLE, unit_capacity * sizeof(u16));
            u16 *units = memory != 0 ? GlobalLock(memory) : 0;
            if (units != 0) {
                utf_Conversion conversion = utf16_from_utf8(units, unit_capacity - 1, content.bytes.data, content.bytes.count);
                units[conversion.destination_units_written] = 0;
                GlobalUnlock(memory);
            }
        } break;
        case OS_Clipboard_Content_Type_IMAGE_RGBA8: {
            typedef struct { u32 size; i32 width; i32 height; u16 planes; u16 bit_count; u32 compression; u32 image_size; i32 x_pixels_per_metre; i32 y_pixels_per_metre; u32 colours_used; u32 colours_important; } BITMAPINFOHEADER;
            enum { BI_RGB = 0 };
            format = CF_DIB;
            u32 width = content.image_width;
            u32 height = content.image_height;
            u64 row_size = (u64)width * 4;
            u64 image_size = row_size * height;
            assert(content.bytes.count == image_size);
            memory = GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + image_size);
            u8 *bytes = memory != 0 ? GlobalLock(memory) : 0;
            if (bytes != 0) {
                BITMAPINFOHEADER header = { .size = sizeof header, .width = (i32)width, .height = (i32)height, .planes = 1, .bit_count = 32, .compression = BI_RGB, .image_size = (u32)image_size };
                memcpy(bytes, &header, sizeof header);
                const u8 *rgba = (const u8 *)content.bytes.data;
                u8 *pixels = bytes + sizeof header;
                for (u32 row = 0; row < height; row += 1) {
                    const u8 *from = rgba + (u64)(height - 1 - row) * row_size;
                    u8 *to = pixels + (u64)row * row_size;
                    for (u32 column = 0; column < width; column += 1) {
                        to[column * 4 + 0] = from[column * 4 + 2];
                        to[column * 4 + 1] = from[column * 4 + 1];
                        to[column * 4 + 2] = from[column * 4 + 0];
                        to[column * 4 + 3] = 0xff;
                    }
                }
                GlobalUnlock(memory);
            }
        } break;
        default: panic("unknown clipboard content type %u", content.type);
    }

    bool is_open = memory != 0 && OpenClipboard(win32__window) != 0;
    bool is_set = is_open && EmptyClipboard() != 0 && SetClipboardData(format, memory) != 0;
    if (is_open) CloseClipboard();
    if (memory != 0 && !is_set) GlobalFree(memory);
    return is_set ? Platform_Result_DONE : Platform_Result_FAILED;
}

static String os_clipboard_text(Arena *arena) {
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

static void platform_window_dark_set(Platform *platform, bool is_dark) {
    (void)platform;
    enum { DWMWA_USE_IMMERSIVE_DARK_MODE = 20 };
    int value = is_dark;
    DwmSetWindowAttribute(win32__window, DWMWA_USE_IMMERSIVE_DARK_MODE, &value, sizeof value);
}
