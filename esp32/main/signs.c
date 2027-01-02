/* signs.c: see signs.h */
#include "signs.h"
#include "esp_attr.h"
#include "lang.h"
#include "styles_defaults.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define K(v) ((v) * STY_GLASS)                              /* a length of the web app's circle on this glass */
typedef struct { sign_what w; char name[64]; const lv_font_t *f; float x, y, seen, give, v, lit; lv_color_t ink, paper; bool down; lv_timer_t *t; uint32_t last; float bare; } sign_t;
#define SIZE(s) ((s)->w.size > 0 ? (s)->w.size : 1)
static float lit(lv_color_t c) { const float v[3] = { c.red / 255.0f, c.green / 255.0f, c.blue / 255.0f }, w[3] = { .2126f, .7152f, .0722f }; float l = 0; for (int i = 0; i < 3; i++) l += w[i] * (v[i] <= .04045f ? v[i] / 12.92f : powf((v[i] + .055f) / 1.055f, 2.4f)); return l; }
static bool faint(lv_color_t ink, lv_color_t paper, int share) { const float a = lit(lv_color_mix(ink, paper, (uint8_t)share)), b = lit(paper); return (LV_MAX(a, b) + .05f) / (LV_MIN(a, b) + .05f) < STY_FINE_LEAST; }
lv_color_t fine_ink(lv_color_t ink, lv_color_t paper, int share) {   /* fine() in js/circle.js */
    static lv_color_t was[3]; static int of = -1; if (of == share && lv_color_eq(was[0], ink) && lv_color_eq(was[1], paper)) return was[2]; was[0] = ink; was[1] = paper; of = share;
    while (share < 255 && faint(ink, paper, share)) share = LV_MIN(255, share + 13); const lv_color_t end = lit(ink) < lit(paper) ? lv_color_black() : lv_color_white(), own = ink;
    for (int t = 10; t <= 153 && faint(ink, paper, share); t += 10) ink = lv_color_mix(end, own, (uint8_t)t); return was[2] = lv_color_mix(ink, paper, (uint8_t)share);
}
static float lit_to(const sign_t *s) { return !s->w.over || s->w.over(); }
#define LCD_HALF (lv_display_get_horizontal_resolution(NULL) / 2.0f)
static int now_at(const sign_t *s) { return s->w.at ? s->w.at() : s->w.on ? s->w.on() : 0; }
static void step(lv_timer_t *t) {                           /* the knob goes over, and the sign springs back */
    lv_obj_t *o = lv_timer_get_user_data(t); sign_t *s = lv_obj_get_user_data(o); const float dt = LV_MIN(.05f, lv_tick_elaps(s->last) / 1000.0f); s->last = lv_tick_get(); const int at = now_at(s);
    if (at >= 0) { s->seen += (at - s->seen) * LV_MIN(1.0f, dt * 14); if (fabsf(at - s->seen) < .01f) s->seen = at; } const float lit = lit_to(s); s->lit += (lit - s->lit) * LV_MIN(1.0f, dt * 10); if (fabsf(lit - s->lit) < .01f) s->lit = lit;
    const float to = s->down ? STY_SIGNS_GIVES : 0; for (int i = 0; i < 4; i++) { s->v += ((to - s->give) * 420 - s->v * 17) * dt / 4; s->give += s->v * dt / 4; } lv_obj_invalidate(o);
    if (!s->down && fabsf(s->give) < .004f && fabsf(s->v) < .05f && s->lit == lit && (at < 0 || s->seen == at)) { s->give = s->v = 0; s->t = NULL; lv_timer_delete(t); }
}
static void wake(lv_obj_t *o) { sign_t *s = lv_obj_get_user_data(o); if (!s->t) { s->last = lv_tick_get(); s->t = lv_timer_create(step, 16, o); } }
static void round_box(lv_layer_t *l, float x, float y, float w, float h, lv_color_t c, lv_opa_t opa) {
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = c; d.bg_opa = opa; d.radius = LV_RADIUS_CIRCLE; const lv_area_t a = { (int)lrintf(x - w / 2), (int)lrintf(y - h / 2), (int)lrintf(x + w / 2) - 1, (int)lrintf(y + h / 2) - 1 }; lv_draw_rect(l, &d, &a);
}
static void words(lv_layer_t *l, const char *t, const lv_font_t *f, float x, float y, int wide, lv_color_t c, lv_opa_t opa) {
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = c; d.opa = opa; d.align = LV_TEXT_ALIGN_CENTER; d.text = t; d.text_local = 1; const int h = lv_font_get_line_height(f) * (strchr(t, '\n') ? 2 : 1); d.flag = LV_TEXT_FLAG_EXPAND;
    const lv_area_t a = { (int)lrintf(x) - wide / 2, (int)lrintf(y - h / 2.0f), (int)lrintf(x) + wide / 2, (int)lrintf(y + h / 2.0f) }; lv_draw_label(l, &d, &a);
}
/* The lines are drawn by how far each pixel is from the nearest one, so that a curve of short lines is as smooth as the glass allows: LVGL's own lines begin and end on whole pixels only */
/* The lock, on a square of 24: open, its bow has gone up and then swung round its right leg, which stays in the body, so that the left one hangs in the air beside it; shutting, it swings back and snaps down. bow: the point is the bow's, not the body's. shared/styles.js bulb lock_up, lock_side */
#define LEG 15.8f
void lock_at(bool bow, float open, float *x, float *y) {
    if (open <= 0) return; const float up = LV_MIN(1.0f, open / .3f), u = LV_CLAMP(0.0f, (open - .3f) / .7f, 1.0f), turn = u * u * (3 - 2 * u);
    if (bow) { if (*x < LEG - .05f || *y < 10.9f) *y -= STY_BULB_LOCK_UP * up; *x = LEG + (*x - LEG) * cosf((float)M_PI * turn); } *x -= STY_BULB_LOCK_SIDE * turn;
}
static float lock_open;
void sign_draw(lv_layer_t *l, sign_icon w, float x, float y, float k, lv_color_t c, lv_opa_t opa) {   /* lines on a square of 24, as the web app's */
    if (l->color_format != LV_COLOR_FORMAT_RGB565) return; static EXT_RAM_BSS_ATTR float s[64][5]; int n = 0; float x1 = 1e4f, y1 = 1e4f, x2 = -1e4f, y2 = -1e4f; const float half = LV_MAX(2.0f, STY_SIGNS_LINE * k) / 2;
    int part = 0; for (const uint8_t *q = SIGN_AT[w]; *q != 255; q++, part++) for (; q[2] != 255 || (q += 2, false); q += 2) if (n < 64) { float *const t = s[n++]; for (int i = 0; i < 4; i += 2) { float u = q[i] / 10.0f, v = q[i + 1] / 10.0f; lock_at(part > 0, lock_open, &u, &v); t[i] = x + (u - 12) * k; t[i + 1] = y + (v - 12) * k; } const float a = t[2] - t[0], b = t[3] - t[1]; t[4] = a * a + b * b; for (int i = 0; i < 4; i += 2) { x1 = LV_MIN(x1, t[i]); x2 = LV_MAX(x2, t[i]); y1 = LV_MIN(y1, t[i + 1]); y2 = LV_MAX(y2, t[i + 1]); } }
    const lv_area_t *const cl = &l->_clip_area, *const b = &l->buf_area; const int st = l->draw_buf->header.stride / 2; const uint16_t in = lv_color_to_u16(c);
    for (int py = LV_MAX(cl->y1, (int)floorf(y1 - half - 1)), ye = LV_MIN(cl->y2, (int)ceilf(y2 + half + 1)); py <= ye; py++) for (int px = LV_MAX(cl->x1, (int)floorf(x1 - half - 1)), xe = LV_MIN(cl->x2, (int)ceilf(x2 + half + 1)); px <= xe; px++) {
        const float X = px + .5f, Y = py + .5f; float d = 1e6f; for (int i = 0; i < n; i++) { const float *const t = s[i], a = t[2] - t[0], h = t[3] - t[1], u = t[4] > 0 ? LV_CLAMP(0.0f, ((X - t[0]) * a + (Y - t[1]) * h) / t[4], 1.0f) : 0, e = X - t[0] - u * a, f = Y - t[1] - u * h; d = LV_MIN(d, e * e + f * f); }
        const float m = LV_MIN(1.0f, half + .5f - sqrtf(d)); if (m <= 0) continue; uint16_t *const p = (uint16_t *)l->draw_buf->data + (py - b->y1) * st + px - b->x1; *p = lv_color_16_16_mix(in, *p, (uint8_t)(m * opa));
    }
}
void lock_sign_draw(lv_layer_t *l, float open, float x, float y, float k, lv_color_t c, lv_opa_t opa) { lock_open = open; sign_draw(l, SIGN_LOCK, x, y, k, c, opa); lock_open = 0; }
void switch_draw(lv_layer_t *l, float x, float y, float k, float go, lv_color_t ink, lv_color_t paper, lv_opa_t opa) {   /* drawSwitch in js/circle.js */
    const float w = K(STY_SIGNS_SWITCH_W) * k, h = K(STY_SIGNS_SWITCH_H) * k, r = h / 2 - 3; go = LV_CLAMP(0.0f, go, 1.0f); const float lng = 1 + .35f * sinf((float)M_PI * go);
    round_box(l, x, y, w, h, ink, (lv_opa_t)(opa * (.25f + .75f * go))); round_box(l, x - w / 2 + 3 + r + (w - 6 - 2 * r) * go, y, 2 * r * lng, 2 * r, go > .5f ? paper : ink, opa);
}
/* A check mark: faint, and once it is chosen it draws itself over that in full ink and pops. go: how much of it is lit, 0 to 1, and from 1 to 2 how far it is on its way in. By how far each pixel is from its two strokes, as sign_draw. drawMark and markPop in js/circle.js */
static float mark_pop(float t) {
    static const float pop[2] = STY_CHECK_POP; const float z[4] = { 1, pop[0], pop[1], 1 }, u = LV_CLAMP(0.0f, (t - STY_CHECK_FILL) / (1 - STY_CHECK_FILL), 1.0f) * 3; const int n = LV_MIN(2, (int)u); const float v = u - n; return z[n] + (z[n + 1] - z[n]) * v * v * (3 - 2 * v);
}
void mark_draw(lv_layer_t *l, float x, float y, float side, float go, lv_color_t ink, lv_opa_t opa) {
    if (l->color_format != LV_COLOR_FORMAT_RGB565) return; static const float at[3][2] = STY_CHECK_MARK; const float big = go > 1 ? mark_pop(go - 1) : 1, most = LV_MAX(1.0f, big), lit = LV_CLAMP(0.0f, go, 1.0f), k = side / STY_CHECK_UNIT;
    const float one = hypotf(at[1][0] - at[0][0], at[1][1] - at[0][1]), two = hypotf(at[2][0] - at[1][0], at[2][1] - at[1][1]), way = (go > 1 ? LV_MIN(1.0f, (go - 1) / STY_CHECK_FILL) : 1) * (one + two), part[2] = { LV_CLAMP(0.0f, way / one, 1.0f), LV_CLAMP(0.0f, (way - one) / two, 1.0f) };
    const lv_area_t *const cl = &l->_clip_area, *const b = &l->buf_area; const int st = l->draw_buf->header.stride / 2, x0 = (int)floorf(x - side * .55f * most) - 1, y0 = (int)floorf(y - side * .55f * most) - 1, n = (int)ceilf(side * 1.1f * most) + 3; const uint16_t c = lv_color_to_u16(ink);
    for (int py = LV_MAX(cl->y1, y0); py <= LV_MIN(cl->y2, y0 + n); py++) for (int px = LV_MAX(cl->x1, x0); px <= LV_MIN(cl->x2, x0 + n); px++) {
        float m = 0; for (int s = 0; s < 2; s++) {          /* the faint one, and over it what is lit, at its own size */
            const float much = s ? lit : STY_CHECK_FAINT, z = s ? k * big : k; if (much <= 0) continue; const float X = (px + .5f - x) / z, Y = (py + .5f - y) / z; float far = 1e6f;
            for (int i = 0; i < 2; i++) { const float most_ = s ? part[i] : 1, a = at[i + 1][0] - at[i][0], h = at[i + 1][1] - at[i][1]; if (most_ <= 0) continue; const float u = LV_CLAMP(0.0f, ((X - at[i][0]) * a + (Y - at[i][1]) * h) / (a * a + h * h), most_); far = LV_MIN(far, hypotf(X - at[i][0] - a * u, Y - at[i][1] - h * u)); }
            m = LV_MAX(m, much * LV_CLAMP(0.0f, (STY_CHECK_PEN / 2 - far) * z + .5f, 1.0f)); }
        if (m <= 0) continue; uint16_t *const p = (uint16_t *)l->draw_buf->data + (py - b->y1) * st + px - b->x1; *p = lv_color_16_16_mix(c, *p, (uint8_t)(m * opa));
    }
}
static float box_go(const sign_t *s) { const float t = LV_CLAMP(0.0f, s->seen, 1.0f); return now_at(s) > 0 && t < 1 ? 1 + t : t; }
/* Where choice i of a pick stands, from the middle of them all, and how wide its place is: numbers one step apart, whole words each as wide as it is. pickSpot in js/circle.js */
static bool in_words(const sign_what *w) { for (int i = 0; i < w->n; i++) if (strlen(LT(w->names[i])) > 4) return true; return false; }
static float choice_wide(const sign_what *w, int i) { return in_words(w) ? lv_text_get_width(LT(w->names[i]), strlen(LT(w->names[i])), &lv_font_montserrat_16, 0) + 2 * K(STY_SIGNS_WORD_PAD) : STY_PICK_STEP; }
float sign_wide(const sign_what *w, int i) { return choice_wide(w, i); }
static float all_wide(const sign_what *w) { float all = 0; for (int i = 0; i < w->n; i++) all += choice_wide(w, i); return all; }
static float choice_at(const sign_what *w, int i, float *wide) { float x = -all_wide(w) / 2; for (int k = 0; k < i; k++) x += choice_wide(w, k); *wide = choice_wide(w, i); return x + *wide / 2; }
#define TWO_ROWS 18                                         /* so much more a name on two rows takes */
#define FLAT_PAD 12                                         /* what a finger has beside a flat one */
static int name_wide(const sign_t *s, const lv_font_t *f);
static void draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); const sign_t *s = lv_obj_get_user_data(o); lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(o, &a); const lv_opa_t opa = (lv_opa_t)(lv_obj_get_style_opa_recursive(o, 0) * (STY_SIGNS_OFF + (1 - STY_SIGNS_OFF) * s->lit));
    const float x = a.x1 + s->x, y = a.y1 + s->y, p = 1 - s->give; const int wide = lv_area_get_width(&a);
    if (s->w.row == ROW_MIDDLE) {
        if (s->w.box) { mark_draw(l, x, y, STY_SAVER_MARK * LCD_HALF, box_go(s), s->ink, opa); const int tw = name_wide(s, s->f), to = s->w.turned ? 1 : -1; words(l, s->name, s->f, x + to * (STY_SAVER_GAP * LCD_HALF + tw / 2.0f), y, tw + 4, s->ink, opa); return; }   /* on the middle line itself: names of any length end beside it, and what belongs to them begins on its other side */
        const float tab = STY_LINES_TAB / 2.0f; switch_draw(l, x + tab + K(STY_SIGNS_SWITCH_W) * STY_SIGNS_LIST_SIZE / 2, y, STY_SIGNS_LIST_SIZE * p, s->seen, s->ink, s->paper, opa); const int tw = name_wide(s, s->f); words(l, s->name, s->f, x - tab - tw / 2.0f, y, tw + 4, s->ink, opa); return;
    }
    if (s->w.row) {
        const float k = STY_SIGNS_LIST_SIZE * p, sx = a.x2 + 1 - K(STY_SIGNS_SWITCH_W) * STY_SIGNS_LIST_SIZE / 2; if (s->w.box) mark_draw(l, sx, y, K(STY_SIGNS_SWITCH_H) * 1.15f * k, box_go(s), s->ink, opa); else switch_draw(l, sx, y, k, s->seen, s->ink, s->paper, opa);
        const int tw = lv_text_get_width(s->name, strlen(s->name), s->f, 0); words(l, s->name, s->f, a.x1 + tw / 2.0f, y, tw + 4, s->ink, s->w.box ? (lv_opa_t)(opa * (STY_CHECK_NAME + (1 - STY_CHECK_NAME) * s->seen)) : opa); return;
    }
    if (s->w.flat) {                                        /* from the left of its box on, so that it stands still when its name goes */
        const float iw = K(STY_SIGNS_ICON) * STY_SIGNS_FLAT_SIZE; sign_draw(l, s->w.icon, a.x1 + FLAT_PAD + iw / 2, y, K(STY_SIGNS_ICON / 24) * STY_SIGNS_FLAT_SIZE * p, s->ink, opa);
        const int tw = lv_text_get_width(s->name, strlen(s->name), &lv_font_montserrat_16, 0); if (s->bare < 1) words(l, s->name, &lv_font_montserrat_16, a.x1 + FLAT_PAD + iw + STY_SIGNS_FLAT_GAP + tw / 2.0f, y, tw + 4, fine_ink(s->ink, s->paper, 255), (lv_opa_t)(opa * (1 - s->bare))); return;
    }
    if (s->w.icon) sign_draw(l, s->w.icon, x, y, K(s->w.big ? STY_SIGNS_BIG : STY_SIGNS_ICON / 24 * SIZE(s)) * p, s->ink, opa);
    else if (s->w.at) {
        const bool off = now_at(s) < 0, w = in_words(&s->w); const lv_opa_t o1 = off ? (lv_opa_t)(opa * STY_SIGNS_OFF) : opa; const int from = LV_CLAMP(0, (int)s->seen, s->w.n - 1), to = LV_MIN(from + 1, s->w.n - 1); const float t = s->seen - from, r = 2 * K(STY_SIGNS_PICK_R) * p; float a0, a1, x0 = choice_at(&s->w, from, &a0), x1 = choice_at(&s->w, to, &a1);
        round_box(l, x + (x0 + (x1 - x0) * t) * p, y, w ? (a0 + (a1 - a0) * t) * p : r, r, s->ink, o1);
        for (int i = 0; i < s->w.n; i++) { float a; const float at = choice_at(&s->w, i, &a); words(l, LT(s->w.names[i]), &lv_font_montserrat_16, x + at * p, y, (int)a + 6, fabsf(i - s->seen) < .5f ? s->paper : s->ink, o1); }
    } else if (s->w.box) mark_draw(l, x, y, K(STY_SIGNS_SWITCH_H) * 1.15f * p, box_go(s), s->ink, opa); else switch_draw(l, x, y, p, s->seen, s->ink, s->paper, opa);
    if (s->w.big) { words(l, s->name, &lv_font_montserrat_16, x, y + K(STY_SIGNS_BIG_Y) + (strchr(s->name, '\n') ? 9 : 0), wide, s->ink, opa); return; }
    const float ny = y + STY_SIGNS_NAME_Y * SIZE(s) * (lv_display_get_horizontal_resolution(NULL) / 2.0f) + (strchr(s->name, '\n') ? lv_font_get_line_height(s->f) / 2.0f : 0); words(l, s->name, s->f, x, ny, wide, fine_ink(s->ink, s->paper, 255), opa);
    const int at = now_at(s); if (s->w.says && at >= 0 && s->w.says[at]) words(l, LT(s->w.says[at]), &lv_font_montserrat_16, x, ny + 15, wide, fine_ink(s->ink, s->paper, 178), opa);
}
static void touch(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); sign_t *s = lv_obj_get_user_data(o); const lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_DELETE) { if (s->t) lv_timer_delete(s->t); lv_free(s); lv_obj_set_user_data(o, NULL); return; }
    s->down = c == LV_EVENT_PRESSED; wake(o);
}
static int name_wide(const sign_t *s, const lv_font_t *f) { lv_point_t z; lv_text_get_size(&z, s->name, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return z.x; }
static void name_it(sign_t *s, bool caps) {                 /* signName and drawRow in js/circle.js */
    s->w.caps = caps; snprintf(s->name, sizeof s->name, "%s", s->w.label); if (caps && !s->w.big) lang_caps(s->name); static const lv_font_t *const F[] = { &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12, &lv_font_montserrat_10 }; int k = !s->w.row; s->f = F[k];
    const float half = lv_display_get_horizontal_resolution(NULL) / 2.0f, room = s->w.row == ROW_EDGES ? 2 * STY_SIGNS_LIST_WIDE * half - K(STY_SIGNS_SWITCH_W) * STY_SIGNS_LIST_SIZE - 6 : s->w.room; if (room <= 0 || name_wide(s, s->f) <= room) return;
    if (!s->w.row && !strchr(s->name, '\n')) { char *at = NULL; int best = 1000; const int all = (int)strlen(s->name); for (char *q = s->name; (q = strchr(q, ' ')); q++) { const int d = abs(2 * (int)(q - s->name) - all); if (d < best) { best = d; at = q; } } if (at) *at = '\n'; }
    while (k < 4 && name_wide(s, s->f) > room) s->f = F[++k];
}
static int flat_wide(const sign_t *s) { const int iw = (int)lrintf(K(STY_SIGNS_ICON) * STY_SIGNS_FLAT_SIZE); return 2 * FLAT_PAD + iw + (s->bare >= .5f ? 0 : (int)STY_SIGNS_FLAT_GAP + lv_text_get_width(s->name, strlen(s->name), &lv_font_montserrat_16, 0)); }
void sign_bare(lv_obj_t *o, float u) { sign_t *s = lv_obj_get_user_data(o); s->bare = u; lv_obj_set_width(o, u > 0 && u < .5f ? lv_obj_get_width(o) : flat_wide(s)); lv_obj_invalidate(o); }
lv_obj_t *sign_make(lv_obj_t *parent, const sign_what *what, float x, float y, lv_color_t ink, lv_color_t paper) {
    sign_t *s = lv_malloc_zeroed(sizeof *s); s->w = *what; s->ink = ink; s->paper = paper; name_it(s, what->caps); s->seen = LV_MAX(0, now_at(s)); s->lit = lit_to(s);
    lv_obj_t *o = lv_obj_create(parent); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_user_data(o, s);
    static const float tap[3] = STY_SIGNS_TAP; const float R = lv_display_get_horizontal_resolution(NULL) / 2.0f; int w = LV_MAX((int)lrintf(2 * tap[0] * R), (int)all_wide(what) + 8), h = (int)lrintf(2 * tap[1] * R) + (what->says ? 16 : 0) + (strchr(s->name, '\n') ? TWO_ROWS : 0) + (what->big || SIZE(s) > 1.2f ? 40 : 0); lv_point_t z; lv_text_get_size(&z, s->name, what->big || SIZE(s) > 1.2f ? &lv_font_montserrat_16 : &lv_font_montserrat_16, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); w = LV_MAX(w, z.x + 6);
    s->x = w / 2.0f; s->y = (tap[1] - tap[2]) * R; if (what->row) { s->x = (what->row == ROW_MIDDLE ? 1 : STY_SIGNS_LIST_WIDE) * R; w = (int)lrintf(2 * s->x); h = (int)lrintf(STY_SIGNS_LIST_ROW * R); s->y = h / 2.0f; } if (what->flat) { w = flat_wide(s); h = (int)lrintf(STY_SIGNS_FLAT_HIGH * R); s->x = w / 2.0f; s->y = h / 2.0f; } lv_obj_set_size(o, w, h); lv_obj_set_pos(o, (int)lrintf(x - s->x), (int)lrintf(y - s->y));
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, NULL); for (int k = 0; k < 4; k++) lv_obj_add_event_cb(o, touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_DELETE }[k], NULL);
    return o;
}
void sign_again(lv_obj_t *o, bool caps) { name_it(lv_obj_get_user_data(o), caps); lv_obj_invalidate(o); wake(o); }
void sign_face(lv_obj_t *o, const char *label, sign_icon icon) { sign_t *s = lv_obj_get_user_data(o); s->w.icon = icon; if (s->w.label != label) { s->w.label = label; name_it(s, s->w.caps); lv_obj_invalidate(o); } }
int sign_choice(lv_obj_t *o, int32_t x) { const sign_t *s = lv_obj_get_user_data(o); lv_area_t a; lv_obj_get_coords(o, &a); int got = 0; float least = 1e6f; for (int i = 0; i < s->w.n; i++) { float w; const float d = fabsf(x - a.x1 - s->x - choice_at(&s->w, i, &w)) - w / 2; if (d < least) { least = d; got = i; } } return got; }
