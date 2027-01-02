/*
 * puck_wallet.h - the wallet core of the puck firmware.
 *
 * Plain C with no ESP32 code in it, so the very same files are built and tested on a
 * computer (tests/host) against the wallet in the Phrase to seed app (js/wallet.js).
 *
 * It speaks the app's own formats:
 *   CARDS:VIEW1:<fingerprint>:BTC.<b32>:ETH.<b32>:...:SOL.<b32>:XRP.<b32>:TRX.<b32>   watch key (the public half of the accounts' keys, and Solana's, XRP's and Tron's first address), shown as a QR
 *   CARDS:SIGN1:<COIN>:<b32>                             payment to sign (PSBT, or JSON for Ethereum and Solana)
 *   CARDS:STAMP1:SOL:<b32>                               the go signal for a Solana payment that was checked
 *   CARDS:TX1:<COIN>:<b32>                               signed payment, shown as a QR
 *   CARDS:PART:<id>:<n>:<total>:<piece>                  one part of a long text (animated QR)
 * Paths and coins are the same as the app's: see coins.c.
 */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- coins ---------- */
typedef enum { COIN_BTC = 0, COIN_ETH, COIN_DOGE, COIN_LTC, COIN_DASH, COIN_KEYED, COIN_SOL = COIN_KEYED, COIN_XRP, COIN_TRX, COIN_COUNT } coin_id;   /* those before COIN_KEYED have an account key (BIP-32), which the watch key holds */
typedef enum { KIND_UTXO, KIND_ACCOUNT, KIND_SOLANA, KIND_XRP, KIND_TRON } coin_kind;
typedef enum { SCRIPT_P2WPKH, SCRIPT_P2PKH, SCRIPT_NONE } coin_script;

typedef struct {
    coin_id id;
    const char *tag;       /* "BTC", as in the app's texts */
    const char *name;      /* "Bitcoin" */
    const char *unit;      /* "BTC" */
    uint8_t decimals;
    coin_kind kind;
    coin_script script;
    uint32_t account[3];   /* hardened account path, e.g. 84'/0'/0' */
    uint8_t p2pkh;         /* base58 version of a pay-to-public-key-hash address */
    uint8_t p2sh;          /* base58 version of a pay-to-script-hash address */
    const char *hrp;       /* bech32 prefix */
} coin_info;

extern const coin_info COINS[COIN_COUNT];
#include "amounts_data.h"
typedef struct { int coin; uint32_t chain; const char *unit, *name; bool more; } network;   /* more: it takes a little beside the fee in the payment, for writing it to Ethereum */
typedef struct { int coin; const char *unit; int decimals, n; struct { int net; const char *at; bool copy; } on[TOKENS_ON]; } token;   /* a dollar coin: the networks it is on, and the address of its program on each; copy: a bridge makes it there, not its issuer */
const coin_info *coin_by_tag(const char *tag);   /* "btc" or "BTC" */

/* ---------- keys (BIP-32, secp256k1 only) ---------- */
typedef struct {
    uint8_t key[32];       /* private key */
    uint8_t chain[32];
    uint8_t pub[33];
    uint8_t depth;
    uint32_t parent_fp;    /* big-endian number, as in the extended key */
    uint32_t child;
} hd_node;

#define HARD(n) ((uint32_t)(n) | 0x80000000u)

void hd_from_seed(hd_node *out, const uint8_t *seed, size_t len);
bool hd_child(const hd_node *parent, uint32_t index, hd_node *out);
bool hd_path(const hd_node *master, const uint32_t *path, size_t n, hd_node *out);
uint32_t hd_fingerprint(const hd_node *n);           /* first 4 bytes of hash160(pub), as a number */
void hd_xpub78(const hd_node *n, uint8_t out[78]);    /* xpub serialisation, without checksum */
void hd_wipe(hd_node *n);
/* A wallet with its keys put away: what is public of every account it shows stays in one table here, and the master keeps only its public key. hd_path then goes on from that table, so addresses, the watch key and
   reading a payment work as before, and nothing can be signed: that takes the master itself again. One wallet at a time */
bool hd_watch_set(hd_node *m, uint32_t fp, const uint8_t (*acct)[65]);   /* another device's accounts, in the order of COINS: a public key and its chain code each. m is then that wallet with its keys put away. false: one of them is no public key */
bool hd_shut(hd_node *master);                       /* true: the keys are gone from *master, and the table is that wallet's. false: nothing has changed */
bool hd_is_shut(const hd_node *master);
void hd_watch_forget(void);

/* BIP-39: words (checked) and optional passphrase to the 64-byte seed. */
bool seed_from_words(const char *words, const char *passphrase, uint8_t seed[64]); void seed_forget(void);   /* once a wallet is open, or given up: nothing of its words is left there */

/* ---------- base32 (RFC 4648, no padding), as in the app (@scure/base base32nopad) ---------- */
size_t b32_encode(const uint8_t *in, size_t n, char *out, size_t cap);   /* returns length, 0 if cap too small */
int b32_decode(const char *in, size_t n, uint8_t *out, size_t cap);        /* returns bytes, -1 on error */

/* ---------- payments ---------- */
#define MAX_IO 24
#define MAX_ADDR 96

typedef struct {
    char address[MAX_ADDR];
    uint64_t amount;            /* utxo coins: smallest units */
} pay_line;

