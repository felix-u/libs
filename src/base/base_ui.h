#if !defined(BASE_UI_H)
#define BASE_UI_H

META(applies_to = ui__memset: allow_ignored_result)
META(applies_to = ui_push_styled: allow_ignored_result)
META(applies_to = ui_set_disabled: allow_ignored_result)
META(applies_to = ui_set_parent: allow_ignored_result)
META(applies_to = ui_spacer: allow_ignored_result)
#define UI_FUNCTION static
#define UI_DISPLAY_STRING_BUFFER_SIZE 32768
#define UI_MAX_BOX_SLOTS_EXPONENT 13
#define UI_TEXT_ELLIPSIS BASE_UTF8_CHAR_ELLIPSES
#define ui_va_list va_list
#define ui_va_start va_start
#define ui_va_end va_end
#include "base/ui.h"
_Static_assert((u32)ui_Corner_Flag_TOP_LEFT == 1 << (u32)Corner_TOP_LEFT && (u32)ui_Corner_Flag_TOP_RIGHT == 1 << (u32)Corner_TOP_RIGHT && (u32)ui_Corner_Flag_BOTTOM_LEFT == 1 << (u32)Corner_BOTTOM_LEFT && (u32)ui_Corner_Flag_BOTTOM_RIGHT == 1 << (u32)Corner_BOTTOM_RIGHT, "square corner flags index the Corner enum");

typedef u8 Base_UI_Draw;
enum {
    Base_UI_Draw_NONE = 0,
    Base_UI_Draw_GRADIENT,
    Base_UI_Draw_SEPARATOR_ETCHED,
    Base_UI_Draw_SEGMENT,
    Base_UI_Draw_CHECKBOX,
    Base_UI_Draw_POPUP_BUTTON,
    Base_UI_Draw_STEPPER,
    Base_UI_Draw_SLIDER,
    Base_UI_Draw_RADIO_BUTTON,
    Base_UI_Draw_TAB_VIEW,
    Base_UI_Draw_LIST_ROWS_STRIPED,
    Base_UI_Draw_ICON,
    Base_UI_Draw_TEXTURE,
    Base_UI_Draw_PROGRESS_BAR,
    Base_UI_Draw_SPINNER,
    Base_UI_Draw_SWITCH,
    Base_UI_Draw_PICK_ONE,
    Base_UI_Draw_LINES_BETWEEN_ROWS,
    Base_UI_Draw_SCROLL_FADE,
    Base_UI_Draw_CUSTOM,
};

#if !PLATFORM_NONE
    static void app_ui_box_draw(Platform *platform, ui_Box *box, V4 rectangle, Rectangle_Clip clip);
#endif

typedef u8 Base_UI_Button_Role;
enum {
    Base_UI_Button_Role_NONE,
    Base_UI_Button_Role_DEFAULT, // linked to return
    Base_UI_Button_Role_CANCEL, // linked to escape
    Base_UI_Button_Role_STRONG,
    Base_UI_Button_Role_DEFAULT_AND_CANCEL, // linked to return and escape
    Base_UI_Button_Role_DESTROYS,
};

typedef u8 Base_UI_Push_Button_Look;
enum {
    Base_UI_Push_Button_Look_PLAIN,
    Base_UI_Push_Button_Look_DEFAULT,
    Base_UI_Push_Button_Look_INSET,

    Base_UI_Push_Button_Look_COUNT,
};


typedef struct {
    f32 font_size;
    f32 small_font_size;
    f32 menu_font_size;
    f32 focus_ring_width;
    f32 push_button_minimum_width;
    f32 push_button_padding_horizontal;
    f32 push_button_padding_vertical;
    f32 push_button_radius;
    f32 push_button_press_zoom;
    f32 bezel_gradient_padding;
    f32 bezel_none_popup_padding_left;
    f32 bezel_none_popup_padding_right;
    f32 bezel_textured_radius;
    f32 checkbox_size;
    f32 checkbox_radius;
    f32 checkbox_label_gap;
    f32 checkbox_padding_vertical;
    f32 checkbox_padding_right;
    f32 radio_button_size;
    f32 radio_button_inset;
    f32 radio_button_dot_size;
    f32 radio_button_label_gap;
    f32 radio_button_padding_horizontal;
    f32 radio_button_padding_vertical;
    f32 radio_button_stack_gap;
    f32 column_header_padding_left;
    f32 column_header_gap;
    f32 column_header_sort_arrow_width;
    f32 column_header_sort_arrow_height;
    f32 column_header_sort_arrow_padding;
    f32 column_headers_height;
    f32 column_minimum_width;
    f32 column_resize_handle_width;
    f32 list_row_padding_horizontal;
    f32 source_list_header_font_size;
    f32 source_list_header_padding_left;
    f32 source_list_header_padding_top;
    f32 source_list_header_padding_bottom;
    f32 list_row_padding_vertical;
    f32 list_row_gap;
    f32 list_stripe_height;
    f32 list_radius;
    f32 disclosure_padding_left;
    f32 disclosure_padding_right;
    f32 disclosure_padding_vertical;
    f32 disclosure_gap;
    f32 disclosure_radius;
    f32 disclosure_triangle_breadth;
    f32 disclosure_triangle_length;
    f32 disclosure_triangle_room;
    f32 document_tab_padding;
    f32 document_tab_close_size;
    f32 document_tab_close_offset;
    f32 document_tab_cross_size;
    f32 document_tabs_height;
    f32 document_tabs_add_width;
    f32 document_tabs_plus_size;
    f32 popup_row_gap;
    f32 popup_row_padding_along;
    f32 popup_row_padding_across;
    f32 popup_button_padding_left;
    f32 popup_button_padding_right;
    f32 popup_button_gap;
    f32 popup_arrows_strong_background_width;
    f32 popup_arrow_width;
    f32 popup_arrow_height;
    f32 pull_down_arrow_width;
    f32 pull_down_arrow_height;
    f32 popup_arrow_gap;
    f32 popup_arrow_area_width;
    f32 popup_arrow_inset_when_left;
    f32 combo_box_arrow_width;
    f32 text_field_padding_horizontal;
    f32 text_field_padding_vertical;
    f32 menu_padding_vertical;
    f32 menu_radius;
    f32 menu_shadow_offset;
    f32 menu_shadow_blur;
    f32 menu_scroll_arrow_length;
    f32 menu_scroll_arrow_breadth;
    f32 menu_bar_height;
    f32 menu_bar_title_inset;
    f32 menu_bar_title_padding;
    f32 menu_row_padding_left;
    f32 menu_row_padding_right;
    f32 menu_row_padding_vertical;
    f32 menu_check_column_width;
    f32 menu_check_mark_width;
    f32 menu_check_mark_height;
    f32 menu_shortcut_gap;
    f32 menu_separator_padding;
    f32 menu_submenu_overlap;
    f32 menu_submenu_arrow_size;
    f32 tab_toolbar_padding_horizontal;
    f32 tab_toolbar_padding_top;
    f32 tab_toolbar_padding_bottom;
    f32 tab_toolbar_gap;
    f32 tab_toolbar_radius;
    f32 tab_view_padding_top;
    f32 tab_view_radius;
    f32 tab_view_content_padding;
    f32 group_box_padding;
    f32 form_label_gap;
    f32 form_label_gap_above;
    f32 segment_padding_horizontal;
    f32 help_tag_offset_below_mouse;
    f32 slider_readout_offset_above;
    f32 slider_width;
    f32 slider_knob_size;
    f32 slider_track_height;
    f32 slider_track_border_width;
    f32 slider_tick_area_height;
    f32 slider_tick_gap;
    f32 slider_tick_length;
    f32 slider_pointed_knob_width;
    f32 slider_pointed_knob_height;
    f32 slider_pointed_knob_rise;
    f32 split_divider_handle_size;
    f32 scroll_bar_thickness;
    f32 scroll_thumb_inset_along;
    f32 scroll_thumb_inset_across;
    f32 scroll_thumb_minimum_length;
    f32 scroll_arrow_icon_length;
    f32 scroll_arrow_icon_breadth;
    f32 stepper_width;
    f32 stepper_height;
    f32 stepper_arrow_width;
    f32 stepper_arrow_height;
    f32 spinner_size;
    f32 switch_width;
    f32 switch_height;
    f32 switch_knob_inset;
    f32 progress_bar_height;
    f32 progress_bar_radius;
    f32 window_radius;
    f32 window_shadow_offset;
    f32 window_shadow_blur;
    f32 window_shadow_spread;
    f32 window_resize_grab_outside;
    f32 window_resize_grab_inside;
    f32 window_title_bar_padding_horizontal;
    f32 window_title_bar_padding_vertical;
    f32 window_close_button_size;
    f32 window_close_glyph_size;
    f32 title_bar_height;
    f32 title_bar_button_width;
    f32 title_bar_glyph_size;
    f32 toolbar_padding_horizontal;
    f32 window_edge_padding;
    f32 toolbar_padding_top;
    f32 toolbar_padding_bottom;
    f32 toolbar_gap;
    f32 toolbar_pull_down_padding_left;
    f32 toolbar_pull_down_padding_right;
    f32 window_content_padding_horizontal;
    f32 window_content_padding_top;
    f32 window_content_padding_bottom;
    f32 window_content_gap;
} Base_UI_Metrics;

typedef u8 Base_UI_Material_Color;
enum {
    Base_UI_Material_Color_BASE,
    Base_UI_Material_Color_BORDER_TOP,
    Base_UI_Material_Color_BORDER_BOTTOM,
    Base_UI_Material_Color_GLOW,
    Base_UI_Material_Color_COUNT,
};

typedef struct {
    f32 corner_radius;
    f32 corner_radius_for_finger;

    f32 transparency;
    f32 background_blur;

    f32 highlight;
    f32 highlight_at_middle;
    f32 highlight_softness;
    f32 highlight_height;
    bool highlight_is_inset;
    f32 glow_start;
    f32 rim;
    f32 inner_shadow;
    f32 inner_shadow_from_sides;
    f32 inner_shadow_size;
    f32 bottom_light;
    f32 bottom_light_size;

    f32 border;
    f32 border_width;
    f32 shadow;
    f32 coloured_shadow;

    bool border_is_horizontal_only;
    bool border_sides_are_constant;
    f32 border_side_blend;
} Base_UI_Material;

typedef u8 Base_UI_Slider_Flags;
enum { Base_UI_Slider_Flag_HIDES_READOUT = 1 << 0 };

typedef u8 Base_UI_Material_Part;
enum {
    Base_UI_Material_Part_NONE,
    Base_UI_Material_Part_PLAIN,
    Base_UI_Material_Part_STRONG,
    Base_UI_Material_Part_STRONG_PULSING,
    Base_UI_Material_Part_BOX_COLOR,
    Base_UI_Material_Part_DESTROYS,
    Base_UI_Material_Part_SCROLL_THUMB,
    Base_UI_Material_Part_INSET,
    Base_UI_Material_Part_INSET_TEXTURED,
    Base_UI_Material_Part_SELECTION,
    Base_UI_Material_Part_PANEL,
    Base_UI_Material_Part_MENU,
    Base_UI_Material_Part_SCROLL_TROUGH,
    Base_UI_Material_Part_SCROLL_ARROW,
};

typedef struct {
    V4 rectangle;
    Rectangle_Clip clip;
    f32 corner_radii[Corner_COUNT];
    u32 base_color;
    u32 border_top_color;
    u32 border_bottom_color;
    u32 glow_color;
    f32 border_strength;
    bool is_pressed;
    f32 bottom_point_height;
    bool is_lit_from_left;
    bool has_strong_style;
    const Base_UI_Material *material;
    const GPU_Shader *material_shader;
    V4 blur_area;
    f32 blur_radius;
    u64 blur_key;
    bool blur_is_drawn;
} Base_UI_Material_Draw;

typedef u8 Base_UI_Material_Kind;
enum {
    Base_UI_Material_Kind_NONE,

    Base_UI_Material_Kind_CONTROL_PLAIN,
    Base_UI_Material_Kind_CONTROL_STRONG,
    Base_UI_Material_Kind_SCROLL_BAR,
    Base_UI_Material_Kind_INSET,
    Base_UI_Material_Kind_INSET_TEXTURED,
    Base_UI_Material_Kind_SELECTION,
    Base_UI_Material_Kind_PANEL,
    Base_UI_Material_Kind_MENU,
    Base_UI_Material_Kind_SCROLL_TROUGH,
    Base_UI_Material_Kind_SCROLL_ARROW,

    Base_UI_Material_Kind_COUNT,
};

typedef struct {
    f32 checked_lightening;
    f32 default_button_pulse;
    bool default_button_stays_while_other_held;
    bool plain_turns_strong_when_pressed;
    bool popup_arrows_have_strong_background;
    f32 textured_divider_inset;
} Base_UI_Theme_Controls;

typedef u8 Base_UI_Color;
enum {
    Base_UI_Color_NONE,
    Base_UI_Color_BEZEL_GRADIENT,
    Base_UI_Color_BEZEL_GRADIENT_BORDER,
    Base_UI_Color_BEZEL_GRADIENT_PRESSED,
    Base_UI_Color_BEZEL_TEXTURED,
    Base_UI_Color_BEZEL_TEXTURED_BORDER,
    Base_UI_Color_BEZEL_TEXTURED_DISABLED,
    Base_UI_Color_BEZEL_TEXTURED_PRESSED,
    Base_UI_Color_CHECK_MARK,
    Base_UI_Color_COLUMN_HEADERS_BOTTOM,
    Base_UI_Color_COLUMN_HEADERS_LINE,
    Base_UI_Color_COLUMN_HEADERS_TOP,
    Base_UI_Color_COLUMN_HEADER_BOTTOM,
    Base_UI_Color_COLUMN_HEADER_SEPARATOR,
    Base_UI_Color_COLUMN_HEADER_SEPARATOR_SORTED,
    Base_UI_Color_COLUMN_HEADER_TOP,
    Base_UI_Color_COLUMN_HEADER_TOP_PRESSED,
    Base_UI_Color_COMBO_BOX_DIVIDER,
    Base_UI_Color_COMBO_BOX_FIELD,
    Base_UI_Color_CONTROL,
    Base_UI_Color_CONTROL_BORDER,
    Base_UI_Color_CONTROL_DISABLED,
    Base_UI_Color_CONTROL_DISABLED_BORDER,
    Base_UI_Color_CONTROL_PRESSED,
    Base_UI_Color_DISCLOSURE_TRIANGLE,
    Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED,
    Base_UI_Color_DOCUMENT_TABS_ADD_TEXT,
    Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED,
    Base_UI_Color_DOCUMENT_TABS_BOTTOM,
    Base_UI_Color_DOCUMENT_TABS_TOP,
    Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED,
    Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT,
    Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM,
    Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT,
    Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP,
    Base_UI_Color_DOCUMENT_TAB_SEPARATOR,
    Base_UI_Color_DOCUMENT_TAB_TEXT,
    Base_UI_Color_EMBOSS_HIGHLIGHT,
    Base_UI_Color_EMBOSS_SHADOW,
    Base_UI_Color_FOCUS_RING,
    Base_UI_Color_HELP_TAG_BACKGROUND,
    Base_UI_Color_HELP_TAG_BORDER,
    Base_UI_Color_HELP_TAG_SHADOW,
    Base_UI_Color_HELP_TAG_TEXT,
    Base_UI_Color_INDICATOR_BORDER,
    Base_UI_Color_INDICATOR_BORDER_BOTTOM,
    Base_UI_Color_INDICATOR_BORDER_TOP,
    Base_UI_Color_INDICATOR_CHECKED,
    Base_UI_Color_INDICATOR_CHECKED_BORDER,
    Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM,
    Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP,
    Base_UI_Color_INDICATOR_CHECKED_BOTTOM,
    Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM,
    Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP,
    Base_UI_Color_INDICATOR_CHECKED_TOP,
    Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM,
    Base_UI_Color_LIST_BACKGROUND,
    Base_UI_Color_LIST_BORDER,
    Base_UI_Color_LIST_INSERTION,
    Base_UI_Color_LIST_INSERTION_CIRCLE,
    Base_UI_Color_LIST_SELECTION_BOTTOM,
    Base_UI_Color_BUTTON_DESTROYS,
    Base_UI_Color_LIST_SELECTION_FLAT,
    Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE,
    Base_UI_Color_LIST_SELECTION_SEPARATOR,
    Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE,
    Base_UI_Color_LIST_SELECTION_TOP,
    Base_UI_Color_LIST_STRIPE,
    Base_UI_Color_MATERIAL_HIGHLIGHT_TOP,
    Base_UI_Color_MENU,
    Base_UI_Color_MENU_BAR,
    Base_UI_Color_MENU_BAR_BOTTOM,
    Base_UI_Color_MENU_BAR_LINE,
    Base_UI_Color_MENU_BORDER,
    Base_UI_Color_MENU_HIGHLIGHT,
    Base_UI_Color_MENU_SEPARATOR,
    Base_UI_Color_MENU_SHADOW,
    Base_UI_Color_PROGRESS_STRIPE_DARK,
    Base_UI_Color_PROGRESS_STRIPE_LIGHT,
    Base_UI_Color_PROGRESS_TRACK_BORDER,
    Base_UI_Color_PROGRESS_TRACK_BOTTOM,
    Base_UI_Color_PROGRESS_TRACK_TOP,
    Base_UI_Color_PUSH_BUTTON_BORDER,
    Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT,
    Base_UI_Color_RADIO_BUTTON_DOT,
    Base_UI_Color_SCROLL_BAR_ARROW,
    Base_UI_Color_SCROLL_BAR_ARROW_BORDER,
    Base_UI_Color_SCROLL_BAR_ARROW_ICON,
    Base_UI_Color_SCROLL_BAR_ARROW_PRESSED,
    Base_UI_Color_SCROLL_BAR_TRACK,
    Base_UI_Color_SEARCH_FIELD,
    Base_UI_Color_SEGMENT_DIVIDER,
    Base_UI_Color_SEGMENT_SELECTED_BORDER,
    Base_UI_Color_SEGMENT_SELECTED_TEXT,
    Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT,
    Base_UI_Color_SELECTION_DISABLED,
    Base_UI_Color_SELECTION_DISABLED_BORDER,
    Base_UI_Color_SELECTION_TEXT,
    Base_UI_Color_SEPARATOR_DARK,
    Base_UI_Color_SEPARATOR_LIGHT,
    Base_UI_Color_SLIDER_TICK,
    Base_UI_Color_SLIDER_TICK_DISABLED,
    Base_UI_Color_SLIDER_TRACK_BORDER,
    Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED,
    Base_UI_Color_SLIDER_TRACK_BOTTOM,
    Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM,
    Base_UI_Color_SLIDER_TRACK_DISABLED_TOP,
    Base_UI_Color_SLIDER_TRACK_SHADOW,
    Base_UI_Color_SLIDER_TRACK_TOP,
    Base_UI_Color_SOURCE_LIST_BOTTOM,
    Base_UI_Color_SOURCE_LIST_TOP,
    Base_UI_Color_SPLIT_DIVIDER,
    Base_UI_Color_TAB_TOOLBAR,
    Base_UI_Color_TAB_TOOLBAR_BORDER,
    Base_UI_Color_TAB_TOOLBAR_PRESSED,
    Base_UI_Color_TAB_VIEW,
    Base_UI_Color_TAB_VIEW_BORDER,
    Base_UI_Color_TEXT,
    Base_UI_Color_TEXTURED_BORDER,
    Base_UI_Color_TEXTURED_BOTTOM,
    Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW,
    Base_UI_Color_TEXTURED_HIGHLIGHT_TOP,
    Base_UI_Color_TEXTURED_TOP,
    Base_UI_Color_TEXT_DISABLED,
    Base_UI_Color_TEXT_SECONDARY,
    Base_UI_Color_TEXT_SELECTION,
    Base_UI_Color_TEXT_STRONG,
    Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED,
    Base_UI_Color_TOOLBAR_LINE,
    Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM,
    Base_UI_Color_UNIFIED_TOOLBAR_LINE,
    Base_UI_Color_UNIFIED_TOOLBAR_TOP,
    Base_UI_Color_WINDOW,
    Base_UI_Color_WINDOW_BORDER,
    Base_UI_Color_WINDOW_SHADOW,
    Base_UI_Color_WINDOW_TITLE,
    Base_UI_Color_WINDOW_TITLE_BAR_LINE,
    Base_UI_Color_WINDOW_TITLE_INACTIVE,

    Base_UI_Color_COUNT,
};

typedef struct {
    animate_Curve dialog_close;
    animate_Curve dialog_open;
    animate_Curve fade_in;
    animate_Curve fade_out;
    animate_Curve focus_arrive;
    animate_Curve focus_glow_fade;
    animate_Curve glide;
    animate_Curve lean_follow;
    animate_Curve lean_release;
    animate_Curve menu_close;
    animate_Curve menu_open;
    animate_Curve selection_back_edge;
    animate_Curve selection_front_edge;
    f32 focus_glow_opacity;
    f32 focus_glow_size;
    f32 lean_distance_max;
    f32 lean_distance_max_of_panel;
    f32 lean_per_distance;
    f32 lean_squeeze;
    f32 lean_trailing_edge;
    f32 marker_growth;
    f32 panel_opaque_from_growth;
    f32 panel_overshoot_max;
    f32 panel_rise_distance;
    f32 selection_pull_max;
    f32 selection_pull_per_distance;
    bool panels_grow_from_source;
} Base_UI_Motion;

typedef struct {
    f32 default_button_pulse_seconds;
    f32 text_scale_from_mouse_sizes;
    f32 text_baseline_below_middle;
    f32 progress_stripe_period_seconds;
    f32 spinner_period_seconds;
    animate_Curve disclosure_triangle_curve;
    animate_Curve switch_knob_curve;
    animate_Curve reorder_curve;
    animate_Curve button_press_curve;
    animate_Curve button_release_curve;
    animate_Curve look_fade_curve;
    Base_UI_Motion motion;
    ui_Style help_tag_style;
    ui_Style push_button_style;
    u32 colors[Base_UI_Color_COUNT];
    u32 material_colors[Base_UI_Material_Kind_COUNT][Base_UI_Material_Color_COUNT];
    Base_UI_Material materials[Base_UI_Material_Kind_COUNT];
    Base_UI_Theme_Controls controls;
    const GPU_Shader *material_shader;
    Base_UI_Metrics metrics;
    bool is_dark;
} Base_UI_Theme;

typedef u8 Base_UI_Tint;
enum {
    Base_UI_Tint_ACCENT,
    Base_UI_Tint_SIGNAL,

    Base_UI_Tint_COUNT,
};

typedef u8 Base_UI_Ink;
enum {
    Base_UI_Ink_FOREGROUND,
    Base_UI_Ink_WHITE,
    Base_UI_Ink_BLACK,
    Base_UI_Ink_CONTENT,
    Base_UI_Ink_CONTROL,
    Base_UI_Ink_ACCENT,
    Base_UI_Ink_BACKGROUND,

    Base_UI_Ink_COUNT,
};

typedef u8 Base_UI_Surface;
enum {
    Base_UI_Surface_BACKGROUND,
    Base_UI_Surface_CONTENT,
    Base_UI_Surface_CONTROL,
    Base_UI_Surface_ACCENT,
    Base_UI_Surface_BLACK,

    Base_UI_Surface_COUNT,
};

typedef struct {
    f32 position;
    f32 chroma;
    f32 hue_offset;
    f32 transparency;
    Base_UI_Tint tint;
    Base_UI_Surface surface;
    Base_UI_Ink ink;
    bool is_chrome;
} Base_UI_Tone;

typedef struct {
    u32 background_color;
    u32 foreground_color;
    u32 accent_color;
    u32 content_color;
    u32 control_color;
    u32 textured_highlight_below_color;
    u32 textured_highlight_top_color;
    u32 material_highlight_top_color;
    u32 list_selection_flat_color;
    u32 button_destroys_color;
    f32 chrome_lightness_offset;
    f32 contrast;
} Base_UI_Theme_Preset_Colors;

typedef struct {
    Base_UI_Tone tones[Base_UI_Color_COUNT];
    Base_UI_Tone material_tones[Base_UI_Material_Kind_COUNT][Base_UI_Material_Color_COUNT];
    Base_UI_Material materials[Base_UI_Material_Kind_COUNT];
    Base_UI_Theme_Controls controls;
    const GPU_Shader *material_shader;
    Base_UI_Metrics metrics;
    Base_UI_Metrics metrics_for_finger;
    Base_UI_Motion motion;
    Base_UI_Motion motion_for_finger;
    bool text_contrast_picks_side;
} Base_UI_Theme_Preset_Style;

typedef struct {
    Base_UI_Theme_Preset_Colors colors_light;
    Base_UI_Theme_Preset_Colors colors_dark;
    Base_UI_Theme_Preset_Style style;
} Base_UI_Theme_Preset;

typedef u8 Base_UI_Appearance;
enum {
    Base_UI_Appearance_SYSTEM,
    Base_UI_Appearance_LIGHT,
    Base_UI_Appearance_DARK,
};

typedef struct {
    ui_Box *button;
    u32 item;
    u32 chosen_item;
    u32 item_count;
    i32 next_row;
    ui_Box *previous_row;
    ui_Box *parent_after_rows;
    ui_Axis axis;
    i32 item_to_check;
    bool is_button_content;
} Base_UI_Popup;

typedef u8 Base_UI_Menu_Item_Flags;
enum {
    Base_UI_Menu_Item_Flag_DISABLED = 1 << 0,
    Base_UI_Menu_Item_Flag_CHECKED  = 1 << 1,
};

typedef struct {
    App_Key key;
    App_Modifiers modifiers;
} Base_UI_Shortcut;

typedef u8 Base_Text_Shortcut_Action;
enum {
    Base_Text_Shortcut_Action_COMMAND = 0,
    Base_Text_Shortcut_Action_PASTE,
    Base_Text_Shortcut_Action_UNDO,
    Base_Text_Shortcut_Action_REDO,
};

typedef struct {
    App_Key key;
    App_Modifiers modifiers;
    text_input_Command command;
    Base_Text_Shortcut_Action action;
    i8 line_step;
    bool steps_page;
    bool is_multi_line_only;
} Base_Text_Shortcut;

typedef u8 Base_UI_Text_Edit_Kind;
enum {
    Base_UI_Text_Edit_Kind_OTHER = 0,
    Base_UI_Text_Edit_Kind_TYPING,
    Base_UI_Text_Edit_Kind_DELETE_BACKWARD,
    Base_UI_Text_Edit_Kind_DELETE_FORWARD,
};

typedef struct {
    u32 start;
    u32 removed_count;
    u32 inserted_count;
    u64 bytes_offset;
    text_input_State before;
    text_input_State after;
    Base_UI_Text_Edit_Kind kind;
} Base_UI_Text_Edit;

// TODO(felix): Reuse history memory.
typedef struct {
    Base_UI_Text_Edit *edits;
    u64 edit_count;
    u64 edit_capacity;
    u64 applied_count;
    char *bytes;
    u64 byte_count;
    u64 byte_capacity;
    u32 text_count_after_last_edit;
    f64 seconds_of_last_edit;
    bool extends_last_edit;
} Base_UI_Text_History;

typedef u8 Base_UI_Text_Field_Flags;
enum {
    Base_UI_Text_Field_Flag_MULTI_LINE    = 1 << 0,
    Base_UI_Text_Field_Flag_SEARCH        = 1 << 1,
    Base_UI_Text_Field_Flag_BORDERLESS    = 1 << 2,
    Base_UI_Text_Field_Flag_BUTTON_HEIGHT = 1 << 3,
    Base_UI_Text_Field_Flag_COMBO_BOX     = 1 << 4,
};

typedef struct {
    f32 first_line_head_indent;
    f32 head_indent;
    f32 tail_indent;
    ui_Align alignment; // TODO(felix): justification
    f32 default_tab_interval;
    const f32 *tab_stops;
    u32 tab_stop_count;
} Base_UI_Paragraph_Style;

typedef struct {
    char *buffer;
    u32 capacity;
    u32 count;
    Base_UI_Text_Field_Flags flags;
    text_input_Flags text_input_flags;
    const char *placeholder;
    ui_Style text_style;
    Base_UI_Paragraph_Style paragraph;
    text_input_State state;
    Base_UI_Text_History history;
    f32 scroll[ui_Axis_COUNT];
    u8 press_count;
    f64 last_press_seconds;
    f64 caret_shown_since_seconds;
    bool finger_moves_caret;
    bool context_menu_is_open;
    bool takes_focus;
    bool press_keeps_focus;
    bool search_covers_toolbar;
} Base_UI_Text_Field;

typedef struct {
    ui_Box *box;
    bool changed;
    bool submitted;
    bool is_focused;
} Base_UI_Text_Field_Result;

typedef struct {
    Base_UI_Text_Field field;
    const char *title;

    ui_Box *box;
    bool list_is_shown;
    bool changed;
    bool submitted;
    bool is_focused;

    bool is_open;
    bool list_is_filtered;
    bool list_is_above;
    bool highlight_is_revealed;
    bool highlight_is_chosen;
    bool highlights_value;
    i32 highlighted_row;
    u32 row_count;
    f32 mouse_position_before[ui_Axis_COUNT];
    ui_Box *arrow;
    ui_Box *list_layer;
    ui_Box *list_frame;
    ui_Box *rows;
} Base_UI_Combo_Box;

typedef struct {
    ui_Box *box;
    const char *value;
    bool is_highlighted;
    bool is_chosen;
} Base_UI_Combo_Box_Row;

enum { BASE_UI_TOKEN_ENTRY_CAPACITY = 128 };

typedef struct {
    char *tokens;
    u32 tokens_capacity;
    u32 tokens_count;
    const char *placeholder;
    ui_Style text_style;
    bool has_selected_token;
    u32 selected_token;
    char entry_buffer[BASE_UI_TOKEN_ENTRY_CAPACITY];
    Base_UI_Text_Field entry;
} Base_UI_Token_Field;

typedef struct {
    Base_UI_Popup popup;
    u32 next_item;
    u32 level;
    u64 chain_id;
    bool is_open;
} Base_UI_Menu;

typedef struct {
    ui_Box *box;
    ui_Box *icon;
    ui_Box *icon_large;
    ui_Box *label;
    ui_Box *label_short;
} Base_UI_Button_Icon;

typedef struct {
    const char *label;
    const char *label_short;
    const char *explanation;
    Icon_Id icon;
} Base_UI_Choice;

typedef u8 Base_UI_Choice_Place;
enum {
    Base_UI_Choice_Place_SEGMENT,
    Base_UI_Choice_Place_BUTTON,
    Base_UI_Choice_Place_BUTTON_WIDTH,
    Base_UI_Choice_Place_MENU_ROW,
    Base_UI_Choice_Place_SIDEBAR,
    Base_UI_Choice_Place_SIDEBAR_NARROW,
    Base_UI_Choice_Place_BAR,
    Base_UI_Choice_Place_RADIO_ROW,
};

typedef struct {
    ui_Box *box;
    const Base_UI_Choice *choice;
    Icon_Id icon;
    u32 item;
    Base_UI_Choice_Place place;
    u32 shared_hash;
    bool is_selected;
} Base_UI_Choice_Slot;

enum { BASE_UI_RADIO_LIST_COUNT_MAX = 7 };

typedef struct {
    ui_Box *box;
    ui_Box *below[BASE_UI_RADIO_LIST_COUNT_MAX];
    Base_UI_Choice_Slot slots[BASE_UI_RADIO_LIST_COUNT_MAX];
    u32 slot_count;
    bool changed;
} Base_UI_Radio_List;

typedef struct {
    const char *label;
    f32 size;
    f32 size_min;
    bool is_shown;
} Base_UI_Pane;

enum { BASE_UI_PANE_COUNT_MAX = 8 };

typedef struct {
    ui_Box *box;
    ui_Box *content[BASE_UI_PANE_COUNT_MAX];
    Base_UI_Button_Icon back[BASE_UI_PANE_COUNT_MAX];
    bool changed;
} Base_UI_Panes;

typedef struct {
    ui_Box *box;
    ui_Box *segments;
    ui_Box *button;
    bool changed;

    Base_UI_Choice_Slot *slots;
    u32 slot_count;
    Base_UI_Popup popup;
    ui_Box *labels;
    u32 selected_before;
} Base_UI_Pick_One;

typedef struct {
    ui_Box *box;
    ui_Box *content;
    Base_UI_Pick_One bar;
    bool changed;
} Base_UI_Tabs;

typedef struct {
    ui_Box *box;
    ui_Box *title;
    ui_Box *content;
} Base_UI_Group;

typedef struct {
    ui_Box *box;
    Base_UI_Menu more;
    ui_Box *covering_search_field;
    ui_Box *covering_search_cancel;
} Base_UI_Toolbar;

typedef struct {
    ui_Box *box;
    ui_Box *content;
    ui_Box *content_width_beside_sidebar;
    bool changed;

    Base_UI_Choice_Slot *slots;
    u32 slot_count;
    Base_UI_Toolbar bar;
} Base_UI_Sections;

typedef struct {
    ui_Box *box;
    ui_Box *title_row;
    Base_UI_Menu menu;
} Base_UI_Menu_Submenu_Row;

typedef struct {
    ui_Box *box;
    bool is_chosen;
} Base_UI_Menu_Row;

enum { BASE_UI_DIALOG_COUNT_MAX = 4 };

typedef u8 Base_UI_Alert_Flags;
enum {
    Base_UI_Alert_Flag_DESTROYS = 1 << 0,
};

typedef struct {
    ui_Box *frame;
    ui_Box *content;
    ui_Box *buttons_extra;
    ui_Box *cancel;
    ui_Box *confirm;
    bool is_shown;
    bool is_confirmed;
} Base_UI_Dialog;

typedef struct {
    ui_Box *frame;
    ui_Box *content;
    bool is_shown;
    bool is_at_window_bottom;
} Base_UI_Popover;

typedef struct {
    const char *title;
    const char *message;
    f32 main_width_min;
    f32 width_min;
    f32 width;
    bool is_hidden;

    ui_Box *main;
    ui_Box *content;

    bool popover_is_open;
} Base_UI_Inspector;

typedef struct {
    const char *text;
    f32 fraction;
    bool fraction_is_unknown;
    bool can_be_cancelled;

    bool is_cancelled;

    u64 frame_id_of_last_build;
    f64 seconds_at_start;
} Base_UI_Progress;

typedef struct {
    const char *text;
    f32 fraction;
    f32 attention_fraction;
    f32 critical_fraction;
    bool low_is_bad;
} Base_UI_Level;

typedef u8 Base_UI_Date_Time_Flags;
enum {
    Base_UI_Date_Time_Flag_DATE = 1 << 0,
    Base_UI_Date_Time_Flag_TIME = 1 << 1,
};

typedef u8 Base_UI_Date_Time_Part;
enum {
    Base_UI_Date_Time_Part_YEAR,
    Base_UI_Date_Time_Part_MONTH,
    Base_UI_Date_Time_Part_DAY,
    Base_UI_Date_Time_Part_HOUR,
    Base_UI_Date_Time_Part_MINUTE,

    Base_UI_Date_Time_Part_COUNT,
};

typedef struct {
    Time_Calendar value;
    Time_Calendar min;
    Time_Calendar max;
    Base_UI_Date_Time_Flags flags;
    bool popover_is_open;
    Base_UI_Date_Time_Part typed_part;
    u8 typed_digit_count;
    i32 typed_number;
    i32 shown_year;
    i32 shown_month;
} Base_UI_Date_Time;

typedef struct {
    ui_Box *frame;
    ui_Box *content;
} Base_UI_Scroll_View;

typedef u8 Base_UI_Window_Flags;
enum {
    Base_UI_Window_Flag_MODAL = 1 << 0,
};

typedef struct {
    f32 position[ui_Axis_COUNT];
    f32 size[ui_Axis_COUNT];
    f32 minimum_size[ui_Axis_COUNT];
    f32 grab_offset[ui_Axis_COUNT];
    f32 position_at_press[ui_Axis_COUNT];
    f32 size_at_press[ui_Axis_COUNT];
    i32 resize_sides[ui_Axis_COUNT];
    bool is_open;
} Base_UI_Window;

enum { BASE_UI_INDEX_NONE = -1 };

// TODO(felix): Use the Command key for these on the Mac.
typedef u8 Base_UI_List_Flags;
enum {
    Base_UI_List_Flag_FOCUS_RING       = 1 << 0,
    Base_UI_List_Flag_ROWS_REORDERABLE = 1 << 1,
    Base_UI_List_Flag_ROWS_STRIPED     = 1 << 2,
    Base_UI_List_Flag_SELECTION_FLAT   = 1 << 3,
    Base_UI_List_Flag_SELECTION_MULTIPLE = 1 << 4,
    Base_UI_List_Flag_AXIS_X           = 1 << 5,

    BASE_UI_LIST_FLAGS_SOURCE = 0,
    BASE_UI_LIST_FLAGS_TABLE  = Base_UI_List_Flag_FOCUS_RING | Base_UI_List_Flag_ROWS_STRIPED | Base_UI_List_Flag_SELECTION_FLAT,
};

typedef u8 Base_UI_List_Row_Flags;
enum {
    Base_UI_List_Row_Flag_SELECTED   = 1 << 0,
    Base_UI_List_Row_Flag_EXPANDABLE = 1 << 1,
    Base_UI_List_Row_Flag_EXPANDED   = 1 << 2,
};

typedef struct {
    ui_Box *box;
    bool toggles_expansion;
} Base_UI_List_Row;

typedef struct {
    u32 cleared_first_row;
    u32 cleared_row_count;
    u32 first_row;
    u32 last_row;
    bool is_set;
    bool toggles;
} Base_UI_List_Selection_Change;

enum { BASE_UI_MAX_ROWS_IN_VIEW = 512, BASE_UI_MAX_LISTS = 16 };

typedef struct {
    unsigned rows_key_hash;
    u64 frame_id_of_last_use;
    u32 row_count;
    u32 cursor_row;
    u32 anchor_row;
    u32 first_row;
    u32 recorded_row_count;
    f32 recorded_row_lengths[BASE_UI_MAX_ROWS_IN_VIEW];
    u32 recorded_row_boxes[BASE_UI_MAX_ROWS_IN_VIEW];
    f32 average_row_length;
    f32 view_length;
    f32 content_length;
    f32 scroll_offset;
    ui_Capacity capacity_per_row;
    i32 keyboard_row_built;
    i32 keyboard_row_parent;
    Base_UI_List_Row_Flags keyboard_row_flags;
    i32 first_selected_row_built;
    bool has_type_selected_row;
    u32 type_selected_row;
} Base_UI_List_State;

typedef struct {
    ui_Box *view;
    u32 virtual_row_count;
    const Base_UI_List_State *list_state;
} Base_UI_Scroll_Source;

typedef struct {
    ui_Box *thumb;
    ui_Box *track;
    ui_Axis axis;
    bool is_thin;
    Base_UI_Scroll_Source source;
} Base_UI_Thumb_To_Place;

enum { BASE_UI_MAX_THUMBS_TO_PLACE = 16 };
static Base_UI_Thumb_To_Place base_ui__thumbs_to_place[BASE_UI_MAX_THUMBS_TO_PLACE];
static u32 base_ui__thumb_to_place_count;

typedef struct {
    ui_Box *frame;
    ui_Box *box;
    Base_UI_List_State *state;
    u32 *selected_row;
    Base_UI_List_Selection_Change selection_change;
    Base_UI_List_Selection_Change selection_change_from_keyboard;
    ui_Capacity capacity_used_before_row;
    i32 arrow_step;
    i32 row_moved_from;
    i32 row_moved_to;
    i32 row_to_reveal;
    i32 row_toggling_expansion;
    u32 first_row_to_build;
    u32 end_row_to_build;
    u32 row_count;
    Base_UI_List_Flags flags;
    bool is_focused;
    bool is_virtual;
    bool previous_row_is_selected;
} Base_UI_List;

typedef struct {
    u32 item_count;
    bool *items_are_selected;
    f32 cell_width_min;
    f32 picture_height_per_width;
    bool has_second_line;
    bool selects_with_taps;

    i32 opened_item;
    bool selection_changed;
    u32 first_item_to_build;
    u32 end_item_to_build;
    Base_UI_List list;

    u64 frame_id_of_last_use;
    f32 width;
    u32 column_count;
    u32 cursor_item;
    u32 anchor_item;
    u32 next_item;
    f32 picture_height;
    f32 cell_width;
    f32 cell_height;
    ui_Axis axis;
    ui_Box *row;
} Base_UI_Grid;

typedef struct {
    ui_Box *box;
    ui_Box *content;
    u32 text_color;
    u32 text_color_secondary;
} Base_UI_Grid_Cell;

typedef struct {
    GPU_Texture_Id texture;
    u32 width;
    u32 height;
    bool is_loading;
    const char *message;
    f32 zoom_min_per_fit;
    f32 zoom_max;

    f32 zoom;
    bool is_zoomed;
    f32 scroll_offset_at_press[ui_Axis_COUNT];
    bool is_pinched;
    f32 pinch_zoom_at_start;
    f32 pinch_distance_at_start;
    f32 pinch_point_in_picture[ui_Axis_COUNT];
} Base_UI_Image_View;

typedef struct {
    ui_Box *picture;
    ui_Box *view;
    u32 width;
    u32 height;
} Base_UI_Picture_To_Fit;

enum { BASE_UI_MAX_PICTURES_TO_FIT = 16 };
static Base_UI_Picture_To_Fit base_ui__pictures_to_fit[BASE_UI_MAX_PICTURES_TO_FIT];
static u32 base_ui__picture_to_fit_count;

enum { BASE_UI_MAX_TREE_LEVELS = 32 };

typedef struct {
    Base_UI_List list;
    u32 selected_item;
    u32 selected_row;
    u32 selected_level;
    u32 rows_above_selected[BASE_UI_MAX_TREE_LEVELS];
    u32 last_row_at_level[BASE_UI_MAX_TREE_LEVELS];
    bool selection_follows_row;
} Base_UI_Tree;

typedef struct {
    ui_Box *box;
    ui_Box *content;
    bool is_toggled;
    bool toggles_all_inside;
} Base_UI_Tree_Row;

typedef struct {
    ui_Box *box;
    ui_Box *content;
} Base_UI_Document_Tab;

typedef struct {
    u32 selected_item;

    i32 moved_from;
    i32 moved_to;
    u32 closed_item;
    u32 closed_neighbour_item;
    bool add_is_clicked;

    bool list_is_open;
    u32 revealed_key_hash;
    u32 selected_index;
    u32 tab_count;

    ui_Box *row;
    ui_Box *list_button;
    Base_UI_List list;
    bool list_is_shown;
    u32 previous_item;
    i32 index_to_select;
    i32 closed_index;
} Base_UI_Document_Tabs;

typedef u8 Base_UI_Sort;
enum {
    Base_UI_Sort_NONE,
    Base_UI_Sort_ASCENDING,
    Base_UI_Sort_DESCENDING,
};

typedef struct {
    const char *label;
    f32 width;
    f32 width_min;
    bool is_right_aligned;
    bool is_less_important;
} Base_UI_Column;

typedef struct {
    u32 column;
    bool is_descending;
} Base_UI_Table_Sort;

enum { BASE_UI_COLUMN_COUNT_MAX = 16 };

typedef struct {
    ui_Box *box;
    Base_UI_List list;
    const Base_UI_Column *columns;
    u32 column_count;
    f32 column_shown_until[BASE_UI_COLUMN_COUNT_MAX];
    ui_Box *headers[BASE_UI_COLUMN_COUNT_MAX];
    ui_Box *row;
    u32 row_cell_count;
    char row_second_line[256];
    u32 row_second_line_length;
    bool sort_changed;
} Base_UI_Table;

META(shader_code
    typedef struct {
        V4 position;
        META(flat)
        V4 box;
        V4 corner_radii;
        V4 rounded_clip;
        V4 border_top_color;
        V4 border_bottom_color;
        V4 glow_color;
        V3 base_color;
        f32 scale;
        f32 rounded_clip_radius;
        u32 flags;
        f32 transparency;
        f32 background_blur;
        f32 highlight;
        f32 highlight_at_middle;
        f32 highlight_softness;
        f32 highlight_height;
        f32 glow_start;
        f32 rim;
        f32 inner_shadow;
        f32 inner_shadow_from_sides;
        f32 inner_shadow_size;
        f32 bottom_light;
        f32 bottom_light_size;
        f32 border;
        f32 border_width;
        f32 border_side_blend;
        f32 shadow;
        f32 coloured_shadow;
        f32 bottom_point_height;
    } Material;

    typedef struct {
        V2 pixel;
        V2 position;
        V2 half_size;
        V2 lit_position;
        V2 lit_half_size;
        f32 lit_fraction;
        f32 edge_distance;
        f32 corner_radius;
        f32 scale;
        V3 base_color;
        V4 background_area;
        i32 background_blur_level_count;
        bool is_pressed;
        bool theme_is_dark;
    } Material_Point;

    V3 background_color(GPU_Texture_Id background, Material_Point point, V2 window_pixel);
    V3 color_with_border(V3 color, Material material, Material_Point point);
    V3 color_with_glow(V3 color, Material material, Material_Point point);
    V3 color_with_highlight(V3 color, Material material, Material_Point point);
    V3 color_with_inner_shadow(V3 color, Material material, Material_Point point);
    V3 color_with_rim(V3 color, Material material, Material_Point point, V2 normal, f32 soft_amount, f32 bottom_amount);
    V2 edge_normal(Material material, Material_Point point);
    V3 material_color(Material material, Material_Point point, GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even);
)

// NOTE(felix): Consider removing these if unused in a production-sized app:
//              - Textured bezels: base_ui_bezel_textured, the textured_* colours, Base_UI_Material_Part_INSET_TEXTURED, textured_highlight_below_color and textured_highlight_top_color, segment_selected_textured_text_color.
//              - Gradient bezel: base_ui_bezel_gradient.
//              - Preference-pane tab toolbar: base_ui_tab_toolbar.
//              - Unified toolbar colours: unified_toolbar_*.
//              - Scroll bar arrows and trough: Base_UI_Material_Part_SCROLL_ARROW, Base_UI_Material_Part_SCROLL_TROUGH.
//              - Pulsing default button: Base_UI_Material_Part_STRONG_PULSING.
//              - Pointed slider knob: slider_knob_pointed.
//              - In-app menu bar: base_ui_menu_bar.
//              - Document tabs: base_ui_document_tabs_begin, base_ui_document_tab, base_ui_document_tabs_end.
//              - Token field: base_ui_token_field.
//              - Emboss: emboss_highlight_color, emboss_shadow_color.
//              - Theme presets the app does not use.
static void                 base_ui_combo_box_begin(ui_State *ui, Base_UI_Combo_Box *combo_box, const char *format, ...);
static void                 base_ui_combo_box_end(ui_State *ui, Base_UI_Combo_Box *combo_box);
static bool                 base_ui_combo_box_matches(const Base_UI_Combo_Box *combo_box, const char *value);
static Base_UI_Combo_Box_Row base_ui_combo_box_row(ui_State *ui, Base_UI_Combo_Box *combo_box, const char *value);
static void                 base_ui_combo_box_row_labels(ui_State *ui, Base_UI_Combo_Box_Row row, Icon_Id icon, const char *second_line, const char *end_text);
static Base_UI_List         base_ui_list_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 virtual_row_count, i32 row_to_reveal, const char *format, ...);
static Base_UI_List_Row     base_ui_list_row(ui_State *ui, Base_UI_List *list, Base_UI_List_Row_Flags flags, i32 parent_row, const char *format, ...);
static void                 base_ui_list_row_labels(ui_State *ui, Base_UI_List_Row row, Icon_Id icon, const char *second_line, const char *end_text);

static Base_UI_Popover      base_ui_popover(ui_State *ui, ui_Box *button, bool *is_open, f32 width, const char *title);
static Base_UI_Popup        base_ui_popup_begin(ui_State *ui, u32 *selected_item, u32 item_count, ui_Axis axis, const char *format, ...);
static bool                 base_ui_popup_row(ui_State *ui, Base_UI_Popup *popup);
static ui_Box              *base_ui_stepper(ui_State *ui, i32 *value, i32 min, i32 max, i32 step, const char *format, ...);
static void                 base_text_history_record(Arena *arena, Base_UI_Text_History *history, text_input_Result result, const char *removed, text_input_State before, Base_UI_Text_Edit_Kind kind, f64 seconds);
static text_input_Result    base_text_history_redo(Base_UI_Text_History *history, text_input_State current);
static text_input_Result    base_text_history_undo(Base_UI_Text_History *history, text_input_State current);
static Base_UI_Text_Field_Result base_ui_text_field(ui_State *ui, Base_UI_Text_Field *field, const char *format, ...);
static bool                 base_ui_text_field_matches(const Base_UI_Text_Field *field, const char *value);
static Base_UI_Text_Field_Result base_ui_token_field(ui_State *ui, Base_UI_Token_Field *field, const char *format, ...);

static Base_UI_Dialog       base_ui_alert(ui_State *ui, bool *is_open, Base_UI_Alert_Flags flags, const char *title, const char *message, const char *cancel_label, const char *confirm_label);
META(allow_ignored_result, closed_by = ui_end)
static ui_Box              *base_ui_begin(ui_State *ui, App_Frame_Info *frame, f32 scale, const Base_UI_Theme_Preset *theme_preset, Base_UI_Appearance appearance);
static void                 base_ui_bezel_gradient(ui_Box *control);
static void                 base_ui_bezel_none(ui_Box *control);
static void                 base_ui_bezel_textured(ui_Box *control);
static ui_Box              *base_ui_button(ui_State *ui, Base_UI_Button_Role role, const char *format, ...);
static Base_UI_Button_Icon  base_ui_button_icon(ui_State *ui, Base_UI_Button_Role role, Icon_Id icon, const char *label_short, const char *format, ...);
static bool                 base_ui_choice(ui_State *ui, ui_Box *box, bool selected);
static void                 base_ui_choice_labels(ui_State *ui, const Base_UI_Choice_Slot *slot);
static ui_Box              *base_ui_content_view(ui_State *ui);
static ui_Box              *base_ui_control_column(ui_State *ui);
static ui_Box              *base_ui_control_columns(ui_State *ui);
static ui_Box              *base_ui_date_time(ui_State *ui, Base_UI_Date_Time *field, const char *format, ...);
static Base_UI_Dialog       base_ui_dialog(ui_State *ui, bool *is_open, f32 width, const char *title, const char *cancel_label, const char *confirm_label);
static ui_Box              *base_ui_disclosure(ui_State *ui, bool *is_open, const char *format, ...);
static ui_Box              *base_ui_form(ui_State *ui);
static ui_Box              *base_ui_form_note(ui_State *ui, const char *format, ...);
static ui_Box              *base_ui_form_row(ui_State *ui, const char *format, ...);
static void                 base_ui_grid_begin(ui_State *ui, Base_UI_Grid *grid, ui_Axis axis, const char *format, ...);
static Base_UI_Grid_Cell    base_ui_grid_cell(ui_State *ui, Base_UI_Grid *grid, const char *format, ...);
static ui_Box              *base_ui_grid_cell_labels(ui_State *ui, Base_UI_Grid *grid, Base_UI_Grid_Cell cell, const char *second_line);
static Base_UI_Group        base_ui_group(ui_State *ui, bool *is_open, const char *note, const char *format, ...);
static ui_Box              *base_ui_group_box(ui_State *ui);
static u32                  base_ui_held_steps(ui_State *ui, ui_Box *box);
static ui_Box              *base_ui_image_view(ui_State *ui, Base_UI_Image_View *image, const char *format, ...);
static void                 base_ui_inspector(ui_State *ui, Base_UI_Inspector *inspector, ui_Box *button, const char *format, ...);
static ui_Box              *base_ui_label(ui_State *ui, const ui_Style *style, const char *format, ...);
static ui_Box              *base_ui_level(ui_State *ui, const Base_UI_Level *level, ui_Axis axis, const char *format, ...);
static void                 base_ui_help_tag(ui_State *ui, ui_Box *box, const char *format, ...);
static ui_Box              *base_ui_menu_bar(ui_State *ui);
static Base_UI_Menu         base_ui_menu_begin(ui_State *ui, const char *format, ...);
// TODO(felix): Choose a row by releasing the right button over it, as on macOS?
static Base_UI_Menu         base_ui_menu_context_begin(ui_State *ui, bool opens, const char *format, ...);
static bool                 base_ui_menu_item(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...);
static Base_UI_Menu         base_ui_menu_pull_down_begin(ui_State *ui, const char *format, ...);
META(allow_ignored_result)
static Base_UI_Button_Icon  base_ui_menu_pull_down_labels(ui_State *ui, const Base_UI_Menu *menu, Icon_Id icon, const char *label_short);
static Base_UI_Menu_Row     base_ui_menu_row(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...);
static Base_UI_Menu         base_ui_menu_submenu_begin(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...);
static Base_UI_Menu_Submenu_Row base_ui_menu_submenu_row(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...);
static void                 base_ui_menu_separator(ui_State *ui, Base_UI_Menu *menu);
static Base_UI_Shortcut     base_ui_shortcut(App_Modifiers modifiers, App_Key key);
static ui_Box              *base_ui_marker(ui_State *ui, ui_Box *area, ui_Rectangle place, bool is_held, const ui_Style *style, const char *format, ...);
static Base_UI_Document_Tab base_ui_document_tab(ui_State *ui, Base_UI_Document_Tabs *tabs, u32 item, const char *format, ...);
static void                 base_ui_document_tabs_begin(ui_State *ui, Base_UI_Document_Tabs *tabs, const char *format, ...);
static void                 base_ui_document_tabs_end(ui_State *ui, Base_UI_Document_Tabs *tabs);
static f32                  base_ui_drag_position(ui_State *ui, ui_Box *box, ui_Axis axis, f32 position);
static Base_UI_Panes        base_ui_panes(ui_State *ui, u32 *current, Base_UI_Pane *panes, u32 pane_count, ui_Axis axis, const char *format, ...);
static Base_UI_Pick_One     base_ui_pick_one_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, ui_Axis axis, const char *format, ...);
static void                 base_ui_pick_one_end(ui_State *ui, Base_UI_Pick_One *pick_one);
static ui_Box              *base_ui_pressable(ui_State *ui, ui_Flags flags, const char *format, ...);
static void                 base_ui_progress(ui_State *ui, Base_UI_Progress *progress, const char *format, ...);
static ui_Box              *base_ui_progress_bar(ui_State *ui, f32 fraction, ui_Axis axis, const char *format, ...);
static Base_UI_Radio_List   base_ui_radio_list(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, ui_Axis axis, const char *format, ...);
META(allow_ignored_result)
static ui_Box              *base_ui_scroll_bar(ui_State *ui, f32 *offset, f32 view_size, f32 content_size, Base_UI_Scroll_Source source, ui_Axis axis, const char *format, ...);
static Base_UI_Scroll_View  base_ui_scroll_view(ui_State *ui, ui_Flags scroll_axes, const char *format, ...);
static Base_UI_Text_Field_Result base_ui_search_field(ui_State *ui, Base_UI_Text_Field *field, Base_UI_Toolbar *toolbar, const char *format, ...);
static Base_UI_Sections     base_ui_sections_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, const char *format, ...);
static void                 base_ui_sections_end(ui_State *ui, Base_UI_Sections *sections);
static ui_Box              *base_ui_segment(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_segment_inset(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_segmented_control(ui_State *ui, ui_Axis axis);
static ui_Box              *base_ui_separator(ui_State *ui);
META(allow_ignored_result)
static ui_Box              *base_ui_separator_line(ui_State *ui, u32 color);
static ui_Box              *base_ui_slider(ui_State *ui, f32 *value, f32 min, f32 max, f32 reset_value, u32 tick_count, Base_UI_Slider_Flags flags, ui_Axis axis, const char *format, ...);
static ui_Box              *base_ui_source_list_header(ui_State *ui, const char *format, ...);
META(allow_ignored_result)
static ui_Box              *base_ui_spinner(ui_State *ui, const char *format, ...);
static ui_Box              *base_ui_split_divider(ui_State *ui, f32 *size, f32 min, f32 max, ui_Axis axis, const char *format, ...);
static Base_UI_Table        base_ui_table_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 row_count, Base_UI_Column *columns, u32 column_count, Base_UI_Table_Sort *sort, const char *format, ...);
static ui_Box              *base_ui_table_cell(ui_State *ui, Base_UI_Table *table, const char *format, ...);
static Base_UI_List_Row     base_ui_table_row(ui_State *ui, Base_UI_Table *table, Base_UI_List_Row_Flags flags, const char *format, ...);
static ui_Box              *base_ui_tab_toolbar(ui_State *ui, bool selected, const char *format, ...);
static ui_Box              *base_ui_tab_view(ui_State *ui);
static Base_UI_Tabs         base_ui_tabs_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, const char *format, ...);
static void                 base_ui_tabs_end(ui_State *ui, Base_UI_Tabs *tabs);
META(allow_ignored_result)
static ui_Box              *base_ui_title_bar(ui_State *ui);
static ui_Box              *base_ui_toggle(ui_State *ui, bool *on, const char *format, ...);
static ui_Box              *base_ui_toolbar(ui_State *ui, ui_Axis axis, const char *format, ...);
static Base_UI_Toolbar      base_ui_toolbar_begin(ui_State *ui, ui_Axis axis, const char *format, ...);
static void                 base_ui_toolbar_end(ui_State *ui, Base_UI_Toolbar *toolbar);
static void                 base_ui_tree_begin(ui_State *ui, Base_UI_Tree *tree, Base_UI_List_Flags flags, const char *format, ...);
static Base_UI_Tree_Row     base_ui_tree_row(ui_State *ui, Base_UI_Tree *tree, u32 item, u32 level, bool *is_open, const char *format, ...);
static void                 base_ui_tree_row_labels(ui_State *ui, Base_UI_Tree_Row row, Icon_Id icon, const char *second_line, const char *end_text);
static ui_Box              *base_ui_window(ui_State *ui, Base_UI_Window *window, Base_UI_Window_Flags flags, const char *title, const char *format, ...);
// TODO(felix): Progress indicators: a determinate progress bar, an indeterminate barber pole, and a busy state.
static void                 base_ui_create(ui_State *ui, Platform *platform);
static u64                  base_ui_gradient_user_data(ui_Axis axis, u32 end_color);
static ui_Box              *base_ui_icon(ui_State *ui, Icon_Id icon, f32 turns, f32 width, f32 height, bool embossed);
static u64                  base_ui_icon_user_data(Icon_Id icon, f32 turns, bool embossed);
static ui_Text_Measurement  base_ui_measure_text(ui_State *ui, const char *string, ui_Style style, f32 wrap_width);
static void                 base_ui_render(ui_State *ui);


#endif // BASE_UI_H


#if defined(BASE_UI_IMPLEMENTATION)

#define UI_ASSERT assert
#define UI_ASSERT_WITH_MESSAGE(expression, ...) do { if (!(expression)) { if (BUILD_DEBUG) panic(__VA_ARGS__); else builtin_unreachable; } } while (0)
#define UI_MEASURE_TEXT base_ui_measure_text
#define UI_VSNPRINTF small_vsnprintf
#define ui_size_t size_t
#define UI_IMPLEMENTATION
#include "base/ui.h"

static struct {
    Icon_Id calendar;
    Icon_Id check_mark;
    Icon_Id chevron_left;
    Icon_Id cross;
    Icon_Id gear;
    Icon_Id info;
    Icon_Id magnifier;
    Icon_Id minus;
    Icon_Id more;
    Icon_Id plus;
    Icon_Id slider_knob_pointed;
    Icon_Id slider_knob_pointed_outline;
    Icon_Id spinner_spoke;
    Icon_Id title_bar_close;
    Icon_Id title_bar_maximise;
    Icon_Id title_bar_minimise;
    Icon_Id title_bar_restore;
    Icon_Id triangle;
    Icon_Id warning;
} base_ui_icons;

#if !BUILD_HAS_METAPROGRAM
    const GPU_Shader shader_material_2009 = {0};
    const GPU_Shader shader_material_2013 = {0};
    const GPU_Shader shader_material_2019 = {0};
    const GPU_Shader shader_material_default = {0};
#endif

enum {
    Material_Flag_LIT_FROM_LEFT             = 1 << 0,
    Material_Flag_BORDER_IS_HORIZONTAL_ONLY = 1 << 1,
    Material_Flag_BORDER_SIDES_ARE_CONSTANT = 1 << 2,
    Material_Flag_THEME_IS_DARK             = 1 << 3,
    Material_Flag_HIGHLIGHT_IS_INSET        = 1 << 4,
    Material_Flag_IS_PRESSED                = 1 << 5,
};
enum { MATERIAL_CLIP_SQUARE_CORNERS_SHIFT = 6 };

typedef struct {
    V4 rectangle;
    V4 corner_radii;
    V4 rounded_clip;
    f32 rounded_clip_radius;
    f32 margin;
    f32 scale;
    u32 base_color;
    u32 border_top_color;
    u32 border_bottom_color;
    u32 glow_color;
    u32 flags;
    u32 transparency_and_background_blur;
    u32 highlight_and_highlight_at_middle;
    u32 highlight_softness_and_highlight_height;
    u32 glow_start_and_rim;
    u32 inner_shadow_and_inner_shadow_from_sides;
    u32 inner_shadow_size_and_bottom_light;
    u32 bottom_light_size_and_border;
    u32 border_width_and_border_side_blend;
    u32 shadow_and_coloured_shadow;
    u32 bottom_point_height;
} Material_Instance;

typedef struct {
    GPU_Texture_Id background;
    GPU_Texture_Id background_blurred_odd;
    GPU_Texture_Id background_blurred_even;
    i32 background_blur_level_count;
    V4 background_area;
} Material_Arguments;

META(shader_code
    f32 edge_coverage(f32 d) {
        return clamp(0.5 - d, 0.0, 1.0);
    }

    f32 edge_ring_coverage(f32 edge_distance, f32 start, f32 width) {
        return clamp(edge_coverage(edge_distance + start) - edge_coverage(edge_distance + start + width), 0.0, 1.0);
    }

    f32 edge_coverage_soft(f32 d, f32 deviation) {
        return 0.5 - 0.5 * erf7(d / (1.41421356 * max(deviation, 0.001)));
    }

    V3 lighten(V3 color, f32 amount) {
        return mix(color, (V3){ 1.0, 0.0, 0.0 }, amount);
    }

    V3 darken(V3 color, f32 amount) {
        return color * (1.0 - amount);
    }

    f32 rounded_distance(V2 position, V2 half_size, f32 radius) {
        V2 superellipse = superellipse_radius_and_exponent_matching_circle(min(radius, min(half_size.x, half_size.y)), half_size);
        return rounded_rectangle_distance(position, half_size, superellipse.x, superellipse.y);
    }

    f32 shape_distance(Material material, V2 position, V2 half_size) {
        f32 radius = position.y < 0.0 ? (position.x < 0.0 ? material.corner_radii.x : material.corner_radii.y) : (position.x < 0.0 ? material.corner_radii.z : material.corner_radii.w);
        V2 size = max(half_size, (V2)0.5);
        f32 d = rounded_distance(position, size, radius);
        f32 bottom_point_height = material.bottom_point_height;
        if (bottom_point_height > 0.0) {
            V2 point_edge_normal = normalize((V2){ bottom_point_height, size.x });
            d = max(d, dot((V2){ abs(position.x), position.y - size.y }, point_edge_normal));
        }
        return d;
    }

    V2 edge_normal(Material material, Material_Point point) {
        f32 right = shape_distance(material, point.position + (V2){ 0.5, 0.0 }, point.half_size);
        f32 left = shape_distance(material, point.position - (V2){ 0.5, 0.0 }, point.half_size);
        f32 below = shape_distance(material, point.position + (V2){ 0.0, 0.5 }, point.half_size);
        f32 above = shape_distance(material, point.position - (V2){ 0.0, 0.5 }, point.half_size);
        V2 gradient = (V2){ right - left, below - above };
        return length(gradient) > 0.0001 ? normalize(gradient) : (V2){ 0.0, -1.0 };
    }

    V3 background_color(GPU_Texture_Id background, Material_Point point, V2 window_pixel) {
        V2 pixel = clamp(window_pixel - point.background_area.xy, (V2)0.5, point.background_area.zw - point.background_area.xy - 0.5);
        return oklab_from_srgb(texture(background, pixel / (V2)textureSize(background, 0)).rgb);
    }

    V3 color_with_glow(V3 color, Material material, Material_Point point) {
        return mix(color, material.glow_color.rgb, material.glow_color.a * smoothstep(material.glow_start, 1.0, point.lit_fraction));
    }

    V3 color_with_inner_shadow(V3 color, Material material, Material_Point point) {
        if (material.inner_shadow > 0.0 || material.bottom_light != 0.0) {
            f32 top_distance = point.lit_position.y + point.lit_half_size.y;
            f32 side_distance = point.lit_half_size.x - abs(point.lit_position.x);
            f32 shadow_size = max(material.inner_shadow_size * point.scale, 0.001);
            f32 shadow = material.inner_shadow * (exp(-top_distance / shadow_size) + material.inner_shadow_from_sides * exp(-side_distance / shadow_size));
            color = darken(color, clamp(shadow, 0.0, 1.0));
            f32 bottom_distance = point.lit_half_size.y - point.lit_position.y;
            f32 light_size = max(material.bottom_light_size * point.scale, 0.001);
            color = lighten(color, clamp(material.bottom_light * exp(-bottom_distance / light_size), -1.0, 1.0));
        }
        return color;
    }

    V3 color_with_highlight(V3 color, Material material, Material_Point point) {
        if (material.highlight > 0.0 || material.highlight_at_middle > 0.0) {
            f32 scale = point.scale;
            bool is_inset = (material.flags & Material_Flag_HIGHLIGHT_IS_INSET) != 0;
            f32 inset_across = is_inset ? max(0.55 * min(point.corner_radius, point.lit_half_size.y), 2.0 * scale) : 0.0;
            f32 border_width = material.border_width * scale;
            f32 top = -point.lit_half_size.y + (is_inset ? 1.5 * scale : border_width);
            f32 height = max(material.highlight_height * 2.0 * point.lit_half_size.y - (top + point.lit_half_size.y), scale);
            V2 half_size = (V2){ max(point.lit_half_size.x - inset_across, 0.5), 0.5 * height };
            f32 radius = is_inset ? min(max(point.corner_radius - scale, scale), half_size.y) : max(point.corner_radius - scale, 0.0);
            V2 position = point.lit_position - (V2){ 0.0, top + half_size.y };
            f32 d = rounded_distance(position, half_size + (V2){ 0.0, is_inset ? 0.0 : half_size.y }, radius);
            d = max(d, point.lit_position.y - (top + height));
            f32 covered = mix(edge_coverage(d), edge_coverage_soft(d + 1.5 * scale, 2.5 * scale), material.highlight_softness) * edge_coverage(point.edge_distance + border_width);
            f32 amount = min(mix(material.highlight, material.highlight_at_middle, clamp((point.lit_position.y - top) / height, 0.0, 1.0)), 1.0);
            color = lighten(color, (point.is_pressed ? 0.55 : 1.0) * amount * covered);
        }
        return color;
    }

    V3 color_with_border(V3 color, Material material, Material_Point point) {
        f32 blend = smoothstep(0.35, 0.9, point.lit_fraction);
        V4 border = mix(material.border_top_color, material.border_bottom_color, blend);
        if ((material.flags & Material_Flag_BORDER_SIDES_ARE_CONSTANT) != 0) {
            V4 side_border = mix(material.border_top_color, material.border_bottom_color, material.border_side_blend);
            f32 corner_size = max(point.corner_radius, point.scale);
            f32 side_weight = clamp(0.5 + ((point.half_size.y - abs(point.position.y)) - (point.half_size.x - abs(point.position.x))) / (2.0 * corner_size), 0.0, 1.0);
            border = mix(border, side_border, side_weight);
        }
        bool is_horizontal_only = (material.flags & Material_Flag_BORDER_IS_HORIZONTAL_ONLY) != 0;
        f32 border_distance = is_horizontal_only ? abs(point.position.y) - point.half_size.y : point.edge_distance;
        return mix(color, border.xyz, border.w * material.border * edge_ring_coverage(border_distance, 0.0, material.border_width * point.scale));
    }

    V3 color_with_rim(V3 color, Material material, Material_Point point, V2 normal, f32 soft_amount, f32 bottom_amount) {
        f32 side = 1.0 - abs(normal.y);
        f32 d = point.edge_distance;
        f32 scale = point.scale;
        color = mix(color, darken(point.base_color, 0.5), material.rim * (0.12 + 0.38 * side * side) * edge_ring_coverage(d, 0.0, 0.6 * scale));
        f32 up = max(-normal.y, 0.0);
        color = lighten(color, material.rim * 0.85 * up * up * edge_ring_coverage(d, 0.6 * scale, 0.6 * scale));
        color = lighten(color, soft_amount * material.rim * 0.22 * up * up * edge_ring_coverage(d, 1.2 * scale, 1.2 * scale));
        f32 down = max(normal.y, 0.0);
        color = mix(color, lighten(point.base_color, 0.75), bottom_amount * material.rim * 0.6 * down * down * edge_ring_coverage(d, 0.6 * scale, 0.9 * scale));
        return color;
    }

    V4 paint(V4 below, V3 color, f32 alpha) {
        return (V4){ color * alpha, alpha } + below * (1.0 - alpha);
    }

    V4 oklab_from_packed(u32 packed_color) {
        V4 color = color_from_packed(packed_color);
        return (V4){ oklab_from_srgb(color.rgb), color.a };
    }

    Material material_vertex(GPU_Shader_Input gpu, Material_Instance instance) {
        f32 margin = instance.margin;
        V2 transparency_and_background_blur = unpackHalf2x16(instance.transparency_and_background_blur);
        V2 highlight_and_highlight_at_middle = unpackHalf2x16(instance.highlight_and_highlight_at_middle);
        V2 highlight_softness_and_highlight_height = unpackHalf2x16(instance.highlight_softness_and_highlight_height);
        V2 glow_start_and_rim = unpackHalf2x16(instance.glow_start_and_rim);
        V2 inner_shadow_and_inner_shadow_from_sides = unpackHalf2x16(instance.inner_shadow_and_inner_shadow_from_sides);
        V2 inner_shadow_size_and_bottom_light = unpackHalf2x16(instance.inner_shadow_size_and_bottom_light);
        V2 bottom_light_size_and_border = unpackHalf2x16(instance.bottom_light_size_and_border);
        V2 border_width_and_border_side_blend = unpackHalf2x16(instance.border_width_and_border_side_blend);
        V2 shadow_and_coloured_shadow = unpackHalf2x16(instance.shadow_and_coloured_shadow);
        V2 bottom_point_height = unpackHalf2x16(instance.bottom_point_height);
        return (Material){
            .position = gpu.transform * (V4){ mix(instance.rectangle.xy, instance.rectangle.zw, gpu.uv), 0.0, 1.0 },
            .box = instance.rectangle + (V4){ margin, margin, -margin, -margin },
            .corner_radii = instance.corner_radii,
            .rounded_clip = instance.rounded_clip,
            .border_top_color = oklab_from_packed(instance.border_top_color),
            .border_bottom_color = oklab_from_packed(instance.border_bottom_color),
            .glow_color = oklab_from_packed(instance.glow_color),
            .base_color = oklab_from_packed(instance.base_color).xyz,
            .scale = instance.scale,
            .rounded_clip_radius = instance.rounded_clip_radius,
            .flags = instance.flags,
            .transparency = transparency_and_background_blur.x,
            .background_blur = transparency_and_background_blur.y,
            .highlight = highlight_and_highlight_at_middle.x,
            .highlight_at_middle = highlight_and_highlight_at_middle.y,
            .highlight_softness = highlight_softness_and_highlight_height.x,
            .highlight_height = highlight_softness_and_highlight_height.y,
            .glow_start = glow_start_and_rim.x,
            .rim = glow_start_and_rim.y,
            .inner_shadow = inner_shadow_and_inner_shadow_from_sides.x,
            .inner_shadow_from_sides = inner_shadow_and_inner_shadow_from_sides.y,
            .inner_shadow_size = inner_shadow_size_and_bottom_light.x,
            .bottom_light = inner_shadow_size_and_bottom_light.y,
            .bottom_light_size = bottom_light_size_and_border.x,
            .border = bottom_light_size_and_border.y,
            .border_width = border_width_and_border_side_blend.x,
            .border_side_blend = border_width_and_border_side_blend.y,
            .shadow = shadow_and_coloured_shadow.x,
            .coloured_shadow = shadow_and_coloured_shadow.y,
            .bottom_point_height = bottom_point_height.x,
        };
    }

    V4 material_fragment(Material varyings, Material_Arguments arguments) {
        Material material = varyings;
        bool is_lit_from_left = (material.flags & Material_Flag_LIT_FROM_LEFT) != 0;
        V2 position = material.position.xy - 0.5 * (material.box.xy + material.box.zw);
        V2 lit_position = is_lit_from_left ? position.yx : position;
        V2 half_size = 0.5 * (material.box.zw - material.box.xy);
        V2 lit_half_size = is_lit_from_left ? half_size.yx : half_size;
        V4 radii = material.corner_radii;
        Material_Point point = (Material_Point){
            .pixel = material.position.xy,
            .position = position,
            .half_size = half_size,
            .lit_position = lit_position,
            .lit_half_size = lit_half_size,
            .lit_fraction = clamp((lit_position.y + lit_half_size.y) / (2.0 * lit_half_size.y), 0.0, 1.0),
            .edge_distance = shape_distance(material, position, half_size),
            .corner_radius = min(max(max(radii.x, radii.y), max(radii.z, radii.w)), min(half_size.x, half_size.y)),
            .scale = material.scale,
            .base_color = material.base_color,
            .background_area = arguments.background_area,
            .background_blur_level_count = arguments.background_blur_level_count,
            .is_pressed = (material.flags & Material_Flag_IS_PRESSED) != 0,
            .theme_is_dark = (material.flags & Material_Flag_THEME_IS_DARK) != 0,
        };

        f32 shape_coverage = edge_coverage(point.edge_distance);
        V4 painted = (V4)0.0;
        if (shape_coverage < 1.0) {
            f32 scale = point.scale;
            if (material.coloured_shadow > 0.0) {
                V2 offset = (V2){ 0.0, 3.0 * scale };
                f32 shadow_distance = shape_distance(material, position - offset, half_size - (V2){ 2.0 * scale, scale });
                f32 amount = material.coloured_shadow * (point.is_pressed ? 0.10 : 0.22);
                painted = paint(painted, darken(point.base_color, 0.25), amount * edge_coverage_soft(shadow_distance, 5.0 * scale));
            }
            f32 contact_shadow_distance = shape_distance(material, position - (V2){ 0.0, 0.55 * scale }, half_size);
            painted = paint(painted, (V3)0.0, material.shadow * 0.16 * edge_coverage_soft(contact_shadow_distance, 0.25 * scale));
        }
        if (shape_coverage > 0.0) {
            V3 color = material_color(material, point, arguments.background, arguments.background_blurred_odd, arguments.background_blurred_even);
            painted = paint(painted, color, shape_coverage);
        }

        f32 clip_coverage = 1.0;
        if (material.rounded_clip_radius > 0.0) {
            f32 square_corners = (f32)(material.flags >> MATERIAL_CLIP_SQUARE_CORNERS_SHIFT);
            clip_coverage = rounded_clip_coverage(point.pixel, material.rounded_clip, material.rounded_clip_radius, square_corners);
        }
        V3 oklab = painted.rgb / max(painted.a, 0.0001);
        f32 dither = (interleaved_gradient_noise(point.pixel) - 0.5) / 255.0;
        f32 alpha = painted.a * clip_coverage;
        f32 dithered_alpha = clamp(alpha + dither * clamp(alpha * 255.0, 0.0, 1.0), 0.0, 1.0);
        return (V4){ (srgb_from_oklab(oklab) + dither) * dithered_alpha, dithered_alpha };
    }
)

META(shader_code
    V3 material_color_2013(Material material, Material_Point point, GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even) {
        V3 color = color_with_glow(point.base_color, material, point);
        color = color_with_inner_shadow(color, material, point);
        if (point.is_pressed) color = darken(color, 0.17);
        color = color_with_highlight(color, material, point);
        return color_with_border(color, material, point);
    }
)
META(vertex_shader = material_vertex, fragment_shader = material_fragment, material_color = material_color_2013)
extern const GPU_Shader shader_material_2013;

static const Base_UI_Theme_Preset base_ui_theme_preset_2013 = {
    .colors_light = {
        .background_color = 0xecececff,
        .foreground_color = 0x000000ff,
        .accent_color = 0x3d8ef0ff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors_dark = {
        .background_color = 0x353535ff,
        .foreground_color = 0xe2e2e2ff,
        .accent_color = 0x3a7bd8ff,
        .content_color = 0x262626ff,
        .control_color = 0x4a4a4aff,
        .chrome_lightness_offset = 0.09f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff1f, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .style = {
        .material_shader = &shader_material_2013,
        .tones = {
            [Base_UI_Color_NONE] = {0},
            [Base_UI_Color_INDICATOR_CHECKED] = {0},
            [Base_UI_Color_BUTTON_DESTROYS] = {0},
            [Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXT_STRONG] = { .position = 1.f },
            [Base_UI_Color_BEZEL_GRADIENT_BORDER] = { .position = 0.2345f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_GRADIENT] = { .position = 0.4228f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_BEZEL_GRADIENT_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_BORDER] = { .position = 0.4274f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_DISABLED] = { .position = 0.0257f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_PRESSED] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CHECK_MARK] = { .position = 0.7804f, .chroma = 0.364f },
            [Base_UI_Color_COLUMN_HEADER_BOTTOM] = { .position = 0.0992f, .chroma = 0.386f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR_SORTED] = { .position = -0.0783f, .chroma = 0.548f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP] = { .position = 0.0104f, .chroma = 0.167f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP_PRESSED] = { .position = 0.0688f, .chroma = 0.253f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_BOTTOM] = {0},
            [Base_UI_Color_COLUMN_HEADERS_LINE] = { .position = 0.1802f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_TOP] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_COMBO_BOX_DIVIDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COMBO_BOX_FIELD] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SEARCH_FIELD] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_CONTROL_BORDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_DISABLED_BORDER] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL_DISABLED] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_DISABLED] = { .position = 0.2517f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE] = { .position = 0.4293f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT] = { .position = 0.59f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM] = { .position = 0.1468f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT] = { .position = 0.6595f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP] = { .position = 0.1038f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SEPARATOR] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TABS_BOTTOM] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TABS_TOP] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_EMBOSS_HIGHLIGHT] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.298f },
            [Base_UI_Color_EMBOSS_SHADOW] = { .position = 1.f, .transparency = 0.722f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_FOCUS_RING] = { .position = 0.3164f, .chroma = 1.004f },
            [Base_UI_Color_INDICATOR_BORDER] = { .position = 0.2414f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER] = { .position = 0.26f, .chroma = 0.156f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BOTTOM] = { .position = -0.2416f, .chroma = 0.557f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM] = { .position = -0.1102f, .chroma = 0.762f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP] = { .position = -0.3154f, .chroma = 0.397f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_TOP] = { .position = 0.03f, .chroma = 0.228f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM] = {0},
            [Base_UI_Color_LIST_BACKGROUND] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_BORDER] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_INSERTION_CIRCLE] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_INSERTION] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_BOTTOM] = { .position = 0.0467f, .chroma = 0.791f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_TOP] = { .position = -0.1420f, .chroma = 0.6f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SELECTION] = { .position = 0.3f, .chroma = 0.45f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_LIST_STRIPE] = { .position = 0.5081f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.037f },
            [Base_UI_Color_MENU_BAR_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BAR] = { .position = 0.5807f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_BAR_LINE] = { .position = 0.1937f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BORDER] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_HIGHLIGHT] = { .position = 0.0000f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SEPARATOR] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SHADOW] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_DARK] = { .position = -0.1821f, .chroma = 0.616f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_LIGHT] = { .position = 0.0095f, .chroma = 0.184f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BORDER] = { .position = 0.262f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BOTTOM] = { .position = 0.3701f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_PROGRESS_TRACK_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_RADIO_BUTTON_DOT] = { .position = 0.7463f },
            [Base_UI_Color_SCROLL_BAR_ARROW_BORDER] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW_ICON] = { .position = 0.5233f },
            [Base_UI_Color_SCROLL_BAR_ARROW_PRESSED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_TRACK] = { .position = 0.1269f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SECONDARY] = { .position = 0.37f },
            [Base_UI_Color_SELECTION_DISABLED_BORDER] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_DISABLED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEPARATOR_DARK] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEPARATOR_LIGHT] = { .position = 0.6858f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SLIDER_TICK] = { .position = 0.3964f },
            [Base_UI_Color_SLIDER_TICK_DISABLED] = { .position = 0.1435f },
            [Base_UI_Color_SLIDER_TRACK_BORDER] = { .position = 0.2089f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED] = { .position = 0.0906f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BOTTOM] = { .position = 0.0456f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM] = { .position = 0.0128f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_SHADOW] = { .position = 0.4218f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_TOP] = { .position = 0.3378f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SPLIT_DIVIDER] = { .position = 0.1971f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_BORDER] = { .position = 0.187f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_PRESSED] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW_BORDER] = { .position = 0.1368f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT] = { .position = 1.f },
            [Base_UI_Color_WINDOW_BORDER] = { .position = 0.3142f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW] = {0},
            [Base_UI_Color_WINDOW_SHADOW] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_BAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE] = { .position = 0.5544f },
            [Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED] = { .position = 0.09f, .chroma = 1.f, .tint = Base_UI_Tint_SIGNAL, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR] = { .position = 0.0192f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE] = { .position = -0.2550f, .chroma = 0.577f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_BORDER] = { .position = 0.2724f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEGMENT_SELECTED_BORDER] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_TOP] = { .position = 0.0096f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM] = { .position = 0.1802f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_LINE] = { .position = 0.4478f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_INACTIVE] = { .position = 0.2967f },
            [Base_UI_Color_TOOLBAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_TOP] = { .position = 0.0364f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_BOTTOM] = { .position = 0.0637f, .chroma = 0.077f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_BACKGROUND] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_HELP_TAG_TEXT] = { .position = 1.f },
            [Base_UI_Color_HELP_TAG_BORDER] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_SHADOW] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_TOP] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_BOTTOM] = { .position = 0.3248f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP] = { .position = 0.3726f, .chroma = 0.164f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM] = { .position = 0.4185f, .chroma = 0.176f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_TOP] = { .position = 0.0298f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BOTTOM] = { .position = 0.2016f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BORDER] = { .position = 0.4376f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEGMENT_DIVIDER] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK },
        },
        .material_tones = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0539f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3711f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.1464f, .chroma = 0.607f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.1934f, .chroma = 0.293f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2505f, .chroma = 0.317f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.42f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0872f, .chroma = 0.834f, .hue_offset = -5.8f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 0.655f, .chroma = 0.4f, .hue_offset = 9.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.97f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.3783f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3928f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.89f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SELECTION] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.1490f, .chroma = 1.399f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.0334f, .chroma = 1.034f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2093f, .chroma = 1.43f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_PANEL] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0515f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_MENU] = {
                [Base_UI_Material_Color_BASE] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.85f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0874f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.1501f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
        },
        .materials = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                .corner_radius = 4.f,
                .highlight = 1.57f,
                .highlight_at_middle = 0.29f,
                .highlight_height = 0.5f,
                .glow_start = 0.88f,
                .border = 1.f,
                .border_width = 0.56f,
                .shadow = 1.55f,
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                .highlight = 0.5652f,
                .highlight_at_middle = 0.1044f,
                .highlight_height = 0.5f,
                .glow_start = 0.55f,
                .border = 1.f,
                .border_width = 0.56f,
                .shadow = 1.55f,
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                .highlight = 0.41f,
                .highlight_at_middle = 0.55f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .border = 1.f,
                .border_width = 0.97f,
                .shadow = 1.4f,
            },
            [Base_UI_Material_Kind_INSET] = {
                .inner_shadow = 0.34f,
                .inner_shadow_from_sides = 0.27f,
                .inner_shadow_size = 2.26f,
                .bottom_light = 0.37f,
                .bottom_light_size = 1.76f,
                .border = 1.f,
                .border_width = 0.51f,
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                .inner_shadow = 0.21f,
                .inner_shadow_from_sides = 0.59f,
                .inner_shadow_size = 2.23f,
                .bottom_light = 0.5f,
                .bottom_light_size = 0.9f,
                .border = 1.f,
                .border_width = 0.8f,
            },
            [Base_UI_Material_Kind_SELECTION] = {
                .highlight = 0.27f,
                .highlight_height = 1.f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
            [Base_UI_Material_Kind_PANEL] = {
                .inner_shadow = 0.27f,
                .inner_shadow_from_sides = 0.08f,
                .inner_shadow_size = 1.45f,
                .border = 1.f,
                .border_width = 0.67f,
                .border_sides_are_constant = true,
                .border_side_blend = 0.5f,
            },
            [Base_UI_Material_Kind_MENU] = {0},
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                .inner_shadow = 0.23f,
                .inner_shadow_from_sides = 1.f,
                .inner_shadow_size = 3.4f,
                .bottom_light = -0.11f,
                .bottom_light_size = 0.56f,
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                .highlight = 0.41f,
                .highlight_at_middle = 1.2f,
                .highlight_height = 0.45f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
        },
        .controls = {
            .checked_lightening = 0.18f,
            .default_button_pulse = 1.f,
            .textured_divider_inset = 3.f,
        },
        .motion = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .motion_for_finger = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .metrics = {
            .font_size = 13.f,
            .small_font_size = 12.f,
            .menu_font_size = 14.f,
            .focus_ring_width = 2.f,
            .push_button_minimum_width = 68.f,
            .push_button_padding_horizontal = 14.f,
            .push_button_padding_vertical = 2.5f,
            .push_button_radius = 4.f,
            .bezel_gradient_padding = 6.f,
            .bezel_none_popup_padding_left = 14.f,
            .bezel_none_popup_padding_right = 2.f,
            .bezel_textured_radius = 3.f,
            .checkbox_size = 14.f,
            .checkbox_radius = 3.f,
            .checkbox_label_gap = 6.f,
            .checkbox_padding_vertical = 2.f,
            .checkbox_padding_right = 4.f,
            .radio_button_size = 16.f,
            .radio_button_inset = 2.f,
            .radio_button_dot_size = 6.f,
            .radio_button_label_gap = 6.f,
            .radio_button_padding_horizontal = 2.f,
            .radio_button_padding_vertical = 1.f,
            .radio_button_stack_gap = 4.f,
            .column_header_padding_left = 5.f,
            .column_header_gap = 2.f,
            .column_header_sort_arrow_width = 7.f,
            .column_header_sort_arrow_height = 6.f,
            .column_header_sort_arrow_padding = 4.f,
            .column_headers_height = 16.f,
            .column_minimum_width = 16.f,
            .column_resize_handle_width = 6.f,
            .list_row_padding_horizontal = 8.f,
            .source_list_header_font_size = 11.f,
            .source_list_header_padding_left = 9.f,
            .source_list_header_padding_top = 9.f,
            .source_list_header_padding_bottom = 3.f,
            .list_row_padding_vertical = 3.f,
            .list_row_gap = 6.f,
            .list_stripe_height = 18.f,
            .disclosure_padding_left = 2.f,
            .disclosure_padding_right = 4.f,
            .disclosure_padding_vertical = 1.f,
            .disclosure_gap = 5.f,
            .disclosure_radius = 3.f,
            .disclosure_triangle_breadth = 7.f,
            .disclosure_triangle_length = 5.f,
            .disclosure_triangle_room = 10.f,
            .document_tab_padding = 20.f,
            .document_tab_close_size = 14.f,
            .document_tab_close_offset = 5.f,
            .document_tab_cross_size = 7.f,
            .document_tabs_height = 20.f,
            .document_tabs_add_width = 24.f,
            .document_tabs_plus_size = 9.f,
            .popup_row_gap = 6.f,
            .popup_row_padding_along = 1.f,
            .popup_row_padding_across = 20.f,
            .popup_button_padding_left = 10.f,
            .popup_button_padding_right = 26.f,
            .popup_button_gap = 6.f,
            .popup_arrows_strong_background_width = 19.f,
            .popup_arrow_width = 4.5f,
            .popup_arrow_height = 3.5f,
            .pull_down_arrow_width = 5.f,
            .pull_down_arrow_height = 4.f,
            .popup_arrow_gap = 2.f,
            .popup_arrow_area_width = 18.f,
            .popup_arrow_inset_when_left = 3.f,
            .combo_box_arrow_width = 18.f,
            .text_field_padding_horizontal = 3.f,
            .text_field_padding_vertical = 2.f,
            .menu_padding_vertical = 4.f,
            .menu_radius = 5.f,
            .menu_shadow_offset = 4.f,
            .menu_shadow_blur = 16.f,
            .menu_scroll_arrow_length = 6.f,
            .menu_scroll_arrow_breadth = 7.f,
            .menu_bar_height = 22.f,
            .menu_bar_title_inset = 10.f,
            .menu_bar_title_padding = 9.f,
            .menu_row_padding_left = 6.f,
            .menu_row_padding_right = 14.f,
            .menu_row_padding_vertical = 1.f,
            .menu_check_column_width = 14.f,
            .menu_check_mark_width = 9.f,
            .menu_check_mark_height = 10.f,
            .menu_shortcut_gap = 28.f,
            .menu_separator_padding = 5.f,
            .menu_submenu_overlap = 4.f,
            .menu_submenu_arrow_size = 8.f,
            .tab_toolbar_padding_horizontal = 8.f,
            .tab_toolbar_padding_top = 4.f,
            .tab_toolbar_padding_bottom = 3.f,
            .tab_toolbar_gap = 2.f,
            .tab_toolbar_radius = 4.f,
            .tab_view_padding_top = 1.f,
            .tab_view_radius = 4.f,
            .tab_view_content_padding = 20.f,
            .group_box_padding = 20.f,
            .form_label_gap = 8.f,
            .form_label_gap_above = 8.f,
            .segment_padding_horizontal = 10.f,
            .help_tag_offset_below_mouse = 20.f,
            .slider_readout_offset_above = 22.f,
            .slider_width = 200.f,
            .slider_knob_size = 20.f,
            .slider_track_height = 5.f,
            .slider_track_border_width = 0.5f,
            .slider_tick_area_height = 8.f,
            .slider_tick_gap = 2.f,
            .slider_tick_length = 5.f,
            .slider_pointed_knob_width = 15.f,
            .slider_pointed_knob_height = 17.f,
            .slider_pointed_knob_rise = 5.f,
            .split_divider_handle_size = 7.f,
            .scroll_bar_thickness = 15.f,
            .scroll_thumb_inset_along = 1.f,
            .scroll_thumb_inset_across = 1.f,
            .scroll_thumb_minimum_length = 18.f,
            .scroll_arrow_icon_length = 5.5f,
            .scroll_arrow_icon_breadth = 7.f,
            .stepper_width = 15.f,
            .stepper_height = 24.f,
            .stepper_arrow_width = 5.f,
            .stepper_arrow_height = 3.5f,
            .spinner_size = 16.f,
            .switch_width = 38.f,
            .switch_height = 22.f,
            .switch_knob_inset = 1.5f,
            .progress_bar_height = 12.f,
            .progress_bar_radius = 4.f,
            .window_radius = 5.f,
            .window_shadow_offset = 11.f,
            .window_shadow_blur = 24.f,
            .window_shadow_spread = 5.5f,
            .window_resize_grab_outside = 7.f,
            .window_resize_grab_inside = 4.f,
            .window_title_bar_padding_horizontal = 8.f,
            .window_title_bar_padding_vertical = 5.f,
            .window_close_button_size = 16.f,
            .window_close_glyph_size = 7.f,
            .title_bar_height = 22.f,
            .title_bar_button_width = 32.f,
            .title_bar_glyph_size = 10.f,
            .toolbar_padding_horizontal = 8.f,
            .toolbar_padding_top = 2.f,
            .toolbar_padding_bottom = 9.f,
            .window_edge_padding = 16.f,
            .toolbar_gap = 8.f,
            .toolbar_pull_down_padding_left = 8.f,
            .toolbar_pull_down_padding_right = 16.f,
            .window_content_padding_horizontal = 20.f,
            .window_content_padding_top = 16.f,
            .window_content_padding_bottom = 20.f,
            .window_content_gap = 16.f,
        },
    },
};

META(shader_code
    V3 material_color_default(Material material, Material_Point point, GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even) {
        V3 color = color_with_glow(point.base_color, material, point);
        color = color_with_inner_shadow(color, material, point);
        if (point.is_pressed) color = darken(color, 0.17);
        color = color_with_highlight(color, material, point);
        color = color_with_border(color, material, point);
        if (material.rim > 0.0) {
            f32 light_theme_only = point.theme_is_dark ? 0.0 : 1.0;
            color = color_with_rim(color, material, point, edge_normal(material, point), light_theme_only, light_theme_only);
        }
        return color;
    }
)
META(vertex_shader = material_vertex, fragment_shader = material_fragment, material_color = material_color_default)
extern const GPU_Shader shader_material_default;

static const Base_UI_Theme_Preset base_ui_theme_preset_default = {
    .colors_light = {
        .background_color = 0xe4e4e6ff,
        .foreground_color = 0x1a1a1aff,
        .accent_color = 0x0f82faff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .button_destroys_color = 0xd32f2fff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors_dark = {
        .background_color = 0x353535ff,
        .foreground_color = 0xe2e2e2ff,
        .accent_color = 0x2e74e5ff,
        .content_color = 0x262626ff,
        .control_color = 0x4a4a4aff,
        .list_selection_flat_color = 0x505050ff,
        .button_destroys_color = 0xd32f2fff,
        .chrome_lightness_offset = 0.09f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff1f, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .style = {
        .material_shader = &shader_material_default,
        .text_contrast_picks_side = true,
        .tones = {
            [Base_UI_Color_NONE] = {0},
            [Base_UI_Color_INDICATOR_CHECKED] = {0},
            [Base_UI_Color_BUTTON_DESTROYS] = {0},
            [Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXT_STRONG] = { .position = 1.f },
            [Base_UI_Color_BEZEL_GRADIENT_BORDER] = { .position = 0.2345f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_GRADIENT] = { .position = 0.4228f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_BEZEL_GRADIENT_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_BORDER] = { .position = 0.4274f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_DISABLED] = { .position = 0.0257f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_PRESSED] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CHECK_MARK] = { .position = 0.7804f, .chroma = 0.364f },
            [Base_UI_Color_COLUMN_HEADER_BOTTOM] = { .position = 0.0992f, .chroma = 0.386f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR_SORTED] = { .position = -0.0783f, .chroma = 0.548f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP] = { .position = 0.0104f, .chroma = 0.167f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP_PRESSED] = { .position = 0.0688f, .chroma = 0.253f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_BOTTOM] = {0},
            [Base_UI_Color_COLUMN_HEADERS_LINE] = { .position = 0.1802f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_TOP] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_COMBO_BOX_DIVIDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COMBO_BOX_FIELD] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SEARCH_FIELD] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_CONTROL_BORDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_DISABLED_BORDER] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL_DISABLED] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_DISABLED] = { .position = 0.2517f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE] = { .position = 0.4293f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT] = { .position = 0.59f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM] = { .position = 0.1468f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT] = { .position = 0.6595f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP] = { .position = 0.1038f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SEPARATOR] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TABS_BOTTOM] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TABS_TOP] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_EMBOSS_HIGHLIGHT] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.298f },
            [Base_UI_Color_EMBOSS_SHADOW] = { .position = 1.f, .transparency = 0.722f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_FOCUS_RING] = { .position = 0.3164f, .chroma = 1.004f },
            [Base_UI_Color_INDICATOR_BORDER] = { .position = 0.2414f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER] = { .position = 0.26f, .chroma = 0.156f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BOTTOM] = { .position = -0.2416f, .chroma = 0.557f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM] = { .position = -0.1102f, .chroma = 0.762f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP] = { .position = -0.3154f, .chroma = 0.397f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_TOP] = { .position = 0.03f, .chroma = 0.228f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM] = {0},
            [Base_UI_Color_LIST_BACKGROUND] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_BORDER] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_INSERTION_CIRCLE] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_INSERTION] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_BOTTOM] = { .position = 0.0467f, .chroma = 0.791f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_TOP] = { .position = -0.1420f, .chroma = 0.6f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SELECTION] = { .position = 0.3f, .chroma = 0.45f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_LIST_STRIPE] = { .position = 0.5081f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.037f },
            [Base_UI_Color_MENU_BAR_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BAR] = { .position = 0.5807f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_BAR_LINE] = { .position = 0.1937f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BORDER] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_HIGHLIGHT] = { .position = 0.0000f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SEPARATOR] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SHADOW] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_DARK] = { .position = -0.1821f, .chroma = 0.616f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_LIGHT] = { .position = 0.0095f, .chroma = 0.184f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BORDER] = { .position = 0.262f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BOTTOM] = { .position = 0.3701f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_PROGRESS_TRACK_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_RADIO_BUTTON_DOT] = { .position = 0.7463f },
            [Base_UI_Color_SCROLL_BAR_ARROW_BORDER] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW_ICON] = { .position = 0.5233f },
            [Base_UI_Color_SCROLL_BAR_ARROW_PRESSED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_TRACK] = { .position = 0.1269f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SECONDARY] = { .position = 0.37f },
            [Base_UI_Color_SELECTION_DISABLED_BORDER] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_DISABLED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEPARATOR_DARK] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEPARATOR_LIGHT] = { .position = 0.6858f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SLIDER_TICK] = { .position = 0.3964f },
            [Base_UI_Color_SLIDER_TICK_DISABLED] = { .position = 0.1435f },
            [Base_UI_Color_SLIDER_TRACK_BORDER] = { .position = 0.2089f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED] = { .position = 0.0906f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BOTTOM] = { .position = 0.0456f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM] = { .position = 0.0128f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_SHADOW] = { .position = 0.4218f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_TOP] = { .position = 0.3378f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SPLIT_DIVIDER] = { .position = 0.1971f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_BORDER] = { .position = 0.187f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_PRESSED] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW_BORDER] = { .position = 0.1368f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT] = { .position = 1.f },
            [Base_UI_Color_WINDOW_BORDER] = { .position = 0.3142f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW] = {0},
            [Base_UI_Color_WINDOW_SHADOW] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_BAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE] = { .position = 0.5544f },
            [Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED] = { .position = 0.09f, .chroma = 1.f, .tint = Base_UI_Tint_SIGNAL, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR] = { .position = 0.0192f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE] = { .position = -0.2550f, .chroma = 0.577f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_BORDER] = { .position = 0.2724f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEGMENT_SELECTED_BORDER] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_TOP] = { .position = 0.0096f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM] = { .position = 0.1802f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_LINE] = { .position = 0.4478f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_INACTIVE] = { .position = 0.2967f },
            [Base_UI_Color_TOOLBAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_TOP] = { .position = 0.0364f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_BOTTOM] = { .position = 0.0637f, .chroma = 0.077f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_BACKGROUND] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_HELP_TAG_TEXT] = { .position = 1.f },
            [Base_UI_Color_HELP_TAG_BORDER] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_SHADOW] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_TOP] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_BOTTOM] = { .position = 0.3248f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP] = { .position = 0.3726f, .chroma = 0.164f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM] = { .position = 0.4185f, .chroma = 0.176f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_TOP] = { .position = 0.0298f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BOTTOM] = { .position = 0.2016f, .is_chrome = true, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BORDER] = { .position = 0.4376f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEGMENT_DIVIDER] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK },
        },
        .material_tones = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0539f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3711f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.72f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.01f, .chroma = 0.95f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.11f, .chroma = 0.9f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.14f, .chroma = 0.95f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.7f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0304f, .chroma = 0.87f, .hue_offset = -5.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 0.475f, .chroma = 0.554f, .hue_offset = 3.9f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.2932f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.97f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.3783f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3928f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.89f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SELECTION] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.1490f, .chroma = 1.399f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.0334f, .chroma = 1.034f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2093f, .chroma = 1.43f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_PANEL] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0515f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_MENU] = {
                [Base_UI_Material_Color_BASE] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.85f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0874f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.1501f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
        },
        .materials = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                .corner_radius = 5.5f,
                .corner_radius_for_finger = 8.f,
                .highlight = 0.3f,
                .highlight_softness = 0.2f,
                .highlight_is_inset = true,
                .highlight_height = 0.36f,
                .glow_start = 0.84f,
                .rim = 1.f,
                .border = 1.f,
                .border_width = 0.5f,
                .shadow = 0.8f,
                .coloured_shadow = 0.45f,
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                .highlight = 0.21f,
                .highlight_softness = 0.2f,
                .highlight_is_inset = true,
                .highlight_height = 0.36f,
                .glow_start = 0.78f,
                .rim = 1.f,
                .border = 1.f,
                .border_width = 0.5f,
                .shadow = 0.8f,
                .coloured_shadow = 0.45f,
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                .highlight = 0.25f,
                .highlight_softness = 1.f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .rim = 0.65f,
                .border = 1.f,
                .border_width = 0.7f,
                .shadow = 1.f,
            },
            [Base_UI_Material_Kind_INSET] = {
                .inner_shadow = 0.34f,
                .inner_shadow_from_sides = 0.27f,
                .inner_shadow_size = 2.26f,
                .bottom_light = 0.37f,
                .bottom_light_size = 1.76f,
                .border = 1.f,
                .border_width = 0.51f,
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                .inner_shadow = 0.21f,
                .inner_shadow_from_sides = 0.59f,
                .inner_shadow_size = 2.23f,
                .bottom_light = 0.5f,
                .bottom_light_size = 0.9f,
                .border = 1.f,
                .border_width = 0.8f,
            },
            [Base_UI_Material_Kind_SELECTION] = {
                .highlight = 0.15f,
                .highlight_softness = 1.f,
                .highlight_height = 1.f,
                .rim = 0.35f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
            [Base_UI_Material_Kind_PANEL] = {
                .inner_shadow = 0.27f,
                .inner_shadow_from_sides = 0.08f,
                .inner_shadow_size = 1.45f,
                .border = 1.f,
                .border_width = 0.67f,
                .border_sides_are_constant = true,
                .border_side_blend = 0.5f,
            },
            [Base_UI_Material_Kind_MENU] = {0},
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                .inner_shadow = 0.23f,
                .inner_shadow_from_sides = 1.f,
                .inner_shadow_size = 3.4f,
                .bottom_light = -0.11f,
                .bottom_light_size = 0.56f,
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                .highlight = 0.41f,
                .highlight_at_middle = 1.2f,
                .highlight_height = 0.45f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
        },
        .controls = {
            .checked_lightening = 0.18f,
            .default_button_stays_while_other_held = true,
            .textured_divider_inset = 3.f,
        },
        .motion = {
            .dialog_close = { .spring_duration_seconds = 0.18f, .settle_distance = 0.01f },
            .dialog_open = { .spring_duration_seconds = 0.24f, .settle_distance = 0.002f },
            .fade_in = { .spring_duration_seconds = 0.2f, .settle_distance = 0.01f },
            .fade_out = { .spring_duration_seconds = 0.12f, .settle_distance = 0.01f },
            .focus_arrive = { .kind = animate_Kind_LERP, .lerp_rate = 24.f, .settle_distance = 0.005f },
            .focus_glow_fade = { .kind = animate_Kind_LERP, .lerp_rate = 17.f, .settle_distance = 0.02f },
            .focus_glow_opacity = 0.6f,
            .focus_glow_size = 10.f,
            .glide = { .spring_duration_seconds = 0.2f, .settle_distance = 0.25f },
            .menu_close = { .spring_duration_seconds = 0.14f, .settle_distance = 0.01f },
            .panel_opaque_from_growth = 0.4f,
            .panel_overshoot_max = 4.f,
            .panel_rise_distance = 24.f,
            .panels_grow_from_source = true,
        },
        .motion_for_finger = {
            .dialog_close = { .spring_duration_seconds = 0.25f, .settle_distance = 0.01f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .fade_in = { .spring_duration_seconds = 0.3f, .settle_distance = 0.01f },
            .fade_out = { .spring_duration_seconds = 0.16f, .settle_distance = 0.01f },
            .focus_arrive = { .kind = animate_Kind_LERP, .lerp_rate = 24.f, .settle_distance = 0.005f },
            .focus_glow_fade = { .kind = animate_Kind_LERP, .lerp_rate = 17.f, .settle_distance = 0.02f },
            .focus_glow_opacity = 0.6f,
            .focus_glow_size = 10.f,
            .glide = { .spring_duration_seconds = 0.32f, .spring_bounce = 0.15f, .settle_distance = 0.25f },
            .lean_follow = { .spring_duration_seconds = 0.12f, .settle_distance = 0.05f },
            .lean_release = { .spring_duration_seconds = 0.45f, .spring_bounce = 0.4f, .settle_distance = 0.15f },
            .menu_close = { .spring_duration_seconds = 0.25f, .settle_distance = 0.01f },
            .menu_open = { .spring_duration_seconds = 0.32f, .spring_bounce = 0.2f, .settle_distance = 0.002f },
            .selection_back_edge = { .spring_duration_seconds = 0.3f, .spring_bounce = 0.15f, .settle_distance = 0.1f },
            .selection_front_edge = { .spring_duration_seconds = 0.2f, .spring_bounce = 0.15f, .settle_distance = 0.1f },
            .lean_distance_max = 6.f,
            .lean_distance_max_of_panel = 12.f,
            .lean_per_distance = 0.25f,
            .lean_squeeze = 0.15f,
            .lean_trailing_edge = 0.5f,
            .marker_growth = 6.f,
            .panel_opaque_from_growth = 0.4f,
            .panel_overshoot_max = 4.f,
            .panel_rise_distance = 24.f,
            .selection_pull_max = 14.f,
            .selection_pull_per_distance = 0.3f,
            .panels_grow_from_source = true,
        },
        .metrics = {
            .font_size = 13.f,
            .small_font_size = 12.f,
            .menu_font_size = 14.f,
            .focus_ring_width = 2.f,
            .push_button_minimum_width = 68.f,
            .push_button_padding_horizontal = 14.f,
            .push_button_padding_vertical = 2.5f,
            .push_button_radius = 4.f,
            .bezel_gradient_padding = 6.f,
            .bezel_none_popup_padding_left = 14.f,
            .bezel_none_popup_padding_right = 2.f,
            .bezel_textured_radius = 3.f,
            .checkbox_size = 14.f,
            .checkbox_radius = 3.f,
            .checkbox_label_gap = 6.f,
            .checkbox_padding_vertical = 2.f,
            .checkbox_padding_right = 4.f,
            .radio_button_size = 16.f,
            .radio_button_inset = 2.f,
            .radio_button_dot_size = 6.f,
            .radio_button_label_gap = 6.f,
            .radio_button_padding_horizontal = 2.f,
            .radio_button_padding_vertical = 1.f,
            .radio_button_stack_gap = 4.f,
            .column_header_padding_left = 5.f,
            .column_header_gap = 2.f,
            .column_header_sort_arrow_width = 7.f,
            .column_header_sort_arrow_height = 6.f,
            .column_header_sort_arrow_padding = 4.f,
            .column_headers_height = 16.f,
            .column_minimum_width = 16.f,
            .column_resize_handle_width = 6.f,
            .list_row_padding_horizontal = 8.f,
            .source_list_header_font_size = 11.f,
            .source_list_header_padding_left = 9.f,
            .source_list_header_padding_top = 9.f,
            .source_list_header_padding_bottom = 3.f,
            .list_row_padding_vertical = 3.f,
            .list_row_gap = 6.f,
            .list_stripe_height = 18.f,
            .disclosure_padding_left = 2.f,
            .disclosure_padding_right = 4.f,
            .disclosure_padding_vertical = 1.f,
            .disclosure_gap = 5.f,
            .disclosure_radius = 3.f,
            .disclosure_triangle_breadth = 7.f,
            .disclosure_triangle_length = 5.f,
            .disclosure_triangle_room = 10.f,
            .document_tab_padding = 20.f,
            .document_tab_close_size = 14.f,
            .document_tab_close_offset = 5.f,
            .document_tab_cross_size = 7.f,
            .document_tabs_height = 20.f,
            .document_tabs_add_width = 24.f,
            .document_tabs_plus_size = 9.f,
            .popup_row_gap = 6.f,
            .popup_row_padding_along = 1.f,
            .popup_row_padding_across = 20.f,
            .popup_button_padding_left = 10.f,
            .popup_button_padding_right = 26.f,
            .popup_button_gap = 6.f,
            .popup_arrows_strong_background_width = 19.f,
            .popup_arrow_width = 4.5f,
            .popup_arrow_height = 3.5f,
            .pull_down_arrow_width = 5.f,
            .pull_down_arrow_height = 4.f,
            .popup_arrow_gap = 2.f,
            .popup_arrow_area_width = 18.f,
            .popup_arrow_inset_when_left = 3.f,
            .combo_box_arrow_width = 18.f,
            .text_field_padding_horizontal = 3.f,
            .text_field_padding_vertical = 2.f,
            .menu_padding_vertical = 4.f,
            .menu_radius = 5.f,
            .menu_shadow_offset = 4.f,
            .menu_shadow_blur = 16.f,
            .menu_scroll_arrow_length = 6.f,
            .menu_scroll_arrow_breadth = 7.f,
            .menu_bar_height = 22.f,
            .menu_bar_title_inset = 10.f,
            .menu_bar_title_padding = 9.f,
            .menu_row_padding_left = 6.f,
            .menu_row_padding_right = 14.f,
            .menu_row_padding_vertical = 1.f,
            .menu_check_column_width = 14.f,
            .menu_check_mark_width = 9.f,
            .menu_check_mark_height = 10.f,
            .menu_shortcut_gap = 28.f,
            .menu_separator_padding = 5.f,
            .menu_submenu_overlap = 4.f,
            .menu_submenu_arrow_size = 8.f,
            .tab_toolbar_padding_horizontal = 8.f,
            .tab_toolbar_padding_top = 4.f,
            .tab_toolbar_padding_bottom = 3.f,
            .tab_toolbar_gap = 2.f,
            .tab_toolbar_radius = 4.f,
            .tab_view_padding_top = 1.f,
            .tab_view_radius = 4.f,
            .tab_view_content_padding = 20.f,
            .group_box_padding = 20.f,
            .form_label_gap = 8.f,
            .form_label_gap_above = 8.f,
            .segment_padding_horizontal = 10.f,
            .help_tag_offset_below_mouse = 20.f,
            .slider_readout_offset_above = 22.f,
            .slider_width = 200.f,
            .slider_knob_size = 20.f,
            .slider_track_height = 5.f,
            .slider_track_border_width = 0.5f,
            .slider_tick_area_height = 8.f,
            .slider_tick_gap = 2.f,
            .slider_tick_length = 5.f,
            .slider_pointed_knob_width = 15.f,
            .slider_pointed_knob_height = 17.f,
            .slider_pointed_knob_rise = 5.f,
            .split_divider_handle_size = 7.f,
            .scroll_bar_thickness = 15.f,
            .scroll_thumb_inset_along = 1.f,
            .scroll_thumb_inset_across = 1.f,
            .scroll_thumb_minimum_length = 18.f,
            .scroll_arrow_icon_length = 5.5f,
            .scroll_arrow_icon_breadth = 7.f,
            .stepper_width = 15.f,
            .stepper_height = 24.f,
            .stepper_arrow_width = 5.f,
            .stepper_arrow_height = 3.5f,
            .spinner_size = 16.f,
            .switch_width = 38.f,
            .switch_height = 22.f,
            .switch_knob_inset = 1.5f,
            .progress_bar_height = 12.f,
            .progress_bar_radius = 4.f,
            .window_radius = 5.f,
            .window_shadow_offset = 11.f,
            .window_shadow_blur = 24.f,
            .window_shadow_spread = 5.5f,
            .window_resize_grab_outside = 7.f,
            .window_resize_grab_inside = 4.f,
            .window_title_bar_padding_horizontal = 8.f,
            .window_title_bar_padding_vertical = 5.f,
            .window_close_button_size = 16.f,
            .window_close_glyph_size = 7.f,
            .title_bar_height = 22.f,
            .title_bar_button_width = 32.f,
            .title_bar_glyph_size = 10.f,
            .toolbar_padding_horizontal = 8.f,
            .toolbar_padding_top = 2.f,
            .toolbar_padding_bottom = 9.f,
            .window_edge_padding = 16.f,
            .toolbar_gap = 8.f,
            .toolbar_pull_down_padding_left = 8.f,
            .toolbar_pull_down_padding_right = 16.f,
            .window_content_padding_horizontal = 20.f,
            .window_content_padding_top = 16.f,
            .window_content_padding_bottom = 20.f,
            .window_content_gap = 16.f,
        },
        .metrics_for_finger = {
            .font_size = 15.f,
            .small_font_size = 13.f,
            .menu_font_size = 16.f,
            .push_button_minimum_width = 64.f,
            .push_button_padding_horizontal = 16.f,
            .push_button_padding_vertical = 8.f,
            .push_button_radius = 18.f,
            .checkbox_size = 20.f,
            .checkbox_radius = 5.f,
            .checkbox_label_gap = 8.f,
            .radio_button_size = 22.f,
            .radio_button_dot_size = 8.f,
            .radio_button_label_gap = 8.f,
            .column_headers_height = 28.f,
            .list_row_padding_vertical = 8.f,
            .disclosure_radius = 5.f,
            .popup_row_padding_along = 9.f,
            .popup_button_padding_left = 16.f,
            .popup_button_padding_right = 36.f,
            .popup_arrow_width = 8.f,
            .popup_arrow_height = 6.f,
            .pull_down_arrow_width = 9.f,
            .pull_down_arrow_height = 7.f,
            .popup_arrow_gap = 3.f,
            .popup_arrow_area_width = 36.f,
            .combo_box_arrow_width = 30.f,
            .text_field_padding_horizontal = 8.f,
            .text_field_padding_vertical = 11.f,
            .menu_radius = 10.f,
            .menu_row_padding_vertical = 10.f,
            .tab_toolbar_radius = 8.f,
            .tab_view_radius = 10.f,
            .segment_padding_horizontal = 11.f,
            .slider_knob_size = 28.f,
            .switch_width = 51.f,
            .switch_height = 31.f,
            .switch_knob_inset = 2.f,
            .progress_bar_radius = 6.f,
            .document_tab_padding = 36.f,
            .document_tab_close_size = 44.f,
            .document_tab_cross_size = 10.f,
            .document_tabs_height = 44.f,
            .document_tabs_add_width = 44.f,
            .document_tabs_plus_size = 12.f,
            .window_radius = 12.f,
            .toolbar_padding_horizontal = 10.f,
            .toolbar_padding_top = 6.f,
            .toolbar_padding_bottom = 6.f,
            .window_content_padding_horizontal = 12.f,
            .window_content_padding_top = 12.f,
            .window_content_padding_bottom = 12.f,
            .window_content_gap = 12.f,
            .push_button_press_zoom = 1.08f,
            .list_radius = 10.f,
        },
    },
};

META(shader_code
    V3 material_color_2009(Material material, Material_Point point, GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even) {
        V3 color = color_with_glow(point.base_color, material, point);
        color = color_with_inner_shadow(color, material, point);
        if (point.is_pressed) color = darken(color, 0.17);
        color = color_with_highlight(color, material, point);
        return color_with_border(color, material, point);
    }
)
META(vertex_shader = material_vertex, fragment_shader = material_fragment, material_color = material_color_2009)
extern const GPU_Shader shader_material_2009;

static const Base_UI_Theme_Preset base_ui_theme_preset_2009 = {
    .colors_light = {
        .background_color = 0xecececff,
        .foreground_color = 0x000000ff,
        .accent_color = 0x3d8ef0ff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = -0.068f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors_dark = {
        .background_color = 0x3c3c3cff,
        .foreground_color = 0xe0e0e0ff,
        .accent_color = 0x3a7fd8ff,
        .content_color = 0x2a2a2aff,
        .control_color = 0x6a6a6aff,
        .chrome_lightness_offset = -0.068f,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0,
    },
    .style = {
        .material_shader = &shader_material_2009,
        .tones = {
            [Base_UI_Color_NONE] = {0},
            [Base_UI_Color_INDICATOR_CHECKED] = {0},
            [Base_UI_Color_BUTTON_DESTROYS] = {0},
            [Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXT_STRONG] = { .position = 1.f },
            [Base_UI_Color_BEZEL_GRADIENT_BORDER] = { .position = 0.2345f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_GRADIENT] = { .position = 0.4228f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_BEZEL_GRADIENT_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_BORDER] = { .position = 0.4274f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_DISABLED] = { .position = 0.0257f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_PRESSED] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CHECK_MARK] = { .position = 0.7804f, .chroma = 0.364f },
            [Base_UI_Color_COLUMN_HEADER_BOTTOM] = { .position = 0.0992f, .chroma = 0.386f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR_SORTED] = { .position = -0.0783f, .chroma = 0.548f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP] = { .position = 0.0104f, .chroma = 0.167f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADER_TOP_PRESSED] = { .position = 0.0688f, .chroma = 0.253f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_BOTTOM] = {0},
            [Base_UI_Color_COLUMN_HEADERS_LINE] = { .position = 0.1802f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COLUMN_HEADERS_TOP] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_COMBO_BOX_DIVIDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_COMBO_BOX_FIELD] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SEARCH_FIELD] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_CONTROL_BORDER] = { .position = 0.3283f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_DISABLED_BORDER] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL_DISABLED] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_PRESSED] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_DISABLED] = { .position = 0.2517f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE] = { .position = 0.4293f },
            [Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT] = { .position = 0.59f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM] = { .position = 0.1468f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT] = { .position = 0.6595f },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP] = { .position = 0.1038f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_SEPARATOR] = { .position = 0.3178f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT] = { .position = 0.5233f },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED] = { .position = 0.7328f },
            [Base_UI_Color_DOCUMENT_TABS_BOTTOM] = { .position = 0.2482f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TABS_TOP] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_EMBOSS_HIGHLIGHT] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT, .transparency = 0.298f },
            [Base_UI_Color_EMBOSS_SHADOW] = { .position = 1.f, .transparency = 0.722f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_FOCUS_RING] = { .position = 0.3164f, .chroma = 1.004f },
            [Base_UI_Color_INDICATOR_BORDER] = { .position = 0.2414f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER] = { .position = 0.26f, .chroma = 0.156f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BOTTOM] = { .position = -0.2416f, .chroma = 0.557f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM] = { .position = -0.1102f, .chroma = 0.762f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP] = { .position = -0.3154f, .chroma = 0.397f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_TOP] = { .position = 0.03f, .chroma = 0.228f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM] = {0},
            [Base_UI_Color_LIST_BACKGROUND] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_BORDER] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_INSERTION_CIRCLE] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_INSERTION] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_BOTTOM] = { .position = 0.1861f, .chroma = 0.856f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_TOP] = { .position = -0.0862f, .chroma = 0.609f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SELECTION] = { .position = 0.3f, .chroma = 0.45f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_LIST_STRIPE] = { .position = 0.5081f, .ink = Base_UI_Ink_CONTENT, .chroma = 0.037f },
            [Base_UI_Color_MENU_BAR_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BAR] = { .position = 0.5807f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_BAR_LINE] = { .position = 0.1937f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_BORDER] = { .position = 0.1836f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_HIGHLIGHT] = { .position = 0.0000f, .chroma = 1.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SEPARATOR] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU_SHADOW] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_DARK] = { .position = -0.1821f, .chroma = 0.616f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_LIGHT] = { .position = 0.0095f, .chroma = 0.184f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BORDER] = { .position = 0.262f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_TRACK_BOTTOM] = { .position = 0.3701f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_PROGRESS_TRACK_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_RADIO_BUTTON_DOT] = { .position = 0.7463f },
            [Base_UI_Color_SCROLL_BAR_ARROW_BORDER] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_ARROW_ICON] = { .position = 0.5233f },
            [Base_UI_Color_SCROLL_BAR_ARROW_PRESSED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SCROLL_BAR_TRACK] = { .position = 0.1269f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SECONDARY] = { .position = 0.37f },
            [Base_UI_Color_SELECTION_DISABLED_BORDER] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_DISABLED] = { .position = 0.1302f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SELECTION_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEPARATOR_DARK] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEPARATOR_LIGHT] = { .position = 0.6858f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SLIDER_TICK] = { .position = 0.3964f },
            [Base_UI_Color_SLIDER_TICK_DISABLED] = { .position = 0.1435f },
            [Base_UI_Color_SLIDER_TRACK_BORDER] = { .position = 0.2089f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED] = { .position = 0.0906f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_BOTTOM] = { .position = 0.0456f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM] = { .position = 0.0128f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_TOP] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_SHADOW] = { .position = 0.4218f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TRACK_TOP] = { .position = 0.3378f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SPLIT_DIVIDER] = { .position = 0.1971f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_BORDER] = { .position = 0.187f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR] = { .position = 0.071f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_PRESSED] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW_BORDER] = { .position = 0.117f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW] = { .position = 0.0289f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT] = { .position = 1.f },
            [Base_UI_Color_WINDOW_BORDER] = { .position = 0.3142f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW] = {0},
            [Base_UI_Color_WINDOW_SHADOW] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_BAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE] = { .position = 0.5544f },
            [Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED] = { .position = 0.09f, .chroma = 1.f, .tint = Base_UI_Tint_SIGNAL, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT] = { .position = 0.0776f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE] = { .position = 0.1108f, .chroma = 0.981f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR] = { .position = 0.0192f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE] = { .position = -0.0051f, .chroma = 0.678f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_BORDER] = { .position = 0.2724f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_BORDER] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_TOP] = { .position = 0.0185f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM] = { .position = 0.1522f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_LINE] = { .position = 0.4667f, .is_chrome = true, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_INACTIVE] = { .position = 0.2967f },
            [Base_UI_Color_TOOLBAR_LINE] = { .position = 0.2243f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_TOP] = { .position = 0.0287f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_BOTTOM] = { .position = 0.0287f, .chroma = 0.063f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_BACKGROUND] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_HELP_TAG_TEXT] = { .position = 1.f },
            [Base_UI_Color_HELP_TAG_BORDER] = { .position = 0.1668f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_SHADOW] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_TOP] = { .position = 0.3532f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_BOTTOM] = { .position = 0.4739f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP] = { .position = 0.3935f, .chroma = 0.891f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM] = { .position = 0.4739f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_TOP] = { .position = 0.0030f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BOTTOM] = { .position = 0.2174f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXTURED_BORDER] = { .position = 0.5614f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEGMENT_DIVIDER] = { .position = 0.5349f, .ink = Base_UI_Ink_BLACK },
        },
        .material_tones = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.1233f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.4966f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.4966f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.1638f, .chroma = 0.476f, .hue_offset = -7.1f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.4921f, .chroma = 1.097f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 0.809f, .chroma = 0.244f, .hue_offset = 4.2f, .transparency = 0.1f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0872f, .chroma = 0.834f, .hue_offset = -5.8f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2890f, .chroma = 1.122f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 0.655f, .chroma = 0.4f, .hue_offset = 9.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.1638f, .chroma = 0.476f, .hue_offset = -7.1f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.4921f, .chroma = 1.097f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.4777f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 0.78f, .chroma = 0.261f, .hue_offset = 1.1f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.3783f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.489f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.3928f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.89f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SELECTION] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.1703f, .chroma = 1.408f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.0443f, .chroma = 1.018f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2273f, .chroma = 1.432f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_PANEL] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.016f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.214f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0515f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_MENU] = {
                [Base_UI_Material_Color_BASE] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.7383f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.85f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0874f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.1501f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0321f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
        },
        .materials = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                .highlight = 1.1f,
                .highlight_at_middle = 0.52f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .border = 1.f,
                .border_width = 0.6f,
                .shadow = 2.45f,
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                .highlight = 0.55f,
                .highlight_at_middle = 0.26f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .glow_start = 0.41f,
                .border = 1.f,
                .border_width = 0.6f,
                .shadow = 2.45f,
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                .highlight = 0.41f,
                .highlight_at_middle = 0.55f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .border = 1.f,
                .border_width = 0.97f,
                .shadow = 1.4f,
            },
            [Base_UI_Material_Kind_INSET] = {
                .highlight = 0.55f,
                .highlight_at_middle = 0.26f,
                .highlight_is_inset = true,
                .highlight_height = 0.37f,
                .border = 1.f,
                .border_width = 0.6f,
                .shadow = 0,
                .glow_start = 0.41f,
                .coloured_shadow = 0,
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                .inner_shadow = 0.21f,
                .inner_shadow_from_sides = 0.59f,
                .inner_shadow_size = 2.23f,
                .bottom_light = 0.5f,
                .bottom_light_size = 0.9f,
                .border = 1.f,
                .border_width = 0.8f,
            },
            [Base_UI_Material_Kind_SELECTION] = {
                .highlight = 0.28f,
                .highlight_height = 1.f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
            [Base_UI_Material_Kind_PANEL] = {
                .inner_shadow = 0.67f,
                .inner_shadow_from_sides = 0.1f,
                .inner_shadow_size = 0.83f,
                .border = 1.f,
                .border_width = 1.f,
                .border_sides_are_constant = true,
                .border_side_blend = 0.6f,
            },
            [Base_UI_Material_Kind_MENU] = {0},
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                .inner_shadow = 0.23f,
                .inner_shadow_from_sides = 1.f,
                .inner_shadow_size = 3.4f,
                .bottom_light = -0.11f,
                .bottom_light_size = 0.56f,
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                .highlight = 0.41f,
                .highlight_at_middle = 1.2f,
                .highlight_height = 0.45f,
                .border = 1.f,
                .border_width = 1.f,
                .border_is_horizontal_only = true,
            },
        },
        .controls = {
            .checked_lightening = 0.1f,
            .default_button_pulse = 1.f,
            .plain_turns_strong_when_pressed = true,
            .popup_arrows_have_strong_background = true,
        },
        .motion = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .motion_for_finger = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .metrics = {
            .font_size = 13.f,
            .small_font_size = 12.f,
            .menu_font_size = 14.f,
            .focus_ring_width = 2.f,
            .push_button_minimum_width = 68.f,
            .push_button_padding_horizontal = 14.f,
            .push_button_padding_vertical = 2.5f,
            .push_button_radius = 4.f,
            .bezel_gradient_padding = 6.f,
            .bezel_none_popup_padding_left = 14.f,
            .bezel_none_popup_padding_right = 2.f,
            .bezel_textured_radius = 3.f,
            .checkbox_size = 14.f,
            .checkbox_radius = 3.f,
            .checkbox_label_gap = 6.f,
            .checkbox_padding_vertical = 2.f,
            .checkbox_padding_right = 4.f,
            .radio_button_size = 16.f,
            .radio_button_inset = 2.f,
            .radio_button_dot_size = 6.f,
            .radio_button_label_gap = 6.f,
            .radio_button_padding_horizontal = 2.f,
            .radio_button_padding_vertical = 1.f,
            .radio_button_stack_gap = 4.f,
            .column_header_padding_left = 5.f,
            .column_header_gap = 2.f,
            .column_header_sort_arrow_width = 7.f,
            .column_header_sort_arrow_height = 6.f,
            .column_header_sort_arrow_padding = 4.f,
            .column_headers_height = 16.f,
            .column_minimum_width = 16.f,
            .column_resize_handle_width = 6.f,
            .list_row_padding_horizontal = 8.f,
            .source_list_header_font_size = 11.f,
            .source_list_header_padding_left = 9.f,
            .source_list_header_padding_top = 9.f,
            .source_list_header_padding_bottom = 3.f,
            .list_row_padding_vertical = 3.f,
            .list_row_gap = 6.f,
            .list_stripe_height = 18.f,
            .disclosure_padding_left = 2.f,
            .disclosure_padding_right = 4.f,
            .disclosure_padding_vertical = 1.f,
            .disclosure_gap = 5.f,
            .disclosure_radius = 3.f,
            .disclosure_triangle_breadth = 7.f,
            .disclosure_triangle_length = 5.f,
            .disclosure_triangle_room = 10.f,
            .document_tab_padding = 20.f,
            .document_tab_close_size = 14.f,
            .document_tab_close_offset = 5.f,
            .document_tab_cross_size = 7.f,
            .document_tabs_height = 20.f,
            .document_tabs_add_width = 24.f,
            .document_tabs_plus_size = 9.f,
            .popup_row_gap = 6.f,
            .popup_row_padding_along = 1.f,
            .popup_row_padding_across = 20.f,
            .popup_button_padding_left = 10.f,
            .popup_button_padding_right = 26.f,
            .popup_button_gap = 6.f,
            .popup_arrows_strong_background_width = 19.f,
            .popup_arrow_width = 4.5f,
            .popup_arrow_height = 3.5f,
            .pull_down_arrow_width = 5.f,
            .pull_down_arrow_height = 4.f,
            .popup_arrow_gap = 2.f,
            .popup_arrow_area_width = 18.f,
            .popup_arrow_inset_when_left = 3.f,
            .combo_box_arrow_width = 18.f,
            .text_field_padding_horizontal = 3.f,
            .text_field_padding_vertical = 2.f,
            .menu_padding_vertical = 4.f,
            .menu_radius = 5.f,
            .menu_shadow_offset = 4.f,
            .menu_shadow_blur = 16.f,
            .menu_scroll_arrow_length = 6.f,
            .menu_scroll_arrow_breadth = 7.f,
            .menu_bar_height = 22.f,
            .menu_bar_title_inset = 10.f,
            .menu_bar_title_padding = 9.f,
            .menu_row_padding_left = 6.f,
            .menu_row_padding_right = 14.f,
            .menu_row_padding_vertical = 1.f,
            .menu_check_column_width = 14.f,
            .menu_check_mark_width = 9.f,
            .menu_check_mark_height = 10.f,
            .menu_shortcut_gap = 28.f,
            .menu_separator_padding = 5.f,
            .menu_submenu_overlap = 4.f,
            .menu_submenu_arrow_size = 8.f,
            .tab_toolbar_padding_horizontal = 8.f,
            .tab_toolbar_padding_top = 4.f,
            .tab_toolbar_padding_bottom = 3.f,
            .tab_toolbar_gap = 2.f,
            .tab_toolbar_radius = 4.f,
            .tab_view_padding_top = 1.f,
            .tab_view_radius = 4.f,
            .tab_view_content_padding = 20.f,
            .group_box_padding = 20.f,
            .form_label_gap = 8.f,
            .form_label_gap_above = 8.f,
            .segment_padding_horizontal = 10.f,
            .help_tag_offset_below_mouse = 20.f,
            .slider_readout_offset_above = 22.f,
            .slider_width = 200.f,
            .slider_knob_size = 20.f,
            .slider_track_height = 5.f,
            .slider_track_border_width = 0.5f,
            .slider_tick_area_height = 8.f,
            .slider_tick_gap = 2.f,
            .slider_tick_length = 5.f,
            .slider_pointed_knob_width = 15.f,
            .slider_pointed_knob_height = 17.f,
            .slider_pointed_knob_rise = 5.f,
            .split_divider_handle_size = 7.f,
            .scroll_bar_thickness = 15.f,
            .scroll_thumb_inset_along = 1.f,
            .scroll_thumb_inset_across = 1.f,
            .scroll_thumb_minimum_length = 18.f,
            .scroll_arrow_icon_length = 5.5f,
            .scroll_arrow_icon_breadth = 7.f,
            .stepper_width = 15.f,
            .stepper_height = 24.f,
            .stepper_arrow_width = 5.f,
            .stepper_arrow_height = 3.5f,
            .spinner_size = 16.f,
            .switch_width = 38.f,
            .switch_height = 22.f,
            .switch_knob_inset = 1.5f,
            .progress_bar_height = 12.f,
            .progress_bar_radius = 4.f,
            .window_radius = 5.f,
            .window_shadow_offset = 11.f,
            .window_shadow_blur = 24.f,
            .window_shadow_spread = 5.5f,
            .window_resize_grab_outside = 7.f,
            .window_resize_grab_inside = 4.f,
            .window_title_bar_padding_horizontal = 8.f,
            .window_title_bar_padding_vertical = 5.f,
            .window_close_button_size = 16.f,
            .window_close_glyph_size = 7.f,
            .title_bar_height = 22.f,
            .title_bar_button_width = 32.f,
            .title_bar_glyph_size = 10.f,
            .toolbar_padding_horizontal = 8.f,
            .toolbar_padding_top = 2.f,
            .toolbar_padding_bottom = 9.f,
            .window_edge_padding = 16.f,
            .toolbar_gap = 8.f,
            .toolbar_pull_down_padding_left = 8.f,
            .toolbar_pull_down_padding_right = 16.f,
            .window_content_padding_horizontal = 20.f,
            .window_content_padding_top = 16.f,
            .window_content_padding_bottom = 20.f,
            .window_content_gap = 16.f,
        },
    },
};

META(shader_code
    V2 blur_level_size(V4 area, i32 level) {
        return ceil((area.zw - area.xy) / exp2((f32)(level)));
    }

    V3 blur_level_tap(GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even, i32 level, V2 atlas_pixel) {
        if (level == 2 || level == 4) return texture(background_blurred_even, atlas_pixel / (V2)textureSize(background_blurred_even, 0)).rgb;
        return texture(background_blurred_odd, atlas_pixel / (V2)textureSize(background_blurred_odd, 0)).rgb;
    }

    V3 blur_level(GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even, V4 area, i32 level, V2 window_pixel) {
        if (level == 0) return texture(background, (window_pixel - area.xy) / (V2)textureSize(background, 0)).rgb;
        f32 gap = 8.0;
        f32 offset = 0.0;
        if (level >= 3) offset = blur_level_size(area, level - 2).x + gap;
        if (level == 5) offset += blur_level_size(area, 1).x + gap;
        V2 q = clamp((window_pixel - area.xy) / exp2((f32)(level)), (V2)1.5, max(blur_level_size(area, level) - 1.5, (V2)1.5));
        q.x += offset;
        V3 sum = 2.0 * (blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ -0.5, -0.5 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ 0.5, -0.5 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ -0.5, 0.5 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ 0.5, 0.5 }));
        sum += blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ -1.0, 0.0 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ 1.0, 0.0 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ 0.0, -1.0 }) + blur_level_tap(background_blurred_odd, background_blurred_even, level, q + (V2){ 0.0, 1.0 });
        return sum / 12.0;
    }

    V3 material_color_2019(Material material, Material_Point point, GPU_Texture_Id background, GPU_Texture_Id background_blurred_odd, GPU_Texture_Id background_blurred_even) {
        V3 color = point.base_color;
        if (material.transparency > 0.0) {
            f32 blur_radius = material.background_blur * point.scale;
            f32 level = clamp(log2(max(blur_radius, 1.0) / 1.2), 0.0, (f32)(point.background_blur_level_count));
            i32 lower = (i32)(floor(level));
            V3 lower_color = blur_level(background, background_blurred_odd, background_blurred_even, point.background_area, lower, point.pixel);
            i32 upper = min(lower + 1, point.background_blur_level_count);
            V3 upper_color = blur_level(background, background_blurred_odd, background_blurred_even, point.background_area, upper, point.pixel);
            V3 behind = oklab_from_srgb(mix(lower_color, upper_color, level - (f32)(lower)));
            behind.yz *= 1.12;
            behind = lighten(behind, 0.5);
            behind.x *= mix(0.95, 1.04, point.lit_fraction);
            color = mix(color, behind, material.transparency);
        }
        if (point.is_pressed) color = darken(color, 0.17);
        color = color_with_highlight(color, material, point);
        return color_with_border(color, material, point);
    }
)
META(vertex_shader = material_vertex, fragment_shader = material_fragment, material_color = material_color_2019)
extern const GPU_Shader shader_material_2019;

static const Base_UI_Theme_Preset base_ui_theme_preset_2019 = {
    .colors_light = {
        .background_color = 0xecececff,
        .foreground_color = 0x262626ff,
        .accent_color = 0x007affff,
        .content_color = 0xffffffff,
        .control_color = 0xffffffff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0xffffff73, .textured_highlight_top_color = 0, .material_highlight_top_color = 0,
    },
    .colors_dark = {
        .background_color = 0x303031ff,
        .foreground_color = 0xe8e8e8ff,
        .accent_color = 0x2e6bdeff,
        .content_color = 0x1e1e1fff,
        .control_color = 0x656566ff,
        .chrome_lightness_offset = 0,
        .contrast = 1.f,
        .textured_highlight_below_color = 0, .textured_highlight_top_color = 0xffffff45, .material_highlight_top_color = 0xffffff45,
    },
    .style = {
        .material_shader = &shader_material_2019,
        .tones = {
            [Base_UI_Color_NONE] = {0},
            [Base_UI_Color_INDICATOR_CHECKED] = {0},
            [Base_UI_Color_BUTTON_DESTROYS] = {0},
            [Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] = {0},
            [Base_UI_Color_TEXTURED_HIGHLIGHT_TOP] = {0},
            [Base_UI_Color_TEXT_STRONG] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_BEZEL_GRADIENT_BORDER] = { .position = 0.3146f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_BEZEL_GRADIENT] = { .position = -0.0414f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_GRADIENT_PRESSED] = { .position = 0.0933f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED_BORDER] = { .position = 0.2684f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_BEZEL_TEXTURED] = { .position = 0.0601f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_BEZEL_TEXTURED_DISABLED] = { .position = 0.7907f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_BEZEL_TEXTURED_PRESSED] = { .position = 0.1443f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_CHECK_MARK] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_COLUMN_HEADER_BOTTOM] = { .position = -0.0134f },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR] = { .position = -1.2312f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_COLUMN_HEADER_SEPARATOR_SORTED] = { .position = -1.2312f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_COLUMN_HEADER_TOP] = { .position = -0.0134f },
            [Base_UI_Color_COLUMN_HEADER_TOP_PRESSED] = { .position = 0.0721f },
            [Base_UI_Color_COLUMN_HEADERS_BOTTOM] = { .position = -0.0134f },
            [Base_UI_Color_COLUMN_HEADERS_LINE] = { .position = 0.1656f, .chroma = 0.014f },
            [Base_UI_Color_COLUMN_HEADERS_TOP] = { .position = -0.0134f },
            [Base_UI_Color_COMBO_BOX_DIVIDER] = { .position = -0.6884f, .surface = Base_UI_Surface_ACCENT },
            [Base_UI_Color_COMBO_BOX_FIELD] = { .position = 0.5f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_SEARCH_FIELD] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_BORDER] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_DISABLED_BORDER] = { .position = 0.0743f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_CONTROL_DISABLED] = { .position = 0.5281f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_CONTROL_PRESSED] = { .position = 0.1443f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_TEXT_DISABLED] = { .position = 0.6032f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_DISCLOSURE_TRIANGLE] = { .position = 0.5012f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] = { .position = 0.7927f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED] = { .position = 1.f, .transparency = 0.851f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT] = { .position = 0.5463f, .surface = Base_UI_Surface_ACCENT },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM] = { .position = 0.3662f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT] = { .position = 1.0518f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP] = { .position = 0.3197f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_DOCUMENT_TAB_SEPARATOR] = { .position = 0.2652f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TAB_TEXT] = { .position = 1.7246f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT] = { .position = 1.5363f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED] = { .position = 1.0518f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_DOCUMENT_TABS_BOTTOM] = { .position = 0.1635f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_DOCUMENT_TABS_TOP] = { .position = 0.1534f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_EMBOSS_HIGHLIGHT] = { .transparency = 1.f },
            [Base_UI_Color_EMBOSS_SHADOW] = { .transparency = 1.f },
            [Base_UI_Color_FOCUS_RING] = { .position = -0.1509f, .chroma = 0.704f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER] = { .position = -0.0526f, .chroma = 0.86f, .surface = Base_UI_Surface_ACCENT },
            [Base_UI_Color_INDICATOR_CHECKED_BOTTOM] = { .position = 0.8842f, .chroma = 0.793f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM] = { .position = -0.0821f, .chroma = 0.799f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP] = { .position = -0.0504f, .chroma = 0.797f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_INDICATOR_CHECKED_TOP] = { .position = 0.8972f, .chroma = 0.796f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM] = { .position = 0.0041f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_LIST_BACKGROUND] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_BORDER] = { .position = 0.3582f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_LIST_INSERTION_CIRCLE] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_INSERTION] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_BOTTOM] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_TOP] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TEXT_SELECTION] = { .position = 0.3f, .chroma = 0.45f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_LIST_STRIPE] = { .position = -0.039f, .chroma = 0.005f },
            [Base_UI_Color_MENU_BAR_BOTTOM] = { .position = 0.0978f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_MENU_BAR] = { .position = 0.0978f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_MENU_BAR_LINE] = { .position = -1.5021f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_MENU_BORDER] = { .position = 0.1672f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_MENU] = { .position = -0.0531f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_MENU_HIGHLIGHT] = { .position = 0.9975f, .chroma = 0.796f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_MENU_SEPARATOR] = { .position = -1.1771f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_MENU_SHADOW] = { .position = 1.f, .transparency = 0.651f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PROGRESS_STRIPE_DARK] = { .position = 0.93f, .chroma = 0.847f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_PROGRESS_STRIPE_LIGHT] = { .position = 0.3727f, .chroma = 0.695f },
            [Base_UI_Color_PROGRESS_TRACK_BORDER] = { .position = 0.2603f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_PROGRESS_TRACK_BOTTOM] = { .position = -0.3189f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_PROGRESS_TRACK_TOP] = { .position = -0.693f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_RADIO_BUTTON_DOT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SCROLL_BAR_ARROW_BORDER] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_SCROLL_BAR_ARROW] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SCROLL_BAR_ARROW_ICON] = { .position = 0.5012f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_SCROLL_BAR_ARROW_PRESSED] = { .position = -0.6394f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_SCROLL_BAR_TRACK] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_TEXT_SECONDARY] = { .position = 0.5936f, .surface = Base_UI_Surface_CONTENT },
            [Base_UI_Color_SELECTION_DISABLED_BORDER] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_SELECTION_DISABLED] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_SELECTION_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEPARATOR_DARK] = { .position = 0.1393f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEPARATOR_LIGHT] = { .position = -0.0382f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SLIDER_TICK] = { .position = 0.4443f },
            [Base_UI_Color_SLIDER_TICK_DISABLED] = { .position = 0.1635f },
            [Base_UI_Color_SLIDER_TRACK_BORDER] = { .position = 0.5712f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED] = { .position = 0.224f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SLIDER_TRACK_BOTTOM] = { .position = 0.4716f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM] = { .position = 0.0993f },
            [Base_UI_Color_SLIDER_TRACK_DISABLED_TOP] = { .position = 0.0993f },
            [Base_UI_Color_SLIDER_TRACK_SHADOW] = { .position = 0.5712f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SLIDER_TRACK_TOP] = { .position = 0.4716f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_SPLIT_DIVIDER] = { .position = -1.2312f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_TAB_TOOLBAR_BORDER] = { .position = 0.2876f, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_TAB_TOOLBAR] = { .position = 0.1055f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_TOOLBAR_PRESSED] = { .position = 0.1424f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW_BORDER] = { .position = 0.1362f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_TAB_VIEW] = { .position = 0.0449f },
            [Base_UI_Color_TEXT] = { .position = 1.f },
            [Base_UI_Color_WINDOW_BORDER] = { .position = 0.2756f },
            [Base_UI_Color_WINDOW] = {0},
            [Base_UI_Color_WINDOW_SHADOW] = { .position = 1.f, .transparency = 0.471f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_BAR_LINE] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE] = { .position = 0.7978f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED] = { .position = 0.09f, .chroma = 1.f, .tint = Base_UI_Tint_SIGNAL, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_FLAT] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR] = { .position = -0.8539f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_BORDER] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT] = { .position = 1.f },
            [Base_UI_Color_SEGMENT_SELECTED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            [Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT] = { .position = 1.f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_SEGMENT_SELECTED_BORDER] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_UNIFIED_TOOLBAR_TOP] = { .position = -0.3722f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM] = { .position = 0.3585f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_UNIFIED_TOOLBAR_LINE] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_WINDOW_TITLE_INACTIVE] = { .position = 0.2967f },
            [Base_UI_Color_TOOLBAR_LINE] = { .position = 0.2716f, .surface = Base_UI_Surface_CONTENT, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_TOP] = { .position = 0.0136f, .chroma = 0.005f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SOURCE_LIST_BOTTOM] = { .position = 0.0136f, .chroma = 0.005f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_HELP_TAG_BACKGROUND] = { .position = 0.4755f, .ink = Base_UI_Ink_CONTROL },
            [Base_UI_Color_HELP_TAG_TEXT] = { .position = 1.f },
            [Base_UI_Color_HELP_TAG_BORDER] = { .position = -1.938f, .ink = Base_UI_Ink_CONTENT },
            [Base_UI_Color_HELP_TAG_SHADOW] = { .position = 1.f, .transparency = 0.8f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_TOP] = { .position = 0.2311f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_BORDER_BOTTOM] = { .position = 0.1702f, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP] = { .position = 0.5191f, .chroma = 0.86f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM] = { .position = -0.0557f, .chroma = 0.851f, .surface = Base_UI_Surface_ACCENT },
            [Base_UI_Color_TEXTURED_TOP] = { .position = 0.0122f, .surface = Base_UI_Surface_CONTROL },
            [Base_UI_Color_TEXTURED_BOTTOM] = { .position = 0.0902f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
            [Base_UI_Color_TEXTURED_BORDER] = { .position = 0.2684f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
            [Base_UI_Color_SEGMENT_DIVIDER] = { .position = 0.0789f, .chroma = 0.005f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_BLACK },
        },
        .material_tones = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                [Base_UI_Material_Color_BASE] = { .position = 1.f, .ink = Base_UI_Ink_CONTROL },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = -0.6884f, .surface = Base_UI_Surface_ACCENT },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.2039f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.0356f, .chroma = 0.958f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.669f, .chroma = 0.713f, .surface = Base_UI_Surface_BLACK, .ink = Base_UI_Ink_WHITE },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.42f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.4681f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.4681f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.4681f, .surface = Base_UI_Surface_CONTROL, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_GLOW] = { .position = 0.655f, .chroma = 0.4f, .hue_offset = 9.f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.0356f, .chroma = 0.958f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_WHITE },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.669f, .chroma = 0.713f, .surface = Base_UI_Surface_BLACK, .ink = Base_UI_Ink_WHITE },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.0708f, .chroma = 1.039f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.97f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.6648f, .surface = Base_UI_Surface_CONTROL },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.6744f, .surface = Base_UI_Surface_CONTROL },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.723f, .surface = Base_UI_Surface_CONTROL },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.89f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SELECTION] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = 0.1118f, .chroma = 0.873f, .surface = Base_UI_Surface_ACCENT, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_PANEL] = {
                [Base_UI_Material_Color_BASE] = { .position = 0.0766f },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = -1.8287f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = -1.0692f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_MENU] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.0531f, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
            },
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .transparency = 1.f, .ink = Base_UI_Ink_BLACK },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .transparency = 0.85f, .ink = Base_UI_Ink_WHITE },
            },
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                [Base_UI_Material_Color_BASE] = { .position = -0.1235f, .ink = Base_UI_Ink_ACCENT },
                [Base_UI_Material_Color_BORDER_TOP] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_BORDER_BOTTOM] = { .position = -0.2124f, .ink = Base_UI_Ink_CONTENT },
                [Base_UI_Material_Color_GLOW] = { .position = 1.f, .ink = Base_UI_Ink_WHITE },
            },
        },
        .materials = {
            [Base_UI_Material_Kind_NONE] = {0},
            [Base_UI_Material_Kind_CONTROL_PLAIN] = {
                .corner_radius = 4.f,
                .highlight = 0.05f,
                .highlight_softness = 1.f,
                .highlight_height = 1.f,
                .border = 1.f,
                .border_width = 0.5f,
                .shadow = 0.3f,
            },
            [Base_UI_Material_Kind_CONTROL_STRONG] = {
                .highlight = 0.25f,
                .highlight_softness = 1.f,
                .highlight_height = 1.f,
                .border = 1.f,
                .border_width = 0.5f,
                .shadow = 0.3f,
            },
            [Base_UI_Material_Kind_SCROLL_BAR] = {0},
            [Base_UI_Material_Kind_INSET] = {
                .corner_radius = 4.f,
                .highlight = 0.25f,
                .highlight_softness = 1.f,
                .highlight_height = 1.f,
                .border = 1.f,
                .border_width = 0.5f,
            },
            [Base_UI_Material_Kind_INSET_TEXTURED] = {
                .border = 1.f,
                .border_width = 0.5f,
            },
            [Base_UI_Material_Kind_SELECTION] = {0},
            [Base_UI_Material_Kind_PANEL] = {
                .border = 1.f,
                .border_width = 0.5f,
            },
            [Base_UI_Material_Kind_SCROLL_TROUGH] = {0},
            [Base_UI_Material_Kind_SCROLL_ARROW] = {
                .border = 1.f,
                .border_width = 0.5f,
                .border_is_horizontal_only = true,
            },
            [Base_UI_Material_Kind_MENU] = {
                .transparency = 0.1f,
                .background_blur = 10.f,
                .border = 1.f,
                .border_width = 0.5f,
            },
        },
        .controls = {
            .popup_arrows_have_strong_background = true,
            .textured_divider_inset = 4.f,
        },
        .motion = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .motion_for_finger = {
            .dialog_close = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .dialog_open = { .spring_duration_seconds = 0.35f, .settle_distance = 0.002f },
            .panel_rise_distance = 24.f,
        },
        .metrics = {
            .font_size = 13.f,
            .small_font_size = 12.f,
            .menu_font_size = 14.f,
            .focus_ring_width = 2.f,
            .push_button_minimum_width = 68.f,
            .push_button_padding_horizontal = 14.f,
            .push_button_padding_vertical = 2.5f,
            .push_button_radius = 4.f,
            .bezel_gradient_padding = 6.f,
            .bezel_none_popup_padding_left = 14.f,
            .bezel_none_popup_padding_right = 2.f,
            .bezel_textured_radius = 3.f,
            .checkbox_size = 14.f,
            .checkbox_radius = 3.f,
            .checkbox_label_gap = 6.f,
            .checkbox_padding_vertical = 2.f,
            .checkbox_padding_right = 4.f,
            .radio_button_size = 16.f,
            .radio_button_inset = 2.f,
            .radio_button_dot_size = 6.f,
            .radio_button_label_gap = 6.f,
            .radio_button_padding_horizontal = 2.f,
            .radio_button_padding_vertical = 1.f,
            .radio_button_stack_gap = 4.f,
            .column_header_padding_left = 5.f,
            .column_header_gap = 2.f,
            .column_header_sort_arrow_width = 7.f,
            .column_header_sort_arrow_height = 6.f,
            .column_header_sort_arrow_padding = 4.f,
            .column_headers_height = 16.f,
            .column_minimum_width = 16.f,
            .column_resize_handle_width = 6.f,
            .list_row_padding_horizontal = 8.f,
            .source_list_header_font_size = 11.f,
            .source_list_header_padding_left = 9.f,
            .source_list_header_padding_top = 9.f,
            .source_list_header_padding_bottom = 3.f,
            .list_row_padding_vertical = 3.f,
            .list_row_gap = 6.f,
            .list_stripe_height = 18.f,
            .disclosure_padding_left = 2.f,
            .disclosure_padding_right = 4.f,
            .disclosure_padding_vertical = 1.f,
            .disclosure_gap = 5.f,
            .disclosure_radius = 3.f,
            .disclosure_triangle_breadth = 7.f,
            .disclosure_triangle_length = 5.f,
            .disclosure_triangle_room = 10.f,
            .document_tab_padding = 20.f,
            .document_tab_close_size = 14.f,
            .document_tab_close_offset = 5.f,
            .document_tab_cross_size = 7.f,
            .document_tabs_height = 20.f,
            .document_tabs_add_width = 24.f,
            .document_tabs_plus_size = 9.f,
            .popup_row_gap = 6.f,
            .popup_row_padding_along = 1.f,
            .popup_row_padding_across = 20.f,
            .popup_button_padding_left = 10.f,
            .popup_button_padding_right = 26.f,
            .popup_button_gap = 6.f,
            .popup_arrows_strong_background_width = 19.f,
            .popup_arrow_width = 4.5f,
            .popup_arrow_height = 3.5f,
            .pull_down_arrow_width = 5.f,
            .pull_down_arrow_height = 4.f,
            .popup_arrow_gap = 2.f,
            .popup_arrow_area_width = 18.f,
            .popup_arrow_inset_when_left = 3.f,
            .combo_box_arrow_width = 18.f,
            .text_field_padding_horizontal = 3.f,
            .text_field_padding_vertical = 2.f,
            .menu_padding_vertical = 4.f,
            .menu_radius = 5.f,
            .menu_shadow_offset = 4.f,
            .menu_shadow_blur = 16.f,
            .menu_scroll_arrow_length = 6.f,
            .menu_scroll_arrow_breadth = 7.f,
            .menu_bar_height = 22.f,
            .menu_bar_title_inset = 10.f,
            .menu_bar_title_padding = 9.f,
            .menu_row_padding_left = 6.f,
            .menu_row_padding_right = 14.f,
            .menu_row_padding_vertical = 1.f,
            .menu_check_column_width = 14.f,
            .menu_check_mark_width = 9.f,
            .menu_check_mark_height = 10.f,
            .menu_shortcut_gap = 28.f,
            .menu_separator_padding = 5.f,
            .menu_submenu_overlap = 4.f,
            .menu_submenu_arrow_size = 8.f,
            .tab_toolbar_padding_horizontal = 8.f,
            .tab_toolbar_padding_top = 4.f,
            .tab_toolbar_padding_bottom = 3.f,
            .tab_toolbar_gap = 2.f,
            .tab_toolbar_radius = 4.f,
            .tab_view_padding_top = 1.f,
            .tab_view_radius = 4.f,
            .tab_view_content_padding = 20.f,
            .group_box_padding = 20.f,
            .form_label_gap = 8.f,
            .form_label_gap_above = 8.f,
            .segment_padding_horizontal = 10.f,
            .help_tag_offset_below_mouse = 20.f,
            .slider_readout_offset_above = 22.f,
            .slider_width = 200.f,
            .slider_knob_size = 20.f,
            .slider_track_height = 4.5f,
            .slider_track_border_width = 1.f,
            .slider_tick_area_height = 8.f,
            .slider_tick_gap = 2.f,
            .slider_tick_length = 5.f,
            .slider_pointed_knob_width = 15.f,
            .slider_pointed_knob_height = 17.f,
            .slider_pointed_knob_rise = 5.f,
            .split_divider_handle_size = 7.f,
            .scroll_bar_thickness = 15.f,
            .scroll_thumb_inset_along = 1.f,
            .scroll_thumb_inset_across = 1.f,
            .scroll_thumb_minimum_length = 18.f,
            .scroll_arrow_icon_length = 5.5f,
            .scroll_arrow_icon_breadth = 7.f,
            .stepper_width = 15.f,
            .stepper_height = 24.f,
            .stepper_arrow_width = 5.f,
            .stepper_arrow_height = 3.5f,
            .spinner_size = 16.f,
            .switch_width = 38.f,
            .switch_height = 22.f,
            .switch_knob_inset = 1.5f,
            .progress_bar_height = 12.f,
            .progress_bar_radius = 4.f,
            .window_radius = 5.f,
            .window_shadow_offset = 11.f,
            .window_shadow_blur = 24.f,
            .window_shadow_spread = 5.5f,
            .window_resize_grab_outside = 7.f,
            .window_resize_grab_inside = 4.f,
            .window_title_bar_padding_horizontal = 8.f,
            .window_title_bar_padding_vertical = 5.f,
            .window_close_button_size = 16.f,
            .window_close_glyph_size = 7.f,
            .title_bar_height = 22.f,
            .title_bar_button_width = 32.f,
            .title_bar_glyph_size = 10.f,
            .toolbar_padding_horizontal = 8.f,
            .toolbar_padding_top = 2.f,
            .toolbar_padding_bottom = 9.f,
            .window_edge_padding = 16.f,
            .toolbar_gap = 8.f,
            .toolbar_pull_down_padding_left = 8.f,
            .toolbar_pull_down_padding_right = 16.f,
            .window_content_padding_horizontal = 20.f,
            .window_content_padding_top = 16.f,
            .window_content_padding_bottom = 20.f,
            .window_content_gap = 16.f,
        },
    },
};

static const f32 base_ui__default_button_pulse_lightening = 0.35f;

typedef struct {
    Base_UI_Color text;
    Base_UI_Color backgrounds[24];
    Base_UI_Material_Kind material_backgrounds[4];
} Base_UI_Text_Backgrounds;

typedef struct {
    u32 color;
    f32 transparency;
} Base_UI__Contrast_Background;

typedef u8 Base_UI__Contrast_Measure;
enum {
    Base_UI__Contrast_Measure_RATIO,
    Base_UI__Contrast_Measure_APCA,
};

static f32 base_ui__contrast_worst(u32 text, const Base_UI__Contrast_Background *backgrounds, u32 background_count, Base_UI__Contrast_Measure measure) {
    V4 text_oklch = {0};
    colour_oklch_from_packed(text, (f32 *)&text_oklch);
    f32 worst = 1000.f;
    for (u32 background_index = 0; background_index < background_count; background_index += 1) {
        u32 background = backgrounds[background_index].color;
        bool is_visible = (background & 0xff) != 0;
        if (is_visible) {
            f32 transparency = backgrounds[background_index].transparency;
            bool background_reaches_text = false;
            if (transparency > 0) {
                V4 background_oklch = {0};
                colour_oklch_from_packed(background, (f32 *)&background_oklch);
                bool text_is_lighter = text_oklch.x > background_oklch.x;
                u32 worst_backdrop = text_is_lighter ? 0xffffffff : 0x000000ff;
                background = colour_mixed(background, worst_backdrop, transparency);
                colour_oklch_from_packed(background, (f32 *)&background_oklch);
                background_reaches_text = text_is_lighter ? background_oklch.x >= text_oklch.x : background_oklch.x <= text_oklch.x;
            }

            f32 contrast = 0;
            if (!background_reaches_text) contrast = measure == Base_UI__Contrast_Measure_APCA ? colour_contrast_apca(text, background) : colour_contrast_ratio(text, background);
            worst = MIN(worst, contrast);
        }
    }
    return worst;
}

static const Base_UI_Theme *base_ui_theme;

static animate_State base_ui__animations;

static Rectangle_Draw base_ui__focus_outline;
enum { BASE_UI__FOCUS_ARRIVE_ANIMATION_ID = 0x666f6375, BASE_UI__FOCUS_GLOW_ANIMATION_ID };

typedef struct {
    ui_Box *box;
    u32 key_hash;
    ui_Rectangle rectangle;
    f32 radius;
    f64 seconds;
} Base_UI_Click_Source;

static Base_UI_Click_Source base_ui__click_source;

typedef u8 Base_UI_Panel_Kind;
enum {
    Base_UI_Panel_Kind_DIALOG,
    Base_UI_Panel_Kind_MENU,
    Base_UI_Panel_Kind_SHEET,

    Base_UI_Panel_Kind_COUNT,
};

typedef struct {
    ui_Box *layer;
    ui_Box *box;
    Base_UI_Click_Source source;
    Base_UI_Panel_Kind kind;
    u64 id;
    bool is_visible;
    bool only_fades;
} Base_UI_Panel;

enum { BASE_UI_PANEL_COUNT_MAX = 16 };
static Base_UI_Panel base_ui__panels[BASE_UI_PANEL_COUNT_MAX];
static u32 base_ui__panel_count;

static void base_ui__click_source_set(ui_State *ui, ui_Box *box) {
    base_ui__click_source = (Base_UI_Click_Source){
        .box = box,
        .key_hash = box->key_hash,
        .rectangle = box->rectangle,
        .radius = box->style.border_radius,
        .seconds = ui->seconds,
    };
}

static void base_ui__panel_add(ui_Box *layer, ui_Box *box, Base_UI_Click_Source source, Base_UI_Panel_Kind kind) {
    assert(base_ui__panel_count < BASE_UI_PANEL_COUNT_MAX);
    base_ui__panels[base_ui__panel_count] = (Base_UI_Panel){ .layer = layer, .box = box, .source = source, .kind = kind };
    base_ui__panel_count += 1;
}

enum { BASE_UI_MOVING_SELECTION_COUNT_MAX = 32 };
static ui_Box *base_ui__moving_selections[BASE_UI_MOVING_SELECTION_COUNT_MAX];
static u32 base_ui__moving_selection_count;

static void base_ui__selection_moves_to(ui_Box *selected) {
    selected->parent->finger_slides_inside = true;
    bool has_room = base_ui__moving_selection_count < BASE_UI_MOVING_SELECTION_COUNT_MAX;
    if (has_room) {
        base_ui__moving_selections[base_ui__moving_selection_count] = selected;
        base_ui__moving_selection_count += 1;
    }
}

static bool base_ui__selection_may_move_over(const ui_Box *box, const ui_Box *selected) {
    bool same_draw = (box->user_data & 0xff) == (selected->user_data & 0xff);
    ui_Flags flags_compared = ui_Flag_CLICKABLE | ui_Flag_FLOATING | ui_Flag_CHILD_AXIS_Y;
    bool same_flags = (box->flags & flags_compared) == (selected->flags & flags_compared);
    return box != selected && same_draw && same_flags && box->hash_string[0] != 0;
}

enum { BASE_UI_MAX_ZOOMED_BOXES = 16 };
static struct { ui_Box *box; f32 zoom; ui_Rectangle laid_out_rectangle; f32 laid_out_border_radius; } base_ui__zoomed_boxes[BASE_UI_MAX_ZOOMED_BOXES];
static u32 base_ui__zoomed_box_count;

#define BASE_TEXT_SHORTCUT(key_, modifiers_, kind_, movement_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_##kind_, .movement = text_input_Movement_##movement_ } }
#define BASE_TEXT_SHORTCUT_VERTICAL(key_, modifiers_, kind_, line_step_, steps_page_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_##kind_, .movement = text_input_Movement_OFFSET_VERTICAL }, .line_step = line_step_, .steps_page = steps_page_, .is_multi_line_only = true }
#define BASE_TEXT_SHORTCUT_PASTE(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_INSERT }, .action = Base_Text_Shortcut_Action_PASTE }
#define BASE_TEXT_SHORTCUT_UNDO(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .action = Base_Text_Shortcut_Action_UNDO }
#define BASE_TEXT_SHORTCUT_REDO(key_, modifiers_) { .key = key_, .modifiers = modifiers_, .action = Base_Text_Shortcut_Action_REDO }
#define BASE_TEXT_SHORTCUT_TAB { .key = App_Key_TAB, .command = { .kind = text_input_Command_Kind_INSERT, .insert = "	", .insert_count = 1 }, .is_multi_line_only = true }
#define BASE_TEXT_SHORTCUT_NEWLINE(modifiers_) { .key = App_Key_RETURN, .modifiers = modifiers_, .command = { .kind = text_input_Command_Kind_INSERT, .insert = "\n", .insert_count = 1 }, .is_multi_line_only = true }

static const Base_Text_Shortcut base_text_shortcuts_windows_linux[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_CONTROL, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_CONTROL, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_HOME, 0, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, 0, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_CONTROL, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_CONTROL, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, App_Modifier_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, App_Modifier_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, 0, MOVE, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, 0, MOVE, 1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, App_Modifier_SHIFT, SELECT, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, App_Modifier_SHIFT, SELECT, 1, true),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_CONTROL, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_CONTROL | App_Modifier_SHIFT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_CONTROL, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_SHIFT, CUT, LEFT),
    BASE_TEXT_SHORTCUT('A', App_Modifier_CONTROL, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', App_Modifier_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_INSERT, App_Modifier_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', App_Modifier_CONTROL, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_PASTE(App_Key_INSERT, App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_UNDO('Z', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO(App_Key_BACKSPACE, App_Modifier_ALT),
    BASE_TEXT_SHORTCUT_REDO('Y', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_REDO('Z', App_Modifier_CONTROL | App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

static const Base_Text_Shortcut base_text_shortcuts_macos[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_ALT, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_ALT, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_ALT | App_Modifier_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_ALT | App_Modifier_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SUPER, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SUPER, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_UP, App_Modifier_SUPER, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, App_Modifier_SUPER, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, App_Modifier_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, App_Modifier_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_ALT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_SUPER, DELETE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_ALT, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT('A', App_Modifier_SUPER, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', App_Modifier_SUPER, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', App_Modifier_SUPER, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', App_Modifier_SUPER),
    BASE_TEXT_SHORTCUT_UNDO('Z', App_Modifier_SUPER),
    BASE_TEXT_SHORTCUT_REDO('Z', App_Modifier_SUPER | App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT('A', App_Modifier_CONTROL, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT('E', App_Modifier_CONTROL, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT('B', App_Modifier_CONTROL, MOVE, LEFT),
    BASE_TEXT_SHORTCUT('F', App_Modifier_CONTROL, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT_VERTICAL('P', App_Modifier_CONTROL, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL('N', App_Modifier_CONTROL, MOVE, 1, false),
    BASE_TEXT_SHORTCUT('D', App_Modifier_CONTROL, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT('H', App_Modifier_CONTROL, DELETE, LEFT),
    BASE_TEXT_SHORTCUT('K', App_Modifier_CONTROL, DELETE, LINE_END),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

static const Base_Text_Shortcut base_text_shortcuts_web[] = {
    BASE_TEXT_SHORTCUT(App_Key_LEFT, 0, MOVE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, 0, MOVE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SHIFT, SELECT, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SHIFT, SELECT, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_CONTROL, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_CONTROL, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_ALT, MOVE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_ALT, MOVE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_ALT | App_Modifier_SHIFT, SELECT, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_ALT | App_Modifier_SHIFT, SELECT, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_HOME, 0, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, 0, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SUPER, MOVE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SUPER, MOVE, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_LEFT, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_RIGHT, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, LINE_END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_CONTROL, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_CONTROL, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_HOME, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_END, App_Modifier_CONTROL | App_Modifier_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, App_Modifier_SUPER, MOVE, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, App_Modifier_SUPER, MOVE, END),
    BASE_TEXT_SHORTCUT(App_Key_UP, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, START),
    BASE_TEXT_SHORTCUT(App_Key_DOWN, App_Modifier_SUPER | App_Modifier_SHIFT, SELECT, END),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, 0, MOVE, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, 0, MOVE, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_UP, App_Modifier_SHIFT, SELECT, -1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_DOWN, App_Modifier_SHIFT, SELECT, 1, false),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, 0, MOVE, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, 0, MOVE, 1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_UP, App_Modifier_SHIFT, SELECT, -1, true),
    BASE_TEXT_SHORTCUT_VERTICAL(App_Key_PAGE_DOWN, App_Modifier_SHIFT, SELECT, 1, true),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, 0, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_SHIFT, DELETE, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_CONTROL, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_CONTROL | App_Modifier_SHIFT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_ALT, DELETE, WORD_START_PREVIOUS),
    BASE_TEXT_SHORTCUT(App_Key_BACKSPACE, App_Modifier_SUPER, DELETE, LINE_START),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, 0, DELETE, RIGHT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_CONTROL, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_ALT, DELETE, WORD_END_NEXT),
    BASE_TEXT_SHORTCUT(App_Key_DELETE, App_Modifier_SHIFT, CUT, LEFT),
    BASE_TEXT_SHORTCUT('A', App_Modifier_CONTROL, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('A', App_Modifier_SUPER, SELECT_ALL, LEFT),
    BASE_TEXT_SHORTCUT('C', App_Modifier_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('C', App_Modifier_SUPER, COPY, LEFT),
    BASE_TEXT_SHORTCUT(App_Key_INSERT, App_Modifier_CONTROL, COPY, LEFT),
    BASE_TEXT_SHORTCUT('X', App_Modifier_CONTROL, CUT, LEFT),
    BASE_TEXT_SHORTCUT('X', App_Modifier_SUPER, CUT, LEFT),
    BASE_TEXT_SHORTCUT_PASTE('V', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO('Z', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_UNDO('Z', App_Modifier_SUPER),
    BASE_TEXT_SHORTCUT_REDO('Y', App_Modifier_CONTROL),
    BASE_TEXT_SHORTCUT_REDO('Z', App_Modifier_CONTROL | App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_REDO('Z', App_Modifier_SUPER | App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_NEWLINE(0),
    BASE_TEXT_SHORTCUT_NEWLINE(App_Modifier_SHIFT),
    BASE_TEXT_SHORTCUT_TAB,
};

typedef struct {
    const Base_Text_Shortcut *shortcuts;
    u32 count;
} Base_Text_Shortcuts;

enum {
    BASE_TEXT_SHORTCUTS_ARE_WEB = BASE_OS == BASE_OS_WASM,
    BASE_TEXT_SHORTCUTS_ARE_MACOS = !!(BASE_OS & BASE_OS_ANY_APPLE),
};
static const Base_Text_Shortcuts base_text_shortcuts = {
    .shortcuts = BASE_TEXT_SHORTCUTS_ARE_WEB ? base_text_shortcuts_web : BASE_TEXT_SHORTCUTS_ARE_MACOS ? base_text_shortcuts_macos : base_text_shortcuts_windows_linux,
    .count = BASE_TEXT_SHORTCUTS_ARE_WEB ? COUNT_OF(base_text_shortcuts_web) : BASE_TEXT_SHORTCUTS_ARE_MACOS ? COUNT_OF(base_text_shortcuts_macos) : COUNT_OF(base_text_shortcuts_windows_linux),
};

static ui_Box *base_ui__text_focus_box;
static bool base_ui__text_focus_is_multi_line;

typedef struct {
    u32 owner_key_hash;
    u64 frame_id_of_list;
    i32 step;
    bool confirms;
    bool closes;
} Base_UI_Combo_Box_Keys;
static Base_UI_Combo_Box_Keys base_ui__combo_box_keys;

static struct {
    ui_Box *bar;
    ui_Box *icon;
    ui_Box *line;
    ui_Box *button_close;
    ui_Box *button_maximise;
    ui_Box *button_minimise;
} base_ui__title_bar;

static ui_Box *base_ui__dialog_in_front;
static ui_Box *base_ui__dialog_in_front_next_frame;
static ui_Box *base_ui__dialog_awaiting_focus;
static ui_Box *base_ui__alert_buttons_extra;
static bool *base_ui__alert_is_open;

typedef struct {
    char text[64];
    u32 count;
    f32 seconds_since_input;
    u64 frame_id_of_input;
    bool is_matched;
} Base_UI_Type_Select;

static Base_UI_Type_Select base_ui__type_select;

typedef struct {
    Base_UI_List_State *state;
    ui_Box *rows;
    u32 first_row;
    u64 frame_id;
} Base_UI_Type_Select_List;

static Base_UI_Type_Select_List base_ui__type_select_list;

static bool base_ui__type_select_matches(u64 frame_id, const char *label) {
    Base_UI_Type_Select *type_select = &base_ui__type_select;
    bool matches = type_select->frame_id_of_input == frame_id && !type_select->is_matched && type_select->count > 0 && label != 0;
    for (u32 i = 0; matches && i < type_select->count; i += 1) {
        char typed = type_select->text[i];
        if (typed >= 'A' && typed <= 'Z') typed = (char)(typed - 'A' + 'a');
        char labelled = label[i];
        if (labelled >= 'A' && labelled <= 'Z') labelled = (char)(labelled - 'A' + 'a');
        matches = labelled != 0 && typed == labelled;
    }
    if (matches) type_select->is_matched = true;
    return matches;
}

static const char *base_ui__first_text(ui_Box *root) {
    const char *text = 0;
    int box_number = 0;
    for (ui_Box *box = root; text == 0 && box != 0 && box_number < UI_MAX_BOX_SLOTS; box = ui__box_next(box, root, true)) {
        box_number += 1;
        if (box->flags & ui_Flag_DRAW_TEXT) text = box->display_string;
    }
    assert(box_number < UI_MAX_BOX_SLOTS);
    return text;
}
static bool base_ui__cursor_is_hidden_by_typing;
static V2 base_ui__mouse_position_at_typing;

static f32 base_ui__default_button_pulse_phase;
static f32 base_ui__progress_stripe_phase;
static f32 base_ui__spinner_phase;
enum { BASE_UI_SPINNER_SPOKE_COUNT = 12 };

static ui_Box *base_ui_begin(ui_State *ui, App_Frame_Info *frame, f32 scale, const Base_UI_Theme_Preset *theme_preset, Base_UI_Appearance appearance) {
    ui->scale = scale;
    Platform *platform = ui->user_data;
    platform->cursor_shape = Cursor_Shape_POINTER;
    platform->text_input = (App_Text_Input){0};

    bool system_is_dark = !!(frame->preferences & App_Preference_DARK);
    bool is_dark = appearance == Base_UI_Appearance_SYSTEM ? system_is_dark : appearance == Base_UI_Appearance_DARK;
    static const Base_UI_Theme_Preset *theme_preset_derived;
    static bool is_dark_derived;
    static bool is_for_finger_derived;
    static f32 page_zoom_derived;
    bool is_for_finger = frame->main_pointer_is_finger;
    bool theme_is_stale = theme_preset != theme_preset_derived || is_dark != is_dark_derived || is_for_finger != is_for_finger_derived || fabsf(frame->page_zoom - page_zoom_derived) > 0;
    static bool motion_is_reduced_derived;
    bool motion_is_reduced = !!(frame->preferences & App_Preference_REDUCED_MOTION);
    theme_is_stale = theme_is_stale || motion_is_reduced != motion_is_reduced_derived;
    if (theme_is_stale) {
        V4 background = {0};
        const Base_UI_Theme_Preset_Colors *colors_preset = is_dark ? &theme_preset->colors_dark : &theme_preset->colors_light;
        colour_oklch_from_packed(colors_preset->background_color, (f32 *)&background);
        V4 foreground = {0};
        colour_oklch_from_packed(colors_preset->foreground_color, (f32 *)&foreground);
        V4 content = {0};
        colour_oklch_from_packed(colors_preset->content_color, (f32 *)&content);
        V4 control = {0};
        colour_oklch_from_packed(colors_preset->control_color, (f32 *)&control);
        V4 accent = {0};
        colour_oklch_from_packed(colors_preset->accent_color, (f32 *)&accent);

        const Base_UI_Theme_Preset_Style *style = &theme_preset->style;
        Base_UI_Metrics metrics = style->metrics;
        if (is_for_finger) {
            enum { METRIC_COUNT = sizeof(Base_UI_Metrics) / sizeof(f32) };
            f32 values[METRIC_COUNT] = {0};
            memcpy(values, &metrics, sizeof values);
            f32 values_for_finger[METRIC_COUNT] = {0};
            memcpy(values_for_finger, &style->metrics_for_finger, sizeof values_for_finger);
            for (u32 metric_index = 0; metric_index < METRIC_COUNT; metric_index += 1) {
                if (values_for_finger[metric_index] > 0) values[metric_index] = values_for_finger[metric_index];
            }
            memcpy(&metrics, values, sizeof metrics);
        }
        metrics.toolbar_padding_horizontal /= frame->page_zoom;
        metrics.window_edge_padding /= frame->page_zoom;
        Base_UI_Motion motion = is_for_finger ? style->motion_for_finger : style->motion;
        if (motion_is_reduced) {
            motion.focus_arrive = (animate_Curve){0};
            motion.glide.spring_duration_seconds = 0;
            motion.lean_distance_max = 0;
            motion.lean_distance_max_of_panel = 0;
            motion.panel_rise_distance = 0;
            motion.panels_grow_from_source = false;
            motion.menu_open.spring_bounce = 0;
            motion.selection_back_edge.spring_duration_seconds = 0;
            motion.selection_front_edge.spring_duration_seconds = 0;
            motion.selection_pull_max = 0;
            metrics.push_button_press_zoom = 0;
        }
        static Base_UI_Theme theme;
        theme = (Base_UI_Theme){
            .default_button_pulse_seconds = 1.5f,
            .text_scale_from_mouse_sizes = metrics.font_size / style->metrics.font_size,
            .progress_stripe_period_seconds = 0.55f,
            .spinner_period_seconds = 1.f,
            .disclosure_triangle_curve = { .spring_duration_seconds = 0.2f, .spring_bounce = 0, .settle_distance = 0.002f },
            .switch_knob_curve = { .spring_duration_seconds = 0.25f, .spring_bounce = 0, .settle_distance = 0.002f },
            .button_press_curve = { .spring_duration_seconds = 0.2f, .spring_bounce = 0, .settle_distance = 0.0005f },
            .button_release_curve = { .spring_duration_seconds = 0.5f, .spring_bounce = 0.5f, .settle_distance = 0.0015f },
            .look_fade_curve = { .spring_duration_seconds = 0.36f, .spring_bounce = 0.5f, .settle_distance = 0.002f },
            .reorder_curve = { .spring_duration_seconds = 0.1f, .spring_bounce = 0.15f, .settle_distance = 0.25f },
            .help_tag_style = {
                .font_size = 11.f,
                .padding = { [ui_Side_LEFT] = 5.f, [ui_Side_TOP] = 2.f, [ui_Side_RIGHT] = 5.f, [ui_Side_BOTTOM] = 2.f },
                .border_width = 1.f,
                .shadow_offset = { [ui_X] = 0, [ui_Y] = 2.f },
                .shadow_blur_radius = 4.f,
                .border_radius = 4.f,
            },
            .push_button_style = {
                .font_size = metrics.font_size,
                .padding = {
                    [ui_Side_LEFT] = metrics.push_button_padding_horizontal,
                    [ui_Side_TOP] = metrics.push_button_padding_vertical,
                    [ui_Side_RIGHT] = metrics.push_button_padding_horizontal,
                    [ui_Side_BOTTOM] = metrics.push_button_padding_vertical,
                },
                .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                .border_width = 1.f,
                .border_radius = metrics.push_button_radius,
            },
            .controls = style->controls,
            .metrics = metrics,
            .motion = motion,
            .material_shader = style->material_shader,
            .is_dark = is_dark,
        };
        memcpy(theme.materials, style->materials, sizeof theme.materials);
        for (Base_UI_Material_Kind kind = 0; kind < Base_UI_Material_Kind_COUNT; kind += 1) {
            f32 radius_for_finger = style->materials[kind].corner_radius_for_finger;
            if (is_for_finger && radius_for_finger > 0) theme.materials[kind].corner_radius = radius_for_finger;
        }

        u32 *colors = theme.colors;
        // NOTE(felix): Shading toward black from a surface darker than this lightness grows by reference / surface lightness, so a dark theme keeps about 0.75 of the light theme's shading contrast instead of the 0.35 that plain scaling leaves. Every light window is lighter than this, so light themes are unchanged.
        f32 shading_lightness_reference = 0.71f;
        f32 hue_drift_toward_white = -21.f;
        f32 hue_drift_toward_black = 24.f;
        f32 ink_lightness[Base_UI_Ink_COUNT] = {
            [Base_UI_Ink_FOREGROUND] = foreground.x,
            [Base_UI_Ink_WHITE] = 1.f,
            [Base_UI_Ink_BLACK] = 0,
            [Base_UI_Ink_CONTENT] = content.x,
            [Base_UI_Ink_CONTROL] = control.x,
            [Base_UI_Ink_ACCENT] = accent.x,
            [Base_UI_Ink_BACKGROUND] = background.x,
        };
        f32 surface_lightness[Base_UI_Surface_COUNT] = {
            [Base_UI_Surface_BACKGROUND] = background.x,
            [Base_UI_Surface_CONTENT] = content.x,
            [Base_UI_Surface_CONTROL] = control.x,
            [Base_UI_Surface_ACCENT] = accent.x,
            [Base_UI_Surface_BLACK] = 0,
        };
        f32 signal_hue = 24.7f;
        V4 tints[Base_UI_Tint_COUNT] = {
            [Base_UI_Tint_ACCENT] = accent,
            [Base_UI_Tint_SIGNAL] = { .x = accent.x, .y = accent.y, .z = signal_hue, .w = accent.w },
        };
        for (Base_UI_Material_Kind kind = 0; kind < Base_UI_Material_Kind_COUNT; kind += 1) {
            bool is_material = kind != Base_UI_Material_Kind_NONE;
            const Base_UI_Tone *tones = is_material ? (const Base_UI_Tone *)style->material_tones[kind] : (const Base_UI_Tone *)style->tones;
            u32 *tone_colors = is_material ? (u32 *)theme.material_colors[kind] : (u32 *)colors;
            u32 tone_first = is_material ? 0 : (u32)Base_UI_Color_NONE + 1;
            u32 tone_count = is_material ? (u32)Base_UI_Material_Color_COUNT : (u32)Base_UI_Color_COUNT;
            for (u32 index = tone_first; index < tone_count; index += 1) {
                Base_UI_Tone tone = tones[index];
                f32 position = tone.position * colors_preset->contrast;
                bool starts_from_window_or_content = tone.surface == Base_UI_Surface_BACKGROUND || tone.surface == Base_UI_Surface_CONTENT;
                bool is_shading = tone.ink == Base_UI_Ink_BLACK && starts_from_window_or_content && tone.position > 0 && tone.position < 1.f;
                if (is_shading) position = MIN(position * MAX(1.f, shading_lightness_reference / surface_lightness[tone.surface]), 1.f);
                f32 end_lightness = ink_lightness[tone.ink];
                f32 chrome_offset = tone.is_chrome ? colors_preset->chrome_lightness_offset : 0;
                f32 start_lightness = surface_lightness[tone.surface];
                f32 lightness = start_lightness + (end_lightness - start_lightness) * position + chrome_offset;
                V4 tint = tints[tone.tint];
                f32 toward_white = CLAMP((lightness - tint.x) / (1.f - tint.x), 0, 1.f);
                f32 toward_black = CLAMP((tint.x - lightness) / tint.x, 0, 1.f);
                f32 hue = tint.z + hue_drift_toward_white * toward_white + hue_drift_toward_black * toward_black + tone.hue_offset;
                f32 oklch[4] = { lightness, tint.y * tone.chroma, hue, 1.f - tone.transparency };
                u32 color = colour_packed_from_oklch(oklch);
                bool is_unset = (color & 0xff) == 0;
                tone_colors[index] = is_unset ? 0 : color;
            }
        }
        colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] = colors_preset->textured_highlight_below_color;
        colors[Base_UI_Color_TEXTURED_HIGHLIGHT_TOP] = colors_preset->textured_highlight_top_color;
        colors[Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] = colors_preset->material_highlight_top_color;
        colors[Base_UI_Color_BUTTON_DESTROYS] = colors_preset->button_destroys_color;
        if (colors_preset->list_selection_flat_color != 0) colors[Base_UI_Color_LIST_SELECTION_FLAT] = colors_preset->list_selection_flat_color;

        enum { TEXT_SEARCH_STEP_COUNT = 16, BISECTION_STEP_COUNT = 10 };
        f32 text_search_step = 1.f / (f32)TEXT_SEARCH_STEP_COUNT;
        u32 black = 0x000000ff;
        u32 white = 0xffffffff;
        f32 pulse_lightening = base_ui__default_button_pulse_lightening * style->controls.default_button_pulse;
        static const Base_UI_Text_Backgrounds text_backgrounds[] = {
            { .text = Base_UI_Color_TEXT, .backgrounds = { Base_UI_Color_WINDOW, Base_UI_Color_LIST_BACKGROUND, Base_UI_Color_LIST_STRIPE, Base_UI_Color_MENU, Base_UI_Color_MENU_BAR, Base_UI_Color_MENU_BAR_BOTTOM, Base_UI_Color_COLUMN_HEADER_TOP, Base_UI_Color_COLUMN_HEADER_BOTTOM, Base_UI_Color_COLUMN_HEADER_TOP_PRESSED, Base_UI_Color_COLUMN_HEADERS_TOP, Base_UI_Color_COLUMN_HEADERS_BOTTOM, Base_UI_Color_CONTROL, Base_UI_Color_COMBO_BOX_FIELD, Base_UI_Color_SEARCH_FIELD, Base_UI_Color_TAB_VIEW, Base_UI_Color_TAB_TOOLBAR, Base_UI_Color_TAB_TOOLBAR_PRESSED, Base_UI_Color_SOURCE_LIST_TOP, Base_UI_Color_SOURCE_LIST_BOTTOM, Base_UI_Color_UNIFIED_TOOLBAR_TOP, Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM, Base_UI_Color_LIST_SELECTION_FLAT }, .material_backgrounds = { Base_UI_Material_Kind_CONTROL_PLAIN, Base_UI_Material_Kind_PANEL, Base_UI_Material_Kind_MENU } },
            { .text = Base_UI_Color_TEXT_SECONDARY, .backgrounds = { Base_UI_Color_WINDOW, Base_UI_Color_LIST_BACKGROUND, Base_UI_Color_SOURCE_LIST_TOP, Base_UI_Color_SOURCE_LIST_BOTTOM, Base_UI_Color_TAB_VIEW, Base_UI_Color_CONTROL_PRESSED }, .material_backgrounds = { Base_UI_Material_Kind_PANEL } },
            { .text = Base_UI_Color_TEXT_DISABLED, .backgrounds = { Base_UI_Color_WINDOW, Base_UI_Color_LIST_BACKGROUND, Base_UI_Color_MENU, Base_UI_Color_CONTROL_DISABLED }, .material_backgrounds = { Base_UI_Material_Kind_MENU } },
            { .text = Base_UI_Color_SELECTION_TEXT, .backgrounds = { Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE, Base_UI_Color_LIST_SELECTION_TOP, Base_UI_Color_LIST_SELECTION_BOTTOM, Base_UI_Color_MENU_HIGHLIGHT }, .material_backgrounds = { Base_UI_Material_Kind_SELECTION } },
            { .text = Base_UI_Color_TEXT_STRONG, .material_backgrounds = { Base_UI_Material_Kind_CONTROL_STRONG } },
            { .text = Base_UI_Color_WINDOW_TITLE, .backgrounds = { Base_UI_Color_UNIFIED_TOOLBAR_TOP, Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM } },
            { .text = Base_UI_Color_DOCUMENT_TAB_TEXT, .backgrounds = { Base_UI_Color_DOCUMENT_TABS_TOP, Base_UI_Color_DOCUMENT_TABS_BOTTOM } },
            { .text = Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT, .backgrounds = { Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP, Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM } },
            { .text = Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT, .backgrounds = { Base_UI_Color_DOCUMENT_TABS_TOP, Base_UI_Color_DOCUMENT_TABS_BOTTOM, Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP, Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM } },
            { .text = Base_UI_Color_DOCUMENT_TABS_ADD_TEXT, .backgrounds = { Base_UI_Color_DOCUMENT_TABS_TOP, Base_UI_Color_DOCUMENT_TABS_BOTTOM } },
            { .text = Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED, .backgrounds = { Base_UI_Color_DOCUMENT_TABS_TOP, Base_UI_Color_DOCUMENT_TABS_BOTTOM } },
            { .text = Base_UI_Color_HELP_TAG_TEXT, .backgrounds = { Base_UI_Color_HELP_TAG_BACKGROUND } },
            { .text = Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT, .backgrounds = { Base_UI_Color_CONTROL_PRESSED } },
            { .text = Base_UI_Color_SEGMENT_SELECTED_TEXT, .material_backgrounds = { Base_UI_Material_Kind_INSET } },
            { .text = Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT, .material_backgrounds = { Base_UI_Material_Kind_INSET_TEXTURED } },
        };
        for (u32 group_index = 0; group_index < COUNT_OF(text_backgrounds); group_index += 1) {
            enum { CONTROL_STRONG_STATE_COUNT = 2 };
            const Base_UI_Text_Backgrounds *group = &text_backgrounds[group_index];
            Base_UI__Contrast_Background backgrounds[COUNT_OF(group->backgrounds) + COUNT_OF(group->material_backgrounds) + CONTROL_STRONG_STATE_COUNT] = {0};
            u32 background_count = 0;
            for (u32 index = 0; index < COUNT_OF(group->backgrounds) && group->backgrounds[index] != Base_UI_Color_NONE; index += 1) {
                backgrounds[background_count].color = colors[group->backgrounds[index]];
                background_count += 1;
            }
            for (u32 index = 0; index < COUNT_OF(group->material_backgrounds) && group->material_backgrounds[index] != Base_UI_Material_Kind_NONE; index += 1) {
                Base_UI_Material_Kind kind = group->material_backgrounds[index];
                u32 color = theme.material_colors[kind][Base_UI_Material_Color_BASE];
                f32 transparency = style->materials[kind].transparency;
                backgrounds[background_count] = (Base_UI__Contrast_Background){ .color = color, .transparency = transparency };
                background_count += 1;
                bool is_also_seen_pressed_and_pulsing = kind == Base_UI_Material_Kind_CONTROL_STRONG && (color & 0xff) != 0;
                if (is_also_seen_pressed_and_pulsing) {
                    static const f32 press_darkening = 0.17f;
                    backgrounds[background_count] = (Base_UI__Contrast_Background){ .color = colour_darkened(color, press_darkening), .transparency = transparency };
                    backgrounds[background_count + 1] = (Base_UI__Contrast_Background){ .color = colour_mixed(color, 0xffffffff, pulse_lightening), .transparency = transparency };
                    background_count += CONTROL_STRONG_STATE_COUNT;
                }
            }
            V4 text_oklch = {0};
            colour_oklch_from_packed(colors[group->text], (f32 *)&text_oklch);
            u32 first_background = backgrounds[0].color;
            V4 first_background_oklch = {0};
            colour_oklch_from_packed(first_background, (f32 *)&first_background_oklch);
            static const f32 contrast_minimum = 4.5f;
            static const f32 lightness_contrast_minimum = 60.f;
            bool theme_text_reads_well = base_ui__contrast_worst(colors[group->text], backgrounds, background_count, Base_UI__Contrast_Measure_APCA) >= lightness_contrast_minimum;
            f32 black_contrast = base_ui__contrast_worst(black, backgrounds, background_count, Base_UI__Contrast_Measure_APCA);
            f32 white_contrast = base_ui__contrast_worst(white, backgrounds, background_count, Base_UI__Contrast_Measure_APCA);
            bool white_reads_better = white_contrast > black_contrast;
            bool text_is_lighter = text_oklch.x > first_background_oklch.x;
            bool keeps_side = !style->text_contrast_picks_side || theme_text_reads_well || text_is_lighter == white_reads_better;
            bool is_white_side = keeps_side ? text_is_lighter : white_reads_better;
            u32 pole = is_white_side ? white : black;
            u32 text = keeps_side ? colors[group->text] : first_background;

            f32 first_passing_amount = 2.f;
            for (u32 step = 0; step <= TEXT_SEARCH_STEP_COUNT; step += 1) {
                f32 amount = (f32)step * text_search_step;
                u32 candidate = step == 0 ? text : colour_mixed(text, pole, amount);
                bool passes = base_ui__contrast_worst(candidate, backgrounds, background_count, Base_UI__Contrast_Measure_RATIO) >= contrast_minimum;
                bool is_first_pass = passes && first_passing_amount > 1.f;
                if (is_first_pass) first_passing_amount = amount;
            }
            bool text_passes_alone = first_passing_amount <= 1.f;
            f32 failing_amount = MAX(first_passing_amount - text_search_step, 0);
            f32 passing_amount = first_passing_amount;
            for (u32 step = 0; step < BISECTION_STEP_COUNT && text_passes_alone && passing_amount > 0; step += 1) {
                f32 amount = 0.5f * (failing_amount + passing_amount);
                bool passes = base_ui__contrast_worst(colour_mixed(text, pole, amount), backgrounds, background_count, Base_UI__Contrast_Measure_RATIO) >= contrast_minimum;
                if (passes) passing_amount = amount;
                else failing_amount = amount;
            }
            u32 text_pushed = passing_amount > 0 ? colour_mixed(text, pole, passing_amount) : text;
            colors[group->text] = text_passes_alone ? text_pushed : pole;
        }

        bool background_is_dark = background.x < 0.5f;
        for (Base_UI_Material_Kind kind = 0; kind < Base_UI_Material_Kind_COUNT && background_is_dark; kind += 1) {
            u32 *material_colors = theme.material_colors[kind];
            V4 base_oklch = {0};
            colour_oklch_from_packed(material_colors[Base_UI_Material_Color_BASE], (f32 *)&base_oklch);
            V4 glow_oklch = {0};
            colour_oklch_from_packed(material_colors[Base_UI_Material_Color_GLOW], (f32 *)&glow_oklch);
            static const f32 grey_chroma_maximum = 0.03f;
            bool base_is_grey = base_oklch.y < grey_chroma_maximum;
            static const f32 dark_glow_lightness_scale = 1.12f;
            f32 lightness_maximum = dark_glow_lightness_scale * base_oklch.x;
            f32 lightness_of_surface = surface_lightness[style->material_tones[kind][Base_UI_Material_Color_BASE].surface];
            if (base_is_grey && lightness_of_surface > base_oklch.x) lightness_maximum = MIN(lightness_maximum, lightness_of_surface);
            bool is_control_strong = kind == Base_UI_Material_Kind_CONTROL_STRONG;
            bool glow_is_too_light = !is_control_strong && glow_oklch.w > 0 && glow_oklch.x > lightness_maximum;
            if (glow_is_too_light && base_is_grey) glow_oklch.w = MIN(glow_oklch.w, (lightness_maximum - base_oklch.x) / (glow_oklch.x - base_oklch.x));
            if (glow_is_too_light && !base_is_grey) glow_oklch = (V4){ .x = lightness_maximum, .y = dark_glow_lightness_scale * base_oklch.y, .z = base_oklch.z, .w = 1.f };
            if (glow_is_too_light) material_colors[Base_UI_Material_Color_GLOW] = colour_packed_from_oklch((f32 *)&glow_oklch);
        }

        if (background_is_dark) {
            u32 emboss_opacity = colors[Base_UI_Color_EMBOSS_HIGHLIGHT] & 0xff;
            colors[Base_UI_Color_EMBOSS_HIGHLIGHT] = emboss_opacity;
            colors[Base_UI_Color_RADIO_BUTTON_DOT] = colors[Base_UI_Color_TEXT_STRONG];
            colors[Base_UI_Color_CHECK_MARK] = colors[Base_UI_Color_TEXT_STRONG];
        }

        V4 control_strong_oklch = {0};
        u32 control_strong = theme.material_colors[Base_UI_Material_Kind_CONTROL_STRONG][Base_UI_Material_Color_BASE];
        colour_oklch_from_packed(control_strong, (f32 *)&control_strong_oklch);
        f32 darkening_failing = 0;
        f32 darkening_passing = 1.f;
        // NOTE(felix): A checked radio button or checkbox shows its white mark on the accent, lightened by the material and by the gloss at the mark's top edge. On a dark window the accent's lightness is lowered until the mark reaches 3:1 there, the minimum for graphics that are not text.
        f32 mark_contrast_minimum = 3.f;
        u32 mark = colors[Base_UI_Color_CHECK_MARK];
        f32 checked_lightening = style->controls.checked_lightening;
        const Base_UI_Material *control_strong_material = &style->materials[Base_UI_Material_Kind_CONTROL_STRONG];
        f32 mark_top_fraction = 0.5f * (metrics.radio_button_size - metrics.radio_button_dot_size) / metrics.radio_button_size;
        f32 highlight_fraction = MIN(mark_top_fraction / MAX(control_strong_material->highlight_height, 0.001f), 1.f);
        f32 checked_highlight_top = control_strong_material->highlight;
        f32 checked_highlight_middle = control_strong_material->highlight_at_middle;
        f32 checked_highlight = MIN(checked_highlight_top + (checked_highlight_middle - checked_highlight_top) * highlight_fraction, 1.f);
        for (u32 step = 0; step < BISECTION_STEP_COUNT && background_is_dark; step += 1) {
            f32 darkening = 0.5f * (darkening_failing + darkening_passing);
            V4 seen_oklch = control_strong_oklch;
            seen_oklch.x *= 1.f - darkening;
            seen_oklch.x += checked_lightening * (1.f - seen_oklch.x);
            u32 seen_under_highlight = colour_mixed(colour_packed_from_oklch((f32 *)&seen_oklch), white, checked_highlight);
            bool passes = colour_contrast_ratio(mark, seen_under_highlight) >= mark_contrast_minimum;
            if (passes) darkening_passing = darkening;
            else darkening_failing = darkening;
        }
        V4 undarkened_oklch = control_strong_oklch;
        undarkened_oklch.x += checked_lightening * (1.f - undarkened_oklch.x);
        V4 darkened_strong_oklch = control_strong_oklch;
        darkened_strong_oklch.x *= 1.f - darkening_passing;
        darkened_strong_oklch.x += checked_lightening * (1.f - darkened_strong_oklch.x);
        bool mark_passes_undarkened = colour_contrast_ratio(mark, colour_mixed(colour_packed_from_oklch((f32 *)&undarkened_oklch), white, checked_highlight)) >= mark_contrast_minimum;
        bool darkens_indicator = background_is_dark && !mark_passes_undarkened;
        colors[Base_UI_Color_INDICATOR_CHECKED] = colour_packed_from_oklch(darkens_indicator ? (f32 *)&darkened_strong_oklch : (f32 *)&undarkened_oklch);

        theme.help_tag_style.bg_color = theme.colors[Base_UI_Color_HELP_TAG_BACKGROUND];
        theme.help_tag_style.fg_color = theme.colors[Base_UI_Color_HELP_TAG_TEXT];
        theme.help_tag_style.border_color = theme.colors[Base_UI_Color_HELP_TAG_BORDER];
        theme.help_tag_style.shadow_color = theme.colors[Base_UI_Color_HELP_TAG_SHADOW];

        ui_Style line_style = { .font_size = theme.metrics.font_size };
        ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", line_style, 0);
        theme.text_baseline_below_middle = line.ascent - 0.5f * line.size[ui_Y];

        base_ui_theme = &theme;
        theme_preset_derived = theme_preset;
        is_dark_derived = is_dark;
        is_for_finger_derived = is_for_finger;
        motion_is_reduced_derived = motion_is_reduced;
        page_zoom_derived = frame->page_zoom;
        platform_window_dark_set(platform, is_dark);
    }
    if (frame->double_click_seconds > 0) ui->double_click_seconds = frame->double_click_seconds;
    ui->hover_is_supported = frame->hover_is_supported;

    bool mouse_moved = false;
    if (base_ui__cursor_is_hidden_by_typing) {
        V2 mouse = base_platform_mouse_position(platform);
        mouse_moved = mouse.x - base_ui__mouse_position_at_typing.x != 0.f || mouse.y - base_ui__mouse_position_at_typing.y != 0.f;
    }
    bool mouse_was_used = mouse_moved || frame->scroll != 0.f || frame->zoom_doublings != 0.f;
    for (App_Mouse_Button button = 0; button < App_Mouse_Button_MAX_VALUE; button += 1) mouse_was_used = mouse_was_used || frame->mouse_clicked[button];
    if (mouse_was_used) base_ui__cursor_is_hidden_by_typing = false;

    if (base_ui_icons.check_mark == 0) {
        META(embed = "src/base/assets/calendar.svg")
        META(embed = "src/base/assets/check_mark.svg")
        META(embed = "src/base/assets/chevron_left.svg")
        META(embed = "src/base/assets/cross.svg")
        META(embed = "src/base/assets/gear.svg")
        META(embed = "src/base/assets/info.svg")
        META(embed = "src/base/assets/magnifier.svg")
        META(embed = "src/base/assets/minus.svg")
        META(embed = "src/base/assets/more.svg")
        META(embed = "src/base/assets/plus.svg")
        META(embed = "src/base/assets/slider_knob_pointed.svg")
        META(embed = "src/base/assets/slider_knob_pointed_outline.svg")
        META(embed = "src/base/assets/spinner_spoke.svg")
        META(embed = "src/base/assets/title_bar_close.svg")
        META(embed = "src/base/assets/title_bar_maximise.svg")
        META(embed = "src/base/assets/title_bar_minimise.svg")
        META(embed = "src/base/assets/title_bar_restore.svg")
        META(embed = "src/base/assets/triangle.svg")
        META(embed = "src/base/assets/warning.svg")
        base_ui_icons.calendar = base_icon_from_embedded_file(platform, S("src/base/assets/calendar.svg"));
        base_ui_icons.check_mark = base_icon_from_embedded_file(platform, S("src/base/assets/check_mark.svg"));
        base_ui_icons.chevron_left = base_icon_from_embedded_file(platform, S("src/base/assets/chevron_left.svg"));
        base_ui_icons.cross = base_icon_from_embedded_file(platform, S("src/base/assets/cross.svg"));
        base_ui_icons.gear = base_icon_from_embedded_file(platform, S("src/base/assets/gear.svg"));
        base_ui_icons.info = base_icon_from_embedded_file(platform, S("src/base/assets/info.svg"));
        base_ui_icons.magnifier = base_icon_from_embedded_file(platform, S("src/base/assets/magnifier.svg"));
        base_ui_icons.minus = base_icon_from_embedded_file(platform, S("src/base/assets/minus.svg"));
        base_ui_icons.more = base_icon_from_embedded_file(platform, S("src/base/assets/more.svg"));
        base_ui_icons.plus = base_icon_from_embedded_file(platform, S("src/base/assets/plus.svg"));
        base_ui_icons.slider_knob_pointed = base_icon_from_embedded_file(platform, S("src/base/assets/slider_knob_pointed.svg"));
        base_ui_icons.slider_knob_pointed_outline = base_icon_from_embedded_file(platform, S("src/base/assets/slider_knob_pointed_outline.svg"));
        base_ui_icons.spinner_spoke = base_icon_from_embedded_file(platform, S("src/base/assets/spinner_spoke.svg"));
        base_ui_icons.title_bar_close = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_close.svg"));
        base_ui_icons.title_bar_maximise = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_maximise.svg"));
        base_ui_icons.title_bar_minimise = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_minimise.svg"));
        base_ui_icons.title_bar_restore = base_icon_from_embedded_file(platform, S("src/base/assets/title_bar_restore.svg"));
        base_ui_icons.triangle = base_icon_from_embedded_file(platform, S("src/base/assets/triangle.svg"));
        base_ui_icons.warning = base_icon_from_embedded_file(platform, S("src/base/assets/warning.svg"));
    }

    ui->room_around_root[ui_Side_LEFT] = frame->safe_area_inset_left / scale;
    ui->room_around_root[ui_Side_TOP] = frame->safe_area_inset_top / scale;
    ui->room_around_root[ui_Side_RIGHT] = frame->safe_area_inset_right / scale;
    ui->room_around_root[ui_Side_BOTTOM] = frame->safe_area_inset_bottom / scale;
    base_ui__dialog_in_front = base_ui__dialog_in_front_next_frame;
    base_ui__dialog_in_front_next_frame = 0;
    base_ui__dialog_awaiting_focus = 0;
    base_ui__alert_buttons_extra = 0;
    base_ui__alert_is_open = 0;

    ui->window_size[ui_X] = (frame->window_size.x - frame->safe_area_inset_left - frame->safe_area_inset_right) / scale;
    ui->window_size[ui_Y] = (frame->window_size.y - frame->safe_area_inset_top - frame->safe_area_inset_bottom) / scale;
    assert(ui->window_size[ui_X] != 0.f);
    assert(ui->window_size[ui_Y] != 0.f);

    ui->mouse_position_read_without_redraw_on_move[ui_X] = frame->mouse_position_read_without_redraw_on_move.x / scale;
    ui->mouse_position_read_without_redraw_on_move[ui_Y] = frame->mouse_position_read_without_redraw_on_move.y / scale;

    _Static_assert(sizeof ui->mouse_clicked == sizeof frame->mouse_clicked, "Base and UI types must be identical.");
    memcpy(ui->mouse_clicked, frame->mouse_clicked, sizeof ui->mouse_clicked);

    _Static_assert(sizeof ui->mouse_down == sizeof frame->mouse_down, "Base and UI types must be identical.");
    memcpy(ui->mouse_down, frame->mouse_down, sizeof ui->mouse_down);

    static bool second_finger_was_down;
    bool second_finger_changed = frame->second_finger_is_down != second_finger_was_down;
    second_finger_was_down = frame->second_finger_is_down;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT && second_finger_changed; axis += 1) ui->finger_position[axis] = ui->mouse_position_at_press[axis] = ui->mouse_position_read_without_redraw_on_move[axis];

    enum { MOUSE_WHEEL_STEP_LOGICAL = 60 };
    ui->scroll_offset[ui_X] = 0;
    ui->scroll_offset[ui_Y] = -frame->scroll * (f32)MOUSE_WHEEL_STEP_LOGICAL * frame->dpi_scale / scale;

    _Static_assert(sizeof ui->key_down == sizeof frame->key_down, "Base and UI types must be identical.");
    memcpy(ui->key_down, frame->key_down, sizeof ui->key_down);

    Base_UI_Combo_Box_Keys *combo_box_keys = &base_ui__combo_box_keys;
    combo_box_keys->step = 0;
    combo_box_keys->confirms = combo_box_keys->closes = false;
    bool combo_box_takes_keys = combo_box_keys->frame_id_of_list == ui->frame_id && frame->composition_text_count == 0;
    if (combo_box_takes_keys) {
        u32 event_count = frame->input_event_count;
        u32 kept_count = 0;
        for (u32 i = 0; i < event_count; i += 1) {
            App_Input_Event event = frame->input_events[i];
            bool has_no_modifiers = event.modifiers == 0;
            i32 step = has_no_modifiers ? (event.key == App_Key_DOWN) - (event.key == App_Key_UP) : 0;
            combo_box_keys->step += step;
            bool is_return = has_no_modifiers && event.key == App_Key_RETURN;
            combo_box_keys->confirms = combo_box_keys->confirms || is_return;
            bool is_escape = has_no_modifiers && event.key == App_Key_ESCAPE;
            combo_box_keys->closes = combo_box_keys->closes || is_escape;
            bool is_taken = step != 0 || is_return || is_escape;
            if (is_taken) frame->key_pressed[event.key] = false;
            frame->input_events[kept_count] = event;
            if (!is_taken) kept_count += 1;
        }
        frame->input_event_count = kept_count;
    }

    bool text_focus_box_was_built = base_ui__text_focus_box != 0 && base_ui__text_focus_box->frame_id == ui->frame_id;
    if (!text_focus_box_was_built) base_ui__text_focus_box = 0;
    if (base_ui__text_focus_box != 0) {
        App_Modifiers modifiers = app_modifiers_down(frame);
        for (u32 i = 0; i < base_text_shortcuts.count; i += 1) {
            const Base_Text_Shortcut *shortcut = &base_text_shortcuts.shortcuts[i];
            bool focus_has_shortcut = !shortcut->is_multi_line_only || base_ui__text_focus_is_multi_line;
            bool field_uses_shortcut = shortcut->modifiers == modifiers && focus_has_shortcut;
            if (field_uses_shortcut) frame->key_pressed[shortcut->key] = false;
        }
        bool command_modifier_is_down = !!(modifiers & (App_Modifier_CONTROL | App_Modifier_SUPER));
        bool alt_graph_is_down = (modifiers & (App_Modifier_CONTROL | App_Modifier_ALT)) == (App_Modifier_CONTROL | App_Modifier_ALT);
        bool keys_type_text = !command_modifier_is_down || alt_graph_is_down;
        if (keys_type_text) memset(&frame->key_pressed[' '], 0, (u32)App_Key__ASCII_DELIMITER - ' ');
    }

    enum { TYPE_SELECT_RESET_MILLISECONDS = 1000 };
    Base_UI_Type_Select *type_select = &base_ui__type_select;
    type_select->seconds_since_input += frame->seconds_since_last_frame;
    u32 input_event_count = frame->input_event_count;
    for (u32 i = 0; base_ui__text_focus_box == 0 && i < input_event_count; i += 1) {
        App_Input_Event event = frame->input_events[i];
        if (event.key == App_Key_NIL) {
            bool starts_new_text = type_select->seconds_since_input * 1000.f > (f32)TYPE_SELECT_RESET_MILLISECONDS;
            if (starts_new_text) type_select->count = 0;
            u32 kept = MIN((u32)event.text_count, (u32)sizeof type_select->text - type_select->count);
            memcpy(type_select->text + type_select->count, frame->input_text + event.text_offset, kept);
            type_select->count += kept;
            type_select->seconds_since_input = 0;
            type_select->frame_id_of_input = ui->frame_id + 1;
            type_select->is_matched = false;
        }
    }

    _Static_assert(sizeof ui->key_pressed == sizeof frame->key_pressed, "Base and UI types must be identical.");
    memcpy(ui->key_pressed, frame->key_pressed, sizeof ui->key_pressed);
    if (frame->key_down[App_Key_CONTROL]) ui->key_pressed[ui_Key_TAB] = false;

    ui->seconds_since_last_frame = frame->seconds_since_last_frame;
    animate_update_all(&base_ui__animations, frame->seconds_since_last_frame);
    base_ui__thumb_to_place_count = 0;
    base_ui__picture_to_fit_count = 0;
    base_ui__zoomed_box_count = 0;
    base_ui__panel_count = 0;
    base_ui__moving_selection_count = 0;
    base_ui__default_button_pulse_phase = animate_phase_advance(base_ui__default_button_pulse_phase, frame->seconds_since_last_frame, base_ui_theme->default_button_pulse_seconds);
    base_ui__progress_stripe_phase = animate_phase_advance(base_ui__progress_stripe_phase, frame->seconds_since_last_frame, base_ui_theme->progress_stripe_period_seconds);
    base_ui__spinner_phase = animate_phase_advance(base_ui__spinner_phase, frame->seconds_since_last_frame, base_ui_theme->spinner_period_seconds);

    bool had_focus = ui->focused_box != 0;
    ui_begin(ui);
    bool keyboard_control_starts = !had_focus && ui->focused_box != 0 && ui->key_pressed[ui_Key_TAB];
    if (keyboard_control_starts) {
        const Base_UI_Motion *motion = &base_ui_theme->motion;
        animate_stop(&base_ui__animations, BASE_UI__FOCUS_ARRIVE_ANIMATION_ID);
        animate_stop(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID);
        if (motion->focus_arrive.lerp_rate > 0) animate_start(&base_ui__animations, BASE_UI__FOCUS_ARRIVE_ANIMATION_ID, 1.f, 0, motion->focus_arrive);
        else if (motion->focus_glow_fade.lerp_rate > 0) animate_start(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID, 1.f, 0, motion->focus_glow_fade);
    }
    if (ui->clicked_box != 0) base_ui__click_source_set(ui, ui->clicked_box);
    ui_Box *root = ui_push(ui, ui_Flag_CHILD_AXIS_Y, "##base ui root");
    root->rectangle.position[ui_X] = frame->safe_area_inset_left / scale;
    root->rectangle.position[ui_Y] = frame->safe_area_inset_top / scale;
    return root;
}


// TODO(felix): Gloss, glassiness and depth: gel highlights, specular bands, inner shadows and refraction. Try stuff!

static void base_ui__push_button_colors_set(ui_Box *box, Base_UI_Push_Button_Look look, bool pressed_down) {
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    const u32 *colors = base_ui_theme->colors;
    u32 enabled_background_color = pressed_down ? colors[Base_UI_Color_CONTROL_PRESSED] : colors[Base_UI_Color_CONTROL];
    u32 pressed_text_colors[Base_UI_Push_Button_Look_COUNT] = {
        [Base_UI_Push_Button_Look_PLAIN] = colors[Base_UI_Color_PUSH_BUTTON_PRESSED_TEXT],
        [Base_UI_Push_Button_Look_DEFAULT] = colors[Base_UI_Color_TEXT_STRONG],
        [Base_UI_Push_Button_Look_INSET] = colors[Base_UI_Color_SEGMENT_SELECTED_TEXT],
    };
    box->style.bg_color = disabled ? colors[Base_UI_Color_CONTROL_DISABLED] : enabled_background_color;
    bool shows_press = pressed_down && !disabled;
    box->style.fg_color = shows_press ? pressed_text_colors[look] : colors[Base_UI_Color_TEXT];
    bool is_selected_segment = look == Base_UI_Push_Button_Look_INSET && pressed_down;
    u32 enabled_border_color = is_selected_segment ? colors[Base_UI_Color_SEGMENT_SELECTED_BORDER] : colors[Base_UI_Color_PUSH_BUTTON_BORDER];
    box->style.border_color = disabled ? colors[Base_UI_Color_CONTROL_DISABLED_BORDER] : enabled_border_color;
}


static const f32 base_ui__drag_scale_while_alt_held = 0.1f;



static void base_ui_bezel_gradient(ui_Box *control) {
    bool disabled = !!(control->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool pressed_down = !!(control->flags & ui_Flag_HELD_OVER);
    u32 background = pressed_down ? base_ui_theme->colors[Base_UI_Color_BEZEL_GRADIENT_PRESSED] : base_ui_theme->colors[Base_UI_Color_BEZEL_GRADIENT];
    if (disabled) background = base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED];

    control->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    control->style.bg_color = background;
    control->style.border_radius = 0;
    control->style.padding[ui_Side_LEFT] = control->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.bezel_gradient_padding;
    control->style.border_color = base_ui_theme->colors[Base_UI_Color_BEZEL_GRADIENT_BORDER];
    control->style.border_width = 1.f;
    control->user_data = (u64)Base_UI_Draw_NONE;
}

static void base_ui_bezel_none(ui_Box *control) {
    control->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
    control->style.fg_color = 0;
    bool is_popup_button = (Base_UI_Draw)(control->user_data & 0xff) == Base_UI_Draw_POPUP_BUTTON;
    if (is_popup_button) {
        control->user_data |= (u64)1 << 9;
        control->style.padding[ui_Side_LEFT] = base_ui_theme->metrics.bezel_none_popup_padding_left;
        control->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.bezel_none_popup_padding_right;
    }
}

static void base_ui_bezel_textured(ui_Box *control) {
    bool has_textured_colors = (base_ui_theme->colors[Base_UI_Color_TEXTURED_TOP] & 0xff) != 0;
    bool disabled = !!(control->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool is_pushed_in_segment = (Base_UI_Draw)(control->user_data & 0xff) == Base_UI_Draw_SEGMENT && ((control->user_data >> 8) & 1);
    if (has_textured_colors || is_pushed_in_segment) control->user_data &= ~((u64)0xff << 48);
    if (is_pushed_in_segment) control->user_data |= (u64)Base_UI_Material_Part_INSET_TEXTURED << 48;
    if (!is_pushed_in_segment) {
        bool pressed_down = !!(control->flags & ui_Flag_HELD_OVER);
        control->style.bg_color = pressed_down ? base_ui_theme->colors[Base_UI_Color_BEZEL_TEXTURED_PRESSED] : base_ui_theme->colors[Base_UI_Color_BEZEL_TEXTURED];
    }
    if (is_pushed_in_segment && !disabled) control->style.fg_color = base_ui_theme->colors[Base_UI_Color_SEGMENT_SELECTED_TEXTURED_TEXT];
    if (disabled) control->style.bg_color = base_ui_theme->colors[Base_UI_Color_BEZEL_TEXTURED_DISABLED];

    control->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    control->style.border_radius = base_ui_theme->metrics.bezel_textured_radius;
    control->style.border_color = has_textured_colors ? base_ui_theme->colors[Base_UI_Color_TEXTURED_BORDER] : base_ui_theme->colors[Base_UI_Color_BEZEL_TEXTURED_BORDER];
    control->style.border_width = 1.f;
    control->style.text_double_color = is_pushed_in_segment ? base_ui_theme->colors[Base_UI_Color_EMBOSS_SHADOW] : base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT];
    control->user_data |= (u64)1 << 63;
}

typedef struct {
    ui_Box *menu_box;
    u64 frame_id_of_last_draw;
    f32 position[ui_Axis_COUNT];
    u32 parent_item;
    i32 highlighted_item;
    bool highlights_first_selectable;
    u32 rows_built;
    u32 row_count_of_last_frame;
    u64 unselectable_rows;
    u64 unselectable_rows_built;
    u64 submenu_rows;
    u64 submenu_rows_built;
} Base_UI_Menu_Level;

enum { BASE_UI_MAX_MENU_DEPTH = 5 };
enum { BASE_UI_FIRST_MENU_KEY_SIZE_GROUP = UI_MAX_SIZE_GROUPS - (BASE_UI_MAX_MENU_DEPTH + 1) };
_Static_assert(BASE_UI_FIRST_MENU_KEY_SIZE_GROUP > 0, "base reserves one size group per menu level for the shortcut key column");

typedef struct {
    ui_Box *button;
    u64 frame_id_of_last_draw;
    u64 frame_id_of_open;
    f32 menu_position[ui_Axis_COUNT];
    f32 previous_mouse_position[ui_Axis_COUNT];
    bool is_for_finger;
    bool is_above_anchor;
    bool prefers_above_anchor;
    bool drops_from_click_source;
    bool outlines_anchor;
    bool finger_presses_title;
    bool shows_long_pressed_name;
    char long_pressed_name[128];
    u64 frame_id_of_long_pressed_name;
    f32 anchor_radius;
    ui_Rectangle anchor;
    Base_UI_Click_Source source;
    f32 finger_position_at_open[ui_Axis_COUNT];
    bool is_tracking_opening_press;
    bool mouse_was_down;
    f32 seconds_on_scroll_arrow;
    f32 seconds_until_next_scroll;
    Base_UI_Menu_Level levels[BASE_UI_MAX_MENU_DEPTH + 1];
    u32 open_depth;
    f32 safe_triangle_anchor[ui_Axis_COUNT];
    i32 safe_triangle_level;
    u32 safe_triangle_parent_item;
    f32 seconds_since_mouse_moved;
    i32 hover_level;
    i32 hover_item;
    f32 hover_seconds;
    i32 submenu_request_level;
    i32 submenu_request_item;
    bool submenu_request_is_from_keyboard;
    u64 frame_id_of_submenu_request;
    u64 chosen_chain_id;
    u32 chosen_item_in_level;
    u64 frame_id_of_choice;
} Base_UI_Popup_Menu;

static Base_UI_Popup_Menu base_ui__popup_menu = { .safe_triangle_level = BASE_UI_INDEX_NONE };

static Base_UI_Material_Kind base_ui__box_material_kind(const ui_Box *box) {
    Base_UI_Draw draw = (Base_UI_Draw)(box->user_data & 0xff);
    bool user_data_can_hold_part = draw != Base_UI_Draw_GRADIENT && draw != Base_UI_Draw_PROGRESS_BAR && draw != Base_UI_Draw_SCROLL_FADE && draw != Base_UI_Draw_SEPARATOR_ETCHED;
    bool background_is_visible = !!(box->flags & ui_Flag_DRAW_BACKGROUND) && (box->style.bg_color & 0xff) != 0;
    bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    Base_UI_Material_Part material_part = (Base_UI_Material_Part)((box->user_data >> 48) & 0xff);
    bool is_opaque_menu = material_part == Base_UI_Material_Part_MENU && base_ui_theme->materials[Base_UI_Material_Kind_MENU].transparency <= 0;
    bool has_material = user_data_can_hold_part && material_part != Base_UI_Material_Part_NONE && background_is_visible && !is_disabled && !is_opaque_menu;


    Base_UI_Material_Kind kind = Base_UI_Material_Kind_NONE;
    if (has_material) switch (material_part) {
        case Base_UI_Material_Part_PLAIN: kind = Base_UI_Material_Kind_CONTROL_PLAIN; break;
        case Base_UI_Material_Part_STRONG: case Base_UI_Material_Part_STRONG_PULSING: case Base_UI_Material_Part_BOX_COLOR: case Base_UI_Material_Part_DESTROYS: kind = Base_UI_Material_Kind_CONTROL_STRONG; break;
        case Base_UI_Material_Part_SCROLL_THUMB: kind = Base_UI_Material_Kind_SCROLL_BAR; break;
        case Base_UI_Material_Part_INSET: kind = Base_UI_Material_Kind_INSET; break;
        case Base_UI_Material_Part_INSET_TEXTURED: kind = Base_UI_Material_Kind_INSET_TEXTURED; break;
        case Base_UI_Material_Part_SELECTION: kind = Base_UI_Material_Kind_SELECTION; break;
        case Base_UI_Material_Part_PANEL: kind = Base_UI_Material_Kind_PANEL; break;
        case Base_UI_Material_Part_MENU: kind = Base_UI_Material_Kind_MENU; break;
        case Base_UI_Material_Part_SCROLL_TROUGH: kind = Base_UI_Material_Kind_SCROLL_TROUGH; break;
        case Base_UI_Material_Part_SCROLL_ARROW: kind = Base_UI_Material_Kind_SCROLL_ARROW; break;
        default: break;
    }
    return kind;
}

enum { BASE_UI_MAX_LOOK_FADES = 64 };
typedef struct {
    ui_Box *box;
    u32 key_hash;
    u64 previous_user_data;
    ui_Flags previous_flags;
    ui_Style previous_style;
} Base_UI_Look_Fade;
static struct { Base_UI_Look_Fade fades[BASE_UI_MAX_LOOK_FADES]; u32 count; } base_ui__look_fades;
_Static_assert(BASE_UI_MAX_LOOK_FADES < ANIMATE_MAX_ACTIVE, "Look fades must leave room for the other animations.");

static u32 base_ui__pressable_key_hash_held;

static ui_Box *base_ui__push(ui_State *ui, ui_Flags flags, ui_Box *box_last_frame, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, flags, box_last_frame, format, arguments);
    va_end(arguments);
    return box;
}

static const u64 base_ui__material_part_mask = 0xffull << 48;

static u64 base_ui__look_fade_animation_id(u32 key_hash) {
    return (u64)key_hash ^ 0x6c6f6f6b66616465ull;
}

static u32 base_ui__look_fade_index(const ui_Box *box) {
    u32 index = base_ui__look_fades.count;
    for (u32 i = 0; i < base_ui__look_fades.count && index == base_ui__look_fades.count; i += 1) {
        const Base_UI_Look_Fade *fade = &base_ui__look_fades.fades[i];
        if (fade->box == box && fade->key_hash == box->key_hash) index = i;
    }
    return index;
}

static void base_ui__look_fade_remove(u32 fade_index) {
    assert(fade_index < base_ui__look_fades.count);
    animate_stop(&base_ui__animations, base_ui__look_fade_animation_id(base_ui__look_fades.fades[fade_index].key_hash));
    base_ui__look_fades.count -= 1;
    base_ui__look_fades.fades[fade_index] = base_ui__look_fades.fades[base_ui__look_fades.count];
}

static void base_ui__look_fade_if_changed(ui_State *ui, ui_Box *box, const ui_Box *box_last_frame) {
    bool was_built_last_frame = box_last_frame->key_hash != 0;
    Base_UI_Material_Part material_part = (Base_UI_Material_Part)((box->user_data & base_ui__material_part_mask) >> 48);
    bool has_strong_style = material_part == Base_UI_Material_Part_STRONG || material_part == Base_UI_Material_Part_STRONG_PULSING;
    Base_UI_Material_Part part_last_frame = (Base_UI_Material_Part)((box_last_frame->user_data & base_ui__material_part_mask) >> 48);
    bool strong_begins = has_strong_style && part_last_frame == Base_UI_Material_Part_PLAIN;
    bool had_strong_style = part_last_frame == Base_UI_Material_Part_STRONG || part_last_frame == Base_UI_Material_Part_STRONG_PULSING;
    bool strong_ends = had_strong_style && material_part == Base_UI_Material_Part_PLAIN;
    ui_Flags flags_begun = box->flags & ~box_last_frame->flags;
    ui_Flags flags_ended = box_last_frame->flags & ~box->flags;
    bool disabled_changes = !!((flags_begun | flags_ended) & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool kind_changes = disabled_changes || strong_begins || strong_ends;

    ui_Flags held_flags = ui_Flag_HELD_LEFT | ui_Flag_HELD_OVER;
    bool press_begins = !!(flags_begun & held_flags);
    Platform *platform = ui->user_data;
    Base_UI_Draw draw = (Base_UI_Draw)(box->user_data & 0xff);
    bool draws_knob_or_indicator = draw == Base_UI_Draw_SLIDER || draw == Base_UI_Draw_SWITCH || draw == Base_UI_Draw_CHECKBOX || draw == Base_UI_Draw_RADIO_BUTTON;
    bool press_shows_selection = draw == Base_UI_Draw_SEGMENT || material_part == Base_UI_Material_Part_SELECTION;
    bool material_shows_press = base_ui__box_material_kind(box) != Base_UI_Material_Kind_NONE && !press_shows_selection;
    bool shows_press = draws_knob_or_indicator || material_shows_press || box->key_hash == base_ui__pressable_key_hash_held;
    bool press_ends = shows_press && !!(flags_ended & held_flags) && !platform->frame.hover_is_supported;
    bool look_differs = kind_changes || press_begins || press_ends;
    bool look_changes = was_built_last_frame && look_differs;
    if (look_changes) {
        u64 animation_id = base_ui__look_fade_animation_id(box->key_hash);
        u32 fade_index = base_ui__look_fade_index(box);
        Base_UI_Look_Fade *fade = &base_ui__look_fades.fades[fade_index];
        bool is_fading = fade_index < base_ui__look_fades.count;
        bool kind_differs_from_previous_look = false;
        f32 progress = 0;
        if (is_fading) {
            Base_UI_Material_Part part_of_previous_look = (Base_UI_Material_Part)((fade->previous_user_data & base_ui__material_part_mask) >> 48);
            bool previous_look_has_strong_style = part_of_previous_look == Base_UI_Material_Part_STRONG || part_of_previous_look == Base_UI_Material_Part_STRONG_PULSING;
            bool disabled_differs = !!((fade->previous_flags ^ box->flags) & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
            kind_differs_from_previous_look = disabled_differs || has_strong_style != previous_look_has_strong_style;
            progress = animate_get(&base_ui__animations, animation_id, 1.f);
        }

        bool press_cuts_fade = is_fading && !kind_changes && press_begins && !kind_differs_from_previous_look;
        if (press_cuts_fade) base_ui__look_fade_remove(fade_index);
        bool other_fade_just_began = is_fading && kind_changes && kind_differs_from_previous_look && progress < 0.5f;
        bool has_room = is_fading || base_ui__look_fades.count < BASE_UI_MAX_LOOK_FADES;
        bool press_ends_unfaded = !is_fading && press_ends;
        bool look_needs_fade = kind_changes || press_ends_unfaded;
        bool starts_fade = has_room && !other_fade_just_began && look_needs_fade;
        if (starts_fade) {
            if (!is_fading) base_ui__look_fades.count += 1;
            *fade = (Base_UI_Look_Fade){
                .box = box,
                .key_hash = box->key_hash,
                .previous_user_data = box_last_frame->user_data,
                .previous_flags = box_last_frame->flags,
                .previous_style = box_last_frame->style,
            };
            animate_stop(&base_ui__animations, animation_id);
            bool returns_to_previous_look = is_fading && kind_changes && !kind_differs_from_previous_look;
            f32 progress_at_start = returns_to_previous_look ? 1.f - progress : 0;
            animate_start(&base_ui__animations, animation_id, progress_at_start, 1.f, base_ui_theme->look_fade_curve);
        }
    }
}

static void base_ui__press_bounce(ui_Box *box, bool is_held_down) {
    f32 press_zoom = base_ui_theme->metrics.push_button_press_zoom;
    bool bounces = press_zoom > 0;
    if (bounces) {
        u64 zoom_animation_id = (u64)box->key_hash ^ 0x627574746f6e7aull;
        static ui_Box *base_ui__pressed_bouncing_button;
        bool press_starts = is_held_down && base_ui__pressed_bouncing_button != box;
        bool press_ends = !is_held_down && base_ui__pressed_bouncing_button == box;
        if (press_starts) {
            f32 zoom_before_press = animate_get(&base_ui__animations, zoom_animation_id, 1.f);
            animate_start(&base_ui__animations, zoom_animation_id, zoom_before_press, press_zoom, base_ui_theme->button_press_curve);
            base_ui__pressed_bouncing_button = box;
        }
        if (press_ends) {
            f32 zoom_before_release = animate_get(&base_ui__animations, zoom_animation_id, press_zoom);
            animate_start(&base_ui__animations, zoom_animation_id, zoom_before_release, 1.f, base_ui_theme->button_release_curve);
            base_ui__pressed_bouncing_button = 0;
        }
        f32 shown_zoom = animate_get(&base_ui__animations, zoom_animation_id, is_held_down ? press_zoom : 1.f);
        bool is_zoomed = fabsf(shown_zoom - 1.f) > 0.0005f && base_ui__zoomed_box_count < BASE_UI_MAX_ZOOMED_BOXES;
        if (is_zoomed) {
            base_ui__zoomed_boxes[base_ui__zoomed_box_count].box = box;
            base_ui__zoomed_boxes[base_ui__zoomed_box_count].zoom = shown_zoom;
            base_ui__zoomed_box_count += 1;
        }
    }
}

static ui_Box *base_ui__buttonv(ui_State *ui, Base_UI_Button_Role role, const char *format, va_list arguments) {
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);

    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    bool is_cancel = role == Base_UI_Button_Role_CANCEL || role == Base_UI_Button_Role_DEFAULT_AND_CANCEL;
    bool is_default = role == Base_UI_Button_Role_DEFAULT || role == Base_UI_Button_Role_DEFAULT_AND_CANCEL;
    bool return_adds_line = base_ui__text_focus_box != 0 && base_ui__text_focus_is_multi_line;
    bool takes_return = is_default && !return_adds_line;
    bool has_role_key = takes_return || is_cancel;
    bool role_key_applies = has_role_key && !disabled && !menu_was_shown_last_frame;
    if (role_key_applies) {
        ui_Box *dialog = box;
        for (int i = 0; dialog != 0 && !(dialog->flags & ui_Flag_KEEPS_TAB_INSIDE) && i < UI_MAX_BOX_SLOTS; i += 1) dialog = dialog->parent;
        role_key_applies = dialog == base_ui__dialog_in_front;
    }
    takes_return = takes_return && role_key_applies;
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool return_is_pressed = takes_return && frame->key_pressed[App_Key_RETURN];
    bool takes_escape = is_cancel && role_key_applies;
    bool escape_is_pressed = takes_escape && frame->key_pressed[App_Key_ESCAPE];
    bool role_key_is_pressed = return_is_pressed || escape_is_pressed;
    if (role_key_is_pressed) {
        box->flags |= ui_Flag_CLICKED;
        ui_show_press(ui, box);
    }
    bool closes_alert = base_ui__alert_buttons_extra != 0 && box->parent == base_ui__alert_buttons_extra && (box->flags & ui_Flag_CLICKED);
    if (closes_alert) *base_ui__alert_is_open = false;

    bool return_is_down = takes_return && frame->key_down[App_Key_RETURN];
    bool escape_is_down = takes_escape && frame->key_down[App_Key_ESCAPE];
    bool role_key_is_down = return_is_down || escape_is_down;
    bool pressed_down = (box->flags & ui_Flag_HELD_OVER) || role_key_is_down;

    base_ui__press_bounce(box, pressed_down && !disabled);

    static ui_Box *base_ui__held_push_button;
    if (box->flags & ui_Flag_HELD_LEFT) base_ui__held_push_button = box;
    bool other_push_button_is_held = ui->held_box != 0 && ui->held_box != box && ui->held_box == base_ui__held_push_button;
    other_push_button_is_held = other_push_button_is_held && !base_ui_theme->controls.default_button_stays_while_other_held;
    if (other_push_button_is_held) {
        ui_Box *window_of_box = box;
        int ancestor_number = 0;
        while (window_of_box->parent != 0 && window_of_box->parent != ui->root && ancestor_number < UI_MAX_BOX_SLOTS) {
            ancestor_number += 1;
            window_of_box = window_of_box->parent;
        }
        assert(ancestor_number < UI_MAX_BOX_SLOTS);
        ui_Box *window_of_held_box = ui->held_box;
        int held_ancestor_number = 0;
        while (window_of_held_box->parent != 0 && window_of_held_box->parent != ui->root && held_ancestor_number < UI_MAX_BOX_SLOTS) {
            held_ancestor_number += 1;
            window_of_held_box = window_of_held_box->parent;
        }
        assert(held_ancestor_number < UI_MAX_BOX_SLOTS);
        other_push_button_is_held = window_of_box == window_of_held_box;
    }
    box->style = base_ui_theme->push_button_style;
    bool looks_default = is_default && !other_push_button_is_held;
    bool has_strong_style = looks_default || role == Base_UI_Button_Role_STRONG;
    base_ui__push_button_colors_set(box, has_strong_style ? Base_UI_Push_Button_Look_DEFAULT : Base_UI_Push_Button_Look_PLAIN, pressed_down);
    Base_UI_Material_Part part = has_strong_style ? Base_UI_Material_Part_STRONG : Base_UI_Material_Part_PLAIN;
    if (looks_default) part = Base_UI_Material_Part_STRONG_PULSING;
    box->user_data = (u64)part << 48;
    bool has_strong_text = has_strong_style && !disabled;
    if (has_strong_text) box->style.fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_STRONG];
    u32 destroys_color = base_ui_theme->colors[Base_UI_Color_BUTTON_DESTROYS];
    bool is_red = role == Base_UI_Button_Role_DESTROYS && !disabled && destroys_color != 0;
    if (is_red) {
        box->style.fg_color = 0xffffffffu;
        box->user_data = (u64)Base_UI_Material_Part_DESTROYS << 48;
    }

    f32 min_width = base_ui_theme->metrics.push_button_minimum_width;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = min_width };
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}

static ui_Box *base_ui_button(ui_State *ui, Base_UI_Button_Role role, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__buttonv(ui, role, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_marker(ui_State *ui, ui_Box *area, ui_Rectangle place, bool is_held, const ui_Style *style, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *marker = 0;
    UI_PARENT(ui, area) marker = ui_pushv(ui, ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_TEXT, 0, format, arguments);
    va_end(arguments);
    area->finger_slides_inside = true;

    enum { MARKER_COUNT_MAX = 16 };
    enum { VALUE_X, VALUE_Y, VALUE_WIDTH, VALUE_HEIGHT, VALUE_COUNT };
    typedef struct {
        f32 targets[VALUE_COUNT];
        u32 key_hash;
        u64 frame_id;
    } Marker;
    static Marker markers[MARKER_COUNT_MAX];
    u32 marker_index = 0;
    for (u32 i = 0; i < MARKER_COUNT_MAX; i += 1) if (markers[i].frame_id < markers[marker_index].frame_id) marker_index = i;
    for (u32 i = 0; i < MARKER_COUNT_MAX; i += 1) if (markers[i].key_hash == marker->key_hash) marker_index = i;
    Marker *before = &markers[marker_index];

    const Base_UI_Motion *motion = &base_ui_theme->motion;
    f32 growth_at_rest = is_held ? motion->marker_growth : 0;
    f32 targets[VALUE_COUNT] = {
        [VALUE_X] = place.position[ui_X] - growth_at_rest,
        [VALUE_Y] = place.position[ui_Y] - growth_at_rest,
        [VALUE_WIDTH] = place.size[ui_X] + 2.f * growth_at_rest,
        [VALUE_HEIGHT] = place.size[ui_Y] + 2.f * growth_at_rest,
    };
    bool target_moves = false;
    for (int i = 0; i < VALUE_COUNT; i += 1) target_moves = target_moves || fabsf(targets[i] - before->targets[i]) > 0;
    bool was_shown_last_frame = before->key_hash == marker->key_hash && before->frame_id + 1 == ui->frame_id;
    bool marker_moves = was_shown_last_frame && target_moves && motion->selection_front_edge.spring_duration_seconds > 0;
    u64 animation_id = (u64)marker->key_hash ^ 0x6d61726b6572ull;
    if (marker_moves) animate_start_floats(&base_ui__animations, animation_id, VALUE_COUNT, before->targets, targets, motion->selection_front_edge);
    memcpy(before->targets, targets, sizeof before->targets);
    before->key_hash = marker->key_hash;
    before->frame_id = ui->frame_id;

    f32 shown[VALUE_COUNT] = {0};
    animate_get_floats(&base_ui__animations, animation_id, VALUE_COUNT, targets, shown);
    marker->style = *style;
    if (style->border_radius > 0) {
        f32 growth = 0.5f * (shown[VALUE_HEIGHT] - place.size[ui_Y]);
        marker->style.border_radius = MAX(style->border_radius + growth, 0);
    }
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        marker->float_offset_from_parent_top_left[axis] = shown[VALUE_X + (int)axis];
        marker->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(shown[VALUE_WIDTH + (int)axis], 0) };
    }
    return marker;
}

static ui_Box *base_ui_pressable(ui_State *ui, ui_Flags flags, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, flags | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE, &box_last_frame, format, arguments);
    va_end(arguments);

    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    if (box->flags & ui_Flag_HELD_LEFT) base_ui__pressable_key_hash_held = box->key_hash;
    base_ui__press_bounce(box, (box->flags & ui_Flag_HELD_OVER) && !disabled);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}

static ui_Box *base_ui__button_icon_box(ui_State *ui, ui_Box *button, Icon_Id icon) {
    ui_Text_Measurement line_measurement = base_ui_measure_text(ui, "Mg", button->style, 0);
    button->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
    button->style.child_alignment[ui_X] = button->style.child_alignment[ui_Y] = ui_Align_CENTER;
    button->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
    button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = line_measurement.size[ui_Y] + ui__padding_on_both_sides(button->style, ui_Y) };

    ui_Box *box = 0;
    if (icon != 0) UI_PARENT(ui, button) {
        V2 size = base_icon_size(icon);
        f32 largest_size = MAX(size.x, size.y);
        f32 icon_scale = MIN(1.f, button->style.font_size / largest_size);
        box = base_ui_icon(ui, icon, 0, icon_scale * size.x, icon_scale * size.y, false);
        box->baseline_from_top = 0.5f * icon_scale * size.y + base_ui_theme->text_baseline_below_middle;
    }
    return box;
}

static ui_Box *base_ui__button_icon_large(ui_State *ui, ui_Box *button, Icon_Id icon) {
    f32 button_height = button->size[ui_Y].min;
    button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = button_height };
    f32 line_height = button_height - ui__padding_on_both_sides(button->style, ui_Y);
    static const f32 height_in_button_heights = 0.65f;
    f32 icon_height = MAX(line_height, height_in_button_heights * button_height);
    static const f32 width_max_in_heights = 1.2f;
    V2 size = base_icon_size(icon);
    f32 icon_scale = MIN(icon_height / size.y, width_max_in_heights * icon_height / size.x);
    icon_scale = MIN(icon_scale, icon_height / button->style.font_size);
    ui_Box *box = 0;
    UI_PARENT(ui, button) box = base_ui_icon(ui, icon, 0, icon_scale * size.x, icon_scale * size.y, false);
    box->baseline_from_top = 0.5f * icon_scale * size.y + base_ui_theme->text_baseline_below_middle;
    return box;
}

static const f32 base_ui__label_leaves_at = 0.6f;

static Base_UI_Button_Icon base_ui__button_icon_and_labels(ui_State *ui, ui_Box *box, Icon_Id icon, const char *label_short, bool label_can_leave) {
    Base_UI_Button_Icon button = { .box = box, .icon = base_ui__button_icon_box(ui, box, icon) };
    bool label_leaves = label_can_leave && icon != 0;
    if (label_leaves) {
        button.icon->shown_until = base_ui__label_leaves_at;
        button.icon_large = base_ui__button_icon_large(ui, box, icon);
        button.icon_large->shown_from = base_ui__label_leaves_at;
        button.icon->shared_hash = button.icon_large->shared_hash = box->key_hash;
    }
    box->style.child_gap = base_ui_theme->metrics.checkbox_label_gap;

    UI_PARENT(ui, box) {
        button.label = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", box->display_string);
        button.label->style.font_size = box->style.font_size;
        button.label->style.font_weight = box->style.font_weight;
        bool has_short_label = label_short != 0;
        f32 last_label_shown_until = label_leaves ? base_ui__label_leaves_at : 0;
        static const f32 label_shortens_at = 0.2f;
        button.label->shown_until = has_short_label ? label_shortens_at : last_label_shown_until;
        if (has_short_label) {
            button.label_short = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", label_short);
            button.label_short->style.font_size = box->style.font_size;
            button.label_short->style.font_weight = box->style.font_weight;
            button.label_short->shown_from = label_shortens_at;
            button.label_short->shown_until = last_label_shown_until;
            button.label->shared_hash = button.label_short->shared_hash = box->key_hash + 1;
        }
    }
    bool menu_is_open = base_ui__popup_menu.button == box;
    if (!ui_is_shown(button.label) && !menu_is_open) base_ui_help_tag(ui, box, "%s", box->display_string);
    return button;
}

static Base_UI_Button_Icon base_ui_button_icon(ui_State *ui, Base_UI_Button_Role role, Icon_Id icon, const char *label_short, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__buttonv(ui, role, format, arguments);
    va_end(arguments);
    return base_ui__button_icon_and_labels(ui, box, icon, label_short, true);
}

static f32 base_ui_drag_position(ui_State *ui, ui_Box *box, ui_Axis axis, f32 position) {
    box->flags |= ui_Flag_KEEPS_FINGER;
    static f32 base_ui__drag_grab_offset;
    bool is_dragged = !!(box->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT));
    f32 mouse = is_dragged ? ui_mouse_position(ui)[axis] : 0;
    if (box->flags & ui_Flag_PRESSED_LEFT) base_ui__drag_grab_offset = mouse - position;
    f32 dragged_position = (box->flags & ui_Flag_HELD_LEFT) ? mouse - base_ui__drag_grab_offset : position;
    return dragged_position;
}


typedef struct {
    ui_Box *container;
    i32 item;
    f32 item_size;
    f32 press_position;
    f32 grab_offset;
    i32 insertion_index;
    f32 insertion_position;
    bool insertion_follows_item;
    bool is_dragging;
    bool has_snapshot;
} Base_UI_Reorder;

static Base_UI_Reorder base_ui__reorder;

typedef struct {
    unsigned container_key_hash;
    u32 generation;
    i32 first_displaced;
    i32 last_displaced;
    i32 dropped;
} Base_UI_Reorder_Settle;

static Base_UI_Reorder_Settle base_ui__reorder_settle;


// NOTE(felix): The dragged item is drawn once into a snapshot when its drag starts, and the snapshot follows the mouse along the axis, see-through. So the image stays when a row scrolls out of a virtualised list.
// TODO(felix): Consider a system that doesn't require this "snapshotting".
typedef struct {
    ui_Box *box_to_snapshot;
    f32 snapshot_position;
    f32 position;
    ui_Axis axis;
    bool is_shown;
    GPU_Target_Area snapshot_area;
} Base_UI_Drag_Image;

static Base_UI_Drag_Image base_ui__drag_image;

static bool base_ui__box_is_inside(ui_Box *box, ui_Box *ancestor) {
    enum { MAX_DEPTH = 256 };
    bool is_inside = false;
    int depth = 0;
    for (ui_Box *b = box; b != 0 && !is_inside && depth < MAX_DEPTH; b = b->parent) {
        is_inside = b == ancestor;
        depth += 1;
    }
    return is_inside;
}

typedef struct {
    i32 moved_from;
    i32 moved_to;
} Base_UI_Reorder_Move;

static Base_UI_Reorder_Move base_ui__reorder_container(ui_State *ui, ui_Box *container, ui_Axis axis, bool is_reorderable) {
    Base_UI_Reorder *reorder = &base_ui__reorder;
    Base_UI_Reorder_Move move = { .moved_from = BASE_UI_INDEX_NONE, .moved_to = BASE_UI_INDEX_NONE };
    if (reorder->container == container) {
        Platform *platform = ui->user_data;
        f32 mouse = ui_mouse_position(ui)[axis];
        f32 distance_from_press = fabsf(mouse - reorder->press_position);
        bool moved_far_enough = distance_from_press > 3.f;
        if (ui->long_held_box != 0) {
            bool menu_is_open = base_ui__popup_menu.button != 0;
            moved_far_enough = !menu_is_open || distance_from_press > (f32)UI_FINGER_MOVES_AFTER;
        }
        App_Frame_Info *app_frame = &platform->frame;
        bool mouse_is_down = app_frame->mouse_down[App_Mouse_Button_LEFT];
        bool starts_dragging = mouse_is_down && moved_far_enough && is_reorderable && !reorder->is_dragging;
        if (starts_dragging) {
            reorder->is_dragging = true;
            base_ui__popup_menu.button = 0;
        }
        if (app_frame->gpu_was_restored) reorder->has_snapshot = false;

        Base_UI_Drag_Image *image = &base_ui__drag_image;
        if (reorder->is_dragging) {
            f32 view_start = container->rectangle.position[axis];
            f32 view_size = container->rectangle.size[axis];
            if (ui__scrolls_on_axis(container, axis)) {
                f32 edge = ui->hover_is_supported ? 16.f : 44.f;
                f32 depth_before = (view_start + edge - mouse) / edge;
                f32 depth_after = (mouse - (view_start + view_size - edge)) / edge;
                f32 depth = MAX(depth_before, depth_after);
                f32 speed = 200.f + 600.f * MIN(depth, 4.f);
                f32 scroll_distance = speed * app_frame->seconds_since_last_frame;
                if (depth_before > 0) container->scroll_offset[axis] -= scroll_distance;
                if (depth_after > 0) container->scroll_offset[axis] += scroll_distance;
            }

            image->is_shown = true;
            image->axis = axis;
            image->position = mouse - reorder->grab_offset;

            // TODO(felix): Draw the insertion mark's circle as a ring once we have svg.h.
            ui_Box *parent = ui_set_parent(ui, container);
            f32 mark_position = reorder->insertion_position - view_start;
            ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
            ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
            f32 circle_size = 7.f;
            line->float_offset_from_parent_top_left[cross_axis] = circle_size;
            f32 line_thickness = 2.f;
            line->float_offset_from_parent_top_left[axis] = mark_position - 0.5f * line_thickness;
            line->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(container->rectangle.size[cross_axis] - circle_size, 0) };
            line->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
            line->style.bg_color = base_ui_theme->colors[Base_UI_Color_LIST_INSERTION];
            ui_Box *circle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER, 0);
            circle->float_offset_from_parent_top_left[cross_axis] = 1.f;
            circle->float_offset_from_parent_top_left[axis] = mark_position - 0.5f * circle_size;
            circle->size[ui_X] = circle->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = circle_size };
            circle->style.bg_color = base_ui_theme->colors[Base_UI_Color_LIST_INSERTION_CIRCLE];
            circle->style.border_color = base_ui_theme->colors[Base_UI_Color_LIST_INSERTION];
            circle->style.border_width = line_thickness;
            circle->style.border_radius = 0.5f * circle_size;
            ui_set_parent(ui, parent);
        }

        bool cancels = app_frame->key_pressed[App_Key_ESCAPE];
        if (!mouse_is_down || cancels) {
            i32 new_index = reorder->insertion_index > reorder->item ? reorder->insertion_index - 1 : reorder->insertion_index;
            bool moves_item = reorder->is_dragging && !cancels && new_index != reorder->item;
            if (moves_item) {
                move.moved_from = reorder->item;
                move.moved_to = new_index;

                f32 gap = container->style.child_gap;
                f32 slot_shift = reorder->item_size + gap;
                f32 gap_before_dropped_slot = reorder->insertion_follows_item ? gap : 0;
                bool moves_toward_end = new_index > reorder->item;
                f32 dropped_slot_start = moves_toward_end ? reorder->insertion_position - reorder->item_size : reorder->insertion_position + gap_before_dropped_slot;
                Base_UI_Reorder_Settle *settle = &base_ui__reorder_settle;
                Base_UI_Reorder_Settle next_settle = {
                    .container_key_hash = container->key_hash,
                    .generation = settle->generation + 1,
                    .first_displaced = moves_toward_end ? reorder->item : new_index + 1,
                    .last_displaced = moves_toward_end ? new_index - 1 : reorder->item,
                    .dropped = new_index,
                };
                *settle = next_settle;
                u64 settle_id = ((u64)settle->container_key_hash << 32) | ((u64)settle->generation << 1);
                f32 displaced_start_offset = moves_toward_end ? slot_shift : -slot_shift;
                animate_start(&base_ui__animations, settle_id, displaced_start_offset, 0, base_ui_theme->reorder_curve);
                animate_start(&base_ui__animations, settle_id | 1, image->position - dropped_slot_start, 0, base_ui_theme->reorder_curve);
            }
            *reorder = (Base_UI_Reorder){0};
            image->is_shown = false;
        }
    }
    return move;
}

static void base_ui__reorder_item(ui_State *ui, ui_Box *container, ui_Axis axis, u32 index, u32 first_index, ui_Box *item) {
    Base_UI_Reorder *reorder = &base_ui__reorder;
    bool container_is_dragging = reorder->container == container && reorder->is_dragging;
    bool is_grabbed = ui->hover_is_supported ? !!(item->flags & ui_Flag_PRESSED_LEFT) : ui->long_pressed_box == item;
    bool reads_mouse = is_grabbed || container_is_dragging;
    f32 mouse = reads_mouse ? ui_mouse_position(ui)[axis] : 0;
    f32 item_start = item->rectangle.position[axis];
    f32 item_size = item->rectangle.size[axis];
    if (is_grabbed) {
        Base_UI_Reorder pressed = { .container = container, .item = (i32)index, .item_size = item_size, .press_position = mouse, .grab_offset = mouse - item_start };
        *reorder = pressed;
    }
    bool is_in_dragging_container = reorder->container == container && reorder->is_dragging;
    if (is_in_dragging_container) {
        if (index == first_index) {
            reorder->insertion_index = (i32)index;
            reorder->insertion_position = item_start;
            reorder->insertion_follows_item = false;
        }
        if (mouse > item_start + 0.5f * item_size) {
            reorder->insertion_index = (i32)index + 1;
            reorder->insertion_position = item_start + item_size;
            reorder->insertion_follows_item = true;
        }
    }

    Base_UI_Reorder_Settle *settle = &base_ui__reorder_settle;
    bool is_in_settling_container = settle->generation != 0 && settle->container_key_hash == container->key_hash;
    if (is_in_settling_container) {
        i32 item_index = (i32)index;
        bool is_displaced = settle->first_displaced <= item_index && item_index <= settle->last_displaced;
        bool is_dropped = item_index == settle->dropped;
        u64 settle_id = ((u64)settle->container_key_hash << 32) | ((u64)settle->generation << 1);
        if (is_displaced) item->offset_from_layout[axis] = animate_get(&base_ui__animations, settle_id, 0);
        if (is_dropped) item->offset_from_layout[axis] = animate_get(&base_ui__animations, settle_id | 1, 0);
    }
    bool takes_snapshot = is_in_dragging_container && reorder->item == (i32)index && !reorder->has_snapshot;
    if (takes_snapshot) {
        base_ui__drag_image.box_to_snapshot = item;
        reorder->has_snapshot = true;
    }
}

static Base_UI_List_Selection_Change base_ui__list_cursor_moved(Base_UI_List_State *state, u32 row, bool toggles, bool extends) {
    u32 previous_cursor_row = state->cursor_row;
    state->cursor_row = row;
    if (!extends) state->anchor_row = row;
    Base_UI_List_Selection_Change change = { .first_row = MIN(state->anchor_row, row), .last_row = MAX(state->anchor_row, row), .is_set = true, .toggles = toggles };
    if (extends) {
        change.cleared_first_row = MIN(state->anchor_row, previous_cursor_row);
        change.cleared_row_count = MAX(state->anchor_row, previous_cursor_row) - change.cleared_first_row + 1;
    } else if (!toggles) change.cleared_row_count = UINT32_MAX;
    return change;
}

static f32 base_ui__list_row_length(Base_UI_List_State *state, u32 row, f32 average_length) {
    bool is_recorded = row >= state->first_row && row - state->first_row < state->recorded_row_count;
    f32 length = is_recorded ? state->recorded_row_lengths[row - state->first_row] : 0;
    return length > 0 ? length : average_length;
}

typedef struct {
    u32 first_row;
    f32 offset;
} Base_UI_List_Position;

static Base_UI_List_Position base_ui__list_position_settled(Base_UI_List_State *state, Base_UI_List_Position position, u32 row_count, f32 average_length, f32 view_length) {
    Base_UI_List_Position settled = position;
    settled.first_row = MIN(settled.first_row, row_count - 1);
    while (settled.offset < 0 && settled.first_row > 0) {
        settled.first_row -= 1;
        settled.offset += base_ui__list_row_length(state, settled.first_row, average_length);
    }
    settled.offset = MAX(settled.offset, 0);
    while (settled.first_row + 1 < row_count && settled.offset >= base_ui__list_row_length(state, settled.first_row, average_length)) {
        settled.offset -= base_ui__list_row_length(state, settled.first_row, average_length);
        settled.first_row += 1;
    }

    f32 filled = -settled.offset;
    for (u32 row = settled.first_row; row < row_count && filled < view_length; row += 1) filled += base_ui__list_row_length(state, row, average_length);
    if (filled < view_length) {
        settled.offset -= view_length - filled;
        while (settled.offset < 0 && settled.first_row > 0) {
            settled.first_row -= 1;
            settled.offset += base_ui__list_row_length(state, settled.first_row, average_length);
        }
        settled.offset = MAX(settled.offset, 0);
    }
    return settled;
}

static bool base_ui__box_contains_point(ui_Box *box, const f32 point[ui_Axis_COUNT]) {
    bool contains = true;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        f32 start = box->rectangle.position[axis];
        contains = contains && (start <= point[axis]);
        f32 end = start + box->rectangle.size[axis];
        contains = contains && (point[axis] < end);
    }
    return contains;
}

static bool base_ui__row_mask_contains(u64 row_mask, i32 row) {
    enum { ROW_MASK_BIT_COUNT = 64 };
    bool row_fits_in_mask = 0 <= row && row < ROW_MASK_BIT_COUNT;
    bool contains = row_fits_in_mask && ((row_mask >> row) & 1);
    return contains;
}

static Base_UI_List base_ui_list_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 virtual_row_count, i32 row_to_reveal, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Axis axis = flags & Base_UI_List_Flag_AXIS_X ? ui_X : ui_Y;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    ui_Box *frame = ui_pushv(ui, (ui_Flags)cross_axis | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;

    ui_Box *parent = ui_set_parent(ui, frame);
    // TODO(felix): A horizontal scroll bar, and column headers that scroll across with the rows.
    ui_Flags scroll_flags = axis == ui_X ? ui_Flag_SCROLL_X : ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y;
    ui_Box *rows = ui_push(ui, (ui_Flags)axis | scroll_flags | ui_Flag_HOVERABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, "##base ui list rows %u", frame->key_hash);
    rows->size[ui_X] = rows->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    f32 view_length = rows->rectangle.size[axis];
    Base_UI_List_State *state = 0;
    {
        static Base_UI_List_State base_ui__list_states[BASE_UI_MAX_LISTS];
        Base_UI_List_State *least_recently_used = &base_ui__list_states[0];
        for (int i = 0; i < BASE_UI_MAX_LISTS; i += 1) {
            Base_UI_List_State *candidate = &base_ui__list_states[i];
            if (candidate->rows_key_hash == rows->key_hash) state = candidate;
            if (candidate->frame_id_of_last_use < least_recently_used->frame_id_of_last_use) least_recently_used = candidate;
        }
        if (state == 0) {
            state = least_recently_used;
            Base_UI_List_State fresh = { .rows_key_hash = rows->key_hash, .keyboard_row_built = BASE_UI_INDEX_NONE, .first_selected_row_built = BASE_UI_INDEX_NONE };
            *state = fresh;
        }
        bool was_built_last_frame = state->frame_id_of_last_use + 1 == ui->frame_id;
        for (u32 i = 0; was_built_last_frame && i < BASE_UI_MAX_ROWS_IN_VIEW && i < state->recorded_row_count; i += 1) state->recorded_row_lengths[i] = ui->boxes[state->recorded_row_boxes[i]].rectangle.size[axis];
        state->frame_id_of_last_use = ui->frame_id;
    }
    bool rows_box_is_new = rows->rectangle.size[axis] <= 0;
    if (rows_box_is_new) {
        view_length = state->view_length;
        rows->content_size[axis] = state->content_length;
        rows->scroll_offset[axis] = state->scroll_offset;
    }
    state->view_length = view_length;
    state->content_length = rows->content_size[axis];
    state->scroll_offset = rows->scroll_offset[axis];
    bool is_virtual = virtual_row_count > 0;
    u32 row_count = is_virtual ? virtual_row_count : state->row_count;
    state->row_count = 0;

    bool selects_multiple = !!(flags & Base_UI_List_Flag_SELECTION_MULTIPLE);
    bool keyboard_row_was_unselected = selects_multiple;
    bool keyboard_row_was_built = state->keyboard_row_built >= 0;
    keyboard_row_was_unselected = keyboard_row_was_unselected && keyboard_row_was_built;
    bool keyboard_row_was_selected = !!(state->keyboard_row_flags & Base_UI_List_Row_Flag_SELECTED);
    keyboard_row_was_unselected = keyboard_row_was_unselected && !keyboard_row_was_selected;
    bool a_selected_row_was_built = state->first_selected_row_built >= 0;
    keyboard_row_was_unselected = keyboard_row_was_unselected && a_selected_row_was_built;
    App_Frame_Info *app_frame = &platform->frame;
    bool menu_is_open = base_ui__popup_menu.button != 0 && base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    i32 step_down = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_DOWN] - (i32)app_frame->key_pressed[App_Key_UP];
    i32 step_right = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_RIGHT] - (i32)app_frame->key_pressed[App_Key_LEFT];
    i32 page_step = menu_is_open ? 0 : (i32)app_frame->key_pressed[App_Key_PAGE_DOWN] - (i32)app_frame->key_pressed[App_Key_PAGE_UP];
    f32 estimated_row_length = row_count > 0 && rows->content_size[axis] > 0 && !is_virtual ? rows->content_size[axis] / (f32)row_count : 20.f;
    if (keyboard_row_was_unselected) state->cursor_row = state->anchor_row = (u32)state->first_selected_row_built;
    bool keyboard_is_on_list = !!(rows->flags & ui_Flag_FOCUSED);

    bool expansion_key_applies = keyboard_is_on_list;
    expansion_key_applies = expansion_key_applies && (row_count > 0);
    i32 expansion_step = axis == ui_X ? step_down : step_right;
    expansion_key_applies = expansion_key_applies && (expansion_step != 0);
    i32 rows_per_page = MAX((i32)(view_length / estimated_row_length) - 1, 1);
    i32 arrow_step = axis == ui_X ? step_right : step_down;
    i32 keyboard_row_step = arrow_step + page_step * rows_per_page;
    bool goes_to_first_row = !menu_is_open && app_frame->key_pressed[App_Key_HOME];
    bool goes_to_last_row = !menu_is_open && app_frame->key_pressed[App_Key_END];
    bool keyboard_moves_row = keyboard_row_step != 0 || goes_to_first_row || goes_to_last_row;
    expansion_key_applies = expansion_key_applies && !keyboard_moves_row;
    u32 keyboard_row = selected_row != 0 ? *selected_row : state->cursor_row;
    bool knows_keyboard_row = state->keyboard_row_built == (i32)keyboard_row && !keyboard_row_was_unselected;
    expansion_key_applies = expansion_key_applies && knows_keyboard_row;
    i32 row_toggling_expansion = BASE_UI_INDEX_NONE;
    i32 row_moved_to_by_expansion_key = BASE_UI_INDEX_NONE;
    if (expansion_key_applies) {
        bool is_expandable = !!(state->keyboard_row_flags & Base_UI_List_Row_Flag_EXPANDABLE);
        bool is_expanded = is_expandable && (state->keyboard_row_flags & Base_UI_List_Row_Flag_EXPANDED);
        bool expands = expansion_step > 0;
        if (is_expandable && expands != is_expanded) row_toggling_expansion = (i32)keyboard_row;
        bool moves_to_first_child = expands && is_expanded && keyboard_row + 1 < row_count;
        if (moves_to_first_child) row_moved_to_by_expansion_key = (i32)keyboard_row + 1;
        bool moves_to_parent = !expands && !is_expanded;
        if (moves_to_parent) row_moved_to_by_expansion_key = state->keyboard_row_parent;
    }
    state->keyboard_row_built = BASE_UI_INDEX_NONE;
    state->first_selected_row_built = BASE_UI_INDEX_NONE;

    Base_UI_List_Selection_Change selection_change = {0};
    if (selects_multiple && keyboard_is_on_list && row_count > 0) {
        if (keyboard_moves_row) {
            bool shift_is_down = app_frame->key_down[App_Key_SHIFT];
            i32 target_row = goes_to_first_row ? 0 : goes_to_last_row ? (i32)row_count - 1 : (i32)state->cursor_row + keyboard_row_step;
            u32 row = (u32)CLAMP(target_row, 0, (i32)row_count - 1);
            selection_change = base_ui__list_cursor_moved(state, row, false, shift_is_down);
            row_to_reveal = (i32)row;
        }
        bool selects_all = app_frame->key_down[App_Key_CONTROL] && app_frame->key_pressed['A'];
        if (selects_all) {
            Base_UI_List_Selection_Change change = { .first_row = 0, .last_row = row_count - 1, .is_set = true };
            selection_change = change;
        }
    }

    bool type_select_moves_row = state->has_type_selected_row && selected_row != 0 && state->type_selected_row < row_count;
    if (type_select_moves_row) {
        *selected_row = state->type_selected_row;
        row_to_reveal = (i32)state->type_selected_row;
    }
    state->has_type_selected_row = false;

    bool moves_single_selection = selected_row != 0 && keyboard_is_on_list && row_count > 0 && keyboard_moves_row;
    if (moves_single_selection) {
        i32 target_row = goes_to_first_row ? 0 : goes_to_last_row ? (i32)row_count - 1 : (i32)*selected_row + keyboard_row_step;
        *selected_row = (u32)CLAMP(target_row, 0, (i32)row_count - 1);
        row_to_reveal = (i32)*selected_row;
    }

    bool expansion_key_moves_row = row_moved_to_by_expansion_key >= 0 && (u32)row_moved_to_by_expansion_key < row_count;
    if (expansion_key_moves_row) {
        u32 row = (u32)row_moved_to_by_expansion_key;
        if (selects_multiple) selection_change = base_ui__list_cursor_moved(state, row, false, false);
        if (selected_row != 0) *selected_row = row;
        row_to_reveal = (i32)row;
    }

    u32 first_row_to_build = 0;
    u32 end_row_to_build = 0;
    if (is_virtual) {

        f32 recorded_total = 0;
        u32 recorded_known = 0;
        for (u32 i = 0; i < state->recorded_row_count; i += 1) {
            if (state->recorded_row_lengths[i] > 0) {
                recorded_total += state->recorded_row_lengths[i];
                recorded_known += 1;
            }
        }
        if (recorded_known > 0) state->average_row_length = recorded_total / (f32)recorded_known;
        f32 average_length = state->average_row_length > 0 ? state->average_row_length : 20.f;
        f32 view = view_length > 0 ? view_length : 400.f;

        Base_UI_List_Position position = { .first_row = state->first_row, .offset = rows->scroll_offset[axis] };
        Base_UI_List_Position position_before = position;
        position = base_ui__list_position_settled(state, position, virtual_row_count, average_length, view);

        bool finger_moves_content = ui->finger_scroll_glides || ui->finger_scrolls;
        if (finger_moves_content && ui->finger_scroll_box == rows) {
            f32 moved_back = position_before.offset - position.offset;
            for (u32 row = position.first_row; row < position_before.first_row; row += 1) moved_back += base_ui__list_row_length(state, row, average_length);
            for (u32 row = position_before.first_row; row < position.first_row; row += 1) moved_back -= base_ui__list_row_length(state, row, average_length);
            static const f32 distance_past_end_min = 0.01f;
            bool passes_end = distance_past_end_min < fabsf(moved_back) && fabsf(moved_back) < view;
            if (passes_end) rows->scroll_pull[axis] += moved_back;
        }

        bool reveals_row = row_to_reveal >= 0 && (u32)row_to_reveal < virtual_row_count;
        if (reveals_row) {
            u32 reveal = (u32)row_to_reveal;
            bool is_partly_above_view = reveal == position.first_row && position.offset > 0;
            bool is_above_view = reveal < position.first_row || is_partly_above_view;
            u32 rows_in_view = (u32)(view / average_length) + 2;
            bool is_far_below_view = reveal > position.first_row + rows_in_view;
            if (is_above_view || is_far_below_view) {
                position.first_row = reveal;
                position.offset = 0;
            } else {
                f32 reveal_bottom = -position.offset;
                for (u32 row = position.first_row; row <= reveal; row += 1) reveal_bottom += base_ui__list_row_length(state, row, average_length);
                if (reveal_bottom > view) position.offset += reveal_bottom - view;
            }
            position = base_ui__list_position_settled(state, position, virtual_row_count, average_length, view);
        }

        f32 estimated_content_length = (f32)virtual_row_count * average_length;
        if (estimated_content_length > view + 0.5f) {
            rows->layout_is_part_of_content = true;
            f32 estimated_offset = (f32)position.first_row * average_length + position.offset;
            Base_UI_Scroll_Source source = { .view = rows, .virtual_row_count = virtual_row_count, .list_state = state };
            ui_Box *bar = base_ui_scroll_bar(ui, &estimated_offset, view, estimated_content_length, source, axis, "##base ui list scroll bar %u", frame->key_hash);
            if (bar->flags & ui_Flag_CLICKED) {
                f32 estimated_row = floorf(estimated_offset / average_length);
                position.first_row = (u32)MIN(estimated_row, (f32)(virtual_row_count - 1));
                position.offset = estimated_offset - (f32)position.first_row * average_length;
                position = base_ui__list_position_settled(state, position, virtual_row_count, average_length, view);
            }
        }

        first_row_to_build = position.first_row;
        end_row_to_build = position.first_row;
        bool sizes_are_measured = view_length > 0 && state->average_row_length > 0;
        if (sizes_are_measured) {
            bool window_is_resized = memcmp(ui->window_size, ui->root->rectangle.size, sizeof ui->window_size) != 0;
            f32 view_max = window_is_resized ? ui->window_size[axis] : view;
            f32 filled = -position.offset;
            while (end_row_to_build < virtual_row_count && filled < view_max && end_row_to_build - first_row_to_build < BASE_UI_MAX_ROWS_IN_VIEW) {
                filled += base_ui__list_row_length(state, end_row_to_build, average_length);
                end_row_to_build += 1;
            }
        } else {
            enum { SMALLEST_ROW_LENGTH_IN_PIXELS = 3 };
            f32 smallest_row_length = (f32)SMALLEST_ROW_LENGTH_IN_PIXELS / ui->scale;
            u32 rows_covering_window = (u32)ceilf(ui->window_size[axis] / smallest_row_length);
            ui_Capacity left = ui_capacity_left(ui);
            ui_Capacity guessed_cost = { .keyed_boxes = 2, .unkeyed_boxes = 8, .display_string_bytes = 128 };
            ui_Capacity cost = state->capacity_per_row.keyed_boxes > 0 ? state->capacity_per_row : guessed_cost;
            i32 rows_within_keyed = left.keyed_boxes / 2 / MAX(cost.keyed_boxes, 1);
            i32 rows_within_unkeyed = left.unkeyed_boxes / 2 / MAX(cost.unkeyed_boxes, 1);
            i32 rows_within_strings = left.display_string_bytes / 2 / MAX(cost.display_string_bytes, 1);
            u32 rows_within_budget = (u32)MAX(MIN(MIN(rows_within_keyed, rows_within_unkeyed), rows_within_strings), 0);
            u32 row_count_to_build = MIN(MIN(rows_covering_window, rows_within_budget), (u32)BASE_UI_MAX_ROWS_IN_VIEW);
            end_row_to_build = MIN(first_row_to_build + row_count_to_build, virtual_row_count);
        }

        state->first_row = position.first_row;
        rows->scroll_offset[axis] = position.offset;
    } else {
        bool content_overflows = rows->content_size[axis] > view_length + 0.5f;
        if (content_overflows) {
            Base_UI_Scroll_Source source = { .view = rows };
            base_ui_scroll_bar(ui, &rows->scroll_offset[axis], view_length, rows->content_size[axis], source, axis, "##base ui list scroll bar %u", frame->key_hash);
        }
    }
    state->recorded_row_count = 0;
    // TODO(felix): Type-select for virtual lists, which do not build every row, and for lists with multiple selection.
    if (keyboard_is_on_list && selected_row != 0) base_ui__type_select_list = (Base_UI_Type_Select_List){ .state = state, .rows = rows, .first_row = first_row_to_build, .frame_id = ui->frame_id };
    if (flags & Base_UI_List_Flag_ROWS_STRIPED) rows->user_data = (u64)Base_UI_Draw_LIST_ROWS_STRIPED | ((u64)(first_row_to_build & 1) << 8);

    bool mouse_went_down = ui->mouse_clicked[ui_Mouse_Button_LEFT] || ui->mouse_clicked[ui_Mouse_Button_RIGHT];
    bool press_is_inside_list = mouse_went_down && base_ui__box_is_inside(ui->box_under_mouse, frame);
    if (press_is_inside_list) {
        ui->focused_box = rows;
        rows->flags |= ui_Flag_FOCUSED;
    }
    bool is_focused = !!(rows->flags & ui_Flag_FOCUSED);
    rows->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
    if (is_focused && (flags & Base_UI_List_Flag_FOCUS_RING)) frame->flags |= ui_Flag_FOCUSED;

    ui_Style style = { .bg_color = base_ui_theme->colors[Base_UI_Color_LIST_BACKGROUND], .border_color = base_ui_theme->colors[Base_UI_Color_LIST_BORDER], .border_width = 1.f, .border_radius = base_ui_theme->metrics.list_radius };
    frame->style = style;
    frame->size[ui_X] = frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if (frame->flags & ui_Flag_FOCUSED) frame->style.border_width = base_ui_theme->metrics.focus_ring_width;

    bool rows_are_reorderable = !!(flags & Base_UI_List_Flag_ROWS_REORDERABLE);
    Base_UI_Reorder_Move move = base_ui__reorder_container(ui, rows, axis, rows_are_reorderable);
    ui_set_parent(ui, parent);

    Base_UI_List list = {
        .frame = frame,
        .box = rows,
        .state = state,
        .selected_row = selected_row,
        .selection_change = selection_change,
        .selection_change_from_keyboard = selection_change,
        .arrow_step = is_focused ? arrow_step : 0,
        .row_moved_from = move.moved_from,
        .row_moved_to = move.moved_to,
        .row_to_reveal = row_to_reveal,
        .row_toggling_expansion = row_toggling_expansion,
        .first_row_to_build = first_row_to_build,
        .end_row_to_build = end_row_to_build,
        .row_count = first_row_to_build,
        .flags = flags,
        .is_focused = is_focused,
        .is_virtual = is_virtual,
    };
    return list;
}

static ui_Box *base_ui_disclosure(ui_State *ui, bool *is_open, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);
    va_end(arguments);
    Platform *platform = ui->user_data;
    bool is_for_finger = platform->frame.main_pointer_is_finger;
    f32 closed_turns = is_for_finger ? 0.5f : 0.25f;
    f32 open_turns = is_for_finger ? 0.75f : 0.5f;
    u64 triangle_animation_id = box->key_hash;
    if (box->flags & ui_Flag_CLICKED) {
        f32 shown_turns = animate_get(&base_ui__animations, triangle_animation_id, *is_open ? open_turns : closed_turns);
        *is_open = !*is_open;
        animate_start(&base_ui__animations, triangle_animation_id, shown_turns, *is_open ? open_turns : closed_turns, base_ui_theme->disclosure_triangle_curve);
    }
    f32 triangle_turns = animate_get(&base_ui__animations, triangle_animation_id, *is_open ? open_turns : closed_turns);

    bool pressed_down = !!(box->flags & ui_Flag_HELD_OVER);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.disclosure_padding_left, [ui_Side_TOP] = base_ui_theme->metrics.disclosure_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.disclosure_padding_right, [ui_Side_BOTTOM] = base_ui_theme->metrics.disclosure_padding_vertical },
        .child_gap = base_ui_theme->metrics.disclosure_gap,
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
        .border_radius = base_ui_theme->metrics.disclosure_radius,
    };
    box->style = style;
    if (is_for_finger) {
        enum { ROW_HEIGHT_MIN = 44 };
        box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = (f32)ROW_HEIGHT_MIN };
        box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = 0;
    }

    ui_Box *previous_parent = ui_set_parent(ui, box);
    bool triangle_looks_open = triangle_turns > 0.5f * (closed_turns + open_turns);
    f32 triangle_width = triangle_looks_open ? base_ui_theme->metrics.disclosure_triangle_breadth : base_ui_theme->metrics.disclosure_triangle_length;
    f32 triangle_height = triangle_looks_open ? base_ui_theme->metrics.disclosure_triangle_length : base_ui_theme->metrics.disclosure_triangle_breadth;
    if (is_for_finger) triangle_width = triangle_height = base_ui_theme->metrics.menu_check_mark_height;
    ui_Box *triangle = base_ui_icon(ui, is_for_finger ? base_ui_icons.chevron_left : base_ui_icons.triangle, triangle_turns, triangle_width, triangle_height, false);
    triangle->style.fg_color = pressed_down ? base_ui_theme->colors[Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] : base_ui_theme->colors[Base_UI_Color_DISCLOSURE_TRIANGLE];
    if (!is_for_finger) {
        f32 triangle_room = base_ui_theme->metrics.disclosure_triangle_room;
        triangle->style.padding[ui_Side_LEFT] = triangle->style.padding[ui_Side_RIGHT] = 0.5f * (triangle_room - triangle_width);
        triangle->size[ui_X].value = triangle_room;
    }
    ui_Box *title = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", box->display_string);
    title->style.font_size = box->style.font_size;
    if (is_for_finger) {
        title->flags |= ui_Flag_WRAP_TEXT;
        title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_move_to_end(triangle);
    }
    ui_set_parent(ui, previous_parent);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}

static Base_UI_List_Row base_ui_list_row(ui_State *ui, Base_UI_List *list, Base_UI_List_Row_Flags flags, i32 parent_row, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Axis axis = list->flags & Base_UI_List_Flag_AXIS_X ? ui_X : ui_Y;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    ui_Box *box = ui_pushv(ui, (ui_Flags)cross_axis | ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);
    va_end(arguments);
    u32 row_index = list->row_count;
    list->row_count += 1;

    ui_Capacity used = ui_capacity_used(ui);
    bool follows_built_row = row_index > list->first_row_to_build;
    if (follows_built_row) {
        ui_Capacity *cost = &list->state->capacity_per_row;
        ui_Capacity *before = &list->capacity_used_before_row;
        cost->keyed_boxes = MAX(cost->keyed_boxes, used.keyed_boxes - before->keyed_boxes);
        cost->unkeyed_boxes = MAX(cost->unkeyed_boxes, used.unkeyed_boxes - before->unkeyed_boxes);
        cost->display_string_bytes = MAX(cost->display_string_bytes, used.display_string_bytes - before->display_string_bytes);
    }
    list->capacity_used_before_row = used;

    Base_UI_List_Selection_Change keyboard_change = list->selection_change_from_keyboard;
    bool selected = !!(flags & Base_UI_List_Row_Flag_SELECTED);
    if (keyboard_change.is_set) {
        bool is_cleared = row_index - keyboard_change.cleared_first_row < keyboard_change.cleared_row_count;
        if (is_cleared) selected = false;
        bool is_in_change = keyboard_change.first_row <= row_index && row_index <= keyboard_change.last_row;
        if (is_in_change) selected = keyboard_change.toggles ? !selected : true;
    }
    if (list->selected_row != 0 && (box->flags & ui_Flag_PRESSED_LEFT)) *list->selected_row = row_index;
    ui_Box *pressed_box = ui->pressed_box;
    bool sibling_row_is_pressed = pressed_box != 0 && pressed_box != box && pressed_box->parent == box->parent;
    sibling_row_is_pressed = sibling_row_is_pressed && !!(pressed_box->flags & ui_Flag_DOUBLE_CLICKABLE);
    bool is_multiple = !!(list->flags & Base_UI_List_Flag_SELECTION_MULTIPLE);
    bool press_selects = list->selected_row != 0 || is_multiple;
    Platform *platform = ui->user_data;
    bool press_toggles = is_multiple && platform->frame.key_down[App_Key_CONTROL];
    bool press_extends = is_multiple && platform->frame.key_down[App_Key_SHIFT] && !press_toggles;
    bool press_clears_this_row = press_selects && sibling_row_is_pressed && !press_toggles && !press_extends;
    bool selected_before_press = selected;
    if (press_clears_this_row) selected = false;
    bool is_pressed = press_selects && pressed_box == box;
    if (is_pressed) selected = press_toggles ? !selected_before_press : true;

    bool is_striped = (list->flags & Base_UI_List_Flag_ROWS_STRIPED) && (row_index & 1);
    u32 top_color = 0;
    u32 bottom_color = 0;
    if (is_striped) top_color = bottom_color = base_ui_theme->colors[Base_UI_Color_LIST_STRIPE];
    bool selection_is_active = list->is_focused && platform->frame.window_is_focused;
    bool selection_is_flat = !!(list->flags & Base_UI_List_Flag_SELECTION_FLAT);
    if (selected) {
        top_color = selection_is_flat ? base_ui_theme->colors[selection_is_active ? Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE : Base_UI_Color_LIST_SELECTION_FLAT] : base_ui_theme->colors[Base_UI_Color_LIST_SELECTION_TOP];
        bottom_color = selection_is_flat ? top_color : base_ui_theme->colors[Base_UI_Color_LIST_SELECTION_BOTTOM];
    }
    bool selection_keeps_black_text = selection_is_flat && !selection_is_active;
    u32 text_color = selected && !selection_keeps_black_text ? base_ui_theme->colors[Base_UI_Color_SELECTION_TEXT] : base_ui_theme->colors[Base_UI_Color_TEXT];

    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.list_row_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.list_row_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.list_row_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.list_row_padding_vertical },
        .child_gap = base_ui_theme->metrics.list_row_gap,
        .bg_color = top_color,
        .fg_color = text_color,
        .text_double_color = selected && !selection_is_flat ? base_ui_theme->colors[Base_UI_Color_EMBOSS_SHADOW] : 0,
    };
    style.child_alignment[axis] = ui_Align_CENTER;
    if (selection_is_flat) style.padding[ui_Side_LEFT] = style.padding[ui_Side_TOP] = style.padding[ui_Side_BOTTOM] = style.child_gap = 0;
    box->style = style;
    box->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    if ((top_color & 0xff) != 0) {
        box->flags |= ui_Flag_DRAW_BACKGROUND;
        box->user_data = base_ui_gradient_user_data(ui_Y, bottom_color);
    }

    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    bool follows_selected_row = selected && selection_is_flat && list->previous_row_is_selected;
    if (follows_selected_row) {
        ui_Box *previous_parent = ui_set_parent(ui, box);
        ui_Box *separator = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        separator->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        f32 scale_rounded = roundf(ui->scale);
        separator->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, scale_rounded) / ui->scale };
        separator->style.bg_color = base_ui_theme->colors[list->is_focused ? Base_UI_Color_LIST_SELECTION_SEPARATOR_ACTIVE : Base_UI_Color_LIST_SELECTION_SEPARATOR];
        ui_set_parent(ui, previous_parent);
    }
    list->previous_row_is_selected = selected;

    f32 row_length = box->rectangle.size[axis];
    Base_UI_List_State *state = list->state;
    state->row_count = row_index + 1;
    if (list->is_virtual && state->recorded_row_count < BASE_UI_MAX_ROWS_IN_VIEW) {
        state->recorded_row_lengths[state->recorded_row_count] = 0;
        state->recorded_row_boxes[state->recorded_row_count] = (u32)(box - ui->boxes);
        state->recorded_row_count += 1;
    }
    bool reveals_row = !list->is_virtual && (i32)row_index == list->row_to_reveal && row_length > 0;
    if (reveals_row) {
        f32 row_start = box->rectangle.position[axis];
        f32 start_in_view = row_start - list->box->rectangle.position[axis];
        f32 view_length = list->box->rectangle.size[axis];
        if (start_in_view < 0) list->box->scroll_offset[axis] += start_in_view;
        f32 end_in_view = start_in_view + row_length;
        if (end_in_view > view_length) list->box->scroll_offset[axis] += end_in_view - view_length;
    }

    bool changes_selection = is_multiple && (box->flags & ui_Flag_PRESSED_LEFT);
    if (changes_selection) list->selection_change = base_ui__list_cursor_moved(state, row_index, press_toggles, press_extends);

    u32 keyboard_row = list->selected_row != 0 ? *list->selected_row : state->cursor_row;
    bool selected_after_press = selected;
    if (row_index == keyboard_row) {
        state->keyboard_row_built = (i32)row_index;
        state->keyboard_row_parent = parent_row;
        state->keyboard_row_flags = (Base_UI_List_Row_Flags)((flags & ~Base_UI_List_Row_Flag_SELECTED) | (selected_after_press ? Base_UI_List_Row_Flag_SELECTED : 0));
    }
    if (selected_after_press && state->first_selected_row_built < 0) state->first_selected_row_built = (i32)row_index;

    box->takes_long_press = !!(list->flags & Base_UI_List_Flag_ROWS_REORDERABLE);
    base_ui__reorder_item(ui, list->box, axis, row_index, list->first_row_to_build, box);
    Base_UI_List_Row row = { .box = box, .toggles_expansion = (i32)row_index == list->row_toggling_expansion };
    return row;
}

static void base_ui__icon_align(ui_Box *item, ui_Box *icon, bool is_stacked) {
    f32 icon_room = item->style.font_size;
    if (is_stacked) {
        static const f32 icon_scale = 1.5f;
        icon_room *= icon_scale;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) icon->size[axis].value *= icon_scale;
    }
    ui_Axis axis = is_stacked ? ui_Y : ui_X;
    f32 space_beside_icon = 0.5f * (icon_room - icon->size[axis].value);
    item->style.padding[ui_side_start(axis)] += space_beside_icon;
    item->style.child_gap += space_beside_icon;
}
static void base_ui__row_labels(ui_State *ui, ui_Box *box, const char *text, Icon_Id icon, const char *second_line, const char *end_text, bool is_selected) {
    box->style.child_gap = base_ui_theme->metrics.list_row_gap;
    if (icon != 0) {
        base_ui__icon_align(box, base_ui__button_icon_box(ui, box, icon), false);
        box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    }
    u32 quiet_color = is_selected ? box->style.fg_color : base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY];
    UI_PARENT(ui, box) {
        ui_Box *lines = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
        lines->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        UI_PARENT(ui, lines) {
            ui_Box *label = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, "%s###", text);
            label->style.font_size = metrics->font_size;
            label->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            bool has_second_line = second_line != 0 && second_line[0] != 0;
            if (has_second_line) {
                ui_Box *second = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, "%s###", second_line);
                second->style.font_size = metrics->small_font_size;
                second->style.fg_color = quiet_color;
                second->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            }
        }
        bool has_end_text = end_text != 0 && end_text[0] != 0;
        if (has_end_text) {
            ui_Box *end = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", end_text);
            end->style.font_size = metrics->small_font_size;
            end->style.fg_color = quiet_color;
        }
    }
}

static bool base_ui__row_is_selected(const ui_Box *box) {
    const u32 *colors = base_ui_theme->colors;
    return box->style.fg_color != colors[Base_UI_Color_TEXT] || box->style.bg_color == colors[Base_UI_Color_LIST_SELECTION_FLAT];
}

static void base_ui_list_row_labels(ui_State *ui, Base_UI_List_Row row, Icon_Id icon, const char *second_line, const char *end_text) {
    ui_Box *box = row.box;
    box->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = metrics->list_row_padding_horizontal;
    box->style.padding[ui_Side_TOP] = box->style.padding[ui_Side_BOTTOM] = metrics->list_row_padding_vertical;
    base_ui__row_labels(ui, box, box->display_string, icon, second_line, end_text, base_ui__row_is_selected(box));
}

enum { BASE_UI__GRID_PADDING = 8, BASE_UI__GRID_GAP = 4, BASE_UI__GRID_CELL_PADDING = 6, BASE_UI__GRID_LABEL_GAP = 4 };

static void base_ui_grid_begin(ui_State *ui, Base_UI_Grid *grid, ui_Axis axis, const char *format, ...) {
    assert(grid->item_count == 0 || grid->items_are_selected != 0);
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    bool was_used_last_frame = grid->frame_id_of_last_use + 1 == ui->frame_id && grid->list.box != 0;
    grid->frame_id_of_last_use = ui->frame_id;
    ui_Box *rows_last_frame = was_used_last_frame ? grid->list.box : 0;

    f32 cell_length = 0;
    {
        f32 frame_size[ui_Axis_COUNT] = {0};
        for (ui_Axis i = 0; i < ui_Axis_COUNT; i += 1) {
            frame_size[i] = ui->window_size[i];
            if (rows_last_frame != 0) frame_size[i] += grid->list.frame->rectangle.size[i] - ui->root->rectangle.size[i];
        }

        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        ui_Style name_style = { .font_size = metrics->font_size };
        ui_Text_Measurement name_size = base_ui_measure_text(ui, "Mg", name_style, 0);
        f32 labels_height = name_size.size[ui_Y];
        if (grid->has_second_line) {
            ui_Style second_line_style = { .font_size = metrics->small_font_size };
            ui_Text_Measurement second_line_size = base_ui_measure_text(ui, "Mg", second_line_style, 0);
            labels_height += second_line_size.size[ui_Y];
        }

        f32 cell_width_min = MAX(grid->cell_width_min, metrics->font_size);
        u32 column_count_before = grid->column_count;
        f32 width_before = grid->width;
        grid->width = frame_size[ui_X];
        bool needs_scroll_bar = false;
        for (u32 attempt = 0; attempt < 2; attempt += 1) {
            if (needs_scroll_bar) grid->width = frame_size[ui_X] - metrics->scroll_bar_thickness;
            grid->column_count = 1;
            grid->cell_width = cell_width_min;
            if (axis == ui_Y) {
                enum { COLUMN_COUNT_MAX = 64 };
                f32 inner_width = grid->width - 2.f * (f32)BASE_UI__GRID_PADDING;
                i32 columns_that_fit = (i32)((inner_width + (f32)BASE_UI__GRID_GAP) / (cell_width_min + (f32)BASE_UI__GRID_GAP));
                grid->column_count = (u32)CLAMP(columns_that_fit, is_for_finger ? 2 : 1, COLUMN_COUNT_MAX);
                grid->cell_width = (inner_width - (f32)((grid->column_count - 1) * BASE_UI__GRID_GAP)) / (f32)grid->column_count;
            }
            f32 picture_height_per_width = grid->picture_height_per_width > 0 ? grid->picture_height_per_width : 1.f;
            f32 picture_width = MAX(grid->cell_width - 2.f * (f32)BASE_UI__GRID_CELL_PADDING, 1.f);
            grid->picture_height = roundf(picture_width * picture_height_per_width);
            grid->cell_height = ceilf(grid->picture_height + (f32)BASE_UI__GRID_LABEL_GAP + labels_height + 2.f * (f32)BASE_UI__GRID_CELL_PADDING);
            u32 rows_needed = (grid->item_count + grid->column_count - 1) / grid->column_count;
            f32 rows_height = (f32)rows_needed * (grid->cell_height + (f32)BASE_UI__GRID_GAP);
            needs_scroll_bar = axis == ui_Y && !is_for_finger && rows_height > frame_size[ui_Y] + 0.5f;
        }
        bool width_changed = fabsf(grid->width - width_before) > 0;
        if (width_changed) ui_request_frame(ui, 0);

        cell_length = (axis == ui_X ? grid->cell_width : grid->cell_height) + (f32)BASE_UI__GRID_GAP;
        bool cells_change = width_changed || axis != grid->axis;
        grid->axis = axis;
        bool rows_change = rows_last_frame != 0 && cells_change;
        if (rows_change) {
            Base_UI_List_State *state = grid->list.state;
            state->first_row = state->first_row * column_count_before / grid->column_count;
            state->average_row_length = cell_length;
            state->recorded_row_count = 0;
        }
    }

    grid->cursor_item = MIN(grid->cursor_item, MAX(grid->item_count, 1) - 1);
    grid->anchor_item = MIN(grid->anchor_item, MAX(grid->item_count, 1) - 1);
    grid->opened_item = BASE_UI_INDEX_NONE;
    grid->selection_changed = false;
    i32 item_to_reveal = BASE_UI_INDEX_NONE;
    if (rows_last_frame != 0 && grid->item_count > 0) {
        enum { PRESSED_LEFT, PRESSED_RIGHT, CLICKED, DOUBLE_CLICKED, PRESS_COUNT };
        const ui_Box *pressed_boxes[PRESS_COUNT] = { ui->pressed_box, ui->right_pressed_box, ui->clicked_box, ui->double_clicked_box };
        i32 pressed_items[PRESS_COUNT] = {0};
        for (u32 i = 0; i < PRESS_COUNT; i += 1) {
            const ui_Box *box = pressed_boxes[i];
            bool is_cell = box != 0 && box->parent != 0 && box->parent->parent == rows_last_frame;
            pressed_items[i] = is_cell ? (i32)(u32)(box->user_data >> 8) : BASE_UI_INDEX_NONE;
            if (pressed_items[i] >= (i32)grid->item_count) pressed_items[i] = BASE_UI_INDEX_NONE;
        }

        i32 item_to_select = BASE_UI_INDEX_NONE;
        bool toggles = false;
        bool extends = false;
        bool control_is_down = frame->key_down[App_Key_CONTROL] || frame->key_down[App_Key_SUPER];
        bool shift_is_down = frame->key_down[App_Key_SHIFT];
        if (is_for_finger) {
            if (grid->selects_with_taps) {
                item_to_select = pressed_items[CLICKED];
                toggles = true;
            } else grid->opened_item = pressed_items[CLICKED];
        } else {
            item_to_select = pressed_items[PRESSED_LEFT];
            toggles = control_is_down;
            extends = shift_is_down && !control_is_down;
            grid->opened_item = pressed_items[DOUBLE_CLICKED];
            bool right_press_selects = pressed_items[PRESSED_RIGHT] >= 0 && !grid->items_are_selected[pressed_items[PRESSED_RIGHT]];
            if (right_press_selects) {
                item_to_select = pressed_items[PRESSED_RIGHT];
                toggles = extends = false;
            }
        }

        bool menu_is_open = base_ui__popup_menu.button != 0 && base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
        bool takes_keys = ui->focused_box == rows_last_frame && !menu_is_open;
        if (takes_keys) {
            i32 last_item = (i32)grid->item_count - 1;
            i32 rows_per_page = MAX((i32)(rows_last_frame->rectangle.size[axis] / cell_length), 1);
            const bool *key_pressed = frame->key_pressed;
            i32 step_down = axis == ui_Y ? (i32)key_pressed[App_Key_DOWN] - (i32)key_pressed[App_Key_UP] : 0;
            i32 row_step = step_down + rows_per_page * ((i32)key_pressed[App_Key_PAGE_DOWN] - (i32)key_pressed[App_Key_PAGE_UP]);
            i32 step = (i32)key_pressed[App_Key_RIGHT] - (i32)key_pressed[App_Key_LEFT];
            i32 cursor = (i32)grid->cursor_item;
            i32 target = cursor + step;
            if (row_step != 0) {
                i32 column_count = (i32)grid->column_count;
                i32 row_last = last_item / column_count;
                i32 row = CLAMP(cursor / column_count + row_step, 0, row_last);
                target = row * column_count + cursor % column_count;
            }
            if (key_pressed[App_Key_HOME]) target = 0;
            if (key_pressed[App_Key_END]) target = last_item;
            bool goes_to_end = key_pressed[App_Key_HOME] || key_pressed[App_Key_END];
            bool cursor_is_moved = step != 0 || row_step != 0 || goes_to_end;
            if (cursor_is_moved) {
                bool cursor_is_shown = grid->items_are_selected[cursor] || shift_is_down || goes_to_end;
                item_to_select = item_to_reveal = cursor_is_shown ? CLAMP(target, 0, last_item) : cursor;
                toggles = false;
                extends = shift_is_down;
            }
            bool selects_all = control_is_down && key_pressed[App_Key_A];
            if (selects_all) {
                memset(grid->items_are_selected, true, grid->item_count * sizeof grid->items_are_selected[0]);
                grid->selection_changed = true;
            }
            if (key_pressed[App_Key_RETURN]) grid->opened_item = cursor;
        }

        bool press_is_beside_cells = !is_for_finger && ui->mouse_clicked[ui_Mouse_Button_LEFT] && ui->box_under_mouse == rows_last_frame;
        bool clears_selection = press_is_beside_cells && !control_is_down && !shift_is_down;
        bool replaces_selection = item_to_select >= 0 && !toggles;
        if (clears_selection || replaces_selection) {
            memset(grid->items_are_selected, false, grid->item_count * sizeof grid->items_are_selected[0]);
            grid->selection_changed = true;
        }
        if (item_to_select >= 0) {
            u32 item = (u32)item_to_select;
            if (extends) {
                u32 first = MIN(grid->anchor_item, item);
                u32 last = MAX(grid->anchor_item, item);
                memset(grid->items_are_selected + first, true, (last - first + 1) * sizeof grid->items_are_selected[0]);
            } else {
                grid->items_are_selected[item] = toggles ? !grid->items_are_selected[item] : true;
                grid->anchor_item = item;
            }
            grid->cursor_item = item;
            grid->selection_changed = true;
        }
    }

    Base_UI_List_Flags list_flags = is_for_finger ? 0 : Base_UI_List_Flag_FOCUS_RING;
    if (axis == ui_X) list_flags |= Base_UI_List_Flag_AXIS_X;
    i32 row_to_reveal = item_to_reveal >= 0 ? item_to_reveal / (i32)grid->column_count : BASE_UI_INDEX_NONE;
    u32 row_count = (grid->item_count + grid->column_count - 1) / grid->column_count;
    grid->list = base_ui_list_begin(ui, list_flags, 0, row_count, row_to_reveal, "%s", key);
    if (axis == ui_X) {
        grid->list.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grid->cell_height + 2.f * (f32)BASE_UI__GRID_PADDING };
        grid->list.frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT };
    }
    grid->first_item_to_build = grid->list.first_row_to_build * grid->column_count;
    u32 rows_covering_window = (u32)ceilf(ui->window_size[axis] / cell_length) + 1;
    u32 end_row = MIN(grid->list.end_row_to_build, grid->list.first_row_to_build + rows_covering_window);
    grid->end_item_to_build = MIN(end_row * grid->column_count, grid->item_count);
    grid->next_item = grid->first_item_to_build;
}

static Base_UI_Grid_Cell base_ui_grid_cell(ui_State *ui, Base_UI_Grid *grid, const char *format, ...) {
    u32 item = grid->next_item;
    grid->next_item += 1;
    bool starts_row = item % grid->column_count == 0;
    if (starts_row) {
        ui_Box *row = base_ui_list_row(ui, &grid->list, 0, BASE_UI_INDEX_NONE, "##grid row %x %u", grid->list.box->key_hash, item / grid->column_count).box;
        row->flags &= ~(ui_Flags)(ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE);
        ui_Axis axis = grid->axis;
        row->style = (ui_Style){ .child_gap = (f32)BASE_UI__GRID_GAP };
        row->style.padding[ui_side_start(axis)] = (f32)BASE_UI__GRID_GAP;
        ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
        row->style.padding[ui_side_start(cross_axis)] = row->style.padding[ui_side_end(cross_axis)] = (f32)BASE_UI__GRID_PADDING;
        f32 cell_length = axis == ui_X ? grid->cell_width : grid->cell_height;
        row->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cell_length + (f32)BASE_UI__GRID_GAP };
        grid->row = row;
    }

    va_list arguments;
    va_start(arguments, format);
    char name[256] = {0};
    (void)small_vsnprintf(name, sizeof name, format, arguments);
    va_end(arguments);
    Base_UI_Grid_Cell cell = {0};
    UI_PARENT(ui, grid->row) cell.box = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_CLIP_TO_PARENT, "%s###grid cell %x %u", name, grid->list.box->key_hash, item);
    bool is_selected = grid->items_are_selected[item];
    Platform *platform = ui->user_data;
    bool is_for_finger = platform->frame.main_pointer_is_finger;
    bool takes_input = grid->list.is_focused || is_for_finger;
    bool selection_is_active = takes_input && platform->frame.window_is_focused;
    const u32 *colors = base_ui_theme->colors;
    cell.box->user_data = (u64)item << 8;
    cell.box->takes_long_press = true;
    cell.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grid->cell_width };
    cell.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grid->cell_height };
    cell.box->style = (ui_Style){
        .padding = { [ui_Side_LEFT] = (f32)BASE_UI__GRID_CELL_PADDING, [ui_Side_TOP] = (f32)BASE_UI__GRID_CELL_PADDING, [ui_Side_RIGHT] = (f32)BASE_UI__GRID_CELL_PADDING, [ui_Side_BOTTOM] = (f32)BASE_UI__GRID_CELL_PADDING },
        .bg_color = colors[selection_is_active ? Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE : Base_UI_Color_LIST_SELECTION_FLAT],
        .border_radius = (f32)BASE_UI__GRID_CELL_PADDING,
    };
    bool shows_selection = !is_for_finger || grid->selects_with_taps;
    bool is_highlighted = is_selected && shows_selection;
    if (is_highlighted) cell.box->flags |= ui_Flag_DRAW_BACKGROUND;

    u32 text_color = is_highlighted && selection_is_active ? colors[Base_UI_Color_SELECTION_TEXT] : colors[Base_UI_Color_TEXT];
    cell.text_color = text_color;
    cell.text_color_secondary = is_highlighted ? text_color : colors[Base_UI_Color_TEXT_SECONDARY];
    UI_PARENT(ui, cell.box) {
        cell.content = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT, 0);
        cell.content->size[ui_X] = cell.content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        cell.content->style.fg_color = text_color;

        bool shows_check_circle = is_for_finger && grid->selects_with_taps;
        if (shows_check_circle) {
            enum { CIRCLE_SIZE = 24, CIRCLE_INSET = 6, CHECK_MARK_SIZE = 14 };
            ui_Style circle_style = {
                .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                .bg_color = is_selected ? colors[Base_UI_Color_LIST_SELECTION_FLAT_ACTIVE] : 0x00000060u,
                .border_color = 0xffffffffu,
                .border_width = 1.5f,
                .border_radius = 0.5f * (f32)CIRCLE_SIZE,
            };
            ui_Box *circle = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, &circle_style, 0);
            circle->size[ui_X] = circle->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)CIRCLE_SIZE };
            circle->float_offset_from_parent_top_left[ui_X] = (f32)(BASE_UI__GRID_CELL_PADDING + CIRCLE_INSET);
            circle->float_offset_from_parent_top_left[ui_Y] = (f32)(BASE_UI__GRID_CELL_PADDING - CIRCLE_INSET - CIRCLE_SIZE) + grid->picture_height;
            if (is_selected) UI_PARENT(ui, circle) base_ui_icon(ui, base_ui_icons.check_mark, 0, (f32)CHECK_MARK_SIZE, (f32)CHECK_MARK_SIZE, false)->style.fg_color = 0xffffffffu;
        }
    }
    return cell;
}

static ui_Box *base_ui_grid_cell_labels(ui_State *ui, Base_UI_Grid *grid, Base_UI_Grid_Cell cell, const char *second_line) {
    ui_Box *picture = 0;
    UI_PARENT(ui, cell.content) {
        picture = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT, 0);
        picture->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        picture->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grid->picture_height };
        picture->style.child_alignment[ui_X] = picture->style.child_alignment[ui_Y] = ui_Align_CENTER;

        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        ui_Style name_style = { .font_size = metrics->font_size, .padding = META(partial) { [ui_Side_TOP] = (f32)BASE_UI__GRID_LABEL_GAP }, .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER }, .fg_color = cell.text_color };
        ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &name_style, "%s###", cell.box->display_string)->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        if (grid->has_second_line) {
            ui_Style second_line_style = name_style;
            second_line_style.font_size = metrics->small_font_size;
            second_line_style.padding[ui_Side_TOP] = 0;
            second_line_style.fg_color = cell.text_color_secondary;
            ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &second_line_style, "%s###", second_line)->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }
    }
    return picture;
}

static ui_Style base_ui__menu_row_style(ui_Axis axis) {
    ui_Style style = {
        .font_size = base_ui_theme->metrics.font_size,
        .child_gap = base_ui_theme->metrics.popup_row_gap,
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
    };
    style.padding[ui_side_start(axis)] = style.padding[ui_side_end(axis)] = base_ui_theme->metrics.popup_row_padding_along;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    style.padding[ui_side_start(cross_axis)] = style.padding[ui_side_end(cross_axis)] = base_ui_theme->metrics.popup_row_padding_across;
    return style;
}

static void base_ui__menu_place_for_finger(ui_State *ui, ui_Box *menu_box, bool chooses_side) {
    enum { DISTANCE_FROM_WINDOW_EDGE = 8, DISTANCE_FROM_ANCHOR = 6, FINGER_RADIUS = 22, ROOM_MIN = 220 };
    const f32 *root_position = ui->root->rectangle.position;
    f32 area_start = root_position[ui_Y] + (f32)DISTANCE_FROM_WINDOW_EDGE;
    f32 area_end = root_position[ui_Y] + ui->window_size[ui_Y] - (f32)DISTANCE_FROM_WINDOW_EDGE;
    f32 height = menu_box->content_size[ui_Y] + ui__padding_on_both_sides(menu_box->style, ui_Y);
    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    f32 room_above = 0;
    f32 room_below = 0;
    for (u32 attempt = 0; attempt < 2; attempt += 1) {
        room_above = menu->anchor.position[ui_Y] - (f32)DISTANCE_FROM_ANCHOR - area_start;
        room_below = area_end - (menu->anchor.position[ui_Y] + menu->anchor.size[ui_Y] + (f32)DISTANCE_FROM_ANCHOR);
        bool anchor_leaves_no_room = MAX(room_above, room_below) < MIN(height, (f32)ROOM_MIN);
        if (anchor_leaves_no_room && chooses_side) {
            menu->anchor.position[ui_Y] = menu->finger_position_at_open[ui_Y] - (f32)FINGER_RADIUS;
            menu->anchor.size[ui_Y] = 2.f * (f32)FINGER_RADIUS;
        }
    }
    if (chooses_side) {
        bool above_is_larger = room_above > room_below;
        bool preferred_side_fits = height <= (menu->prefers_above_anchor ? room_above : room_below);
        menu->is_above_anchor = preferred_side_fits ? menu->prefers_above_anchor : above_is_larger;
    }
    f32 room = MAX(menu->is_above_anchor ? room_above : room_below, 1.f);
    menu_box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .max = room };
    if (height > room + 0.5f) menu_box->flags |= ui_Flag_SCROLL_Y;

    f32 width = menu_box->rectangle.size[ui_X];
    f32 left = menu->button->flags & ui_Flag_FLOATING ? menu->finger_position_at_open[ui_X] - 0.5f * width : menu->anchor.position[ui_X];
    f32 left_min = root_position[ui_X] + (f32)DISTANCE_FROM_WINDOW_EDGE;
    f32 left_max = MAX(root_position[ui_X] + ui->window_size[ui_X] - (f32)DISTANCE_FROM_WINDOW_EDGE - width, left_min);
    left = CLAMP(left, left_min, left_max);
    f32 top_below = menu->anchor.position[ui_Y] + menu->anchor.size[ui_Y] + (f32)DISTANCE_FROM_ANCHOR;
    f32 top_above = menu->anchor.position[ui_Y] - (f32)DISTANCE_FROM_ANCHOR - MIN(height, room);
    f32 top = menu->is_above_anchor ? top_above : top_below;
    menu_box->float_offset_from_parent_top_left[ui_X] = left - root_position[ui_X];
    menu_box->float_offset_from_parent_top_left[ui_Y] = top - root_position[ui_Y];
    menu_box->style.square_corners = 0;
}

static Base_UI_Popup base_ui__popup_beginv(ui_State *ui, u32 *selected_item, u32 item_count, ui_Axis axis, bool is_context_menu, bool opens_without_press, const char *format, va_list arguments) {
    assert(item_count > 0);
    bool is_pull_down = selected_item == 0;
    assert(is_pull_down || *selected_item < item_count);

    ui_Flags button_flags = ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT;
    if (is_context_menu) button_flags = ui_Flag_FLOATING;
    ui_Box box_last_frame = {0};
    ui_Box *parent = ui->current_parent;
    ui_Box *button = ui_pushv(ui, button_flags, &box_last_frame, format, arguments);

    button->takes_long_press = !is_context_menu;
    bool is_held_long = ui->long_pressed_box == button;
    bool button_is_pressed = !!(button->flags & ui_Flag_PRESSED_LEFT) || is_held_long;
    Platform *platform = ui->user_data;
    bool disabled = !!(button->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool clicked = !!(button->flags & ui_Flag_CLICKED);
    button->flags &= ~(ui_Flags)ui_Flag_CLICKED;

    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    bool menu_was_built_last_frame = menu->button == button && menu->frame_id_of_last_draw + 1 == ui->frame_id;
    int draw_order_count = menu_was_built_last_frame || clicked ? ui->draw_order_count : 0;
    bool button_was_shown_last_frame = false;
    for (int i = 0; i < draw_order_count; i += 1) button_was_shown_last_frame = button_was_shown_last_frame || ui->draw_order[i] == button;
    bool menu_has_anchor = button_was_shown_last_frame || menu->drops_from_click_source;
    bool menu_was_shown_last_frame = menu_was_built_last_frame && menu_has_anchor;
    if (menu->button == button && !menu_was_shown_last_frame) menu->button = 0;

    ui_Style button_style = base_ui_theme->push_button_style;
    button_style.padding[ui_Side_LEFT] = base_ui_theme->metrics.popup_button_padding_left;
    button_style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.popup_button_padding_right;
    button_style.child_gap = base_ui_theme->metrics.popup_button_gap;
    button_style.child_alignment[ui_X] = ui_Align_START;

    bool menu_needs_anchor = clicked || menu_was_shown_last_frame;
    bool button_is_hidden = !is_context_menu && !button_was_shown_last_frame && menu_needs_anchor;
    ui_Rectangle button_rectangle = button->rectangle;
    if (button_is_hidden) button_rectangle = clicked ? base_ui__click_source.rectangle : menu->source.rectangle;

    f32 button_content_start[ui_Axis_COUNT] = {0};
    for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) button_content_start[a] = button_rectangle.position[a] + button_style.padding[ui_side_start(a)];

    bool is_open = menu_was_shown_last_frame;
    bool press_opens = !is_context_menu && button_is_pressed;
    bool pressed = opens_without_press || press_opens;
    bool opens_with_mouse = !is_open && !disabled && pressed;
    bool opens_with_keyboard = !is_open && !disabled && clicked && !pressed;
    App_Frame_Info *frame = &platform->frame;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    ui_Style menu_style = {
        .padding = { [ui_Side_LEFT] = 1.f, [ui_Side_TOP] = base_ui_theme->metrics.menu_padding_vertical, [ui_Side_RIGHT] = 1.f, [ui_Side_BOTTOM] = base_ui_theme->metrics.menu_padding_vertical },
        .bg_color = base_ui_theme->colors[Base_UI_Color_MENU],
        .border_color = base_ui_theme->colors[Base_UI_Color_MENU_BORDER],
        .shadow_color = base_ui_theme->colors[Base_UI_Color_MENU_SHADOW],
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.menu_radius,
        .square_corners = is_pull_down && !is_context_menu ? (ui_Corner_Flag_TOP_LEFT | ui_Corner_Flag_TOP_RIGHT) : 0,
        .shadow_offset = { [ui_X] = 0, [ui_Y] = base_ui_theme->metrics.menu_shadow_offset },
        .shadow_blur_radius = base_ui_theme->metrics.menu_shadow_blur,
    };
    ui_Style row_style = base_ui__menu_row_style(axis);
    if (opens_with_mouse || opens_with_keyboard) {
        menu->button = button;
        menu->drops_from_click_source = button_is_hidden;
        menu->frame_id_of_open = ui->frame_id;
        menu->levels[0].highlighted_item = is_pull_down ? BASE_UI_INDEX_NONE : (i32)*selected_item;
        menu->levels[0].highlights_first_selectable = false;
        menu->is_for_finger = !ui->hover_is_supported && axis == ui_Y;
        menu->shows_long_pressed_name = is_context_menu && menu->is_for_finger && menu->frame_id_of_long_pressed_name == ui->frame_id;
        if (menu->is_for_finger) {
            menu->levels[0].highlighted_item = BASE_UI_INDEX_NONE;
            menu->prefers_above_anchor = false;
            menu->is_above_anchor = false;
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu->finger_position_at_open[a] = ui_mouse_position(ui)[a];
            ui_Box *owner = is_context_menu ? ui->right_pressed_box : 0;
            menu->outlines_anchor = owner != 0;
            menu->anchor = (ui_Rectangle){ .position = { menu->finger_position_at_open[ui_X], menu->finger_position_at_open[ui_Y] } };
            if (owner != 0) {
                menu->anchor = ui__rectangle_intersection(owner->rectangle, owner->clip_rectangle);
                menu->anchor_radius = owner->style.border_radius;
            }
        }
        menu->hover_item = BASE_UI_INDEX_NONE;
        menu->is_tracking_opening_press = frame->mouse_down[App_Mouse_Button_LEFT];
        menu->mouse_was_down = frame->mouse_down[App_Mouse_Button_LEFT];
        menu->seconds_on_scroll_arrow = 0;
        menu->seconds_until_next_scroll = 0;
        for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu->previous_mouse_position[a] = ui_mouse_position(ui)[a];
        if (is_context_menu) {
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu->menu_position[a] = ui_mouse_position(ui)[a];
        } else if (is_pull_down) {
            menu->menu_position[axis] = button_rectangle.position[axis] + button_rectangle.size[axis];
            menu->menu_position[cross_axis] = button_rectangle.position[cross_axis];
        } else {
            f32 estimated_row_size = button_rectangle.size[axis] - ui__padding_on_both_sides(button_style, axis) + ui__padding_on_both_sides(row_style, axis);
            menu->menu_position[axis] = button_content_start[axis] - menu_style.padding[ui_side_start(axis)] - (f32)*selected_item * estimated_row_size - row_style.padding[ui_side_start(axis)];
            menu->menu_position[cross_axis] = button_content_start[cross_axis] - menu_style.padding[ui_side_start(cross_axis)] - row_style.padding[ui_side_start(cross_axis)];
        }
        is_open = true;
    }

    u32 chosen_item = 0;
    if (is_open) {
        if (opens_with_mouse || opens_with_keyboard) menu->open_depth = 0;
        u32 open_depth = menu->open_depth;
        u32 level_max = open_depth;
        for (u32 level = 1; level <= level_max; level += 1) {
            bool was_shown = menu->levels[level].frame_id_of_last_draw + 1 == ui->frame_id;
            if (!was_shown && open_depth >= level) open_depth = level - 1;
        }
        for (u32 level = 0; level <= open_depth; level += 1) {
            Base_UI_Menu_Level *rows = &menu->levels[level];
            bool rows_were_built = level == 0 ? menu_was_shown_last_frame : true;
            rows->unselectable_rows = rows_were_built ? rows->unselectable_rows_built : 0;
            rows->submenu_rows = rows_were_built ? rows->submenu_rows_built : 0;
            rows->row_count_of_last_frame = rows_were_built ? rows->rows_built : 0;
            rows->unselectable_rows_built = 0;
            rows->submenu_rows_built = 0;
            rows->rows_built = 0;
        }

        ui_Box *first_row = menu_was_shown_last_frame ? menu->levels[0].menu_box->first_child : 0;
        if (first_row != 0 && menu->shows_long_pressed_name) first_row = first_row->next_sibling;
        bool is_first_frame_after_opening = ui->frame_id == menu->frame_id_of_open + 1;
        bool corrects_position = !is_pull_down && is_first_frame_after_opening && !menu->is_for_finger;
        bool reveals_selected_row = !is_pull_down && is_first_frame_after_opening && menu->is_for_finger;
        i32 row_under_mouse = BASE_UI_INDEX_NONE;
        i32 row_index = 0;
        int row_number = 0;
        for (ui_Box *row = first_row; row != 0 && row_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
            row_number += 1;
            bool contains_mouse = true;
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) {
                f32 m = ui_mouse_position(ui)[a];
                contains_mouse = contains_mouse && row->rectangle.position[a] <= m && m < row->rectangle.position[a] + row->rectangle.size[a];
                if (corrects_position && row_index == (i32)*selected_item) menu->menu_position[a] += button_content_start[a] - (row->rectangle.position[a] + row_style.padding[ui_side_start(a)]);
            }
            if (contains_mouse) row_under_mouse = row_index;
            if (reveals_selected_row && row_index == (i32)*selected_item) {
                ui_Box *menu_box = menu->levels[0].menu_box;
                menu_box->scroll_offset[ui_Y] = row->rectangle.position[ui_Y] - menu_box->rectangle.position[ui_Y] - 0.5f * menu_box->rectangle.size[ui_Y];
            }
            row_index += 1;
        }
        assert(row_number < UI_MAX_BOX_SLOTS);

        f32 window_start = ui->root->rectangle.position[axis];
        f32 window_end = window_start + ui->window_size[axis];
        f32 menu_size = menu_was_shown_last_frame ? menu->levels[0].menu_box->rectangle.size[axis] : 0;
        f32 menu_cross_size = menu_was_shown_last_frame ? menu->levels[0].menu_box->rectangle.size[cross_axis] : 0;
        if (menu_was_shown_last_frame) {
            f32 window_cross_start = ui->root->rectangle.position[cross_axis];
            f32 window_cross_end = window_cross_start + ui->window_size[cross_axis];
            menu->menu_position[cross_axis] = MAX(MIN(menu->menu_position[cross_axis], window_cross_end - menu_cross_size), window_cross_start);
        }
        f32 position_above_button = button_rectangle.position[axis] - menu_size;
        bool overflows_below = button_rectangle.position[axis] + button_rectangle.size[axis] + menu_size > window_end;
        bool opens_above_button = is_pull_down && !is_context_menu && overflows_below && position_above_button >= window_start;
        if (opens_above_button) menu->menu_position[axis] = position_above_button;
        f32 average_item_size = (menu_size - ui__padding_on_both_sides(menu_style, axis)) / (f32)item_count;
        f32 mouse = ui_mouse_position(ui)[axis];
        f32 mouse_cross = ui_mouse_position(ui)[cross_axis];
        bool mouse_is_across_menu = menu->menu_position[cross_axis] <= mouse_cross && mouse_cross < menu->menu_position[cross_axis] + menu_cross_size;
        bool has_scroll_arrow[2] = {
            menu_was_shown_last_frame && !menu->is_for_finger && menu->menu_position[axis] < window_start,
            menu_was_shown_last_frame && !menu->is_for_finger && menu->menu_position[axis] + menu_size > window_end,
        };
        f32 first_row_start = menu->menu_position[axis] + menu_style.padding[ui_side_start(axis)];
        f32 scroll_arrow_size = MAX(average_item_size, 1.f);
        f32 rows_before_top_arrow_end = (window_start + scroll_arrow_size - first_row_start) / scroll_arrow_size;
        f32 top_scroll_area_end = first_row_start + ceilf(rows_before_top_arrow_end) * scroll_arrow_size;
        f32 rows_before_bottom_arrow_start = (window_end - scroll_arrow_size - first_row_start) / scroll_arrow_size;
        f32 bottom_scroll_area_start = first_row_start + floorf(rows_before_bottom_arrow_start) * scroll_arrow_size;
        bool mouse_is_on_scroll_arrow[2] = {
            has_scroll_arrow[0] && mouse_is_across_menu && mouse < top_scroll_area_end,
            has_scroll_arrow[1] && mouse_is_across_menu && mouse >= bottom_scroll_area_start,
        };
        bool mouse_is_on_a_scroll_arrow = mouse_is_on_scroll_arrow[0] || mouse_is_on_scroll_arrow[1];

        if (mouse_is_on_a_scroll_arrow) {
            menu->seconds_on_scroll_arrow += frame->seconds_since_last_frame;
            menu->seconds_until_next_scroll -= frame->seconds_since_last_frame;
            if (menu->seconds_until_next_scroll <= 0) {
                f32 seconds_per_row = MAX(0.02f, 0.08f / (1 + menu->seconds_on_scroll_arrow));
                menu->seconds_until_next_scroll += seconds_per_row;
                if (mouse_is_on_scroll_arrow[0]) menu->menu_position[axis] = MIN(menu->menu_position[axis] + scroll_arrow_size, window_start);
                else menu->menu_position[axis] = MAX(menu->menu_position[axis] - scroll_arrow_size, window_end - menu_size);
            }
            ui_request_frame(ui, (f64)menu->seconds_until_next_scroll);
        } else {
            menu->seconds_on_scroll_arrow = 0;
            menu->seconds_until_next_scroll = 0;
        }

        i32 row_under_mouse_at_level[BASE_UI_MAX_MENU_DEPTH + 1] = {0};
        for (u32 level = 0; level <= BASE_UI_MAX_MENU_DEPTH; level += 1) row_under_mouse_at_level[level] = BASE_UI_INDEX_NONE;
        bool mouse_is_inside_window = window_start <= mouse && mouse < window_end;
        row_under_mouse_at_level[0] = (!mouse_is_on_a_scroll_arrow && mouse_is_inside_window) ? row_under_mouse : BASE_UI_INDEX_NONE;
        i32 mouse_level = BASE_UI_INDEX_NONE;
        bool mouse_is_in_root_menu = menu_was_shown_last_frame && base_ui__box_contains_point(menu->levels[0].menu_box, ui_mouse_position(ui));
        if (mouse_is_in_root_menu || mouse_is_on_a_scroll_arrow) mouse_level = 0;
        for (u32 level = 1; level <= open_depth; level += 1) {
            ui_Box *submenu_box = menu->levels[level].menu_box;
            if (base_ui__box_contains_point(submenu_box, ui_mouse_position(ui))) {
                mouse_level = (i32)level;
                i32 index = menu->is_for_finger ? -1 : 0;
                int submenu_row_number = 0;
                for (ui_Box *row = submenu_box->first_child; row != 0 && submenu_row_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
                    submenu_row_number += 1;
                    if (base_ui__box_contains_point(row, ui_mouse_position(ui))) row_under_mouse_at_level[level] = index;
                    index += 1;
                }
                assert(submenu_row_number < UI_MAX_BOX_SLOTS);
            }
        }
        bool mouse_is_outside_menu_for_finger = menu->is_for_finger && mouse_level != (i32)open_depth;
        if (mouse_is_outside_menu_for_finger) mouse_level = BASE_UI_INDEX_NONE;
        if (menu->is_for_finger && !mouse_is_in_root_menu) row_under_mouse_at_level[0] = BASE_UI_INDEX_NONE;
        bool title_is_under_finger = menu->is_for_finger && mouse_level > 0 && base_ui__box_contains_point(menu->levels[mouse_level].menu_box->first_child, ui_mouse_position(ui));
        i32 selectable_row_under_mouse = BASE_UI_INDEX_NONE;
        bool row_under_mouse_opens_submenu = false;
        if (mouse_level >= 0) {
            Base_UI_Menu_Level *rows = &menu->levels[mouse_level];
            i32 row = row_under_mouse_at_level[mouse_level];
            bool is_unselectable = base_ui__row_mask_contains(rows->unselectable_rows, row);
            selectable_row_under_mouse = is_unselectable ? BASE_UI_INDEX_NONE : row;
            row_under_mouse_opens_submenu = base_ui__row_mask_contains(rows->submenu_rows, selectable_row_under_mouse);
        }

        bool mouse_moved = fabsf(ui_mouse_position(ui)[ui_X] - menu->previous_mouse_position[ui_X]) > 0 || fabsf(ui_mouse_position(ui)[ui_Y] - menu->previous_mouse_position[ui_Y]) > 0;
        bool mouse_is_above_a_parent_of_open_submenu = mouse_level >= 0 && mouse_level < (i32)open_depth;
        u32 open_submenu_parent_item = mouse_is_above_a_parent_of_open_submenu ? menu->levels[mouse_level + 1].parent_item : 0;
        bool mouse_is_on_open_submenu_row = mouse_is_above_a_parent_of_open_submenu && row_under_mouse_at_level[mouse_level] == (i32)open_submenu_parent_item;
        if (mouse_is_on_open_submenu_row) {
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu->safe_triangle_anchor[a] = ui_mouse_position(ui)[a];
            menu->safe_triangle_level = mouse_level;
            menu->safe_triangle_parent_item = open_submenu_parent_item;
        }
        bool anchor_belongs_to_open_submenu = mouse_is_above_a_parent_of_open_submenu;
        anchor_belongs_to_open_submenu = anchor_belongs_to_open_submenu && (menu->safe_triangle_level == mouse_level);
        anchor_belongs_to_open_submenu = anchor_belongs_to_open_submenu && (menu->safe_triangle_parent_item == open_submenu_parent_item);
        bool heads_to_open_submenu = false;
        if (mouse_moved && anchor_belongs_to_open_submenu && !mouse_is_on_open_submenu_row) {
            ui_Box *child_box = menu->levels[mouse_level + 1].menu_box;
            f32 child_left = child_box->rectangle.position[ui_X];
            f32 child_right = child_left + child_box->rectangle.size[ui_X];
            bool child_is_to_the_right = child_left >= menu->safe_triangle_anchor[ui_X];
            f32 edge_x = child_is_to_the_right ? child_left : child_right;
            f32 bx = edge_x;
            f32 by = child_box->rectangle.position[ui_Y];
            f32 cy = by + child_box->rectangle.size[ui_Y];
            f32 ax = menu->safe_triangle_anchor[ui_X];
            f32 ay = menu->safe_triangle_anchor[ui_Y];
            f32 px = ui_mouse_position(ui)[ui_X], py = ui_mouse_position(ui)[ui_Y];
            f32 side_ab = (px - bx) * (ay - by) - (ax - bx) * (py - by);
            f32 cx = edge_x;
            f32 side_bc = (px - cx) * (by - cy) - (bx - cx) * (py - cy);
            f32 side_ca = (px - ax) * (cy - ay) - (cx - ax) * (py - ay);
            bool has_negative = side_ab < 0 || side_bc < 0 || side_ca < 0;
            bool has_positive = side_ab > 0 || side_bc > 0 || side_ca > 0;
            heads_to_open_submenu = !(has_negative && has_positive);
        }
        menu->seconds_since_mouse_moved = mouse_moved ? 0 : menu->seconds_since_mouse_moved + frame->seconds_since_last_frame;
        static const f32 base_ui__submenu_seconds_resting_before_leaving = 0.3f;
        bool mouse_has_rested = menu->seconds_since_mouse_moved >= base_ui__submenu_seconds_resting_before_leaving;
        bool may_rest_on_another_row = mouse_is_above_a_parent_of_open_submenu && !mouse_is_on_open_submenu_row;
        if (may_rest_on_another_row && !mouse_has_rested) ui_request_frame(ui, (f64)(base_ui__submenu_seconds_resting_before_leaving - menu->seconds_since_mouse_moved));
        bool rests_on_another_row = may_rest_on_another_row && mouse_has_rested;
        bool mouse_highlights = mouse_moved && !heads_to_open_submenu;
        bool finger_lands = menu->is_for_finger && frame->mouse_clicked[App_Mouse_Button_LEFT];
        bool updates_highlight = mouse_highlights || rests_on_another_row || finger_lands;
        if (updates_highlight) {
            if (mouse_level >= 0) {
                Base_UI_Menu_Level *rows = &menu->levels[mouse_level];
                rows->highlighted_item = selectable_row_under_mouse;
                rows->highlights_first_selectable = false;
                bool had_child_open = mouse_level < (i32)open_depth;
                bool keeps_child_open = had_child_open && rows->highlighted_item == (i32)menu->levels[mouse_level + 1].parent_item;
                if (had_child_open && !keeps_child_open) open_depth = (u32)mouse_level;
                bool replaces_child_with_sibling = had_child_open && !keeps_child_open && row_under_mouse_opens_submenu;
                if (replaces_child_with_sibling) {
                    menu->submenu_request_level = mouse_level;
                    menu->submenu_request_item = selectable_row_under_mouse;
                    menu->submenu_request_is_from_keyboard = false;
                    menu->frame_id_of_submenu_request = ui->frame_id;
                }
            }
            bool mouse_is_outside_deepest_level = mouse_level < (i32)open_depth;
            if (mouse_is_outside_deepest_level) menu->levels[open_depth].highlighted_item = BASE_UI_INDEX_NONE;
        }
        for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu->previous_mouse_position[a] = ui_mouse_position(ui)[a];

        bool mouse_level_has_open_child = mouse_level < (i32)open_depth;
        bool hovered_row_is_parent_of_open_child = mouse_level_has_open_child && menu->levels[mouse_level + 1].parent_item == (u32)selectable_row_under_mouse;
        bool hovered_submenu_row_is_closed = row_under_mouse_opens_submenu && !hovered_row_is_parent_of_open_child;
        bool hovers_closed_submenu_row = hovered_submenu_row_is_closed && !menu->is_for_finger && menu->levels[mouse_level].highlighted_item == selectable_row_under_mouse;
        if (hovers_closed_submenu_row) {
            bool hover_is_new = menu->hover_level != mouse_level || menu->hover_item != selectable_row_under_mouse;
            if (hover_is_new) {
                menu->hover_level = mouse_level;
                menu->hover_item = selectable_row_under_mouse;
                menu->hover_seconds = 0;
            }
            menu->hover_seconds += frame->seconds_since_last_frame;
            static const f32 base_ui__submenu_seconds_hovering_before_opening = 0.12f;
            if (menu->hover_seconds < base_ui__submenu_seconds_hovering_before_opening) ui_request_frame(ui, (f64)(base_ui__submenu_seconds_hovering_before_opening - menu->hover_seconds));
            if (menu->hover_seconds >= base_ui__submenu_seconds_hovering_before_opening) {
                menu->submenu_request_level = mouse_level;
                menu->submenu_request_item = selectable_row_under_mouse;
                menu->submenu_request_is_from_keyboard = false;
                menu->frame_id_of_submenu_request = ui->frame_id;
            }
        } else menu->hover_item = BASE_UI_INDEX_NONE;

        Base_UI_Menu_Level *deepest = &menu->levels[open_depth];
        App_Key key_to_previous = axis == ui_Y ? App_Key_UP : App_Key_LEFT;
        App_Key key_to_next = axis == ui_Y ? App_Key_DOWN : App_Key_RIGHT;
        i32 highlight_step = (i32)frame->key_pressed[key_to_next] - (i32)frame->key_pressed[key_to_previous];
        if (highlight_step != 0) {
            u32 deepest_row_count = open_depth == 0 ? item_count : deepest->row_count_of_last_frame;
            i32 end_item_in_step_direction = highlight_step > 0 ? 0 : (i32)deepest_row_count - 1;
            i32 first_highlight = (is_pull_down || open_depth > 0) ? end_item_in_step_direction : (i32)*selected_item;
            i32 candidate = deepest->highlighted_item < 0 ? first_highlight : deepest->highlighted_item + highlight_step;
            for (u32 i = 0; i < deepest_row_count && candidate < (i32)deepest_row_count && base_ui__row_mask_contains(deepest->unselectable_rows, candidate); i += 1) candidate += highlight_step;
            bool candidate_exists = 0 <= candidate && candidate < (i32)deepest_row_count;
            if (candidate_exists) deepest->highlighted_item = candidate;
        }
        bool confirm_key_is_pressed = frame->key_pressed[App_Key_RETURN] || frame->key_pressed[' '];
        bool open_submenu_key_is_pressed = confirm_key_is_pressed;
        bool is_vertical_menu = axis == ui_Y;
        bool right_key_opens_submenu = is_vertical_menu && frame->key_pressed[App_Key_RIGHT];
        open_submenu_key_is_pressed = open_submenu_key_is_pressed || right_key_opens_submenu;
        i32 highlighted = deepest->highlighted_item;
        bool highlighted_opens_submenu = base_ui__row_mask_contains(deepest->submenu_rows, highlighted);
        bool keyboard_opens_submenu = highlighted_opens_submenu && open_submenu_key_is_pressed;
        if (keyboard_opens_submenu) {
            menu->submenu_request_level = (i32)open_depth;
            menu->submenu_request_item = highlighted;
            menu->submenu_request_is_from_keyboard = true;
            menu->frame_id_of_submenu_request = ui->frame_id;
        }
        bool keyboard_closes_submenu = is_vertical_menu && open_depth > 0 && frame->key_pressed[App_Key_LEFT];
        if (keyboard_closes_submenu) open_depth -= 1;

        i32 item_to_select = BASE_UI_INDEX_NONE;
        i32 level_to_select = 0;
        bool should_close = false;
        bool keyboard_chooses = confirm_key_is_pressed && !opens_with_keyboard && !highlighted_opens_submenu;
        if (keyboard_chooses) {
            item_to_select = highlighted;
            level_to_select = (i32)open_depth;
            should_close = true;
        }
        if (frame->key_pressed[App_Key_ESCAPE]) should_close = true;

        bool mouse_is_down = frame->mouse_down[App_Mouse_Button_LEFT];
        bool mouse_went_up = menu->mouse_was_down && !mouse_is_down;
        bool mouse_went_down = frame->mouse_clicked[App_Mouse_Button_LEFT] && !opens_with_mouse;
        menu->mouse_was_down = mouse_is_down;
        bool mouse_requests_submenu = false;
        if (mouse_went_down) {
            bool press_is_on_root_level_outside_menu_box = mouse_level == 0 && row_under_mouse < 0;
            press_is_on_root_level_outside_menu_box = press_is_on_root_level_outside_menu_box && !mouse_is_on_a_scroll_arrow;
            press_is_on_root_level_outside_menu_box = press_is_on_root_level_outside_menu_box && !mouse_is_in_root_menu;
            bool press_is_outside_menus = mouse_level < 0 || press_is_on_root_level_outside_menu_box;
            if (press_is_outside_menus) should_close = true;
            mouse_requests_submenu = row_under_mouse_opens_submenu && !menu->is_for_finger;
            menu->is_tracking_opening_press = mouse_requests_submenu;
        }
        if (mouse_went_up) {
            f32 drag_threshold = menu->is_for_finger ? (f32)UI_FINGER_MOVES_AFTER : 3.f;
            bool moved_since_press = false;
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) moved_since_press = moved_since_press || fabsf(ui_mouse_position(ui)[a] - ui->mouse_position_at_press[a]) > drag_threshold;
            bool later_press_selects = !menu->is_tracking_opening_press && selectable_row_under_mouse >= 0;
            bool release_acts = moved_since_press || later_press_selects;
            if (menu->is_for_finger) {
                bool finger_acts = moved_since_press || !menu->is_tracking_opening_press;
                finger_acts = finger_acts && !ui->finger_scrolled_since_landing;
                release_acts = finger_acts && selectable_row_under_mouse >= 0;
                deepest->highlighted_item = BASE_UI_INDEX_NONE;
                bool goes_back = finger_acts && title_is_under_finger;
                if (goes_back) {
                    open_depth -= 1;
                    menu->levels[open_depth].highlighted_item = BASE_UI_INDEX_NONE;
                }
            }
            if (release_acts && row_under_mouse_opens_submenu) mouse_requests_submenu = true;
            if (release_acts && !row_under_mouse_opens_submenu) {
                item_to_select = selectable_row_under_mouse;
                level_to_select = mouse_level;
                should_close = true;
            }
            menu->is_tracking_opening_press = false;
        }
        if (mouse_requests_submenu) {
            menu->submenu_request_level = mouse_level;
            menu->submenu_request_item = selectable_row_under_mouse;
            menu->submenu_request_is_from_keyboard = false;
            menu->frame_id_of_submenu_request = ui->frame_id;
        }

        if (ui->finger_scrolls && menu->is_for_finger) deepest->highlighted_item = BASE_UI_INDEX_NONE;
        menu->finger_presses_title = title_is_under_finger && mouse_is_down && !ui->finger_scrolls;
        bool finger_slides = menu->is_for_finger && mouse_is_down && menu->is_tracking_opening_press;
        ui_Box *box_under_slide = finger_slides ? menu->levels[open_depth].menu_box : 0;
        f32 slide_distance = fabsf(ui_mouse_position(ui)[ui_Y] - menu->finger_position_at_open[ui_Y]);
        bool slide_may_scroll = box_under_slide != 0 && !opens_with_mouse && slide_distance > (f32)UI_FINGER_MOVES_AFTER;
        if (slide_may_scroll) {
            enum { EDGE = 32 };
            f32 box_start = box_under_slide->rectangle.position[ui_Y];
            f32 box_end = box_start + box_under_slide->rectangle.size[ui_Y];
            f32 finger = ui_mouse_position(ui)[ui_Y];
            f32 depth_before = CLAMP(box_start + (f32)EDGE - finger, 0, (f32)EDGE);
            f32 depth_after = CLAMP(finger - (box_end - (f32)EDGE), 0, (f32)EDGE);
            static const f32 speed_per_point = 12.f;
            f32 scroll = (depth_after - depth_before) * speed_per_point * frame->seconds_since_last_frame;
            bool slide_scrolls = (box_under_slide->flags & ui_Flag_SCROLL_Y) && fabsf(scroll) > 0;
            if (slide_scrolls) {
                box_under_slide->scroll_offset[ui_Y] += scroll;
                ui_request_frame(ui, 0);
            }
        }

        bool selects_in_submenu = item_to_select >= 0 && level_to_select > 0;
        if (selects_in_submenu) {
            u64 chain_id = (u64)button->key_hash;
            for (i32 level = 1; level <= level_to_select; level += 1) chain_id = chain_id * 31 + menu->levels[level].parent_item + 1;
            menu->chosen_chain_id = chain_id;
            menu->chosen_item_in_level = (u32)item_to_select;
            menu->frame_id_of_choice = ui->frame_id;
        }
        bool selects_in_root = item_to_select >= 0 && level_to_select == 0;
        if (selects_in_root) {
            chosen_item = (u32)item_to_select;
            bool changes_value = is_pull_down || chosen_item != *selected_item;
            if (changes_value) button->flags |= ui_Flag_CLICKED;
            if (!is_pull_down) *selected_item = chosen_item;
        }
        if (should_close) {
            menu->button = 0;
            open_depth = 0;
            is_open = false;
            if (!menu->drops_from_click_source) base_ui__click_source_set(ui, button);
        }
        menu->open_depth = open_depth;

        if (is_open) {
            menu->frame_id_of_last_draw = ui->frame_id;
            if (opens_with_mouse || opens_with_keyboard) {
                if (!menu->drops_from_click_source) base_ui__click_source_set(ui, button);
                ui_Box *owner = is_context_menu ? ui->right_pressed_box : 0;
                bool grows_from_owner = owner != 0 && menu->is_for_finger;
                if (grows_from_owner) base_ui__click_source_set(ui, owner);
                bool grows_from_point = is_context_menu && !grows_from_owner;
                if (grows_from_point) {
                    base_ui__click_source.box = 0;
                    base_ui__click_source.rectangle = (ui_Rectangle){ .position = { ui_mouse_position(ui)[ui_X], ui_mouse_position(ui)[ui_Y] } };
                }
                menu->source = base_ui__click_source;
            }
            f32 root_position[ui_Axis_COUNT] = { ui->root->rectangle.position[ui_X], ui->root->rectangle.position[ui_Y] };
            ui_set_parent(ui, ui->root);

            ui_Box *input_blocker = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DISABLED_BUT_SWALLOWS_INPUT, 0);
            input_blocker->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_X] };
            input_blocker->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_Y] };

            bool outlines_owner = is_context_menu && menu->is_for_finger && menu->outlines_anchor;
            if (outlines_owner) {
                ui_Style outline_style = { .border_color = base_ui_theme->colors[Base_UI_Color_FOCUS_RING], .border_width = base_ui_theme->metrics.focus_ring_width, .border_radius = menu->anchor_radius };
                ui_Box *outline = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BORDER | ui_Flag_IGNORES_MOUSE, &outline_style, 0);
                for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) {
                    outline->float_offset_from_parent_top_left[a] = menu->anchor.position[a] - root_position[a];
                    outline->size[a] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = menu->anchor.size[a] };
                }
            }

            ui_Box *menu_box = ui_push_styled(ui, (ui_Flags)axis | ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW, &menu_style, "##base ui pop-up menu");
            menu_box->user_data = (u64)Base_UI_Material_Part_MENU << 48;
            if (is_pull_down && axis == ui_Y) menu_box->flags |= ui_Flag_KEEP_INSIDE_ROOT_X_WHEN_FLOATING;
            for (ui_Axis a = 0; a < ui_Axis_COUNT; a += 1) menu_box->float_offset_from_parent_top_left[a] = menu->menu_position[a] - root_position[a];
            bool opens_this_frame = ui->frame_id == menu->frame_id_of_open;
            if (opens_above_button) menu_box->style.square_corners = ui_Corner_Flag_BOTTOM_LEFT | ui_Corner_Flag_BOTTOM_RIGHT;
            f32 window_middle = window_start + 0.5f * ui->window_size[axis];
            bool may_open_above = !is_context_menu && button_rectangle.position[axis] > window_middle;
            bool position_is_known_when_opening = is_pull_down && !may_open_above;
            if (opens_this_frame && !position_is_known_when_opening) menu_box->style.transparency = 1.f;
            f32 button_cross_end = button_rectangle.position[cross_axis] + button_rectangle.size[cross_axis];
            f32 min_cross_size = is_context_menu ? 0 : MAX(button_cross_end - menu->menu_position[cross_axis], 0);
            menu_box->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = min_cross_size };
            menu->levels[0].menu_box = menu_box;
            if (menu->is_for_finger) {
                if (!is_context_menu) menu->anchor = button_rectangle;
                base_ui__menu_place_for_finger(ui, menu_box, true);
                bool is_hidden = opens_this_frame || open_depth > 0;
                menu_box->style.transparency = is_hidden ? 1.f : 0;
            }
            if (!is_context_menu) menu->source.rectangle = button_rectangle;
            base_ui__panel_add(menu_box, menu_box, menu->source, Base_UI_Panel_Kind_MENU);
            if (menu->shows_long_pressed_name) {
                const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
                ui_Style name_style = {
                    .font_size = metrics->small_font_size,
                    .padding = { [ui_Side_LEFT] = metrics->menu_row_padding_left + metrics->menu_check_column_width, [ui_Side_TOP] = metrics->menu_row_padding_vertical, [ui_Side_RIGHT] = metrics->menu_row_padding_right, [ui_Side_BOTTOM] = metrics->menu_row_padding_vertical },
                    .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY],
                };
                UI_PARENT(ui, menu_box) (void)ui_push_styled(ui, ui_Flag_DRAW_TEXT, &name_style, "%s###base ui menu name", menu->long_pressed_name);
            }

            f32 scroll_arrow_start[2] = { window_start, window_end - scroll_arrow_size };
            f32 scroll_arrow_turns[2][ui_Axis_COUNT] = { { -0.25f, 0 }, { 0.25f, 0.5f } };
            f32 scroll_arrow_length = base_ui_theme->metrics.menu_scroll_arrow_length;
            f32 scroll_arrow_breadth = base_ui_theme->metrics.menu_scroll_arrow_breadth;
            f32 scale_rounded = roundf(ui->scale);
            f32 hairline = MAX(1.f, scale_rounded) / ui->scale;
            for (int end = 0; end < 2; end += 1) {
                if (has_scroll_arrow[end]) {
                    ui_Style arrow_row_style = {
                        .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                        .bg_color = base_ui_theme->colors[Base_UI_Color_COLUMN_HEADERS_TOP],
                        .fg_color = row_style.fg_color,
                        .border_color = menu_style.border_color,
                        .border_width = menu_style.border_width,
                    };
                    ui_Box *arrow_row = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER, &arrow_row_style, 0);
                    arrow_row->user_data = base_ui_gradient_user_data(axis, base_ui_theme->colors[Base_UI_Color_COLUMN_HEADERS_BOTTOM]);
                    arrow_row->float_offset_from_parent_top_left[axis] = scroll_arrow_start[end] - root_position[axis];
                    arrow_row->float_offset_from_parent_top_left[cross_axis] = menu->menu_position[cross_axis] - root_position[cross_axis];
                    arrow_row->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = scroll_arrow_size };
                    arrow_row->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = menu_cross_size };
                    UI_PARENT(ui, arrow_row) {
                        ui_Box *separator = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
                        separator->style.bg_color = base_ui_theme->colors[Base_UI_Color_MENU_SEPARATOR];
                        separator->float_offset_from_parent_top_left[axis] = end == 0 ? scroll_arrow_size - hairline : 0;
                        separator->float_offset_from_parent_top_left[cross_axis] = menu_style.border_width;
                        separator->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = hairline };
                        separator->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = menu_cross_size - 2.f * menu_style.border_width };

                        f32 arrow_size[ui_Axis_COUNT] = {0};
                        arrow_size[axis] = scroll_arrow_length;
                        arrow_size[cross_axis] = scroll_arrow_breadth;
                        base_ui_icon(ui, base_ui_icons.triangle, scroll_arrow_turns[end][axis], arrow_size[ui_X], arrow_size[ui_Y], false)->style.fg_color = arrow_row->style.fg_color;
                    }
                }
            }
            ui_set_parent(ui, parent);
        }
    }

    if (is_open) button->flags |= ui_Flag_HELD_OVER;
    if (!is_context_menu) {
        button->style = button_style;
        base_ui__push_button_colors_set(button, Base_UI_Push_Button_Look_PLAIN, !!(button->flags & ui_Flag_HELD_OVER));
        button->user_data = (u64)Base_UI_Draw_POPUP_BUTTON | ((u64)is_pull_down << 8) | ((u64)Base_UI_Material_Part_PLAIN << 48);
    }

    base_ui__look_fade_if_changed(ui, button, &box_last_frame);
    Base_UI_Popup popup = {
        .button = button,
        .item = is_pull_down ? 0 : *selected_item,
        .chosen_item = chosen_item,
        .item_count = is_open ? item_count : 0,
        .axis = axis,
        .item_to_check = is_pull_down || !menu->is_for_finger ? BASE_UI_INDEX_NONE : (i32)*selected_item,
        .next_row = is_context_menu ? 0 : -1,
        .parent_after_rows = parent,
    };
    return popup;
}

static void base_ui_combo_box_begin(ui_State *ui, Base_UI_Combo_Box *combo_box, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Base_UI_Text_Field *field = &combo_box->field;
    field->buffer[field->count] = 0;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const u32 *colors = base_ui_theme->colors;
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    bool list_was_shown = combo_box->list_is_shown;
    bool list_is_pressed = list_was_shown && ui->pressed_box != 0 && base_ui__box_is_inside(ui->pressed_box, combo_box->list_frame);
    field->press_keeps_focus = list_is_pressed;

    Base_UI_Text_Field_Result result = {0};
    ui_Box *popover_content = 0;
    bool arrow_is_pressed = false;
    if (is_for_finger) {
        ui_Style text_style = { .font_size = metrics->font_size, .fg_color = colors[Base_UI_Color_TEXT] };
        ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", text_style, 0);
        f32 padding_vertical = metrics->text_field_padding_vertical;
        f32 padding_horizontal = metrics->text_field_padding_horizontal;
        ui_Style box_style = {
            .child_gap = metrics->toolbar_gap,
            .padding = { [ui_Side_LEFT] = 1.f + padding_horizontal, [ui_Side_TOP] = 1.f + padding_vertical, [ui_Side_RIGHT] = 1.f + padding_horizontal, [ui_Side_BOTTOM] = 1.f + padding_vertical },
            .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
            .bg_color = colors[Base_UI_Color_COMBO_BOX_FIELD],
            .fg_color = text_style.fg_color,
            .border_color = colors[Base_UI_Color_CONTROL_BORDER],
            .border_width = 1.f,
        };
        ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_style, "%s", key);
        box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        box->baseline_from_top = box_style.padding[ui_Side_TOP] + line.ascent;
        combo_box->box = box;
        UI_PARENT(ui, box) {
            bool shows_placeholder = field->count == 0 && field->placeholder != 0;
            if (shows_placeholder) text_style.fg_color = colors[Base_UI_Color_TEXT_DISABLED];
            ui_Box *text = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &text_style, "%s###", shows_placeholder ? field->placeholder : field->buffer);
            text->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            text->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line.size[ui_Y] };
            f32 arrow_size = metrics->menu_submenu_arrow_size;
            base_ui_icon(ui, base_ui_icons.triangle, 0.5f, arrow_size, arrow_size, false)->style.fg_color = colors[Base_UI_Color_TEXT_SECONDARY];
        }

        enum { PANEL_WIDTH = 480, PANEL_HEIGHT_BESIDE_FIELD = 400 };
        Base_UI_Popover popover = base_ui_popover(ui, box, &combo_box->is_open, (f32)PANEL_WIDTH, combo_box->title);
        if (popover.is_shown) {
            popover.frame->size[ui_Y] = popover.is_at_window_bottom ? (ui_Size){ .kind = ui_Size_Kind_GROW } : (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)PANEL_HEIGHT_BESIDE_FIELD };
            popover_content = popover.content;
            popover_content->flags &= ~(ui_Flags)ui_Flag_SCROLL_Y;
            field->flags &= (Base_UI_Text_Field_Flags)~Base_UI_Text_Field_Flag_COMBO_BOX;
            if (!list_was_shown) field->takes_focus = true;
            UI_PARENT(ui, popover_content) result = base_ui_text_field(ui, field, "##combo box panel field %x", box->key_hash);
        }
    } else {
        arrow_is_pressed = ui->pressed_box != 0 && ui->pressed_box == combo_box->arrow;
        if (arrow_is_pressed) field->press_keeps_focus = field->takes_focus = true;
        field->flags |= Base_UI_Text_Field_Flag_COMBO_BOX;
        result = base_ui_text_field(ui, field, "%s", key);
        combo_box->box = result.box;
        UI_PARENT(ui, result.box) {
            ui_Box *row = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE, 0);
            row->size[ui_X] = row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) row->style.padding[side] = 1.f;
            UI_PARENT(ui, row) {
                ui_spacer(ui)->flags |= ui_Flag_IGNORES_MOUSE;
                ui_Box *divider = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_IGNORES_MOUSE, 0);
                divider->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
                divider->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                divider->style.bg_color = colors[Base_UI_Color_COMBO_BOX_DIVIDER];
                ui_Box *arrow = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##combo box arrow %x", result.box->key_hash);
                arrow->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->combo_box_arrow_width };
                arrow->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                arrow->style.child_alignment[ui_X] = arrow->style.child_alignment[ui_Y] = ui_Align_CENTER;
                combo_box->arrow = arrow;
                bool is_lit = !!(arrow->flags & (ui_Flag_HOVERED | ui_Flag_HELD_OVER)) || list_was_shown;
                UI_PARENT(ui, arrow) base_ui_icon(ui, base_ui_icons.triangle, 0.5f, metrics->column_header_sort_arrow_width, metrics->column_header_sort_arrow_height, false)->style.fg_color = colors[is_lit ? Base_UI_Color_TEXT : Base_UI_Color_TEXT_SECONDARY];
            }
        }
    }
    combo_box->changed = result.changed;
    combo_box->submitted = result.submitted;
    combo_box->is_focused = result.is_focused;

    const Base_UI_Combo_Box_Keys *keys = &base_ui__combo_box_keys;
    bool has_keys = list_was_shown && keys->owner_key_hash == combo_box->box->key_hash;
    i32 step = has_keys ? keys->step : 0;
    bool confirms = has_keys && keys->confirms;
    if (list_was_shown && !is_for_finger) {
        ui_Rectangle visible = ui__rectangle_intersection(combo_box->box->rectangle, combo_box->box->clip_rectangle);
        bool is_visible = visible.size[ui_X] > 0 && visible.size[ui_Y] > 0;
        bool stays_open = result.is_focused && is_visible && !field->context_menu_is_open && !arrow_is_pressed;
        if (!stays_open) combo_box->is_open = false;
    }
    bool closes = has_keys && keys->closes;
    if (closes || result.submitted) combo_box->is_open = false;
    combo_box->highlight_is_chosen = confirms && combo_box->highlighted_row >= 0;
    if (confirms && !combo_box->highlight_is_chosen) {
        combo_box->submitted = true;
        combo_box->is_open = false;
    }

    bool opens_with_down = false;
    u32 input_event_count = frame->input_event_count;
    for (u32 i = 0; !list_was_shown && result.is_focused && i < input_event_count; i += 1) opens_with_down = opens_with_down || frame->input_events[i].key == App_Key_DOWN;
    bool opens_with_arrow = arrow_is_pressed && !list_was_shown;
    if (opens_with_down || opens_with_arrow || result.changed) combo_box->is_open = true;

    combo_box->list_is_shown = combo_box->is_open || popover_content != 0;
    bool opens = combo_box->is_open && !list_was_shown;
    if (opens || result.changed) {
        combo_box->list_is_filtered = result.changed;
        combo_box->highlights_value = !result.changed;
        combo_box->highlighted_row = BASE_UI_INDEX_NONE;
    } else combo_box->highlights_value = false;
    combo_box->highlight_is_revealed = step != 0;
    if (step != 0) combo_box->highlighted_row = CLAMP(combo_box->highlighted_row + step, BASE_UI_INDEX_NONE, (i32)combo_box->row_count - 1);
    combo_box->row_count = 0;

    if (combo_box->list_is_shown) {
        combo_box->list_layer = 0;
        ui_Box *list_parent = popover_content;
        if (!is_for_finger) {
            enum { ROWS_IN_VIEW_MAX = 10, DISTANCE_FROM_FIELD = 1, DISTANCE_FROM_WINDOW_EDGE = 4 };
            ui_Style line_style = { .font_size = metrics->font_size };
            ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", line_style, 0);
            f32 height_max = (f32)ROWS_IN_VIEW_MAX * (line.size[ui_Y] + 2.f * metrics->list_row_padding_vertical) + 2.f * metrics->menu_padding_vertical;
            const ui_Rectangle *field_rectangle = &combo_box->box->rectangle;
            f32 field_top = field_rectangle->position[ui_Y] - ui->root->rectangle.position[ui_Y];
            bool has_title_bar = base_ui__title_bar.bar != 0 && base_ui__title_bar.bar->frame_id == ui->frame_id;
            f32 area_top = (has_title_bar ? metrics->title_bar_height : 0) + (f32)DISTANCE_FROM_WINDOW_EDGE;
            f32 room_above = field_top - (f32)DISTANCE_FROM_FIELD - area_top;
            f32 list_top = field_top + field_rectangle->size[ui_Y] + (f32)DISTANCE_FROM_FIELD;
            f32 room_below = ui->window_size[ui_Y] - list_top - (f32)DISTANCE_FROM_WINDOW_EDGE;
            if (opens) combo_box->list_is_above = room_below < height_max && room_above > room_below;
            f32 room = combo_box->list_is_above ? room_above : room_below;
            ui_Box *layer = 0;
            UI_PARENT(ui, ui->root) layer = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE, "##combo box layer %x", combo_box->box->key_hash);
            layer->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = field_rectangle->size[ui_X] };
            f32 layer_height = CLAMP(height_max, 0, MAX(room, 0));
            layer->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = layer_height };
            layer->style.child_alignment[ui_Y] = combo_box->list_is_above ? ui_Align_END : ui_Align_START;
            layer->float_offset_from_parent_top_left[ui_X] = field_rectangle->position[ui_X] - ui->root->rectangle.position[ui_X];
            layer->float_offset_from_parent_top_left[ui_Y] = combo_box->list_is_above ? field_top - (f32)DISTANCE_FROM_FIELD - layer_height : list_top;
            combo_box->list_layer = layer;

            ui_Style list_style = {
                .padding = { [ui_Side_LEFT] = 1.f, [ui_Side_TOP] = metrics->menu_padding_vertical, [ui_Side_RIGHT] = 1.f, [ui_Side_BOTTOM] = metrics->menu_padding_vertical },
                .bg_color = colors[Base_UI_Color_MENU],
                .border_color = colors[Base_UI_Color_MENU_BORDER],
                .shadow_color = colors[Base_UI_Color_MENU_SHADOW],
                .border_width = 1.f,
                .border_radius = metrics->menu_radius,
                .shadow_offset = { [ui_X] = 0, [ui_Y] = metrics->menu_shadow_offset },
                .shadow_blur_radius = metrics->menu_shadow_blur,
            };
            UI_PARENT(ui, layer) list_parent = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &list_style, "##combo box list %x", combo_box->box->key_hash);
            list_parent->user_data = (u64)Base_UI_Material_Part_MENU << 48;
            ui_Box *field_box = combo_box->box;
            Base_UI_Click_Source source = { .box = field_box, .key_hash = field_box->key_hash, .rectangle = field_box->rectangle, .radius = field_box->style.border_radius };
            base_ui__panel_add(layer, list_parent, source, Base_UI_Panel_Kind_MENU);
            list_parent->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }
        Base_UI_Scroll_View view = {0};
        UI_PARENT(ui, list_parent) view = base_ui_scroll_view(ui, ui_Flag_SCROLL_Y, "##combo box rows %x", combo_box->box->key_hash);
        view.frame->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
        combo_box->list_frame = is_for_finger ? view.frame : list_parent;
        combo_box->rows = view.content;
        if (is_for_finger) {
            static const f32 list_height_min = 120.f;
            view.frame->size[ui_Y].min = list_height_min;
        }
        if (opens || result.changed) {
            view.content->scroll_offset[ui_Y] = 0;
            ui_request_frame(ui, 0);
        }
    }
}

static void base_ui_combo_box_end(ui_State *ui, Base_UI_Combo_Box *combo_box) {
    bool closes = combo_box->list_is_shown && !combo_box->is_open;
    if (closes) ui_request_frame(ui, 0);
    bool list_is_empty = combo_box->row_count == 0;
    bool hides_empty_list = combo_box->list_is_shown && list_is_empty && combo_box->list_layer != 0;
    if (hides_empty_list) combo_box->list_layer->shown_from = UI_NEVER;
    bool takes_keys = combo_box->list_is_shown && !list_is_empty;
    if (takes_keys) {
        base_ui__combo_box_keys.owner_key_hash = combo_box->box->key_hash;
        base_ui__combo_box_keys.frame_id_of_list = ui->frame_id;
    }
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) combo_box->mouse_position_before[axis] = ui->mouse_position_read_without_redraw_on_move[axis];
}

static bool base_ui_combo_box_matches(const Base_UI_Combo_Box *combo_box, const char *value) {
    return !combo_box->list_is_filtered || base_ui_text_field_matches(&combo_box->field, value);
}

static Base_UI_Combo_Box_Row base_ui_combo_box_row(ui_State *ui, Base_UI_Combo_Box *combo_box, const char *value) {
    assert(combo_box->list_is_shown);
    i32 row_index = (i32)combo_box->row_count;
    combo_box->row_count += 1;
    Base_UI_Combo_Box_Row row = { .value = value };
    UI_PARENT(ui, combo_box->rows) row.box = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, "##combo box row %x %d", combo_box->box->key_hash, row_index);

    Base_UI_Text_Field *field = &combo_box->field;
    if (combo_box->highlights_value) {
        u32 value_count = (u32)cstring_length(value);
        bool is_value = value_count == field->count && memcmp(value, field->buffer, value_count) == 0;
        if (is_value) {
            combo_box->highlighted_row = row_index;
            combo_box->highlight_is_revealed = true;
        }
    }
    bool mouse_moved = false;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) mouse_moved = mouse_moved || fabsf(ui->mouse_position_read_without_redraw_on_move[axis] - combo_box->mouse_position_before[axis]) > 0;
    bool mouse_highlights = mouse_moved && ui->hover_is_supported && (row.box->flags & ui_Flag_HOVERED);
    bool is_held = !!(row.box->flags & ui_Flag_HELD_OVER);
    if (mouse_highlights) combo_box->highlighted_row = row_index;
    row.is_highlighted = is_held || combo_box->highlighted_row == row_index;
    if (row.is_highlighted && combo_box->highlight_is_revealed) ui_reveal(ui, row.box);

    const u32 *colors = base_ui_theme->colors;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    row.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    row.box->style = (ui_Style){
        .font_size = metrics->font_size,
        .child_gap = metrics->list_row_gap,
        .padding = { [ui_Side_LEFT] = metrics->text_field_padding_horizontal, [ui_Side_TOP] = metrics->list_row_padding_vertical, [ui_Side_RIGHT] = metrics->text_field_padding_horizontal, [ui_Side_BOTTOM] = metrics->list_row_padding_vertical },
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .bg_color = colors[Base_UI_Color_MENU_HIGHLIGHT],
        .fg_color = colors[row.is_highlighted ? Base_UI_Color_SELECTION_TEXT : Base_UI_Color_TEXT],
    };
    if (row.is_highlighted) row.box->flags |= ui_Flag_DRAW_BACKGROUND;

    bool is_chosen_with_key = combo_box->highlight_is_chosen && combo_box->highlighted_row == row_index;
    row.is_chosen = is_chosen_with_key || !!(row.box->flags & ui_Flag_CLICKED);
    if (row.is_chosen) {
        text_input_State all_selected = { .head = field->count };
        text_input_Span span = { .data = field->buffer, .count = field->count };
        text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count, .capacity = field->capacity - 1, .flags = field->text_input_flags };
        text_input_Command insert = { .kind = text_input_Command_Kind_INSERT, .insert = value, .insert_count = cstring_length(value) };
        text_input_Result result = text_input_command(all_selected, text, insert);
        if (result.has_edit) {
            Platform *platform = ui->user_data;
            text_input_State before = field->state;
            base_text_history_record(platform->persistent_arena, &field->history, result, field->buffer, before, Base_UI_Text_Edit_Kind_OTHER, ui->seconds);
            field->count = (u32)text_input_buffer_edit(field->buffer, field->count, result);
            field->buffer[field->count] = 0;
            field->state = result.state;
            field->history.text_count_after_last_edit = field->count;
            combo_box->changed = true;
        }
        combo_box->is_open = false;
    }
    return row;
}

static void base_ui_combo_box_row_labels(ui_State *ui, Base_UI_Combo_Box_Row row, Icon_Id icon, const char *second_line, const char *end_text) {
    base_ui__row_labels(ui, row.box, row.value, icon, second_line, end_text, row.is_highlighted);
}

// TODO(felix): With touch, show the choices as a picker or action sheet.
static Base_UI_Popup base_ui_popup_begin(ui_State *ui, u32 *selected_item, u32 item_count, ui_Axis axis, const char *format, ...) {
    assert(selected_item != 0);
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, selected_item, item_count, axis, false, false, format, arguments);
    va_end(arguments);
    return popup;
}

static bool base_ui_popup_row(ui_State *ui, Base_UI_Popup *popup) {
    ui_set_parent(ui, popup->parent_after_rows);

    bool is_button_content = popup->next_row < 0;
    bool is_menu_row = !is_button_content && (u32)popup->next_row < popup->item_count;
    bool previous_row_is_complete = popup->previous_row != 0;
    bool type_selects_previous_row = previous_row_is_complete && base_ui__type_select_matches(ui->frame_id, base_ui__first_text(popup->previous_row));
    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    if (type_selects_previous_row) menu->levels[0].highlighted_item = (i32)popup->item;
    popup->previous_row = 0;
    popup->is_button_content = is_button_content;
    if (is_button_content) ui_set_parent(ui, popup->button);
    if (is_menu_row) {
        u32 item = (u32)popup->next_row;
        bool highlighted = (i32)item == menu->levels[0].highlighted_item;
        ui_Style row_style = base_ui__menu_row_style(popup->axis);
        if (highlighted) {
            row_style.bg_color = base_ui_theme->colors[Base_UI_Color_MENU_HIGHLIGHT];
            row_style.fg_color = base_ui_theme->colors[Base_UI_Color_SELECTION_TEXT];
        }
        ui_set_parent(ui, menu->levels[0].menu_box);
        ui_Box *row = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_CLIP_TO_PARENT | (highlighted ? ui_Flag_DRAW_BACKGROUND : 0), &row_style, "##base ui pop-up row %u", item);
        if (highlighted) row->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;
        if (highlighted && menu->is_for_finger) base_ui__selection_moves_to(row);
        row->size[(ui_Axis)!popup->axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_set_parent(ui, row);
        if (popup->item_to_check >= 0) {
            const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
            ui_Box *check_column = ui_push(ui, 0, 0);
            check_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->menu_check_column_width };
            check_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
            if ((i32)item == popup->item_to_check) UI_PARENT(ui, check_column) base_ui_icon(ui, base_ui_icons.check_mark, 0, metrics->menu_check_mark_width, metrics->menu_check_mark_height, false)->style.fg_color = row_style.fg_color;
        }
        popup->item = item;
        popup->previous_row = row;
    }

    popup->next_row += 1;
    return is_button_content || is_menu_row;
}

enum { BASE_UI_MAX_MENU_BAR_TITLES = 16 };

typedef struct {
    ui_Box *box;
    ui_Box *titles[BASE_UI_MAX_MENU_BAR_TITLES];
    u32 title_count;
    ui_Box *titles_of_last_frame[BASE_UI_MAX_MENU_BAR_TITLES];
    u32 title_count_of_last_frame;
    i32 title_to_open;
    Base_UI_Menu all_menus;
    bool shows_all_menus_button;
} Base_UI_Menu_Bar;

static Base_UI_Menu_Bar base_ui__menu_bar;
static const f32 base_ui__menu_bar_titles_leave_at = 0.7f;

static void base_ui__menu_bar_title_style(Base_UI_Popup popup) {
    ui_Box *title = popup.button;
    bool is_open = popup.item_count > 0;
    bool is_highlighted = is_open || (title->flags & ui_Flag_HELD_OVER);
    ui_Flags flags_without_look = title->flags & ~(ui_Flags)(ui_Flag_DRAW_BORDER | ui_Flag_DRAW_BACKGROUND | ui_Flag_FOCUSABLE);
    bool has_text = title->display_string != 0 && title->display_string[0] != 0;
    title->flags = flags_without_look | (has_text ? ui_Flag_DRAW_TEXT : 0) | (is_highlighted ? ui_Flag_DRAW_BACKGROUND : 0);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.menu_font_size,
        .padding = META(partial) { [ui_Side_LEFT] = base_ui_theme->metrics.menu_bar_title_padding, [ui_Side_RIGHT] = base_ui_theme->metrics.menu_bar_title_padding },
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .bg_color = base_ui_theme->colors[Base_UI_Color_MENU_HIGHLIGHT],
        .fg_color = is_highlighted ? base_ui_theme->colors[Base_UI_Color_SELECTION_TEXT] : base_ui_theme->colors[Base_UI_Color_TEXT],
    };
    title->style = style;
    title->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    title->user_data = is_highlighted ? (u64)Base_UI_Material_Part_SELECTION << 48 : 0;
}

static ui_Box *base_ui_menu_bar(ui_State *ui) {
    Base_UI_Menu_Bar *bar = &base_ui__menu_bar;
    memcpy(bar->titles_of_last_frame, bar->titles, sizeof bar->titles);
    Platform *platform = ui->user_data;
    bar->title_count_of_last_frame = bar->title_count;
    bar->title_count = 0;

    Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    bool a_menu_is_shown = menu->button != 0 && menu->frame_id_of_last_draw + 1 == ui->frame_id;
    i32 open_title = BASE_UI_INDEX_NONE;
    i32 title_under_mouse = BASE_UI_INDEX_NONE;
    u32 title_count_of_last_frame = bar->title_count_of_last_frame;
    for (u32 i = 0; i < title_count_of_last_frame; i += 1) {
        ui_Box *title = bar->titles_of_last_frame[i];
        if (a_menu_is_shown && title == menu->button) open_title = (i32)i;
        bool contains_mouse = a_menu_is_shown && base_ui__box_contains_point(title, ui_mouse_position(ui));
        if (contains_mouse) title_under_mouse = (i32)i;
    }

    i32 title_to_open = BASE_UI_INDEX_NONE;
    if (open_title >= 0) {
        bool mouse_moved = fabsf(ui_mouse_position(ui)[ui_X] - menu->previous_mouse_position[ui_X]) > 0 || fabsf(ui_mouse_position(ui)[ui_Y] - menu->previous_mouse_position[ui_Y]) > 0;
        bool mouse_is_on_other_title = title_under_mouse >= 0 && title_under_mouse != open_title;
        App_Frame_Info *frame = &platform->frame;
        bool mouse_opens_title = mouse_moved || frame->mouse_clicked[App_Mouse_Button_LEFT];
        if (mouse_is_on_other_title && mouse_opens_title) title_to_open = title_under_mouse;
        i32 key_step = (i32)frame->key_pressed[App_Key_RIGHT] - (i32)frame->key_pressed[App_Key_LEFT];
        i32 highlighted = menu->levels[0].highlighted_item;
        bool highlighted_opens_submenu = base_ui__row_mask_contains(menu->levels[0].submenu_rows_built, highlighted);
        bool right_key_opens_submenu = key_step > 0 && highlighted_opens_submenu;
        bool keys_belong_to_submenu = menu->open_depth > 0 || right_key_opens_submenu;
        if (key_step != 0 && !keys_belong_to_submenu) {
            i32 title_count = (i32)bar->title_count_of_last_frame;
            title_to_open = (open_title + key_step + title_count) % title_count;
        }
    }
    if (title_to_open >= 0) {
        menu->button = 0;
        menu->open_depth = 0;
    }
    bar->title_to_open = title_to_open;

    static const f32 height_for_finger = 44.f;
    bool is_for_finger = platform->frame.main_pointer_is_finger;
    f32 bar_height = is_for_finger ? height_for_finger : base_ui_theme->metrics.menu_bar_height;
    f32 title_inset = base_ui_theme->metrics.menu_bar_title_inset;
    ui_Style style = {
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .padding = META(partial) { [ui_Side_BOTTOM] = 1.f },
        .bg_color = base_ui_theme->colors[Base_UI_Color_MENU_BAR],
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
    };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &style, "##base ui menu bar");
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
    box->user_data = base_ui_gradient_user_data(ui_Y, base_ui_theme->colors[Base_UI_Color_MENU_BAR_BOTTOM]);

    ui_Box *previous_parent = ui_set_parent(ui, box);
    ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND, 0);
    f32 scale_rounded = roundf(ui->scale);
    f32 line_thickness = MAX(1.f, scale_rounded) / ui->scale;
    line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
    line->float_offset_from_parent_top_left[ui_Y] = bar_height - line_thickness;
    line->style.bg_color = base_ui_theme->colors[Base_UI_Color_MENU_BAR_LINE];
    ui_Box *leading_space = ui_push(ui, 0, 0);
    leading_space->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = title_inset };
    bar->all_menus = base_ui_menu_pull_down_begin(ui, "Menu###base ui menu bar all menus");
    base_ui__menu_bar_title_style(bar->all_menus.popup);
    ui_Box *button = bar->all_menus.popup.button;
    if (!is_for_finger) button->shown_from = base_ui__menu_bar_titles_leave_at;
    button->shared_hash = button->key_hash;
    bar->shows_all_menus_button = ui_is_shown(button);
    ui_set_parent(ui, previous_parent);

    bar->box = box;
    return box;
}

static Base_UI_Menu base_ui_menu_begin(ui_State *ui, const char *format, ...) {
    Base_UI_Menu_Bar *bar = &base_ui__menu_bar;
    assert(ui->current_parent == bar->box);

    va_list arguments;
    va_start(arguments, format);
    char text[128] = {0};
    (void)small_vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);

    Base_UI_Menu menu = {0};
    if (bar->shows_all_menus_button) menu = base_ui_menu_submenu_begin(ui, &bar->all_menus, 0, "%s", text);

    Platform *platform = ui->user_data;
    if (!platform->frame.main_pointer_is_finger) {
        u32 title_index = bar->title_count;
        assert(title_index < BASE_UI_MAX_MENU_BAR_TITLES);
        va_start(arguments, format);
        bool opens = bar->title_to_open == (i32)title_index;
        Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, false, opens, format, arguments);
        va_end(arguments);
        base_ui__menu_bar_title_style(popup);
        ui_Box *title = popup.button;
        title->shown_until = base_ui__menu_bar_titles_leave_at;
        if (title_index == 0) title->shared_hash = bar->all_menus.popup.button->shared_hash;
        bar->titles[title_index] = title;
        bar->title_count += 1;
        if (!bar->shows_all_menus_button) menu = (Base_UI_Menu){ .popup = popup, .chain_id = (u64)title->key_hash, .is_open = popup.item_count > 0 };
    }
    return menu;
}

static Base_UI_Menu base_ui_menu_context_begin(ui_State *ui, bool opens, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, true, opens, format, arguments);
    va_end(arguments);
    Base_UI_Menu menu = { .popup = popup, .chain_id = (u64)popup.button->key_hash, .is_open = popup.item_count > 0 };
    return menu;
}

static Base_UI_Menu_Row base_ui__menu_rowv(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, va_list arguments) {
    Platform *platform = ui->user_data;
    u32 item = menu->next_item;
    menu->next_item += 1;

    bool is_chosen_in_submenu = menu->level > 0;
    Base_UI_Popup_Menu *tracker = &base_ui__popup_menu;
    bool choice_is_from_this_frame = tracker->frame_id_of_choice == ui->frame_id;
    is_chosen_in_submenu = is_chosen_in_submenu && choice_is_from_this_frame;
    bool choice_is_in_this_menu = tracker->chosen_chain_id == menu->chain_id;
    is_chosen_in_submenu = is_chosen_in_submenu && choice_is_in_this_menu;
    is_chosen_in_submenu = is_chosen_in_submenu && (tracker->chosen_item_in_level == item);
    App_Frame_Info *frame = &platform->frame;
    App_Modifiers modifiers_down = app_modifiers_down(frame);
    bool shortcut_is_pressed = shortcut.key != 0 && frame->key_pressed[shortcut.key] && shortcut.modifiers == modifiers_down;
    bool button_was_clicked = !!(menu->popup.button->flags & ui_Flag_CLICKED);
    bool is_chosen_in_root = menu->level == 0 && button_was_clicked && menu->popup.chosen_item == item;
    bool is_chosen = is_chosen_in_root || is_chosen_in_submenu || shortcut_is_pressed;
    bool is_disabled = !!(flags & Base_UI_Menu_Item_Flag_DISABLED);
    Base_UI_Menu_Row row = { .is_chosen = is_chosen && !is_disabled };

    if (menu->is_open) {
        Base_UI_Menu_Level *rows = &tracker->levels[menu->level];
        rows->rows_built += 1;
        if (is_disabled && item < 64) rows->unselectable_rows_built |= 1ull << item;
        bool waits_for_first_selectable = rows->highlights_first_selectable && rows->highlighted_item == (i32)item;
        if (waits_for_first_selectable && is_disabled) rows->highlighted_item += 1;
        if (waits_for_first_selectable && !is_disabled) rows->highlights_first_selectable = false;
        bool is_highlighted = !is_disabled && (i32)item == rows->highlighted_item;
        ui_Style style = {
            .font_size = base_ui_theme->metrics.menu_font_size,
            .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.menu_row_padding_left, [ui_Side_TOP] = base_ui_theme->metrics.menu_row_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.menu_row_padding_right, [ui_Side_BOTTOM] = base_ui_theme->metrics.menu_row_padding_vertical },
            .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
            .bg_color = base_ui_theme->colors[Base_UI_Color_MENU_HIGHLIGHT],
            .fg_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED] : is_highlighted ? base_ui_theme->colors[Base_UI_Color_SELECTION_TEXT] : base_ui_theme->colors[Base_UI_Color_TEXT],
        };
        ui_Box *previous_parent = ui_set_parent(ui, rows->menu_box);
        ui_Box box_last_frame = {0};
        row.box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | (is_highlighted ? ui_Flag_DRAW_BACKGROUND : 0), &box_last_frame, format, arguments);
        row.box->style = style;
        bool is_deepest_open_level = menu->level == tracker->open_depth;
        bool type_selects_row = is_deepest_open_level && !is_disabled && base_ui__type_select_matches(ui->frame_id, row.box->display_string);
        if (type_selects_row) rows->highlighted_item = (i32)item;
        if (is_highlighted) row.box->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;
        if (is_highlighted && tracker->is_for_finger) base_ui__selection_moves_to(row.box);
        row.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        base_ui__look_fade_if_changed(ui, row.box, &box_last_frame);
        ui_set_parent(ui, previous_parent);
    }
    return row;
}

static Base_UI_Menu_Row base_ui_menu_row(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Menu_Row row = base_ui__menu_rowv(ui, menu, flags, shortcut, format, arguments);
    va_end(arguments);
    return row;
}

static bool base_ui_menu_item(ui_State *ui, Base_UI_Menu *menu, Base_UI_Menu_Item_Flags flags, Base_UI_Shortcut shortcut, const char *format, ...) {
    Base_UI_Menu_Row row = base_ui_menu_row(ui, menu, flags, shortcut, "##base ui menu item %u %u", menu->level, menu->next_item);
    if (row.box != 0) {
        ui_Box *previous_parent = ui_set_parent(ui, row.box);
        f32 font_size = row.box->style.font_size;

        f32 check_column_width = base_ui_theme->metrics.menu_check_column_width;
        ui_Box *check_column = ui_push(ui, 0, 0);
        check_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = check_column_width };
        check_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
        if (flags & Base_UI_Menu_Item_Flag_CHECKED) {
            ui_set_parent(ui, check_column);
            base_ui_icon(ui, base_ui_icons.check_mark, 0, base_ui_theme->metrics.menu_check_mark_width, base_ui_theme->metrics.menu_check_mark_height, false)->style.fg_color = row.box->style.fg_color;
            ui_set_parent(ui, row.box);
        }

        va_list arguments;
        va_start(arguments, format);
        char name_text[128] = {0};
        (void)small_vsnprintf(name_text, sizeof name_text, format, arguments);
        va_end(arguments);
        ui_Box *name = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", name_text);
        name->style.font_size = font_size;

        if (shortcut.key != 0) {
            ui_Box *gap = ui_spacer(ui);
            gap->size[ui_X].min = base_ui_theme->metrics.menu_shortcut_gap;
            if (shortcut.modifiers != 0) {
                ui_Box *modifiers_text = ui_push(ui, ui_Flag_DRAW_TEXT, "%s%s%s###",
                    (shortcut.modifiers & App_Modifier_CONTROL) ? BASE_UTF8_CHAR_CONTROL : "",
                    (shortcut.modifiers & App_Modifier_ALT) ? BASE_UTF8_CHAR_OPTION : "",
                    (shortcut.modifiers & App_Modifier_SHIFT) ? BASE_UTF8_CHAR_SHIFT : "");
                modifiers_text->style.font_size = font_size;
            }
            char key_name[2] = { (char)shortcut.key, 0 };
            bool key_is_printable = ' ' < shortcut.key && shortcut.key <= 'Z';
            ui_Box *key_text = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", key_is_printable ? key_name : "?");
            key_text->style.font_size = font_size;
            assert(menu->level <= BASE_UI_MAX_MENU_DEPTH);
            key_text->size_group[ui_X] = BASE_UI_FIRST_MENU_KEY_SIZE_GROUP + menu->level;
        }
        ui_set_parent(ui, previous_parent);
    }
    return row.is_chosen;
}

static Base_UI_Menu base_ui_menu_pull_down_begin(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    Base_UI_Popup popup = base_ui__popup_beginv(ui, 0, MAX(base_ui__popup_menu.levels[0].rows_built, 1), ui_Y, false, false, format, arguments);
    va_end(arguments);
    Base_UI_Menu menu = { .popup = popup, .chain_id = (u64)popup.button->key_hash, .is_open = popup.item_count > 0 };
    return menu;
}

static Base_UI_Button_Icon base_ui_menu_pull_down_labels(ui_State *ui, const Base_UI_Menu *menu, Icon_Id icon, const char *label_short) {
    return base_ui__button_icon_and_labels(ui, menu->popup.button, icon, label_short, true);
}

static void base_ui_menu_separator(ui_State *ui, Base_UI_Menu *menu) {
    u32 item = menu->next_item;
    menu->next_item += 1;
    if (menu->is_open) {
        Base_UI_Menu_Level *rows = &base_ui__popup_menu.levels[menu->level];
        rows->rows_built += 1;
        if (item < 64) rows->unselectable_rows_built |= 1ull << item;
        bool waits_for_first_selectable = rows->highlights_first_selectable && rows->highlighted_item == (i32)item;
        if (waits_for_first_selectable) rows->highlighted_item += 1;
        ui_Box *previous_parent = ui_set_parent(ui, rows->menu_box);
        ui_Box *row = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
        row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        row->style.padding[ui_Side_TOP] = row->style.padding[ui_Side_BOTTOM] = base_ui_theme->metrics.menu_separator_padding;
        ui_set_parent(ui, row);
        ui_Box *line = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
        line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        f32 scale_rounded = roundf(ui->scale);
        line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, scale_rounded) / ui->scale };
        line->style.bg_color = base_ui_theme->colors[Base_UI_Color_MENU_SEPARATOR];
        ui_set_parent(ui, previous_parent);
    }
}

static Base_UI_Menu_Submenu_Row base_ui_menu_submenu_row(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...) {
    u32 child_level = parent->level + 1;
    assert(child_level <= BASE_UI_MAX_MENU_DEPTH);

    va_list arguments;
    va_start(arguments, format);
    Base_UI_Shortcut no_shortcut = {0};
    u32 item = parent->next_item;
    Base_UI_Menu_Row row = base_ui__menu_rowv(ui, parent, flags, no_shortcut, format, arguments);
    va_end(arguments);

    Base_UI_Popup_Menu *tracker = &base_ui__popup_menu;
    Base_UI_Menu_Level *parent_rows = &tracker->levels[parent->level];
    if (parent->is_open && item < 64) parent_rows->submenu_rows_built |= 1ull << item;

    bool request_is_from_this_frame = tracker->frame_id_of_submenu_request == ui->frame_id;
    bool is_requested = request_is_from_this_frame;
    is_requested = is_requested && (tracker->submenu_request_level == (i32)parent->level);
    is_requested = is_requested && (tracker->submenu_request_item == (i32)item);
    bool is_disabled = !!(flags & Base_UI_Menu_Item_Flag_DISABLED);
    bool opens = is_requested && parent->is_open && !is_disabled && row.box != 0;
    Base_UI_Menu_Level *child = &tracker->levels[child_level];
    if (opens) {
        bool opens_from_keyboard = tracker->submenu_request_is_from_keyboard;
        Base_UI_Menu_Level opened = {
            .parent_item = item,
            .highlighted_item = opens_from_keyboard ? 0 : BASE_UI_INDEX_NONE,
            .highlights_first_selectable = opens_from_keyboard,
        };
        *child = opened;
        tracker->open_depth = child_level;
        parent_rows->highlighted_item = (i32)item;
    }

    ui_Box *title_row = 0;
    bool child_is_open = parent->is_open && tracker->open_depth >= child_level && child->parent_item == item;
    if (child_is_open) {
        ui_Box *previous_parent = ui_set_parent(ui, ui->root);
        ui_Box *menu_box = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW, "##base ui submenu %u", child_level);
        menu_box->style = tracker->levels[0].menu_box->style;
        menu_box->user_data = (u64)Base_UI_Material_Part_MENU << 48;
        menu_box->style.transparency = opens ? 1.f : 0;
        menu_box->style.square_corners = 0;

        ui_Rectangle parent_row = row.box->rectangle;
        f32 overlap_with_parent = base_ui_theme->metrics.menu_submenu_overlap;
        f32 menu_top_padding = base_ui_theme->metrics.menu_padding_vertical;
        child->position[ui_X] = parent_row.position[ui_X] + parent_row.size[ui_X] - overlap_with_parent;
        child->position[ui_Y] = parent_row.position[ui_Y] - menu_top_padding;
        f32 root_left = ui->root->rectangle.position[ui_X];
        f32 menu_width = opens ? 0 : menu_box->rectangle.size[ui_X];
        bool fits_right = child->position[ui_X] + menu_width <= root_left + ui->window_size[ui_X];
        f32 position_left = parent_row.position[ui_X] + overlap_with_parent - menu_width;
        bool fits_left = position_left >= root_left;
        if (!fits_right && fits_left) child->position[ui_X] = position_left;
        if (!fits_right && !fits_left) child->position[ui_Y] = parent_row.position[ui_Y] + parent_row.size[ui_Y];
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) menu_box->float_offset_from_parent_top_left[axis] = child->position[axis] - ui->root->rectangle.position[axis];
        menu_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
        if (tracker->is_for_finger) {
            menu_box->size[ui_X].min = tracker->levels[0].menu_box->rectangle.size[ui_X];
            menu_box->flags &= ~(ui_Flags)ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING;
            base_ui__menu_place_for_finger(ui, menu_box, false);
            bool is_hidden = opens || tracker->open_depth > child_level;
            menu_box->style.transparency = is_hidden ? 1.f : 0;
            const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
            ui_Style title_style = {
                .font_size = metrics->menu_font_size,
                .font_weight = 700.f,
                .padding = { [ui_Side_LEFT] = metrics->menu_row_padding_left, [ui_Side_TOP] = metrics->menu_row_padding_vertical, [ui_Side_RIGHT] = metrics->menu_row_padding_right, [ui_Side_BOTTOM] = metrics->menu_row_padding_vertical },
                .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
                .bg_color = base_ui_theme->colors[Base_UI_Color_MENU_HIGHLIGHT],
                .fg_color = base_ui_theme->colors[tracker->finger_presses_title ? Base_UI_Color_SELECTION_TEXT : Base_UI_Color_TEXT],
            };
            ui_set_parent(ui, menu_box);
            title_row = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | (tracker->finger_presses_title ? ui_Flag_DRAW_BACKGROUND : 0), &title_style, "##base ui submenu title %u", child_level);
            title_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            if (tracker->finger_presses_title) title_row->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;
            ui_set_parent(ui, title_row);
            ui_Box *back_column = ui_push(ui, 0, 0);
            back_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->menu_check_column_width };
            back_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
            f32 back_size = metrics->menu_check_mark_height;
            UI_PARENT(ui, back_column) base_ui_icon(ui, base_ui_icons.chevron_left, 0, back_size, back_size, false)->style.fg_color = title_style.fg_color;
        }
        child->menu_box = menu_box;
        Base_UI_Click_Source source = { .box = row.box, .key_hash = row.box->key_hash, .rectangle = row.box->rectangle };
        base_ui__panel_add(menu_box, menu_box, source, Base_UI_Panel_Kind_MENU);
        child->frame_id_of_last_draw = ui->frame_id;
        ui_set_parent(ui, previous_parent);
    }

    Base_UI_Menu child_menu = { .popup = parent->popup, .level = child_level, .chain_id = parent->chain_id * 31 + item + 1, .is_open = child_is_open };
    Base_UI_Menu_Submenu_Row submenu_row = { .box = row.box, .title_row = title_row, .menu = child_menu };
    return submenu_row;
}

static Base_UI_Menu base_ui_menu_submenu_begin(ui_State *ui, Base_UI_Menu *parent, Base_UI_Menu_Item_Flags flags, const char *format, ...) {
    Base_UI_Menu_Submenu_Row row = base_ui_menu_submenu_row(ui, parent, flags, "##base ui submenu row %u %u", parent->level, parent->next_item);
    if (row.box != 0) {
        ui_Box *previous_parent = ui_set_parent(ui, row.box);
        f32 font_size = row.box->style.font_size;
        ui_Box *check_column = ui_push(ui, 0, 0);
        check_column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.menu_check_column_width };

        va_list arguments;
        va_start(arguments, format);
        char name_text[128] = {0};
        (void)small_vsnprintf(name_text, sizeof name_text, format, arguments);
        va_end(arguments);
        ui_Box *name = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", name_text);
        name->style.font_size = font_size;
        if (row.title_row != 0) UI_PARENT(ui, row.title_row) {
            ui_Box *title = ui_push(ui, ui_Flag_DRAW_TEXT, "%s###", name_text);
            title->style.font_size = font_size;
            title->style.font_weight = row.title_row->style.font_weight;
        }

        ui_Box *gap = ui_spacer(ui);
        gap->size[ui_X].min = base_ui_theme->metrics.menu_shortcut_gap;
        ui_Box *key_column = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
        key_column->style.child_alignment[ui_Y] = ui_Align_CENTER;
        assert(parent->level <= BASE_UI_MAX_MENU_DEPTH);
        key_column->size_group[ui_X] = BASE_UI_FIRST_MENU_KEY_SIZE_GROUP + parent->level;
        ui_set_parent(ui, key_column);
        base_ui_icon(ui, base_ui_icons.triangle, 0.25f, base_ui_theme->metrics.menu_submenu_arrow_size, base_ui_theme->metrics.menu_submenu_arrow_size, false)->style.fg_color = row.box->style.fg_color;
        ui_set_parent(ui, previous_parent);
    }
    return row.menu;
}

static Base_UI_Shortcut base_ui_shortcut(App_Modifiers modifiers, App_Key key) {
    Base_UI_Shortcut shortcut = { .key = key, .modifiers = modifiers };
    return shortcut;
}

static const f32 base_ui__table_becomes_list_at = 0.8f;

static ui_Size base_ui__table_cell_width(const Base_UI_Column *column, bool is_first) {
    f32 scale = base_ui_theme->text_scale_from_mouse_sizes;
    f32 width = scale * MAX(column->width, column->width_min);
    ui_Size size = { .kind = is_first ? ui_Size_Kind_GROW_FROM_MINIMUM : ui_Size_Kind_SHRINK, .value = width, .min = scale * column->width_min };
    return size;
}

static Base_UI_Table base_ui_table_begin(ui_State *ui, Base_UI_List_Flags flags, u32 *selected_row, u32 row_count, Base_UI_Column *columns, u32 column_count, Base_UI_Table_Sort *sort, const char *format, ...) {
    assert(column_count > 0);
    assert(column_count <= BASE_UI_COLUMN_COUNT_MAX);

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    u32 less_important_count = 0;
    for (u32 i = 1; i < column_count; i += 1) less_important_count += columns[i].is_less_important;
    Base_UI_Table table = { .box = box, .columns = columns, .column_count = column_count };
    u32 left_count = 0;
    for (u32 i = column_count - 1; i > 0; i -= 1) {
        table.column_shown_until[i] = base_ui__table_becomes_list_at;
        if (columns[i].is_less_important) {
            static const f32 first_column_leaves_at = 0.7f;
            table.column_shown_until[i] = first_column_leaves_at + (base_ui__table_becomes_list_at - first_column_leaves_at) * (f32)left_count / (f32)less_important_count;
            left_count += 1;
        }
    }

    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const u32 *colors = base_ui_theme->colors;
    UI_PARENT(ui, box) {
        ui_Box *headers = ui_push(ui, ui_Flag_CHILD_AXIS_Y, "##table headers %x", box->key_hash);
        headers->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        headers->shown_until = base_ui__table_becomes_list_at;
        headers->shared_hash = box->key_hash;
        ui_Box *headers_row = 0;
        UI_PARENT(ui, headers) {
            headers_row = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND, "##table headers row %x", box->key_hash);
            headers_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            headers_row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->column_headers_height };
            headers_row->style.bg_color = colors[Base_UI_Color_COLUMN_HEADERS_TOP];
            headers_row->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_COLUMN_HEADERS_BOTTOM]);
            base_ui_separator_line(ui, colors[Base_UI_Color_COLUMN_HEADERS_LINE]);
        }

        for (u32 i = 0; i < column_count; i += 1) UI_PARENT(ui, headers_row) {
            ui_Flags header_flags = ui_Flag_CHILD_AXIS_X | ui_Flag_CLIP_TO_PARENT;
            if (sort != 0) header_flags |= ui_Flag_HOVERABLE | ui_Flag_CLICKABLE;
            ui_Box box_last_frame = {0};
            ui_Box *header = base_ui__push(ui, header_flags, &box_last_frame, "%s###table header %x %u", columns[i].label, box->key_hash, i);
            table.headers[i] = header;
            if (header->flags & ui_Flag_CLICKED) {
                sort->is_descending = sort->column == i && !sort->is_descending;
                sort->column = i;
                table.sort_changed = true;
            }
            bool pressed_down = !!(header->flags & ui_Flag_HELD_OVER);
            header->style = (ui_Style){
                .font_size = metrics->small_font_size,
                .padding = META(partial) { [ui_Side_LEFT] = metrics->column_header_padding_left },
                .child_gap = metrics->column_header_gap,
                .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
                .bg_color = colors[pressed_down ? Base_UI_Color_COLUMN_HEADER_TOP_PRESSED : Base_UI_Color_COLUMN_HEADER_TOP],
                .fg_color = colors[Base_UI_Color_TEXT],
            };
            header->size[ui_X] = base_ui__table_cell_width(&columns[i], i == 0);
            header->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            header->shown_until = table.column_shown_until[i];
            bool is_sorted = sort != 0 && sort->column == i;
            if (is_sorted || pressed_down) {
                header->flags |= ui_Flag_DRAW_BACKGROUND;
                header->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_COLUMN_HEADER_BOTTOM]);
            }
            UI_PARENT(ui, header) {
                ui_Box *text = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT | ui_Flag_CLIP_TO_PARENT, "%s###", columns[i].label);
                text->shared_hash = header->key_hash;
                text->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                text->style.font_size = metrics->small_font_size;
                if (columns[i].is_right_aligned) text->style.child_alignment[ui_X] = ui_Align_END;
                if (is_sorted) (void)base_ui_icon(ui, base_ui_icons.triangle, sort->is_descending ? 0.5f : 0, metrics->column_header_sort_arrow_width, metrics->column_header_sort_arrow_height, false);
                ui_push(ui, 0, 0)->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->column_header_padding_left - metrics->column_header_gap };
            }
            base_ui__look_fade_if_changed(ui, header, &box_last_frame);
        }

        u32 left = 0;
        for (u32 i = 1; i < column_count; i += 1) {
            bool is_shown = ui_is_shown(table.headers[i]);
            if (is_shown) {
                f32 left_width = table.headers[left]->rectangle.size[ui_X];
                f32 right_width = table.headers[i]->rectangle.size[ui_X];
                f32 line_position = table.headers[i]->rectangle.position[ui_X];
                f32 handle_width = metrics->column_resize_handle_width;
                UI_PARENT(ui, table.headers[i]) {
                    ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
                    line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
                    line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    line->style.bg_color = colors[Base_UI_Color_COLUMN_HEADER_SEPARATOR];
                    ui_Box *handle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##table resize %x %u", box->key_hash, i);
                    handle->float_offset_from_parent_top_left[ui_X] = -0.5f * handle_width;
                    handle->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = handle_width };
                    handle->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->column_headers_height };

                    f32 drag = base_ui_drag_position(ui, handle, ui_X, line_position) - line_position;
                    f32 scale = base_ui_theme->text_scale_from_mouse_sizes;
                    f32 drag_left_max = MAX(left_width - scale * columns[left].width_min, 0);
                    f32 drag_right_max = MAX(right_width - scale * columns[i].width_min, 0);
                    drag = CLAMP(drag, -drag_left_max, drag_right_max);
                    if (fabsf(drag) > 0) {
                        for (u32 column = 1; column < column_count; column += 1) if (ui_is_shown(table.headers[column])) columns[column].width = table.headers[column]->rectangle.size[ui_X] / scale;
                        columns[left].width = (left_width + drag) / scale;
                        columns[i].width = (right_width - drag) / scale;
                        for (u32 column = 1; column < column_count; column += 1) table.headers[column]->size[ui_X] = base_ui__table_cell_width(&columns[column], false);
                    }
                    if (handle->flags & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT)) {
                        Platform *platform = ui->user_data;
                        platform->cursor_shape = Cursor_Shape_RESIZE_X;
                    }
                }
                left = i;
            }
        }

        if (sort != 0) {
            ui_Box *sort_area = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
            sort_area->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            sort_area->shown_from = base_ui__table_becomes_list_at;
            sort_area->shared_hash = box->key_hash;
            UI_PARENT(ui, sort_area) {
                ui_Box *sort_row = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) sort_row->style.padding[side] = metrics->list_row_gap;
                sort_row->style.child_gap = metrics->list_row_gap;
                sort_row->style.child_alignment[ui_Y] = ui_Align_CENTER;
                UI_PARENT(ui, sort_row) {
                    ui_push(ui, ui_Flag_DRAW_TEXT, "Sort by###")->style.font_size = metrics->font_size;
                    u32 column_before = sort->column;
                    Base_UI_Popup popup = base_ui_popup_begin(ui, &sort->column, column_count, ui_Y, "##table sort %x", box->key_hash);
                    for (u32 row_number = 0; row_number <= column_count + 1 && base_ui_popup_row(ui, &popup); row_number += 1) {
                        ui_Box *label = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, "%s###", columns[popup.item].label);
                        label->style.font_size = metrics->font_size;
                        if (popup.is_button_content) label->shared_hash = table.headers[popup.item]->key_hash;
                    }
                    ui_Box *direction = base_ui_button(ui, Base_UI_Button_Role_NONE, "##table sort direction %x", box->key_hash);
                    direction->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
                    direction->size[ui_X].min = 0;
                    direction->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    if (direction->flags & ui_Flag_CLICKED) {
                        sort->is_descending = !sort->is_descending;
                        table.sort_changed = true;
                    }
                    UI_PARENT(ui, direction) (void)base_ui_icon(ui, base_ui_icons.triangle, sort->is_descending ? 0.5f : 0, metrics->column_header_sort_arrow_width, metrics->column_header_sort_arrow_height, false);
                    base_ui_help_tag(ui, direction, "%s", sort->is_descending ? "Descending" : "Ascending");
                    bool column_changed = sort->column != column_before;
                    if (column_changed) {
                        sort->is_descending = false;
                        table.sort_changed = true;
                    }
                }
                base_ui_separator_line(ui, colors[Base_UI_Color_COLUMN_HEADERS_LINE]);
            }
        }

        table.list = base_ui_list_begin(ui, flags, selected_row, row_count, BASE_UI_INDEX_NONE, "##table list %x", box->key_hash);
        ui_Box *frame = table.list.frame;
        box->style = frame->style;
        box->style.border_width = 1.f;
        frame->style.border_radius = 0;
        frame->flags &= ~(ui_Flags)ui_Flag_DRAW_BACKGROUND;
        if (!(frame->flags & ui_Flag_FOCUSED)) frame->flags &= ~(ui_Flags)ui_Flag_DRAW_BORDER;
        table.list.box->flags &= ~(ui_Flags)ui_Flag_SCROLL_X;

        ui_Box *scroll_bar = table.list.box->next_sibling;
        bool scroll_bar_takes_width = scroll_bar != 0 && !(scroll_bar->flags & ui_Flag_FLOATING);
        if (scroll_bar_takes_width) UI_PARENT(ui, headers_row) ui_push(ui, 0, 0)->size[ui_X] = scroll_bar->size[ui_X];

        bool window_is_resized = memcmp(ui->window_size, ui->root->rectangle.size, sizeof ui->window_size) != 0;
        bool rows_may_get_shorter = window_is_resized && box->compactness >= base_ui__table_becomes_list_at;
        if (rows_may_get_shorter) {
            ui_Text_Measurement line = base_ui_measure_text(ui, "M", (ui_Style){ .font_size = metrics->font_size }, 0);
            f32 row_height = line.size[ui_Y] + 2.f * metrics->list_row_padding_vertical;
            u32 rows_in_window = (u32)(ui->window_size[ui_Y] / row_height) + 2;
            u32 row_count_to_build = MIN(rows_in_window, (u32)BASE_UI_MAX_ROWS_IN_VIEW);
            table.list.end_row_to_build = MIN(MAX(table.list.end_row_to_build, table.list.first_row_to_build + row_count_to_build), row_count);
        }
    }
    return table;
}

static ui_Box *base_ui_table_cell(ui_State *ui, Base_UI_Table *table, const char *format, ...) {
    assert(table->row != 0);
    u32 column_index = table->row_cell_count;
    assert(column_index < table->column_count);
    table->row_cell_count += 1;

    va_list arguments;
    va_start(arguments, format);
    char text[256] = {0};
    (void)small_vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);

    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const Base_UI_Column *column = &table->columns[column_index];
    ui_Box *cell = 0;
    UI_PARENT(ui, table->row) {
        cell = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT | ui_Flag_CLIP_TO_PARENT, "%s###", text);
        cell->size[ui_X] = base_ui__table_cell_width(column, column_index == 0);
        cell->shown_until = table->column_shown_until[column_index];
        cell->style.font_size = metrics->font_size;
        cell->style.padding[ui_Side_LEFT] = cell->style.padding[ui_Side_RIGHT] = metrics->column_header_padding_left;
        if (column->is_right_aligned) cell->style.child_alignment[ui_X] = ui_Align_END;

        bool is_in_second_line = column_index > 0 && !column->is_less_important && text[0] != 0;
        if (is_in_second_line) {
            u32 length = table->row_second_line_length;
            i32 added = small_snprintf(table->row_second_line + length, sizeof table->row_second_line - length, "%s%s", length > 0 ? " · " : "", text);
            if (length == 0) cell->shared_hash = table->row->key_hash;
            table->row_second_line_length = MIN(length + (u32)added, (u32)sizeof table->row_second_line - 1);
        }

        bool is_last = table->row_cell_count == table->column_count;
        if (is_last && table->row_second_line_length > 0) {
            ui_Box *second = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT | ui_Flag_CLIP_TO_PARENT, "%s###", table->row_second_line);
            second->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            second->shown_from = base_ui__table_becomes_list_at;
            second->shared_hash = table->row->key_hash;
            second->style.font_size = metrics->small_font_size;
            second->style.padding[ui_Side_LEFT] = second->style.padding[ui_Side_RIGHT] = metrics->column_header_padding_left;
            if (!base_ui__row_is_selected(table->row)) second->style.fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY];
        }
    }
    return cell;
}

static Base_UI_List_Row base_ui_table_row(ui_State *ui, Base_UI_Table *table, Base_UI_List_Row_Flags flags, const char *format, ...) {
    assert(table->row == 0 || table->row_cell_count == table->column_count);
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Base_UI_List_Row row = base_ui_list_row(ui, &table->list, flags, BASE_UI_INDEX_NONE, "##%s", key);
    row.box->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
    row.box->stacks_from = base_ui__table_becomes_list_at;
    row.box->style.child_gap = 0;
    for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) {
        bool is_vertical = side == ui_Side_TOP || side == ui_Side_BOTTOM;
        row.box->style.padding[side] = is_vertical ? base_ui_theme->metrics.list_row_padding_vertical : 0;
    }
    table->row = row.box;
    table->row_cell_count = 0;
    table->row_second_line_length = 0;
    table->row_second_line[0] = 0;
    return row;
}

static ui_Box *base_ui_tab_toolbar(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);
    va_end(arguments);

    bool pressed_down = !!(box->flags & ui_Flag_HELD_OVER);
    ui_Style style = {
        .font_size = base_ui_theme->metrics.small_font_size,
        .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.tab_toolbar_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.tab_toolbar_padding_top, [ui_Side_RIGHT] = base_ui_theme->metrics.tab_toolbar_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.tab_toolbar_padding_bottom },
        .child_gap = base_ui_theme->metrics.tab_toolbar_gap,
        .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER },
        .bg_color = pressed_down ? base_ui_theme->colors[Base_UI_Color_TAB_TOOLBAR_PRESSED] : base_ui_theme->colors[Base_UI_Color_TAB_TOOLBAR],
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
        .border_color = base_ui_theme->colors[Base_UI_Color_TAB_TOOLBAR_BORDER],
        .text_double_color = base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT],
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_toolbar_radius,
    };
    box->style = style;
    if (selected || pressed_down) box->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}

static ui_Box *base_ui_control_columns(ui_State *ui) {
    ui_Style style = { .child_gap = base_ui_theme->metrics.window_content_gap };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &style, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

META(allow_ignored_result)
static ui_Box *base_ui__labelv(ui_State *ui, const ui_Style *style, const char *format, va_list arguments) {
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT, &box_last_frame, format, arguments);
    box->style = *style;
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}

static ui_Box *base_ui_level(ui_State *ui, const Base_UI_Level *level, ui_Axis axis, const char *format, ...) {
    assert(level->text != 0);

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    box->style.child_gap = metrics->form_label_gap;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    box->style.child_alignment[cross_axis] = ui_Align_CENTER;
    box->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    const u32 *colors = base_ui_theme->colors;
    UI_PARENT(ui, box) {
        enum { CRITICAL_COLOR = (i32)0xe5484dff, ATTENTION_COLOR = (i32)0xd99a00ff };
        u32 fill_color = colors[Base_UI_Color_TEXT_SECONDARY];
        f32 fraction = CLAMP(level->fraction, 0, 1.f);
        f32 badness = level->low_is_bad ? -fraction : fraction;
        f32 attention_badness = level->low_is_bad ? -level->attention_fraction : level->attention_fraction;
        bool needs_attention = level->attention_fraction > 0 && badness >= attention_badness;
        if (needs_attention) fill_color = (u32)ATTENTION_COLOR;
        f32 critical_badness = level->low_is_bad ? -level->critical_fraction : level->critical_fraction;
        bool is_critical = level->critical_fraction > 0 && badness >= critical_badness;
        if (is_critical) fill_color = (u32)CRITICAL_COLOR;

        enum { BAR_LENGTH = 120, BAR_LENGTH_MIN = 48, BAR_THICKNESS = 8 };
        ui_Style bar_style = {
            .bg_color = colors[Base_UI_Color_PROGRESS_TRACK_TOP],
            .border_color = colors[Base_UI_Color_PROGRESS_TRACK_BORDER],
            .border_width = 1.f,
            .padding = { 1.f, 1.f, 1.f, 1.f },
            .child_alignment = META(partial) { [ui_Y] = axis == ui_Y ? ui_Align_END : ui_Align_START },
        };
        ui_Box *bar = ui_push_styled(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER, &bar_style, 0);
        bar->size[axis] = (ui_Size){ .kind = ui_Size_Kind_SHRINK, .value = BAR_LENGTH, .min = BAR_LENGTH_MIN };
        bar->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = BAR_THICKNESS };
        static const f32 bar_leaves_at = 0.5f;
        bar->shown_until = bar_leaves_at;
        UI_PARENT(ui, bar) {
            ui_Box *fill = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
            fill->style.bg_color = fill_color;
            fill->size[axis] = (ui_Size){ .kind = ui_Size_Kind_PERCENT, .value = fraction };
            fill->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }

        if (is_critical) {
            f32 icon_size = metrics->font_size;
            base_ui_icon(ui, base_ui_icons.warning, 0, icon_size, icon_size, false)->style.fg_color = fill_color;
        }

        ui_Style text_style = { .font_size = metrics->font_size, .fg_color = colors[Base_UI_Color_TEXT] };
        ui_push_styled(ui, ui_Flag_DRAW_TEXT, &text_style, "%s###", level->text);
    }
    return box;
}

static ui_Box *base_ui_label(ui_State *ui, const ui_Style *style, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__labelv(ui, style, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_source_list_header(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style style = {
        .font_size = metrics->source_list_header_font_size,
        .font_weight = 700.f,
        .padding = META(partial) { [ui_Side_LEFT] = metrics->source_list_header_padding_left, [ui_Side_TOP] = metrics->source_list_header_padding_top, [ui_Side_BOTTOM] = metrics->source_list_header_padding_bottom },
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY],
        .text_double_color = base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT],
    };
    ui_Box *box = base_ui__labelv(ui, &style, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_control_column(ui_State *ui) {
    ui_Style style = { .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER } };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y, &style, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Box *base_ui_content_view(ui_State *ui) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style style = {
        .padding = {
            [ui_Side_LEFT] = metrics->window_content_padding_horizontal,
            [ui_Side_TOP] = metrics->window_content_padding_top,
            [ui_Side_RIGHT] = metrics->window_content_padding_horizontal,
            [ui_Side_BOTTOM] = metrics->window_content_padding_bottom,
        },
        .child_gap = metrics->window_content_gap,
    };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y, &style, 0);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static ui_Box *base_ui_form(ui_State *ui) {
    static struct {
        u64 frame_id;
        u32 count;
    } forms;
    if (forms.frame_id != ui->frame_id) forms.count = 0;
    forms.frame_id = ui->frame_id;
    forms.count += 1;
    assert(forms.count < BASE_UI_FIRST_MENU_KEY_SIZE_GROUP);

    ui_Style style = { .child_gap = base_ui_theme->metrics.window_content_gap };
    ui_Box *form = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y, &style, 0);
    form->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    form->user_data = (u64)forms.count << 8;
    return form;
}

static ui_Box *base_ui_form_note(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Style style = { .font_size = base_ui_theme->metrics.small_font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY] };
    ui_Box *note = base_ui__labelv(ui, &style, format, arguments);
    va_end(arguments);
    note->flags |= ui_Flag_WRAP_TEXT;
    note->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return note;
}

static ui_Box *base_ui_form_row(ui_State *ui, const char *format, ...) {
    u32 form_number = (u32)(ui->current_parent->user_data >> 8);
    bool is_directly_in_form = form_number > 0 && form_number < BASE_UI_FIRST_MENU_KEY_SIZE_GROUP;
    assert(is_directly_in_form);
    bool has_lines_between_rows = (Base_UI_Draw)(ui->current_parent->user_data & 0xff) == Base_UI_Draw_LINES_BETWEEN_ROWS;

    ui_Style row_style = { .child_alignment = META(partial) { [ui_Y] = ui_Align_BASELINE } };
    ui_Box *row = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &row_style, 0);
    row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    static const f32 labels_move_above_at = 0.8f;
    row->stacks_from = labels_move_above_at;
    row->compactness_group = form_number;

    ui_Box *content = 0;
    UI_PARENT(ui, row) {
        va_list arguments;
        va_start(arguments, format);
        char label_text[UI_MAX_STRING_LENGTH] = {0};
        (void)small_vsnprintf(label_text, sizeof label_text, format, arguments);
        va_end(arguments);

        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        ui_Style label_style = { .font_size = metrics->font_size, .child_alignment = META(partial) { [ui_X] = has_lines_between_rows ? ui_Align_START : ui_Align_END }, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT] };
        ui_Box *label_beside = ui_push_styled(ui, ui_Flag_DRAW_TEXT, &label_style, "%s###", label_text);
        label_beside->shown_until = labels_move_above_at;

        Platform *platform = ui->user_data;
        bool has_label = label_beside->display_string[0] != 0;
        bool lines_up_with_labels = has_label || !platform->frame.main_pointer_is_finger;
        if (lines_up_with_labels) label_beside->size_group[ui_X] = form_number;
        if (has_label) {
            label_beside->style.padding[ui_Side_RIGHT] = metrics->form_label_gap;
            label_style.padding[ui_Side_BOTTOM] = metrics->form_label_gap;
            label_style.child_alignment[ui_X] = ui_Align_START;
            ui_Box *label_above = ui_push_styled(ui, ui_Flag_DRAW_TEXT, &label_style, "%s###", label_beside->display_string);
            label_above->shown_from = labels_move_above_at;
            label_beside->shared_hash = label_above->shared_hash = form_number;
        }

        ui_Style content_style = { .child_gap = metrics->radio_button_stack_gap };
        content = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y, &content_style, 0);
        content->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    }
    return content;
}

static Base_UI_Group base_ui_group(ui_State *ui, bool *is_open, const char *note, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char name[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(name, sizeof name, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    bool is_for_finger = platform->frame.main_pointer_is_finger;
    Base_UI_Group group = {0};
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Style box_style = { .child_gap = metrics->form_label_gap_above };
    group.box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y, &box_style, 0);
    group.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    UI_PARENT(ui, group.box) {
        if (is_open != 0) {
            group.title = base_ui_disclosure(ui, is_open, "%s", name);
        } else {
            ui_Style title_style = { .font_size = metrics->small_font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT] };
            group.title = base_ui_label(ui, &title_style, "%s", name);
        }

        bool shows_content = is_open == 0 || *is_open;
        if (shows_content) {
            if (is_for_finger) {
                group.content = base_ui_form(ui);
                group.content->user_data |= (u64)Base_UI_Draw_LINES_BETWEEN_ROWS;
            } else {
                ui_Box *frame = base_ui_group_box(ui);
                frame->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                UI_PARENT(ui, frame) group.content = base_ui_form(ui);
            }
            if (note != 0) (void)base_ui_form_note(ui, "%s###", note);
        }
    }
    return group;
}

static ui_Box *base_ui_group_box(ui_State *ui) {
    f32 padding = base_ui_theme->metrics.group_box_padding;
    ui_Style style = {
        .padding = { [ui_Side_LEFT] = padding, [ui_Side_TOP] = padding, [ui_Side_RIGHT] = padding, [ui_Side_BOTTOM] = padding },
        .child_gap = base_ui_theme->metrics.window_content_gap,
        .bg_color = base_ui_theme->colors[Base_UI_Color_TAB_VIEW],
        .border_color = base_ui_theme->colors[Base_UI_Color_TAB_VIEW_BORDER],
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_view_radius,
    };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, &style, 0);
    box->user_data = (u64)Base_UI_Material_Part_PANEL << 48;
    return box;
}

static ui_Box *base_ui_tab_view(ui_State *ui) {
    f32 content_padding = base_ui_theme->metrics.tab_view_content_padding;
    ui_Style style = {
        .padding = {
            [ui_Side_LEFT] = content_padding,
            [ui_Side_TOP] = base_ui_theme->metrics.tab_view_padding_top,
            [ui_Side_RIGHT] = content_padding,
            [ui_Side_BOTTOM] = content_padding,
        },
        .child_gap = content_padding,
        .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER },
        .bg_color = base_ui_theme->colors[Base_UI_Color_TAB_VIEW],
        .border_color = base_ui_theme->colors[Base_UI_Color_TAB_VIEW_BORDER],
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.tab_view_radius,
    };
    ui_Box *box = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, &style, 0);
    box->user_data = (u64)Base_UI_Draw_TAB_VIEW | ((u64)Base_UI_Material_Part_PANEL << 48);
    return box;
}

static ui_Box *base_ui_title_bar(ui_State *ui) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    f32 bar_height = metrics->title_bar_height;

    const u32 *colors = base_ui_theme->colors;
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_active = frame->window_is_focused;
    u32 glyph_color = is_active ? colors[Base_UI_Color_WINDOW_TITLE] : colors[Base_UI_Color_WINDOW_TITLE_INACTIVE];
    ui_Style bar_style = {
        .bg_color = is_active ? colors[Base_UI_Color_UNIFIED_TOOLBAR_TOP] : colors[Base_UI_Color_MENU_BAR],
        .fg_color = glyph_color,
    };
    ui_Box *bar = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &bar_style, "##base ui title bar");
    bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    bar->user_data = base_ui_gradient_user_data(ui_Y, is_active ? colors[Base_UI_Color_UNIFIED_TOOLBAR_BOTTOM] : colors[Base_UI_Color_MENU_BAR_BOTTOM]);
    base_ui__title_bar.bar = bar;

    UI_PARENT(ui, bar) {
        ui_Box *highlight = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        highlight->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        highlight->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f / ui->scale };
        highlight->style.bg_color = colors[Base_UI_Color_EMBOSS_HIGHLIGHT];

        ui_Box *line = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
        f32 scale_rounded = roundf(ui->scale);
        f32 line_thickness = MAX(1.f, scale_rounded) / ui->scale;
        line->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        line->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_thickness };
        line->style.bg_color = is_active ? colors[Base_UI_Color_UNIFIED_TOOLBAR_LINE] : colors[Base_UI_Color_WINDOW_TITLE_BAR_LINE];
        base_ui__title_bar.line = line;

        if (BASE_OS == BASE_OS_WINDOWS || BASE_OS == BASE_OS_LINUX) {
            assert(platform->window_title_bar_is_drawn_by_app);
            ui_Box *title_row = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
            title_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            title_row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
            title_row->style.child_alignment[ui_Y] = ui_Align_CENTER;
            UI_PARENT(ui, title_row) {
                enum { ICON_SIZE = 16, ICON_GAP = 6 };
                static struct { u32 *pixels; u32 pixel_capacity; u32 size; bool is_loaded; } app_icon;
                u32 icon_size = (u32)roundf((f32)ICON_SIZE * ui->scale);
                if (app_icon.size != icon_size) {
                    u32 pixel_count = icon_size * icon_size;
                    if (pixel_count > app_icon.pixel_capacity) {
                        app_icon.pixels = arena_make(platform->persistent_arena, pixel_count, u32);
                        app_icon.pixel_capacity = pixel_count;
                    }
                    app_icon.is_loaded = platform_app_icon_rgba8(icon_size, app_icon.pixels);
                    app_icon.size = icon_size;
                }

                f32 padding = metrics->window_title_bar_padding_horizontal;
                ui_Box *leading_space = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                leading_space->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = app_icon.is_loaded ? padding + (f32)(ICON_SIZE + ICON_GAP) : padding };
                leading_space->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
                leading_space->style.padding[ui_Side_LEFT] = padding;
                leading_space->style.child_alignment[ui_Y] = ui_Align_CENTER;
                base_ui__title_bar.icon = app_icon.is_loaded ? leading_space : 0;
                if (app_icon.is_loaded) {
                    GPU_Texture description = {
                        .key = 0x62617365696b6f6eull,
                        .width = icon_size,
                        .height = icon_size,
                        .format = GPU_Texture_Format_RGBA8,
                        .pixels = { .data = app_icon.pixels, .size = icon_size * icon_size * sizeof *app_icon.pixels },
                    };
                    GPU_Texture_Id texture = gpu_texture_id(platform, &description);
                    UI_PARENT(ui, leading_space) {
                        ui_Box *icon = ui_push(ui, ui_Flag_CLIP_TO_PARENT, 0);
                        icon->size[ui_X] = icon->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)ICON_SIZE };
                        icon->user_data = (u64)Base_UI_Draw_TEXTURE | ((u64)texture << 8);
                    }
                }

                ui_Style title_style = {
                    .font_size = metrics->font_size,
                    .fg_color = glyph_color,
                    .text_double_color = is_active ? colors[Base_UI_Color_EMBOSS_HIGHLIGHT] : 0,
                };
                ui_Box *title = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &title_style, "%s###base ui title bar title", platform->window_name);
                title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };

                Icon_Id maximise_icon = frame->window_is_maximised ? base_ui_icons.title_bar_restore : base_ui_icons.title_bar_maximise;
                struct { Window_Button kind; Icon_Id icon; ui_Box **box; const char *key; } buttons[] = {
                    { .kind = Window_Button_MINIMISE, .icon = base_ui_icons.title_bar_minimise, .box = &base_ui__title_bar.button_minimise, .key = "minimise" },
                    { .kind = Window_Button_MAXIMISE, .icon = maximise_icon, .box = &base_ui__title_bar.button_maximise, .key = "maximise" },
                    { .kind = Window_Button_CLOSE, .icon = base_ui_icons.title_bar_close, .box = &base_ui__title_bar.button_close, .key = "close" },
                };
                for (u32 button_index = 0; button_index < COUNT_OF(buttons); button_index += 1) {
                    ui_Style button_style = { .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER } };
                    ui_Box *button = ui_push_styled(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &button_style, "##base ui title bar %s", buttons[button_index].key);
                    button->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->title_bar_button_width };
                    button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
                    *buttons[button_index].box = button;

                    bool is_held = ui->held_box == button;
                    if (!is_held) button->flags &= ~(ui_Flags)ui_Flag_HELD_OVER;
                    bool is_pressed = !!(button->flags & ui_Flag_HELD_OVER);
                    bool is_hovered = !!(button->flags & ui_Flag_HOVERED) || is_pressed;
                    bool is_close = buttons[button_index].kind == Window_Button_CLOSE;
                    if (is_hovered) {
                        button->flags |= ui_Flag_DRAW_BACKGROUND;
                        button->style.bg_color = is_close ? colors[Base_UI_Color_TITLE_BAR_CLOSE_BUTTON_HOVERED] : base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN][Base_UI_Material_Color_BASE];
                        Base_UI_Material_Part part = is_close ? Base_UI_Material_Part_BOX_COLOR : Base_UI_Material_Part_PLAIN;
                        button->user_data = (u64)part << 48;
                    }
                    bool glyph_is_on_red = is_close && is_hovered;
                    u32 button_glyph_color = glyph_is_on_red ? colors[Base_UI_Color_SELECTION_TEXT] : glyph_color;
                    bool glyph_is_embossed = is_active;
                    f32 glyph_size = metrics->title_bar_glyph_size;
                    UI_PARENT(ui, button) base_ui_icon(ui, buttons[button_index].icon, 0, glyph_size, glyph_size, glyph_is_embossed)->style.fg_color = button_glyph_color;

                    if (button->flags & ui_Flag_CLICKED) platform->window_button_clicked = buttons[button_index].kind;
                }
            }
        }
    }
    return bar;
}

static ui_Box *base_ui_toolbar(ui_State *ui, ui_Axis axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);

    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    box->style.padding[ui_side_start(axis)] = box->style.padding[ui_side_end(axis)] = metrics->toolbar_padding_horizontal;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    box->style.padding[ui_side_start(cross_axis)] = metrics->toolbar_padding_top;
    box->style.padding[ui_side_end(cross_axis)] = metrics->toolbar_padding_bottom;
    box->style.child_gap = metrics->toolbar_gap;
    box->style.child_alignment[cross_axis] = ui_Align_CENTER;
    box->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

enum { BASE_UI_MAX_TOOLBAR_MORE_ROWS = 64 };
enum { BASE_UI_PICK_ONE_SELECTED_MAX = 0xffffff };
_Static_assert(UI_MAX_BOX_SLOTS <= 1 << 16, "a pick one keeps the index of its labels box in 16 bits of user_data");
static ui_Box *base_ui__toolbar_more_row_buttons[BASE_UI_MAX_TOOLBAR_MORE_ROWS];

static struct {
    ui_Box *box;
    u32 choice;
    u64 frame_id;
} base_ui__pick_one_from_more_menu;

static ui_Box *base_ui__pick_one_labels(ui_State *ui, const ui_Box *box) {
    bool is_pick_one = (Base_UI_Draw)(box->user_data & 0xff) == Base_UI_Draw_PICK_ONE;
    return is_pick_one ? &ui->boxes[(box->user_data >> 32) & 0xffff] : 0;
}

static Base_UI_Toolbar base_ui_toolbar_begin(ui_State *ui, ui_Axis axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Base_UI_Toolbar toolbar = { .box = base_ui_toolbar(ui, axis, "%s", key) };
    UI_PARENT(ui, toolbar.box) toolbar.more = base_ui_menu_pull_down_begin(ui, "###more %s", key);
    ui_Box *more_button = toolbar.more.popup.button;
    bool row_is_chosen = !!(more_button->flags & ui_Flag_CLICKED);
    if (row_is_chosen) ui->clicked_box = base_ui__toolbar_more_row_buttons[toolbar.more.popup.chosen_item];
    const Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
    u32 submenu_row = menu->levels[1].parent_item;
    bool submenu_choice_is_new = menu->frame_id_of_choice == ui->frame_id;
    bool choice_is_in_submenu = submenu_choice_is_new && menu->chosen_chain_id == toolbar.more.chain_id * 31 + submenu_row + 1;
    if (choice_is_in_submenu) {
        base_ui__pick_one_from_more_menu.box = base_ui__toolbar_more_row_buttons[submenu_row];
        base_ui__pick_one_from_more_menu.choice = menu->chosen_item_in_level;
        base_ui__pick_one_from_more_menu.frame_id = ui->frame_id;
    }

    more_button->user_data = (u64)Base_UI_Material_Part_PLAIN << 48;
    for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) more_button->style.padding[side] = base_ui_theme->push_button_style.padding[side];
    (void)base_ui__button_icon_box(ui, more_button, 0);
    (void)base_ui__button_icon_large(ui, more_button, base_ui_icons.more);
    if (!toolbar.more.is_open) base_ui_help_tag(ui, more_button, "More");
    return toolbar;
}

static void base_ui_toolbar_end(ui_State *ui, Base_UI_Toolbar *toolbar) {
    ui_Box *more_button = toolbar->more.popup.button;
    ui_move_to_end(more_button);

    f32 lowest_number = UI_NEVER;
    u32 button_count = 0;
    for (int applies = 0; applies < 2; applies += 1) {
        u32 button_index = 0;
        int child_number = 0;
        for (ui_Box *child = toolbar->box->first_child; child != more_button && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
            child_number += 1;
            bool has_label = child->display_string != 0 && child->display_string[0] != 0;
            ui_Box *pick_one_labels = base_ui__pick_one_labels(ui, child);
            bool is_control = pick_one_labels != 0 || !!(child->flags & ui_Flag_CLICKABLE);
            bool can_leave = has_label && is_control;
            int label_number = 0;
            for (ui_Box *label = can_leave && pick_one_labels != 0 ? pick_one_labels->first_child : 0; label != 0 && label_number < UI_MAX_BOX_SLOTS; label = label->next_sibling) {
                label_number += 1;
                if (label->first_child != 0) label->first_child->flags &= ~(ui_Flags)ui_Flag_TRUNCATE_TEXT;
            }
            assert(label_number < UI_MAX_BOX_SLOTS);
            bool is_numbered_by_app = child->shown_until > 0;
            if (applies && can_leave && !is_numbered_by_app) {
                static const f32 buttons_leave_from = 0.9f;
                static const f32 buttons_leave_range = 0.09f;
                u32 buttons_after_count = button_count - 1 - button_index;
                child->shown_until = buttons_leave_from + buttons_leave_range * (f32)buttons_after_count / (f32)button_count;
            }
            if (applies && can_leave) lowest_number = MIN(lowest_number, child->shown_until);
            if (can_leave) button_index += 1;
        }
        assert(child_number < UI_MAX_BOX_SLOTS);
        button_count = button_index;
    }
    more_button->shown_from = lowest_number;
    more_button->shared_hash = more_button->key_hash;
    ui_Box *first_to_leave = lowest_number < UI_NEVER ? toolbar->box->first_child : 0;
    for (u32 i = 0; first_to_leave != 0 && fabsf(first_to_leave->shown_until - lowest_number) > 0 && i < UI_MAX_BOX_SLOTS; i += 1) first_to_leave = first_to_leave->next_sibling;
    if (first_to_leave != 0) first_to_leave->shared_hash = more_button->shared_hash;

    int covered_child_number = 0;
    for (ui_Box *child = toolbar->covering_search_field != 0 ? toolbar->box->first_child : 0; child != 0 && covered_child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
        covered_child_number += 1;
        bool is_covered = child != toolbar->covering_search_field && child != toolbar->covering_search_cancel;
        if (is_covered) child->shown_from = UI_NEVER;
    }
    assert(covered_child_number < UI_MAX_BOX_SLOTS);

    u32 row_count = 0;
    int child_number = 0;
    for (ui_Box *child = toolbar->more.is_open ? toolbar->box->first_child : 0; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
        child_number += 1;
        bool can_be_in_menu = child != more_button && child->display_string != 0 && child->display_string[0] != 0;
        if (can_be_in_menu && !ui_is_shown(child)) {
            assert(row_count < BASE_UI_MAX_TOOLBAR_MORE_ROWS);
            base_ui__toolbar_more_row_buttons[row_count] = child;
            row_count += 1;
            bool is_disabled = !!(child->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
            Base_UI_Menu_Item_Flags row_flags = is_disabled ? Base_UI_Menu_Item_Flag_DISABLED : 0;
            ui_Box *pick_one_labels = base_ui__pick_one_labels(ui, child);
            if (pick_one_labels == 0) (void)base_ui_menu_item(ui, &toolbar->more, row_flags, base_ui_shortcut(0, 0), "%s", child->display_string);
            else {
                Base_UI_Menu choices_menu = base_ui_menu_submenu_begin(ui, &toolbar->more, row_flags, "%s", child->display_string);
                u32 selected = (u32)(child->user_data >> 8) & BASE_UI_PICK_ONE_SELECTED_MAX;
                u32 choice = 0;
                for (ui_Box *label = choices_menu.is_open ? pick_one_labels->first_child : 0; label != 0 && choice < UI_MAX_BOX_SLOTS; label = label->next_sibling) {
                    (void)base_ui_menu_item(ui, &choices_menu, choice == selected ? Base_UI_Menu_Item_Flag_CHECKED : 0, base_ui_shortcut(0, 0), "%s", label->display_string);
                    choice += 1;
                }
                assert(choice < UI_MAX_BOX_SLOTS);
            }
        }
    }
    assert(child_number < UI_MAX_BOX_SLOTS);
    bool has_no_rows = toolbar->more.is_open && row_count == 0;
    if (has_no_rows) base_ui__popup_menu.button = 0;
}

static void base_ui_tree_begin(ui_State *ui, Base_UI_Tree *tree, Base_UI_List_Flags flags, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    u32 selected_row_before = tree->selected_row;
    tree->list = base_ui_list_begin(ui, flags, &tree->selected_row, 0, BASE_UI_INDEX_NONE, "%s", key);
    tree->selection_follows_row = tree->selected_row != selected_row_before;
}

static Base_UI_Tree_Row base_ui_tree_row(ui_State *ui, Base_UI_Tree *tree, u32 item, u32 level, bool *is_open, const char *format, ...) {
    assert(level < BASE_UI_MAX_TREE_LEVELS);
    va_list arguments;
    va_start(arguments, format);
    char label[256] = {0};
    (void)small_vsnprintf(label, sizeof label, format, arguments);
    va_end(arguments);

    Base_UI_List *list = &tree->list;
    u32 row_index = list->row_count;
    tree->last_row_at_level[level] = row_index;
    bool is_selected = tree->selection_follows_row ? row_index == tree->selected_row : item == tree->selected_item;
    if (is_selected) tree->selected_row = row_index;
    Base_UI_List_Row_Flags flags = is_selected ? Base_UI_List_Row_Flag_SELECTED : 0;
    if (is_open != 0) flags |= Base_UI_List_Row_Flag_EXPANDABLE;
    if (is_open != 0 && *is_open) flags |= Base_UI_List_Row_Flag_EXPANDED;
    i32 parent_row = level > 0 ? (i32)tree->last_row_at_level[level - 1] : BASE_UI_INDEX_NONE;
    Base_UI_List_Row list_row = base_ui_list_row(ui, list, flags, parent_row, "%s", label);
    ui_Box *box = list_row.box;
    bool is_pressed = !!(box->flags & ui_Flag_PRESSED_LEFT);
    if (is_pressed) tree->selection_follows_row = false;
    if (is_selected || is_pressed) {
        tree->selected_item = item;
        tree->selected_level = level;
        memcpy(tree->rows_above_selected, tree->last_row_at_level, sizeof tree->rows_above_selected);
    }

    enum { ARROW_WIDTH_FOR_FINGER = 36, ARROW_WIDTH_FOR_MOUSE = 14 };
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    f32 arrow_width = is_for_finger ? (f32)ARROW_WIDTH_FOR_FINGER : (f32)ARROW_WIDTH_FOR_MOUSE;
    ui_Box *arrow = 0;
    bool has_arrow_room = is_open != 0 || !is_for_finger;
    if (has_arrow_room) UI_PARENT(ui, box) {
        if (is_open != 0) arrow = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##tree arrow %x", box->key_hash);
        ui_Box *arrow_room = arrow != 0 ? arrow : ui_push(ui, 0, 0);
        arrow_room->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = arrow_width };
        arrow_room->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    }
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    box->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
    box->style.child_gap = metrics->list_row_gap;
    box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = metrics->list_row_padding_horizontal;
    box->style.padding[ui_Side_TOP] = box->style.padding[ui_Side_BOTTOM] = metrics->list_row_padding_vertical;
    Base_UI_Tree_Row row = { .box = box };
    ui_Style content_style = { .font_size = metrics->font_size, .fg_color = box->style.fg_color, .child_gap = metrics->list_row_gap, .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER } };
    UI_PARENT(ui, box) row.content = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &content_style, 0);
    row.content->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    enum { INDENT_FOR_FINGER = 14, INDENT_FOR_MOUSE = 16, INDENT_LEVELS_MAX = 5 };
    f32 indent = is_for_finger ? (f32)INDENT_FOR_FINGER : (f32)INDENT_FOR_MOUSE;
    box->style.padding[ui_Side_LEFT] += (f32)MIN(level, (u32)INDENT_LEVELS_MAX) * indent;

    if (arrow != 0) {
        bool arrow_is_clicked = !!(arrow->flags & ui_Flag_CLICKED);
        row.is_toggled = arrow_is_clicked || list_row.toggles_expansion;
        row.toggles_all_inside = arrow_is_clicked && frame->key_down[App_Key_ALT];
        f32 closed_turns = is_for_finger ? 0.5f : 0.25f;
        f32 open_turns = is_for_finger ? 0.75f : 0.5f;
        u64 arrow_animation_id = arrow->key_hash;
        if (row.is_toggled) {
            f32 shown_turns = animate_get(&base_ui__animations, arrow_animation_id, *is_open ? open_turns : closed_turns);
            *is_open = !*is_open;
            animate_start(&base_ui__animations, arrow_animation_id, shown_turns, *is_open ? open_turns : closed_turns, base_ui_theme->disclosure_triangle_curve);
            Base_UI_List_State *state = list->state;
            if (state->keyboard_row_built == (i32)row_index) state->keyboard_row_flags ^= Base_UI_List_Row_Flag_EXPANDED;
            bool hides_selected_row = !*is_open && level < tree->selected_level && tree->rows_above_selected[level] == row_index;
            if (hides_selected_row) {
                tree->selected_item = item;
                tree->selection_follows_row = false;
                ui_request_frame(ui, 0);
            }
        }

        f32 arrow_turns = animate_get(&base_ui__animations, arrow_animation_id, *is_open ? open_turns : closed_turns);
        bool arrow_looks_open = arrow_turns > 0.5f * (closed_turns + open_turns);
        f32 icon_width = arrow_looks_open ? metrics->disclosure_triangle_breadth : metrics->disclosure_triangle_length;
        f32 icon_height = arrow_looks_open ? metrics->disclosure_triangle_length : metrics->disclosure_triangle_breadth;
        if (is_for_finger) icon_width = icon_height = metrics->menu_check_mark_height;
        arrow->style.child_alignment[ui_X] = arrow->style.child_alignment[ui_Y] = ui_Align_CENTER;
        UI_PARENT(ui, arrow) {
            ui_Box *arrow_icon = base_ui_icon(ui, is_for_finger ? base_ui_icons.chevron_left : base_ui_icons.triangle, arrow_turns, icon_width, icon_height, false);
            const u32 *colors = base_ui_theme->colors;
            bool has_plain_text = box->style.fg_color == colors[Base_UI_Color_TEXT];
            u32 arrow_color = arrow->flags & ui_Flag_HELD_OVER ? colors[Base_UI_Color_DISCLOSURE_TRIANGLE_PRESSED] : colors[Base_UI_Color_DISCLOSURE_TRIANGLE];
            arrow_icon->style.fg_color = has_plain_text ? arrow_color : box->style.fg_color;
        }
        if (is_for_finger) ui_move_to_end(arrow);
    }
    return row;
}

static void base_ui_tree_row_labels(ui_State *ui, Base_UI_Tree_Row row, Icon_Id icon, const char *second_line, const char *end_text) {
    base_ui__row_labels(ui, row.content, row.box->display_string, icon, second_line, end_text, base_ui__row_is_selected(row.box));
}

static bool base_ui__choice_looks_selected(ui_State *ui, ui_Box *box, bool selected) {
    ui_Box *pressed_box = ui->pressed_box;
    bool sibling_is_pressed = pressed_box != 0 && pressed_box != box && pressed_box->parent == box->parent;
    sibling_is_pressed = sibling_is_pressed && !(pressed_box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool press_is_over_box = pressed_box == box || !!(box->flags & ui_Flag_HELD_OVER);
    bool is_pressed = press_is_over_box && !disabled;
    bool is_selected_or_pressed = selected || is_pressed;
    return is_selected_or_pressed && !sibling_is_pressed;
}

static bool base_ui_choice(ui_State *ui, ui_Box *box, bool selected) {
    bool looks_selected = base_ui__choice_looks_selected(ui, box, selected);
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    if (looks_selected && !disabled) base_ui__selection_moves_to(box);
    return looks_selected;
}

static ui_Box *base_ui__segmentv(ui_State *ui, bool selected, bool is_inset, const char *format, va_list arguments) {
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_DRAW_TEXT | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);

    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool selected_after_press = base_ui__choice_looks_selected(ui, box, selected);
    bool looks_pushed_in = selected_after_press || (box->flags & ui_Flag_HELD_OVER);
    box->style = base_ui_theme->push_button_style;
    box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.segment_padding_horizontal;
    ui_Text_Measurement line_measurement = base_ui_measure_text(ui, "Mg", box->style, 0);
    f32 text_segment_height = line_measurement.size[ui_Y] + ui__padding_on_both_sides(box->style, ui_Y);
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = text_segment_height };
    if (ui__child_axis(box->parent) == ui_Y) box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    bool is_selected = selected_after_press && !disabled;
    base_ui__push_button_colors_set(box, is_inset || is_selected ? Base_UI_Push_Button_Look_INSET : Base_UI_Push_Button_Look_PLAIN, looks_pushed_in);
    bool is_pushed_in = is_inset && looks_pushed_in && !disabled;
    is_pushed_in = is_pushed_in || is_selected;
    Base_UI_Material_Part part = is_pushed_in ? Base_UI_Material_Part_INSET : Base_UI_Material_Part_PLAIN;
    box->user_data = (u64)Base_UI_Draw_SEGMENT | ((u64)is_pushed_in << 8) | ((u64)part << 48);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    bool selection_moves = is_selected && !is_inset;
    if (selection_moves) base_ui__selection_moves_to(box);
    return box;
}

static ui_Box *base_ui_segment(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__segmentv(ui, selected, false, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_segment_inset(ui_State *ui, bool selected, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = base_ui__segmentv(ui, selected, true, format, arguments);
    va_end(arguments);
    return box;
}

static ui_Box *base_ui_segmented_control(ui_State *ui, ui_Axis axis) {
    ui_Box *box = ui_push(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, 0);
    box->style.child_gap = -base_ui_theme->push_button_style.border_width;
    return box;
}

static void base_ui_choice_labels(ui_State *ui, const Base_UI_Choice_Slot *slot) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    ui_Box *box = slot->box;
    const Base_UI_Choice *choice = slot->choice;
    switch (slot->place) {
        case Base_UI_Choice_Place_SEGMENT: {
            Base_UI_Button_Icon content = base_ui__button_icon_and_labels(ui, box, slot->icon, choice->label_short, true);
            content.label->shared_hash = slot->shared_hash;
            if (content.label_short != 0) content.label_short->shared_hash = slot->shared_hash;
            if (content.icon != 0) {
                content.icon->shown_from = base_ui__label_leaves_at;
                content.icon_large->shared_hash = slot->shared_hash;
            }
            if (ui__child_axis(box->parent) == ui_Y) box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        } break;
        case Base_UI_Choice_Place_BUTTON:
        case Base_UI_Choice_Place_BUTTON_WIDTH:
        case Base_UI_Choice_Place_MENU_ROW: {
            ui_Box *label = 0;
            UI_PARENT(ui, box) label = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, "%s###", choice->label);
            label->style.font_size = metrics->font_size;
            label->shared_hash = slot->shared_hash;
        } break;
        case Base_UI_Choice_Place_SIDEBAR_NARROW: {
            (void)base_ui__button_icon_box(ui, box, 0);
            if (slot->icon != 0) base_ui__button_icon_large(ui, box, slot->icon)->shared_hash = slot->shared_hash;
            box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        } break;
        case Base_UI_Choice_Place_SIDEBAR:
        case Base_UI_Choice_Place_BAR: {
            ui_Size width = box->size[ui_X];
            Platform *platform = ui->user_data;
            bool is_bar = slot->place == Base_UI_Choice_Place_BAR;
            bool is_stacked = is_bar && platform->frame.main_pointer_is_finger;
            bool label_stays = is_stacked || !is_bar;
            Base_UI_Button_Icon content = base_ui__button_icon_and_labels(ui, box, slot->icon, is_bar ? choice->label_short : 0, !label_stays);
            if (!is_bar) box->style.child_alignment[ui_X] = ui_Align_START;
            if (!is_bar && content.icon != 0) content.icon->shared_hash = slot->shared_hash;
            if (is_stacked) box->style.child_gap = metrics->tab_toolbar_gap;
            box->size[ui_X] = width;
            bool aligns_icon = content.icon != 0 && label_stays;
            if (aligns_icon) base_ui__icon_align(box, content.icon, is_stacked);
        } break;
        case Base_UI_Choice_Place_RADIO_ROW: UI_PARENT(ui, box) {
            ui_Style label_style = { .font_size = metrics->font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT] };
            ui_Box *label = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_WRAP_TEXT, &label_style, "%s###", choice->label);
            label->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            if (choice->explanation != 0) (void)base_ui_form_note(ui, "%s###", choice->explanation);
        } break;
        default: unreachable;
    }
}

static Base_UI_Pick_One base_ui_pick_one_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, ui_Axis axis, const char *format, ...) {
    assert(choice_count > 0);
    assert(choice_count <= BASE_UI_PICK_ONE_SELECTED_MAX);
    assert(*selected < choice_count);

    va_list arguments;
    va_start(arguments, format);
    Base_UI_Pick_One pick_one = { .box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X, 0, format, arguments) };
    va_end(arguments);
    enum { PLACES_PER_CHOICE = 3, BUTTON_SLOT_COUNT = 1 };
    Platform *platform = ui->user_data;
    pick_one.slots = arena_make(platform->frame_arena, PLACES_PER_CHOICE * (size_t)choice_count + BUTTON_SLOT_COUNT, Base_UI_Choice_Slot);
    pick_one.selected_before = *selected;
    ui_Box *box = pick_one.box;
    bool is_chosen_in_more_menu = base_ui__pick_one_from_more_menu.box == box && base_ui__pick_one_from_more_menu.frame_id == ui->frame_id;
    if (is_chosen_in_more_menu) *selected = base_ui__pick_one_from_more_menu.choice;

    bool every_choice_has_icon = true;
    for (u32 i = 0; i < choice_count; i += 1) every_choice_has_icon = every_choice_has_icon && choices[i].icon != 0;

    enum { SEGMENT_COUNT_MAX = 7 };
    bool has_segments = choice_count <= SEGMENT_COUNT_MAX;
    static const f32 icons_leave_at = 0.7f;
    f32 segments_leave_at = every_choice_has_icon ? icons_leave_at : base_ui__label_leaves_at;

    UI_PARENT(ui, box) {
        const App_Frame_Info *frame = &platform->frame;
        bool arrow_to_previous = frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_UP];
        bool arrow_to_next = frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_DOWN];
        i32 step = (i32)arrow_to_next - (i32)arrow_to_previous;
        bool arrows_are_free = step != 0 && base_ui__popup_menu.button == 0;

        if (has_segments) {
            pick_one.segments = ui_push(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, "##pick one segments %x", box->key_hash);
            pick_one.segments->style.child_gap = -base_ui_theme->push_button_style.border_width;
            pick_one.segments->shown_until = segments_leave_at;
            pick_one.segments->shared_hash = box->key_hash;

            bool segment_is_focused = ui->focused_box != 0 && ui->focused_box->parent == pick_one.segments;
            bool arrow_moves_focus = arrows_are_free && segment_is_focused;
            if (arrow_moves_focus) {
                *selected = (u32)CLAMP((i32)*selected + step, 0, (i32)choice_count - 1);
                ui->focused_box = 0;
            }
            u32 selected_before_press = *selected;
            UI_PARENT(ui, pick_one.segments) {
                for (u32 i = 0; i < choice_count; i += 1) {
                    const Base_UI_Choice *choice = &choices[i];
                    bool is_selected = i == selected_before_press;
                    ui_Box *segment = base_ui_segment(ui, is_selected, "%s###pick one segment %x %u", choice->label, box->key_hash, i);
                    if (!is_selected) segment->flags &= ~(ui_Flags)ui_Flag_FOCUSABLE;
                    bool takes_focus = arrow_moves_focus && is_selected;
                    if (takes_focus) {
                        ui->focused_box = segment;
                        segment->flags |= ui_Flag_FOCUSED;
                    }
                    if (segment->flags & UI_FLAG_PRESSED_OR_CLICKED) *selected = i;
                    (void)base_ui__button_icon_box(ui, segment, 0);
                    pick_one.slots[pick_one.slot_count] = (Base_UI_Choice_Slot){ .box = segment, .choice = choice, .icon = every_choice_has_icon ? choice->icon : 0, .item = i, .place = Base_UI_Choice_Place_SEGMENT, .shared_hash = box->key_hash + 1 + i, .is_selected = is_selected };
                    pick_one.slot_count += 1;
                }
            }
        }

        bool button_is_focused = ui->focused_box != 0 && ui->focused_box->parent == box;
        if (arrows_are_free && button_is_focused) *selected = (u32)CLAMP((i32)*selected + step, 0, (i32)choice_count - 1);

        pick_one.popup = base_ui_popup_begin(ui, selected, choice_count, ui_Y, "##pick one button %x", box->key_hash);
        pick_one.button = pick_one.popup.button;
        pick_one.button->shown_from = has_segments ? segments_leave_at : 0;
        pick_one.button->shared_hash = box->key_hash;

        for (u32 row_number = 0; row_number <= choice_count + 1 && base_ui_popup_row(ui, &pick_one.popup); row_number += 1) {
            u32 item = pick_one.popup.item;
            Base_UI_Choice_Slot slot = { .box = ui->current_parent, .choice = &choices[item], .icon = choices[item].icon, .item = item, .place = Base_UI_Choice_Place_MENU_ROW, .is_selected = item == *selected };
            if (pick_one.popup.is_button_content) {
                slot.place = Base_UI_Choice_Place_BUTTON;
                slot.shared_hash = box->key_hash + 1 + item;
                ui_Box *column = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
                UI_PARENT(ui, column) {
                    slot.box = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                    slot.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    pick_one.labels = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_SCROLL_Y, 0);
                }
            }
            pick_one.slots[pick_one.slot_count] = slot;
            pick_one.slot_count += 1;
            pick_one.popup.previous_row = 0;
        }
        pick_one.labels->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED };
        UI_PARENT(ui, pick_one.labels) for (u32 i = 0; i < choice_count; i += 1) {
            pick_one.slots[pick_one.slot_count] = (Base_UI_Choice_Slot){ .box = ui_push(ui, ui_Flag_CHILD_AXIS_X, "%s###", choices[i].label), .choice = &choices[i], .icon = choices[i].icon, .item = i, .place = Base_UI_Choice_Place_BUTTON_WIDTH };
            pick_one.slot_count += 1;
        }
        box->user_data = (u64)Base_UI_Draw_PICK_ONE | ((u64)*selected << 8) | ((u64)(pick_one.labels - ui->boxes) << 32);

        bool has_name = box->display_string[0] != 0;
        bool shows_name = has_name && pick_one.popup.item_count == 0;
        if (shows_name) base_ui_help_tag(ui, pick_one.button, "%s", box->display_string);
    }

    pick_one.changed = *selected != pick_one.selected_before;
    return pick_one;
}

static void base_ui_pick_one_end(ui_State *ui, Base_UI_Pick_One *pick_one) {
    u32 slot_count = pick_one->slot_count;
    for (u32 i = 0; i < slot_count; i += 1) {
        const Base_UI_Choice_Slot *slot = &pick_one->slots[i];
        bool is_type_selected = slot->place == Base_UI_Choice_Place_MENU_ROW && base_ui__type_select_matches(ui->frame_id, slot->choice->label);
        if (is_type_selected) base_ui__popup_menu.levels[0].highlighted_item = (i32)slot->item;
    }
}

static bool base_ui__parent_is_in_front(ui_State *ui) {
    ui_Box *layer = ui->current_parent;
    for (int i = 0; layer != 0 && !(layer->flags & ui_Flag_KEEPS_TAB_INSIDE) && i < UI_MAX_BOX_SLOTS; i += 1) layer = layer->parent;
    return layer == base_ui__dialog_in_front;
}

static Base_UI_Tabs base_ui_tabs_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char name[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(name, sizeof name, format, arguments);
    va_end(arguments);

    u32 selected_before = *selected;
    bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool control_tab_is_pressed = frame->key_pressed[App_Key_TAB] && frame->key_down[App_Key_CONTROL] && !menu_was_shown_last_frame;
    bool switches_with_control_tab = control_tab_is_pressed && base_ui__parent_is_in_front(ui);
    if (switches_with_control_tab) {
        frame->key_pressed[App_Key_TAB] = false;
        u32 step = frame->key_down[App_Key_SHIFT] ? choice_count - 1 : 1;
        *selected = (*selected + step) % choice_count;
    }

    Base_UI_Tabs tabs = {0};
    if (frame->main_pointer_is_finger) {
        tabs.box = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
        tabs.box->style.child_gap = base_ui_theme->metrics.tab_view_content_padding;
        tabs.box->style.child_alignment[ui_X] = ui_Align_CENTER;
    } else {
        tabs.box = base_ui_tab_view(ui);
    }
    tabs.box->size[ui_X] = tabs.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    UI_PARENT(ui, tabs.box) {
        tabs.bar = base_ui_pick_one_begin(ui, selected, choices, choice_count, ui_X, "%s", name);
        bool segment_was_focused = switches_with_control_tab && ui->focused_box != 0 && ui->focused_box->parent == tabs.bar.segments;
        if (segment_was_focused) {
            ui_Box *segment = tabs.bar.segments->first_child;
            for (u32 i = 0; i < *selected; i += 1) segment = segment->next_sibling;
            ui->focused_box = segment;
        }
        tabs.content = ui_push(ui, ui_Flag_CHILD_AXIS_Y, "##tabs content %x %u", tabs.bar.box->key_hash, *selected);
        tabs.content->size[ui_X] = tabs.content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    }
    tabs.changed = *selected != selected_before;
    return tabs;
}

static void base_ui_tabs_end(ui_State *ui, Base_UI_Tabs *tabs) {
    base_ui_pick_one_end(ui, &tabs->bar);
}

static Base_UI_Panes base_ui_panes(ui_State *ui, u32 *current, Base_UI_Pane *panes, u32 pane_count, ui_Axis axis, const char *format, ...) {
    assert(pane_count >= 2);
    assert(pane_count <= BASE_UI_PANE_COUNT_MAX);
    assert(*current < pane_count);

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_Y, 0, format, arguments);
    va_end(arguments);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    u32 current_before = *current;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    Base_UI_Panes result = { .box = box };
    ui_Box *row = 0;
    ui_Box *back_rows[BASE_UI_PANE_COUNT_MAX] = {0};
    ui_Box *pane_boxes[BASE_UI_PANE_COUNT_MAX] = {0};
    ui_Box *size_boxes[BASE_UI_PANE_COUNT_MAX] = {0};
    UI_PARENT(ui, box) {
        row = ui_push(ui, (ui_Flags)axis, "##panes row %x", box->key_hash);
        row->size[ui_X] = row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        for (u32 i = 0; i < pane_count; i += 1) UI_PARENT(ui, row) {
            ui_Box box_last_frame = {0};
            ui_Box *pane = base_ui__push(ui, (ui_Flags)cross_axis | ui_Flag_CLIP_TO_PARENT, &box_last_frame, "##pane %x %u", box->key_hash, i);
            pane->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            pane_boxes[i] = pane;
            bool was_built_last_frame = box_last_frame.key_hash != 0;
            if (was_built_last_frame) panes[i].is_shown = ui_is_shown(&box_last_frame);
            UI_PARENT(ui, pane) {
                size_boxes[i] = ui_push(ui, 0, 0);
                result.content[i] = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT | ui_Flag_MIN_SIZE_IGNORES_CHILDREN, "##pane content %x %u", box->key_hash, i);
                result.content[i]->size[ui_X] = result.content[i]->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            }
        }

        for (u32 i = 0; i + 1 < pane_count; i += 1) {
            back_rows[i] = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
            back_rows[i]->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, back_rows[i]) {
                ui_Box *padded = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) padded->style.padding[side] = metrics->toolbar_padding_horizontal;
                UI_PARENT(ui, padded) {
                    result.back[i] = base_ui_button_icon(ui, Base_UI_Button_Role_NONE, base_ui_icons.chevron_left, 0, "%s###pane back %x %u", panes[i].label, box->key_hash, i);
                    result.back[i].label->shown_until = 0;
                    if (result.back[i].box->flags & ui_Flag_CLICKED) *current = i;
                }
                base_ui_separator_line(ui, base_ui_theme->colors[Base_UI_Color_TAB_VIEW_BORDER]);
            }
        }
    }
    ui_move_to_end(row);

    u32 first_shown = pane_count;
    u32 last_shown = 0;
    for (u32 i = 0; i < pane_count; i += 1) {
        if (panes[i].is_shown) {
            first_shown = MIN(first_shown, i);
            last_shown = i;
        }
    }
    bool back_is_shown = first_shown > 0 && first_shown < pane_count;
    Platform *platform = ui->user_data;
    const App_Frame_Info *frame = &platform->frame;
    bool back_key_is_pressed = frame->key_pressed[App_Key_LEFT] && app_modifiers_down(frame) == App_Modifier_ALT;
    if (back_is_shown && back_key_is_pressed && base_ui__popup_menu.button == 0) *current = first_shown - 1;
    result.changed = *current != current_before;

    f32 pane_leaves_at[BASE_UI_PANE_COUNT_MAX] = {0};
    bool panes_can_leave = axis == ui_X;
    for (u32 i = 1; panes_can_leave && i < pane_count; i += 1) {
        static const f32 first_pane_leaves_at = 0.8f;
        static const f32 last_pane_leaves_before = 0.9f;
        pane_leaves_at[i] = first_pane_leaves_at + (last_pane_leaves_before - first_pane_leaves_at) * (f32)(i - 1) / (f32)pane_count;
    }

    u32 first = *current;
    u32 last = *current;
    pane_boxes[last]->fills_from = pane_leaves_at[pane_count - 1];
    bool went_back_from_only_pane = first_shown == last_shown && *current < first_shown;
    for (u32 shown_count = 2; shown_count <= pane_count; shown_count += 1) {
        bool has_right = last + 1 < pane_count;
        bool keeps_right = has_right && panes[last + 1].is_shown;
        bool has_left = first > 0;
        bool keeps_left = has_left && panes[first - 1].is_shown;
        bool keeps_only_left = keeps_left && !keeps_right;
        bool prefers_left = keeps_only_left || went_back_from_only_pane;
        bool left_is_possible_and_preferred = has_left && prefers_left;
        bool adds_left = !has_right || left_is_possible_and_preferred;
        u32 added = 0;
        if (adds_left) added = first -= 1;
        else added = last += 1;
        pane_boxes[added]->shown_until = pane_leaves_at[pane_count - shown_count + 1];
        pane_boxes[last]->fills_from = pane_leaves_at[pane_count - shown_count];
    }

    f32 room_left = MAX(pane_boxes[last_shown]->rectangle.size[axis] - panes[last_shown].size_min, 0);
    for (u32 i = 0; i < pane_count; i += 1) {
        ui_move_to_end(pane_boxes[i]);
        bool has_next = i + 1 < pane_count;
        if (has_next) UI_PARENT(ui, row) {
            f32 size_shown = pane_boxes[i]->rectangle.size[axis];
            f32 size = size_shown;
            f32 size_max = MAX(size_shown + room_left, panes[i].size_min);
            ui_Box *divider = base_ui_split_divider(ui, &size, panes[i].size_min, size_max, axis, "##pane divider %x %u", box->key_hash, i);
            f32 left_leaves_at = pane_boxes[i]->shown_until;
            f32 right_leaves_at = pane_boxes[i + 1]->shown_until;
            bool only_one_leaves = !(left_leaves_at > 0) || !(right_leaves_at > 0);
            divider->shown_until = only_one_leaves ? MAX(left_leaves_at, right_leaves_at) : MIN(left_leaves_at, right_leaves_at);
            bool size_was_changed = fabsf(size - size_shown) > 0;
            if (size_was_changed) {
                for (u32 shown = first_shown; shown < last_shown; shown += 1) panes[shown].size = pane_boxes[shown]->rectangle.size[axis];
                panes[i].size = size;
            }

            back_rows[i]->shown_from = panes_can_leave && i < *current ? left_leaves_at : UI_NEVER;
            back_rows[i]->shown_until = right_leaves_at;
        }
    }

    for (u32 i = 0; i < pane_count; i += 1) {
        bool is_last = i + 1 == pane_count;
        f32 size = MAX(panes[i].size, panes[i].size_min);
        pane_boxes[i]->size[axis] = (ui_Size){ .kind = is_last ? ui_Size_Kind_GROW_FROM_MINIMUM : ui_Size_Kind_FIT, .max = is_last ? 0 : size };
        size_boxes[i]->size[axis] = (ui_Size){ .kind = ui_Size_Kind_SHRINK, .value = size, .min = panes[i].size_min };
        size_boxes[i]->shown_until = pane_leaves_at[pane_count - 1];
    }
    return result;
}


static Base_UI_Sections base_ui_sections_begin(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, const char *format, ...) {
    assert(choice_count > 0);
    assert(*selected < choice_count);

    va_list arguments;
    va_start(arguments, format);
    ui_Box sections_box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X, &sections_box_last_frame, format, arguments);
    va_end(arguments);
    box->user_data = sections_box_last_frame.user_data;
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    static const f32 becomes_bar_at = 0.8f;
    box->stacks_from = becomes_bar_at;

    bool every_choice_has_icon = true;
    for (u32 i = 0; i < choice_count; i += 1) every_choice_has_icon = every_choice_has_icon && choices[i].icon != 0;

    enum { VERSION_BAR, VERSION_LABELS, VERSION_ICONS, VERSION_COUNT };
    ui_Box *areas[VERSION_COUNT] = {0};
    ui_Box *item_parents[VERSION_COUNT] = {0};

    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const u32 *colors = base_ui_theme->colors;
    Platform *platform = ui->user_data;
    const App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    Base_UI_Sections sections = { .box = box };
    UI_PARENT(ui, box) {
        for (u32 version = 0; version < VERSION_COUNT; version += 1) {
            bool is_bar = version == VERSION_BAR;
            ui_Box *area = ui_push(ui, is_bar ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, 0);
            area->size[is_bar ? ui_X : ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            areas[version] = area;
            f32 labels_leave_at = every_choice_has_icon ? base_ui__label_leaves_at : becomes_bar_at;
            if (is_bar) area->shown_from = becomes_bar_at;
            else area->shown_until = version == VERSION_LABELS ? labels_leave_at : becomes_bar_at;
            if (!is_bar) area->shared_hash = box->key_hash;
            if (version == VERSION_ICONS) area->shown_from = labels_leave_at;
            UI_PARENT(ui, area) {
                bool line_is_first = is_bar && is_for_finger;
                if (line_is_first) base_ui_separator_line(ui, colors[Base_UI_Color_TAB_VIEW_BORDER]);
                if (is_bar) {
                    sections.bar = base_ui_toolbar_begin(ui, ui_X, "##section bar %x", box->key_hash);
                    item_parents[version] = sections.bar.box;
                } else {
                    ui_Box *sidebar = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_SCROLL_Y | ui_Flag_HOVERABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, "##section sidebar %x %u", box->key_hash, version);
                    sidebar->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    enum { SIDEBAR_WIDTH_MIN = 160 };
                    if (version == VERSION_LABELS) sidebar->size[ui_X].min = SIDEBAR_WIDTH_MIN;
                    for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) sidebar->style.padding[side] = metrics->list_row_gap;
                    sidebar->style.bg_color = colors[Base_UI_Color_SOURCE_LIST_TOP];
                    sidebar->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_SOURCE_LIST_BOTTOM]);
                    item_parents[version] = sidebar;
                }
                bool line_is_last = is_bar && !line_is_first;
                if (line_is_last) base_ui_separator_line(ui, colors[Base_UI_Color_TAB_VIEW_BORDER]);
            }
        }

        for (u32 version = VERSION_LABELS; version <= VERSION_ICONS; version += 1) UI_PARENT(ui, areas[version]) {
            ui_Box *sidebar = item_parents[version];
            f32 content_height = sidebar->content_size[ui_Y];
            bool was_measured = content_height > 0;
            if (!was_measured) {
                ui_Style row_style = { .font_size = metrics->font_size };
                ui_Text_Measurement row_measurement = base_ui_measure_text(ui, "Mg", row_style, 0);
                content_height = (f32)choice_count * (row_measurement.size[ui_Y] + 2 * metrics->list_row_padding_vertical);
            }
            f32 view_height = box->rectangle.size[ui_Y] - ui__padding_on_both_sides(sidebar->style, ui_Y);
            bool overflows = content_height > view_height + 0.5f;
            if (overflows) {
                Base_UI_Scroll_Source source = { .view = sidebar };
                base_ui_scroll_bar(ui, &sidebar->scroll_offset[ui_Y], view_height, content_height, source, ui_Y, "##section sidebar scroll bar %x %u", box->key_hash, version);
            }
            base_ui_separator_line(ui, colors[Base_UI_Color_TAB_VIEW_BORDER]);
        }

        bool icons_are_shown = ui_is_shown(areas[VERSION_ICONS]);
        ui_Box *sidebar_shown = item_parents[icons_are_shown ? VERSION_ICONS : VERSION_LABELS];
        ui_Box *sidebar_hidden = item_parents[icons_are_shown ? VERSION_LABELS : VERSION_ICONS];
        sidebar_hidden->scroll_offset[ui_Y] = sidebar_shown->scroll_offset[ui_Y];

        ui_Box *content_area = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
        content_area->size[ui_X] = content_area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        UI_PARENT(ui, content_area) {
            enum { CONTENT_WIDTH_BESIDE_SIDEBAR = 480 };
            sections.content_width_beside_sidebar = ui_push(ui, 0, 0);
            sections.content_width_beside_sidebar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = CONTENT_WIDTH_BESIDE_SIDEBAR };
            sections.content_width_beside_sidebar->shown_until = becomes_bar_at;
            sections.content = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT | ui_Flag_MIN_SIZE_IGNORES_CHILDREN, "##section content %x", box->key_hash);
            sections.content->size[ui_X] = sections.content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }
        if (is_for_finger) ui_move_to_end(areas[VERSION_BAR]);
    }

    u32 selected_before = *selected;
    ui_Box *acted_box = ui->pressed_box != 0 ? ui->pressed_box : ui->clicked_box;
    bool focus_is_inside = false;
    for (u32 version = 0; version < VERSION_COUNT; version += 1) {
        bool is_acted_on = acted_box != 0 && acted_box->parent == item_parents[version];
        u32 items_before_count = 0;
        for (ui_Box *item = is_acted_on ? acted_box->previous_sibling : 0; item != 0 && items_before_count < UI_MAX_BOX_SLOTS; item = item->previous_sibling) items_before_count += 1;
        assert(items_before_count < UI_MAX_BOX_SLOTS);
        bool is_section = is_acted_on && items_before_count < choice_count;
        if (is_section) *selected = items_before_count;
        bool version_has_focus = ui->focused_box != 0 && ui->focused_box->parent == item_parents[version] && ui->focused_box != sections.bar.more.popup.button;
        focus_is_inside = focus_is_inside || version_has_focus;
    }
    bool arrow_to_previous = frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_UP];
    bool arrow_to_next = frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_DOWN];
    i32 step = (i32)arrow_to_next - (i32)arrow_to_previous;
    bool arrow_moves_focus = step != 0 && focus_is_inside && app_modifiers_down(frame) == 0 && base_ui__popup_menu.button == 0;
    if (arrow_moves_focus) {
        *selected = (u32)CLAMP((i32)*selected + step, 0, (i32)choice_count - 1);
        ui->focused_box = 0;
    }
    sections.changed = *selected != selected_before;

    sections.slots = arena_make(platform->frame_arena, (size_t)VERSION_COUNT * choice_count, Base_UI_Choice_Slot);
    for (u32 version = 0; version < VERSION_COUNT; version += 1) UI_PARENT(ui, item_parents[version]) {
        for (u32 i = 0; i < choice_count; i += 1) {
            bool is_bar = version == VERSION_BAR;
            bool is_stacked = is_bar && is_for_finger;
            ui_Flags flags = ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT;
            flags |= is_stacked ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X;
            bool is_selected = i == *selected;
            if (is_selected) flags |= ui_Flag_FOCUSABLE | ui_Flag_DRAW_BACKGROUND;
            bool draws_border = is_selected && is_bar;
            if (draws_border) flags |= ui_Flag_DRAW_BORDER;
            ui_Box box_last_frame = {0};
            const Base_UI_Choice *choice = &choices[i];
            ui_Box *item = base_ui__push(ui, flags, &box_last_frame, "%s###section %x %u %u", choice->label, box->key_hash, version, i);
            bool takes_focus = arrow_moves_focus && is_selected && ui_is_shown(areas[version]);
            if (takes_focus) {
                ui->focused_box = item;
                item->flags |= ui_Flag_FOCUSED;
            }

            item->style = (ui_Style){
                .font_size = is_stacked ? metrics->small_font_size : metrics->font_size,
                .padding = { [ui_Side_LEFT] = metrics->list_row_padding_horizontal, [ui_Side_TOP] = metrics->list_row_padding_vertical, [ui_Side_RIGHT] = metrics->list_row_padding_horizontal, [ui_Side_BOTTOM] = metrics->list_row_padding_vertical },
                .fg_color = is_selected && !is_bar ? colors[Base_UI_Color_SELECTION_TEXT] : colors[Base_UI_Color_TEXT],
                .bg_color = is_bar ? colors[Base_UI_Color_TAB_TOOLBAR] : colors[Base_UI_Color_MENU_HIGHLIGHT],
                .border_color = colors[Base_UI_Color_TAB_TOOLBAR_BORDER],
                .border_width = is_bar ? 1.f : 0,
                .border_radius = metrics->tab_toolbar_radius,
            };
            bool draws_selection = is_selected && !is_bar;
            u64 item_revealed_data = (u64)Base_UI_Draw_NONE | ((u64)item->key_hash << 8);
            bool must_be_revealed = draws_selection && ui_is_shown(areas[version]) && box->user_data != item_revealed_data;
            if (must_be_revealed) {
                ui_reveal(ui, item);
                box->user_data = item_revealed_data;
            }
            if (draws_selection) item->user_data = (u64)Base_UI_Material_Part_SELECTION << 48;

            (void)base_ui__button_icon_box(ui, item, 0);
            if (version == VERSION_LABELS) item->style.child_alignment[ui_X] = ui_Align_START;
            if (version == VERSION_ICONS) base_ui_help_tag(ui, item, "%s", choice->label);
            bool fills_width = is_stacked || !is_bar;
            if (fills_width) item->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            static const Base_UI_Choice_Place place_from_version[VERSION_COUNT] = {
                [VERSION_BAR] = Base_UI_Choice_Place_BAR,
                [VERSION_LABELS] = Base_UI_Choice_Place_SIDEBAR,
                [VERSION_ICONS] = Base_UI_Choice_Place_SIDEBAR_NARROW,
            };
            sections.slots[sections.slot_count] = (Base_UI_Choice_Slot){ .box = item, .choice = choice, .icon = choice->icon, .item = i, .place = place_from_version[version], .shared_hash = box->key_hash + 1 + i, .is_selected = is_selected };
            sections.slot_count += 1;
            bool never_leaves = is_bar && is_selected;
            if (never_leaves) item->shown_until = UI_NEVER;
            bool selection_may_move = is_bar || is_for_finger;
            if (is_selected && selection_may_move) base_ui__selection_moves_to(item);
            base_ui__look_fade_if_changed(ui, item, &box_last_frame);
        }
    }

    return sections;
}

static void base_ui_sections_end(ui_State *ui, Base_UI_Sections *sections) {
    ui_Box *more_button = sections->bar.more.popup.button;
    if (!sections->bar.more.is_open) more_button->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
    Platform *platform = ui->user_data;
    if (platform->frame.main_pointer_is_finger) UI_PARENT(ui, more_button) {
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        more_button->flags |= ui_Flag_CHILD_AXIS_Y;
        more_button->size[ui_X] = more_button->size[ui_Y] = (ui_Size){0};
        more_button->size[ui_X].kind = ui_Size_Kind_GROW;
        more_button->style.font_size = metrics->small_font_size;
        more_button->style.border_radius = metrics->tab_toolbar_radius;
        more_button->style.child_gap = metrics->tab_toolbar_gap;
        for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) {
            bool is_vertical = side == ui_Side_TOP || side == ui_Side_BOTTOM;
            more_button->style.padding[side] = is_vertical ? metrics->list_row_padding_vertical : metrics->list_row_padding_horizontal;
        }
        base_ui__icon_align(more_button, more_button->first_child, true);
        ui_push(ui, ui_Flag_DRAW_TEXT, "More###")->style.font_size = metrics->small_font_size;
    }
    base_ui_toolbar_end(ui, &sections->bar);
}

static Base_UI_Radio_List base_ui_radio_list(ui_State *ui, u32 *selected, const Base_UI_Choice *choices, u32 choice_count, ui_Axis axis, const char *format, ...) {
    assert(choice_count > 0);
    assert(choice_count <= BASE_UI_RADIO_LIST_COUNT_MAX);
    assert(*selected < choice_count);

    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    Base_UI_Radio_List list = { .box = ui_pushv(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, &box_last_frame, format, arguments) };
    va_end(arguments);
    ui_Box *box = list.box;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    Platform *platform = ui->user_data;
    const App_Frame_Info *frame = &platform->frame;
    bool has_circles = !frame->main_pointer_is_finger;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const u32 *colors = base_ui_theme->colors;
    static const f32 row_becomes_list_at = 0.8f;
    box->stacks_from = axis == ui_X ? row_becomes_list_at : 0;
    box->stretches_children_when_stacked = true;
    if (has_circles) box->style.child_gap = metrics->radio_button_stack_gap;
    else {
        box->flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
        ui_Style frame_style = { .bg_color = colors[Base_UI_Color_LIST_BACKGROUND], .border_color = colors[Base_UI_Color_LIST_BORDER], .border_width = 1.f, .border_radius = metrics->tab_view_radius };
        box->style = frame_style;
    }

    u32 selected_before = *selected;
    ui_Box *rows[BASE_UI_RADIO_LIST_COUNT_MAX] = {0};
    ui_Box rows_last_frame[BASE_UI_RADIO_LIST_COUNT_MAX] = {0};
    bool row_is_focused = false;
    UI_PARENT(ui, box) {
        for (u32 i = 0; i < choice_count; i += 1) {
            if (!has_circles && i > 0) {
                ui_Box *line_between = base_ui_separator_line(ui, colors[Base_UI_Color_LIST_BORDER]);
                line_between->size[ui_X].value = 1.f;
            }
            rows[i] = base_ui__push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &rows_last_frame[i], "##radio list row %x %u", box->key_hash, i);
            if (rows[i]->flags & ui_Flag_CLICKED) *selected = i;
            row_is_focused = row_is_focused || ui->focused_box == rows[i];
        }
    }

    bool arrow_to_previous = frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_UP];
    bool arrow_to_next = frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_DOWN];
    i32 step = (i32)arrow_to_next - (i32)arrow_to_previous;
    bool arrow_moves_focus = step != 0 && row_is_focused && base_ui__popup_menu.button == 0;
    if (arrow_moves_focus) {
        *selected = (u32)CLAMP((i32)*selected + step, 0, (i32)choice_count - 1);
        ui->focused_box->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
        ui->focused_box = rows[*selected];
        ui->focused_box->flags |= ui_Flag_FOCUSED;
    }

    ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", (ui_Style){ .font_size = metrics->font_size }, 0);
    f32 line_height = line.size[ui_Y];
    for (u32 i = 0; i < choice_count; i += 1) {
        ui_Box *row = rows[i];
        bool is_selected = i == *selected;
        if (!is_selected) row->flags &= ~(ui_Flags)ui_Flag_FOCUSABLE;
        row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        if (has_circles) {
            f32 padding = metrics->radio_button_padding_vertical;
            f32 padding_top = padding + MAX(0.5f * (metrics->radio_button_size - line_height), 0);
            row->style.padding[ui_Side_LEFT] = metrics->radio_button_inset + metrics->radio_button_size + metrics->radio_button_label_gap;
            row->style.padding[ui_Side_TOP] = padding_top;
            row->style.padding[ui_Side_RIGHT] = metrics->radio_button_padding_horizontal;
            row->style.padding[ui_Side_BOTTOM] = padding;
            row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = metrics->radio_button_size + 2.f * padding };
            row->baseline_from_top = padding_top + 0.5f * line_height + base_ui_theme->text_baseline_below_middle;
            row->user_data = (u64)Base_UI_Draw_RADIO_BUTTON | ((u64)is_selected << 8);
        } else {
            ui_Corner_Flags square_corners = 0;
            bool is_in_column = axis == ui_Y || ui__child_axis(&box_last_frame) == ui_Y;
            if (i > 0) square_corners |= ui_Corner_Flag_TOP_LEFT | (is_in_column ? ui_Corner_Flag_TOP_RIGHT : ui_Corner_Flag_BOTTOM_LEFT);
            if (i + 1 < choice_count) square_corners |= ui_Corner_Flag_BOTTOM_RIGHT | (is_in_column ? ui_Corner_Flag_BOTTOM_LEFT : ui_Corner_Flag_TOP_RIGHT);
            ui_Style row_style = {
                .child_gap = metrics->list_row_gap,
                .padding = {
                    [ui_Side_LEFT] = metrics->list_row_padding_horizontal,
                    [ui_Side_TOP] = metrics->list_row_padding_vertical,
                    [ui_Side_RIGHT] = metrics->list_row_padding_horizontal,
                    [ui_Side_BOTTOM] = metrics->list_row_padding_vertical,
                },
                .bg_color = colors[Base_UI_Color_LIST_SELECTION_FLAT],
                .border_radius = metrics->tab_view_radius,
                .square_corners = square_corners,
            };
            row->style = row_style;
            if (row->flags & ui_Flag_HELD_OVER) row->flags |= ui_Flag_DRAW_BACKGROUND;
        }
        UI_PARENT(ui, row) {
            ui_Box *column = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
            column->style.child_gap = metrics->radio_button_stack_gap;
            column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            list.below[i] = column;
            ui_Box *lines = 0;
            UI_PARENT(ui, column) lines = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
            lines->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            list.slots[i] = (Base_UI_Choice_Slot){ .box = lines, .choice = &choices[i], .icon = choices[i].icon, .item = i, .place = Base_UI_Choice_Place_RADIO_ROW, .is_selected = is_selected };
            column->children_are_disabled = !is_selected;

            if (!has_circles) {
                static const f32 mark_width_fraction = 0.8f;
                f32 mark_width = mark_width_fraction * metrics->font_size;
                f32 mark_height = mark_width * metrics->menu_check_mark_height / metrics->menu_check_mark_width;
                ui_Box *mark_space = ui_push(ui, 0, 0);
                mark_space->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = mark_width };
                if (is_selected) UI_PARENT(ui, mark_space) base_ui_icon(ui, base_ui_icons.check_mark, 0, mark_width, mark_height, false)->style.fg_color = colors[Base_UI_Color_INDICATOR_CHECKED];
            }
        }
        base_ui__look_fade_if_changed(ui, row, &rows_last_frame[i]);
    }

    list.slot_count = choice_count;
    list.changed = *selected != selected_before;
    return list;
}

typedef struct {
    ui_Box *box;
    f32 grab_offset;
    f32 value_at_press;
    f32 previous_mouse;
    bool press_is_on_knob;
    bool previous_press_is_on_knob;
} Base_UI_Slider_Drag;


typedef struct {
    ui_Box *dismissed_box;
    f64 last_shown_seconds;
    u32 finger_box_key_hash;
    f64 finger_lifted_seconds;
} Base_UI_Help_Tag;

static void base_ui_help_tag(ui_State *ui, ui_Box *box, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char text[128] = {0};
    (void)small_vsnprintf(text, sizeof text, format, arguments);
    va_end(arguments);

    static Base_UI_Help_Tag base_ui__help_tag;
    Base_UI_Help_Tag *tag = &base_ui__help_tag;
    bool mouse_is_resting_on_box = ui->box_resting_under_mouse == box;
    if (!mouse_is_resting_on_box && tag->dismissed_box == box) tag->dismissed_box = 0;

    bool another_tag_was_just_shown = ui->seconds - tag->last_shown_seconds < 0.5;
    f32 delay = another_tag_was_just_shown ? 0 : 1.f;
    bool may_show = ui->hover_is_supported && mouse_is_resting_on_box && tag->dismissed_box != box && ui->held_box == 0;
    bool shows_for_mouse = may_show && box->seconds_hovered >= delay;
    if (may_show && !shows_for_mouse) ui_request_frame(ui, (f64)(delay - box->seconds_hovered));
    Platform *platform = ui->user_data;
    if (shows_for_mouse && platform->frame.key_pressed[App_Key_ESCAPE]) {
        tag->dismissed_box = box;
        shows_for_mouse = false;
    }
    if (shows_for_mouse) tag->last_shown_seconds = ui->seconds;

    bool shows_for_finger = false;
    if (!ui->hover_is_supported) {
        box->takes_long_press = true;
        Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
        if (ui->long_pressed_box == box) {
            (void)small_snprintf(menu->long_pressed_name, sizeof menu->long_pressed_name, "%s", text);
            menu->frame_id_of_long_pressed_name = ui->frame_id;
            ui_request_frame(ui, 0);
        }
        bool menu_had_time_to_open = ui->long_held_box == box && ui->long_pressed_box != box;
        if (menu_had_time_to_open) {
            tag->finger_box_key_hash = box->key_hash;
            tag->finger_lifted_seconds = ui->seconds;
        }
        bool is_replaced = menu->button != 0 || platform->frame.mouse_clicked[App_Mouse_Button_LEFT];
        if (is_replaced) tag->finger_box_key_hash = 0;
        static const f64 seconds_shown_after_lift = 1.5;
        f64 seconds_left = tag->finger_lifted_seconds + seconds_shown_after_lift - ui->seconds;
        shows_for_finger = tag->finger_box_key_hash == box->key_hash && seconds_left > 0;
        if (shows_for_finger) ui_request_frame(ui, seconds_left);
    }

    if (shows_for_mouse || shows_for_finger) {
        ui_Style style = base_ui_theme->help_tag_style;
        const f32 *root_position = ui->root->rectangle.position;
        f32 position[ui_Axis_COUNT] = { ui_mouse_position(ui)[ui_X], ui_mouse_position(ui)[ui_Y] + base_ui_theme->metrics.help_tag_offset_below_mouse };
        if (shows_for_finger) {
            style.font_size = base_ui_theme->metrics.font_size;
            ui_Text_Measurement measurement = base_ui_measure_text(ui, text, style, 0);
            f32 size[ui_Axis_COUNT] = {0};
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) size[axis] = measurement.size[axis] + ui__padding_on_both_sides(style, axis);
            enum { DISTANCE_FROM_BOX = 12 };
            ui_Rectangle anchor = box->rectangle;
            position[ui_X] = anchor.position[ui_X] + 0.5f * (anchor.size[ui_X] - size[ui_X]);
            position[ui_Y] = anchor.position[ui_Y] - (f32)DISTANCE_FROM_BOX - size[ui_Y];
            bool fits_above = position[ui_Y] >= root_position[ui_Y];
            if (!fits_above) {
                f32 room_left = anchor.position[ui_X] - root_position[ui_X];
                f32 anchor_end = anchor.position[ui_X] + anchor.size[ui_X];
                f32 room_right = root_position[ui_X] + ui->window_size[ui_X] - anchor_end;
                position[ui_X] = room_left > room_right ? anchor.position[ui_X] - (f32)DISTANCE_FROM_BOX - size[ui_X] : anchor_end + (f32)DISTANCE_FROM_BOX;
                position[ui_Y] = anchor.position[ui_Y] + 0.5f * (anchor.size[ui_Y] - size[ui_Y]);
            }
        }

        ui_Box *previous_parent = ui_set_parent(ui, ui->root);
        int previous_disabled = ui_set_disabled(ui, 0);
        ui_Box *label = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT, &style, "%s###base ui help tag", text);
        label->user_data = (u64)Base_UI_Material_Part_PLAIN << 48;
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) label->float_offset_from_parent_top_left[axis] = position[axis] - root_position[axis];
        ui_set_disabled(ui, previous_disabled);
        ui_set_parent(ui, previous_parent);
    }
}

static ui_Box *base_ui_slider(ui_State *ui, f32 *value, f32 min, f32 max, f32 reset_value, u32 tick_count, Base_UI_Slider_Flags flags, ui_Axis axis, const char *format, ...) {
    assert(max > min);
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT | ui_Flag_KEEPS_FINGER | (axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : 0), &box_last_frame, format, arguments);
    va_end(arguments);

    f32 low_end = box->rectangle.position[axis];
    if (axis == ui_Y) low_end = -(low_end + box->rectangle.size[axis]);
    f32 old_value = *value;
    f32 range = max - min;
    f32 fraction = CLAMP((*value - min) / range, 0, 1.f);
    bool is_pressed_or_held = !!(box->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT));
    Platform *platform = ui->user_data;
    f32 knob_size = base_ui_theme->metrics.slider_knob_size;
    f32 mouse = is_pressed_or_held ? ui_mouse_position(ui)[axis] : 0;
    if (axis == ui_Y) mouse = -mouse;

    f32 travel_start = low_end + 0.5f * knob_size;
    static Base_UI_Slider_Drag base_ui__slider_drag;
    Base_UI_Slider_Drag *drag = &base_ui__slider_drag;
    f32 travel = MAX(box->rectangle.size[axis] - knob_size, 1.f);
    if (box->flags & ui_Flag_PRESSED_LEFT) {
        drag->previous_press_is_on_knob = drag->press_is_on_knob;
        f32 knob_centre = travel_start + fraction * travel;
        bool press_is_on_knob = fabsf(mouse - knob_centre) <= 0.5f * knob_size;
        drag->press_is_on_knob = press_is_on_knob;
        drag->box = box;
        drag->grab_offset = press_is_on_knob ? mouse - knob_centre : 0;
        drag->value_at_press = *value;
        drag->previous_mouse = mouse;
    }
    App_Frame_Info *frame = &platform->frame;
    bool is_dragging = (box->flags & ui_Flag_HELD_LEFT) && drag->box == box;
    if (is_dragging) {
        bool is_fine = frame->key_down[App_Key_ALT];
        if (is_fine) {
            fraction = CLAMP(fraction + base_ui__drag_scale_while_alt_held * (mouse - drag->previous_mouse) / travel, 0, 1.f);
            drag->grab_offset = mouse - (travel_start + fraction * travel);
        } else fraction = CLAMP((mouse - drag->grab_offset - travel_start) / travel, 0, 1.f);
        *value = min + fraction * range;
        drag->previous_mouse = mouse;
    }
    bool shows_readout = !(flags & Base_UI_Slider_Flag_HIDES_READOUT);
    if (is_dragging && shows_readout) {
        i32 decimal_count = range >= 100.f ? 0 : range >= 10.f ? 1 : 2;
        char readout[32] = {0};
        (void)small_snprintf(readout, sizeof readout, "%.*f", decimal_count, (f64)*value);
        ui_Box *previous_parent = ui_set_parent(ui, box);
        ui_Box *tag = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT, &base_ui_theme->help_tag_style, "%s###base ui slider readout", readout);
        tag->user_data = (u64)Base_UI_Material_Part_PLAIN << 48;
        ui_Style tag_style = base_ui_theme->help_tag_style;
        ui_Text_Measurement readout_measurement = base_ui_measure_text(ui, readout, tag_style, 0);
        f32 tag_width = readout_measurement.size[ui_X] +tag_style.padding[ui_Side_LEFT] + tag_style.padding[ui_Side_RIGHT];
        f32 offset_above = base_ui_theme->metrics.slider_readout_offset_above;
        if (axis == ui_X) {
            tag->float_offset_from_parent_top_left[ui_X] = fraction * travel + 0.5f * (knob_size - tag_width);
            tag->float_offset_from_parent_top_left[ui_Y] = -offset_above;
        } else {
            f32 tag_height = readout_measurement.size[ui_Y] + tag_style.padding[ui_Side_TOP] + tag_style.padding[ui_Side_BOTTOM];
            f32 gap = MAX(offset_above - tag_height, 0);
            bool has_room_on_left = box->rectangle.position[ui_X] - gap - tag_width >= ui->root->rectangle.position[ui_X];
            tag->float_offset_from_parent_top_left[ui_X] = has_room_on_left ? -(gap + tag_width) : box->rectangle.size[ui_X] + gap;
            tag->float_offset_from_parent_top_left[ui_Y] = (1.f - fraction) * travel + 0.5f * (knob_size - tag_height);
        }
        ui_set_parent(ui, previous_parent);
    }
    bool drag_is_cancelled = (box->flags & ui_Flag_RELEASED_LEFT) && drag->box == box && ui->released_box_was_cancelled;
    if (drag_is_cancelled) *value = drag->value_at_press;
    bool knob_is_double_clicked = (box->flags & ui_Flag_DOUBLE_CLICKED) && drag->press_is_on_knob && drag->previous_press_is_on_knob;
    if (knob_is_double_clicked) {
        bool has_reset_value = fabsf(reset_value) > 0;
        *value = has_reset_value ? CLAMP(reset_value, min, max) : min + 0.5f * range;
    }
    if ((box->flags & ui_Flag_RELEASED_LEFT) && drag->box == box) drag->box = 0;

    bool focused = !!(box->flags & ui_Flag_FOCUSED);
    if (focused) {
        f32 step = range / 20.f;
        if (frame->key_pressed[App_Key_LEFT] || frame->key_pressed[App_Key_DOWN]) *value = MAX(*value - step, min);
        if (frame->key_pressed[App_Key_RIGHT] || frame->key_pressed[App_Key_UP]) *value = MIN(*value + step, max);
    }

    box->flags &= ~(ui_Flags)ui_Flag_CLICKED;
    if (fabsf(*value - old_value) > 0) box->flags |= ui_Flag_CLICKED;

    fraction = CLAMP((*value - min) / range, 0, 1.f);
    if (frame->main_pointer_is_finger) tick_count = 0;
    static const f32 length_min = 80.f;
    box->size[axis] = (ui_Size){ .kind = ui_Size_Kind_SHRINK, .value = base_ui_theme->metrics.slider_width, .min = length_min };
    f32 tick_area = tick_count >= 2 ? base_ui_theme->metrics.slider_tick_area_height : 0;
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    box->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (base_ui_theme->metrics.slider_knob_size + tick_area) };
    if (axis == ui_X) box->baseline_from_top = 0.5f * base_ui_theme->metrics.slider_knob_size + base_ui_theme->text_baseline_below_middle;
    u16 knob_position = (u16)(fraction * 65535.f + 0.5f);
    box->user_data = (u64)Base_UI_Draw_SLIDER | ((u64)knob_position << 8) | ((u64)(tick_count & 0xff) << 24);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return box;
}


typedef struct {
    ui_Box *box;
    i32 direction;
    f32 seconds_until_repeat;
    u32 repeat_count;
} Base_UI_Hold;

typedef struct {
    i32 steps;
    bool is_pressed_down;
} Base_UI_Hold_Steps;

static Base_UI_Hold_Steps base_ui__hold_steps(ui_State *ui, ui_Box *box, i32 direction_under_mouse, bool speeds_up) {
    box->flags |= ui_Flag_KEEPS_FINGER;
    Platform *platform = ui->user_data;
    static Base_UI_Hold base_ui__hold;
    Base_UI_Hold *hold = &base_ui__hold;
    i32 steps = 0;
    if (box->flags & ui_Flag_PRESSED_LEFT) {
        hold->box = box;
        hold->direction = direction_under_mouse;
        hold->seconds_until_repeat = platform->frame.key_repeat_delay_seconds;
        hold->repeat_count = 0;
        steps += direction_under_mouse;
    }
    bool is_holding = (box->flags & ui_Flag_HELD_LEFT) && hold->box == box;
    bool mouse_is_on_held_part = is_holding && (box->flags & ui_Flag_HOVERED) && direction_under_mouse == hold->direction;
    if (mouse_is_on_held_part && !(box->flags & ui_Flag_PRESSED_LEFT)) {
        hold->seconds_until_repeat -= platform->frame.seconds_since_last_frame;
        if (hold->seconds_until_repeat <= 0) {
            steps += hold->direction;
            f32 interval_seconds = platform->frame.key_repeat_interval_seconds;
            if (speeds_up) {
                static const f32 first_interval_seconds = 0.2f;
                static const f32 speed_gained_per_repeat = 0.2f;
                f32 slower_interval_seconds = first_interval_seconds / (1.f + speed_gained_per_repeat * (f32)hold->repeat_count);
                interval_seconds = MAX(interval_seconds, slower_interval_seconds);
            }
            hold->seconds_until_repeat += interval_seconds;
            hold->repeat_count += 1;
        }
    }
    if (is_holding) ui_request_frame(ui, (f64)hold->seconds_until_repeat);
    if ((box->flags & ui_Flag_RELEASED_LEFT) && hold->box == box) hold->box = 0;
    Base_UI_Hold_Steps result = { .steps = steps, .is_pressed_down = mouse_is_on_held_part };
    return result;
}

static u32 base_ui_held_steps(ui_State *ui, ui_Box *box) {
    Base_UI_Hold_Steps hold_steps = base_ui__hold_steps(ui, box, 1, false);
    return (u32)hold_steps.steps;
}

static ui_Box *base_ui_spinner(ui_State *ui, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, 0, 0, format, arguments);
    va_end(arguments);
    f32 size = base_ui_theme->metrics.spinner_size;
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = size };
    box->baseline_from_top = 0.5f * size + base_ui_theme->text_baseline_below_middle;
    box->style.fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY];
    f32 spokes_passed = base_ui__spinner_phase * (f32)BASE_UI_SPINNER_SPOKE_COUNT;
    u64 leading_spoke = (u64)spokes_passed % BASE_UI_SPINNER_SPOKE_COUNT;
    box->user_data = (u64)Base_UI_Draw_SPINNER | (leading_spoke << 8);
    return box;
}

static ui_Box *base_ui_split_divider(ui_State *ui, f32 *size, f32 min, f32 max, ui_Axis axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *line = ui_pushv(ui, ui_Flag_DRAW_BACKGROUND, 0, format, arguments);
    va_end(arguments);
    line->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    line->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    line->style.bg_color = base_ui_theme->colors[Base_UI_Color_SPLIT_DIVIDER];

    f32 handle_size = base_ui_theme->metrics.split_divider_handle_size;
    ui_Box *previous_parent = ui_set_parent(ui, line);
    ui_Box *handle = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_KEEPS_FINGER, "##base ui split divider handle %u", line->key_hash);
    handle->float_offset_from_parent_top_left[axis] = -0.5f * (handle_size - 1.f);
    handle->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = handle_size };
    handle->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(line->rectangle.size[cross_axis], 1.f) };
    ui_set_parent(ui, previous_parent);

    static f32 size_at_press;
    static f32 unclamped_size;
    static f32 previous_mouse;
    bool handle_is_pressed_or_held = !!(handle->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT));
    f32 mouse = handle_is_pressed_or_held ? ui_mouse_position(ui)[axis] : 0;
    if (handle->flags & ui_Flag_PRESSED_LEFT) {
        size_at_press = *size;
        unclamped_size = *size;
        previous_mouse = mouse;
    }
    if (handle->flags & ui_Flag_HELD_LEFT) {
        Platform *frame_platform = ui->user_data;
        f32 speed = frame_platform->frame.key_down[App_Key_ALT] ? base_ui__drag_scale_while_alt_held : 1.f;
        unclamped_size += speed * (mouse - previous_mouse);
        *size = CLAMP(unclamped_size, min, max);
        previous_mouse = mouse;
    }
    bool drag_is_cancelled = (handle->flags & ui_Flag_RELEASED_LEFT) && ui->released_box_was_cancelled;
    if (drag_is_cancelled) *size = size_at_press;
    if (handle->flags & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT)) {
        Platform *platform = ui->user_data;
        platform->cursor_shape = axis == ui_X ? Cursor_Shape_RESIZE_X : Cursor_Shape_RESIZE_Y;
    }
    return line;
}

static ui_Box *base_ui_toggle(ui_State *ui, bool *on, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);
    va_end(arguments);

    bool has_label = box->display_string[0] != 0;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    f32 ring = metrics->focus_ring_width;
    ui_Style style = {
        .font_size = metrics->font_size,
        .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
        .border_radius = 4.f,
    };

    Platform *platform = ui->user_data;
    if (platform->frame.main_pointer_is_finger) {
        style.child_gap = metrics->form_label_gap;
        box->style = style;
        if (has_label) {
            enum { ROW_WIDTH_MAX = 480 };
            box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW, .max = (f32)ROW_WIDTH_MAX };
            UI_PARENT(ui, box) {
                ui_Style label_style = { .font_size = metrics->font_size, .fg_color = style.fg_color };
                bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
                if (disabled) label_style.fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED];
                ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_WRAP_TEXT, &label_style, "%s###", box->display_string)->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            }
        }

        ui_Box *track = 0;
        UI_PARENT(ui, box) track = ui_push(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_KEEPS_FINGER, "##toggle switch %x", box->key_hash);
        f32 width = metrics->switch_width;
        f32 height = metrics->switch_height;
        track->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width + 2.f * ring };
        track->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height + 2.f * ring };
        track->baseline_from_top = 0.5f * (height + 2.f * ring) + base_ui_theme->text_baseline_below_middle;

        u64 knob_animation_id = box->key_hash;
        f32 shown_fraction = animate_get(&base_ui__animations, knob_animation_id, *on ? 1.f : 0);
        static f32 knob_fraction_at_press;
        if (track->flags & ui_Flag_PRESSED_LEFT) knob_fraction_at_press = shown_fraction;

        bool track_is_held = !!(track->flags & ui_Flag_HELD_LEFT);
        bool track_is_released = !!(track->flags & ui_Flag_RELEASED_LEFT);
        bool follows_drag = track_is_held || track_is_released;
        f32 drag = follows_drag ? ui_mouse_position(ui)[ui_X] - ui->mouse_position_at_press[ui_X] : 0;
        f32 inset = metrics->switch_knob_inset;
        f32 knob_size = height - 2.f * inset;
        f32 travel = width - 2.f * inset - knob_size;
        f32 dragged_fraction = CLAMP(knob_fraction_at_press + drag / MAX(travel, 1.f), 0, 1.f);

        f32 drag_threshold = 3.f;
        bool has_moved = follows_drag && fabsf(drag) > drag_threshold;
        bool ends_drag = track_is_released && has_moved;
        bool track_is_tapped = (track->flags & ui_Flag_CLICKED) && !has_moved;
        bool is_tapped = track_is_tapped || (box->flags & ui_Flag_CLICKED);
        if (ends_drag) {
            *on = dragged_fraction > 0.5f;
            animate_start(&base_ui__animations, knob_animation_id, dragged_fraction, *on ? 1.f : 0, base_ui_theme->switch_knob_curve);
        }
        if (is_tapped) {
            *on = !*on;
            animate_start(&base_ui__animations, knob_animation_id, shown_fraction, *on ? 1.f : 0, base_ui_theme->switch_knob_curve);
        }

        f32 knob_fraction = animate_get(&base_ui__animations, knob_animation_id, *on ? 1.f : 0);
        if (track_is_held && has_moved) knob_fraction = dragged_fraction;
        u64 fraction_bits = (u64)(CLAMP(knob_fraction, 0, 1.f) * 65535.f + 0.5f);
        bool is_pressed = track_is_held || (box->flags & ui_Flag_HELD_OVER);
        track->user_data = (u64)Base_UI_Draw_SWITCH | ((u64)*on << 8) | ((u64)is_pressed << 9) | (fraction_bits << 16);
    } else {
        if (box->flags & ui_Flag_CLICKED) *on = !*on;
        box->flags |= ui_Flag_DRAW_TEXT;
        style.padding[ui_Side_LEFT] = ring;
        if (has_label) {
            style.padding[ui_Side_LEFT] = metrics->checkbox_size + metrics->checkbox_label_gap + ring;
            style.padding[ui_Side_RIGHT] = metrics->checkbox_padding_right;
            style.padding[ui_Side_TOP] = style.padding[ui_Side_BOTTOM] = metrics->checkbox_padding_vertical;
        } else {
            box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->checkbox_size + 2.f * ring };
        }
        box->style = style;
        box->user_data = (u64)Base_UI_Draw_CHECKBOX | ((u64)*on << 8);
        base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    }
    return box;
}

typedef struct {
    f32 area_start;
    f32 travel;
    f32 start;
    f32 length;
} Base_UI_Scroll_Thumb;

static Base_UI_Scroll_Thumb base_ui__scroll_thumb(f32 track_start, f32 track_length, f32 view, f32 content, f32 offset) {
    f32 smallest_thumb_length = base_ui_theme->metrics.scroll_thumb_minimum_length;
    f32 thumb_inset_along = base_ui_theme->metrics.scroll_thumb_inset_along;
    f32 area_length = MAX(track_length - 2.f * thumb_inset_along, 0);
    f32 length = content > 0 ? MAX(area_length * view / content, smallest_thumb_length) : area_length;
    length = MIN(length, area_length);
    Base_UI_Scroll_Thumb thumb = {
        .area_start = track_start + thumb_inset_along,
        .travel = MAX(area_length - length, 0),
        .length = length,
    };
    f32 max_offset = MAX(content - view, 0);
    thumb.start = thumb.area_start + (max_offset > 0 ? thumb.travel * CLAMP(offset, 0, max_offset) / max_offset : 0);
    return thumb;
}

static ui_Box *base_ui_scroll_bar(ui_State *ui, f32 *offset_pointer, f32 view_size, f32 content_size, Base_UI_Scroll_Source source, ui_Axis axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *bar = ui_pushv(ui, (ui_Flags)axis | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    bool is_thin = platform->frame.main_pointer_is_finger && source.view != 0;
    if (is_thin) {
        bar->flags |= ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE;
        f32 seconds_since_scrolled = (f32)(ui->seconds - source.view->scrolled_at_seconds);
        static const f32 seconds_until_fade = 0.6f;
        static const f32 fade_seconds = 0.25f;
        f32 fraction_faded = CLAMP((seconds_since_scrolled - seconds_until_fade) / fade_seconds, 0, 1.f);
        bool is_visible = fraction_faded < 1.f;
        if (is_visible) {
            bar->flags |= ui_Flag_DRAW_BACKGROUND;
            static const f32 opacity_max = 0.45f;
            u32 alpha = (u32)(255.f * opacity_max * (1.f - fraction_faded));
            bar->style.bg_color = (base_ui_theme->colors[Base_UI_Color_TEXT] & 0xffffff00) | alpha;
            enum { THIN_BAR_THICKNESS = 3 };
            bar->style.border_radius = 0.5f * (f32)THIN_BAR_THICKNESS;
            bar->size[ui_X] = bar->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)THIN_BAR_THICKNESS };
            assert(base_ui__thumb_to_place_count < BASE_UI_MAX_THUMBS_TO_PLACE);
            base_ui__thumbs_to_place[base_ui__thumb_to_place_count] = (Base_UI_Thumb_To_Place){ .thumb = bar, .track = source.view, .axis = axis, .source = source, .is_thin = true };
            base_ui__thumb_to_place_count += 1;
            ui_request_frame(ui, (f64)MAX(seconds_until_fade - seconds_since_scrolled, 0));
        }
    } else {
        ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
        f32 thickness = base_ui_theme->metrics.scroll_bar_thickness;
        bar->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thickness };
        bar->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };

        f32 view = view_size;
        f32 content = content_size;
        f32 max_offset = MAX(content - view, 0);
        f32 starting_offset = CLAMP(*offset_pointer, 0, max_offset);

        bool can_scroll = max_offset > 0 && !(bar->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        bar->style.child_gap = -1.f;
        ui_Box *previous_parent = ui_set_parent(ui, bar);
        ui_Box track_last_frame = {0};
        ui_Box *track = base_ui__push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &track_last_frame, "##base ui scroll bar track %u", bar->key_hash);
        track->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        track->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        track->style.bg_color = base_ui_theme->colors[Base_UI_Color_SCROLL_BAR_TRACK];
        track->style.border_radius = 0;
        u64 lit_from_left_bit = axis == ui_Y ? (u64)1 << 56 : 0;
        track->user_data = ((u64)Base_UI_Material_Part_SCROLL_TROUGH << 48) | lit_from_left_bit;
        base_ui__look_fade_if_changed(ui, track, &track_last_frame);

        bool track_is_pressed_or_held = !!(track->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT));
        f32 mouse = track_is_pressed_or_held ? ui_mouse_position(ui)[axis] : 0;

        f32 line = 16.f;
        f32 offset = starting_offset;
        if (can_scroll) {
            f32 track_start = track->rectangle.position[axis];
            Base_UI_Scroll_Thumb geometry = base_ui__scroll_thumb(track_start, track->rectangle.size[axis], view, content, offset);
            f32 thumb_start = geometry.start;
            i32 direction_to_mouse = mouse < thumb_start ? -1 : 1;
            f32 thumb_inset_across = base_ui_theme->metrics.scroll_thumb_inset_across;
            Base_UI_Hold_Steps pages = base_ui__hold_steps(ui, track, direction_to_mouse, false);
            offset += (f32)pages.steps * MAX(view - line, line);

            ui_set_parent(ui, track);
            ui_Box thumb_last_frame = {0};
            ui_Box *thumb = base_ui__push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, &thumb_last_frame, "##base ui scroll bar thumb %u", bar->key_hash);
            thumb->float_offset_from_parent_top_left[axis] = thumb_start - track_start;
            thumb->float_offset_from_parent_top_left[cross_axis] = thumb_inset_across;
            f32 thumb_length = geometry.length;
            thumb->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thumb_length };
            f32 thumb_thickness = thickness - 2.f * thumb_inset_across;
            thumb->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thumb_thickness };
            thumb->style.bg_color = base_ui_theme->material_colors[Base_UI_Material_Kind_SCROLL_BAR][Base_UI_Material_Color_BASE];
            thumb->style.border_color = base_ui_theme->material_colors[Base_UI_Material_Kind_SCROLL_BAR][Base_UI_Material_Color_BORDER_TOP];
            thumb->style.border_width = 1.f;
            thumb->style.border_radius = 0.5f * thumb_thickness;
            thumb->user_data = (u64)Base_UI_Material_Part_SCROLL_THUMB << 48;
            base_ui__look_fade_if_changed(ui, thumb, &thumb_last_frame);
            if (source.view != 0) {
                assert(base_ui__thumb_to_place_count < BASE_UI_MAX_THUMBS_TO_PLACE);
                base_ui__thumbs_to_place[base_ui__thumb_to_place_count] = (Base_UI_Thumb_To_Place){ .thumb = thumb, .track = track, .axis = axis, .source = source };
                base_ui__thumb_to_place_count += 1;
            }

            static f32 offset_at_press;
            if (thumb->flags & ui_Flag_PRESSED_LEFT) offset_at_press = offset;
            f32 dragged_thumb_start = base_ui_drag_position(ui, thumb, axis, thumb_start);
            f32 thumb_travel = geometry.travel;
            if ((thumb->flags & ui_Flag_HELD_LEFT) && thumb_travel > 0) {
                f32 thumb_area_start = geometry.area_start;
                offset = (dragged_thumb_start - thumb_area_start) / thumb_travel * max_offset;
            }
            if ((thumb->flags & ui_Flag_RELEASED_LEFT) && ui->released_box_was_cancelled) offset = offset_at_press;
            ui_set_parent(ui, bar);
        }

        f32 arrow_turns[2][ui_Axis_COUNT] = { { -0.25f, 0 }, { 0.25f, 0.5f } };
        f32 arrow_icon_length = base_ui_theme->metrics.scroll_arrow_icon_length;
        f32 arrow_icon_breadth = base_ui_theme->metrics.scroll_arrow_icon_breadth;
        for (int end = 0; end < 2; end += 1) {
            ui_Box arrow_last_frame = {0};
            ui_Box *arrow = base_ui__push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &arrow_last_frame, "##base ui scroll bar arrow %u %d", bar->key_hash, end);
            arrow->size[axis] = arrow->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = thickness };
            arrow->user_data = base_ui_icon_user_data(base_ui_icons.triangle, arrow_turns[end][axis], false) | ((u64)Base_UI_Material_Part_SCROLL_ARROW << 48) | lit_from_left_bit;
            arrow->style.padding[ui_side_start(axis)] = arrow->style.padding[ui_side_end(axis)] = 0.5f * (thickness - arrow_icon_length);
            arrow->style.padding[ui_side_start(cross_axis)] = arrow->style.padding[ui_side_end(cross_axis)] = 0.5f * (thickness - arrow_icon_breadth);
            arrow->style.border_color = base_ui_theme->colors[Base_UI_Color_SCROLL_BAR_ARROW_BORDER];
            arrow->style.border_width = 1.f;
            arrow->style.fg_color = can_scroll ? base_ui_theme->colors[Base_UI_Color_SCROLL_BAR_ARROW_ICON] : base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED];
            i32 direction = end == 0 ? -1 : 1;
            Base_UI_Hold_Steps steps = can_scroll ? base_ui__hold_steps(ui, arrow, direction, false) : (Base_UI_Hold_Steps){0};
            arrow->style.bg_color = steps.is_pressed_down ? base_ui_theme->colors[Base_UI_Color_SCROLL_BAR_ARROW_PRESSED] : base_ui_theme->colors[Base_UI_Color_SCROLL_BAR_ARROW];
            base_ui__look_fade_if_changed(ui, arrow, &arrow_last_frame);
            offset += (f32)steps.steps * line;
        }
        ui_set_parent(ui, previous_parent);

        offset = CLAMP(offset, 0, max_offset);
        if (fabsf(offset - starting_offset) > 0) bar->flags |= ui_Flag_CLICKED;
        *offset_pointer = offset;
    }
    return bar;
}

static ui_Box *base_ui_stepper(ui_State *ui, i32 *value, i32 min, i32 max, i32 step, const char *format, ...) {
    assert(min <= max);
    assert(step > 0);
    enum { FINGER_SIDE_WIDTH = 44, FINGER_HEIGHT = 36, FINGER_NUMBER_PADDING = 8 };
    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;

    ui_Style row_style = { .child_gap = metrics->form_label_gap, .child_alignment = META(partial) { [ui_Y] = ui_Align_BASELINE } };
    ui_Box *row = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &row_style, 0);
    ui_Box *number_area = 0;
    if (!is_for_finger) UI_PARENT(ui, row) number_area = ui_push(ui, 0, 0);

    va_list arguments;
    va_start(arguments, format);
    ui_Box box_last_frame = {0};
    ui_Box *box = 0;
    UI_PARENT(ui, row) box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, &box_last_frame, format, arguments);
    va_end(arguments);

    i32 direction_under_mouse = 0;
    if (box->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT)) {
        ui_Axis axis = is_for_finger ? ui_X : ui_Y;
        f32 position = ui_mouse_position(ui)[axis] - box->rectangle.position[axis];
        f32 size = box->rectangle.size[axis];
        f32 side = is_for_finger ? (f32)FINGER_SIDE_WIDTH : 0.5f * size;
        bool is_on_first_side = position < side;
        bool is_on_last_side = position >= size - side;
        i32 direction_of_first_side = is_for_finger ? -1 : 1;
        if (is_on_first_side) direction_under_mouse = direction_of_first_side;
        else if (is_on_last_side) direction_under_mouse = -direction_of_first_side;
    }
    bool is_past_limit = direction_under_mouse > 0 ? *value >= max : *value <= min;
    if (is_past_limit) direction_under_mouse = 0;
    Base_UI_Hold_Steps hold_steps = base_ui__hold_steps(ui, box, direction_under_mouse, true);

    i32 steps = hold_steps.steps;
    bool focused = !!(box->flags & ui_Flag_FOCUSED);
    if (focused && frame->key_pressed[App_Key_UP]) steps += 1;
    if (focused && frame->key_pressed[App_Key_DOWN]) steps -= 1;
    bool disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    if (disabled) steps = 0;
    i64 value_wanted = (i64)*value + (i64)steps * (i64)step;
    *value = (i32)CLAMP(value_wanted, (i64)min, (i64)max);

    box->style = base_ui_theme->push_button_style;
    base_ui__push_button_colors_set(box, Base_UI_Push_Button_Look_PLAIN, false);
    f32 height = is_for_finger ? (f32)FINGER_HEIGHT : metrics->stepper_height;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = metrics->stepper_width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height };
    box->baseline_from_top = 0.5f * height + base_ui_theme->text_baseline_below_middle;
    if (is_for_finger) {
        box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
        box->style.child_alignment[ui_Y] = ui_Align_CENTER;
        box->style.padding[ui_Side_LEFT] = box->style.padding[ui_Side_RIGHT] = (f32)FINGER_SIDE_WIDTH;
        box->style.padding[ui_Side_TOP] = box->style.padding[ui_Side_BOTTOM] = 0;
        UI_PARENT(ui, box) number_area = ui_push(ui, 0, 0);
        number_area->style.padding[ui_Side_LEFT] = number_area->style.padding[ui_Side_RIGHT] = (f32)FINGER_NUMBER_PADDING;
    }

    bool up_is_pressed = hold_steps.is_pressed_down && direction_under_mouse > 0;
    bool down_is_pressed = hold_steps.is_pressed_down && direction_under_mouse < 0;
    bool up_is_off = *value >= max;
    bool down_is_off = *value <= min;
    box->user_data = (u64)Base_UI_Draw_STEPPER | ((u64)up_is_pressed << 8) | ((u64)down_is_pressed << 9) | ((u64)up_is_off << 10) | ((u64)down_is_off << 11) | ((u64)is_for_finger << 12) | ((u64)Base_UI_Material_Part_PLAIN << 48);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);

    ui_Style number_style = { .font_size = metrics->font_size, .fg_color = base_ui_theme->colors[disabled ? Base_UI_Color_TEXT_DISABLED : Base_UI_Color_TEXT] };
    f32 number_width_max = 0;
    i32 limits[] = { min, max };
    for (u32 i = 0; i < COUNT_OF(limits); i += 1) {
        enum { NUMBER_CAPACITY = 16 };
        char widest_number[NUMBER_CAPACITY] = {0};
        i32 length = small_snprintf(widest_number, sizeof widest_number, "%d", limits[i]);
        for (i32 j = 0; j < length; j += 1) if (widest_number[j] != '-') widest_number[j] = '0';
        ui_Text_Measurement measurement = base_ui_measure_text(ui, widest_number, number_style, 0);
        number_width_max = MAX(number_width_max, measurement.size[ui_X]);
    }
    number_area->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ceilf(number_width_max) + ui__padding_on_both_sides(number_area->style, ui_X) };
    number_area->style.child_alignment[ui_X] = is_for_finger ? ui_Align_CENTER : ui_Align_START;
    UI_PARENT(ui, number_area) ui_push(ui, ui_Flag_DRAW_TEXT, "%d###", *value)->style = number_style;
    return box;
}

typedef struct {
    u32 start;
    u32 end;
    u32 content_end;
    u32 next_start;
    f32 indent;
    f32 alignment_shift;
} Base_UI_Text_Line;

typedef struct {
    Base_UI_Text_Line *lines;
    u32 line_count;
    f32 line_height;
} Base_UI_Text_Layout;

static f32 base_ui__text_x(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, u32 line_start, u32 offset, f32 indent) {
    style.text_flags |= (u32)Text_Flag_MEASURE_TRAILING_SPACES;
    f32 x = indent;
    u32 segment_start = line_start;
    const Base_UI_Paragraph_Style *paragraph = &field->paragraph;
    for (u32 segment_number = 0; segment_number < offset && segment_start < offset; segment_number += 1) {
        u32 segment_end = segment_start;
        while (segment_end < offset && field->buffer[segment_end] != '\t') segment_end += 1;
        bool has_text = segment_end > segment_start;
        if (has_text) {
            char saved = field->buffer[segment_end];
            field->buffer[segment_end] = 0;
            ui_Text_Measurement measurement = base_ui_measure_text(ui, field->buffer + segment_start, style, 0);
            x += measurement.size[ui_X];
            field->buffer[segment_end] = saved;
        }
        bool is_at_tab = segment_end < offset;
        if (is_at_tab) {
            f32 next_stop = 0;
            bool has_stop = false;
            for (u32 i = 0; i < paragraph->tab_stop_count; i += 1) {
                f32 stop = paragraph->tab_stops[i];
                bool is_first_or_before_next = !has_stop || stop < next_stop;
                bool is_nearer = stop > x + 0.5f && is_first_or_before_next;
                if (is_nearer) {
                    next_stop = stop;
                    has_stop = true;
                }
            }
            enum { MACOS_DEFAULT_TAB_INTERVAL = 28 };
            f32 interval = paragraph->default_tab_interval > 0 ? paragraph->default_tab_interval : (f32)MACOS_DEFAULT_TAB_INTERVAL;
            x = has_stop ? next_stop : (floorf((x + 0.5f) / interval) + 1.f) * interval;
            segment_end += 1;
        }
        segment_start = segment_end;
    }
    return x;
}

// TODO(felix): Cache the layout per line and rebuild it from the edit position. Now the whole text is laid out each frame, so large documents cost time in proportion to their length.
static bool base_ui__is_space_or_tab(char c) {
    return c == ' ' || c == '\t';
}

static Base_UI_Text_Layout base_ui__text_layout(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, f32 wrap_width) {
    bool is_multi_line = !!(field->flags & Base_UI_Text_Field_Flag_MULTI_LINE);
    Platform *platform = ui->user_data;
    ui_Text_Measurement line_measurement = base_ui_measure_text(ui, "Mg", style, 0);
    Base_UI_Text_Layout layout = { .line_height = line_measurement.size[ui_Y] };
    layout.lines = arena_make(platform->frame_arena, (size_t)field->count + 1, Base_UI_Text_Line);
    text_input_Span span = { .data = field->buffer, .count = field->count };
    text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count };
    const Base_UI_Paragraph_Style *paragraph = &field->paragraph;
    f32 right_edge = paragraph->tail_indent > 0 ? paragraph->tail_indent : wrap_width + paragraph->tail_indent;
    bool wraps = is_multi_line && wrap_width > 0;

    u32 position = 0;
    bool starts_paragraph = true;
    bool needs_line = true;
    u32 text_size = field->count;
    for (u32 line_number = 0; needs_line && line_number <= text_size; line_number += 1) {
        u32 line_start = position;
        u32 hard_end = line_start;
        while (hard_end < field->count && field->buffer[hard_end] != '\n') hard_end += 1;
        u32 line_end = hard_end;
        u32 next_start = hard_end < field->count ? hard_end + 1 : hard_end;

        f32 indent = starts_paragraph ? paragraph->first_line_head_indent : paragraph->head_indent;
        bool may_wrap = wraps && line_start < hard_end && right_edge > indent;
        if (may_wrap) {
            u32 fitting_end = line_start;
            u32 scan = line_start;
            bool scanned = false;
            for (u32 word_number = 0; !scanned && word_number <= text_size; word_number += 1) {
                u32 word_end = scan;
                while (word_end < hard_end && !base_ui__is_space_or_tab(field->buffer[word_end])) word_end += 1;
                u32 after_spaces = word_end;
                while (after_spaces < hard_end && base_ui__is_space_or_tab(field->buffer[after_spaces])) after_spaces += 1;
                bool fits = base_ui__text_x(ui, field, style, line_start, word_end, indent) <= right_edge;
                if (fits) {
                    fitting_end = after_spaces;
                    scan = after_spaces;
                }
                scanned = !fits || after_spaces >= hard_end;
            }
            bool paragraph_fits = fitting_end >= hard_end;
            if (!paragraph_fits && fitting_end > line_start) {
                line_end = fitting_end;
                next_start = fitting_end;
            }
            if (!paragraph_fits && fitting_end == line_start) {
                u32 cut = (u32)text_input_offset_from_movement(text, line_start, text_input_Movement_RIGHT);
                bool grows = true;
                for (u32 character_number = 0; grows && character_number <= text_size; character_number += 1) {
                    u32 next_cut = (u32)text_input_offset_from_movement(text, cut, text_input_Movement_RIGHT);
                    grows = next_cut > cut && next_cut <= hard_end && base_ui__text_x(ui, field, style, line_start, next_cut, indent) <= right_edge;
                    if (grows) cut = next_cut;
                }
                line_end = cut;
                next_start = cut;
            }
        }

        u32 content_end = line_end;
        while (content_end > line_start && base_ui__is_space_or_tab(field->buffer[content_end - 1])) content_end -= 1;
        f32 alignment_shift = 0;
        if (wraps) {
            static const f32 alignment_fractions[ui_Align_COUNT] = { [ui_Align_START] = 0, [ui_Align_CENTER] = 0.5f, [ui_Align_END] = 1.f, [ui_Align_BASELINE] = 0 };
            f32 content_right = base_ui__text_x(ui, field, style, line_start, content_end, indent);
            alignment_shift = MAX(right_edge - content_right, 0) * alignment_fractions[paragraph->alignment];
        }
        layout.lines[layout.line_count] = (Base_UI_Text_Line){ .start = line_start, .end = line_end, .content_end = content_end, .next_start = next_start, .indent = indent, .alignment_shift = alignment_shift };
        layout.line_count += 1;
        starts_paragraph = line_end == hard_end;
        position = next_start;
        bool ends_with_newline = hard_end < field->count && next_start == field->count;
        needs_line = next_start < field->count || ends_with_newline;
        needs_line = needs_line && layout.line_count <= field->count;
    }
    return layout;
}

static u32 base_ui__text_line_of(const Base_UI_Text_Layout *layout, u64 offset) {
    u32 line = 0;
    for (u32 i = 1; i < layout->line_count; i += 1) {
        if (layout->lines[i].start <= offset) line = i;
    }
    return line;
}

// TODO(felix): Bidirectional text: visual caret position, selection rectangles and arrow-key direction in mixed right-to-left and left-to-right lines.
static f32 base_ui__text_offset_x(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, const Base_UI_Text_Layout *layout, u64 offset) {
    const Base_UI_Text_Line *line = &layout->lines[base_ui__text_line_of(layout, offset)];
    f32 x = line->alignment_shift + base_ui__text_x(ui, field, style, line->start, (u32)offset, line->indent);
    return x;
}

static u32 base_ui__text_offset_at(ui_State *ui, Base_UI_Text_Field *field, ui_Style style, const Base_UI_Text_Layout *layout, u32 line_index, f32 x) {
    const Base_UI_Text_Line *line = &layout->lines[line_index];
    bool is_soft_wrapped = line_index + 1 < layout->line_count && line->end == line->next_start;
    u32 last_offset = line->end;
    text_input_Span span = { .data = field->buffer, .count = field->count };
    text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count };
    if (is_soft_wrapped && last_offset > line->start) last_offset = (u32)text_input_offset_from_movement(text, last_offset, text_input_Movement_LEFT);
    u32 nearest_offset = line->start;
    f32 nearest_distance = fabsf(x - (line->alignment_shift + line->indent));
    for (u32 character_number = 0, offset = line->start; character_number < last_offset && offset < last_offset; character_number += 1) {
        offset = (u32)text_input_offset_from_movement(text, offset, text_input_Movement_RIGHT);
        f32 distance = fabsf(x - (line->alignment_shift + base_ui__text_x(ui, field, style, line->start, offset, line->indent)));
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest_offset = offset;
        }
    }
    return nearest_offset;
}

static void base_text_history_record(Arena *arena, Base_UI_Text_History *history, text_input_Result result, const char *removed, text_input_State before, Base_UI_Text_Edit_Kind kind, f64 seconds) {
    history->edit_count = history->applied_count;
    Base_UI_Text_Edit *top = history->edit_count > 0 ? &history->edits[history->edit_count - 1] : 0;
    history->byte_count = top != 0 ? top->bytes_offset + top->removed_count + top->inserted_count : 0;
    u32 removed_count = (u32)(result.edit_end - result.edit_start);
    u32 inserted_count = (u32)result.insert_count;
    history->bytes = arena_array_reserve(arena, history->bytes, history->byte_count, &history->byte_capacity, history->byte_count + removed_count + inserted_count);

    static const f64 base_text_history_pause_seconds = 1.5;
    bool follows_without_pause = seconds - history->seconds_of_last_edit <= base_text_history_pause_seconds;
    bool extends_top = top != 0 && history->extends_last_edit && follows_without_pause && top->kind == kind && kind != Base_UI_Text_Edit_Kind_OTHER;
    bool continues_typing = extends_top && kind == Base_UI_Text_Edit_Kind_TYPING && removed_count == 0 && result.edit_start == top->start + top->inserted_count;
    bool continues_backward_delete = extends_top && kind == Base_UI_Text_Edit_Kind_DELETE_BACKWARD && inserted_count == 0 && result.edit_end == top->start;
    bool continues_forward_delete = extends_top && kind == Base_UI_Text_Edit_Kind_DELETE_FORWARD && inserted_count == 0 && result.edit_start == top->start;
    char *end = history->bytes + history->byte_count;
    if (continues_typing) {
        if (inserted_count > 0) memcpy(end, result.insert, inserted_count);
        top->inserted_count += inserted_count;
        top->after = result.state;
    } else if (continues_forward_delete) {
        if (removed_count > 0) memcpy(end, removed, removed_count);
        top->removed_count += removed_count;
        top->after = result.state;
    } else if (continues_backward_delete) {
        char *top_removed = history->bytes + top->bytes_offset;
        for (u32 i = top->removed_count; i > 0; i -= 1) top_removed[i - 1 + removed_count] = top_removed[i - 1];
        if (removed_count > 0) memcpy(top_removed, removed, removed_count);
        top->start = (u32)result.edit_start;
        top->removed_count += removed_count;
        top->after = result.state;
    } else {
        history->edits = arena_array_reserve(arena, history->edits, history->edit_count, &history->edit_capacity, history->edit_count + 1);
        history->edits[history->edit_count] = (Base_UI_Text_Edit){
            .start = (u32)result.edit_start,
            .removed_count = removed_count,
            .inserted_count = inserted_count,
            .bytes_offset = history->byte_count,
            .before = before,
            .after = result.state,
            .kind = kind,
        };
        if (removed_count > 0) memcpy(end, removed, removed_count);
        if (inserted_count > 0) memcpy(end + removed_count, result.insert, inserted_count);
        history->edit_count += 1;
    }
    history->byte_count += removed_count + inserted_count;
    history->applied_count = history->edit_count;
    history->seconds_of_last_edit = seconds;
    history->extends_last_edit = kind != Base_UI_Text_Edit_Kind_OTHER;
}

static text_input_Result base_text_history_redo(Base_UI_Text_History *history, text_input_State current) {
    text_input_Result result = { .state = current };
    if (history->applied_count < history->edit_count) {
        const Base_UI_Text_Edit *edit = &history->edits[history->applied_count];
        result = (text_input_Result){
            .has_edit = true,
            .edit_start = edit->start,
            .edit_end = edit->start + edit->removed_count,
            .insert = history->bytes + edit->bytes_offset + edit->removed_count,
            .insert_count = edit->inserted_count,
            .state = edit->after,
        };
        history->applied_count += 1;
    }
    history->extends_last_edit = false;
    return result;
}

static text_input_Result base_text_history_undo(Base_UI_Text_History *history, text_input_State current) {
    text_input_Result result = { .state = current };
    if (history->applied_count > 0) {
        history->applied_count -= 1;
        const Base_UI_Text_Edit *edit = &history->edits[history->applied_count];
        result = (text_input_Result){
            .has_edit = true,
            .edit_start = edit->start,
            .edit_end = edit->start + edit->inserted_count,
            .insert = history->bytes + edit->bytes_offset,
            .insert_count = edit->removed_count,
            .state = edit->before,
        };
    }
    history->extends_last_edit = false;
    return result;
}

META(allow_ignored_result)
static ui_Box *base_ui__text_field_floating_text(ui_State *ui, const char *text, u32 count, ui_Style style, f32 x, f32 y) {
    Platform *platform = ui->user_data;
    char *copy = arena_make(platform->frame_arena, (size_t)count + 1, char);
    memcpy(copy, text, count);
    copy[count] = 0;
    ui_Box *box = ui_push(ui, ui_Flag_FLOATING | ui_Flag_CLIP_TO_PARENT, 0);
    box->display_string = copy;
    if (count > 0) box->flags |= ui_Flag_DRAW_TEXT;
    box->style = style;
    box->float_offset_from_parent_top_left[ui_X] = x;
    box->float_offset_from_parent_top_left[ui_Y] = y;
    return box;
}

META(allow_ignored_result)
static ui_Box *base_ui__text_field_rectangle(ui_State *ui, u32 color, f32 x, f32 y, f32 width, f32 height) {
    ui_Box *box = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
    box->float_offset_from_parent_top_left[ui_X] = x;
    box->float_offset_from_parent_top_left[ui_Y] = y;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height };
    box->style.bg_color = color;
    return box;
}

// TODO(felix): Edit menu items that act on the focused field, drag and drop of selected text, and accessibility (UI Automation TextPattern, NSAccessibility).
// TODO(felix): Finish text editing with a finger, like selection handles. How much the OS does for us differs per platform.
static Base_UI_Text_Field_Result base_ui_text_field(ui_State *ui, Base_UI_Text_Field *field, const char *format, ...) {
    assert(field->capacity > 0 && field->count < field->capacity);
    Platform *platform = ui->user_data;
    const u32 *colors = base_ui_theme->colors;
    field->buffer[field->count] = 0;
    Base_UI_Text_History *history = &field->history;
    bool text_changed_outside_field = history->edit_count > 0 && history->text_count_after_last_edit != field->count;
    if (text_changed_outside_field) {
        history->edit_count = 0;
        history->applied_count = 0;
        history->byte_count = 0;
        history->extends_last_edit = false;
    }

    ui_Style text_style = field->text_style;
    if (text_style.font_size <= 0) text_style.font_size = base_ui_theme->metrics.font_size;
    if (text_style.fg_color == 0) text_style.fg_color = colors[Base_UI_Color_TEXT];
    bool is_multi_line = !!(field->flags & Base_UI_Text_Field_Flag_MULTI_LINE);
    bool is_search = !!(field->flags & Base_UI_Text_Field_Flag_SEARCH);
    bool is_borderless = !!(field->flags & Base_UI_Text_Field_Flag_BORDERLESS);
    ui_Text_Measurement line_measurement = base_ui_measure_text(ui, "Mg", text_style, 0);
    f32 border_width = is_borderless ? 0 : 1.f;
    f32 padding_vertical = is_borderless ? 0 : base_ui_theme->metrics.text_field_padding_vertical;
    bool is_as_high_as_button = !!(field->flags & Base_UI_Text_Field_Flag_BUTTON_HEIGHT);
    if (is_as_high_as_button) padding_vertical = base_ui_theme->push_button_style.padding[ui_Side_TOP] - border_width;
    f32 line_height = line_measurement.size[ui_Y];
    f32 single_line_height = line_height + 2.f * (padding_vertical + border_width);
    static const f32 search_icon_size_in_font_sizes_max = 1.2f;
    f32 search_icon_size = roundf(MIN(0.7f * single_line_height, search_icon_size_in_font_sizes_max * text_style.font_size));
    f32 padding_left = is_borderless ? 0 : base_ui_theme->metrics.text_field_padding_horizontal;
    f32 padding_right = padding_left;
    if (is_search) {
        padding_left = 0.3f * single_line_height + search_icon_size + 3.f;
        padding_right = 0.3f * single_line_height + search_icon_size;
    }
    if (field->flags & Base_UI_Text_Field_Flag_COMBO_BOX) padding_right += base_ui_theme->metrics.combo_box_arrow_width;

    va_list arguments;
    va_start(arguments, format);
    ui_Flags box_flags = ui_Flag_CHILD_AXIS_X | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT;
    if (!is_borderless) box_flags |= ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
    ui_Box box_last_frame = {0};
    ui_Box *box = ui_pushv(ui, box_flags, &box_last_frame, format, arguments);
    va_end(arguments);
    box->size[ui_Y] = is_multi_line ? (ui_Size){ .kind = ui_Size_Kind_GROW } : (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = single_line_height };
    static const f32 width_min_in_font_sizes = 8.f;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW, .min = width_min_in_font_sizes * text_style.font_size };
    box->baseline_from_top = border_width + padding_vertical + line_measurement.ascent;
    u32 field_color = is_search ? colors[Base_UI_Color_SEARCH_FIELD] : colors[Base_UI_Color_COMBO_BOX_FIELD];
    box->style.bg_color = field_color;
    box->style.border_color = colors[Base_UI_Color_CONTROL_BORDER];
    box->style.border_width = border_width;
    box->style.fg_color = colors[Base_UI_Color_TEXT];
    if (is_search) box->style.border_radius = 0.5f * single_line_height;
    if (is_borderless) box->flags &= ~(ui_Flags)ui_Flag_FOCUSED;

    ui_Box *previous_parent = ui_set_parent(ui, box);
    bool shows_cancel = is_search && field->count > 0;
    bool cancel_is_clicked = false;
    if (shows_cancel) {
        f32 cancel_size = roundf(0.6f * single_line_height);
        ui_Box cancel_last_frame = {0};
        ui_Box *cancel = base_ui__push(ui, ui_Flag_FLOATING | ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND, &cancel_last_frame, "##text field cancel %x", box->key_hash);
        cancel->float_offset_from_parent_top_left[ui_X] = box->rectangle.size[ui_X] - 0.5f * (single_line_height + cancel_size);
        cancel->float_offset_from_parent_top_left[ui_Y] = 0.5f * (single_line_height - cancel_size);
        cancel->size[ui_X] = cancel->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cancel_size };
        cancel->style.bg_color = colors[Base_UI_Color_TEXT_DISABLED];
        cancel->style.border_radius = 0.5f * cancel_size;
        cancel->style.fg_color = field_color;
        cancel->user_data = base_ui_icon_user_data(base_ui_icons.cross, 0, false);
        base_ui__look_fade_if_changed(ui, cancel, &cancel_last_frame);
        cancel_is_clicked = !!(cancel->flags & ui_Flag_CLICKED);
    }

    bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
    bool mouse_is_over_or_dragging = ui->hovered_box == box || ui->held_box == box;
    if (mouse_is_over_or_dragging && !is_disabled) platform->cursor_shape = Cursor_Shape_TEXT;

    bool any_mouse_button_went_down = false;
    for (ui_Mouse_Button button = 0; button < ui_Mouse_Button_COUNT; button += 1) any_mouse_button_went_down = any_mouse_button_went_down || ui->mouse_clicked[button];
    if (base_ui__dialog_awaiting_focus != 0 && !is_disabled) {
        ui_Box *ancestor = box;
        for (int i = 0; ancestor != 0 && ancestor != base_ui__dialog_awaiting_focus && i < UI_MAX_BOX_SLOTS; i += 1) ancestor = ancestor->parent;
        if (ancestor != 0) {
            ui->focused_box = box;
            box->flags |= ui_Flag_FOCUSED;
            base_ui__dialog_awaiting_focus = 0;
        }
    }

    bool takes_focus = field->takes_focus && !is_disabled;
    field->takes_focus = false;
    if (takes_focus) {
        ui->focused_box = box;
        box->flags |= ui_Flag_FOCUSED;
    }

    bool was_focused = base_ui__text_focus_box == box;
    bool tab_moved_focus_here = !was_focused && ui->focused_box == box;
    bool focus_moved_away = was_focused && ui->focused_box != 0 && ui->focused_box != box;
    bool pressed_here = ui->pressed_box == box;
    bool pressed_child = ui->pressed_box != 0 && ui->pressed_box->parent == box;
    bool right_pressed_child = ui->right_pressed_box != 0 && ui->right_pressed_box->parent == box;
    bool right_pressed_here = ui->right_pressed_box == box || right_pressed_child;
    bool press_takes_focus = any_mouse_button_went_down && !field->press_keeps_focus;
    bool clicked_elsewhere = was_focused && press_takes_focus && !pressed_here && !pressed_child && !right_pressed_here && !field->context_menu_is_open;
    bool stays_focused = was_focused && !focus_moved_away && !clicked_elsewhere;
    bool has_focus = stays_focused || pressed_here || pressed_child || right_pressed_here || tab_moved_focus_here;
    bool is_focused = has_focus && !is_disabled;
    if (is_focused) {
        base_ui__text_focus_box = box;
        base_ui__text_focus_is_multi_line = is_multi_line;
        ui->focused_box = box;
        f64 seconds_since_press = ui->seconds - field->last_press_seconds;
        bool next_press_may_be_double = seconds_since_press <= ui->double_click_seconds;
        if (next_press_may_be_double) box->flags |= ui_Flag_KEEPS_FINGER;
        bool must_let_go_later = next_press_may_be_double && !ui->hover_is_supported;
        if (must_let_go_later) ui_request_frame(ui, ui->double_click_seconds - seconds_since_press + 0.001);
    } else if (was_focused) {
        base_ui__text_focus_box = 0;
    }
    Base_UI_Text_Field_Result result = { .box = box };
    result.is_focused = is_focused;

    f32 text_left = border_width + padding_left;
    f32 inner_width = box->rectangle.size[ui_X] - text_left - border_width - padding_right;
    f32 text_top = border_width + padding_vertical;
    f32 inner_height = box->rectangle.size[ui_Y] - 2.f * text_top;
    Base_UI_Text_Layout layout = base_ui__text_layout(ui, field, text_style, inner_width);

    u32 command_count = 0;
    text_input_Command commands[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    if (cancel_is_clicked) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        commands[command_count + 1] = (text_input_Command){ .kind = text_input_Command_Kind_DELETE };
        command_count += 2;
    }
    if (tab_moved_focus_here) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        command_count += 1;
    }

    bool pointer_is_finger = !ui->hover_is_supported;
    box->takes_long_press = pointer_is_finger && !is_disabled;
    bool drag_selects = !pointer_is_finger || field->press_count > 1;
    bool finger_lifts = ui->long_released_box == box && field->finger_moves_caret;
    bool finger_holds = ui->long_held_box == box;
    if (!finger_holds) field->finger_moves_caret = false;
    bool right_presses = right_pressed_here && !is_disabled;
    bool mouse_opens_menu = right_presses && !finger_holds;
    bool opens_menu = finger_lifts || mouse_opens_menu;
    f32 menu_line_top = 0;
    App_Frame_Info *frame = &platform->frame;
    bool drags = is_focused && !pressed_here && ui->held_box == box && drag_selects;
    if (pressed_here || drags || right_presses || finger_holds || finger_lifts) {
        f32 mouse_x = ui_mouse_position(ui)[ui_X] - (box->rectangle.position[ui_X] + text_left) + field->scroll[ui_X];
        f32 mouse_y = ui_mouse_position(ui)[ui_Y] - (box->rectangle.position[ui_Y] + text_top) + field->scroll[ui_Y];
        i32 line_index = (i32)floorf(mouse_y / MAX(layout.line_height, 1.f));
        line_index = CLAMP(line_index, 0, (i32)layout.line_count - 1);
        u32 nearest_offset = base_ui__text_offset_at(ui, field, text_style, &layout, (u32)line_index, mouse_x);
        menu_line_top = (f32)line_index * layout.line_height;
        u64 selection_start = MIN(field->state.head, field->state.tail);
        u64 selection_end = MAX(field->state.head, field->state.tail);
        bool is_in_selection = selection_start < selection_end && selection_start <= nearest_offset && nearest_offset <= selection_end;
        bool may_be_double_press = ui->seconds - field->last_press_seconds <= ui->double_click_seconds;
        bool finger_taps_selection = pressed_here && pointer_is_finger && was_focused && is_in_selection && !may_be_double_press;
        if (finger_taps_selection) opens_menu = true;
        else if (pressed_here) {
            bool continues_clicks = may_be_double_press && field->press_count < 3;
            field->press_count = continues_clicks ? (u8)(field->press_count + 1) : 1;
            field->last_press_seconds = ui->seconds;
            bool extends_selection = was_focused && !!(app_modifiers_down(frame) & App_Modifier_SHIFT);
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CLICK, .offset = nearest_offset, .click_count = field->press_count, .extends_selection = extends_selection };
            command_count += 1;
        } else if (right_presses) {
            field->finger_moves_caret = finger_holds && !is_in_selection;
            if (finger_holds && is_in_selection) opens_menu = true;
            if (!is_in_selection) {
                commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CLICK, .offset = nearest_offset, .click_count = 1 };
                command_count += 1;
            }
        } else if (field->finger_moves_caret) {
            bool caret_moves = nearest_offset != field->state.head;
            if (caret_moves) {
                commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CLICK, .offset = nearest_offset, .click_count = 1 };
                command_count += 1;
            }
        } else if (drags) {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_DRAG, .offset = nearest_offset };
            command_count += 1;
        }
    }

    typedef struct { i8 line_step; bool steps_page; } Vertical_Step;
    Vertical_Step vertical_steps[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    Base_Text_Shortcut_Action command_actions[2 * APP_INPUT_EVENT_CAPACITY + 8] = {0};
    u32 input_event_count = frame->input_event_count;
    for (u32 event_index = 0; is_focused && event_index < input_event_count; event_index += 1) {
        App_Input_Event event = frame->input_events[event_index];
        if (event.key == App_Key_NIL) {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = frame->input_text + event.text_offset, .insert_count = event.text_count };
            command_count += 1;
        }
        const Base_Text_Shortcut *found = 0;
        for (u32 i = 0; event.key != App_Key_NIL && found == 0 && i < base_text_shortcuts.count; i += 1) {
            const Base_Text_Shortcut *shortcut = &base_text_shortcuts.shortcuts[i];
            bool applies = !shortcut->is_multi_line_only || is_multi_line;
            bool matches = shortcut->key == event.key && shortcut->modifiers == event.modifiers && applies;
            if (matches) found = shortcut;
        }
        bool is_menu_equivalent = false;
        if (found != 0) is_menu_equivalent = found->action != Base_Text_Shortcut_Action_COMMAND || found->command.kind == text_input_Command_Kind_COPY || found->command.kind == text_input_Command_Kind_CUT || found->command.kind == text_input_Command_Kind_SELECT_ALL;
        bool is_editing_shortcut = found != 0 && !is_menu_equivalent;
        bool is_typed_text = event.key == App_Key_NIL;
        bool hides_cursor = is_typed_text || is_editing_shortcut;
        if (hides_cursor) {
            base_ui__cursor_is_hidden_by_typing = true;
            base_ui__mouse_position_at_typing = base_platform_mouse_position(platform);
        }
        bool submits = !is_multi_line && event.key == App_Key_RETURN && event.modifiers == 0;
        if (submits) result.submitted = true;
        bool search_is_cleared = is_search && event.key == App_Key_ESCAPE && event.modifiers == 0 && field->count > 0;
        if (search_is_cleared) {
            commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
            commands[command_count + 1] = (text_input_Command){ .kind = text_input_Command_Kind_DELETE };
            command_count += 2;
        }
        if (found != 0) {
            text_input_Command command = found->command;
            if (found->action == Base_Text_Shortcut_Action_PASTE) {
                String pasted = os_clipboard_text(platform->frame_arena);
                command.insert = pasted.data;
                command.insert_count = pasted.count;
            }
            vertical_steps[command_count] = (Vertical_Step){ .line_step = found->line_step, .steps_page = found->steps_page };
            command_actions[command_count] = found->action;
            commands[command_count] = command;
            command_count += 1;
        }
    }

    Base_UI_Menu context_menu = base_ui_menu_context_begin(ui, opens_menu, "##text field menu %x", box->key_hash);
    bool places_menu_for_finger = opens_menu && pointer_is_finger;
    if (places_menu_for_finger) {
        Base_UI_Popup_Menu *menu = &base_ui__popup_menu;
        menu->prefers_above_anchor = true;
        menu->outlines_anchor = false;
        menu->anchor = box->rectangle;
        if (is_multi_line) {
            menu->anchor.position[ui_Y] += text_top - field->scroll[ui_Y] + menu_line_top;
            menu->anchor.size[ui_Y] = layout.line_height;
        }
    }
    field->context_menu_is_open = context_menu.is_open;
    u64 copy_byte_count_max = ((u64)field->capacity + 1) * sizeof(u16);
    platform->clipboard_byte_count_max = MAX(platform->clipboard_byte_count_max, copy_byte_count_max);
    Base_UI_Shortcut no_shortcut = {0};
    Base_UI_Menu_Item_Flags needs_selection = field->state.head != field->state.tail ? 0 : Base_UI_Menu_Item_Flag_DISABLED;
    Base_UI_Menu_Item_Flags needs_text = field->count > 0 ? 0 : Base_UI_Menu_Item_Flag_DISABLED;
    bool cuts = base_ui_menu_item(ui, &context_menu, needs_selection, no_shortcut, "Cut");
    bool copies = base_ui_menu_item(ui, &context_menu, needs_selection, no_shortcut, "Copy");
    bool pastes = base_ui_menu_item(ui, &context_menu, 0, no_shortcut, "Paste");
    base_ui_menu_separator(ui, &context_menu);
    bool selects_all = base_ui_menu_item(ui, &context_menu, needs_text, no_shortcut, "Select All");
    if (cuts) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_CUT };
        command_count += 1;
    }
    if (copies) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_COPY };
        command_count += 1;
    }
    if (pastes) {
        String pasted = os_clipboard_text(platform->frame_arena);
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = pasted.data, .insert_count = pasted.count };
        command_actions[command_count] = Base_Text_Shortcut_Action_PASTE;
        command_count += 1;
    }
    if (selects_all) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_SELECT_ALL };
        command_count += 1;
    }
    bool commits_composition = was_focused && !is_focused && frame->composition_text_count > 0;
    if (commits_composition) {
        commands[command_count] = (text_input_Command){ .kind = text_input_Command_Kind_INSERT, .insert = frame->composition_text, .insert_count = frame->composition_text_count };
        command_count += 1;
    }

    for (u32 i = 0; i < command_count; i += 1) {
        text_input_Command command = commands[i];
        if (!is_multi_line) {
            u64 line_count = 0;
            while (line_count < command.insert_count && command.insert[line_count] != '\n' && command.insert[line_count] != '\r') line_count += 1;
            command.insert_count = line_count;
        }
        const Base_UI_Text_Line *head_line = &layout.lines[base_ui__text_line_of(&layout, field->state.head)];
        bool is_vertical = command.movement == text_input_Movement_OFFSET_VERTICAL;
        if (is_vertical) {
            f32 x = field->state.caret_x_for_vertical_moves_is_known ? field->state.caret_x_for_vertical_moves : base_ui__text_offset_x(ui, field, text_style, &layout, field->state.head);
            i32 lines_per_page = MAX((i32)(inner_height / MAX(layout.line_height, 1.f)) - 1, 1);
            i32 step = vertical_steps[i].line_step * (vertical_steps[i].steps_page ? lines_per_page : 1);
            i32 target_line = (i32)base_ui__text_line_of(&layout, field->state.head) + step;
            u32 offset = target_line < 0 ? 0 : field->count;
            if (0 <= target_line && target_line < (i32)layout.line_count) offset = base_ui__text_offset_at(ui, field, text_style, &layout, (u32)target_line, x);
            command.offset = offset;
            field->state.caret_x_for_vertical_moves = x;
            field->state.caret_x_for_vertical_moves_is_known = true;
        }
        bool moves_to_line_edge = command.movement == text_input_Movement_LINE_START || command.movement == text_input_Movement_LINE_END;
        bool moves_to_visual_line_edge = is_multi_line && moves_to_line_edge;
        bool is_mouse_command = command.kind == text_input_Command_Kind_CLICK || command.kind == text_input_Command_Kind_DRAG;
        if (moves_to_visual_line_edge && !is_mouse_command) {
            bool is_soft_wrapped = head_line->end == head_line->next_start && head_line->next_start < field->count;
            u32 line_end = is_soft_wrapped ? head_line->content_end : head_line->end;
            command.offset = command.movement == text_input_Movement_LINE_START ? head_line->start : line_end;
            command.movement = text_input_Movement_OFFSET;
        }
        Base_Text_Shortcut_Action action = command_actions[i];
        text_input_Result command_result = {0};
        if (action == Base_Text_Shortcut_Action_UNDO) command_result = base_text_history_undo(history, field->state);
        else if (action == Base_Text_Shortcut_Action_REDO) command_result = base_text_history_redo(history, field->state);
        else {
            text_input_Span span = { .data = field->buffer, .count = field->count };
            text_input_Text text = { .spans = &span, .span_count = 1, .total_count = field->count, .capacity = field->capacity - 1, .flags = field->text_input_flags };
            command_result = text_input_command(field->state, text, command);
        }
        bool is_history_step = action == Base_Text_Shortcut_Action_UNDO || action == Base_Text_Shortcut_Action_REDO;
        bool records_edit = command_result.has_edit && !is_history_step;
        if (records_edit) {
            Base_UI_Text_Edit_Kind kind = Base_UI_Text_Edit_Kind_OTHER;
            bool is_typing = command.kind == text_input_Command_Kind_INSERT && action == Base_Text_Shortcut_Action_COMMAND;
            if (is_typing) kind = Base_UI_Text_Edit_Kind_TYPING;
            text_input_State before = field->state;
            bool deletes_at_caret = command.kind == text_input_Command_Kind_DELETE && before.head == before.tail;
            if (deletes_at_caret) kind = command_result.edit_end == before.head ? Base_UI_Text_Edit_Kind_DELETE_BACKWARD : Base_UI_Text_Edit_Kind_DELETE_FORWARD;
            base_text_history_record(platform->persistent_arena, history, command_result, field->buffer + command_result.edit_start, before, kind, ui->seconds);
        }
        if (!command_result.has_edit && !is_history_step) history->extends_last_edit = false;
        if (command_result.has_copy) (void)os_clipboard_set((OS_Clipboard_Content){ .type = OS_Clipboard_Content_Type_TEXT_UTF8, .bytes = { .data = field->buffer + command_result.copy_start, .count = command_result.copy_end - command_result.copy_start } });
        field->count = (u32)text_input_buffer_edit(field->buffer, field->count, command_result);
        field->buffer[field->count] = 0;
        field->state = command_result.state;
        field->caret_shown_since_seconds = ui->seconds;
        result.changed = result.changed || command_result.has_edit;
        if (command_result.has_edit) {
            history->text_count_after_last_edit = field->count;
            layout = base_ui__text_layout(ui, field, text_style, inner_width);
        }
    }

    bool shows_composition = is_focused && was_focused && frame->composition_text_count > 0;
    u64 composition_start = MIN(field->state.head, field->state.tail);
    u64 composition_end = composition_start + frame->composition_text_count;
    Base_UI_Text_Field composed_field = *field;
    if (shows_composition) {
        u64 replaced_end = MAX(field->state.head, field->state.tail);
        u32 composed_count = (u32)(field->count - (replaced_end - composition_start) + frame->composition_text_count);
        char *composed_buffer = arena_make(platform->frame_arena, (size_t)composed_count + 1, char);
        memcpy(composed_buffer, field->buffer, composition_start);
        memcpy(composed_buffer + composition_start, frame->composition_text, frame->composition_text_count);
        memcpy(composed_buffer + composition_end, field->buffer + replaced_end, field->count - replaced_end);
        composed_buffer[composed_count] = 0;
        composed_field.buffer = composed_buffer;
        composed_field.count = composed_count;
        composed_field.capacity = composed_count + 1;
        composed_field.state.head = composition_start + MIN(frame->composition_caret, frame->composition_text_count);
        composed_field.state.tail = composed_field.state.head;
        layout = base_ui__text_layout(ui, &composed_field, text_style, inner_width);
    }
    Base_UI_Text_Field *shown = shows_composition ? &composed_field : field;

    f32 caret_x = base_ui__text_offset_x(ui, shown, text_style, &layout, shown->state.head);
    f32 caret_y = (f32)base_ui__text_line_of(&layout, shown->state.head) * layout.line_height;
    if (inner_width > 0 && !is_multi_line) {
        if (caret_x - field->scroll[ui_X] > inner_width) field->scroll[ui_X] = caret_x - inner_width;
        if (caret_x < field->scroll[ui_X]) field->scroll[ui_X] = caret_x;
        f32 text_width = base_ui__text_offset_x(ui, shown, text_style, &layout, shown->count);
        field->scroll[ui_X] = CLAMP(field->scroll[ui_X], 0, MAX(0, text_width + 1.f - inner_width));
    }
    if (inner_height > 0 && is_multi_line) {
        if (caret_y + layout.line_height - field->scroll[ui_Y] > inner_height) field->scroll[ui_Y] = caret_y + layout.line_height - inner_height;
        if (caret_y < field->scroll[ui_Y]) field->scroll[ui_Y] = caret_y;
        f32 content_height = (f32)layout.line_count * layout.line_height;
        field->scroll[ui_Y] = CLAMP(field->scroll[ui_Y], 0, MAX(0, content_height - inner_height));
    }
    f32 origin_x = text_left - field->scroll[ui_X];
    f32 origin_y = text_top - field->scroll[ui_Y];

    if (is_search) {
        ui_Box *magnifier = base_ui_icon(ui, base_ui_icons.magnifier, 0, search_icon_size, search_icon_size, false);
        magnifier->flags |= ui_Flag_FLOATING;
        magnifier->shared_hash = box->key_hash + 1;
        magnifier->float_offset_from_parent_top_left[ui_X] = 0.3f * single_line_height;
        magnifier->float_offset_from_parent_top_left[ui_Y] = 0.5f * (single_line_height - search_icon_size);
        magnifier->style.fg_color = colors[Base_UI_Color_TEXT_SECONDARY];
    }

    u64 selection_start = MIN(shown->state.head, shown->state.tail);
    u64 selection_end = MAX(shown->state.head, shown->state.tail);
    bool has_selection = selection_start != selection_end;
    for (u32 line_index = 0; is_focused && has_selection && line_index < layout.line_count; line_index += 1) {
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        bool overlaps = selection_start <= line->end && selection_end > line->start;
        if (overlaps) {
            bool continues_past_line = selection_end > line->end && line_index + 1 < layout.line_count;
            u64 from = MAX(selection_start, line->start);
            u64 to = MIN(selection_end, line->end);
            f32 left = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)from, line->indent);
            f32 right = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)to, line->indent);
            if (continues_past_line) right = is_multi_line && inner_width > 0 ? MAX(right, inner_width) : right + 4.f;
            if (right > left) {
                f32 line_top = origin_y + (f32)line_index * layout.line_height;
                u32 selection_color = frame->window_is_focused ? colors[Base_UI_Color_TEXT_SELECTION] : colors[Base_UI_Color_LIST_SELECTION_FLAT];
                base_ui__text_field_rectangle(ui, selection_color, origin_x + left, line_top, right - left, layout.line_height);
            }
        }
    }

    bool shows_placeholder = shown->count == 0 && field->placeholder != 0;
    if (shows_placeholder) {
        ui_Style placeholder_style = text_style;
        placeholder_style.fg_color = colors[Base_UI_Color_TEXT_DISABLED];
        base_ui__text_field_floating_text(ui, field->placeholder, (u32)cstring_length(field->placeholder), placeholder_style, origin_x + field->paragraph.first_line_head_indent, origin_y);
    }
    for (u32 line_index = 0; line_index < layout.line_count; line_index += 1) {
        f32 line_top = origin_y + (f32)line_index * layout.line_height;
        bool starts_above_bottom = inner_height <= 0 || line_top <= inner_height + 2.f * text_top;
        bool is_visible = line_top + layout.line_height >= 0 && starts_above_bottom;
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        u32 segment_start = line->start;
        u32 content_end = line->content_end;
        for (u32 segment_number = 0; segment_number < content_end && is_visible && segment_start < content_end; segment_number += 1) {
            u32 segment_end = segment_start;
            while (segment_end < content_end && shown->buffer[segment_end] != '\t') segment_end += 1;
            f32 segment_x = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, segment_start, line->indent);
            if (segment_end > segment_start) base_ui__text_field_floating_text(ui, shown->buffer + segment_start, segment_end - segment_start, text_style, origin_x + segment_x, line_top);
            segment_start = segment_end + 1;
        }
    }
    for (u32 line_index = 0; shows_composition && line_index < layout.line_count; line_index += 1) {
        const Base_UI_Text_Line *line = &layout.lines[line_index];
        bool overlaps = composition_start < line->end && composition_end > line->start;
        if (overlaps) {
            u64 from = MAX(composition_start, line->start);
            u64 to = MIN(composition_end, line->end);
            f32 left = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)from, line->indent);
            f32 right = line->alignment_shift + base_ui__text_x(ui, shown, text_style, line->start, (u32)to, line->indent);
            f32 line_top = origin_y + (f32)line_index * layout.line_height;
            base_ui__text_field_rectangle(ui, text_style.fg_color, origin_x + left, line_top + layout.line_height - 1.f, right - left, 1.f);
        }
    }

    f64 caret_blink_seconds = platform->frame.caret_blink_seconds;
    bool caret_blinks = caret_blink_seconds > 0;
    bool caret_blink_is_on = !caret_blinks || fmod(ui->seconds - field->caret_shown_since_seconds, 2.0 * caret_blink_seconds) < caret_blink_seconds;
    bool caret_is_shown = is_focused && frame->window_is_focused && !has_selection;
    if (caret_is_shown && caret_blink_is_on) base_ui__text_field_rectangle(ui, colors[Base_UI_Color_TEXT], origin_x + caret_x, origin_y + caret_y, 1.f, layout.line_height);
    if (field->finger_moves_caret) {
        enum { BUBBLE_WIDTH = 132, DISTANCE_FROM_LINE = 14, BUBBLE_PADDING = 6 };
        static const f32 text_scale = 1.3f;
        ui_Style bubble_text_style = text_style;
        bubble_text_style.font_size *= text_scale;
        const Base_UI_Text_Line *line = &layout.lines[base_ui__text_line_of(&layout, shown->state.head)];
        f32 bubble_caret_x = base_ui__text_x(ui, shown, bubble_text_style, line->start, (u32)shown->state.head, 0);
        f32 bubble_line_height = layout.line_height * text_scale;
        ui_Style bubble_style = {
            .bg_color = colors[Base_UI_Color_MENU],
            .border_color = colors[Base_UI_Color_MENU_BORDER],
            .border_width = 1.f,
            .border_radius = 0.5f * bubble_line_height + (f32)BUBBLE_PADDING,
            .shadow_color = colors[Base_UI_Color_MENU_SHADOW],
            .shadow_offset = { [ui_X] = 0, [ui_Y] = base_ui_theme->metrics.menu_shadow_offset },
            .shadow_blur_radius = base_ui_theme->metrics.menu_shadow_blur,
        };
        f32 bubble_left = box->rectangle.position[ui_X] + origin_x + caret_x - 0.5f * (f32)BUBBLE_WIDTH - ui->root->rectangle.position[ui_X];
        f32 bubble_height = bubble_line_height + 2.f * (f32)BUBBLE_PADDING;
        f32 bubble_top = box->rectangle.position[ui_Y] + origin_y + caret_y - (f32)DISTANCE_FROM_LINE - bubble_height - ui->root->rectangle.position[ui_Y];
        ui_Box *bubble = 0;
        UI_PARENT(ui, ui->root) bubble = ui_push_styled(ui, ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_IGNORES_MOUSE, &bubble_style, "##text field bubble");
        bubble->float_offset_from_parent_top_left[ui_X] = CLAMP(bubble_left, 0, MAX(ui->window_size[ui_X] - (f32)BUBBLE_WIDTH, 0));
        bubble->float_offset_from_parent_top_left[ui_Y] = MAX(bubble_top, 0);
        bubble->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)BUBBLE_WIDTH };
        bubble->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bubble_height };
        enum { BUBBLE_INSET = 14 };
        ui_Box *text_area = 0;
        UI_PARENT(ui, bubble) text_area = ui_push(ui, ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE, 0);
        text_area->float_offset_from_parent_top_left[ui_X] = (f32)BUBBLE_INSET;
        text_area->float_offset_from_parent_top_left[ui_Y] = (f32)BUBBLE_PADDING;
        f32 text_area_width = (f32)BUBBLE_WIDTH - 2.f * (f32)BUBBLE_INSET;
        text_area->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = text_area_width };
        text_area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bubble_line_height };
        f32 text_area_middle = 0.5f * text_area_width;
        UI_PARENT(ui, text_area) {
            base_ui__text_field_floating_text(ui, shown->buffer + line->start, line->content_end - line->start, bubble_text_style, text_area_middle - bubble_caret_x, 0);
            base_ui__text_field_rectangle(ui, colors[Base_UI_Color_FOCUS_RING], text_area_middle, 0, 2.f, bubble_line_height);
        }
    }
    if (caret_is_shown && caret_blinks) {
        f64 seconds_into_blink = fmod(ui->seconds - field->caret_shown_since_seconds, 2.0 * caret_blink_seconds);
        ui_request_frame(ui, seconds_into_blink < caret_blink_seconds ? caret_blink_seconds - seconds_into_blink : 2.0 * caret_blink_seconds - seconds_into_blink);
    }
    if (is_focused) {
        f32 composition_x = base_ui__text_offset_x(ui, shown, text_style, &layout, composition_start);
        App_Text_Input_Flags text_input_flags = 0;
        if (is_multi_line) text_input_flags |= App_Text_Input_Flag_MULTI_LINE;
        if (is_search) text_input_flags |= App_Text_Input_Flag_SEARCH;
        f32 left = box->rectangle.position[ui_X] + origin_x + composition_x;
        f32 composition_y = (f32)base_ui__text_line_of(&layout, composition_start) * layout.line_height;
        f32 top = box->rectangle.position[ui_Y] + origin_y + composition_y;
        platform->text_input = (App_Text_Input){
            .field_id = box->key_hash,
            .flags = text_input_flags,
            .caret_rectangle = { .x = left * ui->scale, .y = top * ui->scale, .z = (left + 1.f) * ui->scale, .w = (top + layout.line_height) * ui->scale },
        };
    }
    ui_set_parent(ui, previous_parent);
    base_ui__look_fade_if_changed(ui, box, &box_last_frame);
    return result;
}

static Base_UI_Text_Field_Result base_ui_search_field(ui_State *ui, Base_UI_Text_Field *field, Base_UI_Toolbar *toolbar, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_as_high_as_button = toolbar != 0 || frame->main_pointer_is_finger;
    field->flags &= (Base_UI_Text_Field_Flags)~Base_UI_Text_Field_Flag_BUTTON_HEIGHT;
    field->flags |= Base_UI_Text_Field_Flag_SEARCH;
    if (is_as_high_as_button) field->flags |= Base_UI_Text_Field_Flag_BUTTON_HEIGHT;
    if (field->placeholder == 0) field->placeholder = "Search";

    ui_Box *magnifier = 0;
    ui_Box *magnifier_icon = 0;
    bool opens = false;
    if (toolbar != 0) {
        magnifier = base_ui_button(ui, Base_UI_Button_Role_NONE, "###search magnifier %s", key);
        (void)base_ui__button_icon_box(ui, magnifier, 0);
        magnifier_icon = base_ui__button_icon_large(ui, magnifier, base_ui_icons.magnifier);
        magnifier->shown_from = base_ui__label_leaves_at;
        base_ui_help_tag(ui, magnifier, "Search");
        opens = !!(magnifier->flags & ui_Flag_CLICKED);
    }

    App_Modifiers modifiers = app_modifiers_down(frame);
    bool command_is_down = modifiers == App_Modifier_CONTROL || modifiers == App_Modifier_SUPER;
    bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    bool find_is_pressed = frame->key_pressed[App_Key_F] && command_is_down && !menu_was_shown_last_frame;
    if (find_is_pressed && base_ui__parent_is_in_front(ui)) {
        frame->key_pressed[App_Key_F] = false;
        field->takes_focus = true;
        bool is_magnifier = magnifier != 0 && field->count == 0 && ui_is_shown(magnifier);
        opens = opens || is_magnifier;
    }
    if (opens) {
        field->takes_focus = true;
        field->search_covers_toolbar = true;
    }

    bool had_text = field->count > 0;
    Base_UI_Text_Field_Result result = base_ui_text_field(ui, field, "%s", key);

    if (toolbar != 0) {
        magnifier->shared_hash = result.box->shared_hash = result.box->key_hash;
        magnifier_icon->shared_hash = result.box->key_hash + 1;
        ui_Box *cancel = 0;
        if (field->search_covers_toolbar) {
            cancel = base_ui_button(ui, Base_UI_Button_Role_NONE, "Cancel###search cancel %s", key);
            bool escape_closes = frame->key_pressed[App_Key_ESCAPE] && result.is_focused && !had_text && !menu_was_shown_last_frame;
            bool is_cancelled = escape_closes || (cancel->flags & ui_Flag_CLICKED);
            if (is_cancelled) {
                field->buffer[0] = 0;
                field->count = 0;
                field->state = (text_input_State){0};
                result.changed = result.changed || had_text;
                result.is_focused = false;
                base_ui__text_focus_box = 0;
                ui->focused_box = 0;
                ui_request_frame(ui, 0);
            }
            bool cancel_is_in_use = ui->pressed_box == cancel || ui->held_box == cancel || ui->focused_box == cancel;
            bool cancel_may_be_clicked = cancel_is_in_use && !is_cancelled;
            field->search_covers_toolbar = result.is_focused || cancel_may_be_clicked;
            cancel->shown_from = field->search_covers_toolbar ? 0 : UI_NEVER;
        }

        if (field->search_covers_toolbar) {
            toolbar->covering_search_field = result.box;
            toolbar->covering_search_cancel = cancel;
        } else {
            static const f32 width_max_in_font_sizes = 18.f;
            result.box->size[ui_X].max = width_max_in_font_sizes * base_ui_theme->metrics.font_size;
            bool may_become_magnifier = field->count == 0 && !result.is_focused;
            if (may_become_magnifier) result.box->shown_until = base_ui__label_leaves_at;
            else magnifier->shown_from = UI_NEVER;
        }
    }
    return result;
}

static bool base_ui__is_token_separator(char c) {
    return c == ' ' || c == ',';
}

static bool base_ui_text_field_matches(const Base_UI_Text_Field *field, const char *value) {
    bool matches = field->count == 0;
    u32 value_count = (u32)cstring_length(value);
    for (u32 start = 0; !matches && start < value_count && value_count - start >= field->count; start += 1) {
        u32 same_count = 0;
        for (u32 i = 0; i < field->count; i += 1) {
            char pair[2] = { value[start + i], field->buffer[i] };
            for (u32 j = 0; j < 2; j += 1) {
                enum { CASE_BIT = 'a' - 'A' };
                bool is_upper = 'A' <= pair[j] && pair[j] <= 'Z';
                if (is_upper) pair[j] |= CASE_BIT;
            }
            same_count += pair[0] == pair[1];
        }
        matches = same_count == field->count;
    }
    return matches;
}

static Base_UI_Text_Field_Result base_ui_token_field(ui_State *ui, Base_UI_Token_Field *field, const char *format, ...) {
    Platform *platform = ui->user_data;
    const u32 *colors = base_ui_theme->colors;
    if (field->entry.buffer == 0) field->entry = (Base_UI_Text_Field){ .buffer = field->entry_buffer, .capacity = BASE_UI_TOKEN_ENTRY_CAPACITY, .flags = Base_UI_Text_Field_Flag_BORDERLESS };
    field->entry.text_style = field->text_style;
    field->entry.placeholder = field->tokens_count == 0 ? field->placeholder : 0;
    ui_Style text_style = field->text_style;
    if (text_style.font_size <= 0) text_style.font_size = base_ui_theme->metrics.font_size;

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);
    f32 padding = base_ui_theme->metrics.text_field_padding_horizontal;
    box->style.bg_color = colors[Base_UI_Color_COMBO_BOX_FIELD];
    box->style.border_color = colors[Base_UI_Color_CONTROL_BORDER];
    box->style.border_width = 1.f;
    box->style.child_gap = 3.f;
    box->style.child_alignment[ui_Y] = ui_Align_CENTER;
    for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) box->style.padding[side] = padding;
    if (ui->hovered_box == box) platform->cursor_shape = Cursor_Shape_TEXT;

    ui_Box *previous_parent = ui_set_parent(ui, box);
    bool a_token_was_pressed = false;
    u32 token_start = 0;
    u32 tokens_count = field->tokens_count;
    for (u32 token = 0; token < tokens_count && token_start < tokens_count; token += 1) {
        u32 token_end = token_start;
        while (token_end < field->tokens_count && field->tokens[token_end] != '\n') token_end += 1;
        bool is_selected = field->has_selected_token && field->selected_token == token;
        ui_Box token_box_last_frame = {0};
        ui_Box *token_box = base_ui__push(ui, ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_TEXT | ui_Flag_CLIP_TO_PARENT, &token_box_last_frame, "%S##token %x %u", (String){ .data = field->tokens + token_start, .count = token_end - token_start }, box->key_hash, token);
        token_box->style = text_style;
        token_box->style.bg_color = is_selected ? colors[Base_UI_Color_LIST_SELECTION_TOP] : colors[Base_UI_Color_TEXT_SELECTION];
        token_box->style.fg_color = is_selected ? colors[Base_UI_Color_SELECTION_TEXT] : colors[Base_UI_Color_TEXT];
        token_box->style.border_color = is_selected ? colors[Base_UI_Color_LIST_SELECTION_BOTTOM] : colors[Base_UI_Color_CONTROL_BORDER];
        token_box->style.border_width = 1.f;
        token_box->style.border_radius = 4.f;
        token_box->style.padding[ui_Side_LEFT] = token_box->style.padding[ui_Side_RIGHT] = 5.f;
        token_box->style.padding[ui_Side_TOP] = token_box->style.padding[ui_Side_BOTTOM] = 1.f;
        base_ui__look_fade_if_changed(ui, token_box, &token_box_last_frame);
        if (token_box->flags & ui_Flag_PRESSED_LEFT) {
            field->has_selected_token = true;
            field->selected_token = token;
            a_token_was_pressed = true;
        }
        token_start = token_end + 1;
    }
    Base_UI_Text_Field_Result entry = base_ui_text_field(ui, &field->entry, "##token entry %x", box->key_hash);
    entry.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, previous_parent);

    bool field_is_pressed = ui->pressed_box == box;
    if (field_is_pressed) {
        base_ui__text_focus_box = entry.box;
        ui->focused_box = entry.box;
        field->entry.state = (text_input_State){ .head = field->entry.count, .tail = field->entry.count };
    }
    bool any_mouse_button_went_down = false;
    for (ui_Mouse_Button button = 0; button < ui_Mouse_Button_COUNT; button += 1) any_mouse_button_went_down = any_mouse_button_went_down || ui->mouse_clicked[button];
    if (any_mouse_button_went_down && !a_token_was_pressed) field->has_selected_token = false;

    bool entry_is_focused = entry.is_focused || field_is_pressed;
    bool deletes_selected_token = false;
    bool selects_last_token = false;
    App_Frame_Info *frame = &platform->frame;
    u32 input_event_count = frame->input_event_count;
    for (u32 i = 0; entry_is_focused && i < input_event_count; i += 1) {
        App_Input_Event event = frame->input_events[i];
        bool key_deletes = event.key == App_Key_BACKSPACE || event.key == App_Key_DELETE;
        bool is_delete_key = key_deletes && event.modifiers == 0;
        bool entry_is_empty = field->entry.count == 0;
        if (is_delete_key && entry_is_empty && field->has_selected_token) deletes_selected_token = true;
        else if (event.key == App_Key_BACKSPACE && event.modifiers == 0 && entry_is_empty && field->tokens_count > 0) selects_last_token = true;
        if (event.key == App_Key_NIL) field->has_selected_token = false;
    }
    Base_UI_Text_Field_Result result = { .box = box };
    if (deletes_selected_token) {
        u32 start = 0;
        for (u32 token = 0; token < field->selected_token && start < field->tokens_count; token += 1) {
            while (start < field->tokens_count && field->tokens[start] != '\n') start += 1;
            start += 1;
        }
        u32 end = start;
        while (end < field->tokens_count && field->tokens[end] != '\n') end += 1;
        bool has_following_separator = end < field->tokens_count;
        bool has_preceding_separator = start > 0;
        if (has_following_separator) end += 1;
        else if (has_preceding_separator) start -= 1;
        u32 moved_count = field->tokens_count - end;
        for (u32 i = 0; i < moved_count; i += 1) field->tokens[start + i] = field->tokens[end + i];
        field->tokens_count -= end - start;
        field->tokens[field->tokens_count] = 0;
        field->has_selected_token = false;
        result.changed = true;
    } else if (selects_last_token) {
        u32 token_count = 1;
        for (u32 i = 0; i < field->tokens_count; i += 1) {
            if (field->tokens[i] == '\n') token_count += 1;
        }
        field->has_selected_token = true;
        field->selected_token = token_count - 1;
    }

    u32 comma = 0;
    while (comma < field->entry.count && field->entry.buffer[comma] != ',') comma += 1;
    bool has_comma = comma < field->entry.count;
    bool commits_entry = entry.submitted || has_comma;
    if (commits_entry) {
        const char *text = field->entry.buffer;
        u32 start = 0;
        u32 committed_count = has_comma ? comma : field->entry.count;
        u32 end = committed_count;
        while (start < end && base_ui__is_token_separator(text[start])) start += 1;
        while (end > start && base_ui__is_token_separator(text[end - 1])) end -= 1;
        u32 separator_count = field->tokens_count > 0 ? 1 : 0;
        bool fits = field->tokens_count + separator_count + (end - start) < field->tokens_capacity;
        bool adds_token = end > start && fits;
        if (adds_token) {
            if (separator_count > 0) field->tokens[field->tokens_count] = '\n';
            field->tokens_count += separator_count;
            memcpy(field->tokens + field->tokens_count, text + start, end - start);
            field->tokens_count += end - start;
            field->tokens[field->tokens_count] = 0;
            result.changed = true;
        }
        u32 rest = has_comma ? field->entry.count - comma - 1 : 0;
        for (u32 i = 0; i < rest; i += 1) field->entry.buffer[i] = field->entry.buffer[field->entry.count - rest + i];
        field->entry.count = rest;
        field->entry.buffer[rest] = 0;
        field->entry.state = (text_input_State){ .head = rest, .tail = rest };
    }
    if (entry_is_focused) box->flags |= ui_Flag_FOCUSED;
    result.is_focused = entry_is_focused;
    return result;
}

static void base_ui_progress(ui_State *ui, Base_UI_Progress *progress, const char *format, ...) {
    bool has_just_started = progress->frame_id_of_last_build + 1 != ui->frame_id;
    if (has_just_started) progress->seconds_at_start = ui->seconds;
    progress->frame_id_of_last_build = ui->frame_id;

    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    const ui_Style *button_style = &base_ui_theme->push_button_style;
    ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", *button_style, 0);
    f32 height = MAX(line.size[ui_Y], metrics->spinner_size);
    if (progress->can_be_cancelled) {
        f32 button_height = line.size[ui_Y] + ui__padding_on_both_sides(*button_style, ui_Y);
        height = MAX(height, button_height);
    }

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);
    box->style.child_gap = metrics->form_label_gap;
    box->style.child_alignment[ui_Y] = ui_Align_CENTER;
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIT, .min = height };

    static const f64 seconds_before_shown = 0.5;
    f64 seconds_left = seconds_before_shown - (ui->seconds - progress->seconds_at_start);
    progress->is_cancelled = false;
    if (seconds_left > 0) {
        ui_request_frame(ui, seconds_left);
    } else UI_PARENT(ui, box) {
        static const f32 bar_leaves_at = 0.5f;
        if (!progress->fraction_is_unknown) {
            enum { BAR_WIDTH = 200, BAR_WIDTH_MIN = 80 };
            ui_Box *bar = base_ui_progress_bar(ui, MAX(progress->fraction, 0), ui_X, "##progress bar %x", box->key_hash);
            bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_SHRINK, .value = BAR_WIDTH, .min = BAR_WIDTH_MIN };
            bar->shown_until = bar_leaves_at;
            bar->shared_hash = box->key_hash;
        }
        ui_Box *spinner = base_ui_spinner(ui, "##progress spinner %x", box->key_hash);
        spinner->shared_hash = box->key_hash;
        if (!progress->fraction_is_unknown) spinner->shown_from = bar_leaves_at;

        if (progress->text != 0) {
            static const f32 text_leaves_at = 0.6f;
            ui_Style text_style = { .font_size = metrics->font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT] };
            ui_push_styled(ui, ui_Flag_DRAW_TEXT, &text_style, "%s###", progress->text)->shown_until = text_leaves_at;
        }
        if (progress->can_be_cancelled) {
            ui_Box *cancel = base_ui_button(ui, Base_UI_Button_Role_NONE, "Cancel###progress cancel %x", box->key_hash);
            progress->is_cancelled = !!(cancel->flags & ui_Flag_CLICKED);
        }
    }
}

static ui_Box *base_ui_progress_bar(ui_State *ui, f32 fraction, ui_Axis axis, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, axis == ui_Y ? ui_Flag_CHILD_AXIS_Y : ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);
    box->size[axis] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
    box->size[cross_axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = base_ui_theme->metrics.progress_bar_height };
    if (axis == ui_X) box->baseline_from_top = 0.5f * base_ui_theme->metrics.progress_bar_height + base_ui_theme->text_baseline_below_middle;
    u64 fraction_bits = (u64)(CLAMP(fraction, 0, 1.f) * 65535.f + 0.5f);
    bool is_indeterminate = fraction < 0;
    u64 stripe_phase_bits = is_indeterminate ? (u64)(base_ui__progress_stripe_phase * 4294967296.0) & 0xffffffffull : 0;
    box->user_data = (u64)Base_UI_Draw_PROGRESS_BAR | ((u64)is_indeterminate << 8) | (fraction_bits << 16) | (stripe_phase_bits << 32);
    return box;
}

static f32 base_ui__image_zoom_to_fit(ui_State *ui, ui_Rectangle view, u32 width, u32 height) {
    f32 zoom_x = view.size[ui_X] * ui->scale / (f32)MAX(width, 1);
    f32 zoom_y = view.size[ui_Y] * ui->scale / (f32)MAX(height, 1);
    return MIN(MIN(zoom_x, zoom_y), 1.f);
}

static ui_Box *base_ui_image_view(ui_State *ui, Base_UI_Image_View *image, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[UI_MAX_HASH_STRING_SIZE] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    Base_UI_Scroll_View scroll_view = base_ui_scroll_view(ui, ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y, "%s", key);
    ui_Box *view = scroll_view.content;
    view->flags |= ui_Flag_CLICKABLE | ui_Flag_DOUBLE_CLICKABLE | ui_Flag_FOCUSABLE;
    view->style.child_alignment[ui_X] = view->style.child_alignment[ui_Y] = ui_Align_CENTER;
    bool has_picture = image->texture != 0 && image->width > 0 && image->height > 0 && !image->is_loading;
    if (has_picture) {
        ui_Box *picture = 0;
        UI_PARENT(ui, view) picture = ui_push(ui, 0, "##image view picture %x", view->key_hash);
        picture->user_data = (u64)Base_UI_Draw_TEXTURE | ((u64)image->texture << 8);
        picture->flags |= ui_Flag_CLIP_TO_PARENT;

        f32 zoom_to_fit = base_ui__image_zoom_to_fit(ui, view->rectangle, image->width, image->height);
        f32 point_kept[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) point_kept[axis] = view->rectangle.position[axis] + 0.5f * view->rectangle.size[axis];
        bool was_laid_out = view->rectangle.size[ui_X] > 0 && picture->rectangle.size[ui_X] > 0;

        if (view->flags & ui_Flag_PRESSED_LEFT) {
            ui->focused_box = view;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) image->scroll_offset_at_press[axis] = view->scroll_offset[axis];
        }
        bool mouse_drags = (view->flags & ui_Flag_HELD_LEFT) && ui->hover_is_supported;
        if (mouse_drags) {
            const f32 *mouse = ui_mouse_position(ui);
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) view->scroll_offset[axis] = image->scroll_offset_at_press[axis] + ui->mouse_position_at_press[axis] - mouse[axis];
        }

        Platform *platform = ui->user_data;
        App_Frame_Info *frame = &platform->frame;
        bool mouse_is_over_view = ui->box_under_mouse == view;
        bool zooms_at_mouse = frame->zoom_doublings != 0.f && mouse_is_over_view;
        f32 zoom_before = image->is_zoomed ? image->zoom : zoom_to_fit;
        f32 zoom = zoom_before;
        if (zooms_at_mouse) {
            static const f32 natural_log_of_2 = 0.693147f;
            zoom *= expf(natural_log_of_2 * frame->zoom_doublings);
        }
        bool is_double_clicked = !!(view->flags & ui_Flag_DOUBLE_CLICKED);
        if (is_double_clicked) zoom = image->is_zoomed ? zoom_to_fit : 1.f;
        if (zooms_at_mouse || is_double_clicked) for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) point_kept[axis] = ui->mouse_position_read_without_redraw_on_move[axis];

        bool takes_keys = !!(view->flags & ui_Flag_FOCUSED);
        view->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
        if (takes_keys) {
            if (!frame->main_pointer_is_finger) {
                scroll_view.frame->flags |= ui_Flag_FOCUSED;
                scroll_view.frame->style.border_width = base_ui_theme->metrics.focus_ring_width;
            }
            const bool *key_pressed = frame->key_pressed;
            static const f32 zoom_per_key = 1.25f;
            if (key_pressed[App_Key_EQUALS]) zoom *= zoom_per_key;
            if (key_pressed[App_Key_MINUS]) zoom /= zoom_per_key;
            if (key_pressed[App_Key_0]) zoom = zoom_to_fit;
            if (key_pressed[App_Key_1]) zoom = 1.f;
            enum { KEY_MOVES_BY = 60 };
            view->scroll_offset[ui_X] += (f32)KEY_MOVES_BY * (f32)((i32)key_pressed[App_Key_RIGHT] - (i32)key_pressed[App_Key_LEFT]);
            view->scroll_offset[ui_Y] += (f32)KEY_MOVES_BY * (f32)((i32)key_pressed[App_Key_DOWN] - (i32)key_pressed[App_Key_UP]);
        }

        f32 point_in_picture[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) point_in_picture[axis] = CLAMP((point_kept[axis] - picture->rectangle.position[axis]) / MAX(picture->rectangle.size[axis], 1.f), 0, 1.f);

        bool two_fingers_are_down = frame->second_finger_is_down && ui->mouse_down[ui_Mouse_Button_LEFT] && !ui->hover_is_supported;
        bool pinch_starts = two_fingers_are_down && !image->is_pinched && mouse_is_over_view && was_laid_out;
        if (pinch_starts || image->is_pinched) {
            f32 second_finger[ui_Axis_COUNT] = { frame->second_finger_position.x / ui->scale, frame->second_finger_position.y / ui->scale };
            f32 between[ui_Axis_COUNT] = {0};
            f32 middle[ui_Axis_COUNT] = {0};
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                f32 first_finger = ui->mouse_position_read_without_redraw_on_move[axis];
                between[axis] = second_finger[axis] - first_finger;
                middle[axis] = 0.5f * (second_finger[axis] + first_finger);
            }
            f32 distance = sqrtf(between[ui_X] * between[ui_X] + between[ui_Y] * between[ui_Y]);
            distance = MAX(distance, 1.f);
            if (pinch_starts) {
                image->pinch_zoom_at_start = zoom_before;
                image->pinch_distance_at_start = distance;
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) view->scroll_pull[axis] = 0;
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) image->pinch_point_in_picture[axis] = CLAMP((middle[axis] - picture->rectangle.position[axis]) / picture->rectangle.size[axis], 0, 1.f);
            }
            if (two_fingers_are_down) {
                zoom = image->pinch_zoom_at_start * distance / image->pinch_distance_at_start;
                memcpy(point_kept, middle, sizeof point_kept);
                memcpy(point_in_picture, image->pinch_point_in_picture, sizeof point_in_picture);
            }
            ui->held_box = 0;
            ui->long_press_box_under_finger = 0;
            ui->last_clicked_box = 0;
            bool pinch_ends = image->is_pinched && !two_fingers_are_down;
            bool one_finger_moves_on = pinch_ends && image->is_zoomed && ui->mouse_down[ui_Mouse_Button_LEFT];
            ui->finger_scroll_glides = false;
            ui->finger_press_waits = ui->finger_scrolls = one_finger_moves_on;
            if (one_finger_moves_on) {
                ui->finger_scroll_box = view;
                ui->finger_scrolled_since_landing = true;
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                    ui->finger_position[axis] = ui->mouse_position_read_without_redraw_on_move[axis];
                    ui->finger_scroll_velocity[axis] = 0;
                }
            }
            image->is_pinched = two_fingers_are_down;
        }

        f32 zoom_min = image->zoom_min_per_fit > 0 ? zoom_to_fit * MIN(image->zoom_min_per_fit, 1.f) : zoom_to_fit;
        static const f32 zoom_max_default = 8.f;
        f32 zoom_max = MAX(image->zoom_max > 0 ? image->zoom_max : zoom_max_default, zoom_to_fit);
        zoom = CLAMP(zoom, zoom_min, zoom_max);
        if (was_laid_out) {
            static const f32 zoom_tolerance = 0.005f;
            image->is_zoomed = fabsf(zoom / zoom_to_fit - 1.f) > zoom_tolerance;
        }
        image->zoom = image->is_zoomed ? zoom : zoom_to_fit;

        bool places_picture = image->is_pinched || fabsf(image->zoom - zoom_before) > 0;
        f32 size_in_pixels[ui_Axis_COUNT] = { (f32)image->width, (f32)image->height };
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 size = image->is_zoomed ? size_in_pixels[axis] * image->zoom / ui->scale : 0;
            picture->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = size };
            if (places_picture) {
                f32 room = MAX(view->rectangle.size[axis] - size, 0);
                view->scroll_offset[axis] = view->rectangle.position[axis] + 0.5f * room + point_in_picture[axis] * size - point_kept[axis];
            }
        }
        if (places_picture) ui_request_frame(ui, 0);
        if (!image->is_zoomed) {
            assert(base_ui__picture_to_fit_count < BASE_UI_MAX_PICTURES_TO_FIT);
            base_ui__pictures_to_fit[base_ui__picture_to_fit_count] = (Base_UI_Picture_To_Fit){ .picture = picture, .view = view, .width = image->width, .height = image->height };
            base_ui__picture_to_fit_count += 1;
        }
    } else UI_PARENT(ui, view) {
        image->is_zoomed = image->is_pinched = false;
        if (image->is_loading) (void)base_ui_spinner(ui, "##image view spinner %x", view->key_hash);
        else if (image->message != 0) {
            ui_Style message_style = { .font_size = base_ui_theme->metrics.font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY] };
            ui_push_styled(ui, ui_Flag_DRAW_TEXT, &message_style, "%s###", image->message);
        }
    }
    return view;
}

static Base_UI_Scroll_View base_ui_scroll_view(ui_State *ui, ui_Flags scroll_axes, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *frame = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);
    ui_Style frame_style = { .bg_color = base_ui_theme->colors[Base_UI_Color_LIST_BACKGROUND], .border_color = base_ui_theme->colors[Base_UI_Color_LIST_BORDER], .border_width = 1.f };
    frame->style = frame_style;
    frame->size[ui_X] = frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    ui_Box *previous_parent = ui_set_parent(ui, frame);
    ui_Box *column = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
    column->size[ui_X] = column->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, column);
    ui_Flags scroll_flags = scroll_axes & (ui_Flag_SCROLL_X | ui_Flag_SCROLL_Y);
    ui_Box *content = ui_push(ui, ui_Flag_CHILD_AXIS_Y | scroll_flags | ui_Flag_HOVERABLE | ui_Flag_CLIP_TO_PARENT | ui_Flag_MIN_SIZE_IGNORES_CHILDREN, "##base ui scroll view content %u", frame->key_hash);
    content->size[ui_X] = content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    f32 view_size[ui_Axis_COUNT] = { content->rectangle.size[ui_X], content->rectangle.size[ui_Y] };
    bool overflows_x = (scroll_flags & ui_Flag_SCROLL_X) && content->content_size[ui_X] > view_size[ui_X] + 0.5f;
    bool overflows_y = (scroll_flags & ui_Flag_SCROLL_Y) && content->content_size[ui_Y] > view_size[ui_Y] + 0.5f;
    Base_UI_Scroll_Source source = { .view = content };
    if (overflows_x) base_ui_scroll_bar(ui, &content->scroll_offset[ui_X], view_size[ui_X], content->content_size[ui_X], source, ui_X, "##base ui scroll view bar x %u", frame->key_hash);
    ui_set_parent(ui, frame);
    if (overflows_y) base_ui_scroll_bar(ui, &content->scroll_offset[ui_Y], view_size[ui_Y], content->content_size[ui_Y], source, ui_Y, "##base ui scroll view bar y %u", frame->key_hash);
    ui_set_parent(ui, previous_parent);

    Base_UI_Scroll_View view = { .frame = frame, .content = content };
    return view;
}

static ui_Style base_ui__window_style(void) {
    ui_Style style = {
        .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
        .bg_color = base_ui_theme->colors[Base_UI_Color_WINDOW],
        .border_color = base_ui_theme->colors[Base_UI_Color_WINDOW_BORDER],
        .shadow_color = base_ui_theme->colors[Base_UI_Color_WINDOW_SHADOW],
        .border_width = 1.f,
        .border_radius = base_ui_theme->metrics.window_radius,
        .shadow_offset = { [ui_X] = 0, [ui_Y] = base_ui_theme->metrics.window_shadow_offset },
        .shadow_blur_radius = base_ui_theme->metrics.window_shadow_blur,
        .shadow_spread = base_ui_theme->metrics.window_shadow_spread,
    };
    return style;
}

static Base_UI_Dialog base_ui__dialog(ui_State *ui, bool *is_open, f32 width, const char *title, const char *cancel_label, const char *confirm_label, Base_UI_Button_Role confirm_role, bool is_alert) {
    typedef struct {
        const bool *is_open;
        u64 frame_id;
        Base_UI_Click_Source source;
        f32 offset[ui_Axis_COUNT];
        f32 offset_at_press[ui_Axis_COUNT];
        ui_Box *focus_before;
        u32 focus_before_key_hash;
    } Dialog_State;
    static Dialog_State states[BASE_UI_DIALOG_COUNT_MAX];

    u32 state_index = BASE_UI_DIALOG_COUNT_MAX;
    u32 state_index_free = BASE_UI_DIALOG_COUNT_MAX;
    for (u32 i = 0; i < BASE_UI_DIALOG_COUNT_MAX; i += 1) {
        bool is_in_use = states[i].is_open != 0 && states[i].frame_id + 1 >= ui->frame_id;
        if (is_in_use && states[i].is_open == is_open) state_index = i;
        if (!is_in_use) state_index_free = i;
    }
    bool is_new = state_index == BASE_UI_DIALOG_COUNT_MAX;
    if (is_new && *is_open) {
        assert(state_index_free < BASE_UI_DIALOG_COUNT_MAX);
        state_index = state_index_free;
        states[state_index] = (Dialog_State){ .is_open = is_open };
    }

    Base_UI_Dialog dialog = { .is_shown = *is_open };
    bool opens = is_new && *is_open;
    if (opens) {
        Dialog_State *state = &states[state_index];
        state->focus_before = ui->focused_box;
        state->focus_before_key_hash = ui->focused_box != 0 ? ui->focused_box->key_hash : 0;
        ui->focused_box = 0;
        base_ui__text_focus_box = 0;
        static const f64 seconds_from_click_max = 0.25;
        bool click_opens = ui->seconds - base_ui__click_source.seconds < seconds_from_click_max;
        if (click_opens) state->source = base_ui__click_source;
    }
    bool closes = !is_new && !*is_open;
    if (closes) {
        Dialog_State *state = &states[state_index];
        bool focus_before_exists = state->focus_before != 0 && state->focus_before->key_hash == state->focus_before_key_hash && state->focus_before->frame_id + 1 >= ui->frame_id;
        ui->focused_box = focus_before_exists ? state->focus_before : 0;
        base_ui__text_focus_box = 0;
        *state = (Dialog_State){0};
    }

    if (dialog.is_shown) {
        states[state_index].frame_id = ui->frame_id;
        enum { MARGIN = 16, DIM_OPACITY = 64 };
        ui_Flags layer_flags = ui_Flag_CHILD_AXIS_X | ui_Flag_FLOATING | ui_Flag_DRAW_BACKGROUND;
        bool click_outside_cancels = !is_alert && cancel_label != 0;
        ui_Flags outside_flags = click_outside_cancels ? ui_Flag_HOVERABLE | ui_Flag_CLICKABLE : ui_Flag_DISABLED_BUT_SWALLOWS_INPUT;
        layer_flags |= outside_flags | ui_Flag_KEEPS_TAB_INSIDE;
        bool is_at_bottom = ui->window_size[ui_X] < width + 2.f * (f32)MARGIN;
        f32 margin = is_at_bottom ? 0 : (f32)MARGIN;
        const f32 *insets = ui->room_around_root;
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        bool has_title_bar = base_ui__title_bar.bar != 0 && base_ui__title_bar.bar->frame_id == ui->frame_id;
        f32 room_above = insets[ui_Side_TOP] + (has_title_bar ? metrics->title_bar_height : 0) + margin;
        ui_Style layer_style = {
            .bg_color = (u32)DIM_OPACITY,
            .padding = {
                [ui_Side_LEFT] = is_at_bottom ? 0 : insets[ui_Side_LEFT],
                [ui_Side_TOP] = room_above,
                [ui_Side_RIGHT] = is_at_bottom ? 0 : insets[ui_Side_RIGHT],
                [ui_Side_BOTTOM] = is_at_bottom ? 0 : insets[ui_Side_BOTTOM] + margin,
            },
            .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = is_at_bottom ? ui_Align_END : ui_Align_CENTER },
        };
        ui_Box *layer = 0;
        UI_PARENT(ui, ui->root) layer = ui_push_styled(ui, layer_flags, &layer_style, "##dialog layer %u", state_index);
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 room_before = insets[ui_side_start(axis)];
            f32 room_after = insets[ui_side_end(axis)];
            layer->float_offset_from_parent_top_left[axis] = -room_before;
            layer->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = room_before + ui->window_size[axis] + room_after };
        }
        base_ui__dialog_in_front_next_frame = layer;

        ui_Style frame_style = base_ui__window_style();
        frame_style.child_gap = 0.5f * metrics->window_content_gap;
        frame_style.padding[ui_Side_TOP] = metrics->window_content_padding_top;
        frame_style.padding[ui_Side_BOTTOM] = metrics->window_content_padding_bottom + (is_at_bottom ? insets[ui_Side_BOTTOM] : 0);
        if (is_at_bottom) frame_style.square_corners = ui_Corner_Flag_BOTTOM_LEFT | ui_Corner_Flag_BOTTOM_RIGHT;
        UI_PARENT(ui, layer) dialog.frame = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &frame_style, "##dialog %u", state_index);
        ui_Box *frame = dialog.frame;
        frame->size[ui_X] = is_at_bottom ? (ui_Size){ .kind = ui_Size_Kind_GROW } : (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };

        Dialog_State *state = &states[state_index];
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            if (frame->flags & ui_Flag_PRESSED_LEFT) state->offset_at_press[axis] = state->offset[axis];
            if (frame->flags & ui_Flag_HELD_LEFT) state->offset[axis] = state->offset_at_press[axis] + ui_mouse_position(ui)[axis] - ui->mouse_position_at_press[axis];
            f32 room = layer->size[axis].value - layer_style.padding[ui_side_start(axis)] - layer_style.padding[ui_side_end(axis)];
            f32 offset_max = MAX(0.5f * (room - frame->rectangle.size[axis]), 0);
            if (is_at_bottom) state->offset[axis] = 0;
            state->offset[axis] = CLAMP(state->offset[axis], -offset_max, offset_max);
            frame->offset_from_layout[axis] = roundf(state->offset[axis]);
        }
        base_ui__panel_add(layer, frame, state->source, is_at_bottom ? Base_UI_Panel_Kind_SHEET : Base_UI_Panel_Kind_DIALOG);

        f32 padding_left = metrics->window_content_padding_horizontal + (is_at_bottom ? insets[ui_Side_LEFT] : 0);
        f32 padding_right = metrics->window_content_padding_horizontal + (is_at_bottom ? insets[ui_Side_RIGHT] : 0);
        UI_PARENT(ui, frame) {
            ui_Style title_style = {
                .font_size = metrics->font_size,
                .font_weight = 700.f,
                .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT],
                .padding = META(partial) { [ui_Side_LEFT] = padding_left, [ui_Side_RIGHT] = padding_right },
                .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER },
            };
            ui_Box *title_box = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &title_style, "%s###dialog title %u", title, state_index);
            title_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            if (is_alert) {
                title_box->flags ^= ui_Flag_TRUNCATE_TEXT | ui_Flag_WRAP_TEXT;
                title_box->style.child_alignment[ui_X] = ui_Align_START;
            }

            Base_UI_Scroll_View view = base_ui_scroll_view(ui, ui_Flag_SCROLL_Y, "##dialog content %u", state_index);
            view.frame->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
            dialog.content = view.content;
            ui_Style content_style = {
                .child_gap = metrics->window_content_gap,
                .padding = {
                    [ui_Side_LEFT] = padding_left,
                    [ui_Side_TOP] = 0.5f * metrics->window_content_gap,
                    [ui_Side_RIGHT] = padding_right,
                    [ui_Side_BOTTOM] = 0.5f * metrics->window_content_gap,
                },
            };
            dialog.content->style = content_style;

            ui_Style buttons_style = { .child_gap = metrics->toolbar_gap, .padding = META(partial) { [ui_Side_LEFT] = padding_left, [ui_Side_RIGHT] = padding_right } };
            ui_Box *buttons = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &buttons_style, 0);
            buttons->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            static const f32 buttons_stack_from = 0.8f;
            buttons->stacks_from = buttons_stack_from;
            enum { FIRST_COMPACTNESS_GROUP = BASE_UI_FIRST_MENU_KEY_SIZE_GROUP };
            _Static_assert(FIRST_COMPACTNESS_GROUP + BASE_UI_DIALOG_COUNT_MAX <= UI_MAX_COMPACTNESS_GROUPS, "forms use the compactness groups below the dialogs'");
            u32 compactness_group = (u32)FIRST_COMPACTNESS_GROUP + state_index;
            buttons->compactness_group = compactness_group;
            buttons->stretches_children_when_stacked = true;
            UI_PARENT(ui, buttons) {
                bool cancel_is_first = !is_alert && cancel_label != 0;
                if (cancel_is_first) dialog.cancel = base_ui_button(ui, Base_UI_Button_Role_CANCEL, "%s###dialog cancel %u", cancel_label, state_index);
                ui_Style buttons_extra_style = { .child_gap = metrics->toolbar_gap, .child_alignment = META(partial) { [ui_X] = is_alert ? ui_Align_START : ui_Align_END } };
                dialog.buttons_extra = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &buttons_extra_style, 0);
                dialog.buttons_extra->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                dialog.buttons_extra->stacks_from = buttons_stack_from;
                dialog.buttons_extra->compactness_group = compactness_group;
                dialog.buttons_extra->stretches_children_when_stacked = true;
                bool cancel_is_beside_confirm = is_alert && cancel_label != 0;
                if (cancel_is_beside_confirm) dialog.cancel = base_ui_button(ui, Base_UI_Button_Role_CANCEL, "%s###dialog cancel %u", cancel_label, state_index);
                dialog.confirm = base_ui_button(ui, confirm_role, "%s###dialog confirm %u", confirm_label, state_index);
            }
        }
        dialog.is_confirmed = *is_open && !!(dialog.confirm->flags & ui_Flag_CLICKED);
        const Platform *platform = ui->user_data;
        bool main_pointer_is_mouse = !platform->frame.main_pointer_is_finger;
        if (opens && main_pointer_is_mouse) base_ui__dialog_awaiting_focus = dialog.content;
        bool cancel_is_clicked = dialog.cancel != 0 && !!(dialog.cancel->flags & ui_Flag_CLICKED);
        bool outside_is_clicked = click_outside_cancels && !!(layer->flags & ui_Flag_CLICKED);
        bool is_cancelled = cancel_is_clicked || outside_is_clicked;
        if (is_cancelled) *is_open = false;
    }
    return dialog;
}

static Base_UI_Dialog base_ui_alert(ui_State *ui, bool *is_open, Base_UI_Alert_Flags flags, const char *title, const char *message, const char *cancel_label, const char *confirm_label) {
    Base_UI_Button_Role confirm_role = cancel_label != 0 ? Base_UI_Button_Role_DEFAULT : Base_UI_Button_Role_DEFAULT_AND_CANCEL;
    if (flags & Base_UI_Alert_Flag_DESTROYS) confirm_role = Base_UI_Button_Role_DESTROYS;
    static const f32 width = 360.f;
    Base_UI_Dialog alert = base_ui__dialog(ui, is_open, width, title, cancel_label, confirm_label, confirm_role, true);
    if (alert.is_shown) {
        base_ui__alert_buttons_extra = alert.buttons_extra;
        base_ui__alert_is_open = is_open;
        if (message != 0) UI_PARENT(ui, alert.content) {
            ui_Style message_style = { .font_size = base_ui_theme->metrics.font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT] };
            ui_Box *message_box = base_ui_label(ui, &message_style, "%s###alert message %p", message, (void *)is_open);
            message_box->flags |= ui_Flag_WRAP_TEXT;
            message_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }
    }
    if (alert.is_confirmed) *is_open = false;
    return alert;
}

static Base_UI_Dialog base_ui_dialog(ui_State *ui, bool *is_open, f32 width, const char *title, const char *cancel_label, const char *confirm_label) {
    return base_ui__dialog(ui, is_open, width, title, cancel_label, confirm_label, Base_UI_Button_Role_DEFAULT, false);
}

static void base_ui_inspector(ui_State *ui, Base_UI_Inspector *inspector, ui_Box *button, const char *format, ...) {
    assert(inspector->main_width_min > 0);
    assert(inspector->width_min > 0);

    va_list arguments;
    va_start(arguments, format);
    ui_Box *box = ui_pushv(ui, ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);
    box->size[ui_X] = box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    enum { DIVIDER_WIDTH = 1 };
    f32 room_for_panel = box->rectangle.size[ui_X] - inspector->main_width_min - (f32)DIVIDER_WIDTH;
    bool panel_fits = room_for_panel >= inspector->width_min;
    if (panel_fits) {
        inspector->popover_is_open = false;
        if (button->flags & ui_Flag_CLICKED) inspector->is_hidden = !inspector->is_hidden;
    }

    UI_PARENT(ui, box) {
        ui_Box *main_area = ui_push(ui, ui_Flag_CHILD_AXIS_Y, "##inspector main area %x", box->key_hash);
        main_area->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW_FROM_MINIMUM };
        main_area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        static const f32 panel_leaves_at = 0.75f;
        UI_PARENT(ui, main_area) {
            ui_Box *width_box = ui_push(ui, 0, 0);
            width_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = inspector->main_width_min };
            width_box->shown_until = panel_leaves_at;
            inspector->main = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT | ui_Flag_MIN_SIZE_IGNORES_CHILDREN, "##inspector main %x", box->key_hash);
            inspector->main->size[ui_X] = inspector->main->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }

        inspector->content = 0;
        inspector->width = MAX(inspector->width, inspector->width_min);
        if (!inspector->is_hidden) {
            f32 main_width_before = main_area->rectangle.size[ui_X];
            f32 main_width = main_width_before;
            f32 main_width_max = MAX(inspector->main_width_min + room_for_panel - inspector->width_min, inspector->main_width_min);
            ui_Box *divider = base_ui_split_divider(ui, &main_width, inspector->main_width_min, main_width_max, ui_X, "##inspector divider %x", box->key_hash);
            divider->shown_until = panel_leaves_at;
            bool is_resized = fabsf(main_width - main_width_before) > 0;
            if (is_resized) inspector->width = inspector->main_width_min + room_for_panel - main_width;

            ui_Box *panel = ui_push(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_CLIP_TO_PARENT, "##inspector panel %x", box->key_hash);
            panel->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT, .max = inspector->width };
            panel->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            panel->shown_until = panel_leaves_at;
            UI_PARENT(ui, panel) {
                ui_Box *width_box = ui_push(ui, 0, 0);
                width_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_SHRINK, .value = inspector->width, .min = inspector->width_min };
                Base_UI_Scroll_View view = base_ui_scroll_view(ui, ui_Flag_SCROLL_Y, "##inspector content %x", box->key_hash);
                view.frame->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
                view.frame->flags |= ui_Flag_MIN_SIZE_IGNORES_CHILDREN;
                const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
                ui_Style content_style = {
                    .child_gap = metrics->window_content_gap,
                    .padding = {
                        [ui_Side_LEFT] = metrics->window_content_padding_horizontal,
                        [ui_Side_TOP] = metrics->window_content_padding_top,
                        [ui_Side_RIGHT] = metrics->window_content_padding_horizontal,
                        [ui_Side_BOTTOM] = metrics->window_content_padding_bottom,
                    },
                };
                view.content->style = content_style;
                inspector->content = view.content;
            }
        }
    }

    if (!panel_fits) {
        enum { POPOVER_WIDTH_FOR_FINGER = 480, POPOVER_WIDTH_MIN_FOR_MOUSE = 280 };
        Platform *platform = ui->user_data;
        f32 popover_width = platform->frame.main_pointer_is_finger ? (f32)POPOVER_WIDTH_FOR_FINGER : MAX(inspector->width, (f32)POPOVER_WIDTH_MIN_FOR_MOUSE);
        Base_UI_Popover popover = base_ui_popover(ui, button, &inspector->popover_is_open, popover_width, inspector->title);
        if (popover.is_shown) inspector->content = popover.content;
    }

    bool shows_message = inspector->message != 0 && inspector->content != 0;
    if (shows_message) {
        inspector->content->style.child_alignment[ui_X] = ui_Align_CENTER;
        ui_Style message_style = { .font_size = base_ui_theme->metrics.font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY] };
        UI_PARENT(ui, inspector->content) ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_WRAP_TEXT, &message_style, "%s###", inspector->message);
        inspector->content = 0;
    }
}

static Base_UI_Popover base_ui_popover(ui_State *ui, ui_Box *button, bool *is_open, f32 width, const char *title) {
    typedef u8 Popover_Place;
    enum { Popover_Place_BELOW_BUTTON, Popover_Place_ABOVE_BUTTON, Popover_Place_WINDOW_BOTTOM };
    typedef struct {
        bool *is_open;
        u64 frame_id;
        ui_Box *focus_before;
        u32 focus_before_key_hash;
        ui_Box *frame;
        ui_Box *content;
        f32 height_beside_button;
        Popover_Place place;
    } Popover_State;

    if (button->flags & ui_Flag_CLICKED) *is_open = true;
    static Popover_State state;
    bool a_popover_was_shown = state.is_open != 0 && state.frame_id + 1 >= ui->frame_id;
    bool was_shown = a_popover_was_shown && state.is_open == is_open;
    bool opens = *is_open && !was_shown;
    bool has_closed = was_shown && !*is_open;
    if (opens) {
        if (a_popover_was_shown) *state.is_open = false;
        state = (Popover_State){ .is_open = is_open, .focus_before = ui->focused_box, .focus_before_key_hash = ui->focused_box != 0 ? ui->focused_box->key_hash : 0 };
        ui->focused_box = 0;
        base_ui__text_focus_box = 0;
    }
    if (has_closed) {
        bool focus_before_exists = state.focus_before != 0 && state.focus_before->key_hash == state.focus_before_key_hash && state.focus_before->frame_id + 1 >= ui->frame_id;
        ui->focused_box = focus_before_exists ? state.focus_before : 0;
        base_ui__text_focus_box = 0;
        state = (Popover_State){0};
    }

    Base_UI_Popover popover = { .is_shown = *is_open };
    if (popover.is_shown) {
        state.frame_id = ui->frame_id;
        enum { DISTANCE_FROM_WINDOW_EDGE = 8, ARROW_WIDTH = 18, ARROW_HEIGHT = 9, DISTANCE_FROM_BUTTON = ARROW_HEIGHT + 2 };
        bool was_beside_button = was_shown && state.place != Popover_Place_WINDOW_BOTTOM;
        if (was_beside_button) {
            f32 content_height = state.content->content_size[ui_Y] + ui__padding_on_both_sides(state.content->style, ui_Y);
            state.height_beside_button = state.frame->rectangle.size[ui_Y] - state.content->rectangle.size[ui_Y] + content_height;
        }

        f32 window_width = ui->window_size[ui_X];
        ui_Rectangle button_visible = ui__rectangle_intersection(button->rectangle, button->clip_rectangle);
        bool button_is_visible = button_visible.size[ui_X] > 0 && button_visible.size[ui_Y] > 0;
        bool fits_across = button_is_visible && width + 2.f * (f32)DISTANCE_FROM_WINDOW_EDGE <= window_width;
        f32 button_top = button->rectangle.position[ui_Y] - ui->root->rectangle.position[ui_Y];
        f32 top_below_button = button_top + button->rectangle.size[ui_Y] + (f32)DISTANCE_FROM_BUTTON;
        f32 window_height = ui->window_size[ui_Y];
        bool fits_below = fits_across && top_below_button + state.height_beside_button <= window_height - (f32)DISTANCE_FROM_WINDOW_EDGE;
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        bool has_title_bar = base_ui__title_bar.bar != 0 && base_ui__title_bar.bar->frame_id == ui->frame_id;
        f32 area_top = (has_title_bar ? metrics->title_bar_height : 0) + (f32)DISTANCE_FROM_WINDOW_EDGE;
        f32 bottom_above_button = button_top - (f32)DISTANCE_FROM_BUTTON;
        bool fits_above = fits_across && bottom_above_button - state.height_beside_button >= area_top;
        bool stays_above = state.place == Popover_Place_ABOVE_BUTTON && fits_above;
        if (stays_above) state.place = Popover_Place_ABOVE_BUTTON;
        else if (fits_below) state.place = Popover_Place_BELOW_BUTTON;
        else if (fits_above) state.place = Popover_Place_ABOVE_BUTTON;
        else state.place = Popover_Place_WINDOW_BOTTOM;

        bool is_at_bottom = state.place == Popover_Place_WINDOW_BOTTOM;
        popover.is_at_window_bottom = is_at_bottom;
        bool height_is_unknown = opens && !is_at_bottom;
        if (height_is_unknown) ui_request_frame(ui, 0);

        f32 button_middle = button->rectangle.position[ui_X] - ui->root->rectangle.position[ui_X] + 0.5f * button->rectangle.size[ui_X];
        f32 left_max = MAX(window_width - (f32)DISTANCE_FROM_WINDOW_EDGE - width, (f32)DISTANCE_FROM_WINDOW_EDGE);
        f32 left = CLAMP(button_middle - 0.5f * width, (f32)DISTANCE_FROM_WINDOW_EDGE, left_max);
        const f32 *insets = ui->room_around_root;
        ui_Style layer_style = {
            .padding = META(partial) { [ui_Side_LEFT] = insets[ui_Side_LEFT] + left, [ui_Side_TOP] = insets[ui_Side_TOP] + top_below_button, [ui_Side_BOTTOM] = insets[ui_Side_BOTTOM] + (f32)DISTANCE_FROM_WINDOW_EDGE },
        };
        bool is_above_button = state.place == Popover_Place_ABOVE_BUTTON;
        if (is_above_button) {
            layer_style.padding[ui_Side_TOP] = insets[ui_Side_TOP] + area_top;
            layer_style.padding[ui_Side_BOTTOM] = insets[ui_Side_BOTTOM] + window_height - bottom_above_button;
            layer_style.child_alignment[ui_Y] = ui_Align_END;
        }
        if (is_at_bottom) {
            layer_style.padding[ui_Side_LEFT] = layer_style.padding[ui_Side_BOTTOM] = 0;
            layer_style.padding[ui_Side_TOP] = insets[ui_Side_TOP] + area_top;
            layer_style.child_alignment[ui_X] = ui_Align_CENTER;
            layer_style.child_alignment[ui_Y] = ui_Align_END;
        }
        ui_Box *layer = 0;
        UI_PARENT(ui, ui->root) layer = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_KEEPS_TAB_INSIDE, &layer_style, "##popover layer");
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 room_before = insets[ui_side_start(axis)];
            f32 room_after = insets[ui_side_end(axis)];
            layer->float_offset_from_parent_top_left[axis] = -room_before;
            layer->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = room_before + ui->window_size[axis] + room_after };
        }

        const u32 *colors = base_ui_theme->colors;
        ui_Style frame_style = {
            .child_gap = 0.5f * metrics->window_content_gap,
            .padding = META(partial) { [ui_Side_TOP] = 0.5f * metrics->window_content_padding_top, [ui_Side_BOTTOM] = 0.5f * metrics->window_content_padding_bottom + (is_at_bottom ? insets[ui_Side_BOTTOM] : 0) },
            .bg_color = colors[Base_UI_Color_MENU],
            .fg_color = colors[Base_UI_Color_TEXT],
            .border_color = colors[Base_UI_Color_MENU_BORDER],
            .shadow_color = colors[Base_UI_Color_MENU_SHADOW],
            .border_width = 1.f,
            .border_radius = metrics->menu_radius,
            .square_corners = is_at_bottom ? ui_Corner_Flag_BOTTOM_LEFT | ui_Corner_Flag_BOTTOM_RIGHT : 0,
            .shadow_offset = { [ui_X] = 0, [ui_Y] = metrics->menu_shadow_offset },
            .shadow_blur_radius = metrics->menu_shadow_blur,
            .transparency = height_is_unknown ? 1.f : 0,
        };
        ui_Box *frame = 0;
        UI_PARENT(ui, layer) frame = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &frame_style, "##popover");
        frame->user_data = (u64)Base_UI_Material_Part_MENU << 48;
        bool fills_window_width = is_at_bottom && window_width < width + 2.f * (f32)DISTANCE_FROM_WINDOW_EDGE;
        frame->size[ui_X] = fills_window_width ? (ui_Size){ .kind = ui_Size_Kind_GROW } : (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };

        f32 padding_left = metrics->window_content_padding_horizontal + (fills_window_width ? insets[ui_Side_LEFT] : 0);
        f32 padding_right = metrics->window_content_padding_horizontal + (fills_window_width ? insets[ui_Side_RIGHT] : 0);
        UI_PARENT(ui, frame) {
            if (is_at_bottom) {
                ui_Style header_style = {
                    .child_gap = metrics->toolbar_gap,
                    .padding = META(partial) { [ui_Side_LEFT] = padding_left, [ui_Side_RIGHT] = padding_right },
                    .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
                };
                ui_Box *header = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &header_style, 0);
                header->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                UI_PARENT(ui, header) {
                    ui_Style title_style = { .font_size = metrics->font_size, .font_weight = 700.f, .fg_color = colors[Base_UI_Color_TEXT] };
                    ui_Box *title_box = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &title_style, "%s###popover title", title);
                    title_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    ui_Box *done = base_ui_button(ui, Base_UI_Button_Role_NONE, "Done###popover done");
                    if (done->flags & ui_Flag_CLICKED) *is_open = false;
                }
            }

            Base_UI_Scroll_View view = base_ui_scroll_view(ui, ui_Flag_SCROLL_Y, "##popover content");
            view.frame->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
            popover.content = view.content;
            f32 padding_vertical = 0.5f * metrics->window_content_gap;
            ui_Style content_style = {
                .child_gap = metrics->window_content_gap,
                .padding = { [ui_Side_LEFT] = padding_left, [ui_Side_TOP] = padding_vertical, [ui_Side_RIGHT] = padding_right, [ui_Side_BOTTOM] = padding_vertical },
            };
            popover.content->style = content_style;
            state.frame = popover.frame = frame;
            state.content = view.content;
        }

        Base_UI_Click_Source source = { .box = button, .key_hash = button->key_hash, .rectangle = button->rectangle, .radius = button->style.border_radius };
        base_ui__panel_add(layer, frame, source, is_at_bottom ? Base_UI_Panel_Kind_SHEET : Base_UI_Panel_Kind_MENU);

        if (!is_at_bottom) UI_PARENT(ui, layer) {
            f32 arrow_room = metrics->menu_radius + 0.5f * (f32)ARROW_WIDTH;
            f32 arrow_middle = CLAMP(button_middle, left + arrow_room, left + width - arrow_room);
            for (u32 i = 0; i < 2; i += 1) {
                ui_Box *arrow = base_ui_icon(ui, base_ui_icons.triangle, is_above_button ? 0.5f : 0, (f32)ARROW_WIDTH, (f32)ARROW_HEIGHT, false);
                arrow->flags = ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE;
                bool is_outline = i == 0;
                arrow->style.fg_color = is_outline ? frame_style.border_color : frame_style.bg_color;
                arrow->style.transparency = frame_style.transparency;
                arrow->float_offset_from_parent_top_left[ui_X] = insets[ui_Side_LEFT] + arrow_middle - 0.5f * (f32)ARROW_WIDTH;
                f32 moved_into_frame = is_outline ? 1.f : 2.f;
                f32 arrow_top = is_above_button ? bottom_above_button - moved_into_frame : top_below_button - (f32)ARROW_HEIGHT + moved_into_frame;
                arrow->float_offset_from_parent_top_left[ui_Y] = insets[ui_Side_TOP] + arrow_top;
            }
        }

        bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
        bool takes_input = !menu_was_shown_last_frame && base_ui__dialog_in_front == layer;
        Platform *platform = ui->user_data;
        bool escape_is_pressed = platform->frame.key_pressed[App_Key_ESCAPE];
        bool is_pressed_outside = !!(layer->flags & (ui_Flag_PRESSED_LEFT | ui_Flag_PRESSED_RIGHT));
        bool is_dismissed = escape_is_pressed || is_pressed_outside;
        if (takes_input && is_dismissed) *is_open = false;
        if (*is_open) base_ui__dialog_in_front_next_frame = layer;
        else ui_request_frame(ui, 0);
    }
    return popover;
}

enum { BASE_UI__DOCUMENT_TABS_FADE_WIDTH = 32 };

static Base_UI_Document_Tab base_ui_document_tab(ui_State *ui, Base_UI_Document_Tabs *tabs, u32 item, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[128] = {0};
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    u32 index = tabs->tab_count;
    tabs->tab_count += 1;
    if (tabs->closed_index >= 0 && (i32)index == tabs->closed_index + 1) tabs->closed_neighbour_item = item;
    bool is_selected = tabs->index_to_select >= 0 ? (i32)index == tabs->index_to_select : item == tabs->selected_item;

    const u32 *colors = base_ui_theme->colors;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    f32 close_size = metrics->document_tab_close_size;
    f32 cross_size = metrics->document_tab_cross_size;
    bool is_closed = false;
    const char *name_text = 0;
    Base_UI_Document_Tab tab = {0};
    if (tabs->list_is_shown) UI_PARENT(ui, tabs->list.box) {
        Base_UI_List_Row row = base_ui_list_row(ui, &tabs->list, is_selected ? Base_UI_List_Row_Flag_SELECTED : 0, BASE_UI_INDEX_NONE, "%s", key);
        tab.box = row.box;
        tab.box->flags &= ~(ui_Flags)ui_Flag_DRAW_TEXT;
        name_text = tab.box->display_string;
        if (tab.box->flags & ui_Flag_PRESSED_LEFT) {
            tabs->selected_item = item;
            ui_request_frame(ui, 0);
        }
        if (tab.box->flags & ui_Flag_CLICKED) {
            tabs->list_is_open = false;
            ui_request_frame(ui, 0);
        }
        UI_PARENT(ui, tab.box) {
            ui_Style name_style = { .font_size = metrics->font_size, .fg_color = tab.box->style.fg_color, .text_double_color = tab.box->style.text_double_color };
            ui_Style content_style = { .child_gap = tab.box->style.child_gap, .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER } };
            tab.content = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &content_style, 0);
            tab.content->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, tab.content) ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &name_style, "%s###", name_text)->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            ui_Box *close = ui_push(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##document row close %x", tab.box->key_hash);
            close->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = close_size };
            close->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            close->style.child_alignment[ui_X] = close->style.child_alignment[ui_Y] = ui_Align_CENTER;
            enum { CROSS_ALPHA = 160 };
            bool is_strong = !!(close->flags & (ui_Flag_HOVERED | ui_Flag_HELD_OVER));
            u32 cross_color = is_strong ? name_style.fg_color : (name_style.fg_color & 0xffffff00u) | (u32)CROSS_ALPHA;
            UI_PARENT(ui, close) base_ui_icon(ui, base_ui_icons.cross, 0, cross_size, cross_size, false)->style.fg_color = cross_color;
            is_closed = !!(close->flags & ui_Flag_CLICKED);
        }
    }

    if (!tabs->list_is_shown) UI_PARENT(ui, tabs->row) {
        ui_Box tab_last_frame = {0};
        tab.box = base_ui__push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_CLIP_TO_PARENT, &tab_last_frame, "%s", key);
        name_text = tab.box->display_string;
        static const f32 tab_width_min = 100.f;
        tab.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW, .min = tab_width_min };
        tab.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        tab.box->takes_long_press = true;
        bool is_pressed = !!(tab.box->flags & ui_Flag_PRESSED_LEFT);
        if (is_pressed) tabs->selected_item = item;
        is_selected = is_pressed || is_selected;
        bool another_tab_is_pressed = ui->pressed_box != 0 && ui->pressed_box != tab.box && ui->pressed_box->parent == tabs->row && (ui->pressed_box->flags & ui_Flag_PRESSED_LEFT);
        is_selected = is_selected && !another_tab_is_pressed;
        bool must_be_revealed = is_selected && ui->pressed_box == 0 && tabs->revealed_key_hash != tab.box->key_hash;
        if (must_be_revealed) {
            tabs->revealed_key_hash = tab.box->key_hash;
            tab.box->reveal_margin[ui_X] = (f32)BASE_UI__DOCUMENT_TABS_FADE_WIDTH;
            ui_reveal(ui, tab.box);
        }
        tab.box->style.bg_color = colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP];
        if (is_selected) {
            tab.box->flags |= ui_Flag_DRAW_BACKGROUND;
            tab.box->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM]);
        }

        UI_PARENT(ui, tab.box) {
            ui_Style name_style = {
                .font_size = metrics->small_font_size,
                .child_gap = metrics->toolbar_gap,
                .padding = META(partial) { [ui_Side_LEFT] = metrics->document_tab_padding, [ui_Side_RIGHT] = metrics->document_tab_padding },
                .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                .fg_color = colors[is_selected ? Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT : Base_UI_Color_DOCUMENT_TAB_TEXT],
                .text_double_color = colors[Base_UI_Color_EMBOSS_HIGHLIGHT],
            };
            tab.content = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &name_style, 0);
            tab.content->size[ui_X] = tab.content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            name_style.padding[ui_Side_LEFT] = name_style.padding[ui_Side_RIGHT] = 0;
            enum { NAME_WIDTH_MAX = 200 };
            ui_Box *name = 0;
            UI_PARENT(ui, tab.content) name = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &name_style, "%s###", name_text);
            name->size[ui_X].max = (f32)NAME_WIDTH_MAX;
            name->shared_hash = tab.box->key_hash;
            ui_Box *separator = ui_push(ui, ui_Flag_DRAW_BACKGROUND, 0);
            separator->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 1.f };
            separator->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            separator->style.bg_color = colors[Base_UI_Color_DOCUMENT_TAB_SEPARATOR];

            ui_Box close_last_frame = {0};
            ui_Box *close = base_ui__push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE, &close_last_frame, "##document tab close %x", tab.box->key_hash);
            bool mouse_is_on_tab = (tab.box->flags & ui_Flag_HOVERED) || (close->flags & ui_Flag_HOVERED);
            Platform *platform = ui->user_data;
            bool is_for_finger = platform->frame.main_pointer_is_finger;
            bool shows_close = is_for_finger ? is_selected : mouse_is_on_tab;
            if (shows_close) {
                close->flags |= ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND;
                close->user_data = base_ui_icon_user_data(base_ui_icons.cross, 0, false);
            } else close->flags |= ui_Flag_IGNORES_MOUSE;
            close->float_offset_from_parent_top_left[ui_X] = is_for_finger ? 0 : metrics->document_tab_close_offset;
            close->float_offset_from_parent_top_left[ui_Y] = 0.5f * (metrics->document_tabs_height - close_size);
            close->size[ui_X] = close->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = close_size };
            close->style.border_radius = 0.5f * close_size;
            close->style.bg_color = (close->flags & ui_Flag_HOVERED) ? colors[Base_UI_Color_DOCUMENT_TAB_CLOSE_HOVERED] : 0;
            for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) close->style.padding[side] = 0.5f * (close_size - cross_size);
            close->style.fg_color = colors[Base_UI_Color_DOCUMENT_TAB_CLOSE_TEXT];
            base_ui__look_fade_if_changed(ui, close, &close_last_frame);
            is_closed = shows_close && (close->flags & ui_Flag_CLICKED);
        }
        base_ui__reorder_item(ui, tabs->row, ui_X, index, 0, tab.box);
        base_ui__look_fade_if_changed(ui, tab.box, &tab_last_frame);
    }

    if (is_selected) {
        tabs->selected_index = index;
        if (tabs->index_to_select >= 0) tabs->selected_item = item;
        ui_Style button_text_style = { .font_size = metrics->small_font_size, .fg_color = colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT], .text_double_color = colors[Base_UI_Color_EMBOSS_HIGHLIGHT] };
        UI_PARENT(ui, tabs->list_button) ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &button_text_style, "%s###", name_text)->shared_hash = tab.box->key_hash;
    }
    if (is_closed) {
        tabs->closed_index = (i32)index;
        tabs->closed_item = item;
        tabs->closed_neighbour_item = tabs->previous_item;
        ui_request_frame(ui, 0);
    }
    tabs->previous_item = item;
    return tab;
}

static void base_ui_document_tabs_begin(ui_State *ui, Base_UI_Document_Tabs *tabs, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    ui_Box *bar = ui_pushv(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0, format, arguments);
    va_end(arguments);
    const u32 *colors = base_ui_theme->colors;
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    f32 bar_height = metrics->document_tabs_height;
    bar->style.bg_color = colors[Base_UI_Color_DOCUMENT_TABS_TOP];
    bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    bar->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
    bar->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_DOCUMENT_TABS_BOTTOM]);

    u32 count = tabs->tab_count;
    tabs->tab_count = 0;
    tabs->previous_item = tabs->closed_item = tabs->closed_neighbour_item = 0;
    tabs->index_to_select = tabs->closed_index = BASE_UI_INDEX_NONE;

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool menu_was_shown_last_frame = base_ui__popup_menu.frame_id_of_last_draw + 1 == ui->frame_id;
    bool control_tab_is_pressed = frame->key_pressed[App_Key_TAB] && frame->key_down[App_Key_CONTROL] && !menu_was_shown_last_frame;
    bool switches_with_control_tab = control_tab_is_pressed && count > 0 && base_ui__parent_is_in_front(ui);
    if (switches_with_control_tab) {
        frame->key_pressed[App_Key_TAB] = false;
        u32 step = frame->key_down[App_Key_SHIFT] ? count - 1 : 1;
        tabs->index_to_select = (i32)((tabs->selected_index + step) % count);
    }

    ui_Box *area = 0;
    UI_PARENT(ui, bar) {
        area = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_CLIP_TO_PARENT, 0);
        static const f32 area_width_min = 240.f;
        area->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW, .min = area_width_min };
        area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        UI_PARENT(ui, area) {
            tabs->row = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_SCROLL_X | ui_Flag_CLIP_TO_PARENT, "##document tabs row %x", bar->key_hash);
            tabs->row->size[ui_X] = tabs->row->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            ui_Box *fades = ui_push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_FLOATING | ui_Flag_IGNORES_MOUSE, 0);
            fades->size[ui_X] = fades->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, fades) for (u32 is_at_end = 0; is_at_end < 2; is_at_end += 1) {
                if (is_at_end) ui_spacer(ui)->flags |= ui_Flag_IGNORES_MOUSE;
                ui_Box *fade = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_IGNORES_MOUSE, 0);
                fade->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = (f32)BASE_UI__DOCUMENT_TABS_FADE_WIDTH };
                fade->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                fade->style.bg_color = colors[Base_UI_Color_DOCUMENT_TABS_TOP];
                fade->user_data = (u64)Base_UI_Draw_SCROLL_FADE | ((u64)is_at_end << 8) | ((u64)colors[Base_UI_Color_DOCUMENT_TABS_BOTTOM] << 32);
            }
        }

        ui_Box *button = base_ui__push(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE | ui_Flag_CLIP_TO_PARENT, 0, "##document tabs list button %x", bar->key_hash);
        button->size[ui_X] = button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        tabs->list_button = button;

        ui_Box add_last_frame = {0};
        ui_Box *add = base_ui__push(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &add_last_frame, "##document tabs add %x", bar->key_hash);
        add->user_data = base_ui_icon_user_data(base_ui_icons.plus, 0, false);
        f32 add_width = metrics->document_tabs_add_width;
        add->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = add_width };
        add->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = bar_height };
        f32 plus_size = metrics->document_tabs_plus_size;
        add->style.padding[ui_Side_LEFT] = add->style.padding[ui_Side_RIGHT] = 0.5f * (add_width - plus_size);
        add->style.padding[ui_Side_TOP] = add->style.padding[ui_Side_BOTTOM] = 0.5f * (bar_height - plus_size);
        add->style.fg_color = colors[(add->flags & ui_Flag_HELD_OVER) ? Base_UI_Color_DOCUMENT_TABS_ADD_TEXT_PRESSED : Base_UI_Color_DOCUMENT_TABS_ADD_TEXT];
        base_ui__look_fade_if_changed(ui, add, &add_last_frame);
        tabs->add_is_clicked = !!(add->flags & ui_Flag_CLICKED);
    }

    bool list_may_open = count > 0 && ui_is_shown(tabs->list_button);
    if (!list_may_open) tabs->list_is_open = false;
    enum { LIST_WIDTH_FOR_MOUSE = 300, LIST_WIDTH_FOR_FINGER = 480 };
    Base_UI_Popover popover = base_ui_popover(ui, tabs->list_button, &tabs->list_is_open, frame->main_pointer_is_finger ? (f32)LIST_WIDTH_FOR_FINGER : (f32)LIST_WIDTH_FOR_MOUSE, "Tabs");
    tabs->list_is_shown = popover.is_shown;
    area->shared_hash = tabs->list_button->shared_hash = bar->key_hash;
    static const f32 never = 2.f;
    area->shown_from = popover.is_shown ? never : 0;
    static const f32 tabs_leave_at = 0.7f;
    area->shown_until = popover.is_shown ? 0 : tabs_leave_at;
    tabs->list_button->shown_from = popover.is_shown ? 0 : tabs_leave_at;
    if (popover.is_shown) UI_PARENT(ui, popover.content) {
        u32 selected_index_before = tabs->selected_index;
        tabs->list = base_ui_list_begin(ui, Base_UI_List_Flag_ROWS_REORDERABLE, &tabs->selected_index, 0, BASE_UI_INDEX_NONE, "##document list %x", bar->key_hash);
        if (tabs->selected_index != selected_index_before) tabs->index_to_select = (i32)tabs->selected_index;
        tabs->moved_from = tabs->list.row_moved_from;
        tabs->moved_to = tabs->list.row_moved_to;
        tabs->revealed_key_hash = 0;
    } else {
        Base_UI_Reorder_Move move = base_ui__reorder_container(ui, tabs->row, ui_X, true);
        tabs->moved_from = move.moved_from;
        tabs->moved_to = move.moved_to;
    }
    if (tabs->moved_from >= 0) ui_request_frame(ui, 0);
}

static void base_ui_document_tabs_end(ui_State *ui, Base_UI_Document_Tabs *tabs) {
    const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
    if (tabs->tab_count > 0) UI_PARENT(ui, tabs->list_button) {
        bool is_held = !!(tabs->list_button->flags & ui_Flag_HELD_OVER);
        const u32 *colors = base_ui_theme->colors;
        u32 top_color = colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_TOP];
        u32 bottom_color = colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_BOTTOM];
        ui_Style button_style = {
            .child_gap = metrics->toolbar_gap,
            .padding = META(partial) { [ui_Side_LEFT] = metrics->toolbar_padding_horizontal, [ui_Side_RIGHT] = metrics->toolbar_padding_horizontal },
            .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
            .bg_color = is_held ? bottom_color : top_color,
        };
        tabs->list_button->style = button_style;
        tabs->list_button->flags |= ui_Flag_DRAW_BACKGROUND;
        tabs->list_button->user_data = base_ui_gradient_user_data(ui_Y, is_held ? top_color : bottom_color);
        ui_Style text_style = { .font_size = metrics->small_font_size, .fg_color = colors[Base_UI_Color_DOCUMENT_TAB_SELECTED_TEXT], .text_double_color = colors[Base_UI_Color_EMBOSS_HIGHLIGHT] };
        ui_push_styled(ui, ui_Flag_DRAW_TEXT, &text_style, "(%u)###", tabs->tab_count);
        f32 arrow_size = metrics->menu_submenu_arrow_size;
        base_ui_icon(ui, base_ui_icons.triangle, 0.5f, arrow_size, arrow_size, false)->style.fg_color = text_style.fg_color;
    }

    if (tabs->list_is_shown) {
        ui_Style line_style = { .font_size = metrics->font_size };
        ui_Text_Measurement line = base_ui_measure_text(ui, "Mg", line_style, 0);
        enum { ROWS_IN_VIEW_MAX = 8 };
        ui_Box *frame = tabs->list.frame;
        frame->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        f32 rows_in_view = (f32)MIN(tabs->tab_count, (u32)ROWS_IN_VIEW_MAX);
        f32 row_height = line.size[ui_Y] + 2.f * metrics->list_row_padding_vertical;
        f32 borders = 2.f;
        frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = rows_in_view * row_height + borders };
    }
}

// TODO(felix): Design our own colour picker. Do not copy the ones from the OS.

static i32 base_ui__days_in_month(i32 year, i32 month) {
    bool is_normal_leap_year = year % 4 == 0 && year % 100 != 0;
    bool is_leap_year = is_normal_leap_year || year % 400 == 0;
    static const u8 day_counts[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    i32 day_count = day_counts[month - 1];
    if (month == 2 && is_leap_year) day_count += 1;
    return day_count;
}

static i64 base_ui__date_time_order(Time_Calendar time) {
    return ((((i64)time.year * 100 + time.month) * 100 + time.day) * 100 + time.hour) * 100 + time.minute;
}

static void base_ui__date_time_part_set(Base_UI_Date_Time *field, Base_UI_Date_Time_Part part, i32 number) {
    Time_Calendar *value = &field->value;
    i32 *numbers[Base_UI_Date_Time_Part_COUNT] = {
        [Base_UI_Date_Time_Part_YEAR] = &value->year,
        [Base_UI_Date_Time_Part_MONTH] = &value->month,
        [Base_UI_Date_Time_Part_DAY] = &value->day,
        [Base_UI_Date_Time_Part_HOUR] = &value->hour,
        [Base_UI_Date_Time_Part_MINUTE] = &value->minute,
    };
    *numbers[part] = number;
    value->year = CLAMP(value->year, 1, 9999);
    value->month = CLAMP(value->month, 1, 12);
    i32 day_count = base_ui__days_in_month(value->year, value->month);
    value->day = CLAMP(value->day, 1, day_count);
    value->hour = CLAMP(value->hour, 0, 23);
    value->minute = CLAMP(value->minute, 0, 59);
    for (u32 limit_index = 0; limit_index < 2; limit_index += 1) {
        bool is_max = limit_index == 1;
        Time_Calendar limit = is_max ? field->max : field->min;
        Time_Calendar limit_with_same_time = limit;
        limit_with_same_time.hour = value->hour;
        limit_with_same_time.minute = value->minute;
        i64 direction = is_max ? 1 : -1;
        bool date_is_outside = limit.year != 0 && direction * (base_ui__date_time_order(*value) - base_ui__date_time_order(limit_with_same_time)) > 0;
        if (date_is_outside) *value = limit_with_same_time;
        bool time_is_outside = limit.year != 0 && direction * (base_ui__date_time_order(*value) - base_ui__date_time_order(limit)) > 0;
        if (time_is_outside) *value = limit;
    }
}

static void base_ui__date_time_typing_finish(Base_UI_Date_Time *field) {
    if (field->typed_digit_count > 0) {
        bool is_short_year = field->typed_part == Base_UI_Date_Time_Part_YEAR && field->typed_digit_count <= 2;
        i32 number = is_short_year ? 2000 + field->typed_number : field->typed_number;
        base_ui__date_time_part_set(field, field->typed_part, number);
        field->typed_digit_count = 0;
        field->typed_number = 0;
    }
}

static ui_Box *base_ui_date_time(ui_State *ui, Base_UI_Date_Time *field, const char *format, ...) {
    bool has_date = !!(field->flags & Base_UI_Date_Time_Flag_DATE);
    bool has_time = !!(field->flags & Base_UI_Date_Time_Flag_TIME);
    assert(has_date || has_time);
    if (field->value.year == 0) field->value = time_calendar_local();

    va_list arguments;
    va_start(arguments, format);
    ui_Box *row = ui_pushv(ui, ui_Flag_CHILD_AXIS_X, 0, format, arguments);
    va_end(arguments);
    row->style.child_gap = base_ui_theme->metrics.form_label_gap;
    row->style.child_alignment[ui_Y] = ui_Align_BASELINE;

    Platform *platform = ui->user_data;
    App_Frame_Info *frame = &platform->frame;
    bool is_for_finger = frame->main_pointer_is_finger;
    ui_Box *button = 0;
    if (is_for_finger) {
        const Time_Calendar *value = &field->value;
        char date[16] = {0};
        if (has_date) (void)small_snprintf(date, sizeof date, "%04d-%02d-%02d", value->year, value->month, value->day);
        char time[16] = {0};
        if (has_time) (void)small_snprintf(time, sizeof time, "%02d:%02d", value->hour, value->minute);
        UI_PARENT(ui, row) button = base_ui_button(ui, Base_UI_Button_Role_NONE, "%s%s%s###date time button %x", date, has_date && has_time ? "   " : "", time, row->key_hash);
    } else {
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        const u32 *colors = base_ui_theme->colors;
        ui_Style text_style = { .font_size = metrics->font_size, .text_flags = (u32)Text_Flag_TABULAR_FIGURES, .fg_color = colors[Base_UI_Color_TEXT] };
        ui_Text_Measurement line_measurement = base_ui_measure_text(ui, "Mg", text_style, 0);
        ui_Style area_style = {
            .padding = { [ui_Side_LEFT] = metrics->text_field_padding_horizontal, [ui_Side_TOP] = metrics->text_field_padding_vertical, [ui_Side_RIGHT] = metrics->text_field_padding_horizontal, [ui_Side_BOTTOM] = metrics->text_field_padding_vertical },
            .bg_color = colors[Base_UI_Color_COMBO_BOX_FIELD],
            .border_color = colors[Base_UI_Color_CONTROL_BORDER],
            .border_width = 1.f,
        };
        ui_Box *area = 0;
        UI_PARENT(ui, row) area = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_CLICKABLE | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER, &area_style, "##date time area %x", row->key_hash);
        area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = line_measurement.size[ui_Y] + 2.f * (metrics->text_field_padding_vertical + 1.f) };
        area->style.child_alignment[ui_Y] = ui_Align_CENTER;
        area->baseline_from_top = 1.f + metrics->text_field_padding_vertical + line_measurement.ascent;

        Base_UI_Date_Time_Part part_first = has_date ? Base_UI_Date_Time_Part_YEAR : Base_UI_Date_Time_Part_HOUR;
        Base_UI_Date_Time_Part part_last = has_time ? Base_UI_Date_Time_Part_MINUTE : Base_UI_Date_Time_Part_DAY;
        ui_Box *part_boxes[Base_UI_Date_Time_Part_COUNT] = {0};
        Base_UI_Date_Time_Part focused_part = Base_UI_Date_Time_Part_COUNT;
        UI_PARENT(ui, area) for (Base_UI_Date_Time_Part part = part_first; part <= part_last; part += 1) {
            if (part > part_first) {
                static const char *separators[Base_UI_Date_Time_Part_COUNT] = {
                    [Base_UI_Date_Time_Part_YEAR] = "",
                    [Base_UI_Date_Time_Part_MONTH] = "-",
                    [Base_UI_Date_Time_Part_DAY] = "-",
                    [Base_UI_Date_Time_Part_HOUR] = "  ",
                    [Base_UI_Date_Time_Part_MINUTE] = ":",
                };
                ui_push_styled(ui, ui_Flag_DRAW_TEXT, &text_style, "%s###", separators[part])->style.text_flags |= (u32)Text_Flag_MEASURE_TRAILING_SPACES;
            }
            ui_Box *part_box = ui_push(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE | ui_Flag_FOCUSABLE, "##date time part %x %u", row->key_hash, part);
            ui_Text_Measurement widest = base_ui_measure_text(ui, part == Base_UI_Date_Time_Part_YEAR ? "0000" : "00", text_style, 0);
            part_box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ceilf(widest.size[ui_X]) + 2.f };
            part_box->style.child_alignment[ui_X] = ui_Align_CENTER;
            part_box->style.border_radius = 2.f;
            part_boxes[part] = part_box;
            bool is_pressed = !!(part_box->flags & ui_Flag_PRESSED_LEFT);
            bool gets_focus_from_area = part == part_first && (area->flags & ui_Flag_PRESSED_LEFT);
            if (is_pressed || gets_focus_from_area) ui->focused_box = part_box;
            if (ui->focused_box == part_box) focused_part = part;
        }

        if (field->typed_part != focused_part) base_ui__date_time_typing_finish(field);
        u32 input_event_count = frame->input_event_count;
        for (u32 i = 0; focused_part < Base_UI_Date_Time_Part_COUNT && i < input_event_count; i += 1) {
            App_Input_Event event = frame->input_events[i];
            i32 step = 0;
            if (event.key == App_Key_UP) step = 1;
            if (event.key == App_Key_DOWN) step = -1;
            i32 parts_to_move = 0;
            if (event.key == App_Key_LEFT) parts_to_move = -1;
            if (event.key == App_Key_RIGHT) parts_to_move = 1;
            if (event.key == App_Key_BACKSPACE) {
                field->typed_digit_count = 0;
                field->typed_number = 0;
            }

            const Time_Calendar *value = &field->value;
            i32 number_max[Base_UI_Date_Time_Part_COUNT] = {
                [Base_UI_Date_Time_Part_YEAR] = 9999,
                [Base_UI_Date_Time_Part_MONTH] = 12,
                [Base_UI_Date_Time_Part_DAY] = base_ui__days_in_month(value->year, value->month),
                [Base_UI_Date_Time_Part_HOUR] = 23,
                [Base_UI_Date_Time_Part_MINUTE] = 59,
            };
            char character = event.key == App_Key_NIL && event.text_count == 1 ? frame->input_text[event.text_offset] : 0;
            bool is_digit = character >= '0' && character <= '9';
            if (is_digit) {
                field->typed_part = focused_part;
                field->typed_number = field->typed_number * 10 + (character - '0');
                field->typed_digit_count += 1;
                bool is_year = focused_part == Base_UI_Date_Time_Part_YEAR;
                u8 digit_count_max = is_year ? 4 : 2;
                bool no_digit_can_follow = !is_year && field->typed_number * 10 > number_max[focused_part];
                bool is_complete = field->typed_digit_count == digit_count_max || no_digit_can_follow;
                if (is_complete) parts_to_move = 1;
            }
            bool is_separator = character == '-' || character == '/' || character == '.' || character == ':' || character == ' ';
            if (is_separator && field->typed_digit_count > 0) parts_to_move = 1;

            if (step != 0 || parts_to_move != 0) base_ui__date_time_typing_finish(field);
            if (step != 0) {
                i32 numbers[Base_UI_Date_Time_Part_COUNT] = {
                    [Base_UI_Date_Time_Part_YEAR] = value->year,
                    [Base_UI_Date_Time_Part_MONTH] = value->month,
                    [Base_UI_Date_Time_Part_DAY] = value->day,
                    [Base_UI_Date_Time_Part_HOUR] = value->hour,
                    [Base_UI_Date_Time_Part_MINUTE] = value->minute,
                };
                i32 number = numbers[focused_part] + step;
                i32 number_min = focused_part <= Base_UI_Date_Time_Part_DAY ? 1 : 0;
                if (number > number_max[focused_part]) number = number_min;
                if (number < number_min) number = number_max[focused_part];
                base_ui__date_time_part_set(field, focused_part, number);
            }
            focused_part = (Base_UI_Date_Time_Part)CLAMP((i32)focused_part + parts_to_move, (i32)part_first, (i32)part_last);
            ui->focused_box = part_boxes[focused_part];
        }
        if (focused_part < Base_UI_Date_Time_Part_COUNT) {
            memset(&frame->key_pressed['0'], 0, 10);
            area->flags |= ui_Flag_FOCUSED;
        }

        for (Base_UI_Date_Time_Part part = part_first; part <= part_last; part += 1) {
            const Time_Calendar *value = &field->value;
            i32 numbers[Base_UI_Date_Time_Part_COUNT] = {
                [Base_UI_Date_Time_Part_YEAR] = value->year,
                [Base_UI_Date_Time_Part_MONTH] = value->month,
                [Base_UI_Date_Time_Part_DAY] = value->day,
                [Base_UI_Date_Time_Part_HOUR] = value->hour,
                [Base_UI_Date_Time_Part_MINUTE] = value->minute,
            };
            ui_Box *part_box = part_boxes[part];
            part_box->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
            ui_Style number_style = text_style;
            if (part == focused_part) {
                part_box->flags |= ui_Flag_DRAW_BACKGROUND;
                part_box->style.bg_color = colors[Base_UI_Color_MENU_HIGHLIGHT];
                number_style.fg_color = colors[Base_UI_Color_SELECTION_TEXT];
            }
            bool is_typed = field->typed_digit_count > 0 && field->typed_part == part;
            i32 digit_count = part == Base_UI_Date_Time_Part_YEAR ? 4 : 2;
            if (is_typed) digit_count = field->typed_digit_count;
            UI_PARENT(ui, part_box) ui_push_styled(ui, ui_Flag_DRAW_TEXT, &number_style, "%0*d###", digit_count, is_typed ? field->typed_number : numbers[part]);
        }

        if (has_date) {
            UI_PARENT(ui, row) button = base_ui_button(ui, Base_UI_Button_Role_NONE, "###date time button %x", row->key_hash);
            (void)base_ui__button_icon_box(ui, button, base_ui_icons.calendar);
            base_ui_help_tag(ui, button, "Calendar");
        }
    }

    if (button != 0) {
        enum { DAYS_PER_WEEK = 7, WEEK_COUNT = 6, CELL_WIDTH_FOR_MOUSE = 40, CELL_HEIGHT_FOR_MOUSE = 26, CELL_WIDTH_FOR_FINGER = 44, CELL_HEIGHT_FOR_FINGER = 40 };
        const char *title = has_date ? "Date" : "Time";
        if (has_date && has_time) title = "Date and Time";
        const Base_UI_Metrics *metrics = &base_ui_theme->metrics;
        f32 cell_width = is_for_finger ? (f32)CELL_WIDTH_FOR_FINGER : (f32)CELL_WIDTH_FOR_MOUSE;
        Base_UI_Popover popover = base_ui_popover(ui, button, &field->popover_is_open, (f32)DAYS_PER_WEEK * cell_width + 2.f * metrics->window_content_padding_horizontal, title);
        bool opens = popover.is_shown && field->shown_month == 0;
        if (opens) {
            field->shown_year = field->value.year;
            field->shown_month = field->value.month;
        }
        if (!popover.is_shown) field->shown_month = 0;

        bool shows_time = has_time && is_for_finger;
        const u32 *colors = base_ui_theme->colors;
        i64 order_before = base_ui__date_time_order(field->value);
        if (popover.is_shown && has_date) UI_PARENT(ui, popover.content) {
            ui_Style column_style = { .child_gap = metrics->toolbar_gap };
            ui_Box *column = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_FOCUSABLE, &column_style, "##calendar %x", row->key_hash);
            column->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            if (opens && !is_for_finger) ui->focused_box = column;
            column->flags &= ~(ui_Flags)ui_Flag_FOCUSED;

            i32 days_to_move = 0;
            i32 months_to_move = 0;
            bool has_keyboard = ui->focused_box == column;
            u32 input_event_count = frame->input_event_count;
            for (u32 i = 0; has_keyboard && i < input_event_count; i += 1) {
                App_Key key = frame->input_events[i].key;
                if (key == App_Key_LEFT) days_to_move -= 1;
                if (key == App_Key_RIGHT) days_to_move += 1;
                if (key == App_Key_UP) days_to_move -= DAYS_PER_WEEK;
                if (key == App_Key_DOWN) days_to_move += DAYS_PER_WEEK;
                if (key == App_Key_PAGE_UP) months_to_move -= 1;
                if (key == App_Key_PAGE_DOWN) months_to_move += 1;
                if (key == App_Key_RETURN) field->popover_is_open = false;
            }
            if (days_to_move != 0) {
                enum { DAYS_TO_MOVE_MAX = 28 };
                Time_Calendar *value = &field->value;
                value->day += CLAMP(days_to_move, -DAYS_TO_MOVE_MAX, DAYS_TO_MOVE_MAX);
                i32 day_count = base_ui__days_in_month(value->year, value->month);
                if (value->day > day_count) {
                    value->day -= day_count;
                    value->month += 1;
                }
                if (value->day < 1) {
                    value->month -= 1;
                    value->day += base_ui__days_in_month(value->year, value->month >= 1 ? value->month : 12);
                }
            }
            field->value.month += months_to_move;
            if (days_to_move != 0 || months_to_move != 0) {
                Time_Calendar *value = &field->value;
                i32 months = value->year * 12 + value->month - 1;
                value->month = months % 12 + 1;
                base_ui__date_time_part_set(field, Base_UI_Date_Time_Part_YEAR, months / 12);
                field->shown_year = value->year;
                field->shown_month = value->month;
            }

            Time_Calendar now = time_calendar_local();
            enum { DAY_FIRST = 10101, DAY_LAST = 99991231 };
            i32 today = (now.year * 100 + now.month) * 100 + now.day;
            i32 day_min = field->min.year != 0 ? (field->min.year * 100 + field->min.month) * 100 + field->min.day : DAY_FIRST;
            i32 day_max = field->max.year != 0 ? (field->max.year * 100 + field->max.month) * 100 + field->max.day : DAY_LAST;
            UI_PARENT(ui, column) {
                ui_Style header_style = { .child_gap = metrics->toolbar_gap, .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER } };
                ui_Box *header = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &header_style, 0);
                header->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                UI_PARENT(ui, header) {
                    static const char *month_names[12] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
                    ui_Style month_style = { .font_size = metrics->font_size, .font_weight = 700.f, .fg_color = colors[Base_UI_Color_TEXT] };
                    ui_Box *month_name = ui_push_styled(ui, ui_Flag_DRAW_TEXT | ui_Flag_TRUNCATE_TEXT, &month_style, "%s %d###", month_names[field->shown_month - 1], field->shown_year);
                    month_name->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };

                    bool today_is_allowed = today >= day_min && today <= day_max;
                    ui_Box *today_button = 0;
                    UI_DISABLED_IF(ui, !today_is_allowed) today_button = base_ui_button(ui, Base_UI_Button_Role_NONE, "Today###calendar today %x", row->key_hash);
                    today_button->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
                    if (today_button->flags & ui_Flag_CLICKED) {
                        field->value.year = now.year;
                        field->value.month = now.month;
                        base_ui__date_time_part_set(field, Base_UI_Date_Time_Part_DAY, now.day);
                        field->shown_year = field->value.year;
                        field->shown_month = field->value.month;
                    }

                    i32 shown = field->shown_year * 100 + field->shown_month;
                    i32 months_to_show_later = 0;
                    for (i32 direction = -1; direction <= 1; direction += 2) {
                        bool is_at_limit = direction < 0 ? shown <= day_min / 100 : shown >= day_max / 100;
                        ui_Box *arrow = 0;
                        UI_DISABLED_IF(ui, is_at_limit) arrow = base_ui_button(ui, Base_UI_Button_Role_NONE, "###calendar month %x %d", row->key_hash, direction);
                        ui_Box *icon = base_ui__button_icon_box(ui, arrow, base_ui_icons.chevron_left);
                        if (direction > 0) icon->user_data = base_ui_icon_user_data(base_ui_icons.chevron_left, 0.5f, false);
                        months_to_show_later += direction * (i32)base_ui_held_steps(ui, arrow);
                    }
                    i32 months_shown = field->shown_year * 12 + field->shown_month - 1 + months_to_show_later;
                    field->shown_year = months_shown / 12;
                    field->shown_month = months_shown % 12 + 1;
                }
                ui_Box *weekdays = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                weekdays->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                UI_PARENT(ui, weekdays) for (u32 i = 0; i < DAYS_PER_WEEK; i += 1) {
                    static const char *weekday_names[DAYS_PER_WEEK] = { "Mo", "Tu", "We", "Th", "Fr", "Sa", "Su" };
                    ui_Style weekday_style = { .font_size = metrics->small_font_size, .child_alignment = META(partial) { [ui_X] = ui_Align_CENTER }, .fg_color = colors[Base_UI_Color_TEXT_SECONDARY] };
                    ui_push_styled(ui, ui_Flag_DRAW_TEXT, &weekday_style, "%s###", weekday_names[i])->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cell_width };
                }

                static const u8 month_offsets[12] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
                i32 year_from_march = field->shown_year - (field->shown_month < 3 ? 1 : 0);
                i32 weekday_from_sunday = (year_from_march + year_from_march / 4 - year_from_march / 100 + year_from_march / 400 + month_offsets[field->shown_month - 1] + 1) % DAYS_PER_WEEK;
                ui_Box *weeks = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
                weeks->finger_slides_inside = true;
                bool has_marker = base_ui_theme->motion.selection_front_edge.spring_duration_seconds > 0;
                i32 day_marked = 0;
                i32 day_held = 0;
                i32 shown_day_count = base_ui__days_in_month(field->shown_year, field->shown_month);
                f32 cell_height = is_for_finger ? (f32)CELL_HEIGHT_FOR_FINGER : (f32)CELL_HEIGHT_FOR_MOUSE;
                i32 weekday_of_first_day = (weekday_from_sunday + DAYS_PER_WEEK - 1) % DAYS_PER_WEEK;
                UI_PARENT(ui, weeks) for (i32 week = 0; week < WEEK_COUNT; week += 1) {
                    ui_Box *week_row = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
                    UI_PARENT(ui, week_row) for (i32 weekday = 0; weekday < DAYS_PER_WEEK; weekday += 1) {
                        i32 day = week * DAYS_PER_WEEK + weekday - weekday_of_first_day + 1;
                        bool is_in_month = day >= 1 && day <= shown_day_count;
                        ui_Box *cell = 0;
                        if (is_in_month) {
                            i32 date = (field->shown_year * 100 + field->shown_month) * 100 + day;
                            bool is_allowed = date >= day_min && date <= day_max;
                            UI_DISABLED_IF(ui, !is_allowed) cell = ui_push(ui, ui_Flag_DRAW_TEXT | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "%d###calendar day %x %d", day, row->key_hash, day);
                            bool is_clicked = !!(cell->flags & ui_Flag_CLICKED);
                            if (is_clicked) {
                                field->value.year = field->shown_year;
                                field->value.month = field->shown_month;
                                base_ui__date_time_part_set(field, Base_UI_Date_Time_Part_DAY, day);
                                if (!shows_time) field->popover_is_open = false;
                            }
                            bool is_under_mouse = !!(cell->flags & (ui_Flag_HOVERED | ui_Flag_HELD_OVER)) && is_allowed;
                            const Time_Calendar *value = &field->value;
                            bool is_selected = date == (value->year * 100 + value->month) * 100 + value->day;
                            if (has_marker) {
                                bool is_held = !!(cell->flags & ui_Flag_HELD_OVER) && is_allowed;
                                if (is_held) day_held = day;
                                if (is_selected) day_marked = day;
                                is_selected = false;
                                is_under_mouse = false;
                            }
                            bool is_today = date == today;
                            cell->style = (ui_Style){
                                .font_size = metrics->font_size,
                                .font_weight = is_today ? 700.f : 0,
                                .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                                .fg_color = is_selected ? colors[Base_UI_Color_SELECTION_TEXT] : colors[Base_UI_Color_TEXT],
                                .bg_color = is_selected ? colors[Base_UI_Color_MENU_HIGHLIGHT] : colors[Base_UI_Color_CONTROL_PRESSED],
                                .border_color = colors[Base_UI_Color_TEXT_SECONDARY],
                                .border_width = 1.f,
                                .border_radius = 0.5f * cell_height,
                            };
                            if (is_selected || is_under_mouse) cell->flags |= ui_Flag_DRAW_BACKGROUND;
                            if (is_today) cell->flags |= ui_Flag_DRAW_BORDER;
                        } else {
                            cell = ui_push(ui, 0, 0);
                        }
                        cell->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cell_width };
                        cell->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = cell_height };
                    }
                }
                if (day_held != 0) day_marked = day_held;
                if (day_marked != 0) {
                    i32 cell_index = day_marked - 1 + weekday_of_first_day;
                    ui_Rectangle place = {
                        .position = { (f32)(cell_index % DAYS_PER_WEEK) * cell_width, (f32)(cell_index / DAYS_PER_WEEK) * cell_height },
                        .size = { cell_width, cell_height },
                    };
                    ui_Style marker_style = {
                        .font_size = metrics->font_size,
                        .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
                        .fg_color = colors[Base_UI_Color_SELECTION_TEXT],
                        .bg_color = colors[Base_UI_Color_MENU_HIGHLIGHT],
                        .border_radius = 0.5f * cell_height,
                    };
                    (void)base_ui_marker(ui, weeks, place, day_held != 0, &marker_style, "%d###calendar marker %x %d", day_marked, row->key_hash, field->shown_year * 100 + field->shown_month);
                }
            }
        }
        if (popover.is_shown && shows_time) UI_PARENT(ui, popover.content) {
            ui_Style time_style = { .child_gap = metrics->form_label_gap, .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER } };
            ui_Box *time_row = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X, &time_style, 0);
            time_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, time_row) {
                (void)base_ui_stepper(ui, &field->value.hour, 0, 23, 1, "##time hour %x", row->key_hash);
                ui_Style colon_style = { .font_size = metrics->font_size, .fg_color = colors[Base_UI_Color_TEXT] };
                ui_push_styled(ui, ui_Flag_DRAW_TEXT, &colon_style, ":###");
                (void)base_ui_stepper(ui, &field->value.minute, 0, 59, 1, "##time minute %x", row->key_hash);
            }
            base_ui__date_time_part_set(field, Base_UI_Date_Time_Part_MINUTE, field->value.minute);
        }
        if (base_ui__date_time_order(field->value) != order_before) ui_request_frame(ui, 0);
    }
    return row;
}

static ui_Box *base_ui_window(ui_State *ui, Base_UI_Window *window, Base_UI_Window_Flags flags, const char *title, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    char key[96] = {0};
    Platform *platform = ui->user_data;
    (void)small_vsnprintf(key, sizeof key, format, arguments);
    va_end(arguments);

    ui_Box *previous_parent = ui_set_parent(ui, ui->root);
    if (flags & Base_UI_Window_Flag_MODAL) {
        ui_Box *input_blocker = ui_push(ui, ui_Flag_FLOATING | ui_Flag_DISABLED_BUT_SWALLOWS_INPUT, 0);
        input_blocker->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_X] };
        input_blocker->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = ui->window_size[ui_Y] };
    }

    ui_Style frame_style = base_ui__window_style();
    enum { RESIZE_GRIP_COUNT = 5 };
    ui_Box *resize_grips[RESIZE_GRIP_COUNT] = {0};
    bool is_resizable = window->size[ui_X] > 0 && window->size[ui_Y] > 0;
    if (is_resizable) {
        f32 grab_outside = base_ui_theme->metrics.window_resize_grab_outside;
        ui_Box *band = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##%s resize band", key);
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            band->float_offset_from_parent_top_left[axis] = window->position[axis] - grab_outside;
            band->size[axis] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[axis] + 2.f * grab_outside };
        }
        resize_grips[0] = band;
    }
    ui_Box *frame = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_FLOATING | ui_Flag_KEEP_INSIDE_ROOT_WHEN_FLOATING | ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER | ui_Flag_DRAW_SHADOW | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &frame_style, "##%s window", key);
    if (is_resizable) {
        frame->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[ui_X] };
        frame->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[ui_Y] };
    }

    ui_set_parent(ui, frame);

    if (is_resizable) {
        f32 grab_inside = base_ui_theme->metrics.window_resize_grab_inside;
        for (u32 edge = 0; edge < 4; edge += 1) {
            ui_Axis along = edge < 2 ? ui_X : ui_Y;
            ui_Box *strip = ui_push(ui, ui_Flag_FLOATING | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, "##%s resize strip %u", key, edge);
            strip->float_offset_from_parent_top_left[along] = 0;
            ui_Axis across = along == ui_X ? ui_Y : ui_X;
            bool is_far_edge = edge & 1;
            strip->float_offset_from_parent_top_left[across] = is_far_edge ? window->size[across] - grab_inside : 0;
            strip->size[along] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = window->size[along] };
            strip->size[across] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = grab_inside };
            resize_grips[1 + edge] = strip;
        }

        ui_Flags grip_signals = 0;
        for (u32 grip = 0; grip < RESIZE_GRIP_COUNT; grip += 1) grip_signals |= resize_grips[grip]->flags;
        bool a_grip_is_used = !!(grip_signals & (ui_Flag_HOVERED | ui_Flag_PRESSED_LEFT | ui_Flag_HELD_LEFT));
        f32 corner_length_along_edge = MAX(frame_style.border_radius, 8.f);
        i32 sides_under_mouse[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; a_grip_is_used && axis < ui_Axis_COUNT; axis += 1) {
            f32 mouse = ui_mouse_position(ui)[axis] - ui->root->rectangle.position[axis];
            f32 window_start = window->position[axis];
            f32 window_end = window_start + window->size[axis];
            if (mouse < window_start + corner_length_along_edge) sides_under_mouse[axis] = -1;
            if (mouse > window_end - corner_length_along_edge) sides_under_mouse[axis] = 1;
        }

        if (grip_signals & ui_Flag_PRESSED_LEFT) {
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                window->resize_sides[axis] = sides_under_mouse[axis];
                window->position_at_press[axis] = window->position[axis];
                window->size_at_press[axis] = window->size[axis];
            }
        }
        bool is_active = !!(grip_signals & (ui_Flag_HOVERED | ui_Flag_HELD_LEFT));
        bool is_held = !!(grip_signals & ui_Flag_HELD_LEFT);
        const i32 *sides = is_held ? window->resize_sides : sides_under_mouse;
        bool is_on_a_side = sides[ui_X] != 0 || sides[ui_Y] != 0;
        if (is_active && is_on_a_side) {
            Cursor_Shape cursor = sides[ui_X] == 0 ? Cursor_Shape_RESIZE_Y : sides[ui_Y] == 0 ? Cursor_Shape_RESIZE_X : sides[ui_X] == sides[ui_Y] ? Cursor_Shape_RESIZE_DIAGONAL_DOWN : Cursor_Shape_RESIZE_DIAGONAL_UP;
            platform->cursor_shape = cursor;
        }
        if (is_held) {
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                f32 drag = ui_mouse_position(ui)[axis] - ui->mouse_position_at_press[axis];
                if (sides[axis] > 0) window->size[axis] = MAX(window->size_at_press[axis] + drag, window->minimum_size[axis]);
                if (sides[axis] < 0) {
                    window->size[axis] = MAX(window->size_at_press[axis] - drag, window->minimum_size[axis]);
                    window->position[axis] = window->position_at_press[axis] + window->size_at_press[axis] - window->size[axis];
                }
            }
        }
    }
    ui_Box *drag_handle = frame;
    if (title != 0) {
        ui_Style title_bar_style = {
            .padding = { [ui_Side_LEFT] = base_ui_theme->metrics.window_title_bar_padding_horizontal, [ui_Side_TOP] = base_ui_theme->metrics.window_title_bar_padding_vertical, [ui_Side_RIGHT] = base_ui_theme->metrics.window_title_bar_padding_horizontal, [ui_Side_BOTTOM] = base_ui_theme->metrics.window_title_bar_padding_vertical },
            .child_alignment = META(partial) { [ui_Y] = ui_Align_CENTER },
        };
        ui_Box *title_bar = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &title_bar_style, "##%s title bar", key);
        title_bar->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        drag_handle = title_bar;
        ui_set_parent(ui, title_bar);

        ui_Box *left_of_title = ui_push(ui, 0, 0);
        left_of_title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        ui_Style title_style = { .font_size = base_ui_theme->metrics.font_size, .fg_color = base_ui_theme->colors[Base_UI_Color_WINDOW_TITLE], .text_double_color = base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT] };
        ui_push_styled(ui, ui_Flag_DRAW_TEXT, &title_style, "%s###", title);
        ui_Box *right_of_title = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
        right_of_title->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        bool close_is_on_left = !!(BASE_OS & BASE_OS_ANY_APPLE);
        ui_Box *close_side = close_is_on_left ? left_of_title : right_of_title;
        close_side->flags |= ui_Flag_CHILD_AXIS_X;
        close_side->style.child_alignment[ui_X] = close_is_on_left ? ui_Align_START : ui_Align_END;
        close_side->style.child_alignment[ui_Y] = ui_Align_CENTER;
        ui_set_parent(ui, close_side);
        f32 close_glyph_size = base_ui_theme->metrics.window_close_glyph_size;
        f32 close_size = base_ui_theme->metrics.window_close_button_size;
        ui_Style close_style = {
            .child_alignment = { [ui_X] = ui_Align_CENTER, [ui_Y] = ui_Align_CENTER },
            .bg_color = base_ui_theme->colors[Base_UI_Color_CONTROL_PRESSED],
            .border_radius = 0.5f * close_size,
        };
        ui_Box *close_button = ui_push_styled(ui, ui_Flag_HOVERABLE | ui_Flag_CLICKABLE, &close_style, "##%s close", key);
        close_button->size[ui_X] = close_button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = close_size };
        bool close_is_under_mouse = !!(close_button->flags & (ui_Flag_HOVERED | ui_Flag_HELD_OVER));
        if (close_is_under_mouse) close_button->flags |= ui_Flag_DRAW_BACKGROUND;
        UI_PARENT(ui, close_button) base_ui_icon(ui, base_ui_icons.cross, 0, close_glyph_size, close_glyph_size, false)->style.fg_color = base_ui_theme->colors[Base_UI_Color_TEXT_SECONDARY];
        if (close_button->flags & ui_Flag_CLICKED) window->is_open = false;
        ui_set_parent(ui, frame);
        base_ui_separator_line(ui, base_ui_theme->colors[Base_UI_Color_WINDOW_TITLE_BAR_LINE]);
    }

    if (drag_handle->flags & ui_Flag_PRESSED_LEFT) {
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) window->grab_offset[axis] = ui_mouse_position(ui)[axis] - window->position[axis];
    }
    if (drag_handle->flags & ui_Flag_HELD_LEFT) {
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) window->position[axis] = ui_mouse_position(ui)[axis] - window->grab_offset[axis];
    }

    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
        f32 room = MAX(ui->window_size[axis] - frame->rectangle.size[axis], 0);
        window->position[axis] = CLAMP(window->position[axis], 0, room);
        frame->float_offset_from_parent_top_left[axis] = window->position[axis];
    }

    ui_Box *content = ui_push(ui, ui_Flag_CHILD_AXIS_Y, 0);
    if (is_resizable) content->size[ui_X] = content->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    ui_set_parent(ui, previous_parent);
    return content;
}

static ui_Box *base_ui_separator(ui_State *ui) {
    ui_Box *box = base_ui_separator_line(ui, base_ui_theme->colors[Base_UI_Color_SEPARATOR_DARK]);
    box->size[ui_X].value *= 2.f;
    box->user_data = (u64)Base_UI_Draw_SEPARATOR_ETCHED | ((u64)base_ui_theme->colors[Base_UI_Color_SEPARATOR_LIGHT] << 32);
    return box;
}

static ui_Box *base_ui_separator_line(ui_State *ui, u32 color) {
    ui_Box *box = ui_push(ui, ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, 0);
    box->size_starts_along_parent = true;
    box->style.bg_color = color;
    f32 scale_rounded = roundf(ui->scale);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = MAX(1.f, scale_rounded) / ui->scale };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    return box;
}

static void base_ui_create(ui_State *ui, Platform *platform) {
    ui_create(ui);
    ui->user_data = platform;
}

static const f32 base_ui__blur_radius_mixed_with_sharp_background_max = 2.5f;

static V4 base_ui__blurred_area(V4 rectangle, V4 clip, V2 window_size) {
    bool has_clip = memcmp(&clip, &(V4){0}, sizeof clip) != 0;
    if (!has_clip) clip = (V4){ .z = window_size.x, .w = window_size.y };
    return (V4){
        .x = MAX(MAX(rectangle.x - 1.f, clip.x), 0),
        .y = MAX(MAX(rectangle.y - 1.f, clip.y), 0),
        .z = MIN(MIN(rectangle.z + 1.f, clip.z), window_size.x),
        .w = MIN(MIN(rectangle.w + 1.f, clip.w), window_size.y),
    };
}

static u32 half_floats_packed(f32 low, f32 high) {
    f32 sources[] = { low, high };
    u32 packed_halves = 0;
    for (u32 index = 0; index < COUNT_OF(sources); index += 1) {
        enum {
            FLOAT_BITS_OF_SMALLEST_NORMAL_HALF = 0x38800000,
            FLOAT_BITS_OF_EXPONENT_DIFFERENCE = 0x38000000,
            FLOAT_BITS_OF_HALF_ROUNDING = 0x1000,
            FLOAT_MANTISSA_BITS_DROPPED = 13,
        };
        static const f32 half_float_max = 65504.f;
        assert(fabsf(sources[index]) <= half_float_max);
        u32 float_bits = 0;
        memcpy(&float_bits, &sources[index], sizeof float_bits);
        u32 magnitude = float_bits & 0x7fffffff;
        bool is_zero_as_half = magnitude < FLOAT_BITS_OF_SMALLEST_NORMAL_HALF;
        u32 sign = (float_bits >> 16) & 0x8000;
        u32 half = sign;
        if (!is_zero_as_half) half |= (magnitude - FLOAT_BITS_OF_EXPONENT_DIFFERENCE + FLOAT_BITS_OF_HALF_ROUNDING) >> FLOAT_MANTISSA_BITS_DROPPED;
        packed_halves |= half << (16 * index);
    }
    return packed_halves;
}

static struct {
    u64 box_key;
    u32 blur_count;
} base_ui__box_being_drawn;

static void base_ui__draw_material(Platform *platform, const Base_UI_Material_Draw *draw, f32 scale) {
    const Base_UI_Material *material = draw->material;

    bool background_is_visible = material->transparency > 0;
    bool blurs_background = background_is_visible && material->background_blur > 0;
    bool blur_is_shared = blurs_background && draw->blur_key != 0;
    f32 margin = ceilf((material->coloured_shadow > 0 ? 12.f : 3.f) * scale) + 1.f;
    V4 drawn = { .x = draw->rectangle.x - margin, .y = draw->rectangle.y - margin, .z = draw->rectangle.z + margin, .w = draw->rectangle.w + margin };
    V2 window_size = platform->frame.window_size;
    V4 seen = blurs_background ? base_ui__blurred_area(draw->rectangle, draw->clip.rectangle, window_size) : drawn;
    if (blur_is_shared) seen = draw->blur_area;
    seen = (V4){ .x = floorf(seen.x), .y = floorf(seen.y), .z = ceilf(seen.z), .w = ceilf(seen.w) };
    seen = (V4){ .x = MAX(seen.x, 0), .y = MAX(seen.y, 0), .z = MIN(seen.z, window_size.x), .w = MIN(seen.w, window_size.y) };
    bool reads_background = background_is_visible && seen.x < seen.z && seen.y < seen.w;
    bool mixes_sharp_background = !blurs_background;
    V4 dependent_bounds = {0};
    f32 dependent_reach = 0;
    u32 blur_level_count = 0;
    GPU_Texture_Id background = 0;
    GPU_Texture_Id background_blurred_odd = 0;
    GPU_Texture_Id background_blurred_even = 0;
    if (reads_background) {
        enum { BLUR_LEVEL_COUNT_MAX = 5, TEXTURE_SIZE_STEP = 64, BACKGROUND_SIZE_STEP = 256 };
        dependent_bounds = seen;
        V2 size = { .x = seen.z - seen.x, .y = seen.w - seen.y };
        V2 texture_area = size;
        if (blurs_background) {
            f32 blur_radius = scale * (blur_is_shared ? draw->blur_radius : material->background_blur);
            mixes_sharp_background = blur_radius < base_ui__blur_radius_mixed_with_sharp_background_max;
            static const f32 blur_radius_of_first_level = 2.4f;
            f32 blur_radius_of_last_level = blur_radius_of_first_level * (f32)(1u << (BLUR_LEVEL_COUNT_MAX - 1));
            blur_radius = CLAMP(blur_radius, blur_radius_of_first_level, blur_radius_of_last_level);
            blur_level_count = 1;
            while (blur_radius > blur_radius_of_first_level * (f32)(1u << (blur_level_count - 1)) && blur_level_count < BLUR_LEVEL_COUNT_MAX) blur_level_count += 1;
            f32 grid = (f32)(1u << blur_level_count);
            f32 blur_reach = ceilf(grid + 3.f * blur_radius);
            dependent_reach = MIN(blur_reach, 4.f * grid);
            dependent_bounds = (V4){
                .x = floorf((seen.x - dependent_reach) / grid) * grid,
                .y = floorf((seen.y - dependent_reach) / grid) * grid,
                .z = ceilf((seen.z + dependent_reach) / grid) * grid,
                .w = ceilf((seen.w + dependent_reach) / grid) * grid,
            };
            dependent_bounds = (V4){
                .x = MAX(dependent_bounds.x, 0),
                .y = MAX(dependent_bounds.y, 0),
                .z = MIN(dependent_bounds.z, window_size.x),
                .w = MIN(dependent_bounds.w, window_size.y),
            };
            texture_area = (V2){
                .x = MIN(size.x + 2.f * (dependent_reach + grid), window_size.x + grid),
                .y = MIN(size.y + 2.f * (dependent_reach + grid), window_size.y + grid),
            };
            size = (V2){ .x = dependent_bounds.z - dependent_bounds.x, .y = dependent_bounds.w - dependent_bounds.y };
        }

        bool draws_blur = blurs_background && !draw->blur_is_drawn;

        static struct {
            u64 frame_index;
            u64 texture_bytes;
            u32 texture_count;
            bool shared_blur_uses_scratch;
        } blurs_with_own_textures;
        bool uses_scratch = blur_is_shared && blurs_with_own_textures.shared_blur_uses_scratch;
        if (draws_blur) {
            enum { TEXTURES_WITH_OWN_BLUR_MAX = (1 << GPU_MAX_TEXTURES_EXPONENT) * 3 / 8, MEMORY_LIMIT_PARTS = 8 };
            bool frame_is_new = blurs_with_own_textures.frame_index != platform->gpu.frame_index;
            if (frame_is_new) {
                blurs_with_own_textures.frame_index = platform->gpu.frame_index;
                blurs_with_own_textures.texture_bytes = 0;
                blurs_with_own_textures.texture_count = 0;
            }
            uses_scratch = blurs_with_own_textures.texture_count + 2 > TEXTURES_WITH_OWN_BLUR_MAX;
            uses_scratch = uses_scratch || (blurs_with_own_textures.texture_bytes > platform->gpu.memory_limit_in_bytes / MEMORY_LIMIT_PARTS);
            if (blur_is_shared) blurs_with_own_textures.shared_blur_uses_scratch = uses_scratch;
        }
        u32 texture_level_count = blur_level_count;
        if (blurs_background && uses_scratch) {
            dependent_reach = 0;
            texture_level_count = BLUR_LEVEL_COUNT_MAX;
            f32 largest_grid = (f32)(1u << BLUR_LEVEL_COUNT_MAX);
            texture_area = (V2){ .x = window_size.x + largest_grid, .y = window_size.y + largest_grid };
        }
        bool copies_background = draws_blur || !blurs_background;
        if (copies_background) {
            static struct {
                u64 frame_index;
                u32 width;
                u32 height;
                u32 width_needed;
                u32 height_needed;
            } background_size;
            bool frame_is_new = background_size.frame_index != platform->gpu.frame_index;
            if (frame_is_new) {
                background_size.frame_index = platform->gpu.frame_index;
                background_size.width = background_size.width_needed;
                background_size.height = background_size.height_needed;
                background_size.width_needed = 0;
                background_size.height_needed = 0;
            }
            u32 width = ((u32)size.x + BACKGROUND_SIZE_STEP - 1) / BACKGROUND_SIZE_STEP * BACKGROUND_SIZE_STEP;
            background_size.width_needed = MAX(background_size.width_needed, width);
            u32 height = ((u32)size.y + BACKGROUND_SIZE_STEP - 1) / BACKGROUND_SIZE_STEP * BACKGROUND_SIZE_STEP;
            background_size.height_needed = MAX(background_size.height_needed, height);
            background_size.width = MAX(background_size.width, background_size.width_needed);
            background_size.height = MAX(background_size.height, background_size.height_needed);
            GPU_Texture description = {
                .key = 0x626173656d617400ull,
                .width = background_size.width,
                .height = background_size.height,
                .format = GPU_Texture_Format_RGBA8,
                .flags = GPU_Texture_Flag_RENDER_TARGET | GPU_Texture_Flag_COPY_REPLACES_ALL,
            };
            background = gpu_texture_id(platform, &description);
            gpu_copy(platform, platform->gpu_draw_target, background, dependent_bounds, (V2){0});
        }

        if (blurs_background) {
            f32 atlas_gap = 8.f;
            V2 level_sizes[BLUR_LEVEL_COUNT_MAX + 1] = { size };
            f32 level_offsets[BLUR_LEVEL_COUNT_MAX + 1] = {0};
            for (u32 level = 1; level <= blur_level_count; level += 1) {
                f32 divisor = (f32)(1u << level);
                level_sizes[level] = (V2){ .x = ceilf(size.x / divisor), .y = ceilf(size.y / divisor) };
                if (level > 2) level_offsets[level] = level_offsets[level - 2] + level_sizes[level - 2].x + atlas_gap;
            }
            f32 texture_widths[2] = {0};
            f32 texture_heights[2] = {0};
            for (u32 level = 1; level <= texture_level_count; level += 1) {
                f32 divisor = (f32)(1u << level);
                texture_widths[level % 2] += ceilf(texture_area.x / divisor) + atlas_gap;
                f32 level_height = ceilf(texture_area.y / divisor);
                texture_heights[level % 2] = MAX(texture_heights[level % 2], level_height);
            }

            struct { u64 owner_key; u32 blur_index; u32 is_odd; } key = { .owner_key = draw->blur_key };
            if (uses_scratch) {
                enum { SCRATCH_OF_SHARED_BLUR = 1, SCRATCH_OF_UNSHARED_BLUR };
                key.owner_key = 0;
                key.blur_index = blur_is_shared ? SCRATCH_OF_SHARED_BLUR : SCRATCH_OF_UNSHARED_BLUR;
            } else if (!blur_is_shared) {
                base_ui__box_being_drawn.blur_count += 1;
                key.owner_key = base_ui__box_being_drawn.box_key;
                key.blur_index = base_ui__box_being_drawn.blur_count;
            }
            GPU_Texture_Id blurred[2] = {0};
            for (u32 is_odd = 0; is_odd < COUNT_OF(blurred); is_odd += 1) if (texture_widths[is_odd] > 0) {
                key.is_odd = is_odd;
                GPU_Texture description = {
                    .key = ds_hash_fx_64(&key, sizeof key),
                    .width = ((u32)texture_widths[is_odd] + TEXTURE_SIZE_STEP - 1) / TEXTURE_SIZE_STEP * TEXTURE_SIZE_STEP,
                    .height = ((u32)texture_heights[is_odd] + TEXTURE_SIZE_STEP - 1) / TEXTURE_SIZE_STEP * TEXTURE_SIZE_STEP,
                    .format = GPU_Texture_Format_RGBA8,
                    .flags = GPU_Texture_Flag_RENDER_TARGET,
                };
                blurred[is_odd] = gpu_texture_id(platform, &description);
                bool counts_as_own = draws_blur && !uses_scratch;
                if (counts_as_own) {
                    blurs_with_own_textures.texture_bytes += (u64)description.width * description.height * gpu_texture_bytes_per_pixel[description.format];
                    blurs_with_own_textures.texture_count += 1;
                }
            }
            background_blurred_even = blurred[0];
            background_blurred_odd = blurred[1];

            typedef struct {
                V4 source_rectangle;
                V2 destination_offset;
                GPU_Texture_Id source;
                u32 padding;
            } Downsample_Arguments;

            META(shader_code
                V3 downsample_tap(GPU_Texture_Id source, V4 source_rectangle, V2 pixel) {
                    V2 inside = clamp(pixel, (V2)0.5, source_rectangle.zw - 0.5) + source_rectangle.xy;
                    return texture(source, inside / (V2)textureSize(source, 0)).rgb;
                }

                V4 downsample_fragment(GPU_Shader_Input gpu, Downsample_Arguments arguments) {
                    V2 destination = mix(gpu.rectangle.xy, gpu.rectangle.zw, gpu.uv) - arguments.destination_offset;
                    V2 pixel = 2.0 * destination;
                    V3 sum = 4.0 * downsample_tap(arguments.source, arguments.source_rectangle, pixel);
                    sum += downsample_tap(arguments.source, arguments.source_rectangle, pixel + (V2){ -1.0, -1.0 });
                    sum += downsample_tap(arguments.source, arguments.source_rectangle, pixel + (V2){ 1.0, -1.0 });
                    sum += downsample_tap(arguments.source, arguments.source_rectangle, pixel + (V2){ -1.0, 1.0 });
                    sum += downsample_tap(arguments.source, arguments.source_rectangle, pixel + (V2){ 1.0, 1.0 });
                    return (V4){ sum / 8.0, 1.0 };
                }
            )
            META(fragment_shader = downsample_fragment)
            extern const GPU_Shader shader_downsample;

            for (u32 level = 1; draws_blur && level <= blur_level_count; level += 1) {
                f32 window_pixels_per_pixel = (f32)(1u << level);
                V4 destination = { .x = level_offsets[level], .z = level_offsets[level] + level_sizes[level].x, .w = level_sizes[level].y };
                V2 source_size = level_sizes[level - 1];
                Downsample_Arguments downsample_arguments = {
                    .source_rectangle = { .x = level_offsets[level - 1], .z = source_size.x, .w = source_size.y },
                    .destination_offset = { .x = level_offsets[level] },
                    .source = level == 1 ? background : blurred[(level - 1) % 2],
                };
                GPU_Draw downsample = {
                    .target = blurred[level % 2],
                    .clip = destination,
                    .shader = &shader_downsample,
                    .rectangle = destination,
                    .dependent_bounds = {
                        .x = dependent_bounds.x,
                        .y = dependent_bounds.y,
                        .z = dependent_bounds.x + window_pixels_per_pixel * level_sizes[level].x,
                        .w = dependent_bounds.y + window_pixels_per_pixel * level_sizes[level].y,
                    },
                    .dependent_reach = uses_scratch ? 0 : 2.f * window_pixels_per_pixel,
                    .arguments = gpu_arguments(downsample_arguments),
                    .blend_mode = GPU_Blend_Mode_NONE,
                };
                gpu_draw(platform, &downsample);
            }
        }
    }

    V4 base_oklch = {0};
    colour_oklch_from_packed(draw->base_color, (f32 *)&base_oklch);
    u32 flags = draw->clip.rounded_square_corners << MATERIAL_CLIP_SQUARE_CORNERS_SHIFT;
    if (draw->is_pressed) flags |= Material_Flag_IS_PRESSED;
    if (draw->is_lit_from_left) flags |= Material_Flag_LIT_FROM_LEFT;
    if (material->border_is_horizontal_only) flags |= Material_Flag_BORDER_IS_HORIZONTAL_ONLY;
    if (material->border_sides_are_constant) flags |= Material_Flag_BORDER_SIDES_ARE_CONSTANT;
    if (base_ui_theme->is_dark) flags |= Material_Flag_THEME_IS_DARK;
    if (material->highlight_is_inset) flags |= Material_Flag_HIGHLIGHT_IS_INSET;
    f32 neutral_chroma_limit = 0.03f;
    bool base_is_neutral = base_oklch.y < neutral_chroma_limit;
    f32 dark_neutral_amount = base_ui_theme->is_dark && base_is_neutral && !draw->has_strong_style ? 1.f : 0;
    static const f32 dark_neutral_highlight_fade = 0.8f;
    f32 highlight_scale = 1.f - dark_neutral_amount * dark_neutral_highlight_fade;
    Material_Instance instance = {
        .rectangle = drawn,
        .corner_radii = { .x = draw->corner_radii[Corner_TOP_LEFT], .y = draw->corner_radii[Corner_TOP_RIGHT], .z = draw->corner_radii[Corner_BOTTOM_LEFT], .w = draw->corner_radii[Corner_BOTTOM_RIGHT] },
        .rounded_clip = draw->clip.rounded_rectangle,
        .rounded_clip_radius = draw->clip.rounded_radius,
        .margin = margin,
        .scale = scale,
        .base_color = draw->base_color,
        .border_top_color = draw->border_top_color,
        .border_bottom_color = draw->border_bottom_color,
        .glow_color = draw->glow_color,
        .flags = flags,
        .transparency_and_background_blur = half_floats_packed(material->transparency, material->background_blur),
        .highlight_and_highlight_at_middle = half_floats_packed(highlight_scale * material->highlight, highlight_scale * material->highlight_at_middle),
        .highlight_softness_and_highlight_height = half_floats_packed(material->highlight_softness, material->highlight_height),
        .glow_start_and_rim = half_floats_packed(material->glow_start, material->rim),
        .inner_shadow_and_inner_shadow_from_sides = half_floats_packed(material->inner_shadow, material->inner_shadow_from_sides),
        .inner_shadow_size_and_bottom_light = half_floats_packed(material->inner_shadow_size, material->bottom_light),
        .bottom_light_size_and_border = half_floats_packed(material->bottom_light_size, material->border * draw->border_strength),
        .border_width_and_border_side_blend = half_floats_packed(material->border_width, material->border_side_blend),
        .shadow_and_coloured_shadow = half_floats_packed(material->shadow, material->coloured_shadow),
        .bottom_point_height = half_floats_packed(draw->bottom_point_height, 0),
    };
    Material_Arguments arguments = {
        .background = mixes_sharp_background ? background : 0,
        .background_blurred_odd = background_blurred_odd,
        .background_blurred_even = background_blurred_even,
        .background_blur_level_count = (i32)blur_level_count,
        .background_area = dependent_bounds,
    };
    GPU_Draw gpu_draw_description = {
        .target = platform->gpu_draw_target,
        .clip = draw->clip.rectangle,
        .shader = draw->material_shader != 0 ? draw->material_shader : base_ui_theme->material_shader,
        .bounds = drawn,
        .dependent_bounds = dependent_bounds,
        .dependent_reach = dependent_reach,
        .arguments = gpu_arguments(arguments),
        .instances = { .data = &instance, .size = sizeof instance },
        .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
    };
    gpu_draw(platform, &gpu_draw_description);
}

static void base_ui__highlight_top_draw(Platform *platform, V4 rectangle, const f32 corner_radii[Corner_COUNT], Rectangle_Clip clip, u32 fill_color, u32 highlight_color, f32 scale) {
    Rectangle_Clip top_band_clip = clip;
    f32 line = roundf(MAX(1.f, scale));
    top_band_clip.rectangle.w = MIN(top_band_clip.rectangle.w, rectangle.y + line);
    f32 highlight_amount = (f32)(highlight_color & 0xff) / 255.f;
    u32 lit_inner_color = colour_mixed(fill_color, highlight_color | 0xff, 0.2f * highlight_amount);
    Rectangle_Draw highlight_inner = {
        .rectangle = rectangle,
        .clip = top_band_clip,
        .border_color = lit_inner_color,
        .border_width = line,
        .corner_radii = { corner_radii[Corner_TOP_LEFT], corner_radii[Corner_TOP_RIGHT], corner_radii[Corner_BOTTOM_LEFT], corner_radii[Corner_BOTTOM_RIGHT] },
    };
    base_gpu_draw_rectangle(platform, &highlight_inner);
    Rectangle_Draw highlight_outer = highlight_inner;
    u32 lit_outer_color = colour_mixed(fill_color, highlight_color | 0xff, 0.75f * highlight_amount);
    highlight_outer.border_color = lit_outer_color;
    f32 outer_line = roundf(MAX(1.f, 0.5f * scale));
    highlight_outer.border_width = outer_line;
    base_gpu_draw_rectangle(platform, &highlight_outer);
}

static u32 base_ui__emboss_color(u32 foreground_color, u32 emboss_color) {
    enum { LUMA_MIDDLE = 128 };
    bool foreground_is_light = colour_luma(foreground_color) >= LUMA_MIDDLE;
    bool emboss_is_light = colour_luma(emboss_color) >= LUMA_MIDDLE;
    bool emboss_blurs_foreground = (emboss_color & 0xff) != 0 && foreground_is_light == emboss_is_light;
    u32 color = emboss_color;
    if (emboss_blurs_foreground) color = foreground_is_light ? base_ui_theme->colors[Base_UI_Color_EMBOSS_SHADOW] : base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT];
    return color;
}

typedef struct {
    V4 blur_area;
    f32 blur_radius;
    u64 blur_key;
    u64 box_key;
    bool blur_is_drawn;
} Base_UI_Box_Blur;

static V4 base_ui__box_rectangle_in_pixels(const ui_Box *box, f32 scale) {
    return (V4){
        .x = roundf(scale * box->rectangle.position[ui_X]),
        .y = roundf(scale * box->rectangle.position[ui_Y]),
        .z = roundf(scale * (box->rectangle.position[ui_X] + box->rectangle.size[ui_X])),
        .w = roundf(scale * (box->rectangle.position[ui_Y] + box->rectangle.size[ui_Y])),
    };
}

static bool base_ui__box_is_drawn(const ui_Box *box) {
    bool is_clipped_away = box->clip_rectangle.size[ui_X] <= 0 || box->clip_rectangle.size[ui_Y] <= 0;
    bool draws_something = (box->flags & (UI_FLAG_ANY_VISIBLE | ui_Flag_FOCUSED)) || box->user_data != 0;
    return draws_something && !is_clipped_away;
}

static V4 base_ui__segment_side_before(const ui_Box *segment, V4 rectangle, f32 line, f32 inset) {
    V4 side = rectangle;
    if (ui__child_axis(segment->parent) == ui_Y) {
        side.x += inset;
        side.z -= inset;
        side.w = side.y + line;
    } else {
        side.y += inset;
        side.w -= inset;
        side.z = side.x + line;
    }
    return side;
}

static void base_ui__render_box_look(Platform *platform, ui_Box *box, Base_UI_Box_Blur blur, f32 scale) {
    base_ui__box_being_drawn.box_key = blur.box_key;
    base_ui__box_being_drawn.blur_count = 0;
    if (base_ui__box_is_drawn(box)) {
        f32 radius = box->style.border_radius * scale;
        f32 corner_radii[Corner_COUNT] = {0};
        for (Corner corner = 0; corner < Corner_COUNT; corner += 1) corner_radii[corner] = (box->style.square_corners & (ui_Corner_Flags)(1u << (u32)corner)) ? 0 : radius;

        // TODO(felix): Background blur.

        ui_Rectangle clip_rectangle = box->clip_rectangle;
        ui_Rectangle rounded = box->rounded_clip_rectangle;
        Rectangle_Clip clip = {
            .rectangle = {
                .x = roundf(scale * clip_rectangle.position[ui_X]),
                .y = roundf(scale * clip_rectangle.position[ui_Y]),
                .z = roundf(scale * (clip_rectangle.position[ui_X] + clip_rectangle.size[ui_X])),
                .w = roundf(scale * (clip_rectangle.position[ui_Y] + clip_rectangle.size[ui_Y])),
            },
            .rounded_rectangle = {
                .x = roundf(scale * rounded.position[ui_X]),
                .y = roundf(scale * rounded.position[ui_Y]),
                .z = roundf(scale * (rounded.position[ui_X] + rounded.size[ui_X])),
                .w = roundf(scale * (rounded.position[ui_Y] + rounded.size[ui_Y])),
            },
            .rounded_radius = box->rounded_clip_radius * scale,
            .rounded_square_corners = (u32)box->rounded_clip_square_corners,
        };
        V4 box_rectangle = base_ui__box_rectangle_in_pixels(box, scale);
        Base_UI_Draw draw = (Base_UI_Draw)(box->user_data & 0xff);
        // TODO(felix): Proper shadow.
        if (box->flags & ui_Flag_DRAW_SHADOW) {
            V2 offset = { .x = roundf(box->style.shadow_offset[ui_X] * scale), .y = roundf(box->style.shadow_offset[ui_Y] * scale) };
            u32 shadow_color = box->style.shadow_color;
            f32 spread = roundf(box->style.shadow_spread * scale);
            Rectangle_Draw shadow = {
                .rectangle = { .x = box_rectangle.x + offset.x - spread, .y = box_rectangle.y + offset.y - spread, .z = box_rectangle.z + offset.x + spread, .w = box_rectangle.w + offset.y + spread },
                .clip = clip,
                .background_colors = { shadow_color, shadow_color, shadow_color, shadow_color },
                .corner_radii = { corner_radii[Corner_TOP_LEFT] + spread, corner_radii[Corner_TOP_RIGHT] + spread, corner_radii[Corner_BOTTOM_LEFT] + spread, corner_radii[Corner_BOTTOM_RIGHT] + spread },
                .shadow_standard_deviation = 0.5f * box->style.shadow_blur_radius * scale,
            };
            base_gpu_draw_rectangle(platform, &shadow);
        }

        if (draw == Base_UI_Draw_CUSTOM) app_ui_box_draw(platform, box, box_rectangle, clip);

        bool is_disabled = !!(box->flags & ui_Flag_DISABLED_BUT_SWALLOWS_INPUT);
        u32 text_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED] : box->style.fg_color;
        bool draw_background = !!(box->flags & ui_Flag_DRAW_BACKGROUND);
        // TODO(felix): Draw focus as a soft blue glow outside the control that fades in, replacing the solid ring.
        bool draws_own_focus_ring =draw == Base_UI_Draw_SLIDER || draw == Base_UI_Draw_RADIO_BUTTON || draw == Base_UI_Draw_SWITCH;
        bool is_focused = !!(box->flags & ui_Flag_FOCUSED) && platform->frame.window_is_focused;
        bool shows_focus_ring = is_focused && !draws_own_focus_ring;
        bool draw_border = !!(box->flags & ui_Flag_DRAW_BORDER) || shows_focus_ring;

        if (draw == Base_UI_Draw_LIST_ROWS_STRIPED) {
            u32 row_count = (u32)((box->user_data >> 8) & 1);
            f32 stripe_top = box_rectangle.y;
            f32 stripe_height = roundf(base_ui_theme->metrics.list_stripe_height * scale);
            int row_number = 0;
            for (ui_Box *row = box->first_child; row != 0 && row_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
                row_number += 1;
                if (!(row->flags & ui_Flag_FLOATING)) {
                    row_count += 1;
                    stripe_top = roundf(scale * (row->rectangle.position[ui_Y] + row->rectangle.size[ui_Y]));
                    stripe_height = roundf(scale * row->rectangle.size[ui_Y]);
                }
            }
            assert(row_number < UI_MAX_BOX_SLOTS);
            enum { ROW_COUNT_MAX = 1 << 16 };
            u32 stripe_color = base_ui_theme->colors[Base_UI_Color_LIST_STRIPE];
            for (u32 row = row_count; row < ROW_COUNT_MAX && stripe_height > 0 && stripe_top < box_rectangle.w; row += 1) {
                if (row & 1) {
                    Rectangle_Draw stripe = {
                        .rectangle = { .x = box_rectangle.x, .y = stripe_top, .z = box_rectangle.z, .w = stripe_top + stripe_height },
                        .clip = clip,
                        .background_colors = { stripe_color, stripe_color, stripe_color, stripe_color },
                    };
                    base_gpu_draw_rectangle(platform, &stripe);
                }
                stripe_top += stripe_height;
            }
        }
        if (draw_background || draw_border) {
            u32 box_border_color = shows_focus_ring ? base_ui_theme->colors[Base_UI_Color_FOCUS_RING] : box->style.border_color;
            f32 box_border_width = (shows_focus_ring ? base_ui_theme->metrics.focus_ring_width : box->style.border_width) * scale;
            u32 background_color = draw_background ? box->style.bg_color : 0;
            Rectangle_Draw background = {
                .rectangle = box_rectangle,
                .clip = clip,
                .background_colors = { background_color, background_color, background_color, background_color },
                .border_color = box_border_color,
                .border_width = draw_border ? box_border_width : 0,
                .corner_radii = { corner_radii[Corner_TOP_LEFT], corner_radii[Corner_TOP_RIGHT], corner_radii[Corner_BOTTOM_LEFT], corner_radii[Corner_BOTTOM_RIGHT] },
            };

            // TODO(felix): Background blur.
            if (draw == Base_UI_Draw_SEGMENT) {
                bool is_in_column = ui__child_axis(box->parent) == ui_Y;
                if (box->previous_sibling != 0) background.corner_radii[Corner_TOP_LEFT] = background.corner_radii[is_in_column ? Corner_TOP_RIGHT : Corner_BOTTOM_LEFT] = 0;
                if (box->next_sibling != 0) background.corner_radii[Corner_BOTTOM_RIGHT] = background.corner_radii[is_in_column ? Corner_BOTTOM_LEFT : Corner_TOP_RIGHT] = 0;
            }

            bool background_is_visible = (background_color & 0xff) != 0;
            bool has_vertical_gradient = background_is_visible && (box->flags & ui_Flag_CLICKABLE) && draw != Base_UI_Draw_GRADIENT;
            bool is_pushed_in = draw == Base_UI_Draw_SEGMENT && ((box->user_data >> 8) & 1);
            bool has_textured_bezel = !!((box->user_data >> 63) & 1);
            bool has_textured_colors = (base_ui_theme->colors[Base_UI_Color_TEXTURED_TOP] & 0xff) != 0;
            bool draws_textured_colors = has_vertical_gradient && has_textured_bezel && has_textured_colors && !is_pushed_in && !is_disabled;
            bool draws_highlight_below = draws_textured_colors && (base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] & 0xff) != 0;
            if (draws_highlight_below) {
                f32 line = roundf(MAX(1.f, scale));
                Rectangle_Draw highlight = {
                    .rectangle = { .x = box_rectangle.x, .y = box_rectangle.y + line, .z = box_rectangle.z, .w = box_rectangle.w + line },
                    .clip = clip,
                    .background_colors = { base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW], base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW], base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW], base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] },
                    .corner_radii = { background.corner_radii[Corner_TOP_LEFT], background.corner_radii[Corner_TOP_RIGHT], background.corner_radii[Corner_BOTTOM_LEFT], background.corner_radii[Corner_BOTTOM_RIGHT] },
                };
                base_gpu_draw_rectangle(platform, &highlight);
            }
            if (has_vertical_gradient) {
                f32 gradient_lightness_change = has_textured_bezel ? 0.1f : 0.03f;
                if (is_pushed_in) gradient_lightness_change = has_textured_bezel ? -0.1f : -0.06f;
                V4 top_oklch = {0};
                colour_oklch_from_packed(background_color, (f32 *)&top_oklch);
                V4 bottom_oklch = top_oklch;
                top_oklch.x += gradient_lightness_change;
                bottom_oklch.x -= gradient_lightness_change;
                u32 top_color = colour_packed_from_oklch((f32 *)&top_oklch);
                u32 bottom_color = colour_packed_from_oklch((f32 *)&bottom_oklch);
                if (draws_textured_colors) {
                    f32 pressed_darkening = (box->flags & ui_Flag_HELD_OVER) ? 0.18f : 0;
                    top_color = colour_darkened(base_ui_theme->colors[Base_UI_Color_TEXTURED_TOP], pressed_darkening);
                    bottom_color = colour_darkened(base_ui_theme->colors[Base_UI_Color_TEXTURED_BOTTOM], pressed_darkening);
                }
                background.background_colors[Corner_TOP_LEFT] = top_color;
                background.background_colors[Corner_TOP_RIGHT] = top_color;
                background.background_colors[Corner_BOTTOM_LEFT] = bottom_color;
                background.background_colors[Corner_BOTTOM_RIGHT] = bottom_color;
            }

            if (draw == Base_UI_Draw_TAB_VIEW && box->first_child != 0) {
                ui_Rectangle tabs = box->first_child->rectangle;
                background.rectangle.y = roundf(scale * (tabs.position[ui_Y] + 0.5f * tabs.size[ui_Y]));
            }

            if (draw == Base_UI_Draw_GRADIENT) {
                u32 end_color = (u32)(box->user_data >> 32);
                bool is_vertical = (ui_Axis)((box->user_data >> 8) & 1) == ui_Y;
                background.background_colors[is_vertical ? Corner_BOTTOM_LEFT : Corner_TOP_RIGHT] = end_color;
                background.background_colors[Corner_BOTTOM_RIGHT] = end_color;
            }

            if (draw == Base_UI_Draw_SCROLL_FADE) {
                bool is_at_end = !!((box->user_data >> 8) & 1);
                ui_Box *scroll_box = box->parent->parent->first_child;
                f32 offset = scroll_box->scroll_offset[ui_X];
                f32 distance_hidden = is_at_end ? ui__scroll_offset_max(scroll_box, ui_X) - offset : offset;
                u32 top_color = box->style.bg_color;
                background.background_colors[Corner_TOP_LEFT] = background.background_colors[Corner_TOP_RIGHT] = top_color & 0xffffff00u;
                u32 bottom_color = (u32)(box->user_data >> 32);
                background.background_colors[Corner_BOTTOM_LEFT] = background.background_colors[Corner_BOTTOM_RIGHT] = bottom_color & 0xffffff00u;
                f32 strength = CLAMP(distance_hidden / box->rectangle.size[ui_X], 0, 1.f);
                background.background_colors[is_at_end ? Corner_TOP_RIGHT : Corner_TOP_LEFT] |= (u32)((f32)(top_color & 0xff) * strength);
                background.background_colors[is_at_end ? Corner_BOTTOM_RIGHT : Corner_BOTTOM_LEFT] |= (u32)((f32)(bottom_color & 0xff) * strength);
            }

            if (draw == Base_UI_Draw_SEPARATOR_ETCHED) {
                u32 light_color = (u32)(box->user_data >> 32);
                Rectangle_Draw light_line = background;
                for (Corner corner = 0; corner < Corner_COUNT; corner += 1) light_line.background_colors[corner] = light_color;

                bool is_horizontal = box_rectangle.z - box_rectangle.x >= box_rectangle.w - box_rectangle.y;
                if (is_horizontal) {
                    f32 middle = roundf(0.5f * (box_rectangle.y + box_rectangle.w));
                    background.rectangle.w = middle;
                    light_line.rectangle.y = middle;
                } else {
                    f32 middle = roundf(0.5f * (box_rectangle.x + box_rectangle.z));
                    background.rectangle.z = middle;
                    light_line.rectangle.x = middle;
                }
                base_gpu_draw_rectangle(platform, &light_line);
            }

            Base_UI_Material_Kind material_kind = base_ui__box_material_kind(box);
            bool draws_material = material_kind != Base_UI_Material_Kind_NONE;
            if (draws_material) {
                Base_UI_Material_Part material_part = (Base_UI_Material_Part)((box->user_data >> 48) & 0xff);
                bool is_held_scroll_thumb = material_part == Base_UI_Material_Part_SCROLL_THUMB && !!(box->flags & ui_Flag_HELD_LEFT);
                bool press_shows_selection = draw == Base_UI_Draw_SEGMENT || material_part == Base_UI_Material_Part_SELECTION;
                bool press_shows_nothing = draw == Base_UI_Draw_STEPPER || material_part == Base_UI_Material_Part_SCROLL_TROUGH;
                bool is_held_over = !!(box->flags & ui_Flag_HELD_OVER) && !press_shows_nothing && !press_shows_selection;
                bool is_pressed = is_held_over || is_held_scroll_thumb;
                bool turns_strong = material_part == Base_UI_Material_Part_PLAIN && is_pressed && base_ui_theme->controls.plain_turns_strong_when_pressed;
                const u32 *material_colors = base_ui_theme->material_colors[material_kind];
                u32 base_color = material_colors[Base_UI_Material_Color_BASE];
                if (turns_strong) base_color = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG][Base_UI_Material_Color_BASE];
                const Base_UI_Material *control_plain_material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN];
                const Base_UI_Material *material = &base_ui_theme->materials[material_kind];
                u32 border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP];
                u32 border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM];
                u32 glow_color = material_colors[Base_UI_Material_Color_GLOW];
                if (material_part == Base_UI_Material_Part_STRONG_PULSING && !is_pressed) {
                    f32 pulse = animate_pulse(base_ui__default_button_pulse_phase) * base_ui_theme->controls.default_button_pulse;
                    if (base_ui_theme->controls.default_button_pulse > 0) base_platform_request_frame_at(platform, platform->frame.timestamp_at_frame_start);
                    base_color = colour_mixed(base_color, 0xffffffff, base_ui__default_button_pulse_lightening * pulse);
                }
                bool uses_box_colors = material_part == Base_UI_Material_Part_BOX_COLOR;
                if (uses_box_colors) {
                    base_color = box->style.bg_color;
                    border_top_color = border_bottom_color = box->style.border_color;
                    V4 box_oklch = {0};
                    colour_oklch_from_packed(base_color, (f32 *)&box_oklch);
                    V4 strong_oklch = {0};
                    colour_oklch_from_packed(material_colors[Base_UI_Material_Color_BASE], (f32 *)&strong_oklch);
                    V4 glow_oklch = {0};
                    colour_oklch_from_packed(material_colors[Base_UI_Material_Color_GLOW], (f32 *)&glow_oklch);
                    f32 box_chroma_fraction = strong_oklch.y > 0 ? MIN(box_oklch.y / strong_oklch.y, 1.f) : 0;
                    glow_oklch.y *= box_chroma_fraction;
                    glow_oklch.z = box_oklch.z;
                    glow_color = colour_packed_from_oklch((f32 *)&glow_oklch);
                }
                bool is_red = material_part == Base_UI_Material_Part_DESTROYS;
                if (is_red) {
                    base_color = base_ui_theme->colors[Base_UI_Color_BUTTON_DESTROYS];
                    V4 red_oklch = {0};
                    colour_oklch_from_packed(base_color, (f32 *)&red_oklch);
                    u32 *tinted_colors[] = { &border_top_color, &border_bottom_color, &glow_color };
                    for (u32 i = 0; i < COUNT_OF(tinted_colors); i += 1) {
                        V4 oklch = {0};
                        colour_oklch_from_packed(*tinted_colors[i], (f32 *)&oklch);
                        oklch.z = red_oklch.z;
                        *tinted_colors[i] = colour_packed_from_oklch((f32 *)&oklch);
                    }
                }
                if (material_part == Base_UI_Material_Part_MENU) {
                    base_color = box->style.bg_color;
                    border_top_color = border_bottom_color = box->style.border_color;
                }

                f32 width = box_rectangle.z - box_rectangle.x;
                f32 height = box_rectangle.w - box_rectangle.y;
                f32 half_short_side = 0.5f * MIN(width, height);
                f32 material_radius = control_plain_material->corner_radius > 0 ? MIN(control_plain_material->corner_radius * scale, half_short_side) : half_short_side;
                bool has_textured_popup_radius = draw == Base_UI_Draw_POPUP_BUTTON && control_plain_material->corner_radius <= 0 && has_textured_colors;
                if (has_textured_popup_radius) material_radius = 4.f * scale;
                bool is_pull_down_shape = draw == Base_UI_Draw_POPUP_BUTTON && ((box->user_data >> 8) & 1);
                bool has_strong_style = material_part == Base_UI_Material_Part_STRONG || material_part == Base_UI_Material_Part_STRONG_PULSING || material_part == Base_UI_Material_Part_SELECTION || is_red;
                bool is_strong_without_selection = has_strong_style && material_part != Base_UI_Material_Part_SELECTION;
                bool is_pushed_in_part = material_part == Base_UI_Material_Part_INSET || material_part == Base_UI_Material_Part_INSET_TEXTURED;
                bool part_has_material_radius = material_part == Base_UI_Material_Part_PLAIN || is_pushed_in_part || is_strong_without_selection;
                bool follows_material_radius = !is_pull_down_shape && part_has_material_radius;
                bool is_vertical_thumb = material_part == Base_UI_Material_Part_SCROLL_THUMB && height > width;
                Base_UI_Material_Draw material_draw = {
                    .rectangle = background.rectangle,
                    .clip = clip,
                    .base_color = base_color,
                    .border_top_color = border_top_color,
                    .border_bottom_color = border_bottom_color,
                    .glow_color = glow_color,
                    .border_strength = draw_border ? 1.f : 0,
                    .is_pressed = is_pressed,
                    .is_lit_from_left = is_vertical_thumb || !!((box->user_data >> 56) & 1),
                    .has_strong_style = has_strong_style || uses_box_colors,
                    .material = material,
                    .blur_area = blur.blur_area,
                    .blur_radius = blur.blur_radius,
                    .blur_key = blur.blur_key,
                    .blur_is_drawn = blur.blur_is_drawn,
                };
                for (Corner corner = 0; corner < Corner_COUNT; corner += 1) {
                    f32 box_corner_radius = background.corner_radii[corner];
                    material_draw.corner_radii[corner] = follows_material_radius && box_corner_radius > 0 ? MAX(box_corner_radius, material_radius) : box_corner_radius;
                }
                u32 material_highlight_top_color = base_ui_theme->colors[Base_UI_Color_MATERIAL_HIGHLIGHT_TOP];
                bool part_fills_frame = material_part == Base_UI_Material_Part_PLAIN || material_part == Base_UI_Material_Part_INSET;
                bool is_lit_inside_frame = (material_highlight_top_color & 0xff) != 0 && draw == Base_UI_Draw_SEGMENT && part_fills_frame;
                bool keeps_frame = is_lit_inside_frame && material_part == Base_UI_Material_Part_INSET;
                if (keeps_frame) material_draw.border_strength = 0;
                base_ui__draw_material(platform, &material_draw, scale);
                f32 frame_line = roundf(MAX(material->border_width * scale, 1.f));
                if (keeps_frame) {
                    Rectangle_Clip frame_clip = clip;
                    bool is_in_column = ui__child_axis(box->parent) == ui_Y;
                    f32 line_before = box->previous_sibling != 0 ? frame_line : 0;
                    f32 line_after = box->next_sibling != 0 ? frame_line : 0;
                    if (is_in_column) {
                        frame_clip.rectangle.y = MAX(frame_clip.rectangle.y, box_rectangle.y + line_before);
                        frame_clip.rectangle.w = MIN(frame_clip.rectangle.w, box_rectangle.w - line_after);
                    } else {
                        frame_clip.rectangle.x = MAX(frame_clip.rectangle.x, box_rectangle.x + line_before);
                        frame_clip.rectangle.z = MIN(frame_clip.rectangle.z, box_rectangle.z - line_after);
                    }
                    const u32 *frame_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
                    Rectangle_Draw frame = {
                        .rectangle = material_draw.rectangle,
                        .clip = frame_clip,
                        .border_color = frame_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                        .border_width = frame_line,
                        .corner_radii = { material_draw.corner_radii[Corner_TOP_LEFT], material_draw.corner_radii[Corner_TOP_RIGHT], material_draw.corner_radii[Corner_BOTTOM_LEFT], material_draw.corner_radii[Corner_BOTTOM_RIGHT] },
                    };
                    base_gpu_draw_rectangle(platform, &frame);
                    frame.clip.rectangle.w = MIN(frame.clip.rectangle.w, material_draw.rectangle.y + frame_line);
                    frame.border_color = frame_colors[Base_UI_Material_Color_BORDER_TOP];
                    base_gpu_draw_rectangle(platform, &frame);
                }
                if (is_lit_inside_frame) {
                    V4 inside_frame = material_draw.rectangle;
                    inside_frame.y += frame_line;
                    base_ui__highlight_top_draw(platform, inside_frame, material_draw.corner_radii, clip, base_color, material_highlight_top_color, scale);
                }
                if (shows_focus_ring) {
                    Rectangle_Draw ring = background;
                    for (Corner corner = 0; corner < Corner_COUNT; corner += 1) {
                        ring.background_colors[corner] = 0;
                        ring.corner_radii[corner] = material_draw.corner_radii[corner];
                    }
                    base_gpu_draw_rectangle(platform, &ring);
                    base_ui__focus_outline = ring;
                }
            } else {
                base_gpu_draw_rectangle(platform, &background);
                if (shows_focus_ring) base_ui__focus_outline = background;
            }

            u32 highlight_top_color = base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_TOP];
            bool draws_highlight_top = draws_textured_colors && (highlight_top_color & 0xff) != 0;
            if (draws_highlight_top) base_ui__highlight_top_draw(platform, box_rectangle, background.corner_radii, clip, background.background_colors[Corner_TOP_LEFT], highlight_top_color, scale);

            ui_Box *previous = box->previous_sibling;
            bool previous_is_segment = draw == Base_UI_Draw_SEGMENT && previous != 0 && (Base_UI_Draw)(previous->user_data & 0xff) == Base_UI_Draw_SEGMENT;
            bool previous_is_focused = previous_is_segment && !!(previous->flags & ui_Flag_FOCUSED) && platform->frame.window_is_focused;
            u32 previous_border_color = previous_is_focused ? base_ui_theme->colors[Base_UI_Color_FOCUS_RING] : (previous_is_segment ? previous->style.border_color : 0);
            V4 previous_border_oklch = {0};
            colour_oklch_from_packed(previous_border_color, (f32 *)&previous_border_oklch);
            V4 box_border_oklch = {0};
            colour_oklch_from_packed(box_border_color, (f32 *)&box_border_oklch);
            bool previous_border_is_darker = previous_is_segment && previous_border_oklch.x < box_border_oklch.x;
            bool darker_border_wins = previous_border_is_darker && !shows_focus_ring && !is_pushed_in;
            bool previous_owns_shared_border = previous_is_focused || darker_border_wins;
            Base_UI_Material_Part previous_part = previous != 0 ? (Base_UI_Material_Part)((previous->user_data >> 48) & 0xff) : Base_UI_Material_Part_NONE;
            bool previous_part_is_inset = previous_part == Base_UI_Material_Part_INSET || previous_part == Base_UI_Material_Part_INSET_TEXTURED;
            bool previous_is_pushed_in = draw == Base_UI_Draw_SEGMENT && previous != 0 && (Base_UI_Draw)(previous->user_data & 0xff) == Base_UI_Draw_SEGMENT && previous_part_is_inset;
            bool previous_keeps_frame = previous_is_pushed_in && previous_part == Base_UI_Material_Part_INSET && (base_ui_theme->colors[Base_UI_Color_MATERIAL_HIGHLIGHT_TOP] & 0xff) != 0;
            bool is_textured_divider = draws_textured_colors && base_ui_theme->controls.textured_divider_inset > 0;
            if (previous_keeps_frame) {
                f32 line = roundf(MAX(base_ui_theme->materials[Base_UI_Material_Kind_INSET].border_width * scale, 1.f));
                u32 previous_body_color = base_ui_theme->material_colors[Base_UI_Material_Kind_INSET][Base_UI_Material_Color_BASE];
                Rectangle_Draw covered_side = {
                    .rectangle = base_ui__segment_side_before(box, box_rectangle, line, line),
                    .clip = clip,
                    .background_colors = { previous_body_color, previous_body_color, previous_body_color, previous_body_color },
                };
                base_gpu_draw_rectangle(platform, &covered_side);
            } else if (previous_is_pushed_in) {
                Base_UI_Material_Kind previous_kind = previous_part == Base_UI_Material_Part_INSET ? Base_UI_Material_Kind_INSET : Base_UI_Material_Kind_INSET_TEXTURED;
                const u32 *previous_material_colors = base_ui_theme->material_colors[previous_kind];
                const Base_UI_Material *previous_material = &base_ui_theme->materials[previous_kind];
                f32 line = roundf(MAX(previous_material->border_width * scale, 1.f));
                Rectangle_Draw shared_border = {
                    .rectangle = base_ui__segment_side_before(box, box_rectangle, line, 0),
                    .clip = clip,
                    .background_colors = { previous_material_colors[Base_UI_Material_Color_BORDER_TOP], previous_material_colors[Base_UI_Material_Color_BORDER_TOP], previous_material_colors[Base_UI_Material_Color_BORDER_BOTTOM], previous_material_colors[Base_UI_Material_Color_BORDER_BOTTOM] },
                };
                base_gpu_draw_rectangle(platform, &shared_border);
            } else if (previous_is_segment && is_textured_divider) {
                f32 inset = roundf(base_ui_theme->controls.textured_divider_inset * scale);
                f32 line = roundf(MAX(1.f, scale));
                Rectangle_Draw covered_border = {
                    .rectangle = base_ui__segment_side_before(box, box_rectangle, line, line),
                    .clip = clip,
                    .background_colors = { background.background_colors[Corner_TOP_LEFT], background.background_colors[Corner_TOP_LEFT], background.background_colors[Corner_BOTTOM_LEFT], background.background_colors[Corner_BOTTOM_LEFT] },
                };
                base_gpu_draw_rectangle(platform, &covered_border);
                u32 divider_color = base_ui_theme->colors[Base_UI_Color_SEGMENT_DIVIDER];
                Rectangle_Draw divider = {
                    .rectangle = base_ui__segment_side_before(box, box_rectangle, line, inset),
                    .clip = clip,
                    .background_colors = { divider_color, divider_color, divider_color, divider_color },
                };
                base_gpu_draw_rectangle(platform, &divider);
            } else if (previous_owns_shared_border) {
                u32 shared_border_color = previous_border_color;
                f32 shared_border_width = roundf(previous->style.border_width * scale);
                Rectangle_Draw shared_border = {
                    .rectangle = base_ui__segment_side_before(box, box_rectangle, shared_border_width, 0),
                    .clip = clip,
                    .background_colors = { shared_border_color, shared_border_color, shared_border_color, shared_border_color },
                };
                base_gpu_draw_rectangle(platform, &shared_border);
            }
        }

        if (draw == Base_UI_Draw_ICON) {
            Icon_Id icon = (Icon_Id)((box->user_data >> 8) & 0xffff);
            f32 turns = (f32)((box->user_data >> 32) & 0xffff) / 65536.f;
            bool embossed = !!((box->user_data >> 24) & 1);
            V4 inside = {
                .x = box_rectangle.x + roundf(box->style.padding[ui_Side_LEFT] * scale),
                .y = box_rectangle.y + roundf(box->style.padding[ui_Side_TOP] * scale),
                .z = box_rectangle.z - roundf(box->style.padding[ui_Side_RIGHT] * scale),
                .w = box_rectangle.w - roundf(box->style.padding[ui_Side_BOTTOM] * scale),
            };
            if (embossed) {
                f32 emboss_offset = roundf(MAX(1.f, scale));
                base_gpu_draw_icon(platform, icon, turns, (V4){
                    .x = inside.x,
                    .y = inside.y + emboss_offset,
                    .z = inside.z,
                    .w = inside.w + emboss_offset,
                }, base_ui__emboss_color(text_color, base_ui_theme->colors[Base_UI_Color_EMBOSS_HIGHLIGHT]), clip, 0);
            }
            base_gpu_draw_icon(platform, icon, turns, inside, text_color, clip, 0);
        }

        if (draw == Base_UI_Draw_LINES_BETWEEN_ROWS) {
            ui_Box *row_above = 0;
            u32 child_number = 0;
            for (ui_Box *row = box->first_child; row != 0 && child_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
                child_number += 1;
                bool is_visible = ui_is_shown(row) && row->rectangle.size[ui_Y] > 0;
                if (is_visible && row_above != 0) {
                    enum { LINE_ALPHA = 48 };
                    u32 color = (base_ui_theme->colors[Base_UI_Color_TEXT] & 0xffffff00) | (u32)LINE_ALPHA;
                    f32 bottom_above = row_above->rectangle.position[ui_Y] + row_above->rectangle.size[ui_Y];
                    f32 top = roundf(0.5f * (bottom_above + row->rectangle.position[ui_Y]) * scale);
                    f32 line_width = roundf(scale);
                    Rectangle_Draw line = {
                        .rectangle = { .x = box_rectangle.x, .y = top, .z = box_rectangle.z, .w = top + MAX(1.f, line_width) },
                        .clip = clip,
                        .background_colors = { color, color, color, color },
                    };
                    base_gpu_draw_rectangle(platform, &line);
                }
                if (is_visible) row_above = row;
            }
        }

        if (draw == Base_UI_Draw_TEXTURE) {
            Rectangle_Draw textured = { .rectangle = box_rectangle, .clip = clip, .texture = (GPU_Texture_Id)(box->user_data >> 8) };
            base_gpu_draw_rectangle(platform, &textured);
        }

        if (draw == Base_UI_Draw_PROGRESS_BAR) {
            bool is_indeterminate = !!((box->user_data >> 8) & 1);
            bool is_vertical = ui__child_axis(box) == ui_Y;
            f32 fraction = (f32)((box->user_data >> 16) & 0xffff) / 65535.f;
            f32 bar_radius = roundf(base_ui_theme->metrics.progress_bar_radius * scale);
            f32 scale_rounded = roundf(scale);
            f32 border = MAX(1.f, scale_rounded);
            Rectangle_Draw track = {
                .rectangle = box_rectangle,
                .clip = clip,
                .background_colors = { base_ui_theme->colors[Base_UI_Color_PROGRESS_TRACK_TOP], base_ui_theme->colors[Base_UI_Color_PROGRESS_TRACK_TOP], base_ui_theme->colors[Base_UI_Color_PROGRESS_TRACK_BOTTOM], base_ui_theme->colors[Base_UI_Color_PROGRESS_TRACK_BOTTOM] },
                .border_color = base_ui_theme->colors[Base_UI_Color_PROGRESS_TRACK_BORDER],
                .border_width = border,
                .corner_radii = { bar_radius, bar_radius, bar_radius, bar_radius },
            };
            base_gpu_draw_rectangle(platform, &track);

            V4 inside = { .x = box_rectangle.x + border, .y = box_rectangle.y + border, .z = box_rectangle.z - border, .w = box_rectangle.w - border };
            f32 inside_radius = MAX(bar_radius - border, 0);
            if (is_indeterminate) {
                typedef struct {
                    V4 light_color;
                    V4 dark_color;
                    V2 size;
                    f32 phase;
                    f32 radius;
                } Stripe_Arguments;

                META(shader_code
                    V4 stripe_fragment(GPU_Shader_Input gpu, Stripe_Arguments arguments) {
                        V2 pixel = gpu.uv * arguments.size;
                        V2 nearest_inside = clamp(pixel, (V2)arguments.radius, arguments.size - (V2)arguments.radius);
                        f32 coverage = clamp(0.5 - (length(pixel - nearest_inside) - arguments.radius), 0.0, 1.0);
                        f32 period = 1.6 * min(arguments.size.x, arguments.size.y);
                        f32 phase = fract((pixel.x + pixel.y) / period - arguments.phase);
                        f32 edge = 1.0 / period;
                        f32 darkness = smoothstep(0.0, edge, phase) * (1.0 - smoothstep(0.5, 0.5 + edge, phase));
                        V4 color = mix(arguments.light_color, arguments.dark_color, darkness);
                        f32 shade = 1.0 - 0.15 * gpu.uv.y;
                        return (V4){ color.rgb * shade, 1.0 } * coverage;
                    }
                )
                META(fragment_shader = stripe_fragment)
                extern const GPU_Shader shader_stripe;

                f32 stripe_phase = (f32)((f64)(u32)(box->user_data >> 32) / 4294967296.0);
                Stripe_Arguments stripe_arguments = {
                    .size = { .x = inside.z - inside.x, .y = inside.w - inside.y },
                    .phase = is_vertical ? 1.f - stripe_phase : stripe_phase,
                    .radius = inside_radius,
                };
                colour_float_from_packed(base_ui_theme->colors[Base_UI_Color_PROGRESS_STRIPE_LIGHT], (f32 *)&stripe_arguments.light_color);
                colour_float_from_packed(base_ui_theme->colors[Base_UI_Color_PROGRESS_STRIPE_DARK], (f32 *)&stripe_arguments.dark_color);
                GPU_Draw stripes = {
                    .target = platform->gpu_draw_target,
                    .clip = clip.rectangle,
                    .shader = &shader_stripe,
                    .rectangle = inside,
                    .arguments = gpu_arguments(stripe_arguments),
                    .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
                };
                gpu_draw(platform, &stripes);
            }
            bool draws_fill = !is_indeterminate && fraction > 0;
            if (draws_fill) {
                V4 filled = inside;
                if (is_vertical) filled.y = inside.w - roundf(fraction * (inside.w - inside.y));
                else filled.z = inside.x + roundf(fraction * (inside.z - inside.x));
                const Base_UI_Material *material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_STRONG];
                const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG];
                Base_UI_Material_Draw fill = {
                    .rectangle = filled,
                    .clip = clip,
                    .corner_radii = { inside_radius, inside_radius, inside_radius, inside_radius },
                    .base_color = material_colors[Base_UI_Material_Color_BASE],
                    .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                    .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                    .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                    .has_strong_style = true,
                    .material = material,
                };
                base_ui__draw_material(platform, &fill, scale);
            }
        }

        if (draw == Base_UI_Draw_POPUP_BUTTON) {
            bool is_pull_down_button = !!((box->user_data >> 8) & 1);
            bool arrows_have_strong_background = base_ui_theme->controls.popup_arrows_have_strong_background && ((box->user_data >> 48) & 0xff) != 0 && !is_disabled && !is_pull_down_button && (box->flags & ui_Flag_DRAW_BACKGROUND);
            if (arrows_have_strong_background) {
                f32 strong_background_width = roundf(base_ui_theme->metrics.popup_arrows_strong_background_width * scale);
                Rectangle_Clip strong_background_clip = clip;
                strong_background_clip.rectangle.x = MAX(strong_background_clip.rectangle.x, box_rectangle.z - strong_background_width);
                f32 border_radius_rounded = roundf(box->style.border_radius * scale);
                Base_UI_Material strong_background_material = base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_STRONG];
                const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG];
                strong_background_material.shadow = 0;
                strong_background_material.coloured_shadow = 0;
                f32 strong_background_radius = MAX(border_radius_rounded, 4.f * scale);
                Base_UI_Material_Draw strong_background = {
                    .rectangle = box_rectangle,
                    .clip = strong_background_clip,
                    .corner_radii = { strong_background_radius, strong_background_radius, strong_background_radius, strong_background_radius },
                    .base_color = material_colors[Base_UI_Material_Color_BASE],
                    .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                    .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                    .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                    .border_strength = 1.f,
                    .is_pressed = !!(box->flags & ui_Flag_HELD_OVER),
                    .has_strong_style = true,
                    .material = &strong_background_material,
                };
                base_ui__draw_material(platform, &strong_background, scale);
                text_color = base_ui_theme->colors[Base_UI_Color_TEXT_STRONG];
            }
            f32 arrow_area_width = MIN(box->style.padding[ui_Side_RIGHT], base_ui_theme->metrics.popup_arrow_area_width) * scale;
            bool is_pull_down = !!((box->user_data >> 8) & 1);
            f32 width = roundf((is_pull_down ? base_ui_theme->metrics.pull_down_arrow_width : base_ui_theme->metrics.popup_arrow_width) * scale);
            f32 left = roundf(box_rectangle.z - 0.5f * (arrow_area_width + width));
            bool arrows_at_left = !!((box->user_data >> 9) & 1);
            if (arrows_at_left) left = box_rectangle.x + roundf(base_ui_theme->metrics.popup_arrow_inset_when_left * scale);

            f32 arrow_height = roundf((is_pull_down ? base_ui_theme->metrics.pull_down_arrow_height : base_ui_theme->metrics.popup_arrow_height) * scale);
            f32 gap = roundf(base_ui_theme->metrics.popup_arrow_gap * scale);
            f32 height = is_pull_down ? arrow_height : 2.f * arrow_height + gap;
            f32 top = roundf(0.5f * (box_rectangle.y + box_rectangle.w - height));
            if (!is_pull_down) base_gpu_draw_icon(platform, base_ui_icons.triangle, 0, (V4){
                .x = left,
                .y = top,
                .z = left + width,
                .w = top + arrow_height,
            }, text_color, clip, 0);

            f32 down_top = top + height - arrow_height;
            base_gpu_draw_icon(platform, base_ui_icons.triangle, 0.5f, (V4){
                .x = left,
                .y = down_top,
                .z = left + width,
                .w = down_top + arrow_height,
            }, text_color, clip, 0);
        }

        if (draw == Base_UI_Draw_STEPPER) {
            bool is_for_finger = !!((box->user_data >> 12) & 1);
            f32 middle = roundf(0.5f * (box_rectangle.y + box_rectangle.w));
            V4 up_rectangle = box_rectangle;
            V4 down_rectangle = box_rectangle;
            if (is_for_finger) {
                f32 side_width = roundf(box->style.padding[ui_Side_LEFT] * scale);
                down_rectangle.z = box_rectangle.x + side_width;
                up_rectangle.x = box_rectangle.z - side_width;
            } else {
                up_rectangle.w = middle;
                down_rectangle.y = middle;
            }
            struct { V4 rectangle; bool is_pressed; bool is_off; } sides[] = {
                { .rectangle = up_rectangle, .is_pressed = !!((box->user_data >> 8) & 1), .is_off = !!((box->user_data >> 10) & 1) },
                { .rectangle = down_rectangle, .is_pressed = !!((box->user_data >> 9) & 1), .is_off = !!((box->user_data >> 11) & 1) },
            };
            for (u32 i = 0; i < COUNT_OF(sides); i += 1) {
                if (sides[i].is_pressed) {
                    V4 side_rectangle = sides[i].rectangle;
                    Rectangle_Clip side_clip = clip;
                    side_clip.rectangle.x = MAX(side_clip.rectangle.x, side_rectangle.x);
                    side_clip.rectangle.y = MAX(side_clip.rectangle.y, side_rectangle.y);
                    side_clip.rectangle.z = MIN(side_clip.rectangle.z, side_rectangle.z);
                    side_clip.rectangle.w = MIN(side_clip.rectangle.w, side_rectangle.w);
                    const Base_UI_Material *material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN];
                    f32 border_radius_rounded = roundf(box->style.border_radius * scale);
                    f32 side_radius = MAX(border_radius_rounded, material->corner_radius > 0 ? material->corner_radius * scale : 0.5f * MIN(box_rectangle.z - box_rectangle.x, box_rectangle.w - box_rectangle.y));
                    const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
                    Base_UI_Material_Draw pressed_side = {
                        .rectangle = box_rectangle,
                        .clip = side_clip,
                        .corner_radii = { side_radius, side_radius, side_radius, side_radius },
                        .base_color = material_colors[Base_UI_Material_Color_BASE],
                        .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                        .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                        .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                        .border_strength = 1.f,
                        .is_pressed = true,
                        .material = material,
                    };
                    base_ui__draw_material(platform, &pressed_side, scale);
                }
            }
            u32 divider_color = box->style.border_color;
            f32 line = roundf(MAX(1.f, scale));
            V4 divider_rectangles[] = {
                { .x = box_rectangle.x, .y = middle, .z = box_rectangle.z, .w = middle + line },
                { .x = up_rectangle.x, .y = box_rectangle.y, .z = up_rectangle.x + line, .w = box_rectangle.w },
                { .x = down_rectangle.z - line, .y = box_rectangle.y, .z = down_rectangle.z, .w = box_rectangle.w },
            };
            u32 divider_start = is_for_finger ? 1 : 0;
            u32 divider_end = is_for_finger ? 3 : 1;
            for (u32 i = divider_start; i < divider_end; i += 1) {
                Rectangle_Draw divider = {
                    .rectangle = divider_rectangles[i],
                    .clip = clip,
                    .background_colors = { divider_color, divider_color, divider_color, divider_color },
                };
                base_gpu_draw_rectangle(platform, &divider);
            }
            for (u32 i = 0; i < COUNT_OF(sides); i += 1) {
                Icon_Id icon = base_ui_icons.triangle;
                f32 width = roundf(base_ui_theme->metrics.stepper_arrow_width * scale);
                f32 height = roundf(base_ui_theme->metrics.stepper_arrow_height * scale);
                bool is_up = i == 0;
                f32 turns = is_up ? 0 : 0.5f;
                if (is_for_finger) {
                    icon = is_up ? base_ui_icons.plus : base_ui_icons.minus;
                    static const f32 finger_icon_size = 13.f;
                    width = roundf(finger_icon_size * scale);
                    V2 icon_size = base_icon_size(icon);
                    height = roundf(width * icon_size.y / icon_size.x);
                    turns = 0;
                }
                V4 side_rectangle = sides[i].rectangle;
                f32 left = roundf(0.5f * (side_rectangle.x + side_rectangle.z - width));
                f32 top = roundf(0.5f * (side_rectangle.y + side_rectangle.w - height));
                u32 icon_color = sides[i].is_off ? base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED] : text_color;
                base_gpu_draw_icon(platform, icon, turns, (V4){ .x = left, .y = top, .z = left + width, .w = top + height }, icon_color, clip, 0);
            }
        }

        if (draw == Base_UI_Draw_SLIDER) {
            bool is_vertical = ui__child_axis(box) == ui_Y;
            f32 track_height = roundf(base_ui_theme->metrics.slider_track_height * scale);
            f32 knob_size = roundf(base_ui_theme->metrics.slider_knob_size * scale);
            f32 track_inset = roundf(0.5f * (knob_size - track_height));
            f32 track_left = box_rectangle.x + track_inset;
            u32 track_top_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_DISABLED_TOP] : base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_TOP];
            u32 track_bottom_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_DISABLED_BOTTOM] : base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_BOTTOM];
            u32 track_border = is_disabled ? base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_BORDER_DISABLED] : base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_BORDER];
            f32 track_border_width_rounded = roundf(base_ui_theme->metrics.slider_track_border_width * scale);
            f32 track_border_width = MAX(1.f, track_border_width_rounded);
            f32 track_top = box_rectangle.y + track_inset;
            Rectangle_Draw track = {
                .rectangle = { .x = box_rectangle.x, .y = track_top, .z = box_rectangle.z, .w = track_top + track_height },
                .clip = clip,
                .background_colors = { track_top_color, track_top_color, track_bottom_color, track_bottom_color },
                .border_color = track_border,
                .border_width = track_border_width,
                .corner_radii = { 0.5f * track_height, 0.5f * track_height, 0.5f * track_height, 0.5f * track_height },
            };
            if (is_vertical) {
                track.rectangle = (V4){ .x = track_left, .y = box_rectangle.y, .z = track_left + track_height, .w = box_rectangle.w };
                track.background_colors[Corner_TOP_RIGHT] = track_bottom_color;
                track.background_colors[Corner_BOTTOM_LEFT] = track_top_color;
            }
            f32 knob_fraction = (f32)((box->user_data >> 8) & 0xffff) / 65535.f;
            u32 tick_count = (u32)((box->user_data >> 24) & 0xff);
            bool is_pressed = !!(box->flags & ui_Flag_HELD_LEFT);
            base_gpu_draw_rectangle(platform, &track);
            if (!is_disabled) {
                Rectangle_Draw track_shadow = track;
                for (Corner corner = 0; corner < Corner_COUNT; corner += 1) track_shadow.background_colors[corner] = 0;
                track_shadow.border_color = base_ui_theme->colors[Base_UI_Color_SLIDER_TRACK_SHADOW];
                if (is_vertical) track_shadow.clip.rectangle.z = MIN(track_shadow.clip.rectangle.z, track_left + 0.5f * track_height);
                else track_shadow.clip.rectangle.w = MIN(track_shadow.clip.rectangle.w, track_top + 0.5f * track_height);
                base_gpu_draw_rectangle(platform, &track_shadow);
            }

            f32 travel = (is_vertical ? box_rectangle.w - box_rectangle.y : box_rectangle.z - box_rectangle.x) - knob_size;
            f32 line = roundf(MAX(1.f, scale));
            if (tick_count >= 2) {
                u32 tick_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_SLIDER_TICK_DISABLED] : base_ui_theme->colors[Base_UI_Color_SLIDER_TICK];
                f32 tick_start = (is_vertical ? box_rectangle.x : box_rectangle.y) + knob_size + roundf(base_ui_theme->metrics.slider_tick_gap * scale);
                f32 tick_end = tick_start + roundf(base_ui_theme->metrics.slider_tick_length * scale);
                for (u32 tick = 0; tick < tick_count; tick += 1) {
                    f32 tick_middle = 0.5f * knob_size + travel * (f32)tick / (f32)(tick_count - 1);
                    f32 tick_x = roundf(box_rectangle.x + tick_middle - 0.5f * line);
                    Rectangle_Draw tick_mark = {
                        .rectangle = { .x = tick_x, .y = tick_start, .z = tick_x + line, .w = tick_end },
                        .clip = clip,
                        .background_colors = { tick_color, tick_color, tick_color, tick_color },
                    };
                    if (is_vertical) {
                        f32 tick_y = roundf(box_rectangle.w - tick_middle - 0.5f * line);
                        tick_mark.rectangle = (V4){ .x = tick_start, .y = tick_y, .z = tick_end, .w = tick_y + line };
                    }
                    base_gpu_draw_rectangle(platform, &tick_mark);
                }
            }

            u32 knob_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED] : is_pressed ? base_ui_theme->colors[Base_UI_Color_CONTROL_PRESSED] : base_ui_theme->colors[Base_UI_Color_CONTROL];
            bool has_pointed_knob = tick_count >= 2 && !is_vertical;
            f32 knob_left = is_vertical ? box_rectangle.x : roundf(box_rectangle.x + knob_fraction * travel);
            if (has_pointed_knob) {
                f32 height = roundf(base_ui_theme->metrics.slider_pointed_knob_height * scale);
                f32 width = roundf(base_ui_theme->metrics.slider_pointed_knob_width * scale);
                f32 pointed_left = roundf(knob_left + 0.5f * (knob_size - width));
                f32 pointed_top = roundf(track_top + 0.5f * track_height - base_ui_theme->metrics.slider_pointed_knob_rise * scale);
                V4 knob_rectangle = { .x = pointed_left, .y = pointed_top, .z = pointed_left + width, .w = pointed_top + height };
                if (is_focused) {
                    f32 ring = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed_outline, 0, knob_rectangle, base_ui_theme->colors[Base_UI_Color_FOCUS_RING], clip, ring);
                    base_ui__focus_outline = (Rectangle_Draw){ .rectangle = knob_rectangle, .clip = clip, .border_color = base_ui_theme->colors[Base_UI_Color_FOCUS_RING], .border_width = ring };
                }
                if (is_disabled) {
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed_outline, 0, knob_rectangle, base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED_BORDER], clip, 0);
                    base_gpu_draw_icon(platform, base_ui_icons.slider_knob_pointed, 0, knob_rectangle, knob_color, clip, 0);
                } else {
                    f32 knob_outline_height = 17.f;
                    f32 knob_outline_point_height = 9.f;
                    f32 knob_outline_width = 15.f;
                    f32 knob_outline_corner_radius = 2.5f;
                    f32 corner_radius = width * knob_outline_corner_radius / knob_outline_width;
                    const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
                    Base_UI_Material_Draw material_draw = {
                        .rectangle = knob_rectangle,
                        .clip = clip,
                        .corner_radii = { corner_radius, corner_radius, 0, 0 },
                        .base_color = material_colors[Base_UI_Material_Color_BASE],
                        .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                        .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                        .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                        .border_strength = 1.f,
                        .is_pressed = is_pressed,
                        .bottom_point_height = height * knob_outline_point_height / knob_outline_height,
                        .material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN],
                    };
                    base_ui__draw_material(platform, &material_draw, scale);
                }
            }
            f32 knob_radius = 0.5f * knob_size;
            f32 knob_top = is_vertical ? roundf(box_rectangle.w - knob_size - knob_fraction * travel) : box_rectangle.y;
            Rectangle_Draw knob = {
                .rectangle = { .x = knob_left, .y = knob_top, .z = knob_left + knob_size, .w = knob_top + knob_size },
                .clip = clip,
                .background_colors = { knob_color, knob_color, knob_color, knob_color },
                .border_color = is_focused ? base_ui_theme->colors[Base_UI_Color_FOCUS_RING] : (is_disabled ? base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED_BORDER] : base_ui_theme->colors[Base_UI_Color_CONTROL_BORDER]),
                .border_width = is_focused ? roundf(base_ui_theme->metrics.focus_ring_width * scale) : line,
                .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
            };
            if (is_focused && !has_pointed_knob) base_ui__focus_outline = knob;
            bool draws_material_knob = !has_pointed_knob && !is_disabled;
            if (draws_material_knob) {
                const Base_UI_Material *material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN];
                const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
                Base_UI_Material_Draw material_draw = {
                    .rectangle = knob.rectangle,
                    .clip = clip,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                    .base_color = material_colors[Base_UI_Material_Color_BASE],
                    .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                    .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                    .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                    .border_strength = 1.f,
                    .is_pressed = is_pressed,
                    .material = material,
                };
                base_ui__draw_material(platform, &material_draw, scale);
                if (is_focused) {
                    for (Corner corner = 0; corner < Corner_COUNT; corner += 1) knob.background_colors[corner] = 0;
                    base_gpu_draw_rectangle(platform, &knob);
                }
            } else if (!has_pointed_knob) base_gpu_draw_rectangle(platform, &knob);
        }

        if (draw == Base_UI_Draw_SPINNER) {
            u32 leading_spoke = (u32)((box->user_data >> 8) & 0xff);
            f32 alpha = (f32)(text_color & 0xff);
            for (u32 spoke = 0; spoke < BASE_UI_SPINNER_SPOKE_COUNT; spoke += 1) {
                u32 age = (leading_spoke + BASE_UI_SPINNER_SPOKE_COUNT - spoke) % BASE_UI_SPINNER_SPOKE_COUNT;
                f32 strength = MAX(1.f - (f32)age / (f32)BASE_UI_SPINNER_SPOKE_COUNT, 0.2f);
                u32 spoke_color = (text_color & 0xffffff00u) | (u32)(alpha * strength + 0.5f);
                f32 turns = (f32)spoke / (f32)BASE_UI_SPINNER_SPOKE_COUNT;
                base_gpu_draw_icon(platform, base_ui_icons.spinner_spoke, turns, box_rectangle, spoke_color, clip, 0);
            }
        }

        if (draw == Base_UI_Draw_SWITCH) {
            f32 knob_fraction = (f32)((box->user_data >> 16) & 0xffff) / 65535.f;
            f32 line = roundf(MAX(1.f, scale));
            f32 ring_room = roundf(base_ui_theme->metrics.focus_ring_width * scale);
            V4 track = { .x = box_rectangle.x + ring_room, .y = box_rectangle.y + ring_room, .z = box_rectangle.z - ring_room, .w = box_rectangle.w - ring_room };
            f32 track_radius = 0.5f * (track.w - track.y);
            const Base_UI_Material *material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN];
            const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
            if (is_disabled) {
                bool is_on = !!((box->user_data >> 8) & 1);
                u32 disabled_color = is_on ? base_ui_theme->colors[Base_UI_Color_SELECTION_DISABLED] : base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED];
                Rectangle_Draw flat_track = {
                    .rectangle = track,
                    .clip = clip,
                    .background_colors = { disabled_color, disabled_color, disabled_color, disabled_color },
                    .border_color = is_on ? base_ui_theme->colors[Base_UI_Color_SELECTION_DISABLED_BORDER] : base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED_BORDER],
                    .border_width = line,
                    .corner_radii = { track_radius, track_radius, track_radius, track_radius },
                };
                base_gpu_draw_rectangle(platform, &flat_track);
            } else {
                u32 track_color = colour_mixed(base_ui_theme->colors[Base_UI_Color_CONTROL_PRESSED], base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG][Base_UI_Material_Color_BASE], knob_fraction);
                bool track_has_strong_style = knob_fraction > 0.5f;
                Base_UI_Material_Draw track_draw = {
                    .rectangle = track,
                    .clip = clip,
                    .corner_radii = { track_radius, track_radius, track_radius, track_radius },
                    .base_color = track_color,
                    .border_top_color = colour_mixed(base_ui_theme->colors[Base_UI_Color_INDICATOR_BORDER_TOP], base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP], knob_fraction),
                    .border_bottom_color = colour_mixed(base_ui_theme->colors[Base_UI_Color_INDICATOR_BORDER_BOTTOM], base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM], knob_fraction),
                    .glow_color = track_has_strong_style ? base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG][Base_UI_Material_Color_GLOW] : material_colors[Base_UI_Material_Color_GLOW],
                    .border_strength = 1.f,
                    .has_strong_style = track_has_strong_style,
                    .material = track_has_strong_style ? &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_STRONG] : material,
                };
                base_ui__draw_material(platform, &track_draw, scale);
            }

            f32 inset = roundf(base_ui_theme->metrics.switch_knob_inset * scale);
            f32 knob_size = track.w - track.y - 2.f * inset;
            f32 knob_radius = 0.5f * knob_size;
            f32 travel = track.z - track.x - 2.f * inset - knob_size;
            f32 knob_left = roundf(track.x + inset + knob_fraction * travel);
            f32 knob_top = track.y + inset;
            V4 knob = { .x = knob_left, .y = knob_top, .z = knob_left + knob_size, .w = knob_top + knob_size };
            if (is_disabled) {
                u32 knob_color = base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED];
                Rectangle_Draw flat_knob = {
                    .rectangle = knob,
                    .clip = clip,
                    .background_colors = { knob_color, knob_color, knob_color, knob_color },
                    .border_color = base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED_BORDER],
                    .border_width = line,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                };
                base_gpu_draw_rectangle(platform, &flat_knob);
            } else {
                bool is_pressed = !!((box->user_data >> 9) & 1);
                f32 dark_knob_lightening = 0.55f;
                u32 knob_color = base_ui_theme->is_dark ? colour_mixed(material_colors[Base_UI_Material_Color_BASE], base_ui_theme->colors[Base_UI_Color_TEXT], dark_knob_lightening) : material_colors[Base_UI_Material_Color_BASE];
                Base_UI_Material_Draw knob_draw = {
                    .rectangle = knob,
                    .clip = clip,
                    .corner_radii = { knob_radius, knob_radius, knob_radius, knob_radius },
                    .base_color = knob_color,
                    .border_top_color = material_colors[Base_UI_Material_Color_BORDER_TOP],
                    .border_bottom_color = material_colors[Base_UI_Material_Color_BORDER_BOTTOM],
                    .glow_color = material_colors[Base_UI_Material_Color_GLOW],
                    .border_strength = 1.f,
                    .is_pressed = is_pressed,
                    .material = material,
                };
                base_ui__draw_material(platform, &knob_draw, scale);
            }

            if (is_focused) {
                f32 ring_width = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                f32 ring_radius = track_radius + ring_width;
                Rectangle_Draw focus_ring = {
                    .rectangle = { .x = track.x - ring_width, .y = track.y - ring_width, .z = track.z + ring_width, .w = track.w + ring_width },
                    .clip = clip,
                    .border_color = base_ui_theme->colors[Base_UI_Color_FOCUS_RING],
                    .border_width = ring_width,
                    .corner_radii = { ring_radius, ring_radius, ring_radius, ring_radius },
                };
                base_gpu_draw_rectangle(platform, &focus_ring);
                base_ui__focus_outline = focus_ring;
            }
        }

        if (draw == Base_UI_Draw_CHECKBOX || draw == Base_UI_Draw_RADIO_BUTTON) {
            bool is_radio_button = draw == Base_UI_Draw_RADIO_BUTTON;
            f32 size = roundf((is_radio_button ? base_ui_theme->metrics.radio_button_size : base_ui_theme->metrics.checkbox_size) * scale);
            f32 top = roundf(0.5f * (box_rectangle.y + box_rectangle.w - size));
            if (is_radio_button) {
                f32 first_line_middle = box->baseline_from_top - base_ui_theme->text_baseline_below_middle;
                top = roundf(box_rectangle.y + first_line_middle * scale - 0.5f * size);
            }
            bool is_selected = !!((box->user_data >> 8) & 1);
            u32 fill_top_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_TOP] : base_ui_theme->colors[Base_UI_Color_CONTROL];
            u32 fill_bottom_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BOTTOM] : base_ui_theme->colors[Base_UI_Color_INDICATOR_UNCHECKED_BOTTOM];
            bool is_pressed = !!(box->flags & ui_Flag_HELD_OVER);
            if (is_pressed) {
                fill_top_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_PRESSED_TOP] : base_ui_theme->colors[Base_UI_Color_CONTROL_PRESSED];
                fill_bottom_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_PRESSED_BOTTOM] : base_ui_theme->colors[Base_UI_Color_CONTROL_PRESSED];
            }
            u32 border_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BORDER] : base_ui_theme->colors[Base_UI_Color_INDICATOR_BORDER];
            if (is_disabled) {
                fill_top_color = fill_bottom_color = is_selected ? base_ui_theme->colors[Base_UI_Color_SELECTION_DISABLED] : base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED];
                border_color = is_selected ? base_ui_theme->colors[Base_UI_Color_SELECTION_DISABLED_BORDER] : base_ui_theme->colors[Base_UI_Color_CONTROL_DISABLED_BORDER];
            }
            f32 indicator_radius = is_radio_button ? 0.5f * size : base_ui_theme->metrics.checkbox_radius * scale;
            f32 line = roundf(MAX(1.f, scale));
            f32 left = box_rectangle.x + roundf((is_radio_button ? base_ui_theme->metrics.radio_button_inset : base_ui_theme->metrics.focus_ring_width) * scale);
            Rectangle_Draw indicator = {
                .rectangle = { .x = left, .y = top, .z = left + size, .w = top + size },
                .clip = clip,
                .background_colors = { fill_top_color, fill_top_color, fill_bottom_color, fill_bottom_color },
                .border_color = border_color,
                .border_width = line,
                .corner_radii = { indicator_radius, indicator_radius, indicator_radius, indicator_radius },
            };
            if (is_disabled) base_gpu_draw_rectangle(platform, &indicator);
            else {
                const Base_UI_Material *material = &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_PLAIN];
                const u32 *material_colors = base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_PLAIN];
                Base_UI_Material_Draw material_draw = {
                    .rectangle = indicator.rectangle,
                    .clip = clip,
                    .corner_radii = { indicator_radius, indicator_radius, indicator_radius, indicator_radius },
                    .base_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED] : material_colors[Base_UI_Material_Color_BASE],
                    .border_top_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BORDER_TOP] : base_ui_theme->colors[Base_UI_Color_INDICATOR_BORDER_TOP],
                    .border_bottom_color = is_selected ? base_ui_theme->colors[Base_UI_Color_INDICATOR_CHECKED_BORDER_BOTTOM] : base_ui_theme->colors[Base_UI_Color_INDICATOR_BORDER_BOTTOM],
                    .glow_color = is_selected ? base_ui_theme->material_colors[Base_UI_Material_Kind_CONTROL_STRONG][Base_UI_Material_Color_GLOW] : material_colors[Base_UI_Material_Color_GLOW],
                    .border_strength = 1.f,
                    .is_pressed = is_pressed,
                    .has_strong_style = is_selected,
                    .material = is_selected ? &base_ui_theme->materials[Base_UI_Material_Kind_CONTROL_STRONG] : material,
                };
                base_ui__draw_material(platform, &material_draw, scale);
            }

            if (!is_radio_button && is_selected) {
                f32 check_left = roundf(left + 0.2f * size);
                f32 check_top = roundf(top - 0.17f * size);
                f32 check_right = roundf(left + 1.07f * size);
                f32 check_bottom = roundf(top + 0.8f * size);
                u32 check_color = is_disabled ? base_ui_theme->colors[Base_UI_Color_TEXT_DISABLED] : base_ui_theme->colors[Base_UI_Color_CHECK_MARK];
                base_gpu_draw_icon(platform, base_ui_icons.check_mark, 0, (V4){ .x = check_left, .y = check_top, .z = check_right, .w = check_bottom }, check_color, clip, 0);
            }

            if (is_radio_button && is_focused) {
                f32 ring_width = roundf(base_ui_theme->metrics.focus_ring_width * scale);
                f32 ring_outset = ring_width + line;
                f32 ring_radius = indicator_radius + ring_outset;
                Rectangle_Draw ring = {
                    .rectangle = { .x = left - ring_outset, .y = top - ring_outset, .z = left + size + ring_outset, .w = top + size + ring_outset },
                    .clip = clip,
                    .border_color = base_ui_theme->colors[Base_UI_Color_FOCUS_RING],
                    .border_width = ring_width,
                    .corner_radii = { ring_radius, ring_radius, ring_radius, ring_radius },
                };
                base_gpu_draw_rectangle(platform, &ring);
                base_ui__focus_outline = ring;
            }

            if (is_radio_button && is_selected) {
                f32 dot_size = roundf(base_ui_theme->metrics.radio_button_dot_size * scale);
                f32 dot_left = left + roundf(0.5f * (size - dot_size));
                f32 dot_top = top + roundf(0.5f * (size - dot_size));
                u32 dot_color = base_ui_theme->colors[Base_UI_Color_RADIO_BUTTON_DOT];
                f32 dot_radius = 0.5f * dot_size;
                Rectangle_Draw dot = {
                    .rectangle = { .x = dot_left, .y = dot_top, .z = dot_left + dot_size, .w = dot_top + dot_size },
                    .clip = clip,
                    .background_colors = { dot_color, dot_color, dot_color, dot_color },
                    .corner_radii = { dot_radius, dot_radius, dot_radius, dot_radius },
                };
                base_gpu_draw_rectangle(platform, &dot);
            }
        }

        if (box->flags & ui_Flag_DRAW_TEXT) {
            String text = string_from_cstring(box->display_string);
            bool text_is_cut = box->text_cut_length >= 0;
            if (text_is_cut) text.count = (u64)box->text_cut_length;

            Rectangle_Clip text_clip = clip;
            bool text_is_wider_than_box = !text_is_cut && box->text_measurement.size[ui_X] > box->rectangle.size[ui_X];
            if (draw_background && text_is_wider_than_box) {
                f32 border = box->style.border_width * scale;
                V4 inside_border = { .x = box_rectangle.x + border, .y = box_rectangle.y + border, .z = box_rectangle.z - border, .w = box_rectangle.w - border };
                V4 inside_border_rounded = { .x = roundf(inside_border.x), .y = roundf(inside_border.y), .z = roundf(inside_border.z), .w = roundf(inside_border.w) };
                text_clip.rectangle = (V4){
                    .x = MAX(clip.rectangle.x, inside_border_rounded.x),
                    .y = MAX(clip.rectangle.y, inside_border_rounded.y),
                    .z = MIN(clip.rectangle.z, inside_border_rounded.z),
                    .w = MIN(clip.rectangle.w, inside_border_rounded.w),
                };
                bool parent_clip_is_rounded = clip.rounded_radius > 0;
                if (!parent_clip_is_rounded) {
                    text_clip.rounded_rectangle = inside_border;
                    text_clip.rounded_radius = MAX(radius - border, 0);
                    text_clip.rounded_square_corners = (u32)box->style.square_corners;
                }
            }

            V2 position = { .x = roundf(scale * box->text_position[ui_X]), .y = roundf(scale * box->text_position[ui_Y]) };
            // TODO(felix): Render style.font_id. Every font renders as the embedded Inter for now.
            String font_file = box->style.font_italic ? platform->font_file_italic : platform->font_file;
            u32 shadow_color = base_ui__emboss_color(text_color, box->style.text_double_color);
            bool has_text_shadow = (shadow_color & 0xff) != 0;
            u32 colors[2] = { shadow_color, text_color };
            f32 shadow_offset = roundf(MAX(1.f, scale));
            f32 offsets[2] = { shadow_offset, 0 };
            for (u32 pass = has_text_shadow ? 0 : 1; pass < 2; pass += 1) {
                V2 pass_position = { .x = position.x, .y = position.y + offsets[pass] };
                Text_Measurement drawn = base_gpu_draw_or_measure_text(platform, font_file, text, pass_position, box->style.font_size * scale, box->style.font_weight, box->style.font_size, (Text_Flags)box->style.text_flags, box->text_wrap_width * scale, colors[pass], text_clip);

                if (text_is_cut) {
                    V2 dots_position = { .x = pass_position.x + drawn.size.x, .y = pass_position.y };
                    (void)base_gpu_draw_or_measure_text(
                        platform,
                        font_file,
                        S(UI_TEXT_ELLIPSIS),
                        dots_position,
                        box->style.font_size * scale,
                        box->style.font_weight,
                        box->style.font_size,
                        (Text_Flags)box->style.text_flags,
                        0,
                        colors[pass],
                        text_clip
                    );
                }
            }
        }
    }
}

enum {
    BASE_UI__GROUP_CAPACITY           = 8,
    BASE_UI__GROUP_TEXTURE_DRAG_IMAGE = BASE_UI__GROUP_CAPACITY,
    BASE_UI__GROUP_TEXTURE_LOOK_FADE,
};

static GPU_Texture_Id base_ui__group_texture(Platform *platform, u32 depth) {
    GPU_Texture description = { .key = 0x6261736575696700ull + depth };
    GPU_Texture_Id texture = gpu_texture_id(platform, &description);
    bool must_create = texture == 0;
    if (must_create) {
        enum { SIZE_BEFORE_FIT = 64 };
        description.width = SIZE_BEFORE_FIT;
        description.height = SIZE_BEFORE_FIT;
        description.format = GPU_Texture_Format_RGBA8;
        description.flags = GPU_Texture_Flag_RENDER_TARGET;
        texture = gpu_texture_id(platform, &description);
    }
    return texture;
}

static void base_ui__composite_group(Platform *platform, GPU_Texture_Id texture, GPU_Texture_Id target, f32 opacity, bool is_opaque, GPU_Target_Area area, V2 offset) {
    typedef struct {
        V2 first_pixel;
        GPU_Texture_Id group;
        f32 opacity;
        f32 lowest_alpha;
        u32 padding_1;
        u32 padding_2;
        u32 padding_3;
    } Composite_Arguments;

    META(shader_code
        V4 composite_fragment(GPU_Shader_Input gpu, Composite_Arguments arguments) {
            V2 pixel = arguments.first_pixel + gpu.uv * (gpu.rectangle.zw - gpu.rectangle.xy);
            V4 color = texture(arguments.group, pixel / (V2)textureSize(arguments.group, 0));
            color.a = max(color.a, arguments.lowest_alpha);
            return color * arguments.opacity;
        }
    )
    META(fragment_shader = composite_fragment)
    extern const GPU_Shader shader_composite;

    bool has_area = area.drawn.x < area.drawn.z;
    if (has_area) {
        Composite_Arguments arguments = {
            .first_pixel = { .x = area.drawn.x - area.origin.x, .y = area.drawn.y - area.origin.y },
            .group = texture,
            .opacity = opacity,
            .lowest_alpha = is_opaque ? 1.f : 0,
        };

        GPU_Draw draw = {
            .target = target,
            .shader = &shader_composite,
            .rectangle = { .x = area.drawn.x + offset.x, .y = area.drawn.y + offset.y, .z = area.drawn.z + offset.x, .w = area.drawn.w + offset.y },
            .arguments = gpu_arguments(arguments),
            .blend_mode = GPU_Blend_Mode_PREMULTIPLIED_ALPHA,
        };

        gpu_draw(platform, &draw);
    }
}

static void base_ui_render(ui_State *ui) {
    Platform *platform = ui->user_data;
    assert(platform != 0);

    Window_Title_Bar title_bar = {0};
    ui_Box *bar = base_ui__title_bar.bar;
    bool bar_is_built = bar != 0 && bar->frame_id == ui->frame_id;
    if (bar_is_built) {
        ui_Box *line = base_ui__title_bar.line;
        line->rectangle.position[ui_Y] = bar->rectangle.position[ui_Y] + bar->rectangle.size[ui_Y] - line->rectangle.size[ui_Y];

        int box_number = 0;
        for (ui_Box *box = bar->first_child; box != 0 && box_number < UI_MAX_BOX_SLOTS;) {
            box_number += 1;
            bool is_window_button = box == base_ui__title_bar.button_close || box == base_ui__title_bar.button_maximise || box == base_ui__title_bar.button_minimise;
            bool is_interactable = !!(box->flags & UI_FLAG_ANY_INTERACTABLE);
            bool is_client = is_interactable && !is_window_button && title_bar.client_rectangle_count < WINDOW_TITLE_BAR_CLIENT_RECTANGLE_CAPACITY;
            if (is_client) {
                ui_Rectangle rectangle = box->rectangle;
                title_bar.client_rectangles[title_bar.client_rectangle_count] = (V4){
                    .x = roundf(ui->scale * rectangle.position[ui_X]),
                    .y = roundf(ui->scale * rectangle.position[ui_Y]),
                    .z = roundf(ui->scale * (rectangle.position[ui_X] + rectangle.size[ui_X])),
                    .w = roundf(ui->scale * (rectangle.position[ui_Y] + rectangle.size[ui_Y])),
                };
                title_bar.client_rectangle_count += 1;
            }
            ui_Box *next = !is_interactable ? box->first_child : 0;
            int climber_number = 0;
            for (ui_Box *climber = box; next == 0 && climber != bar && climber_number < UI_MAX_BOX_SLOTS; climber = climber->parent) {
                climber_number += 1;
                next = climber->next_sibling;
            }
            assert(climber_number < UI_MAX_BOX_SLOTS);
            box = next;
        }
        assert(box_number < UI_MAX_BOX_SLOTS);
    }
    bool title_bar_is_built = bar_is_built && base_ui__title_bar.button_close != 0 && base_ui__title_bar.button_close->frame_id == ui->frame_id;
    if (title_bar_is_built) {
        ui_Box *boxes[] = { base_ui__title_bar.bar, base_ui__title_bar.icon, base_ui__title_bar.button_close, base_ui__title_bar.button_maximise, base_ui__title_bar.button_minimise };
        V4 *rectangles[] = { &title_bar.rectangle, &title_bar.icon, &title_bar.button_close, &title_bar.button_maximise, &title_bar.button_minimise };
        for (u32 box_index = 0; box_index < COUNT_OF(boxes); box_index += 1) {
            ui_Rectangle rectangle = boxes[box_index] != 0 ? boxes[box_index]->rectangle : (ui_Rectangle){0};
            *rectangles[box_index] = (V4){
                .x = roundf(ui->scale * rectangle.position[ui_X]),
                .y = roundf(ui->scale * rectangle.position[ui_Y]),
                .z = roundf(ui->scale * (rectangle.position[ui_X] + rectangle.size[ui_X])),
                .w = roundf(ui->scale * (rectangle.position[ui_Y] + rectangle.size[ui_Y])),
            };
        }
    }
    platform->window_title_bar = title_bar;
    if (base_ui__cursor_is_hidden_by_typing) platform->cursor_shape = Cursor_Shape_HIDDEN;

    Base_UI_Type_Select_List *type_select_list = &base_ui__type_select_list;
    bool list_takes_type_select = type_select_list->frame_id == ui->frame_id && type_select_list->rows != 0;
    u32 row_index = list_takes_type_select ? type_select_list->first_row : 0;
    int row_number = 0;
    for (ui_Box *row = list_takes_type_select ? type_select_list->rows->first_child : 0; row != 0 && row_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
        row_number += 1;
        bool is_row = !!(row->flags & ui_Flag_DOUBLE_CLICKABLE);
        if (is_row && base_ui__type_select_matches(ui->frame_id, base_ui__first_text(row))) {
            type_select_list->state->has_type_selected_row = true;
            type_select_list->state->type_selected_row = row_index;
        }
        if (is_row) row_index += 1;
    }
    assert(row_number < UI_MAX_BOX_SLOTS);

    u32 picture_count = base_ui__picture_to_fit_count;
    for (u32 i = 0; i < picture_count; i += 1) {
        Base_UI_Picture_To_Fit *to_fit = &base_ui__pictures_to_fit[i];
        ui_Rectangle view = to_fit->view->rectangle;
        f32 zoom = base_ui__image_zoom_to_fit(ui, view, to_fit->width, to_fit->height);
        f32 size_in_pixels[ui_Axis_COUNT] = { (f32)to_fit->width, (f32)to_fit->height };
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 size = size_in_pixels[axis] * zoom / ui->scale;
            to_fit->picture->rectangle.size[axis] = size;
            to_fit->picture->rectangle.position[axis] = view.position[axis] + 0.5f * (view.size[axis] - size);
        }
    }
    base_ui__picture_to_fit_count = 0;

    u32 thumb_count = base_ui__thumb_to_place_count;
    for (u32 i = 0; i < thumb_count; i += 1) {
        Base_UI_Thumb_To_Place *to_place = &base_ui__thumbs_to_place[i];
        ui_Axis axis = to_place->axis;
        ui_Box *view = to_place->source.view;
        f32 content_length = view->content_size[axis];
        f32 offset = view->scroll_offset[axis];
        bool is_virtual = to_place->source.virtual_row_count > 0;
        if (is_virtual) {
            f32 built_rows_length = 0;
            u32 built_row_count = 0;
            int built_row_number = 0;
            for (ui_Box *row = view->first_child; row != 0 && built_row_number < UI_MAX_BOX_SLOTS; row = row->next_sibling) {
                built_row_number += 1;
                bool is_row = !(row->flags & ui_Flag_FLOATING);
                if (is_row) {
                    built_rows_length += row->rectangle.size[axis];
                    built_row_count += 1;
                }
            }
            assert(built_row_number < UI_MAX_BOX_SLOTS);
            f32 average_row_length = built_row_count > 0 ? built_rows_length / (f32)built_row_count : 0;
            content_length = (f32)to_place->source.virtual_row_count * average_row_length;
            offset = (f32)to_place->source.list_state->first_row * average_row_length + view->scroll_offset[axis];
        }
        ui_Rectangle track = to_place->track->rectangle;
        if (to_place->is_thin) {
            enum { THIN_BAR_DISTANCE_FROM_EDGE = 3 };
            f32 distance = (f32)THIN_BAR_DISTANCE_FROM_EDGE;
            ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
            f32 track_end_across = track.position[cross_axis] + track.size[cross_axis];
            to_place->thumb->rectangle.position[cross_axis] = track_end_across - distance - to_place->thumb->rectangle.size[cross_axis];
            track.position[axis] += distance;
            track.size[axis] = MAX(track.size[axis] - 2.f * distance, 0);
        }
        Base_UI_Scroll_Thumb geometry = base_ui__scroll_thumb(track.position[axis], track.size[axis], view->rectangle.size[axis], content_length, offset);
        to_place->thumb->rectangle.position[axis] = geometry.start;
        to_place->thumb->rectangle.size[axis] = geometry.length;
    }
    base_ui__thumb_to_place_count = 0;

    typedef struct {
        ui_Box *box;
        u64 first_command_index;
        GPU_Texture_Id texture;
        f32 opacity;
    } Render_Group;
    V4 whole_window = { .z = platform->frame.window_size.x, .w = platform->frame.window_size.y };
    platform->gpu_draw_target = 0;

    enum { GHOST_COUNT_MAX = 12, GHOST_BOX_COUNT_MAX = 512, GHOST_STRING_BYTES = 8192, ID_SLOT_COUNT = 2 * UI_MAX_BOX_SLOTS };
    enum { FADE_ID_BITS = 0x66616465, GLIDE_ID_BITS = 0x676c6964, GROWTH_ID_BITS = 0x67726f77, LEAN_ID_BITS = 0x6c65616e, CONTENT_ID_BITS = 0x636f6e74 };

    static struct {
        ui_Box boxes[UI_MAX_BOX_SLOTS];
        u64 ids[UI_MAX_BOX_SLOTS];
        i32 parents[UI_MAX_BOX_SLOTS];
        i32 index_from_box_slot[UI_MAX_BOX_SLOTS];
        u16 index_from_id_slot[ID_SLOT_COUNT];
        char strings[2 * UI_DISPLAY_STRING_BUFFER_SIZE];
        int box_count;
        f32 scale;
        f32 window_size[ui_Axis_COUNT];
        Base_UI_Panel panels[BASE_UI_PANEL_COUNT_MAX];
        u32 panel_count;
        u64 frame_id_of_click;
    } before;

    const Base_UI_Motion *motion = &base_ui_theme->motion;
    int live_count = ui->draw_order_count;
    u64 *ids = arena_make(platform->frame_arena, (size_t)live_count + 1, u64);
    i32 *parents = arena_make(platform->frame_arena, (size_t)live_count + 1, i32);
    i32 *before_from_live = arena_make(platform->frame_arena, (size_t)live_count + 1, i32);
    i32 *live_from_before = arena_make(platform->frame_arena, (size_t)before.box_count + 1, i32);
    u32 *child_numbers = arena_make(platform->frame_arena, UI_MAX_BOX_SLOTS, u32);
    i32 *live_from_box_slot = arena_make(platform->frame_arena, UI_MAX_BOX_SLOTS, i32);
    int before_count = before.box_count;
    for (int i = 0; i < before_count; i += 1) live_from_before[i] = -1;
    for (int i = 0; i < live_count; i += 1) {
        ui_Box *box = ui->draw_order[i];
        live_from_box_slot[box - ui->boxes] = i;
        parents[i] = box->parent != 0 ? live_from_box_slot[box->parent - ui->boxes] : -1;
        u32 child_number = 0;
        for (ui_Box *child = box->first_child; child != 0 && child_number < UI_MAX_BOX_SLOTS; child = child->next_sibling) {
            child_number += 1;
            child_numbers[child - ui->boxes] = child_number;
        }
        bool is_keyed = box->hash_string[0] != 0;
        static const u64 id_multiplier = 0x9e3779b97f4a7c15ull;
        u64 id = ((u64)box->key_hash + 1) * id_multiplier;
        if (!is_keyed) {
            id = parents[i] >= 0 ? ids[parents[i]] : 0;
            id = (id ^ child_numbers[box - ui->boxes]) * id_multiplier;
            id = (id ^ (id >> 29) ^ (box->user_data & 0xff)) * id_multiplier;
        }
        ids[i] = id;

        i32 found = -1;
        bool is_searching = before_count > 0;
        u32 id_slot = (u32)(id >> 40) & (ID_SLOT_COUNT - 1);
        for (u32 probe = 0; is_searching && probe < ID_SLOT_COUNT; probe += 1) {
            u32 index = before.index_from_id_slot[id_slot];
            is_searching = index != 0 && before.ids[index - 1] != id;
            if (index != 0 && !is_searching) found = (i32)index - 1;
            id_slot = (id_slot + 1) & (ID_SLOT_COUNT - 1);
        }
        before_from_live[i] = found;
        if (found >= 0) live_from_before[found] = i;
    }

    bool layout_steps = false;
    for (int i = 0; i < live_count; i += 1) {
        i32 index_before = before_from_live[i];
        if (index_before >= 0) {
            const ui_Box *box_before = &before.boxes[index_before];
            bool steps = fabsf(box_before->compactness - ui->draw_order[i]->compactness) > 0;
            bool turns = ui__child_axis(box_before) != ui__child_axis(ui->draw_order[i]);
            layout_steps = layout_steps || steps || turns;
        }
    }

    if (ui->clicked_box != 0) before.frame_id_of_click = ui->frame_id;
    bool click_is_recent = before.frame_id_of_click + 1 >= ui->frame_id && before.frame_id_of_click != 0;
    bool layout_may_jump = layout_steps || click_is_recent;
    bool scale_is_same = fabsf(before.scale - ui->scale) <= 0;
    bool can_glide = before_count > 0 && scale_is_same && motion->glide.spring_duration_seconds > 0;
    int live_box_to_check_count = can_glide && layout_may_jump ? live_count : 0;
    for (int i = 0; i < live_box_to_check_count; i += 1) {
        const ui_Box *box = ui->draw_order[i];
        i32 index_before = before_from_live[i];
        i32 parent = parents[i];
        bool may_glide = index_before >= 0 && parent >= 0 && !(box->flags & ui_Flag_FLOATING) && (Base_UI_Draw)(box->user_data & 0xff) != Base_UI_Draw_CUSTOM;
        may_glide = may_glide && fabsf(box->offset_from_layout[ui_X]) + fabsf(box->offset_from_layout[ui_Y]) <= 0;
        i32 parent_before = may_glide ? before.parents[index_before] : -1;
        may_glide = may_glide && parent_before >= 0 && before_from_live[parent] == parent_before;
        if (may_glide) {
            const ui_Box *box_before = &before.boxes[index_before];
            f32 deltas[ui_Side_COUNT] = {0};
            bool jumps = false;
            bool click_scrolls_parent = click_is_recent && ui->held_box == 0;
            const ui_Box *box_parent = ui->draw_order[parent];
            const ui_Box *box_parent_before = &before.boxes[parent_before];
            bool parent_steps = fabsf(box_parent_before->compactness - box_parent->compactness) > 0;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                f32 scrolled = click_scrolls_parent ? 0 : box_parent->scroll_offset[axis] - box_parent_before->scroll_offset[axis];
                f32 start = box->rectangle.position[axis] - box_parent->rectangle.position[axis] + scrolled;
                f32 start_before = box_before->rectangle.position[axis] - box_parent_before->rectangle.position[axis];
                deltas[ui_side_start(axis)] = start_before - start;
                deltas[ui_side_end(axis)] = start_before + box_before->rectangle.size[axis] - start - box->rectangle.size[axis];
                f32 change_from_window = (parent_steps ? 0 : fabsf(before.window_size[axis] - ui->window_size[axis])) + 0.5f;
                jumps = jumps || fabsf(deltas[ui_side_start(axis)]) > change_from_window || fabsf(deltas[ui_side_end(axis)]) > change_from_window;
            }
            ui_Axis axis_of_parent = ui__child_axis(box_parent);
            bool parent_turns = ui__child_axis(box_parent_before) != axis_of_parent;
            f32 size = box->rectangle.size[axis_of_parent];
            static const f32 sizes_moved_across_neighbors = 1.5f;
            bool crosses_neighbors = parent_turns && fabsf(deltas[ui_side_start(axis_of_parent)]) > sizes_moved_across_neighbors * size;
            if (crosses_neighbors) {
                ui_Axis cross_axis = axis_of_parent == ui_X ? ui_Y : ui_X;
                deltas[ui_side_start(cross_axis)] = deltas[ui_side_end(cross_axis)] = 0;
                bool is_at_end = deltas[ui_side_start(axis_of_parent)] < 0;
                deltas[ui_side_start(axis_of_parent)] = deltas[ui_side_end(axis_of_parent)] = is_at_end ? size : -size;
                animate_start(&base_ui__animations, ids[i] ^ (u64)FADE_ID_BITS, 0, 1.f, motion->fade_in);
            }
            if (jumps) {
                animate_Animation *glide = animate_find(&base_ui__animations, ids[i] ^ (u64)GLIDE_ID_BITS);
                for (ui_Side side = 0; glide != 0 && side < ui_Side_COUNT; side += 1) glide->values[(int)side] += deltas[side];
                f32 at_rest[ui_Side_COUNT] = {0};
                animate_start_floats(&base_ui__animations, ids[i] ^ (u64)GLIDE_ID_BITS, (int)ui_Side_COUNT, deltas, at_rest, motion->glide);
            }
        }
    }

    u32 live_panel_count = base_ui__panel_count;
    for (u32 i = 0; i < live_panel_count; i += 1) {
        Base_UI_Panel *panel = &base_ui__panels[i];
        i32 live_index = live_from_box_slot[panel->layer - ui->boxes];
        bool is_drawn = live_index < live_count && ui->draw_order[live_index] == panel->layer;
        panel->id = is_drawn ? ids[live_index] : 0;
        panel->is_visible = is_drawn && panel->box->style.transparency < 1.f;
        bool was_visible = false;
        u32 panel_count_before = before.panel_count;
        for (u32 j = 0; j < panel_count_before; j += 1) {
            const Base_UI_Panel *panel_before = &before.panels[j];
            bool is_same = panel_before->id == panel->id;
            bool same_was_visible = is_same && panel_before->is_visible;
            was_visible = was_visible || same_was_visible;
            if (is_same) {
                bool hides = same_was_visible && !panel->is_visible;
                panel->only_fades = panel_before->only_fades || hides;
            }
        }
        animate_Curve curve = panel->kind == Base_UI_Panel_Kind_MENU ? motion->menu_open : motion->dialog_open;
        bool opens = panel->is_visible && !was_visible && before_count > 0 && curve.spring_duration_seconds > 0;
        if (opens) animate_start(&base_ui__animations, panel->id ^ (u64)GROWTH_ID_BITS, 0, 1.f, curve);
    }

    typedef struct {
        u64 id;
        u64 parent_id;
        u64 neighbor_ids[2];
        ui_Axis axis_of_neighbors;
        u64 partner_id;
        f32 shell_radius;
        bool has_outline;
        ui_Box outline;
        bool is_panel;
        Base_UI_Panel panel;
        f32 parent_position_at_rest[ui_Axis_COUNT];
        int box_count;
        ui_Box boxes[GHOST_BOX_COUNT_MAX];
        i32 parents[GHOST_BOX_COUNT_MAX];
        char strings[GHOST_STRING_BYTES];
    } Ghost;
    static Ghost ghosts[GHOST_COUNT_MAX];

    bool can_fade = before_count > 0 && scale_is_same && motion->fade_out.spring_duration_seconds > 0;
    bool boxes_may_leave = layout_steps || click_is_recent;
    int before_to_check_count = boxes_may_leave && can_fade ? before_count : 0;
    u32 panel_count_before = before.panel_count;
    for (int number = 0; number < before_to_check_count + (int)panel_count_before; number += 1) {
        bool is_panel = number < (int)panel_count_before;
        Base_UI_Panel *panel_before = is_panel ? &before.panels[number] : 0;
        int i = is_panel ? 0 : number - (int)panel_count_before;
        i32 root = is_panel ? MAX(before.index_from_box_slot[panel_before->layer - ui->boxes], 0) : i;
        i32 parent_before = before.parents[root];
        bool leaves = false;
        bool only_fades = false;
        u64 neighbor_ids[2] = {0};
        if (is_panel) {
            bool is_still_visible = false;
            for (u32 j = 0; j < live_panel_count; j += 1) {
                bool is_same = base_ui__panels[j].id == panel_before->id;
                bool is_same_and_visible = is_same && base_ui__panels[j].is_visible;
                is_still_visible = is_still_visible || is_same_and_visible;
                only_fades = only_fades || is_same;
            }
            animate_Curve curve = panel_before->kind == Base_UI_Panel_Kind_MENU ? motion->menu_close : motion->dialog_close;
            leaves = panel_before->is_visible && !is_still_visible && curve.spring_duration_seconds > 0 && scale_is_same;
            if (leaves) animate_start(&base_ui__animations, panel_before->id ^ (u64)GROWTH_ID_BITS, 1.f, 0, curve);
        } else {
            bool is_gone = live_from_before[i] < 0 && parent_before >= 0 && !(before.boxes[i].flags & ui_Flag_FLOATING);
            leaves = is_gone && live_from_before[parent_before] >= 0;
            bool neighbor_moves = leaves && animate_find(&base_ui__animations, before.ids[parent_before] ^ (u64)GLIDE_ID_BITS) != 0;
            for (u32 side = 0; leaves && side < COUNT_OF(neighbor_ids); side += 1) {
                int box_count_on_side = side == 0 ? i : before_count - 1 - i;
                for (int j = 1; neighbor_ids[side] == 0 && j <= box_count_on_side; j += 1) {
                    int index = side == 0 ? i - j : i + j;
                    const ui_Box *neighbor = &before.boxes[index];
                    bool is_seen = !!(neighbor->flags & UI_FLAG_ANY_VISIBLE) || neighbor->first_child != 0;
                    bool is_sibling = before.parents[index] == parent_before && !(neighbor->flags & ui_Flag_FLOATING);
                    if (is_seen && is_sibling && live_from_before[index] >= 0) neighbor_ids[side] = before.ids[index];
                }
                bool moves = neighbor_ids[side] != 0 && animate_find(&base_ui__animations, neighbor_ids[side] ^ (u64)GLIDE_ID_BITS) != 0;
                neighbor_moves = neighbor_moves || moves;
            }
            bool is_seen_leaving = layout_steps || neighbor_moves;
            leaves = leaves && is_seen_leaving;
        }

        i32 copied[GHOST_BOX_COUNT_MAX] = {0};
        i32 *copy_from_before = leaves ? arena_make(platform->frame_arena, (size_t)before_count + 1, i32) : 0;
        int copied_count = 0;
        bool copy_fits = true;
        for (int j = root; leaves && copy_fits && j < before_count; j += 1) {
            bool parent_is_copied = before.parents[j] >= root && copy_from_before[before.parents[j]] > 0;
            bool is_inside = j == root || parent_is_copied;
            copy_fits = !is_inside || copied_count < GHOST_BOX_COUNT_MAX;
            if (is_inside && copy_fits) {
                copied[copied_count] = j;
                copied_count += 1;
                copy_from_before[j] = copied_count;
            }
        }
        Ghost *ghost = 0;
        for (u32 j = 0; leaves && ghost == 0 && j < GHOST_COUNT_MAX; j += 1) if (ghosts[j].box_count == 0) ghost = &ghosts[j];
        leaves = ghost != 0 && copy_fits;
        for (int j = 0; leaves && !is_panel && j < copied_count; j += 1) leaves = (Base_UI_Draw)(before.boxes[copied[j]].user_data & 0xff) != Base_UI_Draw_CUSTOM;
        if (leaves) {
            ghost->id = before.ids[root];
            for (u32 side = 0; side < COUNT_OF(neighbor_ids); side += 1) ghost->neighbor_ids[side] = neighbor_ids[side];
            ghost->axis_of_neighbors = parent_before >= 0 ? ui__child_axis(&before.boxes[parent_before]) : ui_X;
            ghost->partner_id = 0;
            ghost->shell_radius = 0;
            ghost->has_outline = false;
            ghost->is_panel = is_panel;
            ghost->parent_id = is_panel ? 0 : before.ids[parent_before];
            ghost->box_count = copied_count;
            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) ghost->parent_position_at_rest[axis] = parent_before >= 0 ? before.boxes[parent_before].rectangle.position[axis] : 0;
            if (is_panel) {
                ghost->panel = *panel_before;
                ghost->panel.only_fades = only_fades;
            }
            ghost->strings[0] = 0;
            u32 string_bytes_used = 1;
            for (int j = 0; j < copied_count; j += 1) {
                ui_Box *copy = &ghost->boxes[j];
                *copy = before.boxes[copied[j]];
                ghost->parents[j] = j > 0 ? copy_from_before[before.parents[copied[j]]] - 1 : -1;
                bool is_panel_box = is_panel && before.index_from_box_slot[panel_before->box - ui->boxes] == copied[j];
                if (is_panel_box) ghost->panel.box = copy;
                ui_Box **links[] = { &copy->parent, &copy->previous_sibling, &copy->next_sibling, &copy->first_child, &copy->last_child };
                for (u32 k = 0; k < COUNT_OF(links); k += 1) {
                    i32 linked = *links[k] != 0 ? before.index_from_box_slot[*links[k] - ui->boxes] : -1;
                    bool is_copied = linked >= root && copy_from_before[linked] > 0;
                    *links[k] = is_copied ? &ghost->boxes[copy_from_before[linked] - 1] : 0;
                }
                if ((Base_UI_Draw)(copy->user_data & 0xff) == Base_UI_Draw_SCROLL_FADE) copy->user_data = 0;
                copy->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
                u32 string_bytes = copy->display_string != 0 ? (u32)cstring_length(copy->display_string) + 1 : 0;
                bool string_fits = string_bytes > 0 && string_bytes_used + string_bytes <= GHOST_STRING_BYTES;
                if (string_fits) memcpy(ghost->strings + string_bytes_used, copy->display_string, string_bytes);
                copy->display_string = string_fits ? ghost->strings + string_bytes_used : ghost->strings;
                if (!string_fits) copy->text_cut_length = -1;
                if (string_fits) string_bytes_used += string_bytes;
            }
            if (is_panel) ghost->panel.layer = &ghost->boxes[0];
            if (!is_panel) animate_start(&base_ui__animations, ghost->id ^ (u64)FADE_ID_BITS, 1.f, 0, motion->fade_out);
        }
    }

    for (int i = 0; i < live_count; i += 1) {
        bool is_new = layout_steps && can_fade && before_from_live[i] < 0 && parents[i] >= 0 && !(ui->draw_order[i]->flags & ui_Flag_FLOATING);
        bool enters = is_new && before_from_live[parents[i]] >= 0;
        f32 opacity_before_entering = animate_get(&base_ui__animations, ids[i] ^ (u64)FADE_ID_BITS, 0);
        if (enters) animate_start(&base_ui__animations, ids[i] ^ (u64)FADE_ID_BITS, 0, 1.f, motion->fade_in);

        Ghost *partner = 0;
        const ui_Box *box = ui->draw_order[i];
        for (u32 j = 0; enters && can_glide && partner == 0 && j < GHOST_COUNT_MAX; j += 1) {
            const Ghost *ghost = &ghosts[j];
            bool may_pair = ghost->box_count > 0 && !ghost->is_panel && ghost->partner_id == 0;
            bool shares_parent = may_pair && ghost->parent_id == ids[parents[i]];
            bool is_same_box = ghost->id == ids[i];
            bool shares_hash = shares_parent && !is_same_box && box->shared_hash != 0 && ghost->boxes[0].shared_hash == box->shared_hash;
            if (shares_hash) partner = &ghosts[j];
        }
        bool moves_bare_text = partner != 0 && (box->flags & ui_Flag_DRAW_TEXT) && !(box->flags & ui_Flag_DRAW_BACKGROUND);
        for (int j = parents[i] + 1; moves_bare_text && partner != 0 && j < live_count; j += 1) {
            const ui_Box *other = ui->draw_order[j];
            bool is_bare_text = (other->flags & ui_Flag_DRAW_TEXT) && !(other->flags & ui_Flag_DRAW_BACKGROUND) && !(other->flags & ui_Flag_FLOATING);
            bool may_cross = is_bare_text && j != i && other->parent != 0 && base_ui__box_is_inside(ui->draw_order[j], ui->draw_order[parents[i]]);
            bool is_on_own_background = may_cross && other->parent != box->parent && (other->parent->flags & ui_Flag_DRAW_BACKGROUND);
            may_cross = may_cross && !is_on_own_background;
            for (ui_Axis axis = 0; may_cross && axis < ui_Axis_COUNT; axis += 1) {
                f32 old_position = partner->boxes[0].rectangle.position[axis] - partner->parent_position_at_rest[axis] + ui->draw_order[parents[i]]->rectangle.position[axis];
                f32 path_start = MIN(old_position, box->rectangle.position[axis]);
                f32 path_end = MAX(old_position + partner->boxes[0].rectangle.size[axis], box->rectangle.position[axis] + box->rectangle.size[axis]);
                f32 other_start = other->rectangle.position[axis];
                f32 other_end = other_start + other->rectangle.size[axis];
                static const f32 touch_allowed = 1.f;
                may_cross = other_start < path_end - touch_allowed && other_end > path_start + touch_allowed;
            }
            if (may_cross) partner = 0;
        }
        f32 deltas[ui_Side_COUNT] = {0};
        for (ui_Axis axis = 0; partner != 0 && axis < ui_Axis_COUNT; axis += 1) {
            f32 start = box->rectangle.position[axis] - ui->draw_order[parents[i]]->rectangle.position[axis];
            f32 partner_start = partner->boxes[0].rectangle.position[axis] - partner->parent_position_at_rest[axis];
            deltas[ui_side_start(axis)] = partner_start - start;
            bool is_icon = (Base_UI_Draw)(box->user_data & 0xff) == Base_UI_Draw_ICON;
            bool partner_is_icon = (Base_UI_Draw)(partner->boxes[0].user_data & 0xff) == Base_UI_Draw_ICON;
            bool keeps_size = is_icon != partner_is_icon;
            f32 size_change = partner->boxes[0].rectangle.size[axis] - box->rectangle.size[axis];
            if (keeps_size && axis == ui_Y) deltas[ui_side_start(axis)] += 0.5f * size_change;
            deltas[ui_side_end(axis)] = deltas[ui_side_start(axis)] + (keeps_size ? 0 : size_change);
        }
        if (partner != 0) {
            f32 at_rest[ui_Side_COUNT] = {0};
            animate_start_floats(&base_ui__animations, ids[i] ^ (u64)GLIDE_ID_BITS, (int)ui_Side_COUNT, deltas, at_rest, motion->glide);
            f32 partner_targets[ui_Side_COUNT] = {0};
            for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) partner_targets[side] = -deltas[side];
            animate_start_floats(&base_ui__animations, partner->id ^ (u64)GLIDE_ID_BITS, (int)ui_Side_COUNT, at_rest, partner_targets, motion->glide);

            f32 moved[ui_Axis_COUNT] = { -deltas[ui_Side_LEFT], -deltas[ui_Side_TOP] };
            bool shares_text = false;
            bool shares_content = false;
            const ui_Box *box_parent = ui->draw_order[parents[i]];
            for (int j = i; j < live_count && !shares_text; j += 1) {
                const ui_Box *leaf = ui->draw_order[j];
                bool leaf_is_seen = leaf->clip_rectangle.size[ui_X] > 0 && leaf->clip_rectangle.size[ui_Y] > 0;
                bool may_match = leaf->shared_hash != 0 && leaf_is_seen && base_ui__box_is_inside(ui->draw_order[j], ui->draw_order[i]);
                const ui_Box *old = 0;
                for (int k = 0; may_match && old == 0 && k < partner->box_count; k += 1) {
                    const ui_Box *candidate = &partner->boxes[k];
                    bool candidate_is_seen = candidate->clip_rectangle.size[ui_X] > 0 && candidate->clip_rectangle.size[ui_Y] > 0;
                    if (candidate_is_seen && candidate->shared_hash == leaf->shared_hash) old = candidate;
                }
                bool both_are_icons = old != 0 && (Base_UI_Draw)(leaf->user_data & 0xff) == Base_UI_Draw_ICON && (Base_UI_Draw)(old->user_data & 0xff) == Base_UI_Draw_ICON;
                bool both_have_text = old != 0 && (leaf->flags & ui_Flag_DRAW_TEXT) && (old->flags & ui_Flag_DRAW_TEXT);
                f32 text_before_shared[2] = {0};
                if (both_have_text) {
                    const char *strings[2] = { leaf->display_string, old->display_string };
                    bool leaf_is_longer = cstring_length(strings[0]) > cstring_length(strings[1]);
                    String longer = string_from_cstring(strings[leaf_is_longer ? 0 : 1]);
                    String shorter = string_from_cstring(strings[leaf_is_longer ? 1 : 0]);
                    for (u64 start = 0; !shares_text && shorter.count > 0 && start <= longer.count - shorter.count; start += 1) {
                        bool starts_word = start == 0 || longer.data[start - 1] == ' ';
                        u64 end = start + shorter.count;
                        bool ends_word = end == longer.count || longer.data[end] == ' ';
                        shares_text = starts_word && ends_word && memcmp(longer.data + start, shorter.data, (size_t)shorter.count) == 0;
                        if (shares_text && start > 0) {
                            Scratch scratch = scratch_begin(platform->frame_arena);
                            char *words_before = arena_make(scratch.arena, (size_t)start + 1, char);
                            memcpy(words_before, longer.data, (size_t)start);
                            ui_Text_Measurement measurement = base_ui_measure_text(ui, words_before, leaf_is_longer ? leaf->style : old->style, 0);
                            text_before_shared[leaf_is_longer ? 0 : 1] = measurement.size[ui_X];
                            scratch_end(scratch);
                        }
                    }
                }
                bool is_first_icon = both_are_icons && !shares_content;
                bool moves_with_leaf = shares_text || is_first_icon;
                for (ui_Axis axis = 0; moves_with_leaf && axis < ui_Axis_COUNT; axis += 1) {
                    f32 place = leaf->rectangle.position[axis] + 0.5f * leaf->rectangle.size[axis];
                    f32 old_place = old->rectangle.position[axis] + 0.5f * old->rectangle.size[axis];
                    if (shares_text) {
                        place = leaf->text_position[axis] + (axis == ui_X ? text_before_shared[0] : 0);
                        old_place = old->text_position[axis] + (axis == ui_X ? text_before_shared[1] : 0);
                    }
                    moved[axis] = place - box_parent->rectangle.position[axis] - old_place + partner->parent_position_at_rest[axis];
                }
                shares_content = shares_content || moves_with_leaf;
            }

            const ui_Box *old_root = &partner->boxes[0];
            bool old_has_filled_child = old_root->first_child != 0 && (old_root->first_child->flags & ui_Flag_DRAW_BACKGROUND);
            bool old_is_shell = !!(old_root->flags & ui_Flag_DRAW_BACKGROUND);
            bool old_covers = old_is_shell || old_has_filled_child;
            bool box_has_filled_child = box->first_child != 0 && (box->first_child->flags & ui_Flag_DRAW_BACKGROUND);
            bool box_is_shell = !!(box->flags & ui_Flag_DRAW_BACKGROUND);
            bool box_covers = box_is_shell || box_has_filled_child;
            bool share_shell = old_covers && box_covers;
            if (share_shell && !box_is_shell) {
                const ui_Box *outlined = old_is_shell ? old_root : box->first_child;
                partner->has_outline = !!(outlined->flags & ui_Flag_DRAW_BORDER);
                partner->outline = (ui_Box){ .flags = ui_Flag_DRAW_BORDER, .style = outlined->style };
                partner->outline.style.border_color = base_ui_theme->colors[Base_UI_Color_PUSH_BUTTON_BORDER];
            }
            if (share_shell) partner->shell_radius = box_is_shell ? box->style.border_radius : old_root->style.border_radius;
            partner->partner_id = ids[i];
            bool moves_together = shares_content || share_shell;
            if (moves_together) {
                f32 content_at_rest[ui_Axis_COUNT] = {0};
                f32 content_from[ui_Axis_COUNT] = { -moved[ui_X], -moved[ui_Y] };
                animate_start_floats(&base_ui__animations, ids[i] ^ (u64)CONTENT_ID_BITS, (int)ui_Axis_COUNT, content_from, content_at_rest, motion->glide);
                animate_start_floats(&base_ui__animations, partner->id ^ (u64)CONTENT_ID_BITS, (int)ui_Axis_COUNT, content_at_rest, moved, motion->glide);
            }
            bool box_is_solid = share_shell || shares_text;
            if (box_is_solid) {
                animate_stop(&base_ui__animations, ids[i] ^ (u64)FADE_ID_BITS);
                animate_stop(&base_ui__animations, partner->id ^ (u64)FADE_ID_BITS);
                f32 seen_before = opacity_before_entering;
                animate_start(&base_ui__animations, partner->id ^ (u64)FADE_ID_BITS, 1.f - seen_before, 0, motion->fade_out);
            }
        }
    }

    for (u32 i = 0; i < GHOST_COUNT_MAX; i += 1) {
        bool is_live_again = false;
        Ghost *ghost = &ghosts[i];
        bool parent_is_live = ghost->is_panel;
        for (int j = 0; j < live_count; j += 1) {
            is_live_again = is_live_again || ids[j] == ghost->id;
            parent_is_live = parent_is_live || ids[j] == ghost->parent_id;
        }
        if (ghost->is_panel) {
            is_live_again = false;
            for (u32 j = 0; j < live_panel_count; j += 1) {
                bool is_same_and_visible = base_ui__panels[j].id == ghost->id && base_ui__panels[j].is_visible;
                is_live_again = is_live_again || is_same_and_visible;
            }
        }
        u64 animation_id = ghost->id ^ (ghost->is_panel ? (u64)GROWTH_ID_BITS : (u64)FADE_ID_BITS);
        bool has_faded = animate_find(&base_ui__animations, animation_id) == 0;
        bool shell_glides = ghost->shell_radius > 0 && animate_find(&base_ui__animations, ghost->id ^ (u64)GLIDE_ID_BITS) != 0;
        has_faded = has_faded && !shell_glides;
        bool ends = is_live_again || has_faded || !parent_is_live;
        if (ends) ghost->box_count = 0;
    }

    before.box_count = live_count;
    memcpy(before.ids, ids, (size_t)live_count * sizeof ids[0]);
    memcpy(before.parents, parents, (size_t)live_count * sizeof parents[0]);
    memcpy(before.strings, ui->display_string_buffer, (size_t)ui->display_string_used);
    memset(before.index_from_box_slot, 0xff, sizeof before.index_from_box_slot);
    memset(before.index_from_id_slot, 0, sizeof before.index_from_id_slot);
    size_t string_bytes_used = (size_t)ui->display_string_used;
    for (int i = 0; i < live_count; i += 1) {
        const ui_Box *box = ui->draw_order[i];
        before.boxes[i] = *box;
        before.index_from_box_slot[box - ui->boxes] = i;
        bool string_is_in_buffer = box->display_string >= ui->display_string_buffer && box->display_string < ui->display_string_buffer + sizeof ui->display_string_buffer;
        if (string_is_in_buffer) before.boxes[i].display_string = before.strings + (box->display_string - ui->display_string_buffer);
        else if (box->display_string != 0) {
            size_t string_bytes = (size_t)cstring_length(box->display_string) + 1;
            bool string_fits = string_bytes_used + string_bytes <= sizeof before.strings;
            before.boxes[i].display_string = string_fits ? before.strings + string_bytes_used : "";
            if (string_fits) {
                memcpy(before.strings + string_bytes_used, box->display_string, string_bytes);
                string_bytes_used += string_bytes;
            } else before.boxes[i].text_cut_length = -1;
        }
        u32 id_slot = (u32)(ids[i] >> 40) & (ID_SLOT_COUNT - 1);
        for (u32 probe = 0; before.index_from_id_slot[id_slot] != 0 && probe < ID_SLOT_COUNT; probe += 1) id_slot = (id_slot + 1) & (ID_SLOT_COUNT - 1);
        before.index_from_id_slot[id_slot] = (u16)(i + 1);
    }
    before.scale = ui->scale;
    for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) before.window_size[axis] = ui->window_size[axis];
    before.panel_count = live_panel_count;
    memcpy(before.panels, base_ui__panels, sizeof before.panels);

    ui_Box *held_box = ui->held_box;
    Base_UI_Draw held_draw = held_box != 0 ? (Base_UI_Draw)(held_box->user_data & 0xff) : 0;
    bool held_box_is_slider = held_draw == Base_UI_Draw_SLIDER;
    bool held_box_follows_finger = held_box != 0 && (held_box->flags & ui_Flag_KEEPS_FINGER) && !held_box_is_slider;
    bool leans = motion->lean_distance_max > 0 && held_box != 0 && !held_box_follows_finger && !ui->finger_scrolls;
    i32 held_index = leans ? live_from_box_slot[held_box - ui->boxes] : 0;
    leans = leans && held_index < live_count && ui->draw_order[held_index] == held_box;
    bool held_box_is_panel = false;
    bool held_box_is_sheet = false;
    for (u32 i = 0; i < live_panel_count; i += 1) if (base_ui__panels[i].box == held_box) {
        held_box_is_panel = true;
        held_box_is_sheet = base_ui__panels[i].kind == Base_UI_Panel_Kind_SHEET;
    }
    bool held_box_is_control = leans && base_ui__box_material_kind(held_box) != Base_UI_Material_Kind_NONE && held_draw != Base_UI_Draw_SEGMENT;
    bool held_box_is_pressable = leans && held_box->key_hash == base_ui__pressable_key_hash_held && !held_box->parent->finger_slides_inside;
    bool held_box_may_lean = held_box_is_panel || held_box_is_control || held_box_is_slider || held_box_is_pressable;
    leans = leans && held_box_may_lean;
    u64 leaning_id = leans ? ids[held_index] : 0;
    static struct {
        u64 id;
        f32 shown[ui_Side_COUNT];
        f32 targets[ui_Side_COUNT];
    } lean;
    bool lean_ends = lean.id != 0 && lean.id != leaning_id;
    if (lean_ends) {
        if (motion->lean_release.spring_duration_seconds > 0) {
            f32 at_rest[ui_Side_COUNT] = {0};
            animate_start_floats(&base_ui__animations, lean.id ^ (u64)LEAN_ID_BITS, (int)ui_Side_COUNT, lean.shown, at_rest, motion->lean_release);
        } else animate_stop(&base_ui__animations, lean.id ^ (u64)LEAN_ID_BITS);
        lean.id = 0;
    }
    if (leans) {
        if (lean.id == 0) {
            memset(lean.shown, 0, sizeof lean.shown);
            memset(lean.targets, 0, sizeof lean.targets);
        }
        lean.id = leaning_id;
        f32 distance_max = held_box_is_panel ? motion->lean_distance_max_of_panel : motion->lean_distance_max;
        f32 pulls[ui_Axis_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 finger = ui_mouse_position(ui)[axis];
            f32 pulled_from = ui->mouse_position_at_press[axis];
            if (held_box_is_slider) {
                f32 start = held_box->rectangle.position[axis];
                f32 end = start + held_box->rectangle.size[axis];
                pulled_from = axis == ui__child_axis(held_box) ? CLAMP(finger, start, end) : finger;
            }
            bool shows_gap_at_window_edge = held_box_is_sheet && axis == ui_X;
            if (!shows_gap_at_window_edge) {
                f32 pull = motion->lean_per_distance * (finger - pulled_from);
                pulls[axis] = pull / (1.f + fabsf(pull) / distance_max);
            }
        }
        f32 targets[ui_Side_COUNT] = {0};
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            f32 trailing_edge_part = held_box_is_slider ? 0 : motion->lean_trailing_edge;
            ui_Axis cross_axis = axis == ui_X ? ui_Y : ui_X;
            f32 squeeze = held_box_is_panel ? 0 : motion->lean_squeeze * fabsf(pulls[cross_axis]);
            f32 pull = pulls[axis];
            targets[ui_side_start(axis)] = (pull < 0 ? pull : trailing_edge_part * pull) + squeeze;
            targets[ui_side_end(axis)] = (pull > 0 ? pull : trailing_edge_part * pull) - squeeze;
            if (held_box_is_panel) targets[ui_side_start(axis)] = targets[ui_side_end(axis)] = pull;
            if (held_box_is_sheet) targets[ui_side_end(axis)] = MAX(pull, 0);
        }
        bool target_is_far = false;
        for (ui_Side side = 0; side < ui_Side_COUNT; side += 1) target_is_far = target_is_far || fabsf(lean.targets[side] - targets[side]) > motion->lean_follow.settle_distance;
        if (target_is_far) {
            memcpy(lean.targets, targets, sizeof lean.targets);
            animate_start_floats(&base_ui__animations, leaning_id ^ (u64)LEAN_ID_BITS, (int)ui_Side_COUNT, lean.shown, targets, motion->lean_follow);
        }
        animate_get_floats(&base_ui__animations, leaning_id ^ (u64)LEAN_ID_BITS, (int)ui_Side_COUNT, lean.targets, lean.shown);
    }

    enum { FRONT_EDGE_ID_BITS = 0x66726f6e, BACK_EDGE_ID_BITS = 0x6261636b };
    typedef struct {
        u64 parent_id;
        u64 selected_id;
        f32 edges_at_rest[2];
        f32 shown[2];
        f32 targets[2];
        i32 selected_index;
        i32 unselected_index;
        i32 last_index;
        ui_Axis axis;
        bool is_apart;
        bool is_drawn_below;
    } Selection;
    static struct {
        Selection selections[BASE_UI_MOVING_SELECTION_COUNT_MAX];
        u32 count;
    } selections_before;
    Selection *selections = arena_make(platform->frame_arena, BASE_UI_MOVING_SELECTION_COUNT_MAX, Selection);
    u32 selection_count = 0;
    u32 registered_selection_count = motion->selection_front_edge.spring_duration_seconds > 0 ? base_ui__moving_selection_count : 0;
    bool selection_is_apart = false;
    int selection_box_count = 0;
    for (u32 i = 0; i < registered_selection_count; i += 1) {
        const ui_Box *selected = base_ui__moving_selections[i];
        u32 selected_in_parent_count = 0;
        for (u32 j = 0; j < registered_selection_count; j += 1) selected_in_parent_count += base_ui__moving_selections[j]->parent == selected->parent;
        const ui_Box *unselected = 0;
        i32 selected_index = live_from_box_slot[selected - ui->boxes];
        bool is_live = selected_index < live_count && ui->draw_order[selected_index] == selected && parents[selected_index] >= 0;
        u32 sibling_count = is_live ? UI_MAX_BOX_SLOTS : 0;
        const ui_Box *sibling = is_live ? selected->parent->first_child : 0;
        for (u32 j = 0; unselected == 0 && sibling != 0 && j < sibling_count; j += 1) {
            if (base_ui__selection_may_move_over(sibling, selected)) unselected = sibling;
            sibling = sibling->next_sibling;
        }
        bool may_move = is_live && selected_in_parent_count == 1 && unselected != 0;
        i32 unselected_index = may_move ? live_from_box_slot[unselected - ui->boxes] : live_count;
        may_move = may_move && unselected_index < live_count && ui->draw_order[unselected_index] == unselected;
        if (may_move) {
            Selection *selection = &selections[selection_count];
            selection_count += 1;
            ui_Box *parent = selected->parent;
            ui_Axis axis = ui__child_axis(parent);
            f32 start = selected->rectangle.position[axis] - parent->rectangle.position[axis];
            *selection = (Selection){
                .parent_id = ids[parents[selected_index]],
                .selected_id = ids[selected_index],
                .edges_at_rest = { start, start + selected->rectangle.size[axis] },
                .selected_index = selected_index,
                .unselected_index = unselected_index,
                .axis = axis,
                .is_drawn_below = !(unselected->flags & ui_Flag_DRAW_BACKGROUND) && unselected->style.fg_color == selected->style.fg_color,
            };
            i32 last_index = parents[selected_index];
            while (last_index + 1 < live_count && base_ui__box_is_inside(ui->draw_order[last_index + 1], parent)) last_index += 1;
            selection->last_index = last_index;

            const Selection *selection_before = 0;
            u32 count_before = selections_before.count;
            for (u32 j = 0; j < count_before; j += 1) if (selections_before.selections[j].parent_id == selection->parent_id) selection_before = &selections_before.selections[j];
            f32 pull = 0;
            bool finger_is_down = motion->selection_pull_max > 0 && platform->frame.mouse_down[App_Mouse_Button_LEFT] && !ui->finger_scrolls;
            bool finger_holds_child = ui->held_box != 0 && ui->held_box->parent == parent;
            bool is_menu_row = !(selected->flags & ui_Flag_CLICKABLE);
            bool finger_is_inside = is_menu_row ? base_ui__box_contains_point(parent, ui_mouse_position(ui)) : finger_holds_child;
            bool is_held = finger_is_down && finger_is_inside;
            if (is_held) {
                f32 middle = selected->rectangle.position[axis] + 0.5f * selected->rectangle.size[axis];
                f32 pull_asked = motion->selection_pull_per_distance * (ui_mouse_position(ui)[axis] - middle);
                pull = pull_asked / (1.f + fabsf(pull_asked) / motion->selection_pull_max);
            }
            f32 parent_size = parent->rectangle.size[axis];
            u64 edge_ids[2] = { selection->parent_id ^ (u64)FRONT_EDGE_ID_BITS, selection->parent_id ^ (u64)BACK_EDGE_ID_BITS };
            bool selection_changes = selection_before != 0 && selection_before->selected_id != selection->selected_id;
            bool moves_forward = selection_changes && selection_before->edges_at_rest[0] < start;
            for (u32 edge = 0; edge < 2; edge += 1) {
                f32 target_before = selection_before != 0 ? selection_before->targets[edge] : 0;
                animate_Animation *animation = animate_find(&base_ui__animations, edge_ids[edge]);
                f32 shown = animation != 0 ? animation->values[0] : target_before;
                if (selection_changes) {
                    f32 shift = selection_before->edges_at_rest[edge] - selection->edges_at_rest[edge];
                    shown += shift;
                    if (animation != 0) animation->values[0] += shift;
                }
                bool is_front_edge = moves_forward == (edge == 1);
                animate_Curve curve = is_front_edge ? motion->selection_front_edge : motion->selection_back_edge;
                bool keeps_curve = animation != 0 && !selection_changes;
                if (keeps_curve) curve = animation->curve;
                f32 target = is_held ? CLAMP(selection->edges_at_rest[edge] + pull, 0, parent_size) - selection->edges_at_rest[edge] : 0;
                bool target_moves = selection_changes || fabsf(target - target_before) > curve.settle_distance;
                if (!target_moves) target = target_before;
                selection->targets[edge] = target;
                if (target_moves) animate_start_floats(&base_ui__animations, edge_ids[edge], 1, &shown, &target, curve);
                animate_get_floats(&base_ui__animations, edge_ids[edge], 1, &target, &selection->shown[edge]);
            }
            selection->is_apart = fabsf(selection->shown[0]) + fabsf(selection->shown[1]) > motion->selection_front_edge.settle_distance;
            if (selection->is_apart) selection_box_count += 2 + selection->last_index - parents[selected_index];
            selection_is_apart = selection_is_apart || selection->is_apart;
        }
    }
    selections_before.count = selection_count;
    memcpy(selections_before.selections, selections, sizeof selections_before.selections);

    int render_capacity = live_count + selection_box_count;
    bool has_ghosts = false;
    for (u32 i = 0; i < GHOST_COUNT_MAX; i += 1) {
        render_capacity += ghosts[i].box_count + 1;
        has_ghosts = has_ghosts || ghosts[i].box_count > 0;
    }
    ui_Box **render_order = arena_make(platform->frame_arena, (size_t)render_capacity + 1, ui_Box *);
    u64 *render_ids = arena_make(platform->frame_arena, (size_t)render_capacity + 1, u64);
    i32 *render_parents = arena_make(platform->frame_arena, (size_t)render_capacity + 1, i32);
    i32 *render_from_live = arena_make(platform->frame_arena, (size_t)live_count + 1, i32);
    Ghost **render_ghosts = arena_make(platform->frame_arena, (size_t)render_capacity + 1, Ghost *);
    i32 first_panel_index = live_count;
    for (u32 i = 0; i < live_panel_count; i += 1) {
        if (base_ui__panels[i].is_visible) {
            i32 layer_index = live_from_box_slot[base_ui__panels[i].layer - ui->boxes];
            first_panel_index = MIN(first_panel_index, layer_index);
        }
    }
    i32 ghost_places[GHOST_COUNT_MAX] = {0};
    i32 ghost_parents[GHOST_COUNT_MAX] = {0};
    for (u32 j = 0; has_ghosts && j < GHOST_COUNT_MAX; j += 1) {
        ghost_places[j] = ghost_parents[j] = -1;
        const Ghost *ghost = &ghosts[j];
        bool is_among_boxes = ghost->box_count > 0 && !ghost->is_panel;
        for (int i = 0; is_among_boxes && i < live_count; i += 1) {
            if (ids[i] == ghost->parent_id) ghost_places[j] = ghost_parents[j] = i;
            if (ghost->partner_id != 0 && ids[i] == ghost->partner_id) {
                int last = i;
                while (last + 1 < live_count && base_ui__box_is_inside(ui->draw_order[last + 1], ui->draw_order[i])) last += 1;
                ghost_places[j] = last;
            }
        }
    }
    int render_count = 0;
    Selection **render_selections = arena_make(platform->frame_arena, (size_t)render_capacity + 1, Selection *);
    Selection **selection_from_live = arena_make(platform->frame_arena, (size_t)live_count + 1, Selection *);
    ui_Box *selection_copies = arena_make(platform->frame_arena, (size_t)selection_box_count + 1, ui_Box);
    int selection_copy_count = 0;
    for (int i = 0; i <= live_count; i += 1) {
        for (u32 j = 0; selection_is_apart && j < selection_count; j += 1) {
            Selection *selection = &selections[j];
            const ui_Box *selected = ui->draw_order[selection->selected_index];
            const ui_Box *unselected = ui->draw_order[selection->unselected_index];
            i32 parent_index = parents[selection->selected_index];
            bool is_selected_part = selection->is_apart && i < live_count && base_ui__box_is_inside(ui->draw_order[i], ui->draw_order[selection->selected_index]);
            if (is_selected_part) selection_from_live[i] = selection;
            bool goes_here = selection->is_apart && i == (selection->is_drawn_below ? parent_index + 1 : selection->last_index + 1);
            if (goes_here) {
                ui_Box *shape = &selection_copies[selection_copy_count];
                selection_copy_count += 1;
                *shape = *selected;
                shape->flags &= ~(ui_Flags)(ui_Flag_DRAW_TEXT | ui_Flag_FOCUSED);
                shape->first_child = shape->last_child = 0;
                shape->rectangle.position[selection->axis] += selection->shown[0];
                shape->rectangle.size[selection->axis] = MAX(shape->rectangle.size[selection->axis] + selection->shown[1] - selection->shown[0], 0);
                bool draws_shape = !(unselected->flags & ui_Flag_DRAW_BACKGROUND);
                if (!draws_shape) shape->flags &= ~(ui_Flags)(UI_FLAG_ANY_VISIBLE);
                render_order[render_count] = shape;
                render_parents[render_count] = render_from_live[parent_index];
                render_count += 1;

                int first_copied = selection->is_drawn_below ? selection->last_index + 1 : parent_index + 1;
                i32 *copy_from_live = arena_make(platform->frame_arena, (size_t)(selection->last_index + 1 - parent_index) + 1, i32);
                i32 *render_from_copied = arena_make(platform->frame_arena, (size_t)(selection->last_index + 1 - parent_index) + 1, i32);
                int last_copied = selection->last_index;
                for (int k = first_copied; k <= last_copied; k += 1) {
                    const ui_Box *original = ui->draw_order[k];
                    bool is_peer = k == selection->selected_index || base_ui__selection_may_move_over(original, selected);
                    is_peer = is_peer && parents[k] == parent_index;
                    if (is_peer) {
                        f32 start = original->rectangle.position[selection->axis];
                        f32 end = start + original->rectangle.size[selection->axis];
                        is_peer = start < shape->rectangle.position[selection->axis] + shape->rectangle.size[selection->axis] && end > shape->rectangle.position[selection->axis];
                    }
                    bool parent_is_copied = parents[k] > parent_index && copy_from_live[parents[k] - parent_index] > 0;
                    if (is_peer || parent_is_copied) {
                        ui_Box *copy = &selection_copies[selection_copy_count];
                        selection_copy_count += 1;
                        *copy = *original;
                        copy->flags &= ~(ui_Flags)ui_Flag_FOCUSED;
                        copy_from_live[k - parent_index] = selection_copy_count;
                        render_from_copied[k - parent_index] = render_count;
                        if (is_peer) {
                            copy->user_data = selected->user_data;
                            ui_Flags look_flags = ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
                            copy->flags = (copy->flags & ~look_flags) | (draws_shape ? 0 : selected->flags & look_flags);
                            copy->style.bg_color = selected->style.bg_color;
                            copy->style.border_color = selected->style.border_color;
                            copy->style.border_width = selected->style.border_width;
                            copy->style.text_double_color = selected->style.text_double_color;
                        } else copy->parent = &selection_copies[copy_from_live[parents[k] - parent_index] - 1];
                        if (copy->style.fg_color == unselected->style.fg_color) copy->style.fg_color = selected->style.fg_color;
                        render_order[render_count] = copy;
                        render_parents[render_count] = is_peer ? render_from_live[parent_index] : render_from_copied[parents[k] - parent_index];
                        render_selections[render_count] = selection;
                        render_count += 1;
                    }
                }
            }
        }
        if (i < live_count) {
            render_order[render_count] = ui->draw_order[i];
            render_ids[render_count] = ids[i];
            render_parents[render_count] = parents[i] >= 0 ? render_from_live[parents[i]] : -1;
            render_from_live[i] = render_count;
            render_count += 1;
        }
        for (u32 j = 0; has_ghosts && j < GHOST_COUNT_MAX; j += 1) {
            int first_of_ghost = render_count;
            Ghost *ghost = &ghosts[j];
            int panel_index = ghost->panel.only_fades ? first_panel_index - 1 : live_count;
            bool goes_here = ghost->is_panel ? i == panel_index : i < live_count && ghost_places[j] == i;
            int added_count = goes_here ? ghost->box_count : 0;
            for (int k = 0; k < added_count; k += 1) {
                render_order[render_count] = &ghost->boxes[k];
                render_ids[render_count] = k == 0 ? ghost->id : 0;
                i32 parent_of_root = ghost->is_panel ? -1 : render_from_live[ghost_parents[j]];
                render_parents[render_count] = k == 0 ? parent_of_root : first_of_ghost + ghost->parents[k];
                render_ghosts[render_count] = ghost;
                render_count += 1;
            }
            if (added_count > 0) ghost->boxes[0].parent = ghost->is_panel ? ui->root : ui->draw_order[ghost_parents[j]];
            if (added_count > 0 && ghost->has_outline) {
                ghost->outline.parent = ghost->boxes[0].parent;
                render_order[render_count] = &ghost->outline;
                render_parents[render_count] = render_from_live[ghost_parents[j]];
                render_ghosts[render_count] = ghost;
                render_count += 1;
            }
        }
    }

    f32 window_light_kept = 1.f;
    for (u32 i = 0; i < live_panel_count; i += 1) {
        const Base_UI_Panel *panel = &base_ui__panels[i];
        bool dims_window = panel->is_visible && panel->layer != panel->box && (panel->layer->flags & ui_Flag_DRAW_BACKGROUND);
        if (dims_window) {
            f32 growth = animate_get(&base_ui__animations, panel->id ^ (u64)GROWTH_ID_BITS, 1.f);
            window_light_kept *= 1.f - (f32)(panel->layer->style.bg_color & 0xff) / 255.f * CLAMP(growth, 0, 1.f);
        }
    }
    bool moves = base_ui__animations.animation_count > 0 || has_ghosts || selection_is_apart || lean.id != 0;
    ui_Box *boxes_at_rest = 0;
    if (moves) {
        boxes_at_rest = arena_make(platform->frame_arena, (size_t)render_count + 1, ui_Box);
        ui_Box *selections_look = arena_make(platform->frame_arena, 2 * (size_t)selection_count + 1, ui_Box);
        for (u32 i = 0; i < selection_count; i += 1) {
            selections_look[2 * i] = *ui->draw_order[selections[i].selected_index];
            selections_look[2 * i + 1] = *ui->draw_order[selections[i].unselected_index];
        }
        V2 *content_offsets = arena_make(platform->frame_arena, (size_t)render_count + 1, V2);
        bool *is_in_moving_panel = arena_make(platform->frame_arena, (size_t)render_count + 1, bool);
        bool *is_in_overlay = arena_make(platform->frame_arena, (size_t)render_count + 1, bool);
        bool *is_covered = arena_make(platform->frame_arena, (size_t)render_count + 1, bool);
        bool *is_shell = arena_make(platform->frame_arena, (size_t)render_count + 1, bool);
        f32 *opacities = arena_make(platform->frame_arena, (size_t)render_count + 1, f32);
        typedef struct {
            f32 positions[2];
            bool is_set[2];
        } Bounds;
        Bounds *bounds = arena_make(platform->frame_arena, (size_t)live_count + 1, Bounds);
        for (int i = 0; i < live_count; i += 1) {
            const ui_Box *box = ui->draw_order[i];
            const animate_Animation *glide = box->parent != 0 ? animate_find(&base_ui__animations, ids[i] ^ (u64)GLIDE_ID_BITS) : 0;
            for (u32 side = 0; glide != 0 && side < COUNT_OF(bounds[0].positions); side += 1) {
                ui_Axis axis = ui__child_axis(box->parent);
                f32 moved = glide->values[side == 0 ? (int)ui_side_end(axis) : (int)ui_side_start(axis)];
                bool covers_neighbor = side == 0 ? moved > 0 : moved < 0;
                f32 edge = box->rectangle.position[axis] + moved + (side == 0 ? box->rectangle.size[axis] : 0);
                const ui_Box *neighbor = side == 0 ? box->next_sibling : box->previous_sibling;
                for (int j = 0; covers_neighbor && neighbor != 0 && j < UI_MAX_BOX_SLOTS; j += 1) {
                    i32 index = live_from_box_slot[neighbor - ui->boxes];
                    bool is_live = index < live_count && ui->draw_order[index] == neighbor && !(neighbor->flags & ui_Flag_FLOATING);
                    bool neighbor_glides = is_live && animate_find(&base_ui__animations, ids[index] ^ (u64)GLIDE_ID_BITS) != 0;
                    if (is_live && !neighbor_glides) {
                        bounds[index].positions[side] = edge;
                        bounds[index].is_set[side] = true;
                    }
                    if (neighbor_glides) neighbor = 0;
                    else neighbor = side == 0 ? neighbor->next_sibling : neighbor->previous_sibling;
                }
            }
        }
        for (int i = 0; i < render_count; i += 1) {
            ui_Box *box = render_order[i];
            boxes_at_rest[i] = *box;
            i32 parent = render_parents[i];
            i32 live_index = box >= ui->boxes && box < ui->boxes + UI_MAX_BOX_SLOTS ? live_from_box_slot[box - ui->boxes] : -1;
            const Selection *selection_left = live_index >= 0 ? selection_from_live[live_index] : 0;
            if (selection_left != 0) {
                const ui_Box *unselected = &selections_look[(selection_left - selections) * 2 + 1];
                bool is_root = live_index == selection_left->selected_index;
                if (is_root) {
                    box->user_data = unselected->user_data;
                    ui_Flags look_flags = ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER;
                    box->flags = (box->flags & ~look_flags) | (unselected->flags & look_flags);
                    box->style.bg_color = unselected->style.bg_color;
                    box->style.border_color = unselected->style.border_color;
                    box->style.border_width = unselected->style.border_width;
                    box->style.text_double_color = unselected->style.text_double_color;
                }
                const ui_Box *selected = &selections_look[(selection_left - selections) * 2];
                if (box->style.fg_color == selected->style.fg_color) box->style.fg_color = unselected->style.fg_color;
            }
            V2 offset = parent >= 0 ? content_offsets[parent] : (V2){0};
            const Ghost *ghost = render_ghosts[i];
            bool is_ghost_root = ghost != 0 && box == &ghost->boxes[0];
            if (is_ghost_root && parent >= 0) {
                offset.x += boxes_at_rest[parent].rectangle.position[ui_X] - ghost->parent_position_at_rest[ui_X];
                offset.y += boxes_at_rest[parent].rectangle.position[ui_Y] - ghost->parent_position_at_rest[ui_Y];
            }
            f32 content_offset[ui_Axis_COUNT] = { offset.x, offset.y };
            f32 edges[ui_Side_COUNT] = { [ui_Side_LEFT] = offset.x, [ui_Side_TOP] = offset.y, [ui_Side_RIGHT] = offset.x, [ui_Side_BOTTOM] = offset.y };

            u64 id = render_ids[i];
            const animate_Animation *glide = id != 0 ? animate_find(&base_ui__animations, id ^ (u64)GLIDE_ID_BITS) : 0;
            for (ui_Axis axis = 0; glide != 0 && axis < ui_Axis_COUNT; axis += 1) {
                edges[ui_side_start(axis)] += glide->values[(int)ui_side_start(axis)];
                edges[ui_side_end(axis)] += glide->values[(int)ui_side_end(axis)];
                content_offset[axis] += glide->values[(int)ui_side_start(axis)];
            }
            const animate_Animation *content = id != 0 ? animate_find(&base_ui__animations, id ^ (u64)CONTENT_ID_BITS) : 0;
            if (content != 0) {
                content_offset[ui_X] = offset.x + content->values[(int)ui_X];
                content_offset[ui_Y] = offset.y + content->values[(int)ui_Y];
            }
            const animate_Animation *leaning = id != 0 ? animate_find(&base_ui__animations, id ^ (u64)LEAN_ID_BITS) : 0;
            const f32 *lean_edges = leaning != 0 ? leaning->values : 0;
            if (id != 0 && id == lean.id) lean_edges = lean.shown;
            for (ui_Axis axis = 0; lean_edges != 0 && axis < ui_Axis_COUNT; axis += 1) {
                edges[ui_side_start(axis)] += lean_edges[ui_side_start(axis)];
                edges[ui_side_end(axis)] += lean_edges[ui_side_end(axis)];
                content_offset[axis] += 0.5f * (lean_edges[ui_side_start(axis)] + lean_edges[ui_side_end(axis)]);
            }
            f32 opacity = id != 0 ? animate_get(&base_ui__animations, id ^ (u64)FADE_ID_BITS, ghost != 0 ? 0 : 1.f) : 1.f;

            const Base_UI_Panel *panel = ghost != 0 && ghost->is_panel ? &ghost->panel : 0;
            for (u32 j = 0; ghost == 0 && panel == 0 && j < live_panel_count; j += 1) {
                const Base_UI_Panel *live_panel = &base_ui__panels[j];
                bool belongs = live_panel->box == box || live_panel->layer == box || live_panel->layer == box->parent;
                if (belongs && live_panel->is_visible) panel = live_panel;
            }
            if (is_ghost_root && panel != 0) opacity = 1.f;
            bool is_outline = ghost != 0 && box == &ghost->outline;
            if (is_outline) {
                box->rectangle = ghost->boxes[0].rectangle;
                edges[ui_Side_LEFT] = edges[ui_Side_TOP] = edges[ui_Side_RIGHT] = edges[ui_Side_BOTTOM] = 0;
            }
            bool is_panel_box = panel != 0 && panel->box == box;
            bool is_panel_layer = panel != 0 && !is_panel_box && panel->layer == box;
            bool is_beside_panel = panel != 0 && !is_panel_box && !is_panel_layer && panel->layer == box->parent && panel->layer != panel->box;
            f32 growth = 1.f;
            if (is_panel_box || is_panel_layer || is_beside_panel) growth = animate_get(&base_ui__animations, panel->id ^ (u64)GROWTH_ID_BITS, ghost != 0 ? 0 : 1.f);
            f32 growth_clamped = CLAMP(growth, 0, 1.f);
            if (is_panel_layer) {
                u32 alpha = box->style.bg_color & 0xff;
                box->style.bg_color = (box->style.bg_color & 0xffffff00u) | (u32)roundf((f32)alpha * growth_clamped);
                bool leaves_and_dims_window = ghost != 0 && (box->flags & ui_Flag_DRAW_BACKGROUND);
                if (leaves_and_dims_window) window_light_kept *= 1.f - (f32)alpha / 255.f * growth_clamped;
            }
            if (is_beside_panel) opacity *= growth_clamped;
            if (is_panel_box) {
                ui_Rectangle source = panel->source.rectangle;
                const ui_Box *source_box = panel->source.box;
                bool source_is_built = source_box != 0 && source_box->key_hash == panel->source.key_hash && source_box->frame_id == ui->frame_id;
                if (source_is_built) source = source_box->rectangle;
                bool grows = motion->panels_grow_from_source && !panel->only_fades;
                bool slides = grows && panel->kind == Base_UI_Panel_Kind_SHEET;
                bool grows_from_source = grows && !slides && panel->source.key_hash != 0;
                if (!slides) {
                    opacity *= grows_from_source ? MIN(growth_clamped / motion->panel_opaque_from_growth, 1.f) : growth_clamped;
                }
                bool rises = !slides && !grows_from_source && !panel->only_fades && panel->kind != Base_UI_Panel_Kind_MENU;
                f32 growth_left = 1.f - growth;
                ui_Rectangle rest = box->rectangle;
                for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                    f32 start = 0;
                    f32 end = 0;
                    f32 source_position = 0;
                    if (grows_from_source) {
                        start = growth_left * (source.position[axis] - rest.position[axis]);
                        end = growth_left * (source.position[axis] + source.size[axis] - rest.position[axis] - rest.size[axis]);
                        f32 source_middle = source.position[axis] + 0.5f * source.size[axis];
                        source_position = CLAMP((source_middle - rest.position[axis]) / MAX(rest.size[axis], 1.f), 0, 1.f);
                        bool shows_title_first = panel->kind == Base_UI_Panel_Kind_DIALOG;
                        if (shows_title_first) source_position = axis == ui_X ? 0.5f : 0;
                    }
                    if (growth_left < 0) {
                        f32 overshoot_max = motion->panel_overshoot_max;
                        start = CLAMP(start, -overshoot_max, overshoot_max);
                        end = CLAMP(end, -overshoot_max, overshoot_max);
                    }
                    if (slides && axis == ui_Y) start = end = MAX(growth_left, 0) * rest.size[ui_Y];
                    if (rises && axis == ui_Y) start = end = growth_left * motion->panel_rise_distance;
                    edges[ui_side_start(axis)] += start;
                    edges[ui_side_end(axis)] += end;
                    content_offset[axis] += start + (end - start) * source_position;
                }
                if (slides) edges[ui_Side_BOTTOM] = MAX(edges[ui_Side_BOTTOM], 0);
                if (grows_from_source) box->style.border_radius += (panel->source.radius - box->style.border_radius) * MAX(growth_left, 0);
            }

            for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
                f32 start = edges[ui_side_start(axis)];
                box->rectangle.position[axis] += start;
                f32 end = edges[ui_side_end(axis)];
                box->rectangle.size[axis] = MAX(box->rectangle.size[axis] + end - start, 0);
                f32 along_box = ui__alignment_fractions[box->style.child_alignment[axis]];
                box->text_position[axis] += content != 0 ? content_offset[axis] : start + (end - start) * along_box;
            }
            f32 shell_radius = ghost != 0 ? ghost->shell_radius : 0;
            for (u32 j = 0; content != 0 && ghost == 0 && j < GHOST_COUNT_MAX; j += 1) {
                bool is_partner = ghosts[j].box_count > 0 && ghosts[j].partner_id == id;
                if (is_partner) shell_radius = ghosts[j].shell_radius;
            }
            bool fills_background = !!(box->flags & ui_Flag_DRAW_BACKGROUND);
            bool may_be_shell = shell_radius > 0 || fills_background;
            is_shell[i] = content != 0 && may_be_shell;
            content_offsets[i] = (V2){ .x = content_offset[ui_X], .y = content_offset[ui_Y] };
            bool parent_is_in_moving_panel = parent >= 0 && is_in_moving_panel[parent];
            bool panel_moves = is_panel_box && animate_find(&base_ui__animations, panel->id ^ (u64)GROWTH_ID_BITS) != 0;
            is_in_moving_panel[i] = panel_moves || parent_is_in_moving_panel;
            if (box->parent != 0) {
                bool grandparent_is_in_moving_panel = parent >= 0 && render_parents[parent] >= 0 && is_in_moving_panel[render_parents[parent]];
                ui_Flags flags = box->flags;
                if (parent_is_in_moving_panel) box->flags &= ~(ui_Flags)ui_Flag_FLOATING;
                bool parent_is_panel_box = parent_is_in_moving_panel && !grandparent_is_in_moving_panel;
                bool fades_inside_parent = !is_panel_box && !is_panel_layer && opacity < 1.f && panel == 0;
                bool clips_to_parent = parent_is_panel_box || fades_inside_parent;
                if (clips_to_parent) box->flags |= ui_Flag_CLIP_TO_PARENT;
                ui__clip_from_parent(ui, box);
                box->flags = flags;
                const Selection *selection_over = render_selections[i];
                if (selection_over != 0) {
                    ui_Axis axis = selection_over->axis;
                    ui_Rectangle shown = box->clip_rectangle;
                    i32 row = render_from_live[parents[selection_over->selected_index]];
                    shown.position[axis] = render_order[row]->rectangle.position[axis] + selection_over->edges_at_rest[0] + selection_over->shown[0];
                    shown.size[axis] = MAX(selection_over->edges_at_rest[1] + selection_over->shown[1] - selection_over->edges_at_rest[0] - selection_over->shown[0], 0);
                    box->clip_rectangle = ui__rectangle_intersection(box->clip_rectangle, shown);
                }
                bool is_in_shell = parent >= 0 && is_shell[parent];
                if (is_in_shell) {
                    const ui_Box *shell = box->parent;
                    ui_Rectangle inside = shell->rectangle;
                    f32 border = base_ui_theme->push_button_style.border_width;
                    for (ui_Axis axis = 0; ghost != 0 && axis < ui_Axis_COUNT; axis += 1) {
                        inside.position[axis] += border;
                        inside.size[axis] = MAX(inside.size[axis] - 2.f * border, 0);
                    }
                    box->clip_rectangle = ui__rectangle_intersection(box->clip_rectangle, inside);
                    f32 radius = shell->style.border_radius;
                    for (u32 j = 0; radius <= 0 && j < GHOST_COUNT_MAX; j += 1) {
                        bool is_partner = ghosts[j].box_count > 0 && ghosts[j].partner_id == render_ids[parent];
                        bool belongs = &ghosts[j] == ghost || is_partner;
                        if (belongs) radius = ghosts[j].shell_radius;
                    }
                    if (radius > 0) {
                        box->rounded_clip_rectangle = inside;
                        box->rounded_clip_radius = MIN(radius, 0.5f * MIN(inside.size[ui_X], inside.size[ui_Y]));
                        box->rounded_clip_square_corners = 0;
                    }
                }

                Bounds box_bounds = {0};
                if (live_index >= 0) box_bounds = bounds[live_index];
                ui_Axis axis_of_parent = is_ghost_root ? ghost->axis_of_neighbors : ui__child_axis(box->parent);
                for (u32 side = 0; is_ghost_root && !ghost->is_panel && side < COUNT_OF(ghost->neighbor_ids); side += 1) {
                    for (int j = 0; ghost->neighbor_ids[side] != 0 && !box_bounds.is_set[side] && j < live_count; j += 1) {
                        const animate_Animation *neighbor_glide = ids[j] == ghost->neighbor_ids[side] ? animate_find(&base_ui__animations, ids[j] ^ (u64)GLIDE_ID_BITS) : 0;
                        if (neighbor_glide != 0) {
                            ui_Rectangle neighbor_rest = boxes_at_rest[render_from_live[j]].rectangle;
                            bool neighbor_is_drawn_later = render_from_live[j] > i;
                            if (neighbor_is_drawn_later) neighbor_rest = ui->draw_order[j]->rectangle;
                            f32 size_before_edge = side == 0 ? neighbor_rest.size[axis_of_parent] : 0;
                            f32 moved = neighbor_glide->values[side == 0 ? (int)ui_side_end(axis_of_parent) : (int)ui_side_start(axis_of_parent)];
                            box_bounds.positions[side] = neighbor_rest.position[axis_of_parent] + size_before_edge + moved;
                            box_bounds.is_set[side] = true;
                        }
                    }
                }
                f32 parent_moved[ui_Axis_COUNT] = { parent >= 0 ? content_offsets[parent].x : 0, parent >= 0 ? content_offsets[parent].y : 0 };
                const animate_Animation *parent_glide = parent >= 0 && render_ids[parent] != 0 ? animate_find(&base_ui__animations, render_ids[parent] ^ (u64)GLIDE_ID_BITS) : 0;
                bool may_be_covered = !(box->flags & ui_Flag_FLOATING);
                bool parent_is_covered = parent > 0 && is_covered[parent];
                is_covered[i] = box_bounds.is_set[0] || box_bounds.is_set[1] || parent_is_covered;
                bool floats_in_covered_box = parent_is_covered && !may_be_covered;
                if (floats_in_covered_box) box->clip_rectangle = ui__rectangle_intersection(box->clip_rectangle, box->parent->clip_rectangle);
                for (ui_Axis axis = 0; may_be_covered && axis < ui_Axis_COUNT; axis += 1) {
                    f32 start = box->clip_rectangle.position[axis];
                    f32 end = start + box->clip_rectangle.size[axis];
                    if (axis == axis_of_parent) {
                        if (box_bounds.is_set[0]) start = MAX(start, box_bounds.positions[0] + parent_moved[axis]);
                        if (box_bounds.is_set[1]) end = MIN(end, box_bounds.positions[1] + parent_moved[axis]);
                    }
                    bool start_is_growing = parent_glide != 0 && parent_glide->values[(int)ui_side_start(axis)] > 0;
                    bool start_is_hidden = is_ghost_root || start_is_growing;
                    if (parent_glide != 0 && start_is_hidden) start = MAX(start, box->parent->rectangle.position[axis]);
                    bool end_is_growing = parent_glide != 0 && parent_glide->values[(int)ui_side_end(axis)] < 0;
                    bool end_is_hidden = is_ghost_root || end_is_growing;
                    if (parent_glide != 0 && end_is_hidden) end = MIN(end, box->parent->rectangle.position[axis] + box->parent->rectangle.size[axis]);
                    box->clip_rectangle.position[axis] = start;
                    box->clip_rectangle.size[axis] = MAX(end - start, 0);
                }
            }
            bool is_overlay = parent == 0 && !!(box->flags & ui_Flag_FLOATING);
            bool parent_is_in_overlay = parent >= 0 && is_in_overlay[parent];
            is_in_overlay[i] = is_overlay || parent_is_in_overlay;
            opacity = CLAMP(opacity, 0, 1.f);
            opacities[i] = opacity * (parent >= 0 ? opacities[parent] : 1.f);
            bool is_drawn_apart_from_parent = !!(box->flags & ui_Flag_FLOATING) && !is_in_overlay[i] && ghost == 0;
            if (is_drawn_apart_from_parent) opacity = opacities[i];
            if (opacity < 1.f) box->style.transparency = 1.f - (1.f - box->style.transparency) * opacity;
        }
    }

    u32 zoomed_box_count = base_ui__zoomed_box_count;
    for (u32 z = 0; z < zoomed_box_count; z += 1) {
        ui_Box *zoomed = base_ui__zoomed_boxes[z].box;
        f32 zoom = base_ui__zoomed_boxes[z].zoom;
        base_ui__zoomed_boxes[z].laid_out_rectangle = zoomed->rectangle;
        base_ui__zoomed_boxes[z].laid_out_border_radius = zoomed->style.border_radius;
        f32 centre[ui_Axis_COUNT] = {
            zoomed->rectangle.position[ui_X] + 0.5f * zoomed->rectangle.size[ui_X],
            zoomed->rectangle.position[ui_Y] + 0.5f * zoomed->rectangle.size[ui_Y],
        };
        for (ui_Axis axis = 0; axis < ui_Axis_COUNT; axis += 1) {
            zoomed->rectangle.position[axis] = centre[axis] + zoom * (zoomed->rectangle.position[axis] - centre[axis]);
            zoomed->rectangle.size[axis] *= zoom;
        }
        zoomed->style.border_radius *= zoom;
    }

    for (u32 i = base_ui__look_fades.count; i > 0; i -= 1) {
        const Base_UI_Look_Fade *fade = &base_ui__look_fades.fades[i - 1];
        bool box_is_built = fade->box->key_hash == fade->key_hash && fade->box->frame_id == ui->frame_id;
        bool fade_ends = !box_is_built || animate_get(&base_ui__animations, base_ui__look_fade_animation_id(fade->key_hash), 1.f) >= 1.f;
        if (fade_ends) base_ui__look_fade_remove(i - 1);
    }
    if (base_ui__look_fades.count > 0) base_platform_request_frame_at(platform, platform->frame.timestamp_at_frame_start);

    Base_UI_Box_Blur *box_blurs = arena_make(platform->frame_arena, (size_t)render_count + 1, Base_UI_Box_Blur);
    int *shared_blurs = arena_make(platform->frame_arena, (size_t)render_count + 1, int);
    int blurring_box = -1;
    ui_Box *blurring_box_group = 0;
    int draw_order_count = render_count;
    for (int box_index = 0; box_index < draw_order_count; box_index += 1) {
        enum { BOX_LOOK_COUNT = 4 };
        static const u64 box_is_keyed_bit = 1ull << 63;
        ui_Box *box = render_order[box_index];
        Base_UI_Material_Kind material_kind = base_ui__box_material_kind(box);
        const Base_UI_Material *material = &base_ui_theme->materials[material_kind];
        bool blurs_background = material_kind != Base_UI_Material_Kind_NONE && material->transparency > 0 && material->background_blur > 0 && base_ui__box_is_drawn(box);
        bool has_textured_bezel = !!((box->user_data >> 63) & 1);
        bool bezel_draws_below = has_textured_bezel && (base_ui_theme->colors[Base_UI_Color_TEXTURED_HIGHLIGHT_BELOW] & 0xff) != 0;
        bool draws_below_itself = !!(box->flags & ui_Flag_DRAW_SHADOW) || bezel_draws_below;
        bool box_is_keyed = box->hash_string[0] != 0;
        V4 rectangle = base_ui__box_rectangle_in_pixels(box, ui->scale);
        ui_Rectangle box_clip = box->clip_rectangle;
        V4 clip = {
            .x = roundf(ui->scale * box_clip.position[ui_X]),
            .y = roundf(ui->scale * box_clip.position[ui_Y]),
            .z = roundf(ui->scale * (box_clip.position[ui_X] + box_clip.size[ui_X])),
            .w = roundf(ui->scale * (box_clip.position[ui_Y] + box_clip.size[ui_Y])),
        };
        V4 blurred = base_ui__blurred_area(rectangle, clip, platform->frame.window_size);
        box_blurs[box_index].box_key = box_is_keyed ? box_is_keyed_bit | (u64)(size_t)box : BOX_LOOK_COUNT * ((u64)box_index + 1);

        bool mixes_sharp_background = blurs_background && ui->scale * material->background_blur < base_ui__blur_radius_mixed_with_sharp_background_max;
        bool is_on_screen = blurred.x < blurred.z && blurred.y < blurred.w;
        bool can_share = blurs_background && is_on_screen && !draws_below_itself && !mixes_sharp_background;
        if (can_share) {
            ui_Box *group = 0;
            int ancestor_number = 0;
            for (ui_Box *ancestor = box; ancestor != 0 && group == 0 && ancestor_number < UI_MAX_BOX_SLOTS; ancestor = ancestor->parent) {
                ancestor_number += 1;
                if (ancestor->style.transparency > 0) group = ancestor;
            }
            assert(ancestor_number < UI_MAX_BOX_SLOTS);

            V2 centre = { .x = 0.5f * (rectangle.x + rectangle.z), .y = 0.5f * (rectangle.y + rectangle.w) };
            f32 border_shared_with_neighbour = ceilf(ui->scale);
            V4 inside = {
                .x = MIN(rectangle.x + border_shared_with_neighbour, centre.x - 1.f),
                .y = MIN(rectangle.y + border_shared_with_neighbour, centre.y - 1.f),
                .z = MAX(rectangle.z - border_shared_with_neighbour, centre.x + 1.f),
                .w = MAX(rectangle.w - border_shared_with_neighbour, centre.y + 1.f),
            };
            bool reuses_blur = blurring_box >= 0 && group == blurring_box_group;
            for (int i = blurring_box; reuses_blur && i < box_index; i += 1) {
                const ui_Box *between = render_order[i];
                V4 covered = base_ui__box_rectangle_in_pixels(between, ui->scale);
                if (between->flags & ui_Flag_DRAW_SHADOW) {
                    f32 shadow_reach_x = ui->scale * (between->style.shadow_spread + 1.5f * between->style.shadow_blur_radius + fabsf(between->style.shadow_offset[ui_X]));
                    f32 shadow_reach_y = ui->scale * (between->style.shadow_spread + 1.5f * between->style.shadow_blur_radius + fabsf(between->style.shadow_offset[ui_Y]));
                    covered = (V4){ .x = covered.x - shadow_reach_x, .y = covered.y - shadow_reach_y, .z = covered.z + shadow_reach_x, .w = covered.w + shadow_reach_y };
                }
                f32 clip_top = ui->scale * between->clip_rectangle.position[ui_Y];
                f32 clip_bottom = clip_top + ui->scale * between->clip_rectangle.size[ui_Y];
                f32 clip_left = ui->scale * between->clip_rectangle.position[ui_X];
                f32 clip_right = clip_left + ui->scale * between->clip_rectangle.size[ui_X];
                bool overlaps = MAX(covered.x, clip_left) < inside.z && inside.x < MIN(covered.z, clip_right);
                overlaps = overlaps && MAX(covered.y, clip_top) < inside.w && inside.y < MIN(covered.w, clip_bottom);
                bool backdrop_has_changed = overlaps && base_ui__box_is_drawn(between);
                reuses_blur = !backdrop_has_changed;
            }

            if (reuses_blur) {
                V4 *area = &box_blurs[blurring_box].blur_area;
                *area = (V4){ .x = MIN(area->x, blurred.x), .y = MIN(area->y, blurred.y), .z = MAX(area->z, blurred.z), .w = MAX(area->w, blurred.w) };
                box_blurs[blurring_box].blur_radius = MAX(box_blurs[blurring_box].blur_radius, material->background_blur);
                shared_blurs[box_index] = blurring_box;
                box_blurs[box_index].blur_is_drawn = true;
            } else {
                box_blurs[box_index].blur_area = blurred;
                box_blurs[box_index].blur_radius = material->background_blur;
                box_blurs[box_index].blur_key = box_blurs[box_index].box_key;
                blurring_box = box_index;
                blurring_box_group = group;
            }
        }
    }
    for (int box_index = 0; box_index < draw_order_count; box_index += 1) if (box_blurs[box_index].blur_is_drawn) {
        const Base_UI_Box_Blur *shared = &box_blurs[shared_blurs[box_index]];
        box_blurs[box_index].blur_area = shared->blur_area;
        box_blurs[box_index].blur_radius = shared->blur_radius;
        box_blurs[box_index].blur_key = shared->blur_key;
    }

    base_ui__focus_outline = (Rectangle_Draw){0};
    Render_Group groups[BASE_UI__GROUP_CAPACITY] = {0};
    u32 group_count = 0;
    for (int draw_index = 0; draw_index <= draw_order_count; draw_index += 1) {
        ui_Box *box = draw_index < render_count ? render_order[draw_index] : 0;
        bool ends_group = true;
        for (u32 i = group_count; i > 0 && ends_group; i -= 1) {
            Render_Group group = groups[i - 1];
            ends_group = box == 0 || !base_ui__box_is_inside(box, group.box);
            if (ends_group) {
                group_count -= 1;
                GPU_Texture_Id outer_target = group_count > 0 ? groups[group_count - 1].texture : 0;
                GPU_Target_Area area = gpu_target_fit_to_commands(platform, group.texture, group.first_command_index);
                base_ui__composite_group(platform, group.texture, outer_target, group.opacity, true, area, (V2){0});
                platform->gpu_draw_target = outer_target;
            }
        }
        if (box != 0) {
            bool starts_group = box->style.transparency > 0 && group_count < BASE_UI__GROUP_CAPACITY;
            if (starts_group) {
                GPU_Texture_Id texture = base_ui__group_texture(platform, group_count);
                Render_Group group = { .box = box, .first_command_index = platform->gpu.command_count, .texture = texture, .opacity = 1.f - MIN(box->style.transparency, 1.f) };
                gpu_copy(platform, platform->gpu_draw_target, texture, whole_window, (V2){0});
                groups[group_count] = group;
                group_count += 1;
                platform->gpu_draw_target = texture;
            }

            Base_UI_Box_Blur blur = box_blurs[draw_index];
            u32 fade_index = base_ui__look_fade_index(box);
            bool draws_both_looks = fade_index < base_ui__look_fades.count && base_ui__box_is_drawn(box);
            if (draws_both_looks) {
                const Base_UI_Look_Fade *fade = &base_ui__look_fades.fades[fade_index];
                ui_Flags state_flags = ui_Flag_HELD_LEFT | ui_Flag_HELD_OVER | ui_Flag_DISABLED_BUT_SWALLOWS_INPUT;
                ui_Box previous_box = *box;
                previous_box.flags = (box->flags & ~state_flags) | (fade->previous_flags & state_flags);
                previous_box.style = fade->previous_style;
                previous_box.style.border_radius = box->style.border_radius;
                previous_box.style.fg_color = (fade->previous_style.fg_color & 0xffffff00u) | (box->style.fg_color & 0xffu);
                previous_box.user_data = (box->user_data & ~base_ui__material_part_mask) | (fade->previous_user_data & base_ui__material_part_mask);

                u64 first_command_index = platform->gpu.command_count;
                GPU_Texture_Id target = platform->gpu_draw_target;
                GPU_Texture_Id texture = base_ui__group_texture(platform, BASE_UI__GROUP_TEXTURE_LOOK_FADE);
                gpu_copy(platform, target, texture, whole_window, (V2){0});
                base_ui__render_box_look(platform, &previous_box, (Base_UI_Box_Blur){ .box_key = blur.box_key + 1 }, ui->scale);
                platform->gpu_draw_target = texture;
                base_ui__render_box_look(platform, box, blur, ui->scale);
                platform->gpu_draw_target = target;
                f32 look_fade = animate_get(&base_ui__animations, base_ui__look_fade_animation_id(box->key_hash), 1.f);
                f32 opacity = CLAMP(look_fade, 0, 1.f);
                GPU_Target_Area area = gpu_target_fit_to_commands(platform, texture, first_command_index);
                base_ui__composite_group(platform, texture, target, opacity, true, area, (V2){0});
            } else base_ui__render_box_look(platform, box, blur, ui->scale);
        }
    }

    for (u32 z = 0; z < zoomed_box_count; z += 1) {
        ui_Box *zoomed = base_ui__zoomed_boxes[z].box;
        zoomed->rectangle = base_ui__zoomed_boxes[z].laid_out_rectangle;
        zoomed->style.border_radius = base_ui__zoomed_boxes[z].laid_out_border_radius;
    }

    for (int i = 0; moves && i < render_count; i += 1) *render_order[i] = boxes_at_rest[i];

    GPU_Texture_Id snapshot = 0;
    Base_UI_Drag_Image *image = &base_ui__drag_image;
    bool snapshot_is_used = image->box_to_snapshot != 0 || image->is_shown;
    if (snapshot_is_used) snapshot = base_ui__group_texture(platform, BASE_UI__GROUP_TEXTURE_DRAG_IMAGE);
    if (image->box_to_snapshot != 0) {
        ui_Box *snapshot_box = image->box_to_snapshot;
        int image_index = render_count;
        for (int i = render_count - 1; i >= 0; i -= 1) if (render_order[i] == snapshot_box) image_index = i;
        u64 first_command_index = platform->gpu.command_count;
        gpu_clear(platform, snapshot, 0);
        platform->gpu_draw_target = snapshot;
        for (int i = image_index; i < draw_order_count && base_ui__box_is_inside(render_order[i], snapshot_box); i += 1) base_ui__render_box_look(platform, render_order[i], (Base_UI_Box_Blur){ .box_key = box_blurs[i].box_key + 2 }, ui->scale);
        platform->gpu_draw_target = 0;
        image->snapshot_area = gpu_target_fit_to_commands(platform, snapshot, first_command_index);
        image->snapshot_position = snapshot_box->rectangle.position[image->axis];
        image->box_to_snapshot = 0;
    }
    if (image->is_shown) {
        f32 offset_along_axis = roundf((image->position - image->snapshot_position) * ui->scale);
        V2 offset = image->axis == ui_X ? (V2){ .x = offset_along_axis } : (V2){ .y = offset_along_axis };
        f32 image_opacity = 0.7f;
        base_ui__composite_group(platform, snapshot, 0, image_opacity, false, image->snapshot_area, offset);
    }

    bool focus_outline_is_shown = base_ui__focus_outline.border_width > 0;
    if (!focus_outline_is_shown) {
        animate_stop(&base_ui__animations, BASE_UI__FOCUS_ARRIVE_ANIMATION_ID);
        animate_stop(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID);
    }
    bool focus_outline_is_arriving = animate_find(&base_ui__animations, BASE_UI__FOCUS_ARRIVE_ANIMATION_ID) != 0;
    static bool focus_outline_was_arriving;
    bool focus_outline_has_arrived = focus_outline_is_shown && focus_outline_was_arriving && !focus_outline_is_arriving;
    focus_outline_was_arriving = focus_outline_is_arriving;
    if (focus_outline_has_arrived) animate_start(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID, 1.f, 0, motion->focus_glow_fade);
    bool focus_glow_fades = animate_find(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID) != 0;
    if (focus_outline_is_arriving || focus_glow_fades) {
        f32 glow_left = animate_get(&base_ui__animations, BASE_UI__FOCUS_GLOW_ANIMATION_ID, 0);
        f32 distance_left = focus_outline_is_arriving ? animate_get(&base_ui__animations, BASE_UI__FOCUS_ARRIVE_ANIMATION_ID, 0) : glow_left * motion->focus_arrive.settle_distance;

        Rectangle_Draw outline = base_ui__focus_outline;
        V4 at_rest = outline.rectangle;
        V4 seen = outline.clip.rectangle;
        at_rest = (V4){ .x = MAX(at_rest.x, seen.x), .y = MAX(at_rest.y, seen.y), .z = MIN(at_rest.z, seen.z), .w = MIN(at_rest.w, seen.w) };
        outline.rectangle = (V4){
            .x = at_rest.x * (1.f - distance_left),
            .y = at_rest.y * (1.f - distance_left),
            .z = at_rest.z + (whole_window.z - at_rest.z) * distance_left,
            .w = at_rest.w + (whole_window.w - at_rest.w) * distance_left,
        };
        outline.clip = (Rectangle_Clip){ .rectangle = whole_window, .rounded_rectangle = whole_window };
        for (Corner corner = 0; corner < Corner_COUNT; corner += 1) {
            outline.background_colors[corner] = 0;
            static const f32 window_corner_radius = 8.f;
            outline.corner_radii[corner] += (window_corner_radius * ui->scale - outline.corner_radii[corner]) * distance_left;
        }
        f32 closeness = 1.f - distance_left;
        u32 focus_color = outline.border_color;
        outline.border_color = (focus_color & 0xffffff00u) | (u32)roundf((f32)(focus_color & 0xff) * closeness);
        base_gpu_draw_rectangle(platform, &outline);

        enum { GLOW_LINE_COUNT_MAX = 64 };
        u32 glow_line_count = (u32)MIN(motion->focus_glow_size * ui->scale, (f32)GLOW_LINE_COUNT_MAX);
        f32 closeness_squared = closeness * closeness;
        f32 closeness_to_the_fourth = closeness_squared * closeness_squared;
        f32 glow_strength = motion->focus_glow_opacity * (focus_outline_is_arriving ? closeness_to_the_fourth * closeness_to_the_fourth : glow_left);
        for (u32 i = 0; i < glow_line_count; i += 1) {
            outline.rectangle = (V4){ .x = outline.rectangle.x - 1.f, .y = outline.rectangle.y - 1.f, .z = outline.rectangle.z + 1.f, .w = outline.rectangle.w + 1.f };
            for (Corner corner = 0; corner < Corner_COUNT; corner += 1) outline.corner_radii[corner] += 1.f;
            outline.border_width = 1.f;
            f32 falloff = 1.f - (f32)(i + 1) / (f32)(glow_line_count + 1);
            f32 opacity = CLAMP(glow_strength * falloff * falloff, 0, 1.f);
            outline.border_color = (focus_color & 0xffffff00u) | (u32)roundf((f32)(focus_color & 0xff) * opacity);
            base_gpu_draw_rectangle(platform, &outline);
        }
    }

    ui_Rectangle rest = ui_rest_rectangle_after_drawing(ui);
    if (platform->mouse_position_is_read) rest = (ui_Rectangle){0};
    platform->mouse_rest_rectangle = (V4){
        .x = ui->scale * rest.position[ui_X],
        .y = ui->scale * rest.position[ui_Y],
        .z = ui->scale * (rest.position[ui_X] + rest.size[ui_X]),
        .w = ui->scale * (rest.position[ui_Y] + rest.size[ui_Y]),
    };

    bool shows_spinner = false;
    bool shows_moving_stripes = false;
    for (int i = 0; i < ui->draw_order_count; i += 1) {
        ui_Box *box = ui->draw_order[i];
        Base_UI_Draw draw = (Base_UI_Draw)(box->user_data & 0xff);
        bool is_spinner = draw == Base_UI_Draw_SPINNER;
        bool has_moving_stripes = draw == Base_UI_Draw_PROGRESS_BAR && !!((box->user_data >> 8) & 1);
        if (is_spinner || has_moving_stripes) {
            ui_Rectangle seen = ui__rectangle_intersection(box->rectangle, box->clip_rectangle);
            bool is_seen = seen.size[ui_X] > 0 && seen.size[ui_Y] > 0;
            if (is_seen) {
                shows_spinner = shows_spinner || is_spinner;
                shows_moving_stripes = shows_moving_stripes || has_moving_stripes;
            }
        }
    }
    if (shows_moving_stripes) ui_request_frame(ui, 0);
    if (shows_spinner) {
        f32 spokes_passed = base_ui__spinner_phase * (f32)BASE_UI_SPINNER_SPOKE_COUNT;
        f32 spoke_left = 1.f - (spokes_passed - floorf(spokes_passed));
        ui_request_frame(ui, (f64)(spoke_left * base_ui_theme->spinner_period_seconds / (f32)BASE_UI_SPINNER_SPOKE_COUNT));
    }

    if (window_light_kept < 1.f) {
        u32 clear_color = platform->clear_color;
        u32 red = (u32)roundf((f32)(clear_color >> 24) * window_light_kept);
        u32 green = (u32)roundf((f32)((clear_color >> 16) & 0xff) * window_light_kept);
        u32 blue = (u32)roundf((f32)((clear_color >> 8) & 0xff) * window_light_kept);
        platform->clear_color = (red << 24) | (green << 16) | (blue << 8) | (clear_color & 0xff);
    }
    if (base_ui__animations.animation_count > 0) ui_request_frame(ui, 0);
    if (ui->frame_requested_seconds != 0.0) base_platform_request_frame_at(platform, platform->frame.timestamp_at_frame_start + (ui->frame_requested_seconds - ui->seconds));
}

static u64 base_ui_gradient_user_data(ui_Axis axis, u32 end_color) {
    return (u64)Base_UI_Draw_GRADIENT | ((u64)axis << 8) | ((u64)end_color << 32);
}

static ui_Box *base_ui_icon(ui_State *ui, Icon_Id icon, f32 turns, f32 width, f32 height, bool embossed) {
    ui_Box *box = ui_push(ui, ui_Flag_CLIP_TO_PARENT, 0);
    box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = width };
    box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = height };
    box->user_data = base_ui_icon_user_data(icon, turns, embossed);
    return box;
}

static u64 base_ui_icon_user_data(Icon_Id icon, f32 turns, bool embossed) {
    assert(icon <= 0xffff);
    enum { TURN_STEPS = 65536 };
    u64 turn_steps = (u64)((u32)(i32)roundf(turns * (f32)TURN_STEPS) & (TURN_STEPS - 1));
    u64 user_data = (u64)Base_UI_Draw_ICON | ((u64)icon << 8) | ((u64)embossed << 24) | (turn_steps << 32);
    return user_data;
}

static ui_Text_Measurement base_ui_measure_text(ui_State *ui, const char *string, ui_Style style, f32 wrap_width) {
    String text = { .data = string, .count = cstring_length(string) };
    f32 scale = ui->scale;
    Platform *platform = ui->user_data;
    String font_file = style.font_italic ? platform->font_file_italic : platform->font_file;
    Text_Measurement measurement = base_gpu_draw_or_measure_text(platform, font_file, text, (V2){0}, style.font_size * scale, style.font_weight, style.font_size, (Text_Flags)style.text_flags, wrap_width * scale, 0, (Rectangle_Clip){0});
    ui_Text_Measurement result = {
        .size = { [ui_X] = measurement.size.x / scale, [ui_Y] = measurement.size.y / scale },
        .ascent = measurement.ascent / scale,
    };
    return result;
}


#endif // BASE_UI_IMPLEMENTATION
