/*
 * payment.c - read, check and sign the app's payments (CARDS:SIGN1), give back CARDS:TX1.
 *
 * Bitcoin-style coins: the payment is a PSBT (version 0), as js/wallet.js buildUtxoPayment makes it.
 *   Bitcoin spends native segwit (P2WPKH, BIP-143 signatures); Litecoin, Dogecoin and Dash spend
 *   P2PKH with the whole earlier transaction attached (checked against its id).
 * Ethereum: a small JSON, signed as an EIP-1559 transaction (type 2), as js/wallet.js signPayment.
 * Solana: solana.c.
 *
 * Every line shown on the puck is worked out from the payment itself and this seed, never from
 * anything the online device says about it. Signatures are RFC 6979 (deterministic, low S), so the
 * puck gives byte-for-byte the same signed payment as the app does (tests/host checks this).
 */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define SLOW_MEM EXT_RAM_BSS_ATTR                      /* the outside memory: the Wi-Fi needs the chip's own */
#else
#define SLOW_MEM
#endif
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
#include "ripemd160.h"
#include "base58.h"
#include "segwit_addr.h"
#include "memzero.h"

#define ERR(...) do { if (err && errlen) snprintf(err, errlen, __VA_ARGS__); goto fail; } while (0)

/* ---------------- byte reader ---------------- */
typedef struct { const uint8_t *p, *end; bool bad; } rd;

static const uint8_t *take(rd *r, size_t n) {
    if (r->bad || (size_t)(r->end - r->p) < n) { r->bad = true; return NULL; }
    const uint8_t *q = r->p; r->p += n; return q;
}
static uint64_t le(const uint8_t *q, int n) { uint64_t v = 0; for (int i = n - 1; i >= 0; i--) v = (v << 8) | q[i]; return v; }
static uint64_t rd_le(rd *r, int n) { const uint8_t *q = take(r, n); return q ? le(q, n) : 0; }
static uint64_t rd_var(rd *r) {
    const uint8_t *q = take(r, 1); if (!q) return 0;
    if (*q < 0xfd) return *q;
    return rd_le(r, *q == 0xfd ? 2 : *q == 0xfe ? 4 : 8);
}

/* ---------------- byte writer ---------------- */
typedef struct { uint8_t *p; size_t n, cap; bool bad; } wr;
static void put(wr *w, const void *d, size_t n) {
    if (w->bad || w->n + n > w->cap) { w->bad = true; return; }
    memcpy(w->p + w->n, d, n); w->n += n;
}
static void put_le(wr *w, uint64_t v, int n) { uint8_t b[8]; for (int i = 0; i < n; i++) b[i] = (uint8_t)(v >> (8 * i)); put(w, b, n); }
static void put_var(wr *w, uint64_t v) {
    if (v < 0xfd) { uint8_t b = (uint8_t)v; put(w, &b, 1); }
    else if (v <= 0xffff) { uint8_t b = 0xfd; put(w, &b, 1); put_le(w, v, 2); }
    else { uint8_t b = 0xfe; put(w, &b, 1); put_le(w, v, 4); }
}

/* ---------------- transactions ---------------- */
typedef struct { const uint8_t *prev; uint32_t vout, seq; const uint8_t *script; size_t slen; } tx_in;
typedef struct { uint64_t value; const uint8_t *script; size_t slen; } tx_out;
typedef struct { uint32_t version, locktime; int nin, nout; tx_in in[MAX_IO]; tx_out out[MAX_IO]; } tx_t;

/* Parse a transaction; with or without segwit data (the witnesses are skipped). */
static bool tx_parse(const uint8_t *b, size_t n, tx_t *t, bool many) {
    rd r = { b, b + n, false };
    t->version = (uint32_t)rd_le(&r, 4);
    uint64_t nin = rd_var(&r);
    bool segwit = false;
    if (nin == 0) {                                     /* segwit marker 0x00 0x01 */
        const uint8_t *f = take(&r, 1);
        if (!f || *f != 1) return false;
        segwit = true;
        nin = rd_var(&r);
    }
    int maxio = many ? 100000 : MAX_IO;
    if (nin == 0 || nin > (uint64_t)maxio) return false;
    t->nin = (int)nin;
    for (uint64_t i = 0; i < nin; i++) {
        tx_in in;
        in.prev = take(&r, 32);
        in.vout = (uint32_t)rd_le(&r, 4);
        in.slen = (size_t)rd_var(&r);
        in.script = take(&r, in.slen);
        in.seq = (uint32_t)rd_le(&r, 4);
        if (i < MAX_IO) t->in[i] = in;
    }
    uint64_t nout = rd_var(&r);
    if (nout == 0 || nout > (uint64_t)maxio) return false;
    t->nout = (int)nout;
    for (uint64_t i = 0; i < nout; i++) {
        tx_out o;
        o.value = rd_le(&r, 8);
        o.slen = (size_t)rd_var(&r);
        o.script = take(&r, o.slen);
        if (i < MAX_IO) t->out[i] = o;
    }
    if (segwit) for (uint64_t i = 0; i < nin; i++) {
        uint64_t items = rd_var(&r);
        for (uint64_t k = 0; k < items && !r.bad; k++) take(&r, (size_t)rd_var(&r));
    }
    t->locktime = (uint32_t)rd_le(&r, 4);
    return !r.bad && r.p == r.end;
}

static void dsha(const uint8_t *d, size_t n, uint8_t out[32]) { uint8_t h[32]; sha256_Raw(d, n, h); sha256_Raw(h, 32, out); }
static void hash160(const uint8_t *in, size_t n, uint8_t out[20]) { uint8_t h[32]; sha256_Raw(in, n, h); ripemd160(h, 32, out); }

/* The id of an earlier transaction (in its internal byte order), from its bytes without segwit data.
   Works on any size of transaction: it hashes as it reads. */
