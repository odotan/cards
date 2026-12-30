/* ears.c: see ears.h. The steps in their order: the sound as 80 bands every 10 ms, two convolutions that leave a frame for every 80 ms, sixteen Conformer blocks, a likelihood for each of 1,024 pieces of words, and the search for the most likely row of them.
   The weights have 4 or 8 bits, and what they meet is rounded to 8 bits with a step for each frame; all else is float. Matrices are read from the flash once for a whole piece of speech, some at a time in the quick memory (README.md) */
#include "ears.h"
#include <math.h>
#include <string.h>
#include "ears_math.h"
#include "ears_words.h"

enum { D = 176, HEADS = 4, PART = D / HEADS, PART16 = 48, INNER = 704, TAPS = 31, BLOCKS = 16, C = 64, PIECES = 1024, BLANK = PIECES, BANDS = 80, HOP = 160, WIN = 400, FFT = 512,
    ROWS0 = EARS_MOST / HOP + 1, ROWS2 = (ROWS0 / 2 + 1) / 2 + 1, FRAMES = (ROWS2 + 1) / 2, FRAMES16 = (FRAMES + 15) & ~15,   /* the most of each: every 10, 40 and 80 ms */
    EMB = 192, GRU = 384, BEAM = 4, TOP = 6, NODES = 1 + BEAM * FRAMES, QUICK = 11264, SIDE = TAPS / 2,
    AHEAD = 6, SLIDE = 36 };   /* AHEAD: a frame is worked out anew until so many have come behind it, then it stays; SLIDE, in threes: so many go at once when there is no more room */   /* QUICK: 16 rows of the widest matrix, or 64 of the others */
#define SIGMA_AT 12
#define SIGMA_BY 64
#define SIGMA_N (2 * SIGMA_AT * SIGMA_BY + 2)

typedef struct { const void *w; const float *scale, *bias; int n, k; } mat;   /* n rows of k */
typedef struct { const float *gain, *bias; } norm;
typedef struct { norm in_a, in_att, in_conv, in_b, out; mat a1, a2, qkv, merge, pos, glu, last, b1, b2; const float *u, *v, *tap, *tap_bias; } block;
typedef struct { int16_t piece; int16_t before; } node;      /* a row of pieces, as its last one and the row before that */
typedef struct { int node, many; float blank, piece, lm; int state; } row;   /* log likelihoods: that end with a blank, or with their last piece; lm: what the language model says to all of its pieces; state: which of the memories is its */
typedef struct { float a, b; } two;
typedef struct { row live[BEAM]; int n; } search;
typedef struct { int rows, have0, have1; float bands[3][BANDS], ahead[BANDS], c1[3][BANDS / 2][C], top[3][BANDS / 2]; } sound;   /* how far the sound has been gone through, and the last rows on the way */

struct ears {
    const float *window, *w1, *b1, *mean, *std; mat conv2, front, pair, head, emb, gru_in, gru_back, gru_out; block blocks[BLOCKS]; const uint8_t *words[PIECES]; const word_list *only; void *only_room; float alpha, beta; bool lm;
    uint16_t band_from[BANDS], band_n[BANDS]; float band[2 * FFT]; float sigma[SIGMA_N]; two turn[FFT / 2]; uint16_t swap[FFT];
    float step[ROWS2]; sound so_far, end; float rows[ROWS2 * D];
    int8_t conv2_w[C * 576] __attribute__((aligned(16)));
    int8_t where[(2 * FRAMES - 1) * D] __attribute__((aligned(16)));   /* the waves that say how far apart two frames are */
    float x[FRAMES * D]; float big[FRAMES * INNER] __attribute__((aligned(16))); float mid[(FRAMES > 128 ? FRAMES : 128) * D];
    int8_t xq[FRAMES * INNER] __attribute__((aligned(16)));
    /* what each block keeps of the frames that stay: what the later ones look at, and those beside the first that is worked out anew. dist: how far apart two frames are, as each block sees it, the same for every speech */
    struct { int8_t keys[HEADS][FRAMES][PART16], dist[HEADS][2 * FRAMES][PART16], vals[HEADS][PART][FRAMES16] __attribute__((aligned(16))); float key_s[HEADS][FRAMES], val_s[HEADS][FRAMES], dist_s[HEADS][2 * FRAMES], side[SIDE][D]; } kept[BLOCKS] __attribute__((aligned(16)));
    int held, did; bool far;                                 /* so many frames stay; so many were worked out the last time; dist is there */
    node nodes[NODES]; int nodes_n; struct { float hidden[2 * BEAM][GRU], says[2 * BEAM][PIECES + 1]; } lm_now, lm_held; search held_rows; int held_nodes;   /* held: as the search stood behind the frames that stay */
    float patch_row[BANDS / 4][C], line[C * BANDS / 4], gain; int8_t *quick; float *fft;                               /* both the same quick memory, never at once */
    ears_both both; int8_t *quick2;                          /* somebody who shares the work, and his quick memory */
};
/* A part of the frames that are worked out, m from lo on: whoever has it works in its own places of the big tables */
typedef struct { ears *e; int lo, m; int8_t *quick, *xq; float *x, *big, *mid, *step; } part;
static part part_of(ears *e, int lo, int m, int who) { return (part){ e, lo, m, who ? e->quick2 : e->quick, e->xq + lo * INNER, e->x + lo * D, e->big + lo * INNER, e->mid + lo * D, e->step + lo }; }
size_t ears_room(void) { return sizeof(ears); }

