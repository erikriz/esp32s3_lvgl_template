#include "scr_home.h"

#include <math.h>
#include <stdio.h>
#include "bsp_battery.h"
#include "bsp_temperature.h"
#include "esp_timer.h"

lv_obj_t *scr_home_root;
static lv_obj_t *s_battery_arc;
static lv_obj_t *s_battery_percent;
static lv_obj_t *s_battery_voltage;
static lv_obj_t *s_temperature;
static lv_obj_t *s_uptime;
static lv_timer_t *s_refresh_timer;

static lv_obj_t *make_label(const char *text, int x, int y, uint32_t color)
{
    lv_obj_t *label = lv_label_create(scr_home_root);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    lv_obj_set_style_text_color(label, lv_color_hex(color), 0);
    return label;
}

static void refresh_hardware(lv_timer_t *timer)
{
    (void)timer;
    char text[48];
    float volts;
    if (bsp_battery_read_voltage(&volts, NULL) == ESP_OK && isfinite(volts)) {
        /* Voltage-based estimate, not a coulomb-counting fuel gauge. */
        int percent = (int)lroundf((volts - 3.0f) * 100.0f / 1.2f);
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        lv_arc_set_value(s_battery_arc, percent);
        snprintf(text, sizeof(text), "%d%%", percent);
        lv_label_set_text(s_battery_percent, text);
        snprintf(text, sizeof(text), "%.2f V | estimado", (double)volts);
        lv_label_set_text(s_battery_voltage, text);
        uint32_t color = percent <= 20 ? 0xF77676 : percent <= 50 ? 0xF4C76A : 0x4DD6B0;
        lv_obj_set_style_arc_color(s_battery_arc, lv_color_hex(color), LV_PART_INDICATOR);
    } else {
        lv_arc_set_value(s_battery_arc, 0);
        lv_label_set_text(s_battery_percent, "--%");
        lv_label_set_text(s_battery_voltage, "ADC no disponible");
        lv_obj_set_style_arc_color(s_battery_arc, lv_color_hex(0xA4B5C5), LV_PART_INDICATOR);
    }
    lv_obj_align_to(s_battery_percent, s_battery_arc, LV_ALIGN_CENTER, 0, 0);

    float celsius;
    if (bsp_temperature_get_celsius(&celsius) == ESP_OK && isfinite(celsius)) {
        /* libc snprintf formats floats; LVGL's own formatter need not. */
        snprintf(text, sizeof(text), "%.1f \xc2\xb0" "C", (double)celsius);
        lv_label_set_text(s_temperature, text);
    } else {
        lv_label_set_text(s_temperature, "No disponible");
    }

    uint64_t seconds = (uint64_t)esp_timer_get_time() / 1000000ULL;
    snprintf(text, sizeof(text), "%02llu:%02u:%02u",
             (unsigned long long)(seconds / 3600),
             (unsigned)((seconds / 60) % 60), (unsigned)(seconds % 60));
    lv_label_set_text(s_uptime, text);
}

void scr_home_prepare(void)
{
    scr_home_root = lv_obj_create(NULL);
    lv_obj_clear_flag(scr_home_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(scr_home_root, lv_color_hex(0x101923), 0);

    make_label("ESP MONITOR", 16, 12, 0xECF4FA);
    make_label("Lecturas reales | cada 1 s", 16, 34, 0xA4B5C5);

    s_battery_arc = lv_arc_create(scr_home_root);
    lv_obj_set_size(s_battery_arc, 114, 114);
    lv_obj_set_pos(s_battery_arc, 16, 66);
    lv_arc_set_range(s_battery_arc, 0, 100);
    lv_arc_set_rotation(s_battery_arc, 135);
    lv_arc_set_bg_angles(s_battery_arc, 0, 270);
    lv_arc_set_value(s_battery_arc, 0);
    lv_obj_set_style_arc_color(s_battery_arc, lv_color_hex(0x283A4B), LV_PART_MAIN);
    lv_obj_set_style_arc_width(s_battery_arc, 10, LV_PART_MAIN);
    lv_obj_set_style_arc_width(s_battery_arc, 10, LV_PART_INDICATOR);
    lv_obj_remove_style(s_battery_arc, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(s_battery_arc, LV_OBJ_FLAG_CLICKABLE);
    s_battery_percent = make_label("--%", 0, 0, 0xECF4FA);
    lv_obj_align_to(s_battery_percent, s_battery_arc, LV_ALIGN_CENTER, 0, 0);

    make_label("BATERIA", 41, 181, 0xA4B5C5);
    s_battery_voltage = make_label("Leyendo ADC...", 16, 201, 0xA4B5C5);
    make_label("TEMP. DEL CHIP", 145, 70, 0xA4B5C5);
    s_temperature = make_label("Leyendo...", 145, 94, 0x4DD6B0);
    make_label("TIEMPO ACTIVO", 145, 141, 0xA4B5C5);
    s_uptime = make_label("00:00:00", 145, 165, 0xECF4FA);
    make_label("ESP32-S3 / LVGL 8.4", 16, 224, 0xA4B5C5);
}

void scr_home_init(void)
{
    if (s_refresh_timer) return;
    refresh_hardware(NULL);
    s_refresh_timer = lv_timer_create(refresh_hardware, 1000, NULL);
}

void scr_home_uninit(void)
{
    if (s_refresh_timer) {
        lv_timer_del(s_refresh_timer);
        s_refresh_timer = NULL;
    }
}

void scr_home_step(void) {}
