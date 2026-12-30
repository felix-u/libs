#define BASE_PLATFORM_WASM

#include "base/base_platform_gles3_common.c"

struct Platform_Implementation {
    Platform base;
    GLES3_GPU gles3;
};

static bool gles3__context_is_lost(void) {
    bool js_webgl_context_is_lost(void);
    return js_webgl_context_is_lost();
}

static GLES3_GPU *gles3__gpu_from_platform(Platform *platform) {
    return &((Platform_Implementation *)platform)->gles3;
}

static Platform_Implementation platform__;

META(link_flag = "-Wl,--export-table")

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

    char last = js_key.count > 0 ? js_key.data[js_key.count - 1] : 0;
    bool is_letter = js_key.count == sizeof "KeyA" - 1 && string_starts_with(js_key, S("Key")) && 'A' <= last && last <= 'Z';
    bool is_digit = js_key.count == sizeof "Digit0" - 1 && string_starts_with(js_key, S("Digit")) && '0' <= last && last <= '9';
    if (is_letter || is_digit) key = (App_Key)last;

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
                log_info("unimplemented translation from JS button <0x%x> (logging ONCE for all buttons)", (u32)js_button);
                once = true;
            }
        } break;
    }
    return button;
}

META(link_flag = "-Wl,--export=platform__get_temp_js_string_buffer")
char *platform__get_temp_js_string_buffer(void) {
    static char platform__js_string_buffer[APP_INPUT_TEXT_CAPACITY];
    return platform__js_string_buffer;
}

META(link_flag = "-Wl,--export=platform__on_key_down")
void platform__on_key_down(const char *bytes, u32 count) {
    App_Frame_Info *frame = &platform__.base.frame;
    App_Key key = app_key_from_js(bytes, count);
    frame->key_pressed[key] = !frame->key_down[key];
    frame->key_down[key] = true;
    if (key != App_Key_NIL) app_input_event_push(frame, key, 0, 0);
}

META(link_flag = "-Wl,--export=platform__on_text")
void platform__on_text(const char *bytes, u32 count) {
    app_input_event_push(&platform__.base.frame, App_Key_NIL, bytes, count);
}

META(link_flag = "-Wl,--export=platform__on_composition")
void platform__on_composition(const char *bytes, u32 count, u32 caret) {
    u32 kept_count = MIN(count, (u32)APP_COMPOSITION_TEXT_CAPACITY);
    while (kept_count < count && kept_count > 0 && ((u8)bytes[kept_count] & 0xc0) == 0x80) kept_count -= 1;
    App_Frame_Info *frame = &platform__.base.frame;
    memcpy(frame->composition_text, bytes, kept_count);
    frame->composition_text_count = (u16)kept_count;
    frame->composition_caret = (u16)MIN(caret, kept_count);
}

META(link_flag = "-Wl,--export=platform__keys_release")
void platform__keys_release(void) {
    memset(platform__.base.frame.key_down, 0, sizeof platform__.base.frame.key_down);
}

META(link_flag = "-Wl,--export=platform__window_focus_set")
void platform__window_focus_set(bool is_focused) {
    platform__.base.frame.window_is_focused = is_focused;
}

META(link_flag = "-Wl,--export=platform__on_key_up")
void platform__on_key_up(const char *bytes, u32 count) {
    App_Key key = app_key_from_js(bytes, count);
    platform__.base.frame.key_down[key] = false;
}

META(link_flag = "-Wl,--export=platform__on_mouse_move")
bool platform__on_mouse_move(f32 x, f32 y) {
    platform__.base.frame.mouse_position_read_without_redraw_on_move = (V2){ .x = x, .y = y };
    bool frame_is_needed = !base_platform_mouse_is_resting(&platform__.base);
    return frame_is_needed;
}

META(link_flag = "-Wl,--export=platform__on_mouse_down")
void platform__on_mouse_down(JS_Mouse_Button js_button) {
    App_Frame_Info *frame = &platform__.base.frame;
    App_Mouse_Button button = app_mouse_button_from_js(js_button);
    frame->mouse_clicked[button] = !frame->mouse_down[button];
    frame->mouse_down[button] = true;
}

META(link_flag = "-Wl,--export=platform__on_mouse_up")
void platform__on_mouse_up(JS_Mouse_Button js_button) {
    App_Mouse_Button button = app_mouse_button_from_js(js_button);
    platform__.base.frame.mouse_down[button] = false;
}

META(link_flag = "-Wl,--export=platform__on_second_finger")
void platform__on_second_finger(bool is_down, f32 x, f32 y) {
    platform__.base.frame.second_finger_is_down = is_down;
    platform__.base.frame.second_finger_position = (V2){ .x = x, .y = y };
}

