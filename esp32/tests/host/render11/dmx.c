/* the lights part when the screen starts to dim: in his show and on Home without it */
#include "h.h"
bool newer_left(const char *v) { return false; } static void is(const char *w, bool ok) { if (!ok) { bad++; printf("BAD %s\n", w); } }
static void go(int ms) { for (int t = 0; t < ms; t += 10) { ui_poll(); run(10); } }
#define ARCX(v) (.88f * cosf((228 + 84 * (v)) * 3.14159f / 180))
#define ARCY(v) (.88f * sinf((228 + 84 * (v)) * 3.14159f / 180))
static void slide(const char *w) { const int b0 = setting_brightness(); const float kx = ARCX(b0 / 100.0f), ky = ARCY(b0 / 100.0f); down(kx, ky); go(60); is(w, !display_sleeping()); to(kx, ky, kx - .33f, ky + .1f, 400); go(100); up(300); is("and slides at once", setting_brightness() < b0 - 10); setting_save_brightness(b0); }
int main(int argc, char **v) {
    start(); set_guide = 0; fs_end(); run(3000); setting_save_brightness(50); set_kept = false; set_off_on = 1;
    set_dim_s = 12; set_off_s = 22;
#if ROOMY   /* the small one has no show */
    set_dim_on = 1; set_sleep_s = 5; set_dim_s = 12; set_off_s = 22; { int k = 0; while (!sw.on && k++ < 900) go(20); } is("the show starts", sw.on); for (int i = 0; i < 7; i++) { go(500); printf("%d:on%d out%.2f idle%.1f  ", i, sw.on, sw.out, sw.light.idle); } sw.light.kept = false; sw.light.offer = false; sw.light.wait = 0; sw.light.idle = 10; go(1000); is("nothing before", !sw.light.offer && !sleep_stage);
    go(2200); is("it dims with all of it up", sleep_stage == 1 && sw.light.offer && !sw.light.quiet && ask_wheel() > .9f); pic("dmx1"); go(6000); printf("stage %d offer %d left %.1f idle %.1f\n", sleep_stage, sw.light.offer, sw.light.left, sw.light.idle); is("it goes by itself, still dim", sleep_stage == 1 && !sw.light.offer && ask_wheel() < .05f); go(5000); is("and off as set", sleep_stage == 2);
    tap(0, 0, 900); is("a touch in the dark", sw.on && !sleep_stage && sw.light.offer); go(6000); sw.light.idle = 11.5f; go(1500); is("dim again", sleep_stage == 1 && sw.light.offer); slide("in the show a touch on it brings the light"); is("the show goes on", sw.on && !sw.out && !sleep_stage);
    go(6000); sw.light.idle = 11.5f; go(1500); is("and again", sleep_stage == 1 && sw.light.offer); tap(0, 0, 500); is("one elsewhere brings the light", !sleep_stage && sw.on);
    show_shut();
#endif
    set_dim_on = 0; screen_home(); lv_display_trigger_activity(NULL); go(5000); lv_display_trigger_activity(NULL); go(11000); printf("fs %d fm %d smi %d bar %d gd %d phase %d home %d\n", (int)fs_t0, fm.on, smi.comes, !!bar_o, gd_to_come(), guide_is()->phase, on_home()); is("Home, not yet", !quick_open() && !sleep_stage); go(2200); is("Home dims with it open", quick_open() && sleep_stage == 1 && ask_wheel() > .9f); pic("dmx2"); go(6000); is("it goes, still dim", !quick_open() && sleep_stage == 1); go(5000); is("Home goes off as set", sleep_stage == 2);
    tap(0, -.78f, 900); go(100); is("a touch only wakes", !sleep_stage && !quick_open()); go(12800); printf("open %d stage %d idle %u rests %d arr %d glide %d fall %d mm %d\n", quick_open(), sleep_stage, (unsigned)lv_display_get_inactive_time(NULL), quick_rests(), !!arr.timer, (int)mm_glide_ms, mm_falling, !!mm_timer); is("once more", quick_open() && sleep_stage == 1); slide("on Home a touch on it brings the light"); is("it stays open", quick_open()); go(6500); is("then goes, lit", !quick_open() && !sleep_stage);
    go(13500); tap(0, .5f, 600); go(100); is("a touch elsewhere closes it and brings the light", !quick_open() && !sleep_stage && on_home()); printf("%d BAD\n", bad); return bad > 0;
}
