#pragma once
/* wheel.h - a click wheel round the edge of the round screen. */
#include "lvgl.h"
typedef struct {
    void (*step)(int dir);       /* one detent (15 degrees); dir is +-1, +-2 or +-3 when spun fast */
    void (*center)(void);        /* a tap in the middle */
    void (*ring_tap)(int deg);   /* a tap on the ring; 0 = right, -90 = top, 90 = bottom, 180 = left */
    void (*hold)(void);          /* a long press, the finger still: never while the wheel turns */
    void (*turn)(int deg);       /* the finger's angle while sliding, for a dot that follows it */
} wheel_cbs;
void wheel_attach(lv_obj_t *obj, const wheel_cbs *cbs);   /* obj covers the whole screen */
