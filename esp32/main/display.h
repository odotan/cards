#pragma once
#include "lvgl.h"
#include <stdbool.h>
lv_display_t *display_start(int version);   /* board version 1 or 2: which start-up settings */
void display_panel_init(int version);         /* send the other version's settings (setup) */   /* screen on, LVGL display made */
void display_backlight(int percent);
bool display_bands_upright(void);                           /* the glass renews itself along the page's columns: a picture goes out in upright bands */
void display_as_told(bool on);                              /* on: what is marked to be drawn is drawn just as it was marked (display_strips.c puts it together otherwise) */
void display_dome(int strength);   /* the glass looks curved round its rim: 0 not, 1 to 3 how much (dome.h) */
typedef void (*display_painter)(uint16_t *px, int stride, int x1, int y1, int x2, int y2);   /* draws this part of the glass; px: its first pixel */
void display_picture(uint16_t *to);                         /* what is on the glass now, 360 by 360, as LVGL drew it */
bool display_direct(const uint16_t *px, int x1, int y1, int x2, int y2);   /* this part of a picture of the whole glass that the caller keeps, straight to the panel while the caller goes on; false: not now. Only with nothing of LVGL's over it */
bool display_direct_busy(void);                              /* the last one is still being read */
void display_direct_at(const uint16_t *px);                  /* the picture goes on in this memory; NULL: it goes away, so what is on the glass is taken over from it first */
void display_paint_rows(display_painter f, int y1, int y2);   /* only these rows of it, and the few up to the next band: the rest of the glass is as f would draw it already */
void display_paint(display_painter f);        /* one picture of the whole glass, past LVGL: f is called for each part of it, by both cores at once */
void display_set_angle(int deg);   /* turn the whole picture clockwise, any angle (the settings use 5-degree steps) */
int  display_angle(void);
void display_sleep(int level);      /* 0 awake, 1 dimmed, 2 screen light off */
int  display_sleeping(void);
bool display_wake(void);            /* true if the screen was dimmed or off (it is awake now) */
uint32_t display_frames(void);     /* frames sent to the panel so far */
/* How smooth motion is: say what kind of motion is starting, and read back the times of the newest run of it. */
enum { MOTION_OTHER, MOTION_MENU, MOTION_GAME, MOTION_SING, MOTION_KINDS };
typedef struct { uint32_t frame_us, worst_us, busy_us; } frame_times;   /* one frame to the next, the longest one, the part spent drawing */
void display_motion(int kind); int display_moves(void);
bool display_motion_times(int kind, frame_times *t);
uint32_t display_busy_us(void);   /* time spent drawing so far, for the Frame rate count */
