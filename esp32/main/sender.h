#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "send.h"
/* sender.c: what a payment made here needs from the Wi-Fi: the coins on one address and what a fee costs now, and then sending it. The servers are those of the amounts (shared/amounts.js), asked one after the other over TLS. They are given an address, or a signed transaction, and never anything of a key.
   It runs on newer.c's line, as everything that joins the Wi-Fi does, and the Wi-Fi goes off once it is through: nothing is signed while it is on */
typedef enum { SENDER_IDLE, SENDER_JOINS, SENDER_LOOKS, SENDER_LOOKED, SENDER_SENDS, SENDER_ASKS, SENDER_SENT, SENDER_UNSURE, SENDER_FAILED } sender_state;
typedef struct { volatile sender_state state; char why[120]; int n; send_coin coins[SEND_COINS]; uint32_t rate[3]; } sender_t;   /* why: what a failed one says. rate: satoshis a byte, slow, normal and fast. LOOKED, SENT, UNSURE and FAILED come only once the Wi-Fi is off */
const sender_t *sender(void);
bool sender_look(const char *address, uint64_t units);       /* SENDER_LOOKED: coins, largest first, n and rate are there. Those that a payment of so much takes were checked against the earlier transactions that they come from */
bool sender_send(const char *hex, const char *txid);         /* a signed transaction, and the number that it was worked out to have here; both are copied */
void sender_stop(void);                                      /* whatever runs ends, and the Wi-Fi goes off soon */
bool sender_busy(void);                                      /* the Wi-Fi is on, or about to be */
void sender_line(volatile bool *stop, const char *bad); void sender_over(void);   /* for newer.c: the Wi-Fi is there, or bad says why it isn't; and it is off again */
