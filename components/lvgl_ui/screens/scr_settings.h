#pragma once
#include "lvgl.h"
extern lv_obj_t *scr_settings_root;
void scr_settings_prepare(void);
void scr_settings_init(void);
void scr_settings_uninit(void);
void scr_settings_step(void);
void scr_settings_refresh(void);
