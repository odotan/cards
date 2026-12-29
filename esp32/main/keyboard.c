/* keyboard.c: see keyboard.h. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "keyboard.h"
#include "src/misc/lv_area_private.h"
#include "boards.h"
#include "menu_defaults.h"
#include "words_data.h"
#include "letters_data.h"
#include "signs.h"
#include "styles_defaults.h"
#define LETTERS 26
#define LCD_R 180
#define SCALE (LCD_R / 180.0f)
#define PX(v) ((v) * SCALE)
#define ROWS 240                                             /* the most rows a text can have */
enum { K_SPACE = LETTERS, K_SHIFT, K_ERASE, K_MORE, K_LOOK, K_OK, K_CHIP, KEYS = K_CHIP + 3, NONE = -1 };
enum { L_LETTERS, L_NUMBERS, L_SIGNS };
enum { T_NOTHING, T_KEY, T_LETTERS, T_SPACE, T_TEXT };       /* what the finger that is down does */
typedef struct { float x, y, w, h, r; } key;                 /* from the middle of the glass, in px of 360; w, h: its face. w 0: it isn't there */
typedef struct {
    keyboard k; key keys[KEYS]; float cell[LETTERS][2], from_x[LETTERS][2], area[LETTERS][2], turn; int len, at, held; uint8_t layer, up, does; bool hidden, blink;   /* cell: the middle and the width of each letter's place, from_x: where it was, turn: how far it is on its way; area: from where to where a press counts for it; at: the next letter goes in front of that one; up: 1 for the next letter, 2 until it is tapped again */
    uint16_t row[ROWS + 1]; int rows, top; bool big;         /* where each row begins; top: the first one in sight; big: one line of the larger letters */
    uint16_t next[LETTERS]; const char *words[3]; int fit; char says[40];   /* with fits: how many words go on with each letter, the words on the chips, how many fit */
    float from; int at0; bool moved; uint32_t up_t; lv_timer_t *again, *caret;
} own;
static const char *const LAYERS[] = STY_TYPING_LAYERS, *const MARKS[] = STY_TYPING_MARKS; static const float ROW_Y[3] = STY_TYPING_ROWS_Y;

