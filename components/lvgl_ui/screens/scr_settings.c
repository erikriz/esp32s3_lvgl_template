#include "scr_settings.h"
#include "monitor_widgets.h"
#include "telemetry.h"
#include <stdio.h>
lv_obj_t *scr_settings_root;
static lv_obj_t *slider,*description;
static void refresh_description(void)
{
    char text[96];snprintf(text,sizeof(text),"Alerta desde %d C\nCritico desde %d C",telemetry_threshold(),telemetry_threshold()+15);
    lv_label_set_text(description,text);
}
static void on_threshold(lv_event_t *event)
{
    (void)event;
    telemetry_set_threshold(lv_slider_get_value(slider));
    refresh_description();
}
void scr_settings_prepare(void)
{
    scr_settings_root=monitor_screen("AJUSTES | umbral de temperatura");
    description=monitor_label(scr_settings_root,"",12,46);
    lv_obj_set_style_text_line_space(description,8,0);
    slider=lv_slider_create(scr_settings_root);lv_obj_set_pos(slider,25,115);lv_obj_set_size(slider,270,14);
    lv_slider_set_range(slider,30,85);lv_obj_add_event_cb(slider,on_threshold,LV_EVENT_VALUE_CHANGED,NULL);
    monitor_label(scr_settings_root,"Cambio efectivo en el siguiente tick",12,153);
    monitor_label(scr_settings_root,"Las alertas no interrumpen la navegacion",12,182);
}
void scr_settings_init(void) { lv_slider_set_value(slider,telemetry_threshold(),LV_ANIM_OFF);refresh_description(); }
void scr_settings_uninit(void) {}
void scr_settings_step(void) {}
