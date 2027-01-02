/*
 * keys.c - coins, BIP-32 keys, BIP-39 seed, base32, watch key and addresses.
 * Same coins, paths and texts as the Phrase to seed app (js/wallet.js, js/page.js).
 */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define SLOW_MEM EXT_RAM_BSS_ATTR                      /* the outside memory: the Wi-Fi needs the chip's own */
#else
#define SLOW_MEM
#endif
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "puck_wallet.h"
#include "internal.h"
#include "bignum.h"
#include "ecdsa.h"
#include "secp256k1.h"
#include "hmac.h"
#include "sha2.h"
#include "sha3.h"
#include "ripemd160.h"
#include "bip39.h"
#include "base58.h"
#include "segwit_addr.h"
#include "memzero.h"

/* The same order as the app's COIN_ORDER (market cap): btc, eth, doge, ltc, dash. */
const coin_info COINS[COIN_COUNT] = {
    [COIN_BTC]  = { COIN_BTC,  "BTC",  "Bitcoin",  "BTC",  8,  KIND_UTXO,    SCRIPT_P2WPKH, { HARD(84), HARD(0),  HARD(0) }, 0x00, 0x05, "bc" },
    [COIN_ETH]  = { COIN_ETH,  "ETH",  "Ethereum", "ETH",  18, KIND_ACCOUNT, SCRIPT_NONE,   { HARD(44), HARD(60), HARD(0) }, 0,    0,    NULL },
    [COIN_DOGE] = { COIN_DOGE, "DOGE", "Dogecoin", "DOGE", 8,  KIND_UTXO,    SCRIPT_P2PKH,  { HARD(44), HARD(3),  HARD(0) }, 0x1e, 0x16, "doge" },
    [COIN_LTC]  = { COIN_LTC,  "LTC",  "Litecoin", "LTC",  8,  KIND_UTXO,    SCRIPT_P2PKH,  { HARD(44), HARD(2),  HARD(0) }, 0x30, 0x32, "ltc" },
    [COIN_DASH] = { COIN_DASH, "DASH", "Dash",     "DASH", 8,  KIND_UTXO,    SCRIPT_P2PKH,  { HARD(44), HARD(5),  HARD(0) }, 0x4c, 0x10, "dash" },
    [COIN_SOL]  = { COIN_SOL,  "SOL",  "Solana",   "SOL",  9,  KIND_SOLANA,  SCRIPT_NONE,   { HARD(44), HARD(501), HARD(0) }, 0,   0,    NULL },   /* ed25519: core/coins.c has its keys */
    [COIN_XRP]  = { COIN_XRP,  "XRP",  "XRP",      "XRP",  6,  KIND_XRP,     SCRIPT_NONE,   { HARD(44), HARD(144), HARD(0) }, 0,   0,    NULL },
    [COIN_TRX]  = { COIN_TRX,  "TRX",  "Tron",     "TRX",  6,  KIND_TRON,    SCRIPT_NONE,   { HARD(44), HARD(195), HARD(0) }, 0,   0,    NULL },
};

const coin_info *coin_by_tag(const char *tag) {
    for (int i = 0; i < COIN_COUNT; i++) {
        const char *a = COINS[i].tag, *b = tag;
        while (*a && *b && toupper((unsigned char)*b) == *a) { a++; b++; }
        if (!*a && !*b) return &COINS[i];
    }
    return NULL;
}

/* ---------------- BIP-32 ---------------- */

static void hash160(const uint8_t *in, size_t n, uint8_t out[20]) {
    uint8_t h[32];
    sha256_Raw(in, n, h);
    ripemd160(h, 32, out);
}

void hd_from_seed(hd_node *out, const uint8_t *seed, size_t len) {
    uint8_t I[64];
    memset(out, 0, sizeof(*out));
    hmac_sha512((const uint8_t *)"Bitcoin seed", 12, seed, len, I);
    memcpy(out->key, I, 32);
    memcpy(out->chain, I + 32, 32);
    ecdsa_get_public_key33(&secp256k1, out->key, out->pub);
    memzero(I, sizeof(I));
}

