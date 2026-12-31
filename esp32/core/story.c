/*
 * story.c - the story that a new wallet is made from: the web app's js/story.js in C. The sentences and all of the words
 * are in story_data.h, made from shared/story.js. Checked against the app by tests/host/story-check.mjs.
 */
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include <math.h>
#include "story.h"
#include "story_data.h"
#include "memzero.h"

#define PARTS ((int)(sizeof STORY_PARTS / sizeof *STORY_PARTS))
_Static_assert(STORY_CHOICES <= 24, "story.h pick");

static int count(int c) { const signed char *f = STORY_CHOICE[c].from; return STORY_LISTS[f[0]].n + (f[1] < 0 ? 0 : STORY_LISTS[f[1]].n); }
static const char *word(int c, int i) { const signed char *f = STORY_CHOICE[c].from; const int n = STORY_LISTS[f[0]].n; return i < n ? STORY_LISTS[f[0]].w[i] : STORY_LISTS[f[1]].w[i - n]; }
static bool ends(const char *w, size_t n, const char *e) { const size_t l = strlen(e); return n >= l && !strcmp(w + n - l, e); }
static void many(const char *w, char *out, size_t cap) {
    const size_t n = strlen(w);
    if (ends(w, n, "s") || ends(w, n, "x") || ends(w, n, "z") || ends(w, n, "ch") || ends(w, n, "sh")) snprintf(out, cap, "%ses", w);
    else if (n > 1 && w[n - 1] == 'y' && !strchr("aeiou", w[n - 2])) snprintf(out, cap, "%.*sies", (int)n - 1, w);
    else snprintf(out, cap, "%ss", w);
}
static void shown(int c, int i, char *out, size_t cap) { if (STORY_CHOICE[c].many) many(word(c, i), out, cap); else snprintf(out, cap, "%s", word(c, i)); }
bool story_names(const char *w) {
    static const char *const KIND[] = { "she", "he", "jobs", "things", "animals", "places", "days" }; char b[48];
    for (size_t k = 0; k < sizeof KIND / sizeof *KIND; k++) for (size_t l = 0; l < sizeof STORY_LISTS / sizeof *STORY_LISTS; l++) if (!strcmp(STORY_KINDS[l], KIND[k])) for (int i = 0; i < STORY_LISTS[l].n; i++) { if (!strcasecmp(w, STORY_LISTS[l].w[i])) return true; many(STORY_LISTS[l].w[i], b, sizeof b); if (!strcasecmp(w, b)) return true; }
    return false;
}
static const char *a_or_an(const char *w) { return !strncasecmp(w, "uni", 3) || !strncasecmp(w, "use", 3) || !strncasecmp(w, "eu", 2) || !strchr("aeiouAEIOU", w[0]) ? "a " : "an "; }
static const char *they(const story *s, int k) { return s->pick[k][STORY_NAME] < STORY_LISTS[STORY_SHE].n ? "she" : "he"; }

