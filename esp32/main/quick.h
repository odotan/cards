#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "ask.h"
/* quick.c: the area at the top with the lights (ask.c) on it, over a page, and as the foot of Settings. A tap at the top, or a finger that pulls, brings it down to where it stops, however far the finger goes. There it stays a few seconds
   more; a touch under it, or a finger that pushes it up, and it goes. Pulled a second time it goes on down and is Settings, where the lights are at its foot. shared/styles.js quick, show.ask and top_area have its numbers.
   The web app has no lights, so there the first pull is Settings. */
typedef struct {
    bool (*rest)(void);                                     /* nothing moves on Home, and he is quiet */
    void (*opens)(show_light *l); void (*does)(ask_event what, bool done, show_light *l);   /* the light as it is now; what came of a touch */
    void (*into)(lv_event_t *e, const him_pic *p); float (*bright)(void);   /* the picture into what LVGL draws; 0 to 1 */
    void (*ground)(lv_event_t *e, float dx, float edge); void (*all)(void); int (*net)(void);   /* the area itself, its lowest point there; all of it is down; ask_net */
} quick_api;
enum { SAY_WAKE, SAY_BULB, SAYS };                          /* the words of wake.c and bulb.c */
#define says_font(i) ((i) == SAY_WAKE ? STY_WAKE_FONT : STY_BULB_FONT)
void quick_make(lv_obj_t *on, lv_color_t bg, lv_color_t ink, const quick_api *api, bool lies, bool pass);   /* when that screen is made; it goes with it. ink: the area's colour, bg: its writing; lies: on Settings; pass: neither there nor on Home, so only quick_pull and quick_at bring it */
bool quick_on(const lv_obj_t *s);                            /* it is made for this page */
bool quick_foot(const lv_obj_t *s);                          /* this page is Settings, and they are its foot */
void quick_shows(void); bool quick_showing(void);           /* it shows itself: it comes down a little by itself, sways, and goes up again; a touch ends it. And whether it does so now, up to where it goes */
bool quick_open(void);                                      /* it is down */
bool quick_pull(void); void quick_hang(float edge); float quick_edge(void);   /* a finger takes it; its lowest point is so far under the top of the glass; and where that is */
void quick_let(bool stays); void quick_falls(float v); void quick_at(float edge); void quick_away(void); void quick_again(void);   /* the finger lets it go, and it stays or goes; or it falls all the way down, at first so fast; it is there, so far down, and stays; it is gone at once; his show, which has the same lights, is over: on Settings they are at its foot again */