/* ---------- small sums ---------- */
static inline float expo(float x) {                          /* e to the x, right to about 1 in 50,000 */
    if (x < -87) return 0; if (x > 87) x = 87; const float y = x * 1.44269504f; const int i = (int)(y + (y < 0 ? -.5f : .5f)); const float f = y - i;
    union { float f; int32_t i; } u = { .f = 1 + f * (.693147f + f * (.240227f + f * (.0555041f + f * (.00961813f + f * .00133336f)))) }; u.i += i * (1 << 23); return u.f;
}
static inline float sigma(const ears *e, float x) { if (x <= -SIGMA_AT) return expo(x); if (x >= SIGMA_AT) return 1; const float a = (x + SIGMA_AT) * SIGMA_BY; const int i = (int)a; return e->sigma[i] + (e->sigma[i + 1] - e->sigma[i]) * (a - i); }
static void swish(const ears *e, float *x, int n) { const float *s = e->sigma; for (float *to = x + n; x < to; x++) { const float v = *x; if (v > -SIGMA_AT && v < SIGMA_AT) { const float a = (v + SIGMA_AT) * SIGMA_BY; const int i = (int)a; const float l = s[i]; *x = v * (l + (s[i + 1] - l) * (a - i)); } else if (v < 0) *x = 0; } }
static inline float both(float a, float b) { if (a < b) { const float t = a; a = b; b = t; } return b < a - 20 ? a : a + logf(1 + expo(b - a)); }   /* log(e^a + e^b) */
static float round8(const float *x, int n, int8_t *out) {   /* the step between two whole numbers; n even */
    const float top = ears_top(x, n); if (top < 1e-30f) { memset(out, 0, n); return 0; } ears_round(x, n, 127 / top, out); return top / 127;
}
static void normal(const norm *q, const float *x, int t, float *y) {
    for (; t--; x += D, y += D) {
        float m = 0, v = 0; for (int i = 0; i < D; i++) m += x[i]; m /= D; for (int i = 0; i < D; i++) v += (x[i] - m) * (x[i] - m); v = 1 / sqrtf(v / D + 1e-5f); for (int i = 0; i < D; i++) y[i] = q->gain[i] * (x[i] - m) * v + q->bias[i];
    }
}
/* y = a weights matrix times each of t frames that round8 has rounded. Frames and weights go through the quick memory in pieces that fit */
static void times4(int8_t *quick, const mat *m, const int8_t *x, const float *step, int t, float *y) {
    const int some = QUICK / (16 * m->k); int8_t *w = quick;
    for (int g = 0; g < m->n / 16; g += some) {
        const int now = m->n / 16 - g < some ? m->n / 16 - g : some; ears_unpack((const uint8_t *)m->w + g * m->k * 8, now * m->k / 2, w);
        for (int i = 0; i < t; i++) for (int j = 0; j < now; j++) {
            const int at = 16 * (g + j); ears_line16(w + j * 16 * m->k, x + i * m->k, m->k, m->scale + at, m->bias + at, step[i], y + i * m->n + at);
        }
    }
}
static void times8(int8_t *quick, const mat *m, const int8_t *x, const float *step, int t, float *y, int wide) {   /* wide: from one frame of y to the next */
    const int some = QUICK / m->k; int8_t *q = quick;
    for (int i = 0; i < t; i += some) {
        const int now = t - i < some ? t - i : some; memcpy(q, x + i * m->k, now * m->k); const int8_t *w = m->w;
        for (int n = 0; n < m->n; n++, w += m->k) { const float sc = m->scale[n], b = m->bias[n]; for (int j = 0; j < now; j++) y[(i + j) * wide + n] = b + ears_dot(w, q + j * m->k, m->k) * (sc * step[i + j]); }
    }
}
static void step8(const float *x, int t, int k, int8_t *xq, float *step) { for (int i = 0; i < t; i++) step[i] = round8(x + i * k, k, xq + i * k); }

/* ---------- the files ---------- */
typedef struct { const uint8_t *p; size_t at, n; bool bad; } reads;
static const void *next(reads *r, size_t n) { r->at = (r->at + 15) & ~(size_t)15; if (r->at + n > r->n) { r->bad = true; return NULL; } const void *p = r->p + r->at; r->at += n; return p; }
static mat matrix(reads *r, int n, int k, int bits) { mat m = { .n = n, .k = k }; m.w = next(r, (size_t)n * k * bits / 8); m.scale = next(r, 4 * n); m.bias = next(r, 4 * n); return m; }
static norm norm_of(reads *r) { norm q; q.gain = next(r, 4 * D); q.bias = next(r, 4 * D); return q; }

