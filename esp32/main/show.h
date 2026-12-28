#pragma once
#include "him.h"
/* show.c: his screensaver show, move for move the web app's js/circle-show.js. It knows nothing of the screen: it is told the time, touches and
   the light, and draws him with him.c. Places are pixels of the 360 glass from its middle, down being more; times are seconds. One show at a time. */
typedef struct { him_has face; bool hand; unsigned wear; } show_parts;   /* what may come into the show (Settings > Face; hand is always there) */
typedef struct { lv_color_t dark, light; bool day; float fall_s; uint16_t marbles[5], deep[5]; float (*random)(void); } show_look;   /* the page's two colours, dark first; day: he is on the light one; fall_s: Fall time; marbles, deep: Glacier, Burgundy, Lavender, Sage, Citrus and their dark colours; random: 0 to 1 */
void show_open(show_parts may, const show_look *look);      /* a new show, not begun: only his eyes, as on Home (SHOW() and rest()) */
void show_begin(void); void show_goto(int stage);           /* from the start; straight to a stage */
int  show_stage(const char *part);                          /* the number of the stage that brings this part, as "headphones" */
void show_take(const him_pose *p); void show_settled(void); /* with the eyes the screen had; everything where it belongs */
void show_step(float dt);                                   /* up to a twentieth of a second */
void show_hand(him_pic *p, float x, float y, float turn, int side, float U, float shut, float point, float line);   /* one hand: its middle, how far it is turned, px to one of its units, how far it is shut and its first finger out. The guide's too: guide_here in ui.c */
void show_draw(him_pic *p, bool placed, float x, float y, float k);   /* him, his things and the marbles, without a page; placed: his middle there and so big, on his way in and out. Between him_begin and him_finish */
void show_eye(float *x, float *y, float *e); void show_pose(him_pose *p);   /* where his eyes are now, and how */
void show_glance(float x, float y); void show_nod(void); void show_sleep(bool on); void show_wake(bool slept, him_has face); bool show_waking(void);
bool show_mouthless(void);   /* takes his mouth off him, for the screen that draws it itself on his way back; true: he had one */
void show_day(bool on, bool now); int show_rounds(void);    /* rounds: shows played to the end */
/* The light while it plays: LIGHT in js/circle-show.js, the same rules */
typedef struct { float sleep_s, dim_s, off_s, sure_s, up, idle, dark, slept, left, wait, stay; int level, shows; bool kept, mine, offer, quiet, fresh, woken; } show_light;   /* level: 0 lit, 1 dimmed, 2 off, each at its own seconds, also in the middle of the show; up: how long the show has been on; kept: the lights stay on; mine: that was the person's tap, so it lasts until he wakes; dark: how long it has been off; slept: how long it was before the last touch in the dark;
   offer: what a touch brings up is there (ask.c); quiet: only the bulb, by itself; fresh: there was another touch since the bulb was last pressed; left: how long it stays; wait: until the bulb shows itself */
enum { SHOW_TOUCH_NONE, SHOW_TOUCH_OFFER, SHOW_TOUCH_HOME };
void light_init(show_light *l, float sleep_s, float dim_s, float off_s); bool light_playing(const show_light *l); bool light_dims(const show_light *l); int light_touch(show_light *l); void light_stay(show_light *l);
void light_keep(show_light *l, bool on); void light_hello(show_light *l, float wait, float stay); void light_ended(show_light *l); void light_play(show_light *l); void light_tick(show_light *l, float dt);
