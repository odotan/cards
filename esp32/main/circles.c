/* circles.c: see circles.h. settle() is the preview's, line for line. */
#include <math.h>
#include <string.h>
#include "circles.h"
#include "esp_heap_caps.h"
#include "styles_defaults.h"
#define GAP STY_MAP_GAP
#define NEVER 1e9f
typedef struct { float r, d, m, x, y, vx, vy, at, ex, ey; float other[8][4]; int others; bool inside; } ball;
typedef struct { float x, y, r; } fixed;
static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float soft(float t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return t * t * (3 - 2 * t); }
static const float SIZES[3][2] = STY_MAP_SIZES;
void circles_edge(float mul, int size, float *r, float *d) { *r = SIZES[size][0] * mul; *d = fmaxf(STY_MAP_LEAST, SIZES[size][1] * mul); }
void circles_arc(const circle_way *w, float *x, float *y) { const float d = 1 + STY_ARC_R - STY_ARC_PEEK; *x = w->ux * d; *y = w->uy * d; }

static bool stands(const fixed *s, int ns, float x, float y, float r) { for (int i = 0; i < ns; i++) if (hypotf(x - s[i].x, y - s[i].y) < r + s[i].r + GAP * 2) return true; return false; }
static float enter(const fixed *s, int ns, float sd, float m, float r) {   /* left or right of the top, further round if the arc or an edge circle stands there */
    float a = STY_MAP_ENTER; const float q[3] = { m, (m + 1 + r) / 2, 1.04f + r };
    for (; a < 2.2f; a += 0.04f) { bool any = false; for (int k = 0; k < 3; k++) any |= stands(s, ns, sinf(sd * a) * q[k], -cosf(a) * q[k], r); if (!any) break; }
    return a;
}
static void from(float *o, float a, float r, float m) { const float far = 1 + r + 0.04f; o[0] = sinf(a) * far; o[1] = -cosf(a) * far; o[2] = sinf(a) * m; o[3] = -cosf(a) * m; }
static float bounce(float v) { return -v * (1 + (v < -0.8f ? STY_MAP_BOUNCE : 0)); }
static void hold(ball *o, float t) {                        /* on its way in it keeps to its line; one that peeks in stays that far out */
    const float into = (t - o->at) / 0.16f; if (o->d == 0 && into > 1) { o->inside = true; return; }
    const float L = hypotf(o->x, o->y), m = lerp(1 + o->r + 0.04f, o->m, soft(into)), ux = o->x / L, uy = o->y / L; o->x = ux * m; o->y = uy * m;
    const float v = o->vx * ux + o->vy * uy; o->vx -= v * ux; o->vy -= v * uy;
}
static int settle(circle_at *c, int n, const fixed *s, int ns, circle_fall *f) {
    if (!n) return 0;
    static ball b[CIRCLES_MAX]; ball *on[CIRCLES_MAX]; const float G = 4 / (STY_MAP_FALL_S * STY_MAP_FALL_S), H = 1.0f / STY_MAP_STEPS; float left = 0, right = 0;
    for (int i = 0; i < n; i++) {
        ball *o = &b[i]; memset(o, 0, sizeof *o); o->r = c[i].r; o->d = c[i].d; o->m = c[i].d > 0 ? 1 + c[i].r - c[i].d : 1 - c[i].r - GAP * 1.5f; const float m = c[i].d > 0 ? o->m : 1 - o->r;
        const float al = enter(s, ns, -1, m, o->r), ar = enter(s, ns, 1, m, o->r); float sd = left <= right ? -1 : 1; if ((sd < 0 ? al : ar) > 1.7f && (sd < 0 ? ar : al) < 1.7f) sd = -sd;
        if (sd < 0) left += o->r; else right += o->r; float w[4]; from(w, sd * (sd < 0 ? al : ar), o->r, m); o->x = w[0]; o->y = w[1]; o->ex = w[2]; o->ey = w[3];
        from(o->other[o->others++], sd < 0 ? ar : -al, o->r, m); static const float top[7] = { .45f, -.45f, .3f, -.3f, .15f, -.15f, 0 };
        for (int k = 0; k < 7; k++) if (!stands(s, ns, sinf(top[k]) * m, -cosf(top[k]) * m, o->r)) from(o->other[o->others++], top[k], o->r, m);
        o->at = i ? NEVER : 0;
    }
    const int most = (int)(STY_MAP_MOST * STY_MAP_STEPS) + 2, every = STY_MAP_STEPS / 60; int kept = 0; if (f) { f->n = n; f->every = every; f->xy = heap_caps_malloc((most / every + 2) * n * 2 * sizeof(float), MALLOC_CAP_SPIRAM); }
#define KEEP() if (f && f->xy) { for (int q = 0; q < n; q++) { f->xy[kept * n * 2 + q * 2] = b[q].x; f->xy[kept * n * 2 + q * 2 + 1] = b[q].y; } kept++; }
    KEEP(); int step = 0; float quiet = 0, last = 0;
    for (float t = 0; t < STY_MAP_MOST && quiet < 0.1f; t += H) {
        int no = 0; ball *next = NULL; for (int i = 0; i < n; i++) { if (t >= b[i].at) on[no++] = &b[i]; else if (!next) next = &b[i]; }
        const float gone = t - last; float was[CIRCLES_MAX][2]; for (int i = 0; i < n; i++) { was[i][0] = b[i].x; was[i][1] = b[i].y; }
        if (next) {
#define CLEAR(e) ({ bool ok = true; for (int q = 0; q < no; q++) ok &= hypotf(on[q]->x - (e)[0], on[q]->y - (e)[1]) > on[q]->r + next->r + GAP; ok; })
            float *w = &next->ex;
            if (gone > 0.55f && !CLEAR(w)) for (int k = 0; k < next->others; k++) if (CLEAR(next->other[k] + 2)) { next->x = next->other[k][0]; next->y = next->other[k][1]; next->ex = next->other[k][2]; next->ey = next->other[k][3]; if (f && f->xy) for (int q = 0; q < kept; q++) { f->xy[(q * n + (next - b)) * 2] = next->x; f->xy[(q * n + (next - b)) * 2 + 1] = next->y; } break; }   /* its side is taken: it comes in on the other, or nearer the top */
            if (gone >= STY_MAP_APART && CLEAR(w)) { next->at = last = t; on[no++] = next; }
        }
        const bool late = t > 1.3f;                         /* from here three times the pull and enough drag to come to rest without swinging */
        for (int i = 0; i < no; i++) { ball *o = on[i]; o->vy += G * H * (late ? 3 : 1); const float q = expf(-(late ? 12 : t - o->at > STY_MAP_CALM_AT ? STY_MAP_CALM_2 : STY_MAP_CALM_1) * H); o->vx *= q; o->vy *= q; o->x += o->vx * H; o->y += o->vy * H; }
        for (int it = 0; it < STY_MAP_ITER; it++) {
            for (int i = 0; i < no; i++) for (int j = i + 1; j < no; j++) {
                ball *a = on[i], *o = on[j]; const float dx = o->x - a->x, dy = o->y - a->y, m = a->r + o->r + GAP, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
                const float L = fmaxf(sqrtf(d2), 1e-6f), ov = m - L, ux = dx / L, uy = dy / L, wa = 1 / (a->r * a->r), wb = 1 / (o->r * o->r), W = wa + wb;
                a->x -= ux * ov * wa / W; a->y -= uy * ov * wa / W; o->x += ux * ov * wb / W; o->y += uy * ov * wb / W;
                const float v = (o->vx - a->vx) * ux + (o->vy - a->vy) * uy; if (v < 0) { const float q = bounce(v) / W; a->vx -= ux * q * wa; a->vy -= uy * q * wa; o->vx += ux * q * wb; o->vy += uy * q * wb; }
            }
            for (int i = 0; i < no; i++) {
                ball *o = on[i];
                for (int k = 0; k < ns; k++) { const float dx = o->x - s[k].x, dy = o->y - s[k].y, m = o->r + s[k].r + GAP, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
                    const float L = sqrtf(d2), ux = dx / L, uy = dy / L; o->x += ux * (m - L); o->y += uy * (m - L); const float v = o->vx * ux + o->vy * uy; if (v < 0) { const float q = bounce(v); o->vx += ux * q; o->vy += uy * q; } }
                if (o->inside) { const float m = 1 - o->r - GAP * 1.5f, d2 = o->x * o->x + o->y * o->y; if (d2 > m * m) { const float L = sqrtf(d2), ux = o->x / L, uy = o->y / L; o->x -= ux * (L - m); o->y -= uy * (L - m); const float v = o->vx * ux + o->vy * uy; if (v > 0) { const float q = bounce(-v); o->vx -= ux * q; o->vy -= uy * q; } } }
                hold(o, t);
            }
        }
        float top = 0; for (int i = 0; i < n; i++) top = fmaxf(top, hypotf(b[i].x - was[i][0], b[i].y - was[i][1]) / H);
        if (++step % every == 0) KEEP();
        quiet = no == n && top < 0.05f ? quiet + H : 0;
    }
    KEEP(); if (f) f->steps = kept;
    for (int i = 0; i < n; i++) { c[i].x = b[i].x; c[i].y = b[i].y; }
    return step;
}
void circles_settle(circle_at *c, int n, const circle_way *w, circle_fall *f) {
    fixed s[CIRCLES_MAX + 1]; int ns = 0; if (w && w->on) { circles_arc(w, &s[0].x, &s[0].y); s[ns++].r = STY_ARC_R; }
    circle_at t[CIRCLES_MAX]; int at[CIRCLES_MAX], k = 0;
    for (int i = 0; i < n; i++) if (c[i].d > 0) { t[k] = c[i]; at[k++] = i; }
    settle(t, k, s, ns, NULL); for (int i = 0; i < k; i++) { c[at[i]] = t[i]; s[ns++] = (fixed){ t[i].x, t[i].y, t[i].r }; }
    k = 0; for (int i = 0; i < n; i++) if (!(c[i].d > 0)) { t[k] = c[i]; at[k++] = i; }
    if (f) memset(f, 0, sizeof *f); settle(t, k, s, ns, f); for (int i = 0; i < k; i++) c[at[i]] = t[i];
}