ears *ears_open(const uint8_t *model, size_t model_n, const uint8_t *lm, size_t lm_n, void *room, void *fast) {
    static const uint32_t want[15] = { 1, D, HEADS, INNER, TAPS, BLOCKS, C, PIECES, 4, 0, 3, 8, 64, 2, 0 };
    ears *e = room; if (!e || !fast || model_n < 64 || memcmp(model, "TNM1", 4) || memcmp(model + 4, want, sizeof want)) return NULL; memset(e, 0, sizeof *e); e->quick = fast; e->fft = fast;
    reads r = { model, 64, model_n, false }; e->window = next(&r, 4 * WIN); const float *mel = next(&r, 4 * (FFT / 2 + 1) * BANDS); e->w1 = next(&r, 4 * C * 9); e->b1 = next(&r, 4 * C); e->conv2 = matrix(&r, C, 576, 8); e->front = matrix(&r, D, C * BANDS / 4, 8); e->pair = matrix(&r, D, 2 * D, 8);
    for (int i = 0; i < BLOCKS; i++) {
        block *b = &e->blocks[i]; b->in_a = norm_of(&r); b->a1 = matrix(&r, INNER, D, 4); b->a2 = matrix(&r, D, INNER, 4); b->in_att = norm_of(&r); b->qkv = matrix(&r, 3 * D, D, 4); b->merge = matrix(&r, D, D, 4); b->pos = matrix(&r, D, D, 8); b->u = next(&r, 4 * D); b->v = next(&r, 4 * D);
        b->in_conv = norm_of(&r); b->glu = matrix(&r, 2 * D, D, 4); b->tap = next(&r, 4 * D * TAPS); b->tap_bias = next(&r, 4 * D); b->last = matrix(&r, D, D, 4); b->in_b = norm_of(&r); b->b1 = matrix(&r, INNER, D, 4); b->b2 = matrix(&r, D, INNER, 4); b->out = norm_of(&r);
    }
    e->head = matrix(&r, PIECES + 1, D, 8); const uint8_t *s = next(&r, 0); if (r.bad) return NULL; size_t at = s - model; for (int i = 0; i < PIECES; i++) { if (at >= model_n) return NULL; e->words[i] = model + at; at += 1 + model[at]; } r.at = at; e->mean = next(&r, 4 * BANDS); e->std = next(&r, 4 * BANDS); if (r.bad || r.at != model_n) return NULL;
    memcpy(e->conv2_w, e->conv2.w, sizeof e->conv2_w); e->conv2.w = e->conv2_w;
    if (lm) {
        uint32_t h[7]; if (lm_n < 32 || memcmp(lm, "TLM1", 4)) return NULL; memcpy(h, lm + 4, sizeof h); if (h[0] != PIECES + 1 || h[1] != EMB || h[2] != GRU) return NULL; e->alpha = h[3] ? h[3] / 100.0f : .3f; e->beta = h[4] ? h[4] / 100.0f : .5f;
        reads q = { lm, 32, lm_n, false }; e->emb = matrix(&q, PIECES + 1, EMB, 8); e->gru_in = matrix(&q, 3 * GRU, EMB, 8); e->gru_back = matrix(&q, 3 * GRU, GRU, 8); e->gru_out = matrix(&q, PIECES + 1, GRU, 8); if (q.bad || q.at != lm_n) return NULL; e->lm = true;
    }
    ears_new(e, 1); int n = 0; for (int b = 0; b < BANDS; b++) { int from = 0, to = FFT / 2; while (from < to && mel[from * BANDS + b] == 0) from++; while (to > from && mel[to * BANDS + b] == 0) to--; e->band_from[b] = (uint16_t)from; e->band_n[b] = (uint16_t)(to - from + 1); if (n + to - from + 1 > 2 * FFT) return NULL; for (int i = from; i <= to; i++) e->band[n++] = mel[i * BANDS + b]; }
    for (int i = 0; i < SIGMA_N; i++) e->sigma[i] = 1 / (1 + expf(SIGMA_AT - (float)i / SIGMA_BY));
    for (int i = 0; i < FFT / 2; i++) e->turn[i] = (two){ cosf(2 * (float)M_PI * i / FFT), -sinf(2 * (float)M_PI * i / FFT) }; for (int i = 0; i < FFT; i++) { int v = 0; for (int b = 1, k = i; b < FFT; b <<= 1, k >>= 1) v = v << 1 | (k & 1); e->swap[i] = (uint16_t)v; }
    for (int i = 0; i < 2 * FRAMES - 1; i++) for (int j = 0; j < D / 2; j++) { const float a = (float)(FRAMES - 1 - i) * powf(10000, -2.0f * j / D); e->where[i * D + 2 * j] = (int8_t)lrintf(127 * sinf(a)); e->where[i * D + 2 * j + 1] = (int8_t)lrintf(127 * cosf(a)); }   /* from the furthest in the past to the furthest ahead */
    return e;
}

