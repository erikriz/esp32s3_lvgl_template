#include "bsp_metrics.h"
#include <math.h>
#include "bsp_battery.h"
#include "driver/temperature_sensor.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_private/esp_clk.h"

static temperature_sensor_handle_t sensor;
static uint32_t minimum_heap = UINT32_MAX;

esp_err_t bsp_metrics_init(void)
{
    bsp_battery_init();
    temperature_sensor_config_t cfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(20, 100);
    esp_err_t err = temperature_sensor_install(&cfg, &sensor);
    if (err != ESP_OK) return err;
    err = temperature_sensor_enable(sensor);
    if (err != ESP_OK) {
        temperature_sensor_uninstall(sensor);
        sensor = NULL;
    }
    return err;
}

void bsp_metrics_reset_minimum(void)
{
    /* IDF's lifetime heap low-water mark cannot be reset. Track a local
     * minimum since boot/last button press, including every UI refresh. */
    minimum_heap = esp_get_free_heap_size();
}

void bsp_metrics_read(bsp_metrics_t *m)
{
    *m = (bsp_metrics_t){.battery_v = NAN, .chip_c = NAN};
    bsp_battery_get_voltage(&m->battery_v, NULL);
    if (sensor && temperature_sensor_get_celsius(sensor, &m->chip_c) != ESP_OK) m->chip_c = NAN;
    m->free_heap = esp_get_free_heap_size();
    if (m->free_heap < minimum_heap) minimum_heap = m->free_heap;
    m->minimum_heap = minimum_heap;
    m->cpu_mhz = esp_clk_cpu_freq() / 1000000;
    m->uptime_s = esp_timer_get_time() / 1000000ULL;
    m->idf_version = esp_get_idf_version();
    esp_chip_info_t chip;
    esp_chip_info(&chip);
    m->model = chip.model;
    m->revision = chip.revision;
    if (esp_flash_get_size(NULL, &m->flash_bytes) != ESP_OK) m->flash_bytes = 0;
}
