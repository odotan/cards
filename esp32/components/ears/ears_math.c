/* ears_math.c: see ears_math.h */
#include "ears_math.h"
#include <math.h>
#ifdef ESP_PLATFORM
#include "sdkconfig.h"
#endif
#if CONFIG_IDF_TARGET_ESP32S3

int32_t ears_dot(const int8_t *a, const int8_t *b, int n) {
    int32_t s; n >>= 4;
    __asm__ volatile(
        "ee.zero.accx\n"
        "ee.vld.128.ip q0, %[a], 16\n"
        "loopnez %[n], 1f\n"
        "ee.vld.128.ip q1, %[b], 16\n"
        "ee.vmulas.s8.accx.ld.ip q0, %[a], 16, q0, q1\n"
        "1:\n"
        "rur.accx_0 %[s]\n"
        : [a] "+r"(a), [b] "+r"(b), [s] "=r"(s) : [n] "r"(n) : "memory");
    return s;
}

void ears_rows48(const int8_t *a, const int8_t *rows, int n, int32_t *out) {
    int32_t s;
    __asm__ volatile(
        "ee.vld.128.ip q0, %[a], 16\n"
        "ee.vld.128.ip q1, %[a], 16\n"
        "ee.vld.128.ip q2, %[a], 16\n"
        "ee.vld.128.ip q3, %[r], 16\n"
        "loopnez %[n], 1f\n"
        "ee.zero.accx\n"
        "ee.vmulas.s8.accx.ld.ip q3, %[r], 16, q3, q0\n"
        "ee.vmulas.s8.accx.ld.ip q3, %[r], 16, q3, q1\n"
        "ee.vmulas.s8.accx.ld.ip q3, %[r], 16, q3, q2\n"
        "rur.accx_0 %[s]\n"
        "s32i.n %[s], %[o], 0\n"
        "addi.n %[o], %[o], 4\n"
        "1:\n"
        : [a] "+r"(a), [r] "+r"(rows), [o] "+r"(out), [s] "=&r"(s) : [n] "r"(n) : "memory");
}

/* Sixteen sums of 20 bits stand side by side in QACC. With weights of at most 8 and numbers of at most 127, 512 products can't leave them, so after so many they are taken out */
typedef struct { uint32_t l[8], h[8]; } __attribute__((aligned(16))) lanes;
static inline void take(lanes *v) {
    uint32_t *p = v->l, *q = v->h;
    __asm__ volatile(
        "ee.st.qacc_l.l.128.ip %[p], 16\n"
        "ee.st.qacc_l.h.32.ip %[p], 4\n"
        "ee.st.qacc_h.l.128.ip %[q], 16\n"
        "ee.st.qacc_h.h.32.ip %[q], 4\n"
        : [p] "+r"(p), [q] "+r"(q) : : "memory");
}
static inline const int8_t *add(const int8_t **from, const int8_t *x, int n) {   /* n times 16 columns */
    const int8_t *w = *from;
    __asm__ volatile(
        "ee.zero.qacc\n"
        "ee.vld.128.ip q0, %[w], 16\n"
        "loopnez %[n], 1f\n"
        "ee.vld.128.ip q1, %[x], 16\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 0\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 1\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 2\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 3\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 4\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 5\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 6\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 7\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 8\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 9\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 10\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 11\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 12\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 13\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 14\n"
        "ee.vsmulas.s8.qacc.ld.incp q0, %[w], q0, q1, 15\n"
        "1:\n"
        : [w] "+r"(w), [x] "+r"(x) : [n] "r"(n) : "memory");
    *from = w - 16; return x;                               /* the last one was loaded for nothing */
}
#define EACH(b, F, at) F(at, (int32_t)(b[0] << 12) >> 12) F(at + 1, (int32_t)(b[0] >> 20 << 12 | b[1] << 24) >> 12) F(at + 2, (int32_t)(b[1] << 4) >> 12) F(at + 3, (int32_t)(b[1] >> 28 << 12 | b[2] << 16) >> 12) \
    F(at + 4, (int32_t)(b[2] >> 16 << 12 | b[3] << 28) >> 12) F(at + 5, (int32_t)(b[3] << 8) >> 12) F(at + 6, (int32_t)(b[3] >> 24 << 12 | b[4] << 20) >> 12) F(at + 7, (int32_t)b[4] >> 12)
void ears_sum16(const int8_t *w, const int8_t *x, int k, int32_t out[16]) {
    lanes v; for (int r = 0; r < 16; r++) out[r] = 0;
    while (k > 0) {
        const int n = k > 512 ? 512 : k; k -= n; x = add(&w, x, n >> 4); take(&v);
#define F(r, s) out[r] += (s);
        EACH(v.l, F, 0) EACH(v.h, F, 8)
#undef F
    }
}
void ears_line16(const int8_t *w, const int8_t *x, int k, const float *s, const float *b, float step, float *y) {
    if (k > 512) { int32_t sum[16]; ears_sum16(w, x, k, sum); for (int r = 0; r < 16; r++) y[r] = b[r] + sum[r] * step * s[r]; return; }
    lanes v; add(&w, x, k >> 4); take(&v);
#define F(r, q) y[r] = b[r] + (float)(q) * step * s[r];
    EACH(v.l, F, 0) EACH(v.h, F, 8)
#undef F
}

