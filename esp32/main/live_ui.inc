/* live_ui.inc: the pages that lay themselves out round the screensaver and the avatar, a part of ui.c. shared/styles.js live.
   Three of them, Settings > Avatar, its Parts, and the screensaver's Clock, are live: behind what stands on them somebody is drawn, alive, by js/avatar-stage.js through js/jspage.h. He stays in his place */
static struct { lv_obj_t *scr, *wheel; lv_timer_t *t; int side; const float *stand; uint32_t flip, last; int flipped; bool clock, held, parts, turns; float dx; lv_obj_t *name, *secs, *dots, *side_dots, *veil; uint32_t since; int seen; lv_color_t paper, ink; } lp;   /* flip, flipped: when which part went on or off; clock: the page is the clock's, parts: it is Parts, turns: a finger sideways brings another; dx: how far the one on it is beside its place, held: under a finger; veil: the page's color under what is written on the clock's; paper, ink: the page's own two colors, for what is drawn later, when NAVY and LIGHT are those of the page that came after it was made; since: when that was last asked for, seen: how much of it shows, 0 to 16 */
static void live_gone(lv_event_t *e) { if (lv_event_get_target(e) != lp.scr) return; lv_timer_delete(lp.t); memset(&lp, 0, sizeof lp); }
static void live_stage(void) { jspage_who w = saver_is(); w.who = lp.clock ? saver_who() : av_who; w.clock = lp.clock ? clock_face + 1 : 0; if (lp.clock || !av_who) { w.pair = true; w.paper = lv_color_to_u32(lp.paper) & 0xFFFFFF; w.ink[0] = lv_color_to_u32(lp.ink) & 0xFFFFFF; w.ink[1] = lv_color_to_u32(lv_color_mix(lp.ink, lp.paper, 140)) & 0xFFFFFF; } jspage_stage(&w); }
static void live_room(void) { jspage_room(180 * (lp.side * lp.stand[0] + lp.dx), 180 * lp.stand[1], lp.stand[2]); }
static void clocks_seen(int to) {                            /* the name, the dots and the signs, and what lies under them */
    if (to == lp.seen) return; lp.seen = to; lv_obj_t *const o[] = { lp.name, lp.secs, lp.dots, lp.side_dots }; for (int i = 0; i < 4; i++) { lv_obj_set_style_opa(o[i], (lv_opa_t)(255 * to / 16), 0); lv_obj_invalidate(o[i]); } lv_obj_invalidate(lp.veil);
}
static int clocks_left(void) { return lp.held ? 16 : (int)lrintf(16 * LV_CLAMP(0.0f, 1 - (lv_tick_elaps(lp.since) / 1000.0f - STY_LIVE_CLOCKS_STAYS_S) / STY_LIVE_CLOCKS_FADES_S, 1.0f)); }
static uint8_t part_of[MENU_CHECKS_PARTS_N]; static int part_n; static bool part_list(void);   /* what the wheel of Parts has on it, from the top down */
static void live_tick(lv_timer_t *t) {
    if (lp.clock || lp.turns) { const float dt = LV_MIN(lv_tick_elaps(lp.last), 60u) / 1000.0f; lp.last = lv_tick_get(); if (lp.clock) clocks_seen(clocks_left()); if (!lp.dx || lp.held) return; lp.dx *= expf(-STY_LIVE_CLOCKS_PACE * dt); if (fabsf(lp.dx) < .004f) lp.dx = 0; live_room(); return; }
    if (lp.parts && part_list()) carousel_count(lp.wheel, part_n, carousel_at(lp.wheel)); if (!lp.flip || lp.scr != lv_screen_active() || show_on() || fm.on) return; if (lv_tick_elaps(lp.flip) > STY_CHECK_MS) lp.flip = 0; carousel_set(lp.wheel, carousel_at(lp.wheel));
}
static lv_obj_t *live_page(const char *id, const float *stand) {   /* an avatar has a light page of his own, Jonemo and a clock the dark one */
    const bool clock = !strcmp(id, "clocks");
    lv_obj_t *const s = jp_under("CIRCLE_AVATAR", "stage", !clock && av_who > 0); memset(&lp, 0, sizeof lp); lp.scr = s; lp.clock = clock; lp.last = lv_tick_get(); lp.stand = stand; lp.side = cs.turned ? -1 : 1; lp.paper = NAVY; lp.ink = LIGHT;
    lv_obj_add_event_cb(s, live_gone, LV_EVENT_DELETE, NULL); if (!clock) name_mid(s, id, STY_LIVE_TITLE_Y); live_room(); live_stage(); jp_starts(); return s;
}
static void live_shows(void (*back)(lv_event_t *), void (*here)(lv_event_t *)) { lp.t = lv_timer_create(live_tick, 16, NULL); show_here(lp.scr, here); jp_shows(back); }   /* all that stands on it is there */
/* The screensaver's clock: one at a time, as it is. A finger sideways brings the next, and one up or down changes how it shows the seconds, at once */
static const char *const who_names[MENU_FACE_WHO_N] = MENU_FACE_WHO, *const clock_names[MENU_CLOCKS_N] = MENU_CLOCKS, *const secs_names[MENU_CLOCK_SECS_N] = MENU_CLOCK_SECS;
static int secs_is(void) { return set_secs ? clock_secs : 0; }
static bool clock_there(int i) { return i != 4 || saver_him; }   /* nobody there, nobody juggles */
static int clock_by(int i, int by) { do i += by; while (i >= 0 && i < MENU_CLOCKS_N && !clock_there(i)); return i < 0 || i >= MENU_CLOCKS_N ? -1 : i; }
static int clock_is(void) { return clock_there(clock_face) ? clock_face : 3; }
QUICK static void clocks_veil(lv_event_t *e) {
    static uint8_t low[2 * LCD_R], out[2 * LCD_R], tall[2 * LCD_R]; static bool made; lv_layer_t *const la = lv_event_get_layer(e); const lv_area_t *const c = &la->_clip_area, *const b = &la->buf_area; if (la->color_format != LV_COLOR_FORMAT_RGB565 || !lp.seen) return;
    if (!made) { static const float l[2] = STY_LIVE_VEIL_LOW, s[2] = STY_LIVE_VEIL_SIDE, t[2] = STY_LIVE_VEIL_TALL; for (int i = 0; i < 2 * LCD_R; i++) { const float q = (i + .5f - LCD_R) / LCD_R; low[i] = (uint8_t)lrintf(32 * STY_LIVE_VEIL_MUCH * ease_soft((q - l[0]) / (l[1] - l[0]))); out[i] = (uint8_t)lrintf(32 * STY_LIVE_VEIL_MUCH * ease_soft((q - s[0]) / (s[1] - s[0]))); tall[i] = (uint8_t)lrintf(32 * ease_soft((t[0] - fabsf(q)) / (t[0] - t[1]))); } made = true; }
    const uint32_t g = lv_color_to_u16(lp.paper), q = (g | g << 16) & 0x07E0F81F; for (int y = LV_MAX(0, c->y1); y <= LV_MIN(2 * LCD_R - 1, c->y2); y++) {
        if (!low[y] && !tall[y]) continue; uint16_t *px = (uint16_t *)la->draw_buf->data + (y - b->y1) * (int)(la->draw_buf->header.stride / 2) + c->x1 - b->x1;
        for (int x = c->x1; x <= c->x2; x++, px++) { const int m = LV_MAX(low[y], out[lp.side < 0 ? 2 * LCD_R - 1 - x : x] * tall[y] / 32) * lp.seen / 16; if (!m) continue; const uint32_t p = (*px | (uint32_t)*px << 16) & 0x07E0F81F, r = ((p * (32 - m) + q * m) >> 5) & 0x07E0F81F; *px = (uint16_t)(r | r >> 16); }
    }
}
static void clocks_dots(lv_event_t *e) {
    static const float dot[2] = STY_LIVE_CLOCKS_DOT; lv_layer_t *const la = lv_event_get_layer(e); int n = 0, k = 0; for (int i = 0; i < MENU_CLOCKS_N; i++) n += clock_there(i); const float r = dot[0] * LCD_R;
    for (int i = 0; i < MENU_CLOCKS_N; i++) if (clock_there(i)) { const float x = LCD_R + lp.side * (k++ - (n - 1) / 2.0f) * dot[1] * LCD_R, y = LCD_R * (1 + STY_LIVE_CLOCKS_DOTS_Y); lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_opa = (lv_opa_t)(255 * lp.seen / 16); d.bg_color = lv_color_mix(lp.ink, lp.paper, i == clock_is() ? 255 : (uint8_t)(255 * STY_LIVE_CLOCKS_OFF)); lv_draw_rect(la, &d, &(lv_area_t){ (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r), (int)lrintf(y + r) }); }
}
static void secs_dots(lv_event_t *e) {   /* a column of them beside the clock, as the row under it, and over and under it what says that a finger goes up and down */
    static const float dot[2] = STY_LIVE_CLOCKS_DOT, sg[3] = STY_LIVE_SECS_SIGN, stand[3] = STY_LIVE_CLOCKS_STAND; lv_layer_t *const la = lv_event_get_layer(e); const float r = dot[0] * LCD_R, x = LCD_R * (1 + lp.side * STY_LIVE_SECS_X), y = LCD_R * (1 + stand[1]), edge = ((MENU_CLOCK_SECS_N - 1) / 2.0f * dot[1] + STY_LIVE_SECS_SIGN_GAP) * LCD_R;
    for (int i = 0; i < MENU_CLOCK_SECS_N; i++) { const float Y = y + (i - (MENU_CLOCK_SECS_N - 1) / 2.0f) * dot[1] * LCD_R; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_opa = (lv_opa_t)(255 * lp.seen / 16); d.bg_color = lv_color_mix(lp.ink, lp.paper, i == secs_is() ? 255 : (uint8_t)(255 * STY_LIVE_CLOCKS_OFF)); lv_draw_rect(la, &d, &(lv_area_t){ (int)lrintf(x - r), (int)lrintf(Y - r), (int)lrintf(x + r), (int)lrintf(Y + r) }); }
    lv_draw_line_dsc_t l; lv_draw_line_dsc_init(&l); l.color = lp.ink; l.width = LV_MAX(2, (int)lrintf(sg[2] * LCD_R)); l.round_start = l.round_end = 1; l.opa = (lv_opa_t)(255 * lp.seen / 16);
    for (int q = -1; q < 2; q += 2) for (int k = -1; k < 2; k += 2) { l.p1.x = x + k * sg[0] * LCD_R; l.p1.y = y + q * (edge - sg[1] * LCD_R); l.p2.x = x; l.p2.y = y + q * (edge + sg[1] * LCD_R); lv_draw_line(la, &l); }
}
static void clocks_name(void) {   /* the clock's, and under it, smaller, what shows its seconds */
    lv_label_set_text(lp.name, LT(clock_names[clock_is()])); char b[48]; snprintf(b, sizeof b, secs_is() ? MENU_CLOCK_SECS_IS : "%s", LT(secs_names[secs_is()])); lv_label_set_text(lp.secs, b);
    lv_obj_align(lp.name, LV_ALIGN_CENTER, 0, (int)lrintf(STY_LIVE_CLOCKS_NAME_Y * LCD_R)); lv_obj_align(lp.secs, LV_ALIGN_CENTER, 0, (int)lrintf(STY_LIVE_SECS_Y * LCD_R)); lv_obj_invalidate(lp.dots); lv_obj_invalidate(lp.side_dots);
}
static bool secs_go(int by) { const int to = secs_is() + by; if (to < 0 || to >= MENU_CLOCK_SECS_N) return false; setting_save_int("show_secs", set_secs = to > 0); if (to) setting_save_int("secs", clock_secs = to); click_play(); live_stage(); clocks_name(); return true; }
static void clocks_finger(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); static int x0, y0, way; static lv_point_t p0; static uint32_t t0; static bool went; lp.since = lv_tick_get();   /* way: 0 not told yet, 1 sideways, 2 up or down; went: that one has changed something already */
    if (c == LV_EVENT_PRESSED) { p0 = p; x0 = p.x - (int)lrintf(lp.dx * LCD_R); y0 = p.y; way = lp.dx != 0; went = false; t0 = lv_tick_get(); lp.held = true; return; } if (!lp.held) return;
    if (!way && c == LV_EVENT_PRESSING) { const int dx = LV_ABS(p.x - p0.x), dy = LV_ABS(p.y - p0.y); if (LV_MAX(dx, dy) < 8) return; way = dx >= dy ? 1 : 2; }
    if (way == 2) {
        const float up = (y0 - p.y) / (float)LCD_R, far = c == LV_EVENT_PRESSING ? went ? STY_LIVE_SECS_STEP : STY_LIVE_CLOCKS_GO : !went && c == LV_EVENT_RELEASED && lv_tick_elaps(t0) < 250 ? STY_LIVE_CLOCKS_GO / 2 : 9;
        if (fabsf(up) >= far) { y0 = p.y; went = true; secs_go(up > 0 ? 1 : -1); } if (c != LV_EVENT_PRESSING) lp.held = false; return;
    }
    const float d = (p.x - x0) / (float)LCD_R; const int by = d * lp.side < 0 ? 1 : -1, to = clock_by(clock_is(), by);
    if (c == LV_EVENT_PRESSING) { lp.dx = to < 0 ? d * STY_LIVE_CLOCKS_END : d; live_room(); return; }
    lp.held = false; if (c != LV_EVENT_RELEASED || to < 0 || fabsf(d) < STY_LIVE_CLOCKS_GO * (lv_tick_elaps(t0) < 250 ? .5f : 1)) return;
    setting_save_int("clock_face", clock_face = to); click_play(); lp.dx = (d < 0 ? 1 : -1) * STY_LIVE_CLOCKS_FROM; live_room(); live_stage(); clocks_name();
}
static void screen_face(lv_event_t *e);
static void screen_clocks(lv_event_t *e) {
    static const float stand[3] = STY_LIVE_CLOCKS_STAND; lv_obj_t *const s = live_page("clocks", stand); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(jp.o, clocks_finger, pull_when[i], NULL);
    lp.veil = lv_obj_create(s); lv_obj_remove_style_all(lp.veil); lv_obj_set_size(lp.veil, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(lp.veil, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(lp.veil, clocks_veil, LV_EVENT_DRAW_MAIN, NULL);
    lp.dots = lv_obj_create(s); lv_obj_remove_style_all(lp.dots); lv_obj_set_size(lp.dots, LCD_R, LCD_R / 10); lv_obj_align(lp.dots, LV_ALIGN_CENTER, 0, (int)lrintf(STY_LIVE_CLOCKS_DOTS_Y * LCD_R)); lv_obj_remove_flag(lp.dots, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(lp.dots, clocks_dots, LV_EVENT_DRAW_MAIN, NULL);
    lp.side_dots = lv_obj_create(s); lv_obj_remove_style_all(lp.side_dots); lv_obj_set_size(lp.side_dots, LCD_R / 8, LCD_R / 2); lv_obj_align(lp.side_dots, LV_ALIGN_CENTER, (int)lrintf(lp.side * STY_LIVE_SECS_X * LCD_R), (int)lrintf(stand[1] * LCD_R)); lv_obj_remove_flag(lp.side_dots, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(lp.side_dots, secs_dots, LV_EVENT_DRAW_MAIN, NULL); lp.since = lv_tick_get(); lp.seen = 16;
    lp.secs = lv_label_create(s); lv_obj_set_style_text_font(lp.secs, STY_LIVE_SECS_FONT, 0); lv_obj_set_style_text_color(lp.secs, lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * STY_LIVE_SECS_INK)), 0);
    lp.name = lv_label_create(s); lv_obj_set_style_text_font(lp.name, STY_LIVE_CLOCKS_FONT, 0); lv_obj_set_style_text_color(lp.name, LIGHT, 0); clocks_name(); live_shows(screen_face, screen_clocks);
}
/* Settings > Avatar, and a tap on the avatar's name on Screensaver, as the clock's opens its own: whoever is chosen, alive. A finger sideways brings the next, and the one that shows is the one chosen */
static void screen_avatars(lv_event_t *e), screen_parts(lv_event_t *e); static lv_event_cb_t avatars_back; static float avatars_from; static bool avatars_same;   /* avatars_back: where it was opened, NULL for Settings; from: the new one comes in from that far beside; same: the page is the one that was up, for another */
static void avatar_open(lv_event_t *e) { avatar_back = screen_avatars; screen_avatar(e); }
static bool who_there(int i) { return i != 1 || jspage_kept("CIRCLE_AVATAR") || av_who == 1; }   /* none made yet: then there is no My avatar to turn to */
static int who_by(int i, int by) { do i += by; while (i >= 0 && i < MENU_FACE_WHO_N && !who_there(i)); return i < 0 || i >= MENU_FACE_WHO_N ? -1 : i; }
static void who_dots(lv_event_t *e) {
    static const float dot[2] = STY_LIVE_CLOCKS_DOT; int n = 0, k = 0; for (int i = 0; i < MENU_FACE_WHO_N; i++) n += who_there(i); const float r = dot[0] * LCD_R, y = LCD_R * (1 + STY_LIVE_AVATARS_DOTS_Y);
    for (int i = 0; i < MENU_FACE_WHO_N; i++) if (who_there(i)) { const float x = LCD_R + lp.side * (k++ - (n - 1) / 2.0f) * dot[1] * LCD_R; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = lv_color_mix(lp.ink, lp.paper, i == av_who ? 255 : (uint8_t)(255 * STY_LIVE_CLOCKS_OFF)); lv_draw_rect(lv_event_get_layer(e), &d, &(lv_area_t){ (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r), (int)lrintf(y + r) }); }
}
static void avatars_anew(void *x) { if (lp.scr != lv_screen_active()) return; came.how = CAME_NOWHERE; avatars_same = true; screen_avatars(NULL); }
static void who_finger(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); static int x0; static uint32_t t0; if (c == LV_EVENT_PRESSED) { x0 = p.x - (int)lrintf(lp.dx * LCD_R); t0 = lv_tick_get(); lp.held = true; return; } if (!lp.held) return;
    const float d = (p.x - x0) / (float)LCD_R; const int by = d * lp.side < 0 ? 1 : -1, to = who_by(av_who, by); if (c == LV_EVENT_PRESSING) { lp.dx = to < 0 ? d * STY_LIVE_CLOCKS_END : d; live_room(); return; }
    lp.held = false; if (c != LV_EVENT_RELEASED || to < 0 || fabsf(d) < STY_LIVE_CLOCKS_GO * (lv_tick_elaps(t0) < 250 ? .5f : 1)) return; av_who = to; setting_save_int("av_who", to); click_play(); avatars_from = (d < 0 ? 1 : -1) * STY_LIVE_CLOCKS_FROM; lv_async_call(avatars_anew, NULL);   /* his page has other colors than the one before, so it is made anew under him */
}
static void screen_avatars(lv_event_t *e) {
    static const menu_do does[] = { { "parts", screen_parts, 0 }, { "avatar", avatar_open, 0 } }; static const float stand[3] = STY_LIVE_AVATARS_STAND, ball[][3] = STY_LIVE_AVATARS_CIRCLES, shade[] = STY_LIVE_AVATARS_SHADES; static EXT_RAM_BSS_ATTR menu_item it[2]; const bool same = avatars_same; const float from = avatars_from; avatars_same = false; avatars_from = 0;
    lv_obj_t *const s = live_page("avatars", stand); const int n = menu_from("avatars", does, MENU_N(does), it, 2); lp.turns = true; lp.dx = from; live_room(); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(jp.o, who_finger, pull_when[i], NULL);
    lp.name = lv_label_create(s); lv_obj_set_style_text_font(lp.name, STY_LIVE_CLOCKS_FONT, 0); lv_obj_set_style_text_color(lp.name, LIGHT, 0); lv_label_set_text(lp.name, LT(who_names[av_who])); lv_obj_align(lp.name, LV_ALIGN_CENTER, 0, (int)lrintf(STY_LIVE_AVATARS_NAME_Y * LCD_R));
    lp.dots = lv_obj_create(s); lv_obj_remove_style_all(lp.dots); lv_obj_set_size(lp.dots, LCD_R, LCD_R / 10); lv_obj_align(lp.dots, LV_ALIGN_CENTER, 0, (int)lrintf(STY_LIVE_AVATARS_DOTS_Y * LCD_R)); lv_obj_remove_flag(lp.dots, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(lp.dots, who_dots, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_t *b[2]; for (int i = 0; i < n; i++) b[i] = round_ball(s, it[i].label, lp.side * ball[i][0], ball[i][1], ball[i][2], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * shade[i])), shade[i] < .45f ? LIGHT : NAVY, it[i].go);
    live_shows(avatars_back ? avatars_back : settings_back, screen_avatars); for (int i = 0; i < n && !same; i++) round_falls(b[i], lp.side * ball[i][0] * LCD_R, 140 * i);
}
/* What he has on, a wheel with a check mark at each name: shared/menu.js parts. A tap on one puts it on him or takes it off */
static bool part_there(int i) { const check_box *const b = &parts_box[i]; return b->fixed || (av_who ? b->bit >= 0 && (av_who != 1 || jspage_has() >> b->bit & 1) : face_key(b->key) < F_N); }   /* the one chosen has something for that box */
static bool part_on(int i) { const check_box *const b = &parts_box[i]; if (b->fixed) return true; if (av_who) return part_there(i) && av_parts >> b->bit & 1; const int k = face_key(b->key); return k < F_N && face_set[k]; }
static const char *part_name(int i) {                       /* what is at his neck is called by what it is, where that is known */
    static const char *const neck[] = MENU_NECKS; const check_box *const b = &parts_box[i]; if (!b->his || av_who > 1) return LT(b->label); const int k = jspage_has() >> 16; return !av_who ? LT(b->his) : k > 0 && k < (int)(sizeof neck / sizeof *neck) ? LT(neck[k]) : LT(b->label);
}
static bool part_list(void) { int n = 0; bool news = false; for (int i = 0; i < MENU_CHECKS_PARTS_N; i++) if (part_there(i)) { news |= n >= part_n || part_of[n] != i; part_of[n++] = (uint8_t)i; } news |= n != part_n; part_n = n; return news; }
static void part_item(void *ctx, int k, char *b, size_t n, const lv_image_dsc_t **pic) {
    const int i = part_of[k]; const bool on = part_on(i); int go = on ? CAROUSEL_CHOSEN : 0; if (lp.flip && lp.flipped == i) { const float t = LV_MIN(.999f, lv_tick_elaps(lp.flip) / (float)STY_CHECK_MS); go = on ? 3 + (int)(10 * t) : 2 - (int)(3 * t); } snprintf(b, n, "%c%s", parts_box[i].fixed ? CAROUSEL_FIXED : CAROUSEL_BOX + go, part_name(i));
}
static void part_tapped(void *ctx, int at) {
    const int i = part_of[at], k = face_key(parts_box[i].key); click_play(); if (parts_box[i].fixed) { flip_wiggle(lp.wheel); return; }
    if (av_who) { av_parts ^= 1 << parts_box[i].bit; setting_save_int("av_parts", av_parts); } else { face_set[k] = !face_set[k]; face_keep(); } lp.flipped = i; lp.flip = LV_MAX(lv_tick_get(), 1u); live_stage();
}
QUICK static void veil_draw(lv_event_t *e) {               /* he stands under the wheel, and the page's own color softly over him there, so that the names can be read on whatever he wears */
    static const float v[3] = STY_LIVE_PARTS_VEIL; static uint8_t much[2 * LCD_R]; lv_layer_t *const la = lv_event_get_layer(e); const lv_area_t *const c = &la->_clip_area, *const b = &la->buf_area; if (la->color_format != LV_COLOR_FORMAT_RGB565) return;
    if (!much[0]) for (int i = 0; i < 2 * LCD_R; i++) much[i] = (uint8_t)lrintf(32 * v[0] * (1 - ease_soft(((i + .5f - LCD_R) / LCD_R - v[1]) / (v[2] - v[1]))));
    const uint32_t g = lv_color_to_u16(lp.paper), q = (g | g << 16) & 0x07E0F81F; for (int y = c->y1; y <= c->y2; y++) {
        uint16_t *px = (uint16_t *)la->draw_buf->data + (y - b->y1) * (int)(la->draw_buf->header.stride / 2) + c->x1 - b->x1;
        for (int x = c->x1; x <= c->x2; x++, px++) { const int m = much[lp.side < 0 ? 2 * LCD_R - 1 - x : x]; if (!m) continue; const uint32_t p = (*px | (uint32_t)*px << 16) & 0x07E0F81F, r = ((p * (32 - m) + q * m) >> 5) & 0x07E0F81F; *px = (uint16_t)(r | r >> 16); }
    }
}
static lv_obj_t *side_veil(lv_obj_t *s, int side) {
    static const float v[3] = STY_LIVE_PARTS_VEIL; const int w = (int)lrintf(LCD_R * (1 + v[2])); lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, w, 2 * LCD_R); lv_obj_set_pos(o, side < 0 ? 2 * LCD_R - w : 0, 0); return o;
}
static void screen_parts(lv_event_t *e) {
    static const float stand[3] = STY_LIVE_PARTS_STAND, w[4] = STY_LIVE_PARTS_WHEEL; lv_obj_t *const s = live_page("parts", stand); lp.parts = true; part_list(); lv_obj_add_event_cb(side_veil(s, lp.side), veil_draw, LV_EVENT_DRAW_MAIN, NULL);
    lp.wheel = carousel_make(s, (int)lrintf(LCD_R * (1 + lp.side * w[0])), (int)lrintf(LCD_R * (1 + w[1])), &(carousel){ .n = part_n, .up = true, .high = (int)lrintf(STY_LIVE_PARTS_HIGH * LCD_R), .step_deg = STY_LIVE_PARTS_STEP, .runs = true, .wide = (int)lrintf(w[2] * LCD_R), .px = (int)w[3], .item = part_item, .tapped = part_tapped, .ink = LIGHT }, LV_MIN(STY_LIVE_PARTS_FIRST, part_n - 1)); live_shows(screen_avatars, screen_parts);
}
/* Settings > Display > Screensaver: four rows. Each name ends at the middle line, its check mark stands on that, and what belongs to it begins on the other side: a wheel, or for the seconds a choice of two. What is off is small and faint; switched on, it grows in */
enum { SV_AFTER, SV_WHO, SV_KIND, SV_SECS, SV_ROWS };
enum { EV_EYES, EV_CLOCK, EV_SIZE, EV_ROWS };              /* the rows of On every page, which is laid out the same way */
static struct { lv_obj_t *s, *wheel[SV_ROWS], *sign[SV_ROWS], *ways, *arrow[SV_ROWS], *unset; float on[SV_ROWS], at; int side; lv_timer_t *t; uint32_t last; lv_obj_t *name; bool every; } sr;   /* on: how far each has grown in; ways: Jump or Glide; arrow: after the names that open a page; at: where the avatars' wheel stands; side: -1 from right to left */
static const char *const glide_names[MENU_FACE_GLIDES_N] = MENU_FACE_GLIDES;
static bool saver_him_on(void) { return saver_him; }
static bool show_clock_on(void) { return set_clock; }
static bool show_secs_on(void) { return set_secs; }
static bool secs_shown(void) { return set_clock && set_secs; }
static int glide_at(void) { return clock_glide; }
static bool row_on(int k) { return sr.every ? k == EV_EYES ? page_eyes : k < EV_ROWS && page_clock : k == SV_AFTER ? saver_him || set_clock : k == SV_WHO ? saver_him : k == SV_KIND ? set_clock : secs_shown(); }   /* every: the page is On every page */
static float row_x(float u) { return LCD_R * (1 + sr.side * u); }
static float word_wide(const char *t) { lv_point_t z; lv_text_get_size(&z, LT(t), &lv_font_montserrat_20, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return z.x; }
static void arrow_at(int k) {                               /* right after the word in front, and between two words on its way from one's end to the other's */
    static const float a[4] = STY_SAVER_ARROW; lv_obj_t *const o = sr.arrow[k]; if (!o) return; const int i = k == SV_WHO ? LV_CLAMP(0, (int)floorf(sr.at), MENU_FACE_WHO_N - 1) : 0, j = k == SV_WHO ? LV_MIN(i + 1, MENU_FACE_WHO_N - 1) : 0; const float u = ease_soft(sr.on[k]), f = k == SV_WHO ? LV_CLAMP(0.0f, sr.at - i, 1.0f) : 0, w = k == SV_WHO ? mixf(word_wide(who_names[i]), word_wide(who_names[j]), f) : word_wide(clock_names[clock_is()]), mid = STY_SAVER_WIDE / 2, z = mixf(STY_SAVER_SMALL, 1, u);
    lv_obj_align(o, LV_ALIGN_CENTER, (int)lrintf(row_x(STY_SAVER_GAP + mid + (w / LCD_R - mid) * z + a[0] + a[1])) - LCD_R, lv_obj_get_y_aligned(o)); lv_obj_set_style_opa(o, (lv_opa_t)lrintf(255 * mixf(STY_SAVER_OFF, 1, u)), 0);
}
static void arrow_draw(lv_event_t *e) {
    static const float a[4] = STY_SAVER_ARROW; lv_obj_t *const o = lv_event_get_target(e); lv_area_t b; lv_obj_get_coords(o, &b); const float x = (b.x1 + b.x2 + 1) / 2.0f, y = (b.y1 + b.y2 + 1) / 2.0f, w = a[1] * LCD_R * sr.side, h = a[2] * LCD_R; lv_draw_line_dsc_t l; lv_draw_line_dsc_init(&l); l.color = LIGHT; l.width = LV_MAX(2, (int)lrintf(a[3] * LCD_R)); l.round_start = l.round_end = 1; l.opa = lv_obj_get_style_opa_recursive(o, 0);
    for (int q = -1; q < 2; q += 2) { l.p1.x = x - w; l.p1.y = y + q * h; l.p2.x = x + w; l.p2.y = y; lv_draw_line(lv_event_get_layer(e), &l); }
}
static void row_look(int k) {
    if (k == SV_SECS) { if (sr.ways) sign_again(sr.ways, false); return; } const float u = ease_soft(sr.on[k]); if (sr.every && k == EV_SIZE && sr.name) lv_obj_set_style_text_color(sr.name, lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * mixf(STY_SAVER_OFF, 1, u))), 0); carousel_look(sr.wheel[k], mixf(STY_SAVER_SMALL, 1, u), u); carousel_ink(sr.wheel[k], lv_color_mix(LIGHT, NAVY, (uint8_t)lrintf(255 * mixf(STY_SAVER_OFF, 1, u)))); arrow_at(k); lv_obj_update_flag(sr.wheel[k], LV_OBJ_FLAG_CLICKABLE, row_on(k));
}
static void rows_step(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(sr.last), 60u) / (float)STY_CHANGE_MS; sr.last = lv_tick_get(); bool more = false;
    for (int k = 0; k < SV_ROWS; k++) { const float to = row_on(k); if (sr.on[k] == to) continue; sr.on[k] = to > sr.on[k] ? LV_MIN(to, sr.on[k] + dt) : LV_MAX(to, sr.on[k] - dt); row_look(k); more = true; } if (!more) { lv_timer_delete(t); sr.t = NULL; }
}
static void rows_unset(void) { if (sr.every) return; const bool un = set_clock && !clock_known(); lv_obj_update_flag(sr.unset, LV_OBJ_FLAG_HIDDEN, !un); lv_obj_update_flag(sr.wheel[SV_KIND], LV_OBJ_FLAG_HIDDEN, un); lv_obj_update_flag(sr.arrow[SV_KIND], LV_OBJ_FLAG_HIDDEN, un); }   /* no clock while the time isn't known */
static void rows_change(void) { rows_unset(); for (int k = 0; k < SV_ROWS; k++) if (sr.sign[k]) sign_again(sr.sign[k], set_caps != 0); if (!sr.t) { sr.last = lv_tick_get(); sr.t = lv_timer_create(rows_step, 16, NULL); } }
static void rows_gone(lv_event_t *e) { if (lv_event_get_target(e) != sr.s) return; if (sr.t) lv_timer_delete(sr.t); memset(&sr, 0, sizeof sr); }
static void saver_him_flip(lv_event_t *e) { click_play(); saver_him = !saver_him; carousel_set(sr.wheel[SV_KIND], 0); setting_save_int("show_face", saver_him); rows_change(); arrow_at(SV_KIND); }
static void show_clock_flip(lv_event_t *e) { click_play(); set_clock = !set_clock; setting_save_int("show_clock", set_clock); rows_change(); }
static void show_secs_flip(lv_event_t *e) { if (!set_clock) return; click_play(); set_secs = !set_secs; setting_save_int("show_secs", set_secs); rows_change(); }   /* which way they are shown stays as it was */
static void glide_tap(lv_event_t *e) {
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (!secs_shown()) return; const int i = sign_choice(lv_event_get_target(e), p.x); if (i == clock_glide) return; click_play(); clock_glide = i; setting_save_int("glide", i); sign_again(sr.ways, false);
}
static void avatar_first(void *back) { avatar_back = (lv_event_cb_t)back; screen_avatar(NULL); }   /* he has made none yet */
static void row_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) {
    const int k = (int)(intptr_t)ctx, v = k == SV_AFTER ? secs_of(3, i) : 0; *b++ = sr.side < 0 ? CAROUSEL_RIGHT : CAROUSEL_LEFT; n--;
    if (v) snprintf(b, n, "%d %s", v, MENU_TIMING_UNIT); else strlcpy(b, k == SV_AFTER ? MENU_TIMING_NEVER : LT(k == SV_KIND ? clock_names[clock_is()] : who_names[i]), n);
}
static void row_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx; if (k == SV_AFTER) { tm_turned((void *)(intptr_t)3, i, done); return; } if (!done || k == SV_KIND) return;
    if (i != av_who) { av_who = i; setting_save_int("av_who", i); if (i == 1 && !jspage_kept("CIRCLE_AVATAR")) lv_async_call(avatar_first, (void *)screen_face); }
}
static void row_rolls(void *ctx, float at) { sr.at = at; arrow_at(SV_WHO); }
static void clock_opens(void *ctx, int i) { came.how = CAME_IN; lv_async_call((lv_async_cb_t)screen_clocks, NULL); }   /* a tap on the clock's name */
static void avatars_open(void *x) { came.how = CAME_IN; avatars_back = screen_face; screen_avatars(NULL); }
static void avatar_opens(void *ctx, int i) { if (i == av_who) lv_async_call(avatars_open, NULL); }   /* and on the avatar's; one beside it only comes to the front */
static void saver_now(lv_event_t *e) { came.how = CAME_NOWHERE; click_play(); show_now(); }
static void screen_face(lv_event_t *e) {
    static const menu_do does[] = { { "show_face", saver_him_flip, 0, saver_him_on }, { "show_clock", show_clock_flip, 0, show_clock_on }, { "show_secs", show_secs_flip, 0, show_secs_on } }; static EXT_RAM_BSS_ATTR menu_item it[3]; menu_from("face", does, MENU_N(does), it, 3);
    static const float y[SV_ROWS] = STY_SAVER_ROWS, wh[3] = STY_SAVER_WHEEL, ar[4] = STY_SAVER_ARROW; lv_obj_t *const s = new_screen(); if (sr.t) lv_timer_delete(sr.t); memset(&sr, 0, sizeof sr); sr.s = s; sr.side = cs.turned ? -1 : 1; sr.at = av_who; lv_obj_add_event_cb(s, rows_gone, LV_EVENT_DELETE, NULL); no_eyes(s); name_mid(s, "face", STY_LIVE_TITLE_Y);
    const int n[SV_ROWS] = { SECS[3].n + 1, MENU_FACE_WHO_N, 1 }, at[SV_ROWS] = { tm_at(3), av_who, 0 }; const float x1 = row_x(STY_SAVER_GAP + STY_SAVER_WIDE / 2);
    for (int k = 0; k < SV_ROWS; k++) {
        const float Y = LCD_R * (1 + y[k]); sr.on[k] = row_on(k);
        if (k == SV_AFTER) { lv_obj_t *const l = text(s, MENU_FACE_AFTER, STY_SAVER_NAME_FONT, 0); lv_label_set_long_mode(l, LV_LABEL_LONG_CLIP); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_update_layout(l); lv_obj_align(l, LV_ALIGN_CENTER, (int)lrintf(row_x(-STY_SAVER_GAP) - sr.side * lv_obj_get_width(l) / 2.0f) - LCD_R, (int)lrintf(Y) - LCD_R); }
        else { const menu_item *const m = &it[k - 1]; const sign_what w = { .label = m->label, .caps = set_caps != 0, .on = m->on, .box = true, .row = ROW_MIDDLE, .turned = sr.side < 0, .over = k == SV_SECS ? show_clock_on : NULL }; lv_obj_t *const g = sr.sign[k] = sign_make(s, &w, LCD_R, Y, LIGHT, NAVY); lv_obj_add_event_cb(g, m->go, LV_EVENT_CLICKED, NULL); }
        if (k == SV_SECS) {
            const sign_what w = { .label = "", .at = glide_at, .names = glide_names, .n = MENU_FACE_GLIDES_N, .over = secs_shown }; float all = 0; for (int i = 0; i < MENU_FACE_GLIDES_N; i++) all += sign_wide(&w, i); sr.ways = sign_make(s, &w, row_x(STY_SAVER_GAP + all / LCD_R / 2), Y, LIGHT, NAVY); lv_obj_add_event_cb(sr.ways, glide_tap, LV_EVENT_CLICKED, NULL); continue;
        }
        sr.wheel[k] = carousel_make(s, (int)lrintf(x1), (int)lrintf(Y), &(carousel){ .n = n[k], .up = true, .high = (int)lrintf(wh[0] * LCD_R), .step_deg = wh[1], .beside = wh[2], .wide = (int)lrintf(STY_SAVER_WIDE * LCD_R), .px = STY_SAVER_PX, .item = row_item, .turned = row_turned, .tapped = k == SV_KIND ? clock_opens : k == SV_WHO ? avatar_opens : NULL, .rolls = k == SV_WHO ? row_rolls : NULL, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, at[k]);
        if (k != SV_AFTER) { lv_obj_t *const o = sr.arrow[k] = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, (int)lrintf(2 * ar[1] * LCD_R) + 6, (int)lrintf(2 * ar[2] * LCD_R) + 6); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_align(o, LV_ALIGN_CENTER, 0, (int)lrintf(Y) - LCD_R + 1); lv_obj_add_event_cb(o, arrow_draw, LV_EVENT_DRAW_MAIN, NULL); } row_look(k);
    }
    sr.unset = text(s, MENU_FACE_UNSET, &lv_font_montserrat_16, (int)lrintf(STY_SAVER_WIDE * LCD_R)); lv_obj_set_style_text_align(sr.unset, sr.side < 0 ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT, 0); lv_obj_set_style_text_color(sr.unset, LIGHT, 0); lv_obj_align(sr.unset, LV_ALIGN_CENTER, (int)lrintf(x1) - LCD_R, (int)lrintf(LCD_R * y[SV_KIND])); rows_unset();
    low_next(s, MENU_FACE_PREVIEW, saver_now, screen_screen); show_here(s, screen_face); show(s);
}
/* Settings > Display > On every page: three rows as on Screensaver. Eyes, and whose; Clock, and which; how large the time is. His eyes and the time stand at this page's top as on every other, so each choice shows at once */
static bool page_eyes_on(void) { return page_eyes; }
static bool page_clock_on(void) { return page_clock; }
static void screen_page_face(lv_event_t *e);
static void every_again(void) { own_eyes(); hv_put(lv_screen_active()); }   /* from where he is, never in from over the edge */
static void page_eyes_flip(lv_event_t *e) { click_play(); page_eyes = !page_eyes; setting_save_int("page_eyes", page_eyes); rows_change(); every_again(); }
static void page_clock_flip(lv_event_t *e) { click_play(); page_clock = !page_clock; setting_save_int("page_clock", page_clock); rows_change(); every_again(); }
static void every_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) {
    static const char *const who[MENU_PAGE_WHO_N] = MENU_PAGE_WHO, *const kinds[MENU_PAGE_KINDS_N] = MENU_PAGE_KINDS, *const sizes[MENU_PAGE_SIZES_N] = MENU_PAGE_SIZES; const int k = (int)(intptr_t)ctx;
    *b++ = sr.side < 0 ? CAROUSEL_RIGHT : CAROUSEL_LEFT; strlcpy(b, LT((k == EV_EYES ? who : k == EV_CLOCK ? kinds : sizes)[i]), n - 1);
}
static void every_turned(void *ctx, int i, bool done) {
    static const char *const key[EV_ROWS] = { "page_av", "page_hands", "page_size" }; const int k = (int)(intptr_t)ctx; int *const v = k == EV_EYES ? &page_av : k == EV_CLOCK ? &page_hands : &page_size; if (!done || i == *v) return;
    *v = i; setting_save_int(key[k], i); if (k == EV_EYES && i == 1 && !jspage_kept("CIRCLE_AVATAR")) { own_eyes(); lv_async_call(avatar_first, (void *)screen_page_face); return; } every_again();   /* he has made none yet */
}
static void screen_page_face(lv_event_t *e) {
    static const menu_do does[] = { { "page_eyes", page_eyes_flip, 0, page_eyes_on }, { "page_clock", page_clock_flip, 0, page_clock_on } }; static EXT_RAM_BSS_ATTR menu_item it[2]; menu_from("page_face", does, MENU_N(does), it, 2);
    static const float y[EV_ROWS] = STY_EVERY_ROWS, wh[3] = STY_SAVER_WHEEL; lv_obj_t *const s = new_screen(); if (sr.t) lv_timer_delete(sr.t); memset(&sr, 0, sizeof sr); sr.s = s; sr.every = true; sr.side = cs.turned ? -1 : 1; lv_obj_add_event_cb(s, rows_gone, LV_EVENT_DELETE, NULL); name_mid(s, "page_face", STY_EVERY_TITLE_Y);
    const int n[EV_ROWS] = { MENU_PAGE_WHO_N, MENU_PAGE_KINDS_N, MENU_PAGE_SIZES_N }, at[EV_ROWS] = { page_av, page_hands, page_size }; const float x1 = row_x(STY_SAVER_GAP + STY_SAVER_WIDE / 2);
    for (int k = 0; k < EV_ROWS; k++) {
        const float Y = LCD_R * (1 + y[k]); sr.on[k] = row_on(k);
        if (k == EV_SIZE) { lv_obj_t *const l = sr.name = text(s, MENU_PAGE_SIZE, STY_SAVER_NAME_FONT, 0); lv_label_set_long_mode(l, LV_LABEL_LONG_CLIP); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_update_layout(l); lv_obj_align(l, LV_ALIGN_CENTER, (int)lrintf(row_x(-STY_SAVER_GAP) - sr.side * lv_obj_get_width(l) / 2.0f) - LCD_R, (int)lrintf(Y) - LCD_R); }
        else { const menu_item *const m = &it[k]; const sign_what w = { .label = m->label, .caps = set_caps != 0, .on = m->on, .box = true, .row = ROW_MIDDLE, .turned = sr.side < 0 }; lv_obj_t *const g = sr.sign[k] = sign_make(s, &w, LCD_R, Y, LIGHT, NAVY); lv_obj_add_event_cb(g, m->go, LV_EVENT_CLICKED, NULL); }
        sr.wheel[k] = carousel_make(s, (int)lrintf(x1), (int)lrintf(Y), &(carousel){ .n = n[k], .up = true, .high = (int)lrintf(wh[0] * LCD_R), .step_deg = wh[1], .beside = wh[2], .wide = (int)lrintf(STY_SAVER_WIDE * LCD_R), .px = STY_SAVER_PX, .item = every_item, .turned = every_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, at[k]); row_look(k);
    }
    add_back(s, screen_screen); show_here(s, screen_page_face); show(s);
}
