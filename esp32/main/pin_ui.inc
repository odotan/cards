/* pin_ui.inc - the pages of the PIN code, part of ui.c: the pad it is typed on, the lock, the wait after a wrong one, setting, changing and turning it off, and the look at the copy before that.
   pinstore.c keeps the lock and the count, pinwork.c does the slow part beside the screen. Words: shared/menu.js pin and pin_copy, numbers: shared/styles.js pin. Only on Jonemo: the web app keeps no seed.

   With a PIN on, the open wallet's seed is here only for the one act that the PIN was typed for (pin_act); in between only what is public of it stays, and some time after the screensaver starts, or after the
   screen goes dark where there is none, that goes too, and the PIN has to be typed before anything else (pin_lock_now). */

/* ---- the pad: one component for every page that a PIN is typed on ----
   The numbers fall, in another order, from other places and in other sizes each time, by the fall that every page has (circles.c); or they stand in rows. A number counts when the finger lets go of it, and
   its circle only gets a little smaller: another color just then would show it to whoever looks on. Six digits are checked with the sixth. For any other length there is an OK,
   gray until enough is typed, and there is always one that takes the last digit back, gray while there is none. Those two don't fall: they stand low in the middle, always there. */
static struct {
    lv_obj_t *s, *title, *dots, *low, *ring, *ball[PIN_KEYS]; lv_timer_t *t; uint32_t t0, last; int n, held, deals; pin_kind kind; bool lies; lv_point_t p0; uint32_t shown;
    float part, r[PIN_KEYS], x[PIN_KEYS], y[PIN_KEYS], seen[PIN_KEYS]; uint8_t is[PIN_KEYS]; int keys, least, most, places; float lit[2]; circle_fall fall; lv_obj_t *does; bool counts, acts; void (*typed)(void); uint32_t again; char text[PIN_MOST + 1];
} pd;   /* shown: since then the digit typed last stands in its place as itself, 0: as a dot like the others; again: when the one that takes a digit back, held, takes the next; held: the one under a finger, or -1; deals: how many bad piles there were; lies: all lie still, and may be typed; part, over: how much of the ring shows, and how long the work takes; seen: how big each is just now, of its size; least: with so many digits there is something for the OK to do; most: and no more than that; places: so many empty ones are shown; lit: how far those two are from gray; counts: the words under the dots say how many there are; acts: those words can be pressed; does: what is being done with the PIN */
static float pd_at(float y) { return LCD_R + y * LCD_F; }
static int pd_gap(int n) { return LV_MIN((int)(STY_PIN_DOT_GAP * STY_GLASS), (int)(STY_PIN_DOTS * STY_GLASS) / LV_MAX(n, 1)); }   /* from one dot to the next, whole pixels, so that each is round */
static float pd_title_y(void) { return pd.acts ? STY_PIN_ASK_TITLE_Y : STY_PIN_TITLE_Y; }
static void pd_low_at(void) { if (!pd.low) return; lv_obj_update_layout(pd.low); lv_obj_set_pos(pd.low, (int)lrintf(LCD_R - lv_obj_get_width(pd.low) / 2.0f), (int)lrintf(pd_at(pd.acts ? STY_PIN_ASK_LOW_Y : STY_PIN_LOW_Y) - lv_obj_get_height(pd.low) / 2.0f)); }   /* the words under the dots; those that can be pressed are small and stand over them, where no finger comes that types */
static void pd_says(const char *t);
static void pd_counts(void) {                               /* the dots, and for a new PIN how many digits there are */
    if (!pd.dots) return; lv_obj_invalidate(pd.dots); if (!pd.counts) return; char w[64];
    if (!pd.n) snprintf(w, sizeof w, MENU_PIN_LEAST, pd.least); else if (pd.n < pd.least) snprintf(w, sizeof w, MENU_PIN_SOME, pd.n, pd.least); else snprintf(w, sizeof w, pd.n == PIN_NEW_MOST ? MENU_PIN_MOST_THERE : MENU_PIN_HAVE, pd.n);
    if (strcmp(lv_label_get_text(pd.low), w)) { lv_label_set_text(pd.low, w); pd_low_at(); }
}
static void pd_empty(void) { memzero(pd.text, sizeof pd.text); pd.n = 0; pd.shown = 0; pd_counts(); }
static void pd_shut(void) { if (pd.t) lv_timer_delete(pd.t); heap_caps_free(pd.fall.xy); memzero(&pd, sizeof pd); pd.held = -1; }
static void pd_gone(lv_event_t *e) { if (lv_event_get_target(e) == pd.s) pd_shut(); }
static void pd_put(int i) {
    const float r = pd.r[i] * LCD_F * pd.seen[i]; const int d = (int)lrintf(2 * r); lv_obj_set_size(pd.ball[i], d, d); lv_obj_set_pos(pd.ball[i], (int)lrintf(LCD_R + pd.x[i] * LCD_F - d / 2.0f), (int)lrintf(LCD_R + pd.y[i] * LCD_F - d / 2.0f)); lv_obj_update_flag(pd.ball[i], LV_OBJ_FLAG_HIDDEN, pd.seen[i] < .05f);
}
static void pd_says(const char *t) {                        /* the title: on one row, in the biggest letters that have room there, unless it was given as two */
    static const lv_font_t *const step[] = { STY_PIN_TITLE_FONT, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16 }; (lv_label_set_text)(pd.title, t); if (strchr(t, '\n')) return;
    for (int k = pd.acts; k < 4; k++) { lv_obj_set_style_text_font(pd.title, step[k], 0); if (text_w(t, step[k]) <= 2 * rows_half(pd_title_y() * LCD_F, lv_font_get_line_height(step[k]) * .33f, LCD_R)) break; } lv_obj_align(pd.title, LV_ALIGN_CENTER, 0, (int)lrintf(pd_title_y() * LCD_F));
}
static void pd_dots(lv_event_t *e) {                        /* six places where there are six, or have to be, and all that is typed, on one line. Nothing says how long the right one is where it isn't six */
    const int n = LV_MAX(pd.places, pd.n), gap = pd_gap(n), size = LV_MIN((int)(STY_PIN_DOT * STY_GLASS), (gap * 7 + 6) / 9); lv_area_t a; lv_obj_get_coords(pd.dots, &a);
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.border_color = d.bg_color = LIGHT; d.border_width = 1;
    for (int i = 0; i < n; i++) {
        const int x = LCD_R - ((n - 1) * gap + size) / 2 + i * gap, y = (a.y1 + a.y2 + 1 - size) / 2; d.bg_opa = i < pd.n ? LV_OPA_COVER : LV_OPA_TRANSP; const lv_area_t o = { x, y, x + size - 1, y + size - 1 };
        if (pd.shown && i == pd.n - 1) {                    /* the one typed last is read for a moment: the numbers lie somewhere else each time, so a finger can't be sure of itself */
            const lv_font_t *const f = STY_PIN_SHOWN_FONT; const int h = lv_font_get_line_height(f), mid = (a.y1 + a.y2 + 1) / 2; lv_draw_label_dsc_t t; lv_draw_label_dsc_init(&t); t.font = f; t.color = LIGHT; t.align = LV_TEXT_ALIGN_CENTER; const char c[2] = { pd.text[i], 0 }; t.text = c; t.text_local = 1;
            const lv_area_t w = { x + size / 2 - gap, mid - h / 2, x + size / 2 + gap - 1, mid - h / 2 + h - 1 }; lv_draw_label(lv_event_get_layer(e), &t, &w); continue;
        }
        lv_draw_rect(lv_event_get_layer(e), &d, &o);
    }
}
static bool pd_ok(void) { return pd.kind != PIN_SIX && pd.n >= pd.least && !pn.busy; }   /* there is something for the OK to do */
static bool pd_can(int k) { return k < PIN_ERASE || (k == PIN_OK ? pd_ok() : pd.n > 0); }   /* it does something just now */
static void pd_type(int k) {
    if (k == PIN_OK) { if (pd_ok()) { click_play(); pd.typed(); } return; } if (k == PIN_ERASE) { if (pd.n) { pd.text[--pd.n] = 0; pd.shown = 0; pd_counts(); click_play(); } return; }
    if (pd.n >= (pd.kind == PIN_SIX ? 6 : pd.most)) return; pd.text[pd.n++] = (char)('0' + k); pd.text[pd.n] = 0; pd.shown = LV_MAX(lv_tick_get(), 1u); pd_counts(); click_play();
    if (pd.kind == PIN_SIX && pd.n == 6) pd.typed();
}
static const uint16_t PD_AGAIN[2] = STY_TYPING_AGAIN;       /* as on the keyboard: at once, and on while it is held */
static void pd_key(lv_event_t *e) {
    const int i = (int)(intptr_t)lv_event_get_user_data(e); const lv_event_code_t c = lv_event_get_code(e); if (lv_obj_get_screen(lv_event_get_target(e)) != pd.s) return; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (c == LV_EVENT_PRESSED) { pd.held = pd.lies && !pn.busy && pd_can(pd.is[i]) ? i : -1; pd.p0 = p; if (pd.held == i && pd.is[i] == PIN_ERASE) { pd_type(PIN_ERASE); pd.again = lv_tick_get() + PD_AGAIN[0]; } return; }
    const bool yes = c == LV_EVENT_RELEASED && pd.held == i && hypotf(p.x - pd.p0.x, p.y - pd.p0.y) < pd.r[i] * LCD_F; pd.held = -1; if (yes && pd.is[i] != PIN_ERASE) pd_type(pd.is[i]);
}
static void pd_label(int i) { lv_obj_t *const l = lv_obj_get_child(pd.ball[i], 0); if (pd.is[i] == PIN_OK) lv_label_set_text(l, MENU_PIN_OK); else if (pd.is[i] == PIN_ERASE) lv_label_set_text(l, ""); else lv_label_set_text_fmt(l, "%d", pd.is[i]); lv_obj_center(l); }
static void pd_sign(lv_event_t *e) {                        /* the sign on the one that takes a digit back */
    const int i = (int)(intptr_t)lv_event_get_user_data(e); if (i >= pd.keys || pd.is[i] != PIN_ERASE) return; lv_area_t a; lv_obj_get_coords(pd.ball[i], &a); sign_draw(lv_event_get_layer(e), SIGN_ERASE, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_PIN_ACT_PX / 24 * STY_GLASS * pd.seen[i], lv_obj_get_style_text_color(lv_obj_get_child(pd.ball[i], 0), 0), LV_OPA_COVER);
}
/* Each number has a shade of its own between the page's two colors, always the same one: 1 the darkest, and so on in the order of a phone's keys to 0, the lightest, whichever of the two is the page. The end that is the page's own is left free, so that no circle is lost in it */
static lv_color_t pd_shade(int k) {
    const bool low = lv_color_brightness(NAVY) < lv_color_brightness(LIGHT); const float at = (k + 9) % 10 / 9.0f, t = low ? STY_PIN_FREE + (1 - STY_PIN_FREE) * at : (1 - STY_PIN_FREE) * at; return lv_color_mix(low ? LIGHT : NAVY, low ? NAVY : LIGHT, (uint8_t)lrintf(255 * t));
}
static lv_color_t pd_ink(int k) { const int b = lv_color_brightness(pd_shade(k)); return LV_ABS(b - lv_color_brightness(LIGHT)) > LV_ABS(b - lv_color_brightness(NAVY)) ? LIGHT : NAVY; }
static void pd_lights(int i) {                              /* its color: OK and the one that takes a digit back are gray while they do nothing */
    static const uint32_t act[2][2] = { STY_PIN_ERASE_LOOK, STY_PIN_OK_LOOK }; const int k = pd.is[i]; const uint8_t m = k < PIN_ERASE ? 0 : (uint8_t)(255 * pd.lit[k - PIN_ERASE]); const uint32_t *const w = act[k == PIN_OK];
    const lv_color_t c = k < PIN_ERASE ? pd_shade(k) : lv_color_mix(lv_color_hex(w[0]), round_light(0), m); lv_obj_set_style_bg_color(pd.ball[i], c, 0); lv_obj_set_style_bg_color(pd.ball[i], c, LV_STATE_PRESSED); lv_obj_set_style_text_color(lv_obj_get_child(pd.ball[i], 0), k < PIN_ERASE ? pd_ink(k) : lv_color_mix(lv_color_hex(w[1]), NAVY, m), 0);
}
static void pd_rows(void) {                                 /* only when the falling could not be worked out, so that a PIN can still be typed */
    pd.keys = pd.kind == PIN_SIX ? PIN_KEYS - 1 : PIN_KEYS;
    for (int i = 0; i < pd.keys; i++) { pd.is[i] = (uint8_t)i; pd.r[i] = STY_PIN_GRID_R; const int row = i == 0 || i >= PIN_ERASE ? 3 : (i - 1) / 3; pd.x[i] = i == PIN_OK ? -STY_PIN_GRID_X : i == PIN_ERASE ? STY_PIN_GRID_X : i ? ((i - 1) % 3 - 1) * STY_PIN_GRID_X : 0; pd.y[i] = STY_PIN_GRID_Y + row * STY_PIN_GRID_STEP; }
    pd.lies = true;
}
static void pd_shows(void) { for (int i = 0; i < PIN_KEYS; i++) { pd.seen[i] = i < pd.keys; if (i < pd.keys) { pd_label(i); pd_lights(i); } pd_put(i); } }
static void pd_drops(void) { heap_caps_free(pd.fall.xy); memset(&pd.fall, 0, sizeof pd.fall); }
static void pd_falls(void) {                                /* one more pile, worked out whole before any of it shows. A bad one is never seen */
    pin_deal d; pin_deal_new(&d, pd.kind != PIN_SIX); d.n = pd.kind == PIN_SIX ? PIN_KEYS - 1 : PIN_KEYS; for (int i = PIN_ERASE; i < d.n; i++) { d.number[i] = (uint8_t)i; d.r[i] = STY_PIN_ACT_R; } circle_at c[PIN_KEYS]; memset(c, 0, sizeof c); for (int i = 0; i < d.n; i++) { c[i].r = d.r[i]; c[i].bare = !arc.o || arc.scr != pd.s; }
    pd_drops(); for (int i = PIN_ERASE; i < d.n; i++) { c[i].x = i == PIN_OK ? -STY_PIN_ACT_X : STY_PIN_ACT_X; c[i].y = STY_PIN_ACT_Y; } circles_deal(c, PIN_ERASE, d.in, c + PIN_ERASE, d.n - PIN_ERASE, &pd.fall); float x[PIN_KEYS], y[PIN_KEYS]; for (int i = 0; i < d.n; i++) { x[i] = c[i].x; y[i] = c[i].y; }
    if (!fall_there(&pd.fall) || !pin_pile_good(x, y, d.r, d.n)) { if (++pd.deals >= STY_PIN_DEALS) { pd_drops(); pd_rows(); pd_shows(); } return; }
    pd.keys = d.n; for (int i = 0; i < d.n; i++) { pd.is[i] = d.number[i]; pd.r[i] = d.r[i]; const bool stands = i >= PIN_ERASE; pd.x[i] = stands ? c[i].x : fall_at(&pd.fall, 0, i, 0); pd.y[i] = stands ? c[i].y : fall_at(&pd.fall, 0, i, 1); } pd_shows(); pd.t0 = lv_tick_get(); pd.deals = -1;
}
static void ring_works(lv_obj_t *ring, float *part, float dt) { *part = LV_MAX(*part, mixf(*part, pin_work_done(), LV_MIN(1.0f, dt * 8))); lv_arc_set_value(ring, (int)(1000 * *part)); }   /* a ring that fills by what pinwork.c has done */
#if SPEAKS
static void ears_shut(void) { const hear_state h = hear_now(); if (h == HEAR_LISTENS || h == HEAR_ENDS) say_drops(); }   /* the speech works in the memory that a PIN needs */
#else
#define ears_shut() ((void)0)
#endif
static void pd_tick(lv_timer_t *t) {
    const float dt = LV_MIN(.05f, lv_tick_elaps(pd.last) / 1000.0f); pd.last = lv_tick_get(); if (fm.on || lv_screen_active() != pd.s || sleep_stage >= 2) return;
    if (pd.shown && lv_tick_elaps(pd.shown) >= (uint32_t)(STY_PIN_SHOWS_S * 1000)) { pd.shown = 0; lv_obj_invalidate(pd.dots); }   /* the digit typed last becomes a dot like the others */
    if (!pd.lies && pd.deals >= 0) { pd_falls(); return; }
    if (!pd.lies) {
        const float at = lv_tick_elaps(pd.t0) * .06f * STY_PIN_FAST, last = pd.fall.steps - 1; pd.lies = at >= last; const int a = (int)LV_MIN(at, last), b = LV_MIN(a + 1, (int)last); const float f = LV_MIN(at, last) - a;
        for (int i = 0; i < PIN_ERASE; i++) { const float x = mixf(fall_at(&pd.fall, a, i, 0), fall_at(&pd.fall, b, i, 0), f), y = mixf(fall_at(&pd.fall, a, i, 1), fall_at(&pd.fall, b, i, 1), f); if (x != pd.x[i] || y != pd.y[i]) { pd.x[i] = x; pd.y[i] = y; pd_put(i); } }
        if (pd.lies) { heap_caps_free(pd.fall.xy); pd.fall.xy = NULL; } return;
    }
    if (pd.held >= 0 && pd.is[pd.held] == PIN_ERASE && pd.n && (int32_t)(lv_tick_get() - pd.again) >= 0) { pd_type(PIN_ERASE); pd.again = lv_tick_get() + PD_AGAIN[1]; }
    for (int i = PIN_ERASE; i < pd.keys; i++) { float *const q = &pd.lit[pd.is[i] - PIN_ERASE]; const float v = nearer_to(*q, pd_can(pd.is[i]), dt * 12); if (v != *q) { *q = v; pd_lights(i); } }
    for (int i = 0; i < pd.keys; i++) { const float to = pn.busy ? 0 : i == pd.held ? STY_PIN_HELD : 1, v = fabsf(to - pd.seen[i]) < .01f ? to : mixf(pd.seen[i], to, LV_MIN(1.0f, dt * 28)); if (v != pd.seen[i]) { pd.seen[i] = v; pd_put(i); } }
    if (pn.busy) ring_works(pd.ring, &pd.part, dt);
}
static void pd_again(const char *title) {                   /* the numbers anew, and nothing typed */
    pd_says(title); pd_empty(); pd_drops(); if (pd.does) lv_obj_delete(pd.does); pd.does = NULL; pd.lies = false; pd.held = -1; pd.deals = 0; pd.part = 0; lv_obj_add_flag(pd.ring, LV_OBJ_FLAG_HIDDEN); pd.lit[0] = pd.lit[1] = 0; for (int i = 0; i < PIN_KEYS; i++) lv_obj_add_flag(pd.ball[i], LV_OBJ_FLAG_HIDDEN); if (pd.low) { lv_obj_remove_flag(pd.low, LV_OBJ_FLAG_HIDDEN); pd_low_at(); }
}
static void pd_works(const char *what) {     /* the numbers go, and in their place stands what is being done with the PIN */
    pd.part = 0; lv_arc_set_value(pd.ring, 0); lv_obj_remove_flag(pd.ring, LV_OBJ_FLAG_HIDDEN); lv_obj_move_foreground(pd.ring); if (pd.low) lv_obj_add_flag(pd.low, LV_OBJ_FLAG_HIDDEN);
    pd.does = waits_line(pd.s, what, STY_PIN_DOES_FONT, 280); lv_obj_align(pd.does, LV_ALIGN_CENTER, 0, (int)lrintf(STY_PIN_DOES_Y * LCD_F));
}
static lv_obj_t *low_words(lv_obj_t *s, const char *t, const lv_font_t *f, lv_event_cb_t cb) {   /* a few quiet words, and with cb they can be pressed */
    lv_obj_t *l = lv_label_create(s); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(l, SOFT, 0);
    if (!cb) return l; lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); lv_obj_set_ext_click_area(l, 12); lv_obj_add_event_cb(l, cb, LV_EVENT_CLICKED, NULL); return l;
}
static lv_obj_t *pd_make(const char *title, pin_kind kind, int least, int places, void (*typed)(void), const char *low, lv_event_cb_t low_cb) {   /* the page, to be given its way back and shown. low: what stands under the dots, or NULL. It is always in the base pair, as Home is */
    scr_bg = scr_ink = 0; lv_obj_t *s = new_screen(); sheet_none(s); lv_obj_add_flag(s, LV_OBJ_FLAG_PRESS_LOCK); pd_shut(); pd.s = s; pd.kind = kind; pd.least = least; pd.most = PIN_MOST; pd.places = places; pd.typed = typed; pd.acts = low_cb != NULL; pd.last = lv_tick_get(); pd.t = lv_timer_create(pd_tick, 16, NULL); lv_obj_add_event_cb(s, pd_gone, LV_EVENT_DELETE, NULL);
    const bool two = strchr(title, '\n') != NULL; pd.title = text(s, title, two ? STY_PIN_TWO_FONT : STY_PIN_TITLE_FONT, 240); lv_obj_remove_flag(pd.title, EVEN_ROWS); lv_obj_align(pd.title, LV_ALIGN_CENTER, 0, (int)lrintf((two ? STY_PIN_TWO_Y : STY_PIN_TITLE_Y) * LCD_F)); pd.dots = lv_obj_create(s); lv_obj_remove_style_all(pd.dots); lv_obj_remove_flag(pd.dots, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(pd.dots, 300, 24); lv_obj_set_pos(pd.dots, LCD_R - 150, (int)lrintf(pd_at(STY_PIN_DOTS_Y)) - 12); lv_obj_add_event_cb(pd.dots, pd_dots, LV_EVENT_DRAW_MAIN, NULL);
    if (low) { pd.low = low_words(s, low, low_cb ? &lv_font_montserrat_16 : STY_PIN_LOW_FONT, low_cb); if (!low_cb) lv_obj_set_style_text_color(pd.low, LIGHT, 0); pd_low_at(); }
    for (int i = 0; i < PIN_KEYS; i++) {
        lv_obj_t *b = pd.ball[i] = act_base(s, 30, NULL, LV_EVENT_CLICKED, false), *l = lv_label_create(b); lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, pd_sign, LV_EVENT_DRAW_MAIN, (void *)(intptr_t)i); lv_obj_set_style_text_font(l, &lv_font_montserrat_28, 0); lv_obj_set_style_text_color(l, NAVY, 0);
        static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 3; k++) lv_obj_add_event_cb(b, pd_key, on[k], (void *)(intptr_t)i);
    }
    pd.ring = fill_ring(s, LCD_R, LCD_R, (1 - STY_PIN_RING_IN) * LCD_F, STY_PIN_RING_W * LCD_F, 270, 360, NAVY); lv_obj_set_style_arc_opa(pd.ring, LV_OPA_TRANSP, LV_PART_MAIN); pd_again(title); return s;
}

