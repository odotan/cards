#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "ask.h"
/* quick.c: the lights at the top of Home. A tap there brings up what a touch brings up over his show, the same part in the same places (ask.c): the brightness, the bulb and the seconds until it dims.
   It stays while a finger slides or turns something there; a touch under it, a swipe up or a few seconds without a touch, and it goes. shared/styles.js quick has its numbers. The web app has nothing there. */
typedef struct {
    bool (*rest)(void);                                     /* nothing moves on Home, and he is quiet */
    void (*opens)(show_light *l); void (*does)(ask_event what, bool done, show_light *l); void (*says)(char *b, size_t n, const show_light *l);   /* the light as it is now; what came of a touch; the line under the bulb, or with NULL how bright it is */
    lv_obj_t *(*wheel)(lv_obj_t *on, lv_color_t ink); void (*into)(lv_event_t *e, const him_pic *p); float (*bright)(void);   /* the seconds until it dims; the picture into what LVGL draws; 0 to 1 */
} quick_api;
void quick_make(lv_obj_t *home, lv_color_t bg, lv_color_t ink, const quick_api *api);   /* on Home, when that is made; it goes with it */
void quick_dims(void);    /* the screen starts to dim: it opens by itself, which counts as no touch */
bool quick_open(void);                                      /* it is up */
