/* keyboard.c: see keyboard.h. */
#include <ctype.h>
#include "esp_attr.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "keyboard.h"
#include "src/misc/lv_area_private.h"
#include "boards.h"
#include "menu_defaults.h"
#include "words_data.h"
#include "letters_data.h"
#include "scroll_text.h"
#include "signs.h"
#include "styles_defaults.h"
#define LETTERS 26
#define LCD_R 180
#define SCALE (LCD_R / 180.0f)
#define PX(v) ((v) * SCALE)
#define ROWS 240                                             /* the most rows a text can have */
enum { K_SPACE = LETTERS, K_SHIFT, K_ERASE, K_MORE, K_LOOK, K_SPEAK, K_CLEAR, K_GO, K_CHIP, KEYS = K_CHIP + 3, NONE = -1, CHIPS = 2 };     /* CHIPS: so many words fit side by side; with more, how many there are, and a tap shows them */
enum { L_LETTERS, L_NUMBERS, L_SIGNS };
enum { T_NOTHING, T_KEY, T_LETTERS, T_SPACE, T_TEXT, T_ROLL, T_PAD, T_STRIP };       /* what the finger that is down does */
typedef struct { float x, y, w, h, r; } key;                 /* from the middle of the glass, in px of 360; w, h: its face. w 0: it isn't there */
typedef struct {
    keyboard k; key keys[KEYS]; float cell[LETTERS][2], size[LETTERS], to_size[LETTERS], from_size[LETTERS], area[LETTERS][2], turn; float tint[LETTERS], from_tint[LETTERS], to_tint[LETTERS]; int len, at, held; uint8_t layer, up, does; bool hidden, blink; int16_t last; int8_t pop; char pop_c; bool tip, full; uint32_t last_t, tip_t, wrong_t; lv_timer_t *fades;   /* last: the letter of a password that can still be read, since last_t, or -1; pop: the key whose letter pop_c still stands over the place the finger left; tip: it was said, at tip_t, full: or that no more fit; cell: the middle and the width of each letter's place; size: how large it is drawn, to_size: how large it is to be, from_size: how large it was, turn: how far it is on its way; area: from where to where a press counts for it; at: the next letter goes in front of that one; up: 1 for the next letter, 2 until it is tapped again */
    uint16_t row[ROWS + 1]; int rows; bool big;         /* where each row begins; big: one line of the larger letters */
    float roll, roll0, from_y, speed; uint32_t roll_t; bool away, glides; int goal, line; lv_timer_t *rolls;   /* a text with more rows than there is room for goes up and down under the finger: roll, the row in the middle, also between two; away: it was moved, so it no longer follows the place of the next letter; goal: the row that is in, which it turns to by itself (glides); line: the row a finger that moves that place is on */
    uint16_t next[LETTERS]; const char *words[3]; int fit; char says[40]; bool own, note, others;   /* others: in place of the last row stand those that sound like the picked word, fit of them in words; with fits: how many words go on with each letter, the words on the chips, how many fit; own: the first of them stands in its place and isn't offered, note: says is only said */
    float pad, wish, go_x, go_y;                             /* pad: how far the circle at the foot is pulled up over the keys, 0 to 1. Up there a finger on it moves the place of the next letter: wish, where in its row it wants to be, go_x, go_y: the way that didn't yet count */
    float from, pad_x, pad_y; int at0; bool moved; uint32_t up_t; lv_timer_t *again, *caret;
    int mark, over;                                          /* mark: a word is picked, from there to at: what is typed next takes its place, and erase takes it away. -1: none. over: so many letters behind put that what is spoken takes the place of */
    int was; bool slides;                                    /* was: where the word began that was picked when the finger came down, or -1; slides: the finger moves the place, it is no tap */
    int pick; bool turns;                                    /* with had: the place whose word stands in the middle while the rows over the keys turn (turns) */

    const char *hears, *notes; char *said; int put, unsure[2]; char tail[KEYBOARD_TAIL];   /* notes: what is said in the title's place. While someone speaks, hears: what stands over it, said: the text with what was heard last in it, where that goes, and from where to where it may still change; NULL: nobody does */
} own;
static int had_n(const own *w) { int n = 0; while (w->k.had(n)) n++; return n; }
static int last_place(const own *w) { return LV_MIN(had_n(w), w->k.all - 1); }   /* the first one without a word, or the last of all */
static int from_of(const own *w) { return w->mark >= 0 && w->mark < w->at ? w->mark : w->at; }   /* where the next letter goes: a picked word goes away for it */
static bool picked(const own *w, int *a, int *b) { *a = w->said ? w->put : from_of(w); *b = w->said ? w->put + (w->tail[0] ? 0 : w->over) : w->at; return *b > *a; }
static bool pulls(const own *w) { return w->len != 0; }   /* there is something for the pad to move about in */
static bool goes_up(const own *w) { return !w->len && w->k.had && w->k.place() > 0; }   /* nothing stands in this row: where the X was, an arrow leads to the one above it */
static const char *const LAYERS[] = STY_TYPING_LAYERS, *const MARKS[] = STY_TYPING_MARKS; static const float ROW_Y[3] = STY_TYPING_ROWS_Y, ONE_Y[2] = STY_TYPING_ONE_Y, DOTS[2] = STY_TYPING_DOT;

/* ---------- where everything is ---------- */
static const uint8_t ROW_N[3] = STY_TYPING_ROWS; static const float ROW_W[3] = STY_TYPING_W, ROW_X[3] = STY_TYPING_ROW_X, FOOT[2] = STY_TYPING_FOOT;
static void lay(own *w) {
    static const float space[3] = STY_TYPING_SPACE; static const key more = STY_TYPING_MORE, look = STY_TYPING_LOOK, clear = STY_TYPING_CLEAR; const float fh = STY_TYPING_H - STY_TYPING_GAP_Y, y3 = STY_TYPING_FOOT_Y;
    for (int j = 0, n = 0; j < 3; j++) for (int i = 0; i < ROW_N[j]; i++, n++) { w->keys[n] = (key){ .y = STY_TYPING_ROW_Y + j * STY_TYPING_H, .h = fh }; w->cell[n][0] = ROW_X[j] + (i - (ROW_N[j] - 1) / 2.0f) * ROW_W[j]; w->cell[n][1] = ROW_W[j]; }
    w->keys[K_ERASE] = (key){ STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, space[1] }; w->keys[K_LOOK] = look; w->keys[K_SPEAK] = (key){ clear.x, clear.y, look.w, look.h }; w->keys[K_CLEAR] = clear; if (w->k.speak && !w->k.hides) w->keys[K_CLEAR].x = look.x; if (w->k.fits) return;
    w->keys[K_SPACE] = (key){ 0, y3, space[0], space[1], space[2] }; w->keys[K_MORE] = more;
    if (w->k.keyed) { static const float go[6] = STY_TYPING_GO; w->keys[K_SPACE].x = go[4]; w->keys[K_SPACE].w = go[5]; w->keys[K_GO] = (key){ go[0], y3, go[1], go[2], go[3] }; }   /* the space bar makes room for the page's word */
    w->keys[K_SHIFT] = (key){ -STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, space[1] };
}
/* On every page alike: the eye left, the microphone right. What is hidden is not spoken into once it has begun, so the X, or the arrow to the row above, takes the microphone's place there; elsewhere the left side is free for it */
static bool beside(const own *w, int i) { return i == K_LOOK ? w->k.hides : i == K_SPEAK ? w->k.speak && !(w->k.hides && w->len) : w->len || goes_up(w); }
static bool leads(const own *w, int i) { return (i >= LETTERS || !w->k.fits || w->next[LAYERS[L_LETTERS][i] - 'a']); }   /* false: a letter that no word has there */
/* How likely the key is next: 9 always, and one less for each half as likely */
static float chance(const own *w, int i, int all) {
    if (w->layer != L_LETTERS || !(w->k.fits || w->k.plain)) return 0; const int c = LAYERS[L_LETTERS][i] - 'a'; if (w->k.fits) return LV_MAX(0.0f, 9 + log2f(LV_MAX(1, w->next[c]) / (float)LV_MAX(1, all)));
    const int i0 = from_of(w), p = i0 ? tolower((unsigned char)w->k.text[i0 - 1]) : ' '; return LETTERS_AFTER[p >= 'a' && p <= 'z' ? p - 'a' + 1 : 0][c] - '0';
}
/* Every letter's place in its row, and from where to where a press counts for it. The letters never move, so that a press on one always gives what is drawn there */
static void aim(own *w) {
    int all = 0; for (int i = 0; i < LETTERS; i++) all += w->next[i];
    for (int j = 0, n = 0; j < 3; n += ROW_N[j++]) {
        const int N = ROW_N[j]; const float W = ROW_W[j], lo = ROW_X[j] - N * W / 2, hi = lo + N * W; float p[10]; for (int i = 0; i < N; i++) { p[i] = leads(w, n + i) ? chance(w, n + i, all) : 0; w->cell[n + i][0] = lo + (i + .5f) * W; w->cell[n + i][1] = W; }
        for (int i = 0, last = NONE; i <= N; i++) {
            if (i < N && !leads(w, n + i)) { w->area[n + i][0] = w->area[n + i][1] = 1e3f; continue; }
            const float left = last < 0 ? lo : w->cell[n + last][0] + W / 2, right = i == N ? hi : w->cell[n + i][0] - W / 2; float to = last < 0 ? LV_MAX(left, right - STY_TYPING_NEAR) : i == N ? LV_MIN(right, left + STY_TYPING_NEAR) : (left + right) / 2;
            if (last >= 0 && i < N) { const float most = W / 2 - STY_TYPING_AIM_SURE + (right - left) / 2; to += LV_CLAMP(-most, STY_TYPING_AIM_LEAN * (p[last] - p[i]), most); }
            if (last >= 0) w->area[n + last][1] = to; if (i < N) w->area[n + i][0] = to; last = i;
        }
    }
}
static char sign_of(const own *w, int i) { const char c = LAYERS[w->layer][i]; return w->up && w->layer == L_LETTERS ? (char)toupper((unsigned char)c) : c; }
/* How large each letter is, and how much of its ink it has. Where the words of a seed phrase are typed, those that lead to no word are almost gone, at once; with keys_move on they are paler and a little smaller, while those that can come next get larger, each from its own middle, as far as the next one leaves room */
static void grow(own *w) {
    float half[LETTERS]; int n = 0; for (int i = 0; i < LETTERS; i++) { lv_font_glyph_dsc_t g; half[i] = lv_font_get_glyph_dsc(STY_TYPING_FONT, &g, (uint8_t)sign_of(w, i), 0) ? g.box_w / SCALE / 2 : 0; w->to_size[i] = 1; w->to_tint[i] = leads(w, i) ? 1 : w->k.moves ? STY_TYPING_GROW_INK : STY_TYPING_OFF_INK; n += leads(w, i); }
    if (!w->k.moves || !w->k.fits || w->layer != L_LETTERS || n > STY_TYPING_GROW_MOST) return; for (int i = 0; i < LETTERS; i++) w->to_size[i] = leads(w, i) ? STY_TYPING_GROW_WORDS : STY_TYPING_GROW_OFF;
    for (int j = 0, at = 0; j < 3; at += ROW_N[j++]) for (int i = at; i < at + ROW_N[j]; i++) if (leads(w, i)) for (int q = i - 1; q <= i + 1; q += 2) {
        if (q < at || q >= at + ROW_N[j] || half[i] <= 0) continue; const bool both = leads(w, q); const float room = ROW_W[j] - (both ? STY_TYPING_GROW_AIR : STY_TYPING_GROW_BESIDE), most = both ? room / (half[i] + half[q]) : (room - half[q] * STY_TYPING_GROW_OFF) / half[i]; w->to_size[i] = LV_MAX(1.0f, LV_MIN(w->to_size[i], most));
    }
}
static void place(own *w) { for (int i = 0; i < LETTERS; i++) { w->keys[i].x = w->cell[i][0]; w->keys[i].w = w->cell[i][1] - STY_TYPING_GAP_X; w->size[i] = w->to_size[i] * w->turn + w->from_size[i] * (1 - w->turn); w->tint[i] = w->to_tint[i] * w->turn + w->from_tint[i] * (1 - w->turn); } }   /* as large as they are on their way */
/* Where only some letters lead to a word, they have all the room of the keys between them: a press on one gives that one, and any other the closest in any direction, or of two about as close the likelier. None, once the finger has left the letters */
static int closest(const own *w, float x, float y) {
    if (y < STY_TYPING_ROW_Y - STY_TYPING_H / 2 - STY_TYPING_NEAR || y > FOOT[0] + STY_TYPING_NEAR) return NONE; int all = 0, got = NONE; float least = 1e6f; for (int i = 0; i < LETTERS; i++) all += w->next[i];
    for (int i = 0; i < LETTERS; i++) if (leads(w, i)) { const float d = hypotf(LV_MAX(0.0f, fabsf(x - w->cell[i][0]) - w->cell[i][1] / 2), LV_MAX(0.0f, fabsf(y - w->keys[i].y) - STY_TYPING_H / 2)), far = d > 0 ? d + STY_TYPING_AIM_LEAN * (9 - chance(w, i, all)) : 0; if (far < least) { least = far; got = i; } }
    return got;
}
static int nearest(const own *w, float x, float y, int from, int to) {
    if (w->k.fits && from == 0 && to == LETTERS) return closest(w, x, y);
    int got = NONE; float least = STY_TYPING_NEAR; const int row = fabsf(y - STY_TYPING_ROW_Y - STY_TYPING_H) <= 1.5f * STY_TYPING_H ? (int)((y - STY_TYPING_ROW_Y) / STY_TYPING_H + .5f) : NONE;   /* row: the one of letters that it is in */
    for (int i = from; i < to; i++) {
        const key *q = &w->keys[i]; const bool letter = i < LETTERS; if (letter ? w->area[i][0] > 999 || (row != NONE && lrintf((q->y - STY_TYPING_ROW_Y) / STY_TYPING_H) != row) : q->w <= 0) continue;
        const float d = hypotf(letter ? LV_MAX(0.0f, LV_MAX(w->area[i][0] - x, x - w->area[i][1])) : LV_MAX(0.0f, fabsf(x - q->x) - q->w / 2), LV_MAX(0.0f, fabsf(y - q->y) - (letter ? STY_TYPING_H : q->h) / 2)); if (d < least) { least = d; got = i; }
    }
    return got;
}
static int key_at(const own *w, float x, float y) {          /* the one a finger comes down on */
    static const key more = STY_TYPING_MORE; const bool words = w->k.fits || w->others; if (y < STY_TYPING_ROW_Y - STY_TYPING_H / 2) { for (int i = K_LOOK; i <= K_CLEAR; i++) if (beside(w, i) && (i == K_LOOK ? nearest(w, x, y, i, i + 1) == i : hypotf(x - w->keys[i].x, y - w->keys[i].y) < STY_TYPING_CLEAR_NEAR)) return i; return NONE; } if (!w->k.fits && hypotf(x - more.x, y - more.y) < STY_TYPING_MORE_NEAR) return K_MORE;
    if (y < FOOT[0]) return nearest(w, x, y, 0, LETTERS); if (x > FOOT[1]) return K_ERASE; return words ? nearest(w, x, y, K_CHIP, KEYS) : x < -FOOT[1] ? K_SHIFT : w->k.keyed && x > w->keys[K_GO].x - w->keys[K_GO].w / 2 - 6 ? K_GO : K_SPACE;
}

