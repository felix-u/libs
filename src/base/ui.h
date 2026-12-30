// https://github.com/felix-u 2026-12-30
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(UI_H)
#define UI_H


#if !defined(UI_MAX_BOX_SLOTS_EXPONENT)
    #define UI_MAX_BOX_SLOTS_EXPONENT 11
#endif

// includes null terminator
#if !defined(UI_MAX_HASH_STRING_SIZE)
    #define UI_MAX_HASH_STRING_SIZE 32
#endif

#if !defined(UI_MAX_BOXES_TO_REVEAL)
    #define UI_MAX_BOXES_TO_REVEAL 16
#endif
#if !defined(UI_MAX_COMPACTNESS_GROUPS)
    #define UI_MAX_COMPACTNESS_GROUPS 16
#endif
#if !defined(UI_MAX_SIZE_GROUPS)
    #define UI_MAX_SIZE_GROUPS 16
#endif

#if !defined(UI_DISPLAY_STRING_BUFFER_SIZE)
    #define UI_DISPLAY_STRING_BUFFER_SIZE 8192
#endif

#if !defined(UI_HASH_STRING_BUFFER_SIZE)
    #define UI_HASH_STRING_BUFFER_SIZE 2048
#endif

#if !defined(UI_MAX_STRING_LENGTH)
    #define UI_MAX_STRING_LENGTH 256
#endif

#if !defined(UI_TEXT_ELLIPSIS)
    #define UI_TEXT_ELLIPSIS "..."
#endif

#define UI_NEVER 3.4e38f

#define UI__GLUE_(a, b) a##b
#define UI__GLUE(a, b) UI__GLUE_(a, b)

#if !defined(UI_STATIC_ASSERT)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
        #define UI_STATIC_ASSERT(expression, message) _Static_assert(expression, message)
    #else
        #define UI_STATIC_ASSERT(expression, message) typedef char UI__GLUE(ui__static_assert_line_, __LINE__)[(expression) ? 1 : -1]
    #endif
#endif

typedef unsigned char ui_Axis;
enum {
    ui_X = 0,
    ui_Y = 1,
    ui_Axis_COUNT = 2,
};

typedef unsigned ui_Flags;
enum {
    ui_Flag_CHILD_AXIS_X                   = 0,
    ui_Flag_CHILD_AXIS_Y                   = 1 <<  0,
    ui_Flag_DRAW_BACKGROUND                = 1 <<  1,
    ui_Flag_DRAW_BORDER                    = 1 <<  2,
    ui_Flag_DRAW_TEXT                      = 1 <<  3,
    ui_Flag_WRAP_TEXT                      = 1 <<  4,
    ui_Flag_DRAW_SHADOW                    = 1 <<  5,
    ui_Flag_FLOATING                       = 1 <<  6,
    ui_Flag_HOVERABLE                      = 1 <<  7,
    ui_Flag_CLICKABLE                      = 1 <<  8,
    ui_Flag_CLIP_TO_PARENT                 = 1 <<  9,
    ui_Flag_SCROLL_X                       = 1 << 10,
    ui_Flag_SCROLL_Y                       = 1 << 11,
    ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING = 1 << 12,
    ui_Flag_FOCUSABLE                      = 1 << 13,
    ui_Flag_DISABLED_BUT_SWALLOWS_INPUT    = 1 << 14,
    ui_Flag_TRUNCATE_TEXT                  = 1 << 15,
    ui_Flag_DOUBLE_CLICKABLE               = 1 << 16,
    ui_Flag_MIN_SIZE_IGNORES_CHILDREN      = 1 << 17,
    ui_Flag_IGNORES_MOUSE                  = 1 << 18,

    ui_Flag_HOVERED                        = 1 << 19,
    ui_Flag_PRESSED_LEFT                   = 1 << 20,
    ui_Flag_PRESSED_RIGHT                  = 1 << 21,
    ui_Flag_CLICKED                        = 1 << 22,
    ui_Flag_HELD_LEFT                      = 1 << 23,
    ui_Flag_RELEASED_LEFT                  = 1 << 24,
    ui_Flag_FOCUSED                        = 1 << 25,
    ui_Flag_HELD_OVER                      = 1 << 26,
    ui_Flag_DOUBLE_CLICKED                 = 1 << 27,

    ui_Flag_KEEP_INSIDE_ROOT_X_WHEN_FLOATING = 1 << 28,
    ui_Flag_KEEPS_TAB_INSIDE               = 1 << 29,
    ui_Flag_KEEPS_FINGER                   = 1 << 30,
};

enum {
    UI_SIGNAL_FIRST_BIT = 19,
    UI_SIGNAL_COUNT = 9,
};
UI_STATIC_ASSERT((int)ui_Flag_HOVERED == 1 << UI_SIGNAL_FIRST_BIT && (int)ui_Flag_DOUBLE_CLICKED == 1 << (UI_SIGNAL_FIRST_BIT + UI_SIGNAL_COUNT - 1), "the signal flags must be the UI_SIGNAL_COUNT bits from UI_SIGNAL_FIRST_BIT");

#define UI_FLAG_ANY_VISIBLE (ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT | ui_Flag_DRAW_SHADOW)
#define UI_FLAG_ANY_INTERACTABLE (ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_FOCUSABLE)
#define UI_FLAG_PRESSED_OR_CLICKED (ui_Flag_PRESSED_LEFT | ui_Flag_CLICKED)
#define UI_FLAG_ANY_INTERACTION (ui_Flag_HOVERED | ui_Flag_PRESSED_LEFT | ui_Flag_CLICKED | ui_Flag_HELD_LEFT | ui_Flag_RELEASED_LEFT | ui_Flag_PRESSED_RIGHT | ui_Flag_HELD_OVER | ui_Flag_DOUBLE_CLICKED)

typedef struct {
    float position[ui_Axis_COUNT];
    float size[ui_Axis_COUNT];
} ui_Rectangle;

typedef unsigned char ui_Size_Kind;
enum {
    ui_Size_Kind_FIT = 0,
    ui_Size_Kind_FIXED,
    ui_Size_Kind_GROW,
    ui_Size_Kind_GROW_FROM_MINIMUM,
    ui_Size_Kind_PERCENT,
    ui_Size_Kind_SHRINK,

    ui_Size_Kind_COUNT,
};

typedef unsigned char ui_Align;
enum {
    ui_Align_START = 0,
    ui_Align_CENTER,
    ui_Align_END,
    ui_Align_BASELINE,

    ui_Align_COUNT,
};

typedef enum {
    ui_Side_LEFT   = ui_X,
    ui_Side_TOP    = ui_Y,
    ui_Side_RIGHT  = ui_Axis_COUNT + ui_X,
    ui_Side_BOTTOM = ui_Axis_COUNT + ui_Y,

    ui_Side_COUNT,
} ui_Side;

#define ui_side_end(axis) ((ui_Side)((int)ui_Axis_COUNT + (int)(axis)))
#define ui_side_start(axis) ((ui_Side)(axis))

typedef unsigned ui_Corner_Flags;
enum {
    ui_Corner_Flag_TOP_LEFT     = 1 << 0,
    ui_Corner_Flag_TOP_RIGHT    = 1 << 1,
    ui_Corner_Flag_BOTTOM_LEFT  = 1 << 2,
    ui_Corner_Flag_BOTTOM_RIGHT = 1 << 3,
};

typedef struct {
    float font_size;
    unsigned font_id;
    float font_weight;
    _Bool font_italic;
    unsigned text_flags;
    float padding[ui_Side_COUNT];
    float child_gap;
    ui_Align child_alignment[ui_Axis_COUNT];
    unsigned bg_color;
    unsigned fg_color;
    unsigned border_color;
    unsigned shadow_color;
    unsigned text_double_color;
    float border_width;
    float border_radius;
    ui_Corner_Flags square_corners;
    float shadow_offset[ui_Axis_COUNT];
    float shadow_blur_radius;
    float shadow_spread;
    float transparency;
} ui_Style;

typedef struct {
    float size[ui_Axis_COUNT];
    float ascent;
} ui_Text_Measurement;

typedef struct {
    ui_Size_Kind kind;
    float value;
    float min;
    float max;
} ui_Size;

typedef struct ui_Box ui_Box;
struct ui_Box {
    ui_Flags flags;
    const char *display_string;
    ui_Size size[ui_Axis_COUNT];
    ui_Style style;
    float float_offset_from_parent_top_left[ui_Axis_COUNT];
    float offset_from_layout[ui_Axis_COUNT];
    unsigned long long user_data;
    unsigned size_group[ui_Axis_COUNT];
    float shown_from;
    float shown_until;
    float stacks_from;
    _Bool size_starts_along_parent;
    _Bool stretches_children_when_stacked;
    float fills_from;
    float baseline_from_top;
    unsigned compactness_group;
    unsigned shared_hash;
    _Bool children_are_disabled;
    _Bool finger_slides_inside;
    _Bool compactness_is_forced;
    _Bool layout_is_part_of_content;
    _Bool takes_long_press;

    ui_Box *parent;
    ui_Box *previous_sibling;
    ui_Box *next_sibling;
    ui_Box *first_child;
    ui_Box *last_child;

    char hash_string[UI_MAX_HASH_STRING_SIZE];
    unsigned key_hash;
    float scroll_offset[ui_Axis_COUNT];
    float scroll_pull[ui_Axis_COUNT];
    float reveal_margin[ui_Axis_COUNT];
    double scrolled_at_seconds;
    float seconds_hovered;
    float compactness;
    float min_size[ui_Axis_COUNT];
    float content_min_size[ui_Axis_COUNT];
    _Bool min_size_is_from_children[ui_Axis_COUNT];
    float content_size[ui_Axis_COUNT];
    ui_Text_Measurement text_measurement;
    float text_width;
    float text_width_min;
    float text_wrap_width;
    int text_cut_length; // -1 when the whole text fits
    float text_position[ui_Axis_COUNT];
    ui_Rectangle rectangle;
    ui_Rectangle clip_rectangle;
    ui_Rectangle rounded_clip_rectangle;
    float rounded_clip_radius;
    ui_Corner_Flags rounded_clip_square_corners;

    unsigned long long frame_id;
};

#define UI_MAX_BOX_SLOTS (1 << UI_MAX_BOX_SLOTS_EXPONENT)
#define UI_MAX_KEYED_BOXES_EXPONENT (UI_MAX_BOX_SLOTS_EXPONENT - 1)
#define UI_MAX_KEYED_BOXES (1 << UI_MAX_KEYED_BOXES_EXPONENT)
enum { UI__KEYED_BOXES_MAX_LOAD_PERCENT = 70 };

typedef struct {
    int keyed_boxes;
    int unkeyed_boxes;
    int display_string_bytes;
} ui_Capacity;

typedef struct ui_State ui_State;

typedef enum {
    ui_Mouse_Button_LEFT,
    ui_Mouse_Button_MIDDLE,
    ui_Mouse_Button_RIGHT,
    ui_Mouse_Button_COUNT,
} ui_Mouse_Button;

typedef enum {
    ui_Key_SPACE = ' ', ui_Key_MINUS = '-', ui_Key_EQUALS = '=',
    ui_Key_0 = '0', ui_Key_1 = '1', ui_Key_2 = '2', ui_Key_3 = '3', ui_Key_4 = '4',
    ui_Key_5 = '5', ui_Key_6 = '6', ui_Key_7 = '7', ui_Key_8 = '8', ui_Key_9 = '9',
    ui_Key_A = 'A', ui_Key_B = 'B', ui_Key_C = 'C', ui_Key_D = 'D', ui_Key_E = 'E',
    ui_Key_F = 'F', ui_Key_G = 'G', ui_Key_H = 'H', ui_Key_I = 'I', ui_Key_J = 'J',
    ui_Key_K = 'K', ui_Key_L = 'L', ui_Key_M = 'M', ui_Key_N = 'N', ui_Key_O = 'O',
    ui_Key_P = 'P', ui_Key_Q = 'Q', ui_Key_R = 'R', ui_Key_S = 'S', ui_Key_T = 'T',
    ui_Key_U = 'U', ui_Key_V = 'V', ui_Key_W = 'W', ui_Key_X = 'X', ui_Key_Y = 'Y',
    ui_Key_Z = 'Z',

    ui_Key__ASCII_DELIMITER = 128,

    ui_Key_SHIFT,
    ui_Key_CONTROL,
    ui_Key_ALT,
    ui_Key_SUPER,
    ui_Key_RETURN,
    ui_Key_ESCAPE,
    ui_Key_TAB,
    ui_Key_LEFT,
    ui_Key_DOWN,
    ui_Key_UP,
    ui_Key_RIGHT,
    ui_Key_HOME,
    ui_Key_END,
    ui_Key_PAGE_UP,
    ui_Key_PAGE_DOWN,
    ui_Key_BACKSPACE,
    ui_Key_DELETE,
    ui_Key_INSERT,

    ui_Key_F1, ui_Key_F2, ui_Key_F3, ui_Key_F4, ui_Key_F5,
    ui_Key_F6, ui_Key_F7, ui_Key_F8, ui_Key_F9, ui_Key_F10,
    ui_Key_F11, ui_Key_F12, ui_Key_F13, ui_Key_F14, ui_Key_F15,
    ui_Key_F16, ui_Key_F17, ui_Key_F18, ui_Key_F19, ui_Key_F20,
    ui_Key_F21, ui_Key_F22, ui_Key_F23, ui_Key_F24,

    ui_Key_MAX_VALUE,
} ui_Key;

// NOTE(felix): Every length in ui.h is in points, and scale is the pixels per point.
struct ui_State {
    float scale;
    float window_size[ui_Axis_COUNT];
    float mouse_position_read_without_redraw_on_move[ui_Axis_COUNT];
    _Bool mouse_clicked[ui_Mouse_Button_COUNT];
    _Bool mouse_down[ui_Mouse_Button_COUNT];
    float scroll_offset[ui_Axis_COUNT];
    _Bool key_down[ui_Key_MAX_VALUE];
    _Bool key_pressed[ui_Key_MAX_VALUE];
    float seconds_since_last_frame;
    _Bool hover_is_supported;

