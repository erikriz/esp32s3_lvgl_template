#include "ui_widgets.h"
#include "ui_controls.h"
lv_obj_t *ui_widgets_label(lv_obj_t *root, const char *text, int x, int y)
{
    lv_obj_t *label = lv_label_create(root);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
    return label;
}
lv_obj_t *ui_widgets_screen(const char *title)
{
    lv_obj_t *root = lv_obj_create(NULL);
    lv_obj_clear_flag(root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(root, lv_color_hex(0x101923), 0);
    lv_obj_set_style_text_color(root, lv_color_hex(0xEAF4FA), 0);
    ui_widgets_label(root, title, 12, 12);
    ui_controls_watch_gestures(root);
    return root;
}
