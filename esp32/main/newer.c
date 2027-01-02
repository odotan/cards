#include "newer.h"
#include "esp_attr.h"
#include "speech_place.h"
#include "words_data.h"
#include "net.h"
#include "release.h"
#include "clock.h"
#include "version.h"
#include "boardver.h"
#include "crash.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_image_format.h"
#include "esp_ota_ops.h"
#include "esp_partition.h"
#include "esp_timer.h"
#include "esp_app_desc.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_log.h"
#include "sha2.h"
#include "amounts.h"
#include "boards.h"
#include "pinwork.h"
#if CONFIG_IDF_TARGET_ESP32S3
#include "speech_get.h"
#include "sender.h"
#endif
#define TAG "newer"
#ifndef NEWER_AT
#define NEWER_AT "https://raw.githubusercontent.com/ODOTAN/cards/device-files/"   /* a branch with only the newest files (.github/workflows/sign-puck.yml), not main, where each one would stay in the history for good. Up to 1.1.667 it was main */
#define KEPT_AT "https://github.com/ODOTAN/cards/releases/download/"   /* every version for good, each as a release of its own: so it is to be had there even when a newer one is out */
#endif
#ifndef COUNT_AT
#define CRASH_AT "https://install.jonemo.com/crashed"
#define COUNT_AT "https://install.jonemo.com/updated"        /* install-counter/worker.js in the web app's folder */
#endif
#define COUNT_TRIES 10
#define KEPT_S 20                                           /* longer than the last countdown (ui.c) */
#define SAYS_MS 2000                                        /* that it restarts is on the screen at least so long */
#if UPDATER
#define APP_AT RELEASE_APP_SMALL                            /* before it is what only a cable writes */
#define TRIES 24                                            /* the version before is gone by then */
#else
#define TRIES 12
#define APP_AT RELEASE_APP_WHOLE
#endif
#if UPDATER                                                 /* there the version before is gone once writing begins */
#define COPY_BAD W_UPDATE_NEW_VERSION_FAILED_CHECK
#define SWAP_BAD W_UPDATE_JONEMO_COULD_NOT_CHANGE_OVER
#else
#define COPY_BAD W_UPDATE_COPY_NOT_GOOD
#define SWAP_BAD W_UPDATE_SWAP_FAILED
#endif
#define CORE (portNUM_PROCESSORS - 1)
#define BLOCK 0x10000                                       /* what the flash clears in one go, in little more time than a sixteenth of it */
#define CHUNK 0x80000
#define QUIET_MS 120
#if ROOMY
#define OUTSIDE(n) heap_caps_malloc(n, OUTSIDE_MEM)
#else
#define OUTSIDE(n) NULL
#define big_room_give(p) ((void)(p))
#define big_room_asked() false
#endif

static newer_t st;
static volatile bool stop, busy, sums; static volatile int next; static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;   /* sums: it is there for the addresses; next: what comes right after that, 1 more than newer_how */
#if UPDATER
#define SUMS_WAIT_MS 0
#else
#define SUMS_WAIT_MS 15000                                  /* so long the line stays for one more address */
#endif
static const esp_partition_t *slot;
/* For whoever has to find out why a version didn't come or wasn't changed over to: under the reason stand the Wi-Fi's strength (dBm, without its minus), the least of the chip's own memory that was ever free and its
   largest free piece now, KB, the piece of outside memory the file went through, KB, how often the line was opened, what stopped it last (1: it didn't open, 2: another answer, 3: nothing more came, 4: the Wi-Fi, with the number of its reason, 9: no memory for the task that changes over) with its number,
   and what the change over answered */