/* ---------- where everything is ---------- */
static const uint8_t ROW_N[3] = STY_TYPING_ROWS; static const float ROW_W[3] = STY_TYPING_W;
static void lay(own *w) {
    static const float space[3] = STY_TYPING_SPACE, ok[3] = STY_TYPING_OK; const float fh = STY_TYPING_H - STY_TYPING_GAP_Y, y3 = STY_TYPING_ROW_Y + 2 * STY_TYPING_H;
    for (int j = 0, n = 0; j < 3; j++) for (int i = 0; i < ROW_N[j]; i++, n++) { w->keys[n] = (key){ .y = STY_TYPING_ROW_Y + j * STY_TYPING_H, .h = fh, .r = STY_TYPING_RADIUS }; w->cell[n][0] = (i - (ROW_N[j] - 1) / 2.0f) * ROW_W[j]; w->cell[n][1] = ROW_W[j]; }
    w->keys[K_ERASE] = (key){ STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, fh, STY_TYPING_RADIUS }; w->keys[K_OK] = (key){ ok[0], ok[1], 2 * ok[2], 2 * ok[2], ok[2] }; if (w->k.fits) return;
    w->keys[K_SPACE] = (key){ 0, STY_TYPING_FOOT_Y, space[0], space[1], space[2] }; w->keys[K_MORE] = (key){ STY_TYPING_MORE_X, STY_TYPING_FOOT_Y, STY_TYPING_MORE_W, space[1], STY_TYPING_RADIUS };
    w->keys[K_SHIFT] = (key){ -STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, fh, STY_TYPING_RADIUS }; if (w->k.hides) w->keys[K_LOOK] = (key){ STY_TYPING_LOOK_X, STY_TYPING_FOOT_Y, STY_TYPING_MORE_W, space[1], STY_TYPING_RADIUS };
}
static bool leads(const own *w, int i) { return (i >= LETTERS || !w->k.fits || w->next[LAYERS[L_LETTERS][i] - 'a']); }   /* false: a letter that no word has there */
/* How likely the key is next: 9 always, and one less for each half as likely */
static float chance(const own *w, int i, int all) {
    if (w->layer != L_LETTERS || !(w->k.fits || w->k.plain)) return 0; const int c = LAYERS[L_LETTERS][i] - 'a'; if (w->k.fits) return LV_MAX(0.0f, 9 + log2f(LV_MAX(1, w->next[c]) / (float)LV_MAX(1, all)));
    const int p = w->at ? tolower((unsigned char)w->k.text[w->at - 1]) : ' '; return LETTERS_AFTER[p >= 'a' && p <= 'z' ? p - 'a' + 1 : 0][c] - '0';
}
/* Every letter's place in its row, and from where to where a press counts for it. What stands still keeps its middle, so that a press there always gives what is drawn there */
static void aim(own *w) {
    int all = 0; for (int i = 0; i < LETTERS; i++) all += w->next[i]; const bool moves = w->k.moves && w->layer == L_LETTERS && (w->k.fits || w->k.plain);
    for (int j = 0, n = 0; j < 3; n += ROW_N[j++]) {
        const int N = ROW_N[j]; const float W = ROW_W[j], end = N * W / 2; float p[10], wide[10], mean = 0, on = 0, off = 0; int lit = 0; for (int i = 0; i < N; i++) if (leads(w, n + i)) { mean += p[i] = chance(w, n + i, all); lit++; } mean /= LV_MAX(1, lit);
        for (int i = 0; i < N; i++) { const bool l = leads(w, n + i); wide[i] = !moves || !lit ? W : l ? W * LV_CLAMP(STY_TYPING_AIM_LEAST, 1 + STY_TYPING_AIM_PER * (p[i] - mean), STY_TYPING_AIM_MOST) : W * STY_TYPING_AIM_THIN; *(l ? &on : &off) += wide[i]; }
        if (moves && lit) { const float grow = LV_MIN((2 * end - off) / on, STY_TYPING_AIM_MOST), rest = (2 * end - on * grow) / LV_MAX(off, 1); for (int i = 0; i < N; i++) wide[i] *= leads(w, n + i) ? grow : rest; }
        float x = -end; for (int i = 0; i < N; i++) { w->cell[n + i][0] = x + wide[i] / 2; w->cell[n + i][1] = wide[i]; x += wide[i]; }
        for (int i = 0, last = NONE; i <= N; i++) {
            if (i < N && !leads(w, n + i)) { w->area[n + i][0] = w->area[n + i][1] = 1e3f; continue; }
            const float left = last < 0 ? -end : w->cell[n + last][0] + wide[last] / 2, right = i == N ? end : w->cell[n + i][0] - wide[i] / 2; float to = last < 0 ? LV_MAX(left, right - STY_TYPING_NEAR) : i == N ? LV_MIN(right, left + STY_TYPING_NEAR) : (left + right) / 2;
            if (last >= 0 && i < N && !moves) { const float most = W / 2 - STY_TYPING_AIM_SURE + (right - left) / 2; to += LV_CLAMP(-most, STY_TYPING_AIM_LEAN * (p[last] - p[i]), most); }
            if (last >= 0) w->area[n + last][1] = to; if (i < N) w->area[n + i][0] = to; last = i;
        }
    }
}
static void place(own *w) {                                  /* the faces, where they are on their way */
    for (int j = 0, n = 0; j < 3; j++) for (int i = 0; i < ROW_N[j]; i++, n++) { const float t = w->turn, at = w->cell[n][0] * t + w->from_x[n][0] * (1 - t), wide = w->cell[n][1] * t + w->from_x[n][1] * (1 - t); w->keys[n].x = at; w->keys[n].w = LV_MAX(2.0f, wide - STY_TYPING_GAP_X); }
}
static int nearest(const own *w, float x, float y, int from, int to) {
    int got = NONE; float least = STY_TYPING_NEAR; const int row = fabsf(y - STY_TYPING_ROW_Y - STY_TYPING_H) <= 1.5f * STY_TYPING_H ? (int)((y - STY_TYPING_ROW_Y) / STY_TYPING_H + .5f) : NONE;   /* row: the one of letters that it is in */
    for (int i = from; i < to; i++) {
        const key *q = &w->keys[i]; const bool letter = i < LETTERS; if (letter ? w->area[i][0] > 999 || (row != NONE && lrintf((q->y - STY_TYPING_ROW_Y) / STY_TYPING_H) != row) : q->w <= 0) continue;
        const float d = hypotf(letter ? LV_MAX(0.0f, LV_MAX(w->area[i][0] - x, x - w->area[i][1])) : LV_MAX(0.0f, fabsf(x - q->x) - q->w / 2), LV_MAX(0.0f, fabsf(y - q->y) - (letter ? STY_TYPING_H : q->h) / 2)); if (d < least) { least = d; got = i; }
    }
    return got;
}
static void pop_at(const own *w, int i, float *x, float *y) {   /* where the letter under the finger stands big */
    const key *q = &w->keys[i]; *y = LV_MAX(q->y - STY_TYPING_POP_UP, STY_TYPING_POP_H / 2 - STY_TYPING_POP_TOP); const float far = fabsf(*y) + STY_TYPING_POP_H / 2, most = sqrtf(LV_MAX(0.0f, STY_TYPING_POP_RIM * STY_TYPING_POP_RIM - far * far)) - STY_TYPING_POP_W / 2;
    *x = LV_CLAMP(-most, q->x - (q->x < 0 ? -1 : 1) * STY_TYPING_POP_SIDE * LV_MAX(0.0f, 1 - (q->y - *y) / STY_TYPING_POP_UP), most);
}
static char sign_of(const own *w, int i) { const char c = LAYERS[w->layer][i]; return w->up && w->layer == L_LETTERS ? (char)toupper((unsigned char)c) : c; }

