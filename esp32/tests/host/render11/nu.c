#include "walk12n.inc"
static void grab(const char *n) { char p[60]; snprintf(p, 60, "anim-nu-%s", n); shot(p); }
static void drag(int x0, int y0, int x1, int y1, int steps, const char *n) { ft_x = x0; ft_y = y0; ft_down = true; run(30); for (int i = 1; i <= steps; i++) { ft_x = x0 + (x1 - x0) * i / steps; ft_y = y0 + (y1 - y0) * i / steps; run(20); if (n && i % 4 == 0) { char b[40]; snprintf(b, 40, "%s%02d", n, i); grab(b); } } }
int main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); run(6000); load_seed(TW, ""); home(); addr_pick = 0xffff; screen_addresses(NULL); run(3600);
    tap((int)mm[0].x, (int)mm[0].y); run(3600); grab("btc");
    drag(200, 32, 140, 32, 16, "c"); ft_down = false; run(700); grab("eth");
    drag(200, 290, 150, 290, 16, "n"); ft_down = false; run(700); grab("eth2");
    drag(180, 220, 180, 120, 16, "v"); ft_down = false; run(700); grab("eth3"); printf("coin %d index %d\n", addr_coin, addr_index);
    drag(120, 32, 230, 32, 4, NULL); ft_down = false; run(1500); grab("back"); printf("coin %d index %d\n", addr_coin, addr_index);
    for (int c = 0; c < AC_COUNT; c++) { addr_coin = c; ap_index[c] = 0; address_show(); run(3000); char b[30]; snprintf(b, 30, "all%02d", c); grab(b); }
    arc_tap(); for (int i = 0; i < 6; i++) { char b[30]; run(200); snprintf(b, 30, "out%d", i); grab(b); }
    return 0; }
