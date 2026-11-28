#pragma once
#include "screens.h"
void ui_controls_init(void);
void ui_controls_sync(void);
void ui_controls_enqueue_button(void);
void ui_controls_deliver_button(void);
void ui_controls_set_brightness(unsigned value);
unsigned ui_controls_get_brightness(void);
bool ui_controls_timeout_enabled(void);
void ui_controls_set_timeout(bool enabled);
void ui_controls_defaults(void);
void ui_controls_watch_gestures(lv_obj_t *root);
lv_obj_t *ui_controls_navigation(void);
