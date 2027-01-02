/* amounts_data.h - made by tools/amounts_data.mjs from shared/amounts.js. Do not edit by hand. */
#pragma once
enum { AMOUNTS_MEMPOOL, AMOUNTS_BLOCKCYPHER, AMOUNTS_INSIGHT, AMOUNTS_RPC, AMOUNTS_SOLANA, AMOUNTS_XRPL, AMOUNTS_TRON, AMOUNTS_BLOCKCHAIN, AMOUNTS_DOGECHAIN };
/* a coin's servers stand together, in the order they are asked */
#define AMOUNTS_SITES { \
    { AC_BTC, AMOUNTS_MEMPOOL, 8, "https://mempool.space/api" }, \
    { AC_BTC, AMOUNTS_MEMPOOL, 8, "https://blockstream.info/api" }, \
    { AC_BTC, AMOUNTS_MEMPOOL, 8, "https://mempool.emzy.de/api" }, \
    { AC_BTC, AMOUNTS_BLOCKCYPHER, 8, "https://api.blockcypher.com/v1/btc/main" }, \
    { AC_BTC, AMOUNTS_BLOCKCHAIN, 8, "https://blockchain.info" }, \
    { AC_LTC, AMOUNTS_MEMPOOL, 8, "https://litecoinspace.org/api" }, \
    { AC_LTC, AMOUNTS_BLOCKCYPHER, 8, "https://api.blockcypher.com/v1/ltc/main" }, \
    { AC_DOGE, AMOUNTS_BLOCKCYPHER, 8, "https://api.blockcypher.com/v1/doge/main" }, \
    { AC_DOGE, AMOUNTS_DOGECHAIN, 8, "https://dogechain.com/api/v3" }, \
    { AC_DASH, AMOUNTS_INSIGHT, 8, "https://insight.dash.org/insight-api" }, \
    { AC_DASH, AMOUNTS_BLOCKCYPHER, 8, "https://api.blockcypher.com/v1/dash/main" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://ethereum-rpc.publicnode.com" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://ethereum-json-rpc.stakely.io" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://eth.drpc.org" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://public.1rpc.io/eth" }, \
    { AC_ETH, AMOUNTS_RPC, 18, "https://eth.api.pocket.network" }, \
    { AC_XRP, AMOUNTS_XRPL, 6, "https://xrplcluster.com" }, \
    { AC_XRP, AMOUNTS_XRPL, 6, "https://s1.xrpl.stream" }, \
    { AC_XRP, AMOUNTS_XRPL, 6, "https://s1.ripple.com:51234" }, \
    { AC_XRP, AMOUNTS_XRPL, 6, "https://s2.ripple.com:51234" }, \
    { AC_XRP, AMOUNTS_XRPL, 6, "https://honeycluster.io" }, \
    { AC_TRX, AMOUNTS_TRON, 6, "https://api.trongrid.io/jsonrpc" }, \
    { AC_TRX, AMOUNTS_TRON, 6, "https://tron-evm-rpc.publicnode.com" }, \
    { AC_TRX, AMOUNTS_TRON, 6, "https://tron.api.pocket.network" }, \
    { AC_TRX, AMOUNTS_TRON, 6, "https://api.zan.top/tron-mainnet/jsonrpc" }, \
    { AC_TRX, AMOUNTS_TRON, 6, "https://tron-mainnet.gateway.tatum.io/jsonrpc" }, \
    { AC_SOL, AMOUNTS_SOLANA, 9, "https://solana-rpc.publicnode.com" }, \
    { AC_SOL, AMOUNTS_SOLANA, 9, "https://api.mainnet-beta.solana.com" }, \
    { AC_SOL, AMOUNTS_SOLANA, 9, "https://public-solana-mainnet.rpcnode.dev" }, \
    { AC_SOL, AMOUNTS_SOLANA, 9, "https://services.carbium.sh" }, \
    { AC_BASE, AMOUNTS_RPC, 18, "https://base-rpc.publicnode.com" }, \
    { AC_BASE, AMOUNTS_RPC, 18, "https://mainnet.base.org" }, \
    { AC_BASE, AMOUNTS_RPC, 18, "https://base.drpc.org" }, \
    { AC_BASE, AMOUNTS_RPC, 18, "https://public.1rpc.io/base" }, \
    { AC_BASE, AMOUNTS_RPC, 18, "https://base.api.pocket.network" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://arbitrum-one-rpc.publicnode.com" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://arb1.arbitrum.io/rpc" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://arbitrum.drpc.org" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://public.1rpc.io/arb" }, \
    { AC_ARB, AMOUNTS_RPC, 18, "https://arb-one.api.pocket.network" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://optimism-rpc.publicnode.com" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://mainnet.optimism.io" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://optimism.drpc.org" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://public.1rpc.io/op" }, \
    { AC_OP, AMOUNTS_RPC, 18, "https://op.api.pocket.network" }, \
    { AC_POL, AMOUNTS_RPC, 18, "https://polygon-bor-rpc.publicnode.com" }, \
    { AC_POL, AMOUNTS_RPC, 18, "https://polygon.drpc.org" }, \
    { AC_POL, AMOUNTS_RPC, 18, "https://public.1rpc.io/matic" }, \
    { AC_POL, AMOUNTS_RPC, 18, "https://poly.api.pocket.network" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://bsc-rpc.publicnode.com" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://bsc-dataseed.bnbchain.org" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://bsc.drpc.org" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://public.1rpc.io/bnb" }, \
    { AC_BNB, AMOUNTS_RPC, 18, "https://bsc.api.pocket.network" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://avalanche-c-chain-rpc.publicnode.com" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://api.avax.network/ext/bc/C/rpc" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://avalanche.drpc.org" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://public.1rpc.io/avax/c" }, \
    { AC_AVAX, AMOUNTS_RPC, 18, "https://avax.api.pocket.network" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://linea-rpc.publicnode.com" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://rpc.linea.build" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://linea.drpc.org" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://public.1rpc.io/linea" }, \
    { AC_LINEA, AMOUNTS_RPC, 18, "https://linea.api.pocket.network" }, \
    { AC_ZKSYNC, AMOUNTS_RPC, 18, "https://mainnet.era.zksync.io" }, \
    { AC_ZKSYNC, AMOUNTS_RPC, 18, "https://zksync.drpc.org" }, \
    { AC_ZKSYNC, AMOUNTS_RPC, 18, "https://public.1rpc.io/zksync2-era" }, \
    { AC_ZKSYNC, AMOUNTS_RPC, 18, "https://zksync-era.api.pocket.network" }, \
}
#define NETWORK_COINS AC_BASE, AC_ARB, AC_OP, AC_POL, AC_BNB, AC_AVAX, AC_LINEA, AC_ZKSYNC
#define NETWORK_NAMES [AC_BASE] = { "base", "Base", false }, [AC_ARB] = { "arb", "Arbitrum", false }, [AC_OP] = { "op", "Optimism", false }, [AC_POL] = { "pol", "Polygon", false }, [AC_BNB] = { "bnb", "BNB Chain", false }, [AC_AVAX] = { "avax", "Avalanche", false }, [AC_LINEA] = { "linea", "Linea", false }, [AC_ZKSYNC] = { "zksync", "zkSync", false }
#define NETWORK_TYPES [AC_BASE] = 60, [AC_ARB] = 60, [AC_OP] = 60, [AC_POL] = 60, [AC_BNB] = 60, [AC_AVAX] = 60, [AC_LINEA] = 60, [AC_ZKSYNC] = 60
#define NETWORKS { { AC_ETH, 1, "ETH", "Ethereum", false }, { AC_BASE, 8453, "ETH", "Base", true }, { AC_ARB, 42161, "ETH", "Arbitrum", false }, { AC_OP, 10, "ETH", "Optimism", true }, { AC_POL, 137, "POL", "Polygon", false }, { AC_BNB, 56, "BNB", "BNB Chain", false }, { AC_AVAX, 43114, "AVAX", "Avalanche", false }, { AC_LINEA, 59144, "ETH", "Linea", false }, { AC_ZKSYNC, 324, "ETH", "zkSync", false } }
#define TOKEN_COINS AC_USDC, AC_USDT
#define TOKEN_NAMES [AC_USDC] = { "usdc", "USDC", false }, [AC_USDT] = { "usdt", "USDT", false }
#define TOKEN_TYPES [AC_USDC] = 60, [AC_USDT] = 60
#define TOKENS_ON 9
#define TOKENS { \
    { AC_USDC, "USDC", 6, 9, { { AC_ETH, "0xA0b86991c6218b36c1d19D4a2e9Eb0cE3606eB48", false }, { AC_BASE, "0x833589fCD6eDb6E08f4c7C32D4f71b54bdA02913", false }, { AC_ARB, "0xaf88d065e77c8cC2239327C5EDb3A432268e5831", false }, { AC_OP, "0x0b2C639c533813f4Aa9D7837CAf62653d097Ff85", false }, { AC_POL, "0x3c499c542cEF5E3811e1192ce70d8cC03d5c3359", false }, { AC_AVAX, "0xB97EF9Ef8734C71904D8002F8b6Bc66Dd9c48a6E", false }, { AC_LINEA, "0x176211869cA2b568f2A7D4EE941E073a821EE1ff", false }, { AC_ZKSYNC, "0x1d17CBcF0D6D143135aE902365D2E5e2A16538D4", false }, { AC_SOL, "EPjFWdd5AufqSSqeM2qN1xzybapC8G4wEGGkZwyTDt1v", false } } }, \
    { AC_USDT, "USDT", 6, 9, { { AC_ETH, "0xdAC17F958D2ee523a2206206994597C13D831ec7", false }, { AC_TRX, "TR7NHqjeKQxGTCi8q8ZY4pL8otSzgjLj6t", false }, { AC_ARB, "0xFd086bC7CD5C481DCC9C85ebE478A1C0b69FCbb9", false }, { AC_OP, "0x01bFF41798a0BcF287b996046Ca68b395DbC1071", false }, { AC_POL, "0xc2132D05D31c914a87C6611C10748AEb04B58e8F", false }, { AC_AVAX, "0x9702230A8Ea53601f5cD2dc00fDBc13d4dF4A8c7", false }, { AC_SOL, "Es9vMFrzaCERmJfrF4H2FYD4KCoNkY11McCe8BenwNYB", false }, { AC_BASE, "0xfde4C96c8593536E31F229EA8f37b2ADa2699bb2", true }, { AC_LINEA, "0xA219439258ca9da29E9Cc4cE5596924745e12B93", true } } }, \
}
