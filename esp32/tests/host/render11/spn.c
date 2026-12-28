/* spn.c: from the opening into the first screen: he comes in, then the circles fall and lie on the arc. A press while it goes on: all is there at once */
#include "h.h"
bool newer_left(const char *v) { return false; }
int main(void) {
    set_guide = 0; start(); set_guide = 0; screen_splash(); char t[20]; int n = 0, land = 0; float high = 0;
    const int press = getenv("PRESS") ? atoi(getenv("PRESS")) : 0;
    for (int i = 0; i < 300; i++) {
        run(33); if (i >= 90 && !press && getenv("PIC")) { snprintf(t, sizeof t, "anim_o%03d", n++); shot(t); }
        const bool home = mm_scr == lv_screen_active() && mm_n > 1; if (home && !land) { land = i; printf("Home at %d ms\n", i * 33); }
        if (home && press && i == land + press) { mm_ball *b = &mm[0]; (void)b; ft_x = 180; ft_y = 40; ft_down = true; run(60); ft_down = false; run(700); if (mm_handed || mm_falling || fs_t0) { bad++; printf("BAD not there after a press: %d %d %u\n", mm_handed, mm_falling, (unsigned)fs_t0); } }
        if (home && !mm[0].home) high = fmaxf(high, hypotf(mm[0].x - LCD_R, mm[0].y - LCD_R) / LCD_R - mm[0].r / LCD_R);
    }
    for (int i = 0; i < mm_n; i++) if (!mm[i].home) { if (hypotf(mm[i].x - lay.x[i], mm[i].y - lay.y[i]) > 3 || fabsf(mm[i].r - lay.r[i]) > 1) { bad++; printf("BAD circle %d not at rest in its place\n", i); } }
    if (mm_handed || mm_falling || fs_t0 || arr.timer) { bad++; printf("BAD still going on\n"); } if (high < 1 && !press) { bad++; printf("BAD did not come from above: %.2f\n", high); }
    printf("%d BAD\n", bad); return bad != 0;
}
