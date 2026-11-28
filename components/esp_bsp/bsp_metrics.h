#pragma once
#include <stdint.h>
#include "esp_err.h"
typedef struct {
    float battery_v;
    float chip_c;
    uint32_t cpu_mhz, free_heap, minimum_heap, flash_bytes;
    uint16_t revision;
    int model;
    uint64_t uptime_s;
    const char *idf_version;
} bsp_metrics_t;
esp_err_t bsp_metrics_init(void);
void bsp_metrics_read(bsp_metrics_t *metrics);
void bsp_metrics_reset_minimum(void);
