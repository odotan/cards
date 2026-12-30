#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "dome.h"
#include "boards.h"
#include "top_area.h"
#define SHEET_H STY_TOP_DOWN                               /* how far the lower edge of the sheet goes, from the top of the glass to all the way down */
/* film.c: one picture of the way from one screen to the next. A page is a stiff sheet that hangs over it, the area at the top (top_area.h) all the way down: a new one comes down from above over the one that is
   there, and Back lifts it off again. The bottom arc and the smile on it are on the glass: they stay where they are, and take the colours of the sheet as its edge goes past.
   Both pages are ready pictures. Written straight into the drawing memory, row by row, by both cores. Lengths are pixels, places from the top left of the glass. */
#define FILM_W 360
#define FILM_BALLS 20
#define FILM_TILE (ROOMY ? 16 : 4)                         /* a tile's rows are so long */
typedef struct { uint8_t *a; int w, h; float x, y, s, opa; uint16_t ink; } film_word;   /* a word as a mask, its middle at x, y, s times its size */
typedef struct { float x, y, r, lx, ly, lid; lv_color_t ink, own; } film_eyes;   /* his two eyes: their middle and one's radius; where they look, -1 to 1; how far shut the lids are, 0 to 1; own: the colour behind them */
typedef struct { const uint16_t *px; float x, y, r; int dx, dy; } film_ball;     /* a circle of a screen: where it is in that screen's picture px, and how far it has moved from there */
typedef struct { const uint16_t *px, *tile; uint16_t own, arc; float ay; int dy; float shade; bool area; top_area at; const uint16_t *bare; float glass; } film_sheet;   /* a sheet: its picture, or NULL for a bare one, tile being its ground, 4 across and to be repeated, or NULL for the one colour own, with the bottom arc in the colour arc, its middle at ay, 0 for none; dy: how far it is from its place, less than 0 as it hangs higher; shade: how much of the shadow under its edge, 0 to 1; area: it is the area at the top, at, and its picture has nothing of the glass's own shade: glass is how much of that shows, only on its bare ground, which is bare, 4 across */
typedef struct { bool on; float x, y, r, much, word; const uint16_t *ball; float bx, by, br; uint16_t own; float shade; } film_grow;   /* the page top.px on a disc round x, y, all of it as large as the disc, r. much: how much of the page shows; the rest is the circle it comes out of, as it is in the picture ball round bx, by, br wide, or its colour own where there is none; word: how much of what stands on it is still there */
typedef struct { bool on; const uint16_t *one, *two; float z, dark; } film_turn;   /* one page turned over like a coin, round its upright axis: z: how far, half way the picture two is there in place of one; dark: how much darker it gets on its edge */
typedef struct {
    const uint16_t *under, *tile; uint16_t own;             /* the page that stays, all of it, or NULL: only its ground, as a film_sheet's */
    film_sheet top; film_ball arc;                          /* the sheet, without its bottom arc, and that arc, which stays in its place; px NULL: it has none */
    film_turn turn; film_grow grow;                                         /* on: it is no sheet, but grows out of a circle */
    film_ball ball[FILM_BALLS]; int balls; uint32_t balls_on[FILM_W];   /* circles that fall onto the sheet, the later ones on top; balls_on: which lie on a row, by film_ready */
} film_t;
/* How a sheet moves by itself: down it falls, quicker and quicker, and gives once as it lands; up it is pulled away. p: how far down it is, 0 to 1; v, g: its pace, and how that grows, ways a second; stop: up to where it goes; goes: down, not up; there: it has arrived */
typedef struct { float p, v, g, stop; bool goes, gives, there; } sheet_way;
void sheet_run(sheet_way *w, bool down, float v);           /* on from where it is; v: its pace as the finger let go */
void sheet_moves(sheet_way *w, float dt);
int sheet_dy(float p); float sheet_shade(float p);          /* for film_sheet */
void film_ready(film_t *f);                /* before a picture is drawn, once; then film_rows can draw parts of it on both cores */
void film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* out: the pixel x1, y1; stride in pixels */
void film_sheet_rows(const film_sheet *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* the sheet alone, over what is there */
void film_lifted_rows(const film_sheet *q, const film_sheet *under, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* what is there is the sheet q, and stays as it is; under its edge the one below shows */
/* His eyes are never flipped: a light ball and a dark pupil on every ground. On a light one
   the ball is a lighter tint of it, never white, with a line round it in the ink. ink, own: the ground's two colours; answers whether the ground is light */
bool eyes_look(lv_color_t ink, lv_color_t own, lv_color_t *ball, lv_color_t *pupil);
void film_word_rows(const film_word *w, uint16_t *out, int stride, int x1, int y1, int x2, int y2);
void eyes_rows(const film_eyes *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2);
bool film_mask(film_word *w, const char *text, int n, const lv_font_t *font);                  /* w->a is the caller's to free */
