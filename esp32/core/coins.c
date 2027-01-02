/* Addresses and private keys for every coin the phone app shows, made exactly as js/page.js makes them. */
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include <stdlib.h>
#include "coins.h"
#include "words_data.h"
#include "sha2.h"
#include "sha3.h"
#include "ripemd160.h"
#include "hmac.h"
#include "base58.h"
#include "segwit_addr.h"
#include "cash_addr.h"
#include "ecdsa.h"
#include "secp256k1.h"
#include "memzero.h"
#include "ed25519.h"

const app_coin APP_COINS[AC_COUNT] = {
    [AC_BTC] = { "btc", "Bitcoin", false },   [AC_ETH] = { "eth", "Ethereum", false }, [AC_XRP] = { "xrp", "XRP", false },
    [AC_SOL] = { "sol", "Solana", true },     [AC_TRX] = { "trx", "Tron", false },     [AC_DOGE] = { "doge", "Dogecoin", false },
    [AC_XLM] = { "xlm", "Stellar", true },    [AC_ZEC] = { "zec", "Zcash", false },    [AC_LTC] = { "ltc", "Litecoin", false },
    [AC_NEAR] = { "near", "NEAR", true },     [AC_ATOM] = { "atom", "Cosmos", false }, [AC_ALGO] = { "algo", "Algorand", true },
    [AC_KAS] = { "kas", "Kaspa", false },     [AC_VET] = { "vet", "VeChain", false },  [AC_DASH] = { "dash", "Dash", false },
    [AC_RUNE] = { "rune", "THORChain", false }, NETWORK_NAMES, TOKEN_NAMES
};
/* secp256k1 coins: m/purpose'/coin'/0'/0/i */
static const uint32_t COIN_TYPE[AC_COUNT] = { [AC_BTC] = 0, [AC_ETH] = 60, [AC_XRP] = 144, [AC_SOL] = 501, [AC_TRX] = 195,
    [AC_DOGE] = 3, [AC_XLM] = 148, [AC_ZEC] = 133, [AC_LTC] = 2, [AC_NEAR] = 397, [AC_ATOM] = 118, [AC_ALGO] = 283,
    [AC_KAS] = 111111, [AC_VET] = 818, [AC_DASH] = 5, [AC_RUNE] = 931, NETWORK_TYPES, TOKEN_TYPES };
static const network NETS[] = NETWORKS;
#define EACH_NET(q) for (const network *q = NETS; q < NETS + sizeof NETS / sizeof *NETS; q++)
const network *network_of(uint64_t chain) { EACH_NET(q) if (q->chain == chain) return q; return NULL; }
const network *network_at(int coin) { EACH_NET(q) if (q->coin == coin) return q; return NULL; }

/* the path as numbers; ed25519 paths are all hardened, as SLIP-10 needs */
static const token TOK[] = TOKENS;
enum { N_TOK = sizeof TOK / sizeof *TOK, WHAT = 128, WHAT_EACH = 16 }; _Static_assert((int)AC_COUNT <= (int)WHAT && TOKENS_ON <= (int)WHAT_EACH && WHAT + N_TOK * WHAT_EACH <= 256, "an amount is known by a byte");
static uint8_t shown_on[N_TOK];                           /* the network each dollar coin is shown on, its place in the list above */
static const token *token_in(int c, int *k) { for (const token *t = TOK; t < TOK + N_TOK; t++) if (t->coin == c) { *k = shown_on[t - TOK]; return t; } return NULL; }
int token_nets(int c) { int k; const token *const t = token_in(c, &k); return t ? t->n : 0; }
int token_net(int c, int k) { int is; const token *const t = token_in(c, &is); return t && k >= 0 && k < t->n ? t->on[k].net : c; }
int token_shown(int c) { int k; return token_in(c, &k) ? k : 0; }
void token_show(int c, int k) { int is; const token *const t = token_in(c, &is); if (t && k >= 0 && k < t->n) shown_on[t - TOK] = (uint8_t)k; }
uint32_t token_kept(void) { uint32_t v = 0; for (int i = 0; i < N_TOK; i++) v |= (uint32_t)shown_on[i] << 4 * i; return v; }
void token_keep(uint32_t v) { for (int i = 0; i < N_TOK; i++) token_show(TOK[i].coin, v >> 4 * i & 15); }
const token *token_at(int *c) { int k; const token *const t = token_in(*c, &k); if (t) *c = t->on[k].net; return t; }
void token_place(const token *t, int net, char *b, size_t n) { bool copy = false; if (t) for (int k = 0; k < t->n; k++) if (t->on[k].net == net) copy = t->on[k].copy; snprintf(b, n, copy ? W_WALLET_NETWORK_BRIDGED : "%s", APP_COINS[net].name); }
const token *token_of(int net, const char *at) { for (const token *t = TOK; t < TOK + N_TOK; t++) for (int k = 0; k < t->n; k++) if (t->on[k].net == net && !(t->on[k].at[0] == '0' ? strcasecmp(t->on[k].at, at) : strcmp(t->on[k].at, at))) return t; return NULL; }
int amount_on(int c, int k) { int is; const token *const t = token_in(c, &is); return t ? WHAT + (int)(t - TOK) * WHAT_EACH + k : c; }
int amount_of(int c) { return amount_on(c, token_shown(c)); }
const token *amount_token(int what, int *net, const char **at) { if (what < WHAT || what >= WHAT + N_TOK * WHAT_EACH) return NULL; const token *const t = &TOK[(what - WHAT) / WHAT_EACH]; const int k = (what - WHAT) % WHAT_EACH; if (k >= t->n) return NULL; *net = t->on[k].net; *at = t->on[k].at; return t; }

