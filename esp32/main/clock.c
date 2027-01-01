#include "clock.h"
#include "one_line.h"
#include "version.h"
#include "boardver.h"
#include "esp_timer.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
/* Everything is kept in UTC. What shows is that and "clock_off", how many seconds from it the time zone is, with the hour of summer time in it, which "clock_sum" says is on.
   OFF_NONE: nobody has chosen a zone yet, so it shows GMT. Until 1.1.488 what showed was two hours past UTC for everyone, so a puck that has a time from then keeps showing what it did */
#define OFF_NONE 99999
#define OFF_MISSING 99998
#define OFF_BEFORE 7200
#define KEEP_S 1800                                         /* between two saves */
static int64_t at0, us0, kept, moved; static bool known, sure, by_hand;   /* it was at0 when the chip had run for us0; sure: a server has said what UTC is since the power came on; by_hand: it was set before one had */
static int off;                                             /* seconds from UTC, or OFF_NONE */
static bool summer, half, autom;                           /* half: the hours go to 12 twice a day, with AM and PM; autom: a server's word on the time is taken */
const int16_t clock_zones[] = { -720, -660, -600, -570, -540, -480, -420, -360, -300, -240, -210, -180, -120, -60, 0, 60, 120, 180, 210, 240, 270, 300, 330, 345, 360, 390, 420, 480, 525, 540, 570, 600, 630, 660, 720, 765, 780, 840 }; const int clock_zones_n = sizeof clock_zones / sizeof *clock_zones;
static int shows(void) { return off == OFF_NONE ? 0 : off; }

