/* card_ui.inc - the copies of wallets on the SD card, part of ui.c: what is on the card, one of them to open or erase, and three ways to write another one: behind a password, behind a PIN, or not locked.
   sdcard.c has the files, core/cardcopy.c what stands in one, core/pin.c the locking, which goes on beside the screen (pinwork.c). Words: shared/menu.js card_wallets, card_wallet and card_lock.
   What is typed and the words are here only while a page of these is up; the last one that goes wipes them */
#define CC_LEAST 8                                          /* letters of a password */
#define CC_MS 2000                                          /* how long a puck needs for one try at it */
static EXT_RAM_BSS_ATTR struct {
    card_copy c[CARD_COPIES + 1]; char label[CARD_COPIES + 1][COPY_NAME + 24], typed[PIN_MOST + 1], secret[PIN_MOST + 1], words[300], pass[260], text[COPY_TEXT], sub[80];
    lv_obj_t *s, *ring; lv_event_cb_t back; int n, at; uint32_t last; float part; bool adds, shuts, busy, waits, mine; card_kind kind; volatile pin_result r;
} cc;   /* s: the page that is up; adds: from Backup, so the open wallet can go on the card too; at: which one; shuts: a copy is being written, or one opened; waits, busy: the work is about to begin, and goes on; mine: that page is still there when it is over */
static void cc_list(void), cc_list_again(lv_event_t *e), cc_one(lv_event_t *e), cc_one_again(lv_event_t *e), cc_lock_again(lv_event_t *e);
static void cc_wipe(void) { memzero(cc.typed, sizeof cc.typed); if (cc.busy) return; memzero(cc.secret, sizeof cc.secret); memzero(cc.words, sizeof cc.words); memzero(cc.pass, sizeof cc.pass); memzero(cc.text, sizeof cc.text); }
static void cc_gone(lv_event_t *e) { if (lv_event_get_target(e) != cc.s) return; cc.s = cc.ring = NULL; cc.waits = false; cc_wipe(); }
static void cc_page(lv_obj_t *s) { cc.s = s; cc.ring = NULL; lv_obj_add_event_cb(s, cc_gone, LV_EVENT_DELETE, NULL); }
static void cc_note(int mood, const char *title, const char *says, lv_event_cb_t go) { cc_wipe(); note_ok(mood, title, says, go); }
static const char *cc_name(const card_copy *c) { return c->name[0] ? c->name : MENU_CARD_OLDER; }

