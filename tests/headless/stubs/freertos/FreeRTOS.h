#pragma once
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#define pdTRUE 1
#define pdFALSE 0
#define pdPASS 1
#define configASSERT(x) assert(x)
#define pdMS_TO_TICKS(x) (x)
typedef unsigned TickType_t;
typedef int BaseType_t;
typedef void *TaskHandle_t;
