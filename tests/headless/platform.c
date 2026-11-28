#include "platform.h"
#include "sensor_sampler.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include <stdlib.h>
#include <string.h>
uintptr_t test_task=1;
int64_t test_time_us;
static sensor_sample_sink_t sink;
typedef struct {unsigned depth,count,head;size_t size;unsigned char data[];} queue_t;
QueueHandle_t xQueueCreate(unsigned depth,size_t size)
{
    queue_t *q=calloc(1,sizeof(*q)+depth*size);q->depth=depth;q->size=size;return q;
}
int xQueueSend(QueueHandle_t handle,const void *data,TickType_t timeout)
{
    (void)timeout;queue_t *q=handle;if(q->count==q->depth)return pdFALSE;
    memcpy(q->data+((q->head+q->count++)%q->depth)*q->size,data,q->size);return pdTRUE;
}
int xQueueReceive(QueueHandle_t handle,void *data,TickType_t timeout)
{
    (void)timeout;queue_t *q=handle;if(!q->count)return pdFALSE;
    memcpy(data,q->data+q->head*q->size,q->size);q->head=(q->head+1)%q->depth;q->count--;return pdTRUE;
}
TaskHandle_t xTaskGetCurrentTaskHandle(void){return (void *)test_task;}
int64_t esp_timer_get_time(void){return test_time_us;}
void bsp_display_set_brightness(uint8_t value){(void)value;}
esp_err_t sensor_sampler_start(sensor_sample_sink_t cb){sink=cb;return ESP_OK;}
void test_sample(bool valid,int32_t centi)
{
    test_task=2;sink(valid,centi);test_task=1;
}