META(link_flag = "-Wl,--export=platform__on_pinch")
void platform__on_pinch(f32 doublings) {
    platform__.base.frame.zoom_doublings += doublings;
}

META(link_flag = "-Wl,--export=platform__on_scroll")
void platform__on_scroll(f32 x, f32 y, bool zooms) {
    (void)x; // for now
    f32 steps = y / -120.f;
    if (zooms) platform__.base.frame.zoom_doublings += steps * APP_ZOOM_DOUBLINGS_PER_WHEEL_STEP;
    else platform__.base.frame.scroll += steps;
}

static struct {
    bool still_is_pending;
    Arena image_arena;
    size_t image_capacity;
    size_t still_capacity;
    Camera_Image image_to_show;
    Camera_Image image_as_cpu_readable_pixels;
    Camera_Image waiting_frame;
    bool frame_is_waiting;
    bool read_is_running;
    Camera_Image image_being_read;
    u64 index_at_start;
} platform__camera;

META(link_flag = "-Wl,--export=platform__camera_status_set")
void platform__camera_status_set(u32 status) {
    platform__.base.frame.camera_status = platform__.base.camera_is_turned_on ? (Camera_Status)status : Camera_Status_OFF;
    if ((Camera_Status)status != Camera_Status_RUNNING) platform__camera.still_is_pending = false;
    base_platform_request_frame(&platform__.base);
}

META(link_flag = "-Wl,--export=platform__camera_image_read_finished")
void platform__camera_image_read_finished(bool read_ok) {
    if (read_ok) platform__camera.image_as_cpu_readable_pixels = platform__camera.image_being_read;
    platform__camera.read_is_running = false;
}

META(link_flag = "-Wl,--export=platform__camera_buffer")
u8 *platform__camera_buffer(u32 width, u32 height, bool is_still) {
    Camera_Image *image = is_still ? &platform__.base.frame.camera_still : &platform__camera.image_as_cpu_readable_pixels;
    size_t *capacity = is_still ? &platform__camera.still_capacity : &platform__camera.image_capacity;
    size_t size = (size_t)width * height * 4;
    if (size > *capacity) {
        Arena arena = {0};
        arena_Need need = { &arena, size };
        bool memory_ok = arenas_grow(&need, 1);
        if (memory_ok) {
            Arena *old_arena = is_still ? &platform__.base.camera_still_arena : &platform__camera.image_arena;
            arena_free(old_arena);
            image->pixels = arena_make(&arena, size, u8);
            *old_arena = arena;
            *capacity = size;
        }
    }
    return size <= *capacity ? image->pixels : 0;
}

META(link_flag = "-Wl,--export=platform__camera_frame_arrived")
void platform__camera_frame_arrived(u32 width, u32 height, bool is_front_facing) {
    bool will_be_read = !platform__camera.read_is_running;
    if (will_be_read) (void)platform__camera_buffer(width, height, false);
    platform__camera.waiting_frame = (Camera_Image){ .width = width, .height = height, .is_front_facing = is_front_facing };
    platform__camera.frame_is_waiting = true;
}

META(link_flag = "-Wl,--export=platform__camera_written")
void platform__camera_written(u32 width, u32 height, bool is_still, bool is_front_facing) {
    size_t capacity = is_still ? platform__camera.still_capacity : platform__camera.image_capacity;
    bool has_memory = (size_t)width * height * 4 <= capacity;
    if (has_memory) {
        Camera_Image *image = is_still ? &platform__.base.frame.camera_still : &platform__camera.image_as_cpu_readable_pixels;
        image->is_front_facing = is_front_facing;
        image->width = width;
        image->height = height;
        image->stride = width * 4;
        image->index = is_still ? image->index + 1 : platform__camera.image_to_show.index + 1;
        if (!is_still) {
            platform__camera.image_to_show = *image;
            platform__.base.camera_image_as_cpu_readable_pixels_is_requested = false;
        }
    }
    if (is_still) {
        platform__camera.still_is_pending = false;
        platform__.base.camera_still_is_requested = false;
    }
}

