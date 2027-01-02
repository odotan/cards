/* about.inc, part of ui.c: Settings > General > About, as in the web app (js/circle-about.js): what is known about this puck, a line each, and under them What is Jonemo?, which plays the guide (tour.inc), and Why is Jonemo safe?, which opens the page to read (long_page).
   All of it stands in the middle of its room; what is longer, with the numbers that Frame rate shows, scrolls. Words: shared/menu.js about, shared/reading.js; sizes: shared/styles.js about */
#define ABO_FACTS 10
static struct {
    lv_obj_t *s, *box, *title, *fact[ABO_FACTS], *what, *more; lv_timer_t *t; int facts, tabs; bool has_card; float row_y; tab_row card;
} abo;
#define ABO_HIGH ((int)lrintf((STY_ABOUT_LOW - STY_ABOUT_TOP) * LCD_R + 16))   /* the area starts half a letter over the name's middle */
static tab_row about_card(void) {
    uint64_t left, all; const sd_state is = sd_room(&left, &all); if (is == SD_THERE) return size_row(MENU_ABOUT_CARD, all > left ? all - left : 0, all);
    return says_row(MENU_ABOUT_CARD, is == SD_NONE ? MENU_ABOUT_NONE : is == SD_STRANGE ? MENU_ABOUT_STRANGE : "...");
}
static int abo_rows(char *t, const lv_font_t *f, float y, float most) {   /* broken for where it stands on the glass, y from its middle; answers how many rows */
    const float lh = lv_font_get_line_height(f); rows_at o = { .y = y, .lh = lh, .R = y < 1e5f ? LCD_R : 1e6f, .high = lh * .33f, .most = most }; if (y >= 1e5f) o.y = 0;
    int n = 0; for (char *p = t; *p;) { char *const nl = strchr(p, '\n'), *const end = nl ? nl : p + strlen(p); n += rows_break(p, end, f, 0, &o); p = nl ? end + 1 : end; } return n;
}
static lv_obj_t *abo_label(const char *t, const lv_font_t *f, float opa) {
    lv_obj_t *l = text(abo.box, "", f, 2 * LCD_R); lv_obj_remove_flag(l, EVEN_ROWS); lv_label_set_text(l, t); if (opa < 1) lv_obj_set_style_text_opa(l, (lv_opa_t)lrintf(255 * opa), 0); return l;
}
static void abo_at(lv_obj_t *l, float y) { const int h = lv_font_get_line_height(lv_obj_get_style_text_font(l, 0)); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, (int)lrintf(y - h / 2.0f)); }   /* the middle of its first row */
static void abo_fade(void) {                                 /* a row fades where there is more past that edge */
    const int up = lv_obj_get_scroll_top(abo.box), low = lv_obj_get_scroll_bottom(abo.box); const float f = STY_SCROLL_FADE, u = LV_CLAMP(0.0f, up / f, 1.0f), d = LV_CLAMP(0.0f, low / f, 1.0f); lv_area_t b; lv_obj_get_coords(abo.box, &b);
    for (uint32_t i = 0; i < lv_obj_get_child_count(abo.box); i++) {
        lv_obj_t *c = lv_obj_get_child(abo.box, (int32_t)i); lv_area_t a; lv_obj_get_coords(c, &a); const float y = (a.y1 + a.y2) / 2.0f;
        const float o = LV_MIN(1 - u * (1 - LV_CLAMP(0.0f, (y - b.y1) / f, 1.0f)), 1 - d * (1 - LV_CLAMP(0.0f, (b.y2 - y) / f, 1.0f)));
        const lv_opa_t v = (lv_opa_t)lrintf(255 * o); if (lv_obj_get_style_opa(c, 0) != v) lv_obj_set_style_opa(c, v, 0);
    }
}
static void abo_scroll(lv_event_t *e) { abo_fade(); }
static void abo_put(void) {                                  /* everything where it stands */
    float y = 8;
    abo_at(abo.title, y); y += STY_ABOUT_TITLE_GAP;
    for (int i = 0; i < abo.facts; i++) { abo_at(abo.fact[i], y); lv_obj_update_layout(abo.fact[i]); const int h = lv_font_get_line_height(STY_ABOUT_FACT_FONT); y += STY_ABOUT_FACT_GAP + lv_obj_get_height(abo.fact[i]) - h; }
    abo_at(abo.what, y + STY_ABOUT_ROW_GAP); abo_at(abo.more, y + STY_ABOUT_ROW_GAP + STY_ABOUT_LINK_GAP);
    lv_obj_update_layout(abo.box); abo_fade();
}
#if NEWER_ON
static void about_update(lv_event_t *e) { click_play(); upd_of_about = true; screen_upd(NULL); }   /* the version leads to Software update, whose way back leads here then */
#endif
static int abo_tabs(void) {                                  /* the names and what is said of each, in columns; they lie before all the other lines */
    tab_row r[6]; char ver[40]; snprintf(ver, sizeof ver, "%s%s", PUCK_VERSION, ON_OR_OFF); int n = 0; r[n++] = says_row(MENU_ABOUT_VERSION, ver); n += whens(r + n); const size_t room = heap_caps_get_total_size(MALLOC_CAP_DEFAULT), free_ = heap_caps_get_free_size(MALLOC_CAP_DEFAULT); r[n++] = size_row(MENU_ABOUT_MEMORY, room > free_ ? room - free_ : 0, room);
    uint64_t all; const uint64_t left = flash_unused(&all); r[n++] = size_row(MENU_ABOUT_STORAGE, all - left, all); if (abo.has_card) r[n++] = abo.card = about_card();   /* storage: what the chip's parts take, the two places for Jonemo and its settings */
    tabs_make(abo.box, r, n, STY_ABOUT_FACT_FONT, lv_obj_get_style_text_color(abo.title, 0), STY_ABOUT_SOFT, abo.fact); for (int i = 0; i < n; i++) lv_obj_move_to_index(abo.fact[i], i);
#if NEWER_ON
    { lv_obj_t *const o = abo.fact[0]; lv_obj_set_style_text_decor(lv_obj_get_child(o, 1), LV_TEXT_DECOR_UNDERLINE, 0); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(o, 14); lv_obj_add_event_cb(o, about_update, LV_EVENT_CLICKED, NULL); }
#endif
    return abo.tabs = n;
}
static void abo_look(lv_timer_t *t) {                        /* a card is put in or taken out */
    if (!abo.has_card) return; const tab_row now = about_card(); if (!memcmp(&now, &abo.card, sizeof now)) return; for (int i = 0; i < abo.tabs; i++) lv_obj_delete(abo.fact[i]); abo_tabs(); abo_put(); hv_again(abo.s);
}
static void abo_ends(void) { if (abo.t) { lv_timer_delete(abo.t); sd_room_watch(false); } memset(&abo, 0, sizeof abo); }
static void abo_gone(lv_event_t *e) { if (lv_event_get_target(e) == abo.s) abo_ends(); }
static void abo_fact(const char *t) {
    if (abo.facts == ABO_FACTS || !*t) return; char b[300]; snprintf(b, sizeof b, "%s", t); const float lh = lv_font_get_line_height(STY_ABOUT_FACT_FONT), y = STY_ABOUT_TOP * LCD_R + abo.row_y - 8; const int n = abo_rows(b, STY_ABOUT_FACT_FONT, y, 2 * LCD_R);
    abo.fact[abo.facts++] = abo_label(b, STY_ABOUT_FACT_FONT, STY_ABOUT_SOFT); abo.row_y += STY_ABOUT_FACT_GAP + (n - 1) * lh;
}
static void screen_about(lv_event_t *e);
static void tour_from(lv_event_cb_t back);
static void about_what(lv_event_t *e) { click_play(); tour_from(screen_about); }   /* the guide, which leads back here */
static void about_why(lv_event_t *e) { long_page(MENU_ABOUT_WHY, READING_WHY_SAFE, MENU_N(READING_WHY_SAFE), screen_about); }
static void screen_about(lv_event_t *e) {
    lv_obj_t *s = new_screen(); page_is(s, screen_about); abo_ends(); abo.s = s; lv_obj_add_event_cb(s, abo_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *o = abo.box = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, ABO_HIGH); lv_obj_align(o, LV_ALIGN_TOP_MID, 0, (int)lrintf(LCD_R + STY_ABOUT_TOP * LCD_R) - 8); lv_obj_set_scroll_dir(o, LV_DIR_VER); lv_obj_set_scrollbar_mode(o, LV_SCROLLBAR_MODE_OFF); lv_obj_add_event_cb(o, abo_scroll, LV_EVENT_SCROLL, NULL);
    abo.title = abo_label(lettered(PAGE_ABOUT), STY_ABOUT_TITLE_FONT, 1); abo.row_y = 8 + STY_ABOUT_TITLE_GAP; char b[300]; const char *w;
    if ((abo.has_card = board_has(HAS_CARD))) { sd_room_watch(true); abo.t = lv_timer_create(abo_look, 300, NULL); } abo.facts = abo_tabs(); abo.row_y += abo.facts * STY_ABOUT_FACT_GAP;
    if (board_asks()) abo_fact(board_about(b, sizeof b));
    const char *const kind[MOTION_KINDS] = { NULL, W_PAGES_MENUS, W_PAGES_GAME, W_PAGES_SING };   /* how smooth the newest motion was, while the frame rate shows */
    for (int k = 1; fps_on() && k < MOTION_KINDS; k++) { frame_times m; if (display_motion_times(k, &m) && m.frame_us) { snprintf(b, sizeof b, W_ABOUT_KIND_FPS_MS_MOST, kind[k], (int)(1000000 / m.frame_us), (int)((m.frame_us + 500) / 1000), (int)((m.worst_us + 500) / 1000)); abo_fact(b); } }
#if ROOMY
    { jspage_pace p; jspage_took(&p); if (p.every > 0) { const int m = snprintf(b, sizeof b, "%s: ", W_ABOUT_AVATAR); snprintf(b + m, sizeof b - m, W_ABOUT_FPS_MS, (int)lrintf(1000 / p.every), (int)lrintf(p.script + p.draw)); abo_fact(b); snprintf(b, sizeof b, W_ABOUT_TOOK, (int)lrintf(p.script), (int)lrintf(p.draw), (int)lrintf(p.waits), (int)lrintf(p.glass)); abo_fact(b); } }   /* the avatar or the clock that was on the glass last */
    if (sh.every > 0 && sh.n > 30) { snprintf(b, sizeof b, W_ABOUT_HAND, (int)lrintf(1000 / sh.every), (int)lrintf(sh.most)); abo_fact(b); }   /* and how evenly the second hand went */
#endif
    if ((w = crash_last())) abo_fact(w);
#if CONFIG_PUCK_DEV_UPDATE
    if ((w = net_fault())) abo_fact(w);
#endif
    abo.what = tells_more(o, LT(TOUR_LINE), about_what); abo.more = tells_more(o, MENU_ABOUT_WHY, about_why);
    add_back(s, screen_general); abo_put(); show(s);
}
