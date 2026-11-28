#pragma once
#include "lvgl.h"
extern lv_obj_t *scr_history_root;
void scr_history_prepare(void);
void scr_history_init(void);
void scr_history_uninit(void);
void scr_history_step(void);
void scr_history_refresh(void);
