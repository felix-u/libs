#define BASE_IMPLEMENTATION
#include "base/base.h"

#include "base/base_platform_default_for_target.c"

static ui_State *app_ui = &(ui_State){0};

static u32 app_memory_needs(const Platform *platform, u64 camera_image_byte_count, arena_Need *needs) {
    (void)platform;
    (void)camera_image_byte_count;
    (void)needs;
    return 0;
}

static void app_start(Platform *platform) {
    base_ui_create(app_ui, platform);
    platform->window_min_size_logical = (calc_V2){ .x = 360.f, .y = 240.f };
    platform->window_title_bar_is_drawn_by_app = true;
    platform->lane_count_at_startup = 1;
}

static void app_ui_box_draw(Platform *platform, ui_Box *box, V4 rectangle, Rectangle_Clip clip) {
    (void)platform;
    (void)box;
    (void)rectangle;
    (void)clip;
    panic("TODO: draw custom boxes here");
}

static void app_update_and_render(Platform *platform) {
    App_Frame_Info *frame = &platform->frame;
    ui_State *ui = app_ui;

    static f32 zoom = 1.f;
    static Base_UI_Appearance appearance;
    base_ui_begin(ui, frame, zoom * frame->dpi_scale, &base_ui_theme_preset_2013, appearance);
    const u32 *colors = base_ui_theme->colors;

    UI_PARENT(ui, base_ui_title_bar(ui)) {
        UI_PARENT(ui, base_ui_toolbar(ui)) {
            ui_Box *history = base_ui_segmented_control(ui);
            history->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, history) {
                static const f32 history_arrow_turns[] = { -0.25f, 0.25f };
                for (u32 i = 0; i < COUNT_OF(history_arrow_turns); i += 1) {
                    ui_Box *segment = base_ui_segment(ui, false, "##toolbar history %u", i);
                    base_ui_bezel_textured(segment);
                    segment->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
                    UI_PARENT(ui, segment) base_ui_icon(ui, base_ui_icons.triangle, history_arrow_turns[i], 9.f, 8.5f, true)->style.fg_color = segment->style.fg_color;
                }
            }

            Base_UI_Menu view_menu = base_ui_menu_pull_down_begin(ui, "##toolbar view options");
            ui_Box *view_menu_button = view_menu.popup.button;
            base_ui_bezel_textured(view_menu_button);
            view_menu_button->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            view_menu_button->style.padding[ui_Side_LEFT] = base_ui_theme->metrics.toolbar_pull_down_padding_left;
            view_menu_button->style.padding[ui_Side_RIGHT] = base_ui_theme->metrics.toolbar_pull_down_padding_right;
            f32 cog_size = base_ui_theme->metrics.font_size;
            UI_PARENT(ui, view_menu_button) base_ui_icon(ui, base_ui_icons.gear, 0, cog_size, cog_size, true)->style.fg_color = view_menu_button->style.fg_color;
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '0'), "Reset Zoom")) zoom = 1.f;
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '='), "Zoom In")) zoom += 0.1f;
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '-'), "Zoom Out")) zoom = MAX(zoom - 0.1f, 0.5f);
            base_ui_menu_separator(ui, &view_menu);
            static const char *appearance_names[] = {
                [(u32)Base_UI_Appearance_SYSTEM] = "System Appearance",
                [(u32)Base_UI_Appearance_LIGHT]  = "Light",
                [(u32)Base_UI_Appearance_DARK]   = "Dark",
            };
            for (u32 i = 0; i < COUNT_OF(appearance_names); i += 1) {
                Base_UI_Appearance item = (Base_UI_Appearance)i;
                Base_UI_Menu_Item_Flags appearance_flags = appearance == item ? Base_UI_Menu_Item_Flag_CHECKED : 0;
                if (base_ui_menu_item(ui, &view_menu, appearance_flags, (Base_UI_Shortcut){0}, "%s", appearance_names[i])) appearance = item;
            }
            base_ui_menu_separator(ui, &view_menu);
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, 'Q'), "Quit")) platform->should_quit = true;

            ui_spacer(ui);
            static char search_text[256];
            static Base_UI_Text_Field search_field = { .buffer = search_text, .capacity = sizeof search_text, .flags = Base_UI_Text_Field_Flag_SEARCH, .placeholder = "Search" };
            Base_UI_Text_Field_Result search = base_ui_text_field(ui, &search_field, "##toolbar search");
            search.box->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = 160.f };
        }
    }

    ui_Style window_style = { .fg_color = colors[Base_UI_Color_TEXT], .bg_color = colors[Base_UI_Color_WINDOW] };
    ui_Box *window_area = ui_push_styled(ui, ui_Flag_CHILD_AXIS_X | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &window_style, 0);
    window_area->size[ui_X] = window_area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
    UI_PARENT(ui, window_area) {
        static f32 sidebar_width = 180.f;
        static u32 sidebar_selection;
        Base_UI_List sidebar = base_ui_list_begin(ui, BASE_UI_LIST_FLAGS_SOURCE, &sidebar_selection, 0, BASE_UI_INDEX_NONE, "##sidebar");
        sidebar.frame->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIXED, .value = sidebar_width };
        sidebar.frame->flags &= ~(ui_Flags)ui_Flag_DRAW_BORDER;
        sidebar.frame->style.bg_color = colors[Base_UI_Color_SOURCE_LIST_TOP];
        sidebar.frame->user_data = base_ui_gradient_user_data(ui_Y, colors[Base_UI_Color_SOURCE_LIST_BOTTOM]);
        UI_PARENT(ui, sidebar.box) {
            static const struct { const char *header; const char *items[3]; } sections[] = {
                { "SECTION", { "Item 1", "Item 2", "Item 3" } },
                { "OTHER SECTION", { "Item 4", "Item 5", 0 } },
            };

            u32 row = 0;
            for (u32 section = 0; section < COUNT_OF(sections); section += 1) {
                (void)base_ui_source_list_header(ui, "%s", sections[section].header);
                for (u32 item = 0; item < COUNT_OF(sections[section].items) && sections[section].items[item] != 0; item += 1) {
                    Base_UI_List_Row_Flags row_flags = sidebar_selection == row ? Base_UI_List_Row_Flag_SELECTED : 0;
                    (void)base_ui_list_row(ui, &sidebar, row_flags, BASE_UI_INDEX_NONE, "%s", sections[section].items[item]);

                    row += 1;
                }
            }
        }

        (void)base_ui_split_divider(ui, &sidebar_width, 120.f, 400.f, ui_X, "##sidebar divider");

        UI_PARENT(ui, base_ui_content_view(ui)) {
            ui_Box *tab_view = base_ui_tab_view(ui);
            tab_view->size[ui_X] = tab_view->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            UI_PARENT(ui, tab_view) {
                UI_PARENT(ui, base_ui_segmented_control(ui)) {
                    for (u32 tab = 0; tab < 3; tab += 1) {
                        static u32 selected_tab;
                        ui_Box *segment = base_ui_segment_inset(ui, selected_tab == tab, "Tab %u", tab + 1);
                        if (segment->flags & UI_FLAG_PRESSED_OR_CLICKED) selected_tab = tab;
                    }
                }

                static Base_UI_Text_Field input_field;
                if (input_field.buffer == 0) {
                    enum { INPUT_TEXT_CAPACITY = 1 << 16 };
                    static char input_text[INPUT_TEXT_CAPACITY] = "Make things.";
                    input_field = (Base_UI_Text_Field){
                        .buffer = input_text,
                        .capacity = INPUT_TEXT_CAPACITY,
                        .count = (u32)cstring_length(input_text),
                        .flags = Base_UI_Text_Field_Flag_MULTI_LINE,
                    };
                }
                Base_UI_Text_Field_Result input = base_ui_text_field(ui, &input_field, "##main input");
                input.box->size[ui_X] = input.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

                UI_PARENT(ui, base_ui_control_columns(ui)) {
                    UI_PARENT(ui, base_ui_control_column(ui)) {
                        static const char *options_label = "Options:";
                        ui_Box *options_row = base_ui_form_row(ui, base_ui_form_label_width(ui, &options_label, 1), ui_Align_BASELINE, "%s", options_label);
                        options_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_FIT };
                        UI_PARENT(ui, options_row) {
                            UI_PARENT(ui, base_ui_radio_group(ui)) {
                                for (u32 option = 0; option < 3; option += 1) {
                                    static u32 selected_option;
                                    (void)base_ui_radio_button(ui, &selected_option, option, false, "Option %u", option + 1);
                                }
                            }
                        }
                    }

                    UI_PARENT(ui, base_ui_control_column(ui)) {
                        UI_PARENT(ui, base_ui_form_label_above(ui, "Slider:")) {
                            static f32 slider_value = 0.5f;
                            (void)base_ui_slider(ui, &slider_value, 0, 1.f, 0.5f, 5, 0, "##main slider");
                        }
                    }
                }
            }

            ui_Box *control_row = ui_push(ui, ui_Flag_CHILD_AXIS_X, 0);
            control_row->size[ui_X] = (ui_Size){ .kind = ui_Size_Kind_GROW };
            control_row->style.child_alignment[ui_Y] = ui_Align_CENTER;
            UI_PARENT(ui, control_row) {
                static bool setting_is_on = true;
                (void)base_ui_checkbox(ui, &setting_is_on, "Setting");
                ui_spacer(ui);
                (void)base_ui_button(ui, Base_UI_Button_Role_NONE, "Button");
            }
        }
    }

    ui_end(ui);
    base_ui_render(ui);
}

static void app_update_lanes(Platform *platform) {
    (void)platform;
}