/* ---------- the text, in rows ---------- */
#define DOT 0x2022                                           /* what stands for a letter that is hidden */
static bool large(const own *w) { return w->said || w->pad > .5f; }   /* the keys are away: large rows, and more of them */
static const char *text_of(const own *w) { return w->said ? w->said : w->k.text; }
static const lv_font_t *font(const own *w) { return large(w) ? STY_TYPING_HEAR_FONT : w->big ? STY_TYPING_TEXT_FONT : STY_TYPING_ROWS_FONT; }
static uint32_t code(const own *w, int i) { return w->hidden && !w->said && i != w->last ? DOT : (uint8_t)text_of(w)[i]; }
static float wide(const own *w, const lv_font_t *f, int from, int to) { int n = 0, dots = 0; for (int i = from; i < to; i++) if (code(w, i) == DOT) dots++; else n += lv_font_get_glyph_width(f, code(w, i), i + 1 < to && code(w, i + 1) != DOT ? code(w, i + 1) : 0); return n / SCALE + dots * DOTS[1]; }
static int shown(const own *w) { return large(w) ? STY_TYPING_HEAR_ROWS : 3; }   /* so many rows there is room for */
static bool is_dot(const void *w, int i) { return code(w, i) == DOT; }
/* The rows as main/scroll_text.c draws them: from three on, and the large ones from two on, they turn with the one that is typed in the middle; fewer stand flat under the title */
static scroll_text view(const own *w) {
    const bool l = large(w); scroll_text q = { .t = text_of(w), .row = w->row, .rows = w->rows, .f = font(w), .w = l ? STY_TYPING_HEAR_W : STY_TYPING_ROWS_W, .roll = w->roll, .turns = w->rows > (l ? 1 : 2), .dot = w->hidden && !w->said ? is_dot : NULL, .ctx = w, .dot_r = DOTS[0], .dot_w = DOTS[1] };
    q.step = l ? STY_TYPING_HEAR_STEP : q.turns ? STY_SCROLL_TEXT_ROWS_STEP : ROW_Y[2] - ROW_Y[1]; q.mid = w->said ? STY_SCROLL_TEXT_HEAR_MID : l ? STY_SCROLL_TEXT_PAD_MID : q.turns ? STY_SCROLL_TEXT_ROWS_MID : w->rows < 2 ? ONE_Y[1] : ROW_Y[1]; q.half = w->said ? STY_SCROLL_TEXT_HEAR_HALF : l ? STY_SCROLL_TEXT_PAD_HALF : STY_SCROLL_TEXT_ROWS_HALF; return q;
}
static int most_roll(const own *w) { return view(w).turns ? w->rows - 1 : 0; }
static void roll_to(own *w, float at) { w->roll = LV_CLAMP(0.0f, at, (float)most_roll(w)); }
static float rows_w(const own *w) { return large(w) ? STY_TYPING_HEAR_W : STY_TYPING_ROWS_W; }
static int row_now(const own *w) { int r = w->rows - 1; while (r && w->row[r] > w->at) r--; return r; }   /* the one with the place of the next letter */
static void wrap(own *w) {
    const char *t = text_of(w); const bool turned = most_roll(w) > 0; w->len = (int)strlen(t); w->at = LV_CLAMP(0, w->at, w->len); w->big = !large(w) && (w->k.fits || (!strchr(t, '\n') && wide(w, STY_TYPING_TEXT_FONT, 0, w->len) <= STY_TYPING_TEXT_W)); w->rows = 1; w->row[0] = 0; w->row[1] = w->len;
    if (!w->big) { const scroll_text q = view(w); w->rows = scroll_text_break(&q, w->row, ROWS, false); }
    w->goal = most_roll(w) ? row_now(w) : 0; roll_to(w, w->away || (turned && fabsf(w->goal - w->roll) < 4) ? w->roll : w->goal);   /* a row or two on, it turns there (follow) */
}
static float letter_x(const own *w, int r, int i) { const scroll_text q = view(w); return scroll_text_x(&q, r, i); }
static float row_y(const own *w, int r) { const scroll_text q = view(w); scroll_at a; return scroll_text_at(&q, r, &a) ? a.y : r < w->roll ? q.mid - q.half : q.mid + q.half; }
static int row_at(const own *w, float y) { const scroll_text q = view(w); return scroll_text_row(&q, y); }
static int letter_in(const own *w, int r, float x) { const scroll_text q = view(w); return scroll_text_letter(&q, r, x); }
static int letter_at(const own *w, float x, float y) { const int r = w->line >= 0 && w->line < w->rows ? w->line : row_at(w, y); const scroll_text q = view(w); scroll_at a; return scroll_text_letter(&q, r, scroll_text_at(&q, r, &a) ? x / a.s : x); }
static bool lists(const own *w) { return !w->len || w->fit - w->own > CHIPS; }   /* more than fit side by side: the way to all of them */
static void chips(own *w, const char *const *t, int n) {
    float all = (n - 1) * STY_TYPING_CHIP_GAP, x; float each[3] = { 0 }; for (int i = 0; i < n; i++) all += each[i] = lv_text_get_width(t[i], strlen(t[i]), STY_TYPING_CHIP_FONT, 0) / SCALE + 2 * STY_TYPING_CHIP_PAD; const float less = LV_MAX(0.0f, all - STY_TYPING_CHIP_W) / LV_MAX(n, 1); x = LV_MIN(-LV_MIN(all, STY_TYPING_CHIP_W) / 2, STY_TYPING_CHIP_TO - LV_MIN(all, STY_TYPING_CHIP_W));   /* in the middle while there is room beside erase */
    for (int i = 0; i < n; i++) { each[i] -= less; w->keys[K_CHIP + i] = (key){ x + each[i] / 2, STY_TYPING_FOOT_Y, each[i], STY_TYPING_CHIP_H, STY_TYPING_CHIP_H / 2 }; x += each[i] + STY_TYPING_CHIP_GAP; }
}
static bool alike(own *w) {                                 /* the picked word was spoken, and others sound like it: they are offered where the space bar is */
    w->fit = 0; if (w->k.alike && w->mark >= 0 && w->mark < w->at && !w->said) while (w->fit < 3 && (w->words[w->fit] = w->k.alike(w->k.text, w->mark, w->at, w->fit))) w->fit++;
    const bool was = w->others; w->others = w->fit > 0; if (was != w->others) lay(w); if (w->others) { w->keys[K_SPACE].w = w->keys[K_SHIFT].w = w->keys[K_GO].w = 0; chips(w, w->words, w->fit); } return was || w->others;
}
static void look_up(own *w) {                                /* which words still fit, and the chips for them */
    for (int i = 0; i < 3; i++) w->keys[K_CHIP + i].w = 0; if (!w->k.fits) { alike(w); return; } memset(w->next, 0, sizeof w->next); w->fit = w->k.fits(w->k.text, w->next, w->words); const char *t[3]; memcpy(t, w->words, sizeof t); int n = w->fit; w->note = false; if ((w->own = w->len && w->k.stands && w->k.stands())) { t[0] = t[1]; t[1] = t[2]; n--; }
    if (!w->len) snprintf(w->says, sizeof w->says, "%s", W_TYPING_ALL_WORDS); else snprintf(w->says, sizeof w->says, W_TYPING_N_WORDS_FIT, w->fit); const char *const no = !n && w->k.wrong ? w->k.wrong() : NULL; if (no) { snprintf(w->says, sizeof w->says, "%s", no); w->note = true; } if (!w->len || n > CHIPS || no) { t[0] = w->says; n = 1; }
    chips(w, t, n); if (w->note) w->keys[K_CHIP].w = 0;
}
static bool ready(const own *w) { return w->said ? true : w->k.fits ? w->len && w->fit && (w->fit == 1 || !strcmp(w->words[0], w->k.text)) : w->len >= w->k.least; }

