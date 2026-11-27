#define BASE_PLATFORM_WASM

#include "base/base_platform_gles3_common.c"

struct Platform_Implementation {
    Platform base;
    GLES3_GPU gpu;
};

static GLES3_GPU *gles3__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->gpu;
}

static Platform_Implementation platform__;

typedef enum { // https://developer.mozilla.org/en-US/docs/Web/API/MouseEvent/button
    JS_Mouse_Button_LEFT = 0,
    JS_Mouse_Button_MIDDLE = 1,
    JS_Mouse_Button_RIGHT = 2,

    JS_Mouse_Button_MAX_VALUE,
} JS_Mouse_Button;

static App_Key app_key_from_js(const char *bytes, u32 count) {
    App_Key key = 0;
    String js_key = { .data = bytes, .count = (u64)count };

    // https://developer.mozilla.org/en-US/docs/Web/API/UI_Events/Keyboard_event_code_values

    char compare_alpha_buffer[] = "KeyA";
    String compare_alpha = { .data = compare_alpha_buffer, .count = 4 };
    for (char letter = 'A'; letter <= 'Z'; letter += 1) {
        compare_alpha_buffer[3] = letter;
        if (string_equals(js_key, compare_alpha)) {
            key = (App_Key)letter;
            break;
        }
    }

    if (key == 0) {
        char compare_digit_buffer[] = "Digit0";
        String compare_digit = { .data = compare_digit_buffer, .count = 6 };
        for (char digit = '0'; digit <= '9'; digit += 1) {
            compare_digit_buffer[5] = digit;
            if (string_equals(js_key, compare_digit)) {
                key = (App_Key)digit;
                break;
            }
        }
    }

    if (key == 0) {
        if (0) {}
        else if (string_equals(js_key, S("ShiftLeft"))) key = App_Key_SHIFT;
        else if (string_equals(js_key, S("ControlLeft")) || string_equals(js_key, S("ControlRight"))) key = App_Key_CONTROL;
        else if (string_equals(js_key, S("AltLeft")) || string_equals(js_key, S("AltRight"))) key = App_Key_ALT;
        else if (string_equals(js_key, S("ShiftRight"))) key = App_Key_SHIFT;
        else if (string_equals(js_key, S("Enter"))) key = App_Key_RETURN;
        else if (string_equals(js_key, S("Escape"))) key = App_Key_ESCAPE;
        else if (string_equals(js_key, S("Tab"))) key = App_Key_TAB;
        else if (string_equals(js_key, S("MetaLeft")) || string_equals(js_key, S("MetaRight"))) key = App_Key_SUPER;
        else if (string_equals(js_key, S("Backspace"))) key = App_Key_BACKSPACE;
        else if (string_equals(js_key, S("Delete"))) key = App_Key_DELETE;
        else if (string_equals(js_key, S("Insert"))) key = App_Key_INSERT;
        else if (string_equals(js_key, S("Space"))) key = ' ';
        else if (string_equals(js_key, S("ArrowLeft"))) key = App_Key_LEFT;
        else if (string_equals(js_key, S("ArrowRight"))) key = App_Key_RIGHT;
        else if (string_equals(js_key, S("ArrowUp"))) key = App_Key_UP;
        else if (string_equals(js_key, S("ArrowDown"))) key = App_Key_DOWN;
        else if (string_equals(js_key, S("Home"))) key = App_Key_HOME;
        else if (string_equals(js_key, S("End"))) key = App_Key_END;
        else if (string_equals(js_key, S("PageUp"))) key = App_Key_PAGE_UP;
        else if (string_equals(js_key, S("PageDown"))) key = App_Key_PAGE_DOWN;
        else if (string_equals(js_key, S("Equal"))) key = '=';
        else if (string_equals(js_key, S("Minus")))  key = '-';
        else {
            static bool once = false;
            if (!once) {
                log_info("unimplemented translation from JS key '%S' (logging ONCE for all keys)", js_key);
                once = true;
            }
        }
    }

    return key;
}

static App_Mouse_Button app_mouse_button_from_js(JS_Mouse_Button js_button) {
    App_Mouse_Button button = 0;
    switch (js_button) {
        case JS_Mouse_Button_LEFT: button = App_Mouse_Button_LEFT; break;
        case JS_Mouse_Button_MIDDLE: button = App_Mouse_Button_MIDDLE; break;
        case JS_Mouse_Button_RIGHT: button = App_Mouse_Button_RIGHT; break;
        default: {
            static bool once = false;
            if (!once) {
                log_info("unimplemented translation from JS button <0x%x> (logging ONCE for all buttons)", js_button);
                once = true;
            }
        } break;
    }
    return button;
}

