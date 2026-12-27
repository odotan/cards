/*
 * line.c - the fellow who is one line: how he and his things move, and the one stroke that is all of them.
 *
 * The same as the app's js/line.js, piece by piece and in the same order, so that he is the same fellow in both; line-show/port/tests holds
 * the two next to each other, point by point. Lengths are pixels of the 360 page from its middle, down being more; times are seconds. Every
 * moving number is a spring that goes to its goal, so everything trails and overshoots.
 */
#include <string.h>
#include <stdlib.h>
#include "line.h"
#include "line_in.h"
#include "line_data.h"
#ifdef ESP_PLATFORM
#include "esp_random.h"
#include "boards.h"
uint32_t line_random(int who) { return esp_random(); }
#define TAKE(n) heap_caps_calloc(1, n, OUTSIDE_MEM)
#define TAKE_FAST(n) heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)
#define LEAVE heap_caps_free
#else
#define FAST_CODE
#define TAKE(n) calloc(1, n)
#define TAKE_FAST malloc
#define LEAVE free
#endif

line_state *ln;
#define H_ LINE_HALF
#define GY ((real)LINE_GROUND)
#define R_(x) ((real)(x))
#define DX (2 * R_(H_) / (LN - 1))
static const real K = R_(1.3), LEG = 68, HIP = 57, TRUNK = 64, EYE = R_(17.5), ARM = 70, HAND = 9;   /* trunk and eye are in his own measure, K times as large on the screen */
real cl(real v, real a, real b) { return v < a ? a : v > b ? b : v; }
real mx(real a, real b, real t) { return a + (b - a) * t; }
static real c1(real v) { return cl(v, 0, 1); } static real sm(real t) { t = c1(t); return t * t * (3 - 2 * t); } static real sq(real v) { return v * v; }
static real most(real a, real b) { return a > b ? a : b; } static real least(real a, real b) { return a < b ? a : b; } static real sign(real v) { return v > 0 ? 1 : v < 0 ? -1 : 0; } static real hyp(real x, real y) { return SQRT(x * x + y * y); }
static pt P(real x, real y) { const pt p = { x, y }; return p; } static pt mid(pt a, pt b, real q) { return P(mx(a.x, b.x, q), mx(a.y, b.y, q)); }
real line_rnd(real a, real b) { return a + (real)(line_random(1) >> 8) / 16777216 * (b - a); }
void line_break(const char *why) { if (ln && !ln->broken) ln->broken = why ? why : "?"; }
static void go(spring *s, real dt) {
#ifndef LINE_EXACT
    { const real a = s->to - s->x; if (a < R_(1e-5) && a > -R_(1e-5) && s->v < R_(1e-4) && s->v > -R_(1e-4)) { s->x = s->to; s->v = 0; return; } }   /* it has come to rest */
#endif
    s->v += ((s->to - s->x) * s->w * s->w - 2 * s->z * s->w * s->v) * dt; s->x += s->v * dt; }
static spring spr(real x, real w, real z) { const spring s = { x, 0, x, w, z }; return s; }
static real opt(line_val o, int name, real d) { if (o.t != T_OBJ && o.t != T_SOBJ) return d; const line_val v = vm_get(o, name); const real f = v.t == T_UNDEF ? d : v_real(v); v_drop(v); return f; }

/* ---------- the ground: the same stroke, a stretched string that swings ---------- */
void man_push(real x, real v, real wide) { for (int i = 1; i < LN - 1; i++) { const real d = (-R_(H_) + (real)i * DX - x) / wide; if (ABS(d) < 3) ln->V[i] += SWING(v * EXP(-d * d)); } }
static void swing(real dt) {
    const int m = 3; const real h = dt / m, c2 = sq(520 / DX); swung *const D = ln->D, *const V = ln->V;
#ifndef LINE_EXACT
    { const swung d = SWING(R_(.02)), v = SWING(R_(.5)); bool still = true; for (int i = 1; i < LN - 1 && still; i++) still = D[i] < d && D[i] > -d && V[i] < v && V[i] > -v; if (still) { memset(D, 0, sizeof ln->D); memset(V, 0, sizeof ln->V); return; } }   /* it lies still: nothing to work out */
#endif
#ifdef LINE_WHOLE
    const int32_t a = (int32_t)(c2 * h * 65536), b = (int32_t)(240 * h * 65536), c = (int32_t)(R_(4.2) * h * 65536), e = (int32_t)(60 * h * 65536), g = (int32_t)(h * 65536 * 256);
    for (int q = 0; q < m; q++) { for (int i = 1; i < LN - 1; i++) V[i] += (int32_t)(((int64_t)a * (D[i - 1] - 2 * D[i] + D[i + 1]) - (int64_t)b * D[i] - (int64_t)c * V[i] + (int64_t)e * (V[i - 1] - 2 * V[i] + V[i + 1])) >> 16); for (int i = 1; i < LN - 1; i++) D[i] += (int32_t)((int64_t)V[i] * g >> 24); }
#else
    for (int q = 0; q < m; q++) { for (int i = 1; i < LN - 1; i++) { const real d0 = D[i - 1], d1 = D[i], d2 = D[i + 1], v0 = V[i - 1], v1 = V[i], v2 = V[i + 1]; V[i] = (float)(v1 + (c2 * (d0 - 2 * d1 + d2) - 240 * d1 - R_(4.2) * v1 + 60 * (v0 - 2 * v1 + v2)) * h); } for (int i = 1; i < LN - 1; i++) D[i] = (float)((real)D[i] + (real)V[i] * h); }
#endif
}
real line_ground(real x) { const real q = cl((x + R_(H_)) / DX, 0, R_(LN - 1.001)); const int i = (int)q; return GY + mx(SWUNG(ln->D[i]), SWUNG(ln->D[i + 1]), q - (real)i); }
static real ground_at(int i) { return GY + SWUNG(ln->D[i]); }

/* ---------- things and animals: a piece of the same stroke. The ground goes up into the drawing, once round it and back to where it left, and on. A thing can carry others: the stroke leaves it at that point and comes back ---------- */
node *man_node(char set, int name, real x, real k, line_val o) {
    const line_glyph *const g = vm_glyph(set, name); if (!g || ln->nn >= NODES) { line_break(g ? "nodes" : vm_word(name)); return NULL; } node *const n = &ln->nodes[ln->nn++]; memset(n, 0, sizeof *n); if (ln->nn > ln->most_nodes) ln->most_nodes = ln->nn;
    const real f = opt(o, S_flip, 0); n->g = g; n->x = x; n->k = spr(opt(o, S_k0, 0), 13, R_(.42)); n->dx = spr(opt(o, S_dx, 0), 12, R_(.6)); n->dy = spr(opt(o, S_dy, 0), 12, R_(.6)); n->rot = spr(opt(o, S_rot, 0), 14, R_(.34)); n->flip = spr(f != 0 ? f : 1, 12, R_(.8)); n->tall = spr(1, 16, R_(.24)); n->pivot = opt(o, S_pivot, 0); n->at_top = true; n->crest = P(x, GY); n->goal = R_(NAN); n->k.to = k; return n;
}
typedef struct { real wx, wy, c, s, pv, x, y; } place;
static pt to(const place *f, real u, real v) { const real X = u * f->wx, Y = v * f->wy - f->pv; return P(f->x + X * f->c - Y * f->s, f->y + f->pv + X * f->s + Y * f->c); }
static int count(const node *n) { return n->hill ? HILL : n->g->n; }
static pt spot(const node *n, const int16_t *g, int i) { return n->hill ? ln->hill.g[i] : P(R_(g[2 * i]) / 32, R_(g[2 * i + 1]) / 32); }
static bool to_body; static void put_(pt p); static void body_out(void);
static int near_(const node *n, const int16_t *g, const place *f, pt at) { const pt a = to(f, at.x, at.y); real d = R_(1e18); int b = 0; for (int i = 0, m = count(n); i < m; i++) { const pt q = spot(n, g, i), p = to(f, q.x, q.y); const real e = hyp(p.x - a.x, p.y - a.y); if (e < d - R_(.01)) { d = e; b = i; } } return b; }
static void mark_(real x, real y, real r, bool shut) { if (ln->nm < MARKS) { const mark m = { x, y, r, shut }; ln->marks[ln->nm++] = m; } if (ln->nm > ln->most_marks) ln->most_marks = ln->nm; }
static void node_out(node *n, real bx, real by, bool draw) {   /* not to draw: only to find where the top of each is */
    const real k = most(R_(.001), n->k.x), q = most(R_(.2), n->tall.x); const place f = { k * n->flip.x / SQRT(q), k * q, COS(n->rot.x), SIN(n->rot.x), -n->pivot * k * q, bx + n->dx.x, by + n->dy.x };
    const int16_t *const g = vm_points(n->g); const int m = count(n); int top = 0; real hi = R_(1e9);
    if (n->has_seat) top = near_(n, g, &f, n->seat); else for (int i = 0; i < m; i++) { const pt a = spot(n, g, i); const real y = f.y + f.pv + a.x * f.wx * f.s + (a.y * f.wy - f.pv) * f.c; if (y < hi - R_(.01)) { hi = y; top = i; } }
    { const pt a = spot(n, g, top); n->crest = to(&f, a.x, a.y); }
    if (draw && !n->blind) for (int i = 0; i < n->g->eyes; i++) { const pt p = to(&f, n->g->eye[2 * i], n->g->eye[2 * i + 1] + n->low); mark_(p.x, p.y, R_(2.6) + least(R_(1.6), k * R_(1.4)), n->sleep || (ln->blink > 0 && n->wink)); }
    int at[6], kids = 0; node *kid[6]; for (int i = 0; i < n->nk; i++) { node *const c = n->kid[i]; if (c->k.x > R_(.02)) { at[kids] = c->at_top ? top : near_(n, g, &f, c->at); kid[kids++] = c; } }
    if (!draw) { for (int i = 0; i < kids; i++) { const pt a = spot(n, g, at[i]), p = to(&f, a.x, a.y); node_out(kid[i], p.x, p.y, false); } return; }
    const bool he = ln->him.perch == n;
    for (int i = 0; i < m; i++) { const pt a = spot(n, g, i), p = to(&f, a.x, a.y); put_(p); for (int c = 0; c < kids; c++) if (at[c] == i) { node_out(kid[c], p.x, p.y, true); put_(p); } if (he && top == i) { body_out(); put_(p); } }
}
static bool holds(const node *n, const node *q) { if (n == q) return true; for (int i = 0; i < n->nk; i++) if (holds(n->kid[i], q)) return true; return false; }
static void settle(const node *n) { for (int i = 0; i < ln->np; i++) if (holds(ln->props[i], n)) { node *const r = ln->props[i]; node_out(r, r->x, line_ground(r->x), false); return; } }

