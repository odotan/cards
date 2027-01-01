/* live_ui.inc: the pages that lay themselves out round the screensaver and the avatar, a part of ui.c. shared/styles.js live.
   Two of them, Settings > Avatar and its Parts, are live: behind what stands on them somebody is drawn, alive, by js/avatar-stage.js through js/jspage.h. He stays in his place */
static struct { lv_obj_t *scr, *wheel; lv_timer_t *t; int side; const float *stand; uint32_t flip; int flipped; } lp;   /* flip, flipped: when which part went on or off */
static void live_gone(lv_event_t *e) { if (lv_event_get_target(e) != lp.scr) return; lv_timer_delete(lp.t); memset(&lp, 0, sizeof lp); }
static void live_stage(void) { jspage_who w = saver_is(); w.who = av_who; w.clock = 0; jspage_stage(&w); }
static void live_room(void) { jspage_room(180 * lp.side * lp.stand[0], 180 * lp.stand[1], lp.stand[2]); }
static void live_tick(lv_timer_t *t) { if (!lp.flip || lp.scr != lv_screen_active() || show_on() || fm.on) return; if (lv_tick_elaps(lp.flip) > STY_CHECK_MS) lp.flip = 0; carousel_set(lp.wheel, carousel_at(lp.wheel)); }
static lv_obj_t *live_page(const char *id, const float *stand) {   /* an avatar has a light page of his own, Jonemo the dark one */
    lv_obj_t *const s = jp_under("CIRCLE_AVATAR", "stage", av_who > 0); memset(&lp, 0, sizeof lp); lp.scr = s; lp.stand = stand; lp.side = cs.turned ? -1 : 1;
    lv_obj_add_event_cb(s, live_gone, LV_EVENT_DELETE, NULL); name_mid(s, id, STY_LIVE_TITLE_Y); live_room(); live_stage(); jp_starts(); return s;
}
static void live_shows(void (*back)(lv_event_t *), void (*here)(lv_event_t *)) { lp.t = lv_timer_create(live_tick, 16, NULL); show_here(lp.scr, here); jp_shows(back); }   /* all that stands on it is there */
/* Settings > Avatar */
static void screen_avatars(lv_event_t *e), screen_parts(lv_event_t *e);
static void avatar_open(lv_event_t *e) { avatar_back = screen_avatars; screen_avatar(e); }
static void screen_avatars(lv_event_t *e) {
    static const menu_do does[] = { { "parts", screen_parts, 0 }, { "avatar", avatar_open, 0 } }; static const float stand[3] = STY_LIVE_AVATARS_STAND, ball[][3] = STY_LIVE_AVATARS_CIRCLES, shade[] = STY_LIVE_AVATARS_SHADES; static EXT_RAM_BSS_ATTR menu_item it[2];
    lv_obj_t *const s = live_page("avatars", stand); const int n = menu_from("avatars", does, MENU_N(does), it, 2);
    for (int i = 0; i < n; i++) round_ball(s, it[i].label, lp.side * ball[i][0], ball[i][1], ball[i][2], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * shade[i])), shade[i] < .45f ? LIGHT : NAVY, it[i].go);
    live_shows(settings_back, screen_avatars);
}
/* What he has on, a wheel with a check box at each name: shared/menu.js parts. A tap on one puts it on him or takes it off */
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
    static const float stand[3] = STY_LIVE_PARTS_STAND, w[4] = STY_LIVE_PARTS_WHEEL; static int at; lv_obj_t *const s = live_page("parts", stand);
    lp.wheel = carousel_make(s, (int)lrintf(LCD_R * (1 + lp.side * w[0])), (int)lrintf(LCD_R * (1 + w[1])), &(carousel){ .n = MENU_CHECKS_PARTS_N, .up = true, .five = true, .wide = (int)lrintf(w[2] * LCD_R), .px = (int)w[3], .item = part_item, .tapped = part_tapped, .ink = LIGHT }, at); live_shows(screen_avatars, screen_parts);
}
/* Settings > Display > Screensaver: four rows, a name or a switch at the left and its wheel at the right. A wheel whose switch is off is small and faint; switched on, it grows in */
enum { SV_AFTER, SV_WHO, SV_KIND, SV_SECS, SV_ROWS };
static struct { lv_obj_t *s, *wheel[SV_ROWS], *sign[SV_ROWS], *unset; float on[SV_ROWS]; lv_timer_t *t; uint32_t last; } sr;   /* on: how far each wheel has grown in */
static bool saver_him_on(void) { return saver_him; }
static bool show_clock_on(void) { return set_clock; }
static bool show_secs_on(void) { return set_secs; }
static bool row_on(int k) { return k == SV_AFTER ? saver_him || set_clock : k == SV_WHO ? saver_him : k == SV_KIND ? set_clock : set_clock && set_secs; }
static void row_look(int k) {
    const float u = ease_soft(sr.on[k]); carousel_look(sr.wheel[k], mixf(STY_SAVER_SMALL, 1, u), u); carousel_ink(sr.wheel[k], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * mixf(STY_SAVER_OFF, 1, u)))); lv_obj_update_flag(sr.wheel[k], LV_OBJ_FLAG_CLICKABLE, row_on(k));
}
static void rows_step(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(sr.last), 60u) / (float)STY_CHANGE_MS; sr.last = lv_tick_get(); bool more = false;
    for (int k = 0; k < SV_ROWS; k++) { const float to = row_on(k); if (sr.on[k] == to) continue; sr.on[k] = to > sr.on[k] ? LV_MIN(to, sr.on[k] + dt) : LV_MAX(to, sr.on[k] - dt); row_look(k); more = true; } if (!more) { lv_timer_delete(t); sr.t = NULL; }
}
static void rows_unset(void) { const bool un = set_clock && !clock_known(); lv_obj_update_flag(sr.unset, LV_OBJ_FLAG_HIDDEN, !un); lv_obj_update_flag(sr.wheel[SV_KIND], LV_OBJ_FLAG_HIDDEN, un); }   /* no clock while the time isn't known */
static void rows_change(void) { rows_unset(); for (int k = 0; k < SV_ROWS; k++) if (sr.sign[k]) sign_again(sr.sign[k], set_caps != 0); if (!sr.t) { sr.last = lv_tick_get(); sr.t = lv_timer_create(rows_step, 16, NULL); } }
static void rows_gone(lv_event_t *e) { if (lv_event_get_target(e) != sr.s) return; if (sr.t) lv_timer_delete(sr.t); memset(&sr, 0, sizeof sr); }
static void saver_him_flip(lv_event_t *e) { click_play(); saver_him = !saver_him; setting_save_int("show_face", saver_him); rows_change(); }
static void show_clock_flip(lv_event_t *e) { click_play(); set_clock = !set_clock; setting_save_int("show_clock", set_clock); rows_change(); }
static void show_secs_flip(lv_event_t *e) { if (!set_clock) return; click_play(); set_secs = !set_secs; setting_save_int("show_secs", set_secs); rows_change(); }
static void avatar_first(void *back) { avatar_back = (lv_event_cb_t)back; screen_avatar(NULL); }   /* he has made none yet */
static void row_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) {
    static const char *const who[MENU_FACE_WHO_N] = MENU_FACE_WHO, *const kind[MENU_FACE_KINDS_N] = MENU_FACE_KINDS, *const way[MENU_FACE_WAYS_N] = MENU_FACE_WAYS; const int k = (int)(intptr_t)ctx, v = k == SV_AFTER ? secs_of(3, i) : 0;
    if (v) snprintf(b, n, "%d " MENU_TIMING_UNIT, v); else strlcpy(b, k == SV_AFTER ? MENU_TIMING_NEVER : k == SV_WHO ? who[i] : k == SV_KIND ? kind[i] : way[i], n);
}
static void row_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx; if (k == SV_AFTER) { tm_turned((void *)(intptr_t)3, i, done); return; } if (!done) return;
    if (k == SV_KIND) setting_save_int("clock_kind", clock_kind = i); else if (k == SV_SECS) setting_save_int("secs", clock_secs = i + 1); else if (i != av_who) { av_who = i; setting_save_int("av_who", i); if (i == 1 && !jspage_kept("CIRCLE_AVATAR")) lv_async_call(avatar_first, (void *)screen_face); }
}
static void saver_now(lv_event_t *e) { came.how = CAME_NOWHERE; click_play(); show_now(); }
static void screen_face(lv_event_t *e) {
    static const menu_do does[] = { { "show_face", saver_him_flip, 0, saver_him_on }, { "show_clock", show_clock_flip, 0, show_clock_on }, { "show_secs", show_secs_flip, 0, show_secs_on } }; static EXT_RAM_BSS_ATTR menu_item it[3]; menu_from("face", does, MENU_N(does), it, 3);
    static const float y[SV_ROWS] = STY_SAVER_ROWS; lv_obj_t *const s = new_screen(); memset(&sr, 0, sizeof sr); sr.s = s; lv_obj_add_event_cb(s, rows_gone, LV_EVENT_DELETE, NULL); no_eyes(s); name_mid(s, "face", STY_LIVE_TITLE_Y);
    const int side = cs.turned ? -1 : 1, n[SV_ROWS] = { SECS[3].n + 1, MENU_FACE_WHO_N, MENU_FACE_KINDS_N, MENU_FACE_WAYS_N }, at[SV_ROWS] = { tm_at(3), av_who, clock_kind, clock_secs - 1 }; const float x0 = LCD_R * (1 + side * STY_SAVER_LEFT), x1 = LCD_R * (1 + side * STY_SAVER_RIGHT);
    for (int k = 0; k < SV_ROWS; k++) {
        const float Y = LCD_R * (1 + y[k]); if (k == SV_AFTER) { lv_obj_t *const l = text(s, MENU_FACE_AFTER, &lv_font_montserrat_16, 140); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_CENTER, (int)lrintf(x0) - LCD_R, (int)lrintf(Y) - LCD_R); }
        else { const menu_item *const m = &it[k - 1]; const sign_what w = { .label = m->label, .caps = set_caps != 0, .on = m->on, .over = k == SV_SECS ? show_clock_on : NULL }; lv_obj_t *const g = sr.sign[k] = sign_make(s, &w, x0, Y - LCD_R * STY_SAVER_UP, LIGHT, NAVY); lv_obj_add_event_cb(g, m->go, LV_EVENT_CLICKED, NULL); }
        sr.wheel[k] = carousel_make(s, (int)lrintf(x1), (int)lrintf(Y), &(carousel){ .n = n[k], .up = true, .wide = (int)lrintf(STY_SAVER_WIDE * LCD_R), .px = STY_SAVER_PX, .item = row_item, .turned = row_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, at[k]); sr.on[k] = row_on(k); row_look(k);
    }
    sr.unset = text(s, MENU_FACE_UNSET, &lv_font_montserrat_16, (int)lrintf(STY_SAVER_WIDE * LCD_R)); lv_obj_set_style_text_color(sr.unset, LIGHT, 0); lv_obj_align(sr.unset, LV_ALIGN_CENTER, (int)lrintf(x1) - LCD_R, (int)lrintf(LCD_R * y[SV_KIND])); rows_unset();
    low_next(s, MENU_FACE_PREVIEW, saver_now, screen_screen); show_here(s, screen_face); show(s);
}
/* Settings > Display > On every page: what stands on the pages. This one has it too, so the choice shows on it */
static void page_who_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { static const char *const w[MENU_PAGE_WHO_N] = MENU_PAGE_WHO; strlcpy(b, w[i], n); }
static void screen_page_face(lv_event_t *e);
static void page_who_turned(void *ctx, int i, bool done) {
    if (!done || i == page_who) return; page_who = i; setting_save_int("page_who", i); own_eyes(); if (i == 1 && !jspage_kept("CIRCLE_AVATAR")) { lv_async_call(avatar_first, (void *)screen_page_face); return; } him_off(); hv_put(lv_screen_active());
}
static void screen_page_face(lv_event_t *e) {
    static const float w[4] = STY_LIVE_PAGE_WHEEL; lv_obj_t *const s = new_screen(); menu_heading(s, menu_title("page_face"));
    carousel_make(s, (int)lrintf(LCD_R * (1 + w[0])), (int)lrintf(LCD_R * (1 + w[1])), &(carousel){ .n = MENU_PAGE_WHO_N, .up = true, .five = true, .wide = (int)lrintf(w[2] * LCD_R), .px = (int)w[3], .item = page_who_item, .turned = page_who_turned, .ink = LIGHT }, page_who); add_back(s, screen_screen); show_here(s, screen_page_face); show(s);
}
