/* jscanvas.h: the picture that the web app's scripts draw on (jscanvas.cpp) */
#pragma once
#include "jsrt.h"
struct JsList;                                                             /* a picture as the script asked for it, each call in turn */
void js_canvas_drop(void);                                               /* the lists are thrown away; with nobody drawing */
void js_canvas_begin(void);                                                /* a fresh list, before the script's paint. There are two: the one before can still be drawn meanwhile */
const JsList *js_canvas_list(void);                                        /* the newest */
void js_canvas_play(const JsList *l, uint16_t *picture, int w, int h);     /* draws it; from one place at a time, on any core */
void js_canvas_free(void);
#define JS_CANVAS_GROUND 0x1C2841                                          /* this one color, a step beside the base blue, is the page itself where the device has one to give: its points come from js_canvas_ground, as wide and high as the picture. What hides something by painting the page over it leaves no mark so */
extern const uint16_t *js_canvas_ground;
extern int js_canvas_shapes;                                               /* how many shapes the last one had */
/* the words, from whoever has the letters: x and y as the canvas means them; align: 0 left, 1 middle, 2 right */
typedef void (*js_canvas_text_t)(uint16_t *pic, int w, int h, const char *s, float x, float y, float px, int weight, int align, int middle, uint32_t argb, float alpha); extern js_canvas_text_t js_canvas_text;
typedef float (*js_canvas_width_t)(const char *s, float px, int weight); extern js_canvas_width_t js_canvas_width;
#ifdef JS_LOG
void js_log(int m, int n, const V *v); void js_logset(const Str *k, V v);
#endif