/* ---------- he ---------- */
static real floor_(real x) { return ln->him.perch ? ln->him.perch->crest.y : line_ground(x); }
static const struct { uint16_t name; float lid, low, slant, size, smile, deep, open, pr; } MOOD[] = {   /* lids, cheeks, slant (cross under 0, sorry over it), eye size, smile, how deep his mouth hangs, open, pupil */
    { S_calm, 0, 0, 0, 1, .5f, 9, 0, 1 }, { S_jaunty, 0, 0, 0, 1, 1, 13, 0, 1 }, { S_shock, 0, 0, 0, 1.22f, 0, 8, .8f, .62f }, { S_cross, .26f, .1f, -.75f, 1.02f, -1, 13, 0, .85f }, { S_shout, .22f, .06f, -.85f, 1.1f, -.6f, 9, 1, .75f }, { S_strain, .24f, .3f, -.6f, .96f, -1, 11, 0, .8f },
    { S_huh, 0, 0, .25f, 1.05f, -.2f, 7, 0, .9f }, { S_sorry, .14f, 0, .8f, 1.05f, -.5f, 9, 0, 1.1f }, { S_glad, .1f, .62f, .1f, 1.04f, 1.2f, 16, 0, 1.1f }, { S_laugh, .1f, .7f, .1f, 1.04f, .6f, 9, 1, 1 }, { S_flat, .5f, 0, 0, 1, 0, 6, 0, .9f } };
#ifdef LINE_EXACT
#define M_(v) (round((double)(v) * 1000) / 1000)
#else
#define M_(v) (v)
#endif
void man_mood(int name, line_val o) {
    for (size_t i = 0; i < sizeof MOOD / sizeof MOOD[0]; i++) if (MOOD[i].name == name) { line_face *const F = &ln->face; const real lid = opt(o, S_lid, M_(MOOD[i].lid)), size = opt(o, S_size, M_(MOOD[i].size));
        F->lidL.to = opt(o, S_lidL, lid); F->lidR.to = opt(o, S_lidR, lid); F->low.to = opt(o, S_low, M_(MOOD[i].low)); F->slant.to = opt(o, S_slant, M_(MOOD[i].slant)); F->sizeL.to = opt(o, S_sizeL, size); F->sizeR.to = opt(o, S_sizeR, size); F->smile.to = opt(o, S_smile, M_(MOOD[i].smile)); F->deep.to = opt(o, S_deep, M_(MOOD[i].deep)); F->open.to = opt(o, S_open, M_(MOOD[i].open)); F->pr.to = opt(o, S_pr, M_(MOOD[i].pr)); return; }
    line_break("mood");
}
void man_put(hand *h, line_val at, line_val o) { const line_val was = h->at; v_keep(at); h->at = at; v_drop(was); h->world = opt(o, S_world, 0) != 0; h->open.to = opt(o, S_open, h->open.to); h->point.to = opt(o, S_point, h->point.to); h->a.to = opt(o, S_a, h->a.to); h->bend.to = opt(o, S_bend, h->bend.to); }
void man_free(hand *h) { v_drop(h->at); h->at.t = T_UNDEF; h->open.to = R_(.25); h->point.to = 0; h->x.w = h->y.w = 13; h->x.z = h->y.z = R_(.5); }
void man_jump(real v) { ln->him.vy = -v; ln->him.up = true; ln->him.tall.v += 3; }
void man_place(real x) { line_him *const him = &ln->him; him->x = x; him->v = him->y = him->vy = 0; him->up = false; for (int i = 0; i < 2; i++) { foot *const f = &ln->ft[i]; f->x = x + f->side * 17; f->y = 0; f->down = true; f->p = 1; hand *const h = &ln->h[i]; h->x.x = x + h->side * 40; h->y.x = 60; h->x.v = h->y.v = 0; } }
void man_mount(node *n) { line_him *const him = &ln->him; const real y = floor_(him->x) + him->y; him->perch = n; settle(n); const real d = n->crest.x - him->x; him->x += d; for (int i = 0; i < 2; i++) ln->ft[i].x += d; him->y = least(-1, y - n->crest.y); him->up = true; }
void man_unmount(void) { line_him *const him = &ln->him; if (!him->perch) return; const real y = floor_(him->x) + him->y; him->perch = NULL; him->y = least(-1, y - line_ground(him->x)); him->up = true; }
spring *man_spring(real x, real w, real z) { if (ln->nl >= LOOSE) { line_break("springs"); return NULL; } spring *const s = &ln->loose[ln->nl++]; if (ln->nl > ln->most_loose) ln->most_loose = ln->nl; *s = spr(x, w, z); return s; }
void man_turn(node *n) { ln->him.be = n; ln->him.beq = man_spring(0, 15, R_(.55)); if (ln->him.beq) ln->him.beq->to = 1; }
line_cut *man_snap(real x) { ln->cut.x = x; ln->cut.gap = spr(2, 14, R_(.5)); ln->cut.droop = spr(0, 7, R_(.45)); ln->is_cut = true; return &ln->cut; }

/* ---------- walking: a planted foot stays where it is; the other swings over in an arc; his hips sink into every step and spring out of it ---------- */
static void walk(real dt) {
    line_him *const him = &ln->him; foot *const FT = ln->ft; him->v += cl(him->go - him->v, -700 * dt, 700 * dt); if (him->go == 0 && ABS(him->v) < 6) him->v = 0; him->x += him->v * dt;
    const real z = cl(him->size.x, R_(.2), 3), sp = ABS(him->v) / z; for (int i = 0; i < 2; i++) if (FT[i].down) FT[i].x += him->v * dt * (1 - 1 / z);   /* a planted foot stands still on the screen, whatever size he is */
    const real dir = him->v != 0 ? sign(him->v) : him->dir, stride = 42 + sp * R_(.2), T = most(R_(.2), stride / most(40, sp)) / him->pace;
    if (him->hover) { him->y = him->hover->x; for (int i = 0; i < 2; i++) { foot *const f = &FT[i]; f->x = him->x + f->side * 11; f->y = him->y + 8; f->tip.to = R_(.7); f->down = true; f->p = 1; } return; }
    if (him->up) {
        him->vy += 2400 * dt; him->y += him->vy * dt;
        if (him->y >= 0) { him->hip.v -= him->vy * R_(.34); man_push(him->x, him->vy * R_(.5), 26); him->tall.v -= him->vy * R_(.006); him->y = him->vy = 0; him->up = false; for (int i = 0; i < 2; i++) { foot *const f = &FT[i]; f->x = him->x + f->side * 17; f->y = 0; f->down = true; f->p = 1; f->tip.to = 0; } }
        else for (int i = 0; i < 2; i++) { foot *const f = &FT[i]; f->x = him->x + f->side * (10 + least(10, ABS(him->vy) * R_(.02))); f->y = him->y + 6; f->tip.to = R_(.5); } return;
    }
    foot *f = !FT[0].down ? &FT[0] : !FT[1].down ? &FT[1] : NULL;
    if (f) {
        f->p = least(1, f->p + dt / (T * R_(.92))); const real e = f->p < R_(.5) ? 2 * f->p * f->p : 1 - 2 * sq(1 - f->p); f->to = him->x + him->v / z * T * (1 - f->p) + (sp > 8 ? dir * stride * R_(.52) : f->side * 17); f->x = mx(f->from, f->to, e); f->y = -(sp > 8 ? 20 + sp * R_(.06) : 10) * SIN(PI_ * POW(f->p, R_(.8))); f->tip.to = sp > 8 ? mx(R_(.75), -R_(.55), sm(f->p * R_(1.25))) : 0;
        if (f->p >= 1) { f->down = true; f->y = 0; f->tip.to = 0; f->tip.v = 8; him->hip.v -= (50 + sp * R_(1.15)) * him->bounce; him->tall.v -= (R_(1.2) + sp * R_(.012)) * him->bounce; man_push(f->x, 60 + sp * R_(.5), 14); }
    } else {
        foot *const back = (FT[1].x - FT[0].x) * dir < 0 ? &FT[1] : &FT[0]; f = NULL; if (sp > 8) { if ((him->x - back->x) * dir > stride * R_(.36)) f = back; } else for (int i = 1; i >= 0; i--) if (ABS(FT[i].x - him->x - FT[i].side * 17) > 5) f = &FT[i];
        if (f) { f->down = false; f->p = 0; f->from = f->x; him->hip.v += (30 + sp * R_(.8)) * him->bounce; }
    }
}

