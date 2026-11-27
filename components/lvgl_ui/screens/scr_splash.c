#include "scr_splash.h"
#include "screens.h"
#include "bsp_display.h"

lv_obj_t *scr_splash_root;
static lv_obj_t *s_dots;
static uint8_t s_backlight_animation;

static void animate_backlight(void *var, int32_t brightness)
{
    (void)var;
    bsp_display_set_brightness((uint8_t)brightness);
}

static void animate_dots(void *var, int32_t progress)
{
    static const char *const text[] = {
        "Iniciando", "Iniciando.", "Iniciando..", "Iniciando..."
    };
    unsigned index = (unsigned)progress / 100;
    if (index > 3) index = 3;
    lv_label_set_text((lv_obj_t *)var, text[index]);
}

static void on_splash_event(lv_event_t *event)
{
    switch (lv_event_get_code(event)) {
    case LV_EVENT_SCREEN_LOAD_START: {
        lv_anim_t fade;
        lv_anim_init(&fade);
        lv_anim_set_var(&fade, &s_backlight_animation);
        lv_anim_set_exec_cb(&fade, animate_backlight);
        lv_anim_set_values(&fade, 0, 100);
        lv_anim_set_time(&fade, 800);
        lv_anim_set_path_cb(&fade, lv_anim_path_ease_in_out);
        lv_anim_start(&fade);
        break;
    }
    case LV_EVENT_SCREEN_LOADED: {
        lv_anim_t dots;
        lv_anim_init(&dots);
        lv_anim_set_var(&dots, s_dots);
        lv_anim_set_exec_cb(&dots, animate_dots);
        /* Four equal 300 ms phases, including the final three-dot phase. */
        lv_anim_set_values(&dots, 0, 399);
        lv_anim_set_time(&dots, 1200);
        lv_anim_set_repeat_count(&dots, LV_ANIM_REPEAT_INFINITE);
        lv_anim_start(&dots);
        break;
    }
    case LV_EVENT_PRESSED:
        ui_screens_on_activity();
        ui_screens_navigate(SCREEN_MAIN);
        break;
    case LV_EVENT_SCREEN_UNLOADED:
        lv_anim_del(s_dots, animate_dots);
        break;
    default:
        break;
    }
}

void scr_splash_prepare(void)
{
    scr_splash_root = lv_obj_create(NULL);
    lv_obj_clear_flag(scr_splash_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(scr_splash_root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(scr_splash_root, lv_color_hex(0x101923), 0);
    lv_obj_set_style_text_color(scr_splash_root, lv_color_hex(0xECF4FA), 0);

    lv_obj_t *title = lv_label_create(scr_splash_root);
    lv_label_set_text(title, "ESP MONITOR");
    lv_obj_set_style_text_letter_space(title, 3, 0);
    lv_obj_align(title, LV_ALIGN_CENTER, 0, -40);

    s_dots = lv_label_create(scr_splash_root);
    lv_label_set_text(s_dots, "Iniciando");
    lv_obj_set_width(s_dots, 140);
    lv_obj_set_style_text_align(s_dots, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_color(s_dots, lv_color_hex(0x4DD6B0), 0);
    lv_obj_align(s_dots, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *hint = lv_label_create(scr_splash_root);
    lv_label_set_text(hint, "Toca la pantalla para continuar");
    lv_obj_set_style_text_color(hint, lv_color_hex(0xA4B5C5), 0);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -30);

    /* Decorative labels must never swallow a touch anywhere on the splash. */
    lv_obj_clear_flag(title, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(s_dots, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(hint, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(scr_splash_root, on_splash_event, LV_EVENT_ALL, NULL);
}

void scr_splash_init(void) {}

void scr_splash_uninit(void)
{
    lv_anim_del(s_dots, animate_dots);
    /* Keep the 800 ms hardware fade running even after an early touch. */
}

void scr_splash_step(void) {}
