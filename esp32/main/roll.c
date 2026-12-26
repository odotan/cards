/* roll.c: see roll.h */
#include <math.h>
#include <string.h>
#include "roll.h"
#include "styles_defaults.h"
#define R_ 180.0f
static float clampf(float a, float v, float b) { return v < a ? a : v > b ? b : v; }

/* ---------- how it moves: v' = -(a + b v) ---------- */
static void slowing(float *a, float *b) { *b = STY_PAD_DRY / STY_PAD_SECONDS; *a = STY_PAD_HARD * *b / (expf(STY_PAD_DRY) - 1); }
static float goes(float v) { float a, b; slowing(&a, &b); v = fabsf(v); return v / b - a / b * logf(1 + v * b / a) / b; }   /* how far, before it stands still */
void roll_make(roll_t *r, float lo, float hi, float each) { *r = (roll_t){ .lo = lo, .hi = hi, .each = each, .rate = 1 }; }
static float past(const roll_t *r) { return r->at < r->lo ? r->at - r->lo : r->at > r->hi ? r->at - r->hi : 0; }
bool roll_turning(const roll_t *r) { return r->held || fabsf(r->v) > 1e-4f || r->eases || past(r) != 0; }
void roll_let_go(roll_t *r, float v) {
    r->held = false; r->v = clampf(-STY_PAD_FASTEST, v, STY_PAD_FASTEST); r->rate = 1; r->eases = false; if (!r->each) return;
    /* it slows a touch sooner or later than it would, so that it stops right on one: no step to be seen */
    const float sign = r->v < 0 ? -1 : r->v > 0 ? 1 : 0, far = goes(r->v) * sign, to = clampf(r->lo, roundf((r->at + far) / r->each) * r->each, r->hi), way = to - r->at;
    if (fabsf(far) > STY_PAD_LAND * r->each && way * far > 0) r->rate = far / way;
    else { r->to = clampf(r->lo, roundf((r->at + sign * fminf(fabsf(far), r->each * .5f)) / r->each) * r->each, r->hi); r->v = 0; r->eases = r->to != r->at; }
}
static void pull(roll_t *r, float by) { const float o = past(r); r->at += o * by > 0 ? by / 3 : by; }
void roll_step(roll_t *r, float dt) {
    if (r->held) { if (r->brake != 0) { r->at += r->brake * dt; r->brake *= expf(-STY_PAD_BRAKE * dt); if (fabsf(r->brake) < .02f) r->brake = 0; } return; }
    const float o = past(r);
    if (o != 0) {                                           /* at an end it gives a little and comes back */
        const float w = STY_PAD_SPRING; const int n = (int)fmaxf(1, ceilf(dt / .004f)); const float h = dt / n; r->eases = false; r->v = clampf(-6, r->v, 6);
        for (int i = 0; i < n; i++) { r->v += (-w * w * past(r) - 2 * w * r->v) * h; r->at += r->v * h; const float q = past(r); if (q == 0 || (fabsf(q) < 5e-4f && fabsf(r->v) < .01f)) { r->v = 0; r->at = o < 0 ? r->lo : r->hi; break; } }
        return;
    }
    if (r->eases) { const float d = r->to - r->at; if (fabsf(d) < 5e-4f) { r->at = r->to; r->eases = false; } else r->at += d * (1 - expf(-STY_PAD_EASE * dt)); return; }
    if (r->v == 0) return;
    float a, b; slowing(&a, &b); a *= r->rate; b *= r->rate; const float s = r->v < 0 ? -1 : 1, v = fabsf(r->v), left = logf(1 + v * b / a) / b, t = fminf(dt, left), e = expf(-b * t);
    r->at += s * ((v + a / b) * (1 - e) / b - a / b * t); r->v = t >= left ? 0 : s * ((v + a / b) * e - a / b); if (r->v == 0 && r->each) r->at = roundf(r->at / r->each) * r->each;
}

