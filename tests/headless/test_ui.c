#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "lvgl_ui.h"
#include "screens.h"
#include "screens_update.h"
#include "screens_timeout.h"
#include "ui_controls.h"
#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "bsp_display.h"
#include "platform.h"
static lv_indev_data_t pointer;
static lv_color_t frame[320*240];
static void flush(lv_disp_drv_t *drv, const lv_area_t *a, lv_color_t *pixels)
{
    unsigned i = 0;
    for (int y=a->y1; y<=a->y2; ++y) for(int x=a->x1; x<=a->x2; ++x) frame[y*320+x]=pixels[i++];
    lv_disp_flush_ready(drv);
}
static void read_pointer(lv_indev_drv_t *d, lv_indev_data_t *data) { (void)d; *data=pointer; }
static void advance(unsigned ms) { for(unsigned t=0;t<ms;t+=5) { lv_tick_inc(5); lv_timer_handler(); } }
static lv_obj_t *find_type(lv_obj_t *root, const lv_obj_class_t *type)
{
    if(lv_obj_check_type(root,type)) return root;
    for(unsigned i=0;i<lv_obj_get_child_cnt(root);++i) { lv_obj_t *o=find_type(lv_obj_get_child(root,i),type); if(o)return o; }
    return NULL;
}
static bool contains(lv_obj_t *root,const char *part)
{
    if(lv_obj_check_type(root,&lv_label_class) && strstr(lv_label_get_text(root),part))return true;
    for(unsigned i=0;i<lv_obj_get_child_cnt(root);++i) if(contains(lv_obj_get_child(root,i),part))return true;
    return false;
}
static void swipe(bool left)
{
    pointer.point.y=65; pointer.point.x=left?280:40; pointer.state=LV_INDEV_STATE_PR; advance(60);
    for(int i=0;i<7;++i) { pointer.point.x += left?-30:30; advance(35); }
    pointer.state=LV_INDEV_STATE_REL; advance(80);
}
static void boot(void) { test_press_boot(); advance(150); }
static void preview(const char *path)
{
    FILE *f=fopen(path,"wb"); assert(f); fprintf(f,"P6\n320 240\n255\n");
    for(unsigned i=0;i<320*240;++i) { uint16_t c=frame[i].full; unsigned char rgb[]={(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31}; fwrite(rgb,1,3,f); }
    fclose(f);
}
int main(int argc,char **argv)
{
    lv_init(); static lv_color_t pixels[320*10]; static lv_disp_draw_buf_t buffer;
    lv_disp_draw_buf_init(&buffer,pixels,NULL,320*10); static lv_disp_drv_t disp; lv_disp_drv_init(&disp);
    disp.hor_res=320;disp.ver_res=240;disp.draw_buf=&buffer;disp.flush_cb=flush;lv_disp_drv_register(&disp);
    static lv_indev_drv_t input;lv_indev_drv_init(&input);input.type=LV_INDEV_TYPE_POINTER;input.read_cb=read_pointer;lv_indev_drv_register(&input);
    lvgl_ui_start();advance(80);
    assert(ui_screens_get_current()==SCREEN_MAIN && contains(scr_home_root,"NORMAL"));
    lv_obj_t *bar=ui_controls_navigation(); assert(bar);
    unsigned reads=test_reads;boot();assert(test_reads==reads+1);
    test_metrics.chip_c=60;advance(1000);assert(contains(scr_home_root,"ALERTA"));
    test_metrics.chip_c=75;advance(1000);assert(contains(scr_home_root,"CRITICO"));
    swipe(true);assert(ui_screens_get_current()==SCREEN_SYSTEM);
    assert(lv_obj_has_state(lv_obj_get_child(bar,1),LV_STATE_CHECKED));
    assert(!lv_obj_has_state(lv_obj_get_child(bar,0),LV_STATE_CHECKED));
    assert(contains(scr_system_root,"160 MHz") && contains(scr_system_root,"16 MB"));
    boot();assert(test_resets==1 && contains(scr_system_root,"200000 B"));
    swipe(true);assert(ui_screens_get_current()==SCREEN_SETTINGS);
    assert(lv_obj_has_state(lv_obj_get_child(bar,2),LV_STATE_CHECKED));
    assert(ui_controls_navigation()==bar);
    lv_obj_t *slider=find_type(scr_settings_root,&lv_slider_class);assert(slider);
    lv_slider_set_value(slider,35,LV_ANIM_OFF);lv_event_send(slider,LV_EVENT_VALUE_CHANGED,NULL);
    assert(bsp_display_get_brightness()==35 && contains(scr_settings_root,"35%"));
    lv_obj_t *toggle=find_type(scr_settings_root,&lv_switch_class);assert(toggle);
    lv_obj_clear_state(toggle,LV_STATE_CHECKED);lv_event_send(toggle,LV_EVENT_VALUE_CHANGED,NULL);
    assert(!ui_controls_timeout_enabled());advance(31000);assert(disp_is_on());
    boot();assert(ui_controls_get_brightness()==80 && ui_controls_timeout_enabled());
    lv_slider_set_value(slider,55,LV_ANIM_OFF);lv_event_send(slider,LV_EVENT_VALUE_CHANGED,NULL);
    advance(31000);assert(!disp_is_on() && bsp_display_get_brightness()==0);
    ui_screens_on_activity();advance(40);assert(disp_is_on() && bsp_display_get_brightness()==55);
    swipe(false);assert(ui_screens_get_current()==SCREEN_SYSTEM);
    swipe(false);assert(ui_screens_get_current()==SCREEN_MAIN);
    test_metrics.chip_c=NAN;advance(1000);assert(contains(scr_home_root,"Sin sensor"));
    ui_update_cmd((ui_update_cmd_t)-1,NULL);advance(50);
    if(argc>1) {ui_screens_navigate(SCREEN_SETTINGS);advance(300);assert(lv_obj_has_state(lv_obj_get_child(bar,2),LV_STATE_CHECKED));preview(argv[1]);}
    puts("PASS: real swipes, persistent navigation, queued BOOT/group input, status thresholds, brightness, reset, timeout and wake");
    return 0;
}