/* ---- what the PIN is asked for ---- */
static struct { bool (*does)(void); void (*then)(void); lv_event_cb_t back; const char *title; } asks;   /* title: what it is for, NULL: nothing special; does: beside the screen, as soon as it was right, with the key; then: on the screen; back: where its page leads, NULL on the lock, which leads nowhere */
static struct { char pin[PIN_MOST + 1]; bool (*does)(void); lv_obj_t *from; pin_answer a; bool ok, sets; } job;
static struct { lv_obj_t *s, *l; lv_timer_t *t; uint32_t shown; } wp;
static void ask_page(const char *title), wait_page(void), pin_done(void);
static void pin_holds(lv_obj_t *s);
static void pin_end(void) { if (pn.busy) { pn.late = true; return; } pn.scr = NULL; pn.held = false; memzero(pn.key, sizeof pn.key); keys_away(); }
static void pin_held_gone(lv_event_t *e) { if (lv_event_get_target(e) == pn.scr) pin_end(); }
static void pin_holds(lv_obj_t *s) { if (!pn.on || !pn.held) return; pn.scr = s; lv_obj_add_event_cb(s, pin_held_gone, LV_EVENT_DELETE, NULL); }   /* the key stays as long as that page does */
static bool act_open(void) { return !wal[wal_at].kept || wal_open(wal_at); }   /* the open wallet, with its keys */
static bool lock_opens(void) { bool ok = wal_open(wal_at); for (int k = 0; k < SEEDS && !ok; k++) ok = wal[k].on && wal_open(k); return ok && keys_away(); }
static void lock_then(void) { pn.locked = false; pn.page = NULL; if (have_seed) screen_home(); else screen_error(W_SEED_KEPT_SEED, W_SEED_SEED_KEPT_INSIDE_PUCK_NOT); }
static void job_ask(void *x) { job.a = pin_ask(job.pin, pn.key); memzero(job.pin, sizeof job.pin); if (job.a == PIN_YES) { pn.held = true; job.ok = !job.does || job.does(); } }
static bool job_start(pin_job what, int looks, bool trial, const char *says) {   /* the page's ring fills meanwhile */
    if (pn.busy) return false; ap_wait(); job.from = pd.s; job.ok = false; pn.busy = true; pn.late = false; ears_shut(); ui_spare(); if (!pin_work_start(what, NULL, looks, trial)) { pn.busy = false; return false; } pd_works(says); return true;
}
static const char *ask_title(void) { return asks.title ? asks.title : asks.back ? MENU_PIN_YOURS : MENU_PIN_LOCKED; }   /* the lock leads nowhere, so it says what it is */
static void ask_typed(void) { snprintf(job.pin, sizeof job.pin, "%s", pd.text); job.does = asks.does; job.sets = false; if (!job_start(job_ask, 1, false, MENU_PIN_CHECKS)) { memzero(job.pin, sizeof job.pin); pd_again(ask_title()); } }
static void pin_act(bool (*does)(void), void (*then)(void), lv_event_cb_t back) {
    if (!pn.on || pn.unread) { then(); return; } asks.does = does; asks.then = then; asks.back = back; asks.title = NULL; ask_page(NULL);
}
static void asks_again(lv_event_t *e) { ask_page(NULL); }
static void lock_page(void) { asks.does = lock_opens; asks.then = lock_then; asks.back = NULL; asks.title = NULL; ask_page(NULL); }
static void lock_go(lv_event_t *e) { lock_page(); }
/* A swipe up on the lock: no PIN after all. What was typed is forgotten, no try is counted, the device stays locked, and what rests there comes back over it */
static uint32_t lock_rests; static void lock_away(lv_event_t *e) { if (!pn.busy && pn.locked) lock_rests = LV_MAX(lv_tick_get(), 1u); }
static void lock_waits(void) {                              /* as soon as the page that was pulled up is down again */
    if (!lock_rests) return; if (!pn.locked || pn.busy || lv_tick_elaps(lock_rests) > 3000) { lock_rests = 0; return; } if (lv_screen_active() != pn.page || pull.on || lv_tick_elaps(lock_rests) < 60) return;
    lock_rests = 0; if (show_start_rests()) pd_again(ask_title());
}
static void asks_way(lv_obj_t *s) { pn.page = NULL; if (asks.back) add_back(s, asks.back); else { add_back(s, lock_away); show_here(s, lock_go); sheet_none(s); pn.page = s; } }
static void pin_forgot(lv_event_t *e) { if (pn.busy) return; rs.had = rs.what; rs.what = RS_MEMORY; rs.pin = true; rs_warn(); }   /* the very same page as Security > Reset with Erase device memory on, but without the PIN */
/* Over the page that the lock leads to stands the lock itself, and with the right PIN it opens before the page goes */
static struct { lv_obj_t *o; him_pic *pic; lv_timer_t *t; uint32_t t0; } lk;
static void lk_gone(lv_event_t *e) { if (lv_event_get_target(e) != lk.o) return; if (lk.t) lv_timer_delete(lk.t); him_free(lk.pic); memset(&lk, 0, sizeof lk); }
static void lk_draw(float open) { him_begin(lk.pic, LIGHT, NAVY); lock_draw(lk.pic, open, lv_color_to_u16(LIGHT), lv_color_to_u16(NAVY)); him_finish(lk.pic); lv_obj_invalidate(lk.o); }
static void lk_paint(lv_event_t *e) { him_into(e, lk.pic, LV_OPA_COVER); }
static void lk_make(lv_obj_t *s) {
    him_pic *const p = him_new_short(300); if (!p) return; lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R, LCD_R); lv_obj_set_pos(o, 0, 0);
    lk.o = o; lk.pic = p; lk.t = NULL; lv_obj_add_event_cb(o, lk_paint, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, lk_gone, LV_EVENT_DELETE, NULL); lk_draw(0);
}
static void pin_yes(void);
static void lk_tick(lv_timer_t *t) {
    const float k = lv_tick_elaps(lk.t0) / STY_BULB_LOCK_MS; lk_draw(ease_soft(LV_MIN(1.0f, k * 2))); if (k < 1) return; lv_timer_delete(t); lk.t = NULL; if (lv_screen_active() == lv_obj_get_screen(lk.o)) pin_yes(); else pin_end();
}
static bool lk_opens(void) { if (!pn.locked || !lk.o || lk.t || lv_obj_get_screen(lk.o) != lv_screen_active()) return false; lk.t0 = lv_tick_get(); lk.t = lv_timer_create(lk_tick, 16, NULL); return true; }
static void ask_page(const char *title) {
    if (pin_wait_s()) { wait_page(); return; } pin_kind kind = PIN_SIX; pin_is_on(&kind);   /* the OK stops being gray at the same digit whatever the PIN is, that of the shortest there may be, so it says nothing about its length */
    lv_obj_t *s = pd_make(title ? title : ask_title(), kind, PIN_LEAST_OLD, kind == PIN_SIX ? 6 : 0, ask_typed, MENU_PIN_FORGOT, pin_forgot); if (pn.locked) { hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL); lk_make(s); } asks_way(s); show(s);
}
/* A wrong one: how long until the next try, and how many are left */
static void wait_says(char *b, size_t n, uint32_t s) {
    char t[32]; const uint32_t m = (s + 59) / 60, h = m / 60, d = h / 24;
    if (s < 3600) snprintf(t, sizeof t, "%u:%02u", (unsigned)(s / 60), (unsigned)(s % 60)); else if (h < 48) snprintf(t, sizeof t, m % 60 ? W_SEED_H_H_MIN_MIN : "%u h", (unsigned)h, (unsigned)(m % 60)); else snprintf(t, sizeof t, h % 24 ? W_SEED_DAYS_DAYS_H_H : W_SEED_DAYS_DAYS, (unsigned)d, (unsigned)(h % 24));
    snprintf(b, n, MENU_PIN_NEXT, t);
}
static void wait_gone(lv_event_t *e) { if (lv_event_get_target(e) != wp.s) return; if (wp.t) lv_timer_delete(wp.t); memset(&wp, 0, sizeof wp); }
static void wait_tick(lv_timer_t *t) {
    if (lv_screen_active() != wp.s || fm.on || pull.on) return; const uint32_t left = pin_wait_s(); if (!left) { ask_page(NULL); return; } if (left == wp.shown) return; wp.shown = left; char b[60]; wait_says(b, sizeof b, left); lv_label_set_text(wp.l, b);
}
static void wait_page(void) {
    scr_bg = scr_ink = 0; lv_obj_t *s = new_screen(); sheet_none(s); lv_obj_add_flag(s, LV_OBJ_FLAG_PRESS_LOCK); if (wp.t) lv_timer_delete(wp.t); wp.s = s; lv_obj_t *c = body_with(s, PILL_Y + 24, MOOD_CALM); const int n = pin_tries_left(); const uint32_t left = pin_wait_s(); char b[60]; lv_obj_set_style_pad_row(c, 5, 0);
    headline(c, MENU_PIN_WRONG, &lv_font_montserrat_24, 240); wait_says(b, sizeof b, wp.shown = left); wp.l = text(c, b, &lv_font_montserrat_20, 250);
    snprintf(b, sizeof b, MENU_PIN_LEFT, n); text(c, n == 1 ? MENU_PIN_LEFT_ONE : b, &lv_font_montserrat_18, 240); if (n <= 3) text(c, MENU_PIN_LAST, &lv_font_montserrat_18, 250); if (left > 600) text(c, MENU_PIN_PLUGGED, &lv_font_montserrat_18, 250);
    lv_obj_align(low_words(s, MENU_PIN_FORGOT_LONG, &lv_font_montserrat_16, pin_forgot), LV_ALIGN_TOP_MID, 0, PILL_Y + 46); asks_way(s); wp.t = lv_timer_create(wait_tick, 200, NULL); lv_obj_add_event_cb(s, wait_gone, LV_EVENT_DELETE, NULL); show(s);
}
static void pin_erased(void) {                              /* that was the tenth: nothing of it is left in the flash, and nothing may be left here */
    pn.on = pn.locked = false; pn.page = NULL; forget_keys(); hd_watch_forget(); ed_watch_forget(); amounts_forget(); for (int k = 0; k < SEEDS; k++) { drop_text(&wal[k].words); drop_text(&wal[k].pass); wal[k].on = wal[k].kept = false; wal_named(k, ""); }
    note_ok(MOOD_CARE, MENU_PIN_GONE, MENU_PIN_GONE_SAYS, done_cb);
}
static void pin_yes(void) {
    if (job.does && !job.ok) { pin_end(); if (asks.back) note_ok(MOOD_CARE, W_SEED_NOT_OPENED, W_SEED_WALLET_COULD_NOT_READ, asks.back); else lock_then(); return; } pn.scr = NULL; asks.then(); if (!pn.scr) pin_end();
}
static void pin_came(void) {                                /* the work beside the screen is over */
    pn.busy = false; const bool here = pd.s && job.from == pd.s && lv_screen_active() == pd.s, late = pn.late; pn.late = false;
    if (job.sets) { if (!here || late) pin_end(); pin_done(); return; }
    if (job.a == PIN_GONE) { pin_end(); pin_erased(); return; }
    if (!here || late) { pin_end(); return; }
    switch (job.a) {
    case PIN_YES: if (!lk_opens()) pin_yes(); return;
    case PIN_JUST_NOW: pd_again(MENU_PIN_SAME); return;
    case PIN_AGAIN: { lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CALM); headline(c, MENU_PIN_NO_ROOM, &lv_font_montserrat_24, 240); text(c, MENU_PIN_NO_ROOM_SAYS, &lv_font_montserrat_18, 250); round_main(s, MENU_PIN_NO_ROOM_BUTTON, asks_again, LV_EVENT_CLICKED); asks_way(s); show(s); return; }
    case PIN_FAULT: note_ok(MOOD_CARE, MENU_PIN_FAULT, MENU_PIN_FAULT_SAYS, asks_again); return;
    default: if (pin_wait_s()) { wait_page(); return; } { char b[64]; snprintf(b, sizeof b, MENU_PIN_WRONG_LEFT, pin_tries_left()); pd_again(b); } return;   /* the first wrong one costs no wait: the numbers anew, and how many tries are left */
    }
}

