/*
 * tron.c - Tron payments, and USDT on it: read and check one, sign it. js/wallet.js, part 9, makes them.
 *
 * The device never takes over bytes to sign: it reads who gets how much out of a small JSON,
 *   {"i":0,"to":"T..","value":"1250000","fee":"268000","ref":"1a2b","hash":"0011223344556677","exp":1798790400000,"time":1798768800000}
 * and for a dollar coin its "token" on Tron, with value in its units, and "limit", the most that its program may burn, and writes the whole transaction itself: a plain payment from its own address,
 * or a call of transfer(to, value) in a program that it knows.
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
#include "sha3.h"
#include "base58.h"
#include "memzero.h"

#define ODD_FEE 200000000ull                                /* 200 TRX; the network asks some 1.1, and up to 30 for a dollar coin */
typedef struct { uint64_t i, value, fee, limit, exp, time; const token *token; uint8_t to[20], at[20], ref[2], hash[8]; char to_text[MAX_ADDR]; } trx_pay;

void tron_hash_of(const uint8_t pub33[33], uint8_t out[20]) { uint8_t full[65], h[32]; ecdsa_uncompress_pubkey(&secp256k1, pub33, full); keccak_256(full + 1, 64, h); memcpy(out, h + 12, 20); }
bool tron_hash(const char *address, uint8_t out[20]) { uint8_t b[21]; if (strlen(address) != 34 || base58_decode_check(address, HASHER_SHA2D, b, sizeof b) != 21 || b[0] != 0x41) return false; memcpy(out, b + 1, 20); return true; }

