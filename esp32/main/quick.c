/* quick.c: see quick.h. */
#include <math.h>
#include <string.h>
#include "quick.h"
#include "src/core/lv_obj_event_private.h"
#include "film.h"
#include "boards.h"
#include "styles_defaults.h"
#include "carousel.h"
#include "menu_defaults.h"
#define R 180
#define POINTS 1500                                         /* in its picture: a short list, since the small one makes it while Home is up */
#define SHADOW ((int)(STY_SHEET_SHADE * R) + 2)
#define FOOT_MID (2 * R - STY_ASK_LOW + STY_ASK_ARC_Y)      /* on Settings: the middle of the brightness' circle */
#define FOOT_Y ((int)(FOOT_MID - (STY_ASK_ARC_R + STY_ASK_KNOB_HELD) * R) - 2)   /* from over the brightness to over the home bar */
#define FOOT_H ((int)((1 + STY_BAR_R - STY_BAR_LINE) * R) - 4 - FOOT_Y)
static struct { lv_obj_t *o, *hold, *wheel; lv_timer_t *t; const quick_api *api; lv_color_t bg, ink; bool lies, pass, open, hung, moved, falls, down, tap, dims; lv_point_t p0; uint32_t last; show_light l; ask_word says[3]; him_pic *pic; int turned, wheel_x, wheel_y, seen; bool plays; float at; sheet_way w; } q;   /* plays: it shows itself, for at seconds now; pass: on another page, where only a finger that pulls it brings it, and nothing of it is there else; o: what is seen, down to row seen; hold: what the finger is on; wheel: the seconds, at wheel_y where it stops, turned: which of them was in front; hung: a finger has it, moved: and has moved it; falls: all the way down; tap: this finger may still open it; says: where its words stand */
/* On Settings the finger is theirs only on their own round foot: beside it stand its circles */
static void foot_hit(lv_event_t *e) { lv_hit_test_info_t *const h = lv_event_get_hit_test_info(e); const float x = h->point->x - R, y = h->point->y - FOOT_MID, r = (STY_ASK_ARC_R + STY_ASK_KNOB) * R + 4; if (x * x + y * y > r * r) h->res = false; }
static void grow_hold(void) {                                /* down, any touch is its own; up, only one at the top */
    static const float T[2] = STY_QUICK_TOUCH; if (q.lies) return; lv_obj_update_flag(q.hold, LV_OBJ_FLAG_HIDDEN, q.pass && !q.open); if (q.open) { lv_obj_set_pos(q.hold, 0, 0); lv_obj_set_size(q.hold, 2 * R, 2 * R); lv_obj_move_foreground(q.o); lv_obj_move_foreground(q.hold); lv_obj_move_foreground(q.wheel); } else { lv_obj_set_pos(q.hold, (int)(R - T[0] * R), 0); lv_obj_set_size(q.hold, (int)(2 * T[0] * R), (int)(R + T[1] * R)); }
}
static void shut(void) { if (!q.wheel) return; if (ask_mine(&q.l)) ask_hang(-1); q.open = q.dims = q.hung = q.l.offer = false; lv_obj_remove_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE); grow_hold(); }
static void lose(void) { him_free(q.pic); q.pic = NULL; if (q.wheel) lv_obj_delete(q.wheel); q.wheel = NULL; q.seen = 0; lv_obj_add_flag(q.o, LV_OBJ_FLAG_HIDDEN); ask_close(&q.l); }
static bool open(void) {
    if (!q.pic && !(q.pic = him_new_short(POINTS))) return false; if (!q.lies) q.api->page(); q.api->opens(&q.l); ask_open(&q.l, q.lies); const int y = R + (int)STY_ASK_ROW_Y + (q.lies ? (int)ask_off() : 0);
    if (!q.wheel) { q.wheel = q.api->wheel(lv_obj_get_parent(q.o), y, q.bg); lv_obj_update_layout(q.wheel); q.wheel_x = lv_obj_get_x(q.wheel); q.wheel_y = lv_obj_get_y(q.wheel); } q.turned = carousel_at(q.wheel); if (!q.lies) { lv_obj_add_flag(q.wheel, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE); }
    q.open = true; q.hung = q.falls = q.plays = false; grow_hold(); return true;
}
static void draw(lv_event_t *e) {
    if (!q.pic) return; if (!q.lies) q.api->ground(e, (int)lrintf(ask_side()), ask_dy(), LV_MIN(1.0f, ask_edge() / 30)); q.api->into(e, q.pic); lv_layer_t *l = lv_event_get_layer(e); const ask_word *const w = q.says;
    for (int i = 0; i < 3; i++) if (w[i].opa > .02f && (i < 2 || q.api->unit())) {
        char b[48] = MENU_SHOW_UNIT; if (i < 2) q.api->says(b, sizeof b, i ? NULL : &q.l); lv_draw_label_dsc_t t; lv_draw_label_dsc_init(&t); t.text = b; t.text_local = 1; t.font = &lv_font_montserrat_14; t.color = q.bg; t.opa = (lv_opa_t)(255 * w[i].opa * (i == 2 ? STY_CAR_UNIT_INK : 1));
        const int m = R + (int)lrintf(w[i].y), h = lv_font_get_line_height(t.font); const int x = R + (int)w[i].x - (w[i].mid ? 110 : 0); const lv_area_t at = { x, m - h / 2, x + 220, m - h / 2 + h }; t.align = w[i].mid ? LV_TEXT_ALIGN_CENTER : LV_TEXT_ALIGN_LEFT; lv_draw_label(l, &t, &at);
    }
}
static void redraw(void) {                                   /* what is there now, and what was there before */
    if (q.pic) { him_begin(q.pic, q.bg, q.ink); ask_draw(q.pic, q.bg, q.ink); him_finish(q.pic); } q.says[0] = ask_said(q.l.kept); q.says[1] = ask_part(); q.says[2] = ask_unit();
    if (q.lies) { lv_obj_invalidate(q.o); return; }
    const int now = q.pic ? LV_CLAMP(0, (int)ceilf(ask_edge()) + SHADOW, 2 * R) : 0, low = LV_MAX(now, q.seen); if (now) lv_obj_remove_flag(q.o, LV_OBJ_FLAG_HIDDEN); const lv_area_t a = { 0, 0, 2 * R - 1, low - 1 }; if (low) lv_obj_invalidate_area(q.o, &a); q.seen = now;
    if (q.wheel) lv_obj_set_pos(q.wheel, q.wheel_x + (int)lrintf(ask_side()), q.wheel_y + (int)lrintf(ask_off()));
}
static void tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(q.last), 60u) / 1000.0f; q.last = lv_tick_get(); if (!q.wheel || lv_obj_get_screen(q.o) != lv_screen_active()) return;
    if (!ask_mine(&q.l)) { if (!q.lies) quick_away(); else if (ask_free()) quick_again(); return; }   /* his show has them */
    bool new = q.moved; q.moved = false; if (q.falls) { sheet_moves(&q.w, dt); ask_hang(q.w.p * 2 * R); if (q.w.there) { q.falls = false; redraw(); lv_refr_now(NULL); q.api->all(); return; } new = true; }
    if (q.plays) {                                          /* shared/styles.js home_top hang */
        q.at += dt; const float u = LV_CLAMP(0.0f, q.at / STY_TOP_HANG_IN_S, 1.0f), t = LV_MAX(0.0f, q.at - STY_TOP_HANG_IN_S); ask_hang(u * u * (3 - 2 * u) * STY_TOP_HANG_EDGE); ask_sway(STY_TOP_SWAY * sinf(t * STY_TOP_SWAY_PACE) * expf(-t * STY_TOP_SWAY_CALMS)); new = true;
        if (t >= STY_TOP_HANG_STAY_S) { q.plays = false; shut(); }
    }
    light_tick(&q.l, dt); if (q.open && (q.lies || q.hung || q.falls || carousel_turns(q.wheel))) { q.l.offer = true; q.l.quiet = false; light_stay(&q.l); } if (!q.l.offer && q.open) shut();
    for (float left = dt; left > .0005f; left -= .02f) new |= ask_step(&q.l, LV_MIN(left, .02f), ask_held() ? ask_bright() : q.api->bright()); const int at = carousel_at(q.wheel); if (at != q.turned) { q.turned = at; new = true; }
    const float w = ask_wheel(); lv_obj_update_flag(q.wheel, LV_OBJ_FLAG_HIDDEN, w < .02f || ask_slid()); lv_obj_update_flag(q.wheel, LV_OBJ_FLAG_CLICKABLE, q.open && !q.hung && (w > .6f || carousel_turns(q.wheel))); if (w >= .02f) carousel_ink(q.wheel, lv_color_mix(q.bg, q.ink, (lv_opa_t)(255 * w)));
    if (q.open && !q.dims && !q.lies) lv_display_trigger_activity(NULL); else if (!q.open && !ask_shows()) { lose(); new = false; lv_obj_invalidate(lv_obj_get_parent(q.o)); }
    if (new) redraw();
}
static void touch(lv_event_t *e) {
    lv_indev_t *in = lv_indev_active(); lv_point_t p = { 0 }; if (in) lv_indev_get_point(in, &p); const lv_event_code_t c = lv_event_get_code(e); const float x = p.x - R, y = p.y - R; const bool lost = c == LV_EVENT_PRESS_LOST; if (q.falls) return;
    if (c == LV_EVENT_PRESSED && q.plays) { quick_away(); q.tap = q.down = false; return; }
    if (c == LV_EVENT_PRESSED) { q.dims = false; q.p0 = p; q.tap = !q.open; q.down = q.open && (q.lies || p.y <= ask_edge() + 2); if (q.down) ask_down(&q.l, x, y, q.api->bright()); else if (q.open) shut(); return; }
    const float far = hypotf(p.x - q.p0.x, p.y - q.p0.y); if (far > STY_ASK_STILL) q.tap = false; if (c != LV_EVENT_PRESSING && q.tap && !lost && !q.open && q.api->rest()) { q.tap = false; open(); return; }
    if (!q.down) return; if (c == LV_EVENT_PRESSING) { const ask_event a = ask_move(&q.l, x, y); if (a != ASK_NONE) q.api->does(a, false, &q.l); return; }
    q.down = false; const ask_event a = ask_up(&q.l, x, y, lost); if (a != ASK_NONE) q.api->does(a, true, &q.l);
}
static void gone(lv_event_t *e) { if (lv_event_get_target(e) != q.o) return; ask_close(&q.l); if (q.t) lv_timer_delete(q.t); him_free(q.pic); memset(&q, 0, sizeof q); }
void quick_shows(void) { if (!q.o || q.lies || q.pass || q.open || !open()) return; q.at = 0; q.plays = q.hung = true; ask_hang(0); }
bool quick_showing(void) { return q.plays; }
bool quick_open(void) { return q.open && !q.lies; }
bool quick_on(const lv_obj_t *s) { return q.o && !q.lies && lv_obj_get_screen(q.o) == s; }
void quick_dims(void) { if (q.open || !q.o || q.pass || !q.api->rest()) return; q.dims = open(); }
bool quick_pull(void) { if (!q.o || q.lies || q.falls) return false; const float was = ask_shows() && q.pic ? ask_edge() : 0; if (!q.open && !open()) return false; q.plays = false; ask_sway(0); q.hung = true; q.dims = q.down = q.tap = false; ask_hang(was); return true; }
void quick_hang(float edge) { if (!q.hung) return; ask_hang(edge); q.moved = true; }
float quick_edge(void) { return ask_edge(); }
void quick_let(bool stays) { if (!q.hung) return; q.hung = false; ask_hang(-1); if (stays) light_stay(&q.l); else shut(); }
void quick_falls(float v) { if (!q.hung) return; q.hung = false; q.falls = true; q.w = (sheet_way){ .p = ask_edge() / (2 * R) }; sheet_run(&q.w, true, v); }
void quick_at(float edge) { if (!q.o || q.lies || !open()) return; ask_hang(edge); ask_hang(-1); redraw(); lv_obj_remove_flag(q.wheel, LV_OBJ_FLAG_HIDDEN); }
void quick_away(void) { if (!q.o || q.lies) return; q.falls = q.plays = false; shut(); lose(); }
void quick_again(void) { if (!q.o || !q.lies || ask_mine(&q.l) || !open()) return; carousel_set(q.wheel, q.api->turn()); ask_step(&q.l, .001f, q.api->bright()); redraw(); }
void quick_make(lv_obj_t *on, lv_color_t bg, lv_color_t ink, const quick_api *api, bool lies, bool pass) {
    if (q.t) lv_timer_delete(q.t); if (q.o) lv_obj_remove_event_cb(q.o, gone); him_free(q.pic); ask_close(&q.l); memset(&q, 0, sizeof q); q.api = api; q.bg = bg; q.ink = ink; q.lies = lies; q.pass = pass;
    q.o = lv_obj_create(on); lv_obj_remove_style_all(q.o); lv_obj_add_flag(q.o, LV_OBJ_FLAG_FLOATING); lv_obj_remove_flag(q.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(q.o, 0, lies ? FOOT_Y : 0); lv_obj_set_size(q.o, 2 * R, lies ? FOOT_H : 2 * R); if (!lies) lv_obj_add_flag(q.o, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(q.o, draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(q.o, gone, LV_EVENT_DELETE, NULL);
    q.hold = lv_obj_create(on); lv_obj_remove_style_all(q.hold); lv_obj_remove_flag(q.hold, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(q.hold, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_FLOATING); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(q.hold, touch, when[i], NULL);
    if (lies) { lv_obj_set_pos(q.hold, 0, FOOT_Y); lv_obj_set_size(q.hold, 2 * R, FOOT_H); lv_obj_add_flag(q.hold, LV_OBJ_FLAG_ADV_HITTEST); lv_obj_add_event_cb(q.hold, foot_hit, LV_EVENT_HIT_TEST, NULL); quick_again(); } else grow_hold(); q.last = lv_tick_get(); q.t = lv_timer_create(tick, 20, NULL);
}