// TODO(felix): Replace these with a bespoke META(export) directive? Once the metaprogram has semantic parsing.
META(link_flag "-Wl,--export=platform__get_temp_js_string_buffer")
char *platform__get_temp_js_string_buffer(void) {
    static char platform__js_string_buffer[APP_INPUT_TEXT_CAPACITY];
    return platform__js_string_buffer;
}

META(link_flag "-Wl,--export=platform__on_key_down")
void platform__on_key_down(const char *bytes, u32 count) {
    App_Frame_Info *frame = &platform__.base.frame;
    App_Key key = app_key_from_js(bytes, count);
    frame->key_pressed[key] = !frame->key_down[key];
    frame->key_down[key] = true;
    if (key != App_Key_NIL) app_input_event_push(frame, key, 0, 0);
}

META(link_flag "-Wl,--export=platform__on_text")
void platform__on_text(const char *bytes, u32 count) {
    app_input_event_push(&platform__.base.frame, App_Key_NIL, bytes, count);
}

META(link_flag "-Wl,--export=platform__on_composition")
void platform__on_composition(const char *bytes, u32 count, u32 caret) {
    App_Frame_Info *frame = &platform__.base.frame;
    u32 kept_count = MIN(count, (u32)APP_COMPOSITION_TEXT_CAPACITY);
    while (kept_count < count && kept_count > 0 && ((u8)bytes[kept_count] & 0xc0) == 0x80) kept_count -= 1;
    memcpy(frame->composition_text, bytes, kept_count);
    frame->composition_text_count = (u16)kept_count;
    frame->composition_caret = (u16)MIN(caret, kept_count);
}

META(link_flag "-Wl,--export=platform__keys_release")
void platform__keys_release(void) {
    memset(platform__.base.frame.key_down, 0, sizeof platform__.base.frame.key_down);
}

META(link_flag "-Wl,--export=platform__window_focus_set")
void platform__window_focus_set(bool is_focused) {
    platform__.base.frame.window_is_focused = is_focused;
}

META(link_flag "-Wl,--export=platform__on_key_up")
void platform__on_key_up(const char *bytes, u32 count) {
    App_Key key = app_key_from_js(bytes, count);
    platform__.base.frame.key_down[key] = false;
}

META(link_flag "-Wl,--export=platform__on_mouse_down")
void platform__on_mouse_down(JS_Mouse_Button js_button) {
    App_Frame_Info *frame = &platform__.base.frame;
    App_Mouse_Button button = app_mouse_button_from_js(js_button);
    frame->mouse_clicked[button] = !frame->mouse_down[button];
    frame->mouse_down[button] = true;
}

META(link_flag "-Wl,--export=platform__on_mouse_up")
void platform__on_mouse_up(JS_Mouse_Button js_button) {
    App_Mouse_Button button = app_mouse_button_from_js(js_button);
    platform__.base.frame.mouse_down[button] = false;
}

META(link_flag "-Wl,--export=platform__on_scroll")
void platform__on_scroll(f32 x, f32 y) {
    (void)x; // for now
    platform__.base.frame.scroll += y / -120.f;
}

META(link_flag "-Wl,--export=platform__start")
void platform__start(void) {
    static Arena persistent_arena, frame_arena;
    Platform *base = &platform__.base;
    base->persistent_arena = &persistent_arena;
    base->frame_arena = &frame_arena;
    base->window_name = BASE_APP_NAME;

    app_start(base);
    void js_window_title_set(const char *bytes, u32 count);
    js_window_title_set(base->window_name, (u32)cstring_length(base->window_name));
    base_platform_reserve_frame_arena(base);

    base->frame.dpi_scale = 1.f;
    base->frame.caret_blink_seconds = 0.53f;
    base->frame.double_click_seconds = 0.5f;
    gles3__init(base);
}

