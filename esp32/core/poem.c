/*
 * poem.c - the app's rhyming poem (phrase-to-seed js/page.js buildPoem, makeRunOn, normalisePhrase and
 * stretchPhrase), ported to C for the puck. The word lists are in poem_data.c, made from the app's own.
 * Every random pick counts its bits exactly as the app does, so a poem is as strong as the app's for the
 * same length. Checked against the app by tests/host/poem-against-app.mjs.
 */
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "poem.h"
#include "pbkdf2.h"
#include "bip39.h"
#include "memzero.h"
/* The big working tables live in the puck's slow outside memory: they are read once in a while, and the fast inside
   memory is what the picture is drawn in. */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define SLOW_MEM EXT_RAM_BSS_ATTR
#else
#define SLOW_MEM
#endif

typedef struct {
    double bits; int bip_left;
    const char *used[96]; int n_used;                     /* nouns used in this poem (compared by value) */
    uint32_t (*rnd)(void);
} st_t;

static uint32_t rand_int(st_t *s, uint32_t n) {            /* unbiased, as the app's randInt */
    uint64_t limit = (4294967296ULL / n) * n; uint32_t x;
    do x = s->rnd(); while (x >= limit);
    return x % n;
}
static int choose_i(st_t *s, int n) { s->bits += log2((double)n); return (int)rand_int(s, (uint32_t)n); }
static int pick_weighted(st_t *s, const int *w, int n) {
    int total = 0; for (int i = 0; i < n; i++) total += w[i];
    int r = (int)rand_int(s, (uint32_t)total);
    for (int i = 0; i < n; i++) { if (r < w[i]) { s->bits += log2((double)total / w[i]); return i; } r -= w[i]; }
    s->bits += log2((double)total / w[n - 1]); return n - 1;
}
static bool used(st_t *s, const char *w) { for (int i = 0; i < s->n_used; i++) if (!strcmp(s->used[i], w)) return true; return false; }
static void use(st_t *s, const char *w) { if (s->n_used < 96) s->used[s->n_used++] = w; }
/* pickNoun: among the entries that fit the BIP-39 budget, those not used yet if any. */
static const char *pick_noun(st_t *s, const poem_list *l) {
    static SLOW_MEM const char *from[4096]; int nf = 0, nopt = 0;   /* not on the stack: that is 16 KB in all on the puck */
    static SLOW_MEM const char *opt[4096];
    static SLOW_MEM int opt_i[4096];
    for (int i = 0; i < l->n && nopt < 4096; i++) if (l->bip[i] <= s->bip_left) { opt_i[nopt] = i; opt[nopt++] = l->w[i]; }
    for (int i = 0; i < nopt; i++) if (!used(s, opt[i])) from[nf++] = opt[i];
    const char **src = nf ? from : opt; int n = nf ? nf : nopt;
    int k = choose_i(s, n);
    const char *w = src[k];
    for (int i = 0; i < nopt; i++) if (opt[i] == w) { s->bip_left -= l->bip[opt_i[i]]; break; }
    use(s, w);
    return w;
}
static int fit_count(st_t *s, const poem_list *l) { int n = 0; for (int i = 0; i < l->n; i++) if (l->bip[i] <= s->bip_left) n++; return n; }
static void indef_cat(char *o, size_t cap, const char *phrase) {   /* "a " or "an " by the next word's sound */
    bool an = !(strncasecmp(phrase, "uni", 3) == 0 || strncasecmp(phrase, "use", 3) == 0 || strncasecmp(phrase, "eu", 2) == 0)
              && strchr("aeiouAEIOU", phrase[0]);
    size_t l = strlen(o); snprintf(o + l, cap - l, "%s%s", an ? "an " : "a ", phrase);
}
static void adjectives(st_t *s, char *o, size_t cap) {    /* 1 to 4: feelings, then a colour */
    static const int w[4] = { 20, 30, 30, 20 };
    int n = pick_weighted(s, w, 4) + 1;
    o[0] = 0;
    if (n == 1) {
        const char *x = choose_i(s, 2) == 0 ? pick_noun(s, &P_POEM_FEELINGS) : pick_noun(s, &P_POEM_COLORS);
        snprintf(o, cap, "%s", x);
        return;
    }
    for (int k = 0; k < n - 1; k++) { size_t l = strlen(o); snprintf(o + l, cap - l, "%s%s", l ? " " : "", pick_noun(s, &P_POEM_FEELINGS)); }
    size_t l = strlen(o); snprintf(o + l, cap - l, " %s", pick_noun(s, &P_POEM_COLORS));
}
typedef struct { const char *w[8]; int n; } rset;
static bool in_rset(const rset *r, const char *w) { for (int i = 0; i < r->n; i++) if (r->w[i] == w) return true; return false; }
static void thing(st_t *s, const poem_list *fam, rset *ur, char *o, size_t cap) {
    char adj[120], ph[160]; adjectives(s, adj, sizeof adj);
    const char *free_[64]; int nf = 0;
    for (int i = 0; i < fam->n && nf < 64; i++) if (!in_rset(ur, fam->w[i])) free_[nf++] = fam->w[i];
    const char *r = free_[choose_i(s, nf)];
    if (ur->n < 8) ur->w[ur->n++] = r;
    snprintf(ph, sizeof ph, "%s %s", adj, r);
    indef_cat(o, cap, ph);
}
static int pick_family(st_t *s, const int *idx, int n) {  /* weight n(n-1): every ordered pair equally likely */
    int total = 0; for (int i = 0; i < n; i++) { int m = P_RHYME_FAMILIES[idx[i]].n; total += m * (m - 1); }
    int r = (int)rand_int(s, (uint32_t)total);
    for (int i = 0; i < n; i++) { int m = P_RHYME_FAMILIES[idx[i]].n, w = m * (m - 1); if (r < w) { s->bits += log2((double)total / w); return idx[i]; } r -= w; }
    return idx[n - 1];
}
#define CAT(...) do { size_t _l = strlen(line); snprintf(line + _l, sizeof line - _l, __VA_ARGS__); } while (0)
/* v1.0.334 (Ofir 01:24): the big lists. pickFree: fair among every entry not used yet in the poem, leaving out
   those made from a BIP-39 word; it does not spend the BIP-39 budget. */
