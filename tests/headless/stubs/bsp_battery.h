#pragma once
#include <stdint.h>
#include "esp_err.h"
esp_err_t bsp_battery_read_voltage(float *voltage, uint16_t *raw);