    float double_click_seconds;
    float double_click_distance;

    void *user_data;

    _Bool interacted_this_frame;

    int keyed_box_count;
    int keyed_boxes_pushed_this_frame;
    int per_frame_unkeyed_boxes_index;
    ui_Box boxes[UI_MAX_BOX_SLOTS];
    unsigned short keyed_box_indices_used_then_free[UI_MAX_KEYED_BOXES];
    unsigned short keyed_box_index_from_hash_slot[UI_MAX_KEYED_BOXES];

    ui_Box *root;
    ui_Box *current_parent;
    ui_Box *box_under_mouse;
    union { // in the order of the signal flags
        struct {
            ui_Box *hovered_box;
            ui_Box *pressed_box;
            ui_Box *right_pressed_box;
            ui_Box *clicked_box;
            ui_Box *held_box;
            ui_Box *released_box;
            ui_Box *focused_box;
            ui_Box *held_over_box;
            ui_Box *double_clicked_box;
        };
        ui_Box *signal_boxes[UI_SIGNAL_COUNT];
    };
    _Bool released_box_was_cancelled;
    double seconds;
    ui_Box *box_resting_under_mouse;
    ui_Box *last_clicked_box;
    double last_click_seconds;
    float last_click_position[ui_Axis_COUNT];
    ui_Box *shown_press_box;
    double shown_press_until_seconds;
    double held_over_since_seconds;
    double frame_requested_seconds;
    _Bool mouse_position_is_read;
    ui_Box *top_box_under_mouse;
    unsigned long long layout_hash;
    _Bool reveals_focused_box;
    ui_Box *boxes_to_reveal[UI_MAX_BOXES_TO_REVEAL];
    int box_to_reveal_count;
    int tab_start_draw_index;
    float room_around_root[ui_Side_COUNT];
    _Bool new_boxes_are_disabled;
    _Bool uses_size_groups;
    float size_group_sizes[UI_MAX_SIZE_GROUPS];
    float mouse_position_at_press[ui_Axis_COUNT];
    ui_Box *long_press_box_under_finger;
    ui_Box *long_pressed_box;
    ui_Box *long_held_box;
    ui_Box *long_released_box;
    double finger_landed_seconds;
    ui_Box *finger_scroll_box;
    _Bool finger_press_waits;
    _Bool finger_scrolls;
    _Bool finger_scrolled_since_landing;
    _Bool finger_landed_on_clickable_box;
    _Bool finger_scroll_glides;
    float finger_position[ui_Axis_COUNT];
    float finger_scroll_velocity[ui_Axis_COUNT];
    _Bool finger_scroll_springs_back;
    int draw_order_count;
    ui_Box *draw_order[UI_MAX_BOX_SLOTS];

    int display_string_used;
    char display_string_buffer[UI_DISPLAY_STRING_BUFFER_SIZE];
    int hash_string_used;
    char hash_string_buffer[UI_HASH_STRING_BUFFER_SIZE];
    char format_buffer[UI_MAX_STRING_LENGTH];
    char hash_buffer[UI_MAX_STRING_LENGTH];

    unsigned long long frame_id;
};


#if !defined(UI_FUNCTION)
    #define UI_FUNCTION
#endif

#if !defined(ui_va_list)
    #include <stdarg.h>
    #define ui_va_list va_list
    #define ui_va_start va_start
    #define ui_va_end va_end
#endif

UI_FUNCTION void     ui_begin(ui_State *ui);
UI_FUNCTION ui_Capacity ui_capacity_left(ui_State *ui);
UI_FUNCTION ui_Capacity ui_capacity_used(ui_State *ui);
UI_FUNCTION void     ui_create(ui_State *ui);
UI_FUNCTION void     ui_end(ui_State *ui);
UI_FUNCTION _Bool    ui_is_shown(const ui_Box *box);
UI_FUNCTION const float *ui_mouse_position(ui_State *ui);
UI_FUNCTION void     ui_move_to_end(ui_Box *box);
UI_FUNCTION ui_Box  *ui_push(ui_State *ui, ui_Flags flags, const char *format, ...);
UI_FUNCTION ui_Box  *ui_push_styled(ui_State *ui, ui_Flags flags, const ui_Style *, const char *format, ...);
UI_FUNCTION ui_Box  *ui_pushv(ui_State *ui, ui_Flags flags, ui_Box *box_last_frame, const char *format, ui_va_list arguments);
UI_FUNCTION void     ui_request_frame(ui_State *ui, double seconds_from_now);
UI_FUNCTION ui_Rectangle ui_rest_rectangle_after_drawing(ui_State *ui);
UI_FUNCTION void     ui_reveal(ui_State *ui, ui_Box *box);
UI_FUNCTION int      ui_set_disabled(ui_State *ui, int disabled);
UI_FUNCTION ui_Box  *ui_set_parent(ui_State *ui, ui_Box *parent);
UI_FUNCTION void     ui_show_press(ui_State *ui, ui_Box *box);
UI_FUNCTION ui_Box  *ui_spacer(ui_State *ui);

#define UI__NAME_ON_LINE(name) UI__GLUE(name, __LINE__)

#define UI_DISABLED_IF(ui, condition) \
    for (int UI__NAME_ON_LINE(ui__previous_disabled) = ui_set_disabled((ui), (ui)->new_boxes_are_disabled || (condition)); \
         UI__NAME_ON_LINE(ui__previous_disabled) != -1; \
         ui_set_disabled((ui), UI__NAME_ON_LINE(ui__previous_disabled)), UI__NAME_ON_LINE(ui__previous_disabled) = -1)

#define UI_PARENT(ui, parent) \
    for (ui_Box *UI__NAME_ON_LINE(ui__previous_parent) = ui_set_parent((ui), (parent)); \
         UI__NAME_ON_LINE(ui__previous_parent) != 0; \
         ui_set_parent((ui), UI__NAME_ON_LINE(ui__previous_parent)), UI__NAME_ON_LINE(ui__previous_parent) = 0)


#endif // UI_H


#if defined(UI_IMPLEMENTATION)


#if !defined(UI_ASSERT)
    #include <assert.h>
    #define UI_ASSERT assert
#endif

#if !defined(UI_ASSERT_WITH_MESSAGE)
    #define UI_ASSERT_WITH_MESSAGE(expression, ...) UI_ASSERT(expression)
#endif

#if !defined(UI_MEASURE_TEXT)
    #error "define `ui_Text_Measurement UI_MEASURE_TEXT(ui_State *ui, const char *string, ui_Style style, float wrap_width)` to return the size of the text; wrap_width 0 means one line"
#endif

#if !defined(UI_VSNPRINTF)
    #include <stdio.h>
    #define UI_VSNPRINTF vsnprintf
#endif

#if !defined(ui_size_t)
    #include <stddef.h>
    #define ui_size_t size_t
#endif

static inline void *ui__memset(void *destination_, int byte_, ui_size_t count) {
    UI_ASSERT(byte_ < 256);
    char byte = (char)byte_;
    char *destination = destination_;
    for (ui_size_t i = 0; i < count; i += 1) destination[i] = byte;
    return destination;
}

UI_FUNCTION void ui_create(ui_State *ui) {
    ui__memset(ui, 0, sizeof *ui);
    ui->tab_start_draw_index = -1;
    ui->double_click_seconds = 0.5f;
    ui->double_click_distance = 4.f;
    ui->hover_is_supported = 1;
}

#define UI__MAX(a, b) ((a) > (b) ? (a) : (b))
#define UI__MIN(a, b) ((a) < (b) ? (a) : (b))
#define UI__NO_LIMIT UI_NEVER

UI_FUNCTION _Bool ui_is_shown(const ui_Box *box) {
    float compactness = box->parent != 0 ? box->parent->compactness : 0;
    _Bool has_end = box->shown_until > 0;
    _Bool has_ended = has_end && compactness >= box->shown_until;
    return compactness >= box->shown_from && !has_ended;
}

static ui_Axis ui__child_axis(const ui_Box *box) {
    _Bool is_column = !!(box->flags & ui_Flag_CHILD_AXIS_Y);
    _Bool stacks = box->stacks_from > 0 && box->compactness >= box->stacks_from;
    return is_column || stacks ? ui_Y : ui_X;
}

static ui_Size ui__size(const ui_Box *box, ui_Axis axis) {
    ui_Axis axis_of_size = axis;
    _Bool axes_are_swapped = box->size_starts_along_parent && box->parent != 0 && ui__child_axis(box->parent) == ui_Y;
    if (axes_are_swapped) axis_of_size = axis == ui_X ? ui_Y : ui_X;
    ui_Size size = box->size[axis_of_size];
    _Bool may_fill = box->fills_from > 0 && box->parent != 0;
    _Bool fills = may_fill && box->parent->compactness >= box->fills_from && ui__child_axis(box->parent) == axis;
    _Bool may_be_stretched = axis == ui_X && box->parent != 0 && box->parent->stretches_children_when_stacked;
    _Bool is_stretched = may_be_stretched && box->parent->stacks_from > 0 && box->parent->compactness >= box->parent->stacks_from;
    if (fills || is_stretched) size = (ui_Size){ .kind = ui_Size_Kind_GROW_FROM_MINIMUM };
    return size;
}

static ui_Box *ui__first_shown(ui_Box *box) {
    int box_number = 0;
    while (box != 0 && !ui_is_shown(box) && box_number < UI_MAX_BOX_SLOTS) {
        box_number += 1;
        box = box->next_sibling;
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);
    return box;
}

static _Bool ui__takes_space(const ui_Box *box) {
    return !(box->flags & ui_Flag_FLOATING) && ui_is_shown(box);
}

static float ui__size_clamped(ui_Size size, float value) {
    float clamped = UI__MAX(value, size.min);
    _Bool has_max = size.max > 0;
    if (has_max) clamped = UI__MIN(clamped, size.max);
    return clamped;
}

static float ui__children_total_size(ui_Box *box, ui_Axis axis) {
    float total_size = 0;
    int child_count = 0;
    int child_number = 0;
    for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
        child_number += 1;
        if (ui__takes_space(child)) {
            total_size += child->rectangle.size[axis];
            child_count += 1;
        }
    }
    UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);
    if (child_count > 1) total_size += box->style.child_gap * (float)(child_count - 1);
    return total_size;
}

static float ui__children_largest_size(ui_Box *box, ui_Axis axis) {
    float largest_size = 0;
    int child_number = 0;
    for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
        child_number += 1;
        if (ui__takes_space(child)) largest_size = UI__MAX(largest_size, child->rectangle.size[axis]);
    }
    UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);
    return largest_size;
}

static _Bool ui__scrolls_on_axis(ui_Box *box, ui_Axis axis) {
    ui_Flags scroll_flag = axis == ui_X ? ui_Flag_SCROLL_X : ui_Flag_SCROLL_Y;
    return !!(box->flags & scroll_flag);
}

static float ui__padding_on_both_sides(ui_Style style, ui_Axis axis) {
    return style.padding[ui_side_start(axis)] + style.padding[ui_side_end(axis)];
}

static const float ui__alignment_fractions[ui_Align_COUNT] = {
    [ui_Align_START]    = 0,
    [ui_Align_CENTER]   = 0.5f,
    [ui_Align_END]      = 1.f,
    [ui_Align_BASELINE] = 0,
};

static float ui__text_offset(ui_Box *box, ui_Axis axis) {
    float inner_size = box->rectangle.size[axis] - ui__padding_on_both_sides(box->style, axis);
    float free_space = inner_size - box->text_measurement.size[axis];
    return box->style.padding[ui_side_start(axis)] + free_space * ui__alignment_fractions[box->style.child_alignment[axis]];
}

static _Bool ui__has_text(ui_Box *box) {
    _Bool text_is_empty = box->display_string == 0 || box->display_string[0] == 0;
    _Bool children_replace_text = text_is_empty && box->first_child != 0;
    return (box->flags & ui_Flag_DRAW_TEXT) && !children_replace_text;
}

static float ui__baseline_from_top(ui_Box *box) {
    float baseline = 0;
    _Bool descending = 1;
    for (int depth = 0; descending && depth < UI_MAX_BOX_SLOTS; depth += 1) {
        ui_Box *first_child = box->first_child;
        int child_number = 0;
        while (first_child != 0 && !ui__takes_space(first_child) && child_number < UI_MAX_BOX_SLOTS) {
            child_number += 1;
            first_child = first_child->next_sibling;
        }
        UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);

        _Bool has_text = ui__has_text(box);
        _Bool is_given = box->baseline_from_top > 0;
        descending = !is_given && !has_text && first_child != 0;
        if (is_given) baseline += box->baseline_from_top;
        else if (has_text) baseline += ui__text_offset(box, ui_Y) + box->text_measurement.ascent;
        else if (!descending) baseline += box->rectangle.size[ui_Y];
        else {
            float inner_height = box->rectangle.size[ui_Y] - ui__padding_on_both_sides(box->style, ui_Y);
            _Bool children_stack_down = ui__child_axis(box) == ui_Y;
            float space_around_children = inner_height - (children_stack_down ? ui__children_total_size(box, ui_Y) : first_child->rectangle.size[ui_Y]);
            baseline += box->style.padding[ui_Side_TOP] + UI__MAX(space_around_children, 0) * ui__alignment_fractions[box->style.child_alignment[ui_Y]];
            box = first_child;
        }
    }
    UI_ASSERT(!descending);
    return baseline;
}

static float ui__children_largest_baseline(ui_Box *box) {
    float largest_baseline = 0;
    int child_number = 0;
    for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
        child_number += 1;
        if (ui__takes_space(child)) {
            float baseline = ui__baseline_from_top(child);
            largest_baseline = UI__MAX(largest_baseline, baseline);
        }
    }
    UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);
    return largest_baseline;
}

