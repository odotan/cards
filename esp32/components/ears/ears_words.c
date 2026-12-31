/* ears_words.c: what was said, when only the words of a list can have been said. For every frame the model says how likely each of its pieces of words is; this follows the likeliest rows of whole words */
#include "ears_words.h"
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
typedef struct { beam now[BEAMS], next[ROWS]; int32_t slot[SLOTS]; node nodes[NODES]; int nn, grown, n; uint16_t order[1024], pick[BEAMS]; beam held[BEAMS]; int held_nn, held_n; } room;
size_t words_room(void) { return sizeof(room); }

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
void words_start(void *q) { room *r = q; r->nodes[0] = (node){ -1, -1 }; r->nn = 1; r->n = 1; r->now[0] = (beam){ 0, 0, 0, -1, 0, NO, NO, 0 }; }
void words_frame(void *q, const word_list *l, const float *x, int pieces, const uint8_t *const *piece) {
    room *r = q; float top = x[0]; for (int i = 1; i <= pieces; i++) if (x[i] > top) top = x[i];
    float sum = 0; for (int i = 0; i <= pieces; i++) if (top - x[i] < 20) sum += expf(x[i] - top); const float all = top + logf(sum), none = x[pieces] - all;
    int k = 0; for (int i = 0; i < pieces; i++) if (piece[i][0] && x[i] - all > -CUT) r->order[k++] = (uint16_t)i;
    memset(r->slot, 0xff, sizeof r->slot); r->grown = 0;
    for (int j = 0; j < r->n; j++) {
        const beam b = r->now[j]; const float any = b.all; put(r, b.row, b.at, b.in, b.last, any + none, NO); int32_t begun = -2; const bool ends = !b.in || whole(l, &b);
        for (int q = 0; q < k; q++) {
            const int i = r->order[q]; const float p = x[i] - all; float from = any; if (i == b.last) { put(r, b.row, b.at, b.in, i, NO, b.pn + p); from = b.pb; } if (from < NO / 10) continue;
            const char *t = (const char *)piece[i] + 1; int m = piece[i][0], at = b.at, in = b.in; int32_t row = b.row;
            if (*t == ' ') { if (!ends) continue; t++; m--; at = in = 0; if (m && (at = begins(l, 0, 0, t, m)) < 0) continue; if (b.in) { if (begun == -2) begun = with(r, b.row, b.at); if (begun < 0) continue; row = begun; } }
            else if ((at = begins(l, at, in, t, m)) < 0) continue;
            put(r, row, at, in + m, i, NO, from + p);
        }
    }
    for (int j = 0; j < r->grown; j++) r->next[j].all = add(r->next[j].pb, r->next[j].pn);
    r->n = best_first(r);
}
int words_end(void *q, const word_list *l, char *text, size_t cap) {
    room *r = q; int best = -1; for (int j = 0; j < r->n && best < 0; j++) if (!r->now[j].in || whole(l, &r->now[j])) best = j;   /* a row that ends in the middle of a word doesn't count, unless there is no other */
    const beam *b = &r->now[best < 0 ? 0 : best]; int32_t at = b->row; if (best >= 0 && b->in && (at = with(r, b->row, b->at)) < 0) at = b->row;
    size_t n = 0; for (int32_t i = at; i > 0; i = r->nodes[i].before) n += strlen(l->word[r->nodes[i].word]) + 1; if (!cap) return 0; text[0] = 0; if (!n || n > cap) return 0;
    size_t to = n - 1; text[to] = 0; for (int32_t i = at; i > 0; i = r->nodes[i].before) { const char *w = l->word[r->nodes[i].word]; const size_t k = strlen(w); to -= k; memcpy(text + to, w, k); if (to) text[--to] = ' '; } return (int)n - 1;
}
void words_keep(void *q) { room *r = q; memcpy(r->held, r->now, sizeof r->held); r->held_nn = r->nn; r->held_n = r->n; }
void words_back(void *q) { room *r = q; memcpy(r->now, r->held, sizeof r->held); r->nn = r->held_nn; r->n = r->held_n; }
void words_over(void *q) { room *r = q; r->n = 1; r->now[0] = (beam){ 0, 0, 0, -1, 0, NO, NO, 0 }; }
int words_done(void *q, const word_list *l, char *text, size_t cap) {   /* the best row's whole words but the one it is in. Every other row that began with the same words goes on beside it: which word it is in is only known later */
    room *r = q; words_back(r); const int32_t base = r->now[0].row; const beam first = r->now[0]; const int had = r->n; r->now[0].in = 0; r->n = 1; const int n = words_end(r, l, text, cap); r->now[0] = first;
    int kept = 0; static struct { int16_t word[BEAMS][3]; uint8_t k[BEAMS]; } far;
    for (int j = 0; j < had; j++) { int k = 0; int32_t i = r->now[j].row; int16_t w[3]; while (i != base && i > 0 && k < 3) { w[k++] = r->nodes[i].word; i = r->nodes[i].before; } if (i != base) continue; memcpy(far.word[kept], w, sizeof w); far.k[kept] = (uint8_t)k; r->now[kept++] = r->now[j]; }
    r->nodes[0] = (node){ -1, -1 }; r->nn = 1; r->n = kept; for (int j = 0; j < kept; j++) { int32_t row = 0; for (int k = far.k[j]; k-- > 0;) row = with(r, row, far.word[j][k]); r->now[j].row = row; } memset(&far, 0, sizeof far); words_keep(r); return n;
}
