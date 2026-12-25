#pragma once
/* click.h - the click-wheel click, made by the puck itself and played on the headphone jack. */
#include <stdbool.h>
bool click_start(void);   /* set up the headphone DAC (PCM5100A on I2S 1); false if it could not */
void click_play(void);    /* one click; returns at once */
void sleep_sound(bool on);   /* soft sleeping sounds on the headphone jack while on (fades in and out) */
void sleep_sound_kind(int kind);      /* 0 soft breathing, 1 breathing with mm, 2 soft purr, 3 snore, 4 dreamy mix */
void sleep_sound_preview(int kind);   /* plays 9 s of that kind now */
