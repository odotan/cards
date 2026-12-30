/* hear.c: see hear.h */
#include "hear.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ears.h"
#include "sound_down.h"
#include "string_wave.h"
#ifdef ESP_PLATFORM
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"
#include "spi_flash_mmap.h"
#include "audio_rx.h"
#include "speech_files.h"
#include "speech_place.h"
#endif
#define GET(v) __atomic_load_n(&(v), __ATOMIC_ACQUIRE)
#define SET(v, x) __atomic_store_n(&(v), (x), __ATOMIC_RELEASE)
#define RATE EARS_HZ
#define RING (16 * RATE)                                    /* what comes in while the piece before is still being read */
#define PIECE (10 * RATE)                                   /* nobody has paused for so long: it is cut where it is quietest */
#define STEP (RATE / 50)                                    /* 20 ms: how loud it is */
#define STEPS (PIECE / STEP + 1)
#define PAUSE 28                                            /* so many quiet ones end a piece */
#define BEFORE 20                                           /* so many stay before the first word, and behind the last */
#define AGAIN (RATE / 2)                                    /* so much more has to be there before it is read again */
#define TEXT 1200
#define TARGET 3000.0f                                      /* how loud the loudest 20 ms should be for the model */

static struct {
    int16_t *ring, *pcm; char *sure, *unsure; ears *e; void *room, *fast, *finds; word_list only; volatile uint32_t in, out; volatile hear_state now; volatile bool enough, drop, closed; volatile uint32_t news;   /* ring: one task writes in, one reads out */
    int n, many, first, last, read; float loud[STEPS], floor, gain, top; uint32_t quiet; int16_t string[STRING_POINTS]; volatile uint32_t strings; sound_way way;   /* the piece: n numbers, many steps; first, last: the steps where somebody spoke, first -1: nobody yet; read: so many numbers were in it when it was last read */
} H;

/* ---------- between the tasks and the page: a text that grows and one that is replaced ---------- */
#ifdef ESP_PLATFORM
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
#define LOCK() taskENTER_CRITICAL(&mux)
#define UNLOCK() taskEXIT_CRITICAL(&mux)
#else
#define LOCK()
#define UNLOCK()
#endif
static void tell(const char *t, bool stays) {               /* with LOCK the other core waits, so only short copies in it */
    static char q[TEXT]; const size_t n = strlen(t); if (!stays) { memcpy(q, t, n + 1 < TEXT ? n + 1 : TEXT); q[TEXT - 1] = 0; }
    LOCK(); if (stays) { size_t had = strlen(H.sure); if (n && had + n + 2 < TEXT) { if (had) H.sure[had++] = ' '; memcpy(H.sure + had, t, n + 1); } H.unsure[0] = 0; } else strcpy(H.unsure, q); H.news++; UNLOCK(); memset(q, 0, sizeof q);
}
bool hear_take(char *sure, size_t sure_n, char *unsure, size_t unsure_n) {
    static uint32_t seen; sure[0] = unsure[0] = 0; bool any = false; if (!H.sure) return false;
    LOCK(); if (H.news != seen) { seen = H.news; any = true; const size_t a = strlen(H.sure), b = strlen(H.unsure); const char *u = b < unsure_n ? H.unsure : H.unsure + b - unsure_n + 1; strcpy(unsure, u); if (a < sure_n) { strcpy(sure, H.sure); H.sure[0] = 0; } else { size_t k = sure_n - 1; while (k && H.sure[k] != ' ') k--; memcpy(sure, H.sure, k); sure[k] = 0; memmove(H.sure, H.sure + k + 1, a - k); H.news++; } } UNLOCK(); return any;
}
hear_state hear_now(void) { return H.now; }
int hear_string(int16_t *o) { memcpy(o, H.string, sizeof H.string); return (int)H.strings; }
void hear_enough(void) { H.enough = true; if (H.now == HEAR_LISTENS) H.now = HEAR_ENDS; }
void hear_drop(void) { H.drop = H.enough = true; }

