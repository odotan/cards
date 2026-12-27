/*
 * line_vm.c - plays the acting of the fellow who is one line.
 *
 * What happens in his stories is written once, in the app's shared/line-story.js. tools/line_data.mjs makes small steps of it
 * (core/line_data.h), and this goes through them: numbers, lists, objects, functions that keep what was around them, and functions that
 * stop for a while (yield) and go on later. It knows him, his things and the few words the stories use, and nothing else on Jonemo: the
 * steps are in the program itself, never read from anywhere, and there is no way from here to a phrase, a seed or the settings.
 */
#include <string.h>
#include "line_in.h"
#define LINE_DATA_HERE
#include "line_data.h"

/* ---------- memory: one piece, cut up; what is given back is used again for the same size ---------- */
typedef struct { uint16_t ref, n, cap; uint8_t cut, x; } head;   /* n: how many are in it, cap: how many could be; cut: its size */
typedef struct { head h; line_val v[]; } arr;               /* a list; an object, each with its name; what a function keeps (v[0]: the function) */
typedef struct frame { head h; uint32_t at; uint16_t fn; uint8_t sp, over; line_val keep, sub, v[]; } frame;   /* a function at work */
typedef struct line_job { head h; line_val gen, test; real wait, since; bool done; } job;
#define GRAIN (2 * sizeof(void *))
static const line_val NONE = { T_UNDEF, 0, { .i = 0 } };
static void *grab(size_t n) {
    const size_t c = (n + GRAIN - 1) / GRAIN; void *p; const int most = (int)(sizeof ln->spare / sizeof ln->spare[0]);
    if (c < (size_t)most && ln->spare[c]) { p = ln->spare[c]; ln->spare[c] = *(void **)p; }
    else { if (ln->heap_at + c * GRAIN > ln->heap_size) { line_break("memory"); return NULL; } p = ln->heap + ln->heap_at; ln->heap_at += c * GRAIN; if (ln->heap_at > ln->heap_most) ln->heap_most = ln->heap_at; }
    memset(p, 0, n); ((head *)p)->ref = 1; ((head *)p)->cut = c < (size_t)most ? (uint8_t)c : 0; return p;
}
static void give(void *p) { const int c = ((head *)p)->cut; if (!c) return; *(void **)p = ln->spare[c]; ln->spare[c] = p; }
void v_keep(line_val v) { if (v.t >= T_ARR) ((head *)v.p)->ref++; }
void v_drop(line_val v) {
    if (v.t < T_ARR) return; head *const h = v.p; if (--h->ref) return;
    if (v.t == T_GEN) { frame *const f = v.p; const int n = LINE_FN[f->fn].locals + f->sp; v_drop(f->keep); v_drop(f->sub); for (int i = 0; i < n; i++) v_drop(f->v[i]); }
    else if (v.t == T_JOB) { job *const j = v.p; v_drop(j->gen); v_drop(j->test); } else { arr *const a = v.p; for (int i = 0; i < h->n; i++) v_drop(a->v[i]); }
    give(h);
}
static line_val keep(line_val v) { v_keep(v); return v; }
line_val v_num(real f) { line_val v = { T_NUM, 0, { .f = f } }; return v; }
line_val v_str(int i) { line_val v = { T_STR, 0, { .i = i } }; return v; }
line_val v_bool(bool b) { line_val v = { T_BOOL, 0, { .i = b } }; return v; }
line_val v_ptr(int t, void *p) { line_val v = { (uint8_t)(p ? t : T_NULL), 0, { .p = p } }; return v; }
real v_real(line_val v) { return v.t == T_NUM ? v.f : v.t == T_BOOL ? (real)v.i : v.t == T_NULL ? 0 : (real)NAN; }
bool v_true(line_val v) { return v.t == T_NUM ? v.f != 0 && v.f == v.f : v.t == T_BOOL || v.t == T_STR ? v.i != 0 : v.t > T_BOOL; }
static bool same(line_val a, line_val b) { return a.t == b.t && (a.t == T_NUM ? a.f == b.f : a.t <= T_NULL ? true : a.t < T_HIM ? a.i == b.i : a.p == b.p); }
static line_val list(int t, int n, int room) { arr *const a = grab(sizeof(arr) + (size_t)(n + room) * sizeof(line_val)); if (!a) return NONE; a->h.n = (uint16_t)n; a->h.cap = (uint16_t)(n + room); return v_ptr(t, a); }
static line_val pair(pt p) { const line_val l = list(T_ARR, 2, 0); if (l.t == T_ARR) { ((arr *)l.p)->v[0] = v_num(p.x); ((arr *)l.p)->v[1] = v_num(p.y); } return l; }