/* ---------- the sound ---------- */
static void frame_in(const ears *e, const int16_t *pcm, int n, int t, float *z) {   /* 400 numbers around that moment, into every other place of z */
    for (int i = 0, at = t * HOP - WIN / 2; i < WIN; i++, at++) { float v = 0; if (at >= 0 && at < n) v = pcm[at] - (at ? .97f * pcm[at - 1] : 0); z[2 * e->swap[i]] = v * e->gain * e->window[i]; }
}
static void bands_of(const ears *e, const float *power, float *out) { const float *w = e->band; for (int b = 0; b < BANDS; b++) { float s = 0; const float *p = power + e->band_from[b]; for (int i = 0; i < e->band_n[b]; i++) s += *w++ * p[i]; out[b] = (logf(s + 5.9604645e-8f) - e->mean[b]) / e->std[b]; } }
static void two_rows(const ears *e, const int16_t *pcm, int n, int t, float *a, float *b) {   /* the bands at the moments t and t + 1: one goes through as the real part, the other as the imaginary one */
    float *z = e->fft; memset(z, 0, sizeof(float) * 2 * FFT); frame_in(e, pcm, n, t, z); frame_in(e, pcm, n, t + 1, z + 1);
    for (int half = 1; half < FFT; half <<= 1) for (int k = 0, by = FFT / 2 / half; k < half; k++) {
        const two w = e->turn[k * by]; for (int i = k; i < FFT; i += 2 * half) { float *p = z + 2 * i, *q = p + 2 * half; const float x = q[0] * w.a - q[1] * w.b, y = q[0] * w.b + q[1] * w.a; q[0] = p[0] - x; q[1] = p[1] - y; p[0] += x; p[1] += y; }
    }
    float *pa = z + 2 * FFT, *pb = pa + FFT / 2 + 1;
    for (int i = 0; i <= FFT / 2; i++) { const float *p = z + 2 * i, *q = z + 2 * ((FFT - i) & (FFT - 1)); const float ar = p[0] + q[0], ai = p[1] - q[1], br = p[1] + q[1], bi = q[0] - p[0]; pa[i] = (ar * ar + ai * ai) / 4; pb[i] = (br * br + bi * bi) / 4; }
    bands_of(e, pa, a); bands_of(e, pb, b);
}
/* Rows for every 40 ms, on from where s stands and up to before to. Rows of bands and of the first convolution are made when the next step needs them, three at a time are kept */
static void rows_to(ears *e, sound *s, const int16_t *pcm, int n, int to2) {
    const int t0 = n / HOP + 1, t1 = (t0 - 1) / 2 + 1, from = s->rows; static const float none[BANDS]; int8_t *flat = (int8_t *)e->big; const int wide = C * BANDS / 4; if (to2 <= from) return;
    for (int t = from; t < to2; t++) {
        for (; s->have1 < t1 && s->have1 <= 2 * t + 1; s->have1++) {
            for (; s->have0 < t0 && s->have0 <= 2 * s->have1 + 1; s->have0++) { float *to = s->bands[s->have0 % 3]; if (s->have0 & 1) memcpy(to, s->ahead, sizeof s->ahead); else two_rows(e, pcm, n, s->have0, to, s->ahead); if (s->have0 == t0 - 1) memset(to, 0, sizeof s->bands[0]); }
            const float *in[3]; for (int i = 0; i < 3; i++) { const int k = 2 * s->have1 - 1 + i; in[i] = k < 0 || k >= t0 ? none : s->bands[k % 3]; }
            for (int f = 0; f < BANDS / 2; f++) {
                float v[9], top = 0, *o = s->c1[s->have1 % 3][f]; for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) { const int k = 2 * f - 1 + j; v[3 * i + j] = k < 0 || k >= BANDS ? 0 : in[i][k]; }
                const float *w = e->w1; for (int c = 0; c < C; c++, w += 9) { const float y = e->b1[c] + w[0] * v[0] + w[1] * v[1] + w[2] * v[2] + w[3] * v[3] + w[4] * v[4] + w[5] * v[5] + w[6] * v[6] + w[7] * v[7] + w[8] * v[8]; o[c] = y > 0 ? y : 0; if (y > top) top = y; } s->top[s->have1 % 3][f] = top;
            }
        }
        int8_t *const patch = e->quick; float (*const row2)[C] = e->patch_row, *const line = e->line;
        for (int part = 0; part < 2; part++) {               /* ten places of the row at a time in the quick memory */
            float step[10]; for (int f = 0; f < 10; f++) {
                const float *in[9]; float top = 0; for (int i = 0; i < 9; i++) { const int k = 2 * t - 1 + i / 3, q = 2 * (10 * part + f) - 1 + i % 3; in[i] = k < 0 || k >= t1 || q < 0 || q >= BANDS / 2 ? NULL : s->c1[k % 3][q]; if (in[i] && s->top[k % 3][q] > top) top = s->top[k % 3][q]; }
                int8_t *p = patch + 576 * f; const float by = top > 1e-30f ? 127 / top : 0; step[f] = top / 127; for (int i = 0; i < 9; i++) if (in[i]) for (int c = 0; c < C; c++) p[9 * c + i] = (int8_t)(int)(in[i][c] * by + .5f); else for (int c = 0; c < C; c++) p[9 * c + i] = 0;
            }
            for (int c = 0; c < C; c++) for (int f = 0; f < 10; f++) { const float y = e->conv2.bias[c] + ears_dot(e->conv2_w + 576 * c, patch + 576 * f, 576) * (e->conv2.scale[c] * step[f]); row2[10 * part + f][c] = y > 0 ? y : 0; }
        }
        for (int c = 0; c < C; c++) for (int f = 0; f < BANDS / 4; f++) line[BANDS / 4 * c + f] = row2[f][c]; e->step[t - from] = round8(line, wide, flat + (t - from) * wide);
    }
    float *y = e->rows + from * D; times8(e->quick, &e->front, flat, e->step, to2 - from, y, D); const float root = sqrtf(D); for (int i = 0; i < (to2 - from) * D; i++) y[i] *= root; s->rows = to2;
}
/* A frame for every 80 ms: into x from the first on that does not stay; answers how many there are in all. What no later sound can change is kept for the next time */
static int listen(ears *e, const int16_t *pcm, int n) {
    const int t2 = ((n / HOP) / 2) / 2 + 1, sure = n < WIN ? 0 : (n - WIN / 2) / HOP; rows_to(e, &e->so_far, pcm, n, (sure + 1) / 4); e->end = e->so_far; rows_to(e, &e->end, pcm, n, t2);
    if (t2 & 1) memset(e->rows + t2 * D, 0, sizeof(float) * D); const int frames = (t2 + 1) / 2, from = e->held; step8(e->rows + 2 * from * D, frames - from, 2 * D, e->xq, e->step); times8(e->quick, &e->pair, e->xq, e->step, frames - from, e->x, D); return frames;
}
void ears_gain(ears *e, float gain) { e->gain = gain / 32768; }
void ears_new(ears *e, float gain) { memset(&e->so_far, 0, sizeof e->so_far); e->held = 0; ears_gain(e, gain); }

