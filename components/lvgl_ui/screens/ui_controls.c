#include "ui_controls.h"
#include "screens_update.h"
#include "screens_timeout.h"
#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "bsp_display.h"

#define DEFAULT_BRIGHTNESS 80
static unsigned brightness = DEFAULT_BRIGHTNESS;
static bool timeout_enabled = true;
static lv_obj_t *navigation, *buttons[SCREEN_MAX];
static unsigned queued_presses;
static bool key_down;

void ui_controls_set_brightness(unsigned value)
{
    brightness = value < 10 ? 10 : value > 100 ? 100 : value;
    bsp_display_set_brightness((uint8_t)brightness);
}
unsigned ui_controls_get_brightness(void) { return brightness; }
bool ui_controls_timeout_enabled(void) { return timeout_enabled; }
void ui_controls_set_timeout(bool enabled)
{
    timeout_enabled = enabled;
    disp_timeout_set_off_ms(enabled ? 30000 : TIMEOUT_NEVER);
    if (!enabled) disp_timeout_wake();
}
void ui_controls_defaults(void)
{
    ui_controls_set_brightness(DEFAULT_BRIGHTNESS);
    ui_controls_set_timeout(true);
    scr_settings_refresh();
}

static void on_key(lv_event_t *e)
{
    if (lv_event_get_key(e) != LV_KEY_ENTER) return;
    switch (ui_screens_get_current()) {
    case SCREEN_MAIN: scr_home_refresh(); break;
    case SCREEN_SYSTEM: scr_system_reset_minimum(); break;
    case SCREEN_SETTINGS: ui_controls_defaults(); break;
    default: break;
    }
}
static void read_key(lv_indev_drv_t *driver, lv_indev_data_t *data)
{
    (void)driver;
    data->key = LV_KEY_ENTER;
    if (key_down) { key_down = false; data->state = LV_INDEV_STATE_REL; }
    else if (queued_presses) { queued_presses--; key_down = true; data->state = LV_INDEV_STATE_PR; }
    else data->state = LV_INDEV_STATE_REL;
}
void ui_controls_enqueue_button(void) { ui_update_cmd(UI_UPDATE_BUTTON, NULL); }
void ui_controls_deliver_button(void)
{
    ui_screens_on_activity();
    disp_timeout_wake();
    if (queued_presses < 16) queued_presses++;
}

static void on_navigation(lv_event_t *e)
{
    ui_screens_navigate((ui_screens_t)(uintptr_t)lv_event_get_user_data(e));
}
static void on_gesture(lv_event_t *e)
{
    (void)e;
    lv_indev_t *input = lv_indev_get_act();
    if (!input || lv_indev_get_scroll_obj(input)) return;
    lv_dir_t direction = lv_indev_get_gesture_dir(input);
    int next = ui_screens_get_current();
    if (direction == LV_DIR_LEFT) next++;
    else if (direction == LV_DIR_RIGHT) next--;
    else return;
    if (next < 0) next = SCREEN_MAX - 1;
    if (next >= SCREEN_MAX) next = 0;
    ui_screens_navigate((ui_screens_t)next);
    lv_indev_wait_release(input);
}
void ui_controls_watch_gestures(lv_obj_t *root)
{
    lv_obj_add_event_cb(root, on_gesture, LV_EVENT_GESTURE, NULL);
}
lv_obj_t *ui_controls_navigation(void) { return navigation; }
void ui_controls_sync(void)
{
    ui_screens_t active = ui_screens_get_current();
    for (int i = 0; i < SCREEN_MAX; ++i) {
        if (i == active) lv_obj_add_state(buttons[i], LV_STATE_CHECKED);
        else lv_obj_clear_state(buttons[i], LV_STATE_CHECKED);
    }
}
void ui_controls_init(void)
{
    navigation = lv_obj_create(lv_layer_top());
    lv_obj_set_size(navigation, 320, 38);
    lv_obj_align(navigation, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_clear_flag(navigation, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(navigation, 0, 0);
    lv_obj_set_style_border_width(navigation, 0, 0);
    lv_obj_set_style_radius(navigation, 0, 0);
    lv_obj_set_flex_flow(navigation, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(navigation, 2, 0);
    static const char *const titles[] = {LV_SYMBOL_HOME " Home", LV_SYMBOL_LIST " Sistema", LV_SYMBOL_SETTINGS " Ajustes"};
    for (int i = 0; i < SCREEN_MAX; ++i) {
        buttons[i] = lv_btn_create(navigation);
        lv_obj_set_size(buttons[i], 105, 38);
        lv_obj_set_style_bg_color(buttons[i], lv_color_hex(0x243648), 0);
        lv_obj_set_style_bg_color(buttons[i], lv_color_hex(0x007E77), LV_STATE_CHECKED);
        lv_obj_add_event_cb(buttons[i], on_navigation, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
        lv_obj_t *label = lv_label_create(buttons[i]);
        lv_label_set_text(label, titles[i]);
        lv_obj_center(label);
    }
    ui_controls_watch_gestures(lv_layer_top());
    lv_obj_t *key_target = lv_obj_create(lv_layer_top());
    lv_obj_set_size(key_target, 1, 1);
    lv_obj_set_pos(key_target, -10, -10);
    lv_obj_add_event_cb(key_target, on_key, LV_EVENT_KEY, NULL);
    lv_group_t *group = lv_group_create();
    lv_group_add_obj(group, key_target);
    static lv_indev_drv_t keys;
    lv_indev_drv_init(&keys);
    keys.type = LV_INDEV_TYPE_KEYPAD;
    keys.read_cb = read_key;
    lv_indev_set_group(lv_indev_drv_register(&keys), group);
    ui_controls_defaults();
    ui_controls_sync();
}