/* ---------- lists and objects ---------- */
int vm_len(line_val l) { switch (l.t) { case T_ARR: return ((head *)l.p)->n; case T_SARR: return LINE_S[l.i].k; case T_HANDS: case T_FEET: return 2; case T_PROPS: return ln->np; case T_AIRS: return ln->na; case T_KIDS: return ((node *)l.p)->nk; } return 0; }
line_val vm_at(line_val l, int i) {
    if (i < 0 || i >= vm_len(l)) return NONE;
    switch (l.t) { case T_ARR: { line_val v = keep(((arr *)l.p)->v[i]); return v; } case T_SARR: { line_val v = LINE_S[l.i + 1 + i]; v.k = 0; return v; } case T_HANDS: return v_ptr(T_HAND, &ln->h[i]); case T_FEET: return v_ptr(T_FOOT, &ln->ft[i]); case T_PROPS: return v_ptr(T_NODE, ln->props[i]); case T_AIRS: return v_ptr(T_AIR, &ln->airs[i]); case T_KIDS: return v_ptr(T_NODE, ((node *)l.p)->kid[i]); } return NONE;
}
static bool add_to(line_val l, line_val v) {                /* v is kept */
    if (l.t == T_KIDS) { node *const n = l.p; if (v.t != T_NODE || n->nk >= 6) { line_break("kids"); return false; } n->kid[n->nk++] = v.p; return true; }
    if (l.t != T_ARR) { line_break("push"); return false; } arr *const a = l.p; if (a->h.n >= a->h.cap) { line_break("list"); return false; } a->v[a->h.n++] = keep(v); return true;
}
static bool has_in(line_val l, line_val v) { for (int i = 0, n = vm_len(l); i < n; i++) { const line_val q = vm_at(l, i); const bool y = same(q, v); v_drop(q); if (y) return true; } return false; }

/* the names inside him, his hands, a thing...: where each is, and what kind of thing it is */
enum { K_NUM, K_OPT, K_BOOL, K_SPRING, K_NODE, K_LOOSE, K_FLAG };   /* OPT: a number, or undefined; LOOSE: a spring somewhere else, or null */
typedef struct { uint16_t name, off; uint8_t kind; } part;
#define P(t, n, k) { S_##n, offsetof(t, n), k }
static const part HIM[] = { P(line_him, x, K_NUM), P(line_him, y, K_NUM), P(line_him, v, K_NUM), P(line_him, go, K_NUM), P(line_him, dir, K_NUM), P(line_him, push, K_OPT), P(line_him, stretch, K_NUM), P(line_him, puff, K_NUM), P(line_him, pace, K_NUM), P(line_him, bounce, K_NUM), P(line_him, up, K_BOOL), P(line_him, on, K_BOOL), P(line_him, stare, K_BOOL),
    P(line_him, size, K_SPRING), P(line_him, hx, K_SPRING), P(line_him, top, K_SPRING), P(line_him, tall, K_SPRING), P(line_him, crouch, K_SPRING), P(line_him, flat, K_SPRING), P(line_him, lean, K_SPRING), P(line_him, hover, K_LOOSE), P(line_him, hat, K_NODE), { 0 } };
static const part FACE[] = { P(line_face, open, K_SPRING), P(line_face, deep, K_SPRING), { 0 } };
static const part HAND[] = { P(hand, x, K_SPRING), P(hand, y, K_SPRING), P(hand, bend, K_SPRING), P(hand, open, K_SPRING), P(hand, side, K_NUM), P(hand, len, K_NUM), P(hand, hold, K_NODE), { 0 } };
static const part FOOT[] = { P(foot, kx, K_SPRING), P(foot, ky, K_SPRING), P(foot, x, K_NUM), { 0 } };
static const part SPRING[] = { P(spring, to, K_NUM), P(spring, x, K_NUM), P(spring, v, K_NUM), P(spring, w, K_NUM), P(spring, z, K_NUM), { 0 } };
static const part NODE[] = { P(node, x, K_NUM), P(node, k, K_SPRING), P(node, dy, K_SPRING), P(node, rot, K_SPRING), P(node, tall, K_SPRING), P(node, flip, K_SPRING), P(node, dx, K_SPRING), P(node, goal, K_OPT), P(node, speed, K_NUM), P(node, vx, K_NUM), P(node, sleep, K_BOOL), P(node, wink, K_BOOL), P(node, blind, K_BOOL), P(node, glide, K_BOOL), P(node, roll, K_BOOL), P(node, load, K_NODE), P(node, want, K_NODE), P(node, got, K_NODE), { 0 } };
static const part AIR[] = { P(air, x, K_NUM), P(air, vx, K_NUM), P(air, k, K_SPRING), P(air, y, K_SPRING), P(air, sway, K_SPRING), { 0 } };
static const part CUT[] = { P(line_cut, x, K_NUM), P(line_cut, gap, K_SPRING), P(line_cut, droop, K_SPRING), { 0 } };
static const part *parts_of(int t) { switch (t) { case T_HIM: return HIM; case T_FACE: return FACE; case T_HAND: return HAND; case T_FOOT: return FOOT; case T_SPRING: return SPRING; case T_NODE: return NODE; case T_AIR: return AIR; case T_CUT: return CUT; } return NULL; }

