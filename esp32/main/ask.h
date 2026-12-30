#pragma once
#include "show.h"
/* ask.c: what the area at the top holds: the brightness, a straight slider with the sun on its knob, a short bar at the area's edge that says it can be pulled on, and on a puck with Wi-Fi in it the sign for that. A tap or a pull at
   the top of a page brings the area (quick.c), and pulled again it is Settings, all the way down, with the same slider at its foot (lies). Places are pixels of the 360 glass from its
   middle, an edge is so far under the top of the glass, bright goes from 0 to 1. shared/styles.js show.ask, top_area */
typedef enum { ASK_NONE, ASK_BRIGHT } ask_event;             /* the brightness is ask_bright() */
void ask_open(const show_light *l, bool lies);              /* lies: at the foot of Settings, where they stay, not over a page. There is one set of lights: whoever opened it last has it, and to any other l nothing here answers until that one closes it */
void ask_close(const show_light *l); bool ask_mine(const show_light *l), ask_free(void);
ask_event ask_down(show_light *l, float x, float y, float bright); ask_event ask_move(show_light *l, float x, float y); ask_event ask_up(show_light *l, float x, float y, bool lost);
float ask_bright(void); bool ask_held(void), ask_slid(void);                /* what the finger has it at; whether a finger is there, and moves the brightness */
bool ask_step(show_light *l, float dt, float bright);       /* true: it looks different now */
void ask_hang(float edge);                                  /* a finger has the area: its edge. Less than 0: it goes by itself again, from there */
void ask_sway(float x);                                     /* the area hangs so far to the side */
float ask_edge(void);                                       /* and where its edge is now */
#define ASK_EDGE STY_TOP_STOP                               /* where it stops by itself */
#define ASK_DOWN STY_TOP_DOWN                               /* and where it is as Settings, all the way down */
bool ask_shows(void); float ask_side(void); void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page);   /* all but the area itself, between him_begin and him_finish; ink, page: the area's two colours, its writing first */
bool ask_on(float x, float y);                              /* there is the slider */
void ask_net(int is);                                       /* the sign for Wi-Fi: 0 none, 1 not connected, 2 connected */