static int path_of(int c, uint32_t i, uint32_t p[5]) {
    uint32_t t = COIN_TYPE[c];
    switch (c) {
    case AC_SOL:  p[0] = HARD(44); p[1] = HARD(t); p[2] = HARD(i); p[3] = HARD(0); return 4;
    case AC_XLM: case AC_NEAR: p[0] = HARD(44); p[1] = HARD(t); p[2] = HARD(i); return 3;
    case AC_ALGO: p[0] = HARD(44); p[1] = HARD(t); p[2] = HARD(i); p[3] = HARD(0); p[4] = HARD(0); return 5;
    default: p[0] = HARD(c == AC_BTC ? 84 : 44); p[1] = HARD(t); p[2] = HARD(0); p[3] = 0; p[4] = i; return 5;
    }
}
void app_path_text(int c, uint32_t i, char *out, size_t cap) {
    token_at(&c); uint32_t p[5]; int n = path_of(c, i, p); size_t o = 0;
    o += snprintf(out, cap, "m");
    for (int k = 0; k < n && o < cap; k++)
        o += snprintf(out + o, cap - o, "/%u%s", (unsigned)(p[k] & 0x7fffffffu), (p[k] & 0x80000000u) ? "'" : "");
}

void ed_from_seed(ed_node *out, const uint8_t seed[64]) {
    uint8_t I[64];
    hmac_sha512((const uint8_t *)"ed25519 seed", 12, seed, 64, I);
    memcpy(out->key, I, 32); memcpy(out->chain, I + 32, 32);
    memzero(I, sizeof I);
}
static void ed_path(const ed_node *m, const uint32_t *p, int n, uint8_t key[32]) {
    uint8_t k[32], ch[32], d[37], I[64];
    memcpy(k, m->key, 32); memcpy(ch, m->chain, 32);
    for (int s = 0; s < n; s++) {
        d[0] = 0; memcpy(d + 1, k, 32);
        d[33] = p[s] >> 24; d[34] = p[s] >> 16; d[35] = p[s] >> 8; d[36] = p[s];
        hmac_sha512(ch, 32, d, 37, I);
        memcpy(k, I, 32); memcpy(ch, I + 32, 32);
    }
    memcpy(key, k, 32);
    memzero(k, sizeof k); memzero(ch, sizeof ch); memzero(d, sizeof d); memzero(I, sizeof I);
}

