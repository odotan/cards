/* recorder_ui.inc - the voice recorder's screens, a part of ui.c. Extras > Voice recorder (Ofir 2026-12-26 10:02, 19:24). What it says is shared/menu.js recorder, where things stand is
   shared/styles.js recorder; recorder.c has the sound, recfile.c the files.
     Voice recorder   Record, and Recordings at the edge
     Recording        the whole glass dark red, a dot that beats, the time, the live wave, Stop. Any way out of it stops it and keeps what there is; nothing but the press on Record starts it
     Recordings       the eight newest as circles, the longer the bigger, and Older at the edge (10:18: "let's just use the same interface concept for everything")
     Today, 10:28     one of them: its wave, where a finger goes to a place in it, Play, and Delete at the side, which asks first
   The clock isn't sure of the time after the power was off (clock.h), so a recording then asks for it, once, and goes on meanwhile (10:21: "you pop up an optional message to set the time") */
enum { LOOK_GLACIER, LOOK_BURGUNDY, LOOK_LAVENDER = 3 };    /* places in the shared order of colours */
static void rec_pair(int place, bool inv, uint32_t to[2]) { const uint32_t *c = mm_place(place); to[0] = c[inv ^ set_light]; to[1] = c[!inv ^ set_light]; }
static void rec_page_pair(int place, bool inv) { uint32_t c[2]; rec_pair(place, inv, c); scr_bg = c[0]; scr_ink = c[1]; }
static void rec_time(char *b, size_t n, const struct tm *t) { snprintf(b, n, "%d:%02d", t->tm_hour, t->tm_min); }
static void rec_day(char *b, size_t n, const struct tm *t) { struct tm d; clock_now(&d); if (d.tm_year == t->tm_year && d.tm_mon == t->tm_mon && d.tm_mday == t->tm_mday) snprintf(b, n, "%s", MENU_REC_TODAY); else snprintf(b, n, "%s %d", MENU_MONTHS[t->tm_mon % 12], t->tm_mday); }
static void rec_long(char *b, size_t n, uint32_t s) { if (s < 3600) snprintf(b, n, "%u:%02u", (unsigned)s / 60, (unsigned)s % 60); else snprintf(b, n, "%u:%02u:%02u", (unsigned)s / 3600, (unsigned)s / 60 % 60, (unsigned)s % 60); }
#define RP(v) ((int)lrintf(LCD_R + (v) * LCD_R))            /* a place on the glass, from radii */
static lv_obj_t *rec_say(lv_obj_t *s, const char *t, const lv_font_t *f, float y) {   /* a line in the middle; y: its own middle */
    lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, RP(y) - LCD_R); return l;
}
static lv_obj_t *rec_round(lv_obj_t *s, float r, const char *t, const uint32_t c[2], lv_event_cb_t cb) {   /* the page's one round button, on the arc */
    const int R = (int)lrintf(r * LCD_R), y = DOME_TOP - RB_GAP - 2 * R; lv_obj_t *b = act_base(s, R, cb, LV_EVENT_CLICKED, false); const arc_to to = { t, lv_color_hex(c[0]), lv_color_hex(c[1]) }; dome_colours(b, &to); lv_obj_set_pos(b, LCD_R - R, y);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0); lv_obj_set_style_text_color(l, to.ink, 0); lv_obj_center(l); return b;
}
static void rec_bars(lv_event_t *e, const uint8_t *v, int n, float step, float y, float h, int lit) {   /* lit: how many are in full; the rest are fainter */
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = lv_obj_get_style_text_color(lv_event_get_target_obj(e), 0); d.width = LV_MAX(2, (int)lrintf(STY_REC_BAR * LCD_R)); d.round_start = d.round_end = 1; lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area;
    for (int i = 0; i < n; i++) {
        const float x = LCD_R + (i - (n - 1) / 2.0f) * step * LCD_R, q = LV_MAX(.004f, v[i] / 255.0f * h) * LCD_R; if (x + d.width < c->x1 || x - d.width > c->x2) continue;
        d.opa = i < lit ? LV_OPA_COVER : (lv_opa_t)(255 * STY_REC_WHOLE_REST); d.p1.x = d.p2.x = x; d.p1.y = LCD_R + y * LCD_R - q; d.p2.y = LCD_R + y * LCD_R + q; lv_draw_line(l, &d);
    }
}
static lv_obj_t *rec_area(lv_obj_t *s, float x, float y1, float y2, lv_event_cb_t draw) { lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_style_text_color(o, LIGHT, 0); lv_obj_set_pos(o, RP(-x), RP(y1)); lv_obj_set_size(o, RP(x) - RP(-x), RP(y2) - RP(y1)); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, NULL); return o; }

