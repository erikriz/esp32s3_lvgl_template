#include "lvgl_ui.h"
#include "ui_controls.h"
#include "bsp_button.h"
#include "esp_log.h"
#include "screens.h"
#include "screens_update.h"
#include "screens_timeout.h"

#define UI_STEP_PERIOD_MS 20

static void ui_step_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    ui_screens_step();
    ui_update_screens();
    disp_timeout_step();
}

static void bootstrap(lv_timer_t *timer)
{
    (void)timer;
    ui_update_init();
    disp_timeout_init(TIMEOUT_NEVER, TIMEOUT_NEVER);

    ui_screens_prepare();
    ui_screens_navigate(SCREEN_MAIN);
    ui_controls_init();
    ui_screens_step();
    esp_err_t button_err = bsp_button_init(ui_controls_enqueue_button);
    if (button_err != ESP_OK) ESP_LOGW("ui", "BOOT button unavailable: %s", esp_err_to_name(button_err));

    lv_timer_create(ui_step_timer_cb, UI_STEP_PERIOD_MS, NULL);
}

void lvgl_ui_start(void)
{
    /* Screen construction and runtime LVGL work stay inside its task. */
    lv_timer_set_repeat_count(lv_timer_create(bootstrap, 1, NULL), 1);
}