static void h160(const uint8_t *in, size_t n, uint8_t out[20]) { uint8_t h[32]; sha256_Raw(in, n, h); ripemd160(h, 32, out); }
static bool b58chk(const uint8_t *d, size_t n, char *out, size_t cap) { return base58_encode_check(d, n, HASHER_SHA2D, out, cap) > 0; }
static void hex(const uint8_t *d, size_t n, char *out) { static const char H[] = "0123456789abcdef"; for (size_t i = 0; i < n; i++) { out[2 * i] = H[d[i] >> 4]; out[2 * i + 1] = H[d[i] & 15]; } out[2 * n] = 0; }
static bool to5(const uint8_t *in, size_t n, uint8_t *out, size_t *on, size_t cap) {   /* 8-bit bytes to 5-bit groups, padded */
    uint32_t acc = 0; int bits = 0; size_t o = 0;
    for (size_t i = 0; i < n; i++) { acc = (acc << 8) | in[i]; bits += 8; while (bits >= 5) { if (o >= cap) return false; out[o++] = (acc >> (bits - 5)) & 31; bits -= 5; } }
    if (bits) { if (o >= cap) return false; out[o++] = (acc << (5 - bits)) & 31; }
    *on = o; return true;
}
/* base58check in Ripple's alphabet (the app's xrpAddress) */
static bool xrp58(const uint8_t *d, size_t n, char *out, size_t cap) {
    static const char R[] = "rpshnaf39wBUDNEGHJKLM4PQRST7VWXYZ2bcdeCg65jkm8oFqi1tuvAxyz";
    static const char B[] = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
    if (!b58chk(d, n, out, cap)) return false;
    for (char *s = out; *s; s++) *s = R[strchr(B, *s) - B];
    return true;
}
bool xrp_hash(const char *a, uint8_t out[20]) {                /* back again, with its checksum looked at */
    static const char R[] = "rpshnaf39wBUDNEGHJKLM4PQRST7VWXYZ2bcdeCg65jkm8oFqi1tuvAxyz", B[] = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz"; char t[40], back[48]; uint8_t b[25]; size_t n = strlen(a), len = sizeof b; if (n < 25 || n > 35) return false;
    for (size_t i = 0; i <= n; i++) { const char *p = a[i] ? strchr(R, a[i]) : NULL; if (a[i] && !p) return false; t[i] = a[i] ? B[p - R] : 0; } if (!b58tobin(b, &len, t) || len != 25 || b[0]) return false;
    if (!xrp58(b, 21, back, sizeof back) || strcmp(back, a)) return false; memcpy(out, b + 1, 20); return true;
}
void hash160_of(const uint8_t pub[33], uint8_t out[20]) { h160(pub, 33, out); }
/* SHA-512/256: SHA-512 with its own starting values, cut to 32 bytes (FIPS 180-4), for Algorand */
static void sha512_256(const uint8_t *in, size_t n, uint8_t out[32]) {
    static const uint64_t IV[8] = { 0x22312194FC2BF72CULL, 0x9F555FA3C84C64C2ULL, 0x2393B86B6F53B151ULL, 0x963877195940EABDULL,
                                    0x96283EE2A88EFFE3ULL, 0xBE5E1E2553863992ULL, 0x2B0199FC2C85B8AAULL, 0x0EB72DDC81C52CA2ULL };
    SHA512_CTX c; uint8_t h[64];
    sha512_Init(&c); memcpy(c.state, IV, sizeof IV);
    sha512_Update(&c, in, n); sha512_Final(&c, h);
    memcpy(out, h, 32);
}
static uint16_t crc16x(const uint8_t *d, size_t n) {
    uint16_t c = 0;
    for (size_t i = 0; i < n; i++) { c ^= (uint16_t)d[i] << 8; for (int k = 0; k < 8; k++) c = (c & 0x8000) ? (uint16_t)((c << 1) ^ 0x1021) : (uint16_t)(c << 1); }
    return c;
}
static void eth_like(const uint8_t pub33[33], char *out) {      /* 0x + EIP-55 checksum, as the app's ethereumAddress */
    extern void eth_address_of(const uint8_t pub33[33], char out[43]);
    eth_address_of(pub33, out);
}

