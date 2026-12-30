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
    platform->window_min_size_logical = (V2){ .x = 320.f, .y = 320.f };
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

typedef struct {
    char name[64];
    u32 id;
    i32 count;
    u32 priority;
    bool is_done;
} Item;

static void app_update_and_render(Platform *platform) {
    static f32 zoom_percent = 100.f;
    static f32 zoom_percent_applied = 100.f;
    static bool zoom_is_dragged;
    if (!zoom_is_dragged) zoom_percent_applied = zoom_percent;

    enum { ZOOM_PERCENT_MIN = 50, ZOOM_PERCENT_MAX = 200 };
    enum { THEME_DEFAULT, THEME_2009, THEME_2013, THEME_2019, THEME_COUNT };
    static const Base_UI_Theme_Preset *theme_presets[THEME_COUNT] = {
        [THEME_DEFAULT] = &base_ui_theme_preset_default,
        [THEME_2009] = &base_ui_theme_preset_2009,
        [THEME_2013] = &base_ui_theme_preset_2013,
        [THEME_2019] = &base_ui_theme_preset_2019,
    };
    static u32 theme;
    static u32 appearance;
    App_Frame_Info *frame = &platform->frame;
    ui_State *ui = app_ui;
    base_ui_begin(ui, frame, 0.01f * zoom_percent_applied * frame->dpi_scale, theme_presets[theme], (Base_UI_Appearance)appearance);
    const u32 *colors = base_ui_theme->colors;
    platform->clear_color = colors[Base_UI_Color_WINDOW];

    enum { SECTION_ITEMS, SECTION_TEXT, SECTION_SETTINGS, SECTION_COUNT };
    static u32 section;

    static char search_text[64];
    static Base_UI_Text_Field search_field = { .buffer = search_text, .capacity = sizeof search_text };
    static bool new_item_is_open;
    ui_Box *info_button = 0;
    UI_PARENT(ui, base_ui_title_bar(ui)) {
        Base_UI_Toolbar toolbar = base_ui_toolbar_begin(ui, ui_X, "##toolbar");
        UI_PARENT(ui, toolbar.box) {
            ui_Box *new_button = base_ui_button_icon(ui, Base_UI_Button_Role_NONE, base_ui_icons.plus, "New", "New Item").box;
            if (new_button->flags & ui_Flag_CLICKED) {
                new_item_is_open = true;
            }

            Base_UI_Menu view_menu = base_ui_menu_pull_down_begin(ui, "View");
            base_ui_menu_pull_down_labels(ui, &view_menu, 0, 0);
            enum { ZOOM_PERCENT_STEP = 10 };
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '0'), "Reset Zoom")) zoom_percent = 100.f;
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '='), "Zoom In")) zoom_percent = MIN(zoom_percent + (f32)ZOOM_PERCENT_STEP, (f32)ZOOM_PERCENT_MAX);
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, '-'), "Zoom Out")) zoom_percent = MAX(zoom_percent - (f32)ZOOM_PERCENT_STEP, (f32)ZOOM_PERCENT_MIN);
            base_ui_menu_separator(ui, &view_menu);
            if (base_ui_menu_item(ui, &view_menu, 0, base_ui_shortcut(App_Modifier_CONTROL, 'Q'), "Quit")) platform->should_quit = true;

            (void)ui_spacer(ui);
            if (section == SECTION_ITEMS) {
                (void)base_ui_search_field(ui, &search_field, &toolbar, "##search");
                info_button = base_ui_button_icon(ui, Base_UI_Button_Role_NONE, base_ui_icons.info, 0, "Info").box;
            }
        }
        base_ui_toolbar_end(ui, &toolbar);
    }

    ui_Style window_style = { .fg_color = colors[Base_UI_Color_TEXT], .bg_color = colors[Base_UI_Color_WINDOW] };
    ui_Box *window_area = ui_push_styled(ui, ui_Flag_CHILD_AXIS_Y | ui_Flag_DRAW_BACKGROUND | ui_Flag_CLIP_TO_PARENT, &window_style, 0);
    window_area->size[ui_X] = window_area->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };

    enum { ITEM_COUNT_MAX = 1000 };
    static Item items[ITEM_COUNT_MAX] = {
        { .name = "Item 1", .id = 1, .count = 1 },
        { .name = "Item 2", .id = 2, .count = 2, .priority = 1 },
        { .name = "Item 3", .id = 3, .count = 3, .is_done = true },
    };
    static u32 item_count = 3;
    static u32 item_selected;
    static bool delete_is_open;
    UI_PARENT(ui, window_area) {
        static struct { Icon_Id list; Icon_Id text; } icons;
        if (icons.list == 0) {
            META(embed = "src/list.svg")
            META(embed = "src/text.svg")
            icons.list = base_icon_from_embedded_file(platform, S("src/list.svg"));
            icons.text = base_icon_from_embedded_file(platform, S("src/text.svg"));
        }
        Base_UI_Choice section_choices[SECTION_COUNT] = {
            [SECTION_ITEMS] = { .label = "Items", .icon = icons.list },
            [SECTION_TEXT] = { .label = "Text", .icon = icons.text },
            [SECTION_SETTINGS] = { .label = "Settings", .icon = base_ui_icons.gear },
        };
        Base_UI_Sections sections = base_ui_sections_begin(ui, &section, section_choices, SECTION_COUNT, "##sections");
        for (u32 i = 0; i < sections.slot_count; i += 1) base_ui_choice_labels(ui, &sections.slots[i]);
        base_ui_sections_end(ui, &sections);

        if (section == SECTION_ITEMS && info_button != 0) UI_PARENT(ui, sections.content) {
            static u32 items_found[ITEM_COUNT_MAX];
            u32 found_count = 0;
            u32 row_selected = ITEM_COUNT_MAX;
            for (u32 i = 0; i < item_count; i += 1) {
                if (base_ui_text_field_matches(&search_field, items[i].name)) {
                    if (i == item_selected) row_selected = found_count;
                    items_found[found_count] = i;
                    found_count += 1;
                }
            }

            static Base_UI_Inspector inspector = { .title = "Info", .main_width_min = 200.f, .width_min = 220.f, .width = 260.f };
            inspector.message = row_selected < found_count ? 0 : "Select an item to see its details.";
            base_ui_inspector(ui, &inspector, info_button, "##inspector");

            UI_PARENT(ui, inspector.main) {
                u32 row_before = row_selected;
                Base_UI_List list = base_ui_list_begin(ui, BASE_UI_LIST_FLAGS_SOURCE, &row_selected, found_count, BASE_UI_INDEX_NONE, "##items");
                list.frame->flags &= ~(ui_Flags)ui_Flag_DRAW_BORDER;
                list.frame->style.border_radius = 0;
                UI_PARENT(ui, list.box) for (u32 row = list.first_row_to_build; row < found_count && row < list.end_row_to_build; row += 1) {
                    const Item *item = &items[items_found[row]];
                    Base_UI_List_Row_Flags row_flags = row == row_selected ? Base_UI_List_Row_Flag_SELECTED : 0;
                    Base_UI_List_Row list_row = base_ui_list_row(ui, &list, row_flags, BASE_UI_INDEX_NONE, "%s###item %u", item->name, item->id);
                    char count_text[16] = {0};
                    (void)small_snprintf(count_text, sizeof count_text, "%d", item->count);
                    base_ui_list_row_labels(ui, list_row, item->is_done ? base_ui_icons.check_mark : 0, 0, count_text);
                }
                bool row_changed = row_selected != row_before && row_selected < found_count;
                if (row_changed) item_selected = items_found[row_selected];
            }

            if (inspector.content != 0) UI_PARENT(ui, inspector.content) {
                Item *item = &items[item_selected];
                static Base_UI_Text_Field name_field;
                static u32 name_field_item_id;
                if (name_field_item_id != item->id) name_field = (Base_UI_Text_Field){ .buffer = item->name, .capacity = sizeof item->name, .count = (u32)cstring_length(item->name) };
                name_field_item_id = item->id;

                Base_UI_Group details = base_ui_group(ui, 0, 0, "Details");
                UI_PARENT(ui, details.content) {
                    UI_PARENT(ui, base_ui_form_row(ui, "Name:")) (void)base_ui_text_field(ui, &name_field, "##item name %u", item->id);
                    UI_PARENT(ui, base_ui_form_row(ui, "Count:")) (void)base_ui_stepper(ui, &item->count, 0, 999, 1, "##item count");
                    UI_PARENT(ui, base_ui_form_row(ui, "Priority:")) {
                        static const Base_UI_Choice priority_choices[] = { { .label = "Low" }, { .label = "Normal" }, { .label = "High" } };
                        Base_UI_Pick_One priority = base_ui_pick_one_begin(ui, &item->priority, priority_choices, COUNT_OF(priority_choices), ui_X, "Priority###item priority");
                        for (u32 i = 0; i < priority.slot_count; i += 1) base_ui_choice_labels(ui, &priority.slots[i]);
                        base_ui_pick_one_end(ui, &priority);
                    }
                    UI_PARENT(ui, base_ui_form_row(ui, "")) (void)base_ui_toggle(ui, &item->is_done, "Done");
                }
                ui_Box *delete_button = base_ui_button(ui, Base_UI_Button_Role_NONE, "Delete...");
                if (delete_button->flags & ui_Flag_CLICKED) delete_is_open = true;
            }
        }

        ui_Box *text_view = 0;
        if (section == SECTION_TEXT) UI_PARENT(ui, sections.content) text_view = base_ui_content_view(ui);
        if (text_view != 0) UI_PARENT(ui, text_view) {
            enum { TEXT_CAPACITY = 1 << 16 };
            static char text[TEXT_CAPACITY] = "Make things.";
            static Base_UI_Text_Field text_field = { .buffer = text, .capacity = TEXT_CAPACITY, .count = sizeof "Make things." - 1, .flags = Base_UI_Text_Field_Flag_MULTI_LINE };
            Base_UI_Text_Field_Result result = base_ui_text_field(ui, &text_field, "##text");
            result.box->size[ui_X] = result.box->size[ui_Y] = (ui_Size){ .kind = ui_Size_Kind_GROW };
        }

        if (section == SECTION_SETTINGS) UI_PARENT(ui, sections.content) {
            Base_UI_Scroll_View settings_view = base_ui_scroll_view(ui, ui_Flag_SCROLL_Y, "##settings");
            settings_view.frame->flags &= ~(ui_Flags)(ui_Flag_DRAW_BACKGROUND | ui_Flag_DRAW_BORDER);
            ui_Box *settings_form = 0;
            UI_PARENT(ui, settings_view.content) {
                UI_PARENT(ui, base_ui_content_view(ui)) settings_form = base_ui_form(ui);
            }
            UI_PARENT(ui, settings_form) {
                UI_PARENT(ui, base_ui_form_row(ui, "Theme:")) {
                    static const Base_UI_Choice theme_choices[THEME_COUNT] = {
                        [THEME_DEFAULT] = { .label = "Default" },
                        [THEME_2009] = { .label = "2009" },
                        [THEME_2013] = { .label = "2013" },
                        [THEME_2019] = { .label = "2019" },
                    };
                    Base_UI_Pick_One pick_one = base_ui_pick_one_begin(ui, &theme, theme_choices, THEME_COUNT, ui_X, "Theme###theme");
                    for (u32 i = 0; i < pick_one.slot_count; i += 1) base_ui_choice_labels(ui, &pick_one.slots[i]);
                    base_ui_pick_one_end(ui, &pick_one);
                }
                UI_PARENT(ui, base_ui_form_row(ui, "Appearance:")) {
                    static const Base_UI_Choice appearance_choices[] = {
                        [(u32)Base_UI_Appearance_SYSTEM] = { .label = "Same as the system" },
                        [(u32)Base_UI_Appearance_LIGHT] = { .label = "Light" },
                        [(u32)Base_UI_Appearance_DARK] = { .label = "Dark" },
                    };
                    Base_UI_Radio_List radio_list = base_ui_radio_list(ui, &appearance, appearance_choices, COUNT_OF(appearance_choices), ui_Y, "##appearance");
                    for (u32 i = 0; i < radio_list.slot_count; i += 1) base_ui_choice_labels(ui, &radio_list.slots[i]);
                }
                UI_PARENT(ui, base_ui_form_row(ui, "Zoom:")) {
                    ui_Box *slider = base_ui_slider(ui, &zoom_percent, (f32)ZOOM_PERCENT_MIN, (f32)ZOOM_PERCENT_MAX, 100.f, 0, 0, ui_X, "##zoom");
                    zoom_is_dragged = !!(slider->flags & ui_Flag_HELD_LEFT);
                    (void)base_ui_form_note(ui, "The zoom changes when you let go of the slider.");
                }
            }
        }
    }

    Base_UI_Dialog new_item = base_ui_dialog(ui, &new_item_is_open, 340.f, "New Item", "Cancel", "Add");
    if (new_item.is_shown) {
        static char new_name[sizeof items[0].name];
        static Base_UI_Text_Field new_name_field = { .buffer = new_name, .capacity = sizeof new_name };
        UI_PARENT(ui, new_item.content) {
            UI_PARENT(ui, base_ui_form(ui)) {
                UI_PARENT(ui, base_ui_form_row(ui, "Name:")) (void)base_ui_text_field(ui, &new_name_field, "##new item name");
            }
        }
        bool is_added = new_item.is_confirmed && new_name_field.count > 0 && item_count < ITEM_COUNT_MAX;
        if (is_added) {
            static u32 item_id_last = 3;
            item_id_last += 1;
            Item *item = &items[item_count];
            *item = (Item){ .id = item_id_last, .count = 1 };
            memcpy(item->name, new_name, sizeof new_name);
            memset(new_name, 0, sizeof new_name);
            new_name_field.count = 0;
            item_selected = item_count;
            item_count += 1;
            section = SECTION_ITEMS;
            new_item_is_open = false;
        }
    }

    const char *name_selected = item_selected < item_count ? items[item_selected].name : "";
    char delete_title[128] = {0};
    (void)small_snprintf(delete_title, sizeof delete_title, "Delete \"%s\"?", name_selected);
    Base_UI_Dialog delete_alert = base_ui_alert(ui, &delete_is_open, Base_UI_Alert_Flag_DESTROYS, delete_title, "You can't get it back.", "Cancel", "Delete");
    bool deletes = delete_alert.is_confirmed && item_selected < item_count;
    if (deletes) {
        item_count -= 1;
        for (u32 i = item_selected; i < item_count; i += 1) items[i] = items[i + 1];
    }

    ui_end(ui);
    base_ui_render(ui);
}

static void app_update_lanes(Platform *platform) {
    (void)platform;
}
