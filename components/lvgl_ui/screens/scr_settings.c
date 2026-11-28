#include "scr_settings.h"
#include "ui_widgets.h"
#include "ui_controls.h"
#include <stdio.h>
lv_obj_t *scr_settings_root;
static lv_obj_t *slider, *percentage, *timeout_switch;
static void on_brightness(lv_event_t *e)
{
    (void)e;
    ui_controls_set_brightness((unsigned)lv_slider_get_value(slider));
    char text[32];
    snprintf(text, sizeof(text), "Brillo: %u%%", ui_controls_get_brightness());
    lv_label_set_text(percentage, text);
}
static void on_timeout(lv_event_t *e)
{
    (void)e;
    ui_controls_set_timeout(lv_obj_has_state(timeout_switch, LV_STATE_CHECKED));
}
void scr_settings_refresh(void)
{
    lv_slider_set_value(slider, (int)ui_controls_get_brightness(), LV_ANIM_OFF);
    char text[32];
    snprintf(text, sizeof(text), "Brillo: %u%%", ui_controls_get_brightness());
    lv_label_set_text(percentage, text);
    if (ui_controls_timeout_enabled()) lv_obj_add_state(timeout_switch, LV_STATE_CHECKED);
    else lv_obj_clear_state(timeout_switch, LV_STATE_CHECKED);
}
void scr_settings_prepare(void)
{
    scr_settings_root = ui_widgets_screen("AJUSTES");
    percentage = ui_widgets_label(scr_settings_root, "Brillo", 12, 45);
    slider = lv_slider_create(scr_settings_root);
    lv_obj_set_size(slider, 270, 12);
    lv_obj_set_pos(slider, 25, 81);
    lv_slider_set_range(slider, 10, 100);
    lv_obj_clear_flag(slider, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(slider, on_brightness, LV_EVENT_VALUE_CHANGED, NULL);
    ui_widgets_label(scr_settings_root, "Apagar tras 30 s", 12, 112);
    timeout_switch = lv_switch_create(scr_settings_root);
    lv_obj_set_size(timeout_switch, 48, 24);
    lv_obj_set_pos(timeout_switch, 250, 107);
    lv_obj_add_event_cb(timeout_switch, on_timeout, LV_EVENT_VALUE_CHANGED, NULL);
    ui_widgets_label(scr_settings_root, "Compilado: " __DATE__ " " __TIME__, 12, 148);
    ui_widgets_label(scr_settings_root, "BOOT: restaurar valores por defecto", 12, 181);
}
void scr_settings_init(void) { scr_settings_refresh(); }
void scr_settings_uninit(void) {}
void scr_settings_step(void) {}
