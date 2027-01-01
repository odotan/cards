/* wake.h: how a finger wakes him out of his show, and the line near the bottom that says it: js/circle-wake.js by the same rules. A swipe up wakes him, the very first one too. A tap brings the line up, and it stays for a while; with it there a
   swipe down wakes him as well, and another tap sends it away. Two quick taps wake him too, and so does one long pull down from above. Places are px of the 360 glass from its middle: shared/styles.js show.wake */
#pragma once
#include "show.h"
void wake_open(void);
void wake_comes(show_light *l);                             /* the line comes by itself: it has just locked */
bool wake_down(show_light *l, float x, float y), wake_move(show_light *l, float x, float y), wake_up(show_light *l, float x, float y, bool lost);   /* true: it is over */
void wake_step(show_light *l, float dt);
float wake_much(void);                                      /* how much of the line is there: he makes room for it */
bool wake_told(void);                                       /* they are there, or a finger is */
float wake_says(void);                                      /* how much of its words shows: they go a few seconds after a finger came */
