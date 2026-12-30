#include "newer.h"
#include "words_data.h"
#include "net.h"
#include "release.h"
#include "clock.h"
#include "version.h"
#include "boardver.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_ota_ops.h"
#include "esp_app_desc.h"
#include "esp_system.h"
#include "esp_log.h"
#include "sha2.h"
#include "amounts.h"
#if CONFIG_IDF_TARGET_ESP32S3
#include "speech_get.h"
#endif
#define TAG "newer"
#ifndef NEWER_AT
#define NEWER_AT "https://raw.githubusercontent.com/ODOTAN/cards/main/esp32/release/"   /* straight from main: the signature is there at once, and not only once the site is built again */
#endif
#ifndef COUNT_AT
#define COUNT_AT "https://count.jonemo.com/updated"         /* install-counter/worker.js in the web app's folder */
#endif
#define COUNT_TRIES 10
#define KEPT_S 20                                           /* longer than the last countdown (ui.c) */
#define SAYS_MS 2000                                        /* that it restarts is on the screen at least so long */
#if UPDATER
#define APP_AT RELEASE_APP_SMALL                            /* before it is what only a cable writes */
#else
#define APP_AT RELEASE_APP_BIG
#endif
#define CORE (portNUM_PROCESSORS - 1)

static newer_t st;
static volatile bool stop, busy, sums; static volatile int next; static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;   /* sums: it is there for the addresses; next: what comes right after that, 1 more than newer_how */
#if UPDATER
#define SUMS_WAIT_MS 0
#else
#define SUMS_WAIT_MS 15000                                  /* so long the line stays for one more address */
#endif
static const esp_partition_t *slot;
#if UPDATER
const newer_t *newer(void) {                                /* it begins with what the main program knew */
    static bool read; if (read) return &st; read = true; st.held = newer_dirty(); const int n = setting_int("away_ver", 0); if (n) release_words(n, st.version, sizeof st.version); return &st;
}
#else
const newer_t *newer(void) { return &st; }
#endif
bool newer_busy(void) { return busy && (!sums || next); }
bool newer_online(void) { return busy; }
static void tried(int n) { setting_save_int("upd_times", setting_int("upd_tried", 0) == n ? setting_int("upd_times", 0) + 1 : 1); setting_save_int("upd_tried", n); }
#if UPDATER
static const esp_partition_t *main_at(void) { return esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_0, NULL); }
bool newer_dirty(void) { return setting_int("upd_dirty", 0); }
void newer_dirt(bool on) { if (newer_dirty() != on) setting_save_int("upd_dirty", on); }
const char *newer_have(void) { static esp_app_desc_t d; if (newer_dirty() || esp_ota_get_partition_description(main_at(), &d) != ESP_OK) return "0.0.0"; return d.version; }
bool newer_whole(void) { const int n = (int)release_number(newer_have()); return n && (setting_int("ver_ok", 0) == n || setting_int("upd_tried", 0) != n || setting_int("upd_times", 0) < 2); }
void newer_home(bool dark) {
    const int n = (int)release_number(newer_have()); if (!n) esp_restart(); if (setting_int("ver_ok", 0) != n) tried(n);   /* it has yet to show that it starts */
    setting_save_int("away_st", dark || st.state == NEWER_LATEST ? st.state : NEWER_IDLE); setting_save_int("away_ver", (int)release_number(st.version)); setting_save_int("away_dark", dark); if (esp_ota_set_boot_partition(main_at()) != ESP_OK) newer_dirt(true); esp_restart();
}
#else
const char *newer_have(void) { return PUCK_VERSION; }
#endif
void newer_stop(void) { if (st.held) return; next = 0; stop = true; }