static bool prev_txid(const uint8_t *b, size_t n, uint8_t id[32], uint32_t vout, uint64_t *amount, const uint8_t **script, size_t *slen) {
    rd r = { b, b + n, false };
    SHA256_CTX c; sha256_Init(&c);
    const uint8_t *ver = take(&r, 4); if (!ver) return false;
    sha256_Update(&c, ver, 4);
    const uint8_t *mark = r.p;
    uint64_t nin = rd_var(&r); bool segwit = false;
    if (nin == 0) { const uint8_t *f = take(&r, 1); if (!f || *f != 1) return false; segwit = true; mark = r.p; nin = rd_var(&r); }
    const uint8_t *body = mark;
    for (uint64_t i = 0; i < nin && !r.bad; i++) { take(&r, 36); take(&r, (size_t)rd_var(&r)); take(&r, 4); }
    uint64_t nout = rd_var(&r);
    bool found = false;
    for (uint64_t i = 0; i < nout && !r.bad; i++) {
        uint64_t v = rd_le(&r, 8); size_t l = (size_t)rd_var(&r); const uint8_t *s = take(&r, l);
        if (i == vout) { *amount = v; *script = s; *slen = l; found = true; }
    }
    if (r.bad) return false;
    sha256_Update(&c, body, (size_t)(r.p - body));
    if (segwit) for (uint64_t i = 0; i < nin && !r.bad; i++) {
        uint64_t items = rd_var(&r);
        for (uint64_t k = 0; k < items && !r.bad; k++) take(&r, (size_t)rd_var(&r));
    }
    const uint8_t *lt = take(&r, 4);
    if (!lt || r.p != r.end) return false;
    sha256_Update(&c, lt, 4);
    uint8_t h[32]; sha256_Final(&c, h); sha256_Raw(h, 32, id);
    return found;
}

/* ---------------- PSBT (version 0) ---------------- */
#define MAX_DER 4
typedef struct { const uint8_t *pub; uint32_t fp; uint32_t path[8]; int plen; } derivation;
typedef struct {
    bool has_w, has_nw;
    uint64_t w_amount; const uint8_t *w_script; size_t w_slen;
    const uint8_t *nw; size_t nw_len;
    int nder; derivation der[MAX_DER];
} psbt_in;
typedef struct { int nder; derivation der[MAX_DER]; } psbt_out;
typedef struct { tx_t tx; psbt_in in[MAX_IO]; psbt_out out[MAX_IO]; } psbt_t;

static bool read_der(const uint8_t *key, size_t klen, const uint8_t *val, size_t vlen, derivation *d) {
    if (klen != 34 || vlen < 4 || (vlen - 4) % 4 || (vlen - 4) / 4 > 8) return false;
    d->pub = key + 1;
    d->fp = ((uint32_t)val[0] << 24) | ((uint32_t)val[1] << 16) | ((uint32_t)val[2] << 8) | val[3];
    d->plen = (int)((vlen - 4) / 4);
    for (int i = 0; i < d->plen; i++) d->path[i] = (uint32_t)le(val + 4 + 4 * i, 4);
    return true;
}

static bool psbt_parse(const uint8_t *b, size_t n, psbt_t *p) {
    memset(p, 0, sizeof(*p));
    rd r = { b, b + n, false };
    const uint8_t *m = take(&r, 5);
    if (!m || memcmp(m, "psbt\xff", 5)) return false;
    bool have_tx = false;
    for (;;) {                                           /* global map */
        size_t kl = (size_t)rd_var(&r); if (r.bad) return false;
        if (!kl) break;
        const uint8_t *k = take(&r, kl); size_t vl = (size_t)rd_var(&r); const uint8_t *v = take(&r, vl);
        if (r.bad) return false;
        if (k[0] == 0x00 && kl == 1) { if (!tx_parse(v, vl, &p->tx, false)) return false; have_tx = true; }
        if (k[0] == 0xFB && kl == 1 && vl == 4 && le(v, 4) != 0) return false;   /* only PSBT version 0 */
    }
    if (!have_tx) return false;
    for (int i = 0; i < p->tx.nin; i++) {
        if (p->tx.in[i].slen) return false;              /* an unsigned transaction has empty scripts */
        for (;;) {
            size_t kl = (size_t)rd_var(&r); if (r.bad) return false;
            if (!kl) break;
            const uint8_t *k = take(&r, kl); size_t vl = (size_t)rd_var(&r); const uint8_t *v = take(&r, vl);
            if (r.bad) return false;
            psbt_in *in = &p->in[i];
            if (k[0] == 0x00 && kl == 1) { in->has_nw = true; in->nw = v; in->nw_len = vl; }
            else if (k[0] == 0x01 && kl == 1) {
                rd q = { v, v + vl, false };
                in->w_amount = rd_le(&q, 8); in->w_slen = (size_t)rd_var(&q); in->w_script = take(&q, in->w_slen);
                if (q.bad) return false;
                in->has_w = true;
            } else if (k[0] == 0x06 && in->nder < MAX_DER) { if (read_der(k, kl, v, vl, &in->der[in->nder])) in->nder++; }
            else if (k[0] == 0x03 && kl == 1) { if (vl != 4 || le(v, 4) != 1) return false; }   /* SIGHASH_ALL only */
        }
    }
    for (int i = 0; i < p->tx.nout; i++) {
        for (;;) {
            size_t kl = (size_t)rd_var(&r); if (r.bad) return false;
            if (!kl) break;
            const uint8_t *k = take(&r, kl); size_t vl = (size_t)rd_var(&r); const uint8_t *v = take(&r, vl);
            if (r.bad) return false;
            psbt_out *o = &p->out[i];
            if (k[0] == 0x02 && o->nder < MAX_DER) { if (read_der(k, kl, v, vl, &o->der[o->nder])) o->nder++; }
        }
    }
    return true;
}

/* Is this derivation a key of this seed, under this coin's own account (receive or change chain)?
   On success the key is put in out. */
static bool own_key(const hd_node *master, const coin_info *c, const derivation *d, hd_node *out) {
    if (d->fp != hd_fingerprint(master) || d->plen != 5) return false;
    for (int i = 0; i < 3; i++) if (d->path[i] != c->account[i]) return false;
    if (d->path[3] > 1 || (d->path[4] & 0x80000000u)) return false;
    hd_node k;
    if (!hd_path(master, d->path, 5, &k)) return false;
    bool ok = memcmp(k.pub, d->pub, 33) == 0;
    if (ok && out) *out = k;
    hd_wipe(&k);
    return ok;
}