static struct { bool on; uint32_t fp; uint8_t pub[AC_COUNT][ED_WATCHED][32]; } *ed_watch;   /* outside while nobody needs it */
static bool ed_is_shut(const ed_node *ed) { uint8_t any = 0; for (int i = 0; i < 32; i++) any |= ed->key[i]; return !any; }
void ed_watch_forget(void) { if (ed_watch) { memzero(ed_watch, sizeof *ed_watch); free(ed_watch); ed_watch = NULL; } }
void ed_shut(ed_node *ed, uint32_t fp) {
    if (!ed_watch) ed_watch = calloc(1, sizeof *ed_watch);
    if (ed_watch && !ed_is_shut(ed) && (!ed_watch->on || ed_watch->fp != fp)) {
        for (int c = 0; c < AC_COUNT; c++) if (APP_COINS[c].ed25519) for (uint32_t i = 0; i < ED_WATCHED; i++) { uint32_t p[5]; const int n = path_of(c, i, p); uint8_t key[32]; ed_path(ed, p, n, key); ed25519_publickey(key, ed_watch->pub[c][i]); memzero(key, sizeof key); }
        ed_watch->fp = fp; ed_watch->on = true;
    }
    memzero(ed, sizeof *ed);
}
/* A watch key that came by sound. Besides the accounts of the coins that go on from there, one address of each of three others */
static struct { bool on; uint8_t xrp[20], trx[20]; } seen;
void app_watch_forget(void) { if (!seen.on) return; memzero(&seen, sizeof seen); hd_watch_forget(); ed_watch_forget(); }
bool app_watch(hd_node *m, ed_node *ed, const char *text) {
    enum { HEAD = 13, N = 4 + COIN_KEYED * 65 + 32 + 20 + 20 }; if (strncasecmp(text, "CARDS:WATCH1:", HEAD)) return false; uint8_t *const b = malloc(N + 1); bool ok = b && b32_decode(text + HEAD, strlen(text + HEAD), b, N + 1) == N; const uint32_t fp = ok ? (uint32_t)b[0] << 24 | b[1] << 16 | b[2] << 8 | b[3] : 0;
    if (ok) { app_watch_forget(); ok = hd_watch_set(m, fp, (const uint8_t (*)[65])(b + 4)); } if (ok) { ed_watch_forget(); ok = (ed_watch = calloc(1, sizeof *ed_watch)) != NULL; } if (!ok) { hd_watch_forget(); free(b); return false; }
    const uint8_t *const at = b + 4 + COIN_KEYED * 65; memcpy(ed_watch->pub[AC_SOL][0], at, 32); ed_watch->fp = fp; ed_watch->on = true; memcpy(seen.xrp, at + 32, 20); memcpy(seen.trx, at + 52, 20); seen.on = true; memzero(ed, sizeof *ed); free(b); return true;
}
static uint32_t seen_of(int c) { for (int k = 0; k < COIN_KEYED; k++) if (c < AC_COUNT && !strcasecmp(COINS[k].tag, APP_COINS[c].id)) return 10000; return network_at(c) ? 10000 : c == AC_SOL || c == AC_XRP || c == AC_TRX; }   /* of how many addresses a watch key knows */
uint32_t app_addresses(int c, bool shut) { token_at(&c); return seen.on ? seen_of(c) : shut && APP_COINS[c].ed25519 ? ED_WATCHED : 10000; }

static bool key_of(const hd_node *m, const ed_node *ed, int c, uint32_t i, uint8_t key[32], uint8_t pub[33]) {
    uint32_t p[5]; int n = path_of(c, i, p);
    if (APP_COINS[c].ed25519) {
        if (!ed) return false;
        if (ed_is_shut(ed)) { if (i >= (seen.on ? c == AC_SOL : ED_WATCHED) || !ed_watch || !ed_watch->on || ed_watch->fp != hd_fingerprint(m)) return false; memzero(key, 32); memcpy(pub, ed_watch->pub[c][i], 32); return true; }
        ed_path(ed, p, n, key);
        ed25519_publickey(key, pub);                          /* 32 bytes */
        return true;
    }
    hd_node k;
    if (!hd_path(m, p, n, &k)) return false;
    memcpy(key, k.key, 32); memcpy(pub, k.pub, 33);
    hd_wipe(&k);
    return true;
}

bool app_public(const hd_node *m, const ed_node *ed, int c, uint32_t i, uint8_t pub[33]) { uint8_t key[32]; const bool ok = key_of(m, ed, c, i, key, pub); memzero(key, sizeof key); return ok; }
bool app_key(const hd_node *m, const ed_node *ed, int c, uint32_t i, uint8_t key[32], uint8_t pub[33]) { return !hd_is_shut(m) && !(APP_COINS[c].ed25519 && (!ed || ed_is_shut(ed))) && key_of(m, ed, c, i, key, pub); }