static struct { int dbm, room_kb, opens, what, n; } dg;
static void dg_line(void) { wifi_ap_record_t ap; if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) dg.dbm = -ap.rssi; }
void newer_code(char *to, int n, int err) {
    snprintf(to, n, "%d.%d.%d.%d.%d.%d-%d.%X", dg.dbm, (int)(heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024), (int)(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL) / 1024), dg.room_kb, dg.opens, dg.what, dg.n, (unsigned)err & 0xFFFF);
}
static void say_why(const char *bad, int err) { const int k = snprintf(st.msg, sizeof st.msg, "%s\n", bad); if (k > 0 && k < (int)sizeof st.msg) newer_code(st.msg + k, (int)sizeof st.msg - k, err); }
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
static bool far_off(const char *file) { return !strncmp(file, "https://", 8); }   /* a whole address, of a release; else a file where NEWER_AT leads */
static esp_http_client_handle_t get(const char *file, int from, int to) {   /* to: 0, all of it from from on; else the bytes before to only */
    char u[192]; snprintf(u, sizeof u, "%s%s", far_off(file) ? "" : NEWER_AT, file);
    const esp_http_client_config_t c = { .url = u, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = 10000, .buffer_size = 4096, .buffer_size_tx = far_off(file) ? 4096 : 0, .user_agent = "Jonemo", .disable_auto_redirect = true, .event_handler = on_http };   /* tx: the address that a release leads on to has about a thousand letters */
    esp_http_client_handle_t h = esp_http_client_init(&c); if (!h) return NULL; if (from || to) { char r[40]; if (to) snprintf(r, sizeof r, "bytes=%d-%d", from, to - 1); else snprintf(r, sizeof r, "bytes=%d-", from); esp_http_client_set_header(h, "Range", r); }
    if (esp_http_client_open(h, 0) != ESP_OK) { esp_http_client_cleanup(h); return NULL; } return h;
}
static void end(esp_http_client_handle_t h) { esp_http_client_close(h); esp_http_client_cleanup(h); }
/* What the server answers: how long the file is. GitHub keeps the file of a release somewhere else and says where; only there is it followed, only over https, and what comes is checked like any other: our signature, and its sum */
static int64_t answer(esp_http_client_handle_t h, bool far) {
    int64_t len = esp_http_client_fetch_headers(h);
    for (int hops = 0; far && hops < 3; hops++) { const int code = esp_http_client_get_status_code(h); if (code != 301 && code != 302 && code != 303 && code != 307 && code != 308) break;
        if (esp_http_client_set_redirection(h) != ESP_OK || esp_http_client_get_transport_type(h) != HTTP_TRANSPORT_OVER_SSL) return -1; esp_http_client_close(h); if (esp_http_client_open(h, 0) != ESP_OK) return -1; len = esp_http_client_fetch_headers(h); }
    return len;
}

/* When a version was signed goes with it and stays here, by its number: the one that runs ("sign_ver", "sign_at") and the one that was loaded last, which may never be put on ("sign_ver2", "sign_at2").
   One that came another way, by cable or as a file, learns its own at the first look over Wi-Fi */
static void signed_note(const release_t *r, bool runs) {
    const int64_t at = release_when(r); const int n = (int)release_number(r->version); if (!at || !n || at > INT32_MAX) return;
    const int mine = (int)release_number(newer_have()); if (setting_int("sign_ver2", 0) == mine && setting_int("sign_ver", 0) != mine) { setting_save_int("sign_at", setting_int("sign_at2", 0)); setting_save_int("sign_ver", mine); }
    const char *const v = runs ? "sign_ver" : "sign_ver2", *const t = runs ? "sign_at" : "sign_at2"; if (setting_int(v, 0) == n && setting_int(t, 0) == (int)at) return; setting_save_int(v, 0); setting_save_int(t, (int)at); setting_save_int(v, n);   /* the number last: a power cut in between leaves none, never a wrong one */
}
int64_t newer_signed(void) { const int n = (int)release_number(newer_have()); return !n ? 0 : setting_int("sign_ver", 0) == n ? setting_int("sign_at", 0) : setting_int("sign_ver2", 0) == n ? setting_int("sign_at2", 0) : 0; }

static int64_t st_when; int64_t newer_when(void) { return st.version[0] ? st_when : 0; }

/* Why it isn't on the Wi-Fi, for the screen; NULL: it is. One whose radio didn't start says at which step, and how much memory there was */
static const char *off_line(net_result j) {
    static EXT_RAM_BSS_ATTR char b[200]; if (j == NET_JOINED) return NULL; if (j == NET_NOT_ON) { snprintf(b, sizeof b, "%s.\n%s", W_WIFI_WI_FI_DID_NOT_START, net_fault() ? net_fault() : W_WIFI_UNPLUG_PUCK_PLUG_AGAIN_TRY); return b; }
    dg.what = 4; dg.n = net_why(); return j == NET_WRONG_PASSWORD ? W_UPDATE_WI_FIS_PASSWORD_HAS_CHANGED : j == NET_NO_SUCH ? W_UPDATE_WI_FI_NOT_REACH : j == NET_NO_ADDRESS ? W_UPDATE_WI_FI_GAVE_NO_ADDRESS : W_UPDATE_WI_FI_DID_NOT_ANSWER;
}
static const char *look(release_t *r) {                     /* NULL: it is known now; else what went wrong, for the screen */
    char b[1024]; int n = 0, k;
    for (int t = 0; t < 3 && !n && !stop; t++) {            /* a line that doesn't open at once is tried again before anybody is told */
        if (t) vTaskDelay(pdMS_TO_TICKS(1200)); esp_http_client_handle_t h = get("latest-" RELEASE_BOARD ".json", 0, 0); dg.opens++; if (!h) { dg.what = 1; dg.n = errno; dg_line(); continue; } esp_http_client_fetch_headers(h); dg.what = 2; dg.n = esp_http_client_get_status_code(h); dg_line();
        if (esp_http_client_get_status_code(h) == 200) while (n < (int)sizeof b - 1 && (k = esp_http_client_read(h, b + n, sizeof b - 1 - n)) > 0) n += k; end(h);
    }
    b[n] = 0;
    return !n ? W_UPDATE_GITHUB_DID_NOT_ANSWER : release_read(b, r) ? NULL : W_UPDATE_GITHUB_GAVE_ANSWER_JONEMO_DOES;
}
/* How a file comes and goes into the flash. While a piece of flash is cleared or written nothing else runs on the chip, the Wi-Fi neither: whatever arrives just then is lost, and whoever sends it takes that for a bad line and
   slows down, more each time. So the two never go on together. A new version comes whole into the outside memory first, with the flash left alone; there it is checked against the signed sum, the line is closed, and only then
   is the other half of the flash cleared and written, 64 KB at a time. Until that moment the version that lies there stays as it was. It takes all of what is free, the PIN's memory too (pinwork.h): who needs that gets it back.
   Where there isn't that much, or for the speech files, they take turns: half a megabyte, asked for as just those bytes, so that the line is closed when they are here; then that is cleared for and written; then the next on a new line.
   Where the time goes is kept for Advanced: waiting for the line, clearing, writing */