static size_t own_script(const coin_info *c, const uint8_t pub[33], uint8_t s[25]) {
    uint8_t h[20]; hash160(pub, 33, h);
    if (c->script == SCRIPT_P2WPKH) { s[0] = 0x00; s[1] = 0x14; memcpy(s + 2, h, 20); return 22; }
    s[0] = 0x76; s[1] = 0xa9; s[2] = 0x14; memcpy(s + 3, h, 20); s[23] = 0x88; s[24] = 0xac; return 25;
}

/* The address an output script pays, in this coin's own address style. */
static bool script_address(const coin_info *c, const uint8_t *s, size_t n, char *out, size_t cap) {
    uint8_t b[21];
    if (cap < 92) return false;
    if (n == 22 && s[0] == 0x00 && s[1] == 0x14) return segwit_addr_encode(out, c->hrp, 0, s + 2, 20) == 1;
    if (n == 34 && s[0] == 0x00 && s[1] == 0x20) return segwit_addr_encode(out, c->hrp, 0, s + 2, 32) == 1;
    if (n == 34 && s[0] == 0x51 && s[1] == 0x20) return segwit_addr_encode(out, c->hrp, 1, s + 2, 32) == 1;
    if (n == 25 && s[0] == 0x76 && s[1] == 0xa9 && s[2] == 0x14 && s[23] == 0x88 && s[24] == 0xac) {
        b[0] = c->p2pkh; memcpy(b + 1, s + 3, 20); return base58_encode_check(b, 21, HASHER_SHA2D, out, cap) > 0;
    }
    if (n == 23 && s[0] == 0xa9 && s[1] == 0x14 && s[22] == 0x87) {
        b[0] = c->p2sh; memcpy(b + 1, s + 2, 20); return base58_encode_check(b, 21, HASHER_SHA2D, out, cap) > 0;
    }
    return false;
}

