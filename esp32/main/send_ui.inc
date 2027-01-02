/* send_ui.inc - a Bitcoin payment made on the device itself, for one that is online: part of ui.c. Who gets it comes by sound from a phone, and only that way: nobody types an address. Then how much, on the number dials; the coins on the address in front and what a fee costs are looked up;
   the fee; the check, of what was read back out of the finished payment and not of what was heard; the hold. Then the Wi-Fi is off while it is signed, and on again to send it. With only a watch key here another device signs: the payment goes to it as a code, and comes back by sound.
   core/send.c builds it, main/sender.c talks to the servers, core/payment.c reads and signs it, as every other */
static struct {
    char to[MAX_ADDR], amount[24], txid[65]; uint64_t units; uint32_t index; int speed; send_plan plan[3]; send_result can[3]; char *text, *hex; bool kept;   /* plan, can: for each speed; text: the payment, hex: signed; kept: the amount came with the address */
    lv_obj_t *s, *what, *mark; lv_timer_t *t; uint32_t mark_t, since; int shown;
} sn;
static bool watching;                                       /* only a watch key is here */
static bool send_can(int coin) { return coin == AC_BTC && money_on() && board_has(HAS_MIC); }
static void sn_drop(void) { free(sn.text); free(sn.hex); sn.text = sn.hex = NULL; sn.txid[0] = 0; }
static void sn_leave(void) { sender_stop(); sn_drop(); sn.to[0] = sn.amount[0] = 0; }
static void sn_out(lv_event_t *e) { sn_leave(); address_show(); }
static void sn_hear(lv_event_t *e), sn_much(lv_event_t *e), sn_look(lv_event_t *e), sn_speeds(lv_event_t *e), sn_check(lv_event_t *e), sn_sends(void);
static lv_obj_t *sn_page(void) { scr_bg = scr_ink = 0; lv_obj_t *const s = new_screen(); keep_awake = true; return s; }   /* in the base colors, not in the coin's */
static void sn_phone(lv_event_t *e) { from_address = true; flow_ready(NULL); }
static void send_start(void) {                              /* who makes the payment: this device, or another one that plays it */
    sn_leave(); sn.index = (uint32_t)addr_index; if (watching) { sn_hear(NULL); return; } lv_obj_t *s = sn_page(), *c = body_with(s, BODY_MAIN, MOOD_CALM); page_is(s, address_again); headline(c, W_SEND_WHO_SENDS, &lv_font_montserrat_28, 250);
    round_choice(button(s, W_SEND_FROM_PHONE, sn_phone, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_SEND_FROM_HERE, sn_hear, LV_EVENT_CLICKED, false), true, false); add_back(s, sn_out); show(s);
}

/* ---------- who gets it ---------- */
static void sn_hear(lv_event_t *e) { listen_mode = LISTEN_TO; listen_page(W_SEND_PLAY_ADDRESS, -1); }
static void send_unheard(void) { if (listen_mode == LISTEN_SIGNED) sn_check(NULL); else if (sn.to[0]) sn_much(NULL); else if (watching) sn_out(NULL); else send_start(); }
static void sn_signed(char *t);
static void send_heard(char *t) {
    if (listen_mode == LISTEN_SIGNED) { sn_signed(t); return; }
    char to[MAX_ADDR], much[24]; const int ok = send_address(t, to, sizeof to, much, sizeof much); drop_text(&t); if (ok <= 0) { screen_note(MOOD_HUH, W_SEND_NOT_AN_ADDRESS, W_SEND_SOUND_NO_ADDRESS, sn_hear); return; }
    strcpy(sn.to, to); if (much[0]) strcpy(sn.amount, much); sn_much(NULL);
}

