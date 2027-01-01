/* jsrt.cpp: the values, lists, objects and words of the web app's scripts on a puck, and the memory they live in (jsrt.h says how) */
#include "jsrt.h"
#include "jscanvas.h"
#include "js_methods.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_heap_caps.h"
#ifdef ESP_PLATFORM
#include "esp_random.h"
#define BIG(n) heap_caps_malloc(n, MALLOC_CAP_SPIRAM)
#define dice32() esp_random()
#else
int js_fail_at; static void *host_big(size_t n) { return js_fail_at && !--js_fail_at ? NULL : heap_caps_malloc(n, MALLOC_CAP_SPIRAM); }   /* for the tests: from here on, this many times it goes well, and then once not */
#define BIG(n) host_big(n)
static uint32_t dice32(void) { static uint32_t s = 7; s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
#endif
#define YOUNG (320 * 1024)                                                 /* an avatar's picture makes about 200 KB of things, its first one 800 */
#define MORE (128 * 1024)                                                  /* a picture that makes more things than usual takes this much at a time, and gives it back at its end */
#define MORES 12
#define ROOMY_FROM (1024 * 1024)                                            /* with less free than this, what is no longer in use is looked for four times as often */
#define TIGHT (320 * 1024)                                                  /* and with no more than this over what it has to leave, as soon as there is a little of it */
#define TIGHT_STEP (40 * 1024)
jmp_buf js_full; bool js_full_on;
size_t js_leaves; static unsigned looked;                    /* so much of the outside memory it leaves to the page it is on */
static void *big(size_t n) { const bool less = js_leaves && js_full_on && (n >= 1024 || !(++looked & 63)) && heap_caps_get_free_size(MALLOC_CAP_SPIRAM) < n + js_leaves; void *p = less ? NULL : BIG(n); if (!p) { printf("js: no memory for %u more\n", (unsigned)n); if (js_full_on) longjmp(js_full, 1); abort(); } return p; }   /* the script stops where it stands: jspage.cpp starts it again */

int js_bads; void js_bad(const char *w) { if (js_bads++ < 5) printf("js: %s\n", w); }
static uint8_t *young, *here, *mores[MORES]; static int nmores; static uint32_t used, room, before, ymost, oldn, oldlimit, oldafter, oldwas, ylast, things; static bool opened;
static Obj *chain, **seen; static int nseen, cseen; static Str **table; static int ntable; static JsHold **holds; static int nholds;
static const JsPart *parts[8]; static int nparts; static V WINDOW, NAVIGATOR, STORE, BOOLEAN, CANVAS;
static const Str *K_length;

/* ---- words ---- */
#define TAB 4096
const Str *js_str(const char *s, int len) {
    if (len < 0) len = (int)strlen(s);
    uint32_t h = 2166136261u; for (int i = 0; i < len; i++) h = (h ^ (uint8_t)s[i]) * 16777619u;
    Str **b = &table[h & (TAB - 1)]; for (Str *p = *b; p; p = p->next) if (p->hash == h && p->len == len && !memcmp(p->c, s, len)) return p;
    Str *p = (Str *)big(sizeof(Str) + len + 1); p->hash = h; p->rgb = 0; p->asked = p->used = 0; p->len = (uint16_t)len; memcpy(p->c, s, len); p->c[len] = 0; p->next = *b; *b = p; ntable++; return p;
}
uint32_t js_rgb(const Str *cs) {
    Str *s = (Str *)cs; if (s->asked) return s->rgb;
    s->asked = 2; if (s->c[0] == '#' && s->len == 7) { s->rgb = 0xFF000000u | (uint32_t)strtoul(s->c + 1, NULL, 16); s->asked = 1; }
    else if (!strncmp(s->c, "rgb", 3)) { float a = 1; int r, g, b; const char *p = strchr(s->c, '('); if (p && sscanf(p + 1, "%d,%d,%d,%f", &r, &g, &b, &a) >= 3) { s->rgb = (uint32_t)(a * 255 + .5f) << 24 | (uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)b; s->asked = 1; } }
    return s->rgb;
}
static V colour(uint32_t rgb) { char t[8]; snprintf(t, sizeof t, "#%06x", (unsigned)(rgb & 0xFFFFFF)); const Str *s = js_str(t, 7); ((Str *)s)->rgb = 0xFF000000u | (rgb & 0xFFFFFF); ((Str *)s)->asked = 1; return S(s); }
V js_tint(V a, V b, V k) { if (a.t != T_STR || b.t != T_STR) { js_bad("tint"); return a; } uint32_t x = js_rgb(a.s), y = js_rgb(b.s), o = 0; float q = num(k); for (int i = 16; i >= 0; i -= 8) { float p = (x >> i) & 255, r = (y >> i) & 255; o |= (uint32_t)floorf(p + (r - p) * q + .5f) << i; } return colour(o); }
V js_lum(V a) { if (a.t != T_STR) { js_bad("lum"); return N(0); } uint32_t x = js_rgb(a.s); return N((.3f * ((x >> 16) & 255) + .59f * ((x >> 8) & 255) + .11f * (x & 255)) / 255); }
static V die(V *E, int, const V *) { uint32_t a = (uint32_t)E[0].o->v[0].b + 0x6D2B79F5u; E[0].o->v[0].b = (int32_t)a; uint32_t q = (a ^ a >> 15) * (1 | a); q = (q + (q ^ q >> 7) * (61 | q)) ^ q; return N((float)((double)((q ^ q >> 14) >> 8) / 16777216.0)); }
V js_dice(V seed) { uint32_t a = (uint32_t)(uint64_t)fmod((double)num(seed) * 2654435761.0, 4294967296.0); V s = B(false); s.b = (int32_t)(a ? a : 1); V c = O(box(s)); return js_fn(die, &c, 1); }

/* ---- things ---- */
static Obj *old_new(int kind, int cap, int keys) { size_t z = sizeof(Obj) + cap * sizeof(V) + keys * sizeof(Str *); Obj *o = (Obj *)big(z); memset(o, 0, sizeof *o); o->kind = (uint8_t)kind; o->old = 1; o->cap = (uint16_t)cap; o->v = (V *)(o + 1); o->k = keys ? (const Str **)(o->v + cap) : NULL; o->own = keys > 0; o->next = chain; chain = o; oldn += z; things++; return o; }
static void *fresh_slow(size_t z) { if (z > MORE || nmores == MORES) return NULL; uint8_t *p = (uint8_t *)BIG(MORE); if (!p) return NULL; mores[nmores++] = here = p; before += used; room = MORE; used = (uint32_t)z; return p; }
static inline void *fresh(size_t z) { z = (z + 7) & ~7u; if (__builtin_expect(used + z <= room, 1)) { void *p = here + used; used += (uint32_t)z; return p; } return fresh_slow(z); }   /* room for a young one; NULL: there is none */
Obj *js_new(int kind, int cap) {
    size_t z = sizeof(Obj) + cap * sizeof(V); Obj *o = (Obj *)fresh(z); if (!o) { o = old_new(kind, cap, 0); js_dirty(o); return o; } memset(o, 0, sizeof *o); o->kind = (uint8_t)kind; o->cap = (uint16_t)cap; o->v = (V *)(o + 1); return o;
}
void js_dirty(Obj *o) { if (o->dirty) return; if (nseen == cseen) { cseen = cseen ? cseen * 2 : 256; Obj **n = (Obj **)big(cseen * sizeof *n); if (nseen) memcpy(n, seen, nseen * sizeof *n); free(seen); seen = n; } o->dirty = 1; seen[nseen++] = o; }
static V **loose; static int nloose, cloose;                               /* pieces that young ones had to take from the big memory: whoever is not in use after the picture gives his back */
static void grow(Obj *o, int cap, bool keys) {
    size_t z = cap * (sizeof(V) + (keys ? sizeof(Str *) : 0)); V *v; const Str **k;
    v = o->old ? NULL : (V *)fresh(z); const bool in = v != NULL; if (!in) { v = (V *)big(z); oldn += z; }
    k = keys ? (const Str **)(v + cap) : NULL; memcpy(v, o->v, o->n * sizeof(V)); if (keys && o->n) memcpy(k, o->k, o->n * sizeof(Str *));
    if (o->apart) { if (!o->old) for (int i = nloose; i--;) if (loose[i] == o->v) { loose[i] = loose[--nloose]; break; } free(o->v); } o->apart = !in; if (!in && !o->old) { if (nloose == cloose) { cloose = cloose ? cloose * 2 : 32; loose = (V **)realloc(loose, cloose * sizeof *loose); } loose[nloose++] = v; } o->v = v; o->k = k; o->own = keys; o->cap = (uint16_t)cap;
}
V js_arr(const V *a, int n) { Obj *o = js_new(K_ARR, n); o->n = (uint16_t)n; if (n) memcpy(o->v, a, n * sizeof(V)); return O(o); }
V js_objlit(const Str **k, const V *a, int n) { Obj *o = js_new(K_OBJ, n); o->n = (uint16_t)n; o->k = k; if (n) memcpy(o->v, a, n * sizeof(V)); return O(o); }
V js_fn(Fn f, const V *c, int n) { Obj *o = js_new(K_FN, n); o->n = (uint16_t)n; o->fn = f; if (n) memcpy(o->v, c, n * sizeof(V)); return O(o); }
void js_push(V a, V v) { Obj *o = a.o; if (a.t != T_OBJ || o->kind != K_ARR) { js_bad("push"); return; } if (o->n == o->cap) grow(o, o->cap < 4 ? 8 : o->cap * 2, false); o->v[o->n++] = v; keep(o, v); }
void js_push_all(V a, V from) { if (from.t == T_OBJ && from.o->kind == K_ARR) { int n = from.o->n; for (int i = 0; i < n; i++) js_push(a, from.o->v[i]); } else js_bad("..."); }
void js_put(V a, const Str *k, V v) { Obj *o = a.o; for (int i = 0; i < o->n; i++) if (o->k[i] == k) { o->v[i] = v; keep(o, v); return; } if (o->n == o->cap || !o->own) grow(o, o->n < 4 ? 6 : o->n * 3 / 2 + 1, true); o->k[o->n] = k; o->v[o->n++] = v; keep(o, v); }
void js_assign(V to, V f) { uint8_t any = 255; if (f.t <= T_NULL) return; if (f.t != T_OBJ || f.o->kind != K_OBJ) { js_bad("assign"); return; } if (!to.o->n && !to.o->own && !f.o->own) { grow(to.o, f.o->n + 2, true); } for (int i = 0; i < f.o->n; i++) js_put(to, f.o->k[i], f.o->v[i].t == T_GET ? js_get_slow(f, f.o->k[i], &any) : f.o->v[i]); }

/* ---- the ways to read and write ---- */
float js_tonum(V v) { switch (v.t) { case T_NUM: return v.f; case T_BOOL: return v.b ? 1 : 0; case T_NULL: return 0; case T_STR: { char *e; float f = strtof(v.s->c, &e); return *e ? NAN : f; } default: return NAN; } }
bool js_truthy_slow(V v) { return v.t == T_NUM ? v.f != 0 && v.f == v.f : v.t == T_STR ? v.s->len > 0 : v.t == T_BOOL ? v.b != 0 : v.t >= T_OBJ; }
float js_len(V o) { if (o.t == T_OBJ && o.o->kind == K_ARR) return o.o->n; if (o.t == T_STR) return o.s->len; js_bad("length"); return 0; }
V js_get_slow(V a, const Str *k, uint8_t *at) {
    if (a.t == T_OBJ) { Obj *o = a.o; if (o->kind == K_OBJ) { for (int i = 0; i < o->n; i++) if (o->k[i] == k) { if (i < 255) *at = (uint8_t)i; if (o->v[i].t == T_GET) { V f = o->v[i]; f.t = T_OBJ; return js_call(f, 0, NULL); } return o->v[i]; } return UNDEF; }
        if (o->kind == K_CTX) return js_ctx_get(k); if (o->kind == K_ARR && k == K_length) return N(o->n); return UNDEF; }
    if (a.t == T_STR && k == K_length) return N(a.s->len); if (a.t <= T_NULL) { char t[64]; snprintf(t, sizeof t, "%s of nothing", k->c); js_bad(t); } return UNDEF;
}
void js_set(V a, const Str *k, V v, uint8_t *at) {
    if (a.t != T_OBJ) { js_bad(k->c); return; } Obj *o = a.o; if (o->kind == K_CTX) { js_ctx_set(k, v); return; }
    if (o->kind != K_OBJ) { js_bad(k->c); return; }
    js_put(a, k, v); for (int i = 0; i < o->n && i < 255; i++) if (o->k[i] == k) { *at = (uint8_t)i; break; }
}
void js_setlen(V a, float n) { if (a.t != T_OBJ || a.o->kind != K_ARR) { js_bad("length"); return; } if ((int)n < a.o->n) a.o->n = (uint16_t)n; }
V js_idx_slow(V a, V i) {
    if (a.t == T_OBJ && a.o->kind == K_ARR) { if (i.t == T_NUM) return (unsigned)(int)i.f < a.o->n && i.f >= 0 ? a.o->v[(int)i.f] : UNDEF; if (i.t == T_STR) { char *e; long n = strtol(i.s->c, &e, 10); if (!*e && i.s->len) return idx(a, (int)n); } return UNDEF; }
    if (a.t == T_STR && i.t == T_NUM) return (unsigned)(int)i.f < a.s->len ? S(js_str(a.s->c + (int)i.f, 1)) : UNDEF;
    uint8_t c = 255; return js_get_slow(a, js_tostr(i), &c);
}
/* what every line of a page does: read from the chip's own memory */
#ifdef ESP_PLATFORM
#define QUICK IRAM_ATTR
#else
#define QUICK
#endif
JsPlace *js_places; const uint8_t *js_tables; const Str **js_words, ***js_keytabs;
#define AT(q) __builtin_expect(o.t == T_OBJ && o.o->kind == K_OBJ && (q)->at < o.o->n && o.o->k[(q)->at] == (q)->k, 1)
V QUICK get(V o, int p) { JsPlace *const q = js_places + p; if (AT(q)) { const V v = o.o->v[q->at]; if (__builtin_expect(v.t != T_GET, 1)) return v; } return js_get_slow(o, q->k, &q->at); }
float QUICK getn(V o, int p) { JsPlace *const q = js_places + p; if (AT(q)) { const V v = o.o->v[q->at]; if (__builtin_expect(v.t == T_NUM, 1)) return v.f; } return num(js_get_slow(o, q->k, &q->at)); }
void QUICK set(V o, int p, V v) { JsPlace *const q = js_places + p; if (AT(q)) { o.o->v[q->at] = v; keep(o.o, v); } else js_set(o, q->k, v, &q->at); }
V QUICK idx(V o, int i) { if (__builtin_expect(o.t == T_OBJ && o.o->kind == K_ARR && (unsigned)i < o.o->n, 1)) return o.o->v[i]; return js_idx_slow(o, N((float)i)); }
float QUICK idxn(V o, int i) { if (__builtin_expect(o.t == T_OBJ && o.o->kind == K_ARR && (unsigned)i < o.o->n && o.o->v[i].t == T_NUM, 1)) return o.o->v[i].f; return num(js_idx_slow(o, N((float)i))); }
void QUICK setidx(V o, int i, V v) { if (__builtin_expect(o.t == T_OBJ && o.o->kind == K_ARR && (unsigned)i < o.o->n, 1)) { o.o->v[i] = v; keep(o.o, v); } else js_setidx_slow(o, N((float)i), v); }
static inline V numbers(int n, float a, float b, float c, float d) { Obj *o = js_new(K_ARR, n); o->n = (uint16_t)n; V *v = o->v; v[0] = N(a); v[1] = N(b); if (n > 2) v[2] = N(c); if (n > 3) v[3] = N(d); return O(o); }
V QUICK js_arr2(float a, float b) { return numbers(2, a, b, 0, 0); } V QUICK js_arr3(float a, float b, float c) { return numbers(3, a, b, c, 0); } V js_arr4(float a, float b, float c, float d) { return numbers(4, a, b, c, d); }
static const uint8_t *tab; static inline int tab16(void) { const int v = tab[0] | tab[1] << 8; tab += 2; return v; }
static V tabled(void) {
    switch (*tab++) { case 1: return N((int8_t)*tab++); case 2: return N((int8_t)*tab++ / 100.f); case 3: return N((int16_t)tab16() / 100.f); case 4: { float f; memcpy(&f, tab, 4); tab += 4; return N(f); } case 5: return S(js_words[tab16()]); case 6: return B(false); case 7: return B(true); case 8: return NUL_();
    case 9: { const int n = *tab++; Obj *o = js_new(K_ARR, n); for (int i = 0; i < n; i++) o->v[i] = tabled(); o->n = (uint16_t)n; return O(o); }
    case 10: { const int k = tab16(), n = *tab++; Obj *o = js_new(K_OBJ, n); o->k = js_keytabs[k]; for (int i = 0; i < n; i++) o->v[i] = tabled(); o->n = (uint16_t)n; return O(o); } } return js_objlit(NULL, NULL, 0);
}
V js_table(int at) { tab = js_tables + at; return tabled(); }

/* ---- three numbers at once ---- */
struct F3 { float x, y, z; };
static inline F3 f3(V a) { if (__builtin_expect(a.t == T_OBJ && a.o->kind == K_ARR && a.o->n > 2 && a.o->v[0].t == T_NUM && a.o->v[1].t == T_NUM && a.o->v[2].t == T_NUM, 1)) return { a.o->v[0].f, a.o->v[1].f, a.o->v[2].f }; return { idxn(a, 0), idxn(a, 1), idxn(a, 2) }; }
static inline void put3(V a, F3 f) { if (a.t == T_OBJ && a.o->kind == K_ARR && a.o->n > 2) { a.o->v[0] = N(f.x); a.o->v[1] = N(f.y); a.o->v[2] = N(f.z); } else js_bad("three numbers"); }
V js_add3(V a, V b, float k) { const F3 p = f3(a), q = f3(b); return js_arr3(p.x + q.x * k, p.y + q.y * k, p.z + q.z * k); }
V js_sub3(V a, V b) { const F3 p = f3(a), q = f3(b); return js_arr3(p.x - q.x, p.y - q.y, p.z - q.z); }
float js_dot3(V a, V b) { const F3 p = f3(a), q = f3(b); return p.x * q.x + p.y * q.y + p.z * q.z; }
float js_len3(V a) { const F3 p = f3(a); return sqrtf(p.x * p.x + p.y * p.y + p.z * p.z); }
V js_cross3(V a, V b) { const F3 p = f3(a), q = f3(b); return js_arr3(p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x); }
V js_mid3(V a, V b) { const F3 p = f3(a), q = f3(b); return js_arr3((p.x + q.x) / 2, (p.y + q.y) / 2, (p.z + q.z) / 2); }
V js_unit3(V a, V or_) { const F3 p = f3(a); const float l = sqrtf(p.x * p.x + p.y * p.y + p.z * p.z); if (l < 1e-5f) return or_.t == T_UNDEF ? js_arr3(0, 1, 0) : or_; return js_arr3(p.x / l, p.y / l, p.z / l); }
V js_pull3(V a, V b, float l, V both) {
    const F3 p = f3(a), q = f3(b); const float x = q.x - p.x, y = q.y - p.y, z = q.z - p.z, r = sqrtf(x * x + y * y + z * z), e = r ? r : 1e-5f; if (!tru(both) && e >= l) return UNDEF; const float f = (e - l) / e / 2;
    put3(a, { p.x + x * f, p.y + y * f, p.z + z * f }); put3(b, { q.x - x * f, q.y - y * f, q.z - z * f }); return UNDEF;
}
V js_spring3(V p_, V v_, V q_, V goal_, float k, float c, float m) {
    const F3 p = f3(p_), v = f3(v_), q = f3(q_); const bool moves = goal_.t == T_OBJ; const F3 g = moves ? f3(goal_) : q; const float DT = 1 / 120.f, low = 36 * (1 - m);
    const auto one = [&](float p, float v, float q, float g, float low) { float s = moves ? (q - g) / DT : 0; s = s < -60 ? -60 : s > 60 ? 60 : s; return v + ((q - p) * k + (s * .85f * m - v) * c - low) * DT; };
    const F3 n = { one(p.x, v.x, q.x, g.x, 0), one(p.y, v.y, q.y, g.y, low), one(p.z, v.z, q.z, g.z, 0) }; put3(v_, n); put3(p_, { p.x + n.x * DT, p.y + n.y * DT, p.z + n.z * DT }); return UNDEF;
}
V js_after3(V v, V p_, V was_, V f_) { const float f = num(f_); const F3 p = f3(p_), w = f3(was_); put3(v, { (p.x - w.x) * 120 * f, (p.y - w.y) * 120, (p.z - w.z) * 120 * f }); return UNDEF; }
void js_setidx_slow(V a, V i, V v) {
    if (a.t == T_OBJ && a.o->kind == K_ARR && i.t == T_NUM) { int n = (int)i.f; if (n < 0 || n > 60000) { js_bad("[]="); return; } while (a.o->n <= n) js_push(a, UNDEF); a.o->v[n] = v; keep(a.o, v); return; }
    uint8_t c = 255; js_set(a, js_tostr(i), v, &c);
}
const Str *js_tostr(V v) { char t[40]; switch (v.t) { case T_STR: return v.s; case T_NUM: if (v.f == floorf(v.f) && fabsf(v.f) < 1e7f) snprintf(t, sizeof t, "%d", (int)v.f); else snprintf(t, sizeof t, "%.7g", (double)v.f); return js_str(t); case T_BOOL: return js_str(v.b ? "true" : "false"); case T_NULL: return js_str("null"); case T_UNDEF: return js_str("undefined"); } return js_str("[object Object]"); }
const Str *js_typeof(V v) { return js_str(v.t == T_NUM ? "number" : v.t == T_STR ? "string" : v.t == T_BOOL ? "boolean" : v.t == T_UNDEF ? "undefined" : v.t == T_OBJ && v.o->kind == K_FN ? "function" : "object"); }
V js_add(V a, V b) { if (a.t != T_STR && b.t != T_STR && a.t < T_OBJ && b.t < T_OBJ) return N(js_tonum(a) + js_tonum(b)); const Str *x = js_tostr(a), *y = js_tostr(b); char t[256]; int n = x->len > 200 ? 200 : x->len, m = y->len > 55 ? 55 : y->len; memcpy(t, x->c, n); memcpy(t + n, y->c, m); return S(js_str(t, n + m)); }
V js_slice(V a, int from) { int n = (int)js_len(a); return js_arr(from < n ? a.o->v + from : NULL, from < n ? n - from : 0); }
V js_keys(V a) { V r = js_arr(NULL, 0); if (a.t == T_OBJ && a.o->kind == K_OBJ) for (int i = 0; i < a.o->n; i++) js_push(r, S(a.o->k[i])); else if (a.t == T_OBJ && a.o->kind == K_ARR) for (int i = 0; i < a.o->n; i++) js_push(r, S(js_tostr(N((float)i)))); return r; }
V js_entries(V a) { V r = js_arr(NULL, 0); if (a.t == T_OBJ && a.o->kind == K_OBJ) for (int i = 0; i < a.o->n; i++) { V p[2] = { S(a.o->k[i]), a.o->v[i] }; js_push(r, js_arr(p, 2)); } return r; }
V js_fromEntries(V l) { V r = js_objlit(NULL, NULL, 0); for (int i = 0, n = (int)js_len(l); i < n; i++) js_put(r, js_tostr(idx(l.o->v[i], 0)), idx(l.o->v[i], 1)); return r; }
V js_newarr(V n) { int k = (int)num(n); Obj *o = js_new(K_ARR, k); o->n = (uint16_t)k; for (int i = 0; i < k; i++) o->v[i] = UNDEF; return O(o); }
V js_copy(V v) { if (v.t != T_OBJ) return v; Obj *f = v.o; if (f->kind != K_ARR && f->kind != K_OBJ) return UNDEF; V r = f->kind == K_ARR ? js_arr(NULL, 0) : js_objlit(NULL, NULL, 0); for (int i = 0; i < f->n; i++) if (f->kind == K_ARR) js_push(r, js_copy(f->v[i])); else js_put(r, f->k[i], js_copy(f->v[i])); return r; }
static uint32_t mix(uint32_t h, const void *p, size_t n) { const uint8_t *b = (const uint8_t *)p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static uint32_t hash(V v, uint32_t h) { h = mix(h, &v.t, 4); if (v.t == T_OBJ) { h = mix(h, &v.o->n, 2); for (int i = 0; i < v.o->n; i++) { if (v.o->kind == K_OBJ) h = mix(h, &v.o->k[i]->hash, 4); h = hash(v.o->v[i], h); } return h; } return v.t == T_STR ? mix(h, &v.s->hash, 4) : v.t == T_NUM ? mix(h, &v.f, 4) : mix(h, &v.b, 4); }
V js_json(V v) { char t[12]; snprintf(t, sizeof t, "{%08x", (unsigned)hash(v, 2166136261u)); return S(js_str(t)); }   /* only ever to see if two are the same: a short word that differs when they do */
bool js_retest(const char *any, V s) { if (s.t != T_STR) return false; for (const char *p = any; *p;) { const char *e = strchr(p, '|'); size_t n = e ? (size_t)(e - p) : strlen(p); for (const char *q = s.s->c; *q; q++) if (!strncmp(q, p, n)) return true; p += n; if (*p) p++; } return false; }
float js_random(void) { return (float)(dice32() >> 8) / 16777216.f; }
float js_parseint(V s, float base) { return (float)strtol(js_tostr(s)->c, NULL, (int)base); }
float js_hypot(int n, const V *a) { float s = 0; for (int i = 0; i < n; i++) { float f = num(a[i]); s += f * f; } return sqrtf(s); }
float js_minmax(bool big, int n, const V *a) { float s = big ? -INFINITY : INFINITY; for (int i = 0; i < n; i++) { float f = num(a[i]); if (big ? f > s : f < s) s = f; } return s; }
V js_canvas(void) { return CANVAS; }

/* ---- calls ---- */
V js_call(V f, int n, const V *a) { if (f.t != T_OBJ || f.o->kind != K_FN) { js_bad("a call of what is no function"); return UNDEF; } return f.o->fn(f.o->v, n, a); }
static V c3(V f, V v, int i, V l) { V a[3] = { v, N((float)i), l }; return js_call(f, 3, a); }
static void sorted(V *v, V *t, int n, V f) { if (n < 2) return; int h = n / 2; sorted(v, t, h, f); sorted(v + h, t, n - h, f); memcpy(t, v, n * sizeof(V)); int i = 0, j = h, k = 0; while (i < h && j < n) { V a[2] = { t[i], t[j] }; float d = f.t == T_OBJ ? num(js_call(f, 2, a)) : a[0].t == T_STR && a[1].t == T_STR ? (float)strcmp(a[0].s->c, a[1].s->c) : num(a[0]) - num(a[1]); v[k++] = d <= 0 || d != d ? t[i++] : t[j++]; } while (i < h) v[k++] = t[i++]; while (j < n) v[k++] = t[j++]; }
static int from(float f, int n) { int i = (int)f; return i < 0 ? i + n < 0 ? 0 : i + n : i > n ? n : i; }
static V list_call(V L, int m, int n, const V *a) {
    Obj *o = L.o; V f = n ? a[0] : UNDEF, r; switch (m) {
    case M_push: for (int i = 0; i < n; i++) js_push(L, a[i]); return N(o->n);
    case M_map: r = O(js_new(K_ARR, o->n)); for (int i = 0; i < o->n; i++) js_push(r, c3(f, o->v[i], i, L)); return r;
    case M_forEach: for (int i = 0; i < o->n; i++) c3(f, o->v[i], i, L); return UNDEF;
    case M_filter: r = js_arr(NULL, 0); for (int i = 0; i < o->n; i++) { V v = o->v[i]; if (tru(f.o->kind == K_NATIVE ? v : c3(f, v, i, L))) js_push(r, v); } return r;
    case M_reduce: { int i = 0; V s = n > 1 ? a[1] : o->n ? o->v[i++] : UNDEF; for (; i < o->n; i++) { V b[4] = { s, o->v[i], N((float)i), L }; s = js_call(f, 4, b); } return s; }
    case M_find: for (int i = 0; i < o->n; i++) { V v = o->v[i]; if (tru(c3(f, v, i, L))) return v; } return UNDEF;
    case M_findIndex: for (int i = 0; i < o->n; i++) if (tru(c3(f, o->v[i], i, L))) return N((float)i); return N(-1);
    case M_some: for (int i = 0; i < o->n; i++) if (tru(c3(f, o->v[i], i, L))) return B(true); return B(false);
    case M_every: for (int i = 0; i < o->n; i++) if (!tru(c3(f, o->v[i], i, L))) return B(false); return B(true);
    case M_flatMap: r = js_arr(NULL, 0); for (int i = 0; i < o->n; i++) { V v = c3(f, o->v[i], i, L); if (v.t == T_OBJ && v.o->kind == K_ARR) js_push_all(r, v); else js_push(r, v); } return r;
    case M_sort: { Obj *t = js_new(K_ARR, o->n), *w = js_new(K_ARR, o->n); int k = o->n; memcpy(w->v, o->v, k * sizeof(V)); sorted(w->v, t->v, k, f); memcpy(o->v, w->v, k * sizeof(V)); return L; }
    case M_slice: { int b = n ? from(num(a[0]), o->n) : 0, e = n > 1 && a[1].t != T_UNDEF ? from(num(a[1]), o->n) : o->n; return js_arr(o->v + b, e > b ? e - b : 0); }
    case M_concat: r = js_slice(L, 0); for (int i = 0; i < n; i++) if (a[i].t == T_OBJ && a[i].o->kind == K_ARR) js_push_all(r, a[i]); else js_push(r, a[i]); return r;
    case M_pop: return o->n ? o->v[--o->n] : UNDEF;
    case M_shift: if (!o->n) return UNDEF; r = o->v[0]; memmove(o->v, o->v + 1, --o->n * sizeof(V)); return r;
    case M_unshift: for (int i = 0; i < n; i++) js_push(L, UNDEF); memmove(o->v + n, o->v, (o->n - n) * sizeof(V)); for (int i = 0; i < n; i++) { o->v[i] = a[i]; keep(o, a[i]); } return N(o->n);
    case M_splice: { int b = from(num(a[0]), o->n), k = n > 1 ? (int)num(a[1]) : o->n - b; if (k > o->n - b) k = o->n - b; if (k < 0) k = 0; r = js_arr(o->v + b, k); int add = n > 2 ? n - 2 : 0, tail = o->n - b - k; for (int i = k; i < add; i++) js_push(L, UNDEF); memmove(o->v + b + add, o->v + b + k, tail * sizeof(V)); for (int i = 0; i < add; i++) { o->v[b + i] = a[i + 2]; keep(o, a[i + 2]); } o->n = (uint16_t)(b + add + tail); return r; }
    case M_includes: for (int i = 0; i < o->n; i++) if (eq(o->v[i], f)) return B(true); return B(false);
    case M_indexOf: for (int i = 0; i < o->n; i++) if (eq(o->v[i], f)) return N((float)i); return N(-1);
    case M_reverse: for (int i = 0, j = o->n - 1; i < j; i++, j--) { V t = o->v[i]; o->v[i] = o->v[j]; o->v[j] = t; } return L;
    case M_keys: r = O(js_new(K_ARR, o->n)); for (int i = 0; i < o->n; i++) js_push(r, N((float)i)); return r;
    case M_fill: for (int i = 0; i < o->n; i++) o->v[i] = f; keep(o, f); return L;
    case M_join: { char t[512]; int k = 0; const Str *by = n ? js_tostr(a[0]) : js_str(","); for (int i = 0; i < o->n; i++) { if (i && k + by->len < 500) { memcpy(t + k, by->c, by->len); k += by->len; } const Str *s = o->v[i].t <= T_NULL ? js_str("") : js_tostr(o->v[i]); if (k + s->len < 500) { memcpy(t + k, s->c, s->len); k += s->len; } } return S(js_str(t, k)); }
    } js_bad("a list can't do that"); return UNDEF;
}
static V word_call(V L, int m, int n, const V *a) {
    const Str *s = L.s; switch (m) { case M_slice: { int b = n ? from(num(a[0]), s->len) : 0, e = n > 1 && a[1].t != T_UNDEF ? from(num(a[1]), s->len) : s->len; return S(js_str(s->c + b, e > b ? e - b : 0)); }
    case M_trim: { int b = 0, e = s->len; while (b < e && s->c[b] <= ' ') b++; while (e > b && s->c[e - 1] <= ' ') e--; return S(js_str(s->c + b, e - b)); }
    case M_includes: return B(a[0].t == T_STR && strstr(s->c, a[0].s->c)); case M_startsWith: return B(a[0].t == T_STR && !strncmp(s->c, a[0].s->c, a[0].s->len)); case M_charAt: return S(js_str(s->c + (int)num(a[0]), 1));
    case M_indexOf: { const char *p = a[0].t == T_STR ? strstr(s->c, a[0].s->c) : NULL; return N(p ? (float)(p - s->c) : -1); }
    case M_padStart: { char t[64]; int w = (int)num(a[0]), k = 0; char c = n > 1 ? a[1].s->c[0] : ' '; while (k + s->len < w && k < 30) t[k++] = c; int l = s->len > 32 ? 32 : s->len; memcpy(t + k, s->c, l); return S(js_str(t, k + l)); }
    case M_toUpperCase: case M_toLowerCase: { char t[128]; int l = s->len > 127 ? 127 : s->len; for (int i = 0; i < l; i++) { char c = s->c[i]; t[i] = m == M_toUpperCase ? (c >= 'a' && c <= 'z' ? c - 32 : c) : (c >= 'A' && c <= 'Z' ? c + 32 : c); } return S(js_str(t, l)); }
    case M_split: { V r = js_arr(NULL, 0); const Str *by = a[0].s; if (!by->len) { for (int i = 0; i < s->len; i++) js_push(r, S(js_str(s->c + i, 1))); return r; } const char *p = s->c; for (;;) { const char *q = strstr(p, by->c); js_push(r, S(js_str(p, q ? (int)(q - p) : -1))); if (!q) return r; p = q + by->len; } }
    case M_toString: return L; } js_bad("a word can't do that"); return UNDEF;
}
V js_mcall(V o, const Str *k, int m, int n, const V *a) {
    if (o.t == T_OBJ) switch (o.o->kind) { case K_ARR: return list_call(o, m, n, a); case K_CTX: return js_ctx_call(m, n, a);
        case K_OBJ: { uint8_t c = 255; V f = js_get_slow(o, k, &c); if (f.t != T_OBJ) { js_bad(k->c); return UNDEF; } return js_call(f, n, a); }
        case K_NATIVE: { char t[256]; if (m == M_getItem) { t[0] = 0; js_store_get(js_tostr(a[0])->c, t, sizeof t); return t[0] ? S(js_str(t)) : NUL_(); } if (m == M_setItem) js_store_set(js_tostr(a[0])->c, js_tostr(a[1])->c); return UNDEF; } }
    if (o.t == T_STR) return word_call(o, m, n, a);
    if (o.t == T_NUM) { char t[40]; if (m == M_toString) { if (n && num(a[0]) == 16) snprintf(t, sizeof t, "%x", (int)o.f); else return S(js_tostr(o)); return S(js_str(t)); } if (m == M_toFixed) { snprintf(t, sizeof t, "%.*f", n ? (int)num(a[0]) : 0, (double)o.f); return S(js_str(t)); } }
    char t[64]; snprintf(t, sizeof t, "%s() of nothing", k->c); js_bad(t); return UNDEF;
}

V js_call0(V f) { return js_call(f, 0, NULL); } V js_call1(V f, V a) { return js_call(f, 1, &a); } V js_call2(V f, V a, V b) { const V v[] = { a, b }; return js_call(f, 2, v); }
#define KM js_words[km & 0xFFFF], km >> 16
V js_mcall0(V o, int km) { return js_mcall(o, KM, 0, NULL); } V js_mcall1(V o, int km, V a) { return js_mcall(o, KM, 1, &a); } V js_mcall2(V o, int km, V a, V b) { const V v[] = { a, b }; return js_mcall(o, KM, 2, v); }
#define FS(n, ...) const V v[] = { __VA_ARGS__ }; return js_mcall(o, KM, n, v)
V js_mcall1f(V o, int km, float a) { FS(1, N(a)); } V js_mcall2f(V o, int km, float a, float b) { FS(2, N(a), N(b)); } V js_mcall3f(V o, int km, float a, float b, float c) { FS(3, N(a), N(b), N(c)); } V js_mcall4f(V o, int km, float a, float b, float c, float d) { FS(4, N(a), N(b), N(c), N(d)); }
V js_mcall5f(V o, int km, float a, float b, float c, float d, float e) { FS(5, N(a), N(b), N(c), N(d), N(e)); } V js_mcall6f(V o, int km, float a, float b, float c, float d, float e, float f) { FS(6, N(a), N(b), N(c), N(d), N(e), N(f)); }

/* ---- the memory ---- */
static Obj **todo; static int ntodo, ctodo;
static void later(Obj *o) { if (ntodo == ctodo) { ctodo = ctodo ? ctodo * 2 : 512; Obj **n = (Obj **)big(ctodo * sizeof *n); if (ntodo) memcpy(n, todo, ntodo * sizeof *n); free(todo); todo = n; } todo[ntodo++] = o; }
static void moved(V *v) {   /* a young one that is still in use goes to the big memory, once */
    if (v->t < T_OBJ || v->o->old) return; Obj *o = v->o; if (!o->mark) { Obj *n = old_new(o->kind, o->n, o->own ? o->n : 0); n->n = o->n; n->fn = o->fn; memcpy(n->v, o->v, o->n * sizeof(V)); if (o->own) memcpy(n->k, o->k, o->n * sizeof(Str *)); else n->k = o->k; o->mark = 1; o->fwd = n; later(n); } v->o = o->fwd;
}
static void drain(void) { while (ntodo) { Obj *o = todo[--ntodo]; for (int i = 0; i < o->n; i++) moved(&o->v[i]); } }
static void each_root(void (*f)(V *)) { for (int p = 0; p < nparts; p++) for (int i = 0; i < parts[p]->nvals; i++) f(&parts[p]->vals[i]); for (int i = 0; i < nholds; i++) f(&holds[i]->v); f(&WINDOW); f(&NAVIGATOR); f(&STORE); f(&BOOLEAN); f(&CANVAS); }
static void marked(V *v) { if (v->t == T_STR) ((Str *)v->s)->used = 1; else if (v->t >= T_OBJ && !v->o->mark) { v->o->mark = 1; later(v->o); } }
static void worded(const Str *s) { ((Str *)s)->used = 1; }
static void words_sweep(void) {                                             /* a word that nobody has any more goes too: colors between two colors, numbers written out */
    worded(K_length); for (int p = 0; p < nparts; p++) for (int i = 0; i < parts[p]->nwords; i++) worded(parts[p]->k[i]); js_canvas_words(worded);
    for (int i = 0; i < TAB; i++) for (Str **p = &table[i]; *p;) { Str *s = *p; if (s->used) { s->used = 0; p = &s->next; } else { *p = s->next; free(s); ntable--; } }
}
void js_frame(void) {
    if (!opened) return; const uint32_t made = before + used + oldn - oldwas; ylast = made; if (made > ymost) ymost = made;
    each_root(moved); for (int i = 0; i < nseen; i++) { Obj *o = seen[i]; o->dirty = 0; for (int j = 0; j < o->n; j++) moved(&o->v[j]); } nseen = 0; drain(); while (nmores) free(mores[--nmores]); here = young; room = YOUNG; used = before = 0; for (int i = 0; i < nloose; i++) free(loose[i]); nloose = 0; oldwas = oldn;
    if (oldn < oldlimit && (!js_leaves || oldn < oldafter + TIGHT_STEP || heap_caps_get_free_size(MALLOC_CAP_SPIRAM) > js_leaves + TIGHT)) return;
    each_root(marked); while (ntodo) { Obj *o = todo[--ntodo]; for (int i = 0; i < o->n; i++) { marked(&o->v[i]); if (o->k) worded(o->k[i]); } } words_sweep();
    oldn = 0; things = 0; for (Obj **p = &chain; *p;) { Obj *o = *p; if (o->mark) { o->mark = 0; oldn += sizeof(Obj) + o->cap * (sizeof(V) + (o->own ? sizeof(Str *) : 0)); things++; p = &o->next; } else { *p = o->next; if (o->apart) free(o->v); free(o); } }
    oldlimit = oldn + (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) < ROOMY_FROM ? 96 : 384) * 1024; oldwas = oldafter = oldn;
}
js_mem_t js_mem(void) { js_mem_t m = { ylast, oldn, ymost, things, (uint32_t)ntable }; return m; }
void js_hold(JsHold *h) { holds = (JsHold **)realloc(holds, (nholds + 1) * sizeof *holds); holds[nholds++] = h; }
bool js_is_open(void) { return opened; }
V js_global(const char *n) { return n[0] == 'w' ? WINDOW : n[0] == 'n' ? NAVIGATOR : n[0] == 'l' ? STORE : n[0] == 'B' ? BOOLEAN : UNDEF; }
bool js_open(const JsPart *const *p, int n) {
    if (opened) return true; young = (uint8_t *)BIG(YOUNG); table = (Str **)BIG(TAB * sizeof *table); here = young; room = YOUNG; nmores = 0; if (!young || !table) { free(young); free(table); young = NULL; table = NULL; return false; }
    memset(table, 0, TAB * sizeof *table); ntable = 0; used = before = ymost = oldn = oldwas = oldafter = things = 0; oldlimit = 512 * 1024; opened = true; K_length = js_str("length");
    WINDOW = js_objlit(NULL, NULL, 0); NAVIGATOR = js_objlit(NULL, NULL, 0); STORE = O(js_new(K_NATIVE, 0)); BOOLEAN = O(js_new(K_NATIVE, 0)); CANVAS = O(js_new(K_CTX, 0)); nparts = 0;
    for (int i = 0; i < n; i++) { for (int k = 0; k < p[i]->nwords; k++) p[i]->k[k] = js_str(p[i]->words[k]); for (int k = 0; k < p[i]->nvals; k++) p[i]->vals[k] = UNDEF; parts[nparts++] = p[i]; p[i]->start(); js_frame(); }
    return true;
}
void js_close(void) {
    if (!opened) return; for (Obj *o = chain, *n; o; o = n) { n = o->next; if (o->apart) free(o->v); free(o); } chain = NULL; for (int i = 0; i < TAB; i++) for (Str *s = table[i], *n; s; s = n) { n = s->next; free(s); }
    for (int i = 0; i < nholds; i++) holds[i]->v = UNDEF; free(holds); holds = NULL; nholds = 0; while (nmores) free(mores[--nmores]); free(table); free(young); free(seen); free(todo); for (int i = 0; i < nloose; i++) free(loose[i]); free(loose); loose = NULL; nloose = cloose = 0; table = NULL; young = NULL; seen = NULL; todo = NULL; nseen = cseen = ntodo = ctodo = 0; nparts = 0; opened = false;
}