/* ---------- a Conformer block, in steps, each of which can be shared: a step needs all of the one before ---------- */
static void feed(const part *p, const norm *q, const mat *m1, const mat *m2) {
    const ears *e = p->e; const int t = p->m; normal(q, p->x, t, p->mid); step8(p->mid, t, D, p->xq, p->step); times4(p->quick, m1, p->xq, p->step, t, p->big); swish(e, p->big, t * INNER); step8(p->big, t, INNER, p->xq, p->step); times4(p->quick, m2, p->xq, p->step, t, p->mid); for (int i = 0; i < t * D; i++) p->x[i] += .5f * p->mid[i];
}
static void pad(const float *x, const float *plus, int8_t *out, float *step) { float v[PART]; if (plus) { for (int i = 0; i < PART; i++) v[i] = x[i] + plus[i]; x = v; } *step = round8(x, PART, out); }   /* the four behind stay 0 */
static void far_apart(ears *e) {                            /* once */
    enum { SOME = 32, ALL = 2 * FRAMES - 1 }; float one[SOME]; for (int i = 0; i < SOME; i++) one[i] = 1 / 127.0f;
    for (int k = 0; k < BLOCKS; k++) for (int i = 0; i < ALL; i += SOME) { const int now = ALL - i < SOME ? ALL - i : SOME; times8(e->quick, &e->blocks[k].pos, e->where + i * D, one, now, e->mid, D); for (int j = 0; j < now; j++) for (int h = 0; h < HEADS; h++) pad(e->mid + j * D + h * PART, NULL, e->kept[k].dist[h][i + j], &e->kept[k].dist_s[h][i + j]); }
    e->far = true;
}
static void ask(const part *p, int k) {                      /* what each frame looks for, and what the others find in it */
    ears *const e = p->e; const block *const b = &e->blocks[k]; __typeof__(e->kept[0]) *const c_ = &e->kept[k]; const int m = p->m, from = e->held + p->lo; normal(&b->in_att, p->x, m, p->mid); step8(p->mid, m, D, p->xq, p->step); times4(p->quick, &b->qkv, p->xq, p->step, m, p->big);
    for (int h = 0; h < HEADS; h++) for (int i = 0; i < m; i++) {
        int8_t v[PART]; pad(p->big + i * 3 * D + D + h * PART, NULL, c_->keys[h][from + i], &c_->key_s[h][from + i]); c_->val_s[h][from + i] = round8(p->big + i * 3 * D + 2 * D + h * PART, PART, v); for (int c = 0; c < PART; c++) c_->vals[h][c][from + i] = v[c];
    }
}
static void attend(const part *p, int k, int t) {            /* these frames look at all of them, t in all */
    ears *const e = p->e; const block *const b = &e->blocks[k]; const __typeof__(e->kept[0]) *const c_ = &e->kept[k]; const int m = p->m, from = e->held + p->lo, t16 = (t + 15) & ~15; const float root = 1 / sqrtf(PART);
    int8_t *const quick = p->quick, *const qu = quick, *const qv = quick + PART16, *const much = quick + 2 * PART16; float score[FRAMES]; int32_t near[FRAMES], far_[FRAMES];
    for (int h = 0; h < HEADS; h++) for (int i = 0; i < m; i++) {
        const int at = FRAMES - 1 - from - i; const float *q = p->big + i * 3 * D + h * PART; float su, sv, top = -1e30f; memset(quick, 0, 2 * PART16); pad(q, b->u + h * PART, qu, &su); pad(q, b->v + h * PART, qv, &sv); su *= root; sv *= root;
        const float *kb = c_->key_s[h], *db = c_->dist_s[h] + at; ears_rows48(qu, c_->keys[h][0], t, near); ears_rows48(qv, c_->dist[h][at], t, far_); for (int j = 0; j < t; j++) { const float s = near[j] * su * kb[j] + far_[j] * sv * db[j]; score[j] = s; if (s > top) top = s; }
        float all = 0, most = 0; for (int j = 0; j < t; j++) { const float a = score[j] < top - 16 ? 0 : expo(score[j] - top); all += a; score[j] = a * c_->val_s[h][j]; if (score[j] > most) most = score[j]; }
        float *o = p->mid + i * D + h * PART; if (most <= 0) { memset(o, 0, sizeof(float) * PART); continue; } const float by = 127 / most; memset(much + t, 0, t16 - t); for (int j = 0; j < t; j++) much[j] = (int8_t)(int)(score[j] * by + .5f);
        const float back = most / (127 * all); for (int c = 0; c < PART; c++) o[c] = ears_dot(much, c_->vals[h][c], t16) * back;
    }
    step8(p->mid, m, D, p->xq, p->step); times4(p->quick, &b->merge, p->xq, p->step, m, p->mid); for (int i = 0; i < m * D; i++) p->x[i] += p->mid[i];
    normal(&b->in_conv, p->x, m, p->mid); step8(p->mid, m, D, p->xq, p->step); times4(p->quick, &b->glu, p->xq, p->step, m, p->big); for (int i = 0; i < m; i++) { const float *g = p->big + i * 2 * D; float *o = p->mid + i * D; for (int c = 0; c < D; c++) o[c] = g[c] * sigma(e, g[D + c]); }
}
static void blend(const part *p, int k, int t) {             /* what stands beside each other in time, out of t that are worked out; into big */
    const ears *const e = p->e; const block *const b = &e->blocks[k]; const float (*const side)[D] = (const void *)e->kept[k].side; float *const line = (float *)p->quick;
    for (int c = 0; c < D; c++) {
        for (int i = p->lo - SIDE, n = 0; i < p->lo + p->m + SIDE; i++) line[n++] = i < 0 ? side[SIDE + i][c] : i < t ? e->mid[i * D + c] : 0;
        const float *w = b->tap + c * TAPS; for (int i = 0; i < p->m; i++) { float s = b->tap_bias[c]; for (int j = 0; j < TAPS; j++) s += w[j] * line[i + j]; p->big[i * D + c] = s * sigma(e, s); }
    }
}
static void rest(const part *p, int k) {
    const block *const b = &p->e->blocks[k]; const int m = p->m; step8(p->big, m, D, p->xq, p->step); times4(p->quick, &b->last, p->xq, p->step, m, p->mid); for (int i = 0; i < m * D; i++) p->x[i] += p->mid[i];
    feed(p, &b->in_b, &b->b1, &b->b2); normal(&b->out, p->x, m, p->x); if (k + 1 < BLOCKS) feed(p, &b[1].in_a, &b[1].a1, &b[1].a2);   /* and what the next one begins with */
}
/* One step for all of the frames, by one or by two: each takes the next few as long as there are any */
typedef struct { ears *e; int step, k, t, all, some; int next; } job;
static void work_on(void *arg, int who) {
    job *const j = arg; int lo; while ((lo = __atomic_fetch_add(&j->next, j->some, __ATOMIC_ACQ_REL)) < j->t) {
        const part p = part_of(j->e, lo, j->t - lo < j->some ? j->t - lo : j->some, who); const block *const b = &j->e->blocks[j->k];
        if (j->step == 0) { feed(&p, &b->in_a, &b->a1, &b->a2); ask(&p, j->k); } else if (j->step == 1) ask(&p, j->k); else if (j->step == 2) attend(&p, j->k, j->all); else if (j->step == 3) blend(&p, j->k, j->t); else rest(&p, j->k);
    }
}
static void step(ears *e, int what, int k, int t, int all) { job j = { e, what, k, t, all, e->both && t > 3 ? (t + 3) / 4 : t, 0 }; if (e->both && t > 3) e->both(work_on, &j); else work_on(&j, 0); }
void ears_shared(ears *e, ears_both both, void *fast) { e->both = both; e->quick2 = fast; }