static void platform__camera_update(Platform *platform) {
    void js_camera_start(void);
    void js_camera_still_take(void);
    void js_camera_stop(void);

    bool should_be_on = base_platform_camera_should_be_on(platform);
    bool starts = should_be_on && !platform->camera_is_turned_on;
    bool stops = !should_be_on && platform->camera_is_turned_on;
    platform->camera_is_turned_on = should_be_on;
    if (starts) {
        platform->frame.camera_status = Camera_Status_STARTING;
        platform__camera.index_at_start = platform__camera.image_to_show.index;
        js_camera_start();
    }
    if (stops) {
        js_camera_stop();
        platform->frame.camera_status = Camera_Status_OFF;
        platform__camera.still_is_pending = false;
        platform__camera.frame_is_waiting = false;
    }

    bool is_running = platform->frame.camera_status == Camera_Status_RUNNING;
    bool takes_still = is_running && platform->camera_still_is_requested && !platform__camera.still_is_pending;
    if (takes_still) {
        platform__camera.still_is_pending = true;
        js_camera_still_take();
    }

    bool has_image_to_show = is_running && platform__camera.image_to_show.index > platform__camera.index_at_start;
    bool has_image_as_cpu_readable_pixels = is_running && platform__camera.image_as_cpu_readable_pixels.index > platform__camera.index_at_start;
    platform->frame.camera_image_to_show = has_image_to_show ? platform__camera.image_to_show : (Camera_Image){0};
    platform->frame.camera_image_as_cpu_readable_pixels = has_image_as_cpu_readable_pixels ? platform__camera.image_as_cpu_readable_pixels : (Camera_Image){0};
}

META(link_flag = "-Wl,--export=platform__window_hidden_set")
void platform__window_hidden_set(bool is_hidden) {
    platform__.base.frame.window_is_hidden = is_hidden;
    platform__camera_update(&platform__.base);
}

META(link_flag = "-Wl,--export=platform__start")
void platform__start(void) {
    Platform *base = &platform__.base;
    static Arena persistent_arena;
    static Arena frame_arena;
    bool memory_ok = base_platform_memory_get(base, &persistent_arena, &frame_arena, 0);
    ensure(memory_ok);
    base->persistent_arena = &persistent_arena;
    base->frame_arena = &frame_arena;
    base__thread_memory_arena = &persistent_arena;
    base->window_name = BASE_APP_NAME;

    app_start(base);
    void js_window_title_set(const char *bytes, u32 count);
    js_window_title_set(base->window_name, (u32)cstring_length(base->window_name));
    base_platform_start_lanes(base);

    base->frame.dpi_scale = 1.f;
    base->frame.caret_blink_seconds = 0.53f;
    base->frame.double_click_seconds = 0.5f;
    base->frame.key_repeat_delay_seconds = 0.5f;
    base->frame.key_repeat_interval_seconds = 0.033f;
    gles3__init(base);
    base->gpu.window_buffer_count = 1;
}