// NOTE(felix): Axis sizes depend only on sizes on that axis, except that wrapped text needs final width to measure height. So ui_end fits and distributes X before Y.
static void ui__layout_fit(ui_State *ui, ui_Axis axis) {
    ui_Box *box = ui->root;
    ui_Box *box_first_child = ui__first_shown(box->first_child);
    int descendant_number = 0;
    while (box_first_child != 0 && descendant_number < UI_MAX_BOX_SLOTS) {
        descendant_number += 1;
        box = box_first_child;
        box_first_child = ui__first_shown(box->first_child);
    }
    UI_ASSERT(descendant_number < UI_MAX_BOX_SLOTS);

    int box_number = 0;
    while (box != 0 && box_number < UI_MAX_BOX_SLOTS) {
        box_number += 1;
        float content_size = 0;
        float content_min_size = 0;
        _Bool ignores_children = 0;
        _Bool has_text = ui__has_text(box);
        _Bool wraps_text = has_text && (box->flags & ui_Flag_WRAP_TEXT);
        if (has_text && axis == ui_X) {
            _Bool is_measured = box->text_width >= 0;
            if (!is_measured) {
                ui_Text_Measurement unwrapped = UI_MEASURE_TEXT(ui, box->display_string, box->style, 0);
                box->text_width = unwrapped.size[ui_X];
                box->text_width_min = unwrapped.size[ui_X];
                if (wraps_text) {
                    ui_Text_Measurement one_word_per_line = UI_MEASURE_TEXT(ui, box->display_string, box->style, 1.f);
                    box->text_width_min = one_word_per_line.size[ui_X];
                }
                if (box->flags & ui_Flag_TRUNCATE_TEXT) {
                    ui_Text_Measurement dots = UI_MEASURE_TEXT(ui, UI_TEXT_ELLIPSIS, box->style, 0);
                    box->text_width_min = dots.size[ui_X];
                }
            }
            content_size = box->text_width;
            content_min_size = box->text_width_min;
        } else if (has_text) {
            float inner_width = box->rectangle.size[ui_X] - ui__padding_on_both_sides(box->style, ui_X);
            box->text_wrap_width = wraps_text ? UI__MAX(inner_width, 1.f) : 0;
            box->text_measurement = UI_MEASURE_TEXT(ui, box->display_string, box->style, box->text_wrap_width);

            box->text_cut_length = -1;
            float available_width = box->rectangle.size[ui_X] - ui__padding_on_both_sides(box->style, ui_X);
            _Bool cuts_text = (box->flags & ui_Flag_TRUNCATE_TEXT) && !wraps_text && box->text_measurement.size[ui_X] > available_width + 0.5f;
            if (cuts_text) {
                int text_length = 0;
                while (text_length < (int)(sizeof ui->display_string_buffer) && box->display_string[text_length] != 0) text_length += 1;
                box->text_measurement = UI_MEASURE_TEXT(ui, UI_TEXT_ELLIPSIS, box->style, 0);
                enum { HALVED_COUNT_MAX = 32 };
                int fitting_length = 0;
                int too_long_length = text_length;
                for (int halved_count = 0; halved_count < HALVED_COUNT_MAX && too_long_length - fitting_length > 1; halved_count += 1) {
                    int middle = (fitting_length + too_long_length) / 2;
                    UI_ASSERT(middle + 4 <= (int)(sizeof ui->format_buffer));
                    for (int i = 0; i < middle; i += 1) ui->format_buffer[i] = box->display_string[i];
                    ui->format_buffer[middle] = ui->format_buffer[middle + 1] = ui->format_buffer[middle + 2] = '.';
                    ui->format_buffer[middle + 3] = 0;
                    ui_Text_Measurement candidate = UI_MEASURE_TEXT(ui, ui->format_buffer, box->style, 0);
                    _Bool fits = candidate.size[ui_X] <= available_width;
                    if (fits) {
                        fitting_length = middle;
                        box->text_measurement = candidate;
                    } else too_long_length = middle;
                }
                box->text_cut_length = fitting_length;
            }
            content_size = box->text_measurement.size[ui_Y];
            content_min_size = box->text_measurement.size[ui_Y];
        } else {
            _Bool along_child_axis = ui__child_axis(box) == axis;
            content_size = along_child_axis ? ui__children_total_size(box, axis) : ui__children_largest_size(box, axis);

            int child_count = 0;
            int child_number = 0;
            for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                child_number += 1;
                if (ui__takes_space(child)) {
                    if (along_child_axis) content_min_size += child->min_size[axis];
                    else content_min_size = UI__MAX(content_min_size, child->min_size[axis]);
                    child_count += 1;
                }
            }
            UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);
            if (along_child_axis && child_count > 1) content_min_size += box->style.child_gap * (float)(child_count - 1);

            _Bool aligns_baselines = axis == ui_Y && !along_child_axis && box->style.child_alignment[ui_Y] == ui_Align_BASELINE;
            if (aligns_baselines) {
                float largest_size_below_baseline = 0;
                int baseline_child_number = 0;
                for (ui_Box *child = box->first_child; child != 0 && baseline_child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                    baseline_child_number += 1;
                    if (ui__takes_space(child)) {
                        float size_below_baseline = child->rectangle.size[ui_Y] - ui__baseline_from_top(child);
                        largest_size_below_baseline = UI__MAX(largest_size_below_baseline, size_below_baseline);
                    }
                }
                UI_ASSERT(baseline_child_number < UI_MAX_BOX_SLOTS);
                float largest_baseline = ui__children_largest_baseline(box);
                box->baseline_from_top = box->style.padding[ui_Side_TOP] + largest_baseline;
                content_size = largest_baseline + largest_size_below_baseline;
                content_min_size = UI__MAX(content_min_size, content_size);
            }

            ignores_children = ui__scrolls_on_axis(box, axis) || !!(box->flags & ui_Flag_MIN_SIZE_IGNORES_CHILDREN);
            box->content_min_size[axis] = content_min_size;
            if (ignores_children) content_min_size = 0;
        }

        float padding = ui__padding_on_both_sides(box->style, axis);
        float fitted_size = content_size + padding;
        ui_Size size = ui__size(box, axis);
        float min_size = ui__size_clamped(size, content_min_size + padding);
        if (size.kind == ui_Size_Kind_FIXED) fitted_size = min_size = size.value;
        if (size.kind == ui_Size_Kind_SHRINK) {
            fitted_size = size.value;
            min_size = size.min;
        }
        if (size.kind == ui_Size_Kind_PERCENT) fitted_size = 0;
        box->rectangle.size[axis] = ui__size_clamped(size, fitted_size);
        box->min_size[axis] = min_size;

        unsigned group = box->size_group[axis];
        if (group != 0) {
            UI_ASSERT(group < UI_MAX_SIZE_GROUPS);
            float *group_size = &ui->size_group_sizes[group];
            *group_size = UI__MAX(*group_size, box->rectangle.size[axis]);
            box->rectangle.size[axis] = *group_size;
            box->min_size[axis] = UI__MAX(box->min_size[axis], *group_size);
            ui->uses_size_groups = 1;
        }

        float min_size_over_children = box->min_size[axis] - (content_min_size + padding);
        _Bool min_size_matches_children = -0.01f < min_size_over_children && min_size_over_children < 0.01f;
        _Bool depends_on_children = !has_text && !ignores_children && size.kind != ui_Size_Kind_FIXED && size.kind != ui_Size_Kind_SHRINK;
        box->min_size_is_from_children[axis] = depends_on_children && min_size_matches_children;

        ui_Box *next = 0;
        if (box != ui->root) {
            next = ui__first_shown(box->next_sibling);
            ui_Box *next_first_child = next != 0 ? ui__first_shown(next->first_child) : 0;
            int next_descendant_number = 0;
            while (next_first_child != 0 && next_descendant_number < UI_MAX_BOX_SLOTS) {
                next_descendant_number += 1;
                next = next_first_child;
                next_first_child = ui__first_shown(next->first_child);
            }
            UI_ASSERT(next_descendant_number < UI_MAX_BOX_SLOTS);
            if (next == 0) next = box->parent;
        }
        box = next;
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);
}

static float ui__room_to_change_size(ui_Box *child, ui_Axis axis, float direction) {
    float current_size = child->rectangle.size[axis];
    float room = 0;
    ui_Size size = ui__size(child, axis);
    _Bool grows = size.kind == ui_Size_Kind_GROW || size.kind == ui_Size_Kind_GROW_FROM_MINIMUM;
    if (direction > 0 && grows) room = size.max > 0 ? size.max - current_size : UI__NO_LIMIT;
    _Bool can_shrink = size.kind == ui_Size_Kind_FIT || size.kind == ui_Size_Kind_SHRINK || grows;
    if (direction < 0 && can_shrink) room = current_size - child->min_size[axis];
    if (!ui__takes_space(child)) room = 0;
    return UI__MAX(room, 0);
}

static ui_Box *ui__box_next(ui_Box *box, const ui_Box *root, _Bool enters_children) {
    ui_Box *next = enters_children ? box->first_child : 0;
    int ancestor_number = 0;
    while (next == 0 && box != root && ancestor_number < UI_MAX_BOX_SLOTS) {
        ancestor_number += 1;
        next = box->next_sibling;
        box = box->parent;
    }
    UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
    return next;
}

static ui_Rectangle ui__rectangle_intersection(ui_Rectangle a, ui_Rectangle b) {
    ui_Rectangle intersection = {0};
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        float start = UI__MAX(a.position[axis], b.position[axis]);
        intersection.position[axis] = start;
        float end = UI__MIN(a.position[axis] + a.size[axis], b.position[axis] + b.size[axis]);
        intersection.size[axis] = UI__MAX(end - start, 0);
    }
    return intersection;
}

static ui_Rectangle ui__inside_border(ui_Box *box) {
    float border_width = (box->flags & ui_Flag_DRAW_BORDER) ? box->style.border_width : 0;
    ui_Rectangle inside = box->rectangle;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        inside.position[axis] += border_width;
        inside.size[axis] = UI__MAX(inside.size[axis] - 2.f * border_width, 0);
    }
    return inside;
}

static void ui__clip_from_parent(ui_State *ui, ui_Box *child) {
    ui_Box *box = child->parent;
    ui_Rectangle inside_border = ui__inside_border(box);
    ui_Rectangle clip_for_children = box->clip_rectangle;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        ui_Rectangle scroll_clip = clip_for_children;
        if (ui__scrolls_on_axis(box, axis)) {
            scroll_clip.position[axis] = inside_border.position[axis];
            scroll_clip.size[axis] = inside_border.size[axis];
        }
        clip_for_children = ui__rectangle_intersection(clip_for_children, scroll_clip);
    }

    _Bool clips_only_to_root = (child->flags & ui_Flag_FLOATING) && !(child->flags & ui_Flag_CLIP_TO_PARENT);
    child->clip_rectangle = clips_only_to_root ? ui->root->clip_rectangle : clip_for_children;
    child->rounded_clip_rectangle = box->rounded_clip_rectangle;
    child->rounded_clip_radius = clips_only_to_root ? 0 : box->rounded_clip_radius;
    child->rounded_clip_square_corners = clips_only_to_root ? 0 : box->rounded_clip_square_corners;
    if (child->flags & ui_Flag_CLIP_TO_PARENT) {
        ui_Box *visible_ancestor = box;
        int ancestor_number = 0;
        while (visible_ancestor->parent != 0 && !(visible_ancestor->flags & (UI_FLAG_ANY_VISIBLE | ui_Flag_FLOATING)) && ancestor_number < UI_MAX_BOX_SLOTS) {
            ancestor_number += 1;
            visible_ancestor = visible_ancestor->parent;
        }
        UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
        ui_Rectangle inside_visible_ancestor = ui__inside_border(visible_ancestor);
        child->clip_rectangle = ui__rectangle_intersection(child->clip_rectangle, inside_visible_ancestor);

        float drawn_border_width = (visible_ancestor->flags & ui_Flag_DRAW_BORDER) ? visible_ancestor->style.border_width : 0;
        float inner_radius = visible_ancestor->style.border_radius - drawn_border_width;
        if (inner_radius > 0) {
            child->rounded_clip_rectangle = inside_visible_ancestor;
            child->rounded_clip_radius = inner_radius;
            child->rounded_clip_square_corners = visible_ancestor->style.square_corners;
        }
    }
}

