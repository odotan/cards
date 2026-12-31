#include "pinwork.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "boards.h"
#define ROOM_WAIT 20000
static volatile bool busy; static volatile float done; static pin_job job; static void *with;
static void *big; static volatile bool big_has, big_wants;
bool big_room_asked(void) { return big_wants; }
void big_room_start(void) { if (ROOMY && !big) big = heap_caps_aligned_alloc(64, BIG_ROOM, OUTSIDE_MEM); }
void *big_room_take(int wait) {
    if (!big) return NULL; for (;; wait -= 10) { bool no = false; if (__atomic_compare_exchange_n(&big_has, &no, true, false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) { big_wants = false; return big; } if (wait <= 0) { big_wants = false; return NULL; } big_wants = true; vTaskDelay(pdMS_TO_TICKS(10)); }
}
bool big_room_give(void *p) { if (!p || p != big) return false; __atomic_store_n(&big_has, false, __ATOMIC_RELEASE); return true; }
static void *take(size_t n) { void *const p = n > BIG_ROOM / 4 && n <= BIG_ROOM ? big_room_take(ROOM_WAIT) : NULL; return p ? p : heap_caps_aligned_alloc(64, n, OUTSIDE_MEM); }   /* the speech gives it back when its page is left, a moment later, and a new version once its first half is written */
static void give(void *p) { if (!big_room_give(p)) heap_caps_free(p); }
static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }
static void round_(int i, int of) { done = (float)i / of; vTaskDelay(1); }
const pin_host PIN_HOST = { take, give, ms, round_, NULL };
static void run(void *x) { job(with); done = 1; busy = false; vTaskDelete(NULL); }
bool pin_work_start(pin_job j, void *x) {
    if (busy) return false; busy = true; done = 0; job = j; with = x;
    if (xTaskCreatePinnedToCore(run, "pin", 10240, NULL, 1, NULL, portNUM_PROCESSORS - 1) == pdPASS) return true;
    busy = false; return false;
}
bool pin_work_busy(void) { return busy; }
float pin_work_done(void) { return done; }