/* ---------- the text, in rows ---------- */
#define DOT 0x2022                                           /* what stands for a letter that is hidden */
static const lv_font_t *font(const own *w) { return w->big ? STY_TYPING_TEXT_FONT : STY_TYPING_ROWS_FONT; }
static float wide(const own *w, const lv_font_t *f, int from, int to) { int n = 0; for (int i = from; i < to; i++) n += lv_font_get_glyph_width(f, w->hidden ? DOT : (uint8_t)w->k.text[i], w->hidden || i + 1 >= to ? 0 : (uint8_t)w->k.text[i + 1]); return n / SCALE; }
static void wrap(own *w) {
    const char *t = w->k.text; w->len = (int)strlen(t); w->at = LV_CLAMP(0, w->at, w->len); w->rows = 1; w->row[0] = 0; w->big = w->k.fits || (!strchr(t, '\n') && wide(w, STY_TYPING_TEXT_FONT, 0, w->len) <= STY_TYPING_TEXT_W);
    if (!w->big) for (int from = 0, i = 0, gap = 0; i < w->len && w->rows < ROWS; i++) {   /* gap: behind the last space of this row */
        if (t[i] == ' ' || t[i] == '\n') { gap = i + 1; if (t[i] == ' ') continue; } else if (wide(w, STY_TYPING_ROWS_FONT, from, i + 1) <= STY_TYPING_ROWS_W) continue;
        from = w->row[w->rows++] = gap > from ? gap : i; if (t[i] == '\n') continue; i = from - 1; gap = from;
    }
    w->row[w->rows] = w->len; int r = w->rows - 1; while (r && w->row[r] > w->at) r--; w->top = LV_CLAMP(LV_MAX(0, r - 2), w->top, LV_MIN(r, LV_MAX(0, w->rows - 3)));
}
static float row_y(const own *w, int r) { return w->rows < 3 ? ROW_Y[1 + r] : ROW_Y[r - w->top]; }   /* a row that is in sight */
static float row_x(const own *w, int r) { int to = w->row[r + 1]; if (r + 1 < w->rows) while (to > w->row[r] && (w->k.text[to - 1] == ' ' || w->k.text[to - 1] == '\n')) to--; return -wide(w, font(w), w->row[r], to) / 2; }
static int letter_at(const own *w, float x, float y) {
    int r = w->top; for (int i = w->top; i < LV_MIN(w->rows, w->top + 3); i++) if (fabsf(y - row_y(w, i)) < fabsf(y - row_y(w, r))) r = i;
    const float x0 = row_x(w, r); const int last = r + 1 < w->rows ? w->row[r + 1] - 1 : w->len; int i = w->row[r]; while (i < last && x > x0 + wide(w, font(w), w->row[r], i) + wide(w, font(w), i, i + 1) / 2) i++; return i;
}
static void look_up(own *w) {                                /* which words still fit, and the chips for them */
    if (!w->k.fits) return; for (int i = 0; i < 3; i++) w->keys[K_CHIP + i].w = 0; memset(w->next, 0, sizeof w->next); w->fit = w->k.fits(w->k.text, w->next, w->words); const char *t[3]; memcpy(t, w->words, sizeof t); int n = w->fit;
    if (!w->len) snprintf(w->says, sizeof w->says, "%s", W_TYPING_ALL_WORDS); else snprintf(w->says, sizeof w->says, W_TYPING_N_WORDS_FIT, n); if (!w->len || n > 3) { t[0] = w->says; n = 1; }
    float all = (n - 1) * STY_TYPING_CHIP_GAP, x; float each[3] = { 0 }; for (int i = 0; i < n; i++) all += each[i] = lv_text_get_width(t[i], strlen(t[i]), STY_TYPING_CHIP_FONT, 0) / SCALE + 2 * STY_TYPING_CHIP_PAD; const float less = LV_MAX(0.0f, all - STY_TYPING_CHIP_W) / LV_MAX(n, 1); x = -LV_MIN(all, STY_TYPING_CHIP_W) / 2;
    for (int i = 0; i < n; i++) { each[i] -= less; w->keys[K_CHIP + i] = (key){ x + each[i] / 2, STY_TYPING_FOOT_Y, each[i], STY_TYPING_CHIP_H, STY_TYPING_CHIP_H / 2 }; x += each[i] + STY_TYPING_CHIP_GAP; }
}
static bool ready(const own *w) { return w->k.fits ? w->len && w->fit && (w->fit == 1 || !strcmp(w->words[0], w->k.text)) : w->len >= w->k.least; }

