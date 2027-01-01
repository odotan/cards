/* quick.c: see quick.h. */
#include <math.h>
#include <string.h>
#include "quick.h"
#include "film.h"
#include "top_area.h"
#define R 180
#define SAY_FROM 56                                         /* its words show once its edge is so far down; they stand in the middle of what shows of it, as in the web app (js/circle.js) */
#define POINTS 40                                           /* in its picture: only the short bar at its edge */
static struct { lv_obj_t *o; lv_timer_t *t; const quick_api *api; lv_color_t sheet, ink; him_pic *pic; bool plays, hung, goes; float edge, side, at, deep; lv_obj_t *say; int seen; uint32_t last; sheet_way w; } q;   /* o: what is seen, down to row seen; plays: it shows itself, for at seconds now; hung: a finger has it; goes: it moves by itself */
static void lose(void) { him_free(q.pic); q.pic = NULL; q.plays = q.hung = q.goes = false; q.edge = q.side = 0; q.seen = 0; lv_obj_add_flag(q.o, LV_OBJ_FLAG_HIDDEN); lv_obj_invalidate(lv_obj_get_parent(q.o)); }
static bool come(void) { if (!q.pic && !(q.pic = him_new_short(POINTS))) return false; q.plays = q.hung = q.goes = false; q.side = 0; return true; }
static void draw(lv_event_t *e) { if (!q.pic) return; q.api->ground(e, q.sheet, q.side, q.edge); q.api->into(e, q.pic); }
static void bar(void) {                                     /* the short bar along the sheet's edge: it can be pulled on */
    enum { N = 12 }; const float r = STY_ARC_R * R - STY_TOP_HANG_BAR_UP, y = q.edge - STY_ARC_R * R, half = STY_TOP_HANG_BAR_HALF / (STY_ARC_R * R); float o[N + 1][2];
    for (int i = 0; i <= N; i++) { const float t = half * (2.0f * i / N - 1); o[i][0] = R + q.side + r * sinf(t); o[i][1] = y + r * cosf(t); }
    him_begin(q.pic, q.ink, q.sheet); him_alpha(q.pic, STY_TOP_HANG_BAR_INK); him_line(q.pic, o, N + 1, STY_TOP_HANG_BAR_LINE, HIM_INK); him_finish(q.pic);
}
static void redraw(void) {                                  /* what is there now, and what was there before */
    if (!q.pic) return; bar(); if (q.say) { lv_obj_update_flag(q.say, LV_OBJ_FLAG_HIDDEN, q.edge < SAY_FROM); lv_obj_align(q.say, LV_ALIGN_TOP_MID, (int)lrintf(q.side), (int)lrintf(q.edge / 2 - lv_font_get_line_height(lv_obj_get_style_text_font(q.say, 0)) / 2.0f)); } const int now = q.edge > 0 ? LV_CLAMP(0, top_area_ends(q.edge), 2 * R) : 0, low = LV_MAX(now, q.seen); if (now) lv_obj_remove_flag(q.o, LV_OBJ_FLAG_HIDDEN); const lv_area_t a = { 0, 0, 2 * R - 1, low - 1 }; if (low) lv_obj_invalidate_area(q.o, &a); q.seen = now;
}
static void run(bool down, float v) { q.plays = q.hung = false; q.goes = true; q.w = (sheet_way){ .p = q.edge / SHEET_H }; sheet_run(&q.w, down, v); }
static void tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(q.last), 60u) / 1000.0f; q.last = lv_tick_get(); if (!q.pic || lv_obj_get_screen(q.o) != lv_screen_active()) return;
    if (q.plays) {                                          /* shared/styles.js home_top hang */
        q.at += dt; const float u = LV_CLAMP(0.0f, q.at / STY_TOP_HANG_IN_S, 1.0f), s = LV_MAX(0.0f, q.at - STY_TOP_HANG_IN_S);
        q.edge = u * u * (3 - 2 * u) * (q.deep > 0 ? q.deep : STY_TOP_HANG_EDGE); q.side = STY_TOP_SWAY * sinf(s * STY_TOP_SWAY_PACE) * expf(-s * STY_TOP_SWAY_CALMS); if (s >= STY_TOP_HANG_STAY_S) run(false, 0);
    } else if (q.goes) {
        sheet_moves(&q.w, dt); q.edge = q.w.p * SHEET_H; q.side *= expf(-8 * dt);
        if (q.w.there) { const bool down = q.w.goes; q.goes = false; if (!down) { lose(); return; } redraw(); lv_refr_now(NULL); q.api->all(); return; }
    } else if (!q.hung) return;
    lv_display_trigger_activity(NULL); redraw();
}
static void gone(lv_event_t *e) { if (lv_event_get_target(e) != q.o) return; lv_timer_delete(q.t); him_free(q.pic); memset(&q, 0, sizeof q); }
bool quick_on(const lv_obj_t *s) { return q.o && lv_obj_get_screen(q.o) == s; }
void quick_says(const char *t, const lv_font_t *f, float deep) {
    if (!q.o) return; q.deep = deep; if (!t) { if (q.say) lv_obj_add_flag(q.say, LV_OBJ_FLAG_HIDDEN); return; }
    if (!q.say) { q.say = lv_label_create(q.o); lv_obj_remove_flag(q.say, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_flag(q.say, LV_OBJ_FLAG_HIDDEN); } lv_obj_set_style_text_color(q.say, q.ink, 0); lv_obj_set_style_text_font(q.say, f, 0); if (strcmp(lv_label_get_text(q.say), t)) lv_label_set_text(q.say, t);
}
void quick_shows(void) { if (!q.o || q.pic || !come()) return; q.plays = true; q.at = q.edge = 0; }
bool quick_showing(void) { return q.pic && (q.plays || (q.goes && !q.w.goes)); }
void quick_away(void) { if (q.o && q.pic) lose(); }
float quick_edge(void) { return q.edge; }
float quick_side(void) { return q.side; }
bool quick_pull(void) { if (!q.o || (q.goes && q.w.goes) || !come()) return false; q.hung = true; return true; }
void quick_hang(float edge) { if (q.hung) q.edge = edge; }
void quick_let(bool down, float v) { if (q.hung) run(down, v); }
void quick_make(lv_obj_t *on, lv_color_t sheet, lv_color_t ink, const quick_api *api) {
    if (q.t) lv_timer_delete(q.t); if (q.o) lv_obj_remove_event_cb(q.o, gone); him_free(q.pic); memset(&q, 0, sizeof q); q.api = api; q.sheet = sheet; q.ink = ink;
    q.o = lv_obj_create(on); lv_obj_remove_style_all(q.o); lv_obj_add_flag(q.o, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(q.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(q.o, 2 * R, 2 * R);
    lv_obj_add_event_cb(q.o, draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(q.o, gone, LV_EVENT_DELETE, NULL); q.last = lv_tick_get(); q.t = lv_timer_create(tick, 20, NULL);
}
