#include "walk12n.inc"
static void grab(const char *n) { char p[60]; snprintf(p, 60, "anim-pe-%s", n); shot(p); }
static void drag(int x0, int y0, int x1, int y1, int ms) { ft_x = x0; ft_y = y0; ft_down = 1; run(20); for (int t = 0; t < ms; t += 10) { ft_x = x0 + (x1 - x0) * t / ms; ft_y = y0 + (y1 - y0) * t / ms; run(10); } ft_x = x1; ft_y = y1; run(10); ft_down = 0; run(20); }
int main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); run(6000); set_guide = false; home(); run(500);
#define SAY(...) printf(__VA_ARGS__)
#define ST(w) SAY("%-18s x %.3f y %.3f big %.2f top %.3f opa %.2f\n", w, aw.ax[0].o ? aw.ax[0].r.at : -9, aw.ax[1].o ? aw.ax[1].r.at : -9, aw.big, arc_top, aw.opa)
#define TAP(x, y) drag(x, y, x, y, 60)
    story_start(24); run(2500); grab("a"); ST("story 24"); ft_x = 180; ft_y = 335; ft_down = 1; run(20); for (int i = 0; i < 12; i++) { ft_y -= 3; run(14); } run(200); grab("b"); ft_down = 0; run(900); ST("moved"); TAP(180,348); run(900); ST("tapped"); grab("c");
    screen_addresses(NULL); run(1500); menu_arg = 0; ft_x = 180; { char p[9]; address_show(); for (int i = 0; i < 12; i++) { run(40); snprintf(p, 9, "f%02d", i); if (i % 2 == 0) grab(p); } } run(2500);
    TAP(180, 324); { char p[9]; for (int i = 0; i < 12; i++) { run(40); snprintf(p, 9, "g%02d", i); if (i % 2 == 0) grab(p); } } run(1500); grab("h");
    set_guide = true; address_show(); { char p[9]; for (int i = 0; i < 6; i++) { run(3000); snprintf(p, 9, "t%d", i); grab(p); } }
    return 0;
}
