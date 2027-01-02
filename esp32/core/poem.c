/*
 * poem.c - the rhyming poem that a new wallet can be made from in place of a story: the web app's js/poem.js in C. All of the words are in poem_data.h, made from shared/poem.js.
 * It follows one person or animal. Half of those about a person open on the name, with a line that rhymes on it; then come pairs of lines, each pair on a family of rhymes of its own, until there are bits enough.
 */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define SLOW_MEM EXT_RAM_BSS_ATTR                      /* the outside memory: the Wi-Fi needs the chip's own */
#else
#define SLOW_MEM
#endif
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include <math.h>
#include "poem.h"
#include "poem_data.h"
#include "memzero.h"

typedef struct { uint32_t (*rnd)(void); double bits; char *out; size_t cap, o; bool full; int lines; poem *p; const char *used[STORY_PLACES + 1], *ends[4]; int nused, nends; } making;

static int below(uint32_t (*rnd)(void), uint32_t n) {       /* every one as likely as the next, as the app's randInt */
    const uint64_t limit = 4294967296ULL / n * n; uint32_t x; do x = rnd(); while (x >= limit); return (int)(x % n);
}
static int one(making *m, int n) { m->bits += log2(n); return below(m->rnd, (uint32_t)n); }
static const char *a_or_an(const char *w) { return !strncasecmp(w, "uni", 3) || !strncasecmp(w, "use", 3) || !strncasecmp(w, "eu", 2) || !strchr("aeiouAEIOU", w[0]) ? "a " : "an "; }
bool poem_names(const char *w) {
    for (int i = 0; i < POEM_NAMES_N; i++) if (!strcasecmp(w, POEM_NAMES[i].name)) return true;
    for (int l = 0; l < (int)(sizeof POEM_LISTS / sizeof *POEM_LISTS); l++) if (l == PL_ANIMALS || l == PL_RELATIVES || l >= PL_THINGS) for (int i = 0; i < POEM_LISTS[l].n; i++) if (!strcasecmp(w, POEM_LISTS[l].w[i])) return true;
    return false;
}
static void say(making *m, const char *t) { const size_t l = strlen(t); if (m->o + l + 1 > m->cap) { m->full = true; return; } memcpy(m->out + m->o, t, l + 1); m->o += l; }
static void line(making *m) { if (m->lines++) say(m, "  "); }
static bool among(const char *const *a, int n, const char *w) { for (int i = 0; i < n; i++) if (!strcmp(a[i], w)) return true; return false; }
static void put(making *m, int list, bool end, bool an) {   /* a word of a list that the poem does not have yet; end: one that rhymes, never twice in its pair; an: with a or an before it */
    const poem_list *const l = &POEM_LISTS[list]; const char *const *const had = end ? m->ends : m->used; const int n = end ? m->nends : m->nused; int left = 0, i = 0; for (int k = 0; k < l->n; k++) left += !among(had, n, l->w[k]);
    if (!left) i = one(m, l->n); else { int at = one(m, left); while (among(had, n, l->w[i]) || at--) i++; }
    const char *const w = l->w[i]; if (end && m->nends < 4) m->ends[m->nends++] = w; if (!end && m->nused <= STORY_PLACES) m->used[m->nused++] = w;
    if (an) say(m, a_or_an(w)); poem *const p = m->p; if (p->n >= STORY_PLACES) { m->full = true; return; } p->list[p->n] = (uint16_t)list; p->place[p->n] = (story_place){ (uint16_t)m->o, (uint16_t)strlen(w), (uint8_t)p->n, 0 }; p->n++; say(m, w);
}
static void adjectives(making *m, bool an) {                /* one to four: how it is, and then a color */
    static const int w[4] = { 20, 30, 30, 20 }; int r = below(m->rnd, 100), n = 0; while (r >= w[n]) r -= w[n++]; m->bits += log2(100.0 / w[n]); n++;
    if (n == 1) { put(m, one(m, 2) == 0 ? PL_FEELINGS : PL_COLORS, false, an); say(m, " "); return; }
    for (int i = 1; i < n; i++) { put(m, PL_FEELINGS, false, an && i == 1); say(m, " "); } put(m, PL_COLORS, false, false); say(m, " ");
}
static void things(making *m, int family) {                 /* one or two words that say how they are, the second one maybe a color, and what rhymes */
    const int form = one(m, 3); put(m, PL_DESCRIBE, false, false); say(m, " "); if (form) { put(m, form == 1 ? PL_DESCRIBE : PL_PLAIN_COLORS, false, false); say(m, " "); } put(m, family, true, false);
}
static int next_family(making *m, bool *gone) {             /* one that was not there yet, and every pair of rhymes as likely as the next */
    int all = 0; for (int f = 0; f < PL_FAMILIES; f++) if (!gone[f]) { const int n = POEM_LISTS[PL_THINGS + f].n; all += n * (n - 1); }
    int r = below(m->rnd, (uint32_t)all); for (int f = 0; f < PL_FAMILIES; f++) if (!gone[f]) { const int n = POEM_LISTS[PL_THINGS + f].n, w = n * (n - 1); if (r < w) { m->bits += log2((double)all / w); gone[f] = true; return PL_THINGS + f; } r -= w; } return PL_THINGS;
}
static void capitals(char *t) { for (size_t i = 0; t[i]; i++) if ((!i || (i > 1 && t[i - 1] == ' ' && t[i - 2] == ' ')) && t[i] >= 'a' && t[i] <= 'z') t[i] -= 32; }   /* at the start of every line */
static double build(int target, uint32_t (*rnd)(void), char *out, size_t cap, poem *p) {
    making m = { .rnd = rnd, .out = out, .cap = cap, .p = p }; bool gone[PL_FAMILIES] = { false }; p->n = 0; out[0] = 0; int who = 0; const char *name = NULL; bool she = false;   /* who: 0 a person, 1 an animal, 2 one who opened it by name */
    if (one(&m, 2)) who = 1;
    else if (!one(&m, 2)) {
        const int k = one(&m, POEM_NAMES_N), rhymes = POEM_NAMES[k].rhymes; who = 2; name = POEM_NAMES[k].name; she = POEM_NAMES[k].she; m.used[m.nused++] = name;
        line(&m); put(&m, PL_INTROS, false, false); say(&m, " "); say(&m, name); line(&m);
        const int form = one(&m, 3); if (form == 2) { say(&m, she ? "and her " : "and his "); adjectives(&m, false); } else { if (form) say(&m, "with "); else { say(&m, "who "); put(&m, PL_VERBS, false, false); say(&m, " "); } adjectives(&m, true); } put(&m, rhymes, true, false);
    } else she = !one(&m, 2);
    const char *const subj = who == 1 ? "it" : she ? "she" : "he", *const poss = who == 1 ? "its " : she ? "her " : "his ";
    while (m.bits < target && !m.full) {
        const int family = next_family(&m, gone), shape = one(&m, 3); const bool opens = !m.lines; m.nends = 0;   /* shape: where someone close to them comes in: the second line, the first, neither */
        line(&m); if (opens && !one(&m, 2)) { put(&m, PL_STARTS, false, false); say(&m, " "); } if (shape == 1) { say(&m, "with "); say(&m, poss); put(&m, PL_RELATIVES, false, false); say(&m, " "); }
        if (!opens) say(&m, subj); else if (who == 2) say(&m, name); else if (who == 1) { say(&m, "the "); put(&m, PL_ANIMALS, false, false); } else put(&m, she ? PL_SHE : PL_HE, false, false);
        say(&m, " "); put(&m, PL_ACTIONS, false, false); say(&m, " "); things(&m, family);
        line(&m); put(&m, PL_JOINERS, false, false); say(&m, " "); if (shape == 0) { say(&m, poss); put(&m, PL_RELATIVES, false, false); } else say(&m, subj); say(&m, " "); put(&m, PL_ACTIONS, false, false); say(&m, " "); things(&m, family);
    }
    const double bits = m.full ? -1 : m.bits; memzero(&m, sizeof m); return bits;
}
double poem_make(int words, uint32_t (*rnd)(void), char *out, size_t cap, poem *p) {   /* of many tries the one that goes least over what is needed */
    static SLOW_MEM char t[1400]; static poem q; const int target = words / 3 * 32; double best = -1;
    for (int i = 0; i < 300 && !(best > 0 && best <= target * 1.03); i++) { const double b = build(target, rnd, t, sizeof t, &q); if (b < 0 || (best > 0 && b >= best) || strlen(t) >= cap) continue; best = b; strcpy(out, t); *p = q; }
    memzero(t, sizeof t); memzero(&q, sizeof q); if (best > 0) capitals(out); return best;
}
void poem_places(const poem *p, story *s) { memset(s, 0, sizeof *s); s->n = 1; s->places = p->n; memcpy(s->place, p->place, sizeof p->place); }
int poem_count(const poem *p, const story_place *at) { return POEM_LISTS[p->list[at->story]].n; }
static bool stands(const poem *p, const char *text, int i, const char *w) { return strlen(w) == p->place[i].len && !strncasecmp(text + p->place[i].at, w, p->place[i].len); }
bool poem_word(const poem *p, const char *text, const story_place *at, int k, char *out, size_t cap) {
    const char *const w = POEM_LISTS[p->list[at->story]].w[k]; for (int i = 0; i < p->n; i++) if (i != at->story && stands(p, text, i, w)) return false;
    snprintf(out, cap, "%s", w); const int b = p->place[at->story].at; if (!b || (b > 1 && text[b - 1] == ' ' && text[b - 2] == ' ')) if (out[0] >= 'a' && out[0] <= 'z') out[0] -= 32; return true;
}
static bool swap(poem *p, char *text, size_t cap, int at, int len, const char *w) {   /* so many letters from at on make room for w, and what comes after goes along */
    const int by = (int)strlen(w) - len; const size_t n = strlen(text); if (n + by + 1 > cap) return false; memmove(text + at + len + by, text + at + len, n - at - len + 1); memcpy(text + at, w, len + by);
    for (int i = 0; i < p->n; i++) if (p->place[i].at > at || (p->place[i].at == at && at + len == at)) p->place[i].at += by; return true;
}
bool poem_put(poem *p, char *text, size_t cap, const story_place *at, const char *word) {
    const int i = at->story; if (i >= p->n) return false; const int b = p->place[i].at; if (!swap(p, text, cap, b, p->place[i].len, word)) return false; p->place[i].len = (uint16_t)strlen(word);
    int a = b - 1; while (a > 0 && text[a - 1] != ' ') a--;     /* the word before it */
    if (b > 1 && text[b - 1] == ' ' && text[b - 2] != ' ' && ((b - 1 - a == 1 && text[a] == 'a') || (b - 1 - a == 2 && !strncmp(text + a, "an", 2)))) { const char *const n = a_or_an(word); if (!swap(p, text, cap, a, b - a, n)) return false; }
    capitals(text); return true;
}