bool hd_child(const hd_node *p, uint32_t index, hd_node *out) {
    uint8_t data[37], I[64];
    if (index & 0x80000000u) { data[0] = 0; memcpy(data + 1, p->key, 32); }
    else memcpy(data, p->pub, 33);
    data[33] = index >> 24; data[34] = index >> 16; data[35] = index >> 8; data[36] = index;
    hmac_sha512(p->chain, 32, data, 37, I);
    bignum256 il, k;
    bn_read_be(I, &il);
    bool ok = bn_is_less(&il, &secp256k1.order);
    if (ok) {
        bn_read_be(p->key, &k);
        bn_add(&k, &il);
        bn_mod(&k, &secp256k1.order);
        ok = !bn_is_zero(&k);
    }
    if (ok) {
        hd_node n;
        memset(&n, 0, sizeof(n));
        bn_write_be(&k, n.key);
        memcpy(n.chain, I + 32, 32);
        ecdsa_get_public_key33(&secp256k1, n.key, n.pub);
        n.depth = p->depth + 1;
        n.parent_fp = hd_fingerprint(p);
        n.child = index;
        *out = n;
        memzero(&n, sizeof(n));
    }
    memzero(data, sizeof(data)); memzero(I, sizeof(I)); memzero(&il, sizeof(il)); memzero(&k, sizeof(k));
    return ok;
}

/* The accounts that core/coins.c and COINS have, three steps down and all of them hardened: from there on a public key is enough (BIP-32, public parent to public child) */
static const uint32_t WATCHED[][2] = { { 84, 0 }, { 44, 60 }, { 44, 144 }, { 44, 195 }, { 44, 3 }, { 44, 133 }, { 44, 2 }, { 44, 118 }, { 44, 111111 }, { 44, 818 }, { 44, 5 }, { 44, 931 } };
#define WATCHED_N (sizeof WATCHED / sizeof WATCHED[0])
static SLOW_MEM struct { uint32_t fp; bool on; hd_node of[WATCHED_N]; } watch;
static bool no_key(const uint8_t k[32]) { uint8_t any = 0; for (int i = 0; i < 32; i++) any |= k[i]; return !any; }
static bool child_pub(const hd_node *p, uint32_t index, hd_node *out) {
    if (index & 0x80000000u) return false;
    uint8_t data[37], I[64]; memcpy(data, p->pub, 33); data[33] = index >> 24; data[34] = index >> 16; data[35] = index >> 8; data[36] = index; hmac_sha512(p->chain, 32, data, 37, I);
    bignum256 il; curve_point a, b; bn_read_be(I, &il); if (!bn_is_less(&il, &secp256k1.order) || bn_is_zero(&il) || !ecdsa_read_pubkey(&secp256k1, p->pub, &a)) return false;
    if (scalar_multiply(&secp256k1, &il, &b) != 0) return false; point_add(&secp256k1, &a, &b); if (point_is_infinity(&b)) return false;
    hd_node n; memset(&n, 0, sizeof n); compress_coords(&b, n.pub); memcpy(n.chain, I + 32, 32); n.depth = p->depth + 1; n.parent_fp = hd_fingerprint(p); n.child = index; *out = n; return true;
}
bool hd_is_shut(const hd_node *m) { return no_key(m->key); }
void hd_watch_forget(void) { memzero(&watch, sizeof watch); }
bool hd_shut(hd_node *m) {
    const uint32_t fp = hd_fingerprint(m);
    if (!watch.on || watch.fp != fp) {
        if (hd_is_shut(m)) return false; watch.on = false;
        for (size_t i = 0; i < WATCHED_N; i++) { const uint32_t p[3] = { HARD(WATCHED[i][0]), HARD(WATCHED[i][1]), HARD(0) }; if (!hd_path(m, p, 3, &watch.of[i])) { hd_watch_forget(); return false; } memzero(watch.of[i].key, 32); }
        watch.fp = fp; watch.on = true;
    }
    memzero(m->key, 32); memzero(m->chain, 32); return true;
}
static bool path_shut(const hd_node *m, const uint32_t *p, size_t n, hd_node *out) {
    if (!watch.on || n < 3 || p[2] != HARD(0) || watch.fp != hd_fingerprint(m)) return false;
    for (size_t i = 0; i < WATCHED_N; i++) if (p[0] == HARD(WATCHED[i][0]) && p[1] == HARD(WATCHED[i][1])) { if (!watch.of[i].pub[0]) return false; hd_node cur = watch.of[i]; for (size_t k = 3; k < n; k++) { hd_node next; if (!child_pub(&cur, p[k], &next)) return false; cur = next; } *out = cur; return true; }
    return false;
}

/* The keys are on another device, and only its watch key came here: of the wallet itself nothing but its number is known, and that stands in the place of its public key, behind a byte that no public key begins with */
#define ONLY_NUMBER 0xFE
bool hd_watch_set(hd_node *m, uint32_t fp, const uint8_t (*acct)[65]) {
    hd_watch_forget(); curve_point q; hd_node to[COIN_KEYED];
    for (int k = 0; k < COIN_KEYED; k++) { memset(&to[k], 0, sizeof to[k]); memcpy(to[k].pub, acct[k], 33); memcpy(to[k].chain, acct[k] + 33, 32); to[k].depth = 3; to[k].child = HARD(0); if ((acct[k][0] != 2 && acct[k][0] != 3) || !ecdsa_read_pubkey(&secp256k1, acct[k], &q)) return false; }
    for (int k = 0; k < COIN_KEYED; k++) for (size_t i = 0; i < WATCHED_N; i++) if (COINS[k].account[0] == HARD(WATCHED[i][0]) && COINS[k].account[1] == HARD(WATCHED[i][1])) watch.of[i] = to[k];
    memzero(m, sizeof *m); m->pub[0] = ONLY_NUMBER; for (int i = 0; i < 4; i++) m->pub[1 + i] = fp >> (24 - 8 * i); watch.fp = fp; return watch.on = true;
}