bool roll_end(const roll_t *r, int s) { const float v = r->eases ? r->to : r->at; return s < 0 ? v <= r->lo + .004f : v >= r->hi - .004f; }
void roll_go(roll_t *r, int s, float page) {
    const float from = r->eases ? r->to : r->at; r->v = 0; r->held = false; if (roll_end(r, s)) { r->at += s * STY_PAD_NUDGE; r->eases = false; return; }
    r->to = r->each ? clampf(r->lo, roundf((from + s * r->each) / r->each) * r->each, r->hi) : clampf(r->lo, from + s * page, r->hi); r->eases = true;
}

/* ---------- the finger: told apart once, as soon as it has moved, and it stays that ---------- */
static void seen(roll_finger *g, float x, float y, uint32_t ms) {
    if (g->hn == 8) { memmove(g->h, g->h + 1, 7 * sizeof g->h[0]); memmove(g->ht, g->ht + 1, 7 * sizeof g->ht[0]); g->hn--; }
    g->h[g->hn][0] = x; g->h[g->hn][1] = y; g->ht[g->hn++] = ms;
    while (g->hn > 2 && ms - g->ht[0] > 90) { memmove(g->h, g->h + 1, (g->hn - 1) * sizeof g->h[0]); memmove(g->ht, g->ht + 1, (g->hn - 1) * sizeof g->ht[0]); g->hn--; }
}
void roll_touch(roll_finger *g, roll_t *const ax[2], float x, float y, uint32_t ms) {
    *g = (roll_finger){ .x0 = x, .y0 = y }; seen(g, x, y, ms);
    for (int i = 0; i < 2; i++) { roll_t *r = ax[i]; if (!r) continue; if (fabsf(r->v) > .3f) g->ran = true; r->before = r->v; r->when = ms; r->held = true; r->brake = r->v; r->v = 0; r->eases = false; }
}
int roll_move(roll_finger *g, roll_t *const ax[2], float x, float y, uint32_t ms) {
    seen(g, x, y, ms); const float dx = x - g->x0, dy = y - g->y0, d = hypotf(dx, dy);
    if (g->how == ROLL_WAITS && d > STY_PAD_START) {
        const bool wide = fabsf(dx) >= fabsf(dy); g->how = !ax[1] && -dy > STY_PAD_UP_BY * fabsf(dx) ? ROLL_UP : wide && ax[0] ? ROLL_X : !wide && ax[1] ? ROLL_Y : ROLL_NONE;
        g->last = g->how == ROLL_Y ? g->y0 + dy * STY_PAD_START / d : g->x0 + dx * STY_PAD_START / d;   /* only the way it took to be told apart is lost */
        for (int i = 0; i < 2; i++) if (ax[i] && ax[i]->held && g->how != ROLL_X + i) { ax[i]->brake = 0; roll_let_go(ax[i], 0); }
    }
    if (g->how == ROLL_X || g->how == ROLL_Y) { const float p = g->how == ROLL_X ? x : y; roll_t *r = ax[g->how - ROLL_X]; if (r) pull(r, g->last - p); g->last = p; }
    return g->how;
}
bool roll_leave(roll_finger *g, roll_t *const ax[2], uint32_t ms) {
    const int l = g->hn - 1;
    for (int i = 0; i < 2; i++) {
        roll_t *r = ax[i]; if (!r || !r->held) continue; float v = 0;
        if (g->how == ROLL_X + i) { v = ms - g->ht[l] > 80 ? 0 : -(g->h[l][i] - g->h[0][i]) / fmaxf(.016f, (g->ht[l] - g->ht[0]) / 1000.0f); if (v * r->before > 0 && ms - r->when < STY_PAD_CATCH_S * 1000) v += STY_PAD_ADDS * r->before; }   /* a flick the same way, soon enough: it adds up */
        roll_let_go(r, fabsf(v) < .15f ? 0 : v);
    }
    return g->how == ROLL_WAITS && !g->ran;
}
bool pad_arrow(float x, float y, int *axis, int *way) {
    const float u = (y - STY_PAD_TOP) / (1 - STY_PAD_TOP); if (fabsf(x) > STY_PAD_SIDE) { *axis = 0; *way = x < 0 ? -1 : 1; return true; }
    if (u >= STY_PAD_UP && u <= STY_PAD_DOWN) return false; *axis = 1; *way = u < STY_PAD_UP ? -1 : 1; return true;
}