static esp_err_t on_http(esp_http_client_event_t *e) { if (e->event_id == HTTP_EVENT_ON_HEADER && !strcasecmp(e->header_key, "Date")) clock_set_http(e->header_value); return ESP_OK; }   /* the right time comes with it */
static esp_http_client_handle_t get(const char *file, int from) {
    char u[128]; snprintf(u, sizeof u, NEWER_AT "%s", file);
    const esp_http_client_config_t c = { .url = u, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = 15000, .buffer_size = 2048, .user_agent = "Jonemo", .disable_auto_redirect = true, .event_handler = on_http };
    esp_http_client_handle_t h = esp_http_client_init(&c); if (!h) return NULL; if (from) { char r[32]; snprintf(r, sizeof r, "bytes=%d-", from); esp_http_client_set_header(h, "Range", r); }
    if (esp_http_client_open(h, 0) != ESP_OK) { esp_http_client_cleanup(h); return NULL; } return h;
}
static void end(esp_http_client_handle_t h) { esp_http_client_close(h); esp_http_client_cleanup(h); }

/* When a version was signed goes with it and stays here, by its number: the one that runs ("sign_ver", "sign_at") and the one that was loaded last, which may never be put on ("sign_ver2", "sign_at2").
   One that came another way, by cable or as a file, learns its own at the first look over Wi-Fi */
static void signed_note(const release_t *r, bool runs) {
    const int64_t at = release_when(r); const int n = (int)release_number(r->version); if (!at || !n || at > INT32_MAX) return;
    const int mine = (int)release_number(newer_have()); if (setting_int("sign_ver2", 0) == mine && setting_int("sign_ver", 0) != mine) { setting_save_int("sign_at", setting_int("sign_at2", 0)); setting_save_int("sign_ver", mine); }
    const char *const v = runs ? "sign_ver" : "sign_ver2", *const t = runs ? "sign_at" : "sign_at2"; if (setting_int(v, 0) == n && setting_int(t, 0) == (int)at) return; setting_save_int(v, 0); setting_save_int(t, (int)at); setting_save_int(v, n);   /* the number last: a power cut in between leaves none, never a wrong one */
}
int64_t newer_signed(void) { const int n = (int)release_number(newer_have()); return !n ? 0 : setting_int("sign_ver", 0) == n ? setting_int("sign_at", 0) : setting_int("sign_ver2", 0) == n ? setting_int("sign_at2", 0) : 0; }