/* ---- what is on the card ---- */
static void cc_leave(lv_event_t *e) { (cc.adds ? screen_set_seed : screen_have)(NULL); }
static void cc_in(void) { cc_list(); }
static void cc_day(char *b, size_t n, const char *day) {    /* 2026-12-31 as it is said elsewhere */
    int y, m, d; if (sscanf(day, "%d-%d-%d", &y, &m, &d) != 3 || m < 1 || m > 12) { *b = 0; return; } char t[24]; day_says(t, sizeof t, &(struct tm){ .tm_mday = d, .tm_mon = m - 1, .tm_year = y - 1900 }); snprintf(b, n, MENU_CARD_SAVED, t);
}
static bool card_has_name(const char *n) { static EXT_RAM_BSS_ATTR card_copy c[CARD_COPIES + 1]; if (!sd_check()) return false; const int all = card_copies(c, CARD_COPIES + 1); for (int k = 0; k < all; k++) if (!strcasecmp(c[k].name, n)) return true; return false; }
static void cc_load(void) {                                 /* cc.words and cc.pass are the copy's: on to its number and Next, as with a phrase that was typed */
    uint8_t seed[64]; hd_node m; bool same = false; if (seed_from_words(cc.words, cc.pass, seed)) { hd_from_seed(&m, seed, 64); same = have_seed && hd_fingerprint(&m) == fingerprint; hd_wipe(&m); } memzero(seed, sizeof seed);
    if (same) { cc_note(MOOD_GOOD, MENU_CARD_IN_SAME, MENU_CARD_IN_SAME_SAYS, cc_list_again); return; }
    char *const w = malloc(600); if (!w) return; snprintf(w, 600, cc.pass[0] ? "%s\n%s" : "%s", cc.words, cc.pass); card_was_locked = cc.c[cc.at].lock != COPY_OPEN; if (cc.adds) wal_adding = have_seed; snprintf(wal_next, WAL_NAME, "%s", cc.c[cc.at].name); if (wal_unnamed(wal_next) || wal_has_name(wal_next, -1)) wal_next[0] = 0; cc_wipe(); confirm_seed(w, W_CARD_FROM_SD_CARD);
}
static void cc_ask(const char *title);
static void cc_open(lv_event_t *e) {
    const card_copy *const c = &cc.c[cc.at]; if (!sd_check() || !card_copy_read(c, cc.text, sizeof cc.text) || c->lock == COPY_BROKEN) { cc_note(MOOD_CARE, MENU_CARD_IN_BROKEN, MENU_CARD_IN_BROKEN_SAYS, cc_list_again); return; }
    if (c->lock != COPY_OPEN) { cc.shuts = false; cc.kind = c->lock == COPY_PIN ? CARD_PIN : CARD_PASSWORD; cc_ask(NULL); return; }
    if (copy_read(cc.text, cc.words, sizeof cc.words, cc.pass, sizeof cc.pass)) cc_load(); else cc_note(MOOD_CARE, MENU_CARD_IN_BROKEN, MENU_CARD_IN_BROKEN_SAYS, cc_list_again);
}
static void cc_tap(lv_event_t *e) { cc.at = menu_arg; if (cc.adds) cc_one(NULL); else cc_open(NULL); }
static void cc_add(lv_event_t *e);
static void cc_list(void) {
    if (!sd_check()) { card_in_page(MENU_COPY_CARD_NONE_SAYS, cc_in, cc_leave); return; } cc.n = card_copies(cc.c, CARD_COPIES + 1);
    const char *const is[] = { MENU_CARD_IS_OPEN, MENU_CARD_IS_PIN, MENU_CARD_IS_PASSWORD, MENU_CARD_IS_BROKEN }; static EXT_RAM_BSS_ATTR menu_item it[CARD_COPIES + 3]; int n = 0;
    for (int k = 0; k < cc.n; k++) { snprintf(cc.label[k], sizeof cc.label[k], "%s, %s", cc_name(&cc.c[k]), is[cc.c[k].lock]); it[n++] = (menu_item){ cc.label[k], cc_tap, k, .look = (uint8_t)(1 + MENU_MANY_LOOKS[k % MENU_N(MENU_MANY_LOOKS)]), .r = 58 }; }
    if (cc.adds && cc.n < CARD_COPIES) { const menu_do does[] = { { "card_add", cc_add } }; n += menu_from("card_wallets", does, 1, it + n, 1); } it[n++] = menu_back(cc_leave);
    if (cc.n == 1) snprintf(cc.sub, sizeof cc.sub, "%s", MENU_CARD_ONE); else snprintf(cc.sub, sizeof cc.sub, MENU_CARD_MANY, cc.n);
    lv_obj_t *s = new_screen(); page_is(s, cc_list_again); marble_menu(s, menu_title("card_wallets"), it, n, cc.sub); show(s);
}
static void (*cc_then)(void); static void cc_kept(void), cc_keep_in(void);   /* the copy that the setup's answer wants, before its wallet is taken: on from there. NULL: from a menu */
static void cc_list_again(lv_event_t *e) { if (cc_then) cc_keep_in(); else if (cc.adds && sd_check() && !card_copies_any()) screen_set_seed(NULL); else cc_list(); }
static void cc_start(void) { if (!sd_check()) { card_in_page(MENU_COPY_CARD_NONE_SAYS, cc_start, screen_set_seed); return; } if (card_copies_any()) { cc_list(); return; } cc.n = 0; cc_add(NULL); }
static void copy_late(lv_event_t *e);
static void cc_here(lv_event_t *e) { cc_start(); }
static void screen_export(lv_event_t *e) { cc_then = NULL;             /* Settings > Security > Backup */
    const int lacks = copy_lacking(); if (lacks >= 0) {
        static const menu_do does[] = { { "card_list", cc_here }, { "copy_now", copy_late } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("backup", does, MENU_N(does), it, 2); it[n++] = menu_back(screen_set_seed); cc.adds = true;
        static char none[80]; snprintf(none, sizeof none, MENU_COPY_NONE, wal_name(lacks)); lv_obj_t *s = new_screen(); page_is(s, screen_export); marble_menu(s, menu_title("backup"), it, n, none); show(s); return;
    }
    cc.adds = true; if (!have_seed) { screen_note(MOOD_HUH, W_CARD_NO_SEED, W_CARD_BRING_SEED_PUCK_FIRST, screen_set_seed); return; } cc_start();
}
static void load_from_card(lv_event_t *e) { cc_then = NULL; cc.adds = false; cc_list(); }

/* ---- one of them ---- */
static void cc_erased(void) { if (!sd_check() || !card_copy_wipe(&cc.c[cc.at])) { cc_note(MOOD_CARE, MENU_CARD_IN_ERASED_NOT, MENU_CARD_IN_ERASED_NOT_SAYS, cc_list_again); return; } cc_list_again(NULL); }
static void cc_erase(lv_event_t *e) { char t[60]; snprintf(t, sizeof t, MENU_CARD_IN_ERASE_ASK, cc_name(&cc.c[cc.at])); sure_page(t, MENU_CARD_IN_ERASE_SAYS, cc_erased, cc_one_again); }
static void cc_one(lv_event_t *e) {
    const char *const is[] = { MENU_CARD_SUB_OPEN, MENU_CARD_SUB_PIN, MENU_CARD_SUB_PASSWORD, MENU_CARD_SUB_BROKEN }; const card_copy *const c = &cc.c[cc.at]; char day[40]; cc_day(day, sizeof day, c->day); snprintf(cc.sub, sizeof cc.sub, "%s%s%s", is[c->lock], day[0] ? ", " : "", day);
    const menu_do does[] = { { "card_open", c->lock == COPY_BROKEN ? NULL : cc_open }, { "card_erase", cc_erase } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("card_wallet", does, 2, it, 2); it[n++] = menu_back(cc_list_again);
    lv_obj_t *s = new_screen(); page_is(s, cc_one_again); marble_menu(s, cc_name(c), it, n, cc.sub); show(s);
}
static void cc_one_again(lv_event_t *e) { cc_one(NULL); }

/* ---- another one: how it is locked ---- */
static void cc_lock(lv_event_t *e), cc_pin_way(lv_event_t *e), cc_open_way(lv_event_t *e);
static void cc_lock_leave(lv_event_t *e) { cc_wipe(); if (cc_then) { cc_then = NULL; confirm_again(NULL); } else if (cc.n) cc_list(); else screen_set_seed(NULL); }
static void cc_has(void) { snprintf(cc.words, sizeof cc.words, "%s", seed_words); snprintf(cc.pass, sizeof cc.pass, "%s", seed_pass); cc_lock(NULL); }
static void cc_add(lv_event_t *e) { pin_act(act_open, cc_has, cc_lock_leave); }
static void cc_way(const char *title, const char *says, const char *less, lv_event_cb_t does, const char *more, lv_event_cb_t better) {   /* less: the way that was picked, where there is a better one */
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_REST); sheet_none(s); headline(c, title, &lv_font_montserrat_24, 240); text(c, says, &lv_font_montserrat_18, 250);
    if (less) { round_two(button(s, less, does, LV_EVENT_CLICKED, true), false, true, 6); round_two(button(s, more, better, LV_EVENT_CLICKED, false), true, false, 6); } else round_main(s, more, better, LV_EVENT_CLICKED);
    add_back(s, cc_lock_again); cc_page(s); show(s);
}
static void cc_password(lv_event_t *e) { cc.shuts = true; cc.kind = CARD_PASSWORD; memzero(cc.secret, sizeof cc.secret); cc_ask(NULL); }
static void cc_password_way(lv_event_t *e) { cc_way(MENU_LOCK_PASSWORD, MENU_LOCK_PASSWORD_SAYS, NULL, NULL, W_COMMON_NEXT, cc_password); }
static void cc_pin(lv_event_t *e) { cc.shuts = true; cc.kind = CARD_PIN; memzero(cc.secret, sizeof cc.secret); cc_ask(NULL); }
static void cc_pin_way(lv_event_t *e) { cc_way(MENU_LOCK_PIN, MENU_LOCK_PIN_SAYS, NULL, NULL, W_COMMON_NEXT, cc_pin); }
static bool cc_writes(const char *body) {                   /* under the wallet's name, or the next one that no copy on this card has */
    char name[COPY_NAME], day[COPY_DAY] = ""; const char *const own = cc.adds ? wal_name(wal_at) : cp.all || cp.late ? wal_name(cp.k) : wal_coming(); snprintf(name, sizeof name, "%s", own); cc.n = card_copies(cc.c, CARD_COPIES + 1);
    for (int i = 2; i < 100; i++) { bool had = false; for (int k = 0; k < cc.n; k++) had |= !strcmp(cc.c[k].name, name); if (!had) break; snprintf(name, sizeof name, "%.20s (%d)", own, i); }
    if (clock_known()) { struct tm t; clock_now(&t); snprintf(day, sizeof day, "%04u-%02u-%02u", (unsigned)(t.tm_year + 1900) % 10000, (unsigned)(t.tm_mon + 1) % 100, (unsigned)t.tm_mday % 100); }
    static EXT_RAM_BSS_ATTR char all[COPY_TEXT]; const bool ok = sd_check() && copy_make(all, sizeof all, name, day, body) && card_copy_add(all); memzero(all, sizeof all); return ok;
}
static bool cc_there(const char *words, const char *pass) {  /* a copy of these very words, not locked, read from the card itself */
    static EXT_RAM_BSS_ATTR struct { card_copy c[CARD_COPIES + 1]; char text[COPY_TEXT], w[300], p[260]; } q; const int n = card_copies(q.c, CARD_COPIES + 1); bool there = false;
    for (int k = 0; k < n && !there; k++) there = q.c[k].lock == COPY_OPEN && card_copy_read(&q.c[k], q.text, sizeof q.text) && copy_read(q.text, q.w, sizeof q.w, q.p, sizeof q.p) && !strcmp(q.w, words) && !strcmp(q.p, pass);
    memzero(&q, sizeof q); return there;
}
static bool cc_plain(const char *words, const char *pass) { static EXT_RAM_BSS_ATTR char b[COPY_TEXT]; const bool ok = copy_plain(b, sizeof b, words, pass) && cc_writes(b) && cc_there(words, pass); memzero(b, sizeof b); return ok; }
static void cc_made(lv_event_t *e);
static void cc_dont(lv_event_t *e) {
    if (sd_check() && cc_there(cc.words, cc.pass)) { cc_note(MOOD_GOOD, MENU_LOCK_THERE, MENU_LOCK_THERE_SAYS, cc_made); return; }
    const bool ok = cc_plain(cc.words, cc.pass); if (ok && !cc_then && wal[wal_at].kept) copy_lacks_set(wal_at, false); cc_note(ok ? MOOD_GOOD : MOOD_CARE, ok ? MENU_LOCK_DONE : MENU_LOCK_NOT_DONE, ok ? MENU_LOCK_DONE_OPEN : MENU_LOCK_NOT_DONE_SAYS, ok ? cc_made : cc_list_again);
}
static void cc_open_way(lv_event_t *e) { cc_way(MENU_LOCK_OPEN, MENU_LOCK_OPEN_SAYS, MENU_LOCK_DONT, cc_dont, MENU_LOCK_LOCK, cc_password); }
static void cc_lock(lv_event_t *e) {
    if (cc_then && !setting_int("card_open", -1)) {           /* the setup was told that it is locked: only with what */
        lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_REST); sheet_none(s); headline(c, MENU_LOCK_WHICH, &lv_font_montserrat_24, 250); text(c, MENU_LOCK_SUB, &lv_font_montserrat_18, 250);
        round_choice(button(s, "PIN", cc_pin_way, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, MENU_LOCK_TYPE, cc_password_way, LV_EVENT_CLICKED, false), true, false); add_back(s, cc_lock_leave); cc_page(s); show(s); return;
    }
    static const menu_do does[] = { { "lock_password", cc_password_way }, { "lock_pin", cc_pin_way }, { "lock_open", cc_open_way } }; static EXT_RAM_BSS_ATTR menu_item it[4]; int n = menu_from("card_lock", does, 3, it, 3); it[n++] = menu_back(cc_lock_leave);
    lv_obj_t *s = new_screen(); sheet_none(s); marble_menu(s, menu_title("card_lock"), it, n, MENU_LOCK_SUB); cc_page(s); show(s);
}
static void cc_made(lv_event_t *e) { if (cc_then) cc_kept(); else cc_list_again(NULL); }   /* it is on the card */
static void cc_lock_again(lv_event_t *e) { memzero(cc.typed, sizeof cc.typed); memzero(cc.secret, sizeof cc.secret); cc_lock(NULL); }

