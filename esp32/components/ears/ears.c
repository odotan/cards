/* ears.c: see ears.h. The steps in their order: the sound as 80 bands every 10 ms, two convolutions that leave a frame for every 80 ms, sixteen Conformer blocks, a likelihood for each of 1,024 pieces of words, and the search for the most likely row of them.
   The weights have 4 or 8 bits, and what they meet is rounded to 8 bits with a step for each frame; all else is float. A matrix goes through the quick memory once for all of the frames, some rows at a time: getting it from the flash is what takes the longest (README.md) */
#include "ears.h"
#include <math.h>
#include <string.h>
#include "ears_math.h"
#include "ears_words.h"
#include "ears_like.h"

enum { D = 176, HEADS = 4, PART = D / HEADS, PART16 = 48, INNER = 704, TAPS = 31, BLOCKS = 16, C = 64, PIECES = 1024, BLANK = PIECES, BANDS = 80, HOP = 160, WIN = 400, FFT = 512,
    ROWS0 = EARS_MOST / HOP + 1, ROWS2 = (ROWS0 / 2 + 1) / 2 + 1, FRAMES = (ROWS2 + 1) / 2, FRAMES16 = (FRAMES + 15) & ~15,   /* the most of each: every 10, 40 and 80 ms */
    EMB = 192, GRU = 384, SAID = 24, BEAM = 4, TOP = 6, NODES = 1 + BEAM * FRAMES, QUICK = 11264, SIDE = TAPS / 2,
    AHEAD = 6, SLIDE = 36 };   /* AHEAD: a frame is worked out anew until so many have come behind it, then it stays; SLIDE, in threes: so many go at once when there is no more room */   /* QUICK: 16 rows of the widest matrix, or 64 of the others */
#define SIGMA_AT 12
#define SIGMA_BY 64
#define SIGMA_N (2 * SIGMA_AT * SIGMA_BY + 2)

typedef struct { const void *w; const float *scale, *bias; int n, k; } mat;   /* n rows of k */
typedef struct { const float *gain, *bias; } norm;
_Static_assert(2 * 3 * BEAM * GRU + BEAM * GRU <= FRAMES * D, "the language model works in mid");
typedef struct { norm in_a, in_att, in_conv, in_b, out; mat a1, a2, qkv, merge, pos, glu, last, b1, b2; const float *u, *v, *tap, *tap_bias; } block;
typedef struct { int16_t piece; int16_t before; } node;      /* a row of pieces, as its last one and the row before that */
typedef struct { int node, many; float blank, piece, lm; int state, from, last; } row;   /* log likelihoods: that end with a blank, or with their last piece; lm: what the language model says to all of its pieces; state: which of what the language model said is its, -1: it hasn't been asked yet, about the row at from with the piece last */
typedef struct { float a, b; } two;
typedef struct { row live[BEAM]; int n; } search;
typedef struct { int rows, have0, have1; float bands[3][BANDS], ahead[BANDS], c1[3][BANDS / 2][C], top[3][BANDS / 2]; } sound;   /* how far the sound has been gone through, and the last rows on the way */