static void screen_recorder(lv_event_t *e); static void screen_recordings(lv_event_t *e); static void rec_open(const char *name); static void rc_page(void); static void rv_back(lv_event_t *e);
static void clock_page(void (*next)(void), lv_event_cb_t back, const char *word, void (*top)(lv_obj_t *s));

/* ---- Recording ---- */
#define RC_DIGITS 8
static struct { lv_obj_t *scr, *clock, *dot, *at[RC_DIGITS], *wave, *line, *side[2]; lv_timer_t *t; char shown[12]; const lv_font_t *font; float y; int steps; float room; uint32_t said; bool ask; } rc;   /* clock: the page where the time is set, over it; at: the digits, each in a place of its own, so that they don't tremble; line: the words under the wave; room: how far the wave has made way for them; said: since when it says what time it is */
static bool rc_asked;                                       /* Not now was the answer; the next power cut asks again */
static char rec_saved[24];                                  /* the recorder's page says so once */
static void rc_digits(lv_obj_t *s, float x, float y, const lv_font_t *f) { rc.font = f; rc.y = y; rc.shown[0] = 0; for (int i = 0; i < RC_DIGITS; i++) { rc.at[i] = lv_label_create(s); lv_label_set_text(rc.at[i], ""); lv_obj_set_style_text_font(rc.at[i], f, 0); lv_obj_set_style_text_color(rc.at[i], LIGHT, 0); lv_obj_set_style_text_align(rc.at[i], LV_TEXT_ALIGN_CENTER, 0); } }
static void rc_time(void) {
    char b[12]; rec_long(b, sizeof b, (uint32_t)rec_seconds()); if (!strcmp(b, rc.shown)) return;
    const int w = text_w("0", rc.font) + 1, c = text_w(":", rc.font) + 2, h = lv_font_get_line_height(rc.font); int all = 0; for (const char *q = b; *q; q++) all += *q == ':' ? c : w;
    const bool wider = strlen(b) != strlen(rc.shown); int x = LCD_R - all / 2;
    for (int i = 0; i < RC_DIGITS; i++) { const bool in = i < (int)strlen(b), was = i < (int)strlen(rc.shown); const int k = in && b[i] == ':' ? c : w; if (wider && in) { lv_obj_set_width(rc.at[i], k); lv_obj_set_pos(rc.at[i], x, RP(rc.y) - h / 2); } x += k; if (in ? !was || b[i] != rc.shown[i] : was) { const char q[2] = { in ? b[i] : 0, 0 }; lv_label_set_text(rc.at[i], q); }; }
    strcpy(rc.shown, b); if (rc.dot && wider) lv_obj_set_x(rc.dot, rc.wave ? lv_obj_get_x_aligned(rc.dot) : LCD_R - all / 2 - 18);
}
static void rc_draw(lv_event_t *e) {                        /* its height is kept with it: it is drawn on, as it is, while its page goes away */
    const float room = (intptr_t)lv_obj_get_user_data(lv_event_get_target_obj(e)) / 1000.0f;
    uint8_t v[STY_REC_LIVE_BARS]; rec_live(v, STY_REC_LIVE_BARS); for (int i = 0; i < STY_REC_LIVE_BARS; i++) v[i] = (uint8_t)LV_MIN(255, (int)(v[i] / STY_REC_LOUD));
    rec_bars(e, v, STY_REC_LIVE_BARS, STY_REC_LIVE_STEP, mixf(STY_REC_LIVE_Y, STY_REC_LIVE_ASK_Y, room), mixf(STY_REC_LIVE_H, STY_REC_LIVE_ASK_H, room), STY_REC_LIVE_BARS);
}
static bool rec_worth(void) { return rec_last() && rec_seconds() >= .3f; }
static void rc_over(void) {                                 /* it ended by itself: why, and what there is of it */
    const rec_why why = rec_ended();
    if (why == REC_ROOM_OUT && rec_seconds() < 2) { if (rec_last()) rec_delete(rec_last()); screen_note(MOOD_CARE, MENU_REC_NO_ROOM, MENU_REC_NO_ROOM_SAY, screen_recorder); }
    else if (why == REC_GONE) screen_note(MOOD_CARE, MENU_REC_OUT, MENU_REC_OUT_SAY, screen_recorder);
    else if (why == REC_NO_MIC) screen_note(MOOD_CARE, MENU_REC_NO_MIC, MENU_REC_NO_MIC_SAY, screen_recorder);
    else if (rec_last()) rec_open(rec_last()); else screen_recorder(NULL);
}
static void rc_side_out(int k) { lv_obj_t *o = rc.side[k]; rc.side[k] = NULL; if (!o) return; lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x); const int x = lv_obj_get_x_aligned(o), by = (int)(STY_SIDE_PEEK * LCD_R) + 8; lv_anim_set_values(&a, x, k ? x + by : x - by); lv_anim_set_duration(&a, STY_MAP_AGAIN_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); lv_anim_set_completed_cb(&a, lv_obj_delete_anim_completed_cb); lv_anim_start(&a); }
static void rc_line(const char *t) { if (rc.line && !says_now(rc.line, t)) { lv_label_set_text(rc.line, t); lv_obj_align(rc.line, LV_ALIGN_CENTER, 0, RP(STY_REC_ASK_TEXT_Y) - LCD_R); } }
static void rc_room(void) { lv_obj_set_user_data(rc.wave, (void *)(intptr_t)lrintf(rc.room * 1000)); lv_obj_invalidate(rc.wave); }
static void rc_tick(lv_timer_t *t) {
    lv_display_trigger_activity(NULL);                      /* the glass stays lit: it is always plain to see that it records */
    if (!fm.on && !rec_on()) { rc_over(); return; }
    rc_time(); if (rc.dot) lv_obj_set_style_opa(rc.dot, (lv_opa_t)(255 * (.35f + .65f * (.5f + .5f * cosf((lv_tick_get() % (uint32_t)(1000 * STY_REC_BEAT_S)) / (1000 * STY_REC_BEAT_S) * 6.28319f)))), 0);
    if (!rc.wave) return;
    const int left = rec_left(); const bool says = rc.said && lv_tick_elaps(rc.said) < STY_REC_SAID_MS; if (rc.said && !says) rc.said = 0; const bool near = !says && !rc.ask && left >= 0 && left < STY_REC_TELL_S;
    if (near) { char b[60]; if (left >= 60) snprintf(b, sizeof b, "%s: %d min left", MENU_REC_NEARLY, left / 60); else snprintf(b, sizeof b, "%s: %d s left", MENU_REC_NEARLY, left); rc_line(b); } else if (!says && !rc.ask) rc_line("");
    const float to = says || rc.ask || near ? 1 : 0, was = rc.room; rc.room += LV_CLAMP(-.12f, to - rc.room, .12f);
    uint8_t v; const int n = rec_live(&v, 1); if (n != rc.steps || was != rc.room) { rc.steps = n; rc_room(); }
}
static void rc_gone(lv_event_t *e) { if (lv_event_get_target(e) != rc.scr) return; if (rc.t) lv_timer_delete(rc.t); memset(&rc, 0, sizeof rc); }
static void rc_back(lv_event_t *e) { if (rec_on()) { rec_stop(); if (rec_worth()) { char b[12]; rec_long(b, sizeof b, (uint32_t)rec_seconds()); snprintf(rec_saved, sizeof rec_saved, "%s, %s", MENU_REC_SAVED, b); } } screen_recorder(NULL); }
static void rc_stop(lv_event_t *e) { click_play(); rec_stop(); if (rec_ended() != REC_FINE) rc_over(); else if (rec_last()) rec_open(rec_last()); else screen_recorder(NULL); }
static void rc_not_now(lv_event_t *e) { click_play(); rc_asked = true; rc.ask = false; rc_line(""); rc_side_out(0); rc_side_out(1); }
static void rc_make(lv_obj_t *s, bool wave) {               /* the dot, the time and the clockwork that this page and the one for the time have in common */
    if (rc.t) lv_timer_delete(rc.t); const bool ask = rc.ask; memset(&rc, 0, sizeof rc); rc.ask = ask; rc.scr = s; keep_awake = true; lv_obj_add_event_cb(s, rc_gone, LV_EVENT_DELETE, NULL); rc.t = lv_timer_create(rc_tick, 40, NULL);
    const int d = wave ? 16 : 10; lv_obj_t *o = rc.dot = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, d, d); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(o, LIGHT, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
}
static void rc_back_page(void) { const came_t c = came_arc(); came_by(&c); rc_page(); }   /* the time is set: back the way it came */
static void rc_clock_back(lv_event_t *e) { rc_page(); }
static void rc_clock_top(lv_obj_t *s) { rc_make(s, false); rc_digits(s, 0, (MENU_TITLE_Y - LCD_R) / LCD_F, &lv_font_montserrat_20); lv_obj_set_y(rc.dot, MENU_TITLE_Y - 5); rc_time(); }
static void rc_set_time(lv_event_t *e) { click_play(); uint32_t c[2]; const bool lavender = MENU_REC_TINTS[rec_tint() % 8] == LOOK_LAVENDER; rec_pair(lavender ? LOOK_GLACIER : LOOK_LAVENDER, false, c); scr_bg = c[0]; scr_ink = c[1]; clock_page(rc_back_page, rc_clock_back, MENU_REC_SET, rc_clock_top); }
static void rc_page(void) {
    if (!rec_on()) { rc_over(); return; }
    rec_page_pair(LOOK_BURGUNDY, true); const bool told = rc.ask && clock_known(); if (told) rc.ask = false; const bool ask = rc.ask; lv_obj_t *s = new_screen(); rc_make(s, true);
    lv_obj_t *w = rec_say(s, MENU_REC_RECORDING, &lv_font_montserrat_20, STY_REC_WORD_Y); lv_obj_set_x(w, 13); lv_obj_set_pos(rc.dot, LCD_R + 13 - text_w(MENU_REC_RECORDING, &lv_font_montserrat_20) / 2 - 26, RP(STY_REC_WORD_Y) - 8);
    rc.wave = rec_area(s, .84f, STY_REC_LIVE_Y - STY_REC_LIVE_H - .02f, STY_REC_LIVE_Y + STY_REC_LIVE_H + .02f, rc_draw); rc_digits(s, 0, STY_REC_TIME_Y, &lv_font_montserrat_40); rc_time(); rc.line = rec_say(s, "", &lv_font_montserrat_14, STY_REC_ASK_TEXT_Y);
    uint32_t c[2]; const int k = MENU_REC_TINTS[rec_tint() % 8]; rec_pair(k, false, c); rec_round(s, STY_REC_STOP_R, MENU_REC_STOP, c, rc_stop);   /* in the colour that this recording will have */
    if (told) { char b[40], q[8]; struct tm t; clock_now(&t); rec_time(q, sizeof q, &t); snprintf(b, sizeof b, "%s %s", MENU_REC_IT_IS, q); rc_line(b); rc.said = LV_MAX(1u, lv_tick_get()); rc.room = 1; }
    else if (ask) {
        rc_line(MENU_REC_ASK); lv_obj_set_style_text_font(rc.line, &lv_font_montserrat_16, 0); rc.room = 1;
        rec_pair(k == LOOK_BURGUNDY ? 8 : LOOK_BURGUNDY, false, c); rc.side[0] = side_circle(s, true, false, STY_SIDE_LOW, MENU_REC_NOT_NOW, lv_color_hex(c[0]), lv_color_hex(c[1]), rc_not_now);
        rec_pair(k == LOOK_LAVENDER ? LOOK_GLACIER : LOOK_LAVENDER, false, c); rc.side[1] = side_circle(s, false, false, STY_SIDE_LOW, MENU_REC_SET_TIME, lv_color_hex(c[0]), lv_color_hex(c[1]), rc_set_time);
    }
    rc_room(); add_back(s, rc_back); show(s);
}
static void rc_press(lv_event_t *e) {                       /* Record: the only thing that starts it */
    if (!sd_check()) { screen_note(MOOD_HUH, sd_strange() ? MENU_REC_STRANGE : MENU_REC_NO_CARD, sd_strange() ? MENU_REC_STRANGE_SAY : MENU_REC_NO_CARD_SAY, screen_recorder); return; }
    rec_clock(); if (!rec_last()) rec_tint_next();
    if (!rec_start(setting_mic() ? setting_mic() : 1)) { const rec_why w = rec_ended(); screen_note(MOOD_CARE, w == REC_NO_MIC ? MENU_REC_NO_MIC : MENU_REC_NOT_MADE, w == REC_NO_MIC ? MENU_REC_NO_MIC_SAY : MENU_REC_NOT_MADE_SAY, screen_recorder); return; }
    memset(&rc, 0, sizeof rc); rc.ask = !clock_known() && !rc_asked; rc_page();
}
static void rec_watch(void) { if (rec_on() && !fm.on && lv_screen_active() != rc.scr) rec_stop(); }   /* another screen came up, whatever brought it: it stops, and what there is is kept */
static void screen_recorder(lv_event_t *e) {
    static const menu_do does[] = { { "record", rc_press, 0 }, { "recordings", screen_recordings, 0 } }; static char saved[24];
    static EXT_RAM_BSS_ATTR menu_item it[4]; int n = menu_from("recorder", does, MENU_N(does), it, 3); it[n++] = menu_back(screen_set_extras);
    snprintf(saved, sizeof saved, "%s", rec_saved); rec_saved[0] = 0; lv_obj_t *s = new_screen(); marble_menu(s, menu_title("recorder"), it, n, saved[0] ? saved : NULL); show(s);
}