/* ---- the password or the PIN, for a new copy twice, and the work with it ---- */
static void cc_begins(void) {                               /* a page with nothing to do on it: the ring fills by what is done */
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_REST); sheet_none(s); no_back(s, "card"); keep_awake = true; headline(c, cc.shuts ? MENU_LOCK_LOCKING : MENU_CARD_IN_OPENING, &lv_font_montserrat_24, 240); cc_page(s);
    cc.ring = fill_ring(s, LCD_R, LCD_R, (1 - STY_PIN_RING_IN) * LCD_F, STY_PIN_RING_W * LCD_F, 270, 360, NAVY); lv_obj_set_style_arc_opa(cc.ring, LV_OPA_TRANSP, LV_PART_MAIN); lv_arc_set_value(cc.ring, 0); cc.part = 0; cc.waits = true; show(s);
}
static void cc_easy_yes(lv_event_t *e) { cc_ask(MENU_LOCK_PIN_AGAIN); }
static void cc_easy_no(lv_event_t *e) { memzero(cc.secret, sizeof cc.secret); cc_ask(NULL); }
static void cc_typed(const char *what) {
    if (!cc.shuts) { snprintf(cc.secret, sizeof cc.secret, "%s", what); cc_begins(); return; } const bool pin = cc.kind == CARD_PIN;
    if (!cc.secret[0]) { snprintf(cc.secret, sizeof cc.secret, "%s", what); if (pin && pin_plain(what)) { lv_obj_t *const s = easy_page(cc_easy_yes, cc_easy_no); cc_page(s); show(s); return; } cc_ask(pin ? MENU_LOCK_PIN_AGAIN : MENU_LOCK_AGAIN); return; }
    if (strcmp(cc.secret, what)) { memzero(cc.secret, sizeof cc.secret); cc_ask(pin ? MENU_LOCK_PIN_DIFFER : MENU_LOCK_DIFFER); return; } cc_begins();
}
static void cc_letters(void) { char b[PIN_MOST + 1]; snprintf(b, sizeof b, "%s", cc.typed); memzero(cc.typed, sizeof cc.typed); cc_typed(b); memzero(b, sizeof b); }
static void cc_digits(void) { char b[PIN_MOST + 1]; snprintf(b, sizeof b, "%s", pd.text); cc_typed(b); memzero(b, sizeof b); }
static void cc_ask(const char *title) {
    const lv_event_cb_t back = cc.shuts ? cc_lock_again : cc.adds ? cc_one_again : cc_list_again; memzero(cc.typed, sizeof cc.typed);
    if (cc.kind == CARD_PIN) {
        const bool counts = cc.shuts && !cc.secret[0]; lv_obj_t *s = pd_make(title ? title : cc.shuts ? MENU_LOCK_PIN_NEW : MENU_CARD_IN_PIN, PIN_DIGITS, PIN_LEAST, counts ? PIN_LEAST : 0, cc_digits, counts ? " " : NULL, NULL); if (counts) { pd.counts = true; pd.most = PIN_NEW_MOST; pd_counts(); } add_back(s, back); cc_page(s); show(s); return;
    }
    static char hint[40]; snprintf(hint, sizeof hint, MENU_LOCK_LEAST, CC_LEAST); if (!title) title = cc.shuts ? MENU_LOCK_TYPE : MENU_CARD_IN_PASSWORD;
    lv_obj_t *const s = lv_obj_get_screen(type_page((keyboard){ .title = title, .hint = cc.shuts && !cc.secret[0] ? hint : title, .text = cc.typed, .room = sizeof cc.typed, .least = cc.shuts ? CC_LEAST : 1, .hides = true, .done = cc_letters }, back)); cc_page(s); show(s);
}
static void cc_shuts(void *x) {                             /* beside the screen: locked, then opened once from what will stand on the card, before anything rests on it */
    static EXT_RAM_BSS_ATTR char w[300], p[260]; const pin_work k = pin_work_fit(&PIN_HOST, CC_MS, PIN_HOST.spare); pin_result r = k.log2n ? card_shut(&PIN_HOST, cc.kind, cc.secret, k, cc.words, cc.pass, cc.text, sizeof cc.text) : PIN_NO_ROOM;
    if (r == PIN_OPEN) { r = card_open(&PIN_HOST, cc.secret, cc.text, w, sizeof w, p, sizeof p); if (r == PIN_WRONG || (r == PIN_OPEN && (strcmp(w, cc.words) || strcmp(p, cc.pass)))) r = PIN_BROKEN; } memzero(w, sizeof w); memzero(p, sizeof p); cc.r = r;
}
static void cc_opens(void *x) { cc.r = card_open(&PIN_HOST, cc.secret, cc.text, cc.words, sizeof cc.words, cc.pass, sizeof cc.pass); }
static void cc_came(void) {
    const pin_result r = cc.r; memzero(cc.secret, sizeof cc.secret); if (!cc.mine || !cc.s || lv_screen_active() != cc.s) { if (!cc.s) cc_wipe(); return; }
    if (r == PIN_NO_ROOM) { cc_note(MOOD_CARE, MENU_PIN_NO_ROOM, MENU_PIN_NO_ROOM_SAYS, cc_list_again); return; }
    if (!cc.shuts) { if (r == PIN_OPEN) cc_load(); else if (r == PIN_WRONG) cc_ask(cc.kind == CARD_PIN ? MENU_CARD_IN_PIN_WRONG : MENU_CARD_IN_PASSWORD_WRONG); else cc_note(MOOD_CARE, MENU_CARD_IN_BROKEN, MENU_CARD_IN_BROKEN_SAYS, cc_list_again); return; }
    const bool ok = r == PIN_OPEN && cc_writes(cc.text); cc_note(ok ? MOOD_GOOD : MOOD_CARE, ok ? MENU_LOCK_DONE : MENU_LOCK_NOT_DONE, !ok ? MENU_LOCK_NOT_DONE_SAYS : cc.kind == CARD_PIN ? MENU_LOCK_DONE_PIN : MENU_LOCK_DONE_PASSWORD, ok ? cc_made : cc_list_again);
}
static void cc_watch(void) {                                /* from ui_poll */
    if (cc.waits && cc.s && lv_screen_active() == cc.s && !fm.on && !pull.on && !pn.busy && !pin_work_busy()) {
        cc.waits = false; cc.r = PIN_NO_ROOM; cc.mine = true; ap_wait(); ears_shut(); ui_spare(); cc.last = lv_tick_get(); cc.busy = pin_work_start(cc.shuts ? cc_shuts : cc_opens, NULL, cc.shuts ? 2 : 1, cc.shuts); if (!cc.busy) cc_came(); return;
    }
    if (!cc.busy) return; if (!cc.s) cc.mine = false;
    if (cc.ring) ring_works(cc.ring, &cc.part, LV_MIN(.1f, lv_tick_elaps(cc.last) / 1000.0f)); cc.last = lv_tick_get();
    if (pin_work_busy() || fm.on || pull.on) return; cc.busy = false; cc_came();
}