static const char *pick_free(st_t *s, const poem_list *l) {
    static SLOW_MEM const char *opt[1024]; int n = 0;
    for (int i = 0; i < l->n && n < 1024; i++) if (!(l->bip && l->bip[i]) && !used(s, l->w[i])) opt[n++] = l->w[i];
    const char *w = opt[choose_i(s, n)];
    use(s, w);
    return w;
}
/* A thing: one or two describing words, the second one a describing word or a simple colour, then a plural from
   the pair's rhyme family: "shiny boats", "sleepy little goats", "fluffy red coats". No "a" or "an". */
static void things(st_t *s, const char *const *fam, int fam_n, rset *ur, char *o, size_t cap) {
    int form = choose_i(s, 3);                              /* one, two, colour */
    size_t l = strlen(o);
    snprintf(o + l, cap - l, "%s", pick_free(s, &P_POEM_DESCRIBE));
    if (form == 1) { l = strlen(o); snprintf(o + l, cap - l, " %s", pick_free(s, &P_POEM_DESCRIBE)); }
    if (form == 2) { l = strlen(o); snprintf(o + l, cap - l, " %s", pick_free(s, &P_POEM_SIMPLE_COLORS)); }
    const char *free_[64]; int nf = 0;
    for (int i = 0; i < fam_n && nf < 64; i++) if (!in_rset(ur, fam[i])) free_[nf++] = fam[i];
    const char *r = free_[choose_i(s, nf)];
    if (ur->n < 8) ur->w[ur->n++] = r;
    l = strlen(o); snprintf(o + l, cap - l, " %s", r);
}
/* The rhyme families of things, with the words made from a BIP-39 word left out, and only those still two or more. */
static SLOW_MEM const char *tf_w[4096]; static SLOW_MEM int tf_off[512], tf_n[512]; static int tf_count = -1;
static void things_families(void) {
    if (tf_count >= 0) return;
    int w = 0; tf_count = 0;
    for (int f = 0; f < P_THINGS_COUNT && tf_count < 512; f++) {
        int start = w;
        for (int i = 0; i < P_THINGS[f].n && w < 4096; i++) if (!P_THINGS[f].bip[i]) tf_w[w++] = P_THINGS[f].w[i];
        if (w - start >= 2) { tf_off[tf_count] = start; tf_n[tf_count] = w - start; tf_count++; } else w = start;
    }
}
static int pick_thing_family(st_t *s, const int *idx, int n) {   /* weight n(n-1), as pickFamily */
    int total = 0; for (int i = 0; i < n; i++) { int m = tf_n[idx[i]]; total += m * (m - 1); }
    int r = (int)rand_int(s, (uint32_t)total);
    for (int i = 0; i < n; i++) { int m = tf_n[idx[i]], w = m * (m - 1); if (r < w) { s->bits += log2((double)total / w); return idx[i]; } r -= w; }
    return idx[n - 1];
}
static double build(int target, int bip_cap, uint32_t (*rnd)(void), char *out, size_t cap) {
    st_t s = { 0 }; s.bip_left = bip_cap; s.rnd = rnd;
    static bool fam_used[512];
    memset(fam_used, 0, sizeof fam_used);
    int lines = 0; out[0] = 0;
    char line[400], name[64]; bool she = false, it = false;
    const char *subj, *poss;
#define PUSH() do { size_t _o = strlen(out); snprintf(out + _o, cap - _o, "%s%s", lines ? "  " : "", line); lines++; } while (0)
    bool animals_fit = fit_count(&s, &P_ANIMALS) > 0;
    int subject = animals_fit ? choose_i(&s, 2) : 0;       /* 0 a person, 1 an animal */
    if (subject == 1) { it = true; snprintf(name, sizeof name, "the %s", pick_noun(&s, &P_ANIMALS)); }
    else if (choose_i(&s, 2) == 0) {                        /* the opening pair rhymes on the name */
        const poem_name_rhyme *nr = &P_NAME_RHYMES[choose_i(&s, P_NAME_RHYME_COUNT)];
        snprintf(name, sizeof name, "%s", nr->name); she = nr->sex == 'f';
        use(&s, nr->name);
        rset ur = { 0 };
        line[0] = 0; CAT("%s %s", pick_noun(&s, &P_POEM_INTROS), name); PUSH();
        int form = choose_i(&s, 3);
        line[0] = 0;
        if (form == 0) { CAT("who %s ", pick_noun(&s, &P_POEM_VERBS)); thing(&s, &nr->rhymes, &ur, line, sizeof line); }
        else if (form == 1) { CAT("with "); thing(&s, &nr->rhymes, &ur, line, sizeof line); }
        else {
            char adj[120]; adjectives(&s, adj, sizeof adj);
            const char *rh = nr->rhymes.w[choose_i(&s, nr->rhymes.n)];
            CAT("and %s %s %s", she ? "her" : "his", adj, rh);
        }
        PUSH();
        for (int f = 0; f < P_RHYME_FAMILY_COUNT; f++)     /* the families it rhymed on are not used again */
            for (int a = 0; a < P_RHYME_FAMILIES[f].n && !fam_used[f]; a++)
                for (int b = 0; b < nr->rhymes.n; b++) if (!strcmp(P_RHYME_FAMILIES[f].w[a], nr->rhymes.w[b])) { fam_used[f] = true; break; }
    } else {
        she = choose_i(&s, 2) == 0;
        snprintf(name, sizeof name, "%s", pick_noun(&s, she ? &P_SHE_NAMES : &P_HE_NAMES));
    }
    subj = it ? "it" : she ? "she" : "he"; poss = it ? "its" : she ? "her" : "his";
    /* v1.0.334: each pair rhymes on a family of things from the big lists, and the verbs are the big actions list;
       only the poem's first line may open with a time phrase (the app's buildPoem, js/page.js) */
    things_families();
    static int freef[512]; static bool tf_used[512];
    memset(tf_used, 0, sizeof tf_used);
    while (s.bits < target) {
        int nf = 0; for (int f = 0; f < tf_count; f++) if (!tf_used[f]) freef[nf++] = f;
        if (!nf) for (int f = 0; f < tf_count; f++) freef[nf++] = f;
        int fam = pick_thing_family(&s, freef, nf); tf_used[fam] = true;
        rset ur = { 0 };
        int shape = choose_i(&s, 3);                        /* 0 second, 1 first, 2 neither */
        line[0] = 0;
        if (!lines && choose_i(&s, 2) == 0) CAT("%s ", pick_noun(&s, &P_POEM_STARTS));
        if (shape == 1) CAT("with %s %s ", poss, pick_noun(&s, &P_RELATIVES));
        CAT("%s %s ", lines ? subj : name, pick_free(&s, &P_POEM_ACTIONS));
        things(&s, tf_w + tf_off[fam], tf_n[fam], &ur, line, sizeof line);
        PUSH();
        line[0] = 0;
        CAT("%s ", pick_noun(&s, &P_POEM_JOINERS));
        if (shape == 0) CAT("%s %s ", poss, pick_noun(&s, &P_RELATIVES)); else CAT("%s ", subj);
        CAT("%s ", pick_free(&s, &P_POEM_ACTIONS));
        things(&s, tf_w + tf_off[fam], tf_n[fam], &ur, line, sizeof line);
        PUSH();
    }
    return s.bits;
}
double poem_make(int words, uint32_t (*rnd)(void), char *out, size_t cap) {
    static char cand[2048];
    int target = words / 3 * 4 * 8;                         /* ENTROPY_BYTES * 8 */
    double best = -1;
    for (int attempt = 0; attempt < 300; attempt++) {      /* the fewest bits at or above the target */
        double b = build(target, 0, rnd, cand, sizeof cand);
        if (best < 0 || b < best) { best = b; if (strlen(cand) >= cap) return -1; strcpy(out, cand); }
        if (best <= target * 1.03) break;
    }
    memzero(cand, sizeof cand);
    for (size_t i = 0; out[i]; i++)                         /* a capital at the start and after each gap */
        if ((i == 0 || (i >= 2 && out[i - 1] == ' ' && out[i - 2] == ' ') || out[i - 1] == '\n') && out[i] >= 'a' && out[i] <= 'z') out[i] = (char)(out[i] - 32);
    return best;
}
size_t phrase_normalise(const char *in, char *out, size_t cap) {
    size_t o = 0; bool sp = false;
    for (; *in && o + 1 < cap; in++) {
        unsigned char c = (unsigned char)*in;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v') { sp = o > 0; continue; }
        if (sp) { out[o++] = ' '; sp = false; if (o + 1 >= cap) break; }
        out[o++] = (char)((c >= 'A' && c <= 'Z') ? c + 32 : c);
    }
    out[o] = 0;
    return o;
}
static const uint8_t SALT[] = "hiu-phrase-v1";
void phrase_stretch_begin(phrase_stretch *s, const char *n) {
    _Static_assert(sizeof(PBKDF2_HMAC_SHA256_CTX) <= sizeof s->ctx, "ctx");
    pbkdf2_hmac_sha256_Init((PBKDF2_HMAC_SHA256_CTX *)s->ctx, (const uint8_t *)n, (int)strlen(n), SALT, sizeof SALT - 1, 1);
    s->done = 0;                                            /* Update does every round, as pbkdf2_hmac_sha256() */
}
bool phrase_stretch_step(phrase_stretch *s, uint32_t rounds, int *percent, uint8_t out[32]) {
    uint32_t left = POEM_ROUNDS - s->done, k = rounds < left ? rounds : left;
    if (k) pbkdf2_hmac_sha256_Update((PBKDF2_HMAC_SHA256_CTX *)s->ctx, k);
    s->done += k;
    if (percent) *percent = (int)((uint64_t)s->done * 100 / POEM_ROUNDS);
    if (s->done < POEM_ROUNDS) return false;
    pbkdf2_hmac_sha256_Final((PBKDF2_HMAC_SHA256_CTX *)s->ctx, out);
    memzero(s->ctx, sizeof s->ctx);
    return true;
}
bool phrase_seed_words(const char *text, int words, char *out, size_t cap) {
    char n[2048]; uint8_t k[32]; phrase_stretch st;
    if (!phrase_normalise(text, n, sizeof n)) return false;
    phrase_stretch_begin(&st, n);
    while (!phrase_stretch_step(&st, 20000, NULL, k)) {}
    const char *m = mnemonic_from_data(k, words / 3 * 4);
    bool ok = m && strlen(m) < cap;
    if (ok) strcpy(out, m);
    mnemonic_clear(); memzero(k, sizeof k); memzero(n, sizeof n);
    return ok;
}
