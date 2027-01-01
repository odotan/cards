#include "pinstore.h"
#include <stdlib.h>
#include <string.h>
#include "nvs.h"
#include "seedstore.h"
#include "memzero.h"
#define ROOM "seed"                                         /* beside the open seeds, so that whatever erases those erases these */
#define TIME_MS 2000                                        /* how long one PIN takes to look at */
static const pin_host *host; static pin_tries tries;

static bool get(const char *name, void *b, size_t n) { nvs_handle_t h; size_t m = n; if (nvs_open(ROOM, NVS_READONLY, &h) != ESP_OK) return false; const bool ok = nvs_get_blob(h, name, b, &m) == ESP_OK && m == n; nvs_close(h); return ok; }
static bool put(const char *name, const void *b, size_t n) {   /* written, then read back */
    nvs_handle_t h; if (nvs_open(ROOM, NVS_READWRITE, &h) != ESP_OK) return false; const bool ok = nvs_set_blob(h, name, b, n) == ESP_OK && nvs_commit(h) == ESP_OK; nvs_close(h); if (!ok) return false;
    uint8_t *const was = malloc(n); const bool same = was && get(name, was, n) && !memcmp(was, b, n); if (was) memzero(was, n); free(was); return same;
}
static bool drop(const char *name) { nvs_handle_t h; if (nvs_open(ROOM, NVS_READWRITE, &h) != ESP_OK) return false; const esp_err_t e = nvs_erase_key(h, name); const bool ok = (e == ESP_OK || e == ESP_ERR_NVS_NOT_FOUND) && nvs_commit(h) == ESP_OK; nvs_close(h); return ok; }
static const char *safe_of(int k) { static char s[3] = "s0"; s[1] = (char)('0' + k); return s; }
static bool count_load(pin_count *c) { uint8_t b[5]; if (!get("tries", b, sizeof b)) return false; *c = (pin_count){ b[0], b[1] | b[2] << 8 | b[3] << 16 | (uint32_t)b[4] << 24 }; return true; }
static bool count_save(const pin_count *c) { const uint8_t b[5] = { c->wrong, (uint8_t)c->left_s, (uint8_t)(c->left_s >> 8), (uint8_t)(c->left_s >> 16), (uint8_t)(c->left_s >> 24) }; return put("tries", b, sizeof b); }
static const pin_store store = { count_load, count_save };

typedef enum { NO_LOCK, LOCK, LOCK_UNREAD } lock_is;
/* Only what the flash says for sure isn't there counts as not there: a lock that can't be read, or is of a newer kind, keeps its safes */
static lock_is lock_read(uint8_t l[PIN_LOCK]) {
    nvs_handle_t h; size_t n = 0; const esp_err_t o = nvs_open(ROOM, NVS_READONLY, &h); if (o != ESP_OK) return o == ESP_ERR_NVS_NOT_FOUND ? NO_LOCK : LOCK_UNREAD;
    const esp_err_t e = nvs_get_blob(h, "lock", NULL, &n); nvs_close(h); if (e == ESP_ERR_NVS_NOT_FOUND) return NO_LOCK;
    return e == ESP_OK && n == PIN_LOCK && get("lock", l, PIN_LOCK) && pin_lock_kind(l, NULL) ? LOCK : LOCK_UNREAD;
}
bool pin_is_on(pin_kind *kind) { uint8_t l[PIN_LOCK]; const lock_is is = lock_read(l); if (is == LOCK) pin_lock_kind(l, kind); return is != NO_LOCK; }
bool pin_has(int k) { uint8_t *const s = malloc(PIN_SAFE); const bool ok = s && get(safe_of(k), s, PIN_SAFE); free(s); return ok; }
/* The count goes last: cut short anywhere before that, the next start finds ten and ends it */
static bool erase_all(void) {
    bool ok = true; for (int k = 0; k < SEEDS; k++) ok &= drop(safe_of(k)); ok &= drop("lock"); ok &= puck_seed_scrub(); ok &= puck_seed_wipe(-1);
    tries_start(&tries, &store); return ok;
}
/* With a lock no open seed may lie beside it; without one a safe is of no use, since nothing can open it any more */
static bool tidy(void) {
    uint8_t l[PIN_LOCK]; const lock_is is = lock_read(l); if (is == LOCK_UNREAD) return false; bool ok = true; const bool on = is == LOCK;
    for (int k = 0; k < SEEDS; k++) { if (on && puck_seed_left(k)) ok &= puck_seed_wipe(k); if (!on && pin_has(k)) ok &= drop(safe_of(k)); }
    if (!on) { pin_count c; if (count_load(&c)) ok &= drop("tries"); }
    return puck_seed_scrub() && ok;                         /* always: the power may have gone between an erase and the zeros over it */
}
pin_start pin_begin(const pin_host *h) {
    host = h; tries_start(&tries, &store); if (tries_over(&tries)) { erase_all(); return START_GONE; }
    uint8_t l[PIN_LOCK]; const lock_is is = lock_read(l); tidy(); return is == LOCK ? START_PIN : is == NO_LOCK ? START_NO_PIN : START_UNREAD;
}
uint32_t pin_wait_s(void) { return tries_left_s(&tries); }
int pin_tries_left(void) { return tries_left(&tries); }
void pin_seconds(uint32_t n) { tries_pass(&tries, &store, n); }

