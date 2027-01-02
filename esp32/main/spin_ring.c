/* spin_ring.c: see spin_ring.h */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "spin_ring.h"
#include "digits_64.h"
#include "boards.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "styles_defaults.h"
#define G 180
#define TURN 1024                                            /* steps once round the strip */
#define IN ((int)STY_SPIN_LOOK_IN)
#define OUT ((int)STY_SPIN_LOOK_OUT)
#define ROWS (OUT - IN)                                     /* 64 at most, six bits of where */
_Static_assert(STY_SPIN_LOOK_OUT - STY_SPIN_LOOK_IN < 64, "the ring is too deep"); static uint16_t *sums[ROWS], *where; static bool there;      /* sums: for each row from the inside, a piece of memory of its own so that no large one is needed, all of its dots up to here added up, over 65536 left out; where: each dot of the glass's quarter at the top right, its row times TURN and its step */
static EXT_RAM_BSS_ATTR uint8_t digit[10][24 * 24]; static int dig_w[10], dig_h;
static void digits(void) {
    const lv_font_t *const f = STY_SPIN_LOOK_FONT; dig_h = LV_MIN(24, lv_font_get_line_height(f)); uint16_t *const b = heap_caps_malloc(24 * 24 * 2, OUTSIDE_MEM); memset(digit, 0, sizeof digit); if (!b) return;
    for (int i = 0; i < 10; i++) {
        char t[2] = { (char)('0' + i), 0 }; lv_point_t z; lv_text_get_size(&z, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); dig_w[i] = LV_MIN(24, z.x); memset(b, 0, 24 * 24 * 2);
        static lv_draw_buf_t db; lv_draw_buf_init(&db, 24, 24, LV_COLOR_FORMAT_RGB565, 48, b, 24 * 24 * 2); lv_obj_t *cv = lv_canvas_create(lv_layer_top()); lv_obj_add_flag(cv, LV_OBJ_FLAG_HIDDEN); lv_canvas_set_draw_buf(cv, &db);
        lv_layer_t la; lv_canvas_init_layer(cv, &la); lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = lv_color_white(); d.font = f; d.text = t; const lv_area_t a = { 0, 0, 23, 23 }; lv_draw_label(&la, &d, &a); lv_canvas_finish_layer(cv, &la); lv_obj_delete(cv);
        for (int k = 0; k < 24 * 24; k++) digit[i][k] = (uint8_t)((b[k] >> 5 & 63) * 255 / 63);
    }
    heap_caps_free(b);
}
static float dot(int i, float x, float y) {                  /* digit i there, between its dots */
    if (x < 0 || y < 0 || x >= 23 || y >= 23) return 0; const int a = (int)x, b = (int)y; const float u = x - a, v = y - b; const uint8_t *const p = digit[i] + b * 24 + a; return ((p[0] * (1 - u) + p[1] * u) * (1 - v) + (p[24] * (1 - u) + p[25] * u) * v) / 255;
}
/* All the numbers under one another, as they run through the window and, larger, through the middle. Only the ten figures are kept, each column of theirs added up from the top, so that any smear is two looks at them: where a number stands
   in that column nothing but one figure does */