/* ---------- its arrows: the arc's own shape drawn smaller inside it; left and right its corners, up and down shallow lines with their points on it ---------- */
typedef struct { float p[9][2]; int n; float x0, y0, x1, y1; } line_t;
static void put(line_t *l, float x, float y) {              /* in pixels */
    x = R_ + x * R_; y = R_ + y * R_; if (!l->n) { l->x0 = l->x1 = x; l->y0 = l->y1 = y; } l->x0 = fminf(l->x0, x); l->x1 = fmaxf(l->x1, x); l->y0 = fminf(l->y0, y); l->y1 = fmaxf(l->y1, y); l->p[l->n][0] = x; l->p[l->n++][1] = y;
}
static float way_to(const line_t *l, float x, float y) {    /* how far that is from the line, squared */
    float m = 1e9f; for (int i = 0; i + 1 < l->n; i++) { const float ax = l->p[i][0], ay = l->p[i][1], bx = l->p[i + 1][0] - ax, by = l->p[i + 1][1] - ay, t = clampf(0, ((x - ax) * bx + (y - ay) * by) / (bx * bx + by * by), 1), dx = x - ax - t * bx, dy = y - ay - t * by; m = fminf(m, dx * dx + dy * dy); }
    return m;
}
void pad_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, uint32_t rgb, float top, const float opa[4]) {
    const float b = STY_ARC_R - STY_PAD_INSET, a = 1 - STY_PAD_INSET, c = top + STY_ARC_R, y0 = (a * a - b * b + c * c) / (2 * c); if (a * a <= y0 * y0) return;
    const float X = sqrtf(a * a - y0 * y0), in = X - STY_PAD_CORNER, back = STY_PAD_HALF * tanf(STY_PAD_DEG * .0174533f), half = STY_PAD_LINE * R_ / 2; if (y2 < (c - b + 1) * R_ - 4) return;
    #define UP(x) (c - sqrtf(b * b - (x) * (x)))
    #define LOW(x) sqrtf(a * a - (x) * (x))
    const int r1 = rgb >> 19 & 31, g1 = rgb >> 10 & 63, b1 = rgb >> 3 & 31;
    for (int k = 0; k < 4; k++) {
        if (opa[k] <= 0) continue; line_t l = { .n = 0 };
        if (k < 2) { const float s = k ? 1 : -1; for (int i = 0; i <= 4; i++) { const float x = in + STY_PAD_CORNER * i / 4; put(&l, s * x, UP(x)); } for (int i = 3; i >= 0; i--) { const float x = in + STY_PAD_CORNER * i / 4; put(&l, s * x, LOW(x)); } }
        else { const float s = k == 3 ? -1 : 1, y = k == 3 ? a : c - b; put(&l, -STY_PAD_HALF, y + s * back); put(&l, 0, y); put(&l, STY_PAD_HALF, y + s * back); }
        const int fx = (int)fmaxf(x1, floorf(l.x0 - half - 1)), tx = (int)fminf(x2, ceilf(l.x1 + half + 1)), fy = (int)fmaxf(y1, floorf(l.y0 - half - 1)), ty = (int)fminf(y2, ceilf(l.y1 + half + 1)); const float far = (half + .5f) * (half + .5f);
        for (int y = fy; y <= ty; y++) { uint16_t *p = px + (y - y1) * stride - x1;
            for (int x = fx; x <= tx; x++) {
                const float d = way_to(&l, x + .5f, y + .5f); if (d >= far) continue; const int q = (int)(256 * clampf(0, half + .5f - sqrtf(d), 1) * clampf(0, opa[k], 1)); const uint32_t w = p[x]; const int r = w >> 11, g = w >> 5 & 63, v = w & 31;
                p[x] = (uint16_t)((r + ((r1 - r) * q >> 8)) << 11 | (g + ((g1 - g) * q >> 8)) << 5 | (v + ((b1 - v) * q >> 8)));
            }
        }
    }
    #undef UP
    #undef LOW
}
