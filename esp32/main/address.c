/* address.c - see address.h */
#include "address.h"
#include "styles_defaults.h"
#include <math.h>
#include <string.h>

static float wide(const lv_font_t *f, const char *a, int n) { float w = 0; for (int i = 0; i < n; i++) w += lv_font_get_glyph_width(f, (uint8_t)a[i], 0); return w; }
/* Where to cut is measured once, in the largest letters: the smaller ones have the same shapes */
static void cut(address_cut *c, const char *a, int rows, const lv_font_t *f) {
    const int n = (int)strlen(a); float up[160]; const int m = LV_MIN(n, 159); up[0] = 0; for (int i = 0; i < m; i++) up[i + 1] = up[i] + lv_font_get_glyph_width(f, (uint8_t)a[i], 0);
    c->rows = m < 2 * rows ? 1 : rows; c->from[0] = 0; c->from[c->rows] = m; if (c->rows == 1) return;
    float best = 1e9f; const int each = (m + rows / 2) / rows;
    for (int i = LV_MAX(1, each - 4); i <= LV_MIN(m - rows + 1, each + 4); i++)
        for (int j = rows == 2 ? m : LV_MAX(i + 1, 2 * each - 5); j <= (rows == 2 ? m : LV_MIN(m - 1, 2 * each + 5)); j++) {
            const float w[3] = { up[i], up[j] - up[i], up[m] - up[j] }; float most = LV_MAX(w[0], w[1]), least = LV_MIN(w[0], w[1]); if (rows > 2) { most = LV_MAX(most, w[2]); least = LV_MIN(least, w[2]); }
            if (most - least < best - .001f) { best = most - least; c->from[1] = i; if (rows > 2) c->from[2] = j; }
        }
}
void address_fit(address_cut *c, const char *a, int rows, float px, const float *room) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_24, &lv_font_montserrat_22, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    static const uint8_t size[] = { 24, 22, 20, 18, 16, 14, 12 }; const int steps = sizeof step / sizeof step[0]; cut(c, a, LV_MIN(rows, ADDRESS_ROWS), step[0]);
    for (int k = 0; k < steps; k++) {
        if (size[k] > px + .5f && k + 1 < steps) continue;
        bool in = true; c->font = step[k]; c->wide = 0; for (int i = 0; i < c->rows; i++) { c->w[i] = wide(step[k], a + c->from[i], c->from[i + 1] - c->from[i]); c->wide = LV_MAX(c->wide, c->w[i]); }
        for (int i = 0; i < c->rows; i++) in &= c->wide <= room[i];
        if (in) return;
    }
}
float address_line(const address_cut *c) { return lv_font_get_line_height(c->font) * STY_ADDRESS_LINE; }
void address_draw(lv_layer_t *l, const address_cut *c, const char *a, float cx, float y, float line, lv_color_t ink) {
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = ink; d.font = c->font; d.text_local = 1; const int h = lv_font_get_line_height(c->font);
    for (int i = 0; i < c->rows; i++) {
        const int n = c->from[i + 1] - c->from[i]; const float gap = n > 1 ? (c->wide - c->w[i]) / (n - 1) : 0; float x = cx - (n > 1 ? c->wide : c->w[i]) / 2; const int top = (int)lrintf(y + i * line - h / 2.0f);
        for (int k = 0; k < n; k++) {
            const char t[2] = { a[c->from[i] + k], 0 }; const float w = lv_font_get_glyph_width(c->font, (uint8_t)t[0], 0); const int X = (int)lrintf(x);
            d.text = t; const lv_area_t at = { X, top, X + (int)ceilf(w) + 4, top + h - 1 }; lv_draw_label(l, &d, &at); x += w + gap;
        }
    }
}