/* ---------- his whole shape for this moment ---------- */
#ifdef LINE_WHOLE
enum { BENT = 16 };                                         /* how his back bends, worked out in so many places */
#else
enum { BENT = 0 };
#endif
typedef struct { real bx, by, h, w, c, s, len, b, cq, sq; real bent[BENT + 1][2]; } self;   /* from his own measures to the screen: tall and wide squash him, lean turns him, and his top trails behind his hips; his back bends like a hose, more towards the top; his eyes turn with it and stay round */
static self local(void) {
    const line_him *const him = &ln->him; self l; l.bx = him->x + him->hx.x; l.by = (floor_(ln->ft[0].x) + floor_(ln->ft[1].x)) / 2 + him->y - most(12, him->hip.x - him->crouch.x * 30);
    l.h = him->tall.x * (1 - R_(.16) * him->crouch.x) * K; l.w = him->wide.x / SQRT(most(R_(.5), him->tall.x)) * K; l.c = COS(him->lean.x); l.s = SIN(him->lean.x); l.len = TRUNK * l.h; l.b = cl(him->top.x / 72, -R_(1.9), R_(1.9)); l.cq = COS(l.b); l.sq = SIN(l.b);
#ifdef LINE_WHOLE
    { const real dc = COS(l.b / BENT), ds = SIN(l.b / BENT); real c = 1, z = 0; for (int i = 0; i <= BENT; i++) { l.bent[i][0] = c; l.bent[i][1] = z; const real n = c * dc - z * ds; z = z * dc + c * ds; c = n; } }
#endif
    return l;
}
static pt at(const self *l, real u, real v) {
    const real k = c1(-v / TRUNK), over = -v * l->h - k * l->len, q = l->b * k; real cq = l->cq, s = l->sq; if (k < 1) {
#ifdef LINE_WHOLE
        const real z = k * BENT; const int i = (int)z; cq = mx(l->bent[i][0], l->bent[i + 1][0], z - (real)i); s = mx(l->bent[i][1], l->bent[i + 1][1], z - (real)i); (void)q;
#else
        cq = COS(q); s = SIN(q);
#endif
    } const bool straight = ABS(l->b) < R_(.01);
    const real x = (straight ? 0 : l->len / l->b * (1 - cq)) + u * l->w * cq + over * s, y = -((straight ? l->len * k : l->len / l->b * s) + over * cq) + u * l->w * s; return P(l->bx + x * l->c - y * l->s, l->by + x * l->s + y * l->c);
}
static void add_(pt p) { if (ln->nb < BODY) ln->body[ln->nb++] = p; else line_break("body"); }
static void adds(const pt *p, int n, bool back) { for (int i = 0; i < n; i++) add_(p[back ? n - 1 - i : i]); }
static int curve(const pt *p, int n, int m, pt *o) {        /* a smooth curve through them, m steps from one to the next */
    int c = 0; for (int i = 0; i < n - 1; i++) { const pt a = p[i ? i - 1 : 0], b = p[i], d = p[i + 1], e = p[i + 2 < n ? i + 2 : n - 1]; for (int k = 0; k < m; k++) { const real q = (real)k / (real)m, q2 = q * q, q3 = q2 * q; o[c++] = P(R_(.5) * (2 * b.x + (d.x - a.x) * q + (2 * a.x - 5 * b.x + 4 * d.x - e.x) * q2 + (3 * b.x - a.x - 3 * d.x + e.x) * q3), R_(.5) * (2 * b.y + (d.y - a.y) * q + (2 * a.y - 5 * b.y + 4 * d.y - e.y) * q2 + (3 * b.y - a.y - 3 * d.y + e.y) * q3)); } } o[c++] = p[n - 1]; return c;
}
enum { HOSE = 13 };
static void hose(pt a, pt b, real len, real side, pt *o) {  /* a limb is a piece of hose: it bows out as far as it is too long for the way it has to go */
    const real dx = b.x - a.x, dy = b.y - a.y, h = hyp(dx, dy), d = h != 0 ? h : 1, k = SQRT(most(0, len * len - d * d)) * R_(.62) * side; const pt c = P((a.x + b.x) / 2 - dy / d * k, (a.y + b.y) / 2 + dx / d * k);
    for (int i = 0; i < HOSE; i++) { const real q = (real)i / (HOSE - 1), u = 1 - q; o[i] = P(u * u * a.x + 2 * u * q * c.x + q * q * b.x, u * u * a.y + 2 * u * q * c.y + q * q * b.y); }
}
typedef struct { real c, s, dc, ds; } turner; static turner turner_(real a, real by) { const turner t = { COS(a), SIN(a), COS(by), SIN(by) }; return t; } static void next(turner *t) { const real c = t->c * t->dc - t->s * t->ds; t->s = t->s * t->dc + t->c * t->ds; t->c = c; }   /* round a circle in even steps, without a sine for each */
typedef struct { pt start, ankle, p[26]; int n; } shoe_t;
static void shoe(const foot *f, bool first, shoe_t *o) {    /* the foot: a loop that starts at the side the stroke comes from and ends at the ankle, or the other way round */
    const real d = ln->him.turn.x, a = f->tip.x * (d < 0 ? -1 : 1), c = COS(a), s = SIN(a), x0 = f->x + f->kx.x, y0 = floor_(f->x) + f->y + f->ky.x - ABS(s) * 11; pt ring[19]; turner t = turner_(0, TAU_ / 18);
    for (int i = 0; i < 19; i++, next(&t)) { const real X = t.c, Y = t.s, x = X * 14 + d * 6 + (X * d > 0 ? d * R_(1.5) : 0), y = Y > R_(1e-12) ? -1 : -1 + Y * (8 + X * d * 2); ring[i] = P(x0 + x * c - y * s, y0 + x * s + y * c); }
    o->ankle = P(x0 - d * 3 * c + 9 * s, y0 - d * 3 * s - 9 * c); o->start = ring[first ? 9 : 0]; int n = 0; if (first) { for (int i = 9; i < 18; i++) o->p[n++] = ring[i]; for (int i = 0; i < 10; i++) o->p[n++] = ring[i]; for (int i = 9; i < 14; i++) o->p[n++] = ring[i]; } else { for (int i = 0; i < 19; i++) o->p[n++] = ring[i]; for (int i = 18; i >= 14; i--) o->p[n++] = ring[i]; } o->p[n++] = o->ankle; o->n = n;
}
static void fingers(void) { for (int i = 0; i < 53; i++) { const real f = -PI_ + (real)i / 52 * TAU_, away = ABS(ATAN2(SIN(f), COS(f))); ln->fin[i].away = away; ln->fin[i].fin = POW(R_(.5) + R_(.5) * COS(f * R_(4.4)), R_(.75)); ln->fin[i].reach = sm((R_(2.35) - away) / R_(.3)); } }
static void hand_out(pt w, const hand *h, real dir) {       /* w: the wrist; dir: which way the hand goes on. Closed: a round fist. Open: four fingers. point: one long finger */
    const real r = HAND * (1 + R_(.18) * h->open.x), o = sm((h->open.x - R_(.3)) / R_(.5)), p = c1(h->point.x), x = w.x + COS(dir) * r * R_(.9), y = w.y + SIN(dir) * r * R_(.9); turner t = turner_(dir + PI_, TAU_ / 52);
    for (int i = 0; i < 53; i++, next(&t)) { const fin_t *const f = &ln->fin[i]; real k = 1 + o * f->reach * (f->fin * R_(.95) - R_(.22)); if (p > 0) k = mx(k, f->away < R_(.42) ? 1 + R_(1.75) * (1 - sq(f->away / R_(.42))) : R_(.95), p); add_(P(x + t.c * r * k, y + t.s * r * k)); }
}
static void arm(const self *l, int i) {
    const hand *const h = &ln->h[i]; const pt sh = at(l, h->side * 24, -40), hd = P(h->x.x, h->y.x); pt a[HOSE]; hose(sh, hd, ARM, h->bend.x, a); const real dir = ATAN2(a[12].y - a[10].y, a[12].x - a[10].x) + h->a.x; adds(a, HOSE, false); const int n0 = ln->nb; hand_out(hd, h, dir);
    if (h->hold && h->hold->k.x > R_(.02) && !ln->broken) { pt rest[26]; memcpy(rest, &ln->body[n0 + 27], sizeof rest); ln->nb = n0 + 27; const pt p = ln->body[n0 + 26]; to_body = true; node_out(h->hold, p.x, p.y, true); to_body = false; add_(p); adds(rest, 26, false); } adds(a, HOSE, true);
}
static void eye_ring(const self *l, int which, pt *ring, eye *e) {   /* round, with a lid that is the ring itself pressed down; the ring starts at his mouth and ends at his cheek */
    const line_face *const F = &ln->face; const real side = which ? 1 : -1, size = (which ? F->sizeR : F->sizeL).x, tn = ln->him.turn.x, r = EYE * size, near = 1 + R_(.1) * tn * side, cx = side * 17 + tn * 5, cy = -TRUNK, sl = F->slant.x, low = c1(F->low.x), L = cl((which ? F->lidR : F->lidL).x, 0, R_(.8)); turner t = turner_(PI_ / 2, -side * TAU_ * R_(1.125) / 42);
    for (int i = 0; i < 43; i++, next(&t)) { const real x = t.c * r * near, up = -r * (1 - R_(1.62) * L) - sl * x * side * R_(.62) * (1 - L * R_(.5)), dn = r * (1 - R_(.3) * low), a = most(-r, up), b = most(a + R_(1.2), dn); ring[i] = at(l, cx + x, cy + cl(t.s * r, least(a, b), b)); }
    const real k = R_(.46) * r, py = cl(F->py.x * k, -r + most(0, R_(1.62) * L * r) + 5, r * (1 - R_(.3) * low) - 5); e->pupil = at(l, cx + F->px.x * k * near, cy + (L < R_(.7) ? py : r * R_(.5))); e->shut = ln->blink > 0 || L > R_(.7); e->glad = low > R_(.5); e->a = at(l, cx - 9, cy + 2); e->b = at(l, cx + 9, cy + 2); e->m = at(l, cx, cy + (low > R_(.5) ? -9 : 7)); e->r = R_(8.4) * F->pr.x * size;
}

