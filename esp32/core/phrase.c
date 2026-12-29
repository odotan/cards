/*
 * phrase.c - from any words to the seed: the web app's normalisePhrase and stretchPhrase (js/page.js), so the same
 * words give the same wallet on both. Checked against the app by tests/host/story-check.mjs.
 */
#include <string.h>
#include "phrase.h"
#include "pbkdf2.h"
#include "bip39.h"
#include "memzero.h"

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
    uint32_t left = PHRASE_ROUNDS - s->done, k = rounds < left ? rounds : left;
    if (k) pbkdf2_hmac_sha256_Update((PBKDF2_HMAC_SHA256_CTX *)s->ctx, k);
    s->done += k;
    if (percent) *percent = (int)((uint64_t)s->done * 100 / PHRASE_ROUNDS);
    if (s->done < PHRASE_ROUNDS) return false;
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
