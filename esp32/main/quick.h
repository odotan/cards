#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "him.h"
#include "styles_defaults.h"
/* quick.c: the edge of the sheet with Settings, over Home: it shows itself once after the start, a little of it, sways and goes up again. A finger that pulls has the sheet from there on, all of it (the film in ui.c).
   Without the memory for the film's pictures the finger's sheet is here too, all the way down, bare, and what stands on it comes as it lies there. shared/styles.js home_top, top_area, sheet */
typedef struct {
    void (*into)(lv_event_t *e, const him_pic *p);          /* the picture into what LVGL draws */
    void (*ground)(lv_event_t *e, lv_color_t sheet, float dx, float edge);   /* the sheet itself, its lowest point there, hanging so far to the side */
    void (*all)(void);                                      /* all of it is down */
} quick_api;
enum { SAY_WAKE, SAY_BULB, SAYS };                          /* the words of wake.c, and what a tap on the bulb did */
#define says_font(i) STY_WAKE_FONT
void quick_make(lv_obj_t *on, lv_color_t sheet, lv_color_t ink, const quick_api *api);   /* when Home is made; it goes with it. ink: what is written on the sheet */
bool quick_on(const lv_obj_t *s);                           /* it is made for this page */
void quick_says(const char *t, const lv_font_t *f, float deep);   /* what stands on it while it hangs, and how deep it hangs by itself on this page; NULL and 0: nothing, and as on Home */
void quick_shows(void); bool quick_showing(void);           /* it shows itself; and whether it does so now */
void quick_away(void);                                      /* it is gone at once */
float quick_edge(void), quick_side(void);                   /* how far under the top of the glass its lowest point is, and how far to the side it hangs */
bool quick_pull(void); void quick_hang(float edge); void quick_let(bool down, float v);   /* the plain way: a finger takes it, moves it, and lets it go, at that pace: down, all the way, or up again */
