#pragma once
#include <stdbool.h>
void ui_start(void);
void ui_poll(void);
void ui_setup(void);   /* first start: pick the screen settings and microphone by sight, then ui_start */
bool ui_dark(void);    /* it starts with the screen dark, since nobody is there (newer.h) */