static void ui__layout_position(ui_State *ui) {
    int box_number = 0;
    for (ui_Box *box = ui->root; box != 0 && box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, ui->root, ui_is_shown(box))) {
        box_number += 1;
        float inner_position[ui_Axis_COUNT] = {0};
        float inner_size[ui_Axis_COUNT] = {0};
        float alignment_fraction[ui_Axis_COUNT] = {0};
        ui_Axis child_axis = ui__child_axis(box);
        float drawn_scroll_offset[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            inner_position[axis] = box->rectangle.position[axis] + box->style.padding[ui_side_start(axis)];
            inner_size[axis] = box->rectangle.size[axis] - ui__padding_on_both_sides(box->style, axis);
            alignment_fraction[axis] = ui__alignment_fractions[box->style.child_alignment[axis]];
            if (box->flags & ui_Flag_DRAW_TEXT) box->text_position[axis] = box->rectangle.position[axis] + ui__text_offset(box, axis);

            _Bool scrolls = ui__scrolls_on_axis(box, axis);
            float content_size = axis == child_axis ? ui__children_total_size(box, axis) : ui__children_largest_size(box, axis);
            box->content_size[axis] = content_size;
            float max_scroll_offset = scrolls ? UI__MAX(content_size - inner_size[axis], 0) : 0;
            box->scroll_offset[axis] = UI__MIN(UI__MAX(box->scroll_offset[axis], 0), max_scroll_offset);
            float pull = box->scroll_pull[axis];
            float pull_absolute = UI__MAX(pull, -pull);
            static const float moved_per_pull = 0.55f;
            float resistance = 1.f + moved_per_pull * pull_absolute / UI__MAX(inner_size[axis], 1.f);
            drawn_scroll_offset[axis] = box->scroll_offset[axis] + moved_per_pull * pull / resistance;
        }

        ui_Axis cross_axis = child_axis == ui_X ? ui_Y : ui_X;
        _Bool aligns_baselines = cross_axis == ui_Y && box->style.child_alignment[ui_Y] == ui_Align_BASELINE;
        float largest_baseline = aligns_baselines ? ui__children_largest_baseline(box) : 0;

        float free_space = inner_size[child_axis] - ui__children_total_size(box, child_axis);
        if (ui__scrolls_on_axis(box, child_axis)) free_space = UI__MAX(free_space, 0);
        float cursor = inner_position[child_axis] + free_space * alignment_fraction[child_axis] - drawn_scroll_offset[child_axis];
        int child_number = 0;
        for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
            child_number += 1;
            if (child->style.fg_color == 0) child->style.fg_color = box->style.fg_color;
            if (child->style.text_double_color == 0) child->style.text_double_color = box->style.text_double_color;
            if (child->flags & ui_Flag_FLOATING) {
                ui_Rectangle root = ui->root->rectangle;
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                    float position = box->rectangle.position[axis] + child->float_offset_from_parent_top_left[axis];
                    _Bool is_kept_inside_x = axis == ui_X && (child->flags & ui_Flag_KEEP_INSIDE_ROOT_X_WHEN_FLOATING);
                    if (is_kept_inside_x || (child->flags & ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING)) {
                        float largest_position_inside_root = root.position[axis] + root.size[axis] - child->rectangle.size[axis];
                        position = UI__MAX(UI__MIN(position, largest_position_inside_root), root.position[axis]);
                    }
                    child->rectangle.position[axis] = position;
                }
            } else {
                child->rectangle.position[child_axis] = cursor;
                if (ui_is_shown(child)) cursor += child->rectangle.size[child_axis] + box->style.child_gap;

                float cross_free_space = inner_size[cross_axis] - child->rectangle.size[cross_axis];
                if (ui__scrolls_on_axis(box, cross_axis)) cross_free_space = UI__MAX(cross_free_space, 0);
                float cross_offset = cross_free_space * alignment_fraction[cross_axis];
                if (aligns_baselines) cross_offset = largest_baseline - ui__baseline_from_top(child);
                child->rectangle.position[cross_axis] = inner_position[cross_axis] + cross_offset - drawn_scroll_offset[cross_axis];
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) child->rectangle.position[axis] += child->offset_from_layout[axis];
            }

            ui__clip_from_parent(ui, child);
        }
        UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);
}

static void ui__append_to_draw_order(ui_State *ui, ui_Box *root) {
    ui_Box *box = root;
    int box_number = 0;
    while (box != 0 && box_number < UI_MAX_BOX_SLOTS) {
        box_number += 1;
        _Bool is_other_layer = box != root && (box->flags & ui_Flag_FLOATING);
        _Bool is_skipped = is_other_layer || !ui_is_shown(box);
        if (!is_skipped) {
            UI_ASSERT(ui->draw_order_count < UI_MAX_BOX_SLOTS);
            ui->draw_order[ui->draw_order_count] = box;
            ui->draw_order_count += 1;
        }
        box = ui__box_next(box, root, !is_skipped);
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);
}

static void ui__append_floating_to_draw_order(ui_State *ui, ui_Box *root) {
    ui_Box *box = ui__box_next(root, root, 1);
    int box_number = 0;
    while (box != 0 && box_number < UI_MAX_BOX_SLOTS) {
        box_number += 1;
        _Bool is_shown = ui_is_shown(box);
        _Bool is_floating = !!(box->flags & ui_Flag_FLOATING);
        _Bool is_root_overlay = box->parent == ui->root && is_floating;
        if (is_floating && is_shown && !is_root_overlay) ui__append_to_draw_order(ui, box);
        box = ui__box_next(box, root, is_shown && !is_root_overlay);
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);
}

static _Bool ui__rounded_rectangle_contains(ui_Rectangle rectangle, float radius, ui_Corner_Flags square_corners, const float point[ui_Axis_COUNT]) {
    _Bool is_right_half = point[ui_X] > rectangle.position[ui_X] + 0.5f * rectangle.size[ui_X];
    _Bool is_bottom_half = point[ui_Y] > rectangle.position[ui_Y] + 0.5f * rectangle.size[ui_Y];
    ui_Corner_Flags nearest_corner = (ui_Corner_Flags)(1u << ((is_bottom_half ? 2 : 0) + (is_right_half ? 1 : 0)));
    _Bool is_square = !!(square_corners & nearest_corner);
    float clamped_radius = is_square ? 0 : UI__MIN(radius, 0.5f * UI__MIN(rectangle.size[ui_X], rectangle.size[ui_Y]));
    float distance_squared = 0;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        float inner_start = rectangle.position[axis] + clamped_radius;
        float inner_end = rectangle.position[axis] + rectangle.size[axis] - clamped_radius;
        float nearest = UI__MIN(UI__MAX(point[axis], inner_start), inner_end);
        float offset = point[axis] - nearest;
        distance_squared += offset * offset;
    }
    _Bool contains = clamped_radius <= 0 || distance_squared <= clamped_radius * clamped_radius;
    return contains;
}

static int ui__top_box_draw_index(ui_State *ui) {
    int top_box_draw_index = -1;
    for (int i = ui->draw_order_count - 1; i >= 0 && top_box_draw_index < 0; i -= 1) {
        ui_Box *box = ui->draw_order[i];
        ui_Rectangle hit_area = ui__rectangle_intersection(box->rectangle, box->clip_rectangle);
        _Bool contains_mouse = !(box->flags & ui_Flag_IGNORES_MOUSE);
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float mouse = ui->mouse_position_read_without_redraw_on_move[axis];
            contains_mouse = contains_mouse && hit_area.position[axis] <= mouse && mouse < hit_area.position[axis] + hit_area.size[axis];
        }
        contains_mouse = contains_mouse && ui__rounded_rectangle_contains(box->rectangle, box->style.border_radius, box->style.square_corners, ui->mouse_position_read_without_redraw_on_move);
        contains_mouse = contains_mouse && ui__rounded_rectangle_contains(box->rounded_clip_rectangle, box->rounded_clip_radius, box->rounded_clip_square_corners, ui->mouse_position_read_without_redraw_on_move);
        if (contains_mouse) top_box_draw_index = i;
    }
    return top_box_draw_index;
}

static ui_Box *ui__layer(ui_Box *box) {
    int ancestor_number = 0;
    while (box->parent != 0 && !(box->flags & ui_Flag_FLOATING) && ancestor_number < UI_MAX_BOX_SLOTS) {
        ancestor_number += 1;
        box = box->parent;
    }
    UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
    return box;
}

enum { UI_FINGER_MOVES_AFTER = 10 };
static const double ui__press_shown_seconds_min = 0.1;

static float ui__scroll_offset_max(ui_Box *box, ui_Axis axis) {
    _Bool can_scroll = ui__scrolls_on_axis(box, axis) && box->hash_string[0] != 0;
    float inner_size = box->rectangle.size[axis] - ui__padding_on_both_sides(box->style, axis);
    float offset_max = can_scroll ? UI__MAX(box->content_size[axis] - inner_size, 0) : 0;
    if (can_scroll && box->layout_is_part_of_content) offset_max = UI__NO_LIMIT;
    return offset_max;
}

static ui_Box *ui__scroll_box_with_room(ui_Box *box, ui_Axis axis) {
    ui_Box *found = 0;
    int ancestor_number = 0;
    for (ui_Box *ancestor = box; ancestor != 0 && found == 0 && ancestor_number < UI_MAX_BOX_SLOTS; ancestor = ancestor->parent) {
        ancestor_number += 1;
        if (ui__scroll_offset_max(ancestor, axis) > 0.5f) found = ancestor;
    }
    UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
    return found;
}

static int ui__keyed_box_hash_slot(ui_State *ui, unsigned hash, const char *hash_string) {
    unsigned step = (hash >> (32 - UI_MAX_KEYED_BOXES_EXPONENT)) | 1;
    unsigned mask = UI_MAX_KEYED_BOXES - 1;
    unsigned slot = hash & mask;
    _Bool found = 0;
    for (int probe_count = 0; probe_count < UI_MAX_KEYED_BOXES && !found; probe_count += 1) {
        slot = (slot + step) & mask;
        unsigned short box_index = ui->keyed_box_index_from_hash_slot[slot];
        found = box_index == 0;
        const ui_Box *box = &ui->boxes[box_index];
        if (!found && box->key_hash == hash) {
            found = 1;
            int i = 0;
            int kept_length = (int)sizeof box->hash_string - 1;
            while (found && i < kept_length && hash_string[i] != 0) {
                found = box->hash_string[i] == hash_string[i];
                i += 1;
            }
            if (found && i < kept_length) found = box->hash_string[i] == 0;
        }
    }
    UI_ASSERT(found);
    return (int)slot;
}

