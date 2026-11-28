#pragma once
#include "lvgl.h"
extern lv_obj_t *scr_chart_root;
void scr_chart_prepare(void);
void scr_chart_init(void);
void scr_chart_uninit(void);
void scr_chart_step(void);
void scr_chart_refresh(void);
bool scr_chart_select_point(uint32_t point);
