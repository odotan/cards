/* A coin address on the glass: the one part that draws one, wherever an address stands (shared/styles.js address; Ofir 2026-12-26 08:36 to 08:43).
   Every letter of it, in the letters it was given: nothing here changes a capital into a small letter or back ("use what's right for each coin"). It is cut
   into rows where they come out most alike, and the shorter rows get a little more room between their letters, so that all are the same length. No gaps in it. */
#pragma once
#include "lvgl.h"
#define ADDRESS_ROWS 3
typedef struct { int rows, from[ADDRESS_ROWS + 1]; float w[ADDRESS_ROWS], wide; const lv_font_t *font; } address_cut;   /* where each row starts; how long each is, and the longest */
void address_fit(address_cut *c, const char *a, int rows, float px, const float *room);   /* the largest letters, no higher than px, with which every row stays inside its room */
void address_draw(lv_layer_t *l, const address_cut *c, const char *a, float cx, float y, float line, lv_color_t ink);   /* y: the first row's middle; line: from row to row */
float address_line(const address_cut *c);                                              /* how far apart its rows stand */
