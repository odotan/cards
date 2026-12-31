#pragma once
#include <stdbool.h>
void ui_start(void);
void ui_poll(void);
void ui_safe(void);    /* in place of ui_start: Jonemo crashed too often (safe.h) */
void ui_setup(void);   /* first start: pick the screen settings and microphone by sight, then ui_start */
bool ui_lights(void);  /* the screen is dimmed or dark over his show: a touch does what it does there, and brings the light back */
bool ui_dark(void);    /* it starts with the screen dark, since nobody is there (newer.h) */
