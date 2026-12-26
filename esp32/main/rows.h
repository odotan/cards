#pragma once
#include <stdint.h>
/* rows.c: how every text of more than one row is broken (Ofir 2026-12-26 11:53: "whenever there are rows of text, they should be wrapped so that they approximately have the same
   length. And they should never wrap close to the edges where the shading and lighting for the rounded edges of the puck is"). The same rule as the web app's js/circle-rows.js; the
   numbers are shared/styles.js rows (STY_TEXT_*). */
#define ROWS_WORDS 60                                       /* the longest text on the puck has fewer */
#define ROWS_MAX 24
typedef struct { float y, lh, R, high, most; float low, down; } rows_at;   /* y: the middle of the first row from the middle of the glass, down being more; lh: from one row to the next; high: half the
   height of a letter; most: no row is wider than this; low, down: a page that scrolls shows only what is between these heights, so a row outside counts as at the nearer one (both 0: no page) */
float rows_half(float y, float high, float R);              /* half the room at that height, clear of the rounded edge */
int rows_fit(const float *wide, int n, float space, const rows_at *o, uint8_t out[ROWS_MAX]);   /* answers how many rows, and in out how many words go on each */
