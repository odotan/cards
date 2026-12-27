/* The wheels in whole numbers (carousel_whole.inc) beside those with points: builds once with -DWHOLE=0 and once with -DWHOLE=1, draws the same wheels, and writes how much ink is on each pixel to stdout. */
#include "carousel.c"
#include <stdio.h>
#include <stdlib.h>
static void number(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d", i * 7); }
static uint8_t disc[32 * 32]; static const lv_image_dsc_t coin = { .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_A8, .w = 32, .h = 32, .stride = 32 }, .data_size = sizeof disc, .data = disc };
static void picture(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { *pic = &coin; }
static void put(const wheel *q) {
    for (int y = 0; y < q->h; y++) {
        uint8_t all[512] = { 0 };
        #if WHOLE
        if (q->half) memcpy(all + q->w / 2 - q->half[y], q->px + q->row[y], 2 * q->half[y]); else
        #endif
        memcpy(all, q->px + y * q->w, q->w);
        fwrite(all, 1, q->w, stdout);
    }
}
int main(void) {
    lv_init(); lv_display_t *d = lv_display_create(360, 360); static uint16_t buf[360 * 40]; lv_display_set_color_format(d, LV_COLOR_FORMAT_RGB565); lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    for (int i = 0; i < 1024; i++) { const float r = hypotf(i % 32 - 15.5f, i / 32 - 15.5f); disc[i] = (uint8_t)LV_CLAMP(0, (15.5f - r) * 255, 255); }
    static const char *const words = "mushroom\nabandon\nability\nWy\nswim\nswing\nswitch\nsword\nsymbol\nsymptom\nwhisper quietly in the wind\nAn AV To We\ngift\njungle";
    const carousel c[] = { { .up = true, .five = true, .runs = true, .wide = 210, .lines = words, .n = 14 }, { .up = true, .runs = true, .wide = 210, .lines = words, .n = 14 }, { .up = true, .tall = true, .runs = true, .wide = 220, .lines = words, .n = 14 },
        { .up = true, .five = true, .px = 20, .wide = 131, .lines = words, .n = 14 }, { .n = 40, .loop = true, .item = number }, { .n = 9, .item = picture }, { .n = 101, .runs = true, .px = 16, .item = number } };
    for (int k = 0; k < (int)(sizeof c / sizeof *c); k++) { lv_obj_t *o = carousel_make(lv_screen_active(), 180, 180, &c[k], 0); srand(k); for (int i = 0; i < 60; i++) { carousel_go(o, rand() % 1300 / 100.0f); put(lv_obj_get_user_data(o)); } lv_obj_delete(o); }
    return 0;
}