/* ---- the copy, before a PIN goes on or another wallet behind it ----
   The tenth wrong PIN erases every wallet, so each has to be on paper or on a card first. On paper: some of its words are asked for, by their number, others each time */
static EXT_RAM_BSS_ATTR struct { char words[300], pass[260], sub[160]; int k; bool all, text, late; void (*then)(void); lv_event_cb_t back; } cp;   /* k: the wallet, all: each kept one in turn; late: one that was kept without a copy gets it now; text: the paper has a text of one's own, not the words */
static void copy_page(void), copy_next(void);
static void copy_end(void) { memzero(&cp, sizeof cp); words_back = words_on = NULL; words_pass = NULL; memzero(new_words, sizeof new_words); }
static void copy_back(lv_event_t *e) { memzero(new_words, sizeof new_words); words_back = NULL; copy_page(); }
static void copy_again(lv_event_t *e) { copy_back(e); }     /* from a page about a wrong word: a way of its own, or it would count as the page it came from */
static void copy_leave(lv_event_t *e) { const lv_event_cb_t to = cp.back; copy_end(); to(NULL); }
static void copy_good(void) { if (cp.all) { copy_lacks_set(cp.k, false); cp.k++; copy_next(); return; } void (*const then)(void) = cp.then; copy_end(); then(); }
/* A page with something that can't be undone: what it is, what it costs, and the two circles that are each to be held */
static struct { lv_obj_t *s; lv_timer_t *t; uint32_t last; both_t two; void (*then)(void); } sk;
static void sure_gone(lv_event_t *e) { if (lv_event_get_target(e) != sk.s) return; lv_timer_delete(sk.t); memset(&sk, 0, sizeof sk); }
static void sure_tick(lv_timer_t *t) {
    const float dt = LV_MIN(.05f, lv_tick_elaps(sk.last) / 1000.0f); sk.last = lv_tick_get(); if (fm.on || pull.on || lv_screen_active() != sk.s) return; if (both_runs(&sk.two, dt)) { lv_timer_pause(t); sk.then(); }
}
static void sure_page(const char *title, const char *says, void (*then)(void), lv_event_cb_t back) {
    lv_obj_t *s = new_screen(), *c = both_words(s, title, says); keep_awake = true;
    if (sk.t) lv_timer_delete(sk.t); both_make(s, &sk.two, c, true); sk.s = s; sk.then = then; sk.last = lv_tick_get(); sk.t = lv_timer_create(sure_tick, 16, NULL); lv_obj_add_event_cb(s, sure_gone, LV_EVENT_DELETE, NULL); add_back(s, back); show(s);
}
/* The test of what was written down: three words out of it, each to be picked from three that all stand in it. One part for a text and for the words of a mnemonic. In a text only a word that stands there once is asked about, so that one answer is right */
#define QZ_MOST 560
static EXT_RAM_BSS_ATTR struct { char text[2048], one[STY_PIN_WORDS][28], says[90]; struct { uint32_t is; uint16_t at; uint8_t len; bool row; } w[QZ_MOST]; int n, at[STY_PIN_ASKS], asked, right; bool words; int strict; void (*then)(void), (*skip)(void); lv_event_cb_t back; } qz;   /* is: a word without its capitals, as a number; row: the one before it is in the same row; strict: that one has to be 2: a name or a thing, 1: a longer word */
static uint32_t paper_is;                                   /* what was tested last with every answer right, as a number */
static uint32_t text_is(const char *t, size_t n) { uint32_t h = 2166136261u; for (size_t i = 0; i < n; i++) h = (h ^ (uint8_t)tolower((unsigned char)t[i])) * 16777619u; return h ? h : 1; }
static void quiz_wiped(void) { memzero(&qz, sizeof qz); }
static void quiz_reads(const char *t) {
    #define PART(c) (isalnum((unsigned char)(c)) || ((c) & 0x80))
    snprintf(qz.text, sizeof qz.text, "%s", t); qz.n = 0; const char *p = qz.text;
    while (*p && qz.n < QZ_MOST) {
        const size_t gap = strspn(p, " \n\t\r"); const bool row = gap == 1 && *p == ' '; p += gap; if (!*p) break; size_t m = strcspn(p, " \n\t\r"), a = 0, b = m; while (a < b && !PART(p[a])) a++; while (b > a && !PART(p[b - 1])) b--;
        if (b > a) { qz.w[qz.n].is = text_is(p + a, b - a); qz.w[qz.n].at = (uint16_t)(p + a - qz.text); qz.w[qz.n].len = (uint8_t)LV_MIN(b - a, 27); qz.w[qz.n].row = row && qz.n; qz.n++; } p += m;
    }
    #undef PART
}
static bool quiz_names(int i) { char b[28]; snprintf(b, sizeof b, "%.*s", qz.w[i].len, qz.text + qz.w[i].at); const bool is = story_names(b) || poem_names(b); memzero(b, sizeof b); return is; }
static bool quiz_acts(int i) {                              /* a word that reads like something to press (shared/menu.js pin_copy acts): never asked for, and never among the answers */
    char b[32] = " "; snprintf(b + 1, sizeof b - 2, "%.*s", qz.w[i].len, qz.text + qz.w[i].at); for (char *c = b; *c; c++) *c = (char)tolower((unsigned char)*c); strcat(b, " "); const bool is = strstr(MENU_COPY_ACTS, b) != NULL; memzero(b, sizeof b); return is;
}
static bool quiz_asks(int i) {                              /* can word i be asked for */
    if (quiz_acts(i)) return false; if (qz.words) return true; if (!i || !qz.w[i].row || qz.w[i].is == qz.w[i - 1].is) return false; for (int k = 0; k < qz.n; k++) if (k != i - 1 && qz.w[k].is == qz.w[i - 1].is) return false; return !qz.strict || (qz.strict == 1 ? qz.w[i - 1].len > 4 : quiz_names(i - 1));
}
static bool quiz_other(int i, int with) { if (quiz_acts(i) || qz.w[i].is == qz.w[qz.at[qz.asked]].is || (!qz.words && (!qz.w[i].row || qz.w[i].is == qz.w[qz.at[qz.asked] - 1].is))) return false; for (int k = 0; k < with; k++) if (text_is(qz.one[k], strlen(qz.one[k])) == qz.w[i].is) return false; return true; }
static int quiz_any(bool (*can)(int, int), int with) { int n = 0, k; for (int i = 0; i < qz.n; i++) n += can(i, with); if (!n) return -1; k = (int)pin_below((uint32_t)n); for (int i = 0; i < qz.n; i++) if (can(i, with) && !k--) return i; return -1; }
static bool quiz_new(int i, int with) { for (int k = 0; k < with; k++) if (qz.at[k] == i) return false; return quiz_asks(i); }
static const char *quiz_word(int i) { static char b[28]; snprintf(b, sizeof b, "%.*s", qz.w[i].len, qz.text + qz.w[i].at); return b; }
#define QZ_RUN 3
static const char *quiz_run(int i) {                        /* what the question quotes: the words before word i, up to QZ_RUN of its row, as they are written; the last of them stands nowhere else in the text, so neither does the run */
    static char b[48]; int a = i - 1; for (int k = 1; k < QZ_RUN && a > 0 && qz.w[a].row && qz.w[i - 1].at + qz.w[i - 1].len - qz.w[a - 1].at < (int)sizeof b; k++) a--;
    snprintf(b, sizeof b, "%.*s", qz.w[i - 1].at + qz.w[i - 1].len - qz.w[a].at, qz.text + qz.w[a].at); return b;
}
static void quiz_page(void);
static void quiz_back(lv_event_t *e) { const lv_event_cb_t to = qz.back; quiz_wiped(); to(NULL); }
static void quiz_wrong(lv_event_t *e) { quiz_back(e); }      /* the text once more, and then new questions */
static void quiz_pick(lv_event_t *e) {
    if (menu_arg != qz.right) { note_ok(MOOD_CALM, MENU_COPY_WRONG, MENU_COPY_WRONG_SAYS, quiz_wrong); return; } if (++qz.asked < STY_PIN_ASKS) { quiz_page(); return; }
    paper_is = text_is(qz.text, strlen(qz.text)); void (*const then)(void) = qz.then; quiz_wiped(); then();
}
static void quiz_skips(void) { void (*const then)(void) = qz.skip; quiz_wiped(); then(); }
static void quiz_again(lv_event_t *e) { quiz_page(); }
static void quiz_skip(lv_event_t *e) { sure_page(MENU_COPY_TEST_SKIP, MENU_COPY_TEST_SKIP_SAYS, quiz_skips, quiz_again); }
static void quiz_page(void) {
    static EXT_RAM_BSS_ATTR menu_item it[STY_PIN_WORDS + 2]; const int i = qz.at[qz.asked]; int n = 0; memset(qz.one, 0, sizeof qz.one); qz.right = (int)pin_below(STY_PIN_WORDS);
    char other[STY_PIN_WORDS][28]; for (int k = 0; k < STY_PIN_WORDS - 1; k++) { const int j = quiz_any(quiz_other, k); snprintf(qz.one[k], sizeof qz.one[k], "%s", j < 0 ? "" : quiz_word(j)); snprintf(other[k], sizeof other[k], "%s", qz.one[k]); }
    for (int k = 0, o = 0; k < STY_PIN_WORDS; k++) { snprintf(qz.one[k], sizeof qz.one[k], "%s", k == qz.right ? quiz_word(i) : other[o++]); it[n++] = (menu_item){ qz.one[k], quiz_pick, k, .r = (uint8_t)lrintf(STY_PIN_WORD_R * LCD_F) }; }
    memzero(other, sizeof other); if (qz.skip) it[n++] = (menu_item){ MENU_COPY_SKIPS, quiz_skip, 0, .r = (uint8_t)lrintf(STY_PIN_SKIP_R * LCD_F) }; it[n++] = menu_back(quiz_back);
    if (qz.words) snprintf(qz.says, sizeof qz.says, MENU_COPY_ASKS, i + 1); else snprintf(qz.says, sizeof qz.says, MENU_COPY_ASKS_TEXT, quiz_run(i));
    lv_obj_t *s = new_screen(); mm_called = PAGE_PIN_COPY; marble_menu(s, MENU_COPY_TEST, it, n, qz.says); show(s);
}
/* words: it is a mnemonic. then: once all is right; skip: without the test, or NULL; back: the page that shows it */
static void quiz(const char *t, bool words, void (*then)(void), void (*skip)(void), lv_event_cb_t back) {
    quiz_wiped(); quiz_reads(t); qz.words = words; qz.then = then; qz.skip = skip; qz.back = back; bool can = true;
    for (int hard = 2; hard >= 0; hard--) { qz.strict = hard; can = true; for (int k = 0; k < STY_PIN_ASKS && can; k++) can = (qz.at[k] = quiz_any(quiz_new, k)) >= 0; if (can) break; }   /* after a name or a thing; in a text with too few of those after any longer word, and at last after any */
    for (qz.asked = 0; qz.asked < STY_PIN_ASKS && can; qz.asked++) { int n = 0; char had[STY_PIN_WORDS][28]; for (; n < STY_PIN_WORDS - 1; n++) { const int j = quiz_any(quiz_other, n); if (j < 0) break; snprintf(qz.one[n], sizeof qz.one[n], "%s", quiz_word(j)); } can = n == STY_PIN_WORDS - 1; memzero(had, sizeof had); }
    qz.asked = 0; if (can) quiz_page(); else { quiz_wiped(); then(); }   /* a text too short to ask about */
}
static void copy_show(lv_event_t *e);
static void copy_shows(lv_event_t *e) { copy_show(e); }
static void copy_paper(lv_event_t *e) {
    memzero(new_words, sizeof new_words); words_back = NULL; const char *const t = cp.text ? made_text : cp.words; if (paper_is && paper_is == text_is(t, strlen(t))) { copy_good(); return; } quiz(t, !cp.text, copy_good, NULL, copy_shows);
}
static void copy_show(lv_event_t *e) {                      /* what has to be on the paper: the text, if the seed was made from one */
    if (cp.text) { lv_obj_t *l, *s = typed_page(MENU_COPY_TEXT, MENU_COPY_TEXT_SAYS, copy_back, copy_paper, &l); typed_text(l, made_text, NULL, false, 0); show(s); return; }
    snprintf(new_words, sizeof new_words, "%s", cp.words); words_pass = cp.pass; words_back = copy_back; words_on = copy_paper; screen_words();
}
/* On a card: written, unless this very copy is there already, then read anew from the card itself. The words lie open on it, so it has to come out before there is a PIN. One that is locked is no copy to rest on: what opens it can be forgotten like the PIN */
static bool cc_there(const char *words, const char *pass), cc_plain(const char *words, const char *pass);
static void card_put(void), copy_card(lv_event_t *e);
static void card_other(void) { card_in_page(MENU_COPY_CARD_NONE_SAYS, card_put, copy_back); }
static void copy_open(lv_event_t *e) {
    if (!sd_check()) { card_other(); return; } static EXT_RAM_BSS_ATTR card_copy c[CARD_COPIES + 1]; const bool there = cc_there(cp.words, cp.pass);
    if (!there && card_copies(c, CARD_COPIES + 1) >= CARD_COPIES) { static char full[80]; snprintf(full, sizeof full, MENU_COPY_CARD_OTHER_SAYS, CARD_COPIES); card_page(false, MOOD_CALM, MENU_COPY_CARD_OTHER, full, MENU_COPY_CARD_WAIT_OTHER, card_other, copy_back, NULL); return; }
    if (!there && !cc_plain(cp.words, cp.pass)) { note_ok(MOOD_CARE, MENU_COPY_CARD_FAILED, MENU_COPY_CARD_FAILED_SAYS, copy_back); return; }
    card_page(false, MOOD_GOOD, MENU_COPY_CARD_OUT, MENU_COPY_CARD_OUT_SAYS, MENU_COPY_CARD_WAIT_OUT, copy_good, copy_back, NULL);
}
static void copy_card(lv_event_t *e) {
    if (!sd_check()) { card_other(); return; } static EXT_RAM_BSS_ATTR card_copy c[CARD_COPIES + 1]; const int n = card_copies(c, CARD_COPIES + 1); bool locked = false; for (int k = 0; k < n; k++) locked |= c[k].lock == COPY_PIN || c[k].lock == COPY_PASSWORD;
    if (!locked || cc_there(cp.words, cp.pass)) { copy_open(NULL); return; }
    lv_obj_t *s = new_screen(), *b = body_with(s, BODY_MAIN, MOOD_CALM); headline(b, MENU_LOCK_IS_LOCKED, &lv_font_montserrat_24, 240); text(b, MENU_LOCK_IS_LOCKED_SAYS, &lv_font_montserrat_18, 250);
    round_two(button(s, MENU_LOCK_ADD_OPEN, copy_open, LV_EVENT_CLICKED, true), false, true, 0); round_two(button(s, MENU_LOCK_PAPER, copy_paper, LV_EVENT_CLICKED, false), true, false, 0); add_back(s, copy_back); show(s);
}
static void card_put(void) { copy_card(NULL); }
/* Skip for now: without a copy */
static void skip_done(void) { if (cp.all) { copy_lacks_set(cp.k, true); cp.k++; copy_next(); return; } void (*const then)(void) = cp.then; copy_end(); copy_skipped = true; then(); }
static void copy_skip(lv_event_t *e) { sure_page(MENU_COPY_SKIP, MENU_COPY_SKIP_SAYS, skip_done, copy_back); }
static void copy_page(void) {
    const menu_do does[] = { { "copy_paper", copy_paper, 0 }, { "copy_card", copy_card, 0 }, { "copy_show", cp.text ? NULL : copy_show, 0 }, { "copy_skip", cp.late ? NULL : copy_skip, 0 } }; static EXT_RAM_BSS_ATTR menu_item it[5]; int n = menu_from("pin_copy", does, MENU_N(does), it, 4); it[n++] = menu_back(copy_leave);
    int o = snprintf(cp.sub, sizeof cp.sub, cp.all && wal_several() ? MENU_COPY_SUB_OF : MENU_COPY_SUB, wal_name(cp.k)); if (cp.pass[0] && o < (int)sizeof cp.sub) snprintf(cp.sub + o, sizeof cp.sub - (size_t)o, " %s", MENU_COPY_WITH_PASS);
    lv_obj_t *s = new_screen(); marble_menu(s, menu_title("pin_copy"), it, n, cp.sub); show(s);
}
static void copy_next(void) {                               /* the next of the kept wallets, or on */
    while (cp.k < SEEDS && !wal[cp.k].kept) cp.k++; if (cp.k >= SEEDS) { void (*const then)(void) = cp.then; copy_end(); then(); return; }
    if (!puck_seed_read(cp.k, cp.words, sizeof cp.words, cp.pass, sizeof cp.pass)) { const lv_event_cb_t to = cp.back; copy_end(); note_ok(MOOD_CARE, MENU_PIN_FAILED, W_SEED_KEPT_SEED_COULD_NOT_READ, to); return; } copy_page();
}
static void copy_all(void (*then)(void), lv_event_cb_t back) { copy_end(); cp.all = true; cp.then = then; cp.back = back; copy_next(); }
static void copy_ask(void (*then)(void), lv_event_cb_t back) {   /* the wallet that waits in pending_text */
    copy_end(); copy_skipped = false; cp.then = then; cp.back = back; if (!pending_text) { back(NULL); return; } const char *const nl = strchr(pending_text, '\n'); snprintf(cp.words, sizeof cp.words, "%.*s", nl ? (int)(nl - pending_text) : (int)strlen(pending_text), pending_text); snprintf(cp.pass, sizeof cp.pass, "%s", nl ? nl + 1 : "");
    cp.text = made_text[0]; const char *const t = cp.text ? made_text : cp.words; if (paper_is && paper_is == text_is(t, strlen(t))) { copy_good(); return; } copy_page();   /* the words that were just tested on their own page are on the paper */
}