/* ---------- the sound comes in ---------- */
static void sound_in(const int32_t *raw, int n) {           /* 24,000 a second, as the microphone gives them; n at most 512 */
    static int16_t b[512]; STRING_PICK(raw, n, H.string); H.strings = H.strings + 1; const int k = sound_down(&H.way, raw, n, b); uint32_t w = H.in; const uint32_t r = GET(H.out);
    for (int i = 0; i < k && w - r < RING; i++) H.ring[w++ % RING] = b[i]; SET(H.in, w); memset(b, 0, sizeof b);
}
/* What has come goes behind the piece, step by step, as long as it has room. How loud a room is by itself is followed: at once when it gets quieter, slowly when it gets louder */
static void more(void) {
    while (GET(H.in) - H.out >= STEP && H.many < STEPS - 1) {
        int16_t *p = H.pcm + H.n; float sum = 0; for (int i = 0; i < STEP; i++) { p[i] = H.ring[H.out++ % RING]; sum += (float)p[i] * p[i]; } const float db = 10 * log10f(sum / STEP + 1), rms = sqrtf(sum / STEP);
        H.floor = db < H.floor ? H.floor + .3f * (db - H.floor) : H.floor + (H.floor < 45 ? .03f : 0); const bool speaks = db > H.floor + 9 && db > 30;
        if (speaks) { if (H.first < 0) H.first = H.many; H.last = H.many; H.quiet = 0; if (rms > H.top) H.top = rms; } else H.quiet++; H.loud[H.many++] = db; H.n += STEP;
    }
}
static void cut(int steps) {                                /* that much of the piece is done with */
    const int n = steps * STEP; memmove(H.pcm, H.pcm + n, sizeof *H.pcm * (H.n - n)); H.n -= n; H.many -= steps; memmove(H.loud, H.loud + steps, sizeof *H.loud * H.many); H.read = 0; H.first = -1; H.top = 0; H.gain = 0;
    for (int i = 0; i < H.many; i++) if (H.loud[i] > H.floor + 9 && H.loud[i] > 30) { if (H.first < 0) H.first = i; H.last = i; H.top = fmaxf(H.top, powf(10, H.loud[i] / 20)); }
}
static bool pause_now(void) { return H.first >= 0 && H.many - H.last > PAUSE; }
static bool go_on(float part, void *arg) {                  /* arg: it is only a look, which a pause makes needless */
#ifdef ESP_PLATFORM
    vTaskDelay(1);
#endif
    more(); return !H.drop && !(arg && (pause_now() || H.enough));
}
static int read_to(int steps, bool look, char *t) {         /* the piece from its start to that step */
    if (!H.gain || H.top * H.gain > 1.7f * TARGET) { H.gain = fminf(40, TARGET / fmaxf(H.top, 1)); ears_new(H.e, H.gain); }
    return ears_hear(H.e, H.pcm, steps * STEP, t, TEXT, go_on, look ? &H : NULL);
}
/* One round of the reading: false, there was nothing to do */
static bool round_(void) {
    static char t[TEXT]; more(); const bool over = H.enough && H.closed && GET(H.in) - H.out < STEP; if (H.enough && !over && H.many < STEPS - 1) return false;
    if (H.first < 0) { if (H.many > BEFORE) cut(H.many - BEFORE); return false; } if (H.first > BEFORE) { cut(H.first - BEFORE); return true; }
    if (pause_now() || over || H.many >= STEPS - 1) {
        int to = H.many < H.last + BEFORE ? H.many : H.last + BEFORE; if (!pause_now() && !over) { to = H.many / 2; float least = 1e9f; for (int i = H.many / 2; i < H.many - 5; i++) { float s = 0; for (int k = 0; k < 5; k++) s += H.loud[i + k]; if (s < least) { least = s; to = i + 3; } } }
        if (H.last - H.first >= 5 && read_to(to, false, t) >= 0) tell(t, true); else tell("", true); cut(to); memset(t, 0, sizeof t); return true;
    }
    if (H.n - H.read < AGAIN) return false; H.read = H.n; if (read_to(H.many, true, t) >= 0) tell(t, false); memset(t, 0, sizeof t); return true;
}

