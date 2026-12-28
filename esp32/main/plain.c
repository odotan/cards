/*
 * plain.c - the two things that every page of the small Jonemo is made of, drawn straight: a round or square patch of one colour or of a fade from its top to its
 * foot, and the page's own fade. LVGL's ways to draw them do much more than is asked here, row after row, and read their code from the flash as they go.
 * The dots are the same ones: anything else, half see-through or masked, goes on to LVGL as before. Linked in LVGL's place (CMakeLists.txt, --wrap).
 */
#include "lvgl.h"
#include "lvgl_private.h"
#include "esp_attr.h"

void __real_lv_draw_sw_fill(lv_draw_unit_t *u, lv_draw_fill_dsc_t *d, const lv_area_t *at);
void __real_lv_draw_sw_image(lv_draw_unit_t *u, const lv_draw_image_dsc_t *d, const lv_area_t *at);
void __wrap_lv_draw_sw_fill(lv_draw_unit_t *u, lv_draw_fill_dsc_t *d, const lv_area_t *at);
void __wrap_lv_draw_sw_image(lv_draw_unit_t *u, const lv_draw_image_dsc_t *d, const lv_area_t *at);

static inline uint16_t *dot_at(lv_layer_t *l, int x, int y) { return (uint16_t *)(l->draw_buf->data + (y - l->buf_area.y1) * l->draw_buf->header.stride) + (x - l->buf_area.x1); }
static void IRAM_ATTR lay(uint16_t *p, int n, uint32_t two) {   /* two dots at once */
    if (n > 0 && (uintptr_t)p & 2) { *p++ = (uint16_t)two; n--; }
    uint32_t *q = (uint32_t *)p; for (; n >= 16; n -= 16, q += 8) { q[0] = two; q[1] = two; q[2] = two; q[3] = two; q[4] = two; q[5] = two; q[6] = two; q[7] = two; }
    for (; n >= 2; n -= 2) *q++ = two;
    if (n > 0) *(uint16_t *)q = (uint16_t)two;
}
static inline uint16_t mixed(uint16_t a, uint16_t b, uint8_t of) {   /* lv_color_16_16_mix */
    const uint32_t m = ((uint32_t)of + 4) >> 3, x = (a | (uint32_t)a << 16) & 0x7E0F81F, y = (b | (uint32_t)b << 16) & 0x7E0F81F, r = ((((x - y) * m) >> 5) + y) & 0x7E0F81F; return (uint16_t)(r >> 16 | r);
}
typedef struct { lv_layer_t *l; lv_area_t a, c; const lv_grad_dsc_t *g; uint32_t two; int r, h; lv_draw_sw_mask_radius_circle_dsc_t *q; } patch;
static void IRAM_ATTR rows(const patch *t) {
    int lo = 0, d = 1; uint32_t x = 0, y = 0; if (t->g) { lo = (t->g->stops[0].frac * t->h) >> 8; d = ((t->g->stops[1].frac * t->h) >> 8) - lo; x = lv_color_to_u32(t->g->stops[0].color); y = lv_color_to_u32(t->g->stops[1].color); }
    for (int Y = t->c.y1; Y <= t->c.y2; Y++) {
        uint32_t two = t->two;
        if (t->g) {                                         /* lv_gradient_color_calculate, for this row alone */
            const int f = Y - t->a.y1 - lo; uint32_t v = x;
            if (f >= d) v = y; else if (f > 0) { const uint32_t m = (uint8_t)(f * 255 / d), i = 255 - m; v = 0; for (int s = 0; s < 24; s += 8) v |= (uint32_t)LV_UDIV255((y >> s & 255) * m + (x >> s & 255) * i) << s; }
            const uint32_t c = (v >> 8 & 0xF800) | (v >> 5 & 0x7E0) | (v >> 3 & 0x1F); two = c | c << 16;
        }
        int a = t->a.x1, b = t->a.x2; const int in = LV_MIN(Y - t->a.y1, t->a.y2 - Y); uint16_t *const p = dot_at(t->l, 0, Y);
        if (in < t->r) {                                    /* where it is round: its edge dots at both ends, from LVGL's own table of circles */
            const int k = t->r - in - 1, from = t->q->opa_start_on_y[k], n = t->q->opa_start_on_y[k + 1] - from, s = t->q->x_start_on_y[k]; const uint8_t *const o = t->q->cir_opa + from; const int R = b + 1 - t->r + s, L = a + t->r - s - 1;
            for (int i = 0; i < n; i++) { const uint8_t v = o[n - i - 1]; if (R + i >= t->c.x1 && R + i <= t->c.x2) p[R + i] = mixed((uint16_t)two, p[R + i], v); if (L - i >= t->c.x1 && L - i <= t->c.x2 && L - i != R + i) p[L - i] = mixed((uint16_t)two, p[L - i], v); }
            a = L + 1; b = R - 1;
        }
        a = LV_MAX(a, t->c.x1); b = LV_MIN(b, t->c.x2); if (b >= a) lay(p + a, b - a + 1, two);
    }
}
void __wrap_lv_draw_sw_fill(lv_draw_unit_t *u, lv_draw_fill_dsc_t *d, const lv_area_t *at) {
    const lv_grad_dsc_t *const g = &d->grad; const bool fade = g->dir == LV_GRAD_DIR_VER;
    if (d->opa < LV_OPA_MAX || u->target_layer->color_format != LV_COLOR_FORMAT_RGB565 || (!fade && g->dir != LV_GRAD_DIR_NONE) || (fade && (g->stops_count != 2 || g->stops[0].opa != LV_OPA_COVER || g->stops[1].opa != LV_OPA_COVER))) { __real_lv_draw_sw_fill(u, d, at); return; }
    patch t = { .l = u->target_layer, .a = *at, .g = fade ? g : NULL, .h = lv_area_get_height(at) }; if (!lv_area_intersect(&t.c, at, u->clip_area)) return;
    const uint32_t c = lv_color_to_u16(d->color); t.two = c | c << 16; t.r = LV_MIN(d->radius, LV_MIN(lv_area_get_width(at), t.h) >> 1); if (t.r < 0) t.r = 0;
    lv_draw_sw_mask_radius_param_t m; if (t.r) { lv_draw_sw_mask_radius_init(&m, at, t.r, false); t.q = m.circle; }
    rows(&t); if (t.r) lv_draw_sw_mask_free_param(&m);
}
/* the page's fade: a picture four dots wide, laid side by side over it all (sheen_fill in ui.c) */
static void IRAM_ATTR tiles(lv_layer_t *l, const lv_area_t *c, const lv_area_t *at, const uint16_t *px, int h) {
    for (int y = c->y1; y <= c->y2; y++) {
        const uint16_t *const q = px + (y - at->y1) % h * 4; uint16_t *p = dot_at(l, c->x1, y); int n = c->x2 - c->x1 + 1, k = c->x1 - at->x1;
        if (n > 0 && (uintptr_t)p & 2) { *p++ = q[k++ & 3]; n--; }
        const uint32_t a = q[k & 3] | (uint32_t)q[(k + 1) & 3] << 16, b = q[(k + 2) & 3] | (uint32_t)q[(k + 3) & 3] << 16; uint32_t *w = (uint32_t *)p;
        for (; n >= 16; n -= 16, w += 8) { w[0] = a; w[1] = b; w[2] = a; w[3] = b; w[4] = a; w[5] = b; w[6] = a; w[7] = b; }
        for (; n >= 4; n -= 4, w += 2) { w[0] = a; w[1] = b; }
        p = (uint16_t *)w; for (int i = 0; i < n; i++) p[i] = q[(k + i) & 3];
    }
}
void __wrap_lv_draw_sw_image(lv_draw_unit_t *u, const lv_draw_image_dsc_t *d, const lv_area_t *at) {
    const lv_image_dsc_t *const s = d->src; lv_area_t c;
    if (d->tile && lv_image_src_get_type(s) == LV_IMAGE_SRC_VARIABLE && s->header.cf == LV_COLOR_FORMAT_RGB565 && s->header.w == 4 && s->header.stride == 8 && d->opa >= LV_OPA_MAX && !d->recolor_opa && !d->rotation && d->scale_x == LV_SCALE_NONE && d->scale_y == LV_SCALE_NONE && !d->skew_x && !d->skew_y
        && !d->bitmap_mask_src && !d->clip_radius && d->blend_mode == LV_BLEND_MODE_NORMAL && u->target_layer->color_format == LV_COLOR_FORMAT_RGB565) {
        const lv_area_t *const from = d->image_area.x2 >= d->image_area.x1 ? &d->image_area : at;
        if (lv_area_intersect(&c, at, u->clip_area)) tiles(u->target_layer, &c, from, (const uint16_t *)s->data, s->header.h);
        return;
    }
    __real_lv_draw_sw_image(u, d, at);
}
