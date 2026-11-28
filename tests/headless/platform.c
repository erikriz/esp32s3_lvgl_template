#include "platform.h"
#include "bsp_button.h"
#include "bsp_display.h"
#include "freertos/queue.h"
#include <stdlib.h>
#include <string.h>
typedef struct { unsigned depth, count, head; size_t size; unsigned char data[]; } queue_t;
QueueHandle_t xQueueCreate(unsigned depth, size_t size)
{
    queue_t *q = calloc(1, sizeof(*q) + depth * size);
    q->depth = depth; q->size = size; return q;
}
int xQueueSend(QueueHandle_t handle, const void *item, TickType_t timeout)
{
    (void)timeout; queue_t *q = handle;
    if (q->count == q->depth) return pdFALSE;
    memcpy(q->data + ((q->head + q->count++) % q->depth) * q->size, item, q->size);
    return pdTRUE;
}
int xQueueReceive(QueueHandle_t handle, void *item, TickType_t timeout)
{
    (void)timeout; queue_t *q = handle;
    if (!q->count) return pdFALSE;
    memcpy(item, q->data + q->head * q->size, q->size);
    q->head = (q->head + 1) % q->depth; q->count--; return pdTRUE;
}
static unsigned brightness = 100;
static bsp_button_callback_t boot_callback;
bsp_metrics_t test_metrics = {.battery_v=3.6f,.chip_c=42.5f,.cpu_mhz=160,.free_heap=200000,.minimum_heap=150000,.flash_bytes=16*1024*1024,.revision=1,.model=9,.uptime_s=90061,.idf_version="v5.2.0"};
unsigned test_reads, test_resets;
void bsp_display_set_brightness(uint8_t value) { brightness = value; }
uint8_t bsp_display_get_brightness(void) { return brightness; }
void bsp_metrics_read(bsp_metrics_t *m) { test_reads++; *m = test_metrics; }
void bsp_metrics_reset_minimum(void) { test_resets++; test_metrics.minimum_heap = test_metrics.free_heap; }
esp_err_t bsp_button_init(bsp_button_callback_t cb) { boot_callback = cb; return ESP_OK; }
void test_press_boot(void) { assert(boot_callback); boot_callback(); }