/* Split CARDS:SIGN1:<COIN>:<data>; returns the decoded data (malloc'd) and its coin. */
uint8_t *split_text(const char *text, const char *kind, const coin_info **coin, size_t *len, char *err, size_t errlen) {
    char tag[8] = { 0 };
    const char *p = text;
    while (*p && isspace((unsigned char)*p)) p++;
    size_t kl = strlen(kind);
    if (strncasecmp(p, "CARDS:", 6) || strncasecmp(p + 6, kind, kl) || p[6 + kl] != ':') {
        if (err) snprintf(err, errlen, W_PAYMENT_NOT_TRANSACTION_SIGN_FROM);
        return NULL;
    }
    p += 7 + kl;
    const char *c = strchr(p, ':');
    if (!c || c - p >= (long)sizeof(tag)) { if (err) snprintf(err, errlen, W_PAYMENT_TRANSACTION_HAS_NO_COIN); return NULL; }
    memcpy(tag, p, (size_t)(c - p));
    *coin = coin_by_tag(tag);
    if (!*coin) { if (err) snprintf(err, errlen, W_PAYMENT_JONEMO_CANNOT_SIGN_COIN_YET, tag); return NULL; }
    const char *d = c + 1;
    size_t dl = strlen(d);
    while (dl && isspace((unsigned char)d[dl - 1])) dl--;
    uint8_t *buf = malloc(dl * 5 / 8 + 8);
    if (!buf) { if (err) snprintf(err, errlen, W_PAYMENT_NOT_ENOUGH_MEMORY_TRANSACTION); return NULL; }
    int n = b32_decode(d, dl, buf, dl * 5 / 8 + 8);
    if (n <= 0) { free(buf); if (err) snprintf(err, errlen, W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return NULL; }
    *len = (size_t)n;
    return buf;
}

/* ---------------- big numbers for Ethereum (32 bytes, big-endian) ---------------- */
typedef struct { uint8_t b[32]; } u256;
static bool u256_dec(const char *s, u256 *o) {
    memset(o, 0, sizeof(*o));
    if (!*s) return false;
    for (; *s; s++) {
        if (!isdigit((unsigned char)*s)) return false;
        unsigned carry = (unsigned)(*s - '0');
        for (int i = 31; i >= 0; i--) { unsigned v = o->b[i] * 10u + carry; o->b[i] = v & 0xff; carry = v >> 8; }
        if (carry) return false;
    }
    return true;
}
static void u256_add(u256 *a, const u256 *b) {
    unsigned c = 0; for (int i = 31; i >= 0; i--) { unsigned v = a->b[i] + b->b[i] + c; a->b[i] = v & 0xff; c = v >> 8; }
}
static bool u256_mul(const u256 *a, const u256 *b, u256 *o) {
    uint32_t t[64] = { 0 };
    for (int i = 0; i < 32; i++) for (int j = 0; j < 32; j++) t[i + j + 1] += (uint32_t)a->b[i] * b->b[j];
    for (int k = 63; k > 0; k--) { t[k - 1] += t[k] >> 8; t[k] &= 0xff; }
    for (int k = 0; k < 32; k++) if (t[k]) return false;
    for (int k = 0; k < 32; k++) o->b[k] = (uint8_t)t[32 + k];
    return true;
}
/* Units to text with this many decimals: 1500000000000000 wei, 18 -> "0.0015" */
static void u256_format(const u256 *v, int decimals, char *out, size_t cap) {
    char digits[80]; int n = 0; u256 x = *v;
    for (;;) {
        unsigned rem = 0; bool zero = true;
        for (int i = 0; i < 32; i++) { unsigned cur = (rem << 8) | x.b[i]; x.b[i] = (uint8_t)(cur / 10); rem = cur % 10; if (x.b[i]) zero = false; }
        digits[n++] = (char)('0' + rem);
        if (zero) break;
    }
    while (n <= decimals) digits[n++] = '0';
    char s[100]; int o = 0;
    for (int i = n - 1; i >= decimals; i--) s[o++] = digits[i];
    int last = 0; for (int i = 0; i < decimals; i++) if (digits[i] != '0') { last = decimals - i; break; }
    if (last) { s[o++] = '.'; for (int i = decimals - 1; i >= decimals - last; i--) s[o++] = digits[i]; }
    s[o] = 0;
    size_t l = (size_t)o < cap - 1 ? (size_t)o : cap - 1;
    memcpy(out, s, l); out[l] = 0;
}
static size_t u256_min(const u256 *v, const uint8_t **p) {   /* minimal big-endian bytes */
    int i = 0; while (i < 32 && !v->b[i]) i++;
    *p = v->b + i; return (size_t)(32 - i);
}

/* RLP (Ethereum's packing of values and lists) */
static void rlp_bytes(wr *w, const uint8_t *d, size_t n) {
    uint8_t h[4];
    if (n == 1 && d[0] < 0x80) { put(w, d, 1); return; }
    if (n < 56) { h[0] = (uint8_t)(0x80 + n); put(w, h, 1); }
    else if (n < 256) { h[0] = 0xb8; h[1] = (uint8_t)n; put(w, h, 2); }
    else { h[0] = 0xb9; h[1] = (uint8_t)(n >> 8); h[2] = (uint8_t)n; put(w, h, 3); }
    put(w, d, n);
}
static void rlp_list_head(wr *w, size_t n) {
    uint8_t h[3];
    if (n < 56) { h[0] = (uint8_t)(0xc0 + n); put(w, h, 1); }
    else if (n < 256) { h[0] = 0xf8; h[1] = (uint8_t)n; put(w, h, 2); }
    else { h[0] = 0xf9; h[1] = (uint8_t)(n >> 8); h[2] = (uint8_t)n; put(w, h, 3); }
}
static void rlp_u256(wr *w, const u256 *v) { const uint8_t *p; size_t n = u256_min(v, &p); rlp_bytes(w, p, n); }
static void rlp_u64(wr *w, uint64_t v) { u256 x; memset(&x, 0, sizeof(x)); for (int i = 0; i < 8; i++) x.b[31 - i] = (uint8_t)(v >> (8 * i)); rlp_u256(w, &x); }

/* The app's Ethereum payment: {"i":0,"chainId":1,"nonce":3,"prio":"..","maxFee":"..","gas":"21000","to":"0x..","value":".."} */
typedef struct { uint64_t i, chain, nonce; u256 prio, maxfee, gas, value; uint8_t to[20], token[20]; char to_text[43], token_text[43]; } eth_pay;   /* with "token" in it, a dollar coin: value is in its units, and the network's message is made here, a call of its program */

bool json_get(const char *js, const char *key, char *out, size_t cap) {
    char pat[24]; snprintf(pat, sizeof(pat), "\"%s\"", key);
    const char *p = strstr(js, pat);
    if (!p) return false;
    p += strlen(pat);
    while (isspace((unsigned char)*p)) p++;
    if (*p++ != ':') return false;
    while (isspace((unsigned char)*p)) p++;
    size_t o = 0;
    if (*p == '"') { p++; while (*p && *p != '"' && o < cap - 1) out[o++] = *p++; if (*p != '"') return false; }
    else while (*p && (isdigit((unsigned char)*p)) && o < cap - 1) out[o++] = *p++;
    out[o] = 0;
    return o > 0;
}
static bool parse_eth(const uint8_t *d, size_t n, eth_pay *e, char *err, size_t errlen) {
    char js[512], v[96];
    if (n >= sizeof(js)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_TOO_LONG);
    memcpy(js, d, n); js[n] = 0;
    memset(e, 0, sizeof(*e));
    u256 t;
    if (!json_get(js, "i", v, sizeof v) || !u256_dec(v, &t)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO);
    e->i = strtoull(v, NULL, 10);
    if (!json_get(js, "chainId", v, sizeof v)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_2);
    e->chain = strtoull(v, NULL, 10);
    if (!json_get(js, "nonce", v, sizeof v) || !u256_dec(v, &t)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_3);
    e->nonce = strtoull(v, NULL, 10);
    if (!json_get(js, "prio", v, sizeof v) || !u256_dec(v, &e->prio)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_4);
    if (!json_get(js, "maxFee", v, sizeof v) || !u256_dec(v, &e->maxfee)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_5);
    if (!json_get(js, "gas", v, sizeof v) || !u256_dec(v, &e->gas)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_6);
    if (!json_get(js, "value", v, sizeof v) || !u256_dec(v, &e->value)) ERR(W_PAYMENT_ETHEREUM_TRANSACTION_HAS_NO_7);
    if (!json_get(js, "to", v, sizeof v) || strlen(v) != 42 || v[0] != '0' || (v[1] != 'x' && v[1] != 'X')) ERR(W_PAYMENT_NOT_ETHEREUM_ADDRESS);
    bool upper = false, lower = false;
    for (int k = 0; k < 20; k++) {
        char hx[3] = { v[2 + 2 * k], v[3 + 2 * k], 0 };
        for (int q = 0; q < 2; q++) { if (!isxdigit((unsigned char)hx[q])) ERR(W_PAYMENT_NOT_ETHEREUM_ADDRESS); if (isupper((unsigned char)hx[q])) upper = true; if (islower((unsigned char)hx[q])) lower = true; }
        e->to[k] = (uint8_t)strtoul(hx, NULL, 16);
    }
    eth_checksum_address(e->to, e->to_text);
    if (upper && lower && strcmp(v + 2, e->to_text + 2)) ERR(W_PAYMENT_ETHEREUM_ADDRESS_HAS_TYPO);
    if (json_get(js, "token", v, sizeof v)) { const network *const q = network_of(e->chain); const token *const t = q ? token_of(q->coin, v) : NULL; if (!t) ERR(W_PAYMENT_UNKNOWN_TOKEN); snprintf(e->token_text, sizeof e->token_text, "%s", v); for (int k = 0; k < 20; k++) { const char hx[3] = { v[2 + 2 * k], v[3 + 2 * k], 0 }; e->token[k] = (uint8_t)strtoul(hx, NULL, 16); } }
    return true;
fail:
    return false;
}
static void eth_fields(wr *w, const eth_pay *e) {        /* [chainId, nonce, tip, maxFee, gas, to, value, data, accessList] */
    rlp_u64(w, e->chain); rlp_u64(w, e->nonce);
    rlp_u256(w, &e->prio); rlp_u256(w, &e->maxfee); rlp_u256(w, &e->gas);
    if (e->token_text[0]) {                                 /* to the coin's program, no ether, and as data: transfer(to, value) */
        uint8_t d[68] = { 0xa9, 0x05, 0x9c, 0xbb }; memcpy(d + 16, e->to, 20); memcpy(d + 36, e->value.b, 32); const u256 none = { 0 }; const uint8_t no_list = 0xc0; rlp_bytes(w, e->token, 20); rlp_u256(w, &none); rlp_bytes(w, d, sizeof d); put(w, &no_list, 1); return;
    }
    rlp_bytes(w, e->to, 20); rlp_u256(w, &e->value);
    uint8_t empty_bytes = 0x80, empty_list = 0xc0; put(w, &empty_bytes, 1); put(w, &empty_list, 1);
}

/* ---------------- read ---------------- */

static bool read_eth(const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, eth_pay *e, hd_node *key, char *err, size_t errlen) {
    if (!parse_eth(d, n, e, err, errlen)) return false;
    if (!(s->net = network_of(e->chain))) ERR(W_PAYMENT_ANOTHER_NETWORK, (int)e->chain);
    if (e->i > 0x7fffffff) ERR(W_PAYMENT_TRANSACTION_USES_ADDRESS);
    uint32_t path[5] = { COINS[COIN_ETH].account[0], COINS[COIN_ETH].account[1], COINS[COIN_ETH].account[2], 0, (uint32_t)e->i };
    hd_node k;
    if (!hd_path(master, path, 5, &k)) ERR(W_PAYMENT_COULD_NOT_MAKE_KEY_TRANSACTION);
    u256 fee, total;
    if (!u256_mul(&e->gas, &e->maxfee, &fee)) ERR(W_PAYMENT_TRANSACTIONS_FEE_TOO_BIG_REAL);
    total = fee; u256_add(&total, &e->value);
    s->coin = &COINS[COIN_ETH];
    s->n_inputs = 1;
    s->eth_index = (uint32_t)e->i;
    eth_address_of(k.pub, s->eth_from);
    snprintf(s->eth_to, sizeof s->eth_to, "%s", e->to_text);
    s->token = e->token_text[0] ? token_of(s->net->coin, e->token_text) : NULL; s->fee_about = s->net->more;
    u256_format(&e->value, s->token ? s->token->decimals : 18, s->eth_value, sizeof s->eth_value);
    u256_format(&fee, 18, s->eth_fee_max, sizeof s->eth_fee_max);
    s->n_sends = 1;
    snprintf(s->sends[0].address, MAX_ADDR, "%s", e->to_text);
    if (key) *key = k;
    hd_wipe(&k);
    return true;
fail:
    return false;
}

/* A signature of a segwit coin says how much that coin holds, but nothing of the others beside it. So with several coins a dishonest sender could ask twice for the same payment, each time with another one of
   the amounts too low, take from each the signatures that count, and what was hidden goes to the miners. A hidden amount never shows in one request alone, but it does in two: the payment is the same, and its amounts
   are not. So what was signed is written down, as two short hashes a payment, the newest SIGNED_N of them, also over a restart. With one coin there is nothing to hide: its own signature would be worthless. */
#define SIGNED_N 128
typedef struct { uint8_t tx[8], sums[8]; } signed_t;
static SLOW_MEM signed_t signed_[SIGNED_N]; static bool signed_here; static payment_kept_fn signed_load, signed_save;
void payment_memory(payment_kept_fn load, payment_kept_fn save) { signed_load = load; signed_save = save; signed_here = false; }
static void add_num(SHA256_CTX *x, uint64_t v, int n) { uint8_t b[8]; wr w = { b, 0, sizeof b, false }; put_le(&w, v, n); sha256_Update(x, b, w.n); }
static bool signed_of(const coin_info *c, const psbt_t *p, signed_t *q) {   /* false: one that can hide nothing */
    const tx_t *t = &p->tx; if (c->script != SCRIPT_P2WPKH || t->nin < 2) return false; uint8_t h[32]; SHA256_CTX a, s; sha256_Init(&a); sha256_Init(&s);
        add_num(&a, t->version, 4); add_num(&a, t->locktime, 4); add_num(&a, (uint64_t)t->nin, 4); for (int i = 0; i < t->nin; i++) { sha256_Update(&a, t->in[i].prev, 32); add_num(&a, t->in[i].vout, 4); add_num(&a, t->in[i].seq, 4); add_num(&s, p->in[i].w_amount, 8); }
    for (int i = 0; i < t->nout; i++) { add_num(&a, t->out[i].value, 8); add_num(&a, t->out[i].slen, 4); sha256_Update(&a, t->out[i].script, t->out[i].slen); }
    sha256_Final(&a, h); memcpy(q->tx, h, 8); sha256_Final(&s, h); memcpy(q->sums, h, 8); return true;
}
static int signed_before(const signed_t *q) {               /* 0: never; 1: the very same; -1: the same payment with other amounts */
    if (!signed_here) { memset(signed_, 0, sizeof signed_); if (signed_load) signed_load(signed_, sizeof signed_); signed_here = true; }
    for (int i = 0; i < SIGNED_N; i++) if (!memcmp(signed_[i].tx, q->tx, 8)) return memcmp(signed_[i].sums, q->sums, 8) ? -1 : 1; return 0;
}
static void signed_now(const signed_t *q) { memmove(signed_ + 1, signed_, sizeof signed_ - sizeof *signed_); signed_[0] = *q; if (signed_save) signed_save(signed_, sizeof signed_); }

static bool read_utxo(const coin_info *c, const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, psbt_t *p, char *err, size_t errlen) {
    if (!psbt_parse(d, n, p)) ERR(W_PAYMENT_TRANSACTION_DAMAGED_OR_KIND, MAX_IO);
    s->coin = c;
    s->n_inputs = p->tx.nin;
    uint64_t total_in = 0;
    for (int i = 0; i < p->tx.nin; i++) {
        psbt_in *in = &p->in[i];
        hd_node k; bool mine = false;
        for (int j = 0; j < in->nder && !mine; j++) mine = own_key(master, c, &in->der[j], &k);
        if (!mine) ERR(W_PAYMENT_COIN_N_TRANSACTION_DOES_NOT, i + 1);
        uint8_t want[25]; size_t wl = own_script(c, k.pub, want);
        hd_wipe(&k);
        uint64_t amt;
        if (c->script == SCRIPT_P2WPKH) {
            if (!in->has_w) ERR(W_PAYMENT_COIN_N_HAS_NO_AMOUNT, i + 1);
            if (in->w_slen != wl || memcmp(in->w_script, want, wl)) ERR(W_PAYMENT_COIN_N_NOT_AT_SEEDS_ADDRESS, i + 1);
            amt = in->w_amount;
            if (in->has_nw) {                              /* the earlier transaction came along: then that decides */
                uint8_t id[32]; const uint8_t *ps = NULL; size_t pl = 0; uint64_t real = 0;
                if (!prev_txid(in->nw, in->nw_len, id, p->tx.in[i].vout, &real, &ps, &pl)) ERR(W_PAYMENT_COIN_N_S_EARLIER_TRANSACTION, i + 1);
                if (memcmp(id, p->tx.in[i].prev, 32) || real != amt) ERR(W_PAYMENT_COIN_N_DOES_NOT_MATCH_EARLIER, i + 1);
            }
        } else {
            if (!in->has_nw) ERR(W_PAYMENT_COIN_N_HAS_NO_EARLIER, i + 1);
            uint8_t id[32]; const uint8_t *ps = NULL; size_t pl = 0;
            if (!prev_txid(in->nw, in->nw_len, id, p->tx.in[i].vout, &amt, &ps, &pl)) ERR(W_PAYMENT_COIN_N_S_EARLIER_TRANSACTION, i + 1);
            if (memcmp(id, p->tx.in[i].prev, 32)) ERR(W_PAYMENT_COIN_N_DOES_NOT_MATCH_EARLIER, i + 1);
            if (pl != wl || memcmp(ps, want, wl)) ERR(W_PAYMENT_COIN_N_NOT_AT_SEEDS_ADDRESS, i + 1);
        }
        if (total_in + amt < total_in) ERR(W_PAYMENT_THESE_AMOUNTS_DONT_ADD_UP);
        total_in += amt;
    }
    uint64_t total_out = 0, sent = 0;
    for (int i = 0; i < p->tx.nout; i++) {
        tx_out *o = &p->tx.out[i];
        if (total_out + o->value < total_out) ERR(W_PAYMENT_THESE_AMOUNTS_DONT_ADD_UP);
        total_out += o->value;
        bool own = false;
        for (int j = 0; j < p->out[i].nder && !own; j++) {
            hd_node k;
            if (own_key(master, c, &p->out[i].der[j], &k)) {
                uint8_t want[25]; size_t wl = own_script(c, k.pub, want);
                own = (o->slen == wl && !memcmp(o->script, want, wl));
                hd_wipe(&k);
            }
        }
        if (own) { s->change += o->value; continue; }
        pay_line *l = &s->sends[s->n_sends++];
        if (!script_address(c, o->script, o->slen, l->address, MAX_ADDR)) {
            snprintf(l->address, MAX_ADDR, W_PAYMENT_UNKNOWN_KIND_ADDRESS);
            s->warn_unknown_output = true;
        }
        l->amount = o->value;
        sent += o->value;
    }
    if (total_in < total_out) ERR(W_PAYMENT_TRANSACTION_SENDS_OUT_MORE);
    { signed_t q; if (signed_of(c, p, &q) && signed_before(&q) < 0) ERR(W_PAYMENT_CAME_BEFORE_WITH_OTHER_AMOUNTS); }
    s->fee = total_in - total_out;
    s->total = sent + s->fee;
    if (s->fee > sent / 10 && s->fee > 10000) s->warn_big_fee = true;
    if (!s->n_sends) s->warn_all_change = true;
    return true;
fail:
    return false;
}

bool payment_read(const char *text, const hd_node *master, const ed_node *ed, pay_summary *out, char *err, size_t errlen) {
    const coin_info *c; size_t n; bool ok = false;
    memset(out, 0, sizeof(*out));
    uint8_t *d = split_text(text, "SIGN1", &c, &n, err, errlen);
    if (!d) return false;
    if (c->kind == KIND_ACCOUNT) { eth_pay e; ok = read_eth(d, n, master, out, &e, NULL, err, errlen); }
    else if (c->kind == KIND_SOLANA) ok = sol_read(d, n, master, ed, out, err, errlen);
    else if (c->kind == KIND_XRP) ok = xrp_read(d, n, master, out, err, errlen);
    else if (c->kind == KIND_TRON) ok = tron_read(d, n, master, out, err, errlen);
    else {
        psbt_t *p = malloc(sizeof(psbt_t));
        if (!p) { snprintf(err, errlen, W_PAYMENT_NOT_ENOUGH_MEMORY_TRANSACTION); free(d); return false; }
        ok = read_utxo(c, d, n, master, out, p, err, errlen);
        free(p);
    }
    free(d);
    return ok;
}

/* ---------------- sign ---------------- */

static bool sign_digest(const uint8_t priv[32], const uint8_t digest[32], uint8_t sig[64], uint8_t *rec) {
    return ecdsa_sign_digest(&secp256k1, priv, digest, sig, rec, NULL) == 0;
}

static void hex_rev(const uint8_t h[32], char out[67], bool prefix0x, bool reverse) {
    static const char H[] = "0123456789abcdef";
    int o = 0;
    if (prefix0x) { out[o++] = '0'; out[o++] = 'x'; }
    for (int i = 0; i < 32; i++) { uint8_t b = reverse ? h[31 - i] : h[i]; out[o++] = H[b >> 4]; out[o++] = H[b & 15]; }
    out[o] = 0;
}

bool finish_text(const char *tag, const uint8_t *raw, size_t n, char *out, size_t cap) {
    int w = snprintf(out, cap, "CARDS:TX1:%s:", tag);
    if (w < 0 || (size_t)w >= cap) return false;
    return b32_encode(raw, n, out + w, cap - (size_t)w) > 0;
}

static bool sign_utxo(const coin_info *c, psbt_t *p, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen) {
    tx_t *t = &p->tx;
    bool segwit = c->script == SCRIPT_P2WPKH;
    size_t cap_raw = 64 + (size_t)t->nin * 180 + (size_t)t->nout * 80;
    for (int i = 0; i < t->nout; i++) cap_raw += t->out[i].slen;
    uint8_t *raw = malloc(cap_raw), *pre = malloc(cap_raw);
    uint8_t (*sigs)[73] = malloc(sizeof(*sigs) * MAX_IO);
    size_t siglen[MAX_IO]; uint8_t pubs[MAX_IO][33];
    bool ok = false;
    if (!raw || !pre || !sigs) { snprintf(err, errlen, W_PAYMENT_NOT_ENOUGH_MEMORY_SIGN); goto done; }

    uint8_t hp[32], hs[32], ho[32];
    if (segwit) {                                         /* BIP-143 shared hashes */
        wr w = { pre, 0, cap_raw, false };
        for (int i = 0; i < t->nin; i++) { put(&w, t->in[i].prev, 32); put_le(&w, t->in[i].vout, 4); }
        dsha(pre, w.n, hp);
        w.n = 0; for (int i = 0; i < t->nin; i++) put_le(&w, t->in[i].seq, 4);
        dsha(pre, w.n, hs);
        w.n = 0; for (int i = 0; i < t->nout; i++) { put_le(&w, t->out[i].value, 8); put_var(&w, t->out[i].slen); put(&w, t->out[i].script, t->out[i].slen); }
        dsha(pre, w.n, ho);
    }
    for (int i = 0; i < t->nin; i++) {
        hd_node k; bool mine = false;
        for (int j = 0; j < p->in[i].nder && !mine; j++) mine = own_key(master, c, &p->in[i].der[j], &k);
        if (!mine) { snprintf(err, errlen, W_PAYMENT_COIN_N_DOES_NOT_BELONG_SEED, i + 1); goto done; }
        uint8_t code[25], h20[20], digest[32];
        hash160(k.pub, 33, h20);
        code[0] = 0x76; code[1] = 0xa9; code[2] = 0x14; memcpy(code + 3, h20, 20); code[23] = 0x88; code[24] = 0xac;
        wr w = { pre, 0, cap_raw, false };
        put_le(&w, t->version, 4);
        if (segwit) {
            put(&w, hp, 32); put(&w, hs, 32);
            put(&w, t->in[i].prev, 32); put_le(&w, t->in[i].vout, 4);
            put_var(&w, 25); put(&w, code, 25);
            put_le(&w, p->in[i].w_amount, 8); put_le(&w, t->in[i].seq, 4);
            put(&w, ho, 32);
        } else {
            put_var(&w, (uint64_t)t->nin);
            for (int j = 0; j < t->nin; j++) {
                put(&w, t->in[j].prev, 32); put_le(&w, t->in[j].vout, 4);
                if (j == i) { put_var(&w, 25); put(&w, code, 25); } else put_var(&w, 0);
                put_le(&w, t->in[j].seq, 4);
            }
            put_var(&w, (uint64_t)t->nout);
            for (int j = 0; j < t->nout; j++) { put_le(&w, t->out[j].value, 8); put_var(&w, t->out[j].slen); put(&w, t->out[j].script, t->out[j].slen); }
        }
        put_le(&w, t->locktime, 4);
        put_le(&w, 1, 4);                                 /* SIGHASH_ALL */
        if (w.bad) { hd_wipe(&k); snprintf(err, errlen, W_PAYMENT_TRANSACTION_TOO_BIG_SIGN); goto done; }
        dsha(pre, w.n, digest);
        uint8_t sig[64], rec;
        if (!sign_digest(k.key, digest, sig, &rec)) { hd_wipe(&k); snprintf(err, errlen, W_PAYMENT_SIGNING_FAILED); goto done; }
        siglen[i] = (size_t)ecdsa_sig_to_der(sig, sigs[i]);
        sigs[i][siglen[i]++] = 0x01;
        memcpy(pubs[i], k.pub, 33);
        hd_wipe(&k);
    }
    /* the signed transaction */
    wr w = { raw, 0, cap_raw, false };
    put_le(&w, t->version, 4);
    if (segwit) { uint8_t m[2] = { 0x00, 0x01 }; put(&w, m, 2); }
    put_var(&w, (uint64_t)t->nin);
    for (int i = 0; i < t->nin; i++) {
        put(&w, t->in[i].prev, 32); put_le(&w, t->in[i].vout, 4);
        if (segwit) put_var(&w, 0);
        else {
            put_var(&w, 1 + siglen[i] + 1 + 33);
            uint8_t l = (uint8_t)siglen[i]; put(&w, &l, 1); put(&w, sigs[i], siglen[i]);
            l = 33; put(&w, &l, 1); put(&w, pubs[i], 33);
        }
        put_le(&w, t->in[i].seq, 4);
    }
    put_var(&w, (uint64_t)t->nout);
    for (int i = 0; i < t->nout; i++) { put_le(&w, t->out[i].value, 8); put_var(&w, t->out[i].slen); put(&w, t->out[i].script, t->out[i].slen); }
    size_t witness_at = w.n;
    if (segwit) for (int i = 0; i < t->nin; i++) {
        put_var(&w, 2);
        put_var(&w, siglen[i]); put(&w, sigs[i], siglen[i]);
        put_var(&w, 33); put(&w, pubs[i], 33);
    }
    put_le(&w, t->locktime, 4);
    if (w.bad) { snprintf(err, errlen, W_PAYMENT_TRANSACTION_TOO_BIG_SIGN); goto done; }

    /* transaction id: hash of the transaction without the segwit marker and witnesses */
    uint8_t id[32];
    if (segwit) {
        SHA256_CTX cx; uint8_t h[32];
        sha256_Init(&cx);
        sha256_Update(&cx, raw, 4);
        sha256_Update(&cx, raw + 6, witness_at - 6);
        sha256_Update(&cx, raw + w.n - 4, 4);
        sha256_Final(&cx, h); sha256_Raw(h, 32, id);
    } else dsha(raw, w.n, id);
    hex_rev(id, txid, false, true);
    if (!finish_text(c->tag, raw, w.n, out, cap)) { snprintf(err, errlen, W_PAYMENT_SIGNED_TRANSACTION_TOO_LONG); goto done; }
    ok = true;
done:
    if (pre) { memzero(pre, cap_raw); free(pre); }
    free(raw);
    free(sigs);
    return ok;
}

static bool sign_eth(const eth_pay *e, const hd_node *key, char *out, size_t cap, char txid[67], char *err, size_t errlen) {
    uint8_t body[400], msg[420], sig[64], rec, digest[32];
    wr b = { body, 0, sizeof body, false };
    eth_fields(&b, e);
    wr m = { msg, 0, sizeof msg, false };
    uint8_t type = 0x02; put(&m, &type, 1);
    rlp_list_head(&m, b.n); put(&m, body, b.n);
    if (b.bad || m.bad) { snprintf(err, errlen, W_PAYMENT_ETHEREUM_TRANSACTION_TOO_BIG); return false; }
    keccak_256(msg, m.n, digest);
    if (!sign_digest(key->key, digest, sig, &rec)) { snprintf(err, errlen, W_PAYMENT_SIGNING_FAILED); return false; }
    /* append yParity, r, s to the list */
    rlp_u64(&b, rec & 1);
    u256 r, s; memcpy(r.b, sig, 32); memcpy(s.b, sig + 32, 32);
    rlp_u256(&b, &r); rlp_u256(&b, &s);
    m.n = 0; put(&m, &type, 1); rlp_list_head(&m, b.n); put(&m, body, b.n);
    if (b.bad || m.bad) { snprintf(err, errlen, W_PAYMENT_ETHEREUM_TRANSACTION_TOO_BIG); return false; }
    keccak_256(msg, m.n, digest);
    hex_rev(digest, txid, true, false);
    if (!finish_text("ETH", msg, m.n, out, cap)) { snprintf(err, errlen, W_PAYMENT_SIGNED_TRANSACTION_TOO_LONG_2); return false; }
    return true;
}

bool payment_sign(const char *text, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen) {
    const coin_info *c; size_t n; bool ok = false;
    pay_summary s; memset(&s, 0, sizeof s);
    if (hd_is_shut(master)) { snprintf(err, errlen, W_PAYMENT_KEYS_ARE_LOCKED); return false; }
    uint8_t *d = split_text(text, "SIGN1", &c, &n, err, errlen);
    if (!d) return false;
    if (c->kind == KIND_ACCOUNT) {
        eth_pay e; hd_node k;
        if (read_eth(d, n, master, &s, &e, &k, err, errlen)) { ok = sign_eth(&e, &k, out, cap, txid, err, errlen); hd_wipe(&k); }
    } else if (c->kind == KIND_XRP) ok = xrp_sign(d, n, master, out, cap, txid, err, errlen);
    else if (c->kind == KIND_TRON) ok = tron_sign(d, n, master, out, cap, txid, err, errlen);
    else if (c->kind != KIND_UTXO) snprintf(err, errlen, W_PAYMENT_JONEMO_CANNOT_SIGN_COIN_YET, c->tag);   /* Solana: payment_keep */
    else {
        psbt_t *p = malloc(sizeof(psbt_t));
        if (!p) { snprintf(err, errlen, W_PAYMENT_NOT_ENOUGH_MEMORY_TRANSACTION); free(d); return false; }
        signed_t q; if (read_utxo(c, d, n, master, &s, p, err, errlen)) { if (signed_of(c, p, &q) && !signed_before(&q)) signed_now(&q); ok = sign_utxo(c, p, master, out, cap, txid, err, errlen); }
        free(p);
    }
    free(d);
    return ok;
}

/* ---------------- sent from the device itself ---------------- */
bool payment_name(const char *text, char txid[65]) {
    const coin_info *c; size_t n; const bool made = !strncasecmp(text, "CARDS:SIGN1:", 12); uint8_t *d = split_text(text, made ? "SIGN1" : "TX1", &c, &n, NULL, 0); if (!d) return false; bool ok = false;
    if (c->script == SCRIPT_P2WPKH) {
        const uint8_t *tx = d; size_t l = n; if (made) { rd r = { d, d + n, false }; tx = NULL; if (n > 5 && !memcmp(d, "psbt\xff", 5)) { take(&r, 5); if (rd_var(&r) == 1) { const uint8_t *k = take(&r, 1); l = (size_t)rd_var(&r); tx = k && !*k ? take(&r, l) : NULL; } } }   /* the whole unsigned transaction comes first in it */
        tx_t *t = malloc(sizeof *t); uint8_t id[32]; uint64_t v; const uint8_t *s; size_t sl; ok = tx && t && tx_parse(tx, l, t, false); for (int i = 0; ok && i < t->nin; i++) ok = !t->in[i].slen; free(t); ok = ok && prev_txid(tx, l, id, 0, &v, &s, &sl);
        if (ok) for (int i = 0; i < 32; i++) snprintf(txid + 2 * i, 3, "%02x", id[31 - i]);
    }
    free(d); return ok;
}
bool payment_earlier(const uint8_t *raw, size_t n, const uint8_t txid[32], uint32_t vout, uint64_t *amount, const uint8_t **script, size_t *slen) {
    uint8_t id[32]; if (!prev_txid(raw, n, id, vout, amount, script, slen)) return false; for (int i = 0; i < 32; i++) if (id[i] != txid[31 - i]) return false; return true;
}
bool payment_hex(const char *text, char *out, size_t cap) {
    const coin_info *c; size_t n; uint8_t *d = split_text(text, "TX1", &c, &n, NULL, 0); if (!d) return false; const bool ok = 2 * n + 1 <= cap; for (size_t i = 0; ok && i < n; i++) snprintf(out + 2 * i, 3, "%02x", d[i]); free(d); return ok;
}
