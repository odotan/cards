#include "walk12n.inc"
static void grab(const char *n) { { char p[60]; snprintf(p, 60, "anim-%s", n); shot(p); } }
int main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); run(6000);
    home(); grab("nw-home");
    { tap(180, 335); for (int i = 0; i < 16; i++) { char n[40]; snprintf(n, 40, "nw-set%02d", i); run(80); grab(n); } run(2500); grab("nw-settings"); }
    { arc_tap(); for (int i = 0; i < 16; i++) { char n[40]; snprintf(n, 40, "nw-back%02d", i); run(80); grab(n); } run(1500); }
    load_seed(TW, ""); home(); grab("nw-kept");
    listen_pay(NULL); run(3600); listen_quiet(true); him_says(lv_screen_active(), "Part 1 of 4", MOOD_HEAR, .25f); run(1200); grab("nw-listen"); him_says(lv_screen_active(), "Play it again", MOOD_HUH, -1); run(1200); grab("nw-again");
    static pay_summary P0; memset(&P0, 0, sizeof P0); P0.coin = &COINS[0]; P0.n_sends = 1; P0.sends[0].amount = 1234567; strcpy(P0.sends[0].address, "bc1qw508d6qejxtdg4y5r3zarvary0c5xw7kv8f3t4"); P0.fee = 1400;
    const char *A[3] = { "bc1qw508d6qejxtdg4y5r3zarvary0c5xw7kv8f3t4", "3P14159f73E4gFr7JterCCQh9QjiTjiZrG", "bc1qrp33g0q5c5txsp9arysrx4k6zdkfs4nce4xj0gdcccefvpysxf3qccfmv3" };
    heard_locked = true; for (int k = 0; k < 3; k++) { home(); have_seed = true; strcpy(P0.sends[0].address, A[k]); pending_text = strdup("x"); screen_check(&P0); run(3600); char n[40]; snprintf(n, 40, "nw-check%d", k); grab(n); }
    ft_x = 180; ft_y = 335; ft_down = true; run(700); grab("nw-hold"); run(560); grab("nw-hold2"); ft_down = false; run(300); grab("nw-let-go");
    home(); wipe_what = 0; screen_wipe(NULL); run(3600); grab("nw-wipe"); 
    home(); confirm_seed(strdup(TW), "New seed"); run(3600); grab("nw-next");
    home(); story_start(12); story_written(NULL); run(900); grab("nw-making");
    home(); screen_setup(); run(3600); grab("nw-setup"); stop_setup_timer();
    home(); screen_sound_test(NULL); run(3600); grab("nw-test"); 
    load_seed(TW, ""); home(); screen_addresses(NULL); run(3600); grab("nw-coins");
    { int k = 2; ft_x = (int)mm[k].x; ft_y = (int)mm[k].y; ft_down = true; run(40); for (int i = 0; i < 20; i++) { ft_y -= 3; run(16); } run(300); grab("nw-lift"); while (ft_y > 60) { ft_y -= 4; run(16); } run(100); grab("nw-over"); ft_down = false; run(120); grab("nw-in"); run(200); grab("nw-in2"); run(2500); grab("nw-gone1"); }
    for (int q = 0; q < 5; q++) { mm_eat(3); run(900); } run(3000); grab("nw-gone6");
    tap(180, 20); for (int i = 0; i < 12; i++) { char n[40]; snprintf(n, 40, "nw-up%02d", i); run(110); grab(n); } run(2000); grab("nw-more");
    tap((int)mm[1].x, (int)mm[1].y); run(150); grab("nw-add0"); run(250); grab("nw-add1"); run(250); grab("nw-add2"); run(1500); grab("nw-add3");
    { int k = 1; ft_x = (int)mm[k].x; ft_y = (int)mm[k].y; ft_down = true; run(40); for (int i = 0; i < 10; i++) { ft_y -= 3; run(16); } run(300); grab("nw-lift2"); for (int i = 0; i < 40; i++) { ft_y += 3; run(16); } grab("nw-low2"); ft_down = false; run(2000); }
    while (mm_n > 1 && mm_items == pick_items) { tap((int)mm[0].x, (int)mm[0].y); run(500); } run(300); grab("nw-all"); run(900); grab("nw-allb"); run(800); grab("nw-allc"); run(2600); grab("nw-home2");
    printf("coins %x\n", (unsigned)addr_pick); addr_pick = 0; screen_addresses(NULL); run(3000); grab("nw-none"); addr_pick = 0xffff;
    return 0;
}
