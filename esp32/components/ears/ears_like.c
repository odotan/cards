/* ears_like.c: see ears_like.h */
#include "ears_like.h"
#include <math.h>
#include <string.h>

enum { ROWS = 24, HEAD = 8, S_OF = 0xfffe, S_END = 0xffff, NEW = 0 };   /* S_OF, S_END: behind the ' and the s of "'s" */
static int edges(const uint8_t *l) { return l[4] | l[5] << 8 | l[6] << 16; }
bool like_list(const uint8_t *l, size_t n) { return l && n > HEAD && !memcmp(l, "EWL1", 4) && l[7] == 0 && (size_t)HEAD + 3 * edges(l) == n; }

typedef struct { uint16_t next; bool ends, rude, any; } spot;   /* where a word stands in the net: next, the first letter that can follow, NEW behind a word that can't go on; any: it has begun */
static bool step(const uint8_t *l, spot *s, char c) {
    if (s->any && s->next == S_OF) { if (c != 's') return false; s->next = S_END; s->ends = true; return true; } if (s->any && s->next == S_END) return false;
    const int k = c == '\'' ? 27 : c >= 'a' && c <= 'z' ? c - 96 : 0; if (!k) return false;
    if (!s->any || s->next != NEW) for (const uint8_t *q = l + HEAD + 3 * s->next;; q += 3) { if ((q[0] & 31) == k) { s->next = (uint16_t)(q[1] | q[2] << 8); s->ends = q[0] & 32; s->rude = q[0] & 128; s->any = true; return true; } if (q[0] & 64) break; }
    if (c == '\'' && s->any && s->ends) { s->next = S_OF; s->ends = false; return true; } return false;
}
bool like_word(const uint8_t *l, const char *w) { spot s = { 0 }; for (; *w; w++) if (!step(l, &s, *w)) return false; return s.ends; }

static inline float both(float a, float b) { if (a < b) { const float t = a; a = b; b = t; } return b < a - 15 ? a : a + log1pf(expf(b - a)); }
#define NOT -1e30f
typedef struct { char w[EARS_WORD]; uint8_t n; int16_t last; spot s; float blank, piece; } row;
enum { MOST = 100 };                                         /* so many pieces and frames are laid out at once */
typedef struct { row live[ROWS], next[ROWS * (LIKE_TOP + 1)]; } finds;
typedef struct { float a[2 * MOST + 1]; uint8_t way[MOST][2 * MOST + 1]; } ways;
size_t like_room(void) { return sizeof(ways) > sizeof(finds) ? sizeof(ways) : sizeof(finds); }
static int find(finds *r, int n, const char *w, int len, int last) { for (int i = 0; i < n; i++) if (r->next[i].n == len && r->next[i].last == last && !memcmp(r->next[i].w, w, len)) return i; return -1; }
int like_find(const uint8_t *l, const like_frame *f, int frames, const uint8_t *const *piece, const char *but, char (*w)[EARS_WORD], float *p, int most, void *room) {
    finds *const r = room; memset(&r->live[0], 0, sizeof(row)); r->live[0].last = -1; r->live[0].piece = NOT; int n = 1;
    for (int t = 0; t < frames; t++) {
        const like_frame *const q = &f[t]; int m = 0;
        for (int i = 0; i < n; i++) { row *const o = &r->next[m++]; *o = r->live[i]; o->blank = both(o->blank, o->piece) - q->blank * .1f; o->piece = NOT; }
        for (int i = 0; i < n; i++) {
            const row *const a = &r->live[i]; const float all = both(a->blank, a->piece);
            for (int k = 0; k < q->n; k++) {
                const int c = q->piece[k]; const float is = -q->p[k] * .1f; float add = all + is; if (c == a->last) { r->next[i].piece = both(r->next[i].piece, a->piece + is); add = a->blank + is; }
                const uint8_t *x = piece[c]; int len = x[0]; const uint8_t *s = x + 1; const bool begins = len && s[0] == ' '; if (begins != !a->n) continue; if (begins) { s++; len--; } if (!len || a->n + len >= EARS_WORD) continue;
                spot at = a->s; int g = 0; while (g < len && step(l, &at, (char)s[g])) g++; if (g < len) continue;
                char b[EARS_WORD]; memcpy(b, a->w, a->n); memcpy(b + a->n, s, len); const int had = find(r, m, b, a->n + len, c); if (had >= 0) { r->next[had].piece = both(r->next[had].piece, add); continue; }
                row *const o = &r->next[m++]; memcpy(o->w, b, a->n + len); o->n = (uint8_t)(a->n + len); o->last = (int16_t)c; o->s = at; o->blank = NOT; o->piece = add;
            }
        }
        n = 0; while (n < ROWS && n < m) {       /* the best of them go on */
            int b = -1; float top = NOT; for (int i = 0; i < m; i++) { const float v = r->next[i].n == 255 ? NOT : both(r->next[i].blank, r->next[i].piece); if (v > top) { top = v; b = i; } } if (b < 0) break; r->live[n++] = r->next[b]; r->next[b].n = 255;
        }
    }
    int out = 0; for (int i = 0; i < n && out < most; i++) {
        row *const a = &r->live[i]; if (!a->s.ends || a->s.rude) continue; a->w[a->n] = 0; if (but && !strcmp(a->w, but)) continue; float v = both(a->blank, a->piece); int had = 0; while (had < out && strcmp(w[had], a->w)) had++; if (had < out) { p[had] = both(p[had], v); continue; }   /* the same letters in other pieces */
        strcpy(w[out], a->w); p[out++] = v;
    }
    for (int i = 1; i < out; i++) for (int k = i; k && p[k] > p[k - 1]; k--) { char b[EARS_WORD]; const float v = p[k]; p[k] = p[k - 1]; p[k - 1] = v; memcpy(b, w[k], EARS_WORD); memcpy(w[k], w[k - 1], EARS_WORD); memcpy(w[k - 1], b, EARS_WORD); }
    return out;
}

