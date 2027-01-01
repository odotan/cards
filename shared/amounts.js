/* amounts.js: where the amount on an address is looked up, for the web app and Jonemo alike. js/wallet.js reads this file; for Jonemo tools/amounts_data.mjs makes core/amounts_data.h of it (main/amounts.c).
   at: the site that is asked; how: what it speaks. mempool: at/address/<address>, two pairs of sums; blockcypher: at/addrs/<address>/balance; insight, Dash's own: at/addr/<address>; rpc: Ethereum's own questions; solana: Solana's.
   decimals: how many digits of its smallest unit stand after the point. Only a public address is ever sent. A coin that isn't here has no amount */
window.SHARED_AMOUNTS = {
  "btc": { "how": "mempool", "at": "https://mempool.space/api", "decimals": 8 },
  "ltc": { "how": "mempool", "at": "https://litecoinspace.org/api", "decimals": 8 },
  "doge": { "how": "blockcypher", "at": "https://api.blockcypher.com/v1/doge/main", "decimals": 8 },
  "dash": { "how": "insight", "at": "https://insight.dash.org/insight-api", "decimals": 8 },
  "eth": { "how": "rpc", "at": "https://ethereum-rpc.publicnode.com", "decimals": 18 },
  "sol": { "how": "solana", "at": "https://solana-rpc.publicnode.com", "decimals": 9 }
};
