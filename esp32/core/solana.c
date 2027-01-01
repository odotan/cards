/*
 * solana.c - Solana payments: read and check one, keep it until its go signal, sign it once. js/wallet.js, part 7, makes them and says why it goes in two steps.
 *
 * The device never takes over bytes to sign: it reads who gets how much out of a small JSON,
 *   {"i":0,"from":"..","to":"..","value":"lamports","cu":600,"price":"200000"}
 * and writes the whole message itself: a plain transfer from its own address, with the room and the price that the fee comes from. So nothing that isn't on the screen can be in it.
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "internal.h"
#include "words_data.h"
#include "ed25519.h"
#include "base58.h"
#include "memzero.h"

#define BASE_FEE 5000                                       /* lamports for the one signature */
#define MSG_LEN 202
#define HASH_AT 132                                         /* where the go signal goes */
typedef struct { uint32_t i, cu; uint64_t value, price, fee; uint8_t to[32]; char to_text[MAX_ADDR]; } sol_pay;

static bool point(const char *t, uint8_t out[32]) { size_t n = 32; uint8_t b[32]; if (strlen(t) > 44 || !b58tobin(b, &n, t) || n != 32) return false; memcpy(out, b, 32); return true; }
static bool number(const char *js, const char *key, uint64_t most, uint64_t *v) {
    char t[24]; if (!json_get(js, key, t, sizeof t)) return false; *v = 0;
    for (const char *p = t; *p; p++) { if (!isdigit((unsigned char)*p) || *v > (UINT64_MAX - 9) / 10) return false; *v = *v * 10 + (uint64_t)(*p - '0'); } return *v <= most;
}
static bool parse(const uint8_t *d, size_t n, const hd_node *m, const ed_node *ed, sol_pay *p, char *err, size_t errlen) {
    char js[400], t[64]; uint64_t i, cu; uint8_t from[32], own[33]; memset(p, 0, sizeof *p); if (n >= sizeof js) goto bad; memcpy(js, d, n); js[n] = 0;
    if (!number(js, "i", 0x7fffffff, &i) || !number(js, "cu", 1400000, &cu) || !number(js, "value", INT64_MAX, &p->value) || !number(js, "price", UINT64_MAX / 1400000 - 1, &p->price)) goto bad;
    if (!json_get(js, "from", t, sizeof t) || !point(t, from) || !json_get(js, "to", p->to_text, sizeof p->to_text) || !point(p->to_text, p->to)) goto bad;
    p->i = (uint32_t)i; p->cu = (uint32_t)cu; p->fee = BASE_FEE + (cu * p->price + 999999) / 1000000; if (p->fee > INT64_MAX - p->value || !p->value) goto bad;
    if (!app_public(m, ed, AC_SOL, p->i, own) || memcmp(own, from, 32) || !memcmp(from, p->to, 32)) { if (err) snprintf(err, errlen, "%s", W_PAYMENT_ANOTHER_WALLET); return false; }
    return true;
bad:
    if (err) snprintf(err, errlen, "%s", W_PAYMENT_TRANSACTION_DAMAGED_DOES_NOT); return false;
}
bool sol_read(const uint8_t *d, size_t n, const hd_node *master, const ed_node *ed, pay_summary *s, char *err, size_t errlen) {
    sol_pay p; if (!parse(d, n, master, ed, &p, err, errlen)) return false;
    s->coin = &COINS[COIN_SOL]; s->n_inputs = s->n_sends = 1; snprintf(s->sends[0].address, MAX_ADDR, "%s", p.to_text); s->sends[0].amount = p.value; s->fee = p.fee; s->total = p.value + p.fee; s->warn_big_fee = p.fee > p.value / 10 && p.fee > 10000; return true;
}

static uint8_t *bytes(uint8_t *w, const void *d, size_t n) { memcpy(w, d, n); return w + n; }
static uint8_t *low(uint8_t *w, uint64_t v, int n) { for (int i = 0; i < n; i++) *w++ = (uint8_t)(v >> (8 * i)); return w; }
static size_t message(const sol_pay *p, const uint8_t from[32], uint8_t *out) {   /* the same bytes as js/wallet.js solMessage, with no go signal yet */
    static const uint8_t ROOM[32] = { 3, 6, 70, 111, 229, 33, 23, 50, 255, 236, 173, 186, 114, 195, 155, 231, 188, 140, 229, 187, 197, 247, 18, 107, 44, 67, 155, 58, 64, 0, 0, 0 };   /* ComputeBudget111111111111111111111111111111 */
    uint8_t *w = bytes(out, (const uint8_t[]){ 1, 0, 2, 4 }, 4); w = bytes(w, from, 32); w = bytes(w, p->to, 32); memset(w, 0, 32); w += 32; w = bytes(w, ROOM, 32); memset(w, 0, 32); w += 32; *w++ = 3;
    w = bytes(w, (const uint8_t[]){ 3, 0, 5, 2 }, 4); w = low(w, p->cu, 4); w = bytes(w, (const uint8_t[]){ 3, 0, 9, 3 }, 4); w = low(w, p->price, 8); w = bytes(w, (const uint8_t[]){ 2, 2, 0, 1, 12 }, 5); w = low(w, 2, 4); w = low(w, p->value, 8);
    return (size_t)(w - out);
}

static struct { bool on; uint8_t key[32], msg[MSG_LEN]; } kept;
void payment_drop(void) { memzero(&kept, sizeof kept); }
bool payment_kept(void) { return kept.on; }
bool payment_in_two(const char *text) { while (*text && isspace((unsigned char)*text)) text++; return !strncasecmp(text, "CARDS:SIGN1:SOL:", 16); }
bool payment_keep(const char *text, const hd_node *master, const ed_node *ed, char *err, size_t errlen) {
    payment_drop(); const coin_info *c; size_t n; uint8_t *d = split_text(text, "SIGN1", &c, &n, err, errlen), pub[33]; if (!d) return false; sol_pay p; bool ok = c->kind == KIND_SOLANA && parse(d, n, master, ed, &p, err, errlen); free(d); if (!ok) return false;
    if (!app_key(master, ed, AC_SOL, p.i, kept.key, pub)) { payment_drop(); snprintf(err, errlen, "%s", W_PAYMENT_KEYS_ARE_LOCKED); return false; }
    _Static_assert(HASH_AT + 32 < MSG_LEN, "the go signal is in the message"); if (message(&p, pub, kept.msg) != MSG_LEN) { payment_drop(); return false; } return kept.on = true;
}
bool payment_go(const char *stamp, char *out, size_t cap) {
    const coin_info *c; size_t n; if (!kept.on) return false; uint8_t *d = split_text(stamp, "STAMP1", &c, &n, NULL, 0); if (!d) return false; const bool good = c->kind == KIND_SOLANA && n == 32; if (good) memcpy(kept.msg + HASH_AT, d, 32); free(d); if (!good) return false;
    ed25519_signature sig; ed25519_sign(kept.msg, sizeof kept.msg, kept.key, sig); payment_drop(); return finish_text(COINS[COIN_SOL].tag, sig, sizeof sig, out, cap);
}