UI_FUNCTION void ui_begin(ui_State *ui) {
    ui->seconds += ui->seconds_since_last_frame;
    ui->frame_requested_seconds = 0;
    ui->mouse_position_is_read = 0;
    int top_box_draw_index = ui__top_box_draw_index(ui);
    ui_Box *top_box_under_mouse = top_box_draw_index >= 0 ? ui->draw_order[top_box_draw_index] : 0;
    ui->top_box_under_mouse = top_box_under_mouse;

    ui->box_under_mouse = 0;
    ui_Box *scroll_box_under_mouse = 0;
    ui_Box *interactable_box_under_mouse = 0;
    _Bool click_is_taken = 0;
    int box_number = 0;
    for (ui_Box *box = top_box_under_mouse; box != 0 && box_number < UI_MAX_BOX_SLOTS; box = box->parent) {
        box_number += 1;
        _Bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        _Bool is_interactable = (box->flags & UI_FLAG_ANY_INTERACTABLE) && !is_disabled;
        if (!click_is_taken && is_interactable) ui->box_under_mouse = box;
        click_is_taken = click_is_taken || is_interactable || is_disabled;
        if (interactable_box_under_mouse == 0 && (box->flags & UI_FLAG_ANY_INTERACTABLE)) interactable_box_under_mouse = box;
        if (scroll_box_under_mouse == 0 && (box->flags & (ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y))) scroll_box_under_mouse = box;
    }
    UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);

    _Bool finger_missed = !ui->hover_is_supported && !click_is_taken && top_box_under_mouse != 0;
    ui_Box *layer_under_finger = finger_missed ? ui__layer(top_box_under_mouse) : 0;
    float nearest_distance_squared = UI__NO_LIMIT;
    int box_near_finger_count = finger_missed ? ui->draw_order_count : 0;
    for (int i = 0; i < box_near_finger_count; i += 1) {
        ui_Box *box = ui->draw_order[i];
        _Bool takes_click = (box->flags & (ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE)) && !(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        ui_Rectangle hit_area = ui__rectangle_intersection(box->rectangle, box->clip_rectangle);
        _Bool is_reached = takes_click && hit_area.size[ui_X] > 0 && hit_area.size[ui_Y] > 0;
        float distance_squared = 0;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float finger = ui->mouse_position_read_without_redraw_on_move[axis];
            float start = hit_area.position[axis];
            float end = start + hit_area.size[axis];
            float distance = UI__MAX(UI__MAX(start - finger, finger - end), 0);
            distance_squared += distance * distance;
            enum { FINGER_TARGET_SIZE = 44 };
            float reach = 0.5f * UI__MAX((float)FINGER_TARGET_SIZE - box->rectangle.size[axis], 0);
            is_reached = is_reached && distance <= reach;
        }
        _Bool is_nearest = is_reached && distance_squared < nearest_distance_squared && ui__layer(box) == layer_under_finger;
        if (is_nearest) {
            nearest_distance_squared = distance_squared;
            ui->box_under_mouse = box;
        }
    }

    ui_Box *held_box_slide_area = ui->held_box != 0 ? ui->held_box->parent : 0;
    int slide_ancestor_number = 0;
    while (held_box_slide_area != 0 && !held_box_slide_area->finger_slides_inside && slide_ancestor_number < UI_MAX_BOX_SLOTS) {
        slide_ancestor_number += 1;
        held_box_slide_area = held_box_slide_area->parent;
    }
    UI_ASSERT(slide_ancestor_number < UI_MAX_BOX_SLOTS);
    _Bool held_box_may_reach_finger = !ui->hover_is_supported && ui->held_box != 0 && held_box_slide_area == 0 && !(ui->held_box->flags & ui_Flag_KEEPS_FINGER);
    if (held_box_may_reach_finger) {
        _Bool finger_is_outside = 0;
        _Bool finger_is_near = 1;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float finger = ui->mouse_position_read_without_redraw_on_move[axis];
            float start = ui->held_box->rectangle.position[axis];
            float end = start + ui->held_box->rectangle.size[axis];
            float distance = UI__MAX(start - finger, finger - end);
            finger_is_outside = finger_is_outside || distance > 0;
            enum { FINGER_LEAVES_AFTER = 70 };
            finger_is_near = finger_is_near && distance <= (float)FINGER_LEAVES_AFTER;
        }
        if (finger_is_outside && finger_is_near) ui->box_under_mouse = ui->held_box;
    }

    if (ui->box_resting_under_mouse != interactable_box_under_mouse) {
        if (ui->box_resting_under_mouse != 0) ui->box_resting_under_mouse->seconds_hovered = 0;
        if (interactable_box_under_mouse != 0) interactable_box_under_mouse->seconds_hovered = 0;
        ui->box_resting_under_mouse = interactable_box_under_mouse;
    } else if (interactable_box_under_mouse != 0) interactable_box_under_mouse->seconds_hovered += ui->seconds_since_last_frame;

    _Bool keyboard_scrolls_view_under_mouse = ui->focused_box == 0 && scroll_box_under_mouse != 0;
    if (keyboard_scrolls_view_under_mouse) {
        ui_Axis axis = ui__scrolls_on_axis(scroll_box_under_mouse, ui_Y) ? ui_Y : ui_X;
        float view_size = scroll_box_under_mouse->rectangle.size[axis] - ui__padding_on_both_sides(scroll_box_under_mouse->style, axis);
        float page = 0.9f * view_size;
        float *offset = &scroll_box_under_mouse->scroll_offset[axis];
        if (ui->key_pressed[ui_Key_PAGE_DOWN]) *offset += page;
        if (ui->key_pressed[ui_Key_PAGE_UP]) *offset -= page;
        if (ui->key_pressed[ui_Key_HOME]) *offset = 0;
        if (ui->key_pressed[ui_Key_END]) *offset = UI__NO_LIMIT;
        _Bool key_scrolls = ui->key_pressed[ui_Key_PAGE_DOWN] || ui->key_pressed[ui_Key_PAGE_UP] || ui->key_pressed[ui_Key_HOME] || ui->key_pressed[ui_Key_END];
        if (key_scrolls) scroll_box_under_mouse->scrolled_at_seconds = ui->seconds;
    }

    _Bool wheel_scrolls = 0;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) wheel_scrolls = wheel_scrolls || ui->scroll_offset[axis] > 0 || ui->scroll_offset[axis] < 0;
    if (scroll_box_under_mouse != 0) {
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            if (ui__scrolls_on_axis(scroll_box_under_mouse, axis)) scroll_box_under_mouse->scroll_offset[axis] += ui->scroll_offset[axis];
        }
        _Bool scrolls_only_sideways = ui__scrolls_on_axis(scroll_box_under_mouse, ui_X) && !ui__scrolls_on_axis(scroll_box_under_mouse, ui_Y);
        if (scrolls_only_sideways) scroll_box_under_mouse->scroll_offset[ui_X] += ui->scroll_offset[ui_Y];
        if (wheel_scrolls) scroll_box_under_mouse->scrolled_at_seconds = ui->seconds;
    }

    _Bool pointer_is_finger = !ui->hover_is_supported;
    _Bool finger_lands = pointer_is_finger && ui->mouse_clicked[ui_Mouse_Button_LEFT];
    if (finger_lands) {
        ui_Box *box_with_room[ui_Axis_COUNT] = { ui__scroll_box_with_room(scroll_box_under_mouse, ui_X), ui__scroll_box_with_room(scroll_box_under_mouse, ui_Y) };
        _Bool can_scroll = box_with_room[ui_X] != 0 || box_with_room[ui_Y] != 0;
        _Bool box_keeps_finger = ui->box_under_mouse != 0 && (ui->box_under_mouse->flags & ui_Flag_KEEPS_FINGER);
        ui->finger_press_waits = can_scroll && !box_keeps_finger;
        _Bool lands_on_scroll_box = ui->finger_scroll_box == box_with_room[ui_X] || ui->finger_scroll_box == box_with_room[ui_Y];
        _Bool lands_on_gliding_box = ui->finger_scroll_box != 0 && lands_on_scroll_box;
        _Bool content_was_moving = ui->finger_scroll_glides || ui->finger_scroll_springs_back;
        ui->finger_scrolls = ui->finger_press_waits && content_was_moving && lands_on_gliding_box;
        ui->finger_scrolled_since_landing = ui->finger_scrolls;
        ui->finger_scroll_springs_back = 0;
        _Bool leaves_scroll_box = !ui->finger_scrolls && ui->finger_scroll_box != 0;
        if (leaves_scroll_box) for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ui->finger_scroll_box->scroll_pull[axis] = 0;
        if (!ui->finger_scrolls) ui->finger_scroll_box = scroll_box_under_mouse;
        ui->finger_landed_seconds = ui->seconds;
        ui->long_press_box_under_finger = 0;
        int ancestor_number = 0;
        for (ui_Box *box = ui->finger_scrolls ? 0 : ui->box_under_mouse; box != 0 && ui->long_press_box_under_finger == 0 && ancestor_number < UI_MAX_BOX_SLOTS; box = box->parent) {
            ancestor_number += 1;
            if (box->takes_long_press) ui->long_press_box_under_finger = box;
        }
        UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            ui->finger_position[axis] = ui->mouse_position_read_without_redraw_on_move[axis];
            ui->mouse_position_at_press[axis] = ui->finger_position[axis];
            ui->finger_scroll_velocity[axis] = 0;
        }
        _Bool finger_holds_box = ui->finger_press_waits && !ui->finger_scrolls && ui->box_under_mouse != 0;
        ui->finger_landed_on_clickable_box = finger_holds_box && (ui->box_under_mouse->flags & (ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE));
        if (ui->finger_landed_on_clickable_box) ui->held_box = ui->box_under_mouse;
        if (ui->finger_press_waits) ui->mouse_clicked[ui_Mouse_Button_LEFT] = 0;
    }
    _Bool glide_is_interrupted = finger_lands || wheel_scrolls || ui->mouse_clicked[ui_Mouse_Button_LEFT] || ui->finger_scroll_box == 0;
    if (glide_is_interrupted) ui->finger_scroll_glides = 0;
    if (wheel_scrolls && ui->finger_scroll_box != 0) for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ui->finger_scroll_box->scroll_pull[axis] = 0;

    _Bool finger_starts_scrolling = 0;
    _Bool finger_is_down = pointer_is_finger && ui->mouse_down[ui_Mouse_Button_LEFT];
    if (finger_is_down) {
        float distance[ui_Axis_COUNT] = {0};
        float distance_absolute[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            distance[axis] = ui->mouse_position_read_without_redraw_on_move[axis] - ui->mouse_position_at_press[axis];
            distance_absolute[axis] = UI__MAX(distance[axis], -distance[axis]);
        }
        ui_Axis axis_moved_most = distance_absolute[ui_X] > distance_absolute[ui_Y] ? ui_X : ui_Y;
        _Bool moved_far_enough = distance_absolute[axis_moved_most] > (float)UI_FINGER_MOVES_AFTER;
        if (moved_far_enough) ui->long_press_box_under_finger = 0;
        _Bool may_start_scrolling = moved_far_enough && ui->finger_press_waits && !ui->finger_scrolls;
        ui_Box *box_to_scroll = may_start_scrolling ? ui__scroll_box_with_room(ui->finger_scroll_box, axis_moved_most) : 0;
        finger_starts_scrolling = box_to_scroll != 0;
        if (finger_starts_scrolling) {
            ui->finger_scroll_box = box_to_scroll;
            ui->finger_scrolls = 1;
            ui->finger_scrolled_since_landing = 1;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ui->finger_position[axis] = ui->mouse_position_read_without_redraw_on_move[axis];
            float direction = distance[axis_moved_most] > 0 ? 1.f : -1.f;
            ui->finger_position[axis_moved_most] = ui->mouse_position_at_press[axis_moved_most] + direction * (float)UI_FINGER_MOVES_AFTER;
        }
    }

    ui->long_released_box = finger_is_down ? 0 : ui->long_held_box;
    if (!finger_is_down) ui->long_held_box = 0;
    _Bool long_press_is_cancelled = !finger_is_down || ui->key_pressed[ui_Key_ESCAPE];
    if (long_press_is_cancelled) ui->long_press_box_under_finger = 0;
    static const double seconds_until_long_press = 0.5;
    double seconds_held = ui->seconds - ui->finger_landed_seconds;
    _Bool long_press_starts = ui->long_press_box_under_finger != 0 && seconds_held >= seconds_until_long_press;
    ui->long_pressed_box = long_press_starts ? ui->long_press_box_under_finger : 0;
    if (long_press_starts) {
        ui->long_held_box = ui->long_pressed_box;
        ui->long_press_box_under_finger = 0;
        ui->finger_press_waits = 0;
    }
    if (ui->long_press_box_under_finger != 0) ui_request_frame(ui, seconds_until_long_press - seconds_held);

    _Bool finger_moved_content = 0;
    if (ui->finger_scrolls && ui->finger_scroll_box != 0) {
        ui_Box *box = ui->finger_scroll_box;
        float seconds = ui->seconds_since_last_frame;
        _Bool is_fast = 0;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float finger = ui->mouse_position_read_without_redraw_on_move[axis];
            float movement = ui__scroll_offset_max(box, axis) > 0.5f ? ui->finger_position[axis] - finger : 0;
            ui->finger_position[axis] = finger;
            float offset_unlimited = box->scroll_offset[axis] + box->scroll_pull[axis] + movement;
            float offset_max = ui__scroll_offset_max(box, axis);
            float offset = UI__MIN(UI__MAX(offset_unlimited, 0), offset_max);
            if (box->layout_is_part_of_content) {
                float pull = box->scroll_pull[axis];
                float next_pull = pull + movement;
                _Bool stays_past_end = pull * next_pull > 0;
                offset = stays_past_end ? box->scroll_offset[axis] : offset_unlimited;
            }
            box->scroll_offset[axis] = offset;
            box->scroll_pull[axis] = offset_unlimited - offset;
            finger_moved_content = finger_moved_content || movement > 0 || movement < 0;
            float *velocity = &ui->finger_scroll_velocity[axis];
            if (finger_is_down && seconds > 0) {
                static const float seconds_velocity_is_smoothed_over = 0.02f;
                *velocity += (movement / seconds - *velocity) * seconds / (seconds + seconds_velocity_is_smoothed_over);
            }
            enum { GLIDE_SPEED_MIN = 50 };
            is_fast = is_fast || UI__MAX(*velocity, -*velocity) > (float)GLIDE_SPEED_MIN;
        }
        box->scrolled_at_seconds = ui->seconds;
        _Bool finger_rested = !finger_moved_content && seconds > 0.05f;
        ui->finger_scroll_glides = !finger_is_down && is_fast && !finger_rested;
        ui->finger_scroll_springs_back = !finger_is_down;
    }

    _Bool finger_was_down = ui->finger_press_waits || ui->finger_scrolls;
    if (finger_was_down && !finger_is_down) {
        _Bool held_box_is_gone = ui->held_box == 0 && ui->finger_landed_on_clickable_box;
        _Bool lifts_from_held_box = ui->held_box == 0 || ui->held_box == ui->box_under_mouse;
        _Bool is_tap = pointer_is_finger && ui->finger_press_waits && !ui->finger_scrolls;
        is_tap = is_tap && lifts_from_held_box && !held_box_is_gone;
        if (is_tap) ui->mouse_clicked[ui_Mouse_Button_LEFT] = 1;
        ui->finger_press_waits = 0;
        ui->finger_scrolls = 0;
    }

    _Bool glide_moves_content = ui->finger_scroll_glides && !finger_moved_content;
    if (glide_moves_content) {
        ui_Box *box = ui->finger_scroll_box;
        static const float slowdown_per_second = 2.f;
        float slowdown = slowdown_per_second * ui->seconds_since_last_frame;
        float speed_kept = 1.f / (1.f + slowdown * (1.f + slowdown * (0.5f + slowdown / 6.f)));
        _Bool is_moving = 0;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float *velocity = &ui->finger_scroll_velocity[axis];
            float offset = box->scroll_offset[axis] + *velocity * (1.f - speed_kept) / slowdown_per_second;
            float offset_max = ui__scroll_offset_max(box, axis);
            _Bool is_outside_layout = offset < 0 || offset > offset_max;
            _Bool passes_end = is_outside_layout && !box->layout_is_part_of_content;
            if (passes_end) offset = UI__MIN(UI__MAX(offset, 0), offset_max);
            _Bool is_past_end = box->scroll_pull[axis] > 0 || box->scroll_pull[axis] < 0;
            if (!is_past_end) box->scroll_offset[axis] = offset;
            _Bool springs_back = passes_end || is_past_end;
            if (!springs_back) *velocity *= speed_kept;
            enum { GLIDE_STOPS_BELOW_SPEED = 20 };
            is_moving = is_moving || UI__MAX(*velocity, -*velocity) > (float)GLIDE_STOPS_BELOW_SPEED;
        }
        box->scrolled_at_seconds = ui->seconds;
        ui->finger_scroll_glides = is_moving;
    }
    ui->finger_scroll_springs_back = ui->finger_scroll_springs_back && ui->finger_scroll_box != 0;
    _Bool content_springs_back = ui->finger_scroll_springs_back && ui->finger_scroll_box != 0 && !ui->finger_scrolls && !finger_is_down;
    if (content_springs_back) {
        ui_Box *box = ui->finger_scroll_box;
        _Bool is_moving = 0;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            float offset_max = ui__scroll_offset_max(box, axis);
            float *velocity = &ui->finger_scroll_velocity[axis];
            _Bool pushes_past_start = box->scroll_offset[axis] <= 0 && *velocity < 0;
            _Bool pushes_past_end = box->scroll_offset[axis] >= offset_max && *velocity > 0;
            _Bool pushes = pushes_past_start || pushes_past_end;
            _Bool pushes_past_layout = pushes && !box->layout_is_part_of_content;
            float *pull = &box->scroll_pull[axis];
            _Bool is_past_end = *pull > 0 || *pull < 0;
            _Bool has_room = offset_max > 0.5f;
            if (!has_room) *pull = *velocity = 0;
            _Bool springs_back = is_past_end || pushes_past_layout;
            if (springs_back && has_room) {
                static const float stiffness_per_second = 14.f;
                float time = stiffness_per_second * ui->seconds_since_last_frame;
                float decay = 1.f / (1.f + time * (1.f + time * (0.5f + time / 6.f)));
                float slope = *velocity + stiffness_per_second * *pull;
                float next_pull = decay * (*pull + slope * ui->seconds_since_last_frame);
                *velocity = decay * (*velocity - time * slope);
                _Bool crosses_end = next_pull * *pull < 0;
                float distance = UI__MAX(next_pull, -next_pull);
                float speed = UI__MAX(*velocity, -*velocity);
                static const float distance_seen = 0.25f;
                _Bool is_settled = distance < distance_seen && speed < distance_seen * stiffness_per_second;
                _Bool ends = crosses_end || is_settled;
                *pull = ends ? 0 : next_pull;
                if (ends) *velocity = 0;
                is_moving = is_moving || !ends;
            }
        }
        if (is_moving) box->scrolled_at_seconds = ui->seconds;
        ui->finger_scroll_springs_back = is_moving || ui->finger_scroll_glides;
    }
    _Bool content_moves = ui->finger_scroll_glides || ui->finger_scroll_springs_back;
    if (content_moves) ui_request_frame(ui, 0);

    ui->pressed_box = 0;
    ui->clicked_box = 0;
    ui->released_box = 0;
    ui->double_clicked_box = 0;
    ui->released_box_was_cancelled = 0;
    ui->right_pressed_box = ui->mouse_clicked[ui_Mouse_Button_RIGHT] ? ui->box_under_mouse : ui->long_pressed_box;
    _Bool press_starts_on_clickable_box = ui->mouse_clicked[ui_Mouse_Button_LEFT] && ui->box_under_mouse != 0 && (ui->box_under_mouse->flags & (ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE));
    if (press_starts_on_clickable_box) {
        ui->pressed_box = ui->box_under_mouse;
        ui->held_box = ui->box_under_mouse;
    }
    if (ui->mouse_clicked[ui_Mouse_Button_LEFT]) {
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ui->mouse_position_at_press[axis] = ui->mouse_position_read_without_redraw_on_move[axis];
    }
    if (ui->key_pressed[ui_Key_ESCAPE]) ui->finger_press_waits = 0;
    _Bool hold_may_not_continue = ui->key_pressed[ui_Key_ESCAPE] || finger_starts_scrolling || long_press_starts;
    _Bool hold_is_cancelled = ui->held_box != 0 && hold_may_not_continue;
    if (hold_is_cancelled) {
        ui->released_box = ui->held_box;
        ui->released_box_was_cancelled = 1;
        ui->held_box = 0;
    }
    ui_Box *slide_area = finger_is_down && !ui->finger_scrolls && ui->held_box != 0 ? held_box_slide_area : 0;
    if (slide_area != 0) {
        ui_Box *ancestor = ui->box_under_mouse;
        int ancestor_number = 0;
        while (ancestor != 0 && ancestor != slide_area && ancestor_number < UI_MAX_BOX_SLOTS) {
            ancestor_number += 1;
            ancestor = ancestor->parent;
        }
        UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
        _Bool finger_is_over_box = ancestor != 0 && ancestor != ui->box_under_mouse;
        _Bool box_is_usable = finger_is_over_box && (ui->box_under_mouse->flags & ui_Flag_CLICKABLE) && !(ui->box_under_mouse->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        ui_Box *box_under_finger = box_is_usable ? ui->box_under_mouse : 0;
        _Bool finger_is_beside_row = ancestor == 0 && ui->held_box->parent == slide_area;
        int child_number = 0;
        for (ui_Box *child = finger_is_beside_row ? slide_area->first_child : 0; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
            child_number += 1;
            _Bool may_be_pressed = (child->flags & ui_Flag_CLICKABLE) && !(child->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
            _Bool is_under_finger = may_be_pressed && ui_is_shown(child);
            ui_Axis axis = ui__child_axis(slide_area);
            float finger = ui->mouse_position_read_without_redraw_on_move[axis];
            is_under_finger = is_under_finger && child->rectangle.position[axis] <= finger;
            is_under_finger = is_under_finger && finger < child->rectangle.position[axis] + child->rectangle.size[axis];
            if (is_under_finger) box_under_finger = child;
        }
        _Bool finger_slides = box_under_finger != 0 && box_under_finger != ui->held_box;
        if (finger_slides) {
            ui->held_box = box_under_finger;
            ui->pressed_box = box_under_finger;
            ui->finger_press_waits = 0;
            ui->long_press_box_under_finger = 0;
            ui_request_frame(ui, 0);
        }
    }
    _Bool held_box_is_released = ui->held_box != 0 && !ui->mouse_down[ui_Mouse_Button_LEFT];
    if (held_box_is_released) {
        ui->released_box = ui->held_box;
        if (ui->box_under_mouse == ui->held_box) ui->clicked_box = ui->held_box;
        ui->held_box = 0;
    }

    if (ui->clicked_box != 0) {
        float dx = ui->mouse_position_at_press[ui_X] - ui->last_click_position[ui_X];
        float dy = ui->mouse_position_at_press[ui_Y] - ui->last_click_position[ui_Y];
        _Bool is_double_click =
            (ui->clicked_box->flags & ui_Flag_DOUBLE_CLICKABLE) &&
            ui->clicked_box == ui->last_clicked_box &&
            ui->seconds - ui->last_click_seconds <= ui->double_click_seconds &&
            dx * dx + dy * dy <= ui->double_click_distance * ui->double_click_distance;
        ui->last_clicked_box = is_double_click ? 0 : ui->clicked_box;
        ui->last_click_seconds = ui->seconds;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ui->last_click_position[axis] = ui->mouse_position_at_press[axis];
        if (is_double_click) ui->double_clicked_box = ui->clicked_box;
    }
    _Bool pointer_is_over_window = ui->hover_is_supported || ui->mouse_down[ui_Mouse_Button_LEFT];
    _Bool held_box_allows_hover = ui->held_box == 0 || ui->held_box == ui->box_under_mouse;
    _Bool hover_is_free = pointer_is_over_window && held_box_allows_hover;
    ui->hovered_box = hover_is_free ? ui->box_under_mouse : 0;

    _Bool any_mouse_button_went_down = 0;
    for (ui_Mouse_Button button = 0; button < ui_Mouse_Button_COUNT; button += 1) any_mouse_button_went_down = any_mouse_button_went_down || ui->mouse_clicked[button];
    if (any_mouse_button_went_down) {
        ui->focused_box = 0;
        ui->tab_start_draw_index = top_box_draw_index;
    }

    if (ui->key_pressed[ui_Key_TAB]) {
        int start_index = ui->tab_start_draw_index < ui->draw_order_count ? ui->tab_start_draw_index : -1;
        for (int i = 0; i < ui->draw_order_count; i += 1) {
            if (ui->focused_box != 0 && ui->draw_order[i] == ui->focused_box) start_index = i;
        }

        int first_index = 0;
        for (int i = 0; i < ui->draw_order_count; i += 1) {
            if (ui->draw_order[i]->flags & ui_Flag_KEEPS_TAB_INSIDE) first_index = i;
        }

        ui_Box *first_focusable = 0;
        ui_Box *last_focusable = 0;
        ui_Box *focusable_before_start = 0;
        ui_Box *focusable_after_start = 0;
        for (int i = first_index; i < ui->draw_order_count; i += 1) {
            ui_Box *box = ui->draw_order[i];
            _Bool can_take_focus = (box->flags & ui_Flag_FOCUSABLE) && !(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
            if (can_take_focus) {
                if (first_focusable == 0) first_focusable = box;
                last_focusable = box;
                if (i < start_index) focusable_before_start = box;
                if (i > start_index && focusable_after_start == 0) focusable_after_start = box;
            }
        }

        _Bool backwards = ui->key_down[ui_Key_SHIFT];
        ui_Box *next_focus = backwards ? focusable_before_start : focusable_after_start;
        if (start_index < 0 || next_focus == 0) {
            ui_Box *wrapped_focus = backwards ? last_focusable : first_focusable;
            next_focus = wrapped_focus;
        }
        ui->focused_box = next_focus;
        ui->tab_start_draw_index = -1;
        ui->reveals_focused_box = 1;
    }
    _Bool focused_box_is_shown = 1;
    int focused_ancestor_number = 0;
    for (ui_Box *box = ui->focused_box; box != 0 && focused_ancestor_number < UI_MAX_BOX_SLOTS; box = box->parent) {
        focused_ancestor_number += 1;
        focused_box_is_shown = focused_box_is_shown && ui_is_shown(box);
    }
    UI_ASSERT(focused_ancestor_number < UI_MAX_BOX_SLOTS);
    _Bool focused_box_is_disabled = ui->focused_box != 0 && (ui->focused_box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    if (focused_box_is_disabled || !focused_box_is_shown) ui->focused_box = 0;
    if (ui->focused_box != 0 && ui->key_pressed[' ']) ui->clicked_box = ui->focused_box;
    _Bool held_box_looks_pressed = pointer_is_finger || ui->held_box == ui->box_under_mouse;
    ui_Box *previous_held_over_box = ui->held_over_box;
    ui->held_over_box = held_box_looks_pressed ? ui->held_box : 0;
    if (ui->focused_box != 0 && ui->key_down[' ']) ui->held_over_box = ui->focused_box;
    ui_Box *box_input_lands_on = ui->clicked_box != 0 ? ui->clicked_box : ui->pressed_box;
    _Bool was_or_is_held_over = ui->held_over_box == box_input_lands_on || previous_held_over_box == box_input_lands_on;
    _Bool keeps_previous_look = box_input_lands_on != 0 && was_or_is_held_over;
    if (keeps_previous_look) ui->held_over_box = previous_held_over_box == box_input_lands_on ? box_input_lands_on : 0;
    if (keeps_previous_look) ui_request_frame(ui, 0);

    _Bool shows_minimum_press = ui->held_over_box == 0 && ui->held_box == 0 && box_input_lands_on == 0 && ui->shown_press_box != 0 && ui->seconds < ui->shown_press_until_seconds;
    if (shows_minimum_press) ui->held_over_box = ui->shown_press_box;
    if (ui->held_over_box != previous_held_over_box) ui->held_over_since_seconds = ui->seconds;
    if (ui->clicked_box != 0) {
        double press_start_seconds = previous_held_over_box == ui->clicked_box ? ui->held_over_since_seconds : ui->seconds;
        ui->shown_press_box = ui->clicked_box;
        ui->shown_press_until_seconds = press_start_seconds + ui__press_shown_seconds_min;
    }
    _Bool press_is_still_shown = ui->shown_press_box != 0 && ui->seconds < ui->shown_press_until_seconds;
    if (press_is_still_shown) ui_request_frame(ui, ui->shown_press_until_seconds - ui->seconds);

    ui->per_frame_unkeyed_boxes_index = UI_MAX_BOX_SLOTS;
    ui->keyed_boxes_pushed_this_frame = 0;
    unsigned short *indices = ui->keyed_box_indices_used_then_free;
    _Bool indices_are_unset = indices[0] == 0;
    for (int i = 0; indices_are_unset && i < UI_MAX_KEYED_BOXES - 1; i += 1) indices[i] = (unsigned short)(i + 1);

    ui__memset(ui->keyed_box_index_from_hash_slot, 0, sizeof ui->keyed_box_index_from_hash_slot);
    int keyed_box_count_before = ui->keyed_box_count;
    ui->keyed_box_count = 0;
    for (int i = 0; i < keyed_box_count_before; i += 1) {
        unsigned short box_index = indices[i];
        ui_Box *box = &ui->boxes[box_index];
        _Bool stale = box->frame_id != ui->frame_id;
        if (stale) *box = (ui_Box){0};
        else {
            indices[i] = indices[ui->keyed_box_count];
            indices[ui->keyed_box_count] = box_index;
            ui->keyed_box_count += 1;
            ui->keyed_box_index_from_hash_slot[ui__keyed_box_hash_slot(ui, box->key_hash, box->hash_string)] = box_index;
        }
    }
    ui->frame_id += 1;

    for (int i = 0; i < UI_SIGNAL_COUNT; i += 1) {
        _Bool box_was_removed = ui->signal_boxes[i] != 0 && ui->signal_boxes[i]->hash_string[0] == 0;
        if (box_was_removed) ui->signal_boxes[i] = 0;
    }
    ui_Box **remembered_boxes[] = { &ui->box_resting_under_mouse, &ui->last_clicked_box, &ui->shown_press_box, &ui->finger_scroll_box, &ui->long_press_box_under_finger, &ui->long_pressed_box, &ui->long_held_box, &ui->long_released_box };
    for (int i = 0; i < (int)(sizeof remembered_boxes / sizeof remembered_boxes[0]); i += 1) {
        _Bool box_was_removed = *remembered_boxes[i] != 0 && (*remembered_boxes[i])->hash_string[0] == 0;
        if (box_was_removed) *remembered_boxes[i] = 0;
    }

    ui->root = 0;
    ui->current_parent = 0;
    ui->interacted_this_frame = 0;
    ui->display_string_used = 0;
}

UI_FUNCTION ui_Capacity ui_capacity_left(ui_State *ui) {
    ui_Capacity left = {
        .keyed_boxes = UI_MAX_KEYED_BOXES * UI__KEYED_BOXES_MAX_LOAD_PERCENT / 100 - ui->keyed_box_count,
        .unkeyed_boxes = ui->per_frame_unkeyed_boxes_index - UI_MAX_KEYED_BOXES,
        .display_string_bytes = (int)sizeof ui->display_string_buffer - ui->display_string_used,
    };
    return left;
}

UI_FUNCTION ui_Capacity ui_capacity_used(ui_State *ui) {
    ui_Capacity used = {
        .keyed_boxes = ui->keyed_boxes_pushed_this_frame,
        .unkeyed_boxes = UI_MAX_BOX_SLOTS - ui->per_frame_unkeyed_boxes_index,
        .display_string_bytes = ui->display_string_used,
    };
    return used;
}

UI_FUNCTION void ui_end(ui_State *ui) {
    UI_ASSERT(ui->root != 0);
    UI_ASSERT(ui->current_parent == ui->root);
    int reset_box_number = 0;
    for (ui_Box *box = ui->root; box != 0 && reset_box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, ui->root, 1)) {
        reset_box_number += 1;
        if (!box->compactness_is_forced) box->compactness = 0;
    }
    UI_ASSERT(reset_box_number < UI_MAX_BOX_SLOTS);

    enum { NUMBERS_PER_BOX = 2, LAYOUT_COUNT_MAX = NUMBERS_PER_BOX * UI_MAX_BOX_SLOTS + ui_Axis_COUNT };
    int axis_index = 0;
    for (int layout_number = 0; axis_index < (int)ui_Axis_COUNT && layout_number < LAYOUT_COUNT_MAX; layout_number += 1) {
        ui__memset(ui->size_group_sizes, 0, sizeof ui->size_group_sizes);
        ui->uses_size_groups = 0;
        ui_Axis axis = (ui_Axis)axis_index;
        ui__layout_fit(ui, axis);
        if (ui->uses_size_groups) ui__layout_fit(ui, axis);

        int box_number = 0;
        for (ui_Box *box = ui->root; box != 0 && box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, ui->root, ui_is_shown(box))) {
            box_number += 1;
            float inner_size = box->rectangle.size[axis] - ui__padding_on_both_sides(box->style, axis);
            _Bool along_child_axis = ui__child_axis(box) == axis;
            _Bool scrolls = ui__scrolls_on_axis(box, axis);

            int child_number = 0;
            for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                child_number += 1;
                ui_Size size = ui__size(child, axis);
                _Bool is_floating = !!(child->flags & ui_Flag_FLOATING);
                float *child_size = &child->rectangle.size[axis];
                if (size.kind == ui_Size_Kind_PERCENT) *child_size = ui__size_clamped(size, inner_size * size.value);
                _Bool sizes_against_whole_parent = !along_child_axis || is_floating;
                _Bool grows = size.kind == ui_Size_Kind_GROW || size.kind == ui_Size_Kind_GROW_FROM_MINIMUM;
                if (sizes_against_whole_parent && grows) *child_size = ui__size_clamped(size, inner_size);
                if (!sizes_against_whole_parent && size.kind == ui_Size_Kind_GROW_FROM_MINIMUM && !scrolls) *child_size = child->min_size[axis];
                _Bool size_is_flexible = size.kind == ui_Size_Kind_FIT || size.kind == ui_Size_Kind_SHRINK || grows;
                _Bool can_shrink = size_is_flexible && !scrolls;
                if (sizes_against_whole_parent && can_shrink && *child_size > inner_size) *child_size = UI__MAX(inner_size, child->min_size[axis]);
            }
            UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);

            float space = inner_size - ui__children_total_size(box, axis);
            _Bool space_is_usable = space > 0 || !scrolls;
            _Bool should_even_out = along_child_axis && space_is_usable;
            if (should_even_out) {
                float direction = space > 0 ? 1.f : -1.f;
                float space_left = space * direction;
                float tolerance = 0.01f;

                _Bool some_child_can_change = 1;
                for (int round = 0; round < 2 * UI_MAX_BOX_SLOTS && space_left > tolerance && some_child_can_change; round += 1) {
                    float smallest_key = UI__NO_LIMIT;
                    int measured_child_number = 0;
                    for (ui_Box *child = box->first_child; child != 0 && measured_child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                        measured_child_number += 1;
                        if (ui__room_to_change_size(child, axis, direction) > tolerance) smallest_key = UI__MIN(smallest_key, direction * child->rectangle.size[axis]);
                    }
                    UI_ASSERT(measured_child_number < UI_MAX_BOX_SLOTS);
                    some_child_can_change = smallest_key < UI__NO_LIMIT;

                    float second_smallest_key = UI__NO_LIMIT;
                    float size_change_per_child = space_left;
                    int children_with_smallest_key_count = 0;
                    int smallest_child_number = 0;
                    for (ui_Box *child = box->first_child; child != 0 && smallest_child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                        smallest_child_number += 1;
                        float room = ui__room_to_change_size(child, axis, direction);
                        float key = direction * child->rectangle.size[axis];
                        _Bool has_smallest_key = key < smallest_key + tolerance;
                        if (room > tolerance && has_smallest_key) {
                            size_change_per_child = UI__MIN(size_change_per_child, room);
                            children_with_smallest_key_count += 1;
                        }
                        if (room > tolerance && !has_smallest_key) second_smallest_key = UI__MIN(second_smallest_key, key);
                    }
                    UI_ASSERT(smallest_child_number < UI_MAX_BOX_SLOTS);

                    if (some_child_can_change) {
                        size_change_per_child = UI__MIN(size_change_per_child, space_left / (float)children_with_smallest_key_count);
                        size_change_per_child = UI__MIN(size_change_per_child, second_smallest_key - smallest_key);
                        int changed_child_number = 0;
                        for (ui_Box *child = box->first_child; child != 0 && changed_child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                            changed_child_number += 1;
                            float room = ui__room_to_change_size(child, axis, direction);
                            _Bool has_smallest_key = direction * child->rectangle.size[axis] < smallest_key + tolerance;
                            if (room > tolerance && has_smallest_key) child->rectangle.size[axis] += direction * size_change_per_child;
                        }
                        UI_ASSERT(changed_child_number < UI_MAX_BOX_SLOTS);
                        space_left -= size_change_per_child * (float)children_with_smallest_key_count;
                    }
                }
            }
        }
        UI_ASSERT(box_number < UI_MAX_BOX_SLOTS);

        _Bool grew_more_compact = 0;
        _Bool some_group_grew_more_compact = 0;
        float compactness_groups[UI_MAX_COMPACTNESS_GROUPS] = {0};
        int crowded_box_number = 0;
        for (ui_Box *box = axis == ui_X ? ui->root : 0; box != 0 && !grew_more_compact && crowded_box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, ui->root, ui_is_shown(box))) {
            crowded_box_number += 1;
            float inner_size = box->rectangle.size[axis] - ui__padding_on_both_sides(box->style, axis);
            _Bool has_children = box->first_child != 0 && !(box->flags & ui_Flag_DRAW_TEXT);
            _Bool is_crowded = has_children && ui_is_shown(box) && !ui__scrolls_on_axis(box, axis) && box->content_min_size[axis] > inner_size + 0.01f;
            float lowest_number = UI_NEVER;
            for (int applies = 0; is_crowded && applies < 2; applies += 1) {
                int inner_box_number = 0;
                _Bool sets_crowding = 0;
                for (ui_Box *inner = box; inner != 0 && inner_box_number < UI_MAX_BOX_SLOTS; inner = ui__box_next(inner, box, sets_crowding)) {
                    inner_box_number += 1;
                    sets_crowding = inner == box;
                    if (!sets_crowding && ui__takes_space(inner)) {
                        _Bool is_along_child_axis = ui__child_axis(inner->parent) == axis;
                        _Bool is_widest = inner->min_size[axis] > inner->parent->content_min_size[axis] - 0.01f;
                        _Bool narrows_parent = is_along_child_axis || is_widest;
                        sets_crowding = narrows_parent && inner->min_size_is_from_children[axis];
                    }

                    float next_number = UI_NEVER;
                    _Bool may_stack = sets_crowding && !inner->compactness_is_forced && inner->stacks_from > inner->compactness;
                    if (may_stack) next_number = inner->stacks_from;
                    int child_number = 0;
                    for (ui_Box *child = sets_crowding && !inner->compactness_is_forced ? inner->first_child : 0; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
                        child_number += 1;
                        if (child->shown_from > inner->compactness) next_number = UI__MIN(next_number, child->shown_from);
                        if (child->shown_until > inner->compactness) next_number = UI__MIN(next_number, child->shown_until);
                    }
                    UI_ASSERT(child_number < UI_MAX_BOX_SLOTS);

                    if (!applies) lowest_number = UI__MIN(lowest_number, next_number);
                    _Bool takes_step = applies && next_number < UI_NEVER && next_number <= lowest_number;
                    if (takes_step) {
                        inner->compactness = next_number;
                        grew_more_compact = 1;
                        unsigned group = inner->compactness_group;
                        UI_ASSERT(group < UI_MAX_COMPACTNESS_GROUPS);
                        if (group != 0) compactness_groups[group] = UI__MAX(compactness_groups[group], next_number);
                        some_group_grew_more_compact = some_group_grew_more_compact || group != 0;
                    }
                }
                UI_ASSERT(inner_box_number < UI_MAX_BOX_SLOTS);
            }
        }
        UI_ASSERT(crowded_box_number < UI_MAX_BOX_SLOTS);

        int grouped_box_number = 0;
        for (ui_Box *box = some_group_grew_more_compact ? ui->root : 0; box != 0 && grouped_box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, ui->root, 1)) {
            grouped_box_number += 1;
            if (!box->compactness_is_forced) box->compactness = UI__MAX(box->compactness, compactness_groups[box->compactness_group]);
        }
        UI_ASSERT(grouped_box_number < UI_MAX_BOX_SLOTS);
        axis_index += !grew_more_compact;
    }
    UI_ASSERT(axis_index == (int)ui_Axis_COUNT);
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        float room_before = ui->room_around_root[ui_side_start(axis)];
        float room_after = ui->room_around_root[ui_side_end(axis)];
        ui->root->clip_rectangle.position[axis] = ui->root->rectangle.position[axis] - room_before;
        ui->root->clip_rectangle.size[axis] = room_before + ui->root->rectangle.size[axis] + room_after;
    }
    ui->root->rounded_clip_radius = 0;
    ui->root->rounded_clip_square_corners = 0;
    ui__layout_position(ui);

    if (ui->reveals_focused_box && ui->focused_box != 0) ui_reveal(ui, ui->focused_box);
    ui->reveals_focused_box = 0;
    int box_to_reveal_count = ui->box_to_reveal_count;
    ui->box_to_reveal_count = 0;
    for (int i = 0; i < box_to_reveal_count && i < UI_MAX_BOXES_TO_REVEAL; i += 1) {
        ui_Box *box_to_reveal = ui->boxes_to_reveal[i];
        int ancestor_number = 0;
        for (ui_Box *ancestor = box_to_reveal->parent; ancestor != 0 && ancestor_number < UI_MAX_BOX_SLOTS; ancestor = ancestor->parent) {
            ancestor_number += 1;
            _Bool scrolled = 0;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                if (ui__scrolls_on_axis(ancestor, axis)) {
                    float shift = 0;
                    float box_end = box_to_reveal->rectangle.position[axis] + box_to_reveal->rectangle.size[axis] + box_to_reveal->reveal_margin[axis];
                    float view_end = ancestor->rectangle.position[axis] + ancestor->rectangle.size[axis] - ancestor->style.padding[ui_side_end(axis)];
                    if (box_end > view_end) shift = box_end - view_end;
                    float box_start = box_to_reveal->rectangle.position[axis] - box_to_reveal->reveal_margin[axis];
                    float view_start = ancestor->rectangle.position[axis] + ancestor->style.padding[ui_side_start(axis)];
                    if (box_start - shift < view_start) shift = box_start - view_start;
                    ancestor->scroll_offset[axis] += shift;
                    scrolled = scrolled || shift > 0 || shift < 0;
                }
            }
            if (scrolled) ancestor->scrolled_at_seconds = ui->seconds;
            if (scrolled) ui__layout_position(ui);
        }
        UI_ASSERT(ancestor_number < UI_MAX_BOX_SLOTS);
    }

    ui->draw_order_count = 0;
    ui__append_to_draw_order(ui, ui->root);
    ui__append_floating_to_draw_order(ui, ui->root);
    int overlay_number = 0;
    for (ui_Box *overlay = ui->root->first_child; overlay != 0 && overlay_number < UI_MAX_BOX_SLOTS; overlay = overlay->next_sibling) {
        overlay_number += 1;
        if (overlay->flags & ui_Flag_FLOATING) {
            ui__append_to_draw_order(ui, overlay);
            ui__append_floating_to_draw_order(ui, overlay);
        }
    }
    UI_ASSERT(overlay_number < UI_MAX_BOX_SLOTS);
}

