#pragma once
#include "lvgl.h"
#include <stdbool.h>
/* him.c: he, drawn (the web app's js/circle-face.js, from the same numbers in shared/styles.js): his face with all that Settings > Display > Screensaver switches on, what he wears, and the
   pencil that his show draws the rest of him with. A picture is a list of shapes, made anew for every frame by one core (him_begin to him_finish) and then drawn row by row
   by both at once (him_rows), straight over the page that is already there. What is filled with HIM_PAGE gets the page back as it was, so a lid or a hat hides what is behind
   it and leaves no trace on a shaded page. Lengths are pixels, places from the top left of the glass. */
#define HIM_INK (-1)                                        /* colours: his ink, the page as it is there, or an RGB565 */
#define HIM_PAGE (-2)
#define HIM_BACK (-3)                                      /* what stood there before he came, a clock too: for what hides one part of him and is none itself */
typedef struct { float lid, lidR, px, py, pr, tilt, mx, wave, tm, bl, br, mw, mc, mo, lk, nk; } him_pose;   /* as REST in js/circle-face.js; lk, nk: how much of his lashes and his nose is there, 1 all */
typedef struct { bool brow, lash, nose, mouth; } him_has;   /* what he has on his face */
enum { HIM_TIE = 1, HIM_PHONES = 2, HIM_HAT = 4, HIM_HAIR = 8, HIM_EARS = 16, HIM_UNDER_HAT = 32, HIM_BESIDE_HAT = 64 };   /* what he wears, by the order of clothes.parts; then what hides his hair and the band under a cap, which him_dress adds by itself */
typedef struct him_pic him_pic;
him_pic *him_new(bool quick); void him_free(him_pic *p); him_pic *him_new_short(int points);     /* NULL without memory. quick: in the fast memory where there is room, for as long as he moves all over the glass; there is too little of it to keep one there */
void him_begin(him_pic *p, lv_color_t ink, lv_color_t page);   /* empty; ink, page: the two colours of the page he is on */
void him_ground(him_pic *p, const uint16_t *ground, int stride);   /* after him_begin: what is filled with HIM_PAGE gets this in place of what lay there: the page with nothing on it, row 0 at ground, which stays there until he is drawn */
/* He is one piece: everything inside the outline of what is taken is filled with the page, behind him. open: before his first shape; take: all since open, or since the last take or skip, belongs to it; skip: that doesn't; shut: before him_finish */
void him_body_open(him_pic *p); void him_body_take(him_pic *p, unsigned to); void him_body_skip(him_pic *p); void him_body_shut(him_pic *p);
/* where the next shapes go: as a canvas, each on top of the ones before */
void him_push(him_pic *p); void him_pop(him_pic *p);
void him_shift(him_pic *p, float x, float y); void him_turn(him_pic *p, float a); void him_scale(him_pic *p, float x, float y);
void him_alpha(him_pic *p, float a);                        /* how much of the shapes after it shows */
void him_line(him_pic *p, const float (*at)[2], int n, float w, int colour);              /* round ends and corners */
void him_brush(him_pic *p, const float (*at)[2], int n, float w1, float w2, int colour);  /* its width goes from w1 to w2 along the line */
void him_fill(him_pic *p, const float (*at)[2], int n, int colour);
void him_disc(him_pic *p, float x, float y, float r, int colour);
int  him_curve(float (*out)[2], int most, const float a[2], const float b[2], const float c[2], const float d[2]);   /* a cubic curve as points, a included; how many */
/* he: cx, cy between his eyes, e an eye's radius; edge: the thin line that keeps the edge of his eyes in sight over a circle, when he is only eyes */
void him_face(him_pic *p, float cx, float cy, float e, const him_pose *q, him_has h, bool edge);
void him_eyes(int kind, uint32_t rgb, float size);          /* from now on those of the avatar he made stand there instead (js/avatar-eyes.js): which of the kinds of js/avatar-parts.js, their colour, 0 to 1; kind under 0: his own again */
void him_clock(int hour, int minute, bool two, bool hands, int size, bool under);   /* from now on the time stands where his eyes would, small, or with under right under them; two: a 0 before one digit; hands: a ring with two hands; size: which of live.small.sizes; hour under 0: his eyes alone again */
void him_clock_away(bool on);                               /* the time under him is left out for now: he is stretched out into a bar */
int  him_clock_is(void);                                    /* 0 no time, 1 in place of his eyes, 2 under them */
void him_clock_box(float e, float *w, float *h);            /* half as wide and half as high as that time can be, beside eyes of radius e */
float him_clock_low(float e, him_has h);                    /* how far under the middle of his eyes the time under them ends; 0 without it */
void him_mouth(him_pic *p, float cx, float cy, float e, const him_pose *q, float w);   /* his mouth alone, its middle at cx, cy; w: its line, in radii of an eye */
void him_dress(him_pic *p, float cx, float y, float c, unsigned on, float ey, float e, him_has h, float raise, float grow);   /* dress() there: y his neck, c a unit of his bow tie, ey the middle of his eyes; raise: how far his brows push hair and hat up; grow: how much of his hair is there, 1 all */
void him_dressed(him_pic *p, float cx, float ey, float e, unsigned on, him_has h, const him_pose *q);
void him_finish(him_pic *p);                                /* before him_rows */
void him_rows(const him_pic *p, uint16_t *out, int stride, int x1, int y1, int x2, int y2);   /* out: the pixel x1, y1, with the page on it; stride in pixels; only reads p */
bool him_reach(const him_pic *p, float cx, float *cy, float *reach, int n);   /* his outline: cy: half way between his highest and his lowest point, or what it holds already if that is over 0; reach: how far he goes from cx, cy in n directions, the first to the right and on clockwise, and then, n more, at which angle each of those points really is. false when nothing */
bool him_covers(const him_pic *p, lv_area_t *a);            /* the part of the glass he takes; false when nothing */
/* how far he goes up, down and out from his eyes, in radii of an eye; the same names as in js/circle-face.js */
float him_top(him_has h), him_bottom(him_has h), him_up(him_has h, unsigned on), him_down(him_has h, unsigned on), him_out(unsigned on), him_neck(him_has h), him_seat(him_has h, unsigned on);
void him_place(him_has h, unsigned on, float *e, float *y);   /* place(): an eye's radius and its middle under the top of the glass; on: what he wears here, 0 where he wears nothing */
extern const him_pose HIM_REST;
