#include "lvgl_ui.h"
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

static void bootstrap_ui(lv_timer_t *timer)
{
    (void)timer;
    ui_update_init();
    disp_timeout_init(TIMEOUT_NEVER, TIMEOUT_NEVER);

    /* Assignment screens build their widgets in controllers. Keep the
     * original SquareLine/demo export in ui/ untouched and inactive. */
    ui_screens_prepare();
    ui_screens_navigate(SCREEN_SPLASH);
    ui_screens_step();

    lv_timer_create(ui_step_timer_cb, UI_STEP_PERIOD_MS, NULL);
}

void lvgl_ui_start(void)
{
    /* Only schedule here. All application widget/event/animation work runs
     * in LVGL timers and callbacks, including initial screen construction. */
    lv_timer_t *bootstrap = lv_timer_create(bootstrap_ui, 1, NULL);
    lv_timer_set_repeat_count(bootstrap, 1);
}
