/* tour.inc, part of ui.c: What is Jonemo?, the guide on the first page, as in the web app (js/circle-tour.js). It comes by itself once, when nobody touches the first page for a while, and by the line there at any time; About has the same line, with a seed too, and from there it leads back to About. A swipe to the side turns to another scene, a tap ends it;
   only the words with a line under them open a page to read, and the way back from there leads to the same scene. Its pictures: main/tour.c */
static struct { lv_obj_t *o; lv_timer_t *t; int i, from; float at, was, in; uint32_t last; lv_point_t down; lv_area_t link; bool pressed, came; } tr;
static tour_colors tour_look(void) {
    const lv_color_t page = NAVY, ink = LIGHT; const bool light = lv_color_brightness(page) > lv_color_brightness(ink); return (tour_colors){ { page, ink, lv_color_mix(ink, page, 89), light ? page : ink, light ? ink : page } };
}
static void tour_words(lv_layer_t *l, int scene, float much, bool mine) {   /* its rows as they are written in English, and in another language broken anew */
    const tour_scene *const s = &TOUR_SCENE[scene]; const lv_font_t *const f = TOUR_FONT; const int h = lv_font_get_line_height(f); char b[400]; const char *const say = LT(s->all); int rows = s->rows; const float g = LCD_R / 180.0f;
    if (say == s->all) { b[0] = 0; for (int i = 0; i < rows; i++) { strlcat(b, s->say[i], sizeof b); if (i < rows - 1) strlcat(b, "\n", sizeof b); } }
    else { snprintf(b, sizeof b, "%s", say); rows_at o = { .y = (TOUR_LOW - 180 - (s->rows - 1) * TOUR_STEP) * g, .lh = TOUR_STEP * g, .R = LCD_R, .high = h * .33f, .most = 324 * g }; rows = rows_break(b, b + strlen(b), f, 0, &o); }
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = f; d.color = LIGHT; d.opa = (lv_opa_t)lrintf(255 * much); d.align = LV_TEXT_ALIGN_CENTER; const char *const link = s->link ? LT(s->link) : NULL; char *p = b;
    for (int i = 0; i < rows; i++) { char *const nl = strchr(p, '\n'); if (nl) *nl = 0; const int y = (int)lrintf((TOUR_LOW - (rows - 1 - i) * TOUR_STEP) * g - h / 2.0f); const lv_area_t a = { 0, y, 2 * LCD_R - 1, y + h - 1 }; d.text = p; d.text_local = 1; lv_draw_label(l, &d, &a);
        const char *const at = link ? strstr(p, link) : NULL;
        if (at) { char pre[200]; snprintf(pre, sizeof pre, "%.*s", (int)(at - p), p); const int w = text_w(p, f), w0 = text_w(pre, f), w1 = text_w(link, f), x = lang_right() ? LCD_R + w / 2 - w0 - w1 : LCD_R - w / 2 + w0; lv_draw_rect_dsc_t r; lv_draw_rect_dsc_init(&r); r.bg_color = LIGHT; r.bg_opa = d.opa; const lv_area_t u = { x, y + h - 2, x + w1 - 1, y + h - 2 }; lv_draw_rect(l, &r, &u); if (mine) tr.link = (lv_area_t){ x - 14, y - 10, x + w1 + 14, y + h + 10 }; }
        if (!nl) break; p = nl + 1; }
}
static void tour_paint(lv_event_t *e) {
    lv_layer_t *const l = lv_event_get_layer(e); const tour_colors c = tour_look(); const float u = tr.in * 2; const bool old = tr.from >= 0 && u < 1; const int i = old ? tr.from : tr.i; const float much = old ? 1 - u : tr.from < 0 ? tr.in : u - 1;
    if (much <= .01f) return; tour_draw(l, &l->_clip_area, i, old ? tr.was : tr.at, &c, much); tour_words(l, i, much, !old && TOUR_SCENE[i].link);
}
static void screen_tour(lv_event_t *e); static lv_event_cb_t tour_back;   /* where it leads when it is over: the first page, or About */
static void tour_leaves(void) { (tour_back ? tour_back : go_home)(NULL); }
static void tour_turn(int d) { const int i = tr.i + d; if (i < 0) return; if (i >= TOUR_SCENES) { lv_display_trigger_activity(NULL); tour_leaves(); return; } tr.from = tr.i; tr.was = tr.at; tr.i = i; tr.at = tr.in = 0; memset(&tr.link, 0, sizeof tr.link); lv_obj_invalidate(tr.o); }
static void tour_tick(lv_timer_t *t) {
    const uint32_t now = lv_tick_get(); const float dt = LV_MIN(now - tr.last, 200u) / 1000.0f; tr.last = now; if (!tr.o || lv_obj_get_screen(tr.o) != lv_screen_active() || arr.timer || fm.on || sw.on) return;
    lv_display_trigger_activity(NULL); const float was = tr.at; tr.at += dt; if (tr.in < 1) { tr.in = LV_MIN(1.0f, tr.in + dt / TOUR_FADE_S); lv_obj_invalidate(tr.o); } else tour_moved(tr.o, tr.i, was, tr.at); if (tr.at >= TOUR_SCENE[tr.i].s) tour_turn(1);
}
static void tour_reads(void) { const int k = TOUR_SCENE[tr.i].page; static reading_part p; p = (reading_part){ TOUR_PAGE[k].text, 0, false }; tr.at = LV_MIN(tr.at, LV_MAX(0.0f, TOUR_SCENE[tr.i].s - 6)); click_play(); long_page(TOUR_PAGE[k].title, &p, 1, screen_tour); }
static void tour_touch(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (c == LV_EVENT_PRESSED) { tr.down = p; tr.pressed = true; return; } if (!tr.pressed) return; tr.pressed = false; if (c != LV_EVENT_RELEASED || arr.timer || fm.on || pull.on || lv_obj_get_screen(tr.o) != lv_screen_active()) return;
    const int dx = p.x - tr.down.x, dy = p.y - tr.down.y, far = TOUR_SWIPE * LCD_R / 180; if (abs(dx) > far && abs(dx) > abs(dy)) { tour_turn(dx < 0 ? 1 : -1); return; } if (abs(dx) > far || abs(dy) > far) return;
    if (tr.link.x2 && p.x >= tr.link.x1 && p.x <= tr.link.x2 && p.y >= tr.link.y1 && p.y <= tr.link.y2) tour_reads(); else tour_leaves();
}
static void tour_gone(lv_event_t *e) { if (lv_event_get_target(e) != tr.o) return; lv_timer_delete(tr.t); tr.t = NULL; tr.o = NULL; }
static void screen_tour(lv_event_t *e) {                    /* from where it stands: tour_opens begins anew */
    scr_bg = scr_ink = 0; lv_obj_t *const s = new_screen(); sheet_none(s); no_eyes(s); if (tr.t) { lv_timer_delete(tr.t); tr.t = NULL; } lv_obj_t *const o = tr.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(o, tour_paint, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, tour_gone, LV_EVENT_DELETE, NULL); static const lv_event_code_t when[3] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 3; i++) lv_obj_add_event_cb(o, tour_touch, when[i], NULL);
    tr.pressed = false; tr.from = -1; tr.in = 1; memset(&tr.link, 0, sizeof tr.link); tr.last = lv_tick_get(); tr.t = lv_timer_create(tour_tick, 33, NULL); add_back(s, tour_back ? tour_back : go_home); show(s); keep_awake = true;
}
static void tour_opens(lv_event_t *e) { tr.came = true; tr.i = 0; tr.at = 0; tour_back = NULL; screen_tour(NULL); }
static void tour_from(lv_event_cb_t back) { tr.i = 0; tr.at = 0; tour_back = back; screen_tour(NULL); }   /* from another page, to which it leads back */
static lv_obj_t *tour_l; static void tour_l_gone(lv_event_t *e) { if (lv_event_get_target(e) == tour_l) tour_l = NULL; }
static void tour_l_step(void) {                              /* the line makes room for his mouth while he says something */
    static uint32_t last; const uint32_t dt = LV_MIN(lv_tick_elaps(last), 60u); last = lv_tick_get(); if (!tour_l || lv_obj_get_screen(tour_l) != lv_screen_active()) return; const int was = lv_obj_get_style_opa(tour_l, 0), to = guide_talking() ? 0 : 255, now = to > was ? LV_MIN(to, was + (int)dt) : LV_MAX(to, was - (int)dt);
    if (now != was) { lv_obj_set_style_opa(tour_l, (lv_opa_t)now, 0); lv_obj_update_flag(tour_l, LV_OBJ_FLAG_CLICKABLE, now > 127); }
}
static void tour_line(lv_obj_t *s) { if (have_seed || watching) return; lv_obj_t *const l = tour_l = tells_more(s, LT(TOUR_LINE), tour_opens); lv_obj_set_style_text_font(l, TOUR_LINE_FONT, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, LV_MAX(TOUR_LINE_Y * LCD_R / 180, him_o && him_clock_low(eye_r, him_face_has()) > 0 ? (int)lrintf(eye_at - LCD_R + him_clock_low(eye_r, him_face_has()) + TOUR_LINE_CLEAR * LCD_R / 180.0f) : 0));   /* under the time, where that stands under him */ lv_obj_add_event_cb(l, tour_l_gone, LV_EVENT_DELETE, NULL); }
static bool tour_due(void) {                                /* once per start, on the first page while there is no seed, when nothing moves there and nobody touches it */
    return !tr.came && on_home() && !have_seed && !watching && !pn.locked && !sleep_stage && !sw.on && !fm.on && !arr.timer && !mm_timer && !mm_dragging && !pull.on && !bar_o && lv_display_get_inactive_time(NULL) >= TOUR_WAIT_MS && lv_tick_elaps(home_at) >= TOUR_WAIT_MS;
}
