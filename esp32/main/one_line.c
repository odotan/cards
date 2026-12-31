/* one_line.c: LVGL's own letters have no space that keeps two words together (one_line.h), so for them it is drawn as their usual one. Linked round LVGL's own (CMakeLists.txt, --wrap). */
#include "lvgl.h"
bool __real_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next);
bool __wrap_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next);
bool __wrap_lv_font_get_glyph_dsc_fmt_txt(const lv_font_t *f, lv_font_glyph_dsc_t *d, uint32_t c, uint32_t next) { return __real_lv_font_get_glyph_dsc_fmt_txt(f, d, c == 0xA0 ? ' ' : c, next == 0xA0 ? ' ' : next); }
