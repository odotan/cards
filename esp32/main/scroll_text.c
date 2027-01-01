/* scroll_text.c: see scroll_text.h */
#include <math.h>
#include <string.h>
#include "scroll_text.h"
#include "boards.h"
#include "lang.h"
#include "esp_attr.h"
#include "misc/lv_bidi.h"
#include "misc/lv_bidi_private.h"
#include "styles_defaults.h"
#define LCD_R 180
#define SCALE (LCD_R / 180.0f)
static bool dot_at(const scroll_text *q, int i) { return q->dot && q->dot(q->ctx, i); }
static const lv_font_t *font_at(const scroll_text *q, int i) { return i < q->lead ? q->lead_f : q->f; }
static bool inside(const scroll_text *q, int i) { return (q->t[i] & 0xC0) == 0x80; }   /* not the first byte of its letter */
static float adv(const scroll_text *q, int i, int end) {     /* how far on the next letter stands */
    if (dot_at(q, i)) return q->dot_w; if (q->t[i] == '\n' || inside(q, i)) return 0; const char *t = q->t + i; const uint32_t c = lang_letter(&t); i = (int)(t - q->t); return lv_font_get_glyph_width(font_at(q, i - 1), c, i < end && !dot_at(q, i) ? lang_letter(&t) : 0) / SCALE;
}
static bool air(const scroll_text *q, int i) { return !dot_at(q, i) && (q->t[i] == ' ' || q->t[i] == '\n'); }
static float em(const scroll_text *q) { return lv_font_get_line_height(q->f) / SCALE * .87f; }
typedef struct { float x, letter, space; int end; } spread;  /* where the row begins, and how much more room is behind each letter and each space; end: of what is drawn */
/* A row in a language that runs from right to left: its letters in the order they stand in on the glass, from the left, each with its place in the text. Worked out by the same rules as in every label */
#define TURN 400
typedef struct { uint32_t c; uint16_t at; } stood;
static bool right_to_left(const char *t, int n) { for (int i = 0; i < n; i++) if ((uint8_t)t[i] >= 0xD6 && (uint8_t)t[i] <= 0xDB) return true; return false; }
static int turned(const scroll_text *q, int from, int end, const stood **to) {   /* 0: it runs from left to right */
    static EXT_RAM_BSS_ATTR stood o[TURN]; static EXT_RAM_BSS_ATTR uint16_t where[TURN], of[TURN]; static EXT_RAM_BSS_ATTR char t[TURN * 2]; static const char *was; static uint32_t sum; static int a, b, had;
    const int len = end - from; if (len < 1 || len >= TURN * 2 || !right_to_left(q->t + from, len)) return 0; uint32_t h = 5381; for (int i = from; i < end; i++) h = h * 33 ^ (uint8_t)q->t[i]; *to = o; if (was == q->t && a == from && b == end && sum == h) return had;
    int n = 0; for (int i = from; i < end && n < TURN; i++) if (!inside(q, i)) of[n++] = (uint16_t)i; if (n >= TURN) return 0;
    lv_bidi_process_paragraph(q->t + from, t, (uint32_t)len, lv_bidi_detect_base_dir(q->t), where, (uint16_t)n); const char *u = t; for (int k = 0; k < n; k++) { o[k].c = lang_letter(&u); o[k].at = of[where[k] & 0x7FFF]; }
    was = q->t; a = from; b = end; sum = h; return had = n;
}
static bool joined(uint32_t c) { return c >= 0x600 && c <= 0x6FF; }   /* Arabic: no more room between letters, or they come apart */
static float stood_adv(const scroll_text *q, uint32_t c) { return c == '\n' ? 0 : lv_font_get_glyph_width(q->f, c, 0) / SCALE; }
static spread spread_of(const scroll_text *q, int r) {
    const int from = q->row[r], to = q->row[r + 1]; int end = to, n = 0; spread s = { .end = to }; const bool last = r == q->rows - 1; if (!last) while (end > from && air(q, end - 1)) end--;
    const stood *o; const int turn = turned(q, from, end, &o); if (turn) {
        bool one = false; float w = 0; for (int k = 0; k < turn; k++) { w += stood_adv(q, o[k].c); one |= joined(o[k].c); } for (int k = 0; k + 1 < turn; k++) n += o[k].c == ' ' ? STY_SCROLL_TEXT_SPACE : !one;
        s.x = q->rows < 2 || q->kept ? -w / 2 : q->w / 2 - w; s.end = end; if (last || q->kept || memchr(q->t + end, '\n', (size_t)(to - end)) || n < 1) return s;
        const float each = (q->w - w) / n; if (each > 0 && each * (one ? .35f : 1) <= STY_SCROLL_TEXT_MOST * em(q)) { s.letter = one ? 0 : each; s.space = each * STY_SCROLL_TEXT_SPACE; s.x = -q->w / 2; } return s;
    }
    float w = 0; for (int i = from; i < end; i++) { w += adv(q, i, end); if (i + 1 < end && !inside(q, i)) n += air(q, i) ? STY_SCROLL_TEXT_SPACE : 1; } s.x = q->rows < 2 || q->kept ? -w / 2 : -q->w / 2; s.end = last ? to : end;
    if (last || q->kept || memchr(q->t + end, '\n', (size_t)(to - end)) || n < 1) return s; const float each = (q->w - w) / n; if (each > 0 && each <= STY_SCROLL_TEXT_MOST * em(q)) { s.letter = each; s.space = each * STY_SCROLL_TEXT_SPACE; } return s;
}
static float stood_step(const scroll_text *q, const spread *s, uint32_t c) { return stood_adv(q, c) + (c == ' ' ? s->space : s->letter); }
static float step_of(const scroll_text *q, const spread *s, int i, int end) { return inside(q, i) ? 0 : adv(q, i, end) + (air(q, i) ? s->space : s->letter); }