bool hd_path(const hd_node *master, const uint32_t *path, size_t n, hd_node *out) {
    if (n && hd_is_shut(master)) return path_shut(master, path, n, out);
    hd_node cur = *master;
    for (size_t i = 0; i < n; i++) {
        hd_node next;
        if (!hd_child(&cur, path[i], &next)) { hd_wipe(&cur); return false; }
        cur = next;
        hd_wipe(&next);
    }
    *out = cur;
    hd_wipe(&cur);
    return true;
}

uint32_t hd_fingerprint(const hd_node *n) {
    uint8_t h[20];
    if (n->pub[0] == ONLY_NUMBER) memcpy(h, n->pub + 1, 4); else hash160(n->pub, 33, h);
    return ((uint32_t)h[0] << 24) | ((uint32_t)h[1] << 16) | ((uint32_t)h[2] << 8) | h[3];
}

void hd_xpub78(const hd_node *n, uint8_t o[78]) {
    o[0] = 0x04; o[1] = 0x88; o[2] = 0xB2; o[3] = 0x1E;          /* xpub, as the app's HDKey uses for every coin */
    o[4] = n->depth;
    o[5] = n->parent_fp >> 24; o[6] = n->parent_fp >> 16; o[7] = n->parent_fp >> 8; o[8] = n->parent_fp;
    o[9] = n->child >> 24; o[10] = n->child >> 16; o[11] = n->child >> 8; o[12] = n->child;
    memcpy(o + 13, n->chain, 32);
    memcpy(o + 45, n->pub, 33);
}

void hd_wipe(hd_node *n) { memzero(n, sizeof(*n)); }

/* mnemonic_to_seed keeps the last ones that it worked out, words, passphrase and seed, to be quicker the next time */
void seed_forget(void) { bip39_cache_clear(); }
bool seed_from_words(const char *words, const char *passphrase, uint8_t seed[64]) {
    /* tidy the words: lower case, single spaces (BIP-39 words are plain ASCII) */
    char clean[300]; size_t o = 0; bool space = true;
    for (const char *p = words; *p && o < sizeof(clean) - 1; p++) {
        unsigned char c = (unsigned char)*p;
        if (isspace(c)) { if (!space) { clean[o++] = ' '; space = true; } }
        else { clean[o++] = (char)tolower(c); space = false; }
    }
    while (o && clean[o - 1] == ' ') o--;
    clean[o] = 0;
    if (!mnemonic_check(clean)) { memzero(clean, sizeof(clean)); return false; }
    mnemonic_to_seed(clean, passphrase ? passphrase : "", seed, NULL);
    memzero(clean, sizeof(clean));
    return true;
}

