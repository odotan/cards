#include "pinwork.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "boards.h"
static volatile bool busy; static volatile float done; static pin_job job; static void *with;
static void *take(size_t n) { return heap_caps_aligned_alloc(64, n, OUTSIDE_MEM); }
static uint32_t ms(void) { return (uint32_t)(esp_timer_get_time() / 1000); }
static void round_(int i, int of) { done = (float)i / of; vTaskDelay(1); }
const pin_host PIN_HOST = { take, heap_caps_free, ms, round_, NULL };
static void run(void *x) { job(with); done = 1; busy = false; vTaskDelete(NULL); }
bool pin_work_start(pin_job j, void *x) {
    if (busy) return false; busy = true; done = 0; job = j; with = x;
    if (xTaskCreatePinnedToCore(run, "pin", 10240, NULL, 1, NULL, portNUM_PROCESSORS - 1) == pdPASS) return true;
    busy = false; return false;
}
bool pin_work_busy(void) { return busy; }
float pin_work_done(void) { return done; }
