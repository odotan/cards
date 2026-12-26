#include "clock.h"
#include "version.h"
#include "boardver.h"
#include "esp_timer.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#define ZONE "IST-2IDT,M3.4.4/26,M10.5.0"                   /* Asia/Jerusalem */
#define KEEP_S 1800                                         /* between two saves */
static int64_t at0, us0, kept, moved; static bool known;           /* it was at0 when the chip had run for us0 */


static int64_t secs(void) { return at0 + (esp_timer_get_time() - us0) / 1000000; }
static void is_now(int64_t t) {
    moved += t - secs(); at0 = t; us0 = esp_timer_get_time();
#ifdef ESP_PLATFORM
    const struct timeval v = { .tv_sec = (time_t)t }; settimeofday(&v, NULL);   /* for the dates of files on the card */
#endif
}
static int64_t built(void) {
    struct tm t = { .tm_isdst = -1 }; if (sscanf(PUCK_BUILT, "%d-%d-%d %d:%d", &t.tm_year, &t.tm_mon, &t.tm_mday, &t.tm_hour, &t.tm_min) != 5) return 0;
    t.tm_year -= 1900; t.tm_mon--; return (int64_t)mktime(&t);
}
void clock_start(void) {
    setenv("TZ", ZONE, 1); tzset(); const int64_t b = built(); kept = setting_int("clock", 0); is_now(kept > b ? kept : b); moved = 0;
}
void clock_now(struct tm *t) { const time_t s = (time_t)secs(); localtime_r(&s, t); }
bool clock_known(void) { return known; }
int64_t clock_moved(void) { return moved; }
void clock_keep(bool now) { const int64_t s = secs(); if (s - kept < (now ? 60 : KEEP_S)) return; kept = s; setting_save_int("clock", (int)s); }
void clock_set(const struct tm *want) {
    const int64_t b = built(); struct tm n; clock_now(&n); struct tm t = *want; t.tm_year = n.tm_year; t.tm_sec = 0; t.tm_isdst = -1;
    struct tm q = t; int64_t s = (int64_t)mktime(&q); if (s < b - 86400) { t.tm_year++; q = t; s = (int64_t)mktime(&q); } else if (s > b + 360 * 86400LL && t.tm_year > 126) { q = t; q.tm_year--; const int64_t p = (int64_t)mktime(&q); if (p >= b) s = p; }
    is_now(s); known = true; kept = 0; clock_keep(true);
}
void clock_set_http(const char *d) {
    static const char mon[] = "JanFebMarAprMayJunJulAugSepOctNovDec"; int day, y, h, m, s; char mo[4]; if (sscanf(d, "%*3s, %d %3s %d %d:%d:%d GMT", &day, mo, &y, &h, &m, &s) != 6 || strlen(mo) != 3) return;
    const char *p = strstr(mon, mo); if (!p || (p - mon) % 3 || y < 2026 || y > 2100 || day < 1 || day > 31) return; const int k = (int)(p - mon) / 3 + 1, yy = k <= 2 ? y - 1 : y;
    const int64_t days = 365LL * yy + yy / 4 - yy / 100 + yy / 400 + (153 * (k + (k > 2 ? -3 : 9)) + 2) / 5 + day - 1 - 719468, t = days * 86400 + h * 3600 + m * 60 + s;   /* days since 1970 */
    if (t < built()) return; is_now(t); known = true; kept = 0; clock_keep(true);
}
