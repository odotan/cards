/* guide_lv.c: see guide_lv.h. */
#include "guide_lv.h"
#include "guide_data.h"
#include <math.h>
#include <string.h>
#define WORDS_MAX 24
#define CIRCLES 30
#define GLASS 180
#define EDGE 173.7f                                          /* the words stay inside this, from the middle */
static const lv_font_t *const FONT[] = { &lv_font_montserrat_22, &lv_font_montserrat_20, &lv_font_montserrat_18 };
static struct { lv_obj_t *scr, *word[WORDS_MAX], *mouth; int line, shown; float ink; lv_color_t on, page; guide_circle c[CIRCLES]; int n; const lv_font_t *font; int dy, dx, gap; float a, m; bool other, stays; guide_lips lips; float eye[3]; } w = { .line = -1 };

static const float *zone(bool face) { static const float Z[2][2][3] = { { { GD_HAND_WORDS }, { GD_HAND_FACE } }, { { GD_HAND_HOME_WORDS }, { GD_HAND_HOME_FACE } } }; return Z[w.stays][face]; }   /* where his hand keeps clear of his words, and of him */
#define LINE_Y0 (w.stays ? (int)GD_HOME_Y0 : GD_LINE_Y0)
#define LINE_Y1 (w.stays ? (int)GD_HOME_Y1 : GD_LINE_Y1)
static int wide(const char *s, const lv_font_t *f) { lv_point_t p; lv_text_get_size(&p, s, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return p.x; }
static float room_for(const int half2[2], float h, int dy, int gap, int dx) {   /* how clear both rows of a line are of the rim and of every circle, px. half2: how wide each is */
    float m = 99;
    for (int i = 0; i < 2; i++) {
        const float half = half2[i] / 2.0f, y = LINE_Y0 + dy + i * gap; m = fminf(m, EDGE - hypotf(half + abs(dx), fabsf(y) + h));
        for (int k = 0; k < w.n; k++) m = fminf(m, hypotf(fmaxf(0, fabsf(w.c[k].x - dx) - half), fmaxf(0, fabsf(w.c[k].y - y) - h)) - w.c[k].r);
    }
    return m;
}
/* One size and place for all he says on this screen, so that his words don't move from line to line: the biggest that stands 6 px clear in his usual place, with closer lines, higher or aside, or
   the one that stands clearest */
static void place(void) {
    static const int8_t HIGHER[] = GD_HIGHER, ASIDE[] = GD_ASIDE; uint8_t id[24]; const int n = guide_lines(id, sizeof id); float best = -999; int size[24][2];
    for (unsigned f = 0; f < sizeof FONT / sizeof *FONT && best < 6; f++) {
        const float h = FONT[f]->line_height * 0.38f; const int gaps[2] = { LINE_Y1 - LINE_Y0, (int)lrintf(FONT[f]->line_height * 0.88f * GD_CLOSE) }; for (int i = 0; i < n; i++) { guide_rows r; guide_say(id[i], &r); for (int k = 0; k < 2; k++) size[i][k] = wide(r.say[k], FONT[f]); }
        for (int g = 0; g < 2; g++) for (unsigned y = 0; y < sizeof HIGHER; y++) for (unsigned x = 0; x < sizeof ASIDE && best < 6; x++) {
            float m = 99; for (int i = 0; i < n && m > best; i++) m = fminf(m, room_for(size[i], h, HIGHER[y], gaps[g], ASIDE[x]));
            if (m > best + 0.5f) { best = m; w.font = FONT[f]; w.dy = HIGHER[y]; w.dx = ASIDE[x]; w.gap = gaps[g]; }
        }
    }
    w.m = best;
}
static void ring(lv_event_t *e) {                           /* his mouth: a small smile, open with every syllable; ui.c draws it, as every mouth of his. lips() in js/circle-guide.js */
    const guide_now *g = guide_is(); const float a = fminf(1.1f, g->mouth), o = fmaxf(0, g->open); lv_area_t b; lv_obj_get_coords(lv_event_get_target(e), &b);
    w.lips(e, w.eye[0], w.eye[1] + GD_MOUTH_Y * w.eye[2] + roundf(g->nod), w.eye[2], (GD_MOUTH_W0 + GD_MOUTH_W1 * o) * a, GD_MOUTH_CURVE * a, GD_MOUTH_OPEN * o * a);
}
static void gone(lv_event_t *e) {                           /* a word, his mouth, or the whole screen was deleted */
    const lv_obj_t *o = lv_event_get_target(e); if (o == w.mouth) w.mouth = NULL; for (int i = 0; i < WORDS_MAX; i++) if (o == w.word[i]) w.word[i] = NULL;
    if (o == w.scr) { w.scr = NULL; w.line = -1; w.shown = 0; }
}
static lv_obj_t *plain(lv_obj_t *in, int x, int y, int wd, int ht) { lv_obj_t *o = lv_obj_create(in); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(o, x, y); lv_obj_set_size(o, wd, ht); return o; }
static void clear(void) { for (int i = 0; i < WORDS_MAX; i++) if (w.word[i]) lv_obj_delete(w.word[i]); if (w.mouth) lv_obj_delete(w.mouth); }
void guide_lv_open(lv_obj_t *scr, lv_color_t ink, lv_color_t page, const guide_circle *c, int n, guide_lips lips, bool stays, const float eye[3]) {
    clear(); w.lips = lips; w.stays = stays; memcpy(w.eye, eye, sizeof w.eye); if (w.scr != scr) { if (w.scr) lv_obj_remove_event_cb(w.scr, gone); lv_obj_add_event_cb(scr, gone, LV_EVENT_DELETE, NULL); }
    w.scr = scr; w.on = ink; w.page = page; w.n = LV_MIN(n, CIRCLES); memcpy(w.c, c, w.n * sizeof *c); w.line = -1; w.shown = 0; w.a = 0; w.font = NULL; w.other = false;
}
static void words(void) {                                   /* the labels of a new line, unseen yet */
    for (int i = 0; i < WORDS_MAX; i++) if (w.word[i]) lv_obj_delete(w.word[i]);
    w.shown = 0; w.ink = 1; if (w.line < 0) return; if (!w.font || GD_IS_EVENT(w.line) || w.other) place(); w.other = GD_IS_EVENT(w.line); if (w.m < 0) return;
    const guide_word *said; const int n = LV_MIN(guide_said(&said), WORDS_MAX), gap = wide("a a", w.font) - 2 * wide("a", w.font); int x = 0, back = 0;
    for (int i = 0; i < n; i++) {
        const int row = said[i].line; if (!i || row != said[i - 1].line) { x = 0; for (int k = i; k < n && said[k].line == row; k++) x += wide(said[k].text, w.font) + (k > i ? gap : 0); x = GLASS + w.dx - x / 2;
            back = 0; for (int k = i; k < n && said[k].line == row; k++) for (const char *t = said[k].text; *t; t++) if ((uint8_t)*t >= 0xD6 && (uint8_t)*t <= 0xDB) back = 2 * (GLASS + w.dx); }   /* from right to left: the same row, seen in a mirror */
        lv_obj_t *l = w.word[i] = lv_label_create(w.scr); lv_obj_add_event_cb(l, gone, LV_EVENT_DELETE, NULL); lv_label_set_text(l, said[i].text); lv_obj_set_style_text_font(l, w.font, 0); lv_obj_set_style_text_color(l, w.on, 0);
        lv_obj_set_pos(l, back ? back - x - wide(said[i].text, w.font) : x, GLASS + LINE_Y0 + w.dy + row * w.gap - w.font->line_height / 2); lv_obj_add_flag(l, LV_OBJ_FLAG_HIDDEN); x += wide(said[i].text, w.font) + gap;
    }
}
bool guide_lv_draw(void) {
    const guide_now *g = guide_is(); if (!w.scr) return false;
    if (g->line != w.line) { w.line = g->line; words(); }
    for (; w.shown < g->shown && w.shown < WORDS_MAX; w.shown++) if (w.word[w.shown]) lv_obj_remove_flag(w.word[w.shown], LV_OBJ_FLAG_HIDDEN);
    if (g->ink != w.ink && g->shown) { w.ink = g->ink; for (int i = 0; i < w.shown; i++) if (w.word[i]) lv_obj_set_style_text_opa(w.word[i], (lv_opa_t)lrintf(255 * w.ink), 0); }
    const float E = w.eye[2]; const int bw = 2 * (int)ceilf((GD_MOUTH_W0 + GD_MOUTH_W1 * 0.6f) * 1.1f * E + 2), bh = 2 * (int)ceilf((GD_MOUTH_OPEN * 0.6f + GD_MOUTH_CURVE * 0.31f) * 1.1f * E + 3), y = (int)lrintf(w.eye[1] + GD_MOUTH_Y * E + g->nod) - bh / 2;
    if (w.lips && g->mouth >= 0.05f && !w.mouth) { w.mouth = plain(w.scr, (int)lrintf(w.eye[0]) - bw / 2, y, bw, bh); lv_obj_add_event_cb(w.mouth, ring, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(w.mouth, gone, LV_EVENT_DELETE, NULL); w.a = -1; }
    else if (g->mouth < 0.05f && w.mouth) lv_obj_delete(w.mouth);
    if (w.mouth) { const float a = roundf(g->mouth * 24) + 100 * roundf(g->open * 40); if (a != w.a) { w.a = a; lv_obj_invalidate(w.mouth); } if (lv_obj_get_style_y(w.mouth, 0) != y) lv_obj_set_y(w.mouth, y); }   /* drawn again only when it is half a pixel different */
    return w.line >= 0 && w.m < 0;
}
/* ---------------- his hands: the right one points at what is on the left as you see him, the left one at what is on the right, from beside his face and back again, with a tap as he says here. aim(), handStep() and hand() in js/circle-guide.js ---------------- */
typedef struct { float x, v, to; } hand_spring;
static struct { lv_obj_t *o; const guide_hand *by; hand_spring x, y, r, k; float ox, oy, U, drawn[4]; int side, line; bool home, more; struct { float at[3], out[2], U; int side; } next; } hd = { .line = -1, .side = 1 };
static float gap_to(float X, float Y, const float z[3]) { return hypotf(fmaxf(0, fabsf(X) - z[0]), fmaxf(0, fmaxf(z[1] - Y, Y - z[2]))); }
static void comes_from(int side, float me[2]) { static const float ME[2][2] = { { GD_HAND_ME }, { GD_HAND_HOME_ME } }; me[0] = ME[w.stays][0] * side; me[1] = ME[w.stays][1]; }
static float bent(float a, float b) { return fabsf(atan2f(sinf(a - b), cosf(a - b))); }
static bool aim(const guide_circle *c, float at[3], float out[2], int *side, float *size) {   /* on his side of the circle, no further round it than a wrist turns, wherever the hand is clearest of the words, of him and of the other circles; the other hand only where that leaves no room */
    static const float SIZE[GD_HAND_SIZES] = GD_HAND_SIZE, BODY[3][3] = { { -.17f, -.7f, .16f }, { 0, .15f, .52f }, { .02f, .75f, .34f } }, MOUTH[3] = { GD_HAND_HOME_MOUTH }; float best = -1e9f, best_free = -1e9f; static const float TURNS[2] = { GD_HAND_TURNS };
    const int own = fabsf(c->x) < GD_HAND_MIDDLE ? hd.side : c->x < 0 ? -1 : 1;
    for (int o = 0; o < 2 && best_free < GD_HAND_LEAST; o++) { const int s = o ? -own : own; float me[2]; comes_from(s, me); const float way = atan2f(c->y - me[1], c->x - me[0]); for (int low = w.stays; low >= 0 && best_free < GD_HAND_OVER; low--) for (int z = 0; z < GD_HAND_SIZES && best_free < 2; z++) for (int i = -GD_HAND_ROUND; i <= GD_HAND_ROUND; i++) {
        const float far = c->r + GD_HAND_OFF, U = SIZE[z], a = way + 3.14159265f + i * 3.14159265f / 18, nx = cosf(a), ny = sinf(a), r = atan2f(-nx, ny), co = cosf(r), si = sinf(r), tu = -.17f * s, tv = -1.26f, mx = c->x + nx * far - (tu * co - tv * si) * U, my = c->y + ny * far - (tu * si + tv * co) * U;
        const float ax = mx - GD_HAND_WRIST * si * U - me[0], ay = my + GD_HAND_WRIST * co * U - me[1], turn = hypotf(ax, ay) < U * 1.5f ? 0 : bent(atan2f(-ny, -nx), atan2f(ay, ax)); if (turn > TURNS[o]) continue;
        float room = 9; for (int b = 0; b < 3; b++) {
            const float u = BODY[b][0] * s, v = BODY[b][1], X = (u * co - v * si) * U + mx, Y = (u * si + v * co) * U + my, W = BODY[b][2] * U; room = fminf(room, fminf(176 - hypotf(X, Y), fminf(gap_to(X, Y, zone(false)), gap_to(X, Y, zone(true)))) - W); if (w.stays) room = fminf(room, gap_to(X, Y, MOUTH) - W); if (low) room = fminf(room, Y - GD_HAND_UNDER + 9);
            for (int k = 0; k < w.n; k++) if (hypotf(w.c[k].x - c->x, w.c[k].y - c->y) >= w.c[k].r) room = fminf(room, hypotf(X - w.c[k].x, Y - w.c[k].y) - w.c[k].r - W);
        }
        const float score = fminf(room, 4) * 10 - turn * 6 - abs(i) / 3.0f + U; if (score <= best + 1e-4f) continue; best = score; best_free = room; at[0] = mx; at[1] = my; at[2] = r; out[0] = nx; out[1] = ny; *side = s; *size = U;
    } }
    #ifdef HAND_AIMED
    HAND_AIMED(c, best_free, at, *size);
    #endif
    return best_free >= GD_HAND_LEAST;
}
static void hand_go(hand_spring *s, const float how[2], float d) { s->v += ((s->to - s->x) * how[0] * how[0] - 2 * how[1] * how[0] * s->v) * d; s->x += s->v * d; if (fabsf(s->v) < .004f && fabsf(s->to - s->x) < .0008f) { s->x = s->to; s->v = 0; } }
static float hand_tap(uint32_t t, uint32_t at) { return t > at && t < at + GD_HAND_TAP_MS ? sinf(3.14159265f * (t - at) / GD_HAND_TAP_MS) : 0; }
static void hand_draw(lv_event_t *e) { hd.by->draw(e, GLASS + hd.drawn[0], GLASS + hd.drawn[1], hd.r.x, hd.side, hd.U * hd.k.x); }
static void hand_gone(lv_event_t *e) { if (lv_event_get_target(e) == hd.o) hd.o = NULL; }
static void hand_out(void) {                                 /* to where next says */
    const float *const at = hd.next.at; if (hd.k.x < .05f) { float me[2]; comes_from(hd.next.side, me); hd.x = (hand_spring){ me[0] }; hd.y = (hand_spring){ me[1] }; hd.r = (hand_spring){ at[2] }; hd.k = (hand_spring){ 0 }; }
    hd.r.to = hd.r.x + atan2f(sinf(at[2] - hd.r.x), cosf(at[2] - hd.r.x)); hd.x.to = at[0]; hd.y.to = at[1]; hd.k.to = 1; hd.ox = hd.next.out[0]; hd.oy = hd.next.out[1]; hd.side = hd.next.side; hd.U = hd.next.U; hd.home = hd.more = false;
}
static void hand_home(void) { float me[2]; comes_from(hd.side, me); hd.x.to = me[0]; hd.y.to = me[1]; hd.home = true; }
void guide_lv_hand(uint32_t ms, const guide_hand *by) {
    if (!by || !w.scr) { hd.line = -1; hd.home = hd.more = false; hd.k = (hand_spring){ 0 }; if (hd.o) lv_obj_delete(hd.o); return; }
    const guide_now *g = guide_is(); const bool on = g->phase >= GUIDE_IN && g->phase <= GUIDE_BETWEEN; hd.by = by;
    if (on && g->line >= 0 && GD_LINE[g->line].circle >= 0 && g->line != hd.line) {
        guide_circle c; typeof(hd.next) q = { .side = 1 }; hd.line = g->line; hd.more = false;
        if (!by->spot(GD_LINE[g->line].circle, &c) || !aim(&c, q.at, q.out, &q.side, &q.U)) hand_home();
        else if (hd.k.x < .05f || (q.side == hd.side && !hd.home)) { hd.next = q; hand_out(); }
        else { hand_home(); hd.next = q; hd.more = true; }  /* one goes home before the other comes */
    } else if (!on && hd.line >= 0) { hd.line = -1; hd.more = false; hand_home(); }
    if (hd.home) { if (hypotf(hd.x.x - hd.x.to, hd.y.x - hd.y.to) < GD_HAND_NEAR) hd.k.to = 0; if (hd.more && hd.k.x < .05f) { hd.k = (hand_spring){ 0 }; hand_out(); } }
    if (hd.k.to == 0 && hd.k.x < .03f) { if (hd.o) lv_obj_delete(hd.o); hd.k = (hand_spring){ 0 }; return; }
    static const float MOVE[2] = { GD_HAND_MOVE }, GROW[2] = { GD_HAND_GROW }; const int n = LV_MAX(1, (int)(ms * 120 + 999) / 1000); for (int i = 0; i < n; i++) { const float d = ms / 1000.0f / n; hand_go(&hd.x, MOVE, d); hand_go(&hd.y, MOVE, d); hand_go(&hd.r, MOVE, d); hand_go(&hd.k, GROW, d); }
    const guide_word *said; const int words = guide_said(&said); const float push = hd.line < 0 || hd.home ? 0 : (g->phase == GUIDE_TALK ? hand_tap(g->t, said[words > 1].at) : g->phase == GUIDE_STAND ? hand_tap(g->t, GD_HAND_AGAIN_MS) : 0) * (GD_HAND_OFF + GD_HAND_IN);
    const float now[4] = { hd.x.x - hd.ox * push, hd.y.x - hd.oy * push, hd.r.x, hd.k.x }; if (hd.k.x < .03f) return;
    if (hd.o && fabsf(now[0] - hd.drawn[0]) < .3f && fabsf(now[1] - hd.drawn[1]) < .3f && fabsf(now[2] - hd.drawn[2]) < .01f && fabsf(now[3] - hd.drawn[3]) < .01f) return;   /* drawn again only when it is seen to have moved */
    memcpy(hd.drawn, now, sizeof now); const int R = (int)ceilf(1.35f * hd.U * fmaxf(hd.k.x, .1f)) + 2;
    if (!hd.o) { hd.o = plain(w.scr, 0, 0, 1, 1); lv_obj_add_event_cb(hd.o, hand_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(hd.o, hand_gone, LV_EVENT_DELETE, NULL); }
    lv_obj_set_pos(hd.o, (int)floorf(GLASS + now[0]) - R, (int)floorf(GLASS + now[1]) - R); lv_obj_set_size(hd.o, 2 * R + 1, 2 * R + 1); lv_obj_invalidate(hd.o);
}