/* the stroke itself, point after point */
static pt last_; static int cut_far, cut_from;
static void put_(pt p) {
    if (to_body) { add_(p); return; }
    if (cut_far) { const line_cut *const c = &ln->cut; const real far = (real)cut_far, beyond = (p.x - c->x) * far, f = beyond > 0 ? c1(1 - beyond / (R_(H_) - ABS(c->x))) : c1(1 + beyond / 46); if (beyond > 0) { p.y += c->droop.x * f * f; p.x += far * c->gap.x * f * f; } else { p.y += c->droop.x * R_(.3) * f * f; p.x -= far * c->gap.x * R_(.5) * f * f; } if (cut_from < 0 && (cut_far > 0 ? p.x > c->x : p.x >= c->x - c->gap.x * R_(.5) - 1)) cut_from = ln->npts; }
    last_ = p; if (ln->npts >= POINTS) { line_break("points"); return; }
#ifdef LINE_EXACT
    ln->exact[ln->npts] = p;
#endif
    ln->pts[ln->npts][0] = (int16_t)(cl(p.x, -900, 900) * 16); ln->pts[ln->npts][1] = (int16_t)(cl(p.y, -900, 900) * 16); if (++ln->npts > ln->most_pts) ln->most_pts = ln->npts;
}
static void body_out(void) { for (int i = 0; i < ln->nb; i++) put_(ln->body[i]); }
static node *row[PROPS]; static int rows_, row_at;
static void row_of(int which) {                             /* the things to one side of him (or all: 0), from left to right */
    rows_ = row_at = 0; for (int i = 0; i < ln->np; i++) { node *const n = ln->props[i]; if (n->k.x <= R_(.02) || (which < 0 && !(n->x < ln->him.x)) || (which > 0 && !(n->x >= ln->him.x))) continue; int k = rows_++; while (k && row[k - 1]->x > n->x) { row[k] = row[k - 1]; k--; } row[k] = n; }
}
static void ground_out(pt p) { while (row_at < rows_ && row[row_at]->x <= p.x) { node *const n = row[row_at++]; const real y = line_ground(n->x); put_(P(n->x > -R_(H_) ? n->x : n->x - 60, y)); node_out(n, n->x, y, true); } put_(p); }
static void row_end(void) { while (row_at < rows_) { node *const n = row[row_at++]; node_out(n, n->x, line_ground(n->x), true); } }
static void whole(void) { row_of(0); for (int i = 0; i < LN; i++) { const real x = -R_(H_) + (real)i * DX; ground_out(P(x, ground_at(i))); } row_end(); }
static void rim(int s, pt ft, real x0, real x1_) {          /* the ground up to his foot: it peels off the floor with the foot. x0, x1_: where he begins and ends when he is pulled flat */
    const line_him *const him = &ln->him; const real z0 = him->size.x, x1 = him->x + (ft.x - him->x) * z0, y1 = floor_(him->x) + (ft.y - floor_(him->x)) * z0, off = y1 - line_ground(x1), wide = 16 * z0 + least(70, ABS(off)) * R_(1.1); row_of(s);
    for (int i = 0; i < LN; i++) { const real x = -R_(H_) + (real)i * DX; if ((s < 0 ? x < x1 - 1 : x > x1 + 1) && !(s < 0 ? x > x0 : x < x1_)) { const real z = ABS(x - x1) / wide; ground_out(P(x, ground_at(i) + (z < 4 ? off * EXP(-z * z) : 0))); } } row_end();
}
#ifdef LINE_EXACT
enum { ROUND = 16 };
#else
enum { ROUND = 4 };                                         /* that way is outside the glass: a few steps do */
#endif
static void skies(void) {                                   /* what hangs in the sky: past the right rim the stroke runs on, round the outside, and comes in again from above */
    air *l[AIRS]; int n = 0; for (int i = 0; i < ln->na; i++) { air *const a = &ln->airs[i]; if (a->gone || !(a->y.x > -290)) continue; int k = n++; while (k && l[k - 1]->x < a->x) { l[k] = l[k - 1]; k--; } l[k] = a; } if (!n) return; real a0 = ATAN2(last_.y, last_.x);
    for (int q = 0; q < n; q++) { const air *const a = l[q]; const line_glyph *const g = a->g; const int16_t *const p = vm_points(g); const real a1 = ATAN2(-190, a->x), k = a->k.x, c = COS(a->sway.x), s = SIN(a->sway.x); for (int i = 0; i <= ROUND; i++) { const real w = mx(a0, a1, (real)i / ROUND); put_(P(COS(w) * 205, SIN(w) * 205)); } a0 = a1; put_(P(a->x, -205));
        int t = 0; real wx = 0, wy = 0; if (g->set != 'S') { for (int i = 1; i < g->n; i++) if (p[2 * i + 1] < p[2 * t + 1]) t = i; wx = R_(p[2 * t]) / 32; wy = R_(p[2 * t + 1]) / 32; if (g->set == 'A') for (int i = 0; i < g->eyes; i++) mark_(a->x + (g->eye[2 * i] - wx) * k, a->y.x + (g->eye[2 * i + 1] - wy) * k, R_(3.2), false); }
        for (int i = 0, m = g->set == 'S' ? g->n : g->n + (t ? 0 : 0); i < m; i++) { int j = t + i; if (j >= g->n) j = j - g->n + 1; const real u = (R_(p[2 * j]) / 32 - wx) * k, v = (R_(p[2 * j + 1]) / 32 - wy) * k; put_(P(a->x + u * c - v * s, a->y.x + u * s + v * c)); } put_(P(a->x, -205)); }
}
static void stroke(void) {
    line_him *const him = &ln->him; const line_face *const F = &ln->face; const real d = him->turn.x; self l = local(); ln->nm = ln->nb = ln->npts = ln->neyes = 0; ln->split = -1; cut_far = 0; cut_from = -1; ln->seen = true;
    if (!him->on) { whole(); skies(); ln->eyes = P(him->x, GY); return; }
    shoe_t A, B; shoe(&ln->ft[0], true, &A); shoe(&ln->ft[1], false, &B); const real hw = 9 * (1 - R_(.7) * c1(ABS(him->v) / 60)), sx = d * 5; pt q[4], o[24], leg[2][HOSE], side[2][19], top[2][5], ring[43]; int m;
    for (int i = 0; i < 2; i++) { const real s = i ? 1 : -1; q[0] = at(&l, s * hw, 0); q[1] = at(&l, s * 21, -5); q[2] = at(&l, s * 27, -21); q[3] = at(&l, s * 24, -40); curve(q, 4, 6, side[i]); q[0] = q[3]; q[1] = at(&l, s * (25 + (d * s > 0 ? R_(1.5) : 0)) + d * R_(4.6), -R_(50.5)); curve(q, 2, 4, top[i]); hose((i ? &B : &A)->ankle, at(&l, s * hw, 0), LEG * most(R_(.75), him->tall.x), d + (1 - ABS(d)) * s * R_(.7), leg[i]); }
    adds(A.p, A.n, false); adds(leg[0] + 1, HOSE - 1, false); adds(side[0] + 1, 18, false); arm(&l, 0); adds(top[0] + 1, 4, false);
    eye_ring(&l, 0, ring, &ln->eye[0]); { const pt a = ln->body[ln->nb - 1]; for (int i = 1; i <= 3; i++) add_(mid(a, ring[42], (real)i / 4)); }
    int hat = -1; if (him->hat && him->hat->k.x > R_(.02)) { const pt b = at(&l, d * 5, -(TRUNK + EYE * R_(1.02))); real e = R_(1e18); for (int i = 0; i < 43; i++) { const real f = hyp(ring[42 - i].x - b.x, ring[42 - i].y - b.y); if (f < e - R_(.01)) { e = f; hat = i; } } him->hat->rot.to = cl(him->top.x / 72, -R_(1.9), R_(1.9)) + him->lean.x; for (int i = 0; i < 43; i++) { add_(ring[42 - i]); if (i == hat) { to_body = true; node_out(him->hat, b.x, b.y, true); to_body = false; add_(ring[42 - i]); } } } else adds(ring, 43, true);
    /* his mouth is the piece of the stroke between his eyes: it hangs down as a smile, or bows up, and opens as a loop */
    const real dp = most(2, F->deep.x), op = most(0, F->open.x), curl = F->smile.x < 0 ? F->smile.x * dp * R_(.75) : F->smile.x * dp * R_(.45);
    for (int i = 1; i < 24; i++) { const real w = (real)i / 12 - 1, y0 = -TRUNK + EYE + 2, y = y0 + dp * (1 - sq(sq(w))) + curl * (1 - w * w); add_(at(&l, sx + w * 17, y)); if (i == 12 && op > R_(.05)) { turner t = turner_(-PI_ / 2, TAU_ / 20); for (int j = 1; j <= 20; j++) { next(&t); add_(at(&l, sx + t.c * R_(7.5) * op, y + R_(7.5) * op + t.s * R_(7.5) * op)); } } }
    eye_ring(&l, 1, ring, &ln->eye[1]); adds(ring, 43, false); for (int i = 1; i <= 3; i++) add_(mid(ring[42], top[1][4], (real)i / 4)); adds(top[1], 5, true); arm(&l, 1); adds(side[1], 18, true);
    q[0] = at(&l, hw, 0); q[1] = at(&l, 0, 3); q[2] = at(&l, -hw, 0); m = curve(q, 3, 6, o); adds(o + 1, m - 1, false); adds(o, m - 1, true); adds(leg[1], HOSE - 1, true); adds(B.p, B.n, true); ln->neyes = 2; if (ln->nb > ln->most_body) ln->most_body = ln->nb;
    const real z = him->size.x, fy = floor_(him->x); const pt e0 = at(&l, 0, -TRUNK); ln->eyes = P(him->x + (e0.x - him->x) * z, fy + (e0.y - fy) * z);
    pt sA = A.start, sB = B.start; if (ABS(z - 1) > R_(.002)) { const pt c = P(him->x, fy); for (int i = 0; i < ln->nb; i++) ln->body[i] = mid(c, ln->body[i], z); for (int i = 0; i < 2; i++) { eye *const e = &ln->eye[i]; e->pupil = mid(c, e->pupil, z); e->a = mid(c, e->a, z); e->b = mid(c, e->b, z); e->m = mid(c, e->m, z); e->r = most(R_(1.7), e->r * z); } sA = mid(c, sA, z); sB = mid(c, sB, z); }
    if (him->be && him->beq && him->beq->x > R_(.002)) {    /* turned into something else: every point of him goes to its own place on the other drawing */
        const real w = him->beq->x; const int n = ln->nb, m0 = ln->nm; to_body = true; node_out(him->be, him->x, floor_(him->x) + him->y, true); to_body = false; const int k = ln->nb - n; if (ln->nb > ln->most_body) ln->most_body = ln->nb; pt *const p = &ln->body[n], *const b = ln->body;
        const mark none = { him->be->crest.x, him->be->crest.y, 0, false }, s0 = ln->nm > m0 ? ln->marks[m0] : none, s1 = ln->nm > m0 + 1 ? ln->marks[m0 + 1] : s0; ln->nm = m0; real T = 0; for (int i = 1; i < k; i++) T += hyp(p[i].x - p[i - 1].x, p[i].y - p[i - 1].y);
        if (w > R_(.985)) { memmove(b, p, (size_t)k * sizeof *p); ln->nb = k; } else { int j = 0; real a = 0, g = k > 1 ? hyp(p[1].x - p[0].x, p[1].y - p[0].y) : 0; for (int i = 0; i < n; i++) { const real u = T * (real)i / (real)(n - 1); while (j < k - 2 && a + g < u) { a += g; j++; g = hyp(p[j + 1].x - p[j].x, p[j + 1].y - p[j].y); } b[i] = mid(b[i], mid(p[j], p[j + 1], (u - a) / (g != 0 ? g : 1)), w); } ln->nb = n; }
        for (int i = 0; i < 2; i++) { eye *const e = &ln->eye[i]; const mark *const s = i ? &s1 : &s0; const real c = c1(w); e->pupil = mid(e->pupil, P(s->x, s->y), c); e->r = mx(e->r, s->r, c); if (w > R_(.5)) { e->glad = false; e->shut = ln->blink > 0; e->a = P(e->pupil.x - 4, e->pupil.y); e->b = P(e->pupil.x + 4, e->pupil.y); e->m = e->pupil; } }
    }
    if (him->perch) { whole(); skies(); return; }
    real x0 = R_(1e9), x1 = -R_(1e9); const real fl = him->flat.x; if (ABS(fl) > R_(.001)) {   /* pulled straight: every point goes to its own place on a flat line */
        const real a = least(sA.x, him->x - 20) - 62 * c1(fl), b = most(sB.x, him->x + 20) + 62 * c1(fl); for (int i = 0; i < ln->nb; i++) { const real x = mx(a, b, (real)i / (real)(ln->nb - 1)); ln->body[i] = mid(ln->body[i], P(x, line_ground(x)), fl); }
        for (int i = 0; i < 2; i++) { eye *const e = &ln->eye[i]; const real x = him->x + (i ? 24 : -24); e->pupil = mid(e->pupil, P(x + F->px.x * 4, line_ground(x) - 1), c1(fl)); if (fl > R_(.5)) { e->shut = ln->blink > 0; e->glad = false; e->a = P(e->pupil.x - 8, e->pupil.y); e->b = P(e->pupil.x + 8, e->pupil.y); e->m = e->pupil; } } if (fl > R_(.5)) { x0 = a; x1 = b; } }
    const int far = !ln->is_cut ? 0 : ln->cut.x > him->x ? 1 : -1; cut_far = far < 0 ? far : 0; rim(-1, A.start, x0, x1); cut_far = 0; body_out(); cut_far = far > 0 ? far : 0; rim(1, B.start, x0, x1); cut_far = 0; ln->split = cut_from; skies();
}

