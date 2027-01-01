/* jsrt.h: what the web app's own code needs to run on a puck. tools/js2cpp.mjs turns a script of js/ into C++ at build time; the C++ it writes uses only what stands here.
   So a page made for the web app is on the device too, from the same lines, and nobody writes it a second time.

   A value is a number, a word, true or false, nothing, or a thing (a list, an object, a function). New things go into a small place that is emptied after every picture (js_frame): what is still in use then
   moves to the big memory. Nothing is ever moved or thrown away while the page's code runs, so that code needs no care about it.
   Words are kept once each, so two of the same are the same pointer. */
#pragma once
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include <initializer_list>
#include <setjmp.h>
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define JS_OUT EXT_RAM_BSS_ATTR                                            /* in the outside memory: the inside one has to keep room for Wi-Fi */
#else
#define JS_OUT
#endif

struct Str { uint32_t hash, rgb; Str *next; uint16_t len; uint8_t asked, used; char c[]; };   /* used: somebody has it, as the sweep finds; rgb: 0xAARRGGBB, if the word is a colour's (asked: 1; 2: it is none; 0: nobody has asked) */
struct Obj;
enum { T_UNDEF, T_NULL, T_BOOL, T_NUM, T_STR, T_OBJ, T_GET };
struct V { uint32_t t; union { float f; int32_t b; const Str *s; Obj *o; }; };
typedef V (*Fn)(V *env, int n, const V *a);
enum { K_ARR, K_OBJ, K_FN, K_BOX, K_CTX, K_NATIVE };
struct Obj { uint8_t kind, old, dirty, mark, own, apart; uint16_t n, cap; V *v; const Str **k; Fn fn; union { Obj *next, *fwd; }; };   /* n values in v; k: the names of an object's; own: its names are its own list, not one of the script's; apart: v has a piece of memory of its own;
   next: the chain of all in the big memory; fwd: where a young one has moved to */

static inline V U_() { V r; r.t = T_UNDEF; r.o = nullptr; return r; }
static inline V NUL_() { V r; r.t = T_NULL; r.o = nullptr; return r; }
static inline V N(float f) { V r; r.t = T_NUM; r.f = f; return r; }
static inline V B(bool b) { V r; r.t = T_BOOL; r.o = nullptr; r.b = b; return r; }
static inline V S(const Str *s) { V r; r.t = T_STR; r.s = s; return r; }
static inline V O(Obj *o) { V r; r.t = T_OBJ; r.o = o; return r; }
#define UNDEF U_()
struct Vs { const V *p; Vs(std::initializer_list<V> l) : p(l.begin()) {} operator const V *() const { return p; } };   /* values in a row, for as long as the line they stand in */

void js_bad(const char *what);                                             /* something the web would have stopped at; counted, and said once on the serial line */
extern int js_bads;
float js_tonum(V v); bool js_truthy_slow(V v);
static inline float num(V v) { return __builtin_expect(v.t == T_NUM, 1) ? v.f : js_tonum(v); }
static inline float num(float v) { return v; }
static inline float num(int v) { return (float)v; }
static inline float num(bool v) { return v ? 1.f : 0.f; }
static inline bool tru(V v) { return v.t == T_OBJ ? true : v.t == T_BOOL ? v.b != 0 : js_truthy_slow(v); }
static inline bool tru(float f) { return f != 0 && f == f; }
static inline bool tru(int f) { return f != 0; }
static inline bool tru(bool f) { return f; }
static inline V val(V v) { return v; }
static inline V val(float f) { return N(f); }
static inline V val(int f) { return N((float)f); }
static inline V val(bool f) { return B(f); }
static inline bool eq(V a, V b) { return a.t == b.t && (a.t == T_NUM ? a.f == b.f : a.t == T_BOOL ? a.b == b.b : a.t <= T_NULL ? true : a.t == T_STR ? a.s == b.s : a.o == b.o); }

const Str *js_str(const char *s, int len = -1);
Obj *js_new(int kind, int cap);
void js_dirty(Obj *o);
static inline void keep(Obj *o, V v) { if (__builtin_expect(o->old && v.t >= T_OBJ && !o->dirty, 0)) js_dirty(o); }
V js_arr(const V *a, int n); V js_objlit(const Str **k, const V *a, int n); V js_fn(Fn f, const V *caps, int n);
static inline Obj *box(V v) { Obj *o = js_new(K_BOX, 1); o->n = 1; o->v[0] = v; keep(o, v); return o; }
static inline void bset(Obj *o, V v) { o->v[0] = v; keep(o, v); }

