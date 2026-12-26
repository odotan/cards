/* guide_lv.c: see guide_lv.h. */
#include "guide_lv.h"
#include "guide_data.h"
#include <math.h>
#include <string.h>
#define WORDS_MAX 12
#define CIRCLES 18
#define GLASS 180
#define EDGE 173.7f                                          /* the words stay inside this, from the middle */
static const lv_font_t *const FONT[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14 };
static struct { lv_obj_t *scr, *word[WORDS_MAX], *mouth; int line, shown; float ink; lv_color_t on, page; guide_circle c[CIRCLES]; int n; const lv_font_t *font; int dy, dx, gap; float a, m; bool other; } w = { .line = -1 };

static int wide(const char *s, const lv_font_t *f) { lv_point_t p; lv_text_get_size(&p, s, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return p.x; }
static float room_for(const int half2[2], float h, int dy, int gap, int dx) {   /* how clear both rows of a line are of the rim and of every circle, px. half2: how wide each is */
    float m = 99;
    for (int i = 0; i < 2; i++) {
        const float half = half2[i] / 2.0f, y = GD_LINE_Y0 + dy + i * gap; m = fminf(m, EDGE - hypotf(half + abs(dx), fabsf(y) + h));
        for (int k = 0; k < w.n; k++) m = fminf(m, hypotf(fmaxf(0, fabsf(w.c[k].x - dx) - half), fmaxf(0, fabsf(w.c[k].y - y) - h)) - w.c[k].r);
    }
    return m;
}
/* One size and place for all he says on this screen, so that his words don't move from line to line: the biggest that stands 6 px clear in his usual place, with closer lines, higher or aside, or
   the one that stands clearest */
static void place(void) {
    static const int8_t HIGHER[] = GD_HIGHER, ASIDE[] = GD_ASIDE; uint8_t id[24]; const int n = guide_lines(id, sizeof id); float best = -999; int size[24][2];
    for (unsigned f = 0; f < sizeof FONT / sizeof *FONT && best < 6; f++) {
        const float h = FONT[f]->line_height * 0.38f; const int gaps[2] = { GD_LINE_Y1 - GD_LINE_Y0, (int)lrintf(FONT[f]->line_height * 0.88f * GD_CLOSE) }; for (int i = 0; i < n; i++) for (int k = 0; k < 2; k++) size[i][k] = wide(GD_LINE[id[i]].say[k], FONT[f]);
        for (int g = 0; g < 2; g++) for (unsigned y = 0; y < sizeof HIGHER; y++) for (unsigned x = 0; x < sizeof ASIDE && best < 6; x++) {
            float m = 99; for (int i = 0; i < n && m > best; i++) m = fminf(m, room_for(size[i], h, HIGHER[y], gaps[g], ASIDE[x]));
            if (m > best + 0.5f) { best = m; w.font = FONT[f]; w.dy = HIGHER[y]; w.dx = ASIDE[x]; w.gap = gaps[g]; }
        }
    }
    w.m = best;
}
static void ring(lv_event_t *e) {                           /* his mouth: a small o, closed a short line. A round border: its edge is smooth, which short lines this small aren't */
    const guide_now *g = guide_is(); const float a = fminf(1.1f, g->mouth), o = fmaxf(0, g->open); lv_area_t b; lv_obj_get_coords(lv_event_get_target(e), &b);
    const int half = LV_MAX(1, (int)lrintf((GD_MOUTH_W0 + GD_MOUTH_W1 * o) * a * GD_EYE_PX + 1)), tall = LV_MAX(2, (int)lrintf(2 * GD_MOUTH_H1 * o * a * GD_EYE_PX + 2)), cx = (b.x1 + b.x2 + 1) / 2, cy = (b.y1 + b.y2 + 1) / 2;
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_opa = 0; d.radius = LV_RADIUS_CIRCLE; d.border_width = 2; d.border_color = lv_color_mix(w.page, w.on, (uint8_t)(GD_MOUTH_SOFT * 255));
    const lv_area_t q = { cx - half, cy - tall / 2, cx + half - 1, cy - tall / 2 + tall - 1 }; lv_draw_rect(lv_event_get_layer(e), &d, &q);
}
static void gone(lv_event_t *e) {                           /* a word, his mouth, or the whole screen was deleted */
    const lv_obj_t *o = lv_event_get_target(e); if (o == w.mouth) w.mouth = NULL; for (int i = 0; i < WORDS_MAX; i++) if (o == w.word[i]) w.word[i] = NULL;
    if (o == w.scr) { w.scr = NULL; w.line = -1; w.shown = 0; }
}
static lv_obj_t *plain(lv_obj_t *in, int x, int y, int wd, int ht) { lv_obj_t *o = lv_obj_create(in); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(o, x, y); lv_obj_set_size(o, wd, ht); return o; }
static void clear(void) { for (int i = 0; i < WORDS_MAX; i++) if (w.word[i]) lv_obj_delete(w.word[i]); if (w.mouth) lv_obj_delete(w.mouth); }
void guide_lv_open(lv_obj_t *scr, lv_color_t ink, lv_color_t page, const guide_circle *c, int n) {
    clear(); if (w.scr != scr) { if (w.scr) lv_obj_remove_event_cb(w.scr, gone); lv_obj_add_event_cb(scr, gone, LV_EVENT_DELETE, NULL); }
    w.scr = scr; w.on = ink; w.page = page; w.n = LV_MIN(n, CIRCLES); memcpy(w.c, c, w.n * sizeof *c); w.line = -1; w.shown = 0; w.a = 0; w.font = NULL; w.other = false;
}
static void words(void) {                                   /* the labels of a new line, unseen yet */
    for (int i = 0; i < WORDS_MAX; i++) if (w.word[i]) lv_obj_delete(w.word[i]);
    w.shown = 0; w.ink = 1; if (w.line < 0) return; if (!w.font || GD_IS_EVENT(w.line) || w.other) place(); w.other = GD_IS_EVENT(w.line); if (w.m < 0) return;
    const int first = GD_LINE[w.line].word, n = LV_MIN(GD_LINE[w.line].words, WORDS_MAX), gap = wide("a a", w.font) - 2 * wide("a", w.font); int x = 0;
    for (int i = 0; i < n; i++) {
        const int row = GD_WORD[first + i].line; if (!i || row != GD_WORD[first + i - 1].line) { x = 0; for (int k = i; k < n && GD_WORD[first + k].line == row; k++) x += wide(GD_WORD[first + k].text, w.font) + (k > i ? gap : 0); x = GLASS + w.dx - x / 2; }
        lv_obj_t *l = w.word[i] = lv_label_create(w.scr); lv_obj_add_event_cb(l, gone, LV_EVENT_DELETE, NULL); lv_label_set_text_static(l, GD_WORD[first + i].text); lv_obj_set_style_text_font(l, w.font, 0); lv_obj_set_style_text_color(l, w.on, 0);
        lv_obj_set_pos(l, x, GLASS + GD_LINE_Y0 + w.dy + row * w.gap - w.font->line_height / 2); lv_obj_add_flag(l, LV_OBJ_FLAG_HIDDEN); x += wide(GD_WORD[first + i].text, w.font) + gap;
    }
}
bool guide_lv_draw(void) {
    const guide_now *g = guide_is(); if (!w.scr) return false;
    if (g->line != w.line) { w.line = g->line; words(); }
    for (; w.shown < g->shown && w.shown < WORDS_MAX; w.shown++) if (w.word[w.shown]) lv_obj_remove_flag(w.word[w.shown], LV_OBJ_FLAG_HIDDEN);
    if (g->ink != w.ink && g->shown) { w.ink = g->ink; for (int i = 0; i < w.shown; i++) if (w.word[i]) lv_obj_set_style_text_opa(w.word[i], (lv_opa_t)lrintf(255 * w.ink), 0); }
    const int bw = 2 * (int)ceilf((GD_MOUTH_W0 + GD_MOUTH_W1 * 0.6f) * 1.1f * GD_EYE_PX + 2), bh = 2 * (int)ceilf(GD_MOUTH_H1 * 0.6f * 1.1f * GD_EYE_PX + 3), y = GLASS + GD_EYES_Y + (int)lrintf(GD_MOUTH_Y * GD_EYE_PX + g->nod) - bh / 2;
    if (g->mouth >= 0.05f && !w.mouth) { w.mouth = plain(w.scr, GLASS - bw / 2, y, bw, bh); lv_obj_add_event_cb(w.mouth, ring, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(w.mouth, gone, LV_EVENT_DELETE, NULL); w.a = -1; }
    else if (g->mouth < 0.05f && w.mouth) lv_obj_delete(w.mouth);
    if (w.mouth) { const float a = roundf(g->mouth * 24) + 100 * roundf(g->open * 40); if (a != w.a) { w.a = a; lv_obj_invalidate(w.mouth); } if (lv_obj_get_style_y(w.mouth, 0) != y) lv_obj_set_y(w.mouth, y); }   /* drawn again only when it is half a pixel different */
    return w.line >= 0 && w.m < 0;
}
