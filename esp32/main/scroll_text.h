#pragma once
#include "lvgl.h"
/* scroll_text.c: a text of more rows than there is room for, as a scroll that turns: the row in the middle faces the reader, those over and under it lean away, smaller and paler, until they are gone. Every row is as wide as the others, by a
   little more room between its letters and words alike, but on a page that only explains; the last row of a line that ends there, and one that would need too much, stay as they are. The text itself never changes. One for every page with a long text, typed, spoken or
   read; the web app's is js/scroll-text.js. The numbers: shared/styles.js scroll_text. Lengths are px of the 360 glass from its middle */
typedef struct {
    const char *t; const uint16_t *row; int rows;            /* where each row begins, and behind them where the last one ends */
    const lv_font_t *f; float x, w, step, mid, half;         /* how far it is moved to the side, every row's width, from one row to the next, the middle of their room and half its height */
    float roll; bool turns, kept;                            /* the row in the middle, also between two. turns false: they stand flat, the first one at mid. kept: letters and spaces keep their own room, and every row stands in the middle */
    const lv_font_t *lead_f; int lead;                       /* so many letters at the start, whole rows of them, are in this font; 0: none */
    bool (*dot)(const void *ctx, int i); const void *ctx; float dot_r, dot_w;   /* a letter that is only a dot, or NULL: none is */
} scroll_text;
typedef struct { float y, s, opa; } scroll_at;               /* a row's middle, its size beside the one in the middle, and how much of it shows */
bool scroll_text_at(const scroll_text *q, int r, scroll_at *at);   /* false: it is out of sight */
float scroll_text_x(const scroll_text *q, int r, int i);     /* where the letter i of that row begins, at full size */
int scroll_text_row(const scroll_text *q, float y), scroll_text_letter(const scroll_text *q, int r, float x);   /* the row at that height, and the letter of it that x, at full size, stands in front of */
float scroll_text_wide(float mid, float step);               /* how wide the rows of a page that is only read may be: the one in the middle, at mid, goes nearly to the glass's edge */
float scroll_text_clear(const scroll_text *q);               /* so many rows beside the middle one can still be read well */
void scroll_text_draw(lv_layer_t *l, const scroll_text *q, int r, int from, int to, lv_color_t c, float opa);   /* the letters from one to another, as many of them as are in that row */
/* Where the rows break. best: so that all of them need about as little more room; else each takes what goes in, so that nothing over the one that is typed ever moves. Answers how many */
int scroll_text_break(const scroll_text *q, uint16_t *row, int most, bool best);
