#include <assert.h>
#include <math.h>
#include <setjmp.h>
#include <stdio.h>
#include "sensor_sampler.h"
#include "driver/temperature_sensor.h"
#include "freertos/task.h"
static jmp_buf finished;
static unsigned samples,delays;
static int32_t values[4];static bool valid[4];
esp_err_t temperature_sensor_install(const temperature_sensor_config_t *cfg,temperature_sensor_handle_t *h)
{assert(cfg->range_min==20 && cfg->range_max==100);*h=(void *)1;return ESP_OK;}
esp_err_t temperature_sensor_enable(temperature_sensor_handle_t h){assert(h);return ESP_OK;}
esp_err_t temperature_sensor_uninstall(temperature_sensor_handle_t h){(void)h;return ESP_OK;}
esp_err_t temperature_sensor_get_celsius(temperature_sensor_handle_t h,float *v)
{assert(h);static const float readings[]={42.25f,43.5f,NAN,45.75f};*v=readings[samples];return ESP_OK;}
TaskHandle_t xTaskGetCurrentTaskHandle(void){return (void *)2;}
TickType_t xTaskGetTickCount(void){return 0;}
void vTaskDelete(TaskHandle_t h){(void)h;assert(0);}
void vTaskDelayUntil(TickType_t *last,TickType_t increment)
{assert(increment==500);*last+=increment;delays++;if(delays==4)longjmp(finished,1);}
BaseType_t xTaskCreate(void (*entry)(void *),const char *name,unsigned stack,void *arg,unsigned priority,TaskHandle_t *handle)
{(void)name;assert(stack>=2048 && priority>0);*handle=(void *)2;entry(arg);return pdPASS;}
static void publish(bool ok,int32_t value){valid[samples]=ok;values[samples++]=value;}
int main(void)
{
    if(setjmp(finished)==0){sensor_sampler_start(publish);assert(0);}
    assert(samples==4 && delays==4);
    assert(valid[0] && values[0]==4225 && valid[1] && values[1]==4350);
    assert(!valid[2] && valid[3] && values[3]==4575);
    puts("PASS: real producer task uses 500 ms cadence, signed centesimal payloads and sensor error handling");return 0;
}