line_val vm_get(line_val o, int name) {
    const part *q = parts_of(o.t); if (q) for (; q->name || q->off; q++) if (q->name == name) { char *const p = (char *)o.p + q->off;
        switch (q->kind) { case K_NUM: return v_num(*(real *)p); case K_OPT: return *(real *)p == *(real *)p ? v_num(*(real *)p) : NONE; case K_BOOL: return v_bool(*(bool *)p); case K_SPRING: return v_ptr(T_SPRING, p); case K_LOOSE: return v_ptr(T_SPRING, *(void **)p); case K_NODE: return v_ptr(T_NODE, *(void **)p); } }
    switch (o.t) {
    case T_OBJ: { arr *const a = o.p; for (int i = 0; i < a->h.n; i++) if (a->v[i].k == name) { line_val v = keep(a->v[i]); v.k = 0; return v; } return NONE; }
    case T_SOBJ: for (int i = 1; i <= LINE_S[o.i].k; i++) if (LINE_S[o.i + i].k == name) { line_val v = LINE_S[o.i + i]; v.k = 0; return v; } return NONE;
    case T_ARR: case T_SARR: case T_KIDS: case T_PROPS: if (name == S_length) return v_num((real)vm_len(o)); break;
    case T_HIM: if (name == S_be) return v_ptr(T_BE, ln->him.be); break;
    case T_BE: if (name == S_n) return v_ptr(T_NODE, ln->him.be); if (name == S_q) return v_ptr(T_SPRING, ln->him.beq); break;
    case T_HAND: if (name == S_at) return keep(((hand *)o.p)->at); break;
    case T_NODE: { node *const n = o.p; if (name == S_kids) return v_ptr(T_KIDS, n); if (name == S_crest) return pair(n->crest); if (name == S_name) return v_str(n->g->name); if (name == S_set) return v_str(n->g->set == 'A' ? S_A : n->g->set == 'T' ? S_T : S_H); break; }
    case T_JOB: if (name == S_done) return v_bool(((job *)o.p)->done); break;
    case T_LINE: if (name == S_cut) return v_ptr(T_CUT, ln->is_cut ? &ln->cut : NULL); break;
    case T_W: if (name == S_t) return v_num(ln->t); if (name == S_airs) return v_ptr(T_AIRS, ln); if (name == S_drop) return v_ptr(T_SPRING, &ln->drop); if (name == S_cast) return keep(ln->cast); if (name == S_kind) return v_str(ln->kind); break;
    }
    line_break(vm_word(name)); return NONE;
}
bool vm_set(line_val o, int name, line_val v) {             /* v is kept */
    const part *q = parts_of(o.t); if (q) for (; q->name || q->off; q++) if (q->name == name) { char *const p = (char *)o.p + q->off;
        switch (q->kind) { case K_NUM: case K_OPT: *(real *)p = v_real(v); return true; case K_BOOL: *(bool *)p = v_true(v); return true; case K_LOOSE: if (v.t == T_SPRING || v.t == T_NULL) { *(void **)p = v.t == T_NULL ? NULL : v.p; return true; } break; case K_NODE: if (v.t == T_NODE || v.t == T_NULL) { *(void **)p = v.t == T_NULL ? NULL : v.p; return true; } break; } line_break(vm_word(name)); return false; }
    switch (o.t) {
    case T_OBJ: { arr *const a = o.p; v_keep(v); v.k = (uint16_t)name; for (int i = 0; i < a->h.n; i++) if (a->v[i].k == name) { const line_val was = a->v[i]; a->v[i] = v; v_drop(was); return true; } if (a->h.n >= a->h.cap) { v_drop(v); line_break("object"); return false; } a->v[a->h.n++] = v; return true; }
    case T_HIM: if (name == S_be && v.t == T_NULL) { ln->him.be = NULL; return true; } break;
    case T_NODE: { node *const n = o.p; pt p; if (name == S_kids && !vm_len(v)) { n->nk = 0; return true; } if (name == S_at) { n->at_top = v.t == T_STR; return n->at_top || vm_point(v, NULL, &n->at); } if (name == S_seat && vm_point(v, NULL, &p)) { n->seat = p; n->has_seat = true; return true; } break; }
    case T_JOB: if (name == S_done) { ((job *)o.p)->done = v_true(v); return true; } break;
    case T_LINE: if (name == S_cut && v.t == T_NULL) { ln->is_cut = false; return true; } break;
    case T_W: if (name == S_weather) { ln->weather = v.t == T_STR ? (uint16_t)v.i : 0; return true; } if (name == S_cam) { ln->cam = v.t == T_NULL ? (real)NAN : v_real(v); return true; } if (name == S_wide) { ln->wide = v_real(v); return true; } break;
    }
    line_break(vm_word(name)); return false;
}