UI_FUNCTION const float *ui_mouse_position(ui_State *ui) {
    ui->mouse_position_is_read = 1;
    return ui->mouse_position_read_without_redraw_on_move;
}

UI_FUNCTION void ui_move_to_end(ui_Box *box) {
    ui_Box *parent = box->parent;
    _Bool is_last = parent->last_child == box;
    if (!is_last) {
        box->next_sibling->previous_sibling = box->previous_sibling;
        if (box->previous_sibling != 0) box->previous_sibling->next_sibling = box->next_sibling;
        else parent->first_child = box->next_sibling;
        box->previous_sibling = parent->last_child;
        box->next_sibling = 0;
        parent->last_child->next_sibling = box;
        parent->last_child = box;
    }
}

UI_FUNCTION ui_Box *ui_push(ui_State *ui, ui_Flags flags, const char *format, ...) {
    ui_va_list arguments;
    ui_va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, flags, 0, format, arguments);
    ui_va_end(arguments);
    return box;
}

UI_FUNCTION ui_Box *ui_push_styled(ui_State *ui, ui_Flags flags, const ui_Style *style, const char *format, ...) {
    ui_va_list arguments;
    ui_va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, flags, 0, format, arguments);
    ui_va_end(arguments);

    UI_ASSERT(style != 0);
    box->style = *style;

    return box;
}

