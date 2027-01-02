/* send.c - see send.h */
#include "send.h"
#include "internal.h"
#include "base58.h"
#include "segwit_addr.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define DUST 546                                             /* js/wallet.js COINS dust: a smaller one isn't passed on */

bool send_script(const coin_info *c, const char *a, uint8_t s[42], size_t *n) {
    int ver; uint8_t d[40], b[32]; size_t l = 0; if (strlen(a) >= MAX_ADDR) return false;
    if (segwit_addr_decode(&ver, d, &l, c->hrp, a) == 1) { if (!(ver == 0 && (l == 20 || l == 32)) && !(ver == 1 && l == 32)) return false; s[0] = ver ? 0x51 : 0; s[1] = (uint8_t)l; memcpy(s + 2, d, l); *n = l + 2; return true; }   /* the kinds that payment.c can show again */
    if (base58_decode_check(a, HASHER_SHA2D, b, sizeof b) != 21) return false;
    if (b[0] == c->p2pkh) { s[0] = 0x76; s[1] = 0xa9; s[2] = 20; memcpy(s + 3, b + 1, 20); s[23] = 0x88; s[24] = 0xac; *n = 25; return true; }
    if (b[0] == c->p2sh) { s[0] = 0xa9; s[1] = 20; memcpy(s + 2, b + 1, 20); s[22] = 0x87; *n = 23; return true; }
    return false;
}
int send_address(const char *t, char *to, size_t cap, char *amount, size_t amount_cap) {
    static const char pre[] = "CARDS:TO1:BTC:"; if (strncasecmp(t, pre, sizeof pre - 1)) return 0; t += sizeof pre - 1; char b[MAX_ADDR + 24]; const int k = b32_decode(t, strlen(t), (uint8_t *)b, sizeof b - 1); amount[0] = 0; if (k <= 0) return -1; b[k] = 0; if (strlen(b) != (size_t)k) return -1;
    char *const e = strchr(b, ':'); if (e) *e = 0; uint8_t s[42]; size_t l; uint64_t u; if (!b[0] || strlen(b) >= cap || !send_script(&COINS[COIN_BTC], b, s, &l)) return -1;
    strcpy(to, b); if (!strncmp(to, "BC1", 3)) for (char *p = to; *p; p++) *p = (char)tolower((unsigned char)*p);   /* it is shown as it is known */
    if (e && strlen(e + 1) < amount_cap && send_units(e + 1, COINS[COIN_BTC].decimals, &u) && u) strcpy(amount, e + 1); return 1;
}
bool send_units(const char *a, int decimals, uint64_t *units) {
    uint64_t v = 0; int after = -1, n = 0; for (; *a; a++) { if (*a == '.' && after < 0) { after = 0; continue; } if (*a < '0' || *a > '9' || (after >= 0 && ++after > decimals) || v > UINT64_MAX / 10 - 1) return false; v = v * 10 + (uint64_t)(*a - '0'); n++; }
    for (int k = after < 0 ? 0 : after; k < decimals; k++) { if (v > UINT64_MAX / 10 - 1) return false; v *= 10; } *units = v; return n > 0;
}