/* ---------- the sky and the weather ---------- */
air *man_sky(int name, real x, char set, real y, real k) { const line_glyph *const g = vm_glyph(set, name); if (!g || ln->na >= AIRS) { line_break("sky"); return NULL; } air *const a = &ln->airs[ln->na++]; a->g = g; a->x = x; a->vx = 0; a->k = spr(k, 12, R_(.5)); a->y = spr(-300, 7, R_(.5)); a->sway = spr(0, 3, R_(.1)); a->y.to = y; a->sway.v = R_(.5); a->gone = false; return a; }
void man_dash(real x, real y, real vx, real vy, real life) { if (ln->nf < FXS) { const dash f = { x, y, vx, vy, life, 0 }; ln->fx[ln->nf++] = f; } if (ln->nf > ln->most_fx) ln->most_fx = ln->nf; }
void man_burst(real x, real y, int n, real v, real a0, real a1, real r, real life) { for (int i = 0; i < n; i++) { const real a = mx(a0, a1, n > 1 ? (real)i / (real)(n - 1) : R_(.5)), c = COS(a), s = SIN(a); man_dash(x + c * r, y + s * r, c * v, s * v, life); } }
static void fall(real dt) {
    const int k = ln->weather; ln->drops += dt * (k == S_wind ? 5 : k == S_rain ? 16 : 9);
    while (ln->drops > 1) { ln->drops--; if (k == S_rain) { const real x = line_rnd(-170, 190), y = line_rnd(-190, -40); man_dash(x, y, -40, 520, R_(.34)); } else if (k == S_snow) { flake f = { line_rnd(-180, 190), -185, 0, 0 }; f.a = line_rnd(0, 6); f.v = line_rnd(34, 60); if (ln->nfl < FLAKES) ln->flakes[ln->nfl++] = f; } else { const real y = line_rnd(-120, 60), vy = line_rnd(-20, 20); man_dash(-190, y, 560, vy, R_(.5)); } }
}

