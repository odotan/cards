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
    { AC_BASE, AMOUNTS_RPC, 18, "https://base-rpc.publicnode.com" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://arbitrum-one-rpc.publicnode.com" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://optimism-rpc.publicnode.com" }, \
    { AC_POL, AMOUNTS_RPC, 18, "https://polygon-bor-rpc.publicnode.com" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://bsc-rpc.publicnode.com" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://avalanche-c-chain-rpc.publicnode.com" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://linea-rpc.publicnode.com" }, \
    { AC_ZKSYNC, AMOUNTS_RPC, 18, "https://mainnet.era.zksync.io" }, \
}
#define NETWORK_COINS AC_BASE, AC_ARB, AC_OP, AC_POL, AC_BNB, AC_AVAX, AC_LINEA, AC_ZKSYNC
#define NETWORK_NAMES [AC_BASE] = { "base", "Base", false }, [AC_ARB] = { "arb", "Arbitrum", false }, [AC_OP] = { "op", "Optimism", false }, [AC_POL] = { "pol", "Polygon", false }, [AC_BNB] = { "bnb", "BNB Chain", false }, [AC_AVAX] = { "avax", "Avalanche", false }, [AC_LINEA] = { "linea", "Linea", false }, [AC_ZKSYNC] = { "zksync", "zkSync", false }
#define NETWORK_TYPES [AC_BASE] = 60, [AC_ARB] = 60, [AC_OP] = 60, [AC_POL] = 60, [AC_BNB] = 60, [AC_AVAX] = 60, [AC_LINEA] = 60, [AC_ZKSYNC] = 60
#define NETWORKS { { AC_ETH, 1, "ETH", "Ethereum", false }, { AC_BASE, 8453, "ETH", "Base", true }, { AC_ARB, 42161, "ETH", "Arbitrum", false }, { AC_OP, 10, "ETH", "Optimism", true }, { AC_POL, 137, "POL", "Polygon", false }, { AC_BNB, 56, "BNB", "BNB Chain", false }, { AC_AVAX, 43114, "AVAX", "Avalanche", false }, { AC_LINEA, 59144, "ETH", "Linea", false }, { AC_ZKSYNC, 324, "ETH", "zkSync", false } }