bool scroll_text_at(const scroll_text *q, int r, scroll_at *at) {
    if (r < 0 || r >= q->rows) return false; if (!q->turns) { *at = (scroll_at){ q->mid + r * q->step, 1, 1 }; return true; }
    const float R = q->half * STY_SCROLL_TEXT_ROUND, a = (r - q->roll) * q->step / R; if (fabsf(a) >= 1.5f) return false; const float c = cosf(a), y = R * sinf(a); if (fabsf(y) > q->half) return false;
    *at = (scroll_at){ q->mid + y, 1 - STY_SCROLL_TEXT_SHRINK * (1 - c), powf(c, STY_SCROLL_TEXT_FADE) * (R > q->half ? LV_MIN(1.0f, (q->half - fabsf(y)) / (q->step / 2)) : 1) }; return at->opa > .02f;
}
float scroll_text_wide(float mid, float step) { const float y = fabsf(mid) + step / 2; return 2 * sqrtf(STY_SCROLL_TEXT_READ_RIM * STY_SCROLL_TEXT_READ_RIM - y * y); }
float scroll_text_clear(const scroll_text *q) { return acosf(STY_SCROLL_TEXT_CLEAR) * q->half * STY_SCROLL_TEXT_ROUND / q->step; }
float scroll_text_x(const scroll_text *q, int r, int i) {
    const spread s = spread_of(q, r); float x = s.x; const stood *o; const int turn = turned(q, q->row[r], s.end, &o); if (turn) { for (int k = 0; k < turn && o[k].at != i; k++) x += stood_step(q, &s, o[k].c); return x; }
    for (int k = q->row[r]; k < i && k < s.end; k++) x += step_of(q, &s, k, s.end); return x;
}
int scroll_text_row(const scroll_text *q, float y) { int got = 0; float least = 1e6f; for (int r = 0; r < q->rows; r++) { scroll_at a; if (scroll_text_at(q, r, &a) && fabsf(y - a.y) < least) { least = fabsf(y - a.y); got = r; } } return got; }
int scroll_text_letter(const scroll_text *q, int r, float x) {
    const spread s = spread_of(q, r); const int last = r + 1 < q->rows ? q->row[r + 1] - 1 : q->row[r + 1]; float at = s.x; int i = q->row[r];
    const stood *o; const int turn = turned(q, i, s.end, &o); if (turn) { int k = 0; for (; k + 1 < turn; k++) { const float w = stood_step(q, &s, o[k].c); if (x <= at + w) break; at += w; } return o[k].at; }
    for (; i < last; i++) { const float w = i < s.end ? step_of(q, &s, i, s.end) : 0; if (x <= at + w / 2) break; at += w; } return i;
}

