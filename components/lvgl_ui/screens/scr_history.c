#include "scr_history.h"
#include "monitor_widgets.h"
#include "telemetry.h"
#include <stdio.h>
lv_obj_t *scr_history_root;
static lv_obj_t *table,*empty_label;
void scr_history_refresh(void)
{
    telemetry_assert_ui_context();
    unsigned count=telemetry_alert_count();
    lv_table_set_row_cnt(table,count+1);
    if(count)lv_obj_add_flag(empty_label,LV_OBJ_FLAG_HIDDEN);
    else lv_obj_clear_flag(empty_label,LV_OBJ_FLAG_HIDDEN);
    for(unsigned i=0;i<count;++i) {
        telemetry_alert_t alert;telemetry_alert(i,&alert);
        uint64_t seconds=alert.uptime_ms/1000;char text[48];
        snprintf(text,sizeof(text),"%02llu:%02u:%02u",(unsigned long long)(seconds/3600),(unsigned)(seconds/60%60),(unsigned)(seconds%60));
        lv_table_set_cell_value(table,i+1,0,text);
        snprintf(text,sizeof(text),"%.2f C",alert.centi/100.0);
        lv_table_set_cell_value(table,i+1,1,text);
        lv_table_set_cell_value(table,i+1,2,alert.level==TELEMETRY_CRITICAL?"Critico":"Alerta");
    }
}
void scr_history_prepare(void)
{
    scr_history_root=monitor_screen("HISTORIAL | ultimas 10 alertas");
    table=lv_table_create(scr_history_root);lv_obj_set_pos(table,8,38);lv_obj_set_size(table,304,162);
    lv_table_set_col_cnt(table,3);
    lv_table_set_col_width(table,0,105);lv_table_set_col_width(table,1,91);lv_table_set_col_width(table,2,96);
    lv_obj_set_style_pad_top(table,6,LV_PART_ITEMS);lv_obj_set_style_pad_bottom(table,6,LV_PART_ITEMS);
    lv_obj_set_style_bg_color(table,lv_color_hex(0x172635),LV_PART_ITEMS);
    lv_obj_set_style_text_color(table,lv_color_hex(0xEAF4FA),LV_PART_ITEMS);
    lv_table_set_cell_value(table,0,0,"Uptime");lv_table_set_cell_value(table,0,1,"Temp.");lv_table_set_cell_value(table,0,2,"Nivel");
    empty_label=monitor_label(scr_history_root,"Todavia no hay alertas",22,93);
}
void scr_history_init(void) { scr_history_refresh(); }
void scr_history_uninit(void) {}
void scr_history_step(void) {}