/* a place in the script that reads or writes a name of an object: the name, and where it was found last. A script's places are kept side by side in the order of its lines */
struct JsPlace { const Str *k; uint8_t at; }; extern JsPlace *js_places; extern const uint8_t *js_tables; extern const Str **js_words, ***js_keytabs;
V js_get_slow(V o, const Str *k, uint8_t *at); void js_set(V o, const Str *k, V v, uint8_t *at); void js_setlen(V o, float n);
V get(V o, int place); float getn(V o, int place); void set(V o, int place, V v);   /* get and idx: the value; getn and idxn: the number there */
V idx(V o, int i); float idxn(V o, int i); void setidx(V o, int i, V v); V js_idx_slow(V o, V i); void js_setidx_slow(V o, V i, V v);
static inline V idx(V o, float i) { return idx(o, (int)i); }
static inline V idx(V o, V i) { return i.t == T_NUM && o.t == T_OBJ && o.o->kind == K_ARR ? idx(o, (int)i.f) : js_idx_slow(o, i); }
static inline float idxn(V o, float i) { return idxn(o, (int)i); }
static inline float idxn(V o, V i) { return num(idx(o, i)); }
static inline void setidx(V o, float i, V v) { setidx(o, (int)i, v); }
static inline void setidx(V o, V i, V v) { if (i.t == T_NUM) setidx(o, (int)i.f, v); else js_setidx_slow(o, i, v); }
V js_arr2(float a, float b); V js_arr3(float a, float b, float c); V js_arr4(float a, float b, float c, float d); V js_table(int at);   /* a list of so many numbers; a list or an object out of the script's table */
/* the sums with three numbers of js/avatar-body.js */
V js_add3(V a, V b, float k); V js_sub3(V a, V b); float js_dot3(V a, V b); float js_len3(V a); V js_cross3(V a, V b); V js_mid3(V a, V b); V js_unit3(V a, V or_); V js_pull3(V a, V b, float l, V both); V js_spring3(V p, V v, V q, V goal, float k, float c, float m); V js_after3(V v, V p, V was, V f);
float js_len(V o);
V js_call(V f, int n, const V *a);
V js_mcall(V o, const Str *k, int m, int n, const V *a);                   /* m: which method of a list, a word or the canvas it can be */
/* the same with few things, which go along in registers; km: the word's number in the script, and above it m */
V js_call0(V f); V js_call1(V f, V a); V js_call2(V f, V a, V b); V js_mcall0(V o, int km); V js_mcall1(V o, int km, V a); V js_mcall2(V o, int km, V a, V b);
V js_mcall1f(V o, int km, float a); V js_mcall2f(V o, int km, float a, float b); V js_mcall3f(V o, int km, float a, float b, float c); V js_mcall4f(V o, int km, float a, float b, float c, float d); V js_mcall5f(V o, int km, float a, float b, float c, float d, float e); V js_mcall6f(V o, int km, float a, float b, float c, float d, float e, float f);
V js_add(V a, V b);
static inline V js_add(V a, float b) { return a.t == T_NUM ? N(a.f + b) : js_add(a, N(b)); }
static inline V js_add(float a, V b) { return b.t == T_NUM ? N(a + b.f) : js_add(N(a), b); }
void js_push(V arr, V v); void js_push_all(V arr, V from);                 /* [...from] */
void js_assign(V to, V from);                                              /* {...from} */
void js_put(V o, const Str *k, V v);
const Str *js_tostr(V v); const Str *js_typeof(V v);
V js_slice(V arr, int from);                                               /* the rest of a list, for [a, ...b] and (...b) */
V js_keys(V o); V js_entries(V o); V js_fromEntries(V l); V js_iota(V n); V js_newarr(V n); V js_copy(V v); V js_json(V v);
bool js_retest(const char *any, V s);
V js_global(const char *name);
float js_random(void); float js_parseint(V s, float base); float js_hypot(int n, const V *a); float js_minmax(bool big, int n, const V *a);
static inline float mn(float a, float b) { return a < b ? a : b; }
static inline float mx(float a, float b) { return a > b ? a : b; }
static inline float sgn(float a) { return a > 0 ? 1.f : a < 0 ? -1.f : 0.f; }
static inline float hyp(float a, float b) { return sqrtf(a * a + b * b); }
static inline float hyp(float a, float b, float c) { return sqrtf(a * a + b * b + c * c); }
static inline float rnd(float a) { return floorf(a + .5f); }
static inline float powr(float a, float b) { if (b == 2) return a * a; if (a < 0 && a > -1e-6f) a = 0; return b == .5f ? sqrtf(a) : powf(a, b); }   /* cos(PI / 2) is a hair over 0 with the web's long numbers and a hair under it with these */

/* a script's part: its words, its own values, and the start of it */
struct JsPart { const char *const *words; const Str **k; int nwords; V *vals; int nvals; void (*start)(void); };
bool js_open(const JsPart *const *parts, int n);                           /* false: no memory for it */
void js_close(void); bool js_is_open(void);
extern jmp_buf js_full; extern bool js_full_on;                            /* where it goes on when there is no memory left, if that is on: only js_close may follow */
void js_frame(void);                                                       /* after every picture, with none of the page's code running */
struct JsHold { V v; }; void js_hold(JsHold *h);                           /* a value that the C side keeps: held until js_close */
typedef struct { uint32_t young, old, most, things, words; } js_mem_t; js_mem_t js_mem(void);

/* what the C side gives: */
extern "C" void js_store_get(const char *key, char *out, int len); extern "C" void js_store_set(const char *key, const char *v);
V js_canvas(void); uint32_t js_rgb(const Str *s);                           /* 0xAARRGGBB; 0: none */
V js_ctx_call(int m, int n, const V *a); V js_ctx_get(const Str *k); void js_ctx_set(const Str *k, V v);
