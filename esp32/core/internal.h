/* internal.h - helpers shared inside the wallet core. */
#pragma once
#include "puck_wallet.h"

void eth_checksum_address(const uint8_t a[20], char out[43]);
void eth_address_of(const uint8_t pub33[33], char out[43]);
bool utxo_address(const coin_info *c, const uint8_t pub[33], char *out, size_t cap);