/* the copy of a kept wallet that has none yet, from Wallets */
static bool late_reads(void) { return kept_read(cp.k, cp.words, sizeof cp.words, cp.pass, sizeof cp.pass); }
static void late_done(void) { char b[160]; snprintf(b, sizeof b, MENU_COPY_RIGHT_SAYS, wal_name(late_k)); copy_lacks_set(late_k, false); note_ok(MOOD_GOOD, MENU_COPY_RIGHT, b, screen_set_seed); }
static void late_starts(void) { if (!pn.on && !late_reads()) { copy_end(); note_ok(MOOD_CARE, W_SEED_NOT_OPENED, W_SEED_WALLET_COULD_NOT_READ_ONE, screen_export); return; } copy_page(); }
static void copy_late(lv_event_t *e) { late_k = copy_lacking(); if (late_k < 0) return; copy_end(); cp.late = true; cp.k = late_k; cp.then = late_done; cp.back = screen_export; pin_act(late_reads, late_starts, screen_export); }

/* ---- setting one, another one, and none ---- */
static struct { bool change, first, seed; pin_kind kind; char pin[PIN_MOST + 1]; } np;   /* change: the old one was typed just now, and its key is held; first: from the question of the very first start; seed: with the wallet that waits, which is kept behind it at once */
static void new_pin(const char *title), again_page(void);
static void screen_splash(void), first_ask(void);
static void new_leave(lv_event_t *e) { memzero(np.pin, sizeof np.pin); if (np.seed) { np.seed = false; confirm_again(NULL); } else if (np.first) first_ask(); else screen_pin(NULL); }
static void wait_first(lv_event_t *e);
static void new_done(lv_event_t *e) { if (np.change) screen_pin(NULL); else wait_first(NULL); }   /* a first one: also when it is asked for */
static void new_goes(lv_event_t *e) { if (np.seed) { np.seed = false; take_then(); } else if (np.first) { np.first = false; screen_splash(); } else screen_pin(NULL); }
static void job_set(void *x) {
    job.ok = np.change ? pin_change(pn.key, np.pin, np.kind) : pin_turn_on(np.pin, np.kind, pn.key); pn.on = pin_is_on(NULL); if (pn.on && !np.change) keys_away();
    if (np.seed && job.ok) { pn.held = true; take_does(); } else if (!np.change) memzero(pn.key, sizeof pn.key); memzero(np.pin, sizeof np.pin);   /* the first wallet goes behind it with the key that is here now, so that it isn't asked for again */
}
static void pin_done(void) {
    const bool here = job.from && job.from == pd.s && lv_screen_active() == pd.s; if (np.seed) { pin_end(); if (job.ok) setting_save_int("pin_first", 0); } if (!here) { np.seed = false; return; }
    if (!job.ok && pin_work_no_room()) note_ok(MOOD_CARE, MENU_PIN_NO_ROOM, MENU_PIN_NO_ROOM_SAYS, new_leave); else if (!job.ok) note_ok(MOOD_CARE, MENU_PIN_FAILED, MENU_PIN_FAILED_SAYS, new_leave); else note_low(MOOD_GOOD, np.change ? MENU_PIN_CHANGED : MENU_PIN_DONE, np.change ? MENU_PIN_CHANGED_SAYS : MENU_PIN_DONE_SAYS, new_done);
}
static void new_again(void) {
    if (strcmp(np.pin, pd.text)) { memzero(np.pin, sizeof np.pin); new_pin(MENU_PIN_DIFFER); return; } job.sets = true; if (!job_start(job_set, 2, true, MENU_PIN_HARDENS)) { memzero(np.pin, sizeof np.pin); new_pin(NULL); }
}
static void again_back(lv_event_t *e) { memzero(np.pin, sizeof np.pin); new_pin(NULL); }   /* from the second time, and from the question about an easy one: to choose another */
static void again_page(void) { mm_called = NULL; lv_obj_t *s = pd_make(MENU_PIN_AGAIN, np.kind, PIN_LEAST, np.kind == PIN_SIX ? 6 : 0, new_again, MENU_PIN_AGAIN_SAYS, NULL); add_back(s, again_back); pin_holds(s); show(s); }
static void easy_yes(lv_event_t *e) { again_page(); }
static lv_obj_t *easy_page(lv_event_cb_t yes, lv_event_cb_t no) {   /* one of those that are tried first: it may still be used. The device's own and a card's */
    lv_obj_t *s = new_screen(), *c = body_with(s, PILL_Y - 40, MOOD_HUH); headline(c, MENU_PIN_EASY, &lv_font_montserrat_24, 240); text(c, MENU_PIN_EASY_SAYS, &lv_font_montserrat_18, 240);
    round_choice(button(s, MENU_PIN_EASY_YES, yes, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, MENU_PIN_EASY_NO, no, LV_EVENT_CLICKED, false), true, false); add_back(s, no); return s;
}
static void new_typed(void) {
    snprintf(np.pin, sizeof np.pin, "%s", pd.text); np.kind = strlen(np.pin) == 6 ? PIN_SIX : PIN_DIGITS; if (!pin_plain(np.pin)) { again_page(); return; }   /* six are checked with the sixth from here on, any more with OK */
    lv_obj_t *const s = easy_page(easy_yes, again_back); pin_holds(s); show(s);
}
static void new_pin(const char *title) { lv_obj_t *s = pd_make(title ? title : MENU_PIN_NEW, PIN_DIGITS, PIN_LEAST, PIN_LEAST, new_typed, " ", NULL); pd.counts = true; pd.most = PIN_NEW_MOST; pd_counts(); add_back(s, new_leave); pin_holds(s); show(s); }
static void new_starts(void) { np.change = false; setting_save_int("upd_no_pin", SET_DEF_UPD_NO_PIN); new_pin(NULL); }   /* a first PIN is asked for before an update too, whatever was chosen with the one before it */
static void pin_for_seed(void) { np.first = false; np.seed = true; new_starts(); }
static void change_starts(void) { np.change = true; np.first = np.seed = false; new_pin(NULL); }
static void pin_set(lv_event_t *e) { np.first = np.seed = false; copy_all(new_starts, screen_pin); }
static void pin_changes(lv_event_t *e) { pin_act(NULL, change_starts, screen_pin); }
static bool off_does(void) { const bool ok = act_open() && pin_turn_off(pn.key); pn.on = pin_is_on(NULL); return ok && !pn.on; }
static void off_done(void) { hd_watch_forget(); ed_watch_forget(); note_ok(MOOD_GOOD, MENU_PIN_TURNED_OFF, MENU_PIN_TURN_OFF_SAYS, screen_pin); }
static bool off_empty(void) { const bool ok = pin_turn_off(pn.key); pn.on = pin_is_on(NULL); return ok && !pn.on; }   /* no wallet is kept behind it */
static void pin_off_yes(lv_event_t *e) { pin_act(have_seed && wal[wal_at].kept ? off_does : off_empty, off_done, screen_pin); }
static void pin_turns_off(lv_event_t *e) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CALM); headline(c, MENU_PIN_TURN_OFF, &lv_font_montserrat_20, 240); text(c, MENU_PIN_TURN_OFF_SAYS, &lv_font_montserrat_18, 236); round_main(s, MENU_PIN_TURN_OFF_BUTTON, pin_off_yes, LV_EVENT_CLICKED); add_back(s, screen_pin); show(s);
}