UI_FUNCTION ui_Box *ui_pushv(ui_State *ui, ui_Flags flags, ui_Box *box_last_frame, const char *format_c, ui_va_list arguments) {
    ui_Box *parent = ui->current_parent;

    const char *display_string = 0;

    ui_Box *box = 0;
    _Bool keyed = format_c != 0;
    _Bool box_is_new = !keyed;
    if (keyed) {
        const char *format = 0;
        int format_length = 0;
        {
            int written = UI_VSNPRINTF(ui->format_buffer, sizeof ui->format_buffer, format_c, arguments);
            UI_ASSERT(written < (int)(sizeof ui->format_buffer));

            format = ui->format_buffer;
            format_length = written;
        }

        _Bool has_marker = 0;
        _Bool has_2_hash_marker = 0;
        _Bool has_3_hash_marker = 0;

        int marker_start = 0;
        for (int i = 0; !has_marker && i < format_length; i += 1) {
            has_marker = format[i] == '#' && format[i + 1] == '#';
            if (has_marker) {
                marker_start = i;
                has_3_hash_marker = format[i + 2] == '#';
                has_2_hash_marker = !has_3_hash_marker;
            }
        }

        int hash_right_start = marker_start;

        hash_right_start += 2 * has_2_hash_marker;

        hash_right_start += 3 * has_3_hash_marker;

        int hash_string_length = 0;
        const char *hash_string = 0;
        int display_and_hash_left_end = marker_start;
        {
            int hash_left_start = display_and_hash_left_end * has_3_hash_marker;
            int hash_cursor = hash_left_start;

            int *written = &hash_string_length;
            while (hash_cursor < display_and_hash_left_end && *written < (int)(sizeof ui->hash_buffer)) {
                ui->hash_buffer[(*written)++] = format[hash_cursor++];
            }

            hash_cursor = hash_right_start;
            while (hash_cursor < format_length) {
                ui->hash_buffer[(*written)++] = format[hash_cursor++];
            }

            UI_ASSERT(*written < (int)(sizeof ui->hash_buffer));
            ui->hash_buffer[*written] = 0;
            hash_string = ui->hash_buffer;
        }

        {
            int display_part_end = has_marker ? display_and_hash_left_end : format_length;
            UI_ASSERT(ui->display_string_used + display_part_end < (int)(sizeof ui->display_string_buffer));

            int *written = &ui->display_string_used;
            display_string = &ui->display_string_buffer[*written];

            for (int i = 0; i < display_part_end; i += 1) {
                ui->display_string_buffer[(*written)++] = format[i];
            }
            ui->display_string_buffer[(*written)++] = 0;
        }

        if (hash_string_length == 0) keyed = 0;

        if (keyed) {
            unsigned hash = 5381;
            for (int i = 0; i < hash_string_length; i += 1) {
                hash += (hash << 5) + (unsigned)(hash_string[i]);
            }

            int hash_slot = ui__keyed_box_hash_slot(ui, hash, hash_string);
            unsigned short box_index = ui->keyed_box_index_from_hash_slot[hash_slot];
            if (box_index != 0) {
                box = &ui->boxes[box_index];
                _Bool already_used_this_frame = box->frame_id == ui->frame_id;
                UI_ASSERT_WITH_MESSAGE(!already_used_this_frame, "two boxes have the key `%s`. Add `##` and other text to the end of one of the labels", hash_string);
            } else {
                int max_used_boxes = UI_MAX_KEYED_BOXES * UI__KEYED_BOXES_MAX_LOAD_PERCENT / 100;
                _Bool have_free_keyed_box = ui->keyed_box_count < max_used_boxes;
                UI_ASSERT(have_free_keyed_box);

                box_is_new = 1;
                box_index = ui->keyed_box_indices_used_then_free[ui->keyed_box_count];
                ui->keyed_box_count += 1;
                ui->keyed_box_index_from_hash_slot[hash_slot] = box_index;
                box = &ui->boxes[box_index];
            }

            if (box_is_new) {
                box->key_hash = hash;
                int i = 0;
                while (i < (int)(sizeof box->hash_string - 1) && hash_string[i] != 0) {
                    box->hash_string[i] = hash_string[i];
                    i += 1;
                }
                UI_ASSERT(i < (int)(sizeof box->hash_string));
                box->hash_string[i] = 0;
            }
        }
    }

    if (!keyed) {
        _Bool have_free_unkeyed_slot = ui->per_frame_unkeyed_boxes_index > UI_MAX_KEYED_BOXES;
        UI_ASSERT(have_free_unkeyed_slot);
        box = &ui->boxes[--ui->per_frame_unkeyed_boxes_index];
        box_is_new = 1;
    }
    if (keyed) ui->keyed_boxes_pushed_this_frame += 1;

    if (box_last_frame != 0) {
        _Bool was_built_last_frame = !box_is_new && box->frame_id + 1 == ui->frame_id;
        *box_last_frame = was_built_last_frame ? *box : (ui_Box){0};
    }
    box->flags = flags;
    box->children_are_disabled = ui->current_parent != 0 && ui->current_parent->children_are_disabled;
    _Bool is_disabled = ui->new_boxes_are_disabled || box->children_are_disabled;
    if (is_disabled) box->flags |= ui_Flag_DISABLED_BUT_SWALLOWS_INPUT;
    if (box->children_are_disabled) box->flags |= ui_Flag_IGNORES_MOUSE;

    {
        box->display_string = 0;
        box->size[ui_X] = (ui_Size){0};
        box->size[ui_Y] = (ui_Size){0};
        box->float_offset_from_parent_top_left[ui_X] = 0;
        box->float_offset_from_parent_top_left[ui_Y] = 0;
        box->offset_from_layout[ui_X] = 0;
        box->offset_from_layout[ui_Y] = 0;
        box->style = (ui_Style){0};
        box->user_data = 0;
        box->size_group[ui_X] = 0;
        box->size_group[ui_Y] = 0;
        box->shown_from = 0;
        box->shown_until = 0;
        box->stacks_from = 0;
        box->size_starts_along_parent = 0;
        box->stretches_children_when_stacked = 0;
        box->fills_from = 0;
        box->baseline_from_top = 0;
        box->compactness_group = 0;
        box->shared_hash = 0;
        box->compactness_is_forced = 0;
        box->layout_is_part_of_content = 0;
        box->takes_long_press = 0;
        box->finger_slides_inside = 0;
        box->text_width = -1.f;
        box->parent = 0;
        box->previous_sibling = 0;
        box->next_sibling = 0;
        box->first_child = 0;
        box->last_child = 0;
    }

    if (box_is_new) {
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            box->scroll_offset[axis] = 0;
            box->scroll_pull[axis] = 0;
            box->reveal_margin[axis] = 0;
            box->min_size[axis] = 0;
            box->content_min_size[axis] = 0;
            box->min_size_is_from_children[axis] = 0;
            box->content_size[axis] = 0;
            box->text_position[axis] = 0;
        }
        box->scrolled_at_seconds = ui->seconds;
        box->seconds_hovered = 0;
        box->compactness = 0;
        box->text_width_min = 0;
        box->text_measurement = (ui_Text_Measurement){0};
        box->text_wrap_width = 0;
        box->text_cut_length = -1;
        box->rectangle = (ui_Rectangle){0};
        box->clip_rectangle = (ui_Rectangle){0};
        box->rounded_clip_rectangle = (ui_Rectangle){0};
        box->rounded_clip_radius = 0;
        box->rounded_clip_square_corners = 0;
    }

    box->parent = parent;
    if (parent == 0) UI_ASSERT(ui->root == 0);
    if (ui->root == 0) {
        UI_ASSERT(parent == 0);

        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            box->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[axis] };
        }

        ui->root = box;
        ui->current_parent = box;
    }

    box->display_string = display_string;
    if (display_string == 0 || display_string[0] == 0) box->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;

    if (box->parent != 0) {
        if (box->parent->first_child == 0) {
            UI_ASSERT(box->parent->last_child == 0);
            box->parent->first_child = box;
            box->parent->last_child = box;
        } else {
            UI_ASSERT(box->parent->last_child != 0);
            box->parent->last_child->next_sibling = box;
            box->previous_sibling = box->parent->last_child;
            box->parent->last_child = box;
        }
    }

    if (box->flags & UI_FLAG_ANY_INTERACTABLE) UI_ASSERT(box->hash_string[0] != 0);

    if (box->flags & UI_FLAG_ANY_INTERACTABLE) {
        for (int i = 0; i < UI_SIGNAL_COUNT; i += 1) box->flags |= (ui_Flags)((unsigned)(box == ui->signal_boxes[i]) << (UI_SIGNAL_FIRST_BIT + i));
        if (!(box->flags & ui_Flag_HOVERABLE)) box->flags &= ~(ui_Flags)ui_Flag_HOVERED;

        ui->interacted_this_frame |= !!(box->flags & UI_FLAG_ANY_INTERACTION);
    }

    box->frame_id = ui->frame_id;
    return box;
}

