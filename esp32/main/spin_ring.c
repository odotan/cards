/* spin_ring.c: see spin_ring.h */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "spin_ring.h"
#include "boards.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "styles_defaults.h"
LV_FONT_DECLARE(percent_48);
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
/* The strip that rolls through the number's place: a few numbers under each other, each column's ink added up from the top, so that any smear is one subtraction */
#define ROLL_W 72
#define ROLL_H 52
static const uint8_t roll_n[] = { 38, 52, 17, 64, 29, 40, 13 }; enum { ROLLS = sizeof roll_n, ROLL_ALL = ROLLS * ROLL_H }; static uint16_t *roll;
static bool rolls(void) {
    if (!roll && !(roll = heap_caps_malloc(ROLL_W * ROLL_ALL * 2, OUTSIDE_MEM))) return false; uint16_t *const b = heap_caps_malloc(ROLL_W * ROLL_H * 2, OUTSIDE_MEM); if (!b) return false; static uint16_t sum[ROLL_W]; memset(sum, 0, sizeof sum);
    for (int i = 0; i < ROLLS; i++) {
        char t[4]; snprintf(t, sizeof t, "%d", roll_n[i]); memset(b, 0, ROLL_W * ROLL_H * 2); static lv_draw_buf_t db; lv_draw_buf_init(&db, ROLL_W, ROLL_H, LV_COLOR_FORMAT_RGB565, ROLL_W * 2, b, ROLL_W * ROLL_H * 2); lv_obj_t *cv = lv_canvas_create(lv_layer_top()); lv_obj_add_flag(cv, LV_OBJ_FLAG_HIDDEN); lv_canvas_set_draw_buf(cv, &db);
        lv_layer_t la; lv_canvas_init_layer(cv, &la); lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = lv_color_white(); d.font = STY_SPIN_SAY_NUMBER_FONT; d.text = t; d.align = LV_TEXT_ALIGN_CENTER; const int h = lv_font_get_line_height(d.font); const lv_area_t a = { 0, (ROLL_H - h) / 2, ROLL_W - 1, (ROLL_H - h) / 2 + h - 1 }; lv_draw_label(&la, &d, &a); lv_canvas_finish_layer(cv, &la); lv_obj_delete(cv);
        for (int y = 0; y < ROLL_H; y++) for (int x = 0; x < ROLL_W; x++) roll[(i * ROLL_H + y) * ROLL_W + x] = sum[x] += (uint16_t)((b[y * ROLL_W + x] >> 5 & 63) * 255 / 63);
    }
    heap_caps_free(b); return true;
}
void FAST_CODE spin_roll_draw(uint16_t *px, int stride, const lv_area_t *c, int y, float at, float smear, float opa, lv_color_t ink) {
    if (!there) return; const int high = (int)STY_SPIN_ROLL_HIGH, top = y - high / 2, wide = LV_CLAMP(1, (int)(smear + .5f), 200), x0 = G - ROLL_W / 2; const uint32_t part = 65536 / (uint32_t)wide; const uint16_t in = lv_color_to_u16(ink);
    at = fmodf(at, ROLLS); if (at < 0) at += ROLLS; const int from = (int)(at * ROLL_H) + ROLL_H / 2 - high / 2 - wide / 2 + 2 * ROLL_ALL;
    for (int Y = LV_MAX(c->y1, top); Y <= LV_MIN(c->y2, top + high - 1); Y++) {
        const float edge = LV_MIN(1.0f, LV_MIN(Y - top + .5f, top + high - Y - .5f) / STY_SPIN_ROLL_FADE); const uint32_t o = (uint32_t)(256 * opa * edge * edge * (3 - 2 * edge)); uint16_t *const p = px + (Y - c->y1) * stride - c->x1;
        const int a = (from + Y - top) % ROLL_ALL, b = (a + wide - 1) % ROLL_ALL; const uint16_t *const A = a ? roll + (a - 1) * ROLL_W : NULL, *const B = roll + b * ROLL_W, *const E = b < a ? roll + (ROLL_ALL - 1) * ROLL_W : NULL;
        for (int x = LV_MAX(c->x1, x0); x <= LV_MIN(c->x2, x0 + ROLL_W - 1); x++) { const int k = x - x0; uint16_t s = B[k] - (A ? A[k] : 0); if (E) s += E[k]; const uint32_t v = ((uint32_t)s * part >> 16) * o >> 8; if (v) p[x] = lv_color_16_16_mix(in, p[x], (uint8_t)LV_MIN(255, v)); }
    }
}
bool spin_ring_open(int n) {
    spin_ring_shut(); bool all = (where = heap_caps_malloc(G * G * 2, OUTSIDE_MEM)) != NULL; for (int q = 0; q < ROWS && all; q++) all = (sums[q] = heap_caps_malloc(TURN * 2, OUTSIDE_MEM)) != NULL; if (!all || !rolls()) { spin_ring_shut(); return false; }
    digits();
    for (int q = 0; q < ROWS; q++) {
        const float r = IN + q + .5f; uint32_t sum = 0;
        for (int a = 0; a < TURN; a++) {
            const float at = (a + .5f) * n / TURN; const int i = (int)floorf(at + .5f); float v = STY_SPIN_LOOK_SHADE0 + (STY_SPIN_LOOK_SHADE1 - STY_SPIN_LOOK_SHADE0) * powf(.5f + .5f * cosf(a * 6.2831853f / TURN), 2);   /* one light side: it shows how the wheel goes round even where nothing on it can be seen */
            const float x = (at - i) * 6.2831853f / n * r; char t[4]; snprintf(t, sizeof t, "%d", (i + n) % n + 1); int w = 0; for (char *p = t; *p; p++) w += dig_w[*p - '0'];
            float ink = 0, X = (STY_SPIN_LOOK_LANE - r) / STY_SPIN_LOOK_SIZE + w / 2.0f; const float Y = dig_h / 2.0f - x / STY_SPIN_LOOK_SIZE; for (char *p = t; *p; p++) { ink = fmaxf(ink, dot(*p - '0', X, Y)); X -= dig_w[*p - '0']; }   /* each on its side, read from the rim inward */
            const float px = (at - floorf(at) - .5f) * 6.2831853f / n * r, py = r - STY_SPIN_LOOK_PEG_AT, peg = fmaxf(0, fminf(1, STY_SPIN_LOOK_PEG_R + .5f - sqrtf(px * px + py * py))), rim = fmaxf(fmaxf(0, 1 - fabsf(r - IN - 1)), fmaxf(0, 1 - fabsf(OUT - 1 - r))) * STY_SPIN_LOOK_RIM;
            v = fmaxf(v + (1 - v) * ink, fmaxf(peg * STY_SPIN_LOOK_PEG_INK, rim)); sum += (uint32_t)(255 * fminf(1, v) + .5f); sums[q][a] = (uint16_t)sum;
        }
    }
    for (int y = 0; y < G; y++) for (int x = 0; x < G; x++) { const float X = x + .5f, Y = y + .5f, r = sqrtf(X * X + Y * Y); const int q = LV_MIN((int)(r - IN), ROWS - 1); where[y * G + x] = r < IN || r >= OUT ? 0xFFFF : (uint16_t)(q << 10 | LV_MIN(TURN / 4 - 1, (int)(atan2f(X, Y) / 6.2831853f * TURN))); }
    there = true;
    return true;
}
void spin_ring_shut(void) { for (int q = 0; q < ROWS; q++) { heap_caps_free(sums[q]); sums[q] = NULL; } heap_caps_free(where); heap_caps_free(roll); where = roll = NULL; there = false; }
bool spin_ring_there(void) { return there; }
void FAST_CODE spin_ring_draw(uint16_t *px, int stride, const lv_area_t *c, float ang, float smear, float bend, lv_color_t ink, lv_color_t page) {
    if (!there) return; static uint16_t tone[4][256]; static uint32_t had; const uint32_t key = (uint32_t)lv_color_to_u16(ink) << 16 | lv_color_to_u16(page);
    if (had != key) { had = key; static const float by[4] = { -.375f, .125f, .375f, -.125f }; const float a[3] = { page.red, page.green, page.blue }, b[3] = { ink.red, ink.green, ink.blue }; for (int d = 0; d < 4; d++) for (int i = 0; i < 256; i++) { int o[3]; for (int k = 0; k < 3; k++) { const int most = k == 1 ? 63 : 31; o[k] = LV_CLAMP(0, (int)((a[k] + (b[k] - a[k]) * i / 255) * most / 255 + .5f + by[d]), most); } tone[d][i] = (uint16_t)(o[0] << 11 | o[1] << 5 | o[2]); } }
    const int wide = LV_CLAMP(1, (int)(smear * TURN / 360 + .5f), 250), from = (int)lrintf(-ang * TURN / 360 - wide / 2.0f) & (TURN - 1); const uint32_t part = 65536 / (uint32_t)wide + 1;
    const float over = bend / STY_SPIN_LOOK_TIP, longer = 1 + over * over * 2 / 3;
    for (int y = c->y1; y <= c->y2; y++, px += stride) {
        const uint16_t *const w = where + (y < G ? G - 1 - y : y - G) * G;
        for (int x = c->x1; x <= c->x2; x++) {
            uint32_t k = w[x < G ? G - 1 - x : x - G]; if (k == 0xFFFF) continue; k ^= x < G ? y < G ? TURN - 1 : TURN / 2 : y < G ? 0 : TURN / 2 - 1; const uint16_t *const row = sums[k >> 10];   /* the other quarters are that one, mirrored */ const int a = ((int)(k & (TURN - 1)) + from) & (TURN - 1), b = a + wide - 1; const uint16_t before = a ? row[a - 1] : 0;
            uint16_t s = b < TURN ? (uint16_t)(row[b] - before) : (uint16_t)(row[TURN - 1] - before + row[b - TURN]); uint32_t v = s * part >> 16; px[x - c->x1] = tone[(y & 1) << 1 | (x & 1)][v > 255 ? 255 : v];
        }
        const float v = (y + .5f - (G - STY_SPIN_LOOK_TIP_AT)) * longer; if (v < 0 || v > STY_SPIN_LOOK_TIP + 2) continue; const float side = bend * v * v / (STY_SPIN_LOOK_TIP * STY_SPIN_LOOK_TIP), round = v < 3 ? 3 - sqrtf(9 - (3 - v) * (3 - v)) : 0, half = STY_SPIN_LOOK_TIP_W * (1 - v / STY_SPIN_LOOK_TIP) - round;   /* the pointer: held at its upper end, it bends the more the nearer to its tip */
        for (int x = LV_MAX(c->x1, G - 24); x <= LV_MIN(c->x2, G + 24); x++) {
            const float in = LV_CLAMP(0.0f, (half - fabsf(x + .5f - G - side)) * .95f + .5f, 1.0f); if (in > 0) px[x - c->x1] = lv_color_16_16_mix(lv_color_to_u16(ink), px[x - c->x1], (uint8_t)(255 * in));
        }
    }
}
