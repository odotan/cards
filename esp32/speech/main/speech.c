/*
 * speech.c - the pages of the speech test, a program of its own beside Jonemo's (start.c), opened from Settings > Extras > Advanced > Speech test. You speak, he listens, writes down what he heard, and
 * a word that is wrong is tapped and typed again. Nothing is kept or sent: there is no Wi-Fi in this program, and it reads no wallet.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "hear.h"
#include "keyboard.h"
#include "styles_defaults.h"
#include "settings_defaults.h"
#include "speech.h"
#include "words_data.h"
#define PAPER lv_color_hex(SET_BASE_DARK)
#define INK lv_color_hex(SET_BASE_LIGHT)
#define BIG_R 62
#define MOST 160                                            /* words on the page */
#define TITLE_F (&lv_font_montserrat_18)
#define TEXT_F (&lv_font_montserrat_24)
#define NOTE_F (&lv_font_montserrat_18)

static enum { P_READY, P_LISTENS, P_THINKS, P_TEXT, P_TYPES, P_WRONG } page; static hear_kind kind; static bool more;   /* more: what is said now goes behind the text that is there */
static char *word[MOST]; static int words, fixing = -1; static float all_spoke, all_took; static uint32_t since; static lv_obj_t *ring, *clock_, *pulse; static void (*leave)(void);
static void ready(void); static void text_page(void);

/* ---------- parts of a page ---------- */
static lv_obj_t *label(lv_obj_t *s, const char *t, const lv_font_t *f, int y, int wide) {
    lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_width(l, wide); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y); return l;
}
static void swiped(lv_timer_t *t) {                         /* up from the bottom: one page back, and from the first one back to Jonemo. The finger is followed whatever it is on */
    static lv_point_t from; static bool low, held; lv_indev_t *in = lv_timer_get_user_data(t); const bool down = lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED; lv_point_t p; lv_indev_get_point(in, &p); if (down && !held) { from = p; low = p.y > 318; } held = down;
    if (!down || !low || from.y - p.y < 60) return; low = false; lv_indev_wait_release(in); lv_indev_reset(in, NULL); lv_indev_wait_release(in);
    if (page == P_LISTENS) { hear_drop(); if (more && words) text_page(); else ready(); } else if (page == P_TYPES) text_page(); else if (page == P_TEXT) ready(); else if (page != P_THINKS) leave();
}
static lv_obj_t *screen(const char *title) {
    lv_obj_t *s = lv_obj_create(NULL); lv_obj_remove_style_all(s); lv_obj_set_style_bg_color(s, PAPER, 0); lv_obj_set_style_bg_opa(s, LV_OPA_COVER, 0); lv_obj_set_style_text_color(s, INK, 0); lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE); ring = clock_ = pulse = NULL;
    if (title) label(s, title, TITLE_F, 20, 160); lv_obj_t *bar = lv_arc_create(s); lv_obj_remove_style_all(bar); lv_obj_remove_flag(bar, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_size(bar, 344, 344); lv_obj_center(bar); lv_arc_set_bg_angles(bar, 76, 104);
    lv_obj_set_style_arc_width(bar, 5, 0); lv_obj_set_style_arc_color(bar, INK, 0); lv_obj_set_style_arc_opa(bar, LV_OPA_COVER, 0); lv_obj_set_style_arc_rounded(bar, true, 0); lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); return s;
}
static void up(lv_obj_t *s) { lv_obj_t *old = lv_screen_active(); lv_screen_load(s); if (old && old != s) lv_obj_delete_async(old); }
static lv_obj_t *ball(lv_obj_t *s, const char *t, const lv_font_t *f, int x, int y, int r, lv_event_cb_t go) {
    lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(b, 2 * r, 2 * r); lv_obj_set_pos(b, x - r, y - r); lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(b, INK, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0); lv_obj_set_style_bg_opa(b, LV_OPA_70, LV_STATE_PRESSED); lv_obj_set_style_text_color(b, PAPER, 0); if (go) lv_obj_add_event_cb(b, go, LV_EVENT_CLICKED, NULL); lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_center(l); return b;
}
static lv_obj_t *round_ring(lv_obj_t *s, int r) {
    lv_obj_t *a = lv_arc_create(s); lv_obj_remove_style_all(a); lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_size(a, 2 * r, 2 * r); lv_obj_center(a); lv_arc_set_rotation(a, 270); lv_arc_set_bg_angles(a, 0, 360); lv_arc_set_range(a, 0, 1000); lv_arc_set_value(a, 0);
    lv_obj_set_style_arc_width(a, 6, LV_PART_MAIN); lv_obj_set_style_arc_color(a, INK, LV_PART_MAIN); lv_obj_set_style_arc_opa(a, LV_OPA_20, LV_PART_MAIN); lv_obj_set_style_arc_width(a, 6, LV_PART_INDICATOR); lv_obj_set_style_arc_color(a, INK, LV_PART_INDICATOR); lv_obj_set_style_arc_opa(a, LV_OPA_COVER, LV_PART_INDICATOR); return a;
}