UI_FUNCTION void ui_request_frame(ui_State *ui, double seconds_from_now) {
    double seconds = ui->seconds + (seconds_from_now > 0 ? seconds_from_now : 0);
    _Bool is_earlier = ui->frame_requested_seconds == 0.0 || seconds < ui->frame_requested_seconds;
    if (is_earlier) ui->frame_requested_seconds = seconds;
}

UI_FUNCTION ui_Rectangle ui_rest_rectangle_after_drawing(ui_State *ui) {
    unsigned long long layout_hash = 14695981039346656037ull;
    for (int i = 0; i < ui->draw_order_count; i += 1) {
        ui_Box *box = ui->draw_order[i];
        _Bool is_keyed = box->hash_string[0] != 0;
        if (is_keyed) {
            const void *field_data[] = { &box->rectangle, &box->clip_rectangle, &box->rounded_clip_rectangle, box->content_size, &box->key_hash };
            int field_sizes[] = { (int)sizeof box->rectangle, (int)sizeof box->clip_rectangle, (int)sizeof box->rounded_clip_rectangle, (int)sizeof box->content_size, (int)sizeof box->key_hash };
            
            for (int field = 0; field < (int)(sizeof field_sizes / sizeof field_sizes[0]); field += 1) {
                const unsigned char *bytes = field_data[field];
                for (int b = 0; b < field_sizes[field]; b += 1) layout_hash = (layout_hash ^ bytes[b]) * 1099511628211ull;
            }
        }
    }
    _Bool layout_changed = layout_hash != ui->layout_hash;
    ui->layout_hash = layout_hash;

    int top_box_draw_index = ui__top_box_draw_index(ui);
    ui_Box *top_box = top_box_draw_index >= 0 ? ui->draw_order[top_box_draw_index] : 0;
    _Bool box_under_mouse_changed = top_box != ui->top_box_under_mouse;
    if (layout_changed || box_under_mouse_changed) ui_request_frame(ui, 0);

    static const float plane_extent = 1e30f;
    ui_Rectangle rest = { .position = { -plane_extent, -plane_extent }, .size = { 2 * plane_extent, 2 * plane_extent } };
    if (top_box != 0) {
        rest = ui__rectangle_intersection(top_box->rectangle, top_box->clip_rectangle);
        ui_Rectangle rounded_rectangles[2] = { top_box->rectangle, top_box->rounded_clip_rectangle };
        float radii[2] = { top_box->style.border_radius, top_box->rounded_clip_radius };
        for (int i = 0; i < 2; i += 1) {
            float radius = radii[i] > 0 ? radii[i] : 0;
            ui_Rectangle inside = rounded_rectangles[i];
            float mouse_from_left = ui->mouse_position_read_without_redraw_on_move[ui_X] - inside.position[ui_X];
            _Bool mouse_is_between_corner_columns = mouse_from_left >= radius && mouse_from_left < inside.size[ui_X] - radius;
            ui_Axis inset_axis = mouse_is_between_corner_columns ? ui_X : ui_Y;
            inside.position[inset_axis] += radius;
            inside.size[inset_axis] -= 2 * radius;
            _Bool limits_rest = i == 0 || radius > 0;
            if (limits_rest) rest = ui__rectangle_intersection(rest, inside);
        }
    }

    for (int i = top_box_draw_index + 1; i < ui->draw_order_count; i += 1) {
        ui_Box *box = ui->draw_order[i];
        ui_Rectangle hit_area = ui__rectangle_intersection(box->rectangle, box->clip_rectangle);
        ui_Rectangle overlap = ui__rectangle_intersection(rest, hit_area);
        _Bool overlaps = overlap.size[ui_X] > 0 && overlap.size[ui_Y] > 0;
        if (overlaps) {
            ui_Rectangle best = rest;
            best.size[ui_X] = 0;
            best.size[ui_Y] = 0;
            float best_area = -1;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                ui_Rectangle before = rest;
                float hit_start = hit_area.position[axis];
                before.size[axis] = hit_start - rest.position[axis];
                ui_Rectangle after = rest;
                float hit_end = hit_area.position[axis] + hit_area.size[axis];
                after.position[axis] = hit_end;
                float rest_end = rest.position[axis] + rest.size[axis];
                after.size[axis] = rest_end - hit_end;
                float mouse = ui->mouse_position_read_without_redraw_on_move[axis];
                float before_area = before.size[ui_X] * before.size[ui_Y];
                _Bool takes_before = mouse < hit_start && before_area > best_area;
                if (takes_before) {
                    best = before;
                    best_area = before_area;
                }
                float after_area = after.size[ui_X] * after.size[ui_Y];
                _Bool takes_after = mouse >= hit_end && after_area > best_area;
                if (takes_after) {
                    best = after;
                    best_area = after_area;
                }
            }
            rest = best;
        }
    }

    _Bool finger_is_down = !ui->hover_is_supported && ui->mouse_down[ui_Mouse_Button_LEFT];
    if (ui->mouse_position_is_read || finger_is_down) rest = (ui_Rectangle){0};
    return rest;
}

UI_FUNCTION void ui_reveal(ui_State *ui, ui_Box *box) {
    UI_ASSERT(ui->box_to_reveal_count < UI_MAX_BOXES_TO_REVEAL);
    ui->boxes_to_reveal[ui->box_to_reveal_count] = box;
    ui->box_to_reveal_count += 1;
}

UI_FUNCTION int ui_set_disabled(ui_State *ui, int disabled) {
    int previous_disabled = ui->new_boxes_are_disabled;
    ui->new_boxes_are_disabled = !!disabled;
    return previous_disabled;
}

UI_FUNCTION void ui_show_press(ui_State *ui, ui_Box *box) {
    ui->shown_press_box = box;
    ui->shown_press_until_seconds = ui->seconds + ui__press_shown_seconds_min;
}

UI_FUNCTION ui_Box *ui_set_parent(ui_State *ui, ui_Box *parent) {
    UI_ASSERT(parent != 0);
    UI_ASSERT(ui->current_parent != 0);
    ui_Box *previous_parent = ui->current_parent;
    ui->current_parent = parent;
    return previous_parent;
}

UI_FUNCTION ui_Box *ui_spacer(ui_State *ui) {
    ui_Box *box = ui_push(ui, 0, 0);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

#endif // UI_IMPLEMENTATION
