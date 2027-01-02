#pragma once
/* Every coin the phone app shows, in the app's order (js/page.js, COINS), for the Addresses screens.
   Signing on the puck is only for the coins in puck_wallet.h. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "puck_wallet.h"

enum { AC_BTC, AC_ETH, AC_XRP, AC_SOL, AC_TRX, AC_DOGE, AC_XLM, AC_ZEC, AC_LTC, AC_NEAR, AC_ATOM, AC_ALGO, AC_KAS,
       AC_VET, AC_DASH, AC_RUNE, NETWORK_COINS, TOKEN_COINS, AC_COUNT };   /* a new one goes to the end: the setting "coins" has a bit for each */
typedef struct {
    const char *id;        /* the app's id: "btc" */
    const char *name;      /* the app's short name: "Bitcoin" */
    bool ed25519;          /* SLIP-10 ed25519 (Solana, Stellar, NEAR, Algorand), else BIP-32 secp256k1 */
} app_coin;
extern const app_coin APP_COINS[AC_COUNT];
/* Ethereum and the networks like it, from shared/amounts.js. They share its keys, its addresses and the way it is paid with, and the chain number in a payment says which one it is for */
const network *network_of(uint64_t chain);
/* A dollar coin is shown on one of its networks at a time, and its addresses are that network's. Gives the network's coin; NULL: no such coin, and nothing changes */
bool tron_hash(const char *address, uint8_t out[20]);   /* the 20 bytes in a Tron address; false: it is none */
const token *token_at(int *coin);
int token_nets(int coin); int token_net(int coin, int k);   /* how many networks it is on, 0 for another kind of coin, and the coin of the k-th */
int token_shown(int coin); void token_show(int coin, int k);   /* the one it is shown on */
uint32_t token_kept(void); void token_keep(uint32_t v);     /* all of them in a number, four bits for each coin, as shared/settings.js dollar_nets has it */
void token_place(const token *t, int net, char *b, size_t n);   /* the name of the network whose coin is net, "Base (bridged)" where t is a copy there; t may be NULL */
const token *token_of(int net, const char *at);      /* by its program's address on that network */
int amount_on(int coin, int k); int amount_of(int coin);                 /* what main/amounts.c knows an amount by: the coin, and for a dollar coin its network too */
const token *amount_token(int what, int *net, const char **at);
bool sol_token_account(const char *owner, const char *mint, char *out, size_t cap);   /* where a Solana address holds a dollar coin */
const network *network_at(int coin);                 /* NULL: another kind of coin */

/* The SLIP-10 ed25519 master key, from the same 64-byte BIP-39 seed as the BIP-32 master. */
typedef struct { uint8_t key[32], chain[32]; } ed_node;
void ed_from_seed(ed_node *out, const uint8_t seed[64]);
/* These coins have no public way down, so with the keys put away (hd_shut) only the first of their addresses are there: they are worked out before. fp: hd_fingerprint of the wallet */
#define ED_WATCHED 10
void ed_shut(ed_node *ed, uint32_t fp);
void ed_watch_forget(void);
/* Another device's watch key, CARDS:WATCH1:<base32 of its fingerprint, the accounts of COINS, and the first address of Solana, XRP and Tron>. m and ed are then that wallet with its keys put away, and only its coins have addresses. false: it is none */
bool app_watch(hd_node *m, ed_node *ed, const char *text);
void app_watch_forget(void);
uint32_t app_addresses(int coin, bool shut);         /* how many of its addresses can be shown */

/* Address number i (from 0), as the app shows it. */
bool app_address(const hd_node *master, const ed_node *ed, int coin, uint32_t i, char *out, size_t cap);
/* The private key of address i, in the app's format; *kind is "WIF", "base58" or "hex". Wipe out after use. */
bool app_secret(const hd_node *master, const ed_node *ed, int coin, uint32_t i, char *out, size_t cap, const char **kind);
bool app_public(const hd_node *master, const ed_node *ed, int coin, uint32_t i, uint8_t pub[33]);   /* 32 bytes for an ed25519 coin; works with the keys put away */

/* ---------- payments (payment.c, solana.c) ---------- */
/* Read a CARDS:SIGN1 text and check it against this seed. err gets a plain sentence. */
bool payment_read(const char *text, const hd_node *master, const ed_node *ed, pay_summary *out, char *err, size_t errlen);
/* Sign it. out gets the CARDS:TX1 text, txid the transaction id as hex. */
bool payment_sign(const char *text, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen);
/* A Solana payment is good for only half a minute after its go signal, the hash of one of the newest blocks. So it is signed in two steps: once checked and agreed to it is kept here with the key of its own address,
   nothing else of the seed, and then the go signal signs it, once. Of the go signal only its 32 bytes are taken: who gets how much was settled before. payment_drop forgets it: on going back, at the lock, after a while */
bool payment_in_two(const char *text);
bool payment_keep(const char *text, const hd_node *master, const ed_node *ed, char *err, size_t errlen);
bool payment_go(const char *stamp, char *out, size_t cap);   /* false: no go signal; the payment is still kept */
bool payment_kept(void);
void payment_drop(void);
/* A Bitcoin payment by its number, the same before and after it is signed, as the signatures don't count in it: of a CARDS:SIGN1 or a CARDS:TX1 text. Two with one number take the same coins to the same places. false: it is neither, or one whose inputs are signed in another way */
bool payment_name(const char *text, char txid[65]);
bool payment_earlier(const uint8_t *raw, size_t n, const uint8_t txid[32], uint32_t vout, uint64_t *amount, const uint8_t **script, size_t *slen);   /* what output vout of an earlier transaction pays, and to what; false: it isn't the one of that number */
bool payment_hex(const char *text, char *out, size_t cap);   /* a CARDS:TX1 text as the servers take it */
/* "m/84'/0'/0'/0/3" */
void app_path_text(int coin, uint32_t i, char *out, size_t cap);
