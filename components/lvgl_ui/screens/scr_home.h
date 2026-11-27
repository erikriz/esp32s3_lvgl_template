#ifndef SCR_HOME_H
#define SCR_HOME_H

#include "lvgl.h"

extern lv_obj_t *scr_home_root;
void scr_home_prepare(void);
void scr_home_init(void);
void scr_home_uninit(void);
void scr_home_step(void);

#endif
