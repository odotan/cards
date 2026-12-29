#include "pin.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "crypto_scrypt_smix.h"
#include "mbedtls/gcm.h"
#include "pbkdf2.h"
#include "sha2.h"
#include "hmac.h"
#include "rand.h"
#include "memzero.h"
#define VERSION 1
#define SALT 16
#define NONCE 12
#define TAG 16
#define HEAD 8
#define INSIDE (PIN_SAFE - 2 - NONCE - TAG)
#define WORDS 300
_Static_assert(HEAD + SALT + NONCE + 32 + TAG + 2 == PIN_LOCK, "the lock's parts");

bool pin_may(const char *s, pin_kind kind) {
    const size_t n = strnlen(s, PIN_MOST + 1); if (n < PIN_LEAST || n > PIN_MOST || (kind == PIN_SIX && n != 6)) return false;
    for (size_t i = 0; i < n; i++) if (!(s[i] >= '0' && s[i] <= '9') && !(kind == PIN_LETTERS && s[i] > ' ' && s[i] < 127)) return false;
    return true;
}
bool pin_plain(const char *s) {
    const size_t n = strlen(s); if (n < 2) return true;
    const int d = s[1] - s[0]; if (d < -1 || d > 1) return false;
    for (size_t i = 2; i < n; i++) if (s[i] - s[i - 1] != d) return false;
    return true;
}

size_t pin_work_bytes(pin_work w) { return (size_t)128 * w.r << w.log2n; }
bool pin_work_sane(pin_work w) { return w.r == 8 && w.log2n >= 6 && w.log2n <= 12 && w.p >= 1 && w.p <= 64; }

/* scrypt (RFC 7914) with one part after the other in the same memory. salt: 16 bytes */
static pin_result slow(const pin_host *h, const char *secret, const uint8_t *salt, pin_work w, uint8_t out[32]) {
    if (!pin_work_sane(w)) return PIN_BROKEN;
    const size_t part = 128 * w.r; uint8_t *const v = h->take(pin_work_bytes(w)), *const b = h->take(part * w.p), *const xy = h->take(256 * w.r + 64); const bool ok = v && b && xy; const int n = (int)strlen(secret);
    if (ok) {
        pbkdf2_hmac_sha256((const uint8_t *)secret, n, salt, SALT, 1, b, (int)(part * w.p));
        for (int i = 0; i < w.p; i++) { crypto_scrypt_smix(b + i * part, w.r, (uint64_t)1 << w.log2n, v, xy); if (h->round) h->round(i + 1, w.p); }
        pbkdf2_hmac_sha256((const uint8_t *)secret, n, b, (int)(part * w.p), 1, out, 32);
    }
    if (v) memzero(v, pin_work_bytes(w)); if (b) memzero(b, part * w.p); if (xy) memzero(xy, 256 * w.r + 64);
    h->give(v); h->give(b); h->give(xy);
    return ok ? PIN_OPEN : PIN_NO_ROOM;
}
pin_work pin_work_fit(const pin_host *h, uint32_t for_ms, size_t spare) {
    static const uint8_t salt[SALT]; pin_work w = { 12, 8, 1 }; uint8_t out[32];
    while (pin_work_bytes(w) > PIN_WORK_MOST) w.log2n--;
    for (; w.log2n >= 6; w.log2n--) {
        void *const a = h->take(pin_work_bytes(w)), *const b = h->take(128 * w.r * 64), *const c = h->take(256 * w.r + 64), *const d = spare ? h->take(spare) : a; if (spare) h->give(d); h->give(a); h->give(b); h->give(c); if (a && b && c && d) break;
    }
    if (w.log2n < 6) return (pin_work){ 0, 0, 0 };
    const uint32_t t = h->ms(); if (slow(h, "000000", salt, w, out) != PIN_OPEN) return (pin_work){ 0, 0, 0 };
    const uint32_t one = h->ms() - t, p = one ? for_ms / one : 64; w.p = (uint8_t)(p < 1 ? 1 : p > 64 ? 64 : p); return w;
}

/* AES-256-GCM: the tag stands right behind what is locked */
static bool shut(const uint8_t key[32], const uint8_t *nonce, const uint8_t *head, size_t hn, const uint8_t *in, size_t n, uint8_t *out) {
    mbedtls_gcm_context g; mbedtls_gcm_init(&g); const bool ok = !mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256) && !mbedtls_gcm_crypt_and_tag(&g, MBEDTLS_GCM_ENCRYPT, n, nonce, NONCE, head, hn, in, out, TAG, out + n);
    mbedtls_gcm_free(&g); return ok;
}
static bool unshut(const uint8_t key[32], const uint8_t *nonce, const uint8_t *head, size_t hn, const uint8_t *in, size_t n, uint8_t *out) {
    mbedtls_gcm_context g; mbedtls_gcm_init(&g); const bool ok = !mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256) && !mbedtls_gcm_auth_decrypt(&g, n, nonce, NONCE, head, hn, in + n, TAG, in, out);
    mbedtls_gcm_free(&g); return ok;
}
static pin_result key_of(const pin_host *h, const char *secret, const uint8_t *salt, pin_work w, bool chip, uint8_t k[32]) {
    const pin_result r = slow(h, secret, salt, w, k); if (r != PIN_OPEN || !chip) return r;
    return h->chip && h->chip(k) ? PIN_OPEN : PIN_BROKEN;
}

