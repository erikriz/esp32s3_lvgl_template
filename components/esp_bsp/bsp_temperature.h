#ifndef BSP_TEMPERATURE_H
#define BSP_TEMPERATURE_H

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize the internal chip sensor. This does not measure ambient air. */
esp_err_t bsp_temperature_init(void);
/** Read from the LVGL task only; the IDF temperature driver is not thread-safe. */
esp_err_t bsp_temperature_get_celsius(float *temperature);

#ifdef __cplusplus
}
#endif
#endif
