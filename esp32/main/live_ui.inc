/* live_ui.inc: the live pages of Settings > Display > Screensaver, a part of ui.c. shared/styles.js live. Behind what stands on them goes what the screensaver will show: js/avatar-stage.js by js/jspage.h.
   It stands back while somebody is at the page; soon after the last touch the name, the wheels and the circles slide out over the edge, and it has the whole glass. The next touch brings them back, and presses nothing */
enum { LIVE_NAME, LIVE_LEFT, LIVE_RIGHT, LIVE_LOW };        /* over which edge a thing of theirs goes out */
static struct { lv_obj_t *scr, *net, *sign[2]; lv_timer_t *t; struct { lv_obj_t *o; int way; } all[14]; int n, signs, side; const float *stand; bool parts; float o; uint32_t last, flip; int flipped; } lp;   /* o: how far they are out; flip, flipped: when which part went on or off */
static void live_gone(lv_event_t *e) { if (lv_event_get_target(e) != lp.scr) return; lv_timer_delete(lp.t); memset(&lp, 0, sizeof lp); }
static lv_obj_t *live_adds(lv_obj_t *o, int way) { if (lp.n < (int)MENU_N(lp.all)) { lp.all[lp.n].o = o; lp.all[lp.n++].way = way; } return o; }
static bool live_day(bool parts) { return saver_who() > 0 && (parts || !clock_way()); }   /* an avatar has a light page of his own */
static void live_stage(void) { jspage_who w = saver_is(); if (lp.parts) w.clock = 0; jspage_stage(&w); }
static uint32_t live_at; static bool live_grows;            /* who or what just came or went: what is there now grows in, over the page made anew for it */
static void live_room(void) {
    const float o = ease_soft(lp.o), *const s = lp.stand, u = live_grows ? LV_MIN(1.0f, lv_tick_elaps(live_at) / (float)STY_CHANGE_MS) : 1; live_grows = u < 1; jspage_room(180 * lp.side * s[0] * (1 - o), 180 * s[1] * (1 - o), (s[2] + (1 - s[2]) * o) * mixf(STY_CHANGE_COMES, 1, ease_soft(u)));
}
static void live_tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(lp.last), 150u); lp.last = lv_tick_get(); if (lp.scr != lv_screen_active() || show_on() || fm.on || display_sleeping()) return;
    const float to = lv_display_get_inactive_time(NULL) > (uint32_t)(1000 * STY_LIVE_REST_S) ? 1.0f : 0.0f, was = lp.o; lp.o = to > was ? LV_MIN(1.0f, was + dt / STY_LIVE_MS) : LV_MAX(to, was - dt / STY_LIVE_MS); live_room();
    if (lp.o != was) { const float o = ease_soft(lp.o); for (int i = 0; i < lp.n; i++) { const int way = lp.all[i].way; lv_obj_t *const b = lp.all[i].o; if (way == LIVE_LEFT || way == LIVE_RIGHT) lv_obj_set_style_translate_x(b, (int)lrintf((way == LIVE_LEFT ? -1 : 1) * lp.side * STY_LIVE_OUT * LCD_R * o), 0); else lv_obj_set_style_translate_y(b, (int)lrintf((way == LIVE_NAME ? -.5f : .9f) * LCD_R * o), 0); } }
    const bool held = lv_indev_get_next(NULL) && lv_indev_get_state(lv_indev_get_next(NULL)) == LV_INDEV_STATE_PRESSED; if (lp.o > .3f || !held) lv_obj_update_flag(lp.net, LV_OBJ_FLAG_HIDDEN, lp.o <= .3f);   /* the finger that brought them back keeps the net until it lifts */
    if (lp.flip) { if (lv_tick_elaps(lp.flip) > STY_CHECK_MS) lp.flip = 0; carousel_set(lp.all[1].o, carousel_at(lp.all[1].o)); }
}
static lv_obj_t *live_page(const char *id, const float *stand) {
    const bool parts = !strcmp(id, "parts"); lv_obj_t *const s = jp_under("CIRCLE_AVATAR", "stage", live_day(parts)); memset(&lp, 0, sizeof lp); lp.scr = s; lp.stand = stand; lp.parts = parts; lp.side = cs.turned ? -1 : 1; lp.last = lv_tick_get();
    lv_obj_add_event_cb(s, live_gone, LV_EVENT_DELETE, NULL); name_mid(s, id, STY_LIVE_TITLE_Y); live_adds(lv_obj_get_child(s, -1), LIVE_NAME); live_room(); live_stage(); jp_starts(); return s;
}
static void live_shows(void (*back)(lv_event_t *), void (*here)(lv_event_t *)) {   /* all that stands on it is there */
    lv_obj_t *const s = lp.scr, *const n = lp.net = lv_obj_create(s); lv_obj_remove_style_all(n); lv_obj_set_size(n, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(n, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(n, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_HIDDEN);
    lp.t = lv_timer_create(live_tick, 16, NULL); show_here(s, here); jp_shows(back);
}
static lv_obj_t *live_wheel(const float w[4], int way, const carousel *c, int at, bool pale) {   /* w: x, y, how wide and the px of its words; 0 wide: turned sideways; pale: its switch is off, so it stays as it is */
    carousel q = *c; q.up = w[2] > 0; q.wide = (int)lrintf(w[2] * LCD_R); q.px = (int)w[3]; q.ink = pale ? lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * STY_LIVE_ROWS_OFF)) : LIGHT; lv_obj_t *const o = live_adds(carousel_make(lp.scr, (int)lrintf(LCD_R * (1 + lp.side * w[0])), (int)lrintf(LCD_R * (1 + w[1])), &q, at), way); if (pale) lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE); return o;
}
static lv_obj_t *live_word(const char *t, float x, float y, int way, const lv_font_t *f) { lv_obj_t *const l = text(lp.scr, t, f, 200); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_CENTER, (int)lrintf(lp.side * x * LCD_R), (int)lrintf(y * LCD_R)); return live_adds(l, way); }
static void live_things(const char *id, const menu_do *does, int nd, bool (*may)(const char *), const float (*at)[2]) {   /* its switches, at: where, and its circles, those that are about something now */
    static EXT_RAM_BSS_ATTR menu_item it[6]; const int n = menu_from(id, does, nd, it, 6); static const float ball[][3] = STY_LIVE_CIRCLES, shade[] = STY_LIVE_SHADES; lv_obj_t *const s = lp.scr;
    for (int i = 0, k = 0; i < n; i++) {
        if (may && !may(it[i].id)) continue;
        if (it[i].on) { const sign_what w = { .label = it[i].label, .caps = set_caps != 0, .on = it[i].on }; const int m = lp.signs++; lv_obj_t *const g = lp.sign[m] = sign_make(s, &w, LCD_R * (1 + lp.side * at[m][0]), LCD_R * (1 + at[m][1]), LIGHT, NAVY); lv_obj_add_event_cb(g, it[i].go, LV_EVENT_CLICKED, NULL); live_adds(g, at[m][1] > .5f ? LIVE_LOW : LIVE_LEFT); }
        else { live_adds(round_ball(s, it[i].label, lp.side * ball[k][0], ball[k][1], ball[k][2], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * shade[k])), shade[k] < .4f ? LIGHT : NAVY, it[i].go), LIVE_LOW); k++; }
    }
}
/* Whatever is chosen shows at once behind the wheels; what else stands on the page may be another then, or its two colors, and so it is made anew once the finger has let go */
static void live_anew(void *go) { if (lp.scr && lp.scr == lv_screen_active()) { carousel_same(true); ((void (*)(lv_event_t *))go)(NULL); carousel_same(false); } }
static void live_changed(void (*go)(lv_event_t *)) { live_at = lv_tick_get(); live_grows = true; live_room(); live_stage(); lv_async_call(live_anew, (void *)go); }
static void avatar_first(void *p) { screen_avatar(NULL); }  /* he has made none yet */
static void who_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { static const char *const w[MENU_FACE_WHO_N] = MENU_FACE_WHO; strlcpy(b, w[i], n); }
static void who_turned(void *ctx, int i, bool done) {
    if (!done || i == av_who) return; av_who = i; setting_save_int("av_who", i); if (i == 1 && !jspage_kept("CIRCLE_AVATAR")) { lv_async_call(avatar_first, NULL); return; } live_changed(screen_face);
}
static bool saver_him_on(void) { return saver_him; }
static void saver_him_flip(lv_event_t *e) { click_play(); saver_him = !saver_him; setting_save_int("show_face", saver_him); sign_again(lp.sign[0], set_caps != 0); live_changed(screen_face); }
static bool show_clock_on(void) { return set_clock; }
static void show_clock_flip(lv_event_t *e) { click_play(); set_clock = !set_clock; setting_save_int("show_clock", set_clock); sign_again(lp.sign[1], set_caps != 0); live_changed(screen_face); }
static bool face_may(const char *id) { return !strcmp(id, "clocks") ? clock_way() > 0 : !strcmp(id, "avatar") ? saver_who() == 1 : !strcmp(id, "parts") ? saver_who() >= 0 : true; }
static void screen_clocks(lv_event_t *e), screen_parts(lv_event_t *e);
static void kind_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { static const char *const w[MENU_CLOCKS_KINDS_N] = MENU_CLOCKS_KINDS; strlcpy(b, w[i], n); }
static void kind_turned(void *ctx, int i, bool done) { if (!done || i == clock_kind) return; clock_kind = i; setting_save_int("clock_kind", i); live_stage(); }
static void screen_face(lv_event_t *e) {                    /* two rows, each a switch with what belongs to it; the seconds stay with the first one off, because the clock needs them too */
    static const menu_do does[] = { { "show_face", saver_him_flip, 0, saver_him_on }, { "show_clock", show_clock_flip, 0, show_clock_on }, { "clocks", screen_clocks, 0 }, { "parts", screen_parts, 0 }, { "avatar", screen_avatar, 0 } };
    static const float stand[3] = STY_LIVE_ROWS_STAND, who[4] = STY_LIVE_ROWS_WHO, kind[4] = STY_LIVE_ROWS_KIND, after[4] = STY_LIVE_ROWS_AFTER, at[2][2] = STY_LIVE_ROWS_SWITCH; const bool off = !saver_him && !set_clock; void *const ctx = (void *)(intptr_t)3; const int n = secs_at(3, set_saver_on ? set_saver_s : 0);
    live_page("face", stand); live_wheel(who, LIVE_LEFT, &(carousel){ .n = MENU_FACE_WHO_N, .item = who_item, .turned = who_turned }, av_who, !saver_him);
    if (set_clock && !clock_known()) live_word(MENU_FACE_UNSET, kind[0] + .14f, kind[1], LIVE_LEFT, &lv_font_montserrat_16); else live_wheel(kind, LIVE_LEFT, &(carousel){ .n = MENU_CLOCKS_KINDS_N, .item = kind_item, .turned = kind_turned }, clock_kind, !set_clock);
    live_wheel(after, LIVE_RIGHT, &(carousel){ .n = SECS[3].n + 1, .word = STY_CAR_WORD, .item = tm_item, .turned = tm_turned, .rolls = tm_rolls, .ctx = ctx }, n, off);
    lv_obj_t *const l = live_word(MENU_FACE_AFTER, after[0], after[1] + STY_LIVE_ROWS_OVER, LIVE_RIGHT, STY_LIVE_ROWS_FONT); tm_unit[3] = live_word(MENU_TIMING_UNIT, after[0], after[1] + STY_LIVE_ROWS_UNDER, LIVE_RIGHT, STY_LIVE_ROWS_FONT); if (off) for (int i = 0; i < 2; i++) lv_obj_set_style_text_color(i ? l : tm_unit[3], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * STY_LIVE_ROWS_OFF)), 0);
    lv_obj_add_event_cb(tm_unit[3], tm_gone, LV_EVENT_DELETE, NULL); tm_rolls(ctx, n); live_things("face", does, MENU_N(does), face_may, at); live_shows(screen_screen, screen_face);
}
static void sec_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { static const char *const w[MENU_CLOCKS_WAYS_N] = MENU_CLOCKS_WAYS; strlcpy(b, w[i], n); }
static void sec_turned(void *ctx, int i, bool done) { if (!done || i == clock_secs) return; const bool same = !i == !clock_secs; clock_secs = i; setting_save_int("secs", i); if (same) live_stage(); else live_changed(screen_clocks); }
static bool glide_on(void) { return clock_glide; }
static void glide_flip(lv_event_t *e) { click_play(); clock_glide = !clock_glide; setting_save_int("glide", clock_glide); sign_again(lp.sign[0], set_caps != 0); live_stage(); }
static bool clocks_may(const char *id) { return clock_secs > 0; }
static void screen_clocks(lv_event_t *e) {
    static const menu_do does[] = { { "glide", glide_flip, 0, glide_on } }; static const float stand[3] = STY_LIVE_SECONDS_STAND, w[4] = STY_LIVE_SECONDS_WHEEL, at[1][2] = { STY_LIVE_SECONDS_SWITCH }; live_page("clocks", stand);
    live_wheel(w, LIVE_RIGHT, &(carousel){ .n = MENU_CLOCKS_WAYS_N, .five = true, .item = sec_item, .turned = sec_turned }, clock_secs, false); live_things("clocks", does, MENU_N(does), clocks_may, at); live_shows(screen_face, screen_clocks);
}
/* His parts, a wheel with a check box at each name: shared/menu.js parts. A tap on one puts it on him or takes it off */
static bool part_there(int i) { return av_who == 0 ? face_key(parts_box[i].key) < F_N : av_who == 1 ? jspage_has() >> i & 1 : true; }   /* the one chosen has something for that box */
static bool part_on(int i) { if (av_who) return part_there(i) && av_parts >> i & 1; const int k = face_key(parts_box[i].key); return k < F_N && face_set[k]; }
static void part_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) {
    const bool on = part_on(i); float go = on; if (lp.flip && lp.flipped == i) { const float t = ease_soft(LV_MIN(1.0f, lv_tick_elaps(lp.flip) / (float)STY_CHECK_MS)); go = on ? t : 1 - t; } snprintf(b, n, "%c%s", part_there(i) ? CAROUSEL_BOX + (int)lrintf(8 * go) : CAROUSEL_BOX_OFF, parts_box[i].label);
}
static void part_tapped(void *ctx, int i) {
    if (!part_there(i)) return; const int k = face_key(parts_box[i].key), w = face_key(parts_box[i].with); click_play();
    if (av_who) { av_parts ^= 1 << i; setting_save_int("av_parts", av_parts); } else { face_set[k] = !face_set[k]; if (w < F_N) face_set[w] = face_set[k]; face_keep(); } lp.flipped = i; lp.flip = LV_MAX(lv_tick_get(), 1u); live_stage();
}
static void screen_parts(lv_event_t *e) {
    static const float stand[3] = STY_LIVE_PARTS_STAND, w[4] = STY_LIVE_PARTS_WHEEL; static int at; live_page("parts", stand); live_wheel(w, LIVE_LEFT, &(carousel){ .n = MENU_CHECKS_PARTS_N, .five = true, .item = part_item, .tapped = part_tapped }, at, false); live_shows(screen_face, screen_parts);
}
/* Settings > Display > On every page: what stands on the pages. This one has it too, so the choice shows on it */
static void page_who_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { static const char *const w[MENU_PAGE_WHO_N] = MENU_PAGE_WHO; strlcpy(b, w[i], n); }
static void page_who_turned(void *ctx, int i, bool done) {
    if (!done || i == page_who) return; page_who = i; setting_save_int("page_who", i); own_eyes(); if (i == 1 && !jspage_kept("CIRCLE_AVATAR")) { lv_async_call(avatar_first, NULL); return; } him_off(); hv_put(lv_screen_active());
}
static void screen_page_face(lv_event_t *e) {
    static const float w[4] = STY_LIVE_PAGE_WHEEL; lv_obj_t *const s = new_screen(); menu_heading(s, menu_title("page_face"));
    carousel_make(s, (int)lrintf(LCD_R * (1 + w[0])), (int)lrintf(LCD_R * (1 + w[1])), &(carousel){ .n = MENU_PAGE_WHO_N, .up = true, .five = true, .wide = (int)lrintf(w[2] * LCD_R), .px = (int)w[3], .item = page_who_item, .turned = page_who_turned, .ink = LIGHT }, page_who); add_back(s, screen_screen); show_here(s, screen_page_face); show(s);
}