/* ---------- the row of pieces ---------- */
static void lm_steps(ears *e, const int *from, const int *to, const int *piece, int n) {   /* the memory "to" is what "from" becomes with that piece; from -1: at the very start. No more than BEAM at once */
    float step[BEAM], *a = e->mid, *b = a + BEAM * 3 * GRU, *z = b + BEAM * 3 * GRU; for (int i = 0; i < n; i++) { memcpy(e->xq + i * EMB, (const int8_t *)e->emb.w + piece[i] * EMB, EMB); step[i] = e->emb.scale[piece[i]]; } times8(e->quick, &e->gru_in, e->xq, step, n, a, 3 * GRU);
    for (int i = 0; i < n; i++) { if (from[i] < 0) { memset(e->xq + i * GRU, 0, GRU); step[i] = 0; } else step[i] = round8(e->lm_now.hidden[from[i]], GRU, e->xq + i * GRU); } times8(e->quick, &e->gru_back, e->xq, step, n, b, 3 * GRU);
    for (int i = 0; i < n; i++) {
        const float *p = a + i * 3 * GRU, *q = b + i * 3 * GRU; float *h = z + i * GRU; for (int j = 0; j < GRU; j++) { const float r = sigma(e, p[j] + q[j]), k = sigma(e, p[GRU + j] + q[GRU + j]), m = 2 * sigma(e, 2 * (p[2 * GRU + j] + r * q[2 * GRU + j])) - 1; h[j] = (1 - k) * m + (from[i] < 0 ? 0 : k * e->lm_now.hidden[from[i]][j]); }
    }
    for (int i = 0; i < n; i++) { memcpy(e->lm_now.hidden[to[i]], z + i * GRU, sizeof e->lm_now.hidden[0]); step[i] = round8(z + i * GRU, GRU, e->xq + i * GRU); } times8(e->quick, &e->gru_out, e->xq, step, n, a, PIECES + 1);
    for (int i = 0; i < n; i++) { float *s = a + i * (PIECES + 1), top = s[0], all = 0; for (int j = 1; j <= PIECES; j++) if (s[j] > top) top = s[j]; for (int j = 0; j <= PIECES; j++) all += expo(s[j] - top); all = logf(all) + top; for (int j = 0; j <= PIECES; j++) e->lm_now.says[to[i]][j] = s[j] - all; }
}
static float worth(const ears *e, const row *r) { return both(r->blank, r->piece) + e->alpha * r->lm + e->beta * r->many; }
static int node_of(ears *e, int before, int piece) { for (int i = 1; i < e->nodes_n; i++) if (e->nodes[i].before == before && e->nodes[i].piece == piece) return i; e->nodes[e->nodes_n] = (node){ (int16_t)piece, (int16_t)before }; return e->nodes_n++; }
static void search_start(ears *e, search *s) { e->nodes[0] = (node){ -1, -1 }; e->nodes_n = 1; s->n = 1; s->live[0] = (row){ 0, 0, 0, -1e30f, 0, 0 }; if (e->lm) lm_steps(e, &(int){ -1 }, &(int){ 0 }, &(int){ PIECES }, 1); }
static void search_frame(ears *e, search *s, const float *l) {   /* l: how each piece stands, not yet a likelihood */
    int top[TOP], n = 0; for (int i = 0; i < PIECES; i++) { if (n == TOP && l[i] <= l[top[TOP - 1]]) continue; int k = n < TOP ? n++ : TOP - 1; while (k && l[top[k - 1]] < l[i]) { top[k] = top[k - 1]; k--; } top[k] = i; }
    if (l[BLANK] > l[top[0]] + 14) { for (int i = 0; i < s->n; i++) { row *r = &s->live[i]; r->blank = both(r->blank, r->piece); r->piece = -1e30f; } return; }   /* surely nothing here */
    const float most = l[BLANK] > l[top[0]] ? l[BLANK] : l[top[0]]; float all = 0; for (int i = 0; i <= PIECES; i++) all += expo(l[i] - most); all = logf(all) + most;
    typedef struct { row r; int from, piece; } next_row; next_row to[BEAM * (TOP + 1)]; int m = 0;   /* piece -1: a row that lives already */
    for (int i = 0; i < s->n; i++) { const row *r = &s->live[i]; to[m] = (next_row){ *r, i, -1 }; to[m].r.blank = both(r->blank, r->piece) + l[BLANK] - all; to[m++].r.piece = -1e30f; }
    for (int i = 0; i < s->n; i++) {
        const row *r = &s->live[i]; const float whole = both(r->blank, r->piece); const int last = e->nodes[r->node].piece;
        for (int k = 0; k < TOP; k++) {
            const int c = top[k]; const float p = l[c] - all; float add = whole + p; if (c == last) { to[i].r.piece = both(to[i].r.piece, r->piece + p); add = r->blank + p; }
            int q = 0; while (q < s->n && !(e->nodes[s->live[q].node].before == r->node && e->nodes[s->live[q].node].piece == c)) q++; if (q < s->n) { to[q].r.piece = both(to[q].r.piece, add); continue; }
            to[m++] = (next_row){ { r->node, r->many + 1, -1e30f, add, r->lm + (e->lm ? e->lm_now.says[r->state][c] : 0), r->state }, i, c };
        }
    }
    row keep[BEAM]; int kept = 0, from[BEAM], piece[BEAM], state[BEAM], who[BEAM], new = 0; float val[BEAM * (TOP + 1)]; for (int i = 0; i < m; i++) val[i] = worth(e, &to[i].r); int pick[BEAM];
    while (kept < BEAM && kept < m) { int b = 0; for (int i = 1; i < m; i++) if (val[i] > val[b]) b = i; if (val[b] < -1e29f) break; val[b] = -2e30f; pick[kept++] = b; }
    bool used[2 * BEAM] = { false }; for (int i = 0; i < s->n; i++) used[s->live[i].state] = true;   /* what the new ones grow from has to stay until they have */
    for (int i = 0; i < kept; i++) { const next_row *t = &to[pick[i]]; keep[i] = t->r; if (t->piece < 0) continue; keep[i].node = node_of(e, t->r.node, t->piece); int f = 0; while (used[f]) f++; used[f] = true; from[new] = t->r.state; piece[new] = t->piece; state[new] = f; who[new++] = i; }
    if (e->lm && new) lm_steps(e, from, state, piece, new); for (int i = 0; i < new; i++) keep[who[i]].state = state[i]; memcpy(s->live, keep, sizeof keep); s->n = kept;
}
static int search_text(const ears *e, const search *s, char *text, size_t cap) {
    int best = 0; for (int i = 1; i < s->n; i++) if (worth(e, &s->live[i]) > worth(e, &s->live[best])) best = i; static int16_t all[FRAMES]; int n = 0; for (int k = s->live[best].node; k > 0 && n < FRAMES; k = e->nodes[k].before) all[n++] = e->nodes[k].piece;
    size_t at = 0; while (n--) { const uint8_t *w = e->words[all[n]]; for (int i = 1; i <= w[0]; i++) if ((at || w[i] != ' ') && at + 1 < cap) text[at++] = (char)w[i]; } text[at] = 0; return (int)at;
}

