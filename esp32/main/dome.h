#pragma once
#include <stdbool.h>
#include <stdint.h>
/* dome.c: circles that look curved, like a pin badge (Ofir 2026-12-26 02:54): the glass round its rim, and each marble and coin.
   A point turned toward the light goes toward its own colour's light tone, one turned away toward its deep tone, never toward
   black or white (03:05). Numbers: shared/styles.js dome, the same as the web app's js/circle-dome.js. */
#define DOME_W 360
#define DOME_TONES (2 * 65536 * sizeof(uint16_t))            /* room for the two tones of every colour the screen has */
#define DOME_BEND 256                                       /* the marbles' curve and the coins', worked out once at this size */
void dome_room(uint16_t *tones, int8_t *bend);               /* tones: DOME_TONES bytes, bend: two times DOME_BEND squared, once at the start, all zero */
void dome_make(uint8_t *map, int strength, int edge, const int *code);   /* map: DOME_W x DOME_W bytes; strength 0 to 3; edge: how wide the rounded edge is, in hundredths of a per cent of the width; code: a QR code's first and last pixel across and down, kept clear, or NULL */
void dome_lay(uint16_t *px, int x1, int y1, int x2, int y2);  /* the glass over a part of the picture. px: that part, packed, as LVGL draws it */
void dome_keep(int x1, int y1, int x2, int y2, uint16_t ink, uint16_t ink2);   /* writing near the rim: pixels of these two colours in there stay as they are, or its contrast would go down */
uint16_t dome_one(uint16_t v, int x, int y);                 /* over one pixel of it */
void dome_edge(uint16_t *px, int stride, int x1, int y1, int x2, int y2, float cx, float cy, float R, int strength, int edge, float k);   /* the rounded edge of a big circle, an arc's, over a part of a picture; px: the pixel x1, y1; k: how much of it, 0 to 1 */
bool dome_ball(uint8_t *out, int w, uint32_t rgb, int strength, int edge);   /* a marble, edge 0, or a coin with an edge of so many hundredths of a per cent, w across: w * w of RGB565, then w * w of cover, as LVGL's RGB565A8; false if there is no room yet */
