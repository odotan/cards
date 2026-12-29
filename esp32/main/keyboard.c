/* keyboard.c: see keyboard.h. */
#include <ctype.h>
#include <math.h>
#include <string.h>
#include "keyboard.h"
#include "src/misc/lv_area_private.h"
#include "boards.h"
#include "menu_defaults.h"
#include "signs.h"
#include "styles_defaults.h"
#define LETTERS 26
#define LCD_R 180
#define SCALE (LCD_R / 180.0f)
#define PX(v) ((v) * SCALE)
enum { K_SPACE = LETTERS, K_SHIFT, K_ERASE, K_MORE, K_OK, KEYS, NONE = -1 };
enum { L_LETTERS, L_NUMBERS, L_SIGNS };
typedef struct { float x, y, w, h, r; } key;                 /* from the middle of the glass, in px of 360; w, h: its face */
typedef struct {
    keyboard k; key keys[KEYS]; char text[STY_TYPING_MOST + 1]; int len, held; uint8_t layer, up; bool ticked, slides, blink;   /* up: 1 for the next letter, 2 until it is tapped again; ticked: the line is done, and the next letter begins a new one */
    uint32_t up_t; lv_timer_t *again, *caret;
} own;
static const char *const LAYERS[] = STY_TYPING_LAYERS, *const MARKS[] = STY_TYPING_MARKS;

static void lay(own *w) {
    static const uint8_t rows[] = STY_TYPING_ROWS; static const float top[2] = STY_TYPING_TOP, space[3] = STY_TYPING_SPACE, ok[3] = STY_TYPING_OK; int n = 0; const float fw = STY_TYPING_W - STY_TYPING_GAP_X, fh = STY_TYPING_H - STY_TYPING_GAP_Y, y3 = STY_TYPING_ROW_Y + 2 * STY_TYPING_H;
    for (int i = 0; i < 2; i++) w->keys[n++] = (key){ i ? top[0] : -top[0], top[1], fw, fh, STY_TYPING_RADIUS };
    for (int j = 0; j < 3; j++) for (int i = 0; i < rows[j]; i++) w->keys[n++] = (key){ (i - (rows[j] - 1) / 2.0f) * STY_TYPING_W, STY_TYPING_ROW_Y + j * STY_TYPING_H, fw, fh, STY_TYPING_RADIUS };
    w->keys[K_SPACE] = (key){ 0, STY_TYPING_FOOT_Y, space[0], space[1], space[2] }; w->keys[K_MORE] = (key){ STY_TYPING_MORE_X, STY_TYPING_FOOT_Y, STY_TYPING_MORE_W, space[1], STY_TYPING_RADIUS };
    w->keys[K_SHIFT] = (key){ -STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, fh, STY_TYPING_RADIUS }; w->keys[K_ERASE] = (key){ STY_TYPING_SIDE_X, y3, STY_TYPING_SIDE_W, fh, STY_TYPING_RADIUS }; w->keys[K_OK] = (key){ ok[0], ok[1], 2 * ok[2], 2 * ok[2], ok[2] };
}
static int nearest(const own *w, float x, float y, int from, int to) {
    int got = NONE; float least = STY_TYPING_NEAR;
    for (int i = from; i < to; i++) { const key *q = &w->keys[i]; const float d = hypotf(LV_MAX(0.0f, fabsf(x - q->x) - q->w / 2), LV_MAX(0.0f, fabsf(y - q->y) - q->h / 2)); if (d < least) { least = d; got = i; } }
    return got;
}
static void pop_at(const own *w, int i, float *x, float *y) {   /* where the letter under the finger stands big */
    const key *q = &w->keys[i]; *y = LV_MAX(q->y - STY_TYPING_POP_UP, STY_TYPING_POP_H / 2 - STY_TYPING_POP_TOP); const float far = fabsf(*y) + STY_TYPING_POP_H / 2, most = sqrtf(LV_MAX(0.0f, STY_TYPING_POP_RIM * STY_TYPING_POP_RIM - far * far)) - STY_TYPING_POP_W / 2;
    *x = LV_CLAMP(-most, q->x - (q->x < 0 ? -1 : 1) * STY_TYPING_POP_SIDE * LV_MAX(0.0f, 1 - (q->y - *y) / STY_TYPING_POP_UP), most);
}
static char sign_of(const own *w, int i) { const char c = LAYERS[w->layer][i]; return w->up && w->layer == L_LETTERS ? (char)toupper((unsigned char)c) : c; }