/* ---------- what the stories can ask for ---------- */
typedef const line_val *args;
static real nr(args a, int n, int i, real d) { return i < n && a[i].t != T_UNDEF ? v_real(a[i]) : d; }
static int st(args a, int n, int i) { return i < n && a[i].t == T_STR ? a[i].i : 0; }
static char set_of(int s) { return s == S_T ? 'T' : s == S_A ? 'A' : s == S_H ? 'H' : 'S'; }
#define ARG(i, tt) (n > (i) && a[i].t == (tt))
#define N_(f) static line_val n_##f(args a __attribute__((unused)), int n __attribute__((unused)))
#define NEED(c) if (!(c)) { line_break(__func__); return NONE; }
N_(push) { man_push(nr(a, n, 0, 0), nr(a, n, 1, 0), nr(a, n, 2, 16)); return NONE; }
N_(ground) { return v_num(line_ground(nr(a, n, 0, 0))); }
N_(mood) { man_mood(st(a, n, 0), n > 1 ? a[1] : NONE); return NONE; }
N_(see) { const line_val was = ln->look; ln->look = n ? keep(a[0]) : NONE; v_drop(was); return NONE; }
N_(put) { NEED(ARG(0, T_HAND)) man_put(a[0].p, a[1], n > 2 ? a[2] : NONE); return NONE; }
N_(free) { NEED(ARG(0, T_HAND)) man_free(a[0].p); return NONE; }
N_(jump) { man_jump(nr(a, n, 0, 0)); return NONE; }
N_(run) { NEED(ARG(0, T_GEN)) job *const j = grab(sizeof(job)); if (!j) return NONE; if (ln->nj >= JOBS) { give(j); line_break("jobs"); return NONE; } j->gen = keep(a[0]); j->test = NONE; j->h.ref = 2; ln->jobs[ln->nj++] = j; if (ln->nj > ln->most_jobs) ln->most_jobs = ln->nj; return v_ptr(T_JOB, j); }
N_(say) { return NONE; }                                    /* his small sounds are the web preview's */
N_(dash) { man_dash(nr(a, n, 0, 0), nr(a, n, 1, 0), nr(a, n, 2, 0), nr(a, n, 3, 0), nr(a, n, 4, (real).3)); return NONE; }
N_(burst) { man_burst(nr(a, n, 0, 0), nr(a, n, 1, 0), (int)nr(a, n, 2, 0), nr(a, n, 3, 0), nr(a, n, 4, -PI_), nr(a, n, 5, 0), nr(a, n, 6, 0), nr(a, n, 7, (real).28)); return NONE; }
N_(spring) { return v_ptr(T_SPRING, man_spring(nr(a, n, 0, 0), nr(a, n, 1, 0), nr(a, n, 2, 0))); }
N_(place) { man_place(nr(a, n, 0, 0)); return NONE; }
N_(node) { return v_ptr(T_NODE, man_node(set_of(st(a, n, 0)), st(a, n, 1), nr(a, n, 2, 0), nr(a, n, 3, 0), n > 4 ? a[4] : NONE)); }
N_(mount) { NEED(ARG(0, T_NODE)) man_mount(a[0].p); return NONE; }
N_(unmount) { man_unmount(); return NONE; }
N_(cl) { return v_num(cl(nr(a, n, 0, 0), nr(a, n, 1, 0), nr(a, n, 2, 1))); }
N_(mx) { return v_num(mx(nr(a, n, 0, 0), nr(a, n, 1, 0), nr(a, n, 2, 0))); }
N_(rnd) { return v_num(line_rnd(nr(a, n, 0, 0), nr(a, n, 1, 0))); }
N_(add) { NEED(ARG(0, T_NODE)) if (ln->np >= PROPS) line_break("props"); else ln->props[ln->np++] = a[0].p; if (ln->np > ln->most_props) ln->most_props = ln->np; return NONE; }
N_(bye) { for (int i = 0; n && i < ln->np; i++) if (ln->props[i] == a[0].p) { memmove(&ln->props[i], &ln->props[i + 1], (size_t)(--ln->np - i) * sizeof ln->props[0]); break; } return NONE; }
N_(clear) { ln->np = 0; return NONE; }
N_(has) { for (int i = 0; n && i < ln->np; i++) if (ln->props[i] == a[0].p) return v_bool(true); return v_bool(false); }
N_(turn) { NEED(ARG(0, T_NODE)) man_turn(a[0].p); return NONE; }
N_(hump) { NEED(ARG(0, T_NODE) && ARG(4, T_SPRING) && ARG(5, T_SPRING)) man_hump(a[0].p, v_real(a[1]), v_real(a[2]), v_real(a[3]), a[4].p, a[5].p); return NONE; }
N_(snap) { return v_ptr(T_CUT, man_snap(nr(a, n, 0, 0))); }
N_(lineAt) { const int i = (int)nr(a, n, 0, -1); ln->now = i; if (i < 0 || i >= ln->nlines) return v_ptr(T_NULL, NULL); const line_val o = list(T_OBJ, 0, 3); if (o.t != T_OBJ) return NONE; vm_set(o, S_act, v_str(ln->line[i].act)); vm_set(o, S_way, v_num(ln->line[i].way)); vm_set(o, S_hold, v_num(ln->line[i].hold)); return o; }
N_(pick) { return line_pick(n ? a[0] : NONE); }
static line_val without(line_val l, args no, int n) { const int m = vm_len(l); const line_val o = list(T_ARR, 0, m); if (o.t != T_ARR) return NONE; for (int i = 0; i < m; i++) { const line_val v = vm_at(l, i); bool out = false; for (int k = 0; k < n; k++) out |= same(v, no[k]); if (!out) add_to(o, v); v_drop(v); } return o; }
N_(but) { NEED(n) return without(a[0], a + 1, n - 1); }
N_(keys) { NEED(ARG(0, T_SOBJ)) const int m = LINE_S[a[0].i].k; const line_val o = list(T_ARR, 0, m); for (int i = 0; i < m && o.t == T_ARR; i++) add_to(o, v_str(LINE_S[a[0].i + 1 + i].k)); return o; }
static line_val any(line_val l, args a, int n) { const line_val q = without(l, a, n), v = line_pick(q); v_drop(q); return v; }
N_(anyThing) { return any(vm_things(), a, n); }
N_(anyAnimal) { return any(vm_animals(), a, n); }
N_(W_sky) { const int s = st(a, n, 0); return v_ptr(T_AIR, man_sky(s, nr(a, n, 1, 84), n > 2 ? set_of(st(a, n, 2)) : 'S', nr(a, n, 3, s == S_rainbow ? -178 : -160), nr(a, n, 4, 1))); }
N_(W_blink) { ln->blink = nr(a, n, 0, (real).11); return NONE; }
N_(G_spot) { const line_glyph *const g = vm_glyph('A', st(a, n, 0)); NEED(g) const int i = (int)nr(a, n, 1, 1); if (i == 1) { const line_val l = list(T_ARR, 0, g->eyes); for (int k = 0; k < g->eyes && l.t == T_ARR; k++) { const pt e = { g->eye[2 * k], g->eye[2 * k + 1] }; const line_val p = pair(e); add_to(l, p); v_drop(p); } return l; } const real *const p = i == 2 ? g->top : g->back; const pt q = { p[0], p[1] }; return pair(q); }
N_(G_high) { const line_glyph *const g = vm_glyph(set_of(st(a, n, 0)), st(a, n, 1)); NEED(g) return v_num(g->high); }
N_(G_left) { const line_glyph *const g = vm_glyph(set_of(st(a, n, 0)), st(a, n, 1)); NEED(g) return v_num(g->left); }
N_(M_round) { return v_num(FLOOR(nr(a, n, 0, 0) + (real).5)); }
N_(M_floor) { return v_num(FLOOR(nr(a, n, 0, 0))); }
N_(M_max) { real m = -INFINITY; for (int i = 0; i < n; i++) { const real v = v_real(a[i]); if (v > m) m = v; } return v_num(m); }
N_(M_min) { real m = INFINITY; for (int i = 0; i < n; i++) { const real v = v_real(a[i]); if (v < m) m = v; } return v_num(m); }
N_(M_abs) { return v_num(ABS(nr(a, n, 0, 0))); }
N_(M_sqrt) { return v_num(SQRT(nr(a, n, 0, 0))); }
N_(M_sin) { return v_num(SIN(nr(a, n, 0, 0))); }
N_(M_cos) { return v_num(COS(nr(a, n, 0, 0))); }
N_(M_sign) { const real v = nr(a, n, 0, 0); return v_num(v > 0 ? 1 : v < 0 ? -1 : 0); }
#define ROW(f) n_##f,
static line_val (*const NATIVE[])(args, int) = { LINE_NATIVES(ROW) };

