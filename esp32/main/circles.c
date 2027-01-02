/* circles.c: see circles.h. settle() is the preview's, line for line. */
#include <math.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "circles.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "esp_attr.h"
#include "edge.h"
#include "settings_defaults.h"
#ifdef ESP_PLATFORM
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
static SemaphoreHandle_t one;                               /* one at a time works them out: the screen, or the task that does it ahead */
#define TAKE() do { if (!one) one = xSemaphoreCreateMutex(); xSemaphoreTake(one, portMAX_DELAY); } while (0)
#define GIVE() xSemaphoreGive(one)
#else
#define TAKE()
#define GIVE()
#endif
static float GAP = STY_MAP_GAP;                             /* between two circles: more for the ones at the edge where the Simulator says so */
static circles_set look = CIRCLES_SET;
float circles_gap(void) { return look.gap == SET_DEF_GAP ? STY_MAP_GAP : STY_PULL_GAP * look.gap / 100; }
float circles_drawn(float apart) { const float far = look.reach / 100.0f; return !look.attract || apart >= far ? 0 : STY_PULL_MOST * look.attract / 100 * (1 - (apart > 0 ? apart : 0) / far); }
/* The small chip has no part for numbers with a point, so there each step is worked out a little coarser, and the way they fell isn't kept: what
   isn't ready() below is there at once. */
#define STEPS (ROOMY ? STY_MAP_STEPS : STY_MAP_STEPS / 2)
#define ITER (ROOMY ? STY_MAP_ITER : STY_MAP_ITER / 2)
#define NEVER 1e9f
typedef struct { float r, d, m, x, y, vx, vy, at, ex, ey; float other[8][4]; int others; bool inside; } ball;
typedef struct { float x, y, r; } fixed;
static inline float len(float x, float y) { return sqrtf(x * x + y * y); }   /* the C library's hypotf is ten times slower on the puck */
static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float soft(float t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return t * t * (3 - 2 * t); }
static const float SIZE[2] = STY_EDGES_SIZE, DEEP[2] = STY_EDGES_DEEP;
static void edge(circle_at *c, float size, float deep) { c->r = lerp(SIZE[0], SIZE[1], size) * c->edge; c->d = fmaxf(STY_MAP_LEAST, lerp(DEEP[0], DEEP[1], deep) * c->edge); }