/* ---------- drawing ---------- */
static lv_area_t box_at(float x, float y, float w, float h) { return (lv_area_t){ (int)lrintf(LCD_R + PX(x - w / 2)), (int)lrintf(LCD_R + PX(y - h / 2)), (int)lrintf(LCD_R + PX(x + w / 2)) - 1, (int)lrintf(LCD_R + PX(y + h / 2)) - 1 }; }
static bool seen(const lv_layer_t *l, const lv_area_t *a) { const lv_area_t *c = &l->_clip_area; return a->x1 <= c->x2 && a->x2 >= c->x1 && a->y1 <= c->y2 && a->y2 >= c->y1; }
static void box(lv_layer_t *l, float x, float y, float w, float h, float r, lv_color_t c, lv_opa_t opa) {
    const lv_area_t a = box_at(x, y, w, h); if (!seen(l, &a)) return; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = (int)lrintf(PX(r)); d.bg_color = c; d.bg_opa = opa; lv_draw_rect(l, &d, &a);
}
static void write(lv_layer_t *l, const char *t, const lv_font_t *f, float x, float y, float wide, lv_text_align_t to, lv_color_t c, lv_opa_t opa) {   /* x: its middle, or its left end */
    const int h = lv_font_get_line_height(f), Y = (int)lrintf(LCD_R + PX(y) - h / 2.0f), X = (int)lrintf(LCD_R + PX(x)), half = (int)(PX(wide) / 2); const lv_area_t a = { to == LV_TEXT_ALIGN_LEFT ? X : X - half, Y, to == LV_TEXT_ALIGN_LEFT ? X + 2 * half : X + half, Y + h - 1 };
    if (!seen(l, &a)) return; lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = c; d.opa = opa; d.align = to; d.text = t; d.text_local = 1; d.flag = LV_TEXT_FLAG_EXPAND; lv_draw_label(l, &d, &a);
}
static void sign(lv_layer_t *l, sign_icon i, float x, float y, float px, lv_color_t c, lv_opa_t opa) { const lv_area_t a = box_at(x, y, px + 4, px + 4); if (seen(l, &a)) sign_draw(l, i, LCD_R + PX(x), LCD_R + PX(y), PX(px) / 24, c, opa); }
static void line(lv_layer_t *l, const own *w) {              /* the line that is typed: in the middle while there is room, then its end stays in sight */
    const lv_font_t *f = STY_TYPING_TEXT_FONT; const float y = STY_TYPING_TEXT_Y; static const float caret[3] = STY_TYPING_CARET; const lv_color_t ink = w->k.ink;
    if (!w->len) { write(l, w->k.hint, STY_TYPING_HINT_FONT, 0, y, 2 * STY_TYPING_TEXT_W, LV_TEXT_ALIGN_CENTER, ink, (lv_opa_t)(255 * STY_TYPING_HINT)); return; }
    const float wide = lv_text_get_width(w->text, w->len, f, 0) / SCALE, mark = w->ticked ? STY_TYPING_OK_PX + caret[2] : 0, room = STY_TYPING_TEXT_W - mark, x = mark / 2 + (wide > room ? room / 2 - wide : -wide / 2);
    const lv_area_t old = l->_clip_area, own_ = box_at(mark / 2, y, room + 2, 2 * caret[1]); lv_area_t cut; if (lv_area_intersect(&cut, &old, &own_)) { l->_clip_area = cut; write(l, w->text, f, x, y, wide + 40, LV_TEXT_ALIGN_LEFT, ink, LV_OPA_COVER); l->_clip_area = old; }
    if (w->ticked) sign(l, SIGN_CHECK, LV_MAX(x, mark / 2 - room / 2) - caret[2] - STY_TYPING_OK_PX / 2.0f, y, STY_TYPING_OK_PX, ink, LV_OPA_COVER); else if (!w->blink) box(l, x + wide + caret[2], y, caret[0], caret[1], 0, ink, LV_OPA_COVER);
}
static void draw(lv_event_t *e) {
    const own *w = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); const lv_color_t ink = w->k.ink, paper = w->k.paper; const lv_opa_t pale = (lv_opa_t)(255 * STY_TYPING_HELD);
