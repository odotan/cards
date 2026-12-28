#pragma once
#include "lvgl.h"
#include <stdbool.h>
/* slider.c: a slider, one part for every page that has one: a line with a round knob on it, its name over it and what it is at under it. A finger anywhere near moves it, as far as the finger goes,
   without having to catch the knob; a tap sends it to that place. js/circle-slider.js is the web app's, shared/styles.js slider has the sizes. */
typedef struct {
    const char *label; float (*get)(void *ctx); void (*set)(void *ctx, float v, bool done);   /* 0 to 1; done: the finger has gone */
    void (*say)(void *ctx, float v, char *out, size_t n); void *ctx; bool up; lv_color_t ink; float reach;   /* reach: how far beside it a finger is still on it, in radii, 0: as everywhere; up: it stands, more is up; say: what it is at, or NULL */
} slider;
lv_obj_t *slider_make(lv_obj_t *parent, int x, int y, int len, const slider *s);   /* x, y: its middle, in pixels; len: how long its line is */
void slider_again(lv_obj_t *o);                             /* what it is at has changed, or it stands for something else: its knob goes there */