/* ---- Recordings ---- */
#define RL_MOST (STY_REC_A_PAGE + 2)
static EXT_RAM_BSS_ATTR struct { int page; menu_item it[2][RL_MOST]; char label[2][STY_REC_A_PAGE][24], name[2][STY_REC_A_PAGE][REC_NAME]; } rl;   /* two sets, for one page and the older one it leads to */
static void rl_pair(int page, uint32_t c[2]) { rec_pair(page & 1 ? LOOK_LAVENDER : LOOK_GLACIER, true, c); }
static void rl_page(int page);
static void rl_older(lv_event_t *e) { rl_page(menu_arg); }
static void rl_tap(lv_event_t *e) { rec_open(rl.name[rl.page & 1][menu_arg]); }
static void rl_back(lv_event_t *e) { if (rl.page > 0) rl_page(rl.page - 1); else screen_recorder(NULL); }
static const char *back_older(void) { return rl.page > 0 ? PAGE_RECORDINGS : PAGE_RECORDER; }
static EXT_RAM_BSS_ATTR struct { rec_info r; char title[32]; lv_obj_t *scr, *play, *wave, *now; lv_timer_t *t; uint32_t at, drawn; int lit; bool heard; } rv;   /* the one that is open. at: how far it has been played */
static void rl_page(int page) {
    rec_clock(); const int all = rec_index(), k = page & 1; int n = 0; uint32_t c[2]; rl.page = page; menu_item *it = rl.it[k]; memset(it, 0, sizeof rl.it[k]); rl_pair(page, c);
    static EXT_RAM_BSS_ATTR rec_info r[STY_REC_A_PAGE]; int m = 0; for (int i = 0; i < STY_REC_A_PAGE; i++) { const char *f = rec_at(page * STY_REC_A_PAGE + i); if (f && rec_read(f, &r[m])) m++; }
    if (!m && page) { rl_page(page - 1); return; }
    scr_bg = c[0]; scr_ink = c[1]; if (!m) { screen_note(MOOD_REST, MENU_REC_EMPTY, MENU_REC_EMPTY_SAY, screen_recorder); return; }
    if (all > (page + 1) * STY_REC_A_PAGE) { it[n] = (menu_item){ MENU_REC_OLDER, rl_older, page + 1 }; rl_pair(page + 1, c); it[n].bg = c[0]; it[n].ink = c[1]; it[n++].edge = .8f; }
    int open = -1;
    for (int i = 0; i < m; i++) {                           /* the newest first; a longer one is bigger */
        char t[8], d[12]; rec_time(t, sizeof t, &r[i].when); rec_day(d, sizeof d, &r[i].when); snprintf(rl.label[k][i], sizeof rl.label[k][i], "%s\n%s", t, d); strcpy(rl.name[k][i], r[i].name); if (!strcmp(r[i].name, rv.r.name)) open = n;
        const float size = STY_REC_LEAST + STY_REC_MORE * LV_CLAMP(0.0f, logf(r[i].samples / (float)REC_RATE / STY_REC_FROM_S) / logf(STY_REC_TIMES), 1.0f);
        it[n] = (menu_item){ rl.label[k][i], rl_tap, i }; rec_pair(MENU_REC_TINTS[r[i].tint % 8], false, c); it[n].bg = c[0]; it[n].ink = c[1]; it[n++].r = (uint8_t)lrintf(size * LV_MIN(1.25f, sqrtf(8.0f / LV_MAX(5, m))) * LCD_R);
    }
    it[n++] = menu_back(rl_back); lv_obj_t *s = new_screen(); marble_menu(s, MENU_REC_LIST, it, n, NULL); { const int q = mm_seen_find(it, n); if (q >= 0 && open >= 0) mm_seen[q].opened = (int8_t)open; }   /* Back from one that was just made goes into its circle here */
    show(s);
}
static void screen_recordings(lv_event_t *e) {
    if (!sd_check()) { uint32_t c[2]; rl_pair(0, c); scr_bg = c[0]; scr_ink = c[1]; screen_note(MOOD_HUH, sd_strange() ? MENU_REC_STRANGE : MENU_REC_NO_CARD, sd_strange() ? MENU_REC_STRANGE_SAY : MENU_REC_NO_CARD_SAY, screen_recorder); return; }
    rv.r.name[0] = 0; rl_page(0);
}

