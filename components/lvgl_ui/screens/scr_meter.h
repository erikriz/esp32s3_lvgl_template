#pragma once
#include "lvgl.h"
extern lv_obj_t *scr_meter_root;
void scr_meter_prepare(void);
void scr_meter_init(void);
void scr_meter_uninit(void);
void scr_meter_step(void);
void scr_meter_refresh(void);
