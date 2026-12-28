#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "dome.h"
/* film.c: one picture of the way from one screen to the next. The circles are on a wheel: the new screen comes over the old one out of its own circle, or from
   below, and gets as big as the glass; the old one goes up over the top, a little smaller and darker, and the space behind them shows; then it comes back from
   below as the bottom arc. The old one is a ready picture of its whole screen. So is the new one on the way back, as it was left. On the way in it has its own
   ground and words, and its circles, copied out of its picture, come one by one. Written straight into the drawing memory, row by row, by both cores.
   Lengths are pixels, places from the top left of the glass. */
#define FILM_W 360
#define FILM_BALLS 20
#define FILM_WORDS 24
#define FILM_KEY 0x0001                                     /* in a picture: the ground shows here */
typedef struct { uint8_t *a; int w, h; float x, y, s, opa; uint16_t ink; } film_word;   /* a word as a mask, its middle at x, y, s times its size */
typedef struct { float x, y, r, lx, ly, lid; lv_color_t ink, own; } film_eyes;   /* his two eyes: their middle and one's radius; where they look, -1 to 1; how far shut the lids are, 0 to 1; own: the colour behind them */
typedef struct { const uint16_t *px; float x, y, r; int dx, dy; } film_ball;     /* a circle of a screen: where it is in that screen's picture px, and how far it has moved from there */
typedef struct { const uint16_t *px; int w, h; float x, y, s, opa; } film_piece; /* a cut-out, FILM_KEY where it is empty: its middle at x, y, s times its size */
typedef struct {
    lv_color_t top, low, to; float become;                  /* its ground, from its top to its foot, and the one colour it comes from or goes to: how far */
    film_ball ball[FILM_BALLS]; int balls;                  /* the later ones on top */
    film_word word[FILM_WORDS]; int words;
    film_piece piece[3];                                    /* what stands with its name, the logo of the circle it comes out of, and Home's smile */
    const uint16_t *page; int dx, dy; float page_opa;       /* a page's contents, moved so far */
    dome_rim rim[2];                                        /* its rounded edges, k 0 for none */
    uint16_t tone[FILM_W][4]; uint32_t balls_on[FILM_W], words_on[FILM_W];   /* worked out by film_ready */
} film_screen;
typedef struct { const uint16_t *px; float x, y, s, opa, dim; } film_card;       /* the whole picture of a screen: its middle at x, y, s times its size; dim: how much darker it is */
typedef struct {
    film_card old, back; film_screen fresh; float x, y, r;  /* back: the new screen as one picture, on the way back; x, y, r: the new screen's circle, on top of the old one */
    uint16_t space; float shadow; bool under;               /* what shows behind the two; the shadow round the circle on top, 0 to 1; under: something of the old one still shows */
    film_ball arc[2]; float arc_opa; film_piece smile[2];   /* the bottom arc of the old screen, which goes, and of the new one, which comes over all; or his smile, on Home */
} film_t;
void film_ready(film_t *f);                /* before a picture is drawn, once; then film_rows can draw parts of it on both cores */
void film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* out: the pixel x1, y1; stride in pixels */
/* His eyes are never flipped: a light ball and a dark pupil on every ground. On a light one
   the ball is a lighter tint of it, never white, with a line round it in the ink. ink, own: the ground's two colours; answers whether the ground is light */
bool eyes_look(lv_color_t ink, lv_color_t own, lv_color_t *ball, lv_color_t *pupil);
void film_word_rows(const film_word *w, uint16_t *out, int stride, int x1, int y1, int x2, int y2);
void eyes_rows(const film_eyes *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2);
bool film_mask(film_word *w, const char *text, int n, const lv_font_t *font);                  /* w->a is the caller's to free */