#define OPA(i) (w->held == (i) ? pale : LV_OPA_COVER)
    write(l, w->k.title, STY_TYPING_TITLE_FONT, 0, STY_TYPING_TITLE_Y, 160, LV_TEXT_ALIGN_CENTER, ink, LV_OPA_COVER); line(l, w);
    for (int i = 0; i <= K_SPACE; i++) {
        const key *q = &w->keys[i]; box(l, q->x, q->y, q->w, q->h, q->r, ink, OPA(i)); if (i == K_SPACE) { write(l, MENU_KEYBOARD_SPACE, STY_TYPING_SPACE_FONT, q->x, q->y, q->w, LV_TEXT_ALIGN_CENTER, paper, LV_OPA_COVER); break; }
        const char t[2] = { sign_of(w, i) }; write(l, t, STY_TYPING_FONT, q->x, q->y, q->w + 8, LV_TEXT_ALIGN_CENTER, paper, LV_OPA_COVER);
    }
    const key *s = &w->keys[K_SHIFT], *r = &w->keys[K_ERASE], *m = &w->keys[K_MORE], *o = &w->keys[K_OK]; const bool letters = w->layer == L_LETTERS, on = letters && w->up;
    if (on) box(l, s->x, s->y, s->w, s->h, s->r, ink, OPA(K_SHIFT));
    if (letters) { sign(l, SIGN_SHIFT, s->x, s->y - (w->up == 2 ? 3 : 0), STY_TYPING_SIDE_PX, on ? paper : ink, on ? LV_OPA_COVER : OPA(K_SHIFT)); if (w->up == 2) box(l, s->x, s->y + 13, 12, 2, 1, paper, LV_OPA_COVER); }
    else write(l, MARKS[w->layer == L_NUMBERS ? L_SIGNS : L_NUMBERS], STY_TYPING_MARK_FONT, s->x, s->y, 50, LV_TEXT_ALIGN_CENTER, ink, OPA(K_SHIFT));
    sign(l, SIGN_ERASE, r->x, r->y, STY_TYPING_SIDE_PX, ink, OPA(K_ERASE)); write(l, MARKS[letters ? L_NUMBERS : L_LETTERS], STY_TYPING_MORE_FONT, m->x, m->y, 60, LV_TEXT_ALIGN_CENTER, ink, OPA(K_MORE));
    { const lv_opa_t opa = w->len && !w->ticked ? OPA(K_OK) : pale; const lv_area_t a = box_at(o->x, o->y, o->w, o->h); if (seen(l, &a)) { w->k.ball(l, &a, w->k.ok[0], opa); sign(l, SIGN_CHECK, o->x, o->y, STY_TYPING_OK_PX, w->k.ok[1], opa); } }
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
static void old_line(lv_obj_t *o, const own *w) { const lv_area_t a = box_at(0, STY_TYPING_TEXT_Y, STY_TYPING_TEXT_W + 24, 34); lv_obj_invalidate_area(o, &a); const key *k = &w->keys[K_OK]; const lv_area_t b = box_at(k->x, k->y, k->w + 4, k->h + 4); lv_obj_invalidate_area(o, &b); }
static void hold(lv_obj_t *o, own *w, int i) { if (w->held == i) return; old_key(o, w, w->held); w->held = i; old_key(o, w, i); }
static void caret_tick(lv_timer_t *t) { lv_obj_t *o = lv_timer_get_user_data(t); own *w = lv_obj_get_user_data(o); if (w->ticked || !w->len || lv_screen_active() != lv_obj_get_screen(o)) return; w->blink = !w->blink; const lv_area_t a = box_at(0, STY_TYPING_TEXT_Y, STY_TYPING_TEXT_W + 24, 34); lv_obj_invalidate_area(o, &a); }
static void press(lv_obj_t *o, own *w, int i) {              /* what a key does */
    const uint8_t layer = w->layer, up = w->up;
    if (i <= K_SPACE) {
        if (w->ticked) { lv_memzero(w->text, sizeof w->text); w->len = 0; w->ticked = false; } if (w->len < STY_TYPING_MOST) w->text[w->len++] = i == K_SPACE ? ' ' : sign_of(w, i);
        if (i == K_SPACE && layer != L_LETTERS) { w->layer = L_LETTERS; w->up = 0; } else if (i != K_SPACE && w->up == 1) w->up = 0;
    } else if (i == K_ERASE) { if (w->ticked) { lv_memzero(w->text, sizeof w->text); w->len = 0; } else if (w->len) w->text[--w->len] = 0; w->ticked = false; }
    else if (i == K_MORE) { w->layer = layer == L_LETTERS ? L_NUMBERS : L_LETTERS; w->up = 0; }
    else if (i == K_SHIFT) { if (layer != L_LETTERS) w->layer = layer == L_NUMBERS ? L_SIGNS : L_NUMBERS; else { w->up = up == 2 ? 0 : up && lv_tick_elaps(w->up_t) < STY_TYPING_TWICE_MS ? 2 : up ? 0 : 1; w->up_t = lv_tick_get(); } }
    else if (i == K_OK && w->len) { w->ticked = true; if (w->k.done) w->k.done(w->text); }
    w->blink = false; lv_timer_reset(w->caret); if (w->layer != layer || w->up != up) lv_obj_invalidate(o); else old_line(o, w);
}
static void again_stop(own *w) { if (w->again) lv_timer_delete(w->again); w->again = NULL; }
static void again_tick(lv_timer_t *t) { static const uint16_t ms[2] = STY_TYPING_AGAIN; lv_obj_t *o = lv_timer_get_user_data(t); lv_timer_set_period(t, ms[1]); press(o, lv_obj_get_user_data(o), K_ERASE); }
static void touch(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); own *w = lv_event_get_user_data(e); const lv_event_code_t c = lv_event_get_code(e); if (c == LV_EVENT_DELETE) { again_stop(w); lv_timer_delete(w->caret); lv_memzero(w, sizeof *w); lv_free(w); return; }
    lv_indev_t *in = lv_indev_active(); if (!in) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = (p.x - LCD_R) / SCALE, y = (p.y - LCD_R) / SCALE; static const uint16_t ms[2] = STY_TYPING_AGAIN; static int first = NONE;
    if (c == LV_EVENT_PRESSED) { again_stop(w); first = nearest(w, x, y, 0, KEYS); w->slides = first <= K_SPACE; hold(o, w, first); if (first == K_ERASE) { press(o, w, K_ERASE); w->again = lv_timer_create(again_tick, ms[0], o); } return; }
    if (first == NONE) return; const int now = c == LV_EVENT_PRESS_LOST ? NONE : w->slides ? nearest(w, x, y, 0, K_SPACE + 1) : nearest(w, x, y, first, first + 1); if (c == LV_EVENT_PRESSING) { hold(o, w, now); if (now == NONE) again_stop(w); return; }
    again_stop(w); hold(o, w, NONE); first = NONE; if (now != NONE && now != K_ERASE) press(o, w, now);
}
const char *keyboard_text(lv_obj_t *o) { return ((own *)lv_obj_get_user_data(o))->text; }
lv_obj_t *keyboard_make(lv_obj_t *screen, const keyboard *k) {
    own *w = lv_malloc_zeroed(sizeof *w); if (!w) return NULL; w->k = *k; w->held = NONE; lay(w);
    lv_obj_t *o = lv_obj_create(screen); lv_obj_remove_style_all(o); lv_obj_set_user_data(o, w); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_set_pos(o, 0, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, w); static const lv_event_code_t when[5] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_DELETE }; for (int i = 0; i < 5; i++) lv_obj_add_event_cb(o, touch, when[i], w);
    w->caret = lv_timer_create(caret_tick, STY_TYPING_BLINK_MS, o); return o;
}
