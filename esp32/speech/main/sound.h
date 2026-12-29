/* sound.h: from the microphone's 24,000 numbers a second to the 16,000 that the recognizer wants. No ESP code, so it is tested on a computer. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#define SOUND_IN 24000
#define SOUND_OUT 16000
typedef struct { float dc, had[24]; int at; uint8_t step; bool on; } sound_way;
int sound_down(sound_way *w, const int32_t *in, int n, int16_t *out);   /* 3 numbers in, 2 out; the hum below 60 Hz and the microphone's own offset are left out */
void sound_even(int16_t *pcm, int n);                       /* loud enough, whatever the distance: the loudest thousandth just below the top half, 40 times louder at most */
