/* speech_get.c: see speech_get.h */
#include "speech_get.h"
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_flash.h"
#include "esp_flash_internal.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "mbedtls/sha256.h"
#include "boardver.h"
#include "newer.h"
#include "release.h"
#include "speech_files.h"
#include "speech_place.h"
#include "version.h"
#include "words_data.h"
#define PIECE 4096
_Static_assert(SPEECH_ALL <= 2 * SPEECH_TAIL + SPEECH_END - SPEECH_REST, "speech_place.h");
_Static_assert(SPEECH_MODEL_SIZE - 2 * SPEECH_TAIL + SPEECH_LM_SIZE <= SPEECH_APP_MOST + SPEECH_MARK - SPEECH_SLOT0 - SPEECH_PACK_LOW, "packed");
static speech_get st; static bool here[SPEECH_PARTS];
const speech_get *speech_now(void) { return &st; }
static int own(void) { return (int)release_number(PUCK_VERSION); }
bool speech_there(void) { return st.state == SPEECH_THERE || (st.state == SPEECH_IDLE && setting_int("speech_ok", 0) == own()); }

static bool whole(int f, uint8_t *b, volatile bool *stop) {
    mbedtls_sha256_context sha; mbedtls_sha256_init(&sha); mbedtls_sha256_starts(&sha, 0); bool good = true; const uint32_t all = SPEECH_FILES[f].to - SPEECH_FILES[f].from;
    for (uint32_t at = 0; at < all && good; at += PIECE) { const uint32_t n = all - at < PIECE ? all - at : PIECE; good = !(stop && *stop) && esp_flash_read(NULL, b, speech_at(SPEECH_FILES[f].at + at), n) == ESP_OK && !mbedtls_sha256_update(&sha, b, n); if (at % (16 * PIECE) == 0) vTaskDelay(1); }
    uint8_t sum[32]; mbedtls_sha256_finish(&sha, sum); mbedtls_sha256_free(&sha); return good && !memcmp(sum, SPEECH_FILES[f].sha, 32);
}
static bool all_whole(volatile bool *stop) {
    uint8_t *b = heap_caps_malloc(PIECE, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!b) return false; bool all = true; for (int f = 0; f < SPEECH_PARTS; f++) all &= here[f] = whole(f, b, stop); free(b);
    if (!(stop && *stop) && (setting_int("speech_ok", 0) == own()) != all) setting_save_int("speech_ok", all ? own() : 0); return all;
}
static void look(void *arg) { st.state = all_whole(NULL) ? SPEECH_THERE : SPEECH_AWAY; vTaskDelete(NULL); }
bool speech_look(void) {
    if (st.state == SPEECH_LOOKS || st.state == SPEECH_LOADS) return false; const speech_state was = st.state; st.state = SPEECH_LOOKS; if (xTaskCreatePinnedToCore(look, "speech", 6144, NULL, 1, NULL, portNUM_PROCESSORS - 1) == pdPASS) return true; st.state = was; return false;
}

