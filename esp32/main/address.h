/* A coin address on the glass: the one part that draws one, wherever an address stands (shared/styles.js address).
   Every letter of it, in the letters it was given: nothing here changes a capital into a small letter or back ("use what's right for each coin"). It is cut
   into rows where they come out most alike, and the shorter rows get a little more room between their letters, so that all are the same length. No gaps in it. */
#pragma once
#include "lvgl.h"
#define ADDRESS_ROWS 3
typedef struct { int rows, from[ADDRESS_ROWS + 1]; float w[ADDRESS_ROWS], wide; const lv_font_t *font; } address_cut;   /* where each row starts; how long each is, and the longest */
void address_fit(address_cut *c, const char *a, int rows, float px, const float *room);   /* the largest letters, no higher than px, with which every row stays inside its room */
void address_draw(lv_layer_t *l, const address_cut *c, const char *a, float cx, float y, float line, lv_color_t ink);   /* y: the first row's middle; line: from row to row */
typedef struct { char t[40]; float gap, w; const lv_font_t *font; } address_ends;   /* on one row: as many letters at both ends as fit, dots between, spread out to w */
void address_short(address_ends *c, const char *a, const lv_font_t *f, float w, int least);
void address_short_draw(lv_layer_t *l, const address_ends *c, float cx, float y, lv_color_t ink);
const lv_font_t *address_groups(const char *a, int per, float px, float room);   /* the letters for its groups of so many: no higher than px, and each group inside room */
float address_line(const address_cut *c);                                              /* how far apart its rows stand */
