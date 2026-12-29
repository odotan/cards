#pragma once
/* Every coin the phone app shows, in the app's order (js/page.js, COINS), for the Addresses screens.
   Signing on the puck is still only for the five coins in puck_wallet.h. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "puck_wallet.h"

enum { AC_BTC, AC_ETH, AC_XRP, AC_SOL, AC_TRX, AC_DOGE, AC_XLM, AC_ZEC, AC_LTC, AC_NEAR, AC_ATOM, AC_ALGO, AC_KAS,
       AC_VET, AC_DASH, AC_RUNE, AC_COUNT };
typedef struct {
    const char *id;        /* the app's id: "btc" */
    const char *name;      /* the app's short name: "Bitcoin" */
    bool ed25519;          /* SLIP-10 ed25519 (Solana, Stellar, NEAR, Algorand), else BIP-32 secp256k1 */
} app_coin;
extern const app_coin APP_COINS[AC_COUNT];

/* The SLIP-10 ed25519 master key, from the same 64-byte BIP-39 seed as the BIP-32 master. */
typedef struct { uint8_t key[32], chain[32]; } ed_node;
void ed_from_seed(ed_node *out, const uint8_t seed[64]);
/* These coins have no public way down, so with the keys put away (hd_shut) only the first of their addresses are there: they are worked out before. fp: hd_fingerprint of the wallet */
#define ED_WATCHED 10
void ed_shut(ed_node *ed, uint32_t fp);
void ed_watch_forget(void);
uint32_t app_addresses(int coin, bool shut);         /* how many of its addresses can be shown */

/* Address number i (from 0), as the app shows it. */
bool app_address(const hd_node *master, const ed_node *ed, int coin, uint32_t i, char *out, size_t cap);
/* The private key of address i, in the app's format; *kind is "WIF", "base58" or "hex". Wipe out after use. */
bool app_secret(const hd_node *master, const ed_node *ed, int coin, uint32_t i, char *out, size_t cap, const char **kind);
/* "m/84'/0'/0'/0/3" */
void app_path_text(int coin, uint32_t i, char *out, size_t cap);
