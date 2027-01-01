/* crash.c: see crash.h. A small note in the memory that lives through a restart, written by whatever goes wrong; the next start puts it
   in the settings, so that it is still there after the power was off. */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "esp_attr.h"
#include "words_data.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_task_wdt.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#if CONFIG_IDF_TARGET_ARCH_XTENSA
#include "xtensa_context.h"
#include "soc/extmem_reg.h"
#else
#include "riscv/rvruntime-frames.h"
#endif
#include "esp_log.h"
#include "nvs.h"
#include "esp_private/panic_internal.h"
#include "crash.h"
#include "settings_defaults.h"
#include "esp_heap_caps.h"
#include "version.h"

#define NOTE 0x50554B31u
static RTC_NOINIT_ATTR struct { uint32_t mark, place, pc, secs; int32_t kind; char what[24]; uint32_t cause, at; char who[12], page[14]; uint16_t ram, out; } note;   /* cause, at: what the chip calls it, and the address it stumbled over; who: the core, and the task on it; page: crash_page; ram, out: KB free inside the chip and outside it, a second before at most */
static char last[160]; static bool fresh;
static volatile bool away; static TaskHandle_t main_task; static volatile int64_t beat;

void crash_place(const void *code) { note.place = (uint32_t)code; note.page[0] = 0; }
void crash_page(const char *key) { strncpy(note.page, key, sizeof note.page - 1); note.page[sizeof note.page - 1] = 0; }
static struct { volatile int64_t since; TaskHandle_t task; } busy[CRASH_TASKS]; static const char *const busy_name[CRASH_TASKS] = { "touch", "avatar page" };
void crash_busy(crash_task who, bool on) { busy[who].task = xTaskGetCurrentTaskHandle(); busy[who].since = on ? esp_timer_get_time() : 0; }
void crash_stop(const char *what) {
    memset(note.what, 0, sizeof note.what); strncpy(note.what, what, sizeof note.what - 1); ESP_LOGE("crash", "%s never answered", what); abort();
}
/* Looks once a second whether the main loop still goes round. When it doesn't, the place where it stands is worth more than the place
   of this look: that is what goes in the note. The chip's own watchdog, a little later, is there for when even this no longer runs. */