/* ---------- going through the steps ---------- */
static frame *frame_of(int fn, line_val keeps, args a, int n) {
    const line_fn *const F = &LINE_FN[fn]; frame *const f = grab(sizeof(frame) + (size_t)(F->locals + F->stack) * sizeof(line_val)); if (!f) return NULL;
    f->at = F->at; f->fn = (uint16_t)fn; f->keep = keep(keeps); for (int i = 0; i < F->params && i < n; i++) f->v[i] = keep(a[i]); return f;
}
static bool go_on(frame *f, line_val *out);                 /* true: it has only stopped for a while (yield) */
line_val vm_call(line_val fn, const line_val *a, int n) {
    if (fn.t == T_NATIVE) return NATIVE[fn.i](a, n); const bool k = fn.t == T_KEEP; if (fn.t != T_FN && !k) { line_break("not a function"); return NONE; }
    const int i = k ? ((arr *)fn.p)->v[0].i : fn.i; frame *const f = frame_of(i, k ? fn : NONE, a, n); if (!f) return NONE; const line_val g = v_ptr(T_GEN, f); if (LINE_FN[i].gen) return g;
    line_val out = NONE; go_on(f, &out); v_drop(g); return out;
}
static line_val method(int m, line_val o, args a, int n) {
    if (m == ME_includes) return v_bool(n && has_in(o, a[0])); if (m == ME_push) { if (n) add_to(o, a[0]); return NONE; }
    const line_val l = m == ME_forEach ? NONE : list(T_ARR, 0, vm_len(o)); NEED(n)
    for (int i = 0; i < vm_len(o) && !ln->broken; i++) { const line_val q[2] = { vm_at(o, i), v_num((real)i) }, r = vm_call(a[0], q, 2); if (m == ME_map || (m == ME_filter && v_true(r))) add_to(l, m == ME_map ? r : q[0]); v_drop(r); v_drop(q[0]); } return l;
}
#define B1 (LINE_CODE[at++])
#define W2 (at += 2, LINE_CODE[at - 2] | LINE_CODE[at - 1] << 8)
#define TOP (v[sp - 1])
#define PUSH(x) (v[sp] = (x), sp++)
#define GO(to) (at = F->at + (uint32_t)(to))
#define SAVE (f->at = at, f->sp = (uint8_t)(sp - F->locals))
static bool go_on(frame *f, line_val *out) {
    const line_fn *const F = &LINE_FN[f->fn]; line_val *const v = f->v; int sp = F->locals + f->sp; uint32_t at = f->at; *out = NONE; if (f->over) return false;
    for (;;) {
        if (f->sub.t == T_GEN) { if (go_on(f->sub.p, out)) return true; v_drop(*out); *out = NONE; v_drop(f->sub); f->sub = NONE; PUSH(NONE); }
        if (ln->broken) { f->over = 1; SAVE; return false; }
        const int op = B1;
        switch (op) {
        case OP_CONST: PUSH(v_num(LINE_NUM[W2])); break; case OP_INT: PUSH(v_num((int8_t)B1)); break; case OP_NIL: v[sp] = NONE; v[sp++].t = B1 ? T_NULL : T_UNDEF; break;
        case OP_TRUE: PUSH(v_bool(true)); break; case OP_FALSE: PUSH(v_bool(false)); break; case OP_STR: PUSH(v_str(W2)); break;
        case OP_FN: case OP_SOBJ: case OP_SARR: { line_val q = v_str(W2); q.t = op == OP_FN ? T_FN : op == OP_SOBJ ? T_SOBJ : T_SARR; PUSH(q); break; }
        case OP_NATIVE: { line_val q = v_str(B1); q.t = T_NATIVE; PUSH(q); break; }
        case OP_HOST: switch (B1) { case HOST_W: PUSH(v_ptr(T_W, ln)); break; case HOST_him: PUSH(v_ptr(T_HIM, &ln->him)); break; case HOST_F: PUSH(v_ptr(T_FACE, &ln->face)); break; case HOST_L: PUSH(v_ptr(T_HAND, &ln->h[0])); break; case HOST_R: PUSH(v_ptr(T_HAND, &ln->h[1])); break; case HOST_H: PUSH(v_ptr(T_HANDS, ln)); break; case HOST_FT: PUSH(v_ptr(T_FEET, ln)); break; case HOST_props: PUSH(v_ptr(T_PROPS, ln)); break; case HOST_shake: PUSH(v_ptr(T_SPRING, &ln->shake)); break; default: PUSH(v_ptr(T_LINE, ln)); } break;
        case OP_LGET: PUSH(keep(v[B1])); break; case OP_LSET: { const int i = B1; const line_val was = v[i]; v[i] = keep(TOP); v_drop(was); break; }
        case OP_UGET: PUSH(keep(((arr *)f->keep.p)->v[1 + B1])); break;
        case OP_GGET: PUSH(keep(ln->glob[B1])); break; case OP_GSET: { const int i = B1; const line_val was = ln->glob[i]; ln->glob[i] = keep(TOP); v_drop(was); break; }
        case OP_PROP: { const line_val o = TOP; TOP = vm_get(o, W2); v_drop(o); break; }
        case OP_SETPROP: { const line_val q = v[--sp], o = v[--sp]; vm_set(o, W2, q); PUSH(q); v_drop(o); break; }
        case OP_IDX: { const line_val i = v[--sp], o = v[--sp]; PUSH(i.t == T_STR ? vm_get(o, i.i) : vm_at(o, (int)v_real(i))); v_drop(o); break; }
        case OP_SETIDX: { const line_val q = v[--sp], i = v[--sp], o = v[--sp]; if (i.t == T_STR) vm_set(o, i.i, q); else line_break("set at"); PUSH(q); v_drop(o); break; }
        case OP_DUP: { const line_val q = keep(TOP); PUSH(q); break; } case OP_DUP2: { const line_val p = keep(v[sp - 2]), q = keep(v[sp - 1]); PUSH(p); PUSH(q); break; } case OP_POP: v_drop(v[--sp]); break;
        case OP_ARR: { const int n = B1; const line_val l = list(T_ARR, n, n ? 0 : 40); sp -= n; for (int i = 0; i < n; i++) if (l.t == T_ARR) ((arr *)l.p)->v[i] = v[sp + i]; else v_drop(v[sp + i]); PUSH(l); break; }
        case OP_OBJ: { const int n = B1; const line_val l = list(T_OBJ, n, n ? 5 : 26); sp -= n; for (int i = 0; i < n; i++) { line_val q = v[sp + i]; q.k = (uint16_t)W2; if (l.t == T_OBJ) ((arr *)l.p)->v[i] = q; else v_drop(q); } PUSH(l); break; }
        case OP_MERGE: { const line_val m = v[--sp]; if (m.t == T_OBJ) { arr *const q = m.p; for (int i = 0; i < q->h.n; i++) vm_set(TOP, q->v[i].k, q->v[i]); } else if (m.t == T_SOBJ) for (int i = 1; i <= LINE_S[m.i].k; i++) vm_set(TOP, LINE_S[m.i + i].k, LINE_S[m.i + i]); v_drop(m); break; }
        case OP_CLOSURE: { const int fn = W2, n = LINE_FN[fn].keeps; const line_val l = list(T_KEEP, 1 + n, 0); for (int i = 0; i < n; i++) { const int up = B1, j = B1; if (l.t == T_KEEP) ((arr *)l.p)->v[1 + i] = keep(up ? ((arr *)f->keep.p)->v[1 + j] : v[j]); } if (l.t == T_KEEP) ((arr *)l.p)->v[0].i = fn; PUSH(l); break; }
        case OP_CALL: case OP_CALLF: case OP_CALLN: case OP_CALLM: {
            line_val r; int what = 0; if (op == OP_CALLF) what = W2; else if (op != OP_CALL) what = B1; const int n = B1; line_val *const a = &v[sp - n]; SAVE;
            if (op == OP_CALLN) r = NATIVE[what](a, n); else if (op == OP_CALLF) { line_val q = v_str(what); q.t = T_FN; r = vm_call(q, a, n); } else if (op == OP_CALL) r = vm_call(a[-1], a, n); else r = method(what, a[-1], a, n);
            for (int i = 0; i < n; i++) v_drop(v[--sp]); if (op == OP_CALL || op == OP_CALLM) v_drop(v[--sp]); PUSH(r); break; }
        case OP_RET: *out = v[--sp]; f->over = 1; SAVE; return false;
        case OP_YIELD: *out = v[--sp]; PUSH(NONE); SAVE; return true;
        case OP_YALL: f->sub = v[--sp]; if (f->sub.t != T_GEN) line_break("yield*"); SAVE; break;
        case OP_JMP: { const int to = W2; GO(to); break; }
        case OP_JF: { const int to = W2; const line_val q = v[--sp]; if (!v_true(q)) GO(to); v_drop(q); break; } case OP_JT: { const int to = W2; const line_val q = v[--sp]; if (v_true(q)) GO(to); v_drop(q); break; }
        case OP_JFK: { const int to = W2; if (!v_true(TOP)) GO(to); else v_drop(v[--sp]); break; } case OP_JTK: { const int to = W2; if (v_true(TOP)) GO(to); else v_drop(v[--sp]); break; } case OP_JNN: { const int to = W2; if (TOP.t > T_NULL) GO(to); else sp--; break; }
        case OP_DEFAULT: { const int to = W2; const line_val q = v[--sp]; if (q.t != T_UNDEF) GO(to); v_drop(q); break; }
        case OP_NEG: { const real q = v_real(TOP); v_drop(TOP); TOP = v_num(-q); break; } case OP_NOT: { const bool q = v_true(TOP); v_drop(TOP); TOP = v_bool(!q); break; }
        case OP_EQ: case OP_NE: { const line_val b = v[--sp], a = v[--sp]; const bool q = same(a, b); v_drop(a); v_drop(b); PUSH(v_bool(q == (op == OP_EQ))); break; }
        case OP_NEXT: { const int i = B1, to = W2; const int n = (int)v[i + 1].f; if (n >= vm_len(v[i])) GO(to); else { v[i + 1].f = (real)(n + 1); PUSH(vm_at(v[i], n)); } break; }
        default: { const real b = v_real(v[--sp]), a = v_real(v[--sp]); line_val q; switch (op) { case OP_ADD: q = v_num(a + b); break; case OP_SUB: q = v_num(a - b); break; case OP_MUL: q = v_num(a * b); break; case OP_DIV: q = v_num(a / b); break; case OP_MOD: q = v_num(F1(fmod)(a, b)); break; case OP_POW: q = v_num(POW(a, b)); break; case OP_LT: q = v_bool(a < b); break; case OP_GT: q = v_bool(a > b); break; case OP_LE: q = v_bool(a <= b); break; case OP_GE: q = v_bool(a >= b); break; default: q = NONE; line_break("step"); } PUSH(q); } }
    }
}
bool vm_point(line_val f, const pt *a, pt *out) {
    line_val l; if (f.t == T_FN || f.t == T_KEEP) { line_val q[1] = { NONE }; if (a) q[0] = pair(*a); l = vm_call(f, q, a ? 1 : 0); if (a) v_drop(q[0]); } else l = keep(f);
    const bool ok = (l.t == T_ARR || l.t == T_SARR) && vm_len(l) == 2; if (ok) { const line_val x = vm_at(l, 0), y = vm_at(l, 1); out->x = v_real(x); out->y = v_real(y); } else line_break("not a place"); v_drop(l); return ok;
}

