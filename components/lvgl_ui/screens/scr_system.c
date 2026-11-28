#include "scr_system.h"
#include "ui_widgets.h"
#include "bsp_metrics.h"
#include <stdio.h>
lv_obj_t *scr_system_root;
static lv_obj_t *info;
static lv_timer_t *timer;
static void refresh(lv_timer_t *unused)
{
    (void)unused;
    bsp_metrics_t m;
    bsp_metrics_read(&m);
    char text[256];
    snprintf(text, sizeof(text), "Modelo: ESP32-S3 (%d), rev %u\nCPU: %lu MHz\nHeap libre: %lu B\nMinimo desde reset: %lu B\nIDF: %s\nFlash: %lu MB",
             m.model, m.revision, (unsigned long)m.cpu_mhz, (unsigned long)m.free_heap,
             (unsigned long)m.minimum_heap, m.idf_version, (unsigned long)(m.flash_bytes / (1024 * 1024)));
    lv_label_set_text(info, text);
}
void scr_system_reset_minimum(void) { bsp_metrics_reset_minimum(); refresh(NULL); }
void scr_system_prepare(void)
{
    scr_system_root = ui_widgets_screen("SISTEMA | ESP32-S3");
    info = ui_widgets_label(scr_system_root, "Leyendo...", 12, 44);
    lv_obj_set_style_text_line_space(info, 6, 0);
    ui_widgets_label(scr_system_root, "BOOT: reiniciar minimo de heap", 12, 181);
}
void scr_system_init(void) { refresh(NULL); timer = lv_timer_create(refresh, 1000, NULL); }
void scr_system_uninit(void) { if (timer) lv_timer_del(timer); timer = NULL; }
void scr_system_step(void) {}
