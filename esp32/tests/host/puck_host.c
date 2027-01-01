/* puck_host.c - the puck's wallet core on a computer, for tests against the app.
   puck_host "<words>" view | addr | read <text> | sign <text> | twostep <text|go signal> | sound <text> | parts <text> */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "puck_wallet.h"
#include "coins.h"

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: puck_host <words> <cmd> [text]\n"); return 2; }
    uint8_t seed[64]; hd_node m;
    if (!seed_from_words(argv[1], getenv("PASSPHRASE"), seed)) { printf("ERR bad words\n"); return 1; }
    hd_from_seed(&m, seed, 64);
    const char *cmd = argv[2], *text = argc > 3 ? argv[3] : "";
    static char out[16384]; char err[200], txid[67]; ed_node ed; ed_from_seed(&ed, seed); const bool shut = getenv("SHUT") != NULL;
    if (shut) { const uint32_t fp = hd_fingerprint(&m); if (!hd_shut(&m) || !hd_shut(&m)) return 1; ed_shut(&ed, fp); }   /* the keys put away, as behind a PIN */
    if (!strcmp(cmd, "view")) { uint8_t sol[33]; if (!view_key(&m, app_public(&m, &ed, AC_SOL, 0, sol) ? sol : NULL, out, sizeof out)) return 1; puts(out); return 0; }
    if (!strcmp(cmd, "all")) {   /* every coin of the app, addresses 0 and 1, with path and private key */
        const char *kind = "-";
        for (int c = 0; c < AC_COUNT; c++) for (uint32_t i = 0; i < 12; i += i < 2 ? 1 : 7) {
            char a[200], k[200], p[64];
            if (!app_address(&m, &ed, c, i, a, sizeof a) || (app_secret(&m, &ed, c, i, k, sizeof k, &kind) == shut)) { printf("%s %u ERR\n", APP_COINS[c].id, i); continue; }
            app_path_text(c, i, p, sizeof p); if (shut) snprintf(k, sizeof k, "locked");
            printf("%s %u %s %s %s %s\n", APP_COINS[c].id, i, a, p, kind, k);
        }
        return 0;
    }
    if (!strcmp(cmd, "addr")) { for (int i = 0; i < COIN_KEYED; i++) { first_address(&m, i, out, sizeof out); printf("%s %s\n", COINS[i].tag, out); } return 0; }
    if (!strcmp(cmd, "read")) {
        pay_summary s;
        if (!payment_read(text, &m, &ed, &s, err, sizeof err)) { printf("ERR %s\n", err); return 1; }
        char a[40];
        if (s.coin->kind == KIND_ACCOUNT) { printf("coin %s from %s to %s value %s feemax %s\n", APP_COINS[s.net->coin].id, s.eth_from, s.eth_to, s.eth_value, s.eth_fee_max); return 0; }
        printf("coin %s inputs %d\n", s.coin->tag, s.n_inputs);
        if (s.coin->kind == KIND_XRP) { if (s.has_tag) printf("tag %u\n", (unsigned)s.tag); else puts("no tag"); }
        for (int i = 0; i < s.n_sends; i++) { format_units(s.sends[i].amount, s.token ? s.token->decimals : s.coin->decimals, a, sizeof a); printf("send %s %s\n", s.sends[i].address, a); }
        format_units(s.change, s.coin->decimals, a, sizeof a); printf("change %s\n", a);
        format_units(s.fee, s.coin->decimals, a, sizeof a); printf("fee %s\n", a);
        printf("warn %d %d %d\n", s.warn_big_fee, s.warn_all_change, s.warn_unknown_output);
        return 0;
    }
    if (!strcmp(cmd, "sign")) {
        if (!payment_sign(text, &m, out, sizeof out, txid, err, sizeof err)) { printf("ERR %s\n", err); return 1; }
        printf("%s\n%s\n", out, txid); return 0;
    }
    if (!strcmp(cmd, "twice")) {   /* one signed, then another read and signed: text is both, with a | between */
        static char a[16384]; snprintf(a, sizeof a, "%s", text); char *b = strchr(a, '|'); if (!b) return 2; *b++ = 0; pay_summary s;
        if (!payment_sign(a, &m, out, sizeof out, txid, err, sizeof err)) { printf("ERR first %s\n", err); return 1; }
        if (!payment_read(b, &m, &ed, &s, err, sizeof err)) { printf("ERR read %s\n", err); return payment_sign(b, &m, out, sizeof out, txid, err, sizeof err) ? 3 : 1; } if (!payment_sign(b, &m, out, sizeof out, txid, err, sizeof err)) { printf("ERR %s\n", err); return 1; }
        printf("both %s\n", txid); return 0;
    }
    if (!strcmp(cmd, "twostep")) {   /* a payment, a | and its go signal: signed once, and then gone */
        static char a[4096]; snprintf(a, sizeof a, "%s", text); char *b = strchr(a, '|'); if (!b) return 2; *b++ = 0;
        if (!payment_keep(a, &m, &ed, err, sizeof err)) { printf("ERR %s\n", err); return 1; }
        if (payment_go(a, out, sizeof out) || !payment_go(b, out, sizeof out)) { printf("ERR go\n"); return 1; } puts(out); if (payment_kept() || payment_go(b, out, sizeof out)) puts("ERR twice"); return 0;
    }
    if (!strcmp(cmd, "sound")) {   /* frames, shuffled, back to text */
        static uint8_t fr[SOUND_MAX_FRAMES][4 + SOUND_FRAME_DATA]; size_t ln[SOUND_MAX_FRAMES];
        int n = sound_frames(text, 0x5a, fr, ln, SOUND_MAX_FRAMES);
        if (!n) { printf("ERR frames\n"); return 1; }
        static sound_joiner j; sound_reset(&j); int r = 0;
        for (int i = n - 1; i >= 0; i--) { r = sound_add(&j, fr[i], ln[i], out, sizeof out); if (i == n - 1 && n > 1) sound_add(&j, fr[i], ln[i], out, sizeof out); }
        printf("%d frames, longest %zu bytes, result %d\n%s\n", n, ln[0], r, out); return 0;
    }
    if (!strcmp(cmd, "parts")) {
        static char p[64][256]; int n = text_to_parts(text, 150, p, 64);
        for (int i = 0; i < n; i++) puts(p[i]); return 0;
    }
    return 2;
}

/* trezor-crypto asks the platform for random bytes; signing itself never uses them (RFC 6979). */
void random_buffer(uint8_t *buf, size_t len) {
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f || fread(buf, 1, len, f) != len) abort();
    fclose(f);
}

void tc_fault_handler(const char *msg) { fprintf(stderr, "crypto fault: %s\n", msg); abort(); }
/* parts.c can open locked sound, which the host tool doesn't hear: its tests are seal_test.c */
int seal_open(const uint8_t *e, size_t n, uint8_t *m, size_t cap) { (void)e; (void)n; (void)m; (void)cap; return -1; }