typedef struct {
    const coin_info *coin;
    int n_sends;
    pay_line sends[MAX_IO];
    uint64_t change, fee, total;
    int n_inputs;
    bool warn_big_fee, warn_odd_fee, warn_all_change, warn_unknown_output;   /* odd: far over what the network ever asks, whatever the amount */
    /* Ethereum: amounts are 256-bit, kept as big-endian bytes and shown as text */
    char eth_from[48], eth_to[48], eth_value[48], eth_fee_max[48];
    uint32_t eth_index; const network *net;
    const token *token;          /* or NULL: what is sent is this, and the fee is in the network's own coin */
    bool has_tag; uint32_t tag;  /* XRP: the number that says whose it is where many share an address */
    bool fee_most;               /* fee is the most that it takes */
    bool fee_about;              /* the network may take a little more or less */
} pay_summary;

/* Where the short hashes of what was signed are kept (payment.c): without these only until a restart */
typedef bool (*payment_kept_fn)(void *b, size_t n); void payment_memory(payment_kept_fn load, payment_kept_fn save);
/* payment_read and payment_sign are in coins.h */

/* Watch key text, CARDS:VIEW1:... */
bool view_key(const hd_node *master, const uint8_t sol[32], char *out, size_t cap);   /* sol: Solana's first address, or NULL */
/* Receive address 0 of a coin, for the home screen. */
bool first_address(const hd_node *master, coin_id id, char *out, size_t cap);
bool address_at(const hd_node *master, coin_id id, uint32_t index, char *out, size_t cap);   /* receiving address number index (from 0) */

/* Amount as text: 0.0015 BTC style, trailing zeros removed. */
void format_units(uint64_t units, uint8_t decimals, char *out, size_t cap);

/* ---------- long texts ---------- */
/* Cut a text into CARDS:PART pieces the app's scanner joins (js/wallet.js partJoiner).
   Returns the number of parts; each part is written to parts[i] (cap bytes each). */
int text_to_parts(const char *text, size_t part_size, char parts[][256], int max_parts);

/* Sound frames (see docs/SOUND.md): each frame is
     0xC4 | message id | index | count | up to 124 bytes
   and the joined message is
     prefix text (e.g. "CARDS:SIGN1:BTC") | 0x00 | payload bytes | first 4 bytes of SHA-256 of everything before. */
#define SOUND_MAGIC 0xC4
/* From puck v0.0.16 / app v1.0.279, each part carries its own check, so a damaged part is dropped alone and
   the next play only has to fill that part in:
     0xC5 | message id | index | count | up to 122 bytes | first 2 bytes of SHA-256 of everything before in this frame
   The joined message (and its 4-byte SHA-256) is the same as for 0xC4. The puck hears both. */
#define SOUND_MAGIC_CHECKED 0xC5
#define SOUND_MAX_FRAMES 64
#define SOUND_FRAME_DATA 124
typedef struct {
    uint8_t id, count, have;
    uint8_t got[SOUND_MAX_FRAMES];
    uint8_t len[SOUND_MAX_FRAMES];
    uint8_t data[SOUND_MAX_FRAMES][SOUND_FRAME_DATA];
} sound_joiner;
void sound_reset(sound_joiner *j);
/* Feed one received frame. Returns 1 when the message is complete and checked (text written, as the
   app's CARDS text), 0 while waiting, -2 for a message locked with another key, -1 for a frame that isn't ours or a message that fails its check,
   -3 for a 0xC5 part that fails its own check (dropped; the others are kept). */
int sound_add(sound_joiner *j, const uint8_t *frame, size_t n, char *text, size_t cap);
/* Make the frames for a text (used by the tests, and by a puck that answers by sound later). */
int sound_frames(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max);
/* The same, as 0xC5 frames with a check on every part. */
int sound_frames_checked(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max);

/* ---- locked sound (seal.c), the app's format: E = 0xE1 | key id | nonce | AES-256-GCM(M) | tag ---- */
#define SEAL_MAGIC 0xE1
#define SEAL_HEAD 17                         /* 0xE1, 4-byte key id, 12-byte nonce */
#define SEAL_BAD -1
#define SEAL_OTHER_KEY -2
void   seal_set_key(const uint8_t key[32]);
void   seal_forget(void);
bool   seal_has_key(void);
size_t seal_key_text(char *out, size_t cap);                              /* CARDS:KEY1:<base32 key> */
int    seal_open(const uint8_t *e, size_t n, uint8_t *m, size_t cap);      /* M's length, SEAL_BAD or SEAL_OTHER_KEY */
size_t seal_peek(const uint8_t *e, size_t n, uint8_t *m);                  /* first bytes of M, not checked: progress only */
size_t seal_close(const uint8_t *m, size_t ml, const uint8_t nonce[12], uint8_t *e, size_t cap);   /* the phone's side, for tests */
int    seal_open_live(const uint8_t *f, size_t n, uint8_t *m, size_t cap);  /* a sealed Type live part (0xC7): its bytes, SEAL_BAD or SEAL_OTHER_KEY */
/* Type live short parts (0xC6 plain, 0xC7 sealed; app v1.0.285): only the new letters, each with the byte before
   them. live_piece turns one into the text to add, with " ... " where a piece was missed; 0 for a repeat. */
void   live_reset(void);
int    live_piece(const uint8_t *f, size_t n, char *out, size_t cap);   /* bytes of text to add, 0, SEAL_BAD or SEAL_OTHER_KEY */
extern bool sound_was_sealed;                /* the last message sound_add finished came locked */

#ifdef __cplusplus
}
#endif