META(link_flag "-Wl,--export=platform__update_and_render")
void platform__update_and_render(f32 window_width, f32 window_height, f32 mouse_x, f32 mouse_y, f32 dpi_scale) {
    App_Frame_Info *frame = &platform__.base.frame;
    frame->window_size = (calc_V2){ .x = window_width, .y = window_height };
    frame->dpi_scale = dpi_scale > 0 ? dpi_scale : 1.f;
    frame->mouse_position = (calc_V2){ .x = mouse_x, .y = mouse_y };

    static Time_Averaged_Sampler sampler = {0};
    static bool sampler_init = false;
    if (!sampler_init) {
        #define PLATFORM__TIME_SAMPLES 16
        static f64 samples[PLATFORM__TIME_SAMPLES] = {0};

        sampler = time_averaged_sampler(samples, PLATFORM__TIME_SAMPLES);
        sampler_init = true;
    }

    bool window_has_area = window_width > 0 && window_height > 0;
    if (!window_has_area) sampler.last_timestamp = 0;

    if (window_has_area) {
        Scratch scratch = scratch_begin(platform__.base.frame_arena);
        gles3__begin_frame(&platform__.base);
        frame->id += 1;

        frame->seconds_since_last_frame = (f32)time_averaged_sample_elapsed_seconds(&sampler);
        frame->seconds_since_last_frame = CLAMP_HIGH(0.1f, frame->seconds_since_last_frame);

        app_update_and_render(&platform__.base);

        void js_set_cursor_shape(u32 shape);
        js_set_cursor_shape(platform__.base.cursor_shape);

        static App_Text_Input applied_text_input;
        App_Text_Input text_input = platform__.base.text_input;
        calc_V4 caret = text_input.caret_rectangle;
        calc_V4 applied_caret = applied_text_input.caret_rectangle;
        bool field_changed = text_input.field_id != applied_text_input.field_id;
        bool caret_moved = memcmp(&caret, &applied_caret, sizeof caret) != 0;
        bool text_input_changed = field_changed || caret_moved || text_input.flags != applied_text_input.flags;
        if (field_changed) {
            frame->composition_text_count = 0;
            frame->composition_caret = 0;
        }
        void js_text_input_set(bool is_active, bool field_changed, f32 left, f32 top, f32 right, f32 bottom, u32 flags);
        if (text_input_changed) js_text_input_set(text_input.field_id != 0, field_changed, caret.x, caret.y, caret.z, caret.w, text_input.flags);
        applied_text_input = text_input;

        gles3__end_frame(&platform__.base);

        app_frame_info_reset_end_of_frame(frame);
        scratch_end(scratch);
    }
}

static void program(void) {
    panic("stub, don't call");
}

enum { PLATFORM__CLIPBOARD_CAPACITY = 1 << 20 };
static char platform__clipboard[PLATFORM__CLIPBOARD_CAPACITY];
static u32 platform__clipboard_count;

META(link_flag "-Wl,--export=platform__clipboard_buffer")
char *platform__clipboard_buffer(void) {
    return platform__clipboard;
}

META(link_flag "-Wl,--export=platform__on_paste")
void platform__on_paste(u32 count) {
    App_Frame_Info *frame = &platform__.base.frame;
    platform__clipboard_count = MIN(count, (u32)PLATFORM__CLIPBOARD_CAPACITY);
    u32 event_count_before = frame->input_event_count;
    app_input_event_push(frame, 'V', 0, 0);
    bool is_pushed = frame->input_event_count > event_count_before;
    if (is_pushed) frame->input_events[event_count_before].modifiers = App_Modifier_CONTROL;
}

static String platform_clipboard_text(Platform *platform, Arena *arena) {
    (void)platform;
    char *bytes = arena_make(arena, platform__clipboard_count + 1, char);
    memcpy(bytes, platform__clipboard, platform__clipboard_count);
    String text = { .data = bytes, .count = platform__clipboard_count };
    return text;
}

static void platform_clipboard_text_set(Platform *platform, String text) {
    (void)platform;
    u32 count = (u32)MIN(text.count, (u64)PLATFORM__CLIPBOARD_CAPACITY);
    while (count < text.count && count > 0 && ((u8)text.data[count] & 0xc0) == 0x80) count -= 1;
    memcpy(platform__clipboard, text.data, count);
    platform__clipboard_count = count;
    void js_clipboard_text_set(const char *bytes, u32 count);
    js_clipboard_text_set(text.data, (u32)text.count);
}

META(link_flag "-Wl,--export=platform__preferences_set")
void platform__preferences_set(u32 preferences) {
    platform__.base.frame.preferences = (App_Preferences)preferences;
}

static void platform_window_dark_set(Platform *platform, bool is_dark) {
    (void)platform;
    void js_window_dark_set(bool is_dark);
    js_window_dark_set(is_dark);
}
