/* how long him_rows takes for all of him on the whole glass, beside film_rows for a full picture of two screens on the same machine; and that picture, on a shaded ground */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../../../main/him.c"
#include "film.h"
static double ms(void) { struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static void hand(him_pic *p, float x, float y, int side) {
    float at[72][2]; for (int i = 0; i < 72; i++) { const float a = i * PI / 36, r = 19 + (a > PI ? 9 * fabsf(sinf(2 * a)) : 0); at[i][0] = side * r * cosf(a); at[i][1] = r * sinf(a); } at[71][0] = at[0][0]; at[71][1] = at[0][1];
    him_push(p); him_shift(p, x, y); him_turn(p, side * .3f); him_fill(p, at, 72, HIM_PAGE); him_line(p, at, 72, 4.6f, HIM_INK); him_pop(p);
}
static void him(him_pic *p, bool day, float lid) {
    const lv_color_t a = lv_color_hex(0xC8D3EA), b = lv_color_hex(0x1C2840); const him_has h = { true, true, true, true }; him_pose q = HIM_REST; q.lid = q.lidR = lid; q.mo = .3f;
    him_begin(p, day ? b : a, day ? a : b); him_shift(p, 180, 170); him_turn(p, .12f); him_dressed(p, 0, 0, 30, 7, h, &q); him_face(p, 0, 0, 30, &q, h, false); him_turn(p, -.12f); him_shift(p, -180, -170);
    hand(p, 70, 290, -1); hand(p, 290, 290, 1); for (int i = 0; i < 10; i++) him_disc(p, 180 + 140 * cosf(i * .6f), 180 + 150 * sinf(i * .6f), 12, lv_color_to_u16(lv_color_hex(0x9A7FC8)));
    him_finish(p);
}
int main(int n, char **v) {
    static uint16_t px[W * W]; him_pic *p = him_new(true); static film_t f; FILE *o = fopen(v[n - 1], "wb"); double t;
    f.old.top = f.old.low = f.old.to = lv_color_hex(0xC8D3EA); f.fresh.top = f.fresh.low = f.fresh.to = lv_color_hex(0x1C2840); f.fresh.low = lv_color_hex(0x203050); f.fresh_top = true; f.x = 180; f.y = 250; f.r = 120; f.old.has_eyes = f.fresh.has_eyes = true;
    static uint16_t pic[W * W]; for (int i = 0; i < W * W; i++) pic[i] = (uint16_t)(i | 2);
    for (int i = 0; i < 8; i++) { const float a = i * .785f; f.old.ball[i] = f.fresh.ball[i] = (film_ball){ pic, 180 + 110 * cosf(a), 180 + 110 * sinf(a), 38, 3, 2 }; } f.old.balls = f.fresh.balls = 8;
    f.old.eyes = f.fresh.eyes = (film_eyes){ .x = 180, .y = 60, .r = 15, .lid = .4f, .ink = f.old.top, .own = f.fresh.top };
    film_ready(&f); const int N = 300; double film = 1e9, all = 1e9, list = 1e9;
    for (int k = 0; k < 7; k++) {
        t = ms(); for (int i = 0; i < N; i++) film_rows(&f, px, W, 0, 0, 359, 359); film = LV_MIN(film, (ms() - t) / N);
        t = ms(); for (int i = 0; i < N; i++) him(p, false, .4f); list = LV_MIN(list, (ms() - t) / N);
        t = ms(); for (int i = 0; i < N; i++) him_rows(p, px, W, 0, 0, 359, 359); all = LV_MIN(all, (ms() - t) / N);
    }
    printf("film_rows %.3f ms, him_rows %.3f ms (%.2f of it), making the list %.3f ms; %d shapes, %d points, %d bytes\n", film, all, all / film, list, p->ops, p->pts, (int)sizeof *p);
    for (int d = 0; d < 2; d++) for (int l = 0; l < 2; l++) {
        him(p, d, l * .45f); for (int y = 0; y < W; y++) for (int x = 0; x < W; x++) px[y * W + x] = lv_color_to_u16(lv_color_mix(lv_color_hex(d ? 0x9FB2DC : 0x3A5080), lv_color_hex(d ? 0xC8D3EA : 0x1C2840), (uint8_t)(y * 255 / 359)));
        him_rows(p, px, W, 0, 0, 359, 359); for (int i = 0; i < W * W; i++) { const unsigned c = px[i]; fputc((c >> 11) << 3, o); fputc((c >> 5 & 63) << 2, o); fputc((c & 31) << 3, o); }
    }
    fclose(o); return 0;
}