META(link_flag = "-Wl,--export=platform__update_and_render")
f64 platform__update_and_render(f32 window_width, f32 window_height, f32 dpi_scale, f32 safe_area_inset_left, f32 safe_area_inset_top, f32 safe_area_inset_right, f32 safe_area_inset_bottom, u32 hover_is_supported, u32 main_pointer_is_finger, f32 page_zoom) {
    u64 camera_image_byte_count = 0;
    if (platform__.base.camera_is_turned_on) {
        Camera_Image images[] = { platform__camera.waiting_frame, platform__camera.image_to_show, platform__camera.image_as_cpu_readable_pixels };
        for (u32 i = 0; i < COUNT_OF(images); i += 1) camera_image_byte_count = MAX(camera_image_byte_count, (u64)images[i].width * images[i].height * 4);
    }
    (void)base_platform_memory_get(&platform__.base, platform__.base.persistent_arena, platform__.base.frame_arena, camera_image_byte_count);

    App_Frame_Info *frame = &platform__.base.frame;
    frame->hover_is_supported = hover_is_supported != 0;
    frame->main_pointer_is_finger = main_pointer_is_finger != 0;
    frame->page_zoom = page_zoom;
    frame->window_size = (V2){ .x = window_width, .y = window_height };
    frame->dpi_scale = dpi_scale > 0 ? dpi_scale : 1.f;
    frame->safe_area_inset_left = safe_area_inset_left;
    frame->safe_area_inset_top = safe_area_inset_top;
    frame->safe_area_inset_right = safe_area_inset_right;
    frame->safe_area_inset_bottom = safe_area_inset_bottom;
    atomic_store_u32(&platform__.base.frame_is_requested, 0);

    bool window_has_area = window_width > 0 && window_height > 0;
    if (window_has_area) {
        Scratch scratch = scratch_begin(platform__.base.frame_arena);
        gpu__begin_frame(&platform__.base);
        base_platform_begin_frame(&platform__.base);

        bool image_is_in_texture = platform__camera.image_to_show.texture != 0;
        bool image_was_lost = image_is_in_texture && frame->gpu_was_restored;
        if (image_was_lost) {
            platform__camera.image_to_show.texture = 0;
            platform__camera.index_at_start = platform__camera.image_to_show.index;
            image_is_in_texture = false;
        }
        bool needs_texture = platform__camera.frame_is_waiting || image_is_in_texture;
        if (needs_texture) {
            Camera_Image image = platform__camera.frame_is_waiting ? platform__camera.waiting_frame : platform__camera.image_to_show;
            GPU_Texture texture_description = {
                .key = 0x63616d6572610001ull,
                .width = image.width,
                .height = image.height,
                .format = GPU_Texture_Format_RGBA8,
            };
            image.texture = gpu_texture_id(&platform__.base, &texture_description);

            GPU_State *gpu = &platform__.base.gpu;
            bool texture_ok = false;
            u32 texture_slot = gpu__slot_from_id(&gpu->texture_cache, (u32)image.texture, &texture_ok);
            ensure(texture_ok);
            const GLES3_Texture *texture = &platform__.gles3.textures[texture_slot];
            bool write_ok = false;
            if (platform__camera.frame_is_waiting) {
                bool js_camera_frame_write_to_texture(GLuint texture);
                write_ok = js_camera_frame_write_to_texture(texture->texture);
                platform__camera.frame_is_waiting = false;
                image.index = platform__camera.image_to_show.index + 1;
            }
            if (write_ok || image_is_in_texture) platform__camera.image_to_show.texture = image.texture;
            if (write_ok) {
                gpu->textures[texture_slot].pixels_version = image.index;
                platform__camera.image_to_show = image;
                bool starts_read = platform__.base.camera_image_as_cpu_readable_pixels_is_requested && !platform__camera.read_is_running;
                starts_read = starts_read && (size_t)image.width * image.height * 4 <= platform__camera.image_capacity;
                if (starts_read) {
                    u8 *pixels = platform__camera.image_as_cpu_readable_pixels.pixels;
                    platform__camera.image_being_read = (Camera_Image){
                        .pixels = pixels,
                        .width = image.width,
                        .height = image.height,
                        .stride = image.width * 4,
                        .index = image.index,
                        .is_front_facing = image.is_front_facing,
                    };
                    platform__camera.read_is_running = true;
                    platform__.base.camera_image_as_cpu_readable_pixels_is_requested = false;
                    void js_camera_image_read_start(GLuint texture, u32 width, u32 height, u8 *pixels);
                    js_camera_image_read_start(texture->texture, image.width, image.height, pixels);
                }
            }
        }
        platform__camera_update(&platform__.base);

        app_update_and_render(&platform__.base);

        static u32 applied_page_background_color;
        static bool page_background_is_applied;
        u32 page_background_color = platform__.base.clear_color;
        bool page_background_changed = !page_background_is_applied || page_background_color != applied_page_background_color;
        if (page_background_changed) {
            void js_page_background_set(u32 color);
            js_page_background_set(page_background_color);
            applied_page_background_color = page_background_color;
            page_background_is_applied = true;
        }
        bool camera_needs_update = base_platform_camera_should_be_on(&platform__.base) != platform__.base.camera_is_turned_on;
        if (camera_needs_update) base_platform_request_frame(&platform__.base);

        void js_set_cursor_shape(u32 shape);
        js_set_cursor_shape((u32)platform__.base.cursor_shape);

        static App_Text_Input applied_text_input;
        App_Text_Input text_input = platform__.base.text_input;
        bool field_changed = text_input.field_id != applied_text_input.field_id;
        if (field_changed) {
            frame->composition_text_count = 0;
            frame->composition_caret = 0;
        }
        void js_text_input_set(bool is_active, bool field_changed, f32 left, f32 top, f32 right, f32 bottom, u32 flags);
        V4 caret = text_input.caret_rectangle;
        V4 applied_caret = applied_text_input.caret_rectangle;
        bool caret_moved = memcmp(&caret, &applied_caret, sizeof caret) != 0;
        bool text_input_changed = field_changed || caret_moved || text_input.flags != applied_text_input.flags;
        if (text_input_changed) js_text_input_set(text_input.field_id != 0, field_changed, caret.x, caret.y, caret.z, caret.w, (u32)text_input.flags);
        applied_text_input = text_input;

        (void)gpu__end_frame(&platform__.base);

        app_frame_info_reset_end_of_frame(frame);
        scratch_end(scratch);
    }

    f64 requested_timestamp = platform__.base.frame_requested_timestamp;
    f64 seconds_left = requested_timestamp - time_relative_timestamp();
    f64 milliseconds_until_requested_frame = requested_timestamp != 0.0 ? MAX(seconds_left, 0) * 1000.0 : -1;
    return milliseconds_until_requested_frame;
}