static const char *look(release_t *r) {                     /* NULL: it is known now; else what went wrong, for the screen */
    esp_http_client_handle_t h = get("latest-" RELEASE_BOARD ".json", 0); if (!h) return W_UPDATE_GITHUB_DID_NOT_ANSWER; char b[1024]; int n = 0, k; esp_http_client_fetch_headers(h);
    if (esp_http_client_get_status_code(h) == 200) while (n < (int)sizeof b - 1 && (k = esp_http_client_read(h, b + n, sizeof b - 1 - n)) > 0) n += k; end(h); b[n] = 0;
    return !n ? W_UPDATE_GITHUB_DID_NOT_ANSWER : release_read(b, r) ? NULL : W_UPDATE_GITHUB_GAVE_ANSWER_JONEMO_DOES;
}
static const char *load(const release_t *r) {
    enum { CAP = 4096 }; uint8_t *b = malloc(CAP); const char *bad = NULL; esp_ota_handle_t ota = 0; esp_http_client_handle_t h = NULL; SHA256_CTX sha; sha256_Init(&sha); int at = 0, total = 0, tries = 0; bool open = false;
    slot = esp_ota_get_next_update_partition(NULL); if (!b || !slot) { free(b); return W_UPDATE_THERE_NO_ROOM_NEW_VERSION; }
    const int number = (int)release_number(r->version); esp_app_desc_t had;   /* loaded and checked once, and then it was called off: it lies there still */
    if (setting_int("upd_ready", 0) == number && esp_ota_get_partition_description(slot, &had) == ESP_OK && !strncmp(had.version, r->version, sizeof had.version)) { free(b); return NULL; } if (setting_int("upd_ready", 0)) setting_save_int("upd_ready", 0);
    while (!bad && (!total || at < total)) {
        if (stop) { bad = W_UPDATE_STOPPED; break; }
        if (!h) {                                           /* from the start, or on from where the line broke */
            if (tries++ >= (st.held ? 24 : 6)) { bad = W_UPDATE_CONNECTION_DROPPED_TOO_OFTEN; break; } if (tries > 1) vTaskDelay(pdMS_TO_TICKS(1500)); if (tries > 3 && tries % 4 == 0) { net_off(); net_join(NULL, NULL, 20000); } if (!(h = get(r->file, at))) continue;
            const int64_t len = esp_http_client_fetch_headers(h); const int code = esp_http_client_get_status_code(h); if (code != (at ? 206 : 200) || len <= 0) { end(h); h = NULL; if (code == 404) bad = W_UPDATE_NEW_VERSION_NOT_THERE_YET; continue; }
            if (!total) { total = (int)len; if (len <= APP_AT + 0x1000 || len > APP_AT + (int64_t)slot->size) { bad = W_UPDATE_NEW_VERSION_HAS_WRONG_SIZE; break; } st.total = total; } else if (at + len != total) { bad = W_UPDATE_NEW_VERSION_CHANGED_WAY; break; }
        }
        const int page = CAP - at % CAP; int n = 0, k = 1; while (n < page && at + n < total && (k = esp_http_client_read(h, (char *)b + n, page - n)) > 0) n += k;   /* whole pages: the flash is written in those, and the program starts on one */
        if (k <= 0) { end(h); h = NULL; } if (!n) continue; if (n > 0 && k > 0) tries = tries > 1 ? 1 : tries;
        sha256_Update(&sha, b, n); const int skip = at < APP_AT ? (APP_AT - at < n ? APP_AT - at : n) : 0;
        if (n > skip) {
            if (!open) {                                    /* the first piece of the program itself: is it a puck's, and the version that was signed? */
                const esp_app_desc_t *d = (const esp_app_desc_t *)(b + skip + 32); if (n - skip < 32 + (int)sizeof *d || d->magic_word != ESP_APP_DESC_MAGIC_WORD || strncmp(d->project_name, "puck", sizeof d->project_name) || strncmp(d->version, r->version, sizeof d->version)) { bad = W_UPDATE_NOT_VERSION_SAYS; break; }
#if UPDATER
                newer_dirt(true); st.held = true; if (stop) { newer_dirt(false); st.held = false; bad = W_UPDATE_STOPPED; break; }
#endif
                if (esp_ota_begin(slot, OTA_WITH_SEQUENTIAL_WRITES, &ota) != ESP_OK) { bad = W_UPDATE_JONEMO_COULD_NOT_WRITE; break; } open = true;
            }
            if (esp_ota_write(ota, b + skip, n - skip) != ESP_OK) { bad = W_UPDATE_JONEMO_COULD_NOT_WRITE; break; }
        }
        at += n; st.got = at; vTaskDelay(1);                /* the screen gets its turn */
    }
    if (h) end(h); free(b); uint8_t sum[32]; sha256_Final(&sha, sum); if (!bad && memcmp(sum, r->sha, 32)) bad = W_UPDATE_NEW_VERSION_DID_NOT_ARRIVE;
    if (bad) { if (open) esp_ota_abort(ota); return bad; } if (esp_ota_end(ota) != ESP_OK) return W_UPDATE_NEW_VERSION_FAILED_CHECK; setting_save_int("upd_ready", number);
#if UPDATER
    newer_dirt(false);
#endif
    return NULL;
}
const char *newer_fetch(const char *file, int size, int piece, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg) {
    uint8_t *b = malloc(piece); if (!b) return W_COMMON_NOT_ENOUGH_MEMORY; const char *bad = NULL; esp_http_client_handle_t h = NULL; int at = 0, have = 0, tries = 0;
    while (!bad && at < size) {
        if (stop) { bad = W_UPDATE_STOPPED; break; }
        if (!h) {                                           /* from the start, or on from where the line broke */
            if (tries++ >= 8) { bad = W_UPDATE_CONNECTION_DROPPED_TOO_OFTEN; break; } if (tries > 1) vTaskDelay(pdMS_TO_TICKS(1500)); if (!(h = get(file, at + have))) continue;
            const int64_t len = esp_http_client_fetch_headers(h); const int code = esp_http_client_get_status_code(h); if (code != (at + have ? 206 : 200) || len + at + have != size) { end(h); h = NULL; if (code == 404 || code == 200 || code == 206) bad = W_SPEECH_NOT_THERE; continue; }
        }
        const int want = size - at < piece ? size - at : piece, k = esp_http_client_read(h, (char *)b + have, want - have); if (k <= 0) { end(h); h = NULL; continue; } have += k; if (have < want) continue;
        if (!take(b, at, have, arg)) { bad = W_UPDATE_JONEMO_COULD_NOT_WRITE; break; } at += have; have = 0; tries = 1; vTaskDelay(1);
    }
    if (h) end(h); free(b); return bad;
}
/* One more on the count of updates: the version's number and big or small, nothing about this puck or whose it is. Told right before the restart into it, when it is written, checked and next to start,
   since a puck that holds a wallet may stay off the Wi-Fi afterwards. The update waits 3 s for it at most. Only when the counter surely didn't count it (it may not know a version of a minute ago yet) is it
   told again after the restart, while the Wi-Fi is on anyway to look for a new version, ten times at most. Once for each version: a call that got no answer may have been counted, so it isn't made again */
