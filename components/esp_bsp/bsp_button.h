#pragma once
#include "esp_err.h"
#define BSP_PIN_BUTTON 0
typedef void (*bsp_button_callback_t)(void);
esp_err_t bsp_button_init(bsp_button_callback_t on_press);
