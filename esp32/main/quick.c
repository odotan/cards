/* quick.c: see quick.h. */
#include <math.h>
#include <string.h>
#include "quick.h"
#include "boards.h"
#include "styles_defaults.h"
#include "menu_defaults.h"
#define R 180
#define N ((int)(sizeof MENU_QUICK / sizeof *MENU_QUICK))
#define ITEM_R (STY_QUICK_ITEM_R * R)
#define LOW ((int)(STY_QUICK_LOW * R) + R)                   /* how far down the circle comes */
static struct { lv_obj_t *o, *hold; lv_timer_t *t; const quick_api *api; lv_color_t bg, ink; bool on, open, by, was; float left, much, grown, far, drawn[3]; int over; lv_point_t p0; uint32_t t0, last; bool down; } q;   /* o: what is seen; hold: what the finger is on; by: the finger that opened it is still down */
static bool came;
static float soft(float t) { t = LV_CLAMP(0.0f, t, 1.0f); return t * t * (3 - 2 * t); }
static void spot(int i, float *x, float *y) { const float k = i - (N - 1) / 2.0f; *x = k * STY_QUICK_APART * R; *y = (STY_QUICK_ITEMS_Y + STY_QUICK_SAG * k * k) * R; }
static int at(lv_point_t p) { for (int i = 0; i < N; i++) { float x, y; spot(i, &x, &y); if (hypotf(p.x - R - x, p.y - R - y) < ITEM_R * 1.15f) return i; } return -1; }
static void show(float s) { q.on = true; q.left = s; }
static void grow_hold(void) {                                /* open, any touch is its own; shut, only one at the top */
    static const float T[2] = STY_QUICK_TOUCH; if (q.open) { lv_obj_set_pos(q.hold, 0, 0); lv_obj_set_size(q.hold, 2 * R, 2 * R); lv_obj_move_foreground(q.hold); } else { lv_obj_set_pos(q.hold, (int)(R - T[0] * R), 0); lv_obj_set_size(q.hold, (int)(2 * T[0] * R), (int)(R + T[1] * R)); }
}
static void shut(void) { q.on = q.open = false; q.over = -1; grow_hold(); }
static void words(lv_layer_t *l, const lv_area_t *a, const char *const *w, int n, const lv_font_t *f, float x, float y, float line, lv_color_t c, lv_opa_t opa) {   /* y: the middle of the first one */
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = c; d.opa = opa; d.align = LV_TEXT_ALIGN_CENTER;
    for (int i = 0; i < n && w[i]; i++) { d.text = w[i]; const int m = (int)lrintf(y + i * line), h = lv_font_get_line_height(f); const lv_area_t b = { a->x1 + R + (int)x - 130, a->y1 + R + m - h / 2, a->x1 + R + (int)x + 130, a->y1 + R + m - h / 2 + h }; lv_draw_label(l, &d, &b); }
}
static void picture(lv_layer_t *l, const lv_area_t *a, float x, float y, lv_color_t c, lv_opa_t opa) {
    const lv_image_dsc_t *s = q.api->sign(); lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src = s; d.recolor = c; d.recolor_opa = LV_OPA_COVER; d.opa = opa;
    const int w = s->header.w, x0 = a->x1 + R + (int)lrintf(x) - w / 2, y0 = a->y1 + R + (int)lrintf(y) - w / 2; const lv_area_t b = { x0, y0, x0 + w - 1, y0 + w - 1 }; lv_draw_image(l, &d, &b);
}
static void draw(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(q.o, &a); const float g = soft(q.grown);
    if (g > 0) {
        const float r = STY_ARC_R * R, low = (STY_QUICK_CLOSED + (STY_QUICK_LOW - STY_QUICK_CLOSED) * g) * R; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = q.ink; d.radius = LV_RADIUS_CIRCLE;
        const lv_area_t c = { a.x1 + (int)lrintf(R - r), a.y1 + (int)lrintf(R + low - 2 * r), a.x1 + (int)lrintf(R + r) - 1, a.y1 + (int)lrintf(R + low) - 1 }; lv_draw_rect(l, &d, &c);
        const float k = soft((g - .35f) / .6f); if (k > 0) for (int i = 0; i < N; i++) {
            float x, y; spot(i, &x, &y); y -= (1 - k) * .3f * R; const lv_opa_t o = (lv_opa_t)(255 * k); const bool sign = !strcmp(MENU_QUICK[i].id, "invert"); const int n = MENU_QUICK[i].words[1] ? 2 : 1;
            if (sign) { picture(l, &a, x, y + STY_QUICK_SIGN_Y * R, q.bg, o); words(l, &a, MENU_QUICK[i].words, n, &lv_font_montserrat_12, x, y + STY_QUICK_NAME_Y * R, STY_QUICK_ITEM_PX * 1.15f, q.bg, o); continue; }   /* it acts at once: a sign, with no circle round it */
            const int s = (int)lrintf(ITEM_R * (q.over == i ? 1.1f : 1)); d.bg_color = q.bg; d.bg_opa = o; const lv_area_t b = { a.x1 + R + (int)lrintf(x) - s, a.y1 + R + (int)lrintf(y) - s, a.x1 + R + (int)lrintf(x) + s - 1, a.y1 + R + (int)lrintf(y) + s - 1 }; lv_draw_rect(l, &d, &b);
            words(l, &a, MENU_QUICK[i].words, n, &lv_font_montserrat_12, x, y - (n - 1) / 2.0f * STY_QUICK_ITEM_PX * 1.15f, STY_QUICK_ITEM_PX * 1.15f, q.ink, o);
        }
    }
    static const char *const SAY[2] = MENU_QUICK_SAY; const float h = q.much * (1 - soft(g * 2)); if (h > .004f) { const lv_opa_t o = (lv_opa_t)(255 * h); picture(l, &a, 0, STY_QUICK_Y * R, q.ink, o); words(l, &a, SAY, 2, &lv_font_montserrat_14, 0, STY_QUICK_WORDS_Y * R, STY_QUICK_LINE * R, q.ink, o); }
}
static void pick(int i) { const char *id = MENU_QUICK[i].id; shut(); q.api->go(id); }
static void tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(q.last), 60u) / 1000.0f; q.last = lv_tick_get(); if (lv_obj_get_screen(q.o) != lv_screen_active()) return;
    if (!came && q.api->rest()) { came = true; show(STY_QUICK_SHOW_S); }
    if (q.down && !q.open && lv_tick_elaps(q.t0) > STY_QUICK_HOLD_MS && q.far < STY_QUICK_STILL) { q.open = q.on = q.by = true; grow_hold(); }
    if (q.on && !q.down && (q.left -= dt) <= 0) shut();
    float *const v[2] = { &q.much, &q.grown }; const float to[2] = { q.on, q.open }, pace[2] = { STY_QUICK_FADE, STY_QUICK_GROW }; for (int i = 0; i < 2; i++) { const float d = to[i] - *v[i]; *v[i] = fabsf(d) < .004f ? to[i] : *v[i] + d * LV_MIN(1.0f, dt * pace[i]); }
    if (q.much > 0 && q.on) lv_display_trigger_activity(NULL);
    const float now[3] = { q.much, q.grown, q.over }; if (memcmp(now, q.drawn, sizeof now)) { memcpy(q.drawn, now, sizeof now); lv_obj_update_flag(q.o, LV_OBJ_FLAG_HIDDEN, q.much <= 0 && q.grown <= 0); lv_obj_invalidate(q.o); }
}
static void touch(lv_event_t *e) {
    lv_indev_t *in = lv_indev_active(); lv_point_t p = { 0 }; if (in) lv_indev_get_point(in, &p); const lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_PRESSED) { q.was = q.on && q.much > .5f; q.down = true; q.by = false; q.far = 0; q.p0 = p; q.t0 = lv_tick_get(); q.left = STY_QUICK_AGAIN_S; if (q.open && p.y > LOW + 9) { q.down = false; shut(); } return; }
    if (!q.down) return; if (c == LV_EVENT_PRESSING) { q.far = LV_MAX(q.far, hypotf(p.x - q.p0.x, p.y - q.p0.y) / R); if (q.open) q.over = at(p); return; }
    if (c != LV_EVENT_RELEASED && c != LV_EVENT_PRESS_LOST) return; q.down = false; const int i = at(p); q.over = -1; if (c == LV_EVENT_PRESS_LOST) return;
    if (q.open) { if (q.by && q.far <= STY_QUICK_STILL) q.left = STY_QUICK_AGAIN_S; else if (i >= 0) pick(i); else if (!q.by) shut(); else q.left = STY_QUICK_AGAIN_S; return; }
    if (q.far > STY_QUICK_STILL) return; if (q.was) { q.left = STY_QUICK_AFTER_S; q.api->go("invert"); } else show(STY_QUICK_AGAIN_S);
}
static void gone(lv_event_t *e) { if (lv_event_get_target(e) != q.o) return; if (q.t) lv_timer_delete(q.t); memset(&q, 0, sizeof q); }
void quick_make(lv_obj_t *home, lv_color_t bg, lv_color_t ink, const quick_api *api) {
    const bool again = q.o != NULL && q.on; const float much = q.much, left = q.left; if (q.t) lv_timer_delete(q.t); if (q.o) lv_obj_remove_event_cb(q.o, gone); memset(&q, 0, sizeof q); q.api = api; q.bg = bg; q.ink = ink; q.over = -1; if (again) { q.on = true; q.much = much; q.left = left; }   /* the same one goes on over the new colours */
    q.o = lv_obj_create(home); lv_obj_remove_style_all(q.o); lv_obj_remove_flag(q.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(q.o, 0, 0); lv_obj_set_size(q.o, 2 * R, LOW + 2); lv_obj_add_flag(q.o, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(q.o, draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(q.o, gone, LV_EVENT_DELETE, NULL);
    q.hold = lv_obj_create(home); lv_obj_remove_style_all(q.hold); lv_obj_remove_flag(q.hold, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(q.hold, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(q.hold, touch, when[i], NULL);
    grow_hold(); q.last = lv_tick_get(); q.t = lv_timer_create(tick, 20, NULL);
}
void quick_visit(void) { came = false; }