/* ---------- how much ---------- */
static const char *sn_short(void) { static char b[24]; snprintf(b, sizeof b, "%.7s...%s", sn.to, sn.to + LV_MAX(0, (int)strlen(sn.to) - 7)); return b; }   /* only where the whole one has just been seen, or comes next */
static lv_obj_t *sn_done; static void sn_done_gone(lv_event_t *e) { if (lv_event_get_target(e) == sn_done) sn_done = NULL; }
static void sn_ready(void) { if (sn_done) { const bool on = send_units(sn.amount, 8, &sn.units) && sn.units; lv_obj_set_style_opa(sn_done, on ? LV_OPA_COVER : (lv_opa_t)(255 * STY_ADR_OFF), 0); } }
static void sn_set(const char *t) { snprintf(sn.amount, sizeof sn.amount, "%s", t); sn_ready(); }
static void sn_zero(lv_event_t *e) { dials_zero(); }
static void sn_go(lv_event_t *e) { if (send_units(sn.amount, 8, &sn.units) && sn.units) { click_play(); sn_look(NULL); } }
static void sn_round(lv_obj_t *s, const char *t, lv_event_cb_t cb, int r, int beside, bool quiet, int after) { lv_obj_t *const b = round_of(s, t, cb, LV_EVENT_CLICKED, r); if (quiet) { lv_obj_set_style_bg_color(b, QUIET, 0); lv_obj_set_style_text_color(lv_obj_get_child(b, 0), LIGHT, 0); } round_falls(b, (float)beside, after); if (!quiet) { sn_done = b; lv_obj_add_event_cb(b, sn_done_gone, LV_EVENT_DELETE, NULL); } }
static void sn_much(lv_event_t *e) {
    sender_stop(); lv_obj_t *const s = sn_page(); lv_obj_t *const h = headline(s, W_WALLET_HOW_MUCH, &lv_font_montserrat_24, 240); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, PAGE_NAME_TOP - 6);
    char a[64]; snprintf(a, sizeof a, "%s %s", W_COMMON_TO, sn_short()); lv_obj_t *const l = text(s, a, &lv_font_montserrat_18, 260); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, PAGE_NAME_TOP + 24);
    dials_make(s, 8, 8, COINS[COIN_BTC].unit, sn.amount, sn_set); add_back(s, sn_hear); sn_round(s, W_WALLET_ZERO, sn_zero, STY_DIAL_ZERO_R, -56, true, 0); sn_round(s, W_SPEECH_DONE, sn_go, STY_DIAL_DONE_R, 40, false, 140); sn_ready(); show(s);
}