/* ---------- moving things along: animals waddle, round things roll ---------- */
static void carry(node *n, real dt, bool root) {
    if (root && n->dy.x > 0) { n->dy.x = 0; if (n->dy.v > 0) n->dy.v *= -R_(.35); }   /* it lands on the ground and does not go through it */
    if (root && n->goal == n->goal) { const real d = n->goal - n->x, s = n->speed != 0 ? n->speed : 90; n->vx += cl((ABS(d) < 3 ? 0 : sign(d) * least(s, ABS(d) * 6)) - n->vx, -900 * dt, 900 * dt); n->x += n->vx * dt; if (ABS(d) < 3 && ABS(n->vx) < 8) { n->goal = R_(NAN); n->vx = 0; }
        if (n->g->set == 'A' && !n->glide) { n->gait += ABS(n->vx) * dt / (18 + 14 * n->k.x); const real w = SIN(n->gait * PI_), m = c1(ABS(n->vx) / 60); n->rot.to = w * R_(.09) * m; n->dy.to = -ABS(w) * 9 * m * n->k.x; n->dy.w = 26; } }
    if (n->roll) { n->rot.x += n->vx * dt / (50 * n->k.x); n->rot.to = n->rot.x; n->rot.v = 0; } for (int i = 0; i < n->nk; i++) carry(n->kid[i], dt, false);
}
static void pan(real dx) {
    line_him *const him = &ln->him; him->x -= dx; for (int i = 0; i < 2; i++) { ln->ft[i].x -= dx; ln->ft[i].from -= dx; ln->h[i].x.x -= dx; } for (int i = 0; i < ln->np; i++) { ln->props[i]->x -= dx; ln->props[i]->goal -= dx; } for (int i = 0; i < ln->nf; i++) ln->fx[i].x -= dx; if (him->perch) him->perch->crest.x -= dx;
}

/* three shapes of the same piece of line: a round hill that breathes, the animal sunk into the ground up to its belly, the animal. hm: how high the hill is; bx, by: the animal's back; head, all: how much of its head and of the rest is out */
typedef struct { bool hill; real a, z, high, low; const int16_t *g; int n; } hill_side;
static pt hill_at(const hill_side *h, int i) { if (!h->hill) return P(R_(h->g[2 * i]) / 32, least(0, R_(h->g[2 * i + 1]) / 32 + h->low)); if (!i || i == h->n - 1) return P(0, 0); if (i == 1) return P(h->a, 0); if (i == h->n - 2) return P(h->z, 0); const real q = (real)(i - 2) / 40; return P(mx(h->a, h->z, q), -POW(most(0, SIN(PI_ * q)), R_(.75)) * h->high); }
static void hill(real dt) {
    node *const n = ln->hill.n; if ((ln->hill.due -= dt) > R_(1e-6)) return; ln->hill.due += R_(1) / 60; ln->hill.t += R_(1) / 60; const real all = c1(ln->hill.all->x), high = ln->hill.hm * (1 + SIN(ln->hill.t * R_(2.6)) * R_(.05) * (1 - all)), q = cl(ln->hill.head->x, 0, R_(1.05)); n->low = 30 * (1 - all);
    const hill_side s[2] = { { true, ln->hill.a, ln->hill.z, high, 0, NULL, 45 }, { false, 0, 0, 0, n->low, vm_points(n->g), n->g->n } };
    for (int k = 0; k < 2; k++) { real T = 0; pt a = hill_at(&s[k], 0), b; for (int i = 1; i < s[k].n; i++, a = b) { b = hill_at(&s[k], i); T += hyp(b.x - a.x, b.y - a.y); } int j = 0; real L = 0; a = hill_at(&s[k], 0); b = hill_at(&s[k], 1); real g = hyp(b.x - a.x, b.y - a.y); for (int i = 0; i < HILL; i++) { const real w = T * (real)i / (HILL - 1); while (j < s[k].n - 2 && L + g < w) { L += g; j++; a = b; b = hill_at(&s[k], j + 1); g = hyp(b.x - a.x, b.y - a.y); } const pt p = mid(a, b, (w - L) / (g != 0 ? g : 1)); ln->hill.g[i] = k ? mid(ln->hill.g[i], p, q) : p; } }
    n->seat = P(ln->hill.bx, mx(-high, ln->hill.by + n->low, q)); n->has_seat = true;
}
void man_hump(node *n, real hm, real bx, real by, spring *head, spring *all) { ln->hill.n = n; n->hill = true; ln->hill.hm = hm; ln->hill.bx = bx; ln->hill.by = by; ln->hill.head = head; ln->hill.all = all; ln->hill.a = n->g->left * R_(.95); ln->hill.z = n->g->right * R_(.95); ln->hill.t = ln->hill.due = 0; hill(0); }

/* ---------- a moment ---------- */
static void one(real dt) {
    line_him *const him = &ln->him; ln->t += dt; vm_work(dt); if (ln->broken) return; swing(dt); node *const p0 = him->perch; const real was = p0 ? p0->crest.x : 0;
    for (int i = 0; i < ln->na; i++) { air *const a = &ln->airs[i]; a->x += a->vx * dt; if (!(ABS(a->x) < 300)) a->gone = true; } for (int i = 0; i < ln->np; i++) { carry(ln->props[i], dt, true); if (ln->props[i]->hill) hill(dt); } for (int i = 0; i < 2; i++) if (ln->h[i].hold) carry(ln->h[i].hold, dt, false);
    walk(dt); if (him->perch) { settle(him->perch); const real dx = him->perch->crest.x - was; him->x += dx; ln->ft[0].x += dx; ln->ft[1].x += dx; }
    if (ln->cam == ln->cam) { const real e = him->x - ln->cam; if (e * him->dir > 0) pan(e * least(1, dt * 7)); } if (ln->weather) fall(dt);
    { int m = 0; for (int i = 0; i < ln->nfl; i++) { flake f = ln->flakes[i]; f.y += f.v * dt; f.a += dt; f.x += SIN(f.a) * 12 * dt; if (f.y < line_ground(cl(f.x, -180, 180)) - 4) ln->flakes[m++] = f; } ln->nfl = m; }
    const real sp = him->v, k = c1(ABS(sp) / 110), dir = sp != 0 ? sign(sp) : him->dir; foot *const FT = ln->ft; const bool you = ln->look.t == T_STR;
    him->turn.to = him->dir * (you && ABS(sp) < 8 ? R_(.25) : 1); him->hx.to = ((FT[0].x + FT[1].x) / 2 - him->x) * R_(.35) * (him->up ? 0 : 1);
    him->hip.to = HIP + ((!FT[0].down || !FT[1].down) && k > R_(.1) ? 5 * k : 0) * him->bounce; him->top.to = him->push == him->push ? him->push : -dir * 5 * k + SIN((FT[0].x - FT[1].x) / 40) * 7 * k; him->tall.to = 1 + him->stretch; him->wide.to = 1 + him->puff;
    const self l = local(); for (int i = 0; i < 2; i++) { hand *const h = &ln->h[i]; const pt sh = at(&l, h->side * 24, -40); pt p = sh;   /* at a walk his arms swing against his legs and drag behind */
        if (h->at.t > T_NULL) { if (!vm_point(h->at, &sh, &p)) return; if (h->world) { const real z = him->size.x, y0 = floor_(him->x); p = P(him->x + (p.x - him->x) / z, y0 + (p.y - y0) / z); } }
        else { const foot *const f = &FT[h->side < 0 ? 1 : 0]; const real s = cl((f->x - him->x) / 30, -R_(1.3), R_(1.3)) * k, out = most(0, s * h->side); p = P(sh.x + h->side * (mx(17, 9, k) + out * 40 - most(0, -s * h->side) * 5), sh.y + mx(56, 58, k) - out * out * (h->side == dir ? 34 : 16)); h->bend.to = k > R_(.1) ? -dir : -h->side; } h->x.to = p.x; h->y.to = p.y; h->a.to = 0; }
    for (int i = 0; i < ln->cores; i++) go(ln->core[i].s, dt); for (int i = 0; i < ln->nn; i++) { node *const n = &ln->nodes[i]; go(&n->k, dt); go(&n->dx, dt); go(&n->dy, dt); go(&n->rot, dt); go(&n->flip, dt); go(&n->tall, dt); } for (int i = 0; i < ln->na; i++) { air *const a = &ln->airs[i]; go(&a->k, dt); go(&a->y, dt); go(&a->sway, dt); } for (int i = 0; i < ln->nl; i++) go(&ln->loose[i], dt); if (ln->is_cut) { go(&ln->cut.gap, dt); go(&ln->cut.droop, dt); }
    for (int i = 0; i < 2; i++) { hand *const h = &ln->h[i]; const pt sh = at(&l, h->side * 24, -40); const real dx = h->x.x - sh.x, dy = h->y.x - sh.y, d = hyp(dx, dy), far = ARM * R_(1.35) * (h->len != 0 ? h->len : 1); if (d > far) { h->x.x = sh.x + dx / d * far; h->y.x = sh.y + dy / d * far; } }
    const pt e = ln->seen ? ln->eyes : P(him->x, 0); pt q = P(dir, R_(.12)); if (you) q = P(0, 0); else if (ln->look.t > T_NULL) { pt p; if (!vm_point(ln->look, NULL, &p)) return; const real dx = p.x - e.x, dy = p.y - e.y, h = hyp(dx, dy), d = h != 0 ? h : 1; q = P(dx / d, dy / d); } ln->face.px.to = q.x; ln->face.py.to = q.y;
    if (ln->t > ln->blink_at) { ln->blink_at = ln->t + line_rnd(R_(1.6), R_(4.2)); if (!him->stare) ln->blink = R_(.11); } ln->blink -= dt;
    { int m = 0; for (int i = 0; i < ln->nf; i++) { dash f = ln->fx[i]; f.age += dt; f.x += f.vx * dt; f.y += f.vy * dt; f.vx *= 1 - 6 * dt; f.vy *= 1 - 6 * dt; if (f.age < f.life) ln->fx[m++] = f; } ln->nf = m; }
}

