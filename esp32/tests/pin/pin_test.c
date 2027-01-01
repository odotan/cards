/* The PIN's locking, waits and flash, on this computer: make pin. With arguments it is the card half of card-test.mjs. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include "pin.h"
#include "pinstore.h"
#include "seedstore.h"
#include "nvs.h"
#include <sanitizer/lsan_interface.h>
#include "crypto_scrypt_smix.h"
#include "pbkdf2.h"
#include "old_short.h"
void random_buffer(uint8_t *b, size_t n) { static int f; if (!f) f = open("/dev/urandom", O_RDONLY); if (read(f, b, n) != (ssize_t)n) abort(); }
uint32_t random32(void) { uint32_t v; random_buffer((uint8_t *)&v, 4); return v; }
static int bad, all; static void ok(bool v, const char *what) { all++; if (!v) { bad++; printf("WRONG: %s\n", what); } }
static size_t most = 1u << 20; static int rounds;
static void *take(size_t n) { return n > most ? NULL : aligned_alloc(64, (n + 63) & ~(size_t)63); }
static uint32_t ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint32_t)(t.tv_sec * 1000 + t.tv_nsec / 1000000); }
static uint32_t slow_ms(void) { static uint32_t t; return t += 700; }
static void round_(int i, int n) { rounds++; }
static bool chip(uint8_t x[32]) { for (int i = 0; i < 32; i++) x[i] ^= 0x5a; return true; }
static bool other_chip(uint8_t x[32]) { for (int i = 0; i < 32; i++) x[i] ^= 0x5b; return true; }
static const pin_host pc = { take, free, slow_ms, round_, NULL }, chipped = { take, free, ms, NULL, chip }, moved = { take, free, ms, NULL, other_chip }, big = { take, free, slow_ms, NULL, NULL };

static void rfc(const char *pw, const char *salt, int log2n, int r, int p, const char *want) {
    uint8_t *b = take(128 * r * p), *v = take((size_t)128 * r << log2n), *xy = take(256 * r + 64), out[64]; char h[129];
    pbkdf2_hmac_sha256((const uint8_t *)pw, (int)strlen(pw), (const uint8_t *)salt, (int)strlen(salt), 1, b, 128 * r * p);
    for (int i = 0; i < p; i++) crypto_scrypt_smix(b + i * 128 * r, r, 1ull << log2n, v, xy);
    pbkdf2_hmac_sha256((const uint8_t *)pw, (int)strlen(pw), b, 128 * r * p, 1, out, 64); for (int i = 0; i < 64; i++) sprintf(h + 2 * i, "%02x", out[i]);
    ok(!strcmp(h, want), "RFC 7914"); free(b); free(v); free(xy);
}
#define W1 "legal winner thank year wave sausage worth useful legal winner thank yellow"
#define W2 "letter advice cage absurd amount doctor acoustic avoid letter advice cage above"
static char w[300], p[260];
static bool open_is(int k, const char *words, const char *pass) { return puck_seed_read(k, w, 300, p, 260) && !strcmp(w, words) && !strcmp(p, pass); }
static bool safe_is(const uint8_t *key, int k, const char *words, const char *pass) { return pin_read(key, k, w, 300, p, 260) && !strcmp(w, words) && !strcmp(p, pass); }
static void two(void) { flash_clear(); puck_seed_save(0, W1, ""); puck_seed_save(3, W2, "a second word"); pin_begin(&pc); }
static void wait_out(void) { while (pin_wait_s()) pin_seconds(pin_wait_s() > 3600 ? 3600 : 1); }

/* The power goes at every change there is, one after the other; act is what was going on, whole says what has to hold after the next start */
static void cuts(const char *what, void (*before)(void), void (*act)(void), bool (*whole)(pin_start)) {
    __lsan_disable(); before(); flash_copy(0); changes = 0; act(); const int n = changes; ok(n > 0, what);
    for (volatile int i = 1; i <= n; i++) {
        flash_copy(1); pin_begin(&pc); flash_copy(1); cut = i; if (!setjmp(power)) { act(); cut = 0; }
        cut = 0; const pin_start s = pin_begin(&pc); if (!whole(s)) { printf("cut at %d of %d: ", i, n); ok(false, what); } else all++;
        flash_copy(1); pin_begin(&pc); flash_copy(1); cut = i; if (!setjmp(power)) act();
        for (volatile int j = 1; j < 40; j += 3) { cut = j; if (!setjmp(power)) { pin_begin(&pc); cut = 0; break; } } cut = 0; ok(whole(pin_begin(&pc)), "cut short, then the start cut short too");
    }
    printf("%-34s power cut at each of %d changes\n", what, n); __lsan_enable();
}
static uint8_t key[32];
static bool nothing_open(void) { return !puck_seed_exists(-1) && !flash_holds("legal") && !flash_holds("advice") && !flash_holds("second"); }
static bool both_open(void) { return open_is(0, W1, "") && open_is(3, W2, "a second word"); }
static bool opens(const char *pin) { return pin_ask(pin, key) == PIN_YES && safe_is(key, 0, W1, "") && safe_is(key, 3, W2, "a second word"); }
static void on(void) { pin_turn_on("582913", PIN_SIX, NULL); }
static bool on_or_off(pin_start s) { return s == START_NO_PIN ? both_open() && !pin_has(0) && !flash_holds("tries") : s == START_PIN && nothing_open() && opens("582913"); }
static void two_on(void) { two(); on(); opens("582913"); }
static void other(void) { pin_change(key, "hunter-42", PIN_LETTERS); }
static bool old_or_new(pin_start s) { return s == START_PIN && nothing_open() && (opens("582913") || (wait_out(), opens("hunter-42"))); }
static void off(void) { pin_turn_off(key); }
static void nine(void) { two_on(); for (int i = 0; i < 9; i++) { char t[8]; sprintf(t, "11111%d", i); pin_ask(t, key); wait_out(); } }
static void tenth(void) { pin_ask("000001", key); }
static bool nine_or_gone(pin_start s) { return s == START_PIN ? pin_tries_left() == 1 : (s == START_GONE || s == START_NO_PIN) && nothing_open() && !pin_has(0) && !pin_has(3) && !flash_holds("JP") && pin_tries_left() == 10; }
static void first(void) { pin_ask("111111", key); }
static bool counted(pin_start s) { return s == START_PIN && ((pin_tries_left() == 9 && pin_wait_s() == 30) || (pin_tries_left() == 10 && !pin_wait_s())); }
static void right(void) { pin_ask("582913", key); }
static bool right_whole(pin_start s) { return s == START_PIN && counted(s) && (wait_out(), opens("582913")) && pin_tries_left() == 10; }

