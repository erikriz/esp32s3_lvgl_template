#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "lvgl_ui.h"
#include "screens.h"
#include "screens_update.h"
#include "scr_home.h"
#include "scr_splash.h"

static uint8_t brightness;
static unsigned reads;
static float battery = 3.6f;
static int sensor_error;
static int64_t uptime_us = 90061000000LL;
static lv_indev_data_t touch;
static lv_color_t framebuffer[320 * 240];

void bsp_display_set_brightness(uint8_t value) { brightness = value; }
int bsp_battery_read_voltage(float *voltage, uint16_t *raw)
{
    reads++;
    *voltage = sensor_error ? NAN : battery;
    if (raw) *raw = 1000;
    return sensor_error ? -1 : 0;
}
int bsp_temperature_get_celsius(float *temperature)
{
    *temperature = sensor_error ? NAN : 42.5f;
    return sensor_error ? -1 : 0;
}
int64_t esp_timer_get_time(void) { return uptime_us; }
void ui_update_init(void) {}
void ui_update_screens(void) {}
void ui_update_cmd(ui_update_cmd_t cmd, void *data) { (void)cmd; (void)data; }

static void flush(lv_disp_drv_t *driver, const lv_area_t *area, lv_color_t *pixels)
{
    unsigned offset = 0;
    for (int y = area->y1; y <= area->y2; ++y) {
        for (int x = area->x1; x <= area->x2; ++x) {
            framebuffer[y * 320 + x] = pixels[offset++];
        }
    }
    lv_disp_flush_ready(driver);
}

static void read_touch(lv_indev_drv_t *driver, lv_indev_data_t *data)
{
    (void)driver;
    *data = touch;
}

static void advance(unsigned milliseconds)
{
    for (unsigned i = 0; i < milliseconds; i += 5) {
        lv_tick_inc(5);
        lv_timer_handler();
    }
}

static bool has_label(lv_obj_t *root, const char *text)
{
    if (lv_obj_check_type(root, &lv_label_class) && strcmp(lv_label_get_text(root), text) == 0) return true;
    for (uint32_t i = 0; i < lv_obj_get_child_cnt(root); ++i) {
        if (has_label(lv_obj_get_child(root, i), text)) return true;
    }
    return false;
}

static void tap(int x, int y)
{
    touch.point.x = x;
    touch.point.y = y;
    touch.state = LV_INDEV_STATE_PR;
    advance(80);
    touch.state = LV_INDEV_STATE_REL;
    advance(80);
}

static void check_label_bounds(lv_obj_t *root)
{
    for (uint32_t i = 0; i < lv_obj_get_child_cnt(root); ++i) {
        lv_obj_t *child = lv_obj_get_child(root, i);
        if (!lv_obj_check_type(child, &lv_label_class)) continue;
        lv_area_t area;
        lv_obj_get_coords(child, &area);
        assert(area.x1 >= 0 && area.x2 < 320 && area.y1 >= 0 && area.y2 < 240);
    }
}

static void save_preview(const char *path)
{
    FILE *file = fopen(path, "wb");
    assert(file);
    fprintf(file, "P6\n320 240\n255\n");
    for (unsigned i = 0; i < 320 * 240; ++i) {
        uint16_t color = framebuffer[i].full;
        unsigned char rgb[] = {(color >> 11) * 255 / 31,
            ((color >> 5) & 63) * 255 / 63, (color & 31) * 255 / 31};
        fwrite(rgb, 1, 3, file);
    }
    assert(fclose(file) == 0);
}

int main(int argc, char **argv)
{
    lv_init();
    static lv_color_t pixels[320 * 10];
    static lv_disp_draw_buf_t buffer;
    lv_disp_draw_buf_init(&buffer, pixels, NULL, 320 * 10);
    static lv_disp_drv_t display;
    lv_disp_drv_init(&display);
    display.hor_res = 320;
    display.ver_res = 240;
    display.draw_buf = &buffer;
    display.flush_cb = flush;
    lv_disp_drv_register(&display);
    static lv_indev_drv_t input;
    lv_indev_drv_init(&input);
    input.type = LV_INDEV_TYPE_POINTER;
    input.read_cb = read_touch;
    lv_indev_drv_register(&input);

    lvgl_ui_start();
    advance(40);
    assert(ui_screens_get_current() == SCREEN_SPLASH);
    assert(has_label(scr_splash_root, "Iniciando"));
    advance(400);
    assert(brightness > 0 && brightness < 100);
    assert(has_label(scr_splash_root, "Iniciando."));
    advance(400);
    assert(brightness == 100);
    advance(2000);
    assert(ui_screens_get_current() == SCREEN_SPLASH);
    assert(reads == 0);
    check_label_bounds(scr_splash_root);

    /* Real LVGL input dispatch, covering background and decorative labels. */
    const int positions[][2] = {{3, 3}, {160, 80}, {160, 120}, {160, 200}, {316, 236}};
    for (unsigned i = 0; i < sizeof(positions) / sizeof(positions[0]); ++i) {
        if (i) {
            ui_screens_navigate(SCREEN_SPLASH);
            advance(40);
        }
        tap(positions[i][0], positions[i][1]);
        assert(ui_screens_get_current() == SCREEN_MAIN);
    }
    advance(800);
    assert(brightness == 100); /* Early taps must not cancel the fade. */
    assert(has_label(scr_home_root, "50%"));
    assert(has_label(scr_home_root, "42.5 \xc2\xb0" "C"));
    assert(has_label(scr_home_root, "25:01:01"));
    check_label_bounds(scr_home_root);
    if (argc > 1) save_preview(argv[1]);
    unsigned before = reads;
    uptime_us += 1000000;
    advance(1050);
    assert(reads == before + 1);
    assert(has_label(scr_home_root, "25:01:02"));

    battery = 5.0f;
    advance(1000);
    assert(has_label(scr_home_root, "100%"));
    battery = 2.0f;
    advance(1000);
    assert(has_label(scr_home_root, "0%"));
    sensor_error = 1;
    advance(1000);
    assert(has_label(scr_home_root, "--%"));
    assert(has_label(scr_home_root, "No disponible"));
    check_label_bounds(scr_home_root);
    ui_screens_navigate(SCREEN_SPLASH);
    advance(40);
    before = reads;
    advance(2000);
    assert(reads == before); /* Home's timer is removed on exit. */
    puts("PASS: splash, 800 ms fade, five touch points, 1 s refresh, bounds, sensor errors, timer lifecycle");
    return 0;
}
