#pragma once
#include "show.h"
/* ask.c: what a touch brings up over his show, the web app's js/circle-wake.js with the same rules: the brightness as an arc along the top edge, the bulb under it with a line that says what the light does, while the bulb is off the one carousel with the seconds until it dims (its screen has it: ui.c), and at the bottom how to wake him.
   Nothing of it lies on him: he goes on a little smaller in the middle while it is up. Only a swipe up from the bottom ends the show. Places are pixels of the 360 glass from its middle, bright goes from 0 to 1. */
typedef enum { ASK_NONE, ASK_END, ASK_BULB, ASK_BRIGHT } ask_event;   /* it is over; the lights stay on now, or no longer (light.kept); the brightness is ask_bright() */
void ask_open(void);
ask_event ask_down(show_light *l, float x, float y, float bright); ask_event ask_move(show_light *l, float x, float y); ask_event ask_up(show_light *l, float x, float y, bool lost);
float ask_bright(void); bool ask_held(void);                /* what the finger has it at; whether a finger is there */
void ask_step(show_light *l, float dt, float bright); float ask_wheel(void);   /* how much of the carousel shows */
void ask_room(float *y, float *k);                          /* where he stands meanwhile: so much lower, and how big */
bool ask_shows(void); void ask_draw(him_pic *p, float much);   /* all but its words, between him_begin and him_finish; much: how much of it, as the page fades */
typedef struct { float x, y, opa; } ask_word;               /* a word's middle, and how much of it shows */
ask_word ask_said(void), ask_wake(void), ask_part(void);    /* what the light does; how to wake him; the brightness in per cent, under a finger, where the first one was */