/* ---------- what the servers say ---------- */
static const char *after_key(const char *s, const char *end, const char *key) {   /* where the value of "key" begins, before end */
    const size_t l = strlen(key); for (const char *p = s; (p = strchr(p, '"')) && p + l + 2 < end; p++) if (!strncmp(p + 1, key, l) && p[l + 1] == '"') { p += l + 2; while (*p == ' ' || *p == ':' || *p == '\n' || *p == '\t' || *p == '\r') p++; return p < end ? p : NULL; } return NULL;
}
static bool whole_at(const char *p, uint64_t *v) { char *e; if (!p || *p < '0' || *p > '9') return false; *v = strtoull(p, &e, 10); return *e != '.' && *e != 'e' && *e != 'E'; }
int send_read_coins(const char *j, send_coin *out, int most) {
    while (isspace((unsigned char)*j)) j++; size_t n = strlen(j); while (n && isspace((unsigned char)j[n - 1])) n--; if (n < 2 || *j != '[' || j[n - 1] != ']') return -1; const char *const end = j + n; int k = 0;   /* an answer that was cut short counts for nothing */
    for (const char *p = after_key(j, end, "txid"), *q; p; p = q) {
        q = after_key(p, end, "txid"); const char *const to = q ? q : end; send_coin c; uint64_t vout; if (*p != '"') return -1;
        for (int i = 0; i < 32; i++) { int v = 0; for (int h = 1; h < 3; h++) { const char x = p[2 * i + h]; if (!isxdigit((unsigned char)x)) return -1; v = v * 16 + (x <= '9' ? x - '0' : (x | 32) - 'a' + 10); } c.txid[i] = (uint8_t)v; }
        if (p[65] != '"' || !whole_at(after_key(p, to, "vout"), &vout) || vout > UINT32_MAX || !whole_at(after_key(p, to, "value"), &c.value) || c.value > 2100000000000000) return -1;   /* more than there can ever be is no answer */
        c.vout = (uint32_t)vout;
        int at = k < most ? k : most; while (at > 0 && out[at - 1].value < c.value) { if (at < most) out[at] = out[at - 1]; at--; } if (at < most) { out[at] = c; if (k < most) k++; }
    }
    return k;
}
static bool rate_at(const char *j, const char *key, uint32_t *r) { const char *p = after_key(j, j + strlen(j), key); char *e; if (!p) return false; const double v = strtod(p, &e); if (e == p || !(v > 0) || v > 1e6) return false; *r = (uint32_t)fmax(1, ceil(v)); return true; }
bool send_read_rates(const char *j, uint32_t r[3]) {
    uint32_t least = 1; if (rate_at(j, "fastestFee", &r[2])) { if (!rate_at(j, "halfHourFee", &r[1]) || !rate_at(j, "hourFee", &r[0])) return false; if (rate_at(j, "minimumFee", &least) && least > r[0]) r[0] = least; return true; }
    return rate_at(j, "2", &r[2]) && rate_at(j, "3", &r[1]) && rate_at(j, "6", &r[0]);   /* by the blocks it may take */
}

/* ---------- which coins, and what it costs ---------- */
static uint64_t vsize(int in, int out) { return (uint64_t)(21 + 136 * in + 62 * out + 1) / 2; }   /* js/wallet.js vsize, for Bitcoin */
send_result send_plan_of(const coin_info *c, const send_coin *coins, int n, uint64_t amount, uint32_t rate, send_plan *o) {
    (void)c; memset(o, 0, sizeof *o); uint64_t sum = 0;
    if (amount == SEND_ALL) {
        if (n > SEND_MOST) return SEND_TOO_MANY; for (int i = 0; i < n; i++) sum += coins[i].value; o->inputs = n; o->fee = vsize(n, 1) * rate; if (sum < o->fee + DUST) return SEND_NOT_ENOUGH_FEE; o->amount = sum - o->fee; return SEND_OK;
    }
    if (amount < DUST) return SEND_TOO_SMALL; o->amount = amount;
    for (int i = 0; i < n; i++) {
        sum += coins[i].value; o->fee = vsize(i + 1, 2) * rate; o->inputs = i + 1; if (sum < amount + o->fee) continue; if (o->inputs > SEND_MOST) return SEND_TOO_MANY;
        o->change = sum - amount - o->fee; if (o->change < DUST) { o->fee += o->change; o->change = 0; } return SEND_OK;   /* too small to keep: it goes to the fee */
    }
    return SEND_NOT_ENOUGH;
}