bool pin_new_key(uint8_t key[32]) { random_buffer(key, 32); uint8_t any = 0; for (int i = 0; i < 32; i++) any |= key[i]; return any; }
pin_result pin_lock(const pin_host *h, const char *pin, pin_kind kind, pin_work w, const uint8_t key[32], uint8_t l[PIN_LOCK]) {
    if (!pin_may(pin, kind)) return PIN_BROKEN; uint8_t k[32]; memset(l, 0, PIN_LOCK);
    l[0] = 'J'; l[1] = 'P'; l[2] = VERSION; l[3] = (uint8_t)kind; l[4] = w.log2n; l[5] = w.r; l[6] = w.p; l[7] = h->chip != NULL; random_buffer(l + HEAD, SALT + NONCE);
    pin_result r = key_of(h, pin, l + HEAD, w, l[7], k);
    if (r == PIN_OPEN && !shut(k, l + HEAD + SALT, l, HEAD + SALT, key, 32, l + HEAD + SALT + NONCE)) r = PIN_BROKEN;
    memzero(k, sizeof k); if (r != PIN_OPEN) memzero(l, PIN_LOCK); return r;
}
bool pin_lock_kind(const uint8_t l[PIN_LOCK], pin_kind *kind) { if (l[0] != 'J' || l[1] != 'P' || l[2] != VERSION || l[3] > PIN_LETTERS || l[7] > 1) return false; if (kind) *kind = (pin_kind)l[3]; return true; }
pin_result pin_open(const pin_host *h, const char *pin, const uint8_t l[PIN_LOCK], uint8_t key[32]) {
    if (!pin_lock_kind(l, NULL)) return PIN_BROKEN; uint8_t k[32]; pin_result r = key_of(h, pin, l + HEAD, (pin_work){ l[4], l[5], l[6] }, l[7], k);
    if (r == PIN_OPEN && !unshut(k, l + HEAD + SALT, l, HEAD + SALT, l + HEAD + SALT + NONCE, 32, key)) r = PIN_WRONG;
    memzero(k, sizeof k); if (r != PIN_OPEN) memzero(key, 32); return r;
}

/* words and passphrase, one after the other in the same room whatever their length, so that a safe's size says nothing */
static bool pack(uint8_t in[INSIDE], const char *words, const char *pass) { if (strlen(words) >= WORDS || strlen(pass) >= INSIDE - WORDS) return false; memset(in, 0, INSIDE); strcpy((char *)in, words); strcpy((char *)in + WORDS, pass); return true; }
static bool unpack(const uint8_t in[INSIDE], char *words, size_t wcap, char *pass, size_t pcap) {
    const char *const w = (const char *)in, *const p = w + WORDS; const size_t wn = strnlen(w, WORDS), pn = strnlen(p, INSIDE - WORDS); if (wn >= WORDS || pn >= INSIDE - WORDS || !wn || wn >= wcap || pn >= pcap) return false;
    memcpy(words, w, wn + 1); memcpy(pass, p, pn + 1); return true;
}
bool pin_safe_shut(const uint8_t key[32], int place, const char *words, const char *pass, uint8_t s[PIN_SAFE]) {
    uint8_t in[INSIDE]; bool ok = pack(in, words, pass ? pass : ""); s[0] = VERSION; s[1] = (uint8_t)place; random_buffer(s + 2, NONCE);
    ok = ok && shut(key, s + 2, s, 2, in, INSIDE, s + 2 + NONCE); memzero(in, sizeof in); if (!ok) memzero(s, PIN_SAFE); return ok;
}
bool pin_safe_open(const uint8_t key[32], int place, const uint8_t s[PIN_SAFE], char *words, size_t wcap, char *pass, size_t pcap) {
    uint8_t in[INSIDE]; const bool ok = s[0] == VERSION && s[1] == place && unshut(key, s + 2, s, 2, s + 2 + NONCE, INSIDE, in) && unpack(in, words, wcap, pass, pcap);
    memzero(in, sizeof in); if (!ok) { words[0] = 0; pass[0] = 0; } return ok;
}

