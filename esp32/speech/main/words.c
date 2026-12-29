#include "words.h"
#include <math.h>
#include <stdbool.h>
#include <string.h>
#define BEAMS 32                                            /* 64 and 16 hear no better and take twenty times as long */
#define CUT 9.0f                                            /* a piece this much less likely than certain isn't looked at */
#define SLOTS 8192                                          /* a power of 2, well over what 64 rows can grow into at one time */
#define ROWS (SLOTS / 2)
#define NODES 24000
#define NO -1e9f
typedef struct { int32_t row; int16_t at; uint8_t in; int16_t last; float pb, pn, most, all; } beam;   /* row: the whole words so far; at: the first word of the list that begins with the letters since; in: how many letters; last: the newest piece */
typedef struct { int32_t before; int16_t word; } node;
typedef struct { beam now[BEAMS], next[ROWS]; int32_t slot[SLOTS]; node nodes[NODES]; int nn, grown; uint16_t order[1024], pick[BEAMS]; } room;

static float add(float a, float b) { const float m = a > b ? a : b, d = fabsf(a - b); return d > 16 ? m : m + log1pf(expf(-d)); }
static int begins(const word_list *l, int at, int in, const char *more, int k) {   /* the first word from at on that has those letters after the first in; -1: none */
    const char *had = l->word[at]; int lo = at, hi = l->n;
    while (lo < hi) { const int mid = (lo + hi) / 2, c = strncmp(l->word[mid], had, in), d = c ? c : strncmp(l->word[mid] + in, more, k); if (d < 0) lo = mid + 1; else hi = mid; }
    return lo < l->n && !strncmp(l->word[lo], had, in) && !strncmp(l->word[lo] + in, more, k) ? lo : -1;
}
static bool whole(const word_list *l, const beam *b) { return b->in && !l->word[b->at][b->in]; }
static int32_t with(room *r, int32_t row, int16_t word) {  /* that row with one word more */
    for (int32_t i = r->nn - 1; i > row && i > r->nn - 600; i--) if (r->nodes[i].before == row && r->nodes[i].word == word) return i;
    if (r->nn >= NODES) return -1; r->nodes[r->nn] = (node){ row, word }; return r->nn++;
}
static void put(room *r, int32_t row, int at, int in, int last, float pb, float pn) {
    uint32_t h = ((uint32_t)row * 2654435761u ^ (uint32_t)at * 40503u ^ (uint32_t)in * 97u) & (SLOTS - 1);
    for (;; h = (h + 1) & (SLOTS - 1)) {
        const int32_t i = r->slot[h];
        if (i < 0) { if (r->grown >= ROWS) return; r->slot[h] = r->grown; r->next[r->grown++] = (beam){ row, (int16_t)at, (uint8_t)in, (int16_t)last, pb, pn, pn, 0 }; return; }
        beam *b = &r->next[i]; if (b->row != row || b->at != at || b->in != in) continue;
        b->pb = add(b->pb, pb); if (pn > b->most) { b->most = pn; b->last = (int16_t)last; } b->pn = add(b->pn, pn); return;
    }
}
static int best_first(room *r) {                            /* the best ones go on, in their order */
    int n = 0; for (int i = 0; i < r->grown; i++) { const float a = r->next[i].all; if (n == BEAMS && a <= r->next[r->pick[n - 1]].all) continue; int j = n < BEAMS ? n++ : n - 1; for (; j > 0 && r->next[r->pick[j - 1]].all < a; j--) r->pick[j] = r->pick[j - 1]; r->pick[j] = (uint16_t)i; }
    for (int j = 0; j < n; j++) r->now[j] = r->next[r->pick[j]]; return n;
}
int words_find(const word_list *l, const float *logits, int frames, int pieces, const char *const *piece, const uint8_t *len, int16_t *out, int max, void *(*get)(unsigned), void (*give)(void *)) {
    room *r = get(sizeof *r); if (!r) return -1; r->nodes[0] = (node){ -1, -1 }; r->nn = 1; int n = 1; r->now[0] = (beam){ 0, 0, 0, -1, 0, NO, NO, 0 };
    for (int f = 0; f < frames; f++) {
        const float *x = logits + (size_t)f * (pieces + 1); float top = x[0]; for (int i = 1; i <= pieces; i++) if (x[i] > top) top = x[i];
        float sum = 0; for (int i = 0; i <= pieces; i++) if (top - x[i] < 20) sum += expf(x[i] - top); const float all = top + logf(sum), none = x[pieces] - all;
        int k = 0; for (int i = 0; i < pieces; i++) if (len[i] && x[i] - all > -CUT) r->order[k++] = (uint16_t)i;
        memset(r->slot, 0xff, sizeof r->slot); r->grown = 0;
        for (int j = 0; j < n; j++) {
            const beam b = r->now[j]; const float any = b.all; put(r, b.row, b.at, b.in, b.last, any + none, NO); int32_t begun = -2; const bool ends = !b.in || whole(l, &b);
            for (int q = 0; q < k; q++) {
                const int i = r->order[q]; const float p = x[i] - all; float from = any; if (i == b.last) { put(r, b.row, b.at, b.in, i, NO, b.pn + p); from = b.pb; } if (from < NO / 10) continue;
                const char *t = piece[i]; int m = len[i], at = b.at, in = b.in; int32_t row = b.row;
                if (*t == ' ') { if (!ends) continue; t++; m--; at = in = 0; if (m && (at = begins(l, 0, 0, t, m)) < 0) continue; if (b.in) { if (begun == -2) begun = with(r, b.row, b.at); if (begun < 0) continue; row = begun; } }
                else if ((at = begins(l, at, in, t, m)) < 0) continue;
                put(r, row, at, in + m, i, NO, from + p);
            }
        }
        for (int j = 0; j < r->grown; j++) r->next[j].all = add(r->next[j].pb, r->next[j].pn);
        n = best_first(r);
    }
    int best = -1; for (int j = 0; j < n && best < 0; j++) if (!r->now[j].in || whole(l, &r->now[j])) best = j;   /* a row that ends in the middle of a word doesn't count, unless there is no other */
    int got = 0; const beam *b = &r->now[best < 0 ? 0 : best]; int32_t at = b->row; if (best >= 0 && b->in && (at = with(r, b->row, b->at)) < 0) at = b->row;
    for (int32_t i = at; i > 0; i = r->nodes[i].before) got++; int w = got; for (int32_t i = at; i > 0; i = r->nodes[i].before) if (--w < max) out[w] = r->nodes[i].word;
    give(r); return got < max ? got : max;
}
