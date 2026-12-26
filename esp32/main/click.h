#pragma once
/* click.h - the click-wheel click, made by the puck itself and played on the headphone jack. */
#include <stdbool.h>
bool click_start(void);   /* set up the headphone DAC (PCM5100A on I2S 1); false if it could not */
void click_play(void);    /* one click; returns at once */
void click_more(void);    /* a recording starts to play: main/recorder.c */