bool app_address(const hd_node *m, const ed_node *ed, int c, uint32_t i, char *out, size_t cap) {
    uint8_t key[32], pub[33], b[64], w[80]; size_t wn; bool ok = false;
    token_at(&c); if (c < 0 || c >= AC_COUNT || cap < 100) return false;
    if (seen.on && (c == AC_XRP || c == AC_TRX)) { if (i) return false; b[0] = c == AC_TRX ? 0x41 : 0; memcpy(b + 1, c == AC_TRX ? seen.trx : seen.xrp, 20); return c == AC_TRX ? b58chk(b, 21, out, cap) : xrp58(b, 21, out, cap); }
    if (!key_of(m, ed, c, i, key, pub)) return false;
    memzero(key, sizeof key);
    if (network_at(c)) { eth_like(pub, out); memzero(key, sizeof key); return true; }
    switch (c) {
    case AC_BTC: h160(pub, 33, b + 1); w[0] = 0; ok = to5(b + 1, 20, w + 1, &wn, sizeof w - 1) && bech32_encode(out, "bc", w, wn + 1, BECH32_ENCODING_BECH32); break;
    case AC_ETH: case AC_VET: eth_like(pub, out); ok = true; break;
    case AC_XRP: b[0] = 0; h160(pub, 33, b + 1); ok = xrp58(b, 21, out, cap); break;
    case AC_TRX: { uint8_t full[65], h[32]; ecdsa_uncompress_pubkey(&secp256k1, pub, full); keccak_256(full + 1, 64, h);
                   b[0] = 0x41; memcpy(b + 1, h + 12, 20); ok = b58chk(b, 21, out, cap); break; }
    case AC_DOGE: case AC_LTC: case AC_DASH:
        b[0] = c == AC_DOGE ? 0x1e : c == AC_LTC ? 0x30 : 0x4c; h160(pub, 33, b + 1); ok = b58chk(b, 21, out, cap); break;
    case AC_ZEC: b[0] = 0x1c; b[1] = 0xb8; h160(pub, 33, b + 2); ok = b58chk(b, 22, out, cap); break;
    case AC_ATOM: case AC_RUNE: h160(pub, 33, b); ok = to5(b, 20, w, &wn, sizeof w) && bech32_encode(out, c == AC_ATOM ? "cosmos" : "thor", w, wn, BECH32_ENCODING_BECH32); break;
    case AC_KAS: b[0] = 0; memcpy(b + 1, pub + 1, 32); ok = cash_addr_encode(out, "kaspa", b, 33); break;
    case AC_SOL: { size_t n = cap; ok = b58enc(out, &n, pub, 32); break; }
    case AC_XLM: { uint8_t s[35]; s[0] = 6 << 3; memcpy(s + 1, pub, 32); uint16_t x = crc16x(s, 33); s[33] = x & 0xff; s[34] = x >> 8;
                   ok = b32_encode(s, 35, out, cap) > 0; break; }
    case AC_NEAR: hex(pub, 32, out); ok = true; break;
    case AC_ALGO: { uint8_t s[36], h[32]; memcpy(s, pub, 32); sha512_256(pub, 32, h); memcpy(s + 32, h + 28, 4); ok = b32_encode(s, 36, out, cap) > 0; break; }
    }
    return ok;
}

bool app_secret(const hd_node *m, const ed_node *ed, int c, uint32_t i, char *out, size_t cap, const char **kind) {
    uint8_t key[32], pub[33], b[64];
    token_at(&c); if (c < 0 || c >= AC_COUNT || cap < 130 || hd_is_shut(m) || !key_of(m, ed, c, i, key, pub)) return false;
    bool ok = true;
    int wif = c == AC_BTC || c == AC_ZEC ? 0x80 : c == AC_LTC ? 0xb0 : c == AC_DOGE ? 0x9e : c == AC_DASH ? 0xcc : -1;
    if (wif >= 0) { b[0] = wif; memcpy(b + 1, key, 32); b[33] = 1; ok = b58chk(b, 34, out, cap); *kind = "WIF"; }
    else if (c == AC_SOL) { memcpy(b, key, 32); memcpy(b + 32, pub, 32); size_t n = cap; ok = b58enc(out, &n, b, 64); *kind = "base58"; }
    else { hex(key, 32, out); *kind = "hex"; }
    memzero(key, sizeof key); memzero(b, sizeof b);
    return ok;
}
