#pragma once
#include "lvgl.h"
extern lv_obj_t *scr_system_root;
void scr_system_prepare(void);
void scr_system_init(void);
void scr_system_uninit(void);
void scr_system_step(void);
void scr_system_reset_minimum(void);
