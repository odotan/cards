/* pinstore.h - the kept seeds behind a PIN: the only door to them once one is set. core/pin.h has the locking and the counting, this the flash and the order things are written in, so that the
   power may go at any moment: a start then finds everything as it was before or as it was to be, never a seed lost and never one left open beside its locked copy. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "pin.h"
typedef enum { PIN_YES, PIN_NO, PIN_JUST_NOW, PIN_LATER, PIN_GONE, PIN_AGAIN, PIN_FAULT } pin_answer;   /* JUST_NOW: the same wrong one once more, not counted; LATER: a wait runs; GONE: that was the tenth, everything
                                                               is erased; AGAIN: no memory for it now, not counted: a restart has it; FAULT: the flash doesn't take it, not counted */
/* UNREAD: there is a lock, but it can't be read or a newer Jonemo wrote it: say so, erase nothing */
typedef enum { START_NO_PIN, START_PIN, START_GONE, START_UNREAD } pin_start;
pin_start pin_begin(const pin_host *h);                     /* at every start, before anything reads a seed: ends what the power cut short, and erases if the tenth try was begun and wasn't right */
bool pin_is_on(pin_kind *kind);
pin_answer pin_ask(const char *pin, uint8_t key[32]);       /* the key: for the calls below, then memzero it */
uint32_t pin_wait_s(void);
int pin_tries_left(void);
void pin_seconds(uint32_t n);                               /* that went by, from the chip's own clock: once a second is enough */
bool pin_turn_on(const char *pin, pin_kind kind, uint8_t key[32]);   /* every kept seed goes behind it, and its open copy is written over. key: NULL, or what pin_ask would give, so that it isn't worked out twice */
bool pin_change(const uint8_t key[32], const char *pin, pin_kind kind);
bool pin_turn_off(const uint8_t key[32]);
bool pin_keep(const uint8_t key[32], int k, const char *words, const char *pass);
bool pin_read(const uint8_t key[32], int k, char *words, size_t wcap, char *pass, size_t pcap);
bool pin_has(int k);
bool pin_drop(int k);                                       /* seed k, or all of them and the PIN with -1 */
