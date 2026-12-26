#include "recbase.inc"
static int bad; static void see(const char *w, bool ok) { if (!ok) bad++; printf("%s %s\n", ok ? "ok  " : "BAD ", w); }
static void tap(float x, float y) { ft_x = x; ft_y = y; ft_down = true; run(60); ft_down = false; run(2300); }
static bool press(const char *l) { for (int i = 0; i < mm_n; i++) if (!strncmp(mm_items[i].label, l, strlen(l))) { const float dx = mm[i].x - 180, dy = mm[i].y - 180, d = hypotf(dx, dy), k = d > 150 ? 150 / d : 1; tap(180 + dx * k, 180 + dy * k); return true; } printf("no %s\n", l); return false; }
static void back(void) { tap(180, 335); }
int main(void) { setvbuf(stdout, 0, _IONBF, 0); system("rm -rf card; mkdir -p card shots"); clock_start(); start(); run(3000);
 screen_set_extras(NULL); run(3000); shot0("a-extras"); press("Voice recorder"); shot0("b-recorder"); see("nothing yet", !rec_on());
 press("Recordings"); shot0("c-empty"); back(); press("Record"); see("records", rec_on()); run(3000); shot0("d-asks"); see("asks", rc.ask);
 tap(335, 262); shot0("e-clock"); see("still records", rec_on()); see("clock page", ck.next != NULL); tap(335, 178); shot0("f-its"); see("known", clock_known() && rec_on()); run(3000); shot0("g-recording");
 tap(180, 250); shot0("h-one"); see("stopped", !rec_on() && rv.scr); tap(180, 250); run(1500); shot0("i-plays"); see("plays", rec_playing()); tap(240, 144); shot0("j-seek"); run(30000); see("ends", !rec_playing()); shot0("k-ended");
 tap(180, 100); back(); shot0("l-list"); see("a list", !strcmp(arc.at.text, "Voice recorder"));
 for (int k = 0; k < 9; k++) { rec_start(1); for (int q = 300 + (k * k * 700) % 9000 + (k == 4) * 50000; q > 0; q -= 10) { pump(10); fake_us += 10000; } rec_stop(); fake_us += (k == 3 ? 86400LL * 1 : 3700) * 1000000LL; lv_display_trigger_activity(NULL); }
 tap(180, 100); back(); press("Recordings"); shot0("m-many"); press("Older"); shot0("n-older"); back(); shot0("o-back");
 tap(mm[2].x, mm[2].y); shot0("p-open"); tap(335, 262); shot0("q-sure"); back(); shot0("r-kept"); tap(335, 262); const int was = rec_count(); tap(180, 235); shot0("s-deleted"); see("one fewer", rec_count() == was - 1);
 back(); press("Record"); run(2000); back(); shot0("t-saved"); see("saved by Back", !rec_on() && rec_index() == was);
 card_in = false; press("Record"); shot0("u-nocard"); back(); card_odd = true; press("Recordings"); shot0("v-odd"); back(); card_in = true; card_left = (1 << 20) + 48000 * 9; press("Record"); run(300); shot0("w-nearly"); for (int k = 0; k < 40; k++) { card_left -= 48000 / 4; run(250); } run(3000); shot0("x-full"); back(); shot0("y-list2");
 wipe_what = 1; menu_arg = 1; screen_wipe(NULL); run(3000); run(12000); shot0("z-erase"); printf("%d bad\n", bad); return bad; }
