/* wake.h: how a finger wakes him out of his show, and the line near the bottom that says it: js/circle-wake.js by the same rules. The first finger, a tap or a swipe, only brings the line up, and it stays for a while; with it there a
   swipe up or down wakes him, and another tap sends it away. Two quick taps wake him too, and so does one long pull down from above. Places are px of the 360 glass from its middle: shared/styles.js show.wake */
#pragma once
#include "show.h"
void wake_open(void);
bool wake_down(show_light *l, float x, float y), wake_move(show_light *l, float x, float y), wake_up(show_light *l, float x, float y, bool lost);   /* true: it is over */
void wake_step(show_light *l, float dt);
float wake_much(void);                                      /* how much of the line shows */
bool wake_again(void);                                      /* a first swipe brought it: the next one wakes him */