/* ---- Settings > Security > PIN code ---- */
static int pin_wait_at(void) { const int s = setting_int("pin_wait", SET_DEF_PIN_WAIT); int at = 0; for (int i = 0; i < MENU_PIN_WAITS_N; i++) if (MENU_PIN_WAITS[i].s <= s) at = i; return at; }
static void pin_wait_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%s", LT(MENU_PIN_WAITS[i].name)); }
static struct { lv_obj_t *s, *ok, *sub, *says; int to; bool first; } waits;      /* ok: there only while it stands on a longer time than the one that counts; to: that longer one; first: right after a new PIN, when any of them counts at once and the OK leads on */
static void pin_wait_gone(lv_event_t *e) { if (lv_event_get_target(e) == waits.s) waits.s = waits.ok = waits.sub = waits.says = NULL; }
static void screen_pin_wait(lv_event_t *e);
static void pin_wait_kept(void) { setting_save_int("pin_wait", MENU_PIN_WAITS[waits.to].s); screen_pin_wait(NULL); }
static void pin_wait_ok(lv_event_t *e) { pin_act(NULL, pin_wait_kept, screen_pin_wait); }
static const char *wait_from(void) { return he_naps() ? MENU_PIN_WAIT : MENU_PIN_WAIT_DARK; }
static void pin_wait_turned(void *ctx, int i, bool done) {   /* less time counts at once, more only after the PIN */
    if (!done || !waits.s) return; if (waits.first) { setting_save_int("pin_wait", MENU_PIN_WAITS[i].s); return; } const bool more = i > pin_wait_at(); waits.to = i; if (!more) setting_save_int("pin_wait", MENU_PIN_WAITS[i].s);
    lv_obj_update_flag(waits.ok, LV_OBJ_FLAG_HIDDEN, !more); lv_obj_set_width(waits.sub, 290); lv_label_set_text(waits.sub, more ? MENU_PIN_LONGER : wait_from()); lv_obj_update_flag(waits.says, LV_OBJ_FLAG_HIDDEN, more);   /* the OK lies where the last line was */
}
static void waits_page(bool first) {
    lv_obj_t *s = new_screen(); waits.s = s; waits.first = first; lv_obj_add_event_cb(s, pin_wait_gone, LV_EVENT_DELETE, NULL); menu_heading(s, PAGE_PIN_WAIT); carousel_make(s, LCD_R, LCD_R + (int)lrintf(STY_PIN_WAIT_WHEEL_Y * LCD_R), &(carousel){ .up = true, .high = (int)lrintf(STY_PIN_WAIT_WHEEL_HIGH * LCD_R), .step_deg = STY_PIN_WAIT_WHEEL_STEP_DEG, .n = MENU_PIN_WAITS_N, .wide = (int)lrintf(STY_PIN_WAIT_WHEEL_WIDE * LCD_R), .item = pin_wait_item, .turned = pin_wait_turned, .ink = LIGHT }, pin_wait_at());
    lv_obj_t *t = waits.sub = text(s, wait_from(), &lv_font_montserrat_18, 280); lv_obj_set_style_text_color(t, SOFT, 0); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, STY_PIN_WAIT_SUB_Y); t = waits.says = text(s, first ? "" : MENU_PIN_ALWAYS, &lv_font_montserrat_18, 250); lv_obj_set_style_text_color(t, SOFT, 0); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, STY_PIN_WAIT_SAYS_Y);
    waits.ok = round_of(s, MENU_PIN_OK, first ? new_goes : pin_wait_ok, LV_EVENT_CLICKED, OK_R); add_back(s, first ? new_goes : screen_pin); if (first) { sheet_none(s); show(s); return; } lv_obj_add_flag(waits.ok, LV_OBJ_FLAG_HIDDEN); show_here(s, screen_pin_wait); show(s);
}
static void screen_pin_wait(lv_event_t *e) { waits_page(false); }
static void wait_first(lv_event_t *e) { waits_page(true); }
static void screen_pin(lv_event_t *e) {
    if (pn.unread) { note_ok(MOOD_CARE, MENU_PIN_UNREAD, MENU_PIN_UNREAD_SAYS, screen_set_seed); return; } if (forget_on()) { note_ok(MOOD_HUH, menu_title("pin"), MENU_PIN_NONE_KEPT, screen_set_seed); return; }
    if (!pn.on) {
        lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_REST); page_is(s, screen_pin); text(c, menu_title("pin"), &lv_font_montserrat_24, 240); text(c, MENU_PIN_WHY, &lv_font_montserrat_18, 250); round_main(s, MENU_PIN_SET, pin_set, LV_EVENT_CLICKED); add_back(s, screen_set_seed); show(s); return;
    }
    static const menu_do does[] = { { "pin_wait", screen_pin_wait, 0 }, { "pin_change", pin_changes, 0 }, { "pin_off", pin_turns_off, 0 } }; static EXT_RAM_BSS_ATTR menu_item it[4]; int n = menu_from("pin", does, MENU_N(does), it, 3); it[n++] = menu_back(screen_set_seed);
    lv_obj_t *s = new_screen(); page_is(s, screen_pin); marble_menu(s, menu_title("pin"), it, n, NULL); mm_note(0, LT(MENU_PIN_WAITS[pin_wait_at()].name)); show(s);
}
static void first_before(lv_event_t *e);                    /* the first steps again, at the one before Settings */
static void first_no(lv_event_t *e) { np.first = false; screen_splash(); }
static void first_yes(lv_event_t *e) { np.first = true; np.seed = false; new_starts(); }
static void first_ask(void) {                               /* once, at the very first start. There is no wallet yet, so its copy is looked at before the first one is kept */
    lv_obj_t *s = new_screen(); sheet_none(s); lv_obj_t *c = body_with(s, PILL_Y - 56, MOOD_REST); headline(c, MENU_PIN_FIRST, &lv_font_montserrat_20, 230); lv_obj_align(pill(s, MENU_PIN_FIRST_NO, first_no, LV_EVENT_CLICKED), LV_ALIGN_TOP_MID, 0, PILL_Y - 50); round_main(s, MENU_PIN_SET, first_yes, LV_EVENT_CLICKED); add_back(s, first_before); show(s);
}

