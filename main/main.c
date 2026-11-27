#include "esp_lvgl_port.h"

#include "bsp_i2c.h"
#include "bsp_display.h"
#include "bsp_touch.h"
#include "bsp_lvgl.h"
#include "bsp_battery.h"
#include "bsp_temperature.h"
#include "esp_log.h"

#include "lvgl_ui.h"

/** @brief App entry point */
void app_main(void) {
    // Initialize necessary peripherals to handle display and touch
    i2c_master_bus_handle_t i2c_bus = bsp_i2c_init();
    bsp_display_init();
    bsp_touch_init(i2c_bus);
    bsp_display_brightness_init();
    bsp_display_set_brightness(0);
    bsp_battery_init();
    esp_err_t temperature_err = bsp_temperature_init();
    if (temperature_err != ESP_OK) {
        ESP_LOGW("main", "Temperature sensor unavailable: %s", esp_err_to_name(temperature_err));
    }
    ESP_ERROR_CHECK(bsp_lvgl_init());
    // Always take LVGL mutex before doing anything with LVGL
    if (lvgl_port_lock(0)) {
        lvgl_ui_start();
        lvgl_port_unlock();
    }
}
