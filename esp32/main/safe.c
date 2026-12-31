#include "safe.h"
#include <stdio.h>
#include <string.h>
#include "boardver.h"
#include "crash.h"
#include "release.h"
#include "settings_defaults.h"
#include "version.h"
#include "esp_app_desc.h"
#include "esp_image_format.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_partition.h"
#include "esp_system.h"
#define CALM_MS 600000                                      /* so long without a crash, and the count begins anew */
#define HOUR_MS 3600000
#define LATELY_H 24                                         /* a version that has run for so many hours isn't to blame any more */
/* Which way the seeds and the PIN are written in the flash. A version that writes them another way counts one up: the one before it couldn't read them, so there is no going back to it */
#define KEEPS_FORM 1
/* In the settings: "falls" the crashes in a row; "run_of" the version they are counted for, "run_h" the hours it has run, "run_only" whether it changed that form; "back_from" the version that was left, "back_told" that somebody saw it */
static bool asks; static int falls, hours; static uint32_t hour;
static int own(void) { return (int)release_number(PUCK_VERSION); }
static void keep(const char *key, int v) { if (setting_int(key, 0) != v) setting_save_int(key, v); }

#if !CONFIG_PUCK_AWAY && !UPDATER                          /* on the small one the other program is the one that updates */
static const esp_partition_t *before(int *number) {         /* the version before this one, if it is there whole */
    if (hours >= LATELY_H || setting_int("run_only", 0) || setting_int("back_from", 0) == own()) return NULL;   /* the last: it was left once already and is here again, so the one before was no better */
    const esp_partition_t *const p = esp_ota_get_next_update_partition(NULL); esp_app_desc_t d; if (!p || p == esp_ota_get_running_partition() || esp_ota_get_partition_description(p, &d) != ESP_OK) return NULL;
    d.version[sizeof d.version - 1] = 0; if (strncmp(d.project_name, "puck", sizeof d.project_name) || !(*number = (int)release_number(d.version)) || !release_newer(PUCK_VERSION, d.version)) return NULL;
    esp_image_metadata_t m; const esp_partition_pos_t at = { p->address, p->size }; return esp_image_verify(ESP_IMAGE_VERIFY_SILENT, &at, &m) == ESP_OK ? p : NULL;
}
static void go_back(void) {
    int to; const esp_partition_t *const p = before(&to); if (!p) return; const int n = own();
    /* The keys of newer_notes.c too, which every older version goes by: it runs well, as it did before, and this one was tried often enough and is passed over */
    keep("upd_tried", n); keep("upd_times", 2); keep("upd_skip", n); keep("upd_ready", 0); keep("ver_ok", to); keep("back_told", 0); keep("back_from", n);
    keep("falls", 0); keep("run_of", 0); ESP_LOGW("safe", "%s crashed %d times: back", PUCK_VERSION, falls); if (esp_ota_set_boot_partition(p) == ESP_OK) esp_restart(); keep("falls", falls); keep("run_of", n);
}
#else
static void go_back(void) {}
#endif

void safe_start(void) {
    const int n = own(); const bool fell = crash_was(); falls = setting_int("falls", 0); hours = setting_int("run_h", 0);
    if (setting_int("run_of", 0) != n) {
        const bool again = fell && setting_int("back_from", 0) == n;   /* the version it had gone back to stopped before it was kept, so the chip came here by itself */
        falls = again ? SAFE_FALLS : 0; hours = 0; if (!again && setting_int("back_from", 0) == n) keep("back_from", 0);   /* put on again by hand: a new chance */
        const int form = setting_int("seed_form", 1); keep("run_only", form != KEEPS_FORM); keep("seed_form", KEEPS_FORM); keep("falls", falls); keep("run_h", 0); keep("run_of", n);
    } else if (fell) keep("falls", ++falls);
    if (setting_int("back_from", 0) > n && setting_int("ver_ok", 0) == n) esp_ota_mark_app_valid_cancel_rollback();   /* it ran well before, so it stays from its first moment on: otherwise a crash now would lead to the one that was just left */
    if (falls < SAFE_FALLS) return;
    go_back(); asks = true; settings_plain(true);
}
int safe_asks(void) { return asks ? falls : 0; }
void safe_poll(uint32_t up_ms) {
    if (asks) return; if (falls && up_ms > CALM_MS) keep("falls", falls = 0);
    if (up_ms / HOUR_MS > hour) { hour = up_ms / HOUR_MS; if (hours < LATELY_H) keep("run_h", ++hours); }
}
int safe_left(void) { const int v = setting_int("back_from", 0); return v > own() && !setting_int("back_told", 0) ? v : 0; }
void safe_told(void) { keep("back_told", 1); }
void safe_answer(bool reset) {
    static const char *const gone[] = { SET_RESETS, "bright", "paln" }; settings_plain(false);
    if (reset) { for (size_t i = 0; i < sizeof gone / sizeof *gone; i++) setting_erase(gone[i]); for (int i = 0; i < 18; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", i); setting_erase(k); } }
    keep("falls", reset ? 0 : SAFE_FALLS - 1); esp_restart();   /* not now: the next crash asks again */
}
