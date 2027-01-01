/* amounts_data.h - made by tools/amounts_data.mjs from shared/amounts.js. Do not edit by hand. */
#pragma once
enum { AMOUNTS_MEMPOOL, AMOUNTS_BLOCKCYPHER, AMOUNTS_INSIGHT, AMOUNTS_RPC, AMOUNTS_SOLANA };
#define AMOUNTS_SITES { \
    { AC_BTC, AMOUNTS_MEMPOOL, 8, "https://mempool.space/api" }, \
    { AC_LTC, AMOUNTS_MEMPOOL, 8, "https://litecoinspace.org/api" }, \
    { AC_DOGE, AMOUNTS_BLOCKCYPHER, 8, "https://api.blockcypher.com/v1/doge/main" }, \
    { AC_DASH, AMOUNTS_INSIGHT, 8, "https://insight.dash.org/insight-api" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://ethereum-rpc.publicnode.com" }, \
    { AC_SOL, AMOUNTS_SOLANA, 9, "https://solana-rpc.publicnode.com" }, \
}
