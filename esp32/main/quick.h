#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "ask.h"
/* quick.c: the lights (ask.c) on Home and on Settings. Settings is a sheet that hangs over the top of Home, and they are its foot: a tap at the top, or a finger that pulls, brings it down so far, and there it stays while a finger
   slides or turns something and a few seconds more; a touch under it, or a finger that pushes it up, and it goes. Further down it is Settings itself, where they lie just over the bottom arc. shared/styles.js quick has its numbers.
   The web app has none of it but the sheet. */
typedef struct {
    bool (*rest)(void);                                     /* nothing moves on Home, and he is quiet */
    void (*opens)(show_light *l); void (*does)(ask_event what, bool done, show_light *l); const char *(*says)(int i);   /* the light as it is now; what came of a touch; the words of the row, as quick_word has them */
    lv_obj_t *(*wheel)(lv_obj_t *on, int y, lv_color_t ink); void (*into)(lv_event_t *e, const him_pic *p); float (*bright)(void);   /* the seconds until it dims, its middle at y; the picture into what LVGL draws; 0 to 1 */
    int (*turn)(void); float (*always)(lv_obj_t *wheel);     /* where the wheel with the seconds belongs; how far it has turned from the last of them to the light staying on */
    void (*page)(void); void (*ground)(lv_event_t *e, int dx, int dy, float shade); void (*all)(void);   /* the sheet's own page gets ready, and is drawn, see film_sheet; all of it is down */
} quick_api;
enum { SAY_DIMS, SAY_UNIT, SAY_ON, SAY_PAST, SAY_PART, SAYS };   /* the words of ask.c */
#define says_font(i) ((i) == SAY_ON ? STY_ASK_ON_FONT : (i) == SAY_DIMS || (i) == SAY_UNIT ? STY_ASK_ROW_FONT : &lv_font_montserrat_14)
void quick_make(lv_obj_t *on, lv_color_t bg, lv_color_t ink, const quick_api *api, bool lies, bool pass);   /* when that screen is made; it goes with it. ink: the sheet's colour, bg: its writing; lies: on Settings; pass: neither there nor on Home, so only quick_pull and quick_at bring it */
void quick_dims(void);    /* the screen starts to dim: it comes down by itself, which counts as no touch */
bool quick_on(const lv_obj_t *s);                            /* it is made for this page */
void quick_shows(void); bool quick_showing(void);           /* it shows itself: it comes down a little by itself, sways, and goes up again; a touch ends it. And whether it does so now, up to where it goes */
bool quick_open(void);                                      /* it is down */
bool quick_pull(void); void quick_hang(float edge); float quick_edge(void);   /* a finger takes it; its lower edge is so far under the top of the glass; and where that is */
void quick_let(bool stays); void quick_falls(float v); void quick_at(float edge); void quick_away(void); void quick_again(void);   /* the finger lets it go, and it stays or goes; or it falls all the way down, at first so fast; it is there, so far down, and stays; it is gone at once; his show, which has the same lights, is over: on Settings they are at its foot again */