static int64_t secs(void) { return at0 + (esp_timer_get_time() - us0) / 1000000; }
static void is_now(int64_t t) {
    at0 = t; us0 = esp_timer_get_time();
#ifdef ESP_PLATFORM
    const struct timeval v = { .tv_sec = (time_t)t }; settimeofday(&v, NULL);   /* for the dates of files on the card */
#endif
}
static int64_t built(void) {
    struct tm t = { .tm_isdst = -1 }; if (sscanf(PUCK_BUILT, "%d-%d-%d %d:%d", &t.tm_year, &t.tm_mon, &t.tm_mday, &t.tm_hour, &t.tm_min) != 5) return 0;
    t.tm_year -= 1900; t.tm_mon--; return (int64_t)mktime(&t);                         /* the zone is UTC, so this is too */
}
void clock_start(void) {
    setenv("TZ", "UTC0", 1); tzset(); const int64_t b = built(); kept = setting_int("clock", 0); is_now(kept > b ? kept : b); moved = 0; known = sure = by_hand = false;
    off = setting_int("clock_off", OFF_MISSING); if (off == OFF_MISSING) { off = kept > 0 ? OFF_BEFORE : OFF_NONE; setting_save_int("clock_off", off); } summer = setting_int("clock_sum", 0) != 0; half = setting_int("clock_12", 0) != 0; autom = setting_int("clock_auto", 1) != 0;
}
void clock_shows(int64_t utc, struct tm *t) { const time_t s = (time_t)(utc + shows()); gmtime_r(&s, t); }
void clock_now(struct tm *t) { clock_shows(secs(), t); }
float clock_now_part(struct tm *t) { const int64_t us = esp_timer_get_time() - us0; clock_shows(at0 + us / 1000000, t); return us % 1000000 / 1e6f; }
void clock_soon(int s, struct tm *t) { clock_shows(secs() + s, t); }
int64_t clock_built(void) { return built(); }
int64_t clock_utc(void) { return secs(); }
int clock_first(void) { struct tm t; const time_t b = (time_t)built(); gmtime_r(&b, &t); return t.tm_year + 1900; }
bool clock_known(void) { return known; }
bool clock_sure(void) { return sure; }
bool clock_half(void) { return half; }
void clock_half_to(bool on) { half = on; setting_save_int("clock_12", on); }
bool clock_auto(void) { return autom; }
static int64_t hand; static bool was_sure;                  /* hand: how far a hand has moved the time from what a server had said, while Set Automatically is off */
void clock_auto_to(bool on) {                               /* off: what a hand sets is the time again, and no longer the zone. On: the server's time is back at once, also with no Wi-Fi, and the next answer sets it anew */
    if (on == autom) return; autom = on; setting_save_int("clock_auto", on); if (!on) { was_sure = sure; sure = false; hand = 0; return; }
    if (was_sure) { const int64_t was = secs() + shows(); is_now(secs() - hand); moved += secs() + shows() - was; sure = true; by_hand = false; kept = 0; clock_keep(true); } hand = 0; was_sure = false;
}
int clock_hour(char *b, size_t n, int hour) { return half ? snprintf(b, n, "%d", hour % 12 ? hour % 12 : 12) : snprintf(b, n, "%02d", hour); }
int clock_hm(char *b, size_t n, const struct tm *t) { return half ? snprintf(b, n, "%d:%02d" NB "%s", t->tm_hour % 12 ? t->tm_hour % 12 : 12, t->tm_min, t->tm_hour < 12 ? "AM" : "PM") : snprintf(b, n, "%d:%02d", t->tm_hour, t->tm_min); }
int64_t clock_moved(void) { return moved; }
void clock_keep(bool now) { const int64_t s = secs(); if (s - kept < (now ? 60 : KEEP_S)) return; kept = s; setting_save_int("clock", (int)s); }
static int near_zone(int64_t s) { int i = 0; for (int k = 1; k < clock_zones_n; k++) if (llabs(s - clock_zones[k] * 60) < llabs(s - clock_zones[i] * 60)) i = k; return i; }
static void set_off(int64_t far) { off = clock_zones[near_zone(far - summer * 3600)] * 60 + summer * 3600; setting_save_int("clock_off", off); }   /* the zone that is nearest to so many seconds from UTC */
int clock_zone(void) { return near_zone(shows() - (off == OFF_NONE ? 0 : summer * 3600)); }
bool clock_summer(void) { return summer; }
static void zone_is(int i, bool on) {                       /* the time that shows goes with it, always: underneath is one time, UTC, and the zone and Summer time only say how far from it the clock here is */
    const int64_t was = secs() + shows(); summer = on; off = clock_zones[i] * 60 + on * 3600; setting_save_int("clock_off", off); setting_save_int("clock_sum", on); moved += secs() + shows() - was; kept = 0; clock_keep(true);
}
void clock_zone_to(int i) { if (i != clock_zone() || off == OFF_NONE) zone_is(i, summer); }
void clock_summer_to(bool on) { zone_is(clock_zone(), on); }
int clock_zone_name(char *b, size_t n) { const int m = shows() / 60, a = abs(m); return !m ? snprintf(b, n, "GMT") : a % 60 ? snprintf(b, n, "GMT%c%d:%02d", m < 0 ? '-' : '+', a / 60, a % 60) : snprintf(b, n, "GMT%c%d", m < 0 ? '-' : '+', a / 60); }
void clock_taken(void) { known = true; }
void clock_set(const struct tm *want) {
    struct tm t = *want; t.tm_sec = 0; t.tm_isdst = -1; const int64_t s = (int64_t)mktime(&t);
    const int64_t was = secs() + shows(); if (sure) set_off(s - secs()); else { by_hand = true; const int64_t b = secs(); is_now(s - shows()); hand += secs() - b; } moved += secs() + shows() - was; known = true; kept = 0; clock_keep(true);
}
void clock_set_http(const char *d) {
    static const char mon[] = "JanFebMarAprMayJunJulAugSepOctNovDec"; int day, y, h, m, s; char mo[4]; if (sscanf(d, "%*3s, %d %3s %d %d:%d:%d GMT", &day, mo, &y, &h, &m, &s) != 6 || strlen(mo) != 3) return;
    const char *p = strstr(mon, mo); if (!p || (p - mon) % 3 || y < 2026 || y > 2100 || day < 1 || day > 31) return; const int k = (int)(p - mon) / 3 + 1, yy = k <= 2 ? y - 1 : y;
    const int64_t days = 365LL * yy + yy / 4 - yy / 100 + yy / 400 + (153 * (k + (k > 2 ? -3 : 9)) + 2) / 5 + day - 1 - 719468, t = days * 86400 + h * 3600 + m * 60 + s;   /* days since 1970 */
    if (t < built() || !autom) return; const int64_t was = secs() + shows(); is_now(t); if (by_hand && off == OFF_NONE) set_off(was - t); by_hand = false;   /* now it is clear how far from UTC the time set by hand is: that is the zone, if none was chosen */
    moved += secs() + shows() - was; known = sure = true; kept = 0; clock_keep(true);
}