static bool number(const char *js, const char *key, uint64_t most, uint64_t *v) {
    char t[24]; if (!json_get(js, key, t, sizeof t) || !t[0] || strlen(t) > 18) return false; *v = 0;
    for (const char *p = t; *p; p++) { if (!isdigit((unsigned char)*p)) return false; *v = *v * 10 + (uint64_t)(*p - '0'); } return *v <= most;
}
static bool from_hex(const char *js, const char *key, uint8_t *out, size_t n) {
    char t[24]; if (!json_get(js, key, t, sizeof t) || strlen(t) != 2 * n) return false;
    for (size_t i = 0; i < 2 * n; i++) { const char c = t[i]; if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false; out[i / 2] = (uint8_t)(out[i / 2] << 4 | (c <= '9' ? c - '0' : c - 'a' + 10)); } return true;
}
static bool parse(const uint8_t *d, size_t n, trx_pay *p, char *err, size_t errlen) {
    char js[400], t[MAX_ADDR]; memset(p, 0, sizeof *p); if (n >= sizeof js) goto bad; memcpy(js, d, n); js[n] = 0;
    if (!number(js, "i", 0x7fffffff, &p->i) || !number(js, "value", INT64_MAX, &p->value) || !p->value || !number(js, "fee", INT64_MAX, &p->fee) || !number(js, "exp", INT64_MAX, &p->exp) || !number(js, "time", INT64_MAX, &p->time)) goto bad;
    if (!from_hex(js, "ref", p->ref, 2) || !from_hex(js, "hash", p->hash, 8) || !json_get(js, "to", p->to_text, sizeof p->to_text) || !tron_hash(p->to_text, p->to)) goto bad;
    if (json_get(js, "token", t, sizeof t)) { if (!(p->token = token_of(AC_TRX, t)) || !tron_hash(t, p->at)) { if (err) snprintf(err, errlen, "%s", W_PAYMENT_UNKNOWN_TOKEN); return false; } if (!number(js, "limit", INT64_MAX, &p->limit) || !p->limit || p->limit > p->fee) goto bad; }
    return true;
bad:
    if (err) snprintf(err, errlen, "%s", W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return false;
}
static bool key_of(const hd_node *m, uint32_t i, hd_node *k, uint8_t own[20]) { const uint32_t path[5] = { HARD(44), HARD(195), HARD(0), 0, i }; if (!hd_path(m, path, 5, k)) return false; tron_hash_of(k->pub, own); return true; }
bool tron_read(const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, char *err, size_t errlen) {
    trx_pay p; hd_node k; uint8_t own[20]; if (!parse(d, n, &p, err, errlen)) return false; const bool ok = key_of(master, (uint32_t)p.i, &k, own) && memcmp(own, p.to, 20); hd_wipe(&k); if (!ok) { snprintf(err, errlen, "%s", W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return false; }
    s->coin = &COINS[COIN_TRX]; s->n_inputs = s->n_sends = 1; snprintf(s->sends[0].address, MAX_ADDR, "%s", p.to_text); s->sends[0].amount = p.value; s->fee = p.fee; s->token = p.token; s->fee_most = p.token; s->fee_about = !p.token; s->total = p.token ? 0 : p.value + p.fee; s->warn_odd_fee = p.fee > ODD_FEE; s->warn_big_fee = !p.token && !s->warn_odd_fee && p.fee > p.value / 10 && p.fee > 1500000; return true;
}

static uint8_t *bytes(uint8_t *w, const void *d, size_t n) { memcpy(w, d, n); return w + n; }
static uint8_t *varint(uint8_t *w, uint64_t v) { for (; v > 127; v >>= 7) *w++ = (uint8_t)(v | 128); *w++ = (uint8_t)v; return w; }
static uint8_t *field(uint8_t *w, uint8_t tag, const void *d, size_t n) { *w++ = tag; w = varint(w, n); return bytes(w, d, n); }
static uint8_t *who(uint8_t *w, uint8_t tag, const uint8_t h[20]) { *w++ = tag; *w++ = 21; *w++ = 0x41; return bytes(w, h, 20); }
static size_t transaction(const trx_pay *p, const uint8_t own[20], uint8_t *out) {   /* the same bytes as js/wallet.js tronBytes */
    static const char PLAIN[] = "type.googleapis.com/protocol.TransferContract", CALL[] = "type.googleapis.com/protocol.TriggerSmartContract"; uint8_t in[120], any[190], c[200], *w = who(in, 0x0a, own);
    if (p->token) { uint8_t call[68] = { 0xa9, 0x05, 0x9c, 0xbb }; memcpy(call + 16, p->to, 20); for (int i = 0; i < 8; i++) call[67 - i] = (uint8_t)(p->value >> (8 * i)); w = who(w, 0x12, p->at); w = field(w, 0x22, call, sizeof call); }
    else { w = who(w, 0x12, p->to); *w++ = 0x18; w = varint(w, p->value); }
    uint8_t *a = p->token ? field(any, 0x0a, CALL, sizeof CALL - 1) : field(any, 0x0a, PLAIN, sizeof PLAIN - 1); a = field(a, 0x12, in, (size_t)(w - in));
    w = c; *w++ = 0x08; *w++ = p->token ? 31 : 1; w = field(w, 0x12, any, (size_t)(a - any)); uint8_t *o = field(out, 0x0a, p->ref, 2); o = field(o, 0x22, p->hash, 8); *o++ = 0x40; o = varint(o, p->exp); o = field(o, 0x5a, c, (size_t)(w - c)); *o++ = 0x70; o = varint(o, p->time);
    if (p->token) { *o++ = 0x90; *o++ = 0x01; o = varint(o, p->limit); } return (size_t)(o - out);
}
bool tron_sign(const uint8_t *d, size_t n, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen) {
    trx_pay p; hd_node k; uint8_t own[20], raw[260], all[340], h[32], sig[65]; if (!parse(d, n, &p, err, errlen)) return false;
    if (!key_of(master, (uint32_t)p.i, &k, own)) { hd_wipe(&k); snprintf(err, errlen, "%s", W_PAYMENT_COULD_NOT_MAKE_KEY_TRANSACTION); return false; }
    const size_t len = transaction(&p, own, raw); sha256_Raw(raw, len, h); const bool ok = ecdsa_sign_digest(&secp256k1, k.key, h, sig, sig + 64, NULL) == 0; hd_wipe(&k); sig[64] += 27;
    if (!ok) { snprintf(err, errlen, "%s", W_PAYMENT_SIGNING_FAILED); return false; } for (int i = 0; i < 32; i++) snprintf(txid + 2 * i, 3, "%02x", h[i]);
    uint8_t *w = field(all, 0x0a, raw, len); w = field(w, 0x12, sig, 65);
    if (!finish_text(COINS[COIN_TRX].tag, all, (size_t)(w - all), out, cap)) { snprintf(err, errlen, "%s", W_PAYMENT_SIGNED_TRANSACTION_TOO_LONG_2); return false; } return true;
}