/* ---------- drawing ---------- */
static lv_area_t box_at(float x, float y, float w, float h) { return (lv_area_t){ (int)lrintf(LCD_R + PX(x - w / 2)), (int)lrintf(LCD_R + PX(y - h / 2)), (int)lrintf(LCD_R + PX(x + w / 2)) - 1, (int)lrintf(LCD_R + PX(y + h / 2)) - 1 }; }
static bool seen(const lv_layer_t *l, const lv_area_t *a) { const lv_area_t *c = &l->_clip_area; return a->x1 <= c->x2 && a->x2 >= c->x1 && a->y1 <= c->y2 && a->y2 >= c->y1; }
static void box(lv_layer_t *l, float x, float y, float w, float h, float r, lv_color_t c, lv_opa_t opa) {
    const lv_area_t a = box_at(x, y, w, h); if (!seen(l, &a)) return; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = (int)lrintf(PX(r)); d.bg_color = c; d.bg_opa = opa; lv_draw_rect(l, &d, &a);
}
static void write(lv_layer_t *l, const char *t, const lv_font_t *f, float x, float y, float room, lv_text_align_t to, lv_color_t c, lv_opa_t opa) {   /* x: its middle, or its left end */
    const int h = lv_font_get_line_height(f), Y = (int)lrintf(LCD_R + PX(y) - h / 2.0f), X = (int)lrintf(LCD_R + PX(x)), half = (int)(PX(room) / 2); const lv_area_t a = { to == LV_TEXT_ALIGN_LEFT ? X : X - half, Y, to == LV_TEXT_ALIGN_LEFT ? X + 2 * half : X + half, Y + h - 1 };
    if (!seen(l, &a)) return; lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = c; d.opa = opa; d.align = to; d.text = t; d.text_local = 1; d.flag = LV_TEXT_FLAG_EXPAND; lv_draw_label(l, &d, &a);
}
static void sign(lv_layer_t *l, sign_icon i, float x, float y, float px, lv_color_t c, lv_opa_t opa) { const lv_area_t a = box_at(x, y, px + 4, px + 4); if (seen(l, &a)) sign_draw(l, i, LCD_R + PX(x), LCD_R + PX(y), PX(px) / 24, c, opa); }
static void part(lv_layer_t *l, const own *w, int from, int to, float x, float y) {   /* the letters from one to another */
    char b[4 * 48]; int n = 0; for (int i = from; i < to && n < (int)sizeof b - 4; i++) { if (w->k.text[i] == '\n') continue; if (w->hidden) { memcpy(b + n, "\xE2\x80\xA2", 3); n += 3; } else b[n++] = w->k.text[i]; } b[n] = 0; write(l, b, font(w), x, y, 2 * LCD_R, LV_TEXT_ALIGN_LEFT, w->k.ink, LV_OPA_COVER);
}
static void text(lv_layer_t *l, const own *w) {
    static const float caret[3] = STY_TYPING_CARET; const lv_color_t ink = w->k.ink; const lv_font_t *f = font(w); const float tall = w->big ? caret[1] : caret[1] * .8f; float shift = 0;
    if (w->rows < 3) write(l, w->k.title, STY_TYPING_TITLE_FONT, 0, ROW_Y[0], STY_TYPING_TITLE_W, LV_TEXT_ALIGN_CENTER, ink, LV_OPA_COVER);
    if (!w->len && !(w->k.fits && w->k.before)) { write(l, w->k.hint, STY_TYPING_HINT_FONT, 0, ROW_Y[1], 2 * STY_TYPING_ROWS_W, LV_TEXT_ALIGN_CENTER, ink, (lv_opa_t)(255 * STY_TYPING_HINT)); return; }
    if (w->k.fits && w->k.before) {                          /* the word before, pale, and the one that is typed behind it */
        const float b = lv_text_get_width(w->k.before, strlen(w->k.before), f, 0) / SCALE + 6; shift = b / 2; write(l, w->k.before, f, row_x(w, 0) - shift, ROW_Y[1], 2 * LCD_R, LV_TEXT_ALIGN_LEFT, ink, (lv_opa_t)(255 * STY_TYPING_HINT));
    }
    for (int r = w->top; r < LV_MIN(w->rows, w->top + 3); r++) {
        const float x = row_x(w, r) + shift, y = row_y(w, r); part(l, w, w->row[r], w->row[r + 1], x, y);
        if (!w->blink && w->at >= w->row[r] && (w->at < w->row[r + 1] || r == w->rows - 1)) box(l, x + wide(w, f, w->row[r], w->at) + (w->at < w->len ? 0 : caret[2]), y, caret[0], tall, 0, ink, LV_OPA_COVER);
    }
}
static void points(lv_layer_t *l, const key *q, lv_color_t c, lv_opa_t opa) {   /* at the two ends of the space bar */
    static const float a[3] = STY_TYPING_ARROW; lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = c; d.opa = opa; d.width = (int)PX(a[2]); d.round_start = d.round_end = 1;
    for (int s = -1; s <= 1; s += 2) for (int k = -1; k <= 1; k += 2) { d.p1.x = LCD_R + PX(q->x + s * (a[0] + a[1])); d.p1.y = LCD_R + PX(q->y); d.p2.x = LCD_R + PX(q->x + s * a[0]); d.p2.y = LCD_R + PX(q->y + k * a[1] * 1.3f); lv_draw_line(l, &d); }
}
static void draw(lv_event_t *e) {
    const own *w = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); const lv_color_t ink = w->k.ink, paper = w->k.paper; const lv_opa_t pale = (lv_opa_t)(255 * STY_TYPING_HELD);
