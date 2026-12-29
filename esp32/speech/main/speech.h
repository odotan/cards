/* speech.h: the pages of the speech test (speech.c). start.c starts the board and the recognizer, a test on a computer stands in for both. */
#pragma once
#include "lvgl.h"
void speech_ui(void (*away)(void));                         /* the first picture; away: back to Jonemo */
void speech_touch(lv_indev_t *in);                          /* the swipe up from the bottom works everywhere */
void speech_ready(void);                                    /* hear_begin() was called and is through */