/* ---------- its letters, in any size ---------- */
static uint16_t *pixel(lv_layer_t *l, int x, int y) { return (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * (int)(l->draw_buf->header.stride / 2) + x - l->buf_area.x1; }
#define GLYPH 40                                             /* the largest letter, px */
static void letter(lv_layer_t *l, const lv_font_t *f, uint32_t ch, float x, float feet, float s, uint16_t ink, float opa) {   /* x: where it begins, feet: what it stands on, both on the glass */
    static EXT_RAM_BSS_ATTR _Alignas(64) uint8_t room[GLYPH * GLYPH]; lv_font_glyph_dsc_t g; const lv_area_t *const v = &l->_clip_area; if (!lv_font_get_glyph_dsc(f, &g, ch, 0) || !g.box_w || !g.box_h || g.box_w > GLYPH || g.box_h > GLYPH) return;
    const bool plain = s > .985f && fabsf(feet - lrintf(feet)) < .02f; if (plain) { s = 1; x = lrintf(x); feet = lrintf(feet); }   /* in the middle and at rest it is the font's own letter, pixel by pixel */
    const float left = x + g.ofs_x * s, top = feet - (g.ofs_y + g.box_h) * s; const int x1 = LV_MAX(v->x1, (int)floorf(left)), x2 = LV_MIN(v->x2, (int)ceilf(left + g.box_w * s) - 1), y1 = LV_MAX(v->y1, (int)floorf(top)), y2 = LV_MIN(v->y2, (int)ceilf(top + g.box_h * s) - 1); if (x1 > x2 || y1 > y2) return;
    lv_draw_buf_t b; if (lv_draw_buf_init(&b, g.box_w, g.box_h, LV_COLOR_FORMAT_A8, LV_STRIDE_AUTO, room, sizeof room) != LV_RESULT_OK) return; const lv_draw_buf_t *const got = lv_font_get_glyph_bitmap(&g, &b); if (!got) return; const int st = got->header.stride;
    for (int Y = y1; Y <= y2; Y++) {
        uint16_t *p = pixel(l, x1, Y); if (plain) { const uint8_t *from = got->data + (Y - (int)top) * st + x1 - (int)left; for (int X = x1; X <= x2; X++, p++, from++) if (*from) *p = lv_color_16_16_mix(ink, *p, (uint8_t)(*from * opa)); continue; }
        const uint8_t *row[4]; for (int k = 0; k < 4; k++) { const int gy = (int)floorf((Y + (k + .5f) / 4 - top) / s); row[k] = gy < 0 || gy >= g.box_h ? NULL : got->data + gy * st; }
        for (int X = x1; X <= x2; X++, p++) { int sum = 0; for (int m = 0; m < 4; m++) { const int gx = (int)floorf((X + (m + .5f) / 4 - left) / s); if (gx < 0 || gx >= g.box_w) continue; for (int k = 0; k < 4; k++) if (row[k]) sum += row[k][gx]; } if (sum) *p = lv_color_16_16_mix(ink, *p, (uint8_t)(sum / 16 * opa)); }   /* sixteen places in the pixel */
    }
}
void scroll_text_draw(lv_layer_t *l, const scroll_text *q, int r, int from, int to, lv_color_t c, float opa) {
    scroll_at a; if (l->color_format != LV_COLOR_FORMAT_RGB565 || !scroll_text_at(q, r, &a)) return; const lv_font_t *const f = font_at(q, q->row[r]); const float lh = lv_font_get_line_height(f), y = LCD_R + a.y * SCALE, h = lh * a.s / 2 + 1; if (y + h < l->_clip_area.y1 || y - h > l->_clip_area.y2) return;
    const spread s = spread_of(q, r); const bool still = a.s > .985f && (!q->turns || q->roll == floorf(q->roll)); const float feet = still ? lrintf(y - lh / 2) + lh - f->base_line : y + (lh / 2 - f->base_line) * a.s; const uint16_t ink = lv_color_to_u16(c); opa *= a.opa; float x = s.x;
    const stood *o; const int turn = turned(q, q->row[r], s.end, &o); if (turn) { for (int k = 0; k < turn; k++) { const uint32_t c = o[k].c; if (o[k].at >= from && o[k].at < to && c != ' ' && c != '\n') letter(l, f, c, LCD_R + (q->x + x * a.s) * SCALE, feet, a.s, ink, opa); x += stood_step(q, &s, c); } return; }
    for (int i = q->row[r]; i < s.end && i < to; i++) {
        if (i >= from && dot_at(q, i)) { const float R = q->dot_r * a.s * SCALE, X = LCD_R + (q->x + (x + q->dot_w / 2) * a.s) * SCALE; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = c; d.bg_opa = (lv_opa_t)(255 * opa); const lv_area_t o = { (int)lrintf(X - R), (int)lrintf(y - R), (int)lrintf(X + R) - 1, (int)lrintf(y + R) - 1 }; lv_draw_rect(l, &d, &o); }
        else if (i >= from && !air(q, i) && !inside(q, i)) { const char *t = q->t + i; letter(l, f, lang_letter(&t), LCD_R + (q->x + x * a.s) * SCALE, feet, a.s, ink, opa); }
        x += step_of(q, &s, i, s.end);
    }
}

/* ---------- where the rows break ---------- */
int scroll_text_break(const scroll_text *q, uint16_t *row, int most, bool best) {
    const char *const t = q->t; const int len = (int)strlen(t); int rows = 1; row[0] = 0; float w = 0;
    for (int from = 0, i = 0, gap = 0; i < len && rows < most; i++) {   /* gap: behind the last space of this row */
        const float a = adv(q, i, i + 1); if (air(q, i)) { gap = i + 1; if (t[i] == ' ' || dot_at(q, i)) { w += adv(q, i, len); continue; } } else if (w + a <= q->w) { w += adv(q, i, len); continue; }
        from = row[rows++] = gap > from ? gap : i; w = 0; if (t[i] == '\n') { gap = from; continue; } i = from - 1; gap = from;
    }
    row[rows] = len; if (!best || rows < 2) return rows;
    struct stop { float cost; uint16_t from, at; } *const s = lv_malloc(sizeof *s * (size_t)(len / 2 + 3)); if (!s) return rows; int n = 0; s[n++] = (struct stop){ .cost = 0 };   /* every place where one may break, and how good the way there is */
    for (int i = 1; i <= len && n < len / 2 + 2; i++) {
        if (i < len && !(air(q, i - 1) && !air(q, i)) && t[i - 1] != '\n') continue; s[n] = (struct stop){ .cost = 1e9f, .at = (uint16_t)i }; int end = i; while (end > 0 && air(q, end - 1)) end--; const bool ends = i == len || memchr(t + end, '\n', (size_t)(i - end)); float wide = 0; int k = end;
        for (int b = n - 1; b >= 0; b--) {
            if (memchr(t + s[b].at, '\n', (size_t)(i - 1 - s[b].at))) break; while (k > s[b].at) wide += adv(q, --k, end); if (wide > q->w) break; const float free = (q->w - wide) / LV_MAX(1, end - s[b].at), much = free / (STY_SCROLL_TEXT_MOST * em(q)), c = s[b].cost + (ends ? 0 : much * much + (much > 1 ? 4 : 0)); if (c < s[n].cost) { s[n].cost = c; s[n].from = (uint16_t)b; }
        } n++;
    }
    if (s[n - 1].at == len && s[n - 1].cost < 1e8f) { int m = 0; for (int b = n - 1; b; b = s[b].from) m++; if (m < most) { rows = m; for (int b = n - 1; b; b = s[b].from) row[m--] = s[b].at; } } lv_free(s); return rows;
}
