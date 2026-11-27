#ifndef __BSP_BATTERY_H__
#define __BSP_BATTERY_H__
#include <stdio.h>
#include <stdint.h>
#include "esp_err.h"

#define BSP_BATTERY_ADC_CHANNEL   ADC_CHANNEL_4
#define BSP_BATTERY_ADC_ATTEN     ADC_ATTEN_DB_12
#define BSP_BATTERY_ADC_UNIT      ADC_UNIT_1

#ifdef __cplusplus
extern "C" {
#endif

void bsp_battery_init(void);
void bsp_battery_get_voltage(float *voltage, uint16_t *adc_value);
/** Returns an error and NAN voltage if calibration or reading is unavailable. */
esp_err_t bsp_battery_read_voltage(float *voltage, uint16_t *adc_value);

#ifdef __cplusplus
}
#endif


#endif
