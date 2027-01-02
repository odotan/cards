#pragma once
/* send.c: a Bitcoin payment made on the device itself, for when it is online: what the servers answer is read here, the coins are chosen and the payment is built, by the same rule as js/wallet.js buildUtxoPayment. What comes out is the same CARDS:SIGN1 text that a phone plays,
   so reading, checking and signing it is one piece of code, whoever made it (payment.c). No network and no private key in here */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "coins.h"
#define SEND_COINS 200                                       /* so many of an address are looked at */
#define SEND_MOST 24                                         /* so many go into one payment: what payment.c signs */
typedef struct { uint8_t txid[32]; uint32_t vout; uint64_t value; } send_coin;   /* txid as it is written, not as it is hashed */
typedef struct { uint64_t amount, fee, change; int inputs; } send_plan;
typedef enum { SEND_OK, SEND_BAD_ADDRESS, SEND_TOO_SMALL, SEND_NOT_ENOUGH, SEND_NOT_ENOUGH_FEE, SEND_TOO_MANY, SEND_NO_ROOM } send_result;
#define SEND_ALL UINT64_MAX
int send_address(const char *text, char *to, size_t to_cap, char *amount, size_t amount_cap);   /* what a phone played: CARDS:TO1:BTC:<base32 of the address, with :<amount> behind it where the shop's code had one>. 1: an address of Bitcoin; 0: another text; -1: its address isn't one */
bool send_script(const coin_info *c, const char *address, uint8_t script[42], size_t *n);   /* false: not an address of that coin, or one with a typo */
int send_read_coins(const char *json, send_coin *out, int most);   /* what Esplora says of an address's unspent ones: the largest of them, largest first; -1: no such answer */
bool send_read_rates(const char *json, uint32_t rate[3]);    /* satoshis a byte, slow, normal, fast: of mempool.space's fees/recommended or Esplora's fee-estimates */
bool send_units(const char *amount, int decimals, uint64_t *units);   /* "0.0015" in the smallest units */
send_result send_plan_of(const coin_info *c, const send_coin *coins, int n, uint64_t amount, uint32_t rate, send_plan *out);   /* coins: largest first. The first out->inputs of them are used. SEND_ALL: all of it, less the fee */
send_result send_build(const hd_node *master, const coin_info *c, uint32_t index, const send_coin *coins, const char *to, const send_plan *plan, char *out, size_t cap);   /* from the receiving address number index, and the rest goes back to it. master may have its keys put away */
