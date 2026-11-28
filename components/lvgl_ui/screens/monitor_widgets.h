#pragma once
#include "lvgl.h"
lv_obj_t *monitor_screen(const char *title);
lv_obj_t *monitor_label(lv_obj_t *root, const char *text, int x, int y);
uint32_t monitor_level_color(void);
const char *monitor_level_text(void);
void monitor_navigation_init(void);
void monitor_navigation_sync(void);