/* ---- the copy that the setup's answer wants (shared/words.js keep on_card), made from the words that wait, and the card at a start ---- */
static void cc_goes_on(void) { void (*const then)(void) = cc_then; cc_then = NULL; card_kept = true; cc_wipe(); then(); }
static void cc_later(lv_event_t *e) { cc_goes_on(); }
static void cc_keep_leave(lv_event_t *e) { cc_then = NULL; cc_wipe(); confirm_again(NULL); }
static void cc_kept(void) { if (sd_check()) card_page(false, MOOD_GOOD, MENU_COPY_CARD_OUT, "", MENU_COPY_CARD_WAIT_OUT, cc_goes_on, cc_keep_leave, cc_later); else cc_goes_on(); }
static void cc_keep_in(void) {
    if (!pending_text) { cc_keep_leave(NULL); return; } if (!sd_check()) { card_page(true, MOOD_REST, MENU_COPY_CARD_PUT, W_KEEP_CARD_COPY, MENU_COPY_CARD_WAIT_IN, cc_keep_in, cc_keep_leave, cc_later); return; }
    cc.adds = false; cc.n = card_copies(cc.c, CARD_COPIES + 1); if (cc.n >= CARD_COPIES) { static char full[80]; snprintf(full, sizeof full, MENU_COPY_CARD_OTHER_SAYS, CARD_COPIES); card_page(false, MOOD_CALM, MENU_COPY_CARD_OTHER, full, MENU_COPY_CARD_WAIT_OTHER, cc_keep_in, cc_keep_leave, cc_later); return; }
    const char *const nl = strchr(pending_text, '\n'); snprintf(cc.words, sizeof cc.words, "%.*s", nl ? (int)(nl - pending_text) : (int)strlen(pending_text), pending_text); snprintf(cc.pass, sizeof cc.pass, "%s", nl ? nl + 1 : ""); if (setting_int("card_open", -1) > 0) cc_dont(NULL); else cc_lock(NULL);   /* the setup said so already */
}
static void card_keep(void (*then)(void)) { cc_then = then; cc_keep_in(); }
static bool card_asks(void) { return !have_seed && forget_on() && setting_int("keep_card", 0) && board_has(HAS_CARD); }
static void card_start(void) { if (sd_check()) { load_from_card(NULL); return; } card_page(true, MOOD_REST, MENU_COPY_CARD_PUT, W_KEEP_CARD_START, MENU_COPY_CARD_WAIT_IN, card_start, done_cb, NULL); }
static bool card_wants(void) { return setting_int("keep_card", 0) != 0; }
static void card_flip(lv_event_t *e) { const bool on = !card_wants(); setting_save_int("keep_card", on); setting_save_int("card_open", -1); if (on && have_seed) screen_export(NULL); }   /* Settings > Security: with a wallet open its copy is made at once */
