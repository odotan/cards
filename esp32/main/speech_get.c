/* speech_get.c: see speech_get.h */
#include "speech_get.h"
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_flash.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "mbedtls/sha256.h"
#include "boardver.h"
#include "newer.h"
#include "speech_files.h"
#include "words_data.h"
#include "../speech/main/place.h"
#define BLOCK 0x10000
#define PIECE 4096
_Static_assert(SPEECH_PROGRAM_SIZE <= PLACE_MODEL && SPEECH_MODEL_SIZE == PLACE_MODEL_SIZE && SPEECH_LM_SIZE == PLACE_LM_SIZE, "sizes");
static speech_get st; static bool here[3];
const speech_get *speech_now(void) { return &st; }

static const esp_partition_t *slot(void) { return esp_ota_get_next_update_partition(NULL); }
/* Where a byte of a file lies. Nothing here can reach the program that runs, the settings or a kept seed: only the other slot, and what comes after the settings */
static uint32_t place(int f, uint32_t at) { const uint32_t s = slot()->address; return f == 0 ? s + at : f == 1 ? at < PLACE_FIRST ? s + PLACE_MODEL + at : PLACE_REST + at - PLACE_FIRST : PLACE_REST + PLACE_LM + at; }

static bool whole(int f, uint8_t *b, volatile bool *stop) {
    mbedtls_sha256_context sha; mbedtls_sha256_init(&sha); mbedtls_sha256_starts(&sha, 0); bool good = true;
    for (uint32_t at = 0; at < SPEECH_FILES[f].size && good; at += PIECE) { const uint32_t n = SPEECH_FILES[f].size - at < PIECE ? SPEECH_FILES[f].size - at : PIECE; good = !(stop && *stop) && esp_flash_read(NULL, b, place(f, at), n) == ESP_OK && !mbedtls_sha256_update(&sha, b, n); if (at % (32 * PIECE) == 0) vTaskDelay(1); }
    uint8_t sum[32]; mbedtls_sha256_finish(&sha, sum); mbedtls_sha256_free(&sha); return good && !memcmp(sum, SPEECH_FILES[f].sha, 32);
}
static bool all_whole(volatile bool *stop) { uint8_t *b = heap_caps_malloc(PIECE, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!b || !slot()) { free(b); return false; } bool all = true; for (int f = 0; f < 3; f++) all &= here[f] = whole(f, b, stop); free(b); return all; }
static void look(void *arg) {
    const bool all = all_whole(NULL);
    if (arg && all) {                                       /* and now it starts */
        setting_save_int("upd_ready", 0); if (esp_ota_set_boot_partition(slot()) == ESP_OK) { vTaskDelay(pdMS_TO_TICKS(1200)); esp_restart(); } st.msg = W_SPEECH_COULD_NOT_START; st.state = SPEECH_FAILED;
    } else st.state = all ? SPEECH_THERE : SPEECH_AWAY;
    vTaskDelete(NULL);
}
static bool begin(bool go) { if (st.state == SPEECH_LOOKS || st.state == SPEECH_LOADS || st.state == SPEECH_GOES) return false; const speech_state was = st.state; st.state = go ? SPEECH_GOES : SPEECH_LOOKS; if (xTaskCreatePinnedToCore(look, "speech", 6144, go ? &st : NULL, 1, NULL, portNUM_PROCESSORS - 1) == pdPASS) return true; st.state = was; return false; }
bool speech_look(void) { return begin(false); }
bool speech_go(void) { return !newer_online() && st.state == SPEECH_THERE && begin(true); }

bool speech_load(void) {
    if (st.state == SPEECH_LOOKS || st.state == SPEECH_LOADS || newer()->state == NEWER_READY) return false;   /* READY: a new version waits in that slot */
    st.got = 0; st.total = 0; for (int f = 0; f < 3; f++) if (!here[f]) st.total += (int)SPEECH_FILES[f].size; st.state = SPEECH_LOADS; if (newer_start(NEWER_SPEECH)) return true; st.state = SPEECH_AWAY; return false;
}
typedef struct { int f, before; } writes;
static bool take(const uint8_t *b, int at, int n, void *arg) {   /* at: always the start of a piece */
    const writes *w = arg; const uint32_t a = place(w->f, (uint32_t)at); if (a % BLOCK == 0 && esp_flash_erase_region(NULL, a, BLOCK) != ESP_OK) return false; st.got = w->before + at + n; return esp_flash_write(NULL, b, a, (uint32_t)n) == ESP_OK;
}
void speech_line(volatile bool *stop) {
    const char *bad = NULL; int before = 0; if (!slot()) bad = W_SPEECH_COULD_NOT_WRITE; else setting_save_int("upd_ready", 0);   /* what lay ready in that slot isn't there any more */
    for (int f = 0; f < 3 && !bad; f++) { if (here[f]) continue; writes w = { f, before }; char u[64]; snprintf(u, sizeof u, "speech/%s", SPEECH_FILES[f].name); bad = newer_fetch(u, (int)SPEECH_FILES[f].size, PIECE, take, &w); before += (int)SPEECH_FILES[f].size; }
    if (*stop) { st.state = SPEECH_IDLE; return; } if (!bad && !all_whole(stop)) bad = W_SPEECH_NOT_WHOLE; st.msg = bad; ESP_LOGI("speech", "%s", bad ? bad : "all there"); st.state = *stop ? SPEECH_IDLE : bad ? SPEECH_FAILED : SPEECH_THERE;
}
void speech_no_line(const char *why) { st.msg = why; st.state = SPEECH_FAILED; }