float circles_floor(float x, float y, float r, float gap, float up, float *ux, float *uy) {
    const float far = len(x, y), at = STY_BAR_R + (1 - up) * STY_BAR_SINKS; if (up <= 0 || y <= 0 || far + r + gap < at - STY_BAR_LINE / 2) return -1;
    static float s0, c0; if (!c0) { s0 = sinf(STY_BAR_HALF); c0 = cosf(STY_BAR_HALF); } const float sn = at * s0, cs = at * c0;
    const bool over = fabsf(x) * cs <= y * sn; const float dx = x - (over ? x / far * at : x < 0 ? -sn : sn), dy = y - (over ? y / far * at : cs), d = fmaxf(len(dx, dy), 1e-6f); *ux = dx / d; *uy = dy / d; return r + STY_BAR_LINE / 2 + gap - d;
}
float circles_rest(float x, float r, bool bar) {
    const float D = edge_most(r, 1); float y = sqrtf(fmaxf(0, D * D - x * x)), ux, uy, in; for (int i = 0; bar && look.floor && i < 40 && (in = circles_floor(x, y, r, GAP, 1, &ux, &uy)) > .0005f; i++) y -= in / fmaxf(-uy, .4f); return y;
}
static bool stands(const fixed *s, int ns, float x, float y, float r) { for (int i = 0; i < ns; i++) if (len(x - s[i].x, y - s[i].y) < r + s[i].r + GAP * 2) return true; return false; }
static float enter(const fixed *s, int ns, float sd, float m, float r) {   /* left or right of the top, further round if the arc or an edge circle stands there */
    float a = STY_MAP_ENTER; const float q[3] = { m, (m + 1 + r) / 2, 1.04f + r };
    for (; a < 2.2f; a += 0.04f) { bool any = false; for (int k = 0; k < 3; k++) any |= stands(s, ns, sinf(sd * a) * q[k], -cosf(a) * q[k], r); if (!any) break; }
    return a;
}
static void from(float *o, float a, float r, float m) { const float far = 1 + r + 0.04f; o[0] = sinf(a) * far; o[1] = -cosf(a) * far; o[2] = sinf(a) * m; o[3] = -cosf(a) * m; }
static float bounce(float v) { return -v * (1 + (v < -0.8f ? STY_MAP_BOUNCE : 0)); }
static void hold(ball *o, float t) {                        /* on its way in it keeps to its line; one that peeks in stays that far out */
    const float into = (t - o->at) / 0.16f; if (o->d == 0 && into > 1) { o->inside = true; return; }
    const float L = len(o->x, o->y), m = lerp(1 + o->r + 0.04f, o->m, soft(into)), ux = o->x / L, uy = o->y / L; o->x = ux * m; o->y = uy * m;
    const float v = o->vx * ux + o->vy * uy; o->vx -= v * ux; o->vy -= v * uy;
}
static int settle(circle_at *c, int n, const fixed *s, int ns, bool bar, const float *in, circle_fall *f) {   /* in: NULL, or where each comes in */
    if (!n) return 0;
    static EXT_RAM_BSS_ATTR ball b[CIRCLES_MAX]; ball *on[CIRCLES_MAX]; const float G = 4 / (STY_MAP_FALL_S * STY_MAP_FALL_S), H = 1.0f / STEPS; float left = 0, right = 0;
    for (int i = 0; i < n; i++) {
        ball *o = &b[i]; memset(o, 0, sizeof *o); o->r = c[i].r; o->d = c[i].d; o->m = c[i].d > 0 ? 1 + c[i].r - c[i].d : edge_most(c[i].r, 1); const float m = c[i].d > 0 ? o->m : 1 - o->r;
        const float al = enter(s, ns, -1, m, o->r), ar = enter(s, ns, 1, m, o->r); float sd = left <= right ? -1 : 1; if ((sd < 0 ? al : ar) > 1.7f && (sd < 0 ? ar : al) < 1.7f) sd = -sd;
        if (sd < 0) left += o->r; else right += o->r; float w[4]; from(w, in ? in[i] : sd * (sd < 0 ? al : ar), o->r, m); o->x = w[0]; o->y = w[1]; o->ex = w[2]; o->ey = w[3];
        from(o->other[o->others++], sd < 0 ? ar : -al, o->r, m); static const float top[7] = { .45f, -.45f, .3f, -.3f, .15f, -.15f, 0 };
        for (int k = 0; k < 7; k++) if (!stands(s, ns, sinf(top[k]) * m, -cosf(top[k]) * m, o->r)) from(o->other[o->others++], top[k], o->r, m);
        o->at = i ? NEVER : 0;
    }
    const float until = STY_MAP_MOST + 0.25f * (n > 16 ? n - 16 : 0);   /* many coins need longer until all are in */
    const int most = (int)(until * STEPS) + 2, every = STEPS / 60; int kept = 0; if (f) { f->n = n; f->every = every; if (ROOMY) f->xy = heap_caps_malloc((most / every + 2) * n * 2 * sizeof(float), OUTSIDE_MEM); }
#define KEEP() if (f && f->xy) { for (int q = 0; q < n; q++) { f->xy[kept * n * 2 + q * 2] = b[q].x; f->xy[kept * n * 2 + q * 2 + 1] = b[q].y; } kept++; }
    KEEP(); int step = 0; float quiet = 0, last = 0; const float calm[3] = { expf(-STY_MAP_CALM_1 * H), expf(-STY_MAP_CALM_2 * H), expf(-12 * H) };
    for (float t = 0; t < until && quiet < 0.1f; t += H) {
        int no = 0; ball *next = NULL; for (int i = 0; i < n; i++) { if (t >= b[i].at) on[no++] = &b[i]; else if (!next) next = &b[i]; }
        const float gone = t - last; float was[CIRCLES_MAX][2]; for (int i = 0; i < n; i++) { was[i][0] = b[i].x; was[i][1] = b[i].y; }
        if (next) {
#define CLEAR(e) ({ bool ok = true; for (int q = 0; q < no; q++) ok &= len(on[q]->x - (e)[0], on[q]->y - (e)[1]) > on[q]->r + next->r + GAP; ok; })
            float *w = &next->ex;
            if (gone > 0.55f && !CLEAR(w)) for (int k = 0; k < next->others; k++) if (CLEAR(next->other[k] + 2)) { next->x = next->other[k][0]; next->y = next->other[k][1]; next->ex = next->other[k][2]; next->ey = next->other[k][3]; if (f && f->xy) for (int q = 0; q < kept; q++) { f->xy[(q * n + (next - b)) * 2] = next->x; f->xy[(q * n + (next - b)) * 2 + 1] = next->y; } break; }   /* its side is taken: it comes in on the other, or nearer the top */
            if (gone >= STY_MAP_APART && CLEAR(w)) { next->at = last = t; on[no++] = next; }
        }
        const bool late = t > 1.3f;                         /* from here three times the pull and enough drag to come to rest without swinging */
        if (look.attract) for (int i = 0; i < no; i++) for (int j = i + 1; j < no; j++) {
            ball *a = on[i], *o = on[j]; if (a->d > 0 || o->d > 0 || !a->inside || !o->inside) continue; const float dx = o->x - a->x, dy = o->y - a->y, L = fmaxf(len(dx, dy), 1e-6f), wa = o->r * o->r, wb = a->r * a->r, q = circles_drawn(L - a->r - o->r - GAP) * H * (late ? 3 : 1) / L / (wa + wb);
            a->vx += dx * q * wa; a->vy += dy * q * wa; o->vx -= dx * q * wb; o->vy -= dy * q * wb;
        }
        for (int i = 0; i < no; i++) { ball *o = on[i]; o->vy += G * H * (late ? 3 : 1); const float q = calm[late ? 2 : t - o->at > STY_MAP_CALM_AT]; o->vx *= q; o->vy *= q; o->x += o->vx * H; o->y += o->vy * H; }
        /* which can touch in this step at all: the others need no look in every round */
        static EXT_RAM_BSS_ATTR uint8_t pa[CIRCLES_MAX * (CIRCLES_MAX - 1) / 2][2], sa[CIRCLES_MAX * (CIRCLES_MAX + 1)][2]; int np = 0, nq = 0;
        #define NEAR 0.12f
        for (int i = 0; i < no; i++) {
            for (int j = i + 1; j < no; j++) { const float dx = on[j]->x - on[i]->x, dy = on[j]->y - on[i]->y, m = on[i]->r + on[j]->r + GAP + NEAR; if (dx * dx + dy * dy < m * m) { pa[np][0] = (uint8_t)i; pa[np++][1] = (uint8_t)j; } }
            for (int k = 0; k < ns; k++) { const float dx = on[i]->x - s[k].x, dy = on[i]->y - s[k].y, m = on[i]->r + s[k].r + GAP + NEAR; if (dx * dx + dy * dy < m * m) { sa[nq][0] = (uint8_t)i; sa[nq++][1] = (uint8_t)k; } }
        }
        for (int it = 0; it < ITER; it++) {
            for (int p = 0; p < np; p++) {
                ball *a = on[pa[p][0]], *o = on[pa[p][1]]; const float dx = o->x - a->x, dy = o->y - a->y, m = a->r + o->r + GAP, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
                const float L = fmaxf(sqrtf(d2), 1e-6f), ov = m - L, ux = dx / L, uy = dy / L, wa = 1 / (a->r * a->r), wb = 1 / (o->r * o->r), W = wa + wb;
                a->x -= ux * ov * wa / W; a->y -= uy * ov * wa / W; o->x += ux * ov * wb / W; o->y += uy * ov * wb / W;
                const float v = (o->vx - a->vx) * ux + (o->vy - a->vy) * uy; if (v < 0) { const float q = bounce(v) / W; a->vx -= ux * q * wa; a->vy -= uy * q * wa; o->vx += ux * q * wb; o->vy += uy * q * wb; }
            }
            for (int i = 0, p = 0; i < no; i++) {
                ball *o = on[i];
                for (; p < nq && sa[p][0] == i; p++) { const int k = sa[p][1]; const float dx = o->x - s[k].x, dy = o->y - s[k].y, m = o->r + s[k].r + GAP, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
                    const float L = sqrtf(d2), ux = dx / L, uy = dy / L; o->x += ux * (m - L); o->y += uy * (m - L); const float v = o->vx * ux + o->vy * uy; if (v < 0) { const float q = bounce(v); o->vx += ux * q; o->vy += uy * q; } }
                if (o->inside) { float ux, uy; const float by = edge_past(o->x, o->y, o->r, 1, &ux, &uy); if (by > 0) { o->x -= ux * by; o->y -= uy * by; edge_back(&o->vx, &o->vy, ux, uy, o->vx * ux + o->vy * uy > .8f ? STY_MAP_BOUNCE : 0); } }
                float ux, uy, deep; if (bar && o->inside && (deep = circles_floor(o->x, o->y, o->r, GAP, 1, &ux, &uy)) > 0) { o->x += ux * deep; o->y += uy * deep; const float v = o->vx * ux + o->vy * uy; if (v < 0) { const float q = bounce(v); o->vx += ux * q; o->vy += uy * q; } }
                if (!o->inside) hold(o, t);
            }
        }
        float top = 0; for (int i = 0; i < n; i++) top = fmaxf(top, len(b[i].x - was[i][0], b[i].y - was[i][1]) / H);
        if (++step % every == 0) KEEP();
        quiet = no == n && top < 0.05f ? quiet + H : 0;
    }
    KEEP(); if (f) f->steps = kept;
    for (int i = 0; i < n; i++) { c[i].x = b[i].x; c[i].y = b[i].y; }
    return step;
}
/* The ones at the edge, and the arcs. Big and far apart there may be no room for all of them: then a little closer and smaller, until each peeks in and none lies on another.
   A screen asks for them more than once, so the last few are kept */
