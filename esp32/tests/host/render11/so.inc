/* so.inc: the Screensaver's times (Ofir 2026-12-25 11:28): each counts from the last touch, in any order; Show QR holds them all back on a code */
static int bad;
static void times(const char *w, int nap, int dim, int off, int qr, int code) {
    set_dim_on = nap > 0; set_sleep_s = nap; set_dim_s = dim; set_off_on = off > 0; set_off_s = off; set_qr_on = qr > 0; set_qr_s = qr;
    lv_display_trigger_activity(NULL); run(20); sleep_check(); float t[3] = { 0, 0, 0 }; bool eyes = false;
    for (int i = 1; i <= 160; i++) { run(100); sleep_check(); float n = i * .1f; if (mm_saver && !t[0]) t[0] = n; if (fake_level == 1 && !t[1]) t[1] = n; if (fake_level == 2 && !t[2]) t[2] = n; if (eyes_asleep) eyes = true; }
    int H = code && qr > 0 ? qr : 0, e[3] = { nap && !code ? LV_MAX(nap, H) : 0, dim ? LV_MAX(dim, H) : 0, off ? LV_MAX(off, H) : 0 };
    if (e[2]) for (int k = 0; k < 2; k++) if (e[k] >= e[2]) e[k] = 0;      /* off first: nothing more until a touch */
    bool ok = true; for (int k = 0; k < 3; k++) if (e[k] ? fabsf(t[k] - e[k]) > .35f : t[k] != 0) ok = false;
    ft_x = 180; ft_y = 40; for (int k = 0; k < 2; k++) { ft_down = true; run(60); sleep_check(); ft_down = false; run(700); sleep_check(); }   /* two taps: light, then the interface */
    if (fake_level || mm_saver || sleep_stage) ok = false; if (!ok) bad++;
    printf("%-9s start %2d dim %2d off %2d show qr %2d: saver %4.1f dim %4.1f off %4.1f %s\n", w, nap, dim, off, qr, t[0], t[1], t[2], ok ? "ok" : "WRONG"); run(4000);
}
static void carry(int ver, int d_on, int s, int d, int o_on, int o, int q_on, int q, const int *want) {
    kv_n = 0; if (ver) kv_set("sleep_v", ver); if (d_on >= 0) { kv_set("dim_on", d_on); kv_set("sleep_s", s); kv_set("dim_s", d); kv_set("off_on", o_on); kv_set("off_s", o); } if (q_on >= 0) { kv_set("qr_on", q_on); kv_set("qr_s", q); }
    settings_read(); int g[4] = { set_dim_on ? set_sleep_s : 0, set_dim_s, set_off_on ? set_off_s : 0, set_qr_on ? set_qr_s : 0 }; settings_read();
    int g2[4] = { set_dim_on ? set_sleep_s : 0, set_dim_s, set_off_on ? set_off_s : 0, set_qr_on ? set_qr_s : 0 }; bool ok = !memcmp(g, want, sizeof g) && !memcmp(g2, g, sizeof g); if (!ok) bad++;
    printf("carried   %d %d %d %d %s\n", g[0], g[1], g[2], g[3], ok ? "ok" : "WRONG");
}
static void say(const char *w, int saver_on, int level) { bool ok = mm_saver == saver_on && fake_level == level && !mm_grow_o && !strcmp(mm_items[0].label, "Display"); if (!ok) bad++; printf("%-46s saver %d light %d %s\n", w, mm_saver, fake_level, ok ? "ok" : "WRONG"); }
static void wait_s(float s) { for (int i = 0; i < s * 10; i++) { run(100); sleep_check(); } }
static void tap1(void) { ft_x = mm[0].x; ft_y = mm[0].y; ft_down = true; for (int i = 0; i < 12; i++) { run(10); sleep_check(); } ft_down = false; for (int i = 0; i < 20; i++) { run(10); sleep_check(); } }   /* on a marble */
static void taps(void) {
    set_dim_on = 1; set_sleep_s = 5; set_dim_s = 10; set_off_on = 1; set_off_s = 20; set_qr_on = 1; set_qr_s = 30; lv_display_trigger_activity(NULL);
    wait_s(6); say("5 s: the screensaver", 1, 0); tap1(); say("undimmed, one tap ends it", 0, 0); wait_s(11.5); say("dimmed", 1, 1); tap1(); say("first tap: light, the screensaver goes on", 1, 0);
    wait_s(8); say("still on 8 s later", 1, 0); wait_s(3); say("dim again 10 s after that tap", 1, 1); wait_s(10); say("off 20 s after it", 1, 2); tap1(); say("off, first tap: light", 1, 0); tap1(); say("second tap ends it", 0, 0); wait_s(3); say("and it stays ended", 0, 0);
    set_dim_on = 0; lv_display_trigger_activity(NULL); wait_s(11); say("no screensaver, dimmed", 0, 1); tap1(); say("one tap: light", 0, 0); wait_s(21); say("off", 0, 2); tap1(); say("one tap: light", 0, 0);
    lv_display_trigger_activity(NULL); wait_s(4);
}
int main(void) {
    start(); screen_settings(NULL); run(4000);
    static const int P[6][3] = { { 3, 6, 9 }, { 3, 9, 6 }, { 6, 3, 9 }, { 9, 3, 6 }, { 6, 9, 3 }, { 9, 6, 3 } };
    for (int i = 0; i < 6; i++) times("marbles", P[i][0], P[i][1], P[i][2], 12, 0);
    times("marbles", 0, 4, 8, 12, 0); times("marbles", 4, 0, 8, 12, 0); times("marbles", 4, 8, 0, 12, 0); times("marbles", 0, 0, 0, 12, 0); times("marbles", 5, 5, 5, 0, 0); times("marbles", 4, 4, 0, 0, 0);
    taps();
    uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", "", seed); hd_from_seed(&master, seed, 64); have_seed = true; card_show(); run(3000);
    if (!keep_awake) { bad++; puts("the address isn't a code screen"); }
    times("code", 3, 6, 9, 8, 1); times("code", 9, 3, 6, 12, 1); times("code", 3, 6, 9, 0, 1); times("code", 0, 4, 0, 2, 1);
    carry(0, -1, 0, 0, 0, 0, -1, 0, (int[4]){ 5, 10, 20, 30 });                      /* a new puck */
    carry(4, 1, 30, 30, 1, 60, -1, 0, (int[4]){ 5, 10, 20, 30 });                    /* all at the old defaults */
    carry(4, 1, 7, 5, 1, 10, 1, 20, (int[4]){ 7, 10, 20, 30 });                      /* all changed: 12, 22, 27 to the nearest step */
    carry(4, 1, 30, 30, 1, 120, 1, 60, (int[4]){ 5, 10, 180, 30 });                  /* one changed */
    carry(4, 0, 30, 40, 1, 60, 1, 60, (int[4]){ 0, 40, 20, 30 }); carry(4, 1, 30, 0, 1, 70, 0, 60, (int[4]){ 5, 0, 100, 0 }); carry(4, 1, 600, 600, 0, 60, 1, 0, (int[4]){ 600, 600, 0, 0 }); carry(5, 1, 50, 20, 1, 10, 1, 40, (int[4]){ 50, 20, 10, 40 });
    printf("%d wrong\n", bad); return bad != 0;
}