/* ---------- the page's side ---------- */
static void core(spring *s, real x, real w, real z) { *s = spr(x, w, z); if (ln->cores < CORES) { ln->core[ln->cores].s = s; ln->core[ln->cores].x = x; ln->core[ln->cores].w = w; ln->core[ln->cores++].z = z; } }
static void born(void) {
    line_him *const h = &ln->him; core(&h->turn, 1, 9, R_(.8)); core(&h->size, 1, 9, R_(.5)); core(&h->hip, HIP, 18, R_(.26)); core(&h->hx, 0, 14, R_(.5)); core(&h->top, 0, R_(10.5), R_(.26)); core(&h->tall, 1, 16, R_(.26)); core(&h->wide, 1, 15, R_(.4)); core(&h->crouch, 0, 12, R_(.55)); core(&h->flat, 0, 15, R_(.5)); core(&h->lean, 0, 10, R_(.5));
    for (int i = 0; i < 2; i++) { foot *const f = &ln->ft[i]; hand *const a = &ln->h[i]; const real s = f->side = a->side = i ? 1 : -1; f->down = true; f->p = 1; core(&f->tip, 0, 20, R_(.6)); core(&f->kx, 0, 24, R_(.5)); core(&f->ky, 0, 24, R_(.5)); core(&a->x, s * 40, 13, R_(.5)); core(&a->y, 60, 13, R_(.5)); core(&a->open, R_(.25), 18, R_(.6)); core(&a->point, 0, 18, R_(.7)); core(&a->a, 0, 12, R_(.6)); core(&a->bend, s, 12, R_(.7)); }
    line_face *const F = &ln->face; core(&F->lidL, 0, 26, R_(.8)); core(&F->lidR, 0, 26, R_(.8)); core(&F->low, 0, 22, R_(.7)); core(&F->slant, 0, 18, R_(.5)); core(&F->sizeL, 1, 16, R_(.4)); core(&F->sizeR, 1, 16, R_(.4)); core(&F->smile, R_(.3), 16, R_(.5)); core(&F->deep, 10, 16, R_(.55)); core(&F->open, 0, 20, R_(.5)); core(&F->px, 0, 20, R_(.8)); core(&F->py, 0, 20, R_(.8)); core(&F->pr, 1, 18, R_(.5)); core(&ln->shake, 0, 44, R_(.14)); core(&ln->drop, 0, 5, 1); fingers(); for (int i = 1; i < 64; i++) ln->roots[i] = (uint16_t)(65535 / sqrtf((float)i + .5f)); ln->blink_at = R_(1.5);
}
static void fresh(void) {                                   /* before a story: nobody and nothing there, the line at rest */
    line_him *const him = &ln->him; vm_reset(); ln->np = ln->nn = ln->na = ln->nl = ln->nf = ln->nfl = ln->nm = 0; ln->is_cut = false; ln->weather = 0; ln->cam = R_(NAN); ln->wide = R_(LINE_WIDE); ln->now = -1; ln->hill.n = NULL; ln->broken = NULL; ln->late = 0;
    him->hover = him->beq = NULL; him->perch = him->hat = him->be = NULL; him->on = true; him->go = 0; him->pace = him->bounce = him->dir = 1; him->push = R_(NAN); him->stretch = him->puff = 0; him->stare = false;
    for (int i = 0; i < ln->cores; i++) { spring *const s = ln->core[i].s; s->x = s->to = ln->core[i].x; s->v = 0; s->w = ln->core[i].w; s->z = ln->core[i].z; } for (int i = 0; i < 2; i++) { ln->h[i].len = 1; ln->h[i].hold = NULL; man_free(&ln->h[i]); ln->h[i].world = false; }
    memset(ln->D, 0, sizeof ln->D); memset(ln->V, 0, sizeof ln->V); const line_val none = { T_UNDEF, 0, { .i = 0 } }; man_mood(S_jaunty, none); man_place(-240);
}
bool line_open(bool light) {
    if (ln) return true; ln = TAKE(sizeof *ln); if (!ln) return false; ln->hz = light ? LINE_HZ_SMALL : LINE_HZ; ln->heap_size = 12 * 1024 * (sizeof(void *) / 4);
    ln->heap = TAKE(ln->heap_size); ln->pts = TAKE_FAST(POINTS * sizeof ln->pts[0]); ln->cover = TAKE_FAST(360 * CHUNK); if (!ln->heap || !ln->pts || !ln->cover) { line_close(); return false; }
    for (int i = 0; i < BANDS; i++) { ln->was[i][0] = ln->band[i][0] = 400; ln->was[i][1] = ln->band[i][1] = -1; } born(); fresh(); return true;
}
void line_close(void) { if (!ln) return; LEAVE(ln->cover); LEAVE(ln->pts); LEAVE(ln->heap); LEAVE(ln); ln = NULL; }
void line_story(void) {
    if (!ln) return; for (int i = 0; i < 3; i++) { fresh(); if (line_poem(0) && !ln->broken) { vm_story(); if (!ln->broken) return; } }
}
bool line_step(float dt) { if (!ln) return false; const int was = ln->now; ln->rest += least(R_(dt), R_(.1)); const real h = R_(1) / (real)ln->hz; while (ln->rest >= h && !ln->broken) { ln->rest -= h; one(h); } return ln->now != was || ln->broken; }
bool line_over(void) { return !ln || ln->broken || !ln->nj; }
const char *line_words(void) { return ln && ln->now >= 0 && ln->now < ln->nlines ? ln->line[ln->now].text : NULL; }

