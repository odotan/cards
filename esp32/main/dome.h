#pragma once
#include <stdbool.h>
#include <stdint.h>
/* dome.c: circles that look curved, like a pin badge: the glass round its rim, each marble and coin, and the arcs.
   A point turned toward the light goes toward its own colour's light tone, one turned away toward its deep tone, never toward
   black or white. Numbers: shared/styles.js dome, the same as the web app's js/circle-dome.js. */
#define DOME_W 360
#define DOME_TONES (3 * 65536 * sizeof(uint16_t))            /* room for the three tones of every colour the screen has */
enum { DOME_SCREEN, DOME_PALE, DOME_DARK };                 /* the looks of an edge: the glass's own rim, and any other circle's by its colour */
void dome_room(uint16_t *tones);                             /* DOME_TONES bytes, all zero, once at the start */
void dome_use(const uint8_t *map);                         /* the one on the glass now; NULL: none */
void dome_make(uint8_t *map, int strength); /* map: DOME_W x DOME_W bytes; strength 0 to 3 */
void dome_lay(uint16_t *px, int stride, int x1, int y1, int x2, int y2);   /* the glass over a part of a screen's own ground, before anything is drawn on it: a circle on top hides it. px: the pixel x1, y1 */
void dome_over(uint16_t *px, int stride, const uint16_t *was, int was_stride, int x1, int y1, int x2, int y2);   /* the glass over what was drawn on that ground since, him and his marbles; all inside the screen. px and was: the pixel x1, y1 */
void dome_quiet(bool on);                                    /* nothing from dome_lay while on: for a picture of what is on a screen */
uint32_t dome_light(uint32_t rgb, float k);                  /* that colour, k of the way to its own light tone: his eyeballs on a light screen */
uint32_t dome_lch(float L, float a, float b);                /* the colour at a place in OKLab, where equal steps look equal, with less of its hue where the screen can't show that much: 0xRRGGBB */
uint32_t dome_deep(uint32_t rgb);                             /* that colour's deep tone */
uint32_t dome_ink(uint32_t rgb);                              /* the writing on that colour: a deep or a pale one of the same hue, whichever reads better, 7 to 1 where there is one */
void dome_curve(int way);                                   /* the same page: 0 every circle comes out towards you, 1 every one goes in, 2 the pale ones come out and the dark ones go in. One that goes in is the same edge turned half round */
void dome_page(uint32_t rgb);                               /* the page's own colour now: which way the glass itself goes */
void dome_much(int light, int dark);                         /* Settings > Colors > Shading: how strong the light side and the dark side are, in per cent of the shading as it was */
/* For the page that turns those amounts: what every shaded dot of the glass is at 100 and 100 is worked out once, a few rows at a time, and from then on any rows of the map are made again in a moment, in
   whole numbers. dome_keep: these rows, for that strength; true once it has them all. dome_rows: these rows of the map, for the amounts now; false if there is nothing kept. dome_drop: it is over */
bool dome_keep(int strength, int y1, int y2);
bool dome_rows(uint8_t *map, int strength, int y1, int y2);
void dome_drop(void);
int dome_much_n(void);                                       /* another number whenever they changed: a picture made before is out of date */
int dome_look(uint32_t rgb);                                 /* DOME_PALE or DOME_DARK */
typedef struct { float cx, cy, in2, out2, rim2, per, one, wide, bow, k, deep, part, side; int look; bool plain; } dome_rim;   /* the rounded edge of one circle on the glass */
void dome_rim_set(dome_rim *q, float cx, float cy, float R, int look, int strength, float k);   /* k: how much of it, 0 to 1 */
void dome_rim_plain(dome_rim *q, float lit, float deep);     /* toward white and black, that far, and not to each colour's own tones: for what has another colour in every dot, as the globe */
void dome_rim_row(const dome_rim *q, uint16_t *px, int x1, int x2, int y);   /* over the pixels x1 to x2 of row y; px: where the row's pixel 0 is or would be */
bool dome_ball(uint8_t *out, int w, uint32_t rgb, int strength);   /* a marble or a coin, w across: w * w of RGB565, then w * w of cover, as LVGL's RGB565A8 */
void dome_put(uint16_t *px, int stride, int x1, int y1, int x2, int y2, const uint16_t *pic, int full, int x0, int y0, int w, int opa);   /* that picture, w across at x0, y0, into x1 to x2, y1 to y2; px is x1, y1; opa 0 to 255 */
