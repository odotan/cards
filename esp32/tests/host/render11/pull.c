/* pull.c: a finger pulls the next screen in: let go early it goes back, far enough or with a flick it opens; Back too; a tap right after works */
#include "pvh.c"
static int bad; static char sg[200]; static const char *where(void) { snprintf(sg, sizeof sg, "%s", mm_scr == lv_screen_active() ? (mm_items == home_items ? "Home" : mm_title) : arc.o && arc.scr == lv_screen_active() ? "page" : "?"); return sg; }
static void drag(float x0, float y0, float x1, float y1, int ms, int hold) { ft_x = x0; ft_y = y0; ft_down = true; run(30); for (int t = 0; t < ms; t += 10) { ft_x = x0 + (x1 - x0) * t / ms; ft_y = y0 + (y1 - y0) * t / ms; run(10); } ft_x = x1; ft_y = y1; run(hold); }
static void up(void) { ft_down = false; run(3800); }
static void want(const char *what, const char *w) { const char *g = where(); const bool ok = !strcmp(g, w); if (!ok) bad++; printf("%s %s: %s\n", ok ? "ok  " : "BAD ", what, g); }
static mm_ball *ball(const char *l) { for (int i = 0; i < mm_n; i++) if (!strcmp(mm_items[i].label, l)) return &mm[i]; printf("no %s\n", l); return &mm[0]; }
int main(void) {
    start(); want("start", "Home");
    drag(330, 230, 300, 215, 200, 300); shot0("pl-0"); up(); want("Settings pulled a little, let go", "Home");
    drag(330, 230, 180, 190, 400, 300); shot0("pl-1"); ft_down = false; for (int k = 0; k < 8; k++) { char n[9]; run(60); snprintf(n, 9, "pl-1%c", 97 + k); shot0(n); } run(3000); want("Settings pulled in", "Settings"); shot0("pl-2");
    { const float a = arc.at.x, b = arc.at.y; drag(a, b, a - arc.ux * 20, b - arc.uy * 20, 200, 300); up(); want("the arc pulled a little, let go", "Settings"); }
    { const float a = arc.at.x, b = arc.at.y; drag(a, b, a - arc.ux * 160, b - arc.uy * 160, 400, 300); shot0("pl-3"); up(); want("the arc pulled in", "Home"); }
    drag(330, 230, 290, 215, 60, 0); up(); want("Settings flicked", "Settings"); { drag(100, 60, 260, 100, 300, 300); up(); want("the page pulled away from the arc", "Home"); drag(300, 90, 150, 60, 300, 300); up(); want("the page of Home pulled from the side of Settings", "Settings"); }
    { mm_ball *b = ball("Interaction"); const float x = b->x, y = b->y; drag(x, y, x + 10, y - 60, 200, 100); shot0("pl-4"); up(); want("a circle inside dragged about", "Settings"); }
    { mm_ball *b = ball("Display"); ft_x = b->x; ft_y = b->y; ft_down = true; run(60); up(); want("a tap after a drag", "Display"); }
    { mm_ball *b = ball("Brightness"); ft_x = b->x + 40; ft_y = b->y - 30; const float x = LV_MAX(20.0f, b->x), y = b->y; drag(x + 15, y - 5, x + 170, y - 130, 400, 300); shot0("pl-5"); up(); want("Brightness pulled in", "page"); shot0("pl-6"); }
    { ft_x = arc.at.x; ft_y = arc.at.y; ft_down = true; run(60); up(); want("tap Back", "Display"); }
    ft_x = arc.at.x; ft_y = arc.at.y; ft_down = true; run(60); up(); want("tap Back", "Settings"); ft_x = arc.at.x; ft_y = arc.at.y; ft_down = true; run(60); up(); want("tap Back", "Home"); shot0("pl-8");
    printf("%d bad\n", bad); return bad != 0;
}