void ears_only(ears *e, const word_list *l, void *room) { e->only = l; e->only_room = room; }
int ears_did(const ears *e) { return e->did; }
int ears_hear(ears *e, const int16_t *pcm, int n, char *text, size_t cap, bool (*go)(float, void *), void *arg) {
    if (cap) text[0] = 0; if (n < 2 * HOP || !cap) return 0; if (n / HOP + 1 > ROWS0) return -1; if (!e->far) far_apart(e);
    const int from = e->held, all = listen(e, pcm, n), t = all - from, stay = t > AHEAD ? t - AHEAD : 0; e->did = t; if (t <= 0) return -1;
#ifdef EARS_LOOK
    EARS_LOOK("mid", e->rows, ((n / HOP) / 2 + 2) / 2 , D); EARS_LOOK("in", e->x, t, D);
#endif
    for (int i = 0; i < BLOCKS; i++) {                       /* stopped here, nothing of the piece is worth anything: ears_new */
        if (go && !go((1.5f + i) / (BLOCKS + 2), arg)) return -1; step(e, i ? 1 : 0, i, t, all); __typeof__(e->kept[0]) *const c = &e->kept[i]; for (int h = 0; h < HEADS; h++) for (int k = 0; k < PART; k++) memset(c->vals[h][k] + all, 0, ((all + 15) & ~15) - all);
        step(e, 2, i, t, all); if (!from) memset(c->side, 0, sizeof c->side); step(e, 3, i, t, all);
        if (stay >= SIDE) memcpy(c->side, e->mid + (stay - SIDE) * D, sizeof c->side); else { memmove(c->side, c->side[stay], sizeof c->side[0] * (SIDE - stay)); memcpy(c->side[SIDE - stay], e->mid, sizeof c->side[0] * stay); }
        step(e, 4, i, t, all);
#ifdef EARS_LOOK
        EARS_LOOK("block", e->x, t, D);
#endif
    }
    search s; if (!from) { if (e->only) words_start(e->only_room); else search_start(e, &s); } else if (e->only) words_back(e->only_room); else { s = e->held_rows; e->nodes_n = e->held_nodes; e->lm_now = e->lm_held; }
    enum { SOME = QUICK / D }; if (!stay && !from) { if (e->only) words_keep(e->only_room); else { e->held_rows = s; e->held_nodes = e->nodes_n; e->lm_held = e->lm_now; } }
    for (int i = 0; i < t; i += SOME) {
        const int now = t - i < SOME ? t - i : SOME; step8(e->x + i * D, now, D, e->xq, e->step); times8(e->quick, &e->head, e->xq, e->step, now, e->big, PIECES + 1);
#ifdef EARS_LOOK
        EARS_LOOK("head", e->big, now, PIECES + 1);
#endif
        for (int j = 0; j < now; j++) {
            const float *const x = e->big + j * (PIECES + 1); if (e->only) words_frame(e->only_room, e->only, x, PIECES, e->words); else search_frame(e, &s, x);
            if (i + j + 1 == stay) { if (e->only) words_keep(e->only_room); else { e->held_rows = s; e->held_nodes = e->nodes_n; e->lm_held = e->lm_now; } }
        }
    }
    e->held = from + stay; return e->only ? words_end(e->only_room, e->only, text, cap) : search_text(e, &s, text, cap);
}
/* Of the rows as they stood behind the frames that stay, the best is taken as it is: its whole words are done with, the last one goes on */
static int search_done(ears *e, char *text, size_t cap) {
    search *const s = &e->held_rows; int best = 0; for (int i = 1; i < s->n; i++) if (worth(e, &s->live[i]) > worth(e, &s->live[best])) best = i;
    static int16_t all[NODES]; int n = 0; for (int k = s->live[best].node; k > 0 && n < NODES; k = e->nodes[k].before) all[n++] = e->nodes[k].piece; int last = n; for (int i = 0; i < n; i++) if (e->words[all[i]][0] && e->words[all[i]][1] == ' ') { last = i + 1; break; }
    size_t at = 0; for (int i = n - 1; i >= last; i--) { const uint8_t *w = e->words[all[i]]; for (int k = 1; k <= w[0]; k++) if ((at || w[k] != ' ') && at + 1 < cap) text[at++] = (char)w[k]; } text[at] = 0;
    e->nodes[0] = (node){ -1, -1 }; e->held_nodes = 1; int node_ = 0; for (int i = last - 1; i >= 0; i--) { e->nodes[e->held_nodes] = (node){ all[i], (int16_t)node_ }; node_ = e->held_nodes++; }
    row r = s->live[best]; r.node = node_; s->live[0] = r; s->n = 1; return (int)at;
}
int ears_slide(ears *e, char *text, size_t cap) {
    if (cap) text[0] = 0; if (!cap || e->held < SLIDE || e->so_far.rows < 2 * SLIDE) return 0; const int left = e->held - SLIDE;
    for (int k = 0; k < BLOCKS; k++) for (int h = 0; h < HEADS; h++) {
        __typeof__(e->kept[0]) *const c = &e->kept[k]; memmove(c->keys[h][0], c->keys[h][SLIDE], left * PART16); memmove(c->key_s[h], c->key_s[h] + SLIDE, sizeof(float) * left); memmove(c->val_s[h], c->val_s[h] + SLIDE, sizeof(float) * left); for (int i = 0; i < PART; i++) memmove(c->vals[h][i], c->vals[h][i] + SLIDE, left);
    }
    memmove(e->rows, e->rows + 2 * SLIDE * D, sizeof(float) * D * (e->so_far.rows - 2 * SLIDE)); e->so_far.rows -= 2 * SLIDE; e->so_far.have1 -= 4 * SLIDE; e->so_far.have0 -= 8 * SLIDE; e->held = left;   /* in threes, so that the rows that are kept in turn stay in their places */
    if (e->only) words_done(e->only_room, e->only, text, cap); else search_done(e, text, cap); return SLIDE * 8 * HOP;
}
