/* bulb.h: two small signs over his show, for as long as the line of wake.c that a finger brings up. At the top a bulb: a tap on it keeps the light on until the show is left, and then it stays there, lit; the next tap turns
   that back. Near the bottom, over the line, a lock, once the PIN is asked for; the PIN's page has it at its top, and there it opens. Places are px of the 360 glass from its middle: shared/styles.js bulb */
#pragma once
#include <stdbool.h>
#include "him.h"
void bulb_place(bool clock); float bulb_y(void), bulb_low(void);              /* where the two stand from now on: over a clock the bulb lower, under its 12, and the lock higher, with the line */
void bulb_comes(bool lit), bulb_stays(void), bulb_locks(void);   /* the bulb, and the lock, as long as the last two are called at every step; then they fade */
void bulb_flips(bool lit);                                  /* somebody tapped it: it draws in, changes and comes back */
void bulb_goes(void);                                       /* both are on their way out */
void bulb_ends(void);                                       /* gone at once */
void bulb_step(float dt);
bool bulb_up(void), bulb_there(void);                       /* the bulb; one of them */
bool bulb_rests(void);                                      /* nothing about them changes */
float bulb_lock(void);                                      /* how much of the lock shows */
bool bulb_hit(float x, float y);
void bulb_draw(him_pic *p, int ink, int page);              /* between him_begin and him_finish */
void lock_draw(him_pic *p, float open, int ink, int page);  /* the lock alone, on the PIN's page. open: 0 shut, 1 open */