static int rims(circle_at *c, int n, fixed *s) {
    
#if UPDATER
    enum { SEEN = 1 };
#else
    enum { SEEN = 6 };
#endif
     static EXT_RAM_BSS_ATTR struct { int n; circles_set look; circle_at in[CIRCLES_MAX], out[CIRCLES_MAX]; } seen[SEEN]; static int next;
    const bool bare = n && c[0].bare; int ns = 0; if (!bare) s[ns++] = (fixed){ 0, STY_BAR_DROP_FROM + STY_ARC_R, STY_ARC_R };   /* the arc that comes up while a coin is held: out of their way as they fall. Home has none */
    for (int i = 0; i < n; i++) if (c[i].above) { c[i].x = 0; c[i].y = c[i].d > 0 ? c[i].d + c[i].r : -(STY_ARC_TOP + c[i].r); s[ns++] = (fixed){ c[i].x, c[i].y, c[i].r }; }
    circle_at t[CIRCLES_MAX]; int at[CIRCLES_MAX], k = 0; memset(t, 0, sizeof t); for (int i = 0; i < n; i++) if (c[i].edge > 0) { t[k].edge = c[i].edge; t[k].above = ns > !bare; t[k].bare = bare; at[k++] = i; } if (!k) return ns;
    int q = 0; while (q < SEEN && !(seen[q].n == k && !memcmp(&seen[q].look, &look, sizeof look) && !memcmp(seen[q].in, t, k * sizeof *t))) q++;
    if (q == SEEN) {
        q = next++ % SEEN; seen[q].n = k; seen[q].look = look; memcpy(seen[q].in, t, sizeof t);
        for (int m = 0; m < 12; m++) {
            for (int i = 0; i < k; i++) edge(&t[i], look.size / 100.0f * (1 - .04f * m), look.deep / 100.0f * (1 - .04f * m)); GAP = circles_gap() + look.edge_gap / 100.0f * STY_EDGES_GAP * fmaxf(0, 1 - .15f * m); settle(t, k, s, ns, !bare && look.floor, NULL, NULL); GAP = circles_gap(); bool ok = true;
            for (int i = 0; i < k && ok; i++) { ok = fabsf(len(t[i].x, t[i].y) - (1 + t[i].r - t[i].d)) < .02f; for (int j = i + 1; j < k && ok; j++) ok = len(t[i].x - t[j].x, t[i].y - t[j].y) > t[i].r + t[j].r - .02f; }
            if (ok) break;
        }
        memcpy(seen[q].out, t, sizeof t);
    }
    for (int i = 0; i < k; i++) { circle_at *o = &c[at[i]]; const circle_at *p = &seen[q].out[i]; o->r = p->r; o->d = p->d; o->x = p->x; o->y = p->y; s[ns++] = (fixed){ p->x, p->y, p->r }; } return ns;
}
static void settle_all(circle_at *c, int n, const float *in, const circle_at *stand, int m, circle_fall *f) {
    fixed s[2 * CIRCLES_MAX + 1]; int ns = rims(c, n, s); for (int i = 0; i < m; i++) s[ns++] = (fixed){ look.turned ? -stand[i].x : stand[i].x, stand[i].y, stand[i].r }; circle_at t[CIRCLES_MAX]; int at[CIRCLES_MAX], k = 0;
    for (int i = 0; i < n; i++) if (!(c[i].edge > 0) && !c[i].above) { t[k] = c[i]; at[k++] = i; }
    if (f) memset(f, 0, sizeof *f);
    settle(t, k, s, ns, !(n && c[0].bare) && look.floor, in, f); for (int i = 0; i < k; i++) c[at[i]] = t[i];
    if (look.turned) { for (int i = 0; i < n; i++) c[i].x = -c[i].x; if (f && f->xy) for (int i = 0; i < f->steps * f->n; i++) f->xy[2 * i] = -f->xy[2 * i]; }
}
float circles_open(circle_at *c, int n) {
    TAKE(); fixed s[CIRCLES_MAX + 1]; const int ns = rims(c, n, s); int open = 0, all = 0; GIVE();
    for (int i = -20; i <= 20; i++) for (int j = -20; j <= 20; j++) if (i * i + j * j < 400) { all++; bool in = false; for (int k = 0; k < ns && !in; k++) { const float x = s[k].x - i / 20.0f, y = s[k].y - j / 20.0f; in = x * x + y * y < s[k].r * s[k].r; } open += !in; }
    return open / (float)all;
}
/* Where they come to rest takes 60 ms to work out, and is the same each time for the same circles: the last few are kept, with the way
   they fell (f->xy stays ours). */
