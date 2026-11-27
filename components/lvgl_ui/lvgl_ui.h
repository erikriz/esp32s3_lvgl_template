#ifndef __LVGL_UI_H__
#define __LVGL_UI_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Schedule one LVGL callback to build the assignment screens and start
 * their lifecycle engine. The demo/SquareLine export remains untouched.
 *
 * Must be called with the LVGL port lock held.
 */
void lvgl_ui_start(void);

#ifdef __cplusplus
}
#endif

#endif