static uint32_t parts(int f) { return SPEECH_FILES[f].to - SPEECH_FILES[f].from; }
int speech_missing(void) { int n = 0; for (int f = 0; f < SPEECH_PARTS; f++) if (!here[f]) n += (int)parts(f); return n; }
bool speech_load(void) {
    if (st.state == SPEECH_LOOKS || st.state == SPEECH_LOADS || newer()->state == NEWER_READY) return false;   /* READY: a new version waits in a slot, and it might need the whole of it */
    st.got = 0; st.total = speech_missing(); st.state = SPEECH_LOADS; if (newer_start(NEWER_SPEECH)) return true; st.state = SPEECH_AWAY; return false;
}
/* One end of a slot belongs to the program that runs, and ESP-IDF lets nobody write into that slot. So its guard is taken away for just this one write, whose place is looked at here first: only the ends of the slots and what comes after the settings */
static bool ours(uint32_t a, uint32_t n) { return (a >= SPEECH_SLOT0 + SPEECH_APP_MOST && a + n <= SPEECH_SLOT0 + SPEECH_SLOT) || (a >= SPEECH_SLOT1 + SPEECH_APP_MOST && a + n <= SPEECH_SLOT1 + SPEECH_SLOT) || (a >= SPEECH_REST && a + n <= SPEECH_END); }
static bool put(uint32_t a, const uint8_t *b, uint32_t n) {   /* never over the end of a page of 64 KB; one that begins there clears it */
    const bool first = a % SPEECH_PAGE == 0; if (!ours(a, n) || (first && !ours(a, SPEECH_PAGE))) return false; int64_t t = newer_spent(NEWER_CLEARING, esp_timer_get_time()); esp_flash_set_dangerous_write_protection(esp_flash_default_chip, false);
    bool good = !first || esp_flash_erase_region(NULL, a, SPEECH_PAGE) == ESP_OK; t = newer_spent(NEWER_CLEARING, t); good = good && esp_flash_write(NULL, b, a, n) == ESP_OK; esp_flash_set_dangerous_write_protection(esp_flash_default_chip, true); newer_spent(NEWER_WRITING, t); return good;
}
typedef struct { int f, before; } writes;
static bool take(const uint8_t *b, int at, int n, void *arg) { const writes *w = arg; return put(speech_at(SPEECH_FILES[w->f].at + (uint32_t)at), b, (uint32_t)n); }   /* at: from where the part begins, always the start of a piece */
void speech_line(volatile bool *stop) {
    const char *bad = NULL; int before = 0; if (setting_int("speech_ok", 0)) setting_save_int("speech_ok", 0); newer_times(true);
    for (int f = 0; f < SPEECH_PARTS && !bad; f++) { if (here[f]) continue; st.got = before; writes w = { f, before }; char u[64]; snprintf(u, sizeof u, "speech/%s", SPEECH_FILES[f].name); bad = newer_fetch(u, (int)SPEECH_FILES[f].size, (int)SPEECH_FILES[f].from, (int)SPEECH_FILES[f].to, take, &w, &st.got); before += (int)parts(f); }
    if (!bad) newer_times(false); if (*stop) { st.state = SPEECH_IDLE; return; } if (!bad && !all_whole(stop)) bad = W_SPEECH_NOT_WHOLE; st.msg = bad; ESP_LOGI("speech", "%s", bad ? bad : "all there"); st.state = *stop ? SPEECH_IDLE : bad ? SPEECH_FAILED : SPEECH_THERE;
}
/* The parts that lie behind the settings, out of the cable's file. The mark goes last, so a power cut only means that it is done again */
bool speech_packed(void) { char b[16] = ""; return SPEECH_ALL && esp_flash_read(NULL, b, SPEECH_MARK, sizeof b) == ESP_OK && !memcmp(b, SPEECH_MARK_SAYS, sizeof b); }
static void unmark(void) { esp_flash_set_dangerous_write_protection(esp_flash_default_chip, false); esp_flash_erase_region(NULL, SPEECH_MARK, 0x1000); esp_flash_set_dangerous_write_protection(esp_flash_default_chip, true); }
void speech_unpack(volatile bool *stop) {
    uint8_t *b = heap_caps_malloc(PIECE, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); const char *bad = b ? NULL : W_COMMON_NOT_ENOUGH_MEMORY; const bool shown = st.state == SPEECH_LOADS; uint32_t from = 0; if (setting_int("speech_ok", 0)) setting_save_int("speech_ok", 0); st.got = 0; st.total = 0;
    for (int f = 0; f < SPEECH_PARTS; f++) if (SPEECH_FILES[f].at >= 2 * SPEECH_TAIL) st.total += (int)parts(f);
    for (int f = 0; f < SPEECH_PARTS && !bad; f++) { if (SPEECH_FILES[f].at < 2 * SPEECH_TAIL) continue;
        for (uint32_t at = 0; at < parts(f) && !bad && !*stop; at += PIECE) { const uint32_t n = parts(f) - at < PIECE ? parts(f) - at : PIECE; for (uint32_t k = 0, m; k < n && !bad; k += m) { const uint32_t a = speech_packed_at(from + at + k); m = n - k; if (from + at + k < SPEECH_APP_MOST && from + at + n > SPEECH_APP_MOST) m = SPEECH_APP_MOST - (from + at + k); if (esp_flash_read(NULL, b + k, a, m) != ESP_OK) bad = W_SPEECH_NOT_WHOLE; }
            if (!bad && !put(speech_at(SPEECH_FILES[f].at + at), b, n)) bad = W_UPDATE_JONEMO_COULD_NOT_WRITE; st.got += (int)n; if (at % (8 * PIECE) == 0) vTaskDelay(1); }
        from += parts(f); }
    free(b); if (*stop) { if (shown) st.state = SPEECH_IDLE; return; } const bool all = !bad && all_whole(stop); if (*stop) { if (shown) st.state = SPEECH_IDLE; return; } unmark(); st.msg = bad ? bad : W_SPEECH_NOT_WHOLE; if (shown || all) st.state = all ? SPEECH_THERE : SPEECH_FAILED;
}
void speech_no_line(const char *why) { st.msg = why; st.state = SPEECH_FAILED; }