/* ---------- a page that works: what it does, and a check mark once that came out well ---------- */
static void sn_gone(lv_event_t *e) { if (lv_event_get_target(e) != sn.s) return; if (sn.t) lv_timer_delete(sn.t); sn.t = NULL; sn.s = sn.what = sn.mark = NULL; }
static void sn_mark(lv_event_t *e) { lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); const float go = !sn.mark_t ? 0 : LV_MIN(1.0f, lv_tick_elaps(sn.mark_t) / (float)STY_CHECK_MS); mark_draw(lv_event_get_layer(e), (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_UPDATE_MARK * STY_GLASS, go <= 0 || go >= 1 ? go : 1 + go, LIGHT, 255); }
static void sn_says(const char *t, bool good) {
    if (!sn.s) return; if (!says_now(sn.what, t)) lv_label_set_text(sn.what, t); if (good && !sn.mark_t) { sn.mark_t = LV_MAX(lv_tick_get(), 1u); click_play(); } else if (!good) sn.mark_t = 0; lv_obj_invalidate(sn.mark);
}
static void sn_works(const char *title, void (*tick)(lv_timer_t *), lv_event_cb_t back) {
    lv_obj_t *const s = sn_page(); sn.mark_t = 0; sn.since = lv_tick_get(); sn.shown = 0; if (title) { lv_obj_t *const h = text(s, title, &lv_font_montserrat_28, 300); lv_obj_align(h, LV_ALIGN_CENTER, 0, (int)lrintf(STY_UPDATE_TITLE_Y * STY_GLASS)); }
    lv_obj_t *const m = lv_obj_create(s); lv_obj_remove_style_all(m); lv_obj_remove_flag(m, LV_OBJ_FLAG_CLICKABLE); const int w = (int)lrintf(STY_UPDATE_MARK * 1.6f * STY_GLASS); lv_obj_set_size(m, w, w); lv_obj_align(m, LV_ALIGN_CENTER, 0, 34); lv_obj_add_event_cb(m, sn_mark, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_t *const l = text(s, "", &lv_font_montserrat_20, 290); lv_obj_align(l, LV_ALIGN_CENTER, 0, -22); sn.s = s; sn.what = l; sn.mark = m; lv_obj_add_event_cb(s, sn_gone, LV_EVENT_DELETE, NULL); sn.t = lv_timer_create(tick, 30, NULL); if (back) add_back(s, back); else no_back(s, "send_works"); show(s);
}

/* ---------- the coins and the fee ---------- */
static const char *sn_why(send_result r) { return r == SEND_TOO_SMALL ? W_SEND_TOO_SMALL : r == SEND_TOO_MANY ? W_SEND_TOO_MANY : r == SEND_NO_ROOM ? W_COMMON_NOT_ENOUGH_MEMORY : W_SEND_NOT_ENOUGH; }
static void sn_stop(const char *why) { sender_stop(); screen_note(MOOD_CARE, W_SEND_NOT_SENT, why, sn_much); }
static void sn_looked(lv_timer_t *t) {
    if (film_runs() || lv_screen_active() != sn.s) return; const sender_t *const q = sender(); sn_says(q->state == SENDER_JOINS ? W_SEND_WI_FI_ON : W_SEND_LOOKS, false);
    if (q->state == SENDER_FAILED) { sn_stop(q->why); return; } if (q->state != SENDER_LOOKED || lv_tick_elaps(sn.since) < 700) return; if (!q->n) { sn_stop(W_SEND_NOTHING_THERE); return; }
    int any = -1; for (int i = 0; i < 3; i++) { sn.can[i] = send_plan_of(&COINS[COIN_BTC], q->coins, q->n, sn.units, q->rate[i], &sn.plan[i]); if (sn.can[i] == SEND_OK) any = i; } if (any < 0) { sn_stop(sn_why(sn.can[0])); return; } sn_speeds(NULL);
}
static void sn_look(lv_event_t *e) { char from[MAX_ADDR]; if (!address_at(&master, COIN_BTC, sn.index, from, sizeof from) || !sender_look(from, sn.units)) { sn_stop(W_COMMON_NOT_ENOUGH_MEMORY); return; } sn_works(NULL, sn_looked, sn_much); }
static void sn_picked(lv_event_t *e) {
    const int k = (int)(intptr_t)lv_event_get_user_data(e); if (sn.can[k] != SEND_OK) return; click_play(); sn.speed = k; sn_drop(); const size_t cap = 700 + 260 * (size_t)sn.plan[k].inputs; if (!(sn.text = heap_caps_malloc(cap, OUTSIDE_MEM)) || send_build(&master, &COINS[COIN_BTC], sn.index, sender()->coins, sn.to, &sn.plan[k], sn.text, cap) != SEND_OK || !payment_name(sn.text, sn.txid)) { sn_stop(W_COMMON_NOT_ENOUGH_MEMORY); return; } sn_check(NULL);
}
static void sn_speeds(lv_event_t *e) {                      /* each with its fee, so that nobody has to guess what fast costs */
    lv_obj_t *const s = sn_page(), *const c = body_with(s, BODY_MAIN, MOOD_CALM); headline(c, W_SEND_HOW_FAST, &lv_font_montserrat_28, 250); text(c, W_SEND_FEE_SATOSHIS, &lv_font_montserrat_18, 250); add_back(s, sn_much);
    static const struct { int k, r, x; } at[3] = { { 0, 41, -112 }, { 2, 48, -21 }, { 1, 62, 90 } }; const char *const name[3] = { W_WALLET_SLOW, W_WALLET_NORMAL, W_WALLET_FAST };
    for (int i = 0; i < 3; i++) {
        const int k = at[i].k; lv_obj_t *const b = act_base(s, at[i].r, NULL, LV_EVENT_CLICKED, false); lv_obj_add_event_cb(b, sn_picked, LV_EVENT_CLICKED, (void *)(intptr_t)k); const lv_color_t bg = i == 2 ? LIGHT : lv_color_mix(LIGHT, NAVY, i ? 110 : 60), ink = i == 2 ? NAVY : LIGHT; lv_obj_set_style_bg_color(b, bg, 0);
        char n[24]; if (sn.can[k] == SEND_OK) snprintf(n, sizeof n, "%llu", (unsigned long long)sn.plan[k].fee); else { strcpy(n, "-"); lv_obj_set_style_opa(b, (lv_opa_t)(255 * STY_ADR_OFF), 0); } const lv_font_t *const f[2] = { i == 2 ? &lv_font_montserrat_22 : &lv_font_montserrat_18, i == 2 ? &lv_font_montserrat_20 : &lv_font_montserrat_16 };
        for (int j = 0; j < 2; j++) { lv_obj_t *const l = lv_label_create(b); lv_label_set_text(l, j ? n : name[k]); lv_obj_set_style_text_font(l, f[j], 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, j ? 12 : -11); } round_falls(b, (float)at[i].x, 90 * i);
    }
    show(s);
}

/* ---------- the check ---------- */
static void sn_dont(lv_event_t *e) { sn_speeds(NULL); }
static void sn_scanned(lv_event_t *e) { listen_mode = LISTEN_SIGNED; listen_page(W_SEND_PLAY_SIGNED, -1); }
static void sn_code(lv_event_t *e) { qr_back = sn_check; qr_next = sn_scanned; screen_qr(W_SEND_SCAN_TO_SIGN, sn.text, W_SEND_THEN_PLAY_SIGNED); }
static void sn_check(lv_event_t *e) {                       /* read back out of the payment itself */
    static EXT_RAM_BSS_ATTR pay_summary p; char err[160]; if (!sn.text || !payment_read(sn.text, &master, &edm, &p, err, sizeof err)) { sn_stop(sn.text ? err : W_COMMON_NOT_ENOUGH_MEMORY); return; }
    if (p.n_sends != 1 || strcmp(p.sends[0].address, sn.to) || p.sends[0].amount != sn.units) { sn_stop(W_SEND_ANOTHER_SIGNED); return; } check_sends = true;
    check_page(&p, watching && sn.hex ? W_SEND_SIGNED_SAME : W_WALLET_CHECK_BEFORE_SEND, watching && !sn.hex ? W_COMMON_NEXT : W_SEND_HOLD_TO_SEND, W_SEND_DONT_SEND, sn_dont, watching && !sn.hex ? sn_code : NULL);
}
static void sn_signed(char *t) {                            /* by the other device: the same payment, by its number, or it isn't sent */
    char id[65] = ""; const size_t cap = strlen(t) * 5 / 4 + 16; char *const h = heap_caps_malloc(cap, OUTSIDE_MEM); const bool ok = h && payment_name(t, id) && !strcmp(id, sn.txid) && payment_hex(t, h, cap); drop_text(&t); if (!ok) { free(h); screen_note(MOOD_CARE, W_SEND_NOT_SENT, W_SEND_ANOTHER_SIGNED, sn_scanned); return; }
    free(sn.hex); sn.hex = h; sn_check(NULL);
}

/* ---------- signed and sent ---------- */
static void sn_sent_done(lv_event_t *e) { sn_leave(); amounts_forget(); address_show(); }
static void sn_sent(void) { char a[32], b[160]; format_units(sn.units, 8, a, sizeof a - 5); strcat(a, " "); strcat(a, COINS[COIN_BTC].unit); snprintf(b, sizeof b, W_SEND_SENT_TO, a, sn_short()); screen_note(MOOD_GOOD, W_SEND_SENT, b, sn_sent_done); }
static void sn_again(lv_event_t *e) { sn_sends(); }
static void sn_unsure(void) { lv_obj_t *s = sn_page(), *c = body_with(s, LOW_AREA_TOP - 6, MOOD_HUH); headline(c, W_SEND_NOT_SURE, &lv_font_montserrat_28, 240); text(c, W_SEND_NOT_SURE_SAYS, &lv_font_montserrat_18, 250); low_next(s, W_SEND_SEND_AGAIN, sn_again, sn_sent_done); show(s); }
static void sn_sending(lv_timer_t *t) {                     /* each step stays long enough to be read */
    if (film_runs() || lv_screen_active() != sn.s) return; const sender_t *const q = sender(); static const uint16_t least = 900; const int at = q->state == SENDER_JOINS ? 1 : q->state == SENDER_SENDS ? 2 : q->state == SENDER_ASKS ? 3 : 4; if (sn.mark_t && lv_tick_elaps(sn.mark_t) < STY_CHECK_MS + 200) lv_obj_invalidate(sn.mark);
    if (at > sn.shown && (!sn.shown || lv_tick_elaps(sn.since) >= least)) { sn.shown++; sn.since = lv_tick_get(); static const char *say[5]; say[1] = W_SEND_WI_FI_ON; say[2] = W_SEND_SENDING; say[3] = W_SEND_ASKS_SECOND; say[4] = W_SEND_SENT; if (sn.shown < 4 || q->state == SENDER_SENT) sn_says(say[sn.shown], sn.shown == 4); }
    if (sn.shown < 4 || lv_tick_elaps(sn.since) < least) return; if (q->state == SENDER_SENT) sn_sent(); else if (q->state == SENDER_UNSURE) sn_unsure(); else sn_stop(q->why[0] ? q->why : W_PAY_NO_GOOD_ANSWER);
}
static void sn_sends(void) { if (!sn.hex || !sender_send(sn.hex, sn.txid)) { sn_stop(W_COMMON_NOT_ENOUGH_MEMORY); return; } sn_works(NULL, sn_sending, NULL); }
static void sn_sign(void) {                                 /* the PIN was right, and the Wi-Fi is off */
    enum { CAP = 8192 }; char *const out = heap_caps_malloc(CAP, OUTSIDE_MEM), txid[67], err[160] = ""; const bool ok = out && payment_sign(sn.text, &master, out, CAP, txid, err, sizeof err); keys_away(); char id[65] = ""; const size_t cap = ok ? strlen(out) * 5 / 4 + 16 : 0;
    if (ok && payment_name(out, id) && !strcmp(id, sn.txid) && (sn.hex = heap_caps_malloc(cap, OUTSIDE_MEM)) && !payment_hex(out, sn.hex, cap)) { free(sn.hex); sn.hex = NULL; } free(out); if (!sn.hex) { sn_stop(err[0] ? err : W_SIGN_NOT_SIGNED); return; } sn_sends();
}
static void sn_back_to(lv_event_t *e) { sn_check(NULL); }
static void send_held(void) {
    if (sn.hex) { sn_sends(); return; }
    sender_stop(); for (int i = 0; i < 500 && sender_busy(); i++) vTaskDelay(pdMS_TO_TICKS(10)); if (sender_busy()) { sn_stop(W_PAY_NO_GOOD_ANSWER); return; } pin_act(act_open, sn_sign, sn_back_to);   /* never with the Wi-Fi on */
}