/* ---- one recording ---- */
static int rv_lit(void) { return rv.at ? (int)ceilf(rv.at / (float)rv.r.samples * REC_BARS) : REC_BARS; }   /* before it is played all of it is in full */
static void rv_draw(lv_event_t *e) { rec_bars(e, rv.r.shape, REC_BARS, STY_REC_WHOLE_STEP, STY_REC_WHOLE_Y, STY_REC_WHOLE_H, rv.lit); }
static void rv_paint(void) {
    char b[12]; rec_long(b, sizeof b, rv.at / REC_RATE); if (!says_now(rv.now, b)) lv_label_set_text(rv.now, b);
    const int l = rv_lit(); if (l != rv.lit) { rv.lit = l; lv_obj_invalidate(rv.wave); }
    lv_obj_t *w = lv_obj_get_child(rv.play, 0); const char *const t = rec_playing() ? MENU_REC_PAUSE : MENU_REC_PLAY; if (!says_now(w, t)) { lv_label_set_text(w, t); lv_obj_center(w); }
}
static void rv_tick(lv_timer_t *t) { if (rec_playing()) { rv.at = rec_at_sample(); rv.heard = true; } else if (rv.heard) { rv.heard = false; if (rec_at_sample() >= rv.r.samples) rv.at = 0; } rv_paint(); }
static void rv_gone(lv_event_t *e) { if (lv_event_get_target(e) != rv.scr) return; rec_shut(); lv_timer_delete(rv.t); rv.t = NULL; rv.scr = NULL; }
static void rv_play(lv_event_t *e) {
    if (rec_playing()) { rv.at = rec_at_sample(); rec_pause(); rv.heard = false; } else { if (rv.at + REC_RATE / 20 >= rv.r.samples) rv.at = 0; if (!rec_play(&rv.r, rv.at)) { screen_note(MOOD_HUH, MENU_REC_NO_CARD, MENU_REC_OUT, screen_recorder); return; } }
    rv_paint();
}
static void rv_finger(lv_event_t *e) {                      /* on the wave: goes to that place */
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const float w = (REC_BARS - 1) * STY_REC_WHOLE_STEP * LCD_R, u = LV_CLAMP(0.0f, (p.x - LCD_R + w / 2) / w, 1.0f); rv.at = (uint32_t)(u * (rv.r.samples - 1)); rec_seek(rv.at); rv_paint();
}
static void rv_back(lv_event_t *e) { rl_page(rl.page); }
static void rd_page(lv_event_t *e);
static bool rv_red(void) { return MENU_REC_TINTS[rv.r.tint % 8] == LOOK_BURGUNDY; }
static void rv_page(lv_event_t *e) {
    char b[12]; uint32_t c[2]; rec_page_pair(MENU_REC_TINTS[rv.r.tint % 8], false); lv_obj_t *s = new_screen(); if (rv.t) lv_timer_delete(rv.t); rv.scr = s; rv.at = 0; rv.heard = false; rv.t = lv_timer_create(rv_tick, 50, NULL); lv_obj_add_event_cb(s, rv_gone, LV_EVENT_DELETE, NULL); rv.lit = rv_lit();
    rec_say(s, rv.title, &lv_font_montserrat_20, STY_REC_NAME_Y); rec_say(s, rv.r.flags & REC_IS_CUT ? MENU_REC_CUT : rv.r.flags & REC_IS_FULL ? MENU_REC_FULL : rv.r.flags & REC_IS_LONG ? MENU_REC_LONG : rv.r.unsure ? MENU_REC_UNSURE : MENU_REC_PLAYS, &lv_font_montserrat_14, STY_REC_LINE_Y);
    lv_obj_t *w = rv.wave = rec_area(s, .86f, STY_REC_WHOLE_Y - STY_REC_WHOLE_REACH, STY_REC_WHOLE_Y + STY_REC_WHOLE_REACH, rv_draw); lv_obj_add_flag(w, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); lv_obj_remove_flag(w, LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_event_cb(w, rv_finger, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(w, rv_finger, LV_EVENT_PRESSING, NULL);
    for (int k = 0; k < 2; k++) { rec_long(b, sizeof b, k ? rv.r.samples / REC_RATE : 0); lv_obj_t *l = rec_say(s, b, &lv_font_montserrat_16, STY_REC_TIMES_Y); const int x = (int)((REC_BARS - 1) * STY_REC_WHOLE_STEP / 2 * LCD_R) - 2, y = RP(STY_REC_TIMES_Y) - 9; if (k) { lv_obj_set_style_text_opa(l, 191, 0); lv_obj_align(l, LV_ALIGN_TOP_RIGHT, x - LCD_R, y); } else { rv.now = l; lv_obj_align(l, LV_ALIGN_TOP_LEFT, LCD_R - x, y); } }
    c[0] = scr_ink; c[1] = scr_bg; rv.play = rec_round(s, STY_REC_PLAY_R, MENU_REC_PLAY, c, rv_play); rec_pair(rv_red() ? LOOK_GLACIER : LOOK_BURGUNDY, true, c); side_circle(s, false, false, STY_SIDE_LOW, MENU_REC_DELETE, lv_color_hex(c[0]), lv_color_hex(c[1]), rd_page);
    add_back(s, rv_back); show(s);
}
static void rec_open(const char *name) {
    rec_clock(); static char n[REC_NAME]; snprintf(n, sizeof n, "%s", name); const char *l = rec_last(); if (rec_at(0) == NULL || (l && !strcmp(l, n))) rl.page = 0;
    if (!rec_read(n, &rv.r)) { rv.r.name[0] = 0; screen_note(MOOD_HUH, sd_check() ? MENU_REC_EMPTY : MENU_REC_NO_CARD, MENU_REC_OUT, screen_recorder); return; }
    rec_shape(&rv.r); char d[12], t[8]; rec_day(d, sizeof d, &rv.r.when); rec_time(t, sizeof t, &rv.r.when); snprintf(rv.title, sizeof rv.title, "%s, %s", d, t); rv_page(NULL);
}
/* Delete this? Back keeps it */
static void rd_yes(lv_event_t *e) {
    click_play(); const bool ok = rec_delete(rv.r.name); if (!ok) { screen_note(MOOD_CARE, MENU_REC_NOT_DELETED, MENU_REC_NOT_DELETED_SAY, screen_recorder); return; }
    rv.r.name[0] = 0; came_t c = came_arc(); c.cb = rv_back; came_by(&c); rl_page(rl.page);   /* it goes back into the place that its circle had */
}
static void rd_page(lv_event_t *e) {
    click_play(); uint32_t c[2]; rec_page_pair(rv_red() ? LOOK_GLACIER : LOOK_BURGUNDY, true); lv_obj_t *s = new_screen(); rec_say(s, MENU_REC_SURE, &lv_font_montserrat_28, -.5f); rec_say(s, rv.title, &lv_font_montserrat_20, -.32f); rec_say(s, MENU_REC_GONE, &lv_font_montserrat_14, -.19f);
    rec_pair(rv_red() ? LOOK_GLACIER : LOOK_BURGUNDY, false, c); rec_round(s, STY_REC_SURE_R, MENU_REC_DELETE, c, rd_yes); add_back(s, rv_page); show(s);
}
static bool rec_leads(lv_event_cb_t back, uint32_t c[2]) {   /* the arc's colours, for pages that may not have been open yet or come in two colours */
    if (back == rv_back) rl_pair(rl.page, c); else if (back == rl_back && rl.page > 0) rl_pair(rl.page - 1, c); else if (back == rv_page) rec_pair(MENU_REC_TINTS[rv.r.tint % 8], false, c); else if (back == rc_clock_back) rec_pair(LOOK_BURGUNDY, true, c); else return false;
    return true;
}
static const char *back_recording(void) { return rv.title; }
/* What else asks before it empties the card: how many recordings would go with it */
static const char *rec_too(const char *w, const char *end) { static char b[60]; const int n = sd_check() ? rec_index() : 0; b[0] = 0; if (n) snprintf(b, sizeof b, "%s your %d recording%s%s", w, n, n == 1 ? "" : "s", end); return b; }
