#pragma once
#include <stdbool.h>
#include "esp_err.h"
typedef void *temperature_sensor_handle_t;
typedef struct { int range_min,range_max; } temperature_sensor_config_t;
#define TEMPERATURE_SENSOR_CONFIG_DEFAULT(a,b) {.range_min=(a),.range_max=(b)}
esp_err_t temperature_sensor_install(const temperature_sensor_config_t *cfg,temperature_sensor_handle_t *sensor);
esp_err_t temperature_sensor_enable(temperature_sensor_handle_t sensor);
esp_err_t temperature_sensor_uninstall(temperature_sensor_handle_t sensor);
esp_err_t temperature_sensor_get_celsius(temperature_sensor_handle_t sensor,float *value);
