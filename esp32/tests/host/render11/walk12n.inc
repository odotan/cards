/* walk12.c: walks every puck screen by real touches, and proves each has its way back (Ofir 2026-12-25 08:21:
   "virtually everything should have a back"). Every marble is tapped from Home down, as a finger does it, so what is
   checked is what the board shows after the zoom, the pop and the rise. On each screen the bottom arc has to be up, with
   where it leads showing, and a tap on it has to lead away. Screens without one must be on shared/menu.js bottom_arc.no_back.
   Build: as render12.c (mk12new.sh), with this file in its place. Exit code 1 if any screen fails. */
#define main render_main
#include "render12.c"
#undef main
static int bad, seen_n; static char seen[200][160];
static void run(int ms) { for (int t = 0; t < ms; t += 10) { lv_tick_inc(10); fake_us += 10000; lv_timer_handler(); } }
static void tap(int x, int y) { ft_x = x; ft_y = y; ft_down = true; run(60); ft_down = false; run(60); }
/* v1.1.415: his face over a title never touches anything to read */
static void him_hits(lv_obj_t *o, const lv_area_t *f, const char *path) {
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) return; if (lv_obj_check_type(o, &lv_label_class) && o != bar_l && lv_label_get_text(o)[0]) { lv_area_t a; lv_obj_get_coords(o, &a); if (a.x1 <= f->x2 && a.x2 >= f->x1 && a.y1 + 3 <= f->y2 && a.y2 >= f->y1) { bad++; printf("BAD  %s: his face is over \"%.30s\"\n", path, lv_label_get_text(o)); } }
    for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { bool marble = false; for (int k = 0; k < mm_n; k++) if (mm_scr == lv_screen_active() && mm[k].b == lv_obj_get_child(o, i)) marble = true; if (!marble) him_hits(lv_obj_get_child(o, i), f, path); }
}
static void him_clear(const char *path) { if (!eye_w[0] || lv_obj_get_screen(eye_w[0]) != lv_screen_active()) return; const lv_area_t f = { him_x - 3 * eye_r, eye_at - (int)(face_top() * eye_r), him_x + 3 * eye_r, eye_at + (int)(face_low() * eye_r) }; him_hits(lv_screen_active(), &f, path); }
static void sig_of(lv_obj_t *o, char *b, size_t n) {
    if (lv_obj_check_type(o, &lv_label_class)) { const char *t = lv_label_get_text(o); if (t && t[0] && strlen(b) + 4 < n) { strncat(b, t, n - strlen(b) - 3); strcat(b, "|"); } }
    for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) sig_of(lv_obj_get_child(o, (int32_t)i), b, n);
}
static const char *sig(void) { static char b[4][160]; static int k; char *p = b[k = (k + 1) & 3]; p[0] = 0; sig_of(lv_screen_active(), p, 100); for (char *q = p; *q; q++) if (*q == '\n') *q = ' '; char *t; while ((t = strstr(p, ": on|"))) memcpy(t, ":  *|", 5); if ((t = strstr(p, ": off|"))) memmove(t + 4, t + 5, strlen(t + 5) + 1), memcpy(t, ":  *", 4); return p; }
static lv_opa_t deepest_opa(lv_obj_t *o) { lv_opa_t m = 0; for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *c = lv_obj_get_child(o, (int32_t)i); lv_opa_t a = lv_obj_get_child_count(c) ? deepest_opa(c) : lv_obj_get_style_opa(c, 0); if (a > m) m = a; } return m; }
/* the arc on the screen up now: 2 in its place with its words showing, 1 there but not in its place, 0 none */
static int arc_state(void) {
    if (!arc.o || arc.scr != lv_screen_active() || lv_obj_has_flag(arc.o, LV_OBJ_FLAG_HIDDEN)) return 0;
    lv_area_t a; lv_obj_get_coords(arc.o, &a); float x, y; arc_mid(0, &x, &y);
    return 1 + (fabsf((a.x1 + a.x2 + 1) / 2.0f - x) < 1.5f && fabsf((a.y1 + a.y2 + 1) / 2.0f - y) < 1.5f && deepest_opa(arc.o) > 240 && !fm.on);
}
static void arc_tap(void) { if (arc.own) tap(20, 176); else tap((int)arc.at.x, (int)arc.at.y); }
static void ball_tap(int i) {                               /* where a finger would press it: on the glass, and not where its choices are */
    float x = mm[i].x, y = mm[i].rim ? mm[i].y : mm[i].y - mm[i].r * .4f; const float d = hypotf(x - LCD_R, y - LCD_R); if (d > 150) { x = LCD_R + (x - LCD_R) * 150 / d; y = LCD_R + (y - LCD_R) * 150 / d; } tap((int)x, (int)y);
}
static bool must_ok(const char *name) {
#ifdef MENU_NO_BACK_N
    for (int i = 0; i < MENU_NO_BACK_N; i++) if (!strcmp(MENU_NO_BACK[i], name)) return true;
#endif
    return false;
}
static int net_seen, seed_n_save;
#define TW "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about"
static void check(const char *path, const char *want_back) {
    int st = arc_state(); const char *leaf = strrchr(path, '/'); leaf = leaf ? leaf + 1 : path;
    if (no_back_made != net_seen) { net_seen = no_back_made; bad++; printf("BAD  %s: had no Back of its own, the safety net gave it one\n", path); }
    if (!st && ((!strcmp(leaf, "Game") && must_ok("game")) || (!strcmp(leaf, "Sing") && must_ok("sing")) || (!strcmp(leaf, "iPod") && must_ok("ipod")))) {   /* the games: a long press goes back, exactly one screen; a drag does not */
        if (getenv("SHOTS")) shot(!strcmp(leaf, "Game") ? "anim-w-game" : !strcmp(leaf, "iPod") ? "anim-w-ipod" : "anim-w-sing");
        char h[160]; snprintf(h, sizeof h, "%s", sig()); lv_obj_t *here = lv_screen_active();
        ft_x = 60; ft_y = 180; ft_down = true; for (int i = 0; i < 70; i++) { ft_x += 3; run(10); } bool stayed = !strcmp(leaf, "Sing") || lv_screen_active() == here; ft_down = false; run(300);
        if (lv_screen_active() == here) { ft_x = 180; ft_y = 110; ft_down = true; run(700); ft_down = false; run(3600); }
        bool ok = stayed && want_back && !strcmp(sig(), want_back); if (!ok) bad++;
        printf("%s %-46s no arc, on the list; %s, long press -> %.40s\n", ok ? "ok  " : "BAD ", path, stayed ? "a drag stays" : "A DRAG LEFT IT", sig()); return;
    } char here[160]; snprintf(here, sizeof here, "%s", sig());
    if (getenv("SHOTS")) { char n[80]; snprintf(n, sizeof n, "w-%s", path); for (char *q = n; *q; q++) if (*q == ' ' || *q == '>' || *q == '/') *q = '_'; char p[128]; snprintf(p, sizeof p, "%s", n); strncpy(n, p, 79); /* no extra settling */ char f[160]; snprintf(f, sizeof f, "anim%s", n); shot(f); }
    him_clear(path);
    const arc_to said = arc_said; if (said.name && !said.name[0]) { bad++; printf("BAD  %s: the arc doesn't say where it leads\n", path); }
    if (st) arc_tap(); run(3600);
    {   /* Ofir 2026-12-25 11:47: the arc says which page Back goes to, and has its colours */
        const bool home = mm_scr == lv_screen_active() && mm_items == home_items; char all[600] = { 0 }; if (mm_scr == lv_screen_active()) snprintf(all, sizeof all, "%s|", mm_name); sig_of(lv_screen_active(), all, 500);
        for (char *q = all; *q; q++) *q = (char)tolower((unsigned char)*q); char nm[40]; snprintf(nm, sizeof nm, "%s", said.name ? said.name : ""); for (char *q = nm; *q; q++) *q = (char)tolower((unsigned char)*q);
        const bool named = said.name ? !home && strstr(all, nm) != NULL : home, col = lv_color_eq(said.bg, NAVY) || lv_color_eq(said.bg, LIGHT);
        if (!named) printf("NAME %s: says \"%s\", and Back opened %.60s\n", path, said.name ? said.name : "Home", all); if (!col) { bad++; printf("BAD  %s: the arc's colour is not that of the screen it leads to\n", path); }
    }
    const char *after = sig(); bool left = strcmp(here, after) != 0, right = !want_back || !strcmp(after, want_back);
    bool ok = st == 2 && left && right; if (!ok) bad++;
    printf("%s %-46s arc %s, Back -> %.40s%s\n", ok ? "ok  " : "BAD ", path, st == 2 ? "up" : st ? "NOT UP" : "NONE", left ? after : "(nothing)", right ? "" : "  (not the screen before)");
}
static void home(void) { memset(mm_seen, 0, sizeof mm_seen); mm_n = 0; scr_bg = scr_ink = 0; screen_home(); run(3200); }
static bool go_path(char path[8][48], int d) {
    home();
    for (int k = 0; k < d; k++) { int hit = -1;
        for (int i = 0; i < mm_n && mm_scr == lv_screen_active(); i++) if (!strcmp(mm_items[i].label, path[k])) hit = i;
        if (hit < 0) return false;
        ball_tap(hit); run(3600); }
    return true;
}
static void walk(char path[8][48], int d) {
    char name[256] = "Home"; for (int k = 0; k < d; k++) { strcat(name, "/"); strcat(name, path[k]); }
    char parent[160] = "";
    if (d) { if (!go_path(path, d - 1)) { printf("BAD  %s unreachable\n", name); bad++; return; } snprintf(parent, sizeof parent, "%s", sig()); }
    if (!go_path(path, d)) { printf("BAD  %s unreachable\n", name); bad++; return; }
    char up[8][160]; if (d >= 2) { char keep[160]; snprintf(keep, sizeof keep, "%s", sig()); for (int k = 0; k < d - 1; k++) { go_path(path, k + 1); snprintf(up[k], 160, "%s", sig()); } go_path(path, d); for (int k = 0; k < d - 1; k++) if (strcmp(parent, sig()) && !strcmp(up[k], sig())) { printf("--   %s goes back by itself\n", name); return; } }
    if (d && !strcmp(parent, sig())) { printf("--   %s stays on its screen\n", name); return; }
    char items[MM_MAX][48]; int n = 0; bool marbles = mm_scr == lv_screen_active();
    if (marbles) for (int i = 0; i < mm_n; i++) if (!row_is_back(&mm_items[i])) snprintf(items[n++], 48, "%s", mm_items[i].label);
    char id[160]; snprintf(id, sizeof id, "%s", sig());
    if (d) check(name, parent); else { const bool ok = arc_state() == 2 && arc.own && arc.item >= 0 && !strcmp(mm_items[arc.item].label, "Settings") && must_ok("home"); if (!ok) bad++; printf("%s Home: %s\n", ok ? "ok  " : "BAD ", ok ? "Settings in the arc" : "NOT SETTINGS IN THE ARC"); }
    for (int i = 0; i < seen_n; i++) if (!strcmp(seen[i], id)) return;
    if (seen_n < 200) snprintf(seen[seen_n++], 160, "%s", id);
    if (!marbles || d >= 6) return;
    if (n > 8) n = 2;                                       /* the coins are all alike */
    for (int i = 0; i < n; i++) { snprintf(path[d], 48, "%s", items[i]); walk(path, d + 1); }
}
static void direct(const char *name) { run(3600); if (must_ok(name)) { printf("ok   %s: must finish, on the list (arc %d)\n", name, arc_state()); return; } check(name, NULL); }
int walk_main(void) {
    lv_init(); lv_tick_set_cb(NULL);
    static lv_color_t buf[360 * 360]; lv_display_t *d = lv_display_create(360, 360); lv_display_set_flush_cb(d, flush);
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t *in = lv_indev_create(); lv_indev_set_type(in, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(in, fake_read);
    ui_start(); if (getenv("ALLFACE")) for (int q = 0; q < F_N; q++) face_set[q] = 1; if (getenv("FLAT")) flat = 1; run(6000);
    char path[8][48];
    printf("-- no seed\n"); walk(path, 0);
    printf("-- a seed kept\n"); load_seed(TW, ""); seed_n_save = seen_n; walk(path, 0);
    printf("-- a seed used once\n"); seed_once = true; walk(path, 0); seed_once = false;
    printf("-- screens further in\n");
#include "walk12_direct.inc"
    printf("%d failures\n", bad); return bad ? 1 : 0;
}
