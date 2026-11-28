#include "sensor_sampler.h"
#include <math.h>
#include "driver/temperature_sensor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static TaskHandle_t producer;
static sensor_sample_sink_t publish;
static void sample_task(void *context)
{
    (void)context;
    temperature_sensor_handle_t sensor = NULL;
    temperature_sensor_config_t cfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 100);
    esp_err_t err = temperature_sensor_install(&cfg, &sensor);
    if (err == ESP_OK) err = temperature_sensor_enable(sensor);
    if (err != ESP_OK) {
        publish(false, 0);
        if (sensor) temperature_sensor_uninstall(sensor);
        producer = NULL;
        vTaskDelete(NULL);
        return;
    }
    TickType_t last_wake = xTaskGetTickCount();
    for (;;) {
        float celsius;
        err = temperature_sensor_get_celsius(sensor, &celsius);
        bool valid = err == ESP_OK && isfinite(celsius);
        /* Transfer a signed integer, never a float reinterpreted as a pointer. */
        publish(valid, valid ? (int32_t)lroundf(celsius * 100.0f) : 0);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(500));
    }
}
esp_err_t sensor_sampler_start(sensor_sample_sink_t sink)
{
    if (!sink) return ESP_ERR_INVALID_ARG;
    if (producer) return ESP_ERR_INVALID_STATE;
    publish = sink;
    return xTaskCreate(sample_task, "chip_sensor", 3072, NULL, 5, &producer) == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}
