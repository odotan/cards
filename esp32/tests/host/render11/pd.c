#include "walk12n.inc"
static void grab(const char *n) { char p[60]; snprintf(p, 60, "anim-pd-%s", n); shot(p); }
static void drag(int x0, int y0, int x1, int y1, int ms) { ft_x = x0; ft_y = y0; ft_down = 1; run(20); for (int t = 0; t < ms; t += 10) { ft_x = x0 + (x1 - x0) * t / ms; ft_y = y0 + (y1 - y0) * t / ms; run(10); } ft_x = x1; ft_y = y1; run(10); ft_down = 0; run(20); }
int main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); run(6000); set_guide = false; home(); run(500);

#define SAY(...) printf(__VA_ARGS__)
#define ST(w) SAY("%-18s x %.3f y %.3f big %.2f top %.3f opa %.2f dim %.2f %.2f %.2f %.2f\n", w, aw.ax[0].o ? aw.ax[0].r.at : -9, aw.ax[1].o ? aw.ax[1].r.at : -9, aw.big, arc_top, aw.opa, aw.dim[0], aw.dim[1], aw.dim[2], aw.dim[3])
#define TAP(x, y) drag(x, y, x, y, 60)
    screen_addresses(NULL); run(1500); menu_arg = 0; address_show(); run(3000); grab("a"); ST("address"); 
    TAP(262, 325); run(900); ST("right"); SAY("index %d\n", addr_index); TAP(262, 325); run(900); TAP(98, 325); run(900); ST("left"); SAY("index %d\n", addr_index);
    TAP(180, 348); run(1200); ST("down (coin)"); grab("b"); TAP(180, 299); run(1200); ST("up (coin)");
    ft_x = 230; ft_y = 325; ft_down = 1; run(30); for (int i = 0; i < 30; i++) { ft_x -= 3; run(12); if (i == 10) { grab("c1"); ST("held"); } } grab("c2"); ST("held on"); ft_x -= 0; run(300); ft_down = 0; run(60); ST("let go"); run(900); ST("later"); SAY("index %d\n", addr_index); grab("d");
    drag(230, 320, 110, 320, 80); run(2500); ST("flick"); SAY("index %d\n", addr_index);
    drag(180, 345, 180, 300, 90); run(2500); ST("flick up = coins"); grab("e");
    lv_obj_t *was = lv_screen_active(); TAP(180, 324); run(120); grab("f"); run(1500); SAY("name: %s\n", lv_screen_active() != was ? "back" : "STAYED"); grab("g");
    make_words(24); run(1500); grab("h"); ST("words"); TAP(180, 348); run(900); ST("words down"); TAP(180, 299); run(900); ST("words up"); drag(180, 330, 180, 270, 100); run(1500); ST("words flick"); grab("i");
    was = lv_screen_active(); TAP(180, 324); run(1500); SAY("name: %s\n", lv_screen_active() != was ? "back" : "STAYED");
    make_words(12); run(1500); was = lv_screen_active(); drag(180, 200, 180, 100, 300); run(900); ST("list by finger"); SAY("%s\n", lv_screen_active() != was ? "LEFT" : "here");

    story_start(12); run(2500); grab("k"); ST("story");
    tw_count = 12; tw_n = 0; tw_pre[0] = 0; screen_type(); run(2500); ST("type"); TAP(180, 348); run(900); ST("type down"); ft_x = 180; ft_y = 335; ft_down = 1; run(20); for (int i = 0; i < 12; i++) { ft_y -= 3; run(14); } run(200); grab("l"); ft_down = 0; run(900);
    tw_open_list(NULL); run(2500); ST("list"); grab("m"); TAP(262, 325); run(80); grab("n"); run(900); ST("next letter"); SAY("letter %s\n", tw_lpre); TAP(98, 325); run(900); SAY("letter %s\n", tw_lpre); drag(230, 322, 140, 322, 90); run(1500); SAY("flick %s\n", tw_lpre); TAP(180, 348); run(900); ST("word down"); grab("o");
    screen_free_text(NULL); run(2500); ft_x = 180; ft_y = 335; ft_down = 1; run(20); for (int i = 0; i < 12; i++) { ft_y -= 3; run(14); } run(200); grab("p"); ft_down = 0; run(900); ST("free text");
    return 0;
}
