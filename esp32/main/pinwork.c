#include "pinwork.h"
#include <math.h>
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "boards.h"
#define ROOM_WAIT 4000                                      /* for the speech or a new version to let go, once in all for one job */
#define ROUND_MS 700
static volatile bool busy; static pin_job job; static void *with;
static int room_left; static bool room_none;                /* ms it may still wait; the room was asked for and isn't there: then nothing is given for this job, since with less memory a lock would be weaker */
static void *big; static volatile bool big_has, big_wants;
bool big_room_asked(void) { return big_wants; }
void big_room_start(void) { if (ROOMY && !big) big = heap_caps_aligned_alloc(64, BIG_ROOM, OUTSIDE_MEM); if (big) PIN_HOST.spare = 0; }
void *big_room_take(int wait) {
    if (!big) return NULL; for (;; wait -= 10) { bool no = false; if (__atomic_compare_exchange_n(&big_has, &no, true, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) { big_wants = false; return big; } if (wait <= 0) { big_wants = false; return NULL; } big_wants = true; vTaskDelay(pdMS_TO_TICKS(10)); }
}
bool big_room_give(void *p) { if (!p || p != big) return false; __atomic_store_n(&big_has, false, __ATOMIC_RELEASE); return true; }
static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }
/* How far it is: rounds that are over, and the one being worked on by its clock, which never ends before it does */
static struct { volatile int over, each, looks, trial; volatile uint32_t since, one; } way;   /* each: rounds of one look at a PIN, looks: so many of them, trial: one round before, to see how long one takes */
static void *take(size_t n) {
    if (room_none) return NULL; void *p = NULL; const bool large = big && n > BIG_ROOM / 4 && n <= BIG_ROOM;
    if (large) { const uint32_t t = ms(); p = big_room_take(room_left); const int took = (int)(ms() - t); room_left = took < room_left ? room_left - took : 0; way.since = ms(); }
    if (!p) p = heap_caps_aligned_alloc(64, n, OUTSIDE_MEM); if (!p && large) room_none = true; return p;
}
static void give(void *p) { if (!big_room_give(p)) heap_caps_free(p); }
static void round_(int i, int of) { const uint32_t t = ms(); way.one = t - way.since; way.since = t; way.over++; if (!way.trial || way.over > 1) way.each = of; vTaskDelay(1); }
pin_host PIN_HOST = { take, give, ms, round_, NULL, 1u << 20 };
static void run(void *x) { job(with); busy = false; vTaskDelete(NULL); }
bool pin_work_start(pin_job j, void *x, int looks, bool trial) {
    if (busy) return false; busy = true; room_left = ROOM_WAIT; room_none = false; way.over = 0; way.each = 2; way.looks = looks; way.trial = trial; way.one = ROUND_MS; way.since = ms(); job = j; with = x;
    if (xTaskCreatePinnedToCore(run, "pin", 10240, NULL, 1, NULL, portNUM_PROCESSORS - 1) == pdPASS) return true;
    busy = false; return false;
}
bool pin_work_busy(void) { return busy; }
bool pin_work_no_room(void) { return room_none; }
float pin_work_done(void) {
    const float in = (float)(ms() - way.since) / (way.one ? way.one : 1), part = in < .8f ? in : 1 - .2f * expf(4 - 5 * in); const int all = way.trial + way.looks * way.each;   /* a round that takes longer than the one before slows down and never ends by itself */
    return fminf(.97f, (way.over + .95f * part) / (all > way.over ? all : way.over + 1));
}
