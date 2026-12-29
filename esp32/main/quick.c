/* quick.c: see quick.h. */
#include <math.h>
#include <string.h>
#include "quick.h"
#include "boards.h"
#include "styles_defaults.h"
#include "carousel.h"
#define R 180
#define POINTS 1500                                         /* in its picture: a short list, since the small one makes it while Home is up */
#define LOW (R + (int)STY_ASK_LOW + 2)                       /* down to where the arc comes */
static struct { lv_obj_t *o, *hold, *wheel; lv_timer_t *t; const quick_api *api; lv_color_t bg, ink; bool open, down, tap, dims; lv_point_t p0; uint32_t last; show_light l; him_pic *pic; int turned; } q;   /* o: what is seen; hold: what the finger is on; wheel: the seconds, turned: which of them was in front; tap: this finger may still open it */
static void grow_hold(void) {                                /* open, any touch is its own; shut, only one at the top */
    static const float T[2] = STY_QUICK_TOUCH; if (q.open) { lv_obj_set_pos(q.hold, 0, 0); lv_obj_set_size(q.hold, 2 * R, 2 * R); lv_obj_move_foreground(q.hold); lv_obj_move_foreground(q.wheel); } else { lv_obj_set_pos(q.hold, (int)(R - T[0] * R), 0); lv_obj_set_size(q.hold, (int)(2 * T[0] * R), (int)(R + T[1] * R)); }
}
static void shut(void) { q.open = q.dims = q.l.offer = false; lv_obj_remove_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE); grow_hold(); }
static void lose(void) { him_free(q.pic); q.pic = NULL; if (q.wheel) lv_obj_delete(q.wheel); q.wheel = NULL; }
static void open(void) {
    if (!q.pic && !(q.pic = him_new_short(POINTS))) return; q.api->opens(&q.l); ask_open(); if (!q.wheel) q.wheel = q.api->wheel(lv_obj_get_parent(q.o), q.bg); q.turned = carousel_at(q.wheel);
    lv_obj_add_flag(q.wheel, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE); q.open = true; grow_hold();
}
static void draw(lv_event_t *e) {
    if (!q.pic) return; q.api->into(e, q.pic); lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(q.o, &a); const ask_word w[2] = { ask_said(), ask_part() };
    for (int i = 0; i < 2; i++) if (w[i].opa > .02f) {
        char b[48]; q.api->says(b, sizeof b, i ? NULL : &q.l); lv_draw_label_dsc_t t; lv_draw_label_dsc_init(&t); t.text = b; t.text_local = 1; t.font = &lv_font_montserrat_14; t.color = q.bg; t.opa = (lv_opa_t)(255 * w[i].opa); t.align = LV_TEXT_ALIGN_CENTER;
        const int m = a.y1 + R + (int)lrintf(w[i].y), h = lv_font_get_line_height(t.font); const lv_area_t at = { a.x1 + R - 130, m - h / 2, a.x1 + R + 130, m - h / 2 + h }; lv_draw_label(l, &t, &at);
    }
}
static void tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(q.last), 60u) / 1000.0f; q.last = lv_tick_get(); if (!q.wheel || lv_obj_get_screen(q.o) != lv_screen_active()) return;
    light_tick(&q.l, dt); if (q.open && carousel_turns(q.wheel)) light_stay(&q.l); if (!q.l.offer && q.open) shut();
    bool new = false; for (float left = dt; left > .0005f; left -= .02f) new |= ask_step(&q.l, LV_MIN(left, .02f), ask_held() ? ask_bright() : q.api->bright()); const int at = carousel_at(q.wheel); if (at != q.turned) { q.turned = at; new = true; }
    const float w = ask_wheel(); lv_obj_update_flag(q.wheel, LV_OBJ_FLAG_HIDDEN, w < .02f); lv_obj_update_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE, q.open && (w > .6f || carousel_turns(q.wheel))); if (w >= .02f) carousel_ink(q.wheel, lv_color_mix(q.bg, q.ink, (lv_opa_t)(255 * w)));
    if (q.open && !q.dims) lv_display_trigger_activity(NULL); else if (q.open) ; else if (!ask_shows()) { lose(); new = true; }
    if (!new) return; if (q.pic) { him_begin(q.pic, q.ink, q.bg); ask_draw(q.pic, q.ink, q.bg, 1); him_finish(q.pic); } lv_obj_update_flag(q.o, LV_OBJ_FLAG_HIDDEN, !q.pic); lv_obj_invalidate(q.o);
}
static void touch(lv_event_t *e) {
    lv_indev_t *in = lv_indev_active(); lv_point_t p = { 0 }; if (in) lv_indev_get_point(in, &p); const lv_event_code_t c = lv_event_get_code(e); const float x = p.x - R, y = p.y - R; const bool lost = c == LV_EVENT_PRESS_LOST;
    if (c == LV_EVENT_PRESSED) { q.dims = false; q.p0 = p; q.tap = !q.open; q.down = q.open && p.y <= LOW; if (q.down) ask_down(&q.l, x, y, q.api->bright()); else if (q.open) shut(); return; }
    const float far = hypotf(p.x - q.p0.x, p.y - q.p0.y); if (far > STY_ASK_STILL) q.tap = false; if (c != LV_EVENT_PRESSING && q.tap && !lost && !q.open && q.api->rest()) { q.tap = false; open(); return; }
    if (!q.down) return; if (c == LV_EVENT_PRESSING) { const ask_event a = ask_move(&q.l, x, y); if (a != ASK_NONE) q.api->does(a, false, &q.l); return; }
    q.down = false; const ask_event a = ask_up(&q.l, x, y, lost); if (a != ASK_NONE) q.api->does(a, true, &q.l); else if (!lost && !ask_slid() && q.p0.y - p.y >= STY_ASK_SWIPE && q.p0.y - p.y > fabsf((float)(p.x - q.p0.x))) shut();
}
static void gone(lv_event_t *e) { if (lv_event_get_target(e) != q.o) return; if (q.t) lv_timer_delete(q.t); him_free(q.pic); memset(&q, 0, sizeof q); }
bool quick_open(void) { return q.open; }
void quick_dims(void) { if (q.open || !q.o || !q.api->rest()) return; open(); q.dims = q.open; }
void quick_make(lv_obj_t *home, lv_color_t bg, lv_color_t ink, const quick_api *api) {
    if (q.t) lv_timer_delete(q.t); if (q.o) lv_obj_remove_event_cb(q.o, gone); him_free(q.pic); memset(&q, 0, sizeof q); q.api = api; q.bg = bg; q.ink = ink;
    q.o = lv_obj_create(home); lv_obj_remove_style_all(q.o); lv_obj_remove_flag(q.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(q.o, 0, 0); lv_obj_set_size(q.o, 2 * R, LOW); lv_obj_add_flag(q.o, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(q.o, draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(q.o, gone, LV_EVENT_DELETE, NULL);
    q.hold = lv_obj_create(home); lv_obj_remove_style_all(q.hold); lv_obj_remove_flag(q.hold, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(q.hold, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(q.hold, touch, when[i], NULL);
    grow_hold(); q.last = lv_tick_get(); q.t = lv_timer_create(tick, 20, NULL);
}
