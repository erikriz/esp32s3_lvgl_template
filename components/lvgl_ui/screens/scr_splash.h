#ifndef SCR_SPLASH_H
#define SCR_SPLASH_H

#include "lvgl.h"

extern lv_obj_t *scr_splash_root;
void scr_splash_prepare(void);
void scr_splash_init(void);
void scr_splash_uninit(void);
void scr_splash_step(void);

#endif
