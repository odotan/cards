/* bounce.c: see bounce.h */
#include <math.h>
#include "esp_attr.h"
#include <stddef.h>
#include "bounce.h"
#include "edge.h"
#define PI 3.14159265f
#define TAU (2 * PI)
#define T 360
typedef struct { float by, at, nx, ny, r; int i; } past;    /* a point of his outline past the edge: how far, where round the glass, and which */
static struct {
    bounce_place p; float (*dice)(void); float reach[BOUNCE_N], at[BOUNCE_N], far, mid, base, size, fx, fy, vx, vy, va, t, since, held, go; int phase; past over[BOUNCE_N]; int n;   /* phase: 0 none, 1 he gets small, 2 on his way, 3 back to the middle */
    struct { bool on; float t, x, y, nx, ny, r, s, along, to, va, vb, out, deep, t1, t2; int i; } hit; struct { bool on; float t, deep, r; int i; } after; struct { float t, s, x, y, k, a, vx, vy, va; } back;
} q;
static EXT_RAM_BSS_ATTR struct { bounce_place p; float e[T + 2], most, at, wob, turn, r; } d;   /* the dent of this picture: his place in it, how deep in each direction of the glass, the deepest and where, and how he springs back after it */

static float cl(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static float mix(float a, float b, float t) { return a + (b - a) * t; }
static float ease(float t) { t = cl(t, 0, 1); return t * t * (3 - 2 * t); }
static float around(float a) { return a - TAU * roundf(a / TAU); }
static float hill(float a, float w) { a = fabsf(around(a)); if (a >= w) return 0; const float c = cosf(a / w * PI / 2); return c * c; }
static float some(float a, float b) { return mix(a, b, q.dice()); }
static float angle(float y, float x) {                      /* atan2, to a few thousandths */
    const float a = fabsf(x), b = fabsf(y), m = a > b ? a : b; if (m < 1e-6f) return 0; const float z = (a > b ? b : a) / m, s = z * z; float r = ((-.0464964749f * s + .15931422f) * s - .327622764f) * s * z + z; if (b > a) r = PI / 2 - r; if (x < 0) r = PI - r; return y < 0 ? -r : r;
}
static const past *look(void) {                             /* which points are past the edge now, and the one that is most */
    int most = -1; float nx, ny; q.n = 0;
    for (int i = 0; i < BOUNCE_N; i++) { const float b = q.at[i] + q.p.a, r = q.reach[i] * q.p.k, X = q.p.x + cosf(b) * r, Y = q.p.y + sinf(b) * r, by = edge_past(X, Y, 0, 180, &nx, &ny); if (by <= 0) continue; q.over[q.n] = (past){ by, atan2f(Y, X), nx, ny, r, i }; if (most < 0 || q.over[q.n].by > q.over[most].by) most = q.n; q.n++; }
    return most < 0 ? NULL : &q.over[most];
}
static void home(float s) {
    if (!q.phase || (q.phase == 3 && q.back.s - q.back.t <= s)) return; const float g = q.hit.on || q.phase != 2 ? 0 : ease(q.go);
    q.back.vx = q.vx * g * s; q.back.vy = q.vy * g * s; q.back.va = q.phase == 2 ? cl(q.va * s, -1.5f, 1.5f) : 0; q.back.t = 0; q.back.s = s; q.back.x = q.p.x; q.back.y = q.p.y; q.back.k = q.p.k; q.back.a = around(q.p.a); q.phase = 3; q.hit.on = false;
}
static void bump(const past *m, float into) {               /* the angle and the spin as for a ball there, the distance of the touching point being its radius */
    static const float roll[] = STY_BOUNCE_ROLL; const float v = STY_BOUNCE_SPEED, along = q.vy * m->nx - q.vx * m->ny, slip = along + q.va * m->r; float to = asinf(cl((along - slip * STY_BOUNCE_GRIP / (1 + STY_BOUNCE_GRIP)) / v, -1, 1)) + some(-1, 1) * STY_BOUNCE_ROUGH;
    if (fabsf(to) > STY_BOUNCE_MOST) to = copysignf(2 * STY_BOUNCE_MOST - fabsf(to), to); if (fabsf(to) < STY_BOUNCE_LEAST) to = copysignf(STY_BOUNCE_LEAST, to);
    const float out = cosf(to) * v, al = sinf(to) * v, fast = into > v * .4f ? into : v * .4f, deep = (fast > out ? fast : out) * STY_BOUNCE_GIVE;
    q.hit = (__typeof__(q.hit)){ .on = true, .x = q.p.x, .y = q.p.y, .nx = m->nx, .ny = m->ny, .r = m->r, .i = m->i, .along = along, .to = al, .va = q.va, .vb = -al / m->r * some(roll[0], roll[1]), .out = out, .deep = deep, .t1 = deep / fast * PI / 2, .t2 = deep / out * PI / 2 }; q.since = 0;
}
static void moves(float dt) {
    if (q.hit.on) {                                         /* in the edge: in and out again on a spring, and the hold of the edge turns him meanwhile */
        __typeof__(q.hit) *const h = &q.hit; h->t += dt; float u = h->t < h->t1 ? sinf(h->t / h->t1 * PI / 2) : cosf((h->t - h->t1) / h->t2 * PI / 2); u = u < 0 ? 0 : u * h->deep; const float k = ease(h->t / (h->t1 + h->t2));
        h->s += mix(h->along, h->to, k) * dt; q.va = mix(h->va, h->vb, k); q.p.a += q.va * dt; q.p.x = h->x + h->nx * u - h->ny * h->s; q.p.y = h->y + h->ny * u + h->nx * h->s; look(); if (h->t < h->t1 + h->t2) return;
        q.vx = -h->nx * h->out - h->ny * h->to; q.vy = -h->ny * h->out + h->nx * h->to; q.after = (__typeof__(q.after)){ true, 0, h->deep, h->r, h->i }; h->on = false; if (q.t > STY_BOUNCE_FOR_S) home(STY_BOUNCE_BACK_S); return;
    }
    q.go = cl(q.go + dt / .8f, 0, 1); const float g = ease(q.go); q.p.x += q.vx * g * dt; q.p.y += q.vy * g * dt; q.p.a = around(q.p.a + q.va * dt); q.va *= 1 - dt * STY_BOUNCE_SLOW; const past *const m = look(); const bool deep = m && m->by > STY_BOUNCE_PAST; q.held = deep ? q.held + dt : 0; if (!deep) return;
    const float into = q.vx * m->nx + q.vy * m->ny; if (into > 0) { bump(m, into); return; } const float p = (m->by - STY_BOUNCE_PAST) * (STY_BOUNCE_PULL + 40 * (q.held > .5f ? q.held - .5f : 0)) * dt; q.p.x -= m->nx * p; q.p.y -= m->ny * p;   /* another part of him turned into the edge while he is on his way in already: it eases him in, no new bump */
}
void bounce_shape(const float reach[2 * BOUNCE_N]) { q.far = 0; for (int i = 0; i < BOUNCE_N; i++) { q.reach[i] = reach[i]; q.at[i] = reach[BOUNCE_N + i]; if (reach[i] > q.far) q.far = reach[i]; } }
bool bounce_start(const float reach[2 * BOUNCE_N], float mid, float base, float (*random)(void)) {
    static const float size[] = STY_BOUNCE_SIZE; q = (__typeof__(q)){ .p = { 0, mid * base, 0, base }, .dice = random, .mid = mid, .base = base, .since = 9, .phase = 1 }; bounce_shape(reach); if (q.far < 5) { q.phase = 0; return false; }
    const float way = some(-PI, PI); q.size = base < 1 ? base : cl(STY_BOUNCE_SMALL / q.far, size[0], size[1]); q.fx = STY_BOUNCE_START * cosf(way + 2.4f); q.fy = STY_BOUNCE_START * sinf(way + 2.4f); q.vx = cosf(way) * STY_BOUNCE_SPEED; q.vy = sinf(way) * STY_BOUNCE_SPEED; return true;
}
void bounce_step(float dt) {
    q.since += dt; if (q.after.on && (q.after.t += dt) > .9f) q.after.on = false; q.t += dt;
    if (q.phase == 1) { const float p = ease(q.t / STY_BOUNCE_SMALL_S); q.p.x = q.fx * p; q.p.y = mix(q.mid * q.base, q.fy, p); q.p.k = mix(q.base, q.size, p); look(); if (q.t >= STY_BOUNCE_SMALL_S) { q.phase = 2; q.t = 0; } }
    else if (q.phase == 2) moves(dt);
    else if (q.phase == 3) {
        q.back.t += dt; const float p = cl(q.back.t / q.back.s, 0, 1), e = ease(p), h = p * (1 - p) * (1 - p); q.p.x = q.back.x * (1 - e) + q.back.vx * h; q.p.y = mix(q.back.y, q.mid * q.base, e) + q.back.vy * h; q.p.a = q.back.a * (1 - e) + q.back.va * h; q.p.k = mix(q.back.k, q.base, e); look(); if (p >= 1) bounce_off();
    }
}
void bounce_end(void) { home(STY_BOUNCE_QUICK_S); }
void bounce_off(void) { q.phase = q.n = 0; q.after.on = false; q.p = (bounce_place){ 0, q.mid * q.base, 0, q.base }; }
bool bounce_on(void) { return q.phase != 0; }
const bounce_place *bounce_at(void) { return &q.p; }
float bounce_mid(void) { return q.mid; }
float bounce_far(void) { return q.far * q.p.k; }
float bounce_since(void) { return q.since; }
void bounce_toward(float o[2]) { const float a = atan2f(q.vy, q.vx) - q.p.a; o[0] = q.phase == 2 ? cosf(a) : 0; o[1] = q.phase == 2 ? sinf(a) : 0; }

void bounce_in(float o[2]) { const float by = q.n ? 1.5f : 0; float most = 0, at = 0; for (int j = 0; j < q.n; j++) if (q.over[j].by > most) { most = q.over[j].by; at = q.over[j].at; } o[0] = -(most + by) * cosf(at); o[1] = -(most + by) * sinf(at); }
bool bounce_ready(void) {
    d.p = q.p; d.wob = q.after.on ? -STY_BOUNCE_BACK * q.after.deep * expf(-q.after.t * STY_BOUNCE_CALM) * sinf(q.after.t * STY_BOUNCE_RING) : 0; if (fabsf(d.wob) < .05f) d.wob = 0; d.most = 0; if (!q.phase || (!q.n && d.wob == 0)) return false;
    d.turn = q.p.a + q.at[q.after.i]; d.r = q.after.r; for (int j = 0; j < q.n; j++) if (q.over[j].by > d.most) { d.most = q.over[j].by; d.at = q.over[j].at; }
    if (d.most > 0) for (int i = 0; i <= T + 1; i++) { float s = 0; for (int j = 0; j < q.n; j++) { float v = q.over[j].by * hill(i * (TAU / T) - PI - q.over[j].at, STY_BOUNCE_WIDE); v *= v; s += v * v * v; } d.e[i] = s > 0 ? powf(s, 1 / 6.0f) : 0; }
    return true;
}
/* So far in as the dent goes he is pushed together, the outermost part the most, and spread sideways; afterwards the place swings out and in once or twice */
float bounce_from(float X, float Y, float o[2]) {
    float rim = 1; if (d.most > 0) {
        const float s2 = X * X + Y * Y, in = STY_GLASS_EDGE - (2 * d.most > STY_BOUNCE_DEEP ? 2 * d.most : STY_BOUNCE_DEEP);
        if (s2 > in * in) {
            const float s1 = sqrtf(s2); rim = cl(STY_GLASS_EDGE - s1 + .5f, 0, 1); if (rim <= 0) return 0; const float w = angle(Y, X), i = (w + PI) * (T / TAU); const int i0 = (int)cl(i, 0, T); const float e = d.e[i0] + (d.e[i0 + 1] - d.e[i0]) * (i - i0);
            if (e > .05f) {
                const float top = STY_GLASS_EDGE + e, deep = 2 * e > STY_BOUNCE_DEEP ? 2 * e : STY_BOUNCE_DEEP; float s = s1, u = 0; for (int j = 0; j < 4; j++) { u = cl((s - top + deep) / deep, 0, 1); s = s1 + e * u * u * (3 - 2 * u); } u = cl((s - top + deep) / deep, 0, 1);
                const float t = around(w - d.at) * (1 / (1 + STY_BOUNCE_SIDE * e / deep * u * 2) - 1), c = cosf(t) * s / s1, z = sinf(t) * s / s1, x = X * c - Y * z; Y = X * z + Y * c; X = x;
            }
        }
    }
    float u = X - d.p.x, v = Y - d.p.y;
    if (d.wob != 0) { const float r = sqrtf(u * u + v * v), k = r > d.r ? 1 : r / d.r, w = k > .05f ? hill(angle(v, u) - d.turn, 1) * k * k : 0; if (w > 0) { const float m = 1 + d.wob * w / d.r; u *= m; v *= m; } }
    o[0] = u; o[1] = v; return rim;
}
