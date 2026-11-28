#pragma once
#include <assert.h>
typedef int esp_err_t;
#define ESP_OK 0
#define ESP_FAIL -1
#define ESP_ERROR_CHECK(x) assert((x) == ESP_OK)
static inline const char *esp_err_to_name(int e) { (void)e; return "mock error"; }
