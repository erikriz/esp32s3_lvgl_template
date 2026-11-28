#include "lvgl_ui.h"
#include "sensor_sampler.h"
#include "telemetry.h"
#include "monitor_widgets.h"
#include "scr_meter.h"
#include "scr_chart.h"
#include "scr_history.h"
#include "esp_timer.h"
#include "screens.h"
#include "screens_update.h"
#include "screens_timeout.h"

#define UI_STEP_PERIOD_MS 20

static void ui_step_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    ui_screens_step();
    telemetry_step((uint64_t)esp_timer_get_time()/1000);
    ui_update_screens();
    static uint32_t revision = UINT32_MAX;
    if (revision != telemetry_revision()) {
        revision = telemetry_revision();
        scr_meter_refresh();
        scr_chart_refresh();
        scr_history_refresh();
    }
    disp_timeout_step();
}

static void enqueue_sensor(bool valid,int32_t centi)
{
    /* This sink runs in the sensor task. Only transfer data to the queue. */
    ui_update_cmd(valid ? UI_UPDATE_TEMPERATURA : UI_UPDATE_SENSOR_ERROR,(void *)(intptr_t)centi);
}

static void bootstrap(lv_timer_t *timer)
{
    (void)timer;
    telemetry_init();
    ui_update_init();
    disp_timeout_init(TIMEOUT_NEVER, TIMEOUT_NEVER);

    ui_screens_prepare();
    ui_screens_navigate(SCREEN_MAIN);
    monitor_navigation_init();
    ui_screens_step();
    if(sensor_sampler_start(enqueue_sensor) != ESP_OK) telemetry_sensor_error();

    lv_timer_create(ui_step_timer_cb, UI_STEP_PERIOD_MS, NULL);
}

void lvgl_ui_start(void)
{
    lv_timer_set_repeat_count(lv_timer_create(bootstrap,1,NULL),1);
}
