#include "pin.h"
#include <string.h>
#include "sha2.h"
#include "rand.h"
#include "memzero.h"
/* The wait after the first wrong PIN, the second and so on: none after the first, which is a slip of the finger more often than a guess. After the tenth nothing is left to wait for */
const uint32_t PIN_WAIT_S[PIN_TRIES - 1] = { 0, 30, 30, 5 * 60, 10 * 60, 3600, 4 * 3600, 24 * 3600, 5 * 24 * 3600 };
#define SAVE_S 60                                           /* what is left is written so often; the cable pulled in between makes the wait longer by that at most, never shorter */

void tries_start(pin_tries *t, const pin_store *s) {
    memset(t, 0, sizeof *t); random_buffer(t->salt, sizeof t->salt);
    if (!s->load(&t->c)) t->c = (pin_count){ 0, 0 }; if (t->c.wrong > PIN_TRIES) t->c.wrong = PIN_TRIES;
    if (t->c.wrong && t->c.wrong < PIN_TRIES && t->c.left_s > PIN_WAIT_S[t->c.wrong - 1]) t->c.left_s = PIN_WAIT_S[t->c.wrong - 1];
    t->spent = t->c.wrong >= PIN_TRIES;                     /* the tenth was begun, and the power went before it said right: it counts as wrong, or pulling the cable would give any number of tenth tries */
}
bool tries_over(const pin_tries *t) { return t->spent; }
uint32_t tries_left_s(const pin_tries *t) { return t->c.left_s; }
int tries_left(const pin_tries *t) { return PIN_TRIES - t->c.wrong; }
static void mark(const pin_tries *t, const char *pin, uint8_t out[32]) { SHA256_CTX c; sha256_Init(&c); sha256_Update(&c, t->salt, sizeof t->salt); sha256_Update(&c, (const uint8_t *)pin, strlen(pin)); sha256_Final(&c, out); }
try_may tries_begin(pin_tries *t, const pin_store *s, const char *pin) {
    if (t->spent || t->c.left_s) return TRY_WAIT;
    if (t->has_last) { uint8_t m[32]; mark(t, pin, m); const bool same = !memcmp(m, t->last, 32); memzero(m, sizeof m); if (same) return TRY_SAME; }
    const pin_count was = t->c, now = { (uint8_t)(was.wrong + 1), was.wrong + 1 < PIN_TRIES ? PIN_WAIT_S[was.wrong] : 0 };
    if (!s->save(&now)) return TRY_FAULT;                   /* not written down: the PIN isn't looked at */
    t->was = was; t->c = now; t->unsaved_s = 0; return TRY_GO;
}
void tries_undo(pin_tries *t, const pin_store *s) { if (s->save(&t->was)) t->c = t->was; }
bool tries_right(pin_tries *t, const pin_store *s) { const pin_count none = { 0, 0 }; if (!s->save(&none)) return false; t->c = none; t->unsaved_s = 0; t->has_last = false; memzero(t->last, sizeof t->last); return true; }
void tries_wrong(pin_tries *t, const char *pin) { mark(t, pin, t->last); t->has_last = true; t->spent = t->c.wrong >= PIN_TRIES; }
void tries_pass(pin_tries *t, const pin_store *s, uint32_t sec) {
    if (!t->c.left_s || !sec) return; t->c.left_s -= sec < t->c.left_s ? sec : t->c.left_s; t->unsaved_s += sec;
    if (t->unsaved_s >= SAVE_S || !t->c.left_s) { if (s->save(&t->c)) t->unsaved_s = 0; }
}
