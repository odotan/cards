/* about.inc, part of ui.c: Settings > General > About, as in the web app (js/circle-about.js): what is known about this puck, a line each, and under them one row, Why is Jonemo safe?, which opens its text right there and closes it again.
   Closed, all of it stands in the middle of its room; what is longer scrolls. Words: shared/menu.js about, shared/reading.js; sizes: shared/styles.js about */
#define ABO_FACTS 10
#define ABO_ROWS 60
static struct {
    lv_obj_t *s, *box, *title, *fact[ABO_FACTS], *name, *sign, *hit, *line[ABO_ROWS]; lv_timer_t *t; float line_y[ABO_ROWS]; int facts, tabs, lines, row_h; bool open, has_card; float much, row_y, end_y; tab_row card;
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
        lv_obj_t *c = lv_obj_get_child(abo.box, (int32_t)i); if (c == abo.hit || lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) continue; lv_area_t a; lv_obj_get_coords(c, &a); const float y = (a.y1 + a.y2) / 2.0f;
        float o = LV_MIN(1 - u * (1 - LV_CLAMP(0.0f, (y - b.y1) / f, 1.0f)), 1 - d * (1 - LV_CLAMP(0.0f, (b.y2 - y) / f, 1.0f))); if (i >= (uint32_t)lv_obj_get_index(abo.line[0])) o *= LV_CLAMP(0.0f, abo.much * 1.6f - .6f, 1.0f);
        const lv_opa_t v = (lv_opa_t)lrintf(255 * o); if (lv_obj_get_style_opa(c, 0) != v) lv_obj_set_style_opa(c, v, 0);
    }
}
static void abo_scroll(lv_event_t *e) { abo_fade(); }
static void abo_put(void) {                                  /* everything where it stands while it is so far open */
    const float m = abo.much * abo.much * (3 - 2 * abo.much); float y = 8; const bool shows = abo.much > 0;
    abo_at(abo.title, y); y += STY_ABOUT_TITLE_GAP;
    for (int i = 0; i < abo.facts; i++) { abo_at(abo.fact[i], y); lv_obj_update_layout(abo.fact[i]); const int h = lv_font_get_line_height(STY_ABOUT_FACT_FONT); y += STY_ABOUT_FACT_GAP + lv_obj_get_height(abo.fact[i]) - h; }
    y += STY_ABOUT_ROW_GAP; const int w = lv_obj_get_width(abo.name), g = (int)lrintf(STY_ABOUT_SIGN_GAP), e = (int)lrintf(2 * STY_ABOUT_SIGN); abo_at(abo.name, y); lv_obj_set_x(abo.name, -(g + e) / 2); lv_obj_align(abo.sign, LV_ALIGN_TOP_MID, (w + g) / 2 , (int)lrintf(y) - 10); lv_obj_align(abo.hit, LV_ALIGN_TOP_MID, 0, (int)lrintf(y - STY_ABOUT_TOUCH));
    for (int i = 0; i < abo.lines; i++) { lv_obj_update_flag(abo.line[i], LV_OBJ_FLAG_HIDDEN, !shows); if (shows) abo_at(abo.line[i], y + abo.line_y[i]); }
    lv_obj_set_style_pad_bottom(abo.box, shows ? 12 : 0, 0);  /* its last row comes to rest clear of the rim */
    lv_obj_update_layout(abo.box); abo_fade(); lv_obj_invalidate(abo.sign);
}
static void abo_moves(void *o, int32_t v) { abo.much = v / 1000.0f; abo_put(); }
static void abo_moved(lv_anim_t *a) { hv_again(abo.s); }
static void abo_turn(lv_event_t *e) {
    abo.open = !abo.open; click_play(); if (abo.open && abo.much <= 0) { abo.much = .001f; abo_put(); }
    lv_obj_scroll_to_y(abo.box, abo.open ? LV_MAX(0, (int)(abo.row_y - STY_ABOUT_TOUCH - STY_SCROLL_FADE)) : 0, LV_ANIM_ON);   /* the row goes up, so that its text can be read at once */
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, abo.box); lv_anim_set_exec_cb(&a, abo_moves); lv_anim_set_values(&a, (int32_t)lrintf(1000 * abo.much), abo.open ? 1000 : 0); lv_anim_set_duration(&a, (uint32_t)(1000 * STY_ABOUT_OPEN_S)); lv_anim_set_completed_cb(&a, abo_moved); lv_anim_start(&a);
}
static void abo_sign(lv_event_t *e) {                        /* it points down, and up once the text is open */
    lv_area_t a; lv_obj_get_coords(abo.sign, &a); const float X = (a.x1 + a.x2 + 1) / 2.0f, Y = (a.y1 + a.y2 + 1) / 2.0f, m = abo.much * abo.much * (3 - 2 * abo.much), d = (1 - 2 * m) * STY_ABOUT_SIGN / 2;
    lv_draw_line_dsc_t q; lv_draw_line_dsc_init(&q); q.color = lv_obj_get_style_text_color(abo.box, 0); q.width = (int)lrintf(STY_ABOUT_LINE); q.round_start = q.round_end = 1; q.opa = lv_obj_get_style_opa(abo.sign, 0);
    for (int s = -1; s <= 1; s += 2) { q.p1.x = X + s * STY_ABOUT_SIGN; q.p1.y = Y - d; q.p2.x = X; q.p2.y = Y + d; lv_draw_line(lv_event_get_layer(e), &q); }
}
static int abo_tabs(void) {                                  /* the names and what is said of each, in columns; they lie before all the other lines */
    tab_row r[6]; int n = 0; r[n++] = says_row(MENU_ABOUT_VERSION, PUCK_VERSION ON_OR_OFF); n += whens(r + n); const size_t room = heap_caps_get_total_size(MALLOC_CAP_DEFAULT), free_ = heap_caps_get_free_size(MALLOC_CAP_DEFAULT); r[n++] = size_row(MENU_ABOUT_MEMORY, room > free_ ? room - free_ : 0, room);
    uint64_t all; const uint64_t left = flash_unused(&all); r[n++] = size_row(MENU_ABOUT_STORAGE, all - left, all); if (abo.has_card) r[n++] = abo.card = about_card();   /* storage: what the chip's parts take, the two places for Jonemo and its settings */
    tabs_make(abo.box, r, n, STY_ABOUT_FACT_FONT, lv_obj_get_style_text_color(abo.title, 0), STY_ABOUT_SOFT, abo.fact); for (int i = 0; i < n; i++) lv_obj_move_to_index(abo.fact[i], i); return abo.tabs = n;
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
static void screen_about(lv_event_t *e) {
    lv_obj_t *s = new_screen(); page_is(s, screen_about); abo_ends(); abo.s = s; lv_obj_add_event_cb(s, abo_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *o = abo.box = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, ABO_HIGH); lv_obj_align(o, LV_ALIGN_TOP_MID, 0, (int)lrintf(LCD_R + STY_ABOUT_TOP * LCD_R) - 8); lv_obj_set_scroll_dir(o, LV_DIR_VER); lv_obj_set_scrollbar_mode(o, LV_SCROLLBAR_MODE_OFF); lv_obj_add_event_cb(o, abo_scroll, LV_EVENT_SCROLL, NULL);
    abo.title = abo_label(lettered(PAGE_ABOUT), STY_ABOUT_TITLE_FONT, 1); abo.row_y = 8 + STY_ABOUT_TITLE_GAP; char b[300]; const char *w;
    if ((abo.has_card = board_has(HAS_CARD))) { sd_room_watch(true); abo.t = lv_timer_create(abo_look, 300, NULL); } abo.facts = abo_tabs(); abo.row_y += abo.facts * STY_ABOUT_FACT_GAP;
    if (board_asks()) abo_fact(board_about(b, sizeof b));
    static const char *const kind[MOTION_KINDS] = { NULL, W_PAGES_MENUS, W_PAGES_GAME, W_PAGES_SING };   /* how smooth the newest motion was, while the frame rate shows */
    for (int k = 1; fps_on() && k < MOTION_KINDS; k++) { frame_times m; if (display_motion_times(k, &m) && m.frame_us) { snprintf(b, sizeof b, W_ABOUT_KIND_FPS_MS_MOST, kind[k], (int)(1000000 / m.frame_us), (int)((m.frame_us + 500) / 1000), (int)((m.worst_us + 500) / 1000)); abo_fact(b); } }
#if ROOMY
    { jspage_pace p; jspage_took(&p); if (p.every > 0) { snprintf(b, sizeof b, "%s: " W_ABOUT_FPS_MS, menu_title("face"), (int)lrintf(1000 / p.every), (int)lrintf(p.script + p.draw)); abo_fact(b); } }   /* the avatar or the clock that was on the glass last */
#endif
    if ((w = crash_last())) abo_fact(w);
#if CONFIG_PUCK_DEV_UPDATE
    if ((w = net_fault())) abo_fact(w);
#endif
    abo.row_y += STY_ABOUT_ROW_GAP; abo.name = abo_label(MENU_ABOUT_WHY, STY_ABOUT_ROW_FONT, 1); lv_obj_set_width(abo.name, LV_SIZE_CONTENT); lv_obj_update_layout(abo.name);
    abo.sign = lv_obj_create(o); lv_obj_remove_style_all(abo.sign); lv_obj_set_size(abo.sign, 2 * (int)STY_ABOUT_SIGN + 6, 20); lv_obj_remove_flag(abo.sign, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(abo.sign, abo_sign, LV_EVENT_DRAW_MAIN, NULL);
    abo.hit = lv_obj_create(o); lv_obj_remove_style_all(abo.hit); lv_obj_set_size(abo.hit, lv_obj_get_width(abo.name) + 60, (int)(2 * STY_ABOUT_TOUCH)); lv_obj_add_event_cb(abo.hit, abo_turn, LV_EVENT_CLICKED, NULL);
    float y = STY_ABOUT_TEXT_GAP; const float step = STY_ABOUT_TEXT_ROW * lv_font_get_line_height(STY_ABOUT_TEXT_FONT) / 1.2f;   /* each row a label of its own, so that it can fade by itself */
    for (int i = 0; i < (int)MENU_N(READING_WHY_SAFE); i++) {
        if (READING_WHY_SAFE[i].needs && !board_has(READING_WHY_SAFE[i].needs)) continue; snprintf(b, sizeof b, "%s", READING_WHY_SAFE[i].p); abo_rows(b, STY_ABOUT_TEXT_FONT, 1e6f, STY_ABOUT_TEXT_W * LCD_R);
        for (char *p = b; p && abo.lines < ABO_ROWS; y += step) { char *const nl = strchr(p, '\n'); if (nl) *nl = 0; abo.line[abo.lines] = abo_label(p, STY_ABOUT_TEXT_FONT, 1); abo.line_y[abo.lines++] = y; p = nl ? nl + 1 : NULL; } y += STY_ABOUT_PART_GAP - step;
    }
    add_back(s, screen_general); abo_put(); show(s);
}