/* A line of text: JONEMO1 kind log2n r p salt nonce locked, the last three in hex. What stands before the salt, and the salt, is under the seal too */
static const char *const KIND[2] = { "pin", "password" };
static void hex(char *o, const uint8_t *b, size_t n) { static const char d[] = "0123456789abcdef"; for (size_t i = 0; i < n; i++) { o[2 * i] = d[b[i] >> 4]; o[2 * i + 1] = d[b[i] & 15]; } o[2 * n] = 0; }
static bool unhex(uint8_t *b, const char *s, size_t n) { for (size_t i = 0; i < 2 * n; i++) { const char c = s[i]; const int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; if (v < 0) return false; b[i / 2] = (uint8_t)(i & 1 ? b[i / 2] | v : v << 4); } return true; }
static const char *line_of(const char *t) { while (*t == '#') { t = strchr(t, '\n'); if (!t) return ""; t++; } return t; }
bool card_locked(const char *text, card_kind *kind) {
    const char *const t = line_of(text); if (strncmp(t, "JONEMO1 ", 8)) return false;
    for (int k = 0; k < 2; k++) { const size_t n = strlen(KIND[k]); if (!strncmp(t + 8, KIND[k], n) && t[8 + n] == ' ') { if (kind) *kind = (card_kind)k; return true; } }
    return false;
}
pin_result card_shut(const pin_host *h, card_kind kind, const char *secret, pin_work w, const char *words, const char *pass, char *text, size_t cap) {
    uint8_t salt[SALT], nonce[NONCE], in[INSIDE], k[32], *const out = malloc(INSIDE + TAG); char head[80], sx[2 * SALT + 1], nx[2 * NONCE + 1]; if (!out) return PIN_NO_ROOM;
    random_buffer(salt, SALT); random_buffer(nonce, NONCE); hex(sx, salt, SALT); hex(nx, nonce, NONCE); const int hn = snprintf(head, sizeof head, "JONEMO1 %s %d %d %d %s", KIND[kind], w.log2n, w.r, w.p, sx);
    pin_result r = pack(in, words, pass ? pass : "") && cap >= CARD_TEXT ? key_of(h, secret, salt, w, false, k) : PIN_BROKEN;
    if (r == PIN_OPEN && !shut(k, nonce, (const uint8_t *)head, (size_t)hn, in, INSIDE, out)) r = PIN_BROKEN;
    if (r == PIN_OPEN) { const int n = snprintf(text, cap, "# A Jonemo wallet, locked with a %s of its own. It opens on the puck and at jonemo.com: I have a wallet.\n%s %s ", kind ? "password" : "PIN", head, nx); hex(text + n, out, INSIDE + TAG); strcat(text, "\n"); } else if (cap) text[0] = 0;
    memzero(in, sizeof in); memzero(k, sizeof k); free(out); return r;
}
pin_result card_open(const pin_host *h, const char *secret, const char *text, char *words, size_t wcap, char *pass, size_t pcap) {
    card_kind kind; words[0] = pass[0] = 0; if (!card_locked(text, &kind)) return PIN_BROKEN;
    const char *const t = line_of(text), *p = t + 8 + strlen(KIND[kind]) + 1; int q[3]; char *e; for (int i = 0; i < 3; i++) { if (*p < '0' || *p > '9') return PIN_BROKEN; const long v = strtol(p, &e, 10); if (v < 0 || v > 255 || *e != ' ') return PIN_BROKEN; q[i] = (int)v; p = e + 1; }
    const pin_work w = { (uint8_t)q[0], (uint8_t)q[1], (uint8_t)q[2] }; if (!pin_work_sane(w) || strlen(p) < 2 * SALT + 1 + 2 * NONCE + 1 + 2 * (INSIDE + TAG)) return PIN_BROKEN;
    uint8_t salt[SALT], nonce[NONCE], in[INSIDE], k[32], *const b = malloc(INSIDE + TAG); if (!b) return PIN_NO_ROOM; const char *const n = p + 2 * SALT + 1, *const c = n + 2 * NONCE + 1;
    pin_result r = unhex(salt, p, SALT) && n[-1] == ' ' && unhex(nonce, n, NONCE) && c[-1] == ' ' && unhex(b, c, INSIDE + TAG) ? key_of(h, secret, salt, w, false, k) : PIN_BROKEN;
    if (r == PIN_OPEN && !unshut(k, nonce, (const uint8_t *)t, (size_t)(p + 2 * SALT - t), b, INSIDE, in)) r = PIN_WRONG;
    if (r == PIN_OPEN && !unpack(in, words, wcap, pass, pcap)) r = PIN_BROKEN;
    memzero(in, sizeof in); memzero(k, sizeof k); free(b); return r;
}
