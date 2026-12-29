#pragma once
#include "show.h"
/* ask.c: the lights, at the lower edge of the sheet that comes down from the top of the glass: the brightness, a flat arch with the sun on its knob, and under it after how many seconds the light dims, on the one
   carousel (its screen has it: ui.c), whose last step is that it stays on. A touch brings them up over his show, a tap or a pull at the top of Home (quick.c), and they are the foot of Settings, which is that sheet all the way
   down (lies). Over his show there is also a line at the bottom that says how to wake him; nothing of it lies on him: he goes on a little smaller in the middle while it is up. Places are pixels of the 360 glass from its
   middle, bright goes from 0 to 1. shared/styles.js show.ask */
typedef enum { ASK_NONE, ASK_END, ASK_BRIGHT } ask_event;    /* it is over; the brightness is ask_bright() */
typedef enum { ASK_PAGE, ASK_FOOT, ASK_SHOW } ask_place;     /* over a page; at the foot of Settings, where they stay; over his show, where they also say when he wakes */
void ask_open(const show_light *l, ask_place where);        /* There is one set of lights: whoever opened it last has it, and to any other l nothing here answers until that one closes it */
void ask_close(const show_light *l); bool ask_mine(const show_light *l), ask_free(void);
ask_event ask_down(show_light *l, float x, float y, float bright); ask_event ask_move(show_light *l, float x, float y); ask_event ask_up(show_light *l, float x, float y, bool lost);
float ask_bright(void); bool ask_held(void), ask_slid(void);                /* what the finger has it at; whether a finger is there, and on the brightness */
bool ask_step(show_light *l, float dt, float bright);       /* true: it looks different now */
void ask_hang(float edge);                                  /* a finger has the sheet: its lower edge is so far under the top of the glass. Less than 0: it goes by itself again, from there */
bool ask_twice(void);                                       /* a finger brought it up a moment ago: the next one may be the second of two taps, and nothing on it is meant yet */
void ask_sway(float x);                                     /* the sheet hangs so far to the side */
float ask_edge(void);                                       /* and where that is now */
#define ASK_EDGE (STY_ASK_LOW + 180)                        /* where it stops by itself */
int ask_dy(void);                                           /* how far the sheet is from where it lies, for film_sheet */
float ask_off(void);                                        /* how far all that is on it is from where it stands when it has stopped there */
void ask_room(float *y, float *k);                          /* where he stands meanwhile: so much lower, and how big */
bool ask_shows(void); float ask_side(void); void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page);   /* all but the sheet and the words, between him_begin and him_finish; ink, page: the two colours of the sheet itself, its writing first */
typedef struct { float x, y, opa; bool mid; } ask_word;     /* where a word begins, or with mid its middle; its middle down; and how much of it shows */
ask_word ask_wake(void);                                    /* over his show, under the sheet: how to wake him */
bool ask_again(void);                                       /* a first swipe brought it: the next one wakes him */
void ask_beside(void);                                      /* the finger that just came is the carousel's: up or down it is still a swipe */
ask_word ask_dims(void), ask_unit(void), ask_part(void);   /* the words before and after the seconds, the second one gone beside Never; the brightness in per cent, under a finger, in place of them all */
void ask_always(float much);                                /* how far the carousel has turned from the last number to Never */
float ask_wheel(void);                                      /* how much of the carousel shows */