/* ---------- the acts at work ---------- */
void vm_reset(void) { ln->heap_at = 0; memset(ln->spare, 0, sizeof ln->spare); ln->nj = 0; for (int i = 0; i < 8; i++) ln->glob[i] = NONE; ln->look = NONE; ln->cast = NONE; ln->h[0].at = ln->h[1].at = NONE; }
void vm_story(void) { const line_val n = v_num((real)ln->nlines); line_val f = v_str(LINE_STORY_FN); f.t = T_FN; const line_val g = vm_call(f, &n, 1), j = n_run(&g, 1); v_drop(g); v_drop(j); }
void vm_work(real dt) {
    const int n = ln->nj;                                   /* what starts now has its first turn next time */
    for (int i = 0; i < n && !ln->broken; i++) {
        job *const j = ln->jobs[i]; if (j->done) continue;
        if (j->test.t != T_UNDEF) { const line_val r = vm_call(j->test, NULL, 0); const bool y = v_true(r); v_drop(r); if (!y && (ln->t - j->since < 9 || !++ln->late)) continue; v_drop(j->test); j->test = NONE; }   /* nothing is waited for for ever */
        else if ((j->wait -= dt) > 0) continue;
        for (int k = 0; k < 50 && !ln->broken; k++) {
            line_val r; if (!go_on(j->gen.p, &r)) { v_drop(r); j->done = true; break; }
            if (r.t == T_FN || r.t == T_KEEP) { const line_val q = vm_call(r, NULL, 0); const bool y = v_true(q); v_drop(q); if (y) { v_drop(r); continue; } j->test = r; j->since = ln->t; j->wait = 0; break; }
            const real w = v_real(r); if (w == w) j->wait += w; if (j->wait > 0) break;
        }
    }
    if (ln->broken) return; int m = 0; for (int i = 0; i < ln->nj; i++) if (ln->jobs[i]->done) v_drop(v_ptr(T_JOB, ln->jobs[i])); else ln->jobs[m++] = ln->jobs[i]; ln->nj = m;
}

