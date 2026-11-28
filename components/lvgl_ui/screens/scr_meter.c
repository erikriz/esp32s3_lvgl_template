#include "scr_meter.h"
#include "monitor_widgets.h"
#include "telemetry.h"
#include <stdio.h>
lv_obj_t *scr_meter_root;
static lv_obj_t *meter,*value_label,*state_label,*limits_label,*color_arc;
static lv_meter_indicator_t *needle;
static lv_meter_indicator_t *ranges[3];
static int32_t needle_value=20;
static uint32_t animated_sequence;
static void animate_needle(void *unused,int32_t value)
{
    (void)unused;
    telemetry_assert_ui_context();
    needle_value=value;
    lv_meter_set_indicator_value(meter,needle,value);
}
void scr_meter_refresh(void)
{
    telemetry_assert_ui_context();
    uint32_t color=monitor_level_color();
    lv_obj_set_style_arc_color(color_arc,lv_color_hex(color),LV_PART_MAIN);
    lv_obj_set_style_text_color(state_label,lv_color_hex(color),0);
    lv_label_set_text(state_label,monitor_level_text());
    char text[80];
    snprintf(text,sizeof(text),"Alerta: %d C\nCritico: %d C",telemetry_threshold(),telemetry_threshold()+15);
    lv_label_set_text(limits_label,text);
    lv_meter_set_indicator_start_value(meter,ranges[0],20);
    lv_meter_set_indicator_end_value(meter,ranges[0],telemetry_threshold());
    lv_meter_set_indicator_start_value(meter,ranges[1],telemetry_threshold());
    lv_meter_set_indicator_end_value(meter,ranges[1],telemetry_threshold()+15);
    lv_meter_set_indicator_start_value(meter,ranges[2],telemetry_threshold()+15);
    lv_meter_set_indicator_end_value(meter,ranges[2],100);
    telemetry_sample_t sample;
    if(telemetry_available() && telemetry_sample(telemetry_count()-1,&sample)) {
        snprintf(text,sizeof(text),"%.2f \xc2\xb0" "C",sample.centi/100.0);
        lv_label_set_text(value_label,text);
        if(animated_sequence!=sample.sequence) {
            animated_sequence=sample.sequence;
            lv_anim_t animation;lv_anim_init(&animation);
            lv_anim_set_var(&animation,meter);lv_anim_set_exec_cb(&animation,animate_needle);
            int32_t target=(sample.centi+50)/100;
            if(target<20)target=20;
            if(target>100)target=100;
            lv_anim_set_values(&animation,needle_value,target);
            lv_anim_set_time(&animation,350);lv_anim_set_path_cb(&animation,lv_anim_path_ease_in_out);
            lv_anim_start(&animation);
        }
    } else {
        lv_anim_del(meter,animate_needle);
        lv_label_set_text(value_label,"No disponible");
    }
}
void scr_meter_prepare(void)
{
    scr_meter_root=monitor_screen("TEMPERATURA DEL CHIP");
    color_arc=lv_arc_create(scr_meter_root);lv_obj_set_size(color_arc,152,152);lv_obj_set_pos(color_arc,5,38);
    lv_arc_set_bg_angles(color_arc,0,270);lv_arc_set_rotation(color_arc,135);
    lv_obj_set_style_arc_opa(color_arc,LV_OPA_TRANSP,LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(color_arc,6,LV_PART_MAIN);
    lv_obj_remove_style(color_arc,NULL,LV_PART_KNOB);lv_obj_clear_flag(color_arc,LV_OBJ_FLAG_CLICKABLE);
    meter=lv_meter_create(scr_meter_root);lv_obj_set_size(meter,138,138);lv_obj_set_pos(meter,12,45);
    lv_obj_set_style_bg_color(meter,lv_color_hex(0x172635),0);
    lv_obj_set_style_text_color(meter,lv_color_hex(0xCFDCE6),LV_PART_TICKS);
    lv_meter_scale_t *scale=lv_meter_add_scale(meter);
    lv_meter_set_scale_ticks(meter,scale,17,1,5,lv_color_hex(0x839CAF));
    lv_meter_set_scale_major_ticks(meter,scale,4,2,8,lv_color_hex(0xCFDCE6),10);
    lv_meter_set_scale_range(meter,scale,20,100,270,135);
    ranges[0]=lv_meter_add_arc(meter,scale,3,lv_color_hex(0x4DD6B0),-7);
    ranges[1]=lv_meter_add_arc(meter,scale,3,lv_color_hex(0xF4C76A),-7);
    ranges[2]=lv_meter_add_arc(meter,scale,3,lv_color_hex(0xF77676),-7);
    needle=lv_meter_add_needle_line(meter,scale,3,lv_color_hex(0x4DD6B0),-12);
    lv_meter_set_indicator_value(meter,needle,20);
    state_label=monitor_label(scr_meter_root,"SIN SENSOR",166,48);
    value_label=monitor_label(scr_meter_root,"Esperando...",166,82);
    limits_label=monitor_label(scr_meter_root,"",166,120);
    monitor_label(scr_meter_root,"Muestreo real cada 500 ms",12,186);
}
void scr_meter_init(void) { scr_meter_refresh(); }
void scr_meter_uninit(void) {}
void scr_meter_step(void) {}
