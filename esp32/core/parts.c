/*
 * parts.c - long texts as several QR codes, and payments as sound frames.
 */
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define SLOW_MEM EXT_RAM_BSS_ATTR                      /* the outside memory: the chip's own is needed for the picture */
#else
#define SLOW_MEM
#endif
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

void sound_reset(sound_joiner *j) { memzero(j, sizeof(*j)); }

bool sound_was_sealed;

static SLOW_MEM uint8_t all[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];   /* a whole message, only while sound_add or frames_of works on it */
static int add_part(sound_joiner *j, const uint8_t *f, size_t n, char *text, size_t cap) {
    if (n >= 7 && f[0] == SOUND_MAGIC_CHECKED) {           /* check this part on its own, then read it as 0xC4 */
        uint8_t h[32]; sha256_Raw(f, n - 2, h);
        if (memcmp(h, f + n - 2, 2)) return -3;
        n -= 2;
    } else if (n >= 5 && f[0] != SOUND_MAGIC) return -1;
    if (n < 5 || f[3] == 0 || f[3] > SOUND_MAX_FRAMES || f[2] >= f[3] || n - 4 > SOUND_FRAME_DATA) return -1;
    if (j->id != f[1] || j->count != f[3]) { sound_reset(j); j->id = f[1]; j->count = f[3]; }
    if (!j->got[f[2]]) { j->got[f[2]] = 1; j->have++; }
    j->len[f[2]] = (uint8_t)(n - 4);
    memcpy(j->data[f[2]], f + 4, n - 4);
    if (j->have < j->count) return 0;
    /* join, then check: prefix | 0 | payload | sha256(prefix|0|payload)[0..4] */
    size_t t = 0;
    for (int i = 0; i < j->count; i++) { memcpy(all + t, j->data[i], j->len[i]); t += j->len[i]; }
    sound_was_sealed = false;
    if (t && all[0] == SEAL_MAGIC) {                       /* locked: open it first (seal.c), then check M as usual */
        static SLOW_MEM uint8_t m[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];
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
int sound_add(sound_joiner *j, const uint8_t *f, size_t n, char *text, size_t cap) { const int r = add_part(j, f, n, text, cap); if (r) memzero(all, sizeof all); return r; }

static int cut_up(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max, bool checked) {
    /* text is CARDS:<KIND>:<COIN>:<b32>; the base32 part travels as plain bytes */
    const char *last = strrchr(text, ':');
    if (!last) return 0;
    size_t pl = (size_t)(last - text);
    if (pl > 24) return 0;
    memcpy(all, text, pl); all[pl] = 0;
    int b = b32_decode(last + 1, strlen(last + 1), all + pl + 1, sizeof(all) - pl - 5);
    if (b < 0) return 0;
    size_t t = pl + 1 + (size_t)b;
    uint8_t h[32]; sha256_Raw(all, t, h); memcpy(all + t, h, 4); t += 4;
    size_t per = checked ? SOUND_FRAME_DATA - 2 : SOUND_FRAME_DATA;
    int n = (int)((t + per - 1) / per);
    if (n > max || n > SOUND_MAX_FRAMES) return 0;
    for (int i = 0; i < n; i++) {
        size_t off = (size_t)i * per, l = t - off < per ? t - off : per;
        frames[i][0] = checked ? SOUND_MAGIC_CHECKED : SOUND_MAGIC; frames[i][1] = msg_id; frames[i][2] = (uint8_t)i; frames[i][3] = (uint8_t)n;
        memcpy(frames[i] + 4, all + off, l);
        lens[i] = 4 + l;
        if (checked) { sha256_Raw(frames[i], lens[i], h); memcpy(frames[i] + lens[i], h, 2); lens[i] += 2; }
    }
    return n;
}
static int frames_of(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max, bool checked) { const int n = cut_up(text, msg_id, frames, lens, max, checked); memzero(all, sizeof all); return n; }
int sound_frames(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max) { return frames_of(text, msg_id, frames, lens, max, false); }
int sound_frames_checked(const char *text, uint8_t msg_id, uint8_t frames[][4 + SOUND_FRAME_DATA], size_t lens[], int max) { return frames_of(text, msg_id, frames, lens, max, true); }
