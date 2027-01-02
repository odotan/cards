#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* pin.c, pin_tries.c, pin_deal.c: the PIN. Nothing here knows the screen or the flash.

   One random key locks every kept wallet (a safe each); the PIN locks only that key (the lock). So a new PIN writes one small record anew, and the wallets stay as they are.
   The way from the PIN to its key is made slow by scrypt, and by the chip's own secret where one was put into it (PIN_CHIP). */

/* ---- what may be typed ---- */
#define PIN_LEAST 6                                         /* of a new one */
#define PIN_LEAST_OLD 4                                    /* up to 1.1.537 four were enough: such a PIN opens as before */
#define PIN_MOST 64
#define PIN_NEW_MOST 32
typedef enum { PIN_SIX, PIN_DIGITS, PIN_LETTERS } pin_kind;   /* six digits, checked with the last one; digits, or letters and digits, of a length that isn't shown, checked with OK */
bool pin_may(const char *pin, pin_kind kind);
bool pin_plain(const char *pin);                            /* one that is tried first: all the same, or counting up or down */

/* ---- how much work ---- */
typedef struct { uint8_t log2n, r, p; } pin_work;           /* scrypt's: 128 * r * 2^log2n bytes, gone through p times */
#define PIN_WORK_MOST (2u << 20)                           /* so much is in one piece at any time on a board with outside memory, once the ready pictures have given theirs back (ui_spare) */
size_t pin_work_bytes(pin_work w);
bool pin_work_sane(pin_work w);                             /* a record or a card that asks for more than is ever written is turned away */
/* The most memory that fits, then as many rounds as fill the time. take, give: that memory; ms: a clock. log2n 0: not even the least fits */
typedef struct {
    void *(*take)(size_t); void (*give)(void *); uint32_t (*ms)(void);
    void (*round)(int done, int of);                        /* NULL, or called after each of the p rounds: for the ring that fills, and so that the rest of the program gets its turn */
    bool (*chip)(uint8_t x[32]);                            /* NULL, or x goes through the chip's own secret, in place */
    size_t spare;                                           /* for pin_work_fit. 0 where that memory is kept aside for it anyway */
} pin_host;
pin_work pin_work_fit(const pin_host *h, uint32_t for_ms, size_t spare);   /* spare: so much has to stay free beside it, since the same memory is needed at every PIN from now on */

/* ---- the lock and the safes ---- */
typedef enum { PIN_OPEN, PIN_WRONG, PIN_BROKEN, PIN_NO_ROOM } pin_result;   /* BROKEN: no record of ours; NO_ROOM: the memory isn't there now */
#define PIN_LOCK 86                                         /* "JP", version, kind, log2n, r, p, chip; salt 16; nonce 12; the key 32, locked, with its tag 16; 2 spare */
#define PIN_SAFE 612                                        /* version, place; nonce 12; words and passphrase 582, always as long; tag 16 */
bool pin_new_key(uint8_t key[32]);
pin_result pin_lock(const pin_host *h, const char *pin, pin_kind kind, pin_work w, const uint8_t key[32], uint8_t lock[PIN_LOCK]);
pin_result pin_open(const pin_host *h, const char *pin, const uint8_t lock[PIN_LOCK], uint8_t key[32]);
bool pin_lock_kind(const uint8_t lock[PIN_LOCK], pin_kind *kind);
bool pin_safe_shut(const uint8_t key[32], int place, const char *words, const char *pass, uint8_t safe[PIN_SAFE]);
bool pin_safe_open(const uint8_t key[32], int place, const uint8_t safe[PIN_SAFE], char *words, size_t wcap, char *pass, size_t pcap);

/* ---- a copy on a card, locked by itself: opens on any puck ---- */
typedef enum { CARD_PIN, CARD_PASSWORD } card_kind;
#define CARD_TEXT 1400
bool card_locked(const char *text, card_kind *kind);
pin_result card_shut(const pin_host *h, card_kind kind, const char *secret, pin_work w, const char *words, const char *pass, char *text, size_t cap);
pin_result card_open(const pin_host *h, const char *secret, const char *text, char *words, size_t wcap, char *pass, size_t pcap);

/* ---- wrong PINs ---- */
#define PIN_TRIES 10
typedef struct { uint8_t wrong; uint32_t left_s; } pin_count;   /* as it is written */
typedef struct { bool (*load)(pin_count *); bool (*save)(const pin_count *); } pin_store;   /* save: false unless it was read back the same */
typedef struct { pin_count c, was; uint32_t unsaved_s; uint8_t last[32], salt[32]; bool has_last, spent; } pin_tries;
typedef enum { TRY_GO, TRY_SAME, TRY_WAIT, TRY_FAULT } try_may;   /* SAME: the wrong one of just now once more: it tells nobody anything, so it neither counts nor is it looked at */
extern const uint32_t PIN_WAIT_S[PIN_TRIES - 1];
void tries_start(pin_tries *t, const pin_store *s);         /* after a start: the wait goes on where it was */
bool tries_over(const pin_tries *t);                        /* the tenth was begun and wasn't right: everything locked has to go, now or, after a start, first of all */
uint32_t tries_left_s(const pin_tries *t);
int tries_left(const pin_tries *t);
try_may tries_begin(pin_tries *t, const pin_store *s, const char *pin);   /* before a PIN is looked at: the try and its whole wait are written first */
void tries_undo(pin_tries *t, const pin_store *s);          /* the PIN couldn't be looked at after all, for want of memory: nothing was learned, so it doesn't count */
bool tries_right(pin_tries *t, const pin_store *s);
void tries_wrong(pin_tries *t, const char *pin);
void tries_pass(pin_tries *t, const pin_store *s, uint32_t seconds);     /* seconds that went by on the chip's own clock, never by the time of day */

/* ---- the numbers that fall ---- */
#define PIN_KEYS 12
#define PIN_ERASE 10                                       /* takes the last digit back */
#define PIN_OK 11
typedef struct { int n; uint8_t number[PIN_KEYS]; float r[PIN_KEYS], in[PIN_KEYS]; } pin_deal;   /* n: the ten numbers. In the order they fall: which one, how big (parts
                                                               of the glass's radius), and where it comes in, in radians from the top. The fall is shown STY_PIN_FAST times as fast as it was worked out */
uint32_t pin_below(uint32_t n);                             /* a fair one of n, drawn by chance */
void pin_deal_new(pin_deal *d, bool ok);                    /* ok: there is an OK too, so there is a little less room */
bool pin_pile_good(const float *x, const float *y, const float *r, int n);
