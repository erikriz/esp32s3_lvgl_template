#include "scr_chart.h"
#include "monitor_widgets.h"
#include "telemetry.h"
#include <stdio.h>
lv_obj_t *scr_chart_root;
static lv_obj_t *chart,*stats_label,*point_label;
static lv_chart_series_t *series;
static lv_chart_cursor_t *cursor;
static uint32_t rendered_sequence, selected_sequence;
static void refresh_cursor(void)
{
    unsigned count=telemetry_count();
    uint32_t first=telemetry_sequence()-count+1;
    if(!selected_sequence || selected_sequence<first || selected_sequence>telemetry_sequence()) {
        selected_sequence=0;
        lv_chart_set_cursor_point(chart,cursor,series,LV_CHART_POINT_NONE);
        lv_label_set_text(point_label,"Toca el grafico para ver un valor");
        return;
    }
    telemetry_sample_t sample;
    telemetry_sample(selected_sequence-first,&sample);
    unsigned display_point=TELEMETRY_POINTS-count+selected_sequence-first;
    lv_chart_set_cursor_point(chart,cursor,series,(uint16_t)display_point);
    char text[80];
    snprintf(text,sizeof(text),"Punto: %.2f C | %.1f s",sample.centi/100.0,sample.uptime_ms/1000.0);
    lv_label_set_text(point_label,text);
}
bool scr_chart_select_point(uint32_t point)
{
    telemetry_assert_ui_context();
    unsigned count=telemetry_count();
    if(point>=TELEMETRY_POINTS || point<TELEMETRY_POINTS-count) return false;
    unsigned index=point-(TELEMETRY_POINTS-count);
    telemetry_sample_t sample;
    if(!telemetry_sample(index,&sample)) return false;
    selected_sequence=sample.sequence;
    refresh_cursor();
    return true;
}
static void select_point(lv_event_t *event)
{
    (void)event;
    scr_chart_select_point(lv_chart_get_pressed_point(chart));
}
void scr_chart_refresh(void)
{
    telemetry_assert_ui_context();
    unsigned count=telemetry_count();
    uint32_t total=telemetry_sequence(), first=total-count+1;
    uint32_t from=rendered_sequence+1;
    if(from<first) { lv_chart_set_all_value(chart,series,LV_CHART_POINT_NONE); from=first; }
    for(uint32_t seq=from;seq<=total;++seq) {
        telemetry_sample_t sample;
        if(telemetry_sample(seq-first,&sample)) lv_chart_set_next_value(chart,series,(lv_coord_t)sample.centi);
    }
    rendered_sequence=total;
    int32_t minimum,maximum; double mean;
    if(telemetry_statistics(&minimum,&maximum,&mean)) {
        char text[80];
        snprintf(text,sizeof(text),"Min %.1f | Max %.1f | Media %.1f C",minimum/100.0,maximum/100.0,mean/100.0);
        lv_label_set_text(stats_label,text);
    } else lv_label_set_text(stats_label,"Esperando muestras reales...");
    refresh_cursor();
}
void scr_chart_prepare(void)
{
    scr_chart_root=monitor_screen("GRAFICO | 120 muestras / 500 ms");
    chart=lv_chart_create(scr_chart_root);lv_obj_set_pos(chart,12,40);lv_obj_set_size(chart,296,112);
    lv_obj_set_style_bg_color(chart,lv_color_hex(0x172635),0);
    lv_obj_set_style_line_color(chart,lv_color_hex(0x304558),LV_PART_MAIN);
    lv_obj_set_style_size(chart,0,LV_PART_INDICATOR);
    lv_chart_set_type(chart,LV_CHART_TYPE_LINE);
    lv_chart_set_point_count(chart,TELEMETRY_POINTS);
    lv_chart_set_range(chart,LV_CHART_AXIS_PRIMARY_Y,2000,10000);
    lv_chart_set_update_mode(chart,LV_CHART_UPDATE_MODE_SHIFT);
    lv_chart_set_div_line_count(chart,5,5);
    series=lv_chart_add_series(chart,lv_color_hex(0x4DD6B0),LV_CHART_AXIS_PRIMARY_Y);
    lv_chart_set_all_value(chart,series,LV_CHART_POINT_NONE);
    cursor=lv_chart_add_cursor(chart,lv_color_hex(0xEAF4FA),LV_DIR_HOR|LV_DIR_VER);
    lv_chart_set_cursor_point(chart,cursor,series,LV_CHART_POINT_NONE);
    lv_obj_add_event_cb(chart,select_point,LV_EVENT_VALUE_CHANGED,NULL);
    stats_label=monitor_label(scr_chart_root,"Esperando muestras reales...",12,161);
    point_label=monitor_label(scr_chart_root,"Toca el grafico para ver un valor",12,184);
}
void scr_chart_init(void) { scr_chart_refresh(); }
void scr_chart_uninit(void) {}
void scr_chart_step(void) {}
