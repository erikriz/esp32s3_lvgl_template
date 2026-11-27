#include "bsp_temperature.h"

#include <math.h>
#include "driver/temperature_sensor.h"

static temperature_sensor_handle_t s_sensor;

esp_err_t bsp_temperature_init(void)
{
    if (s_sensor) return ESP_OK;

    /* One supported IDF hardware range: 20..100 deg C. */
    const temperature_sensor_config_t config = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 100);
    esp_err_t err = temperature_sensor_install(&config, &s_sensor);
    if (err != ESP_OK) return err;

    err = temperature_sensor_enable(s_sensor);
    if (err != ESP_OK) {
        temperature_sensor_uninstall(s_sensor);
        s_sensor = NULL;
    }
    return err;
}

esp_err_t bsp_temperature_get_celsius(float *temperature)
{
    if (!temperature) return ESP_ERR_INVALID_ARG;
    *temperature = NAN;
    if (!s_sensor) return ESP_ERR_INVALID_STATE;
    return temperature_sensor_get_celsius(s_sensor, temperature);
}
