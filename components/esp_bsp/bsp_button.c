#include "bsp_button.h"
#include "button_gpio.h"
#include "iot_button.h"

static button_handle_t button;
static bsp_button_callback_t pressed;
static void button_down(void *handle, void *context)
{
    (void)handle;
    (void)context;
    if (pressed) pressed(); /* Timer task: callback may enqueue, never use LVGL. */
}
esp_err_t bsp_button_init(bsp_button_callback_t on_press)
{
    pressed = on_press;
    const button_config_t cfg = {.short_press_time = 180, .long_press_time = 1500};
    const button_gpio_config_t gpio = {.gpio_num = BSP_PIN_BUTTON, .active_level = 0};
    esp_err_t err = iot_button_new_gpio_device(&cfg, &gpio, &button);
    if (err != ESP_OK) return err;
    err = iot_button_register_cb(button, BUTTON_PRESS_DOWN, NULL, button_down, NULL);
    if (err != ESP_OK) { iot_button_delete(button); button = NULL; }
    return err;
}
