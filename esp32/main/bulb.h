/* bulb.h: the bulb at the top, over his show and over a page. It comes by itself for a few seconds when the screen starts to dim, with its words, and it is there while a finger has brought up how to wake him: its outline alone where the
   light goes down, lit where it is kept on. A tap on it turns that over, until the next tap. One bulb for every place. Places are px of the 360 glass from its middle: shared/styles.js bulb */
#pragma once
#include <stdbool.h>
#include "him.h"
void bulb_comes(bool lit, bool says);                       /* says: with its words */
void bulb_flips(bool lit);                                  /* somebody tapped it: it draws in, changes and comes back, and says what it does now */
void bulb_stays(void);                                      /* as long as it is called */
void bulb_goes(void);                                       /* it is on its way out */
void bulb_ends(void);                                       /* gone at once */
bool bulb_step(float dt);                                   /* true: it looks different now */
bool bulb_there(void);
float bulb_much(void), bulb_says(void);                     /* how much of it shows, and of its words */
bool bulb_lit(void), bulb_tapped(void);                     /* tapped: since it came */
bool bulb_hit(float x, float y);
void bulb_draw(him_pic *p, int ink, int page);              /* between him_begin and him_finish */