/* ---------------- base32 ---------------- */
static const char B32[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

size_t b32_encode(const uint8_t *in, size_t n, char *out, size_t cap) {
    size_t need = (n * 8 + 4) / 5;
    if (need + 1 > cap) return 0;
    uint32_t buf = 0; int bits = 0; size_t o = 0;
    for (size_t i = 0; i < n; i++) {
        buf = (buf << 8) | in[i]; bits += 8;
        while (bits >= 5) { out[o++] = B32[(buf >> (bits - 5)) & 31]; bits -= 5; }
    }
    if (bits > 0) out[o++] = B32[(buf << (5 - bits)) & 31];
    out[o] = 0;
    return o;
}

int b32_decode(const char *in, size_t n, uint8_t *out, size_t cap) {
    uint32_t buf = 0; int bits = 0; size_t o = 0;
    for (size_t i = 0; i < n; i++) {
        char c = (char)toupper((unsigned char)in[i]);
        const char *p = strchr(B32, c);
        if (!c || !p) return -1;
        buf = (buf << 5) | (uint32_t)(p - B32); bits += 5;
        if (bits >= 8) { if (o >= cap) return -1; out[o++] = (buf >> (bits - 8)) & 0xff; bits -= 8; }
    }
    if (bits >= 5 || (buf & ((1u << bits) - 1))) return -1;   /* the app's decoder is strict about leftover bits */
    return (int)o;
}

/* ---------------- watch key and addresses ---------------- */

bool view_key(const hd_node *master, const uint8_t sol[32], char *out, size_t cap) {
    int w = snprintf(out, cap, "CARDS:VIEW1:%08X", (unsigned)hd_fingerprint(master));
    if (w < 0 || (size_t)w >= cap) return false;
    size_t o = (size_t)w;
    for (int i = 0; i < COIN_KEYED; i++) {
        hd_node acct; uint8_t x[65];
        if (!hd_path(master, COINS[i].account, 3, &acct)) return false;
        memcpy(x, acct.pub, 33); memcpy(x + 33, acct.chain, 32);
        hd_wipe(&acct);
        int k = snprintf(out + o, cap - o, ":%s.", COINS[i].tag);
        if (k < 0 || (size_t)k >= cap - o) return false;
        o += (size_t)k;
        size_t e = b32_encode(x, 65, out + o, cap - o);
        if (!e) return false;
        o += e;
    }
    if (sol) { const int k = snprintf(out + o, cap - o, ":%s.", COINS[COIN_SOL].tag); if (k < 0 || (size_t)k >= cap - o || !b32_encode(sol, 32, out + o + k, cap - o - (size_t)k)) return false; o = strlen(out); }
    for (int i = COIN_XRP; i <= COIN_TRX; i++) { const uint32_t *const a = COINS[i].account, p[5] = { a[0], a[1], a[2], 0, 0 }; hd_node n; uint8_t h[20]; if (!hd_path(master, p, 5, &n)) return false; if (i == COIN_XRP) hash160_of(n.pub, h); else tron_hash_of(n.pub, h); hd_wipe(&n); const int k = snprintf(out + o, cap - o, ":%s.", COINS[i].tag); if (k < 0 || (size_t)k >= cap - o || !b32_encode(h, 20, out + o + k, cap - o - (size_t)k)) return false; o = strlen(out); }
    return true;
}

void eth_checksum_address(const uint8_t a[20], char out[43]) {
    static const char H[] = "0123456789abcdef";
    char lower[41]; uint8_t h[32];
    for (int i = 0; i < 20; i++) { lower[2 * i] = H[a[i] >> 4]; lower[2 * i + 1] = H[a[i] & 15]; }
    lower[40] = 0;
    keccak_256((const unsigned char *)lower, 40, h);
    out[0] = '0'; out[1] = 'x';
    for (int i = 0; i < 40; i++) {
        int nib = (h[i / 2] >> (i % 2 ? 0 : 4)) & 15;
        out[2 + i] = (nib >= 8) ? (char)toupper((unsigned char)lower[i]) : lower[i];
    }
    out[42] = 0;
}

void eth_address_of(const uint8_t pub33[33], char out[43]) {
    uint8_t full[65], h[32];
    ecdsa_uncompress_pubkey(&secp256k1, pub33, full);
    keccak_256(full + 1, 64, h);
    eth_checksum_address(h + 12, out);
}

bool utxo_address(const coin_info *c, const uint8_t pub[33], char *out, size_t cap) {
    uint8_t h[21];
    hash160(pub, 33, h + 1);
    if (c->script == SCRIPT_P2WPKH) {
        if (cap < 90) return false;
        return segwit_addr_encode(out, c->hrp, 0, h + 1, 20) == 1;
    }
    h[0] = c->p2pkh;
    return base58_encode_check(h, 21, HASHER_SHA2D, out, cap) > 0;
}

bool first_address(const hd_node *master, coin_id id, char *out, size_t cap) { return address_at(master, id, 0, out, cap); }
bool address_at(const hd_node *master, coin_id id, uint32_t index, char *out, size_t cap) {
    const coin_info *c = &COINS[id];
    uint32_t path[5] = { c->account[0], c->account[1], c->account[2], 0, index };   /* receiving addresses */
    hd_node k;
    if (!hd_path(master, path, 5, &k)) return false;
    bool ok;
    if (c->kind == KIND_ACCOUNT) { if (cap < 43) ok = false; else { eth_address_of(k.pub, out); ok = true; } }
    else ok = utxo_address(c, k.pub, out, cap);
    hd_wipe(&k);
    return ok;
}

void format_units(uint64_t units, uint8_t decimals, char *out, size_t cap) {
    uint64_t div = 1;
    for (int i = 0; i < decimals; i++) div *= 10;
    uint64_t whole = units / div, frac = units % div;
    if (!frac) { snprintf(out, cap, "%llu", (unsigned long long)whole); return; }
    char f[32];
    snprintf(f, sizeof(f), "%0*llu", decimals > 19 ? 19 : (int)decimals, (unsigned long long)frac);
    size_t l = strlen(f);
    while (l && f[l - 1] == '0') f[--l] = 0;
    snprintf(out, cap, "%llu.%s", (unsigned long long)whole, f);
}
