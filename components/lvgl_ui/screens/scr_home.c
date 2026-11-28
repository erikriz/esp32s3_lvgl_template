#include "scr_home.h"
#include "ui_widgets.h"
#include "bsp_metrics.h"
#include <math.h>
#include <stdio.h>
lv_obj_t *scr_home_root;
static lv_obj_t *battery, *temperature, *uptime, *status;
static lv_timer_t *refresh_timer;
void scr_home_refresh(void)
{
    bsp_metrics_t m;
    bsp_metrics_read(&m);
    char text[80];
    if (isfinite(m.battery_v)) {
        int percent = (int)lroundf((m.battery_v - 3.0f) * 100 / 1.2f);
        percent = percent < 0 ? 0 : percent > 100 ? 100 : percent;
        snprintf(text, sizeof(text), "Bateria: %d%% (%.2f V, estimado)", percent, (double)m.battery_v);
    } else snprintf(text, sizeof(text), "Bateria: ADC no disponible");
    lv_label_set_text(battery, text);
    if (isfinite(m.chip_c)) snprintf(text, sizeof(text), "Chip: %.1f \xc2\xb0" "C", (double)m.chip_c);
    else snprintf(text, sizeof(text), "Chip: no disponible");
    lv_label_set_text(temperature, text);
    snprintf(text, sizeof(text), "Activo: %02llu:%02u:%02u", (unsigned long long)(m.uptime_s / 3600),
             (unsigned)(m.uptime_s / 60 % 60), (unsigned)(m.uptime_s % 60));
    lv_label_set_text(uptime, text);
    const char *state = !isfinite(m.chip_c) ? LV_SYMBOL_WARNING " Sin sensor" :
        m.chip_c >= 70 ? LV_SYMBOL_CLOSE " CRITICO" : m.chip_c >= 55 ? LV_SYMBOL_WARNING " ALERTA" : LV_SYMBOL_OK " NORMAL";
    uint32_t color = !isfinite(m.chip_c) ? 0xA4B5C5 : m.chip_c >= 70 ? 0xF77676 : m.chip_c >= 55 ? 0xF4C76A : 0x4DD6B0;
    lv_label_set_text(status, state);
    lv_obj_set_style_text_color(status, lv_color_hex(color), 0);
}
static void refresh(lv_timer_t *timer) { (void)timer; scr_home_refresh(); }
void scr_home_prepare(void)
{
    scr_home_root = ui_widgets_screen("HOME | datos reales");
    status = ui_widgets_label(scr_home_root, "Leyendo...", 12, 45);
    battery = ui_widgets_label(scr_home_root, "Bateria...", 12, 79);
    temperature = ui_widgets_label(scr_home_root, "Chip...", 12, 110);
    uptime = ui_widgets_label(scr_home_root, "Activo...", 12, 141);
    ui_widgets_label(scr_home_root, "BOOT: refrescar | Desliza para navegar", 12, 177);
}
void scr_home_init(void) { scr_home_refresh(); refresh_timer = lv_timer_create(refresh, 1000, NULL); }
void scr_home_uninit(void) { if (refresh_timer) lv_timer_del(refresh_timer); refresh_timer = NULL; }
void scr_home_step(void) {}
