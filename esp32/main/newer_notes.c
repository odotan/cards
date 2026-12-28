#include "newer.h"
#include "release.h"
#include "version.h"
#include "boardver.h"
#include "esp_ota_ops.h"
/* What is noted of a new version from one start to the next. The notes are in the settings, so both programs of the small Jonemo go by the same ones (newer.h) */
/* Taken twice and still not the one that runs: it doesn't start on this puck, so it isn't taken by itself again. The next version is */
bool newer_left(const char *v) { return setting_int("upd_tried", 0) == (int)release_number(v) && setting_int("upd_times", 0) >= 2; }
/* It runs well, so it stays. That is written down once, and then known at once at every later start: Jonemo has no battery, and the power may go in the first seconds of any of them */
bool newer_proven(void) { return setting_int("ver_ok", 0) == (int)release_number(PUCK_VERSION); }
void newer_started(void) {
    const int n = (int)release_number(PUCK_VERSION); esp_ota_mark_app_valid_cancel_rollback(); if (setting_int("ver_ok", 0) != n) setting_save_int("ver_ok", n); if (setting_int("upd_ready", 0)) setting_save_int("upd_ready", 0);
    if (setting_int("upd_tried", 0) != n) return; setting_save_int("upd_counts", 0); setting_save_int("upd_count", setting_int("upd_said", 0) == n ? 0 : n); setting_save_int("upd_times", 0); setting_save_int("upd_tried", 0);
}