#if UPDATES
/* A new version is only written once the PIN was typed for it, if there is one: looking needs none. One that can't be read by this version keeps nobody from a newer one. The memory that a PIN needs is the one a version comes through, so the PIN comes first, and then it
   downloads, is written and starts with nobody asked again */
static bool upd_yes; static void upd_forget(void) { upd_yes = false; }
static bool upd_free_on(void) { return MENU_TESTING && setting_int("upd_no_pin", SET_DEF_UPD_NO_PIN) != 0; }   /* Update without PIN, for testing only: without the pages for that it is off, whatever was chosen; over the Wi-Fi and from a phone alike. Only what is signed and newer comes either way (newer.c) */
static bool upd_needs_pin(void) { return pn.on && !pn.unread && !upd_yes && !upd_free_on(); }
static void upd_pin(void (*then)(void), lv_event_cb_t back) {   /* then goes on with upd_yes set */
    static char t[80]; snprintf(t, sizeof t, MENU_PIN_INSTALLS, newer()->version); asks.does = NULL; asks.then = then; asks.back = back; asks.title = t; ask_page(NULL);
}
#else
static void upd_forget(void) {}
#endif
/* ---- the lock ---- */
static bool rec_busy(void) {
#if ROOMY
    return rec_on();
#else
    return false;
#endif
}
static bool pin_making(void) { return wal_adding || (pending_text && strncasecmp(pending_text, "CARDS:SIGN1:", 12)) || new_words[0]; }   /* another wallet is being made or typed: it isn't kept yet, and maybe not on paper either */
static bool show_stays(void), show_rests(void), show_starts(void); static void show_moves(void);
static void words_away(void) {                              /* every word, passphrase and key that a page put somewhere on its way */
    payment_drop();
    memzero(new_words, sizeof new_words); tw_wipe(); drop_text(&tw_list); story_wiped(); memzero(&story_st, sizeof story_st); memzero(made_text, sizeof made_text); quiz_wiped(); drop_text(&pending_text); memzero(pass_text, sizeof pass_text);
    memzero(pe_line, sizeof pe_line); memzero(pe_opts, sizeof pe_opts); test_clear(); seed_forget(); qr_forget(); carousel_forget(); if (key_qr_buf) memzero(key_qr_buf, KEY_QR * KEY_QR * 2);
}
static void cc_watch(void), cc_wipe(void);
static void pin_lock_now(void) {
    upd_forget();
    const bool stays = show_stays(); if (!stays) show_shut(); ap_wait(); if (listen_status || ring) { sound_stop(); sound_partial(false); seal_forget(); test_text = NULL; key_qr = key_hint = NULL; ring = NULL; listen_status = NULL; }
    if (story_timer) { lv_timer_delete(story_timer); story_timer = NULL; } words_away(); copy_end(); cc_wipe(); memzero(np.pin, sizeof np.pin); pd_empty();
    pin_end(); forget_keys(); hd_watch_forget(); ed_watch_forget(); amounts_forget(); ap_forget(); pn.locked = true; show_anim = LV_SCR_LOAD_ANIM_NONE; screen_home(); if (stays) show_moves();
}
static void pin_watch(void) {                               /* from ui_poll */
    lock_waits();
    cc_watch();
    static uint32_t t, rest; const uint32_t now = lv_tick_get(), n = (now - t) / 1000; if (n && !pn.busy) { t += n * 1000; if (pn.on) pin_seconds(n); }
    if (pn.busy && !pin_work_busy() && !fm.on && !pull.on) pin_came();
    const int rests_s = locks_from(); const bool rests = eyes_asleep || show_rests() || sleep_stage, off = sleep_stage >= 2 || (rests && (rest || sleep_stage || lv_display_get_inactive_time(NULL) >= 1000u * rests_s)); if (!off || show_holds()) rest = 0; else if (!rest) rest = now ? now : 1;   /* since when he rests: from when the light goes down, a little after the screensaver has come, or his eyes shut on a page where he can't play it; or the dark */
    if (!pn.on || pn.locked || pn.busy || !have_seed || fm.on || pull.on || rec_busy()) return; for (int k = 0; k < SEEDS; k++) if (wal[k].on && !wal[k].kept) return;   /* one that is only here would be gone for good */
    const int32_t idle = (int32_t)lv_display_get_inactive_time(NULL), wait = setting_int("pin_wait", SET_DEF_PIN_WAIT) * 1000; int32_t left;   /* ms until it locks, if nobody touches it */
    if (pin_making()) left = STY_PIN_MAKING_S * 1000 - idle; else if (off) left = LV_MAX(wait - (int32_t)(now - rest), show_starts() ? 1 : 0); else { left = STY_PIN_IDLE_S * 1000 - idle; if ((light_goes() || he_rests()) && idle < rests_s * 1000) left = LV_MIN(left, rests_s * 1000 - idle + wait); }
    if (left <= 0 && !show_holds()) pin_lock_now();   /* never under a lit bulb */
}
