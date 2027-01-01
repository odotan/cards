/* jscanvas.h: the picture that the web app's scripts draw on (jscanvas.cpp) */
#pragma once
#include "jsrt.h"
struct JsList;                                                             /* a picture as the script asked for it, each call in turn */
void js_canvas_drop(void);                                               /* the lists are thrown away; with nobody drawing */
void js_canvas_begin(void);                                                /* a fresh list, before the script's paint. There are two: the one before can still be drawn meanwhile */
const JsList *js_canvas_list(void);                                        /* the newest */
void js_canvas_play(const JsList *l, uint16_t *picture, int w, int h);     /* draws it; from one place at a time, on any core */
typedef struct { int x0, y0, x1, y1; } JsBox; JsBox js_canvas_new(void);   /* where the picture that was drawn last differs from the one drawn before it, whichever each was drawn on; empty: x0 >= x1 */
void js_canvas_spoiled(const uint16_t *picture);                           /* something else was drawn on it since: next time it is drawn whole */
extern bool js_canvas_all;                                                 /* for the tests: draw everything, always */
extern const int16_t *js_canvas_from, *js_canvas_to;                       /* of each row, from where to where it is drawn now: whoever draws letters keeps to it */
void js_canvas_free(void);
#define JS_CANVAS_GROUND 0x1C2841                                          /* this one color, a step beside the base blue, is the page itself where the device has one to give: its points come from js_canvas_ground, as wide and high as the picture. What hides something by painting the page over it leaves no mark so */
extern const uint16_t *js_canvas_ground;
#define JS_CANVAS_INK 0xC8D3EB                                             /* and with that page comes its second color, for what is written on it: this one, a step beside the base light blue, is that, and the next one is half of it */
#define JS_CANVAS_HALF 0x7A859D
extern uint32_t js_canvas_ink[2], js_canvas_paper; extern bool js_canvas_pair;      /* without a picture of the page the two colors can still be others: pair, and paper in place of the page's */
extern int js_canvas_shapes;                                               /* how many shapes the last one had */
/* the words, from whoever has the letters: x and y as the canvas means them; align: 0 left, 1 middle, 2 right */
typedef void (*js_canvas_text_t)(uint16_t *pic, int w, int h, const char *s, float x, float y, float px, int weight, int align, int middle, uint32_t argb, float alpha); extern js_canvas_text_t js_canvas_text;
typedef float (*js_canvas_width_t)(const char *s, float px, int weight); extern js_canvas_width_t js_canvas_width;
void js_canvas_words(void (*f)(const Str *));                               /* every word that is written down for a picture, drawn or about to be */
#ifdef JS_LOG
void js_log(int m, int n, const V *v); void js_logset(const Str *k, V v);
#endif
