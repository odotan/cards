/*
 * live.c - Type live short parts, the app's format (js/sound.js, v1.0.285):
 *   Plain:  0xC6 | seq (2) | pos (2) | overlap byte (only when pos > 0) | new bytes | first 2 bytes of SHA-256(all before)
 *   Sealed: 0xC7 | key id (2) | session (4) | seq (2) | pos (2) | AES-256-GCM(overlap byte | new bytes) | 4-byte tag
 * pos is where the new bytes start in the text typed since Type live went on. The overlap byte is the one just
 * before them: if ours differs, or pos is past what we have, a piece went missing and the text shows " ... ".
 * A piece that starts before what we have is a repeat and adds nothing.
 */
#include <string.h>
#include "puck_wallet.h"
#include "sha2.h"
#include "memzero.h"

static uint32_t have;          /* bytes of the typed text so far */
static uint8_t last;           /* the last of them */
void live_reset(void) { have = 0; last = 0; }

int live_piece(const uint8_t *f, size_t n, char *out, size_t cap) {
    uint8_t body[160]; size_t bl; uint32_t pos;
    if (n < 1) return SEAL_BAD;
    if (f[0] == 0xC6) {
        if (n < 5 + 2 + 1) return SEAL_BAD;
        uint8_t h[32]; sha256_Raw(f, n - 2, h);
        if (memcmp(h, f + n - 2, 2)) return SEAL_BAD;
        pos = ((uint32_t)f[3] << 8) | f[4];
        bl = n - 5 - 2; if (bl > sizeof body) return SEAL_BAD;
        memcpy(body, f + 5, bl);
    } else if (f[0] == 0xC7) {
        if (n < 11) return SEAL_BAD;
        pos = ((uint32_t)f[9] << 8) | f[10];
        int r = seal_open_live(f, n, body, sizeof body);
        if (r < 0) return r;
        bl = (size_t)r;
    } else return SEAL_BAD;
    const uint8_t *add = body; size_t al = bl;
    if (pos > 0) { if (!al) return SEAL_BAD; add++; al--; }
    if (pos + al <= have) { memzero(body, sizeof body); return 0; }   /* heard already */
    size_t o = 0;
    bool gap = pos > have || (pos > 0 && pos == have && body[0] != last);
    if (pos < have) { size_t skip = have - pos; add += skip; al -= skip; }   /* part of it heard already */
    if (gap && have > 0) { if (cap < 6) return SEAL_BAD; memcpy(out, " ... ", 5); o = 5; }
    if (o + al + 1 > cap) { memzero(body, sizeof body); return SEAL_BAD; }
    memcpy(out + o, add, al); o += al; out[o] = 0;
    have = pos + (uint32_t)(bl - (pos > 0 ? 1 : 0));          /* the end of this piece */
    last = al ? add[al - 1] : last;
    memzero(body, sizeof body);
    return (int)o;
}