/* ---------- the payment: a PSBT, as the app makes it ---------- */
typedef struct { uint8_t *p; size_t n, cap; bool bad; } out_t;
static void put(out_t *w, const void *d, size_t n) { if (w->bad || w->n + n > w->cap) { w->bad = true; return; } memcpy(w->p + w->n, d, n); w->n += n; }
static void num(out_t *w, uint64_t v, int n) { uint8_t b[8]; for (int i = 0; i < n; i++) b[i] = (uint8_t)(v >> 8 * i); put(w, b, (size_t)n); }
static void len(out_t *w, size_t v) { if (v < 0xfd) num(w, v, 1); else { num(w, 0xfd, 1); num(w, v, 2); } }
static void whose(out_t *w, uint8_t kind, const hd_node *m, const coin_info *c, uint32_t index, const uint8_t pub[33]) {   /* whose key it is: the wallet's number and the path */
    const uint32_t fp = hd_fingerprint(m); const uint8_t f[4] = { (uint8_t)(fp >> 24), (uint8_t)(fp >> 16), (uint8_t)(fp >> 8), (uint8_t)fp }; len(w, 34); num(w, kind, 1); put(w, pub, 33); len(w, 24); put(w, f, 4); for (int i = 0; i < 3; i++) num(w, c->account[i], 4); num(w, 0, 4); num(w, index, 4);
}
send_result send_build(const hd_node *m, const coin_info *c, uint32_t index, const send_coin *coins, const char *to, const send_plan *q, char *out, size_t cap) {
    uint8_t s[42], own[25]; size_t n, l; if (c->script != SCRIPT_P2WPKH || !send_script(c, to, s, &n)) return SEND_BAD_ADDRESS; uint64_t in = 0; for (int i = 0; i < q->inputs; i++) in += coins[i].value; if (!q->inputs || q->inputs > SEND_MOST || in != q->amount + q->fee + q->change) return SEND_NOT_ENOUGH;
    hd_node k; const uint32_t path[5] = { c->account[0], c->account[1], c->account[2], 0, index }; if (!hd_path(m, path, 5, &k)) return SEND_NO_ROOM; uint8_t pub[33], h[20]; memcpy(pub, k.pub, 33); hd_wipe(&k); hash160_of(pub, h); own[0] = 0; own[1] = 20; memcpy(own + 2, h, 20); l = 22;
    const size_t room = 300 + 160 * (size_t)q->inputs; out_t w = { malloc(room), 0, room, false }, t = { malloc(room), 0, room, false }; if (!w.p || !t.p) { free(w.p); free(t.p); return SEND_NO_ROOM; }
    num(&t, 2, 4); len(&t, (size_t)q->inputs); for (int i = 0; i < q->inputs; i++) { uint8_t id[32]; for (int b = 0; b < 32; b++) id[b] = coins[i].txid[31 - b]; put(&t, id, 32); num(&t, coins[i].vout, 4); len(&t, 0); num(&t, 0xffffffff, 4); }
    len(&t, q->change ? 2 : 1); num(&t, q->amount, 8); len(&t, n); put(&t, s, n); if (q->change) { num(&t, q->change, 8); len(&t, l); put(&t, own, l); } num(&t, 0, 4);
    put(&w, "psbt\xff", 5); len(&w, 1); num(&w, 0, 1); len(&w, t.n); put(&w, t.p, t.n); num(&w, 0, 1);
    for (int i = 0; i < q->inputs; i++) { len(&w, 1); num(&w, 1, 1); len(&w, 9 + l); num(&w, coins[i].value, 8); len(&w, l); put(&w, own, l); whose(&w, 6, m, c, index, pub); num(&w, 0, 1); }
    num(&w, 0, 1); if (q->change) { whose(&w, 2, m, c, index, pub); num(&w, 0, 1); }
    const int pre = snprintf(out, cap, "CARDS:SIGN1:%s:", c->tag); const bool ok = !w.bad && !t.bad && pre > 0 && (size_t)pre < cap && b32_encode(w.p, w.n, out + pre, cap - (size_t)pre); free(w.p); free(t.p); return ok ? SEND_OK : SEND_NO_ROOM;
}