static bool told(const char *version, int ms) {             /* false: surely not counted */
    char says[64]; const int len = snprintf(says, sizeof says, "{\"version\":\"%s\",\"board\":\"" RELEASE_BOARD "\"}", version); int code = 0; bool away = false;
    const esp_http_client_config_t c = { .url = COUNT_AT, .method = HTTP_METHOD_POST, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = ms, .user_agent = "Jonemo", .disable_auto_redirect = true };
    esp_http_client_handle_t h = esp_http_client_init(&c); if (!h) return false; esp_http_client_set_header(h, "Content-Type", "application/json");
    if (esp_http_client_open(h, len) == ESP_OK) { away = esp_http_client_write(h, says, len) == len; if (away && esp_http_client_fetch_headers(h) >= 0) code = esp_http_client_get_status_code(h); }
    end(h); ESP_LOGI(TAG, "count %s: %d", version, code); return code == 204 || (away && code <= 0);
}
static void count(void) {                                   /* after the restart: what is left to tell. Noted as told first, so that a power cut can't make it two */
    const int n = (int)release_number(newer_have()); if (!n || setting_int("upd_count", 0) != n) return; const int tries = setting_int("upd_counts", 0) + 1; setting_save_int("upd_counts", tries);
    setting_save_int("upd_count", 0); if (!told(newer_have(), 5000) && tries < COUNT_TRIES) setting_save_int("upd_count", n);
}
/* The Wi-Fi stays on for a little while a version that is ready waits for its start, so that the count can go out with it */
static volatile enum { LINE_OFF, LINE_KEPT, LINE_TELL } line;
static void keep_line(const char *version) {
    const int n = (int)release_number(version); if (setting_int("upd_said", 0) == n) return; line = LINE_KEPT; st.state = NEWER_READY; for (int i = 0; i < KEPT_S * 20 && line == LINE_KEPT && !stop; i++) vTaskDelay(pdMS_TO_TICKS(50));
    if (line == LINE_TELL) { setting_save_int("upd_said", n); if (!told(version, 2500)) setting_save_int("upd_said", 0); } line = LINE_OFF;
}
static void look_up(newer_how how) {
    const char *bad = NULL; static release_t r; newer_state to = NEWER_FAILED; const net_result j = net_join(NULL, NULL, 20000);
    if (j != NET_JOINED) bad = j == NET_WRONG_PASSWORD ? W_UPDATE_WI_FIS_PASSWORD_HAS_CHANGED : j == NET_NO_SUCH ? W_UPDATE_WI_FI_NOT_REACH : W_UPDATE_WI_FI_DID_NOT_ANSWER;
    else if (!(bad = look(&r))) {
        strlcpy(st.version, r.version, sizeof st.version);
        if (!strcmp(r.version, newer_have()) && release_ours(&r)) signed_note(&r, true);
        if (release_number(newer_have()) && !release_newer(r.version, newer_have())) to = NEWER_LATEST;   /* 0.0.0: there is none, so any is taken */
        else if (!release_ours(&r)) { if (release_key_there() && r.no_sig) { to = NEWER_SOON; strlcpy(st.msg, W_UPDATE_ALMOST_READY_TRY_AGAIN_MINUTE, sizeof st.msg); } else if (release_key_there()) bad = W_UPDATE_NEW_VERSION_NOT_SIGNED_BY_US; else to = NEWER_FOUND; }
        else if (how == NEWER_LOOK) to = NEWER_FOUND; else { st.state = NEWER_LOADING; if (!(bad = load(&r))) { to = NEWER_READY; signed_note(&r, false); } }
    }
    if (j == NET_JOINED && !stop && to != NEWER_READY) amounts_ask(&stop, 0); if (!bad && !stop) { count(); if (to == NEWER_READY) keep_line(r.version); } net_off(); if (bad) strlcpy(st.msg, bad, sizeof st.msg); ESP_LOGI(TAG, "%s %s, %d of %d", st.version, bad ? bad : "ok", st.got, st.total); st.state = stop && to != NEWER_READY ? NEWER_IDLE : to;
}
static void task(void *arg) {
    newer_how how = (newer_how)(intptr_t)arg; if (how == NEWER_SUMS) { if (net_join(NULL, NULL, 20000) == NET_JOINED) amounts_ask(&stop, SUMS_WAIT_MS); else amounts_drop(); net_off(); }
#if CONFIG_IDF_TARGET_ESP32S3
    else if (how == NEWER_SPEECH) { if (net_join(NULL, NULL, 20000) == NET_JOINED) speech_line(&stop); else speech_no_line(W_UPDATE_WI_FI_NOT_REACH); net_off(); }
#endif
    else look_up(how);
    portENTER_CRITICAL(&mux); const int n = next; next = 0; sums = false; if (!n) busy = false; else stop = false; portEXIT_CRITICAL(&mux); if (n) { look_up((newer_how)(n - 1)); busy = false; } vTaskDelete(NULL);
}
static void fresh(void) {                                   /* the screen goes on naming the version while it is looked up once more */
    char known[sizeof st.version]; strlcpy(known, st.version, sizeof known); const bool held = st.held; memset(&st, 0, sizeof st); st.held = held; strlcpy(st.version, known, sizeof st.version); st.state = NEWER_LOOKING;
}
bool newer_start(newer_how how) {
    if (how >= NEWER_SUMS) { if (busy) return how == NEWER_SUMS && sums; sums = true; } else if (busy) { portENTER_CRITICAL(&mux); const bool after = busy && sums; if (after) { next = how + 1; stop = true; } portEXIT_CRITICAL(&mux); if (after) fresh(); return after; }   /* what goes on for the addresses ends first */
    else if (st.state == NEWER_READY) { if (how != NEWER_LOOK) return true; } if (how < NEWER_SUMS) fresh();
    stop = false; busy = true;
    if (xTaskCreatePinnedToCore(task, "newer", 12288, (void *)(intptr_t)how, 1, NULL, CORE) == pdPASS) return true; busy = sums = false; if (how < NEWER_SUMS) st.state = NEWER_IDLE; return false;
}
static void leave(void *arg) {
    const TickType_t t0 = xTaskGetTickCount(); if (esp_ota_set_boot_partition(slot) == ESP_OK) { if (line == LINE_KEPT) { line = LINE_TELL; for (int i = 0; i < 60 && line == LINE_TELL; i++) vTaskDelay(pdMS_TO_TICKS(50)); } while (xTaskGetTickCount() - t0 < pdMS_TO_TICKS(SAYS_MS)) vTaskDelay(pdMS_TO_TICKS(50)); esp_restart(); }
    strlcpy(st.msg, W_UPDATE_JONEMO_COULD_NOT_CHANGE_OVER, sizeof st.msg); st.state = NEWER_FAILED; vTaskDelete(NULL);
}
bool newer_switch(void) {
    if (st.state != NEWER_READY || !slot) return false; tried((int)release_number(st.version));
    return xTaskCreatePinnedToCore(leave, "leave", 8192, NULL, 1, NULL, CORE) == pdPASS;
}