float ears_top(const float *x, int n) {
    float top = 0, a, m;
    __asm__ volatile(
        "loopnez %[n], 1f\n"
        "lsi %[a], %[x], 0\n"
        "abs.s %[m], %[a]\n"
        "addi.n %[x], %[x], 4\n"
        "olt.s b0, %[t], %[m]\n"
        "movt.s %[t], %[m], b0\n"
        "1:\n"
        : [x] "+r"(x), [t] "+f"(top), [a] "=&f"(a), [m] "=&f"(m) : [n] "r"(n) : "b0", "memory");
    return top;
}
void ears_round(const float *x, int n, float by, int8_t *out) {
    float a, b; int i, j;
    __asm__ volatile(
        "srli %[n], %[n], 1\n"
        "loopnez %[n], 1f\n"
        "lsi %[a], %[x], 0\n"
        "lsi %[b], %[x], 4\n"
        "mul.s %[a], %[a], %[y]\n"
        "mul.s %[b], %[b], %[y]\n"
        "addi.n %[x], %[x], 8\n"
        "round.s %[i], %[a], 0\n"
        "round.s %[j], %[b], 0\n"
        "s8i %[i], %[o], 0\n"
        "s8i %[j], %[o], 1\n"
        "addi.n %[o], %[o], 2\n"
        "1:\n"
        : [x] "+r"(x), [o] "+r"(out), [n] "+r"(n), [a] "=&f"(a), [b] "=&f"(b), [i] "=&r"(i), [j] "=&r"(j) : [y] "f"(by) : "memory");
}

void ears_unpack(const uint8_t *from, int pairs, int8_t *w) {
    static const int8_t low[16] __attribute__((aligned(16))) = { 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15 };
    static const int8_t mid[16] __attribute__((aligned(16))) = { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8 };
    const int8_t *l = low, *m = mid; const int by = 4;
    __asm__ volatile(
        "ee.vld.128.ip q6, %[l], 0\n"
        "ee.vld.128.ip q7, %[m], 0\n"
        "wsr.sar %[by]\n"
        "loopnez %[n], 1f\n"
        "ee.vld.128.ip q0, %[f], 16\n"
        "ee.vsr.32 q1, q0\n"
        "ee.andq q0, q0, q6\n"
        "ee.andq q1, q1, q6\n"
        "ee.vsubs.s8 q0, q0, q7\n"
        "ee.vsubs.s8 q1, q1, q7\n"
        "ee.vst.128.ip q0, %[w], 16\n"
        "ee.vst.128.ip q1, %[w], 16\n"
        "1:\n"
        : [f] "+r"(from), [w] "+r"(w), [l] "+r"(l), [m] "+r"(m) : [n] "r"(pairs), [by] "r"(by) : "memory");
}

#else

int32_t ears_dot(const int8_t *a, const int8_t *b, int n) { int32_t s = 0; for (int i = 0; i < n; i++) s += a[i] * b[i]; return s; }
void ears_rows48(const int8_t *a, const int8_t *rows, int n, int32_t *out) { for (int j = 0; j < n; j++) out[j] = ears_dot(a, rows + 48 * j, 48); }
void ears_sum16(const int8_t *w, const int8_t *x, int k, int32_t out[16]) { for (int r = 0; r < 16; r++) out[r] = 0; for (int i = 0; i < k; i++) for (int r = 0; r < 16; r++) out[r] += w[16 * i + r] * x[i]; }
void ears_line16(const int8_t *w, const int8_t *x, int k, const float *s, const float *b, float step, float *y) { int32_t sum[16]; ears_sum16(w, x, k, sum); for (int r = 0; r < 16; r++) y[r] = b[r] + sum[r] * step * s[r]; }
float ears_top(const float *x, int n) { float top = 0; for (int i = 0; i < n; i++) if (fabsf(x[i]) > top) top = fabsf(x[i]); return top; }
void ears_round(const float *x, int n, float by, int8_t *out) { for (int i = 0; i < n; i++) out[i] = (int8_t)lrintf(x[i] * by); }
void ears_unpack(const uint8_t *from, int pairs, int8_t *w) { for (int p = 0; p < pairs; p++) for (int r = 0; r < 16; r++) { const int b = from[16 * p + r]; w[32 * p + r] = (int8_t)((b & 15) - 8); w[32 * p + 16 + r] = (int8_t)((b >> 4) - 8); } }

#endif
