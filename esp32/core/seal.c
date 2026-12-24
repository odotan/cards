/*
 * seal.c - locked sound: the payment (or seed, or test text) travels by sound encrypted, so someone
 * nearby who records it learns nothing. The format is the app's (js/sound.js, v1.0.260):
 *
 * Each time the puck listens it makes a new random 32-byte key and shows it as a QR code:
 *     CARDS:KEY1:<base32 of the key>
 * The phone scans it, builds the usual message M = prefix | 0x00 | payload | SHA-256(...)[0..4], and sends
 *     E = 0xE1 | key id | nonce (12) | AES-256-GCM ciphertext of M with its 16-byte tag at the end
 * where key id = first 4 bytes of SHA-256(key) and the extra checked data is 0xE1 | key id.
 * E travels in the same sound frames as M would; the first byte tells them apart (0xE1 locked, 'C' plain).
 * The puck opens it with the key, checks the tag, and forgets the key. AES-GCM is ESP-IDF's mbedtls
 * (with the ESP32-S3's AES hardware); the browser uses its own Web Crypto.
 */
#include <string.h>
#include "puck_wallet.h"
#include "mbedtls/gcm.h"
#include "mbedtls/aes.h"
#include "sha2.h"
#include "memzero.h"

static uint8_t key[32], kid[4];
static bool have_key;

void seal_set_key(const uint8_t k[32]) {
    uint8_t h[32];
    memcpy(key, k, 32); sha256_Raw(key, 32, h); memcpy(kid, h, 4); have_key = true;
}
void seal_forget(void) { memzero(key, sizeof key); memzero(kid, sizeof kid); have_key = false; }
bool seal_has_key(void) { return have_key; }

size_t seal_key_text(char *out, size_t cap) {
    if (!have_key || cap < 12 + 53) return 0;
    memcpy(out, "CARDS:KEY1:", 11);
    size_t n = b32_encode(key, 32, out + 11, cap - 11);
    return n ? 11 + n : 0;
}

int seal_open(const uint8_t *e, size_t n, uint8_t *m, size_t cap) {
    if (n < SEAL_HEAD + 16 + 1 || e[0] != SEAL_MAGIC) return SEAL_BAD;
    if (!have_key || memcmp(e + 1, kid, 4)) return SEAL_OTHER_KEY;
    size_t ml = n - SEAL_HEAD - 16;
    if (ml > cap) return SEAL_BAD;
    mbedtls_gcm_context g;
    mbedtls_gcm_init(&g);
    int r = mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256);
    if (!r) r = mbedtls_gcm_auth_decrypt(&g, ml, e + 5, 12, e, 5, e + n - 16, 16, e + SEAL_HEAD, m);
    mbedtls_gcm_free(&g);
    if (r) { memzero(m, ml); return SEAL_BAD; }
    return (int)ml;
}

size_t seal_peek(const uint8_t *e, size_t n, uint8_t *m) {
    /* GCM's counter mode: block i of the text is AES(nonce | 2 + i). Not checked: only to show progress. */
    if (!have_key || n <= SEAL_HEAD || e[0] != SEAL_MAGIC || memcmp(e + 1, kid, 4)) return 0;
    size_t ml = n - SEAL_HEAD;
    mbedtls_aes_context a;
    mbedtls_aes_init(&a);
    mbedtls_aes_setkey_enc(&a, key, 256);
    uint8_t ctr[16], ks[16];
    for (size_t i = 0; i < ml; i += 16) {
        uint32_t c = 2 + (uint32_t)(i / 16);
        memcpy(ctr, e + 5, 12);
        ctr[12] = c >> 24; ctr[13] = c >> 16; ctr[14] = c >> 8; ctr[15] = c;
        mbedtls_aes_crypt_ecb(&a, MBEDTLS_AES_ENCRYPT, ctr, ks);
        for (size_t j = 0; j < 16 && i + j < ml; j++) m[i + j] = e[SEAL_HEAD + i + j] ^ ks[j];
    }
    mbedtls_aes_free(&a);
    memzero(ks, sizeof ks);
    return ml;
}

size_t seal_close(const uint8_t *m, size_t ml, const uint8_t nonce[12], uint8_t *e, size_t cap) {
    if (!have_key || cap < SEAL_HEAD + ml + 16) return 0;
    e[0] = SEAL_MAGIC; memcpy(e + 1, kid, 4); memcpy(e + 5, nonce, 12);
    mbedtls_gcm_context g;
    mbedtls_gcm_init(&g);
    int r = mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256);
    if (!r) r = mbedtls_gcm_crypt_and_tag(&g, MBEDTLS_GCM_ENCRYPT, ml, nonce, 12, e, 5, m, e + SEAL_HEAD, 16, e + SEAL_HEAD + ml);
    mbedtls_gcm_free(&g);
    return r ? 0 : SEAL_HEAD + ml + 16;
}

/* Type live, sealed short part (app v1.0.285): 0xC7 | key id (2) | session (4) | seq (2) | pos (2) | AES-256-GCM | 4-byte tag.
   nonce = session | seq | pos | 0x00 0x00, the extra checked data is the 11 header bytes, key id = first 2 bytes of SHA-256(key). */
int seal_open_live(const uint8_t *f, size_t n, uint8_t *m, size_t cap) {
    if (n < 11 + 4 + 1 || f[0] != 0xC7) return SEAL_BAD;
    if (!have_key || memcmp(f + 1, kid, 2)) return SEAL_OTHER_KEY;
    size_t ml = n - 11 - 4;
    if (ml > cap) return SEAL_BAD;
    uint8_t nonce[12] = { 0 };
    memcpy(nonce, f + 3, 8);
    mbedtls_gcm_context g;
    mbedtls_gcm_init(&g);
    int r = mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256);
    if (!r) r = mbedtls_gcm_auth_decrypt(&g, ml, nonce, 12, f, 11, f + n - 4, 4, f + 11, m);
    mbedtls_gcm_free(&g);
    if (r) { memzero(m, ml); return SEAL_BAD; }
    return (int)ml;
}
