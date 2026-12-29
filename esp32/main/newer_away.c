#include "newer.h"
#include "release.h"
#include "version.h"
#include "boardver.h"
#include <string.h>
#include <stdio.h>
#include "esp_ota_ops.h"
#include "esp_system.h"
/* newer.h for the small Jonemo's main program: it only knows what the updater noted, and goes there for the rest */
const char *newer_have(void) { return PUCK_VERSION; }
const newer_t *newer(void) {
    static newer_t st; static bool read; if (read) return &st; read = true; st.state = (newer_state)setting_int("away_st", NEWER_IDLE); const int n = setting_int("away_ver", 0);
    if (n) release_words(n, st.version, sizeof st.version); if (st.state == NEWER_FOUND && !release_newer(st.version, PUCK_VERSION)) st.state = NEWER_LATEST; return &st;
}
bool newer_away(int what) {
    const esp_partition_t *const p = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_1, NULL); esp_ota_mark_app_valid_cancel_rollback(); setting_save_int("away", what); setting_save_int("away_st", NEWER_IDLE);
    if (!p || esp_ota_set_boot_partition(p) != ESP_OK) return false; esp_restart(); return true;
}
bool newer_busy(void) { return false; }
bool newer_online(void) { return false; }
void newer_stop(void) {}
bool newer_start(newer_how how) { return newer_away(how == NEWER_SUMS ? AWAY_SUMS : AWAY_GLANCE); }
bool newer_switch(void) { return false; }