static uint32_t took[NEWER_TIMES]; static int took_kb; static volatile int written;   /* written: how far it is in the flash, counted as got is */
int64_t newer_spent(newer_time k, int64_t since) { const int64_t t = esp_timer_get_time(); took[k] += (uint32_t)(t - since); return t; }
static void times_begin(void) { memset(took, 0, sizeof took); took_kb = 0; }
static void times_keep(void) {
    static const char *const KEY[NEWER_TIMES] = { "upd_ms_f", "upd_ms_c", "upd_ms_w" }; if (took_kb < 256) return; for (int k = 0; k < NEWER_TIMES; k++) setting_save_int(KEY[k], (int)(took[k] / 1000)); setting_save_int("upd_kb", took_kb);
    ESP_LOGI(TAG, "%d KB: %u ms fetching, %u clearing, %u writing", took_kb, (unsigned)(took[0] / 1000), (unsigned)(took[1] / 1000), (unsigned)(took[2] / 1000));
}
float newer_done(int got) {
    if (st.whole) return got;                               /* its two steps are shown one after the other, each by itself */
    float t[NEWER_TIMES]; if (took_kb >= 1024) for (int k = 0; k < NEWER_TIMES; k++) t[k] = (float)took[k]; else { static float was[NEWER_TIMES]; if (!was[0]) { was[0] = (float)setting_int("upd_ms_f", 0); was[1] = (float)setting_int("upd_ms_c", 0); was[2] = (float)setting_int("upd_ms_w", 0); if (was[0] < 1) { was[0] = 3; was[1] = was[2] = 1; } } memcpy(t, was, sizeof t); }   /* until enough has come, as it went the last time */
    const float comes = t[0] / (t[0] + t[1] + t[2]); const int put = written; return comes * got + (1 - comes) * (put < got ? put : got);
}
/* The room it comes through: parts of 64 KB, so that no large hole is needed, or without outside memory a page of the flash */
#define PARTS 64
#define LEFT_FREE (320 * 1024)                              /* so much stays free for the page and the line */
static struct { uint8_t *part[PARTS], *pin; int n, size, pins, held; } room; static bool gave_up;   /* pin: the PIN's memory, its first parts, so many pins, held of them not given back yet; gave_up: somebody needed that */
static void room_part_back(int i) { if (i >= room.n || !room.part[i]) return; if (i >= room.pins) free(room.part[i]); else if (!--room.held) { big_room_give(room.pin); room.pin = NULL; } room.part[i] = NULL; }
static void room_back(void) { for (int i = room.n - 1; i >= 0; i--) room_part_back(i); room.n = 0; }
static bool room_for(int bytes, bool whole) {
    const int want = (bytes + BLOCK - 1) / BLOCK; room.n = room.pins = room.held = 0; room.pin = NULL; room.size = BLOCK;
#if ROOMY
    if (whole && want <= PARTS) {
        if ((room.pin = big_room_take(0))) for (; room.n < want && room.n < BIG_ROOM / BLOCK; room.n++) room.part[room.n] = room.pin + room.n * BLOCK; room.pins = room.held = room.n;
        while (room.n < want && heap_caps_get_free_size(OUTSIDE_MEM) > LEFT_FREE + BLOCK && (room.part[room.n] = OUTSIDE(BLOCK))) room.n++;
        if (room.n == want) return true; room_back(); room.pins = 0;
    }
#endif
    while (room.n < want && room.n < CHUNK / BLOCK && (room.part[room.n] = OUTSIDE(BLOCK))) room.n++; if (!room.n && (room.part[0] = malloc(room.size = 4096))) room.n = 1; return false;
}
/* Bytes from to to of a file, to 0: all of it, size 0: not known before. take gets them in order, in pieces of a block of the flash (without outside memory, of a page of it), at counted from from. got: how far it is, counted on */
typedef struct {
    bool (*take)(const uint8_t *b, int at, int n, void *arg); void *arg; const char *(*sized)(int64_t size);   /* sized: says what is wrong with the size, or NULL */
    void (*seen)(const uint8_t *b, int n); const char *(*here)(void); bool whole;   /* whole: all of it into the memory first, if there is so much: then here says what is wrong with it, or NULL, before any of it is written; seen: each piece as it comes */
} pour_t;
static const char *pour(const char *file, int size, int from, int to, int most, const pour_t *o, volatile int *got) {
    bool all_in = to && room_for(to - from, o->whole), cut = false; const int base = got ? *got : 0; const char *bad = NULL; esp_http_client_handle_t h = NULL; int at = from, have = 0, tries = 0; written = base; gave_up = false;
    if (to && !room.n) return W_COMMON_NOT_ENOUGH_MEMORY; if (to) cut = !all_in && room.n >= 4;   /* cut: a line for each filling of the room; with a small one that would be too many lines */
    while (!bad && (!to || at < to)) {
        if (stop) { bad = W_UPDATE_STOPPED; break; } if (all_in && big_room_asked()) { gave_up = true; bad = W_UPDATE_STOPPED; break; } const int full = room.n * room.size; int64_t t0 = esp_timer_get_time();
        if (!h) {                                           /* from the start, or on from where the line broke */
            if (tries++ >= most) { bad = W_UPDATE_CONNECTION_DROPPED_TOO_OFTEN; break; } if (tries > 1) vTaskDelay(pdMS_TO_TICKS(1500)); if (tries > 2 && tries % 3 == 0) { net_off(); net_join(NULL, NULL, 20000); } const int on = at + have, end_ = cut && to ? (to - at < full ? to : at + full) : 0; dg.opens++; if (!on && tries > 1) st.again = tries - 1; if (!(h = get(file, on, end_))) { dg.what = 1; dg.n = errno; dg_line(); newer_spent(NEWER_FETCHING, t0); continue; }
            const int64_t len = answer(h, far_off(file)); const int code = esp_http_client_get_status_code(h); dg_line(); if (code != (on || end_ ? 206 : 200) || len <= 0) { dg.what = 2; dg.n = code; end(h); h = NULL; if (code == 404) bad = W_UPDATE_NEW_VERSION_NOT_THERE_YET; newer_spent(NEWER_FETCHING, t0); continue; }
            if (end_) { if (len != end_ - on) { bad = W_UPDATE_NEW_VERSION_CHANGED_WAY; break; } } else if (!size) { if (o->sized && (bad = o->sized(len))) break; size = (int)len; } else if (on + len != size) { bad = W_UPDATE_NEW_VERSION_CHANGED_WAY; break; }
            if (!to) { to = size; all_in = room_for(to - from, o->whole); if (!room.n) { bad = W_COMMON_NOT_ENOUGH_MEMORY; break; } cut = !all_in && room.n >= 4; } dg.room_kb = room.n * room.size / 1024; if (all_in) st.whole = true;
        }
        const int most_ = room.n * room.size, all = to - at < most_ ? to - at : most_, in = have % room.size; int left = all - have < room.size - in ? all - have : room.size - in; if (left > 16384) left = 16384;
        uint8_t *const b = room.part[have / room.size] + in; const int k = esp_http_client_read(h, (char *)b, left); if (k <= 0) { dg.what = 3; dg.n = k < 0 ? -k : errno; dg_line(); end(h); h = NULL; newer_spent(NEWER_FETCHING, t0); continue; }
        if (o->seen) o->seen(b, k); have += k; tries = 1; st.again = 0; if (got) *got = base + at - from + have; if (have < all) { newer_spent(NEWER_FETCHING, t0); vTaskDelay(1); continue; }   /* the screen gets its turn */
        if (at + have == to || cut) { end(h); h = NULL; tries = 0; } else if (room.size >= BLOCK || (at - from) % BLOCK == 0) vTaskDelay(pdMS_TO_TICKS(QUIET_MS)); newer_spent(NEWER_FETCHING, t0); if (all_in && o->here && (bad = o->here())) break; if (all_in) { st.writes = true; st.step = NEWER_NO_STEP; } else st.turns = true;
        for (int p = 0; p < have && !bad; p += room.size) { const int n = have - p < room.size ? have - p : room.size; if (stop) bad = W_UPDATE_STOPPED; else if (!o->take(room.part[p / room.size], at - from + p, n, o->arg)) bad = W_UPDATE_JONEMO_COULD_NOT_WRITE; written = st.put = base + at - from + p + n; if (all_in) room_part_back(p / room.size); vTaskDelay(1); } at += have; took_kb += have / 1024; have = 0;
    }
    if (h) end(h); room_back(); return bad;
}
/* A new version of Jonemo, into the slot that isn't running */
static struct { const release_t *r; SHA256_CTX sha, head; int seen, clear; bool proved; const char *bad; } into;
static void app_seen(const uint8_t *b, int n) {             /* head: the sum up to where the program begins, for what is read back out of the flash later */
    if (into.seen < APP_AT && into.seen + n >= APP_AT) { const int k = APP_AT - into.seen; sha256_Update(&into.sha, b, k); into.head = into.sha; into.seen += k; b += k; n -= k; } sha256_Update(&into.sha, b, n); into.seen += n;
}
static const char *app_here(void) { SHA256_CTX c = into.sha; uint8_t sum[32]; sha256_Final(&c, sum); return memcmp(sum, into.r->sha, 32) ? W_UPDATE_NEW_VERSION_DID_NOT_ARRIVE : NULL; }   /* is it the file that was signed? */
/* One step of its own on the page, and how it came out, each long enough to be read. firm: nothing stops it any more */
#define CHECKS_MS 1500
#define VALID_MS 1100
#define SEEN_MS 3000                                       /* a step's time counts from when the screen says that it shows it, and without that from here on: a screen that hangs holds nothing up */
static volatile uint8_t seen;
void newer_seen(newer_step k) { seen = k; }
static void (*shows)(void); static bool alone;              /* alone: on the screen's own task, which draws nothing by itself meanwhile */
void newer_shows(void (*f)(void)) { shows = f; }
static void stays(TickType_t since, int ms, bool firm) { while ((firm || !stop) && xTaskGetTickCount() - since < pdMS_TO_TICKS(ms)) { if (alone && shows) shows(); vTaskDelay(pdMS_TO_TICKS(alone ? 20 : 50)); } }
static TickType_t shown(newer_step k, bool firm) {          /* since when it can be read */
    const TickType_t t = xTaskGetTickCount(); while ((firm || !stop) && seen != k && xTaskGetTickCount() - t < pdMS_TO_TICKS(SEEN_MS)) { if (alone && shows) shows(); vTaskDelay(pdMS_TO_TICKS(10)); } return xTaskGetTickCount();
}
static bool step(newer_step now, bool (*does)(void), bool firm) {   /* each goes on only once the screen has shown it for its time */
    seen = NEWER_NO_STEP; st.step = now; const TickType_t t = shown(now, firm); const bool good = does(); stays(t, CHECKS_MS, firm); if (good && (firm || !stop)) { st.step = now + 1; stays(shown(now + 1, firm), VALID_MS, firm); } return good;
}
static bool app_ours(void) { return release_ours(into.r) && !app_here(); }   /* is the signature ours, and is this the file that it was made for? */
static const char *app_proves(void) { into.proved = step(NEWER_SIGN_CHECKS, app_ours, false); return !into.proved ? W_UPDATE_SIGNATURE_NOT_VALID : stop ? W_UPDATE_STOPPED : NULL; }
static const char *app_sized(int64_t size) { if (size <= APP_AT + 0x1000 || size > APP_AT + (int64_t)APP_MOST(slot->size)) return W_UPDATE_NEW_VERSION_HAS_WRONG_SIZE; st.total = (int)size; return NULL; }
static bool app_take(const uint8_t *b, int at, int n, void *arg) {
    const int skip = at < APP_AT ? (APP_AT - at < n ? APP_AT - at : n) : 0, to = at + skip - APP_AT; if (n == skip) return true; b += skip; n -= skip;
    if (!to) {                                              /* the first piece of the program itself: is it a puck's, and the version that was signed? */
        const esp_app_desc_t *d = (const esp_app_desc_t *)(b + 32); if (n < 32 + (int)sizeof *d || d->magic_word != ESP_APP_DESC_MAGIC_WORD || strncmp(d->project_name, "puck", sizeof d->project_name) || strncmp(d->version, into.r->version, sizeof d->version)) { into.bad = W_UPDATE_NOT_VERSION_SAYS; return false; }
#if UPDATER
        newer_dirt(true); st.held = true; if (stop) { newer_dirt(false); st.held = false; into.bad = W_UPDATE_STOPPED; return false; }
#endif
    }
    int64_t t0 = esp_timer_get_time(); while (into.clear < to + n) { const int m = (int)slot->size - into.clear < BLOCK ? (int)slot->size - into.clear : BLOCK; if (m <= 0 || esp_partition_erase_range(slot, into.clear, m) != ESP_OK) return false; into.clear += m; } t0 = newer_spent(NEWER_CLEARING, t0);
    const bool good = esp_partition_write(slot, to, b, n) == ESP_OK; newer_spent(NEWER_WRITING, t0); return good;
}
static bool slot_good(void) {                               /* what was written, read back out of the flash: is it whole, and is it to the last byte what was signed? */
    esp_image_metadata_t m; const esp_partition_pos_t p = { slot->address, slot->size }; if (esp_image_verify(ESP_IMAGE_VERIFY, &p, &m) != ESP_OK) return false;
    uint8_t b[1024], sum[32]; SHA256_CTX c = into.head; const int all = into.seen - APP_AT; bool read = true;
    for (int at = 0; at < all && read; at += sizeof b) { const int n = all - at < (int)sizeof b ? all - at : (int)sizeof b; if ((read = esp_partition_read(slot, at, b, n) == ESP_OK)) sha256_Update(&c, b, n); if (at % BLOCK == 0) vTaskDelay(1); }
    sha256_Final(&c, sum); return read && !memcmp(sum, into.r->sha, 32);   /* the same sum that app_ours found signed by our key */
}
/* The swap: which of the two halves starts next is one short note in the flash, and only this changes it. It looks the new one over once more first. Until it is done the old version is what starts */
static esp_err_t swap_err; static bool swap(void) { for (int i = 0; i < 3 && (swap_err = esp_ota_set_boot_partition(slot)) != ESP_OK; i++) vTaskDelay(pdMS_TO_TICKS(300)); return swap_err == ESP_OK; }
static const char *slot_ready(void) {                       /* may the other half be written now? */
    esp_ota_img_states_t now; if (setting_int("upd_ready", 0)) setting_save_int("upd_ready", 0);
    if (esp_ota_get_state_partition(esp_ota_get_running_partition(), &now) == ESP_OK && now == ESP_OTA_IMG_PENDING_VERIFY) return W_UPDATE_JONEMO_COULD_NOT_WRITE;   /* this one hasn't shown yet that it runs: the one before it, in that slot, is still needed */
#if CONFIG_IDF_TARGET_ESP32S3
    if (speech_packed()) { speech_unpack(&stop); if (stop) return W_UPDATE_STOPPED; }   /* they lie in the room this version needs */
#endif
    return NULL;
}
static const char *load(const release_t *r) {
    slot = esp_ota_get_next_update_partition(NULL); if (!slot) return W_UPDATE_THERE_NO_ROOM_NEW_VERSION;
    const int number = (int)release_number(r->version); esp_app_desc_t had;   /* loaded and checked once, and then it was called off: it lies there still */
    if (setting_int("upd_ready", 0) == number && esp_ota_get_partition_description(slot, &had) == ESP_OK && !strncmp(had.version, r->version, sizeof had.version)) return NULL;
    const char *bad = slot_ready(); if (bad) return bad;
    pour_t o = { .take = app_take, .sized = app_sized, .seen = app_seen, .here = app_proves, .whole = true };
    char kept[160]; snprintf(kept, sizeof kept, KEPT_AT RELEASE_KEPT "-%s/%s", r->version, r->file); const char *const from[] = { r->file, kept };   /* where its notes came from: one server, no way round; and is it not to be had there any more, or not to be reached, its release */
    for (int i = 0; i < 2; i++) {
        o.whole = true; do { times_begin(); memset(&into, 0, sizeof into); into.r = r; sha256_Init(&into.sha); st.got = st.put = 0; st.whole = st.writes = st.turns = false; st.step = NEWER_NO_STEP; bad = pour(from[i], 0, 0, 0, i ? TRIES : TRIES / 2, &o, &st.got); o.whole = false; } while (gave_up && !stop);
        if (!bad || stop || (strcmp(bad, W_UPDATE_NEW_VERSION_NOT_THERE_YET) && strcmp(bad, W_UPDATE_CONNECTION_DROPPED_TOO_OFTEN))) break;
    }
    if (into.bad) bad = into.bad; if (!bad) bad = into.proved ? app_here() : app_proves(); if (bad) return bad; if (!step(NEWER_COPY_CHECKS, slot_good, false)) return COPY_BAD; setting_save_int("upd_ready", number); times_keep();
#if UPDATER
    newer_dirt(false);
#endif
    return NULL;
}
const char *newer_fetch(const char *file, int size, int from, int to, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg, volatile int *got) { const pour_t o = { .take = take, .arg = arg }; st.whole = false; const char *const bad = pour(file, size, from, to, 8, &o, got); return bad && (!strcmp(bad, W_UPDATE_NEW_VERSION_NOT_THERE_YET) || !strcmp(bad, W_UPDATE_NEW_VERSION_CHANGED_WAY)) ? W_SPEECH_NOT_THERE : bad; }
/* A new version that a phone hands over as a file (update.c): the same checks as over the Wi-Fi, in the same order. Its notes, which our key signed, and a higher number first; then all of it into the memory and against the signed sum; and only then the flash.
   Where there isn't that much memory it takes turns with the flash here too, and is checked before anything changes over to it */
