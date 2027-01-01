/* lang.c: see lang.h. A language is unpacked whole when it is first chosen and then stays, so that a text a page holds on to is never gone. */
#include "lang.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "lang_data.h"
#if __has_include("miniz.h")
#include "miniz.h"                                          /* the chip has it in its own memory */
bool lang_unpack(const uint8_t *pack, uint32_t small, void *to, uint32_t size) {
    tinfl_decompressor *const d = malloc(sizeof *d); if (!d) return false; tinfl_init(d); size_t in = small, out = size;
    const tinfl_status s = tinfl_decompress(d, pack, &in, to, to, &out, TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF); free(d); return s == TINFL_STATUS_DONE && out == size;
}
#else
bool lang_unpack(const uint8_t *pack, uint32_t small, void *to, uint32_t size) { return false; }
#endif
static const char **had[LANGS_N], **volatile now; static volatile int at;
int lang_now(void) { return at; }
int lang_count(void) { return LANGS_N; }
const char *lang_code(int k) { return LANGS[k].code; }
const char *lang_name(int k) { return LANGS[k].name; }
const char *lang_choose(int k) { return LANGS[k].choose; }
bool lang_right(void) { return LANGS[at].right; }
int lang_of(const char *code) { for (int k = 1; k < LANGS_N; k++) if (!strcmp(LANGS[k].code, code)) return k; return 0; }
bool lang_take(int k) {
    if (k < 0 || k >= LANGS_N) k = 0;
    if (k && !had[k]) {
        const lang_pack *const p = &LANGS[k]; const char **const to = malloc(LANG_TEXTS * sizeof *to + p->size); if (!to) return false; char *t = (char *)(to + LANG_TEXTS);
        if (!lang_unpack(p->pack, p->small, t, p->size)) { free(to); return false; } for (int i = 0; i < LANG_TEXTS; i++) { to[i] = t; t += strlen(t) + 1; } had[k] = to;
    }
    now = had[k]; at = k; return true;
}
const char *lang_text(const char *en) {
    const char **const t = now; if (!t || !en) return en; uint32_t h = 0x811c9dc5; for (const uint8_t *q = (const uint8_t *)en; *q; q++) h = (h ^ *q) * 0x01000193;
    for (int a = 0, b = LANG_TEXTS - 1; a <= b;) { const int m = (a + b) / 2; if (LANG_KEYS[m] == h) return *t[m] ? t[m] : en; if (LANG_KEYS[m] < h) a = m + 1; else b = m - 1; }
    #ifdef LANG_MISSED
    LANG_MISSED(en);
    #endif
    return en;
}
uint32_t lang_letter(const char **t) {
    const uint8_t *s = (const uint8_t *)*t; if (!*s) return 0; const int more = *s < 0xC0 ? 0 : *s < 0xE0 ? 1 : *s < 0xF0 ? 2 : 3; uint32_t c = more ? *s & (0x3F >> more) : *s; s++;
    for (int i = 0; i < more && (*s & 0xC0) == 0x80; i++) c = c << 6 | (*s++ & 0x3F); *t = (const char *)s; return c;
}
void lang_caps(char *t) {
    for (uint8_t *s = (uint8_t *)t; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; else if (*s == 0xC3 && s[1] >= 0xA0 && s[1] != 0xB7 && s[1] != 0xBF) *++s -= 32; else if (*s == 0xC5 && s[1] == 0x93) *++s = 0x92;
        else if (*s == 0xD0 && s[1] >= 0xB0) *++s -= 32; else if (*s == 0xD1 && s[1] < 0x90) { *s = 0xD0; *++s += 32; } else if (*s == 0xD1 && s[1] == 0x91) { *s = 0xD0; *++s = 0x81; }   /* Cyrillic, yo too */
}