/* ---------- drawing ---------- */
static lv_area_t box_at(float x, float y, float w, float h) { return (lv_area_t){ (int)lrintf(LCD_R + PX(x - w / 2)), (int)lrintf(LCD_R + PX(y - h / 2)), (int)lrintf(LCD_R + PX(x + w / 2)) - 1, (int)lrintf(LCD_R + PX(y + h / 2)) - 1 }; }
static int text_wide(const char *t, const lv_font_t *f) { return lv_text_get_width(t, strlen(t), f, 0); }
static bool seen(const lv_layer_t *l, const lv_area_t *a) { const lv_area_t *c = &l->_clip_area; return a->x1 <= c->x2 && a->x2 >= c->x1 && a->y1 <= c->y2 && a->y2 >= c->y1; }
static void box(lv_layer_t *l, float x, float y, float w, float h, float r, lv_color_t c, lv_opa_t opa) {
    const lv_area_t a = box_at(x, y, w, h); if (!seen(l, &a)) return; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = (int)lrintf(PX(r)); d.bg_color = c; d.bg_opa = opa; lv_draw_rect(l, &d, &a);
}
static void write(lv_layer_t *l, const char *t, const lv_font_t *f, float x, float y, float room, lv_text_align_t to, lv_color_t c, lv_opa_t opa) {   /* x: its middle, or its left end */
    const int h = lv_font_get_line_height(f), Y = (int)lrintf(LCD_R + PX(y) - h / 2.0f), X = (int)lrintf(LCD_R + PX(x)), half = (int)(PX(room) / 2); const lv_area_t a = { to == LV_TEXT_ALIGN_LEFT ? X : X - half, Y, to == LV_TEXT_ALIGN_LEFT ? X + 2 * half : X + half, Y + h - 1 };
    if (!seen(l, &a)) return; lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = c; d.opa = opa; d.align = to; d.text = t; d.text_local = 1; d.flag = LV_TEXT_FLAG_EXPAND; lv_draw_label(l, &d, &a);
}
static void sign(lv_layer_t *l, sign_icon i, float x, float y, float px, lv_color_t c, lv_opa_t opa) { const lv_area_t a = box_at(x, y, px + 4, px + 4); if (seen(l, &a)) sign_draw(l, i, LCD_R + PX(x), LCD_R + PX(y), PX(px) / 24, c, opa); }
static void row_parts(lv_layer_t *l, const own *w, const scroll_text *q, int r, int pale_a, int pale_b) {   /* one row of the text; the picked word in it with its two colors the other way round, and paler what may still change */
    static const float air[3] = STY_TYPING_PICKED; const int from = w->row[r], to = w->row[r + 1]; const lv_color_t ink = w->k.ink; scroll_at at; int a, b; if (!scroll_text_at(q, r, &at)) return;
    if (pale_b > pale_a) { scroll_text_draw(l, q, r, from, pale_a, ink, 1); scroll_text_draw(l, q, r, pale_a, pale_b, ink, STY_TYPING_HEAR_UNSURE); scroll_text_draw(l, q, r, pale_b, to, ink, 1); return; }
    if (!picked(w, &a, &b) || b <= from || a >= to) { scroll_text_draw(l, q, r, from, to, ink, 1); return; }
    a = LV_MAX(a, from); b = LV_MIN(b, to); const float la = a > from && q->t[a - 1] != ' ' ? 0 : air[0], lb = b < to && q->t[b] != ' ' ? 0 : air[0];   /* a comma beside it stays clear */
    const float xa = q->x + scroll_text_x(q, r, a) * at.s - la, xb = q->x + scroll_text_x(q, r, b) * at.s + lb; box(l, (xa + xb) / 2, at.y, xb - xa, (lv_font_get_line_height(q->f) / SCALE + air[1]) * at.s, air[2], ink, (lv_opa_t)(255 * at.opa));
    scroll_text_draw(l, q, r, from, a, ink, 1); scroll_text_draw(l, q, r, a, b, w->k.paper, 1 / at.opa); scroll_text_draw(l, q, r, b, to, ink, 1);
}
static int line_cut(const char *t, const lv_font_t *f, int room) {   /* so much of it goes in: up to its last space there, or to a letter where it has none */
    int n = 0, at = 0; for (int i = 0; t[i]; i++) { if ((t[i + 1] & 0xC0) == 0x80) continue; if (lv_text_get_width(t, i + 1, f, 0) > room) break; n = i + 1; if (t[i + 1] == ' ') at = i + 1; } return at ? at : n;
}
static void one_line(lv_layer_t *l, const own *w, const char *t, const lv_font_t *big, float y, float wide, lv_opa_t opa) {   /* smaller where it is long, and if that is not enough, in two rows; never cut. With two rows of the text under it there is no room for that, and it isn't there */
    const lv_font_t *const f[3] = { big, &lv_font_montserrat_16, &lv_font_montserrat_14 }; const int room = (int)PX(wide); int k = 0; while (k < 2 && text_wide(t, f[k]) > room) k++; if (text_wide(t, f[k]) <= room) { write(l, t, f[k], 0, y, wide, LV_TEXT_ALIGN_CENTER, w->k.ink, opa); return; } if (w->rows > 1) return;
    char b[72]; const int n = line_cut(t, f[k], room); const float up = lv_font_get_line_height(f[k]) / SCALE / 2; snprintf(b, sizeof b, "%.*s", n, t); write(l, b, f[k], 0, y - up, wide, LV_TEXT_ALIGN_CENTER, w->k.ink, opa); write(l, t + n + (t[n] == ' '), f[k], 0, y + up, wide + 24, LV_TEXT_ALIGN_CENTER, w->k.ink, opa);
}
/* Only the rows' own room, and beside it how much of the text there is and where in it this is */
static float rows_foot(const own *w) { const scroll_text q = view(w); return q.turns ? q.mid + q.half + 6 : row_y(w, w->rows - 1) + q.step / 2; }
static float rows_top(const own *w) { const scroll_text q = view(w); return q.turns ? q.mid - q.half - 6 : q.mid - q.step / 2; }
static void roll_bar(lv_layer_t *l, const own *w) {
    static const float bar[3] = STY_TYPING_ROLL_BAR; if (!most_roll(w)) return; const float a = rows_top(w) + 10, all = rows_foot(w) - 10 - a, high = LV_MAX(all * LV_MIN(1.0f, shown(w) / (float)w->rows), 3 * bar[0]);
    box(l, rows_w(w) / 2 + bar[2], a + high / 2 + (all - high) * w->roll / most_roll(w), bar[0], high, bar[0] / 2, w->k.ink, (lv_opa_t)(255 * bar[1]));
}
static float wrong_x(const own *w) { static const float W[3] = STY_TYPING_WRONG; if (!w->wrong_t) return 0; const float t = LV_MIN(lv_tick_elaps(w->wrong_t) / W[1], 1.0f); return W[0] * (1 - t) * sinf(2 * (float)M_PI * W[2] * t); }   /* what was typed was not it: the rows swing from side to side and come to rest */
static void had_strip(lv_layer_t *l, const own *w, bool tip); static void cross(lv_layer_t *l, const key *q, lv_color_t c, lv_opa_t opa);
static void text(lv_layer_t *l, const own *w) {
    static const float caret[3] = STY_TYPING_CARET; const lv_color_t ink = w->k.ink; const float tall = w->big || large(w) ? caret[1] : caret[1] * .8f; float shift = 0;
    const bool tip = w->tip_t != 0 && !w->pad; const float top = w->rows < 2 ? ONE_Y[0] : ROW_Y[0]; const bool strip = w->k.had && w->k.place && !w->pad && (w->turns || had_n(w));   /* the places beside this one, in the title's place */
    if (tip) { char b[64], m[12]; const int most = (int)w->k.room - 1; if (most < 1000) snprintf(m, sizeof m, "%d", most); else snprintf(m, sizeof m, "%d,%03d", most / 1000, most % 1000); snprintf(b, sizeof b, W_TYPING_FULL, m); one_line(l, w, w->notes ? w->notes : w->full ? b : w->k.tip, w->notes || w->full ? STY_TYPING_TITLE_FONT : STY_TYPING_TIP_FONT, top, STY_TYPING_TITLE_W, LV_OPA_COVER); } else if (w->rows < 3 && !w->pad && !strip) one_line(l, w, w->k.title, STY_TYPING_TITLE_FONT, top, STY_TYPING_TITLE_W, LV_OPA_COVER);
    if (strip) { static const float at[2] = STY_TYPING_HAD_X; had_strip(l, w, tip); if (w->turns) return; shift = at[1] - letter_x(w, 0, 0); } else
    if (!w->len) { one_line(l, w, w->k.hint, STY_TYPING_HINT_FONT, ONE_Y[1], w->k.hides ? STY_TYPING_TEXT_W - 12 : 1.2f * STY_TYPING_TEXT_W, (lv_opa_t)(255 * STY_TYPING_HINT)); return; }
    scroll_text q = view(w); q.x = shift + wrong_x(w); for (int r = 0; r < w->rows; r++) {
        scroll_at a; if (!scroll_text_at(&q, r, &a) || (tip && q.turns && r < q.roll - .5f)) continue; row_parts(l, w, &q, r, 0, 0);   /* what is said over the keys has the place of the rows over the middle one */
        if (!w->blink && from_of(w) == w->at && w->at >= w->row[r] && (w->at < w->row[r + 1] || r == w->rows - 1)) box(l, q.x + (scroll_text_x(&q, r, w->at) + (w->at < w->len ? 0 : caret[2])) * a.s, a.y, caret[0], tall * a.s, 0, ink, (lv_opa_t)(255 * a.opa));
    }
    roll_bar(l, w);
}
static void had_strip(lv_layer_t *l, const own *w, bool tip) {   /* over the keys: the places beside the one that is typed, each with its number, paler; while they turn, all of them. tip: something is said in the row over it */
    static const float at[2] = STY_TYPING_HAD_X, pale[2] = STY_TYPING_HAD_INK; const int n = had_n(w), end = last_place(w), p = w->turns ? w->pick : w->k.place(); const float f = w->turns ? w->go_y / STY_TYPING_HAD_STRIP : 0;
    for (int d = -2; d <= 2; d++) {
        const int k = p + d; const float u = d + f, a = fabsf(u), y = ONE_Y[1] + u * STY_TYPING_HAD_STRIP; if (k < 0 || k > end || a > 1.5f || (tip && y < ONE_Y[1] - 12) || (!w->turns && d > 0)) continue;   /* at rest only the place before it: the keys begin right under this one */ const bool mid = a < .5f; char num[8]; snprintf(num, sizeof num, "%d", k + 1);
        const lv_opa_t opa = (lv_opa_t)(255 * LV_CLAMP(0.0f, a <= 1 ? 1 + (pale[0] - 1) * a : pale[0] * (1 - (a - 1) / .5f), 1.0f) * (u > 0 ? LV_MAX(0.0f, 1 - 1.4f * u) : 1));   /* under this one they are gone before they come to the keys */
        write(l, num, mid ? STY_TYPING_ROWS_FONT : STY_TYPING_TIP_FONT, at[0] - 30, y, 60, LV_TEXT_ALIGN_RIGHT, w->k.ink, (lv_opa_t)(opa * .7f)); const char *const t = k < n ? w->k.had(k) : k == w->k.place() ? w->k.text : NULL; if (t && (w->turns || d)) write(l, t, mid ? STY_TYPING_TEXT_FONT : &lv_font_montserrat_16, at[1], y, 2 * LCD_R, LV_TEXT_ALIGN_LEFT, w->k.ink, opa);
    }
}
static void heard(lv_layer_t *l, const own *w) {             /* while someone speaks: the last rows, or those the finger went to, and paler what may still change */
    one_line(l, w, w->hears, STY_TYPING_TITLE_FONT, STY_TYPING_HEAR_TITLE_Y, STY_TYPING_TITLE_W, LV_OPA_COVER); if (!w->len) { one_line(l, w, W_SPEECH_SPEAK_NOW, STY_TYPING_HEAR_FONT, STY_TYPING_HEAR_Y + STY_TYPING_HEAR_STEP, STY_TYPING_HEAR_W, (lv_opa_t)(255 * STY_TYPING_HEAR_UNSURE)); return; }
    const scroll_text q = view(w); for (int r = 0; r < w->rows; r++) { const int a = LV_CLAMP(w->row[r], w->unsure[0], w->row[r + 1]); row_parts(l, w, &q, r, a, LV_CLAMP(a, w->unsure[1], w->row[r + 1])); }
    roll_bar(l, w);
}
/* The letter over the finger, on a tile whose shoulders run into a stem that stands on its key. Near the rim the tile leans inward, and the stem stays */
typedef struct { float x, y, l, r, top, stem_l, stem_r, from, to, foot; } tile;   /* x, y: the letter's middle; from, to: the neck between tile and stem */
static tile tile_at(const key *k) {
    const float y = LV_MAX(k->y - STY_TYPING_POP_UP, -STY_TYPING_POP_TOP), h = fabsf(y) + STY_TYPING_POP_H / 2, most = sqrtf(LV_MAX(0.0f, STY_TYPING_POP_RIM * STY_TYPING_POP_RIM - h * h)) - STY_TYPING_POP_IN, x = LV_CLAMP(-most, k->x, most), s = STY_TYPING_POP_STEM / 2;
    return (tile){ x, y, x - STY_TYPING_POP_W / 2, x + STY_TYPING_POP_W / 2, y - STY_TYPING_POP_H / 2, k->x - s, k->x + s, y + STY_TYPING_POP_NECK_FROM, k->y - STY_TYPING_POP_NECK_TO, k->y + STY_TYPING_POP_FOOT };
}
static lv_area_t tile_area(const tile *q) { const float s = STY_TYPING_POP_SOFT + 1, x1 = LV_MIN(q->l, q->stem_l) - s, x2 = LV_MAX(q->r, q->stem_r) + s, y1 = q->top - s, y2 = q->foot + s + STY_TYPING_POP_DROP; return box_at((x1 + x2) / 2, (y1 + y2) / 2, x2 - x1, y2 - y1); }
static float corner(float r, float in) { return in >= r ? 0 : r - sqrtf(LV_MAX(0.0f, r * r - (r - in) * (r - in))); }   /* how far a round corner takes the side in, in from its end */
static void tile_draw(lv_layer_t *l, const tile *q, lv_color_t c, lv_opa_t opa) {
    enum { FINE = 4, MOST = 160 * FINE, PART = 32 }; static EXT_RAM_BSS_ATTR int16_t at[MOST][2]; const lv_area_t a = tile_area(q); lv_area_t v; if (l->color_format != LV_COLOR_FORMAT_RGB565 || !lv_area_intersect(&v, &a, &l->_clip_area)) return;
    const int top = (int)floorf(LCD_R + PX(q->top)), n = LV_MIN(MOST, ((int)ceilf(LCD_R + PX(q->foot)) - top) * FINE); float t = 0; const float mid = (q->from + q->to) / 2;
    for (int i = 0; i < n; i++) {                            /* its two sides, a quarter of a pixel apart, in 32nds of one; the neck is a curve with both ends upright */
        const float y = (top + (i + .5f) / FINE - LCD_R) / SCALE; at[i][0] = 30000; at[i][1] = -30000; if (y < q->top || y > q->foot) continue;
        if (y > q->from && y < q->to) for (; t < 1; t += 1 / 256.0f) { const float u = 1 - t; if (u * u * u * q->from + 3 * u * u * t * (mid + 4) + 3 * u * t * t * mid + t * t * t * q->to >= y) break; } else t = y < q->to ? 0 : 1;
        const float go = t * t * (3 - 2 * t), in = LV_MAX(corner(STY_TYPING_POP_ROUND, y - q->top), corner(STY_TYPING_POP_FOOT_ROUND, q->foot - y)); at[i][0] = (int16_t)lrintf(PART * (LCD_R + PX(q->l + (q->stem_l - q->l) * go + in))); at[i][1] = (int16_t)lrintf(PART * (LCD_R + PX(q->r + (q->stem_r - q->r) * go - in)));
    }
    const uint16_t ink = lv_color_to_u16(c), dark = lv_color_to_u16(lv_color_black()); const int st = l->draw_buf->header.stride / 2; const float soft = PX(STY_TYPING_POP_SOFT);
    for (int y = v.y1; y <= v.y2; y++) {
        uint16_t *const p = (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * st - l->buf_area.x1; const int r = (y - top) * FINE; const int16_t *under[5]; int all = 0;
        for (int k = 0; k < 5; k++) { const int i = (int)((y + .5f - PX(STY_TYPING_POP_DROP) + (k - 2) * soft / 2 - top) * FINE); if (i >= 0 && i < n) under[all++] = at[i]; }
        for (int x = v.x1; x <= v.x2; x++) {
            float on = 0; if (r >= 0 && r < n) for (int k = 0; k < FINE && r + k < n; k++) on += (float)LV_CLAMP(0, LV_MIN((x + 1) * PART, at[r + k][1]) - LV_MAX(x * PART, at[r + k][0]), PART) / (PART * FINE);
            if (on < 1) { float s = 0; for (int k = 0; k < all; k++) s += LV_CLAMP(0.0f, (x + .5f - under[k][0] / (float)PART) / (2 * soft) + .5f, 1.0f) * LV_CLAMP(0.0f, (under[k][1] / (float)PART - x - .5f) / (2 * soft) + .5f, 1.0f); if (s > 0) p[x] = lv_color_16_16_mix(dark, p[x], (uint8_t)(s / 5 * STY_TYPING_POP_SHADOW * opa)); }
            if (on > 0) p[x] = lv_color_16_16_mix(ink, p[x], (uint8_t)(on * opa));
        }
    }
}
static uint16_t *pixel(lv_layer_t *l, int x, int y) { return (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * (int)(l->draw_buf->header.stride / 2) + x - l->buf_area.x1; }
static void points(lv_layer_t *l, const key *q, lv_color_t c, lv_opa_t opa) {   /* at the two ends of the space bar */
    static const float a[3] = STY_TYPING_ARROW; const float Y = LCD_R + PX(q->y), wide = PX(a[1]), tall = PX(a[1] * 1.3f), half = PX(a[2]) / 2, all = wide * wide + tall * tall; const uint16_t ink = lv_color_to_u16(c); const lv_area_t *const v = &l->_clip_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    for (int s = -1; s <= 1; s += 2) {
        const float X = LCD_R + PX(q->x + s * (a[0] + a[1])); for (int y = LV_MAX(v->y1, (int)(Y - tall - 2)); y <= LV_MIN(v->y2, (int)(Y + tall + 2)); y++) for (int x = LV_MAX(v->x1, (int)(X - wide - 2)); x <= LV_MIN(v->x2, (int)(X + wide + 2)); x++) {
            const float u = -s * (x + .5f - X), w = fabsf(y + .5f - Y), on = LV_CLAMP(0.0f, (u * wide + w * tall) / all, 1.0f), much = LV_CLAMP(0.0f, half + .5f - hypotf(u - on * wide, w - on * tall), 1.0f); if (much > 0) { uint16_t *const p = pixel(l, x, y); *p = lv_color_16_16_mix(ink, *p, (uint8_t)(much * opa)); }
        }
    }
}
static void cross(lv_layer_t *l, const key *q, lv_color_t c, lv_opa_t opa) {   /* an X in a thin circle */
    static const float is[2] = STY_TYPING_CLEAR_X; const float X = LCD_R + PX(q->x), Y = LCD_R + PX(q->y), r = PX(q->w) / 2, a = PX(is[0]) / 2, half = PX(is[1]) / 2; const uint16_t ink = lv_color_to_u16(c); const lv_area_t *const v = &l->_clip_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    for (int y = LV_MAX(v->y1, (int)(Y - r - 2)); y <= LV_MIN(v->y2, (int)(Y + r + 2)); y++) for (int x = LV_MAX(v->x1, (int)(X - r - 2)); x <= LV_MIN(v->x2, (int)(X + r + 2)); x++) {
        const float u = fabsf(x + .5f - X), w = fabsf(y + .5f - Y), on = LV_MIN(a, (u + w) / 2), d = LV_MIN(fabsf(hypotf(u, w) - r), hypotf(u - on, w - on)), much = LV_CLAMP(0.0f, half + .5f - d, 1.0f); if (much > 0) { uint16_t *const p = pixel(l, x, y); *p = lv_color_16_16_mix(ink, *p, (uint8_t)(much * opa)); }
    }
}
/* A word whose letters get another width and height than the font has: x its middle, feet where they stand */
static void sized(lv_layer_t *l, const char *t, const lv_font_t *f, float x, float feet, lv_color_t c, lv_opa_t opa) {
    static const float is[4] = STY_TYPING_MORE_SIZE; const float px = STY_TYPING_MORE_PX, sx = PX(is[0]) / px, sy = PX(is[1]) / px, more = PX(is[2]), bold = PX(is[3]) / 2; float all = -more; lv_font_glyph_dsc_t g; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    for (const char *s = t; *s;) if (lv_font_get_glyph_dsc(f, &g, lang_letter(&s), 0)) all += g.adv_w * sx + more; float at = LCD_R + PX(x) - all / 2; const uint16_t ink = lv_color_to_u16(c); const lv_area_t *const v = &l->_clip_area;
    for (const char *s = t; *s;) {
        if (!lv_font_get_glyph_dsc(f, &g, lang_letter(&s), 0)) continue; lv_draw_buf_t *const b = lv_draw_buf_create(g.box_w, g.box_h, LV_COLOR_FORMAT_A8, 0); if (!b) return; const lv_draw_buf_t *const got = lv_font_get_glyph_bitmap(&g, b);
        const float left = at + g.ofs_x * sx, top = feet - (g.ofs_y + g.box_h) * sy; at += g.adv_w * sx + more; if (!got) { lv_draw_buf_destroy(b); continue; }
        for (int y = LV_MAX(v->y1, (int)floorf(top)); y <= LV_MIN(v->y2, (int)(top + g.box_h * sy)); y++) for (int X = LV_MAX(v->x1, (int)floorf(left - bold)); X <= LV_MIN(v->x2, (int)(left + g.box_w * sx + bold)); X++) {
            int sum = 0; for (int k = 0; k < 16; k++) {   /* sixteen places in the pixel, each as dark as the darkest of the two beside it */
                const int gy = (int)floorf((y + (k / 4 + .5f) / 4 - top) / sy); if (gy < 0 || gy >= g.box_h) continue; int most = 0;
                for (int m = -1; m <= 1; m++) { const int gx = (int)floorf((X + (k % 4 + .5f) / 4 - left + m * bold) / sx); if (gx >= 0 && gx < g.box_w) most = LV_MAX(most, got->data[gy * got->header.stride + gx]); } sum += most;
            }
            if (sum) { uint16_t *const p = pixel(l, X, y); *p = lv_color_16_16_mix(ink, *p, (uint8_t)(sum / 16 * opa / 255)); }
        }
        lv_draw_buf_destroy(b);
    }
}
/* A letter so many times as large as the keys have it, its middle where theirs is: made from the largest letters there are, so it is smooth at every size on its way */
static void grown(lv_layer_t *l, char c, float x, float y, float size, lv_color_t ink_, lv_opa_t opa) {
    const lv_font_t *const f = STY_TYPING_POP_FONT, *const own_ = STY_TYPING_FONT; const float k = size * lv_font_get_line_height(own_) / lv_font_get_line_height(f); lv_font_glyph_dsc_t g, s; if (l->color_format != LV_COLOR_FORMAT_RGB565 || !lv_font_get_glyph_dsc(f, &g, (uint8_t)c, 0) || !lv_font_get_glyph_dsc(own_, &s, (uint8_t)c, 0)) return;
    const int h = lv_font_get_line_height(own_); const float X = LCD_R + PX(x) - s.adv_w / 2.0f + s.ofs_x + s.box_w / 2.0f, Y = lrintf(LCD_R + PX(y) - h / 2.0f) + h - own_->base_line - s.ofs_y - s.box_h / 2.0f, left = X - g.box_w * k / 2, top = Y - g.box_h * k / 2;
    const lv_area_t a = { (int)floorf(left), (int)floorf(top), (int)ceilf(left + g.box_w * k), (int)ceilf(top + g.box_h * k) }; lv_area_t v; if (!lv_area_intersect(&v, &a, &l->_clip_area)) return;
    lv_draw_buf_t *const b = lv_draw_buf_create(g.box_w, g.box_h, LV_COLOR_FORMAT_A8, 0); if (!b) return; const lv_draw_buf_t *const got = lv_font_get_glyph_bitmap(&g, b); const uint16_t ink = lv_color_to_u16(ink_); const int st = got ? got->header.stride : 0;
    for (int py = v.y1; got && py <= v.y2; py++) for (int px = v.x1; px <= v.x2; px++) {
        int sum = 0; for (int q = 0; q < 16; q++) { const int gx = (int)floorf((px + (q % 4 + .5f) / 4 - left) / k), gy = (int)floorf((py + (q / 4 + .5f) / 4 - top) / k); if (gx >= 0 && gx < g.box_w && gy >= 0 && gy < g.box_h) sum += got->data[gy * st + gx]; }
        if (sum) { uint16_t *const p = pixel(l, px, py); *p = lv_color_16_16_mix(ink, *p, (uint8_t)(sum / 16 * opa / 255)); }
    }
    lv_draw_buf_destroy(b);
}
static void draw(lv_event_t *e) {
    const own *w = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); const lv_opa_t pale = (lv_opa_t)(255 * STY_TYPING_HELD); const float keys = 1 - 2.2f * w->pad;
    const lv_color_t paper = w->k.paper, ink = keys < 1 ? lv_color_mix(w->k.ink, paper, (uint8_t)(255 * LV_MAX(0.0f, keys))) : w->k.ink;   /* the keys fade while the circle comes up over them, and the rows of the text make place for the larger ones */
    if (w->said) { heard(l, w); return; }
#define OPA(i) (w->held == (i) ? pale : LV_OPA_COVER)
    if (w->pad > 0 && w->pad < 1) { own q = *w; q.k.ink = lv_color_mix(w->k.ink, paper, (uint8_t)(255 * LV_MIN(1.0f, 2.2f * fabsf(w->pad - .5f)))); text(l, &q); } else text(l, w);
    if (keys <= 0) return;
    for (int i = 0; i < LETTERS; i++) {
        const key *q = &w->keys[i]; const bool lit = w->held == i; const char t[2] = { sign_of(w, i) }; const lv_opa_t opa = (lv_opa_t)(255 * w->tint[i]);
        if (fabsf(w->size[i] - 1) > .01f) grown(l, t[0], q->x, q->y, LV_MAX(w->size[i], lit ? STY_TYPING_LIT_PX / STY_TYPING_PX : 0), ink, opa); else write(l, t, lit ? STY_TYPING_LIT_FONT : STY_TYPING_FONT, q->x, q->y, q->w + 12, LV_TEXT_ALIGN_CENTER, ink, opa);
    }
    const key *const c = &w->keys[K_CLEAR], *const y = &w->keys[K_LOOK], *const m = &w->keys[K_SPEAK]; if (w->len) cross(l, c, ink, OPA(K_CLEAR)); else if (goes_up(w)) sign(l, SIGN_UP, c->x, c->y, STY_TYPING_SIDE_PX, ink, OPA(K_CLEAR));
    if (beside(w, K_SPEAK)) sign(l, SIGN_SPEAK, m->x, m->y, STY_TYPING_SIDE_PX, ink, OPA(K_SPEAK)); if (beside(w, K_LOOK)) sign(l, w->hidden ? SIGN_HIDE : SIGN_LOOK, y->x, y->y, STY_TYPING_SIDE_PX, ink, OPA(K_LOOK)); const key *r = &w->keys[K_ERASE]; sign(l, SIGN_ERASE, r->x, r->y, STY_TYPING_SIDE_PX, ink, OPA(K_ERASE));
    if (w->k.fits || w->others) for (int i = 0; i < 3; i++) {
        const key *q = &w->keys[K_CHIP + i]; if (!i && w->note) write(l, w->says, STY_TYPING_CHIP_FONT, q->x, q->y, STY_TYPING_CHIP_W, LV_TEXT_ALIGN_CENTER, ink, LV_OPA_COVER); if (q->w <= 0) continue; const bool all = w->k.fits && lists(w);   /* a word, or the way to all of them */
        box(l, q->x, q->y, q->w, q->h, q->r, ink, all ? (lv_opa_t)(255 * STY_TYPING_CHIP_PALE) : OPA(K_CHIP + i)); write(l, all ? w->says : w->words[i + w->own], STY_TYPING_CHIP_FONT, q->x, q->y, q->w + 8, LV_TEXT_ALIGN_CENTER, all ? ink : paper, all ? OPA(K_CHIP + i) : LV_OPA_COVER);
    }
    if (!w->k.fits) {
        const key *s = &w->keys[K_SHIFT], *m = &w->keys[K_MORE], *b = &w->keys[K_SPACE]; const bool letters = w->layer == L_LETTERS, on = letters && w->up;
        if (!w->others) write(l, MENU_KEYBOARD_SPACE, STY_TYPING_SPACE_FONT, b->x, b->y, b->w, LV_TEXT_ALIGN_CENTER, ink, OPA(K_SPACE)); if (!w->k.keyed && !w->others) points(l, b, ink, OPA(K_SPACE));   /* a large text is moved in on the pad under the keys */
        if (w->k.keyed && !w->others) { const key *g = &w->keys[K_GO]; const bool can = ready(w) && !w->said; box(l, g->x, g->y, g->w, g->h, g->r, ink, can ? OPA(K_GO) : (lv_opa_t)(255 * STY_TYPING_CHIP_PALE)); write(l, w->k.word ? w->k.word : W_COMMON_NEXT, STY_TYPING_SPACE_FONT, g->x, g->y, g->w, LV_TEXT_ALIGN_CENTER, can ? paper : ink, can ? LV_OPA_COVER : (lv_opa_t)(255 * STY_TYPING_HINT)); }
        if (w->others) { } else if (letters) { sign(l, SIGN_SHIFT, s->x, s->y - (w->up == 2 ? 3 : 0), STY_TYPING_SIDE_PX, ink, on && w->held != K_SHIFT ? LV_OPA_COVER : (lv_opa_t)(255 * STY_TYPING_HINT)); if (w->up == 2) box(l, s->x, s->y + 13, 14, 2, 1, ink, LV_OPA_COVER); }
        else write(l, MARKS[w->layer == L_NUMBERS ? L_SIGNS : L_NUMBERS], STY_TYPING_MARK_FONT, s->x, s->y, 50, LV_TEXT_ALIGN_CENTER, ink, OPA(K_SHIFT));
        const lv_font_t *const f = STY_TYPING_FONT; const float feet = lrintf(LCD_R + PX(m->y) - f->line_height / 2.0f) + f->line_height - f->base_line; sized(l, MARKS[letters ? L_NUMBERS : L_LETTERS], STY_TYPING_MORE_FONT, m->x, feet, ink, OPA(K_MORE));
    }
    const int i = w->held >= 0 && w->held < LETTERS ? w->held : w->held < 0 ? w->pop : NONE; if (i == NONE) return;   /* over the finger */
    const int32_t left = w->held >= 0 ? STY_TYPING_POP_FADE_MS : STY_TYPING_POP_MS - (int32_t)lv_tick_elaps(w->last_t); const lv_opa_t opa = (lv_opa_t)(255 * LV_CLAMP(0, left, STY_TYPING_POP_FADE_MS) / STY_TYPING_POP_FADE_MS);
    const char t[2] = { w->held >= 0 ? sign_of(w, i) : w->pop_c }; const tile q = tile_at(&w->keys[i]); tile_draw(l, &q, ink, opa); write(l, t, STY_TYPING_POP_FONT, q.x, q.y, STY_TYPING_POP_W + 20, LV_TEXT_ALIGN_CENTER, paper, opa);
#undef OPA
}

/* ---------- typing ---------- */
static void old_rows(lv_obj_t *o, const own *w);
static void old_text(lv_obj_t *o) { const own *const w = lv_obj_get_user_data(o); if (large(w)) { old_rows(o, w); return; } const float top = ROW_Y[0] - 14, foot = LV_MAX(ROW_Y[2] + 14, rows_foot(w)); const lv_area_t a = box_at(0, (top + foot) / 2, 2 * STY_TYPING_ROWS_W, foot - top); lv_obj_invalidate_area(o, &a); }
static void old_rows(lv_obj_t *o, const own *w) { if (!large(w)) { old_text(o); return; } const float a = LV_MIN(rows_top(w), STY_SCROLL_TEXT_PAD_MID - STY_SCROLL_TEXT_PAD_HALF - 6), b = rows_foot(w) + STY_TYPING_HEAR_STEP; const lv_area_t old = box_at(0, (a + b) / 2, STY_TYPING_HEAR_W + 32, b - a); lv_obj_invalidate_area(o, &old); }
/* Let go, the rows glide on and come to rest on a whole one */
static void roll_stop(own *w) { if (w->rolls) lv_timer_delete(w->rolls); w->rolls = NULL; w->speed = 0; w->glides = false; }
static void roll_tick(lv_timer_t *t) {
    lv_obj_t *const o = lv_timer_get_user_data(t); own *const w = lv_obj_get_user_data(o); const float dt = LV_MIN(50, lv_tick_elaps(w->roll_t)) / 1000.0f; if (dt <= 0) return; w->roll_t = lv_tick_get(); const float was = w->roll;
    if (w->glides) { const float d = w->goal - was; roll_to(w, fabsf(d) < .02f ? w->goal : was + d * (1 - expf(-STY_SCROLL_TEXT_GLIDE * dt))); if (w->roll == w->goal || w->roll == was) roll_stop(w); old_rows(o, w); return; } w->speed *= expf(-STY_TYPING_ROLL_SLOWS * dt);
    const float left = lrintf(w->roll) - w->roll; if (fabsf(w->speed) < 1) { w->speed = 0; roll_to(w, fabsf(left) < .02f ? lrintf(w->roll) : w->roll + left * LV_MIN(1.0f, dt * 1000 / STY_TYPING_ROLL_RESTS)); } else roll_to(w, w->roll + w->speed * dt);
    if (w->said && w->roll >= most_roll(w)) w->away = false; if (w->roll != was) old_rows(o, w); else if (w->roll == lrintf(w->roll)) roll_stop(w); else w->speed = 0;
}
static void follow(lv_obj_t *o, own *w) {                   /* it turns to the row of the next letter, unless a finger is on it or took it elsewhere */
    if (w->roll == w->goal || w->away || w->does == T_TEXT || w->does == T_ROLL) return; roll_stop(w); w->glides = true; w->roll_t = lv_tick_get(); w->rolls = lv_timer_create(roll_tick, 16, o);
}
static void old_key(lv_obj_t *o, const own *w, int i) {      /* that key, and its letter over the finger, have to be drawn again */
    if (i < 0) return; const key *q = &w->keys[i]; lv_area_t a = box_at(q->x, q->y, q->w + 12, q->h + 4); lv_obj_invalidate_area(o, &a); if (i >= LETTERS) return;
    const tile t = tile_at(q); a = tile_area(&t); lv_obj_invalidate_area(o, &a);
}
/* What stands there only for a while: the letter over the finger, the one of a password that can be read, the tip */
static void fade_tick(lv_timer_t *t) {
    lv_obj_t *o = lv_timer_get_user_data(t); own *w = lv_obj_get_user_data(o); static const uint32_t tip[2] = STY_TYPING_TIP; const uint32_t gone = lv_tick_elaps(w->last_t); bool old = false;
    if (w->tip_t && lv_tick_elaps(w->tip_t) >= tip[1]) { w->tip_t = 0; old = true; }
    if (w->wrong_t) { static const float W[3] = STY_TYPING_WRONG; if (lv_tick_elaps(w->wrong_t) >= W[1]) w->wrong_t = 0; old = true; }
    if (w->pop >= 0 && gone >= STY_TYPING_POP_MS - STY_TYPING_POP_FADE_MS) { old_key(o, w, w->pop); if (gone >= STY_TYPING_POP_MS) w->pop = NONE; }
    if (w->last >= 0 && gone >= STY_TYPING_READ_MS) { w->last = -1; wrap(w); follow(o, w); old = true; }
    if (old) old_text(o); if (!w->tip_t && !w->wrong_t && w->pop < 0 && w->last < 0) { lv_timer_delete(t); w->fades = NULL; }
}
static void pop_gone(lv_obj_t *o, own *w) { if (w->pop < 0) return; const int i = w->pop; w->pop = NONE; old_key(o, w, i); }
static void fades(lv_obj_t *o, own *w) { if (!w->fades) w->fades = lv_timer_create(fade_tick, 33, o); }
static void caret_stays(own *w) { w->blink = false; lv_timer_reset(w->caret); }
static void caret_tick(lv_timer_t *t) { lv_obj_t *o = lv_timer_get_user_data(t); own *w = lv_obj_get_user_data(o); if (!w->len || w->said || lv_screen_active() != lv_obj_get_screen(o)) return; w->blink = !w->blink; old_text(o); }
static bool goes(own *w) {                                   /* the picked word is taken out of the text. false: there is none */
    const int a = from_of(w), n = w->at - a; char *const t = w->k.text; w->mark = -1; if (!n) return false; memmove(t + a, t + w->at, w->len - w->at + 1); memset(t + w->len - n + 1, 0, n); w->at = a; w->len -= n; return true;
}
static void put(own *w, char c) { char *t = w->k.text; if (w->len + 1 >= (int)w->k.room) return; memmove(t + w->at + 1, t + w->at, w->len - w->at + 1); t[w->at++] = c; }
void keyboard_swipe_from(lv_obj_t *o); void keyboard_swipe(lv_obj_t *o, float x, float y); void keyboard_pick(lv_obj_t *o, int from, int to);
static void hold(lv_obj_t *o, own *w, int i) { if (w->held == i) return; old_key(o, w, w->held); w->held = i; old_key(o, w, i); }
static void turns(void *o, int32_t v) { own *w = lv_obj_get_user_data(o); w->turn = v / 256.0f; old_key(o, w, w->pop); place(w); old_key(o, w, w->pop); const lv_area_t a = box_at(0, STY_TYPING_ROW_Y + STY_TYPING_H, 2 * LCD_R, 3 * STY_TYPING_H); lv_obj_invalidate_area(o, &a); }
static void aim_again(lv_obj_t *o, own *w, bool now) {       /* after each letter */
    memcpy(w->from_size, w->size, sizeof w->size); memcpy(w->from_tint, w->tint, sizeof w->tint); aim(w); grow(w); lv_anim_delete(o, turns); if (now || !w->k.moves || (!memcmp(w->from_size, w->to_size, sizeof w->size) && !memcmp(w->from_tint, w->to_tint, sizeof w->tint))) { w->turn = 1; place(w); return; } w->turn = 0; place(w);
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, turns); lv_anim_set_values(&a, 0, 256); lv_anim_set_duration(&a, STY_TYPING_GROW_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_start(&a);
}
static void changed(lv_obj_t *o, own *w, bool all) {         /* what stands there is another text now */
    roll_stop(w); w->away = false;
    const int len = w->len; const bool was = ready(w); wrap(w); follow(o, w); look_up(w); aim_again(o, w, false); caret_stays(w); if (all || w->k.fits || w->k.alike || !len != !w->len) lv_obj_invalidate(o); else old_text(o); if (w->k.ready && (w->k.had || was != ready(w))) w->k.ready(ready(w)); if (w->k.pulls) w->k.pulls(pulls(w));
}
static void press(lv_obj_t *o, own *w, int i) {              /* what a key does */
    const uint8_t layer = w->layer, up = w->up; pop_gone(o, w); w->last = -1;
    if (i <= K_SPACE) { static const int tip[2] = STY_TYPING_TIP; const char c = i == K_SPACE ? ' ' : sign_of(w, i); goes(w); const bool full = w->len + 1 >= (int)w->k.room; if (full) { if (!w->k.fits) { w->notes = NULL; w->full = true; w->tip_t = lv_tick_get() | 1; fades(o, w); } } else put(w, c); if (i != K_SPACE) { w->last_t = lv_tick_get(); w->pop = (int8_t)i; w->pop_c = c; if (w->hidden && !full) w->last = w->at - 1; fades(o, w); } if (w->k.tip && !w->tip && !full && w->k.slid && w->len + 1 >= tip[0]) { w->tip = true; w->full = false; w->notes = NULL; w->tip_t = lv_tick_get() | 1; fades(o, w); } if (i == K_SPACE && layer != L_LETTERS) { w->layer = L_LETTERS; w->up = 0; } else if (i != K_SPACE && w->up == 1) w->up = 0; }
    else if (i == K_ERASE) { if (goes(w)) { } else if (w->at) { memmove(w->k.text + w->at - 1, w->k.text + w->at, w->len - w->at + 1); w->at--; } else if (goes_up(w)) { if (!w->again) w->k.turn(w->k.place() - 1); return; } }
    else if (i == K_MORE) { w->layer = layer == L_LETTERS ? L_NUMBERS : L_LETTERS; w->up = 0; }
    else if (i == K_SHIFT) { if (layer != L_LETTERS) w->layer = layer == L_NUMBERS ? L_SIGNS : L_NUMBERS; else { w->up = up == 2 ? 0 : up && lv_tick_elaps(w->up_t) < STY_TYPING_TWICE_MS ? 2 : up ? 0 : 1; w->up_t = lv_tick_get(); } }
    else if (i == K_SPEAK) { w->k.speak(); return; }
    else if (i == K_CLEAR && goes_up(w)) { w->k.turn(w->k.place() - 1); return; }   /* nothing is taken away by it */
    else if (i == K_CLEAR) { memset(w->k.text, 0, w->k.room); w->at = 0; w->mark = -1; w->tip_t = 0; }
    else if (i == K_GO) { keyboard_go(o); return; }
    else if (i == K_LOOK) { w->hidden = !w->hidden; w->away = false; changed(o, w, true); return; }
    else if (w->others) {                                    /* that one it was: it takes the place of the picked word, and the caret stands behind it */
        char b[KEYBOARD_WORD]; strlcpy(b, w->words[i - K_CHIP], sizeof b); if (w->len - (w->at - w->mark) + (int)strlen(b) + 1 > (int)w->k.room) return; w->k.took(w->k.text, w->mark, w->at, i - K_CHIP); goes(w); for (const char *q = b; *q; q++) { wrap(w); put(w, *q); }
    }
    else { if (lists(w)) w->k.list(); else w->k.take(w->words[i - K_CHIP + w->own]); return; }   /* a chip */
    changed(o, w, w->layer != layer || w->up != up);
    if (i < K_SPACE && w->k.fits && w->k.take && w->fit == 1) w->k.take(w->words[0]);   /* only one word begins like that: it is taken at once */
}
static void again_stop(own *w) { if (w->again) lv_timer_delete(w->again); w->again = NULL; }
static void again_tick(lv_timer_t *t) { static const uint16_t ms[2] = STY_TYPING_AGAIN; lv_obj_t *o = lv_timer_get_user_data(t); lv_timer_set_period(t, ms[1]); press(o, lv_obj_get_user_data(o), K_ERASE); }
static void caret_to(lv_obj_t *o, own *w, int at) { at = LV_CLAMP(0, at, w->len); if (at == w->at && !w->away && w->mark < 0) return; w->mark = -1; w->away = false; w->at = at; wrap(w); follow(o, w); if (w->others) { look_up(w); lv_obj_invalidate(o); } aim_again(o, w, false); caret_stays(w); old_text(o); }
static bool tapped(lv_obj_t *o, own *w) {                    /* a tap on a word that others sound like picks it; once more, and the caret stands there */
    if (!w->k.alike) return false; const char *const t = w->k.text; int a = w->at, b = w->at; while (a && !isspace((unsigned char)t[a - 1])) a--; while (t[b] && !isspace((unsigned char)t[b])) b++; while (a < b && ispunct((unsigned char)t[a])) a++; while (b > a && ispunct((unsigned char)t[b - 1])) b--;
    if (a >= b || a == w->was || !w->k.alike(t, a, b, 0)) return false; keyboard_pick(o, a, b); return true;
}
static void touch(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); own *w = lv_event_get_user_data(e); const lv_event_code_t c = lv_event_get_code(e); if (c == LV_EVENT_DELETE) { again_stop(w); roll_stop(w); if (w->fades) lv_timer_delete(w->fades); lv_anim_delete(o, turns); lv_timer_delete(w->caret); if (w->said) { lv_memzero(w->said, w->k.room + KEYBOARD_TAIL + 2); lv_free(w->said); } lv_memzero(w, sizeof *w); lv_free(w); return; }
    lv_indev_t *in = lv_indev_active(); if (!in) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = (p.x - LCD_R) / SCALE, y = (p.y - LCD_R) / SCALE; static const uint16_t ms[2] = STY_TYPING_AGAIN; static const float slide[2] = STY_TYPING_SLIDE; static int first = NONE;
    if (c == LV_EVENT_PRESSED) {
        roll_stop(w); w->line = -1; w->from = x; w->from_y = y; w->roll0 = w->roll; w->roll_t = lv_tick_get(); w->moved = false; if (w->said) { w->does = most_roll(w) && y < rows_foot(w) ? T_ROLL : T_NOTHING; return; } again_stop(w); pop_gone(o, w); w->at0 = w->at; w->was = w->mark; w->slides = false;
        if (w->pad > 0) { w->does = T_NOTHING; return; }
        if (w->k.had && w->k.turn && w->k.place && had_n(w) && y < STY_TYPING_ROW_Y - STY_TYPING_H / 2 && fabsf(x) < 88) { w->does = T_STRIP; w->pad_y = y; return; }   /* the rows over the keys turn under a finger */
        if (most_roll(w) && !w->k.fits && fabsf(x) < STY_TYPING_TOUCH && y < rows_foot(w)) { w->does = T_ROLL; return; }
        if (w->len && !w->k.fits && fabsf(x) < STY_TYPING_TOUCH && y < row_y(w, w->rows - 1) + 13) { w->does = T_TEXT; w->line = -1; caret_to(o, w, letter_at(w, x, y)); return; }
        first = key_at(w, x, y); w->does = first == NONE ? T_NOTHING : first < LETTERS ? T_LETTERS : first == K_SPACE ? T_SPACE : T_KEY; hold(o, w, first); if (first == K_ERASE) { press(o, w, K_ERASE); w->again = lv_timer_create(again_tick, ms[0], o); } return;
    }
    if (w->does == T_NOTHING) return; const bool lost = c == LV_EVENT_PRESS_LOST;
    if (w->does == T_ROLL) {                                 /* up and down moves the rows; sideways or a tap, the place of the next letter */
        const float step = view(w).step; if (!w->moved && c == LV_EVENT_PRESSING) { if (!w->said && fabsf(x - w->from) > STY_TYPING_ROLL_FROM && fabsf(x - w->from) > fabsf(y - w->from_y)) { w->line = row_at(w, w->from_y); w->does = T_TEXT; w->slides = true; caret_to(o, w, letter_at(w, x, y)); return; } if (fabsf(y - w->from_y) < STY_TYPING_ROLL_FROM) return; w->moved = w->away = true; w->from_y += y < w->from_y ? -STY_TYPING_ROLL_FROM : STY_TYPING_ROLL_FROM; w->tip_t = 0; }
        if (w->moved && c == LV_EVENT_PRESSING) { const float was = w->roll; const uint32_t ms = lv_tick_elaps(w->roll_t); roll_to(w, w->roll0 - (y - w->from_y) / step); if (w->roll != was ? ms : ms > 80) { w->speed += ((w->roll - was) * 1000 / ms - w->speed) * LV_MIN(1.0f, ms / 80.0f); w->roll_t = lv_tick_get(); } if (w->roll != was) old_rows(o, w); return; }
        w->does = T_NOTHING; if (w->moved) { w->roll_t = lv_tick_get(); if (!w->rolls) w->rolls = lv_timer_create(roll_tick, 16, o); } else if (!lost && !w->said) { w->line = -1; caret_to(o, w, letter_at(w, x, y)); if (!tapped(o, w)) follow(o, w); } return;
    }
    if (w->does == T_STRIP) { if (c != LV_EVENT_PRESSING) { w->does = T_NOTHING; keyboard_swipe_from(o); return; } if (!w->moved) { if (fabsf(y - w->from_y) < STY_TYPING_ROLL_FROM) return; w->moved = true; w->pad_y = y; } keyboard_swipe(o, 0, y - w->pad_y); w->pad_y = y; return; }
    if (w->does == T_TEXT) { if (c == LV_EVENT_PRESSING) { if (hypotf(x - w->from, y - w->from_y) > STY_TYPING_ROLL_FROM) w->slides = true; if (w->slides) caret_to(o, w, letter_at(w, x, y)); } else { w->does = T_NOTHING; if (lost || w->slides || !tapped(o, w)) follow(o, w); } return; }
    if (w->does == T_PAD) {                                  /* the space bar is held: the finger moves the place, faster the faster it goes, until it lets go */
        static const float fast[3] = STY_TYPING_PAD_FAST; if (c != LV_EVENT_PRESSING) { w->does = T_NOTHING; if (w->k.holds) w->k.holds(false); return; }
        const uint32_t ms = lv_tick_elaps(w->roll_t); if (!ms) return; const float mx = x - w->pad_x, my = y - w->pad_y, much = 1 + (fast[2] - 1) * LV_CLAMP(0.0f, (hypotf(mx, my) * 1000 / ms - fast[0]) / (fast[1] - fast[0]), 1.0f); w->pad_x = x; w->pad_y = y; w->roll_t = lv_tick_get(); keyboard_swipe(o, mx * much, my * LV_MIN(much, 1.4f)); return;
    }
    if (w->does == T_SPACE && !w->moved && !lost && c == LV_EVENT_PRESSING && w->k.holds && w->len && lv_tick_elaps(w->roll_t) >= STY_TYPING_PAD_HOLD_MS) {   /* held still: the pad, for every direction */
        w->tip_t = 0; if (w->k.slid) { w->k.slid(); w->k.slid = NULL; old_text(o); } hold(o, w, NONE); w->does = T_PAD; w->pad_x = x; w->pad_y = y; w->roll_t = lv_tick_get(); w->k.holds(true); keyboard_swipe_from(o); return;
    }
    if (w->does == T_SPACE && w->len && !lost) { if (!w->moved && fabsf(x - w->from) > slide[0]) { w->moved = true; w->tip_t = 0; if (w->k.slid) { w->k.slid(); w->k.slid = NULL; old_text(o); } } if (w->moved) caret_to(o, w, w->at0 + (int)lrintf((x - w->from) / slide[1])); }
    const int now = lost || w->moved ? NONE : w->does == T_LETTERS ? nearest(w, x, y, 0, LETTERS) : nearest(w, x, y, first, first + 1); if (c == LV_EVENT_PRESSING) { hold(o, w, w->moved ? K_SPACE : now); if (now == NONE) again_stop(w); return; }
    again_stop(w); w->does = T_NOTHING; hold(o, w, NONE); if (now != NONE && now != K_ERASE) press(o, w, now);
}
/* ---------- the circle at the foot pulled up over the keys ---------- */
void keyboard_pad(lv_obj_t *o, float up) {
    own *w = lv_obj_get_user_data(o); if (w->said || w->k.fits || up == w->pad) return; const bool was = large(w); if (!w->pad) { again_stop(w); pop_gone(o, w); hold(o, w, NONE); if (w->does != T_PAD) w->does = T_NOTHING; w->tip_t = 0; w->last = -1; } w->pad = up; lv_obj_invalidate(o); if (was == large(w)) return;
    roll_stop(w); w->away = false; wrap(w); w->roll = w->goal; caret_stays(w);   /* the place of the next letter in the middle of what can be seen */
}
void keyboard_swipe_from(lv_obj_t *o) { own *w = lv_obj_get_user_data(o); if (w->k.had) { const bool turned = w->turns; if (turned) { const int last = last_place(w), to = w->pick - (w->go_y < 0 ? -1 : 1); if (fabsf(w->go_y) > STY_TYPING_HAD_STRIP / 2.0f && to >= 0 && to <= last) w->pick = to; }   /* more than half way to the next one: that one */
    w->turns = false; w->go_x = w->go_y = 0; if (turned) lv_obj_invalidate(o); if (turned && w->k.turn && w->pick != w->k.place()) w->k.turn(w->pick); return; }   /* let go: the place that came to the middle is the one that is typed */ const int r = row_now(w); roll_stop(w); w->go_x = w->go_y = 0; w->wish = letter_x(w, r, w->at); }
