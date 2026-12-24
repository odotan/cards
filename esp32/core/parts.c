/*
 * parts.c - long texts as several QR codes, and payments as sound frames.
 */
#include <string.h>
#include <stdio.h>
#include "puck_wallet.h"
#include "memzero.h"
#include "sha2.h"

/* Same as js/wallet.js toParts / partJoiner:
     CARDS:PART:<id>:<n>:<total>:<piece>, id = first 4 base32 letters of SHA-256 of the whole text.
   The puck uses smaller pieces than the phone (its screen is small), which the app's joiner accepts. */
int text_to_parts(const char *text, size_t part_size, char parts[][256], int max_parts) {
    size_t len = strlen(text);
    if (part_size > 200) part_size = 200;
    if (len <= part_size) {
        if (max_parts < 1 || len >= 256) return 0;
        strcpy(parts[0], text);
        return 1;
    }
    uint8_t h[32]; char id32[60];
    sha256_Raw((const uint8_t *)text, len, h);
    b32_encode(h, 32, id32, sizeof id32);
    int n = (int)((len + part_size - 1) / part_size);
    if (n > max_parts) return 0;
    for (int i = 0; i < n; i++) {
        size_t off = (size_t)i * part_size, l = len - off < part_size ? len - off : part_size;
        int w = snprintf(parts[i], 256, "CARDS:PART:%.4s:%d:%d:", id32, i + 1, n);
        memcpy(parts[i] + w, text + off, l);
        parts[i][w + l] = 0;
    }
    return n;
}

void sound_reset(sound_joiner *j) { memset(j, 0, sizeof(*j)); }

bool sound_was_sealed;

int sound_add(sound_joiner *j, const uint8_t *f, size_t n, char *text, size_t cap) {
    if (n < 5 || f[0] != SOUND_MAGIC || f[3] == 0 || f[3] > SOUND_MAX_FRAMES || f[2] >= f[3] || n - 4 > SOUND_FRAME_DATA) return -1;
    if (j->id != f[1] || j->count != f[3]) { sound_reset(j); j->id = f[1]; j->count = f[3]; }
    if (!j->got[f[2]]) { j->got[f[2]] = 1; j->have++; }
    j->len[f[2]] = (uint8_t)(n - 4);
    memcpy(j->data[f[2]], f + 4, n - 4);
    if (j->have < j->count) return 0;
    /* join, then check: prefix | 0 | payload | sha256(prefix|0|payload)[0..4] */
    static uint8_t all[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];
    size_t t = 0;
    for (int i = 0; i < j->count; i++) { memcpy(all + t, j->data[i], j->len[i]); t += j->len[i]; }
    sound_was_sealed = false;
    if (t && all[0] == SEAL_MAGIC) {                       /* locked: open it first (seal.c), then check M as usual */
        static uint8_t m[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];
        int ml = seal_open(all, t, m, sizeof m);
        if (ml < 0) { sound_reset(j); return ml == SEAL_OTHER_KEY ? -2 : -1; }
        memcpy(all, m, (size_t)ml); memzero(m, (size_t)ml);
        t = (size_t)ml; sound_was_sealed = true;
    }
    uint8_t h[32];
    if (t < 6) { sound_reset(j); return -1; }
    sha256_Raw(all, t - 4, h);
    if (memcmp(h, all + t - 4, 4)) { sound_reset(j); return -1; }
    uint8_t *zero = memchr(all, 0, t - 4);
    if (!zero || zero == all || zero - all > 24) { sound_reset(j); return -1; }
    size_t pl = (size_t)(zero - all);
    if (pl + 1 >= cap) { sound_reset(j); return -1; }
    memcpy(text, all, pl);
    text[pl] = ':';
    size_t e = b32_encode(zero + 1, t - 4 - pl - 1, text + pl + 1, cap - pl - 1);
    sound_reset(j);
    return e ? 1 : -1;
}

int sound_frames(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max) {
    /* text is CARDS:<KIND>:<COIN>:<b32>; the base32 part travels as plain bytes */
    const char *last = strrchr(text, ':');
    if (!last) return 0;
    static uint8_t all[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];
    size_t pl = (size_t)(last - text);
    if (pl > 24) return 0;
    memcpy(all, text, pl); all[pl] = 0;
    int b = b32_decode(last + 1, strlen(last + 1), all + pl + 1, sizeof(all) - pl - 5);
    if (b < 0) return 0;
    size_t t = pl + 1 + (size_t)b;
    uint8_t h[32]; sha256_Raw(all, t, h); memcpy(all + t, h, 4); t += 4;
    int n = (int)((t + SOUND_FRAME_DATA - 1) / SOUND_FRAME_DATA);
    if (n > max || n > SOUND_MAX_FRAMES) return 0;
    for (int i = 0; i < n; i++) {
        size_t off = (size_t)i * SOUND_FRAME_DATA, l = t - off < SOUND_FRAME_DATA ? t - off : SOUND_FRAME_DATA;
        frames[i][0] = SOUND_MAGIC; frames[i][1] = msg_id; frames[i][2] = (uint8_t)i; frames[i][3] = (uint8_t)n;
        memcpy(frames[i] + 4, all + off, l);
        lens[i] = 4 + l;
    }
    return n;
}