/* ---------- words and drawings ---------- */
const char *vm_word(int i) { return LINE_STR[i]; }
int vm_word_at(const char *s, int n) { for (int i = 0; i < LINE_STRS; i++) if (!strncmp(LINE_STR[i], s, (size_t)n) && !LINE_STR[i][n]) return i; return -1; }
const line_glyph *vm_glyph(char set, int name) { for (size_t i = 0; i < sizeof LINE_G / sizeof LINE_G[0]; i++) if (LINE_G[i].name == name && LINE_G[i].set == set) return &LINE_G[i]; return NULL; }
bool vm_is(char set, int name) { return vm_glyph(set, name) != NULL; }
const int16_t *vm_points(const line_glyph *g) { return &LINE_P[2 * g->at]; }
static line_val still_(int t, int at) { line_val v = v_str(at); v.t = (uint8_t)t; return v; }
int vm_name(line_val o, int i) { return o.t == T_SOBJ && i >= 0 && i < LINE_S[o.i].k ? LINE_S[o.i + 1 + i].k : 0; }
line_val vm_plots(void) { return still_(T_SOBJ, LINE_PLOTS_AT); }
line_val vm_things(void) { return still_(T_SARR, LINE_THINGS_AT); }
line_val vm_animals(void) { return still_(T_SARR, LINE_ANIMALS_AT); }
