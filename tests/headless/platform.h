#pragma once
#include <stdbool.h>
#include <stdint.h>
extern uintptr_t test_task;
extern int64_t test_time_us;
void test_sample(bool valid,int32_t centi);
