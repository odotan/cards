/* lang_ui.inc, part of ui.c: the language, in the first setup right after the screen's own page and under Settings > General. js/circle-language.js is the web app's.
   Each language stands on the wheel by its own name, and with it in front the page speaks it already; the circle at the bottom keeps it. */
static struct { lv_obj_t *s, *title, *b; int at, had; } lg; static void screen_mic_next(void);
static void lang_keep(int k) { const char *const c = lang_code(k); setting_save_int("lang", c[0] << 8 | c[1]); }
static void lang_begin(void) { const int is = setting_int("lang", 0); const char c[3] = { (char)(is >> 8), (char)is, 0 }; const int k = lang_of(c); letters_for(k); lang_take(k); }
static void lang_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { strlcpy(b, lang_name(i), n); }
static void lang_turned(void *ctx, int i, bool done) {
    if (!lg.s) return; lg.at = i; if (lg.b) { lv_obj_t *const l = lv_obj_get_child(lg.b, 0); lv_label_set_text(l, lang_choose(i)); round_words(l, STY_ONE_R - 1); lv_obj_center(l); } if (!done) return; lang_take(i); lv_label_set_text(lg.title, lettered(PAGE_LANGUAGE));
}
static void lang_gone(lv_event_t *e) { if (lv_event_get_target(e) == lg.s) lg.s = NULL; }
static void lang_page(void) {
    lv_obj_t *const s = new_screen(); lg.s = s; lg.b = NULL; lg.at = lg.had = lang_now(); lv_obj_add_event_cb(s, lang_gone, LV_EVENT_DELETE, NULL); for (int i = 0; i < lang_count(); i++) letters_for(i);
    lg.title = menu_heading(s, PAGE_LANGUAGE); carousel_make(s, LCD_R, LCD_R + (int)lrintf(STY_CAR_LANGUAGE_Y * LCD_R), &(carousel){ .n = lang_count(), .up = true, .tall = true, .runs = true, .loop = lang_count() > 6, .wide = (int)lrintf(STY_CAR_LANGUAGE_WIDE * LCD_R), .item = lang_item, .turned = lang_turned, .ink = LIGHT }, lg.at);
}
static void lang_used(lv_event_t *e) { lang_take(lg.at); lang_keep(lg.at); screen_general(NULL); }
static void lang_left(lv_event_t *e) { lang_take(lg.had); screen_general(e); }
static void screen_lang(lv_event_t *e) { lang_page(); lg.b = low_button(lg.s, lang_choose(lg.at), lang_used); add_back(lg.s, lang_left); show(lg.s); }
static void lang_first(lv_event_t *e) { lang_take(lg.at); lang_keep(lg.at); screen_mic_next(); }
static void screen_lang_first(void) { lang_page(); no_back(lg.s, "setup_language"); lg.b = low_button(lg.s, lang_choose(lg.at), lang_first); show(lg.s); }
