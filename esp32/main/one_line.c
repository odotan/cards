/* one_line.c: LVGL's own letters have no space that keeps two words together (one_line.h), so for them it is drawn as their usual one; and they have no letters but the English ones, so the others
   come from core/letters_*.h, made from the same font by tools/letters_more.py. Linked round LVGL's own (CMakeLists.txt, --wrap). */
#include "lvgl.h"
#include "one_line.h"
#include "lang.h"
#include "letters_latin.h"
#include "letters_cyrillic.h"
#include <stdlib.h>
#include <string.h>
#define SIZES 9
static const lv_font_t *const FONTS[SIZES] = { &lv_font_montserrat_10, &lv_font_montserrat_12, &lv_font_montserrat_14, &lv_font_montserrat_16, &lv_font_montserrat_18, &lv_font_montserrat_20, &lv_font_montserrat_22, &lv_font_montserrat_24, &lv_font_montserrat_28 };   /* in the order of SIZES in tools/letters_more.py */
typedef struct { uint32_t at; uint16_t adv; uint8_t w, h; int8_t x, y; } glyph;
typedef struct { const uint16_t *are; int n; const uint8_t *pack; uint32_t small, size; const char *of; } letter_set;   /* of: the languages that need it, by their two letters */
static const letter_set SETS[] = { { LETTERS_LATIN_ARE, sizeof LETTERS_LATIN_ARE / sizeof *LETTERS_LATIN_ARE, LETTERS_LATIN_PACK, sizeof LETTERS_LATIN_PACK, LETTERS_LATIN_SIZE, "es pt fr de" },
    { LETTERS_CYRILLIC_ARE, sizeof LETTERS_CYRILLIC_ARE / sizeof *LETTERS_CYRILLIC_ARE, LETTERS_CYRILLIC_PACK, sizeof LETTERS_CYRILLIC_PACK, LETTERS_CYRILLIC_SIZE, "ru" } };
#define SETS_N ((int)(sizeof SETS / sizeof *SETS))
static const uint8_t *volatile here[SETS_N];
bool letters_for(int lang) {
    const char *const code = lang_code(lang); for (int i = 0; i < SETS_N; i++) if (strstr(SETS[i].of, code) && !here[i]) { uint8_t *const b = malloc(SETS[i].size); if (!b) return false; if (!lang_unpack(SETS[i].pack, SETS[i].small, b, SETS[i].size)) { free(b); return false; } here[i] = b; } return true;
}
#define MORE 0x80000000u                                     /* in a letter's number: it is one of these. Under it the set, the size and its place */
static const glyph *find(const lv_font_t *f, uint32_t c, uint32_t *id) {
    for (int k = 0; k < SETS_N; k++) { const letter_set *const s = &SETS[k]; if (!here[k] || c < s->are[0] || c > s->are[s->n - 1]) continue; int z = 0; while (z < SIZES && FONTS[z] != f) z++; if (z == SIZES) return NULL;
        for (int a = 0, b = s->n - 1; a <= b;) { const int m = (a + b) / 2; if (s->are[m] == c) { *id = MORE | (uint32_t)k << 16 | (uint32_t)(z * s->n + m); return (const glyph *)here[k] + z * s->n + m; } if (s->are[m] < c) a = m + 1; else b = m - 1; } }
    return NULL;
}
bool __real_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next);
bool __wrap_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next);
bool __wrap_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next) {
    if (__real_lv_font_get_glyph_dsc_fmt_txt(f, d, c == 0xA0 ? ' ' : c, next == 0xA0 ? ' ' : next)) return true; uint32_t id; const glyph *const g = c < 0xA1 ? NULL : find(f, c, &id); if (!g) return false;
    d->adv_w = (g->adv + 8) >> 4; d->box_w = g->w; d->box_h = g->h; d->ofs_x = g->x; d->ofs_y = g->y; d->format = LV_FONT_GLYPH_FORMAT_A4; d->is_placeholder = false; d->gid.index = id; return true;
}
const void *__real_lv_font_get_bitmap_fmt_txt(lv_font_glyph_dsc_t *d, lv_draw_buf_t *to);
const void *__wrap_lv_font_get_bitmap_fmt_txt(lv_font_glyph_dsc_t *d, lv_draw_buf_t *to);
const void *__wrap_lv_font_get_bitmap_fmt_txt(lv_font_glyph_dsc_t *d, lv_draw_buf_t *to) {
    if (!(d->gid.index & MORE)) return __real_lv_font_get_bitmap_fmt_txt(d, to); const int k = d->gid.index >> 16 & 0xFF; const letter_set *const s = &SETS[k]; const glyph *const g = (const glyph *)here[k] + (d->gid.index & 0xFFFF);
    const uint8_t *const from = here[k] + sizeof *g * (size_t)(SIZES * s->n) + g->at; const uint32_t st = to->header.stride; int i = 0; for (int y = 0; y < g->h; y++) for (int x = 0; x < g->w; x++, i++) to->data[y * st + x] = (uint8_t)((i & 1 ? from[i / 2] & 15 : from[i / 2] >> 4) * 17);
    lv_draw_buf_flush_cache(to, NULL); return to;
}