/* The likeliest way that a row of pieces lies over the frames */
static float of(const like_frame *f, int piece) { for (int k = 0; k < f->n; k++) if (f->piece[k] == piece) return -.1f * f->p[k]; return -LIKE_FAR; }
float like_row(const like_frame *f, int frames, const int16_t *piece, int n) {   /* all ways together */
    float a[2 * EARS_WORD + 1]; if (n > EARS_WORD) return NOT; const int m = 2 * n + 1; for (int i = 0; i < m; i++) a[i] = NOT; a[0] = 0;   /* even: nothing, between the pieces; odd: a piece */
    for (int t = 0; t < frames; t++) for (int i = m - 1; i >= 0; i--) { float v = a[i]; if (i) v = both(v, a[i - 1]); if (i & 1 && i > 1 && piece[i / 2] != piece[i / 2 - 1]) v = both(v, a[i - 2]); a[i] = v + (i & 1 ? of(&f[t], piece[i / 2]) : -.1f * f[t].blank); }
    return n ? both(a[m - 1], a[m - 2]) : a[0];
}
void like_places(const like_frame *f, int frames, const int16_t *piece, int n, int16_t *to, void *room) {
    ways *const w = room; if (n > MOST) n = MOST; if (frames > MOST) frames = MOST; const int m = 2 * n + 1;
    for (int i = 0; i < m; i++) w->a[i] = NOT; w->a[0] = 0; for (int i = 0; i < n; i++) to[i] = 0; if (!n || !frames) return;
    for (int t = 0; t < frames; t++) for (int i = m - 1; i >= 0; i--) { float v = w->a[i]; int by = 0; if (i && w->a[i - 1] > v) { v = w->a[i - 1]; by = 1; } if (i & 1 && i > 1 && piece[i / 2] != piece[i / 2 - 1] && w->a[i - 2] > v) { v = w->a[i - 2]; by = 2; } w->way[t][i] = (uint8_t)by; w->a[i] = v + (i & 1 ? of(&f[t], piece[i / 2]) : -.1f * f[t].blank); }
    int i = w->a[m - 1] > w->a[m - 2] ? m - 1 : m - 2; for (int t = frames - 1; t >= 0 && i >= 0; t--) { if (i & 1) to[i / 2] = (int16_t)t; i -= w->way[t][i]; }
}
