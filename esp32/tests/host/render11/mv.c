#include "walk12n.inc"
static void grab(const char *n) { { char p[60]; snprintf(p, 60, "anim-%s", n); shot(p); } }
int main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); run(6000);
    load_seed(TW, ""); home(); run(1500); int k = 0; char n[40];
    #define GO(c, ms) { c; for (int t = 0; t < (ms); t += 40) { run(40); snprintf(n, 40, "mv%03d", k++); grab(n); } }
    ft_down = false; GO(tap(180, 335), 3000); GO(arc_tap(), 2200); { int a = 0; for (int i = 0; i < mm_n; i++) if (!strcmp(mm_items[i].label, "Addresses")) a = i; GO(tap(LV_CLAMP(20, (int)mm[a].x, 340), (int)mm[a].y), 3200); }
    { int a = 0; for (int i = 0; i < mm_n; i++) if (!strcmp(mm_items[i].label, "SOL")) a = i; const float x0 = mm[a].x, y0 = mm[a].y; ft_x = (int)x0; ft_y = (int)y0; ft_down = true; GO(;, 160); for (int i = 1; i <= 20; i++) { ft_x = (int)(x0 + (180 - x0) * i / 20); ft_y = (int)(y0 + (45 - y0) * i / 20); GO(;, 40); } GO(;, 200); ft_down = false; GO(;, 1600); }
    GO(tap(180, 20), 2600); GO(tap((int)mm[0].x, (int)mm[0].y), 1600); GO(arc_tap(), 2600); GO(arc_tap(), 2200); printf("%d\n", k);
    return 0;
}
