/* internal.h - helpers shared inside the wallet core. */
#pragma once
#include "coins.h"

void eth_checksum_address(const uint8_t a[20], char out[43]);
void eth_address_of(const uint8_t pub33[33], char out[43]);
bool app_key(const hd_node *m, const ed_node *ed, int coin, uint32_t i, uint8_t key[32], uint8_t pub[33]);   /* false with the keys put away. Wipe key after use */
uint8_t *split_text(const char *text, const char *kind, const coin_info **coin, size_t *len, char *err, size_t errlen);   /* CARDS:<kind>:<COIN>:<data>, decoded (malloc'd) */
bool json_get(const char *js, const char *key, char *out, size_t cap);
bool finish_text(const char *tag, const uint8_t *raw, size_t n, char *out, size_t cap);
bool sol_read(const uint8_t *d, size_t n, const hd_node *master, const ed_node *ed, pay_summary *s, char *err, size_t errlen);
bool utxo_address(const coin_info *c, const uint8_t pub[33], char *out, size_t cap);
bool xrp_read(const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, char *err, size_t errlen);
bool xrp_sign(const uint8_t *d, size_t n, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen);
bool xrp_hash(const char *address, uint8_t out[20]);          /* the 20 bytes in it; false: it is none */
void hash160_of(const uint8_t pub33[33], uint8_t out[20]);
bool tron_read(const uint8_t *d, size_t n, const hd_node *master, pay_summary *s, char *err, size_t errlen);
bool tron_sign(const uint8_t *d, size_t n, const hd_node *master, char *out, size_t cap, char txid[67], char *err, size_t errlen);
void tron_hash_of(const uint8_t pub33[33], uint8_t out[20]);
