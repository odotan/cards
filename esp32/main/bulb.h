/* bulb.h: the bulb at the top of his show, there while a finger has brought up how to wake him: its outline alone where the light goes down, lit where it is kept on. A tap on it turns that over, until the next tap.
   In its place, once the PIN is asked for, a small lock, that stands over the PIN's page too and opens there. Nothing is ever said before the light goes down or before it locks. Places are px of the 360 glass from its middle: shared/styles.js bulb */
#pragma once
#include <stdbool.h>
#include "him.h"
void bulb_comes(bool lit);
void bulb_locks(void);                                      /* the lock over his show, as long as it is called; then it fades */
bool bulb_is_lock(void);
void bulb_flips(bool lit);                                  /* somebody tapped it: it draws in, changes and comes back */
void bulb_stays(void);                                      /* as long as it is called */
void bulb_goes(void);                                       /* it is on its way out */
void bulb_ends(void);                                       /* gone at once */
bool bulb_step(float dt);                                   /* true: it looks different now */
bool bulb_there(void);
float bulb_much(void);                                      /* how much of it shows */
bool bulb_lit(void), bulb_tapped(void);                     /* tapped: since it came */
bool bulb_hit(float x, float y);
void bulb_draw(him_pic *p, int ink, int page);              /* between him_begin and him_finish */
void lock_draw(him_pic *p, float open, int ink, int page);  /* the lock alone, at its place. open: 0 shut, 1 open */
