#pragma once
#include "lvgl.h"
#include <stdbool.h>
/* film.c: one picture of the way from one screen to the next (Ofir 2026-12-26 02:43 to 03:46: "it should be sliding in and covering the entire
   screen", "it should grow, and it shouldn't disappear and then grow"). The screen you leave is one ready picture that moves and grows; over it lies the
   circle that comes in, in one colour, and on that its name or his eyes. Written straight into the drawing memory, row by row, because LVGL has no part
   that scales a whole screen quickly enough. Lengths are pixels, places from the top left of the glass. */
#define FILM_W 360
typedef struct { uint8_t *a; int w, h; float x, y, s; } film_word;   /* a word as a mask, its middle at x, y, s times its size */
typedef struct { float x, y, r, lx, ly, lid; lv_color_t ink, own; } film_eyes;   /* his two eyes: their middle and one's radius; where they look, -1 to 1; how far shut the lids are, 0 to 1; own: the colour behind them */
typedef struct {
    const uint16_t *old; float ox, oy, k; lv_color_t rest, rest2;    /* the screen you leave: its middle, how much bigger it is, and the colours beside it, from its top to its foot */
    float x, y, r;                                                   /* the circle that comes in */
    lv_color_t own, top, low; float is_page;                         /* its colour, and the page it becomes, from its top to its foot; is_page: how far it has become that, 0 to 1 */
    lv_color_t ink; float ink_opa; film_word word[8]; int words; film_eyes eyes; bool has_eyes;
    const uint16_t *ball; int ball_w; float ball_on;                 /* the circle's own rounded look (dome.c), a picture ball_w across, and how much of it still shows */
} film_t;
void film_ready(const film_t *f);          /* before a picture is drawn, once; then film_rows can draw parts of it on both cores */
void film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* out: the pixel x1, y1; stride in pixels */
void eyes_rows(const film_eyes *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2);
bool film_mask(film_word *w, const char *text, int n, const lv_font_t *font);                  /* w->a is the caller's to free */