/* ---------- the picture: short pieces of line with round ends, laid over each other so that where two meet nothing shows ---------- */
static void band(int x0, int y0, int x1, int y1, int r) { const int a = (x0 < x1 ? x0 : x1) - r, b = (x0 < x1 ? x1 : x0) + r; int i = ((y0 < y1 ? y0 : y1) - r) / 16 / BAND, j = ((y0 < y1 ? y1 : y0) + r) / 16 / BAND; if (i < 0) i = 0; if (j >= BANDS) j = BANDS - 1; for (; i <= j; i++) { if (a >> 4 < ln->band[i][0]) ln->band[i][0] = (int16_t)(a >> 4); if (b >> 4 > ln->band[i][1]) ln->band[i][1] = (int16_t)(b >> 4); } }
static int ox, oy;                                          /* the middle of the page, with what shakes and drops it, in 16ths */
static void more(pt a, pt b, real r) { if (ln->nmore >= MORE) return; const bar q = { (int16_t)(ox + (int)(a.x * 16)), (int16_t)(oy + (int)(a.y * 16)), (int16_t)(ox + (int)(b.x * 16)), (int16_t)(oy + (int)(b.y * 16)), (int16_t)(r * 16 + R_(.5)) }; ln->more[ln->nmore++] = q; band(q.x0, q.y0, q.x1, q.y1, q.r + 16); }
static void bow(pt a, pt m, pt b, real r) { pt p = a; for (int i = 1; i <= 5; i++) { const real q = (real)i / 5, u = 1 - q; const pt n = P(u * u * a.x + 2 * u * q * m.x + q * q * b.x, u * u * a.y + 2 * u * q * m.y + q * q * b.y); more(p, n, r); p = n; } }
#ifdef LINE_WHOLE
enum { CLOSE = 26 };
#else
enum { CLOSE = 14 };
#endif
int line_shape(line_area *out) {
    if (!ln) return 0; stroke(); ox = 180 * 16 + (int)(ln->shake.x * R_(.4) * 16); oy = 180 * 16 + (int)(cl(ln->shake.x + ln->drop.x, -600, 600) * 16); ln->nmore = 0; memcpy(ln->was, ln->band, sizeof ln->was); for (int i = 0; i < BANDS; i++) { ln->band[i][0] = 400; ln->band[i][1] = -1; }
    const real w = ln->wide / 2; const int r = (int)(w * 16) + 16; int m = 0;   /* points that lie on each other are one */
    for (int i = 0; i < ln->npts; i++) { const int x = ox + ln->pts[i][0], y = oy + ln->pts[i][1]; if (m && i != ln->split && i < ln->npts - 1 && abs(x - ln->pts[m - 1][0]) + abs(y - ln->pts[m - 1][1]) < CLOSE) continue; if (i == ln->split) ln->split = m;
        if (m > 1 && m != ln->split && m - 1 != ln->split && y == ln->pts[m - 1][1] && y == ln->pts[m - 2][1] && x > ln->pts[m - 1][0] && ln->pts[m - 1][0] > ln->pts[m - 2][0]) m--;   /* the line at rest is one long piece */
        ln->pts[m][0] = (int16_t)x; ln->pts[m][1] = (int16_t)y; if (m && m != ln->split) band(ln->pts[m - 1][0], ln->pts[m - 1][1], x, y, r); m++; } ln->npts = m;
    for (int i = 0; i < ln->neyes; i++) { const eye *const e = &ln->eye[i]; if (e->shut || e->glad) bow(e->a, e->m, e->b, w); else more(e->pupil, e->pupil, e->r); }
    for (int i = 0; i < ln->nm; i++) { const mark *const k = &ln->marks[i]; if (k->shut) bow(P(k->x - 4, k->y), P(k->x, k->y + 3), P(k->x + 4, k->y), R_(1.5)); else more(P(k->x, k->y), P(k->x, k->y), k->r); } for (int i = 0; i < ln->nfl; i++) { const pt p = P(ln->flakes[i].x, ln->flakes[i].y); more(p, p, R_(2.4)); }
    for (int i = 0; i < ln->nf; i++) { const dash *const f = &ln->fx[i]; const real s = 1 - f->age / f->life; more(P(f->x, f->y), P(f->x - f->vx * R_(.035) * s, f->y - f->vy * R_(.035) * s), 2 * least(1, s * 2)); }
    int n = 0; for (int i = 0; i < BANDS; i++) { int a = ln->band[i][0] < ln->was[i][0] ? ln->band[i][0] : ln->was[i][0], b = ln->band[i][1] > ln->was[i][1] ? ln->band[i][1] : ln->was[i][1]; if (a < 0) a = 0; if (b > 359) b = 359; if (a > b) continue; const line_area q = { (int16_t)a, (int16_t)(i * BAND), (int16_t)b, (int16_t)(i * BAND + BAND - 1) }; out[n++] = q; } return n;
}
/* how much of each dot a piece covers, 0 to 16, where that is more than what is there already. Whole numbers only: the small chip has no others in its hardware */
static void FAST_CODE lay(uint8_t *cover, int X1, int Y1, int X2, int Y2, int ax, int ay, int bx, int by, int r) {
    int x1 = ((ax < bx ? ax : bx) - r - 8) >> 4, x2 = ((ax < bx ? bx : ax) + r + 8) >> 4, y1 = ((ay < by ? ay : by) - r - 8) >> 4, y2 = ((ay < by ? by : ay) + r + 8) >> 4; if (x1 < X1) x1 = X1; if (x2 > X2) x2 = X2; if (y1 < Y1) y1 = Y1; if (y2 > Y2) y2 = Y2; if (x1 > x2 || y1 > y2) return;
    const int dx = bx - ax, dy = by - ay, L = dx * dx + dy * dy, out = r + 8, out2 = out * out, in = r > 8 ? r - 8 : 0, in2 = in * in, k2 = 32768 / (r ? r : 1), rr = r * r; int far = 0; uint32_t inv = 0; if (L) { const int z = (31 - __builtin_clz((unsigned)L)) & ~1; inv = ((uint32_t)ln->roots[z > 4 ? L >> (z - 4) : L << (4 - z)] << 2) >> (z / 2); far = (int)((uint32_t)out * (((uint32_t)L >> (z / 2)) * (inv << (z / 2) >> 8) >> 8)) + out * 2; }
    for (int y = y1; y <= y2; y++) {
        uint8_t *c = cover + (y - Y1) * 360 + x1; const int py = y * 16 + 8 - ay, qy = py - dy; int px = x1 * 16 + 8 - ax, dot = px * dx + py * dy, cross = px * dy - py * dx;
        for (int x = x1; x <= x2; x++, c++, px += 16, dot += 16 * dx, cross += 16 * dy) {
            if (*c == 16) continue; int v;
            if (dot > 0 && dot < L) { const int a = cross < 0 ? -cross : cross; if (a >= far) continue; v = out - (int)((uint32_t)a * inv >> 16); }
            else { const int qx = dot <= 0 ? px : px - dx, q = dot <= 0 ? py : qy, d2 = qx * qx + q * q; if (d2 >= out2) continue; v = d2 <= in2 ? 16 : 8 - ((d2 - rr) * k2 >> 16); }
            if (v > *c) *c = (uint8_t)(v > 16 ? 16 : v);
        }
    }
}
enum { NEAR = 300 };
void FAST_CODE line_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2, const uint16_t *ink) {
    if (!ln) return; const int r = (int)(ln->wide * 8); uint16_t near[NEAR]; int n = 0; const int top = y1 * 16 - r - 8, foot = y2 * 16 + 24 + r;
    for (int i = 1; i < ln->npts; i++) { const int a = ln->pts[i - 1][1], b = ln->pts[i][1]; if ((a < top && b < top) || (a > foot && b > foot) || i == ln->split) continue; if (n < NEAR) near[n] = (uint16_t)i; n++; } const bool all = n > NEAR; if (all) n = ln->npts - 1;   /* what comes near this part at all */
    for (int a = y1; a <= y2; a += CHUNK) {
        const int b = a + CHUNK - 1 < y2 ? a + CHUNK - 1 : y2, lo = a * 16 - r - 8, hi = b * 16 + 24 + r; memset(ln->cover, 0, (size_t)(360 * (b - a + 1)));
        for (int k = 0; k < n; k++) { const int i = all ? k + 1 : near[k]; const int16_t *const p = ln->pts[i - 1], *const q = ln->pts[i]; if ((p[1] < lo && q[1] < lo) || (p[1] > hi && q[1] > hi) || i == ln->split) continue; lay(ln->cover, x1, a, x2, b, p[0], p[1], q[0], q[1], r); }
        for (int i = 0; i < ln->nmore; i++) { const bar *const m = &ln->more[i]; lay(ln->cover, x1, a, x2, b, m->x0, m->y0, m->x1, m->y1, m->r); }
        for (int y = a; y <= b; y++) { const uint8_t *const c = ln->cover + (y - a) * 360; uint16_t *const o = px + (y - y1) * stride - x1; for (int x = x1; x <= x2; x++) { if (!(x & 3)) while (x + 3 <= x2 && !*(const uint32_t *)(const void *)(c + x)) x += 4; if (x <= x2 && c[x]) o[x] = ink[c[x]]; } }
    }
}
int line_rows(const char *s, int (*width)(const char *s, int n), int at[3]) {
    float room[3]; for (int i = 0; i < 3; i++) { const float y = LINE_WORDS_Y + i * LINE_WORDS_ROW + 8; room[i] = 2 * sqrtf(180 * 180 - y * y) - 2 * LINE_WORDS_EDGE; } const int n = (int)strlen(s); at[0] = at[1] = at[2] = 0; if ((float)width(s, n) <= room[0]) return 1;
    int cut[24], c = 0; for (int i = 0; i < n && c < 24; i++) if (s[i] == ' ') cut[c++] = i;
    for (int rows = 2; rows <= LINE_WORDS_MOST; rows++) { float best = 1.0001f; for (int i = 0; i < c; i++) for (int j = rows == 3 ? i + 1 : i; j < (rows == 3 ? c : i + 1); j++) { float m = (float)width(s, cut[i]) / room[0]; const float a = (float)width(s + cut[i] + 1, (rows == 3 ? cut[j] : n) - cut[i] - 1) / room[1]; if (a > m) m = a; if (rows == 3) { const float b = (float)width(s + cut[j] + 1, n - cut[j] - 1) / room[2]; if (b > m) m = b; } if (m < best) { best = m; at[1] = cut[i] + 1; at[2] = rows == 3 ? cut[j] + 1 : 0; } } if (at[1]) return rows; } return 0;
}