#define KEPT (ROOMY ? 24 : 8)
typedef struct { int n; circle_at *in, *out; circle_fall f; uint32_t used; } kept_t;   /* in: as many as there are, then as many as they came to rest */
#if !ROOMY
/* Every menu's circles stand and fall as they do on the JC3636W518: that is worked out when the file is made (tests/host/render11/falls_make.py). Only what
   he put together himself, as his own choice of coins, is worked out here. */
#include "circles_ready.inc"
static bool ready(circle_at *c, int n, circle_fall *f) {
    static const circles_set as_made = CIRCLES_SET; if (memcmp(&look, &as_made, sizeof look)) return false;
    for (size_t i = 0; i < sizeof READY / sizeof READY[0]; i++) {
        if (READY[i].n != n) continue; bool same = true;
        for (int k = 0; k < n && same; k++) same = abs((int)(c[k].r * 8192) - READY[i].in[k][0]) < 12 && abs((int)(c[k].edge * 8192) - READY[i].in[k][1]) < 12 && (c[k].above | c[k].bare << 1) == READY[i].in[k][2];
        if (!same) continue;
        for (int k = 0; k < n; k++) { circle_at *o = &c[k]; o->x = READY[i].at[k][0] / 8192.0f; o->y = READY[i].at[k][1] / 8192.0f; if (o->edge > 0) { o->r = READY[i].at[k][2] / 8192.0f; o->d = 1 + o->r - len(o->x, o->y); } }
        *f = (circle_fall){ .n = READY[i].falls, .steps = READY[i].steps, .every = 1, .ready = READY[i].xy }; return true;
    }
    return false;
}
#else
static bool ready(circle_at *c, int n, circle_fall *f) { return false; }
#endif
static kept_t *all;
static void find(circle_at *c, int n, circle_fall *f) {
    if (f && ready(c, n, f)) return;
    static uint32_t clock; if (!all) all = heap_caps_calloc(KEPT, sizeof *all, OUTSIDE_MEM);
    if (!all || !f) { settle_all(c, n, NULL, NULL, 0, f); return; }
    kept_t *old = all; for (kept_t *k = all; k < all + KEPT; k++) {
        if (k->used && k->n == n && !memcmp(k->in, c, n * sizeof *c)) { memcpy(c, k->out, n * sizeof *c); *f = k->f; k->used = ++clock; return; }
        if (k->used < old->used) old = k;
    }
    heap_caps_free(old->f.xy); heap_caps_free(old->in); memset(old, 0, sizeof *old); old->in = heap_caps_malloc(2 * n * sizeof *c, OUTSIDE_MEM); if (!old->in) { settle_all(c, n, NULL, NULL, 0, f); return; }
    old->n = n; old->out = old->in + n; memcpy(old->in, c, n * sizeof *c);
    settle_all(c, n, NULL, NULL, 0, f); memcpy(old->out, c, n * sizeof *c); old->f = *f; old->used = ++clock;
}
void circles_look(const circles_set *v) {
    circles_set w; memset(&w, 0, sizeof w); w.size = v->size; w.deep = v->deep; w.edge_gap = v->edge_gap; w.gap = v->gap; w.attract = v->attract; w.reach = v->reach; w.turned = v->turned; w.floor = v->floor; if (!memcmp(&w, &look, sizeof w)) return;
    TAKE(); memcpy(&look, &w, sizeof w); GAP = circles_gap(); for (int k = 0; all && k < KEPT; k++) { heap_caps_free(all[k].f.xy); heap_caps_free(all[k].in); memset(&all[k], 0, sizeof all[k]); } GIVE();
}
void circles_settle(circle_at *c, int n, circle_fall *f) { TAKE(); find(c, n, f); GIVE(); }
void circles_deal(circle_at *c, int n, const float *in, const circle_at *stand, int m, circle_fall *f) { TAKE(); settle_all(c, n, in, stand, m, f); GIVE(); }
/* The next screen's, worked out while nothing moves, by the other half of the chip: many circles take a quarter of a second */
#ifdef ESP_PLATFORM
static struct { circle_at c[CIRCLES_MAX]; int n; volatile bool on; } soon;
static void soon_task(void *x) { circle_fall f; circles_settle(soon.c, soon.n, &f); soon.on = false; vTaskDelete(NULL); }
bool circles_soon(const circle_at *c, int n) {
    if (!one) one = xSemaphoreCreateMutex(); if (soon.on || !one || n > CIRCLES_MAX) return false;
    memcpy(soon.c, c, n * sizeof *c); soon.n = n; soon.on = true; if (xTaskCreatePinnedToCore(soon_task, "circles", 5120, NULL, 1, NULL, portNUM_PROCESSORS - 1) != pdPASS) soon.on = false;
    return soon.on;
}
#else
bool circles_soon(const circle_at *c, int n) { circle_at t[CIRCLES_MAX]; circle_fall f; memcpy(t, c, n * sizeof *c); circles_settle(t, n, &f); return true; }
#endif
