/* slider.c: see slider.h. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "slider.h"
#include "boards.h"
#include "styles_defaults.h"
#define PX(v) ((v) * 180.0f)
#define HALF ((int)PX(STY_SLIDER_REACH))                     /* so far beside it a finger is still on it */
#define PAD ((int)ceilf(PX(STY_SLIDER_KNOB_HELD)) + 1)
typedef struct { slider s; int len; float shown, v0, size; bool held, moved; lv_point_t p0; uint32_t t0, last; lv_obj_t *say; lv_timer_t *t; } own;   /* shown: where the knob is drawn, on its way to where it belongs; size: how big it is */
static float clamp(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static void says(own *w) { if (!w->say) return; char b[24]; w->s.say(w->s.ctx, clamp(w->s.get(w->s.ctx)), b, sizeof b); lv_label_set_text(w->say, b); }
static void draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); const own *w = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(o, &a); const float mx = (a.x1 + a.x2 + 1) / 2.0f, my = (a.y1 + a.y2 + 1) / 2.0f, h = w->len / 2.0f, v = (w->shown - .5f) * w->len;
    const lv_point_precise_t p0 = { w->s.up ? mx : mx - h, w->s.up ? my + h : my }, p1 = { w->s.up ? mx : mx + h, w->s.up ? my - h : my }, k = { w->s.up ? mx : mx + v, w->s.up ? my - v : my };
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = w->s.ink; d.width = (int)lrintf(PX(STY_SLIDER_LINE)); d.round_start = d.round_end = 1; d.p1 = p0; d.p2 = p1; d.opa = (lv_opa_t)(255 * STY_SLIDER_FAINT); lv_draw_line(l, &d); d.p2 = k; d.opa = LV_OPA_COVER; if (w->shown > .001f) lv_draw_line(l, &d);
    lv_draw_rect_dsc_t c; lv_draw_rect_dsc_init(&c); c.radius = LV_RADIUS_CIRCLE; c.bg_color = w->s.ink; const int r = (int)lrintf(PX(w->size)); const lv_area_t b = { (int)lrintf(k.x) - r, (int)lrintf(k.y) - r, (int)lrintf(k.x) + r, (int)lrintf(k.y) + r }; lv_draw_rect(l, &c, &b);
}
static void tick(lv_timer_t *t) {
    lv_obj_t *o = lv_timer_get_user_data(t); own *w = lv_obj_get_user_data(o); const float dt = LV_MIN(lv_tick_elaps(w->last), 60u) / 1000.0f, to = clamp(w->s.get(w->s.ctx)), size = w->held ? STY_SLIDER_KNOB_HELD : STY_SLIDER_KNOB, f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); w->last = lv_tick_get();
    w->shown = w->held && w->moved ? to : w->shown + (to - w->shown) * f; w->size += (size - w->size) * f; const bool there = fabsf(to - w->shown) < .002f && fabsf(size - w->size) < .001f; if (there) { w->shown = to; w->size = size; } lv_obj_invalidate(o);
    if (there && !w->held) { lv_timer_delete(t); w->t = NULL; }
}
static void go(lv_obj_t *o, own *w) { if (!w->t) { w->last = lv_tick_get(); w->t = lv_timer_create(tick, 16, o); } }
static void touch(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); own *w = lv_event_get_user_data(e); const lv_event_code_t c = lv_event_get_code(e); if (c == LV_EVENT_DELETE) { if (w->t) lv_timer_delete(w->t); lv_free(w); return; }
    lv_indev_t *in = lv_indev_active(); if (!in) return; lv_point_t p; lv_indev_get_point(in, &p); lv_area_t a; lv_obj_get_coords(o, &a);
    if (c == LV_EVENT_PRESSED) { w->held = true; w->moved = false; w->p0 = p; w->t0 = lv_tick_get(); w->v0 = clamp(w->s.get(w->s.ctx)); go(o, w); return; }
    if (!w->held) return; const float d = (w->s.up ? w->p0.y - p.y : p.x - w->p0.x) / (float)w->len;
    if (c == LV_EVENT_PRESSING) { if (!w->moved && hypotf(p.x - w->p0.x, p.y - w->p0.y) <= PX(STY_SLIDER_STILL)) return; w->moved = true; const float v = clamp(w->v0 + d); if (fabsf(v - w->s.get(w->s.ctx)) > .004f) { w->s.set(w->s.ctx, v, false); says(w); } return; }
    if (c != LV_EVENT_RELEASED && c != LV_EVENT_PRESS_LOST) return; w->held = false; float v = clamp(w->s.get(w->s.ctx));
    if (!w->moved && c == LV_EVENT_RELEASED && lv_tick_elaps(w->t0) < 500) v = clamp(.5f + (w->s.up ? (a.y1 + a.y2 + 1) / 2.0f - w->p0.y : w->p0.x - (a.x1 + a.x2 + 1) / 2.0f) / w->len);
    w->s.set(w->s.ctx, v, true); says(w); go(o, w);
}
void slider_again(lv_obj_t *o) { own *w = lv_obj_get_user_data(o); if (w->held) return; says(w); go(o, w); }
static lv_obj_t *word(lv_obj_t *parent, const char *t, lv_color_t ink, int x, int y) { lv_obj_t *l = lv_label_create(parent); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_width(l, 90); lv_obj_set_pos(l, x - 45, y - lv_font_get_line_height(&lv_font_montserrat_16) / 2); return l; }
lv_obj_t *slider_make(lv_obj_t *parent, int x, int y, int len, const slider *s) {
    own *w = lv_malloc_zeroed(sizeof *w); if (!w) return NULL; w->s = *s; w->len = len; w->shown = clamp(s->get(s->ctx)); w->size = STY_SLIDER_KNOB;
    lv_obj_t *o = lv_obj_create(parent); lv_obj_remove_style_all(o); lv_obj_set_user_data(o, w); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
    const int half = s->reach > 0 ? (int)PX(s->reach) : HALF, along = len + 2 * PAD, W = s->up ? 2 * half : along, H = s->up ? along : 2 * half; lv_obj_set_size(o, W, H); lv_obj_set_pos(o, x - W / 2, y - H / 2);
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, w); static const lv_event_code_t when[5] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_DELETE }; for (int i = 0; i < 5; i++) lv_obj_add_event_cb(o, touch, when[i], w);
    if (s->label) word(parent, s->label, s->ink, x, s->up ? y - len / 2 - (int)PX(1.5f * STY_SLIDER_WORD_GAP) : y - (int)PX(STY_SLIDER_WORD_GAP));
    if (s->say && s->up) { w->say = word(parent, "", s->ink, x, y + len / 2 + (int)PX(1.45f * STY_SLIDER_WORD_GAP)); lv_obj_set_style_text_opa(w->say, 204, 0); says(w); }
    return o;
}