#define STUCK_S 12
#define BUSY_S 10
static uint32_t stands_at(TaskHandle_t t) {                  /* where a task that isn't running goes on: from what it put away on its stack */
#if CONFIG_IDF_TARGET_ARCH_XTENSA
    const XtExcFrame *f = *(const XtExcFrame *const *)t; const uint32_t pc = f->exit ? (uint32_t)f->pc : (uint32_t)((const XtSolFrame *)f)->pc; return (pc & 0x3FFFFFFF) | 0x40000000;
#else
    return (uint32_t)(*(const RvExcFrame *const *)t)->mepc;
#endif
}
static void look(void *arg) {
    const int64_t now = esp_timer_get_time(); note.ram = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) / 1024; note.out = heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024;
    TaskHandle_t t = NULL; const char *what = NULL; if (!away && now - beat >= STUCK_S * 1000000LL) { t = main_task; what = W_ABOUT_MAIN_LOOP; }
    for (int i = 0; i < CRASH_TASKS && !t; i++) { const int64_t since = busy[i].since; if (since && now - since >= BUSY_S * 1000000LL) { t = busy[i].task; what = busy_name[i]; } } if (!t) return;
    note.pc = stands_at(t); memset(note.who, 0, sizeof note.who); strncpy(note.who, pcTaskGetName(t), sizeof note.who - 1); note.mark = NOTE; note.kind = PANIC_EXCEPTION_ABORT; note.secs = (uint32_t)(now / 1000000); crash_stop(what);
}
/* the chip's own last step before it starts again: any crash, the watchdog's included */
void __real_esp_panic_handler(panic_info_t *info);
void IRAM_ATTR __wrap_esp_panic_handler(panic_info_t *info) {
    if (note.mark != NOTE) { note.mark = NOTE; note.pc = (uint32_t)info->addr; note.kind = info->exception; note.secs = (uint32_t)(esp_timer_get_time() / 1000000);
        note.who[0] = '0' + info->core; note.who[1] = 0; note.cause = note.at = 0;
#if CONFIG_IDF_TARGET_ESP32S3
        const XtExcFrame *const f = info->frame; if (f) { note.cause = (uint32_t)f->exccause + (info->pseudo_excause ? 100 : 0); note.at = (uint32_t)f->excvaddr; if (REG_READ(EXTMEM_CACHE_ILG_INT_ST_REG)) note.at = REG_READ(EXTMEM_CACHE_MMU_FAULT_VADDR_REG); }
#endif
        const char *const who = pcTaskGetName(xTaskGetCurrentTaskHandleForCore(info->core)); for (int i = 0; who && i < 10 && (note.who[i + 1] = who[i]); i++) note.who[i + 2] = 0;   /* the last thing, since it may not get that far */
    }
    __real_esp_panic_handler(info);
}
/* A report, as install-counter/worker.js takes it */
#if SET_TESTING
#include "boardver.h"
static void plain(char *to, size_t size, const char *from) { size_t n = 0; for (; *from && n + 1 < size; from++) { const char c = *from | ('A' <= *from && *from <= 'Z' ? 32 : 0); if (('a' <= c && c <= 'z') || ('0' <= c && c <= '9') || c == '_' || c == ' ') to[n++] = c; } to[n] = 0; }
static void report(nvs_handle_t h, const char *why) {
    char w[24], p[14], t[12], b[300]; note.page[sizeof note.page - 1] = note.who[sizeof note.who - 1] = 0; plain(w, sizeof w, why); plain(p, sizeof p, note.page); plain(t, sizeof t, note.who);
    snprintf(b, sizeof b, "{\"version\":\"" PUCK_VERSION "\",\"page\":\"%s\",\"why\":\"%s\",\"kind\":%u,\"at\":\"%08X\",\"code\":\"%08X\",\"place\":\"%08X\",\"task\":\"%s\",\"secs\":%u,\"ram\":%u,\"out\":%u}", p, w, (unsigned)note.cause, (unsigned)note.at, (unsigned)note.pc, (unsigned)note.place, t, (unsigned)note.secs, note.ram, note.out);
    nvs_set_str(h, "send", b); nvs_commit(h);
}
bool crash_waits(char *b, size_t size) { nvs_handle_t h; if (!setting_int("crash_send", SET_DEF_CRASH_SEND) || nvs_open("crash", NVS_READONLY, &h) != ESP_OK) return false; const bool yes = nvs_get_str(h, "send", b, &size) == ESP_OK; nvs_close(h); return yes; }
void crash_went(void) { nvs_handle_t h; if (nvs_open("crash", NVS_READWRITE, &h) != ESP_OK) return; nvs_erase_key(h, "send"); nvs_commit(h); nvs_close(h); }
#endif
void crash_start(void) {
    const esp_reset_reason_t r = esp_reset_reason(); nvs_handle_t h; if (nvs_open("crash", NVS_READWRITE, &h) != ESP_OK) h = 0;
    const char *why = r == ESP_RST_BROWNOUT ? W_ABOUT_POWER_DIPPED : r == ESP_RST_TASK_WDT || r == ESP_RST_INT_WDT || r == ESP_RST_WDT ? W_ABOUT_STUCK : r == ESP_RST_PANIC ? W_ABOUT_ERROR : NULL;
    if (why) {
        fresh = true;
        const bool have = note.mark == NOTE; note.what[sizeof note.what - 1] = 0; if (!have) note.what[0] = 0;
        if (have && note.kind == PANIC_EXCEPTION_TWDT) why = W_ABOUT_STUCK;
        if (note.what[0]) why = note.what;
        snprintf(last, sizeof last, W_ABOUT_LAST_CRASH_WHY, why);
        if (have) snprintf(last + strlen(last), sizeof last - strlen(last), W_ABOUT_AFTER_N_S, (int)note.secs), snprintf(last + strlen(last), sizeof last - strlen(last), PUCK_VERSION " %08X %08X", (unsigned)note.pc, (unsigned)note.place);
        note.who[sizeof note.who - 1] = 0; if (have && note.who[0]) snprintf(last + strlen(last), sizeof last - strlen(last), " %u %08X %s", (unsigned)note.cause, (unsigned)note.at, note.who);
#if SET_TESTING
        if (h && have && r != ESP_RST_BROWNOUT && setting_int("crash_send", SET_DEF_CRASH_SEND)) report(h, why);
#endif
        if (h) { nvs_set_str(h, "last", last); nvs_commit(h); } ESP_LOGW("crash", "%s", last);
    } else if (h) { size_t n = sizeof last; if (nvs_get_str(h, "last", last, &n) != ESP_OK) last[0] = 0; }
    if (h) nvs_close(h);
    memset(&note, 0, sizeof note);
    const esp_task_wdt_config_t c = { .timeout_ms = (STUCK_S + 4) * 1000, .idle_core_mask = 0, .trigger_panic = true };
    if (esp_task_wdt_reconfigure(&c) != ESP_OK) esp_task_wdt_init(&c);
    esp_task_wdt_add(NULL);
    main_task = xTaskGetCurrentTaskHandle(); beat = esp_timer_get_time(); esp_timer_handle_t t; const esp_timer_create_args_t a = { .callback = look, .name = "crash" };
    if (esp_timer_create(&a, &t) == ESP_OK) esp_timer_start_periodic(t, 1000000);
}
void crash_watch(void) { beat = esp_timer_get_time(); esp_task_wdt_reset(); }
void crash_long(bool on) { if (on) { away = true; esp_task_wdt_delete(NULL); } else { esp_task_wdt_add(NULL); crash_watch(); away = false; } }
bool crash_was(void) { const esp_reset_reason_t r = esp_reset_reason(); return r == ESP_RST_PANIC || r == ESP_RST_TASK_WDT || r == ESP_RST_INT_WDT || r == ESP_RST_WDT; }
bool crash_fresh(void) { return fresh; }
const char *crash_last(void) { return last[0] ? last : NULL; }
