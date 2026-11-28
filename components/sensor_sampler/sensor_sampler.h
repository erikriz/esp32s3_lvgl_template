#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
/* Called by the producer task. The sink must enqueue only; it must not use LVGL. */
typedef void (*sensor_sample_sink_t)(bool valid, int32_t centi_celsius);
esp_err_t sensor_sampler_start(sensor_sample_sink_t sink);