void keyboard_swipe(lv_obj_t *o, float x, float y) {
    own *w = lv_obj_get_user_data(o); int at = w->at;
    if (w->k.had) {                                          /* a word up or down, as far as there are any */
        if (!w->turns) { if (!w->k.place || !w->k.turn || !had_n(w)) return; w->turns = true; w->pick = w->k.place(); w->go_y = 0; }   /* the keys are there: the rows over them turn, and the place being typed is one of them */
        const int last = last_place(w); const float row = STY_TYPING_HAD_STRIP; w->go_y += y; while (fabsf(w->go_y) >= row) { const int s = w->go_y < 0 ? -1 : 1; if (w->pick - s < 0 || w->pick - s > last) break; w->pick -= s; w->go_y -= s * row; }
        if (w->pick <= 0) w->go_y = LV_MIN(w->go_y, .35f * row); if (w->pick >= last) w->go_y = LV_MAX(w->go_y, -.35f * row); lv_obj_invalidate(o); return;
    }
    w->go_x += x; w->go_y += y;
    while (fabsf(w->go_y) >= STY_TYPING_PAD_ROW) {           /* a row up or down, as straight as its letters allow */
        const int s = w->go_y < 0 ? -1 : 1, r = row_now(w) + s; w->go_y -= s * STY_TYPING_PAD_ROW; w->go_x *= .5f; at = r < 0 ? 0 : r >= w->rows ? w->len : letter_in(w, r, w->wish); caret_to(o, w, at);
    }
    while (fabsf(w->go_x) >= STY_TYPING_PAD_LETTER) {        /* a letter, and on into the next row at the end of one */
        const int s = w->go_x < 0 ? -1 : 1; w->go_x -= s * STY_TYPING_PAD_LETTER; w->go_y *= .8f; caret_to(o, w, w->at + s); const int r = row_now(w); w->wish = letter_x(w, r, w->at);
    }
}
/* ---------- spoken in place of typed ---------- */
static bool gap(const char *t, int at) { return at > 0 && t[at - 1] != ' ' && t[at - 1] != '\n'; }
static void saying(lv_obj_t *o, own *w) {                    /* the text with the unsure words in their place */
    const char *const t = w->k.text, *const q = w->tail; const int p = w->put, n = (int)strlen(q), a = n && gap(t, p), b = n && t[p + w->over] && t[p + w->over] != ' ' && !w->over; const char *const rest = t + p + (n ? w->over : 0); char *s = w->said; memcpy(s, t, p); s += p; if (a) *s++ = ' '; memcpy(s, q, n); s += n; if (b) *s++ = ' '; strcpy(s, rest);
    w->unsure[0] = p; w->unsure[1] = p + a + n; w->at = p + a + n; wrap(w); follow(o, w); old_rows(o, w);
}
bool keyboard_hears(lv_obj_t *o, const char *title) {
    own *w = lv_obj_get_user_data(o); const bool on = title != NULL; w->hears = title; if (on && w->said) lv_obj_invalidate(o); if (on == (w->said != NULL)) return true; again_stop(w); pop_gone(o, w); w->held = w->last = NONE; w->does = T_NOTHING; w->tip_t = 0; roll_stop(w); w->away = false;
    if (on) { char *const s = lv_malloc_zeroed(w->k.room + KEYBOARD_TAIL + 2); if (!s) return false; w->said = s; w->put = from_of(w); w->over = w->at - w->put; w->tail[0] = 0; saying(o, w); lv_obj_invalidate(o); if (w->k.ready) w->k.ready(true); if (w->k.pulls) w->k.pulls(false); return true; }
    lv_memzero(w->said, w->k.room + KEYBOARD_TAIL + 2); lv_free(w->said); w->said = NULL; lv_memzero(w->tail, sizeof w->tail); w->at = w->put + w->over; w->mark = w->over ? w->put : -1; w->over = 0; w->layer = L_LETTERS; w->up = 0; changed(o, w, true); if (w->k.ready) w->k.ready(ready(w)); if (w->k.pulls) w->k.pulls(pulls(w)); return true;
}
bool keyboard_heard(lv_obj_t *o, const char *sure, const char *unsure) {
    own *w = lv_obj_get_user_data(o); if (!w->said) return false; char *const t = w->k.text; bool all = true;
    for (const char *q = sure; *q;) {                        /* word by word, as long as there is room */
        while (*q == ' ') q++; const int n = (int)strcspn(q, " "), p = w->put; if (!n) break; const bool in = w->over; if (in) { memmove(t + p, t + p + w->over, strlen(t + p + w->over) + 1); w->over = 0; } const int had = (int)strlen(t), a = gap(t, p), b = !in && t[p] && t[p] != ' ' && !ispunct((unsigned char)t[p]); if (had + n + a + b + 1 > (int)w->k.room) { all = false; break; }
        memmove(t + p + a + n + b, t + p, had - p + 1); if (a) t[p] = ' '; memcpy(t + p + a, q, n); if (b) t[p + a + n] = ' '; w->put = p + a + n; q += n;
    }
    strlcpy(w->tail, all ? unsure : "", sizeof w->tail); saying(o, w); return all;
}
int keyboard_where(lv_obj_t *o) { const own *w = lv_obj_get_user_data(o); return w->said ? w->put + w->over : w->at; }
int keyboard_from(lv_obj_t *o) { const own *w = lv_obj_get_user_data(o); return w->said ? w->put : from_of(w); }
void keyboard_wrong(lv_obj_t *o, const char *what) { own *w = lv_obj_get_user_data(o); w->wrong_t = lv_tick_get() | 1; keyboard_says(o, what); }
void keyboard_says(lv_obj_t *o, const char *what) { own *w = lv_obj_get_user_data(o); w->notes = what; w->full = true; w->tip_t = lv_tick_get() | 1; fades(o, w); old_text(o); }
void keyboard_go(lv_obj_t *o) { own *w = lv_obj_get_user_data(o); if (w->k.had) { w->k.done(); return; } if (!ready(w) || w->said) return; if (w->k.fits) w->k.take(w->words[0]); else w->k.done(); }
void keyboard_again(lv_obj_t *o, const char *title) { own *w = lv_obj_get_user_data(o); w->k.title = title; w->mark = -1; w->at = (int)strlen(w->k.text); changed(o, w, true); }
void keyboard_pick(lv_obj_t *o, int from, int to) { own *w = lv_obj_get_user_data(o); w->at = to; w->mark = from < to ? from : -1; changed(o, w, true); }
void keyboard_at(lv_obj_t *o, int letter) { keyboard_pick(o, letter, letter); }
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k) {
    own *w = lv_malloc_zeroed(sizeof *w); if (!w) return NULL; w->k = *k; w->held = w->pop = NONE; w->last = w->mark = w->line = -1; w->hidden = k->hides; w->at = (int)strlen(k->text); lay(w); wrap(w); look_up(w);
    lv_obj_t *o = lv_obj_create(screen); lv_obj_remove_style_all(o); lv_obj_set_user_data(o, w); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_set_pos(o, 0, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); aim_again(o, w, true);
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, w); static const lv_event_code_t when[5] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_DELETE }; for (int i = 0; i < 5; i++) lv_obj_add_event_cb(o, touch, when[i], w);
    w->caret = lv_timer_create(caret_tick, STY_TYPING_BLINK_MS, o); if (k->ready) k->ready(ready(w)); if (k->pulls) k->pulls(pulls(w)); return o;
}