#define OPA(i) (w->held == (i) ? pale : LV_OPA_COVER)
    text(l, w);
    for (int i = 0; i < LETTERS; i++) {
        const key *q = &w->keys[i]; const bool on = leads(w, i); box(l, q->x, q->y, q->w, q->h, q->r, ink, on ? OPA(i) : (lv_opa_t)(255 * STY_TYPING_OFF)); const char t[2] = { sign_of(w, i) }; write(l, t, q->w < STY_TYPING_AIM_LEAST * (ROW_W[0] - STY_TYPING_GAP_X) ? STY_TYPING_THIN_FONT : STY_TYPING_FONT, q->x, q->y, q->w + 8, LV_TEXT_ALIGN_CENTER, on ? paper : ink, on ? LV_OPA_COVER : (lv_opa_t)(255 * STY_TYPING_OFF_INK));
    }
    const key *r = &w->keys[K_ERASE], *o = &w->keys[K_OK]; sign(l, SIGN_ERASE, r->x, r->y, STY_TYPING_SIDE_PX, ink, OPA(K_ERASE));
    if (w->k.fits) for (int i = 0; i < 3; i++) {
        const key *q = &w->keys[K_CHIP + i]; if (q->w <= 0) continue; const bool all = !w->len || w->fit > 3;   /* a word, or the way to all of them */
        box(l, q->x, q->y, q->w, q->h, q->r, all ? ink : w->k.ok[0], all ? (lv_opa_t)(255 * STY_TYPING_CHIP_PALE) : OPA(K_CHIP + i)); write(l, all ? w->says : w->words[i], STY_TYPING_CHIP_FONT, q->x, q->y, q->w + 8, LV_TEXT_ALIGN_CENTER, all ? ink : w->k.ok[1], all ? OPA(K_CHIP + i) : LV_OPA_COVER);
    } else {
        const key *s = &w->keys[K_SHIFT], *m = &w->keys[K_MORE], *b = &w->keys[K_SPACE], *y = &w->keys[K_LOOK]; const bool letters = w->layer == L_LETTERS, on = letters && w->up;
        box(l, b->x, b->y, b->w, b->h, b->r, ink, OPA(K_SPACE)); write(l, MENU_KEYBOARD_SPACE, STY_TYPING_SPACE_FONT, b->x, b->y, b->w, LV_TEXT_ALIGN_CENTER, paper, LV_OPA_COVER); if (w->len) points(l, b, paper, (lv_opa_t)(255 * STY_TYPING_HINT));
        if (on) box(l, s->x, s->y, s->w, s->h, s->r, ink, OPA(K_SHIFT));
        if (letters) { sign(l, SIGN_SHIFT, s->x, s->y - (w->up == 2 ? 3 : 0), STY_TYPING_SIDE_PX, on ? paper : ink, on ? LV_OPA_COVER : OPA(K_SHIFT)); if (w->up == 2) box(l, s->x, s->y + 13, 12, 2, 1, paper, LV_OPA_COVER); }
        else write(l, MARKS[w->layer == L_NUMBERS ? L_SIGNS : L_NUMBERS], STY_TYPING_MARK_FONT, s->x, s->y, 50, LV_TEXT_ALIGN_CENTER, ink, OPA(K_SHIFT));
        write(l, MARKS[letters ? L_NUMBERS : L_LETTERS], STY_TYPING_MORE_FONT, m->x, m->y, 60, LV_TEXT_ALIGN_CENTER, ink, OPA(K_MORE)); if (y->w > 0) sign(l, w->hidden ? SIGN_LOOK : SIGN_HIDE, y->x, y->y, STY_TYPING_SIDE_PX, ink, OPA(K_LOOK));
    }
    { const lv_opa_t opa = ready(w) ? OPA(K_OK) : pale; const lv_area_t a = box_at(o->x, o->y, o->w, o->h); if (seen(l, &a)) { w->k.ball(l, &a, w->k.ok[0], opa); sign(l, SIGN_CHECK, o->x, o->y, STY_TYPING_OK_PX, w->k.ok[1], opa); } }
    if (w->held >= 0 && w->held < LETTERS) {
        float x, y; pop_at(w, w->held, &x, &y); const float b = STY_TYPING_POP_LINE; box(l, x, y, STY_TYPING_POP_W + 2 * b, STY_TYPING_POP_H + 2 * b, STY_TYPING_POP_RADIUS + b, paper, LV_OPA_COVER); box(l, x, y, STY_TYPING_POP_W, STY_TYPING_POP_H, STY_TYPING_POP_RADIUS, ink, LV_OPA_COVER);
        const char t[2] = { sign_of(w, w->held) }; write(l, t, STY_TYPING_POP_FONT, x, y, STY_TYPING_POP_W + 20, LV_TEXT_ALIGN_CENTER, paper, LV_OPA_COVER);
    }