META(link_flag = "-Wl,--export=platform__presented_frame_count")
u32 platform__presented_frame_count(void) {
    return platform__.base.gpu.presented_frame_count;
}

META(link_flag = "-Wl,--export=platform__on_gpu_restored")
void platform__on_gpu_restored(void) {
    GLES3_GPU *gles3 = &platform__.gles3;
    memset(gles3->shaders, 0, gpu_shader_count * sizeof *gles3->shaders);
    memset(gles3->meshes, 0, ((1u << GPU_MAX_MESHES_EXPONENT) + 1) * sizeof *gles3->meshes);
    memset(gles3->textures, 0, ((1u << GPU_MAX_TEXTURES_EXPONENT) + 1) * sizeof *gles3->textures);
    gles3->enabled_vertex_attributes = 0;
    gpu__forget_lost_resources(&platform__.base);
    gles3__objects_make(&platform__.base);
}

static void program(void) {
    panic("stub, don't call");
}

enum { PLATFORM__CLIPBOARD_CAPACITY = 1 << 20 };
static char platform__clipboard[PLATFORM__CLIPBOARD_CAPACITY];
static u32 platform__clipboard_count;

META(link_flag = "-Wl,--export=platform__clipboard_buffer")
char *platform__clipboard_buffer(void) {
    return platform__clipboard;
}

META(link_flag = "-Wl,--export=platform__on_paste")
void platform__on_paste(u32 count) {
    platform__clipboard_count = MIN(count, (u32)PLATFORM__CLIPBOARD_CAPACITY);
    App_Frame_Info *frame = &platform__.base.frame;
    u32 event_count_before = frame->input_event_count;
    app_input_event_push(frame, 'V', 0, 0);
    bool is_pushed = frame->input_event_count > event_count_before;
    if (is_pushed) frame->input_events[event_count_before].modifiers = App_Modifier_CONTROL;
}

static void base_platform__wake(Platform *platform) {
    (void)platform;
    void js_frame_request(void);
    js_frame_request();
}

META(link_flag = "-Wl,--export=platform__on_clipboard_result")
void platform__on_clipboard_result(u32 result) {
    platform__.base.frame.clipboard_result = (Platform_Result)result;
}

META(link_flag = "-Wl,--export=platform__on_file_save_result")
void platform__on_file_save_result(u32 result) {
    platform__.base.frame.file_save_result = (Platform_Result)result;
}

static Platform_Result os_clipboard_set(OS_Clipboard_Content content) {
    switch (content.type) {
        case OS_Clipboard_Content_Type_TEXT_UTF8: {
            String text = content.bytes;
            u32 count = (u32)MIN(text.count, (u64)PLATFORM__CLIPBOARD_CAPACITY);
            while (count < text.count && count > 0 && ((u8)text.data[count] & 0xc0) == 0x80) count -= 1;
            memcpy(platform__clipboard, text.data, count);
            platform__clipboard_count = count;
            void js_clipboard_text_set(const char *bytes, u32 count);
            js_clipboard_text_set(text.data, (u32)text.count);
        } break;
        case OS_Clipboard_Content_Type_IMAGE_RGBA8: {
            assert(content.bytes.count == (u64)content.image_width * content.image_height * 4);
            void js_clipboard_image_set(const char *rgba, u32 width, u32 height);
            js_clipboard_image_set(content.bytes.data, content.image_width, content.image_height);
        } break;
        default: unreachable;
    }
    return Platform_Result_NONE;
}

static String os_clipboard_text(Arena *arena) {
    char *bytes = arena_make(arena, platform__clipboard_count + 1, char);
    memcpy(bytes, platform__clipboard, platform__clipboard_count);
    String text = { .data = bytes, .count = platform__clipboard_count };
    return text;
}

META(link_flag = "-Wl,--export=platform__preferences_set")
void platform__preferences_set(u32 preferences) {
    platform__.base.frame.preferences = (App_Preferences)preferences;
}

static bool platform_app_icon_rgba8(u32 size, u32 *pixels) {
    (void)size;
    (void)pixels;
    panic("TODO(felix): Read the app icon on WASM");
    return false;
}

static void platform_window_dark_set(Platform *platform, bool is_dark) {
    (void)platform;
    void js_window_dark_set(bool is_dark);
    js_window_dark_set(is_dark);
}