/* ---------- its memory and its tasks ---------- */
static void wipe(void *p, size_t n) { volatile uint8_t *q = p; while (n--) *q++ = 0; }
static void begin_(void) { H.in = H.out = 0; H.n = H.many = H.read = 0; H.first = -1; H.floor = 45; H.top = H.gain = 0; H.quiet = 0; H.enough = H.drop = H.closed = false; memset(&H.way, 0, sizeof H.way); memset(H.string, 0, sizeof H.string); }
#ifdef ESP_PLATFORM
static spi_flash_mmap_handle_t map; static bool mapped;
#define INSIDE_LEFT 60000                                   /* the screen and Wi-Fi need the inside memory more: without it this is only slower */
static void *outside(size_t n) { return heap_caps_aligned_alloc(16, n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT); }
static void give_back(void) {
    if (H.ring) wipe(H.ring, 2 * RING); if (H.pcm) wipe(H.pcm, 2 * PIECE + 2 * STEP); if (H.room) wipe(H.room, ears_room()); if (H.sure) wipe(H.sure, 2 * TEXT); if (H.fast) wipe(H.fast, EARS_FAST); if (H.finds) wipe(H.finds, words_room());
    LOCK(); char *const s = H.sure; H.sure = H.unsure = NULL; UNLOCK(); heap_caps_free(s); heap_caps_free(H.ring); heap_caps_free(H.pcm); heap_caps_free(H.room); heap_caps_free(H.fast); heap_caps_free(H.finds); H.finds = NULL; H.ring = H.pcm = NULL; H.room = H.fast = NULL; H.e = NULL; if (mapped) spi_flash_munmap(map); mapped = false;
}
static hear_state open_(void) {
    H.ring = outside(2 * RING); H.pcm = outside(2 * PIECE + 2 * STEP); H.sure = heap_caps_calloc(2, TEXT, MALLOC_CAP_SPIRAM); H.room = outside(ears_room()); const size_t in = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;
    H.fast = heap_caps_get_free_size(in) > EARS_FAST + INSIDE_LEFT ? heap_caps_aligned_alloc(16, EARS_FAST, in) : NULL; if (!H.fast) H.fast = outside(EARS_FAST); if (!H.ring || !H.pcm || !H.sure || !H.room || !H.fast || (H.only.n && !(H.finds = outside(words_room())))) return HEAR_NO_MEMORY; H.unsure = H.sure + TEXT;
    enum { N = SPEECH_ALL / SPEECH_PAGE }; int *page = malloc(N * sizeof *page); const void *p = NULL; if (!page) return HEAR_NO_MEMORY; for (int i = 0; i < N; i++) page[i] = (int)(speech_at((uint32_t)i * SPEECH_PAGE) / SPEECH_PAGE); mapped = spi_flash_mmap_pages(page, N, SPI_FLASH_MMAP_DATA, &p, &map) == ESP_OK; free(page); if (!mapped) return HEAR_NO_MEMORY;
    const uint8_t *m = p; H.e = ears_open(m + SPEECH_MODEL_AT, SPEECH_MODEL_SIZE, m + SPEECH_LM_AT, SPEECH_LM_SIZE, H.room, H.fast); if (H.e) ears_only(H.e, H.only.n ? &H.only : NULL, H.finds); return H.e ? HEAR_LISTENS : HEAR_NO_FILES;
}
static void ear(void *x) {
    int32_t *raw = heap_caps_malloc(512 * 4, MALLOC_CAP_SPIRAM); int bad = 0, skip = 4; while (raw && !H.enough) { const int n = mic_rec_read(raw, 512); if (n > 0) { if (skip) skip--; else sound_in(raw, n); bad = 0; } else if (++bad > 20) { H.now = HEAR_NO_MIC; H.drop = H.enough = true; } }   /* skip: its first moment is a click */
    mic_monitor_close(); if (raw) wipe(raw, 512 * 4); heap_caps_free(raw); H.closed = true; vTaskDeleteWithCaps(NULL);
}
static void work(void *x) {
    while (!H.drop) { if (round_()) continue; if (H.enough && H.closed && GET(H.in) - H.out < STEP && H.first < 0) break; if (H.quiet > HEAR_QUIET_S * RATE / STEP && !H.enough) hear_enough(); vTaskDelay(pdMS_TO_TICKS(20)); }
    while (!H.closed) vTaskDelay(pdMS_TO_TICKS(10)); const hear_state s = H.now; H.now = s == HEAR_NO_MIC ? s : HEAR_OFF; vTaskDeleteWithCaps(NULL);
}
static bool task_go(TaskFunction_t f, const char *name, int stack, int prio) { return xTaskCreatePinnedToCoreWithCaps(f, name, stack, NULL, prio, NULL, portNUM_PROCESSORS - 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS; }
bool hear_start(int mic, const char *const *only, int only_n) {
    for (int i = 0; H.drop && i < 100 && (H.now == HEAR_LISTENS || H.now == HEAR_ENDS); i++) vTaskDelay(pdMS_TO_TICKS(10)); if (H.now == HEAR_LISTENS || H.now == HEAR_ENDS) return false; give_back(); begin_(); H.only = (word_list){ only, only ? only_n : 0 }; hear_state s = open_(); if (s == HEAR_LISTENS && !mic_rec_open(mic)) s = HEAR_NO_MIC; H.now = s; if (s != HEAR_LISTENS) { give_back(); return false; }
    if (!task_go(work, "hear", 10240, 1)) { mic_monitor_close(); H.now = HEAR_NO_MEMORY; give_back(); return false; } if (!task_go(ear, "ear", 4096, 5)) { mic_monitor_close(); H.closed = true; hear_drop(); H.now = HEAR_NO_MEMORY; return false; } return true;
}
void hear_close(void) { if (H.now != HEAR_LISTENS && H.now != HEAR_ENDS) give_back(); }
#endif