static struct { release_t r; int size, at, have; bool on, whole; } hand;
const char *newer_hand(const char *notes, int size) {
    if (busy) return W_WIFI_JONEMO_BUSY_TRY_AGAIN; busy = hand.on = true; stop = false; if (!release_read(notes, &hand.r) || !release_ours(&hand.r)) return W_WIFI_FILE_NOT_SIGNED;
    if (release_number(newer_have()) && !release_newer(hand.r.version, newer_have())) return W_WIFI_FILE_NOT_NEWER; if (!(slot = esp_ota_get_next_update_partition(NULL))) return W_WIFI_PUCK_HAS_NO_SECOND_PLACE;
    const char *bad = app_sized(size); if (bad || (bad = slot_ready())) return bad; memset(&into, 0, sizeof into); into.r = &hand.r; st.step = NEWER_NO_STEP; st.turns = false; sha256_Init(&into.sha); hand.size = size; hand.at = hand.have = 0; hand.whole = room_for(size, true); return room.n ? NULL : W_COMMON_NOT_ENOUGH_MEMORY;
}
const char *newer_hand_version(void) { return hand.r.version; }
static const char *hand_put(volatile int *put) {
    if (!hand.whole) st.turns = true;
    for (int p = 0; p < hand.have; p += room.size) { const int n = hand.have - p < room.size ? hand.have - p : room.size; if (stop) return W_UPDATE_STOPPED; if (!app_take(room.part[p / room.size], hand.at + p, n, NULL)) return into.bad ? into.bad : W_UPDATE_JONEMO_COULD_NOT_WRITE; if (put) *put = hand.at + p + n; if (hand.whole) room_part_back(p / room.size); vTaskDelay(1); }
    hand.at += hand.have; hand.have = 0; return NULL;
}
const char *newer_hand_take(const uint8_t *b, int n) {
    if (stop || (hand.whole && big_room_asked()) || n > hand.size - hand.at - hand.have) return W_UPDATE_STOPPED; app_seen(b, n);
    while (n) { const int in = hand.have % room.size, k = n < room.size - in ? n : room.size - in; memcpy(room.part[hand.have / room.size] + in, b, (size_t)k); hand.have += k; b += k; n -= k; if (!hand.whole && hand.have == room.n * room.size) { const char *const bad = hand_put(NULL); if (bad) return bad; } } return NULL;
}
const char *newer_hand_ends(volatile int *put) {            /* NULL: it is written, whole, ours, and the next to start */
    const char *bad = hand.at + hand.have != hand.size ? W_UPDATE_STOPPED : app_proves(); if (bad) return bad; st.step = NEWER_NO_STEP; if ((bad = hand_put(put))) return bad; if (!step(NEWER_COPY_CHECKS, slot_good, false)) return COPY_BAD; if (stop) return W_UPDATE_STOPPED;
#if UPDATER
    newer_dirt(false); st.held = false;
#endif
    signed_note(&hand.r, false); tried((int)release_number(hand.r.version)); return step(NEWER_SWAPS, swap, true) ? NULL : SWAP_BAD;
}
void newer_hand_over(void) { if (!hand.on) return; room_back(); memset(&hand, 0, sizeof hand); busy = false; }
void newer_times(bool begin) { if (begin) times_begin(); else times_keep(); }
/* One more on the count of updates: the version's number and the board's name, nothing about this puck or whose it is. Told right before the restart into it, when it is written, checked and next to start,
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
#if SET_TESTING
/* What a crash left to tell, if that was chosen (crash.h). Gone once it has arrived, or is not taken; tried again the next time otherwise */
static void tell_crash(void) {
    static char b[320]; if (!crash_waits(b, sizeof b)) return; const int len = (int)strlen(b); int code = 0;
    const esp_http_client_config_t c = { .url = CRASH_AT, .method = HTTP_METHOD_POST, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = 5000, .user_agent = "Jonemo", .disable_auto_redirect = true };
    esp_http_client_handle_t h = esp_http_client_init(&c); if (!h) return; esp_http_client_set_header(h, "Content-Type", "application/json");
    if (esp_http_client_open(h, len) == ESP_OK && esp_http_client_write(h, b, len) == len && esp_http_client_fetch_headers(h) >= 0) code = esp_http_client_get_status_code(h);
    end(h); ESP_LOGI(TAG, "crash report: %d", code); if (code == 204 || code == 400 || code == 422) crash_went();
}
#endif
/* The Wi-Fi stays on for a little while a version that is ready waits for its start, so that the count can go out with it */
static volatile enum { LINE_OFF, LINE_KEPT, LINE_TELL } line;
static void keep_line(const char *version) {
    const int n = (int)release_number(version); if (setting_int("upd_said", 0) == n) return; line = LINE_KEPT; st.state = NEWER_READY; for (int i = 0; i < KEPT_S * 20 && line == LINE_KEPT && !stop; i++) vTaskDelay(pdMS_TO_TICKS(50));
    if (line == LINE_TELL) { setting_save_int("upd_said", n); if (!told(version, 2500)) setting_save_int("upd_said", 0); } line = LINE_OFF;
}
static void look_up(newer_how how) {
    const char *bad = NULL; static release_t r; newer_state to = NEWER_FAILED; memset(&dg, 0, sizeof dg); const net_result j = net_join(NULL, NULL, 20000);
    if (!(bad = off_line(j)) && !(bad = look(&r))) {
        st_when = release_when(&r); strlcpy(st.version, r.version, sizeof st.version);
        if (!strcmp(r.version, newer_have()) && release_ours(&r)) signed_note(&r, true);
        if (release_number(newer_have()) && !release_newer(r.version, newer_have())) { to = NEWER_LATEST; if (clock_known()) { setting_save_int("look_at", (int)time(NULL)); setting_save_int("look_for", (int)release_number(newer_have())); } }   /* 0.0.0: there is none, so any is taken; when it was found to be the newest is kept for the page that says so */
        else if (!release_ours(&r)) { if (release_key_there() && r.no_sig) { to = NEWER_SOON; strlcpy(st.msg, W_UPDATE_ALMOST_READY_TRY_AGAIN_MINUTE, sizeof st.msg); } else if (release_key_there()) bad = W_UPDATE_NEW_VERSION_NOT_SIGNED_BY_US; else to = NEWER_FOUND; }
        else if (how == NEWER_LOOK) to = NEWER_FOUND; else { st.state = NEWER_LOADING; if (!(bad = load(&r))) { to = NEWER_READY; signed_note(&r, false); } }
    }
    if (j == NET_JOINED && !stop && to != NEWER_READY) amounts_ask(&stop, 0);
#if SET_TESTING
    if (j == NET_JOINED && !stop) tell_crash();
#endif
    if (!bad && !stop) { count(); if (to == NEWER_READY) keep_line(r.version); } net_off(); if (bad && dg.what) say_why(bad, 0); else if (bad) strlcpy(st.msg, bad, sizeof st.msg); ESP_LOGI(TAG, "%s %s, %d of %d", st.version, bad ? bad : "ok", st.got, st.total); st.state = stop && to != NEWER_READY ? NEWER_IDLE : to;
}
static void task(void *arg) {
    newer_how how = (newer_how)(intptr_t)arg; if (how == NEWER_SUMS) { if (net_join(NULL, NULL, 20000) == NET_JOINED) amounts_ask(&stop, SUMS_WAIT_MS); else amounts_drop(); net_off(); }
#if CONFIG_IDF_TARGET_ESP32S3
    else if (how == NEWER_SEND) { const net_result j = net_join(NULL, NULL, 20000); sender_line(&stop, off_line(j)); net_off(); sender_over(); }
    else if (how == NEWER_SPEECH && speech_packed()) speech_unpack(&stop);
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
/* The swap, tried three times, and then the restart; where there is no memory for a task of its own it is done by whoever asked, who waits for it */
static void leave(void *arg) {
    if (step(NEWER_SWAPS, swap, true)) { st.step = NEWER_RESTARTS; const TickType_t t0 = shown(NEWER_RESTARTS, true); if (line == LINE_KEPT) { line = LINE_TELL; for (int i = 0; i < 60 && line == LINE_TELL; i++) vTaskDelay(pdMS_TO_TICKS(50)); } stays(t0, SAYS_MS, true); esp_restart(); }
    dg_line(); say_why(SWAP_BAD, swap_err); st.state = NEWER_FAILED; if (arg) vTaskDelete(NULL);
}
bool newer_switch(void) {
    if (st.state != NEWER_READY || !slot) { strlcpy(st.msg, W_UPDATE_JONEMO_COULD_NOT_CHANGE_OVER, sizeof st.msg); return false; } tried((int)release_number(st.version)); st.step = NEWER_SWAPS;
    if (xTaskCreatePinnedToCore(leave, "leave", 8192, (void *)1, 1, NULL, CORE) == pdPASS) return true; dg.what = 9; alone = true; leave(NULL); alone = false; return false;
}