pin_answer pin_ask(const char *pin, uint8_t key[32]) {
    uint8_t l[PIN_LOCK]; if (lock_read(l) != LOCK) return PIN_FAULT;
    switch (tries_begin(&tries, &store, pin)) { case TRY_SAME: return PIN_JUST_NOW; case TRY_WAIT: return PIN_LATER; case TRY_FAULT: return PIN_FAULT; default: break; }
    switch (pin_open(host, pin, l, key)) {
        case PIN_OPEN: tries_right(&tries, &store); return PIN_YES;
        case PIN_NO_ROOM: tries_undo(&tries, &store); return PIN_AGAIN;
        case PIN_BROKEN: tries_undo(&tries, &store); return PIN_FAULT;
        default: break;
    }
    tries_wrong(&tries, pin); if (!tries_over(&tries)) return PIN_NO;
    erase_all(); return PIN_GONE;
}

static bool lock_write(const uint8_t key[32], const char *pin, pin_kind kind) {
    uint8_t l[PIN_LOCK], back[32]; const pin_work w = pin_work_fit(host, TIME_MS, host->spare); if (!w.log2n || pin_lock(host, pin, kind, w, key, l) != PIN_OPEN) return false;
    const bool ok = pin_open(host, pin, l, back) == PIN_OPEN && !memcmp(back, key, 32); memzero(back, sizeof back);   /* opened once before anything rests on it */
    return ok && put("lock", l, sizeof l);
}
bool pin_keep(const uint8_t key[32], int k, const char *words, const char *pass) {
    uint8_t *const s = malloc(PIN_SAFE); char *const w = malloc(300), *const p = malloc(260);
    const bool ok = s && w && p && pin_safe_shut(key, k, words, pass, s) && put(safe_of(k), s, PIN_SAFE) && pin_read(key, k, w, 300, p, 260) && !strcmp(w, words) && !strcmp(p, pass ? pass : "");
    if (w) memzero(w, 300); if (p) memzero(p, 260); free(s); free(w); free(p); return ok;
}
bool pin_read(const uint8_t key[32], int k, char *words, size_t wcap, char *pass, size_t pcap) {
    uint8_t *const s = malloc(PIN_SAFE); words[0] = pass[0] = 0; const bool ok = s && get(safe_of(k), s, PIN_SAFE) && pin_safe_open(key, k, s, words, wcap, pass, pcap); free(s); return ok;
}
/* The safes first, then the lock, and only then the open seeds go: until the lock is there a start goes on without a PIN, from then on with it */
bool pin_turn_on(const char *pin, pin_kind kind, uint8_t out[32]) {
    if (pin_is_on(NULL) || !tidy()) return false; uint8_t key[32]; char *const w = malloc(300), *const p = malloc(260); bool ok = w && p && pin_new_key(key);
    for (int k = 0; k < SEEDS && ok; k++) if (puck_seed_exists(k)) ok = puck_seed_read(k, w, 300, p, 260) && pin_keep(key, k, w, p);
    const pin_count none = { 0, 0 }; ok = ok && count_save(&none) && lock_write(key, pin, kind);
    if (w) memzero(w, 300); if (p) memzero(p, 260); free(w); free(p); tries_start(&tries, &store); ok = tidy() && ok; if (ok && out) memcpy(out, key, 32); memzero(key, sizeof key); return ok;
}
/* A key that doesn't open what is kept never gets a lock: every safe is opened with it first */
bool pin_change(const uint8_t key[32], const char *pin, pin_kind kind) {
    char *const w = malloc(300), *const p = malloc(260); bool ok = w && p && pin_is_on(NULL); for (int k = 0; k < SEEDS && ok; k++) if (pin_has(k)) ok = pin_read(key, k, w, 300, p, 260);
    if (w) memzero(w, 300); if (p) memzero(p, 260); free(w); free(p); return ok && lock_write(key, pin, kind) && puck_seed_scrub();
}
/* The open seeds first, then the lock goes. Cut short before that, a start takes the open ones away again and the PIN stays */
bool pin_turn_off(const uint8_t key[32]) {
    char *const w = malloc(300), *const p = malloc(260); bool ok = w && p;
    for (int k = 0; k < SEEDS && ok; k++) if (pin_has(k)) { ok = pin_read(key, k, w, 300, p, 260) && puck_seed_save(k, w, p); if (ok) { char *const a = malloc(300), *const b = malloc(260); ok = a && b && puck_seed_read(k, a, 300, b, 260) && !strcmp(a, w) && !strcmp(b, p); if (a) memzero(a, 300); if (b) memzero(b, 260); free(a); free(b); } }
    if (w) memzero(w, 300); if (p) memzero(p, 260); free(w); free(p); ok = ok && drop("lock"); return tidy() && ok && !pin_is_on(NULL);
}
bool pin_drop(int k) { if (k < 0) return erase_all(); return drop(safe_of(k)) && puck_seed_scrub() && !pin_has(k); }