int main(int c, char **a) {
    if (c > 1) {
        most = 8u << 20; static char text[CARD_TEXT];
        if (!strcmp(a[1], "shut")) { if (card_shut(&pc, atoi(a[2]), a[3], (pin_work){ 10, 8, 2 }, a[4], a[5], text, sizeof text) != PIN_OPEN) return 1; fputs(text, stdout); return 0; }
        text[fread(text, 1, sizeof text - 1, stdin)] = 0; const pin_result r = card_open(&pc, a[2], text, w, 300, p, 260); printf("%d\n%s\n%s\n", r, w, p); return 0;
    }
    rfc("", "", 4, 1, 1, "77d6576238657b203b19ca42c18a0497f16b4844e3074ae8dfdffa3fede21442fcd0069ded0948f8326a753a0fc81f17e8d3e0fb2e0d3628cf35e20c38d18906");
    rfc("password", "NaCl", 10, 8, 16, "fdbabe1c9d3472007856e7190d01e9fe7c6ad7cbc8237830e77376634b3731622eaf30d92e22a3886ff109279d9830dac727afb94a83ee6d8360cbdfa2cc0640");
    most = 32u << 20; rfc("pleaseletmein", "SodiumChloride", 14, 8, 1, "7023bdcb3afd7348461c06cd81fd38ebfda8fbba904f8e3ea9b543f6545da1f2d5432955613f0fcf62d49705242a9af9e61e85dc0d651e40dfcf017b45575887"); most = 1u << 20;

    ok(pin_may("000000", PIN_SIX) && !pin_may("00000", PIN_SIX) && !pin_may("0000000", PIN_SIX) && !pin_may("12345a", PIN_SIX), "six digits");
    ok(!pin_may("12345", PIN_DIGITS) && pin_may("123456", PIN_DIGITS) && pin_may("31415926535897932384", PIN_DIGITS) && !pin_may("1234a6", PIN_DIGITS) && !pin_may("abcde", PIN_LETTERS) && pin_may("abcd1!", PIN_LETTERS) && !pin_may("abcd 1", PIN_LETTERS), "other lengths");
    char longest[80]; memset(longest, '7', 80); longest[64] = 0; ok(pin_may(longest, PIN_DIGITS), "64"); longest[64] = '7'; longest[65] = 0; ok(!pin_may(longest, PIN_DIGITS), "65");
    ok(pin_plain("111111") && pin_plain("123456") && pin_plain("987654") && !pin_plain("582913") && !pin_plain("112233"), "plain ones");

    most = 5u << 20; pin_work k = pin_work_fit(&big, 2100, 1u << 20); ok(k.log2n == 11 && k.r == 8 && k.p == 3, "2 MB, three rounds of 700 ms in 2.1 s");
    most = 3u << 19; k = pin_work_fit(&big, 2100, 0); ok(k.log2n == 10, "1 MB where 2 isn't free"); most = 1000; k = pin_work_fit(&big, 2100, 0); ok(!k.log2n, "nothing free"); most = 1u << 20;

    const pin_work little = { 6, 8, 2 }; uint8_t lock[PIN_LOCK], got[32], safe[PIN_SAFE], safe2[PIN_SAFE]; pin_new_key(key); rounds = 0;
    ok(pin_lock(&pc, "582913", PIN_SIX, little, key, lock) == PIN_OPEN && rounds == 2 && pin_open(&pc, "582913", lock, got) == PIN_OPEN && !memcmp(got, key, 32), "opens");
    ok(pin_open(&pc, "582914", lock, got) == PIN_WRONG && !memcmp(got, (uint8_t[32]){ 0 }, 32), "a wrong PIN");
    int turned = 0; for (int i = 0; i < (PIN_LOCK - 2) * 8; i++) { lock[i / 8] ^= 1 << i % 8; if (i / 8 == 5 || (i / 8 == 4 && i % 8 > 3) || pin_open(&pc, "582913", lock, got) == PIN_OPEN) turned += pin_open(&pc, "582913", lock, got) == PIN_OPEN; lock[i / 8] ^= 1 << i % 8; } ok(!turned, "a lock with any one bit changed");
    ok(pin_lock(&chipped, "582913", PIN_SIX, little, key, lock) == PIN_OPEN && pin_open(&chipped, "582913", lock, got) == PIN_OPEN && pin_open(&moved, "582913", lock, got) == PIN_WRONG && pin_open(&pc, "582913", lock, got) == PIN_BROKEN, "with the chip's secret only that chip opens it");
    ok(pin_safe_shut(key, 2, W1, "x", safe) && pin_safe_shut(key, 2, W1, "x", safe2) && memcmp(safe, safe2, PIN_SAFE), "a safe is never the same twice"); ok(pin_safe_open(key, 2, safe, w, 300, p, 260) && !strcmp(w, W1) && !strcmp(p, "x"), "a safe opens");
    ok(!pin_safe_open(key, 1, safe, w, 300, p, 260) && !w[0], "a safe in another's place"); safe[100] ^= 1; ok(!pin_safe_open(key, 2, safe, w, 300, p, 260), "a changed safe");
    char full[260]; memset(full, 'q', 259); full[259] = 0; ok(pin_safe_shut(key, 0, W1, full, safe) && pin_safe_open(key, 0, safe, w, 300, p, 260) && !strcmp(p, full), "the longest passphrase");

    static char text[CARD_TEXT]; card_kind ck; ok(card_shut(&pc, CARD_PASSWORD, "pass word \xc3\xa9", little, W2, "p", text, sizeof text) == PIN_OPEN && card_locked(text, &ck) && ck == CARD_PASSWORD && strlen(text) < CARD_TEXT - 1, "a card copy");
    ok(card_open(&pc, "pass word \xc3\xa9", text, w, 300, p, 260) == PIN_OPEN && !strcmp(w, W2) && !strcmp(p, "p") && card_open(&pc, "Pass word", text, w, 300, p, 260) == PIN_WRONG && !w[0], "a card copy opens with its password only");
    char *at = strstr(text, " 6 8 2 "); at[1] = '7'; ok(card_open(&pc, "pass word \xc3\xa9", text, w, 300, p, 260) == PIN_WRONG, "a changed card"); memcpy(at, " 9999999", 8); ok(card_open(&pc, "x", text, w, 300, p, 260) == PIN_BROKEN, "a card that asks for too much");
    text[200] = 0; ok(card_open(&pc, "x", text, w, 300, p, 260) == PIN_BROKEN && card_open(&pc, "x", "", w, 300, p, 260) == PIN_BROKEN && card_open(&pc, "x", "#", w, 300, p, 260) == PIN_BROKEN && !card_locked(W1, NULL), "half a card, an empty one, plain words");

    most = 70000; two(); most = 2u << 20; ok(!pin_is_on(NULL) && both_open(), "no PIN to start with");
    two(); ok(pin_turn_on("582913", PIN_SIX, NULL) && nothing_open() && opens("582913"), "on: nothing readable is left"); pin_kind kind; ok(pin_is_on(&kind) && kind == PIN_SIX, "its kind");
    ok(pin_keep(key, 5, W2, "") && pin_read(key, 5, w, 300, p, 260) && !strcmp(w, W2) && !puck_seed_exists(-1), "a new wallet goes straight behind it"); ok(pin_drop(5) && !pin_has(5) && pin_has(3), "one of them away");
    { uint8_t wrong[32]; memcpy(wrong, key, 32); wrong[7] ^= 1; ok(!pin_change(wrong, "1234567", PIN_DIGITS) && pin_has(0), "a key that doesn't open what is kept changes nothing"); }
    ok(pin_change(key, "1234567", PIN_DIGITS) && pin_is_on(&kind) && kind == PIN_DIGITS && pin_ask("582913", key) == PIN_NO, "changed: the old one is wrong now"); wait_out(); ok(opens("1234567"), "the new one opens"); ok(pin_turn_off(key) && both_open() && !pin_has(0) && !flash_holds("JP"), "off: as it was");

    two_on(); const uint32_t want[9] = { 30, 30, 300, 600, 3600, 14400, 86400, 432000, 864000 }; uint32_t sum = 0;
    for (int i = 0; i < 9; i++) {
        char t[8]; sprintf(t, "77777%d", i); ok(pin_ask(t, key) == PIN_NO && pin_wait_s() == want[i] && pin_tries_left() == 9 - i, "the waits"); sum += want[i];
        ok(pin_ask("582913", key) == PIN_LATER, "even the right one has to wait"); pin_seconds(7); ok(pin_wait_s() == want[i] - 7, "seven seconds"); pin_begin(&pc); ok(pin_wait_s() == want[i], "a restart gives nothing"); pin_seconds(25); pin_seconds(want[i] > 60 ? 35 : 0); pin_begin(&pc);
        ok(pin_wait_s() == (want[i] > 60 ? want[i] - 60 : want[i]), "a minute gone by is kept"); wait_out(); pin_begin(&pc); ok(!pin_wait_s(), "over is over"); if (i == 3) { ok(pin_ask("999999", key) == PIN_NO, "") ; two_on(); for (int j = 0; j <= 3; j++) { sprintf(t, "77777%d", j); pin_ask(t, key); wait_out(); } }
    }
    ok(sum == 1401360 && pin_ask("000000", key) == PIN_GONE && !pin_is_on(NULL) && !pin_has(0) && nothing_open() && !flash_holds("JP"), "the tenth erases");
    nine(); ok(opens("582913") && pin_tries_left() == 10, "the tenth, and right: nothing is erased, and it starts anew");
    two_on(); ok(pin_ask("111111", key) == PIN_NO && (wait_out(), pin_ask("111111", key)) == PIN_JUST_NOW && pin_tries_left() == 9 && !pin_wait_s() && pin_ask("111112", key) == PIN_NO && pin_tries_left() == 8, "the same wrong one twice counts once");
    two_on(); broken = 1; ok(pin_ask("111111", key) == PIN_FAULT, "what can't be counted isn't looked at"); broken = 0; most = 1000; ok(pin_ask("582913", key) == PIN_AGAIN && pin_tries_left() == 10 && !pin_wait_s(), "no memory: not counted"); most = 2u << 20; ok(opens("582913"), "then it opens");
    flash_clear(); nvs_set_blob(1, "lock", OLD_LOCK, sizeof OLD_LOCK); nvs_set_blob(1, "s0", OLD_SAFE, sizeof OLD_SAFE); ok(pin_begin(&pc) == START_PIN && pin_is_on(&kind) && kind == PIN_DIGITS && pin_ask("8302", key) == PIN_YES && pin_read(key, 0, w, 300, p, 260) && !strncmp(w, "abandon", 7), "four digits, set with 1.1.537, still open");
    ok(!pin_change(key, "1234", PIN_DIGITS) && pin_ask("8302", key) == PIN_YES && pin_change(key, "123457", PIN_SIX) && pin_ask("123457", key) == PIN_YES, "but a new one has six or more");
    two_on(); flash_flip("lock"); ok(pin_begin(&pc) == START_UNREAD && pin_has(0) && pin_ask("582913", key) == PIN_FAULT && !pin_turn_on("222222", PIN_SIX, NULL) && pin_has(3), "a lock that can't be read keeps its safes"); flash_flip("lock"); ok(pin_begin(&pc) == START_PIN && opens("582913"), "and opens once it can");

    most = 1u << 20;
    cuts("turning the PIN on", two, on, on_or_off); cuts("another PIN", two_on, other, old_or_new); cuts("turning it off", two_on, off, on_or_off); cuts("a wrong PIN", two_on, first, counted); cuts("the right PIN", two_on, right, right_whole); cuts("the tenth wrong PIN", nine, tenth, nine_or_gone);
    printf("%d of %d right\n", all - bad, all); return bad != 0;
}