/* A piece of work in parts, that whoever is free takes one after another */
typedef struct job { void (*part)(const struct job *, int i, int8_t *quick); struct ears *e; const mat *m; const int8_t *x; float *to; int k, t, all, wide, parts; } job;   /* m, x, to: a matrix, what meets it, and where it goes */
struct ears {
    const float *window, *w1, *b1, *mean, *std; mat conv2, front, pair, head, emb, gru_in, gru_back, gru_out; block blocks[BLOCKS]; const uint8_t *words[PIECES]; const word_list *only; void *only_room; float alpha, beta; bool lm;
    uint16_t band_from[BANDS], band_n[BANDS]; float band[2 * FFT]; float sigma[SIGMA_N]; two turn[FFT / 2]; uint16_t swap[FFT];
    float step[ROWS2]; sound so_far, end; float rows[ROWS2 * D];
    int8_t conv2_w[C * 576] __attribute__((aligned(16)));
    int8_t where[(2 * FRAMES - 1) * D] __attribute__((aligned(16)));   /* the waves that say how far apart two frames are */
    float x[FRAMES * D]; float big[FRAMES * INNER] __attribute__((aligned(16))); float mid[FRAMES * D];
    int8_t xq[FRAMES * INNER] __attribute__((aligned(16)));
    /* what each block keeps of the frames that stay: what the later ones look at, and those beside the first that is worked out anew. dist: how far apart two frames are, as each block sees it, the same for every speech */
    struct { int8_t keys[HEADS][FRAMES][PART16], dist[HEADS][2 * FRAMES][PART16], vals[HEADS][PART][FRAMES16] __attribute__((aligned(16))); float key_s[HEADS][FRAMES], val_s[HEADS][FRAMES], dist_s[HEADS][2 * FRAMES], side[SIDE][D]; } kept[BLOCKS] __attribute__((aligned(16)));
    int held, did, over; bool far;                                 /* so many frames stay; so many were worked out the last time; dist is there; over: from this frame on nothing is said yet of what went before, -1: there is none */
    node nodes[NODES]; int nodes_n; struct { uint64_t row; uint32_t used; float hidden[GRU], says[PIECES + 1]; } said[SAID]; uint32_t uses; search held_rows; int held_nodes, tail, tail_n; struct { bool on, from; int last; uint64_t row; float hidden[GRU]; } past;   /* past: where the language model stood at the end of the piece before, so that the next one goes on from its words; said: what the language model said to the rows of pieces it was asked about last, so that nothing is asked twice; held: as the search stood behind the frames that stay; tail: which of the frames in big came behind them, for ears_settle */
    like_frame heard[FRAMES]; int base; struct { const uint8_t *list; void *room; ears_word f; void *arg; } like;   /* heard: what stood in each frame, for the words that sound alike; base: the frame that the rows of pieces begin at */
    float high[INNER / 64][FRAMES];                          /* how high each part of what went through swish gets */
    float patch_row[BANDS / 4][C], line[C * BANDS / 4], gain; int8_t *quick; float *fft;                               /* both the same quick memory, never at once */
    const uint8_t *files[2][2]; int8_t *quick2; bool shared; int helped, parts;          /* the quick memory of somebody who helps; so many parts he did, of so many */
};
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
/* ---------- the work, by one or by two ---------- */
/* turn: which job it is, and the next part of it that nobody has taken; SHUT while the job is being changed. It lies in the chip's own memory, where two cores can take turns quickly */
#define SHUT 0x8000u
static struct { job j; uint32_t turn; int done; } team;
static bool take_part(uint32_t *turn, int parts) {
    return (*turn & 0xffff) < (uint32_t)parts && __atomic_compare_exchange_n(&team.turn, turn, *turn + 1, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
}
static void share(ears *e, job j) {
    j.e = e; e->parts += j.parts; if (!e->shared || j.parts < 2) { for (int i = 0; i < j.parts; i++) j.part(&j, i, e->quick); return; }
    const uint32_t mine = (team.turn & 0xffff0000u) + 0x10000u; __atomic_store_n(&team.turn, mine | SHUT, __ATOMIC_SEQ_CST); __atomic_thread_fence(__ATOMIC_SEQ_CST); team.j = j; team.done = 0; __atomic_store_n(&team.turn, mine, __ATOMIC_SEQ_CST);
    int own = 0; for (uint32_t turn = mine; (turn & 0xffff) < (uint32_t)j.parts;) if (take_part(&turn, j.parts)) { j.part(&j, (int)(turn & 0xffff), e->quick); own++; turn = __atomic_load_n(&team.turn, __ATOMIC_ACQUIRE); }
    while (__atomic_load_n(&team.done, __ATOMIC_ACQUIRE) < j.parts - own) { } e->helped += j.parts - own;
}
bool ears_help(ears *e) {
    uint32_t turn = __atomic_load_n(&team.turn, __ATOMIC_ACQUIRE); if (turn & SHUT) return false; const job j = team.j; if (!take_part(&turn, j.parts)) return false;
    j.part(&j, (int)(turn & 0xffff), e->quick2); __atomic_fetch_add(&team.done, 1, __ATOMIC_ACQ_REL); return true;
}
void ears_shared(ears *e, void *fast) { team.turn |= SHUT; e->quick2 = fast; e->shared = fast != NULL; }
/* to = a weights matrix times each of t frames that round8 has rounded, with their steps in step */
#ifndef EARS_READS
#define EARS_READS(p, n)
#endif
/* 4 bits. A matrix as wide as INNER is taken in halves, so that twice as many rows find room and what it meets is fetched half as often: the sums wait where the answer goes. curved: the answer goes through swish at once, and how high it gets is noted, for even() */
#define WIDE4 (INNER / 2)
typedef int32_t __attribute__((may_alias)) waits;
static int rows4(const mat *m) { const int k = m->k > WIDE4 ? WIDE4 : m->k; return QUICK / (16 * k); }
static void part4(const job *j, int i, int8_t *quick) {
    ears *const e = j->e; const mat *const m = j->m; const int some = rows4(m), g = i * some, now = m->n / 16 - g < some ? m->n / 16 - g : some; const uint8_t *const w = (const uint8_t *)m->w + g * m->k * 8; EARS_READS(w, now * m->k * 8);
    if (m->k > WIDE4) {
        for (int c = 0; c < m->k; c += WIDE4) {
            for (int r = 0; r < now; r++) ears_unpack(w + (r * m->k + c) * 8, WIDE4 / 2, quick + r * 16 * WIDE4);
            for (int f = 0; f < j->t; f++) for (int r = 0; r < now; r++) {
                const int at = 16 * (g + r); float *const y = j->to + f * m->n + at; waits *const s = (waits *)y; int32_t sum[16]; ears_sum16(quick + r * 16 * WIDE4, j->x + f * m->k + c, WIDE4, sum);
                if (!c) for (int n = 0; n < 16; n++) s[n] = sum[n]; else { const float step = e->step[f]; for (int n = 0; n < 16; n++) { const int32_t all = s[n] + sum[n]; y[n] = m->bias[at + n] + all * step * m->scale[at + n]; } }
            }
        }
        return;
    }
    ears_unpack(w, now * m->k / 2, quick);
    for (int f = 0; f < j->t; f++) {
        float *const y = j->to + f * m->n + 16 * g; for (int r = 0; r < now; r++) { const int at = 16 * (g + r); ears_line16(quick + r * 16 * m->k, j->x + f * m->k, m->k, m->scale + at, m->bias + at, e->step[f], y + 16 * r); }
        if (j->wide) { swish(e, y, 16 * now); e->high[i][f] = ears_top(y, 16 * now); }
    }
}
static void times4(ears *e, const mat *m, int t, float *to, bool curved) { const int some = rows4(m); share(e, (job){ .part = part4, .m = m, .x = e->xq, .t = t, .to = to, .wide = curved, .parts = (m->n / 16 + some - 1) / some }); }
enum { ROWS8 = 96 };
static void part8(const job *j, int i, int8_t *quick) {      /* wide: from one frame of to to the next */
    const ears *const e = j->e; const mat *const m = j->m; const int n0 = i * ROWS8, n1 = n0 + ROWS8 < m->n ? n0 + ROWS8 : m->n, t = j->t; memcpy(quick, j->x + j->k * m->k, t * m->k); const int8_t *w = (const int8_t *)m->w + n0 * m->k; EARS_READS(w, (n1 - n0) * m->k);
    for (int n = n0; n < n1; n++, w += m->k) { const float sc = m->scale[n], b = m->bias[n]; for (int f = 0; f < t; f++) j->to[(j->k + f) * j->wide + n] = b + ears_dot(w, quick + f * m->k, m->k) * (sc * e->step[j->k + f]); }
}
static void times8(ears *e, const mat *m, const int8_t *x, int t, float *to, int wide) {
    const int some = QUICK / m->k; for (int f = 0; f < t; f += some) share(e, (job){ .part = part8, .m = m, .x = x, .k = f, .t = t - f < some ? t - f : some, .to = to, .wide = wide, .parts = (m->n + ROWS8 - 1) / ROWS8 });
}
static void step8(const float *x, int t, int k, int8_t *xq, float *step) { for (int i = 0; i < t; i++) step[i] = round8(x + i * k, k, xq + i * k); }

/* ---------- the files ---------- */
typedef struct { const uint8_t *p; size_t at, n; bool bad; } reads;
static const void *next(reads *r, size_t n) { r->at = (r->at + 15) & ~(size_t)15; if (r->at + n > r->n) { r->bad = true; return NULL; } const void *p = r->p + r->at; r->at += n; return p; }
static mat matrix(reads *r, int n, int k, int bits) { mat m = { .n = n, .k = k }; m.w = next(r, (size_t)n * k * bits / 8); m.scale = next(r, 4 * n); m.bias = next(r, 4 * n); return m; }
static norm norm_of(reads *r) { norm q; q.gain = next(r, 4 * D); q.bias = next(r, 4 * D); return q; }

ears *ears_open(const uint8_t *model, size_t model_n, const uint8_t *lm, size_t lm_n, void *room, void *fast) {
    static const uint32_t want[15] = { 1, D, HEADS, INNER, TAPS, BLOCKS, C, PIECES, 4, 0, 3, 8, 64, 2, 0 };
    ears *e = room; if (!e || !fast || model_n < 64 || memcmp(model, "TNM1", 4) || memcmp(model + 4, want, sizeof want)) return NULL; memset(e, 0, sizeof *e); e->quick = fast; e->fft = fast; e->files[0][0] = model; e->files[0][1] = model + model_n; e->files[1][0] = lm; e->files[1][1] = lm + (lm ? lm_n : 0);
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

/* As much of the weights as fits goes to a memory that is quicker than the flash: first what is read most often */
static void nearer(const ears *e, const void **p, size_t n, char **to, size_t *left) {
    const uint8_t *const at = *p; const size_t all = (n + 15) & ~(size_t)15; if (all > *left || !((at >= e->files[0][0] && at < e->files[0][1]) || (at >= e->files[1][0] && at < e->files[1][1]))) return;   /* no room, or it isn't in the files any more */
    *p = memcpy(*to, *p, n); *to += all; *left -= all; }
static void nearer_mat(const ears *e, mat *m, int bits, char **to, size_t *left) { nearer(e, &m->w, (size_t)m->n * m->k * bits / 8, to, left); nearer(e, (const void **)&m->scale, 4 * m->n, to, left); nearer(e, (const void **)&m->bias, 4 * m->n, to, left); }
size_t ears_near(ears *e, void *room, size_t n) {
    char *to = room; size_t left = n & ~(size_t)15; if (!room) return 0; mat *const often[] = { &e->gru_back, &e->gru_out, &e->gru_in, &e->front, &e->pair, &e->head };
    for (int i = e->lm ? 0 : 3; i < 6; i++) nearer_mat(e, often[i], 8, &to, &left);
    for (int k = 0; k < BLOCKS; k++) { block *const b = &e->blocks[k]; nearer(e, (const void **)&b->tap, 4 * D * TAPS, &to, &left); mat *const all[] = { &b->a1, &b->a2, &b->qkv, &b->merge, &b->glu, &b->last, &b->b1, &b->b2 }; for (int i = 0; i < 8; i++) nearer_mat(e, all[i], 4, &to, &left); }
    return n - left;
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
        float step[BANDS / 4];                               /* the whole row in the quick memory, so that the weights go through the cache once for it */
        for (int at = 0; at < BANDS / 4; at++) {
            const float *in[9]; float top = 0; for (int i = 0; i < 9; i++) { const int k = 2 * t - 1 + i / 3, q = 2 * at - 1 + i % 3; in[i] = k < 0 || k >= t1 || q < 0 || q >= BANDS / 2 ? NULL : s->c1[k % 3][q]; if (in[i] && s->top[k % 3][q] > top) top = s->top[k % 3][q]; }
            int8_t *p = patch + 576 * at; const float by = top > 1e-30f ? 127 / top : 0; step[at] = top / 127; for (int i = 0; i < 9; i++) if (in[i]) for (int c = 0; c < C; c++) p[9 * c + i] = (int8_t)(int)(in[i][c] * by + .5f); else for (int c = 0; c < C; c++) p[9 * c + i] = 0;
        }
        for (int c = 0; c < C; c++) for (int at = 0; at < BANDS / 4; at++) { const float y = e->conv2.bias[c] + ears_dot(e->conv2_w + 576 * c, patch + 576 * at, 576) * (e->conv2.scale[c] * step[at]); row2[at][c] = y > 0 ? y : 0; }
        for (int c = 0; c < C; c++) for (int f = 0; f < BANDS / 4; f++) line[BANDS / 4 * c + f] = row2[f][c]; e->step[t - from] = round8(line, wide, flat + (t - from) * wide);
    }
    float *y = e->rows + from * D; times8(e, &e->front, flat, to2 - from, y, D); const float root = sqrtf(D); for (int i = 0; i < (to2 - from) * D; i++) y[i] *= root; s->rows = to2;
}
/* A frame for every 80 ms: into x from the first on that does not stay; answers how many there are in all. What no later sound can change is kept for the next time */
static int listen(ears *e, const int16_t *pcm, int n) {
    const int t2 = ((n / HOP) / 2) / 2 + 1, sure = n < WIN ? 0 : (n - WIN / 2) / HOP; rows_to(e, &e->so_far, pcm, n, (sure + 1) / 4); e->end = e->so_far; rows_to(e, &e->end, pcm, n, t2);
    if (t2 & 1) memset(e->rows + t2 * D, 0, sizeof(float) * D); const int frames = (t2 + 1) / 2, from = e->held; step8(e->rows + 2 * from * D, frames - from, 2 * D, e->xq, e->step); times8(e, &e->pair, e->xq, frames - from, e->x, D); return frames;
}
void ears_gain(ears *e, float gain) { e->gain = gain / 32768; }
void ears_new(ears *e, float gain) { memset(&e->so_far, 0, sizeof e->so_far); e->held = e->base = 0; e->over = -1; ears_gain(e, gain); }

/* ---------- a Conformer block, in steps: a step needs all of the one before. A step is a few frames at a time, or a matrix for all of them ---------- */
#define FEW 3
#define THESE ears *const e = j->e; const block *const b = &e->blocks[j->k]; const int lo = i * FEW, m = j->t - lo < FEW ? j->t - lo : FEW; float *const x = e->x + lo * D, *const mid = e->mid + lo * D; (void)quick; (void)b
static void frames(ears *e, void (*part)(const job *, int, int8_t *), int k, int t, int all) { share(e, (job){ .part = part, .k = k, .t = t, .all = all, .parts = (t + FEW - 1) / FEW }); }
static void ready(ears *e, const float *from, int lo, int m, int wide) { step8(from + lo * wide, m, wide, e->xq + lo * wide, e->step + lo); }
static void begin(ears *e, const norm *q, int lo, int m) { normal(q, e->x + lo * D, m, e->mid + lo * D); ready(e, e->mid, lo, m, D); }
static void pad(const float *x, const float *plus, int8_t *out, float *step) { float v[PART]; if (plus) { for (int i = 0; i < PART; i++) v[i] = x[i] + plus[i]; x = v; } *step = round8(x, PART, out); }   /* the four behind stay 0 */
void ears_ready(ears *e) {                                   /* how far apart two frames are, for each block */
    enum { SOME = 32, ALL = 2 * FRAMES - 1 }; if (e->far) return;
    for (int k = 0; k < BLOCKS; k++) for (int i = 0; i < ALL; i += SOME) { const int now = ALL - i < SOME ? ALL - i : SOME; for (int j = 0; j < now; j++) e->step[j] = 1 / 127.0f; times8(e, &e->blocks[k].pos, e->where + i * D, now, e->mid, D); for (int j = 0; j < now; j++) for (int h = 0; h < HEADS; h++) pad(e->mid + j * D + h * PART, NULL, e->kept[k].dist[h][i + j], &e->kept[k].dist_s[h][i + j]); }
    e->far = true;
}
static void p_first(const job *j, int i, int8_t *quick) { THESE; begin(e, &b->in_a, lo, m); (void)x; (void)mid; }
static void p_even(const job *j, int i, int8_t *quick) {     /* step8 of what went through swish */
    THESE; (void)x; (void)mid; for (int f = lo; f < lo + m; f++) { float top = 0; for (int p = 0; p < INNER / 64; p++) if (e->high[p][f] > top) top = e->high[p][f]; int8_t *const to = e->xq + f * INNER; if (top < 1e-30f) memset(to, 0, INNER); else ears_round(e->big + f * INNER, INNER, 127 / top, to); e->step[f] = top < 1e-30f ? 0 : top / 127; }
}
static void p_look(const job *j, int i, int8_t *quick) { THESE; for (int c = 0; c < m * D; c++) x[c] += .5f * mid[c]; begin(e, &b->in_att, lo, m); }
static void p_ask(const job *j, int i, int8_t *quick) {      /* what each frame looks for, and what the others find in it */
    THESE; (void)x; (void)mid; __typeof__(e->kept[0]) *const c_ = &e->kept[j->k]; const int from = e->held + lo; const float *const big = e->big + lo * 3 * D;
    for (int h = 0; h < HEADS; h++) for (int f = 0; f < m; f++) {
        int8_t v[PART]; pad(big + f * 3 * D + D + h * PART, NULL, c_->keys[h][from + f], &c_->key_s[h][from + f]); c_->val_s[h][from + f] = round8(big + f * 3 * D + 2 * D + h * PART, PART, v); for (int c = 0; c < PART; c++) c_->vals[h][c][from + f] = v[c];
    }
}
/* One head for some frames: what a head looks at stays in the chip's cache from one frame to the next, and whoever is free goes on with the same head */
#define SOME_LOOK 8
static void p_attend(const job *j, int i, int8_t *quick) {   /* these frames look at all of them */
    ears *const e = j->e; const block *const b = &e->blocks[j->k]; const int per = (j->t + SOME_LOOK - 1) / SOME_LOOK, h = i / per, lo = i % per * SOME_LOOK, m = j->t - lo < SOME_LOOK ? j->t - lo : SOME_LOOK; float *const mid = e->mid + lo * D;
    const __typeof__(e->kept[0]) *const c_ = &e->kept[j->k]; const int t = j->all, from = e->held + lo, t16 = (t + 15) & ~15; const float root = 1 / sqrtf(PART), *const big = e->big + lo * 3 * D;
    int8_t *const qu = quick, *const qv = quick + PART16, *const much = quick + 2 * PART16; float score[FRAMES]; int32_t near[FRAMES], far_[FRAMES];
    for (int f = 0; f < m; f++) {
        const int at = FRAMES - 1 - from - f; const float *q = big + f * 3 * D + h * PART; float su, sv, top = -1e30f; memset(quick, 0, 2 * PART16); pad(q, b->u + h * PART, qu, &su); pad(q, b->v + h * PART, qv, &sv); su *= root; sv *= root;
        const float *kb = c_->key_s[h], *db = c_->dist_s[h] + at; ears_rows48(qu, c_->keys[h][0], t, near); ears_rows48(qv, c_->dist[h][at], t, far_); for (int n = 0; n < t; n++) { const float s = near[n] * su * kb[n] + far_[n] * sv * db[n]; score[n] = s; if (s > top) top = s; }
        float all = 0, most = 0; for (int n = 0; n < t; n++) { const float a = score[n] < top - 16 ? 0 : expo(score[n] - top); all += a; score[n] = a * c_->val_s[h][n]; if (score[n] > most) most = score[n]; }
        float *o = mid + f * D + h * PART; if (most <= 0) { memset(o, 0, sizeof(float) * PART); continue; } const float by = 127 / most; memset(much + t, 0, t16 - t); for (int n = 0; n < t; n++) much[n] = (int8_t)(int)(score[n] * by + .5f);
        const float back = most / (127 * all); for (int c = 0; c < PART; c++) o[c] = ears_dot(much, c_->vals[h][c], t16) * back;
    }
}
static void p_attended(const job *j, int i, int8_t *quick) { THESE; (void)x; (void)mid; ready(e, e->mid, lo, m, D); }
static void p_beside(const job *j, int i, int8_t *quick) { THESE; for (int c = 0; c < m * D; c++) x[c] += mid[c]; begin(e, &b->in_conv, lo, m); }
static void p_gate(const job *j, int i, int8_t *quick) { THESE; (void)x; for (int f = 0; f < m; f++) { const float *g = e->big + (lo + f) * 2 * D; float *o = mid + f * D; for (int c = 0; c < D; c++) o[c] = g[c] * sigma(e, g[D + c]); } }
/* Sixteen places of every frame at a time: the taps go through the cache once for all frames, and so does what they meet */
enum { BLEND = 16 };
_Static_assert((FRAMES + 2 * SIDE) * sizeof(float) <= QUICK, "one place over all frames fits the quick memory");
_Static_assert(576 * (BANDS / 4) <= EARS_FAST, "a row of the second convolution fits the quick memory");
static void p_blend(const job *j, int i, int8_t *quick) {    /* what stands beside each other in time; into big */
    ears *const e = j->e; const block *const b = &e->blocks[j->k]; const int t = j->t; const float (*const side)[D] = (const void *)e->kept[j->k].side; float *const line = (float *)quick;
    for (int c = i * BLEND; c < (i + 1) * BLEND && c < D; c++) {
        int n = 0; for (int f = -SIDE; f < t + SIDE; f++) line[n++] = f < 0 ? side[SIDE + f][c] : f < t ? e->mid[f * D + c] : 0;
        const float *w = b->tap + c * TAPS; const float bias = b->tap_bias[c]; for (int f = 0; f < t; f++) { float s = bias; for (int n_ = 0; n_ < TAPS; n_++) s += w[n_] * line[f + n_]; e->big[f * D + c] = s * sigma(e, s); }
    }
}
static void p_blended(const job *j, int i, int8_t *quick) { THESE; (void)x; (void)mid; (void)b; ready(e, e->big, lo, m, D); }
static void p_second(const job *j, int i, int8_t *quick) { THESE; for (int c = 0; c < m * D; c++) x[c] += mid[c]; begin(e, &b->in_b, lo, m); }
static void p_last(const job *j, int i, int8_t *quick) { THESE; for (int c = 0; c < m * D; c++) x[c] += .5f * mid[c]; normal(&b->out, x, m, x); if (j->k + 1 < BLOCKS) begin(e, &b[1].in_a, lo, m); }   /* and what the next one begins with */
static void whole_block(ears *e, int k, int t, int all, int stay) {   /* t frames are worked out, the last ones of all; stay of them for good */
    const block *const b = &e->blocks[k]; __typeof__(e->kept[0]) *const c = &e->kept[k]; if (!k) frames(e, p_first, k, t, all);
    times4(e, &b->a1, t, e->big, true); frames(e, p_even, k, t, all); times4(e, &b->a2, t, e->mid, false); frames(e, p_look, k, t, all);
    times4(e, &b->qkv, t, e->big, false); frames(e, p_ask, k, t, all); for (int h = 0; h < HEADS; h++) for (int n = 0; n < PART; n++) memset(c->vals[h][n] + all, 0, ((all + 15) & ~15) - all);
    share(e, (job){ .part = p_attend, .k = k, .t = t, .all = all, .parts = HEADS * ((t + SOME_LOOK - 1) / SOME_LOOK) }); frames(e, p_attended, k, t, all); times4(e, &b->merge, t, e->mid, false); frames(e, p_beside, k, t, all); times4(e, &b->glu, t, e->big, false); frames(e, p_gate, k, t, all);
    if (!e->held) memset(c->side, 0, sizeof c->side); share(e, (job){ .part = p_blend, .k = k, .t = t, .all = all, .parts = (D + BLEND - 1) / BLEND }); frames(e, p_blended, k, t, all);
    if (stay >= SIDE) memcpy(c->side, e->mid + (stay - SIDE) * D, sizeof c->side); else { memmove(c->side, c->side[stay], sizeof c->side[0] * (SIDE - stay)); memcpy(c->side[SIDE - stay], e->mid, sizeof c->side[0] * stay); }
    times4(e, &b->last, t, e->mid, false); frames(e, p_second, k, t, all); times4(e, &b->b1, t, e->big, true); frames(e, p_even, k, t, all); times4(e, &b->b2, t, e->mid, false); frames(e, p_last, k, t, all);
}

/* ---------- the row of pieces ---------- */
/* What the language model says behind these rows, no more than BEAM. Only what it wasn't asked lately is worked out */
static void stays(ears *e, const row *r) { const int i = r->state >= 0 ? r->state : r->from; if (i >= 0) e->said[i].used = e->uses; }
static void lm_steps(ears *e, search *s, const int *which, int n) {
    int ask[BEAM], to[BEAM], many = 0; const uint32_t now = ++e->uses; for (int i = 0; i < s->n; i++) stays(e, &s->live[i]); for (int i = 0; i < e->held_rows.n; i++) stays(e, &e->held_rows.live[i]);
    int from[BEAM], piece[BEAM]; for (int i = 0; i < n; i++) { from[i] = s->live[which[i]].from; piece[i] = s->live[which[i]].last; }
    for (int i = 0; i < n; i++) {
        uint64_t row = ((from[i] < 0 ? 0 : e->said[from[i]].row) ^ (uint64_t)(piece[i] + 1)) * 0x9E3779B97F4A7C15u; row ^= row >> 29; row *= 0xBF58476D1CE4E5B9u; row ^= row >> 32;
        to[i] = 0; while (to[i] < SAID && e->said[to[i]].row != row) to[i]++; if (to[i] < SAID) { e->said[to[i]].used = now; continue; }
        int old = 0; for (int q = 1; q < SAID; q++) if (e->said[q].used < e->said[old].used) old = q; e->said[old].row = row; e->said[old].used = now; to[i] = old; ask[many++] = i;
    }
    for (int i = 0; i < n; i++) s->live[which[i]].state = to[i]; if (!many) return; float *a = e->mid, *b = a + BEAM * 3 * GRU, *z = b + BEAM * 3 * GRU, *const step = e->step;
    for (int i = 0; i < many; i++) { const int p = piece[ask[i]]; memcpy(e->xq + i * EMB, (const int8_t *)e->emb.w + p * EMB, EMB); step[i] = e->emb.scale[p]; } times8(e, &e->gru_in, e->xq, many, a, 3 * GRU);
    for (int i = 0; i < many; i++) { const int f = from[ask[i]]; if (f < 0) { memset(e->xq + i * GRU, 0, GRU); step[i] = 0; } else step[i] = round8(e->said[f].hidden, GRU, e->xq + i * GRU); } times8(e, &e->gru_back, e->xq, many, b, 3 * GRU);
    for (int i = 0; i < many; i++) {
        const float *p = a + i * 3 * GRU, *q = b + i * 3 * GRU, *was = from[ask[i]] < 0 ? NULL : e->said[from[ask[i]]].hidden; float *h = z + i * GRU; for (int j = 0; j < GRU; j++) { const float r = sigma(e, p[j] + q[j]), k = sigma(e, p[GRU + j] + q[GRU + j]), m = 2 * sigma(e, 2 * (p[2 * GRU + j] + r * q[2 * GRU + j])) - 1; h[j] = (1 - k) * m + (was ? k * was[j] : 0); }
    }
    for (int i = 0; i < many; i++) { memcpy(e->said[to[ask[i]]].hidden, z + i * GRU, sizeof e->said[0].hidden); step[i] = round8(z + i * GRU, GRU, e->xq + i * GRU); } times8(e, &e->gru_out, e->xq, many, a, PIECES + 1);
    for (int i = 0; i < many; i++) { float *s = a + i * (PIECES + 1), top = s[0], all = 0, *const says = e->said[to[ask[i]]].says; for (int j = 1; j <= PIECES; j++) if (s[j] > top) top = s[j]; for (int j = 0; j <= PIECES; j++) all += expo(s[j] - top); all = logf(all) + top; for (int j = 0; j <= PIECES; j++) says[j] = s[j] - all; }
}
static float worth(const ears *e, const row *r) { return both(r->blank, r->piece) + e->alpha * r->lm + e->beta * r->many; }
static int node_of(ears *e, int before, int piece) { for (int i = 1; i < e->nodes_n; i++) if (e->nodes[i].before == before && e->nodes[i].piece == piece) return i; e->nodes[e->nodes_n] = (node){ (int16_t)piece, (int16_t)before }; return e->nodes_n++; }
static void search_start(ears *e, search *s) {
    e->nodes[0] = (node){ -1, -1 }; e->nodes_n = 1; s->n = 1; s->live[0] = (row){ 0, 0, 0, -1e30f, 0, -1, -1, PIECES }; if (!e->past.on || !e->lm) return;
    s->live[0].last = e->past.last; if (!e->past.from) return; int k = 0, old = 0; while (k < SAID && e->said[k].row != e->past.row) k++; if (k == SAID) { for (int q = 1; q < SAID; q++) if (e->said[q].used < e->said[old].used) old = q; k = old; e->said[k].row = e->past.row; memcpy(e->said[k].hidden, e->past.hidden, sizeof e->past.hidden); }
    e->said[k].used = ++e->uses; s->live[0].from = k;
}
static int best_of(const ears *e, const search *s) { int best = 0; for (int i = 1; i < s->n; i++) if (worth(e, &s->live[i]) > worth(e, &s->live[best])) best = i; return best; }
static void search_past(ears *e, const search *s) {         /* the piece is over: its best row is what the next one follows */
    const row *const r = &s->live[best_of(e, s)]; if (r->last == PIECES) return; e->past.on = true; e->past.last = r->last; e->past.from = r->from >= 0; if (r->from >= 0) { e->past.row = e->said[r->from].row; memcpy(e->past.hidden, e->said[r->from].hidden, sizeof e->past.hidden); }
}
#define GUESS -4.0f                                          /* about what the language model says to a piece on average, where it isn't asked */
static uint8_t tenths(float p) { const float v = -10 * p + .5f; return v < 255 ? (uint8_t)v : 255; }
static void search_frame(ears *e, search *s, const float *l, bool lm, int frame) {   /* l: how each piece stands in this frame, not yet a likelihood; lm: ask the language model */
    int top[LIKE_TOP], n = 0; for (int i = 0; i < PIECES; i++) { if (n == LIKE_TOP && l[i] <= l[top[LIKE_TOP - 1]]) continue; int k = n < LIKE_TOP ? n++ : LIKE_TOP - 1; while (k && l[top[k - 1]] < l[i]) { top[k] = top[k - 1]; k--; } top[k] = i; }
    like_frame *const h = &e->heard[frame]; if (l[BLANK] > l[top[0]] + 14) { h->n = h->blank = 0; for (int i = 0; i < s->n; i++) { row *r = &s->live[i]; r->blank = both(r->blank, r->piece); r->piece = -1e30f; } return; }   /* surely nothing here */
    const float most = l[BLANK] > l[top[0]] ? l[BLANK] : l[top[0]]; float all = 0; for (int i = 0; i <= PIECES; i++) all += expo(l[i] - most); all = logf(all) + most;
    h->n = LIKE_TOP; h->blank = tenths(l[BLANK] - all); for (int i = 0; i < LIKE_TOP; i++) { h->piece[i] = (uint16_t)top[i]; h->p[i] = tenths(l[top[i]] - all); }
    typedef struct { row r; int from, piece; } next_row; next_row to[BEAM * (TOP + 1)]; int m = 0;   /* piece -1: a row that lives already */
    for (int i = 0; i < s->n; i++) { const row *r = &s->live[i]; to[m] = (next_row){ *r, i, -1 }; to[m].r.blank = both(r->blank, r->piece) + l[BLANK] - all; to[m++].r.piece = -1e30f; }
    for (int i = 0; i < s->n; i++) {
        const row *r = &s->live[i]; const float whole = both(r->blank, r->piece); const int last = e->nodes[r->node].piece;
        for (int k = 0; k < TOP; k++) {
            const int c = top[k]; const float p = l[c] - all; float add = whole + p; if (c == last) { to[i].r.piece = both(to[i].r.piece, r->piece + p); add = r->blank + p; }
            int q = 0; while (q < s->n && !(e->nodes[s->live[q].node].before == r->node && e->nodes[s->live[q].node].piece == c)) q++; if (q < s->n) { to[q].r.piece = both(to[q].r.piece, add); continue; }
            to[m++] = (next_row){ { r->node, r->many + 1, -1e30f, add, r->lm + (!e->lm ? 0 : r->state >= 0 ? e->said[r->state].says[c] : lm ? 0 : GUESS), -1, r->state, c }, i, c };
        }
    }
    float val[BEAM * (TOP + 1)]; for (int i = 0; i < m; i++) val[i] = worth(e, &to[i].r); int pick[BEAM], kept;
    for (;;) {                                               /* as long as the language model hasn't been asked about a row, what grows from it looks better than it can be: only if it is among the best nevertheless is it asked */
        bool in[BEAM * (TOP + 1)] = { false }; for (kept = 0; kept < BEAM && kept < m; kept++) { int b = -1; for (int i = 0; i < m; i++) if (!in[i] && (b < 0 || val[i] > val[b])) b = i; if (val[b] < -1e29f) break; in[b] = true; pick[kept] = b; }
        int ask[BEAM], n_ = 0; bool asked[BEAM] = { false }; for (int i = 0; e->lm && lm && i < kept; i++) { const next_row *t = &to[pick[i]]; if (t->piece >= 0 && s->live[t->from].state < 0 && !asked[t->from]) { asked[t->from] = true; ask[n_++] = t->from; } }
        if (!n_) break; lm_steps(e, s, ask, n_); for (int i = 0; i < s->n; i++) to[i].r.state = s->live[i].state;
        for (int i = s->n; i < m; i++) if (asked[to[i].from]) { to[i].r.from = s->live[to[i].from].state; to[i].r.lm += e->said[to[i].r.from].says[to[i].piece]; val[i] = worth(e, &to[i].r); }
    }
    row keep[BEAM]; for (int i = 0; i < kept; i++) { const next_row *t = &to[pick[i]]; keep[i] = t->r; if (t->piece >= 0) keep[i].node = node_of(e, t->r.node, t->piece); }
    memcpy(s->live, keep, sizeof keep); s->n = kept;
}
static void search_over(search *s, int best) { const row r = s->live[best]; s->n = 1; s->live[0] = (row){ 0, 0, 0, -1e30f, 0, r.state, r.from, r.last }; }   /* the words so far are done with, only the language model still knows them */
static int search_text(const ears *e, const search *s, char *text, size_t cap) {
    const int best = best_of(e, s); static int16_t all[FRAMES]; int n = 0; for (int k = s->live[best].node; k > 0 && n < FRAMES; k = e->nodes[k].before) all[n++] = e->nodes[k].piece;
    size_t at = 0; while (n--) { const uint8_t *w = e->words[all[n]]; for (int i = 1; i <= w[0]; i++) if ((at || w[i] != ' ') && at + 1 < cap) text[at++] = (char)w[i]; } text[at] = 0; return (int)at;
}

/* ---------- words that sound alike ---------- */
#define SURELY 3.0f                                          /* what was heard is no word: so much less likely the word may be that is taken for it */
size_t ears_like_room(void) { return like_room(); }
bool ears_alike(ears *e, const uint8_t *list, size_t n, void *room, ears_word f, void *arg) { const bool is = like_list(list, n); e->like.list = is ? list : NULL; e->like.room = room; e->like.f = f; e->like.arg = arg; return is; }
/* The words of the best row are told, all of them or, with goes, all but the last one, which goes on. Answers the frame where the last one begins */
static int alike(ears *e, const search *s, int frames, bool goes) {
    if (!e->like.list) return 0; static int16_t all[FRAMES], at[FRAMES + 1]; int n = 0; for (int k = s->live[best_of(e, s)].node; k > 0 && n < FRAMES; k = e->nodes[k].before) all[n++] = e->nodes[k].piece; for (int i = 0; i < n / 2; i++) { const int16_t k = all[i]; all[i] = all[n - 1 - i]; all[n - 1 - i] = k; }
    const like_frame *const h = e->heard + e->base; const int many = frames - e->base; like_places(h, many, all, n, at, e->like.room);
    for (int i = 0, to; i < n; i = to) {
        for (to = i + 1; to < n && !(e->words[all[to]][0] && e->words[all[to]][1] == ' '); to++) { } if (goes && to == n) return e->base + at[i];
        char w[EARS_WORD], like[EARS_LIKE + 1][EARS_WORD]; float p[EARS_LIKE + 1]; int len = 0; for (int k = i; k < to; k++) { const uint8_t *q = e->words[all[k]]; for (int c = 1; c <= q[0]; c++) if (q[c] != ' ' && len + 1 < EARS_WORD) w[len++] = (char)q[c]; } w[len] = 0; if (!len) continue;
        const int from = at[i] ? at[i] - 1 : 0, end = to < n ? at[to] : many; int found = like_find(e->like.list, h + from, end - from, e->words, w, like, p, EARS_LIKE + 1, e->like.room); const bool is = like_word(e->like.list, w) || !found || p[0] < like_row(h + from, end - from, all + i, to - i) - SURELY;
        if (is) { e->like.f(e->like.arg, w, like, found < EARS_LIKE ? found : EARS_LIKE); continue; }
        if (found > EARS_LIKE) found = EARS_LIKE; strcpy(like[found], w); e->like.f(e->like.arg, like[0], like + 1, found);   /* it stays among the others: it may be a name */
    }
    return 0;
}

void ears_only(ears *e, const word_list *l, void *room) { e->only = l; e->only_room = room; }
int ears_did(const ears *e) { return e->did; }
float ears_helped(const ears *e) { return e->parts ? (float)e->helped / e->parts : 0; }
int ears_hear(ears *e, const int16_t *pcm, int n, char *text, size_t cap, bool (*go)(float, void *), void *arg) {
    if (cap) text[0] = 0; if (n < 2 * HOP || !cap) return 0; if (n / HOP + 1 > ROWS0) return -1; ears_ready(e);
    const int from = e->held, all = listen(e, pcm, n), t = all - from, stay = t > AHEAD ? t - AHEAD : 0; e->did = t; e->tail_n = 0; if (t <= 0) return -1;
#ifdef EARS_LOOK
    EARS_LOOK("mid", e->rows, ((n / HOP) / 2 + 2) / 2 , D); EARS_LOOK("in", e->x, t, D);
#endif
    e->parts = e->helped = 0; for (int i = 0; i < BLOCKS; i++) {   /* stopped here, nothing of the piece is worth anything: ears_new */
        if (go && !go((1.5f + i) / (BLOCKS + 2), arg)) return -1; whole_block(e, i, t, all, stay);
#ifdef EARS_LOOK
        EARS_LOOK("block", e->x, t, D);
#endif
    }
    if (go && !go((1.5f + BLOCKS) / (BLOCKS + 2), arg)) return -1;
    search s; if (!from) { if (e->only) words_start(e->only_room); else search_start(e, &s); } else if (e->only) words_back(e->only_room); else { s = e->held_rows; e->nodes_n = e->held_nodes; }
    enum { SOME = QUICK / D }; if (!stay && !from) { if (e->only) words_keep(e->only_room); else { e->held_rows = s; e->held_nodes = e->nodes_n; } }
    for (int i = 0; i < t; i += SOME) {
        const int now = t - i < SOME ? t - i : SOME; step8(e->x + i * D, now, D, e->xq, e->step); times8(e, &e->head, e->xq, now, e->big, PIECES + 1);
#ifdef EARS_LOOK
        EARS_LOOK("head", e->big, now, PIECES + 1);
#endif
        for (int j = 0; j < now; j++) {
            const float *const x = e->big + j * (PIECES + 1); if (from + i + j == e->over) { if (e->only) words_over(e->only_room); else { search_over(&s, best_of(e, &s)); e->base = e->over; } }
            if (e->only) words_frame(e->only_room, e->only, x, PIECES, e->words); else search_frame(e, &s, x, i + j < stay, from + i + j);
            if (i + j + 1 == stay) { if (e->only) words_keep(e->only_room); else { e->held_rows = s; e->held_nodes = e->nodes_n; } }
        }
    }
    if (e->over < from + stay) e->over = -1; e->tail = stay; e->tail_n = !e->only && e->lm && t <= SOME ? t : 0; e->held = from + stay; return e->only ? words_end(e->only_room, e->only, text, cap) : search_text(e, &s, text, cap);
}
int ears_settle(ears *e, char *text, size_t cap) {
    if (!e->tail_n || !cap) return -1; search s = e->held_rows; e->nodes_n = e->held_nodes; for (int i = e->tail; i < e->tail_n; i++) { const int at = e->held - e->tail + i; if (at == e->over) search_over(&s, best_of(e, &s)); search_frame(e, &s, e->big + i * (PIECES + 1), true, at); } const int all = e->held - e->tail + e->tail_n; e->tail_n = 0; search_past(e, &s); alike(e, &s, all, false); return search_text(e, &s, text, cap);
}
void ears_over(ears *e, int n) {
    e->over = n / (8 * HOP); if (e->over > e->held) return; e->over = -1; if (e->only) { words_back(e->only_room); words_over(e->only_room); words_keep(e->only_room); } else { search_over(&e->held_rows, best_of(e, &e->held_rows)); e->base = e->held; }
}
/* Of the rows as they stood behind the frames that stay, the best is taken as it is: its whole words are done with, the last one goes on */
static int search_done(ears *e, char *text, size_t cap) {
    search *const s = &e->held_rows; const int best = best_of(e, s);
    static int16_t all[NODES]; int n = 0; for (int k = s->live[best].node; k > 0 && n < NODES; k = e->nodes[k].before) all[n++] = e->nodes[k].piece; int last = n; for (int i = 0; i < n; i++) if (e->words[all[i]][0] && e->words[all[i]][1] == ' ') { last = i + 1; break; }
    size_t at = 0; for (int i = n - 1; i >= last; i--) { const uint8_t *w = e->words[all[i]]; for (int k = 1; k <= w[0]; k++) if ((at || w[k] != ' ') && at + 1 < cap) text[at++] = (char)w[k]; } text[at] = 0;
    e->nodes[0] = (node){ -1, -1 }; e->held_nodes = 1; int node_ = 0; for (int i = last - 1; i >= 0; i--) { e->nodes[e->held_nodes] = (node){ all[i], (int16_t)node_ }; node_ = e->held_nodes++; }
    row r = s->live[best]; r.node = node_; s->live[0] = r; s->n = 1; return (int)at;
}
int ears_slide(ears *e, char *text, size_t cap) {
    if (cap) text[0] = 0; if (!cap || e->over >= 0 || e->held < SLIDE || e->so_far.rows < 2 * SLIDE) return 0; const int left = e->held - SLIDE;
    for (int k = 0; k < BLOCKS; k++) for (int h = 0; h < HEADS; h++) {
        __typeof__(e->kept[0]) *const c = &e->kept[k]; memmove(c->keys[h][0], c->keys[h][SLIDE], left * PART16); memmove(c->key_s[h], c->key_s[h] + SLIDE, sizeof(float) * left); memmove(c->val_s[h], c->val_s[h] + SLIDE, sizeof(float) * left); for (int i = 0; i < PART; i++) memmove(c->vals[h][i], c->vals[h][i] + SLIDE, left);
    }
    memmove(e->rows, e->rows + 2 * SLIDE * D, sizeof(float) * D * (e->so_far.rows - 2 * SLIDE)); e->so_far.rows -= 2 * SLIDE; e->so_far.have1 -= 4 * SLIDE; e->so_far.have0 -= 8 * SLIDE; e->held = left;   /* in threes, so that the rows that are kept in turn stay in their places */
    if (e->only) words_done(e->only_room, e->only, text, cap); else { const int goes = alike(e, &e->held_rows, left + SLIDE, true); search_done(e, text, cap); e->base = goes > SLIDE ? goes - SLIDE : 0; memmove(e->heard, e->heard + SLIDE, sizeof *e->heard * left); } return SLIDE * 8 * HOP;
}