/* the word i is taken when another choice of its kind has it; upto: only the choices before this one count, as while a story is made */
static bool taken(const story *s, int k, int c, int i, int stories, int upto) {
    if (STORY_CHOICE[c].once < 0) return false;
    for (int q = 0; q < stories; q++) for (int d = 0; d < STORY_CHOICES; d++) {
        if (q == k && d == c) continue;
        if (q == stories - 1 && d >= upto) break;
        if (STORY_CHOICE[d].once == STORY_CHOICE[c].once && !strcmp(word(d, s->pick[q][d]), word(c, i))) return true;
    }
    return false;
}
static int below(uint32_t (*rnd)(void), uint32_t n) {       /* every one as likely as the next, as the app's randInt */
    const uint64_t limit = 4294967296ULL / n * n; uint32_t x; do x = rnd(); while (x >= limit); return (int)(x % n);
}
static bool write_out(const story *s, char *out, size_t cap) {
    size_t o = 0; char w[40];
    #define ADD(t) do { const char *_t = (t); const size_t _l = strlen(_t); if (o + _l + 1 > cap) return false; memcpy(out + o, _t, _l); o += _l; } while (0)
    for (int k = 0; k < s->n; k++) { if (k) ADD("  "); for (int p = 0; p < PARTS; p++) {
        const int c = STORY_PARTS[p].choice;
        if (c == STORY_IS_TEXT) { ADD(STORY_PARTS[p].text); continue; }
        if (c == STORY_IS_THEY) { ADD(they(s, k)); continue; }
        shown(c, s->pick[k][c], w, sizeof w); if (STORY_PARTS[p].an) ADD(a_or_an(w)); ADD(w);
    } }
    #undef ADD
    out[o] = 0; return true;
}
double story_make(int words, uint32_t (*rnd)(void), char *out, size_t cap) {
    story s = { .n = (words / 3 * 32 + STORY_BITS - 1) / STORY_BITS }; double bits = 0;
    if (s.n < 1 || s.n > STORY_MOST) return -1;
    for (int k = 0; k < s.n; k++) for (int c = 0; c < STORY_CHOICES; c++) {
        int n = 0; for (int i = 0; i < count(c); i++) n += !taken(&s, k, c, i, k + 1, c);
        int at = below(rnd, (uint32_t)n), i = 0; for (;; i++) if (!taken(&s, k, c, i, k + 1, c) && !at--) break;
        s.pick[k][c] = (uint16_t)i; bits += log2(n);
    }
    const bool ok = write_out(&s, out, cap); memzero(&s, sizeof s);
    return ok ? bits : -1;
}
/* t begins with w, in capitals or not, and w ends there: answers its length. In t a row may break where w has a space */
static int begins(const char *t, const char *w) {
    int n = 0; for (; w[n]; n++) { char a = t[n], b = w[n]; if (a == '\n') a = ' '; if (a >= 'A' && a <= 'Z') a += 32; if (b >= 'A' && b <= 'Z') b += 32; if (a != b) return 0; }
    return t[n] == ' ' || t[n] == '\n' || !t[n] || w[n - 1] == ' ' ? n : 0;
}
static bool read_one(const char *text, int *at, story *s, int k) {
    bool have[STORY_CHOICES] = { false }; char w[40];
    for (int p = 0; p < PARTS; p++) {
        const int c = STORY_PARTS[p].choice; const char *t = text + *at; int n = 0;
        if (c == STORY_IS_TEXT) { const char *f = STORY_PARTS[p].text; const int l = (int)strlen(f); if (strncasecmp(t, f, l)) return false; *at += l; continue; }
        if (c == STORY_IS_THEY) { n = begins(t, they(s, k)); if (!n) return false; *at += n; continue; }
        if (STORY_PARTS[p].an) { n = begins(t, "a "); if (!n) n = begins(t, "an "); if (!n) return false; *at += n; t += n; n = 0; }
        for (int i = have[c] ? s->pick[k][c] : 0; i < count(c); i++) { shown(c, i, w, sizeof w); n = begins(t, w); if (n) { s->pick[k][c] = (uint16_t)i; break; } if (have[c]) break; }
        if (!n || s->places >= STORY_PLACES) return false;
        have[c] = true; s->place[s->places++] = (story_place){ (uint16_t)*at, (uint16_t)n, (uint8_t)k, (uint8_t)c }; *at += n;
    }
    return true;
}
bool story_read(const char *text, story *s) {
    memset(s, 0, sizeof *s); int at = 0;
    while (s->n < STORY_MOST) { if (!read_one(text, &at, s, s->n)) return false; s->n++; if (!text[at]) return true; if (strncmp(text + at, "  ", 2)) return false; at += 2; }
    return !text[at];
}
const story_place *story_at(const story *s, int at) { for (int i = 0; i < s->places; i++) if (at >= s->place[i].at && at < s->place[i].at + s->place[i].len) return &s->place[i]; return NULL; }
int story_count(const story_place *p) { return count(p->choice); }
bool story_word(const story *s, const story_place *p, int k, char *out, size_t cap) {
    if (taken(s, p->story, p->choice, k, s->n, STORY_CHOICES)) return false;
    shown(p->choice, k, out, cap); return true;
}
bool story_put(char *text, size_t cap, const story_place *p, const char *w) {
    story s; char v[40]; bool ok = false; const story_place q = *p;
    if (story_read(text, &s)) for (int i = 0; i < count(q.choice) && !ok; i++) { shown(q.choice, i, v, sizeof v); if (!strcasecmp(v, w)) { s.pick[q.story][q.choice] = (uint16_t)i; ok = write_out(&s, text, cap); } }
    memzero(&s, sizeof s); memzero(v, sizeof v); return ok;
}
