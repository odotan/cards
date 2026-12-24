#pragma once
#include "lvgl.h"
#include <stdbool.h>
lv_display_t *display_start(int version);   /* board version 1 or 2: which start-up settings */
void display_panel_init(int version);         /* send the other version's settings (setup) */   /* screen on, LVGL display made */
void display_backlight(int percent);
void display_set_angle(int deg);   /* turn the whole picture clockwise, any angle (the settings use 5-degree steps) */
int  display_angle(void);
void display_sleep(int level);      /* 0 awake, 1 dimmed, 2 screen light off */
int  display_sleeping(void);
bool display_wake(void);            /* true if the screen was dimmed or off (it is awake now) */
uint32_t display_frames(void);     /* frames sent to the panel so far */
