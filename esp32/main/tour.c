/* tour.c: see tour.h */
#include "tour.h"
#include "tour_data.h"
#include <math.h>
#include <string.h>
#define GLASS ((float)lv_display_get_horizontal_resolution(NULL) / 360)
static float soft(float t) { return t * t * (3 - 2 * t); }
static void at(const float *l, int n, float t, int more, float *out) {   /* between two of its times softly, and after the last it stays; more: how many numbers follow each time */
    const int w = more + 1; int b = 0; while (b < n && l[b * w] <= t) b++; const float *const p = l + (b ? b - 1 : 0) * w, *const q = l + (b < n ? b : n - 1) * w; const float u = q[0] > p[0] ? soft(LV_CLAMP(0.0f, (t - p[0]) / (q[0] - p[0]), 1.0f)) : 1;
    for (int i = 1; i <= more; i++) out[i - 1] = p[i] + (q[i] - p[i]) * u;
}
typedef struct { float x, y, k, a, v[2]; bool shut; } pose;
static pose pose_of(const tour_scene *s, const tour_item *o, float t) {
    pose p = { .v = { 0, 0 } }; const float in = o->loop > 0 ? fmodf(t, o->loop) : t; float w[4]; at(TOUR_N + o->at, o->ats, o->eyes ? t : in, 4, w); p.x = 180 + (w[0] - 180) * s->move[2] + s->move[0]; p.y = 140 + (w[1] - 140) * s->move[2] + s->move[1]; p.k = o->text ? w[2] : w[2] * s->move[2]; p.a = w[3];
    if (o->tos) at(TOUR_N + o->to, o->tos, in, o->eyes ? 2 : 1, p.v); p.shut = o->eyes && (t > o->shut || fmodf(t + .4f, 3.7f) < .13f); return p;
}
static float reach(const tour_item *o) { return o->text ? 84 : o->eyes ? o->r * 2.2f + 2 : o->r > 0 ? o->r + o->w : TOUR_PIC[o->pic].reach + 1; }
typedef struct { lv_layer_t *l; float x, y, k, g; const lv_color_t *c; float a; } pen;   /* the middle of what is drawn, its size, the glass's own, and how much of it is there */
static void line(const pen *p, const float *q, int n, float w, lv_color_t c) {
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = c; d.opa = (lv_opa_t)lrintf(255 * p->a); d.width = LV_MAX(1, (int)lrintf(w * p->k * p->g)); d.round_start = d.round_end = 1;
    for (int i = 0; i + 1 < n; i++) { d.p1 = (lv_point_precise_t){ (p->x + q[2 * i] * p->k) * p->g, (p->y + q[2 * i + 1] * p->k) * p->g }; d.p2 = (lv_point_precise_t){ (p->x + q[2 * i + 2] * p->k) * p->g, (p->y + q[2 * i + 3] * p->k) * p->g }; lv_draw_line(p->l, &d); }
}
static void box(const pen *p, float x, float y, float w, float h, float round, lv_color_t c, float edge, lv_color_t ec) {   /* round < 0: a disc */
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = c; d.bg_opa = d.border_opa = (lv_opa_t)lrintf(255 * p->a); d.radius = round < 0 ? LV_RADIUS_CIRCLE : (int)lrintf(round * p->k * p->g); d.border_width = (int)lrintf(edge); d.border_color = ec;
    const float s = p->k * p->g, X = p->x * p->g + x * s, Y = p->y * p->g + y * s; const int x0 = (int)lrintf(X), y0 = (int)lrintf(Y), W = LV_MAX(1, (int)lrintf(w * s)), H = LV_MAX(1, (int)lrintf(h * s)); const lv_area_t a = { x0, y0, x0 + W - 1, y0 + H - 1 }; lv_draw_rect(p->l, &d, &a);
}
static void arc(const pen *p, float x, float y, float r, float from, float to, float w, lv_color_t c) {
    lv_draw_arc_dsc_t d; lv_draw_arc_dsc_init(&d); const float s = p->k * p->g; d.color = c; d.opa = (lv_opa_t)lrintf(255 * p->a); d.width = LV_MAX(1, (int)lrintf(w * s)); d.radius = (uint16_t)lrintf((r + w / 2) * s); d.center = (lv_point_t){ (int)lrintf(p->x * p->g + x * s), (int)lrintf(p->y * p->g + y * s) };
    d.start_angle = from; d.end_angle = to; d.rounded = to - from < 360; if (to > from) lv_draw_arc(p->l, &d);
}
static void picture(const pen *p, const tour_pic *q) {
    for (const tour_shape *s = TOUR_SHAPE + q->first; s < TOUR_SHAPE + q->first + q->n; s++) { const float *const v = TOUR_N + s->at; const lv_color_t c = p->c[s->color];
        switch (s->kind) {
        case 0: box(p, v[0] - v[2], v[1] - v[2], 2 * v[2], 2 * v[2], -1, c, 0, c); break;
        case 1: line(p, v + 1, (s->n - 1) / 2, v[0], c); break;
        case 2: box(p, v[0], v[1], v[2], v[3], v[4], c, 0, c); break;
        case 3: arc(p, v[0], v[1], v[2], v[3] < 0 ? v[3] + 360 : v[3], v[3] < 0 ? v[4] + 360 : v[4], v[5], c); break;
        case 4: {                                            /* whole points to a square, so that its squares are all alike */
            lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = c; d.bg_opa = (lv_opa_t)lrintf(255 * p->a); const float u = v[2] * p->k * p->g; const int x0 = (int)lrintf(p->x * p->g - u * TOUR_CODE_N / 2), y0 = (int)lrintf(p->y * p->g - u * TOUR_CODE_N / 2);
            for (int j = 0; j < TOUR_CODE_N; j++) for (int i = 0; i < TOUR_CODE_N; i++) { if (!(TOUR_CODE[j] >> (TOUR_CODE_N - 1 - i) & 1)) continue; int e = i; while (e + 1 < TOUR_CODE_N && TOUR_CODE[j] >> (TOUR_CODE_N - 2 - e) & 1) e++;
                const lv_area_t a = { x0 + (int)lrintf(i * u), y0 + (int)lrintf(j * u), x0 + (int)lrintf((e + 1) * u) - 1, y0 + (int)lrintf((j + 1) * u) - 1 }; lv_draw_rect(p->l, &d, &a); i = e; } break; }
        } }
}
static void eyes(const pen *p, float r, const float look[2], bool shut) {
    const float s = p->k * p->g; for (int e = -1; e < 2; e += 2) { const float x = e * r * 1.13f; if (shut) { arc(p, x, -r * .2f, r * .8f, 20, 160, LV_MAX(2 / s, r * .16f), p->c[1]); continue; }
        box(p, x - r, -r, 2 * r, 2 * r, -1, p->c[3], lv_color_eq(p->c[3], p->c[1]) ? 0 : 2 * p->g, p->c[1]); box(p, x + look[0] * r * .46f - r * .45f, look[1] * r * .46f - r * .45f, r * .9f, r * .9f, -1, p->c[4], 0, p->c[4]); }
}
void tour_draw(lv_layer_t *l, const lv_area_t *on, int scene, float t, const tour_colors *c, float much) {
    const tour_scene *const s = &TOUR_SCENE[scene]; const float g = GLASS;
    for (const tour_item *o = TOUR_ITEM + s->first; o < TOUR_ITEM + s->first + s->n; o++) {
        const pose q = pose_of(s, o, t); const pen p = { l, q.x, q.y, q.k, g, c->c, q.a * much }; if (p.a < .02f || q.k < .02f) continue; const float R = reach(o) * (o->text ? 1 : q.k) + 3; if ((q.x + R) * g < on->x1 || (q.x - R) * g > on->x2 || (q.y + R) * g < on->y1 || (q.y - R) * g > on->y2) continue;
        if (o->text) { lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = o->font; d.color = c->c[o->ink]; d.opa = (lv_opa_t)lrintf(255 * p.a); d.align = LV_TEXT_ALIGN_CENTER; d.text = o->text; const int h = lv_font_get_line_height(o->font), x = (int)lrintf(q.x * g), y = (int)lrintf(q.y * g - h / 2.0f); const lv_area_t a = { x - 90, y, x + 90, y + h - 1 }; lv_draw_label(l, &d, &a); }
        else if (o->eyes) eyes(&p, o->r, q.v, q.shut);
        else if (o->r > 0) { arc(&p, 0, 0, o->r, 0, 360, o->w, c->c[2]); arc(&p, 0, 0, o->r, 270, 270 + 360 * q.v[0], o->w, c->c[1]); }
        else picture(&p, &TOUR_PIC[o->pic]);
    }
}
void tour_moved(lv_obj_t *obj, int scene, float was, float t) {
    const tour_scene *const s = &TOUR_SCENE[scene]; const float g = GLASS;
    for (const tour_item *o = TOUR_ITEM + s->first; o < TOUR_ITEM + s->first + s->n; o++) {
        const pose a = pose_of(s, o, was), b = pose_of(s, o, t); if (!memcmp(&a, &b, sizeof a) || (a.a < .02f && b.a < .02f)) continue; const float ra = reach(o) * (o->text ? 1 : a.k) + 3, rb = reach(o) * (o->text ? 1 : b.k) + 3;
        const lv_area_t m = { (int)((LV_MIN(a.x - ra, b.x - rb)) * g), (int)((LV_MIN(a.y - ra, b.y - rb)) * g), (int)((LV_MAX(a.x + ra, b.x + rb)) * g) + 1, (int)((LV_MAX(a.y + ra, b.y + rb)) * g) + 1 }; lv_obj_invalidate_area(obj, &m);
    }
}