enum { ROWS_MOST = 56, WIDE_MOST = 104, CELLS = 16 };
typedef struct { float each; int high, w[10]; uint16_t *sum[10]; } tape; static tape small, big; static int n_all;
static void tape_shut(tape *t) { for (int i = 0; i < 10; i++) { heap_caps_free(t->sum[i]); t->sum[i] = NULL; } }
static bool tape_open(tape *t, float each, bool large) {     /* each: px from one number to the next */
    const float Z = STY_SPIN_LOOK_PX * STY_SPIN_LOOK_SIZE / STY_SPIN_LOOK_FACE; t->each = each; t->high = (int)ceilf(each); if (t->high > ROWS_MOST) return false;
    for (int i = 0; i < 10; i++) {
        const int w = t->w[i] = large ? digits_64[i].w : (int)ceilf(dig_w[i] * Z); uint16_t *o = t->sum[i] = heap_caps_malloc(w * (t->high + 1) * 2, OUTSIDE_MEM); if (!o) return false; const uint8_t *const d = digits_64_dots + digits_64[i].at; const int top = (int)lrintf(each / 2 + .355f * STY_SPIN_SAY_NUMBER_PX) - digits_64_base;
        for (int x = 0; x < w; x++, o += t->high + 1) {
            uint32_t sum = 0; o[0] = 0; for (int y = 0; y < t->high; y++) {
                int v = 0; if (large) { const int q = (y - top) * w + x; if (y >= top && y < top + digits_64_high) v = (d[q >> 1] >> (q & 1 ? 0 : 4) & 15) * 127 / 15; } else v = (int)(127 * dot(i, (x + .5f - w / 2.0f) / Z + dig_w[i] / 2.0f - .5f, (y + .5f - each / 2) / Z + dig_h / 2.0f - .5f));
                sum += v; o[y + 1] = (uint16_t)sum;
            }
        }
    }
    return true;
}
static void FAST_CODE tape_draw(const tape *t, uint16_t *px, int stride, const lv_area_t *c, float cx, float cy, int wide, float high, float fade, float ang, float smear, uint16_t ink) {   /* wide: of its place, its middle at cx, cy */
    static EXT_RAM_BSS_ATTR uint32_t base[CELLS + 1][WIDE_MOST]; static EXT_RAM_BSS_ATTR const uint16_t *col[CELLS][WIDE_MOST]; const float E = t->each, L = fmaxf(1, smear * n_all / 360 * E); float pos = fmodf((SPIN_AT - ang) * n_all / 360, n_all); if (pos < 0) pos += n_all;
    const int x0 = (int)lrintf(cx - wide / 2.0f), y1 = LV_MAX(c->y1, (int)ceilf(cy - high / 2 - .5f)), y2 = LV_MIN(c->y2, (int)floorf(cy + high / 2 - .5f)); if (y1 > y2) return; const float t0 = (pos + .5f) * E - L / 2; const int j0 = (int)floorf((t0 - high / 2 - 1) / E);
    for (int j = 0; j < CELLS; j++) {
        const int n = ((j0 + j) % n_all + n_all) % n_all + 1, a = n / 10, b = n % 10; const int w = (a ? t->w[a] : 0) + t->w[b]; int x = (wide - w) / 2; for (int k = 0; k < wide; k++) col[j][k] = NULL;
        if (a) for (int k = 0; k < t->w[a]; k++, x++) if (x >= 0 && x < wide) col[j][x] = t->sum[a] + k * (t->high + 1); for (int k = 0; k < t->w[b]; k++, x++) if (x >= 0 && x < wide) col[j][x] = t->sum[b] + k * (t->high + 1);
        for (int k = 0; k < wide; k++) { if (!j) base[0][k] = 0; base[j + 1][k] = base[j][k] + (col[j][k] ? col[j][k][t->high] : 0); }
    }
    const uint32_t part = (uint32_t)(131072 / L);
    for (int y = y1; y <= y2; y++) {
        const float a = t0 + (y + .5f - cy) - .5f - j0 * E, b = a + L; const int ja = LV_CLAMP(0, (int)(a / E), CELLS - 1), jb = LV_CLAMP(0, (int)(b / E), CELLS - 1), ra = LV_CLAMP(0, (int)(a - ja * E), t->high), rb = LV_CLAMP(0, (int)(b - jb * E), t->high);
        uint32_t o = 256; if (fade > 0) { const float e = LV_CLAMP(0.0f, (high / 2 - fabsf(y + .5f - cy)) / fade, 1.0f); o = (uint32_t)(256 * e * e * (3 - 2 * e)); } uint16_t *const p = px + (y - c->y1) * stride - c->x1;
        for (int x = LV_MAX(c->x1, x0); x <= LV_MIN(c->x2, x0 + wide - 1); x++) { const int k = x - x0; const uint32_t v = ((base[jb][k] + (col[jb][k] ? col[jb][k][rb] : 0) - base[ja][k] - (col[ja][k] ? col[ja][k][ra] : 0)) * part >> 16) * o >> 8; if (v) p[x] = lv_color_16_16_mix(ink, p[x], (uint8_t)LV_MIN(255, v)); }
    }
}
/* The window: a round-cornered frame on the page's own color over the ring at the right, with the numbers that run down through it */
static void FAST_CODE window_draw(uint16_t *px, int stride, const lv_area_t *c, float ang, float smear, uint16_t ink, uint16_t page) {
    const float cx = G + STY_SPIN_LOOK_LANE, W = STY_SPIN_LOOK_WINDOW_W / 2, H = STY_SPIN_LOOK_WINDOW_HIGH / 2, R = STY_SPIN_LOOK_WINDOW_ROUND, line = STY_SPIN_LOOK_WINDOW_LINE / 2; const int y1 = LV_MAX(c->y1, (int)(G - H - line - 1)), y2 = LV_MIN(c->y2, (int)(G + H + line + 1)), x1 = LV_MAX(c->x1, (int)(cx - W - line - 1)), x2 = LV_MIN(c->x2, (int)(cx + W + line + 1)); if (x1 > x2) return;
    for (int go = 0; go < 2; go++) {
        for (int y = y1; y <= y2; y++) for (int x = x1; x <= x2; x++) {
            const float a = fabsf(x + .5f - cx) - W + R, b = fabsf(y + .5f - G) - H + R, d = sqrtf(fmaxf(a, 0) * fmaxf(a, 0) + fmaxf(b, 0) * fmaxf(b, 0)) + fminf(fmaxf(a, b), 0) - R, in = LV_CLAMP(0.0f, go ? line - fabsf(d) + .5f : .5f - d, 1.0f); if (in > 0) { uint16_t *const p = px + (y - c->y1) * stride + x - c->x1; *p = lv_color_16_16_mix(go ? ink : page, *p, (uint8_t)(255 * in)); }
        }
        if (!go) tape_draw(&small, px, stride, c, cx, G, (int)STY_SPIN_LOOK_WINDOW_W - 2, STY_SPIN_LOOK_WINDOW_HIGH, 0, ang, smear, ink);
    }
}
bool spin_ring_open(int n) {
    spin_ring_shut(); bool all = (where = heap_caps_malloc(G * G * 2, OUTSIDE_MEM)) != NULL; for (int q = 0; q < ROWS && all; q++) all = (sums[q] = heap_caps_malloc(TURN * 2, OUTSIDE_MEM)) != NULL; if (!all) { spin_ring_shut(); return false; }
    digits(); n_all = n; const float each = 6.2831853f * STY_SPIN_LOOK_LANE / n; if (!tape_open(&small, each, false) || !tape_open(&big, each * STY_SPIN_SAY_NUMBER_PX / (STY_SPIN_LOOK_PX * STY_SPIN_LOOK_SIZE), true)) { spin_ring_shut(); return false; }
    for (int q = 0; q < ROWS; q++) {
        const float r = IN + q + .5f; uint32_t sum = 0;
        for (int a = 0; a < TURN; a++) {
            const float at = (a + .5f) * n / TURN; const int i = (int)floorf(at + .5f); float v = STY_SPIN_LOOK_SHADE0 + (STY_SPIN_LOOK_SHADE1 - STY_SPIN_LOOK_SHADE0) * powf(.5f + .5f * cosf(a * 6.2831853f / TURN), 2);   /* one light side: it shows how the wheel goes round even where nothing on it can be seen */
            const float x = (at - i) * 6.2831853f / n * r; char t[4]; snprintf(t, sizeof t, "%d", (i + n) % n + 1); int w = 0; for (char *p = t; *p; p++) w += dig_w[*p - '0'];
            float ink = 0, X = (r - STY_SPIN_LOOK_LANE) / STY_SPIN_LOOK_SIZE + w / 2.0f - .5f; const float Y = dig_h / 2.0f + x / STY_SPIN_LOOK_SIZE - .5f; for (char *p = t; *p; p++) { ink = fmaxf(ink, dot(*p - '0', X, Y)); X -= dig_w[*p - '0']; }   /* each on its side, upright at the right */
            const float px = (at - floorf(at) - .5f) * 6.2831853f / n * r, py = r - STY_SPIN_LOOK_PEG_AT, peg = fmaxf(0, fminf(1, STY_SPIN_LOOK_PEG_R + .5f - sqrtf(px * px + py * py))), rim = fmaxf(fmaxf(0, 1 - fabsf(r - IN - 1)), fmaxf(0, 1 - fabsf(OUT - 1 - r))) * STY_SPIN_LOOK_RIM;
            v = fmaxf(v + (1 - v) * ink * STY_SPIN_LOOK_NUMBER_INK, fmaxf(peg * STY_SPIN_LOOK_PEG_INK, rim)); sum += (uint32_t)(255 * fminf(1, v) + .5f); sums[q][a] = (uint16_t)sum;
        }
    }
    for (int y = 0; y < G; y++) for (int x = 0; x < G; x++) { const float X = x + .5f, Y = y + .5f, r = sqrtf(X * X + Y * Y); const int q = LV_MIN((int)(r - IN), ROWS - 1); where[y * G + x] = r < IN || r >= OUT ? 0xFFFF : (uint16_t)(q << 10 | LV_MIN(TURN / 4 - 1, (int)(atan2f(X, Y) / 6.2831853f * TURN))); }
    there = true;
    return true;
}
void spin_ring_shut(void) { for (int q = 0; q < ROWS; q++) { heap_caps_free(sums[q]); sums[q] = NULL; } heap_caps_free(where); where = NULL; tape_shut(&small); tape_shut(&big); there = false; }
bool spin_ring_there(void) { return there; }
void FAST_CODE spin_ring_draw(uint16_t *px, int stride, const lv_area_t *c, float ang, float smear, float bend, lv_color_t ink, lv_color_t page) {
    if (!there) return; uint16_t *const all = px; static EXT_RAM_BSS_ATTR uint16_t tone[4][256]; static uint32_t had; const uint32_t key = (uint32_t)lv_color_to_u16(ink) << 16 | lv_color_to_u16(page);
    if (had != key) { had = key; static const float by[4] = { -.375f, .125f, .375f, -.125f }; const float a[3] = { page.red, page.green, page.blue }, b[3] = { ink.red, ink.green, ink.blue }; for (int d = 0; d < 4; d++) for (int i = 0; i < 256; i++) { int o[3]; for (int k = 0; k < 3; k++) { const int most = k == 1 ? 63 : 31; o[k] = LV_CLAMP(0, (int)((a[k] + (b[k] - a[k]) * i / 255) * most / 255 + .5f + by[d]), most); } tone[d][i] = (uint16_t)(o[0] << 11 | o[1] << 5 | o[2]); } }
    const int wide = LV_CLAMP(1, (int)(smear * TURN / 360 + .5f), 250), from = (int)lrintf(-ang * TURN / 360 - wide / 2.0f) & (TURN - 1); const uint32_t part = 65536 / (uint32_t)wide + 1;
    const float over = bend / STY_SPIN_LOOK_TIP, longer = 1 + over * over * 2 / 3;
    for (int y = c->y1; y <= c->y2; y++, px += stride) {
        const uint16_t *const w = where + (y < G ? G - 1 - y : y - G) * G;
        for (int x = c->x1; x <= c->x2; x++) {
            uint32_t k = w[x < G ? G - 1 - x : x - G]; if (k == 0xFFFF) continue; k ^= x < G ? y < G ? TURN - 1 : TURN / 2 : y < G ? 0 : TURN / 2 - 1; const uint16_t *const row = sums[k >> 10];   /* the other quarters are that one, mirrored */ const int a = ((int)(k & (TURN - 1)) + from) & (TURN - 1), b = a + wide - 1; const uint16_t before = a ? row[a - 1] : 0;
            uint16_t s = b < TURN ? (uint16_t)(row[b] - before) : (uint16_t)(row[TURN - 1] - before + row[b - TURN]); uint32_t v = s * part >> 16; px[x - c->x1] = tone[(y & 1) << 1 | (x & 1)][v > 255 ? 255 : v];
        }
        if (fabsf(y + .5f - G) > 24) continue;              /* the pointer: inside the ring, held at its inner end, it bends the more the nearer to its tip */
        for (int x = LV_MAX(c->x1, G + (int)STY_SPIN_LOOK_TIP_AT); x <= LV_MIN(c->x2, G + (int)(STY_SPIN_LOOK_TIP_AT + STY_SPIN_LOOK_TIP)); x++) {
            const float v = (x + .5f - G - STY_SPIN_LOOK_TIP_AT) * longer; if (v < 0 || v > STY_SPIN_LOOK_TIP) continue; const float side = bend * v * v / (STY_SPIN_LOOK_TIP * STY_SPIN_LOOK_TIP), round = v < 3 ? 3 - sqrtf(9 - (3 - v) * (3 - v)) : 0, half = STY_SPIN_LOOK_TIP_W * (1 - v / STY_SPIN_LOOK_TIP) - round;
            const float in = LV_CLAMP(0.0f, (half - fabsf(y + .5f - G - side)) * .95f + .5f, 1.0f); if (in > 0) px[x - c->x1] = lv_color_16_16_mix(lv_color_to_u16(ink), px[x - c->x1], (uint8_t)(255 * in));
        }
    }
    window_draw(all, stride, c, ang, smear, lv_color_to_u16(ink), lv_color_to_u16(page)); tape_draw(&big, all, stride, c, G, G + STY_SPIN_SAY_NUMBER_Y, (int)STY_SPIN_ROLL_W, STY_SPIN_ROLL_HIGH, STY_SPIN_ROLL_FADE, ang, smear, lv_color_to_u16(ink));
}