#undef OPA
}

/* ---------- typing ---------- */
static void old_key(lv_obj_t *o, const own *w, int i) {      /* that key and its big letter have to be drawn again */
    if (i < 0) return; const key *q = &w->keys[i]; lv_area_t a = box_at(q->x, q->y, q->w + 4, q->h + 4); lv_obj_invalidate_area(o, &a); if (i >= LETTERS) return;
    float x, y; pop_at(w, i, &x, &y); a = box_at(x, y, STY_TYPING_POP_W + 2 * STY_TYPING_POP_LINE + 4, STY_TYPING_POP_H + 2 * STY_TYPING_POP_LINE + 4); lv_obj_invalidate_area(o, &a);
}
static void old_text(lv_obj_t *o) { const lv_area_t a = box_at(0, ROW_Y[1], 2 * STY_TYPING_TOUCH + 20, ROW_Y[2] - ROW_Y[0] + 30); lv_obj_invalidate_area(o, &a); }
static void hold(lv_obj_t *o, own *w, int i) { if (w->held == i) return; old_key(o, w, w->held); w->held = i; old_key(o, w, i); }
static void caret_stays(own *w) { w->blink = false; lv_timer_reset(w->caret); }
static void caret_tick(lv_timer_t *t) { lv_obj_t *o = lv_timer_get_user_data(t); own *w = lv_obj_get_user_data(o); if (!w->len || lv_screen_active() != lv_obj_get_screen(o)) return; w->blink = !w->blink; old_text(o); }
static void put(own *w, char c) { char *t = w->k.text; if (w->len + 1 >= (int)w->k.room) return; memmove(t + w->at + 1, t + w->at, w->len - w->at + 1); t[w->at++] = c; }
static void turns(void *o, int32_t v) { own *w = lv_obj_get_user_data(o); w->turn = v / 256.0f; place(w); const lv_area_t a = box_at(0, STY_TYPING_ROW_Y + STY_TYPING_H, 2 * LCD_R, 3 * STY_TYPING_H); lv_obj_invalidate_area(o, &a); }
static void aim_again(lv_obj_t *o, own *w, bool now) {       /* after each letter */
    for (int i = 0; i < LETTERS; i++) { w->from_x[i][0] = w->keys[i].x; w->from_x[i][1] = w->keys[i].w + STY_TYPING_GAP_X; } aim(w); lv_anim_delete(o, turns); if (now || !w->k.moves) { w->turn = 1; place(w); return; }
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, turns); lv_anim_set_values(&a, 0, 256); lv_anim_set_duration(&a, STY_TYPING_AIM_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_start(&a);
}
static void changed(lv_obj_t *o, own *w, bool all) {         /* what stands there is another text now */
    const int len = w->len; const bool was = ready(w); wrap(w); look_up(w); aim_again(o, w, false); caret_stays(w); if (all || w->k.fits || !len != !w->len) lv_obj_invalidate(o); else { old_text(o); if (was != ready(w)) old_key(o, w, K_OK); }
}
static void press(lv_obj_t *o, own *w, int i) {              /* what a key does */
    const uint8_t layer = w->layer, up = w->up;
    if (i <= K_SPACE) { put(w, i == K_SPACE ? ' ' : sign_of(w, i)); if (i == K_SPACE && layer != L_LETTERS) { w->layer = L_LETTERS; w->up = 0; } else if (i != K_SPACE && w->up == 1) w->up = 0; }
    else if (i == K_ERASE) { if (w->at) { memmove(w->k.text + w->at - 1, w->k.text + w->at, w->len - w->at + 1); w->at--; } else if (!w->len && w->k.undo && !w->again) { w->k.undo(); return; } }
    else if (i == K_MORE) { w->layer = layer == L_LETTERS ? L_NUMBERS : L_LETTERS; w->up = 0; }
    else if (i == K_SHIFT) { if (layer != L_LETTERS) w->layer = layer == L_NUMBERS ? L_SIGNS : L_NUMBERS; else { w->up = up == 2 ? 0 : up && lv_tick_elaps(w->up_t) < STY_TYPING_TWICE_MS ? 2 : up ? 0 : 1; w->up_t = lv_tick_get(); } }
    else if (i == K_LOOK) { w->hidden = !w->hidden; w->top = 0; changed(o, w, true); return; }
    else if (i == K_OK) { if (!ready(w)) return; if (w->k.fits) w->k.take(w->words[0]); else w->k.done(); return; }
    else { if (!w->len || w->fit > 3) w->k.list(); else w->k.take(w->words[i - K_CHIP]); return; }   /* a chip */
    changed(o, w, w->layer != layer || w->up != up);
}
static void again_stop(own *w) { if (w->again) lv_timer_delete(w->again); w->again = NULL; }
static void again_tick(lv_timer_t *t) { static const uint16_t ms[2] = STY_TYPING_AGAIN; lv_obj_t *o = lv_timer_get_user_data(t); lv_timer_set_period(t, ms[1]); press(o, lv_obj_get_user_data(o), K_ERASE); }
static void caret_to(lv_obj_t *o, own *w, int at) { at = LV_CLAMP(0, at, w->len); if (at == w->at) return; w->at = at; wrap(w); aim_again(o, w, false); caret_stays(w); old_text(o); }
static void touch(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); own *w = lv_event_get_user_data(e); const lv_event_code_t c = lv_event_get_code(e); if (c == LV_EVENT_DELETE) { again_stop(w); lv_anim_delete(o, turns); lv_timer_delete(w->caret); lv_memzero(w, sizeof *w); lv_free(w); return; }
    lv_indev_t *in = lv_indev_active(); if (!in) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = (p.x - LCD_R) / SCALE, y = (p.y - LCD_R) / SCALE; static const uint16_t ms[2] = STY_TYPING_AGAIN; static const float slide[2] = STY_TYPING_SLIDE; static int first = NONE;
    if (c == LV_EVENT_PRESSED) {
        again_stop(w); w->from = x; w->at0 = w->at; w->moved = false;
        if (w->len && !w->k.fits && fabsf(x) < STY_TYPING_TOUCH && y < row_y(w, LV_MIN(w->rows, w->top + 3) - 1) + 13) { w->does = T_TEXT; caret_to(o, w, letter_at(w, x, y)); return; }
        first = nearest(w, x, y, 0, KEYS); w->does = first == NONE ? T_NOTHING : first < LETTERS ? T_LETTERS : first == K_SPACE ? T_SPACE : T_KEY; hold(o, w, first); if (first == K_ERASE) { press(o, w, K_ERASE); w->again = lv_timer_create(again_tick, ms[0], o); } return;
    }
    if (w->does == T_NOTHING) return; const bool lost = c == LV_EVENT_PRESS_LOST;
    if (w->does == T_TEXT) { if (c == LV_EVENT_PRESSING) caret_to(o, w, letter_at(w, x, y)); else w->does = T_NOTHING; return; }
    if (w->does == T_SPACE && w->len && !lost) { if (!w->moved && fabsf(x - w->from) > slide[0]) w->moved = true; if (w->moved) caret_to(o, w, w->at0 + (int)lrintf((x - w->from) / slide[1])); }
    const int now = lost || w->moved ? NONE : w->does == T_LETTERS ? nearest(w, x, y, 0, LETTERS) : nearest(w, x, y, first, first + 1); if (c == LV_EVENT_PRESSING) { hold(o, w, w->moved ? K_SPACE : now); if (now == NONE) again_stop(w); return; }
    again_stop(w); w->does = T_NOTHING; hold(o, w, NONE); if (now != NONE && now != K_ERASE) press(o, w, now);
}
void keyboard_again(lv_obj_t *o, const char *title, const char *before) { own *w = lv_obj_get_user_data(o); w->k.title = title; w->k.before = before; w->at = (int)strlen(w->k.text); changed(o, w, true); }
void keyboard_at(lv_obj_t *o, int letter) { own *w = lv_obj_get_user_data(o); w->at = letter; changed(o, w, true); }
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k) {
    own *w = lv_malloc_zeroed(sizeof *w); if (!w) return NULL; w->k = *k; w->held = NONE; w->at = (int)strlen(k->text); lay(w); wrap(w); look_up(w);
    lv_obj_t *o = lv_obj_create(screen); lv_obj_remove_style_all(o); lv_obj_set_user_data(o, w); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_set_pos(o, 0, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); aim_again(o, w, true);
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, w); static const lv_event_code_t when[5] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_DELETE }; for (int i = 0; i < 5; i++) lv_obj_add_event_cb(o, touch, when[i], w);
    w->caret = lv_timer_create(caret_tick, STY_TYPING_BLINK_MS, o); return o;
}
