#include "monitor_widgets.h"
#include "telemetry.h"
#include "screens.h"
static lv_obj_t *buttons[SCREEN_MAX];
lv_obj_t *monitor_label(lv_obj_t *root, const char *text, int x, int y)
{
    lv_obj_t *label = lv_label_create(root);
    lv_label_set_text(label,text); lv_obj_set_pos(label,x,y);
    return label;
}
lv_obj_t *monitor_screen(const char *title)
{
    lv_obj_t *root = lv_obj_create(NULL);
    lv_obj_clear_flag(root,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(root,lv_color_hex(0x101923),0);
    lv_obj_set_style_text_color(root,lv_color_hex(0xEAF4FA),0);
    monitor_label(root,title,12,10);
    return root;
}
uint32_t monitor_level_color(void)
{
    switch(telemetry_level()) {
    case TELEMETRY_NORMAL: return 0x4DD6B0;
    case TELEMETRY_WARNING: return 0xF4C76A;
    case TELEMETRY_CRITICAL: return 0xF77676;
    default: return 0xA4B5C5;
    }
}
const char *monitor_level_text(void)
{
    switch(telemetry_level()) {
    case TELEMETRY_NORMAL: return "NORMAL";
    case TELEMETRY_WARNING: return "ALERTA";
    case TELEMETRY_CRITICAL: return "CRITICO";
    default: return "SIN SENSOR";
    }
}
static void navigate(lv_event_t *event) { ui_screens_navigate((ui_screens_t)(uintptr_t)lv_event_get_user_data(event)); }
void monitor_navigation_init(void)
{
    lv_obj_t *bar=lv_obj_create(lv_layer_top());
    lv_obj_set_size(bar,320,34); lv_obj_align(bar,LV_ALIGN_BOTTOM_MID,0,0);
    lv_obj_clear_flag(bar,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(bar,0,0);lv_obj_set_style_border_width(bar,0,0);
    lv_obj_set_style_radius(bar,0,0);lv_obj_set_style_pad_column(bar,0,0);
    lv_obj_set_flex_flow(bar,LV_FLEX_FLOW_ROW);
    static const char *const names[]={"Medidor","Grafico","Alertas","Ajustes"};
    for(int i=0;i<SCREEN_MAX;++i) {
        buttons[i]=lv_btn_create(bar); lv_obj_set_size(buttons[i],80,34);
        lv_obj_set_style_pad_all(buttons[i],0,0);
        lv_obj_set_style_bg_color(buttons[i],lv_color_hex(0x243648),0);
        lv_obj_set_style_bg_color(buttons[i],lv_color_hex(0x007E77),LV_STATE_CHECKED);
        lv_obj_add_event_cb(buttons[i],navigate,LV_EVENT_CLICKED,(void *)(uintptr_t)i);
        lv_obj_t *label=lv_label_create(buttons[i]);lv_label_set_text(label,names[i]);lv_obj_center(label);
    }
    monitor_navigation_sync();
}
void monitor_navigation_sync(void)
{
    for(int i=0;i<SCREEN_MAX;++i) {
        if(i==ui_screens_get_current())lv_obj_add_state(buttons[i],LV_STATE_CHECKED);
        else lv_obj_clear_state(buttons[i],LV_STATE_CHECKED);
    }
}
