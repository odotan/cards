/* nets_ui.inc, part of ui.c: the network a dollar coin is shown on. A tap on its name, on the coin's page, opens a wheel with all of them, and beside it a second one with what is on each, which turns with it;
   the circle at the bottom goes back to the coin's page on the network in front, where up and down are that network's addresses. js/circle-wallet.js is the web app's; sizes: shared/styles.js carousel network */
#define NETS_MOST 16
static EXT_RAM_BSS_ATTR struct { lv_obj_t *s, *names, *sums; lv_timer_t *t; int n, coded; bool rolls, beside, net; uint32_t turn; char at[NETS_MOST][68]; } nt;
static void nets_name(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { int c = addr_coin; token_place(token_at(&c), token_net(addr_coin, i), b, n); }
static bool nets_sum_of(int i, char *b, size_t n) { bool fresh; b[0] = 0; return i < nt.coded && amounts_get(amount_on(addr_coin, i), nt.at[i], b, n, &fresh); }
static bool nets_failed(int i) { return nt.net && i < nt.coded && amounts_missing(amount_on(addr_coin, i), nt.at[i]) == 2; }
static void nets_sum(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { if (!nets_sum_of(i, b, n)) strlcpy(b, nets_failed(i) ? W_WALLET_AMOUNT_NOT_READ : " ", n); }
static void nets_rolls(void *x, float at) { if (nt.rolls || !nt.sums) return; nt.rolls = true; carousel_go(x ? nt.names : nt.sums, at); nt.rolls = false; }
static void nets_gone(lv_event_t *e) {
    if (lv_event_get_target(e) != nt.s) return; nt.s = nt.names = nt.sums = NULL; if (nt.t) { lv_timer_delete(nt.t); nt.t = NULL; }
#if UPD_LINE
    if (newer_online() && !newer_busy() && !ap_scr) newer_stop();
#endif
}
static void nets_apart(void) {                              /* until there is something to say beside them the names stand in the middle */
    char b[24]; bool any = false; for (int i = 0; i < nt.n; i++) any |= nets_sum_of(i, b, sizeof b) || nets_failed(i); if (any != nt.beside) { nt.beside = any; lv_obj_align(nt.names, LV_ALIGN_CENTER, any ? (int)lrintf(STY_CAR_NET_NAME_X) : 0, (int)lrintf(STY_CAR_NET_Y)); }
}
static void nets_tick(lv_timer_t *t) {                      /* an address a step, as working one out takes long; networks with the same keys have the same */
    if (fm.on) return; if (nt.coded < nt.n) {
        const int i = nt.coded, c = token_net(addr_coin, i), last = (int)app_addresses(c, pn.on) - 1, at = LV_MIN(addr_index, last); nt.at[i][0] = 0; if (network_at(c)) for (int j = 0; j < i; j++) if (network_at(token_net(addr_coin, j))) { strcpy(nt.at[i], nt.at[j]); break; }
        if (!nt.at[i][0]) { char b[130]; if (app_address(&master, &edm, c, (uint32_t)at, b, sizeof b) && strlen(b) < sizeof nt.at[i]) strcpy(nt.at[i], b); } nt.coded++; if (nt.net) amounts_want(amount_on(addr_coin, i), nt.at[i]); nt.turn = ~0u; return;
    }
    if (nt.turn != amounts_turn()) { nt.turn = amounts_turn(); nets_apart(); if (!carousel_turns(nt.names) && !carousel_turns(nt.sums)) carousel_set(nt.sums, carousel_at(nt.names)); }
#if UPD_LINE
    if (nt.net && amounts_due() && !newer_online()) newer_start(NEWER_SUMS);
#endif
}
static void nets_chosen(lv_event_t *e) {
    token_show(addr_coin, carousel_at(nt.names)); setting_save_int("dollar_nets", (int32_t)token_kept()); ap_index[addr_coin] = addr_index = LV_MIN(ap_index[addr_coin], ap_last(addr_coin)); address_show();
}
static void nets_back(lv_event_t *e) { address_show(); }
static void nets_open(void) {
    char title[64]; snprintf(title, sizeof title, W_WALLET_COIN_ON, APP_COINS[addr_coin].name); lv_obj_t *const s = new_screen(); menu_heading(s, title); nt.n = LV_MIN(token_nets(addr_coin), NETS_MOST); nt.coded = 0; nt.turn = ~0u; nt.beside = true; nt.net = money_on();
    carousel w = { .n = nt.n, .up = true, .runs = true, .high = (int)lrintf(STY_CAR_NET_HIGH), .step_deg = STY_CAR_NET_STEP, .beside = .5f, .px = STY_CAR_NET_PX, .wide = (int)lrintf(STY_CAR_NET_NAME_WIDE), .item = nets_name, .rolls = nets_rolls, .ink = LIGHT }; const int y = LCD_R + (int)lrintf(STY_CAR_NET_Y), at = token_shown(addr_coin);
    nt.sums = NULL; nt.names = carousel_make(s, LCD_R + (int)lrintf(STY_CAR_NET_NAME_X), y, &w, at); w.wide = (int)lrintf(STY_CAR_NET_SUM_WIDE); w.item = nets_sum; w.ctx = &nt; nt.sums = carousel_make(s, LCD_R + (int)lrintf(STY_CAR_NET_SUM_X), y, &w, at);
    nt.s = s; lv_obj_add_event_cb(s, nets_gone, LV_EVENT_DELETE, NULL); nt.t = lv_timer_create(nets_tick, 60, NULL); low_button(s, W_COMMON_CHOOSE, nets_chosen); add_back(s, nets_back); nets_apart(); show(s);
}
static bool nets_under(lv_point_t p) { return token_nets(addr_coin) && fabsf(p.y - (STY_ADR_LINE_Y - STY_ADR_NAME_GAP)) < STY_CAR_NET_TAP + 6 && LV_ABS(p.x - LCD_R) < .62f * LCD_R; }   /* a finger on the network's name */
