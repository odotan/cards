/*
 * xrp.c - XRP payments: read and check one, sign it. js/wallet.js, part 8, makes them.
 *
 * The device never takes over bytes to sign: it reads who gets how much out of a small JSON,
 *   {"i":0,"to":"r..","value":"1250000","fee":"12","seq":5,"last":99000000,"tag":123}
 * and writes the whole transaction itself: a plain payment of XRP from its own address, with no flags. So it can't be a part payment or anything else that isn't on the screen.
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "internal.h"
#include "words_data.h"
#include "ecdsa.h"
#include "secp256k1.h"
#include "sha2.h"
#include "memzero.h"

#define MOST 100000000000000000ull                          /* all the XRP there is, in millionths */
#define ODD_FEE 1000000ull                                  /* 1 XRP; the network asks some 0.00001, and up to 0.1 when it is full */
typedef struct { uint64_t i, value, fee, seq, last, tag; bool tagged; uint8_t to[20]; char to_text[MAX_ADDR]; } xrp_pay;

static bool number(const char *js, const char *key, uint64_t most, uint64_t *v) {
    char t[24]; if (!json_get(js, key, t, sizeof t) || strlen(t) > 18) return false; *v = 0;
    for (const char *p = t; *p; p++) { if (!isdigit((unsigned char)*p)) return false; *v = *v * 10 + (uint64_t)(*p - '0'); } return *v <= most;
}
static bool parse(const uint8_t *d, size_t n, xrp_pay *p, char *err, size_t errlen) {
    char js[300], t[24]; memset(p, 0, sizeof *p); if (n >= sizeof js) goto bad; memcpy(js, d, n); js[n] = 0;
    if (!number(js, "i", 0x7fffffff, &p->i) || !number(js, "value", MOST, &p->value) || !number(js, "fee", MOST, &p->fee) || !p->value || !p->fee || !number(js, "seq", UINT32_MAX, &p->seq) || !number(js, "last", UINT32_MAX, &p->last)) goto bad;
    p->tagged = json_get(js, "tag", t, sizeof t); if ((p->tagged && !number(js, "tag", UINT32_MAX, &p->tag)) || !json_get(js, "to", p->to_text, sizeof p->to_text) || !xrp_hash(p->to_text, p->to)) goto bad;
    return true;
bad:
    if (err) snprintf(err, errlen, "%s", W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return false;
}
static bool key_of(const hd_node *m, uint32_t i, hd_node *k, uint8_t own[20]) { const uint32_t path[5] = { HARD(44), HARD(144), HARD(0), 0, i }; if (!hd_path(m, path, 5, k)) return false; hash160_of(k->pub, own); return true; }
bool xrp_read(const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, char *err, size_t errlen) {
    xrp_pay p; hd_node k; uint8_t own[20]; if (!parse(d, n, &p, err, errlen)) return false; const bool ok = key_of(master, (uint32_t)p.i, &k, own) && memcmp(own, p.to, 20); hd_wipe(&k); if (!ok) { snprintf(err, errlen, "%s", W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return false; }
    s->coin = &COINS[COIN_XRP]; s->n_inputs = s->n_sends = 1; snprintf(s->sends[0].address, MAX_ADDR, "%s", p.to_text); s->sends[0].amount = p.value; s->fee = p.fee; s->total = p.value + p.fee; s->warn_odd_fee = p.fee > ODD_FEE; s->warn_big_fee = !s->warn_odd_fee && p.fee > p.value / 10 && p.fee > 1000;
    s->has_tag = p.tagged; s->tag = (uint32_t)p.tag; return true;
}

static uint8_t *bytes(uint8_t *w, const void *d, size_t n) { memcpy(w, d, n); return w + n; }
static uint8_t *high(uint8_t *w, uint64_t v, int n) { while (n--) *w++ = (uint8_t)(v >> (8 * n)); return w; }
static size_t transaction(const xrp_pay *p, const uint8_t pub[33], const uint8_t own[20], const uint8_t *der, int nder, uint8_t *out) {   /* the same bytes as js/wallet.js xrpBytes; der: the signature, or NULL to sign it */
    uint8_t *w = bytes(out, (const uint8_t[]){ 0x12, 0, 0, 0x24 }, 4); w = high(w, p->seq, 4); if (p->tagged) { *w++ = 0x2e; w = high(w, p->tag, 4); } *w++ = 0x20; *w++ = 0x1b; w = high(w, p->last, 4);
    *w++ = 0x61; w = high(w, p->value | 1ull << 62, 8); *w++ = 0x68; w = high(w, p->fee | 1ull << 62, 8); *w++ = 0x73; *w++ = 33; w = bytes(w, pub, 33); if (der) { *w++ = 0x74; *w++ = (uint8_t)nder; w = bytes(w, der, (size_t)nder); }
    *w++ = 0x81; *w++ = 20; w = bytes(w, own, 20); *w++ = 0x83; *w++ = 20; w = bytes(w, p->to, 20); return (size_t)(w - out);
}
static void half(const uint8_t *d, size_t n, uint8_t out[32]) { uint8_t h[64]; sha512_Raw(d, n, h); memcpy(out, h, 32); }
bool xrp_sign(const uint8_t *d, size_t n, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen) {
    xrp_pay p; hd_node k; uint8_t own[20], b[260], h[32], sig[64], der[80]; if (!parse(d, n, &p, err, errlen)) return false;
    if (!key_of(master, (uint32_t)p.i, &k, own)) { hd_wipe(&k); snprintf(err, errlen, "%s", W_PAYMENT_COULD_NOT_MAKE_KEY_TRANSACTION); return false; }
    memcpy(b, "STX", 4); size_t len = transaction(&p, k.pub, own, NULL, 0, b + 4); half(b, len + 4, h); const bool ok = ecdsa_sign_digest(&secp256k1, k.key, h, sig, NULL, NULL) == 0; memzero(k.key, sizeof k.key);
    if (!ok) { hd_wipe(&k); snprintf(err, errlen, "%s", W_PAYMENT_SIGNING_FAILED); return false; }
    const int nder = ecdsa_sig_to_der(sig, der); memcpy(b, "TXN", 4); len = transaction(&p, k.pub, own, der, nder, b + 4); hd_wipe(&k); half(b, len + 4, h); for (int i = 0; i < 32; i++) snprintf(txid + 2 * i, 3, "%02X", h[i]);
    if (!finish_text(COINS[COIN_XRP].tag, b + 4, len, out, cap)) { snprintf(err, errlen, "%s", W_PAYMENT_SIGNED_TRANSACTION_TOO_LONG_2); return false; } return true;
}
