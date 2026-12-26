/*
 * wheel.c - a click wheel on the round touch screen, after the iPod's.
 *
 * Slide a finger round the outer ring (beyond 60% of the radius): every 15 degrees is one detent.
 * Spun fast, each detent moves 2 steps (over 500 degrees a second) or 3 (over 900), as the original sped up.
 * A long press with the finger still is told apart from both (hold).
 * A tap in the middle chooses; a tap on the ring names where (the screen uses the top for MENU).
 * One wheel at a time: the screen being shown.
 */
#include <math.h>
#include <stdlib.h>
#include "esp_timer.h"
#include "wheel.h"

#include "styles_defaults.h"                /* POD_: shared/styles.js click_wheel */
#define DETENT   POD_STEP_DEG
#define RING_IN  POD_RING                   /* inner edge of the ring, as part of the radius */

static wheel_cbs cb;
static struct { bool on; float a, acc, moved, d; int64_t last; lv_point_t p0; } drag;

static void where(float *a, float *d) {
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float x = p.x - 180.0f, y = p.y - 180.0f;
    *a = atan2f(y, x) * 180.0f / (float)M_PI;
    *d = sqrtf(x * x + y * y) / 180.0f;
}

static void ev(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    float a, d;
    if (code == LV_EVENT_PRESSED) {
        where(&a, &d);
        drag.on = true; drag.a = a; drag.d = d; drag.acc = 0; drag.moved = 0; drag.last = esp_timer_get_time();
        lv_indev_get_point(lv_indev_active(), &drag.p0);
    } else if (code == LV_EVENT_LONG_PRESSED && drag.on && cb.hold) {
        lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
        if (drag.moved > POD_TAP_DEG || LV_ABS(p.x - drag.p0.x) + LV_ABS(p.y - drag.p0.y) > 10) return;   /* the wheel is turning */
        drag.on = false; cb.hold();
    } else if (code == LV_EVENT_PRESSING && drag.on && drag.d >= RING_IN) {
        where(&a, &d);
        float delta = a - drag.a;
        if (delta > 180) delta -= 360;
        if (delta < -180) delta += 360;
        int64_t now = esp_timer_get_time();
        float dt = (now - drag.last) / 1e6f; if (dt < 0.001f) dt = 0.001f;
        float speed = fabsf(delta) / dt;
        drag.a = a; drag.last = now; drag.acc += delta; drag.moved += fabsf(delta);
        if (cb.turn) cb.turn((int)a);
        int jump = speed > POD_FAST_3 ? 3 : speed > POD_FAST_2 ? 2 : 1;
        while (fabsf(drag.acc) >= DETENT) {
            int dir = drag.acc > 0 ? 1 : -1;
            drag.acc -= dir * DETENT;
            if (cb.step) cb.step(dir * jump);
        }
    } else if (code == LV_EVENT_RELEASED && drag.on) {
        drag.on = false;
        if (drag.moved > POD_TAP_DEG) return;                 /* it was a slide, not a tap */
        if (drag.d < RING_IN) { if (cb.center) cb.center(); }
        else if (cb.ring_tap) cb.ring_tap((int)drag.a);
    } else if (code == LV_EVENT_PRESS_LOST) drag.on = false;
}

void wheel_attach(lv_obj_t *obj, const wheel_cbs *cbs) {
    cb = *cbs;
    drag.on = false;
    lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(obj, ev, LV_EVENT_ALL, NULL);
}
