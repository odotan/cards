#include "walk12n.inc"
/* his show, the screensaver: two minutes each from Home, Settings and a page of wheels, light and dark, with touches in between, on both switches too; then in the dark, and awake again */
static void init_all(void) { lv_init(); lv_tick_set_cb(NULL); static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush); lv_display_set_buffers(d, buf, NULL, sizeof(uint16_t) * 360 * 40, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read); }
static int step_ms = 10;
static void go(int ms) { for (int t = 0; t < ms; t += step_ms) { lv_tick_inc(step_ms); fake_us += 1000 * step_ms; ui_poll(); lv_timer_handler(); } }
static void tapp(int x, int y) { ft_x = x; ft_y = y; ft_down = true; go(80); ft_down = false; go(80); }
static int no; static char list[400][16];
static void pic(const char *w) { char n[64]; snprintf(n, sizeof n, "anim-%s-%02d", w, no); snprintf(list[no], 16, "%s", w); no++; shot(n); }
static uint32_t rnd_ = 12345; static int rn(int n) { rnd_ = rnd_ * 1103515245u + 12345; return (int)((rnd_ >> 16) % (uint32_t)n); }
static void see(const char *w) { char n[40]; snprintf(n, 40, "%s", w); pic(n); }
int main(int argc, char **argv) {
    init_all(); ui_start(); set_guide = 0; go(4000); while (sw.on) go(100);
    for (int light = 0; light < 2; light++) for (int where = 0; where < 3; where++) {
        if (set_light != light) { mm_cur_bg = mm_cur_ink = 0; scr_bg = scr_ink = 0; light_turn(); } memset(mm_seen, 0, sizeof mm_seen); scr_bg = scr_ink = mm_cur_bg = mm_cur_ink = 0; if (where == 0) screen_home(); else if (where == 1) screen_settings(NULL); else screen_set_saver(NULL); go(3000); const int t0 = painted; const uint32_t a = lv_tick_get(); int starts = 0, darks = 0; bool on = false, dk = false; char w[20];
        /* two minutes: he plays; touches in between, on the switches too */
        for (int s = 0; s < 120; s++) {
            go(1000); if (sw.on && !on) starts++; on = sw.on; if (sleep_stage == 2 && !dk) darks++; dk = sleep_stage == 2; snprintf(w, 20, "%c%d", light ? 'l' : 'd', where); if (s % 12 == 8) see(w);
            if (s == 40) { tapp(120 + rn(120), 40 + rn(120)); go(900); see(w); tapp(207, 326); go(500); see(w); tapp(153, 326); go(500); see(w); }
            if (s == 70) { tapp(180, 90); go(500); tapp(180, 90); go(300); see(w); go(900); see(w); }
            if (s == 90 && where == 0) { tapp((int)him_x, eye_at); go(2500); see(w); }
        }
        printf("%s light %d: starts %d dark %d pictures %d in %u s, stage %d screen %s\n", where ? where == 1 ? "settings" : "saver" : "home", set_light, starts, darks, painted - t0, (lv_tick_get() - a) / 1000, sleep_stage, sw.on ? "show" : "own"); if (sw.on) { show_over(); go(1200); } go(300); see(w);
    }
    /* dark, then a touch: on Home he wakes up, elsewhere only the light comes back */
    for (int k = 0; k < 3; k++) { if (k < 2) screen_home(); else screen_settings(NULL); go(3000); show_start(show_stage("end"), false); sw.light.kept = false; sw.light.shows = 1; go(23000); printf("dark: on %d level %d light %d slept %d\n", sw.on, sleep_stage, fake_level, sw.slept); go(k ? 5000 : 70000); see("dark"); tapp(180, 180); go(300); printf("touched: on %d waking %d level %d light %d\n", sw.on, sw.waking, sleep_stage, fake_level); for (int i = 0; i < 7; i++) { go(500); see(k == 0 ? "long" : k == 1 ? "short" : "set"); } int n = 0; while (sw.on && n++ < 200) go(100); printf("over after %d ms, on %d\n", n * 100, sw.on); go(300); see("after"); }
    return 0;
}