/* ---------- the text: whole words, so that each can be tapped ---------- */
static void drop_word(int i) { lv_free(word[i]); memmove(word + i, word + i + 1, sizeof *word * (words - i - 1)); words--; }
static void put_words(int at, const char *t) {              /* one after the other, in at that place */
    while (*t && words < MOST) { while (*t == ' ') t++; const size_t n = strcspn(t, " "); if (!n) break; char *w = lv_malloc(n + 1); if (!w) return; memcpy(w, t, n); w[n] = 0; memmove(word + at + 1, word + at, sizeof *word * (words - at)); word[at++] = w; words++; t += n; }
}
static void forget(void) { while (words) { lv_memzero(word[words - 1], strlen(word[words - 1])); drop_word(words - 1); } all_spoke = all_took = 0; }

/* ---------- the pages ---------- */
static void enough(lv_event_t *e) { hear_enough(); }
static void speak(lv_event_t *e) {
    page = P_LISTENS; hear_listen(kind); lv_obj_t *s = screen(W_SPEECH_LISTENING); pulse = lv_obj_create(s); lv_obj_remove_style_all(pulse); lv_obj_remove_flag(pulse, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_style_radius(pulse, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(pulse, INK, 0); lv_obj_set_style_bg_opa(pulse, LV_OPA_30, 0); lv_obj_set_size(pulse, 2 * BIG_R, 2 * BIG_R); lv_obj_center(pulse); ring = round_ring(s, 116); ball(s, W_SPEECH_DONE, &lv_font_montserrat_28, 180, 180, BIG_R, enough); clock_ = label(s, "", NOTE_F, 306, 160); up(s);
}
static void thinks(void) {
    page = P_THINKS; since = lv_tick_get(); char t[64], a[12]; snprintf(a, sizeof a, "%.0f", fmaxf(1, hear_spoke())); snprintf(t, sizeof t, W_SPEECH_READS_S, a); lv_obj_t *s = screen(W_WIFI_ONE_MOMENT); ring = round_ring(s, 116); lv_arc_set_value(ring, 250); clock_ = label(s, "0", &lv_font_montserrat_48, 154, 160); label(s, t, NOTE_F, 306, 190); up(s);
}
static void choose(lv_event_t *e) { kind = (hear_kind)(intptr_t)lv_event_get_user_data(e); ready(); }
static void speak_new(lv_event_t *e) { more = false; speak(e); }
static void speak_more(lv_event_t *e) { more = true; speak(e); }
static void ready(void) {                                   /* what he listens for, and the button */
    page = P_READY; forget(); lv_obj_t *s = screen(W_SPEECH_SPEECH); static const char *const name[HEAR_KINDS] = { W_SPEECH_ANY_WORDS, W_SPEECH_MNEMONIC, W_SPEECH_STORY }; static const int x[HEAR_KINDS] = { 78, 189, 287 }, w[HEAR_KINDS] = { 104, 108, 78 };
    for (int i = 0; i < HEAR_KINDS; i++) {
        lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(b, w[i], 40); lv_obj_set_pos(b, x[i] - w[i] / 2, 62); lv_obj_set_style_radius(b, 20, 0); lv_obj_set_ext_click_area(b, 8);
        lv_obj_set_style_bg_color(b, INK, 0); lv_obj_set_style_bg_opa(b, i == (int)kind ? LV_OPA_COVER : LV_OPA_TRANSP, 0); lv_obj_set_style_text_color(b, i == (int)kind ? PAPER : INK, 0); lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, name[i]); lv_obj_set_style_text_font(l, NOTE_F, 0); lv_obj_center(l);
        lv_obj_add_event_cb(b, choose, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }
    ball(s, W_SPEECH_SPEAK, &lv_font_montserrat_28, 180, 184, BIG_R, speak_new); label(s, W_SPEECH_NOTHING_KEPT, NOTE_F, 262, 260); up(s);
}
static char fix[80]; static bool fixed;                     /* what is typed in place of a word, and the check was tapped: looked at once the keyboard is done with it */
static void typed(void) { fixed = true; }
static void key_ball(lv_layer_t *l, const lv_area_t *a, lv_color_t c, lv_opa_t opa) { lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = c; d.bg_opa = opa; lv_draw_rect(l, &d, a); }
static void type(int i) {
    page = P_TYPES; fixing = i; fixed = false; strlcpy(fix, word[i], sizeof fix); lv_obj_t *s = screen(NULL); lv_obj_t *k = keyboard_make(s, &(keyboard){ .title = W_SPEECH_CORRECT, .plain = true, .hint = "", .text = fix, .room = sizeof fix, .least = 1, .ink = INK, .paper = PAPER, .ok = { INK, PAPER }, .ball = key_ball, .done = typed });
    if (!k) { text_page(); return; } lv_obj_add_flag(k, LV_OBJ_FLAG_EVENT_BUBBLE); up(s);
}
static void word_tap(lv_event_t *e) { const int i = (int)(intptr_t)lv_event_get_user_data(e); if (lv_event_get_code(e) == LV_EVENT_SHORT_CLICKED) type(i); else { lv_indev_wait_release(lv_indev_active()); drop_word(i); if (words) text_page(); else ready(); } }
static void text_page(void) {
    static int32_t was; lv_obj_t *s = screen(W_SPEECH_HEARD); if (page != P_TYPES) was = 0; page = P_TEXT; lv_obj_t *box = lv_obj_create(s); lv_obj_remove_style_all(box); lv_obj_set_size(box, 288, 170); lv_obj_align(box, LV_ALIGN_TOP_MID, 0, 50); lv_obj_set_flex_flow(box, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER); lv_obj_set_style_pad_row(box, 2, 0); lv_obj_set_scroll_dir(box, LV_DIR_VER); lv_obj_set_scrollbar_mode(box, LV_SCROLLBAR_MODE_AUTO); lv_obj_set_style_bg_color(box, INK, LV_PART_SCROLLBAR); lv_obj_set_style_bg_opa(box, LV_OPA_40, LV_PART_SCROLLBAR); lv_obj_set_style_width(box, 4, LV_PART_SCROLLBAR); lv_obj_set_style_radius(box, 2, LV_PART_SCROLLBAR);
    for (int i = 0; i < words; i++) {
        lv_obj_t *l = lv_label_create(box); lv_label_set_text(l, word[i]); lv_obj_set_style_text_font(l, TEXT_F, 0); lv_obj_set_style_pad_hor(l, 5, 0); lv_obj_set_style_pad_ver(l, 3, 0); lv_obj_set_style_radius(l, 8, 0); lv_obj_set_style_bg_color(l, INK, LV_STATE_PRESSED); lv_obj_set_style_bg_opa(l, LV_OPA_COVER, LV_STATE_PRESSED); lv_obj_set_style_text_color(l, PAPER, LV_STATE_PRESSED);
        lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(l, word_tap, LV_EVENT_SHORT_CLICKED, (void *)(intptr_t)i); lv_obj_add_event_cb(l, word_tap, LV_EVENT_LONG_PRESSED, (void *)(intptr_t)i);
    }
    lv_obj_update_layout(box); lv_obj_scroll_to_y(box, was, LV_ANIM_OFF); was = 0; char t[96], a[12], b[12]; snprintf(a, sizeof a, "%.1f", all_spoke); snprintf(b, sizeof b, "%.1f", all_took); snprintf(t, sizeof t, W_SPEECH_TIMES, words, a, b); label(s, W_SPEECH_TAP_HOLD, &lv_font_montserrat_16, 224, 330); label(s, t, &lv_font_montserrat_16, 243, 320);
    ball(s, W_SPEECH_AGAIN, NOTE_F, 132, 299, 33, speak_new); ball(s, W_SPEECH_MORE, NOTE_F, 228, 299, 33, speak_more); up(s); if (!words) ready();
}
static void wrong(const char *t, bool again) { page = P_WRONG; lv_obj_t *s = screen(W_SPEECH_SPEECH); label(s, t, &lv_font_montserrat_22, 104, 280); if (again) ball(s, W_SPEECH_AGAIN, NOTE_F, 180, 260, 42, speak_new); up(s); }

/* ---------- it goes on by itself ---------- */
static void heard(void) {
    if (hear_now() == HEAR_NOTHING) { if (more && words) { text_page(); return; } wrong(W_SPEECH_NOTHING_HEARD, true); return; } if (!more) forget(); all_spoke += hear_spoke(); all_took += hear_took(); put_words(words, hear_text()); text_page();
}
static void look(lv_timer_t *t) {
    const hear_state n = hear_now(); char b[24]; static int shown;
    if (n == HEAR_NO_MODEL || n == HEAR_NO_MEMORY || n == HEAR_NO_MIC) { if (page != P_WRONG) wrong(n == HEAR_NO_MODEL ? W_SPEECH_NO_MODEL : n == HEAR_NO_MIC ? W_SPEECH_NO_MIC : W_COMMON_NOT_ENOUGH_MEMORY, false); return; }
    if (page == P_LISTENS) {
        if (n == HEAR_THINKS) { shown = -1; thinks(); return; } if (n != HEAR_LISTENS) { heard(); return; }
        const int d = 2 * (BIG_R + (int)(44 * hear_loud())); lv_obj_set_size(pulse, d, d); lv_obj_center(pulse); lv_arc_set_value(ring, (int)(1000 * hear_spoke() / HEAR_S)); const int left = HEAR_S - (int)hear_spoke(); snprintf(b, sizeof b, W_RECORDER_N_S_LEFT, left); if (strcmp(lv_label_get_text(clock_), b)) lv_label_set_text(clock_, b);
    } else if (page == P_THINKS) {
        if (n != HEAR_THINKS) { heard(); return; } const uint32_t ms = lv_tick_elaps(since); lv_arc_set_rotation(ring, (int)(270 + ms / 8 % 360)); if ((int)(ms / 1000) != shown) { shown = (int)(ms / 1000); lv_label_set_text_fmt(clock_, "%d", shown); }
    } else if (page == P_TYPES && fixed) { fixed = false; if (strspn(fix, " ") == strlen(fix)) return; drop_word(fixing); put_words(fixing, fix); lv_memzero(fix, sizeof fix); text_page(); }
}
void speech_ui(void (*away)(void)) { leave = away; page = P_THINKS; lv_obj_t *s = screen(W_SPEECH_SPEECH); label(s, W_SPEECH_GETTING_READY, &lv_font_montserrat_22, 160, 280); up(s); }
void speech_ready(void) { ready(); lv_timer_create(look, 50, NULL); }

void speech_touch(lv_indev_t *in) { lv_timer_create(swiped, 20, in); }
