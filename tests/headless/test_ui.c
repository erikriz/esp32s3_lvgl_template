#include <assert.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "lvgl.h"
#include "lvgl_ui.h"
#include "screens.h"
#include "screens_update.h"
#include "telemetry.h"
#include "scr_meter.h"
#include "scr_chart.h"
#include "scr_history.h"
#include "scr_settings.h"
#include "platform.h"
static lv_color_t frame[320*240];static lv_indev_data_t pointer;
static void flush(lv_disp_drv_t *drv,const lv_area_t *a,lv_color_t *pixels)
{unsigned i=0;for(int y=a->y1;y<=a->y2;++y)for(int x=a->x1;x<=a->x2;++x)frame[y*320+x]=pixels[i++];lv_disp_flush_ready(drv);}
static void read_pointer(lv_indev_drv_t *drv,lv_indev_data_t *data){(void)drv;*data=pointer;}
static void advance(unsigned ms){for(unsigned i=0;i<ms;i+=5){test_time_us+=5000;lv_tick_inc(5);lv_timer_handler();}}
static bool contains(lv_obj_t *root,const char *text)
{if(lv_obj_check_type(root,&lv_label_class)&&strstr(lv_label_get_text(root),text))return true;for(unsigned i=0;i<lv_obj_get_child_cnt(root);++i)if(contains(lv_obj_get_child(root,i),text))return true;return false;}
static lv_obj_t *find_type(lv_obj_t *root,const lv_obj_class_t *type)
{if(lv_obj_check_type(root,type))return root;for(unsigned i=0;i<lv_obj_get_child_cnt(root);++i){lv_obj_t *o=find_type(lv_obj_get_child(root,i),type);if(o)return o;}return NULL;}
static void feed(int32_t centi){test_sample(true,centi);advance(500);}
static void tap(int x,int y){pointer.point.x=x;pointer.point.y=y;pointer.state=LV_INDEV_STATE_PR;advance(50);pointer.state=LV_INDEV_STATE_REL;advance(50);}
static void preview(const char *path)
{FILE *f=fopen(path,"wb");assert(f);fprintf(f,"P6\n320 240\n255\n");for(unsigned i=0;i<320*240;++i){uint16_t c=frame[i].full;unsigned char p[]={(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(p,1,3,f);}fclose(f);}
int main(int argc,char **argv)
{
    lv_init();static lv_color_t pixels[320*10];static lv_disp_draw_buf_t buffer;
    lv_disp_draw_buf_init(&buffer,pixels,NULL,320*10);static lv_disp_drv_t disp;lv_disp_drv_init(&disp);
    disp.hor_res=320;disp.ver_res=240;disp.draw_buf=&buffer;disp.flush_cb=flush;lv_disp_drv_register(&disp);
    static lv_indev_drv_t input;lv_indev_drv_init(&input);input.type=LV_INDEV_TYPE_POINTER;input.read_cb=read_pointer;lv_indev_drv_register(&input);
    lvgl_ui_start();advance(80);assert(contains(scr_meter_root,"SIN SENSOR"));
    feed(4200);assert(telemetry_count()==1 && telemetry_level()==TELEMETRY_NORMAL);
    assert(!scr_chart_select_point(0) && !scr_chart_select_point(UINT32_MAX));
    assert(scr_chart_select_point(119));assert(contains(scr_chart_root,"42.00 C"));
    feed(6000);assert(telemetry_level()==TELEMETRY_WARNING && telemetry_alert_count()==1);
    assert(contains(scr_chart_root,"42.00 C")); /* Selection follows its sample while the series shifts. */
    feed(7500);assert(telemetry_level()==TELEMETRY_CRITICAL && telemetry_alert_count()==2);
    assert(ui_screens_get_current()==SCREEN_MAIN); /* No forced alert navigation. */
    feed(7600);assert(telemetry_alert_count()==2);
    tap(280,222);assert(ui_screens_get_current()==SCREEN_SETTINGS);
    lv_obj_t *slider=find_type(scr_settings_root,&lv_slider_class);assert(slider);
    lv_slider_set_value(slider,80,LV_ANIM_OFF);lv_event_send(slider,LV_EVENT_VALUE_CHANGED,NULL);
    advance(25);assert(telemetry_level()==TELEMETRY_NORMAL); /* No new sample needed. */
    lv_slider_set_value(slider,55,LV_ANIM_OFF);lv_event_send(slider,LV_EVENT_VALUE_CHANGED,NULL);advance(25);
    assert(telemetry_level()==TELEMETRY_CRITICAL);
    for(int i=0;i<135;++i)feed(4000+i);
    assert(telemetry_count()==120);
    telemetry_sample_t first,last;assert(telemetry_sample(0,&first) && telemetry_sample(119,&last));
    assert(first.centi==4015 && last.centi==4134 && !telemetry_sample(120,&last));
    int32_t minimum,maximum;double average;assert(telemetry_statistics(&minimum,&maximum,&average));
    assert(minimum==4015 && maximum==4134 && average==4074.5);
    ui_screens_navigate(SCREEN_CHART);advance(40);
    lv_obj_t *plot=find_type(scr_chart_root,&lv_chart_class);assert(plot);
    pointer.point.x=280;pointer.point.y=95;pointer.state=LV_INDEV_STATE_PR;advance(60);
    uint32_t picked=lv_chart_get_pressed_point(plot);assert(picked<120);
    telemetry_sample_t selected;telemetry_sample(picked,&selected);char selected_text[40];
    snprintf(selected_text,sizeof(selected_text),"%.2f C",selected.centi/100.0);
    assert(contains(scr_chart_root,selected_text));
    pointer.state=LV_INDEV_STATE_REL;advance(60);
    for(int i=0;i<14;++i){feed(4000);feed(8000);}
    assert(telemetry_alert_count()==10);
    telemetry_alert_t previous,current;telemetry_alert(0,&previous);
    for(unsigned i=1;i<10;++i){telemetry_alert(i,&current);assert(current.uptime_ms>previous.uptime_ms);previous=current;}
    ui_screens_navigate(SCREEN_HISTORY);advance(40);lv_obj_t *table=find_type(scr_history_root,&lv_table_class);
    assert(table && lv_table_get_row_cnt(table)==11);
    ui_screens_navigate(SCREEN_CHART);advance(40);
    assert(scr_chart_select_point(119) && contains(scr_chart_root,"80.00 C"));
    /* Pointer event on chart moves the real LVGL cursor without invalid indices. */
    tap(280,95);
    test_sample(false,0);advance(30);assert(!telemetry_available() && contains(scr_meter_root,"No disponible"));
    test_sample(true,-500);advance(30);telemetry_sample(119,&last);assert(last.centi==-500);
    ui_update_cmd((ui_update_cmd_t)-1,NULL);advance(30);
    struct rlimit no_core={0,0};setrlimit(RLIMIT_CORE,&no_core);
    pid_t child=fork();assert(child>=0);
    if(child==0){freopen("/dev/null","w",stderr);test_task=2;ui_update_screens();_exit(0);}
    int result;waitpid(child,&result,0);assert(WIFSIGNALED(result)&&WTERMSIG(result)==SIGABRT);
    feed(6600);ui_screens_navigate(SCREEN_MAIN);advance(400);
    if(argc>1)preview(argv[1]);
    if(argc>2){ui_screens_navigate(SCREEN_CHART);advance(300);preview(argv[2]);}
    if(argc>3){ui_screens_navigate(SCREEN_HISTORY);advance(300);preview(argv[3]);}
    puts("PASS: queued samples, 120-point retention/statistics, cursor bounds, 10 alerts, next-tick threshold, signed values, task-context assert");
    return 0;
}
