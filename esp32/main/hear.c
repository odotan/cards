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
#include "esp_memory_utils.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/task.h"
#include "esp_freertos_hooks.h"
#include "spi_flash_mmap.h"
#include "audio_rx.h"
#include "pinwork.h"
#include "esp_attr.h"
#include "boardver.h"
#include "speech_files.h"
#include "speech_place.h"
#include "puck.h"
#include "soc/spi_mem_reg.h"
#endif
#define GET(v) __atomic_load_n(&(v), __ATOMIC_ACQUIRE)
#define SET(v, x) __atomic_store_n(&(v), (x), __ATOMIC_RELEASE)
#define RATE EARS_HZ
#define RING (10 * RATE)                                    /* what comes in while the piece before is still being read */
#define PIECE EARS_MOST                                      /* nobody has paused for so long: its first words are done with, and it slides on */
#define STEP (RATE / 50)                                    /* 20 ms: how loud it is */
#define STEPS (PIECE / STEP + 1)
#define PAUSE 28                                            /* so many quiet ones end a piece */
#define HEARD 12                                            /* with so many quiet ones behind it the last word was read as well as it can be */
#define LINGERS 100                                         /* and after so many it isn't the same piece any more: what comes next is heard by itself */
#define FULL (STEPS * 13 / 16)                              /* from here on it makes room */
#define BEFORE 20                                           /* so many stay before the first word, and behind the last */
#define AGAIN (RATE * 4 / 25)                                   /* so much more has to be there before it is read again */
#define TEXT 1200
#define TARGET 3000.0f                                      /* how loud the loudest 20 ms should be for the model */

enum { NEARS = 10, WORDS = 48 };                             /* WORDS: so many wait for the page with those that sound like them */
static struct {
    int16_t *ring, *pcm; char *sure, *unsure; ears *e; void *room, *fast, *fast2, *finds, *near[NEARS], *joiner, *big; word_list only; volatile uint32_t in, out; volatile hear_state now; volatile bool enough, drop, closed; volatile uint32_t news;   /* ring: one task writes in, one reads out */
    char text[TEXT]; bool begun, goes; int n, many, first, last, read; float loud[STEPS], floor, gain, top; uint32_t quiet; int16_t string[STRING_POINTS]; volatile uint32_t strings; sound_way way; char *told; void *alike; hear_word *words; uint32_t word_in, word_out;   /* told: the words that are done with, as they are written; words: the same, with others that sound like them; the piece: n numbers, many steps; first, last: the steps where somebody spoke, first -1: nobody yet; read: so many numbers were in it when it was last read, and text: what that was; begun: it was read at all; goes: it goes on after a pause, with the words before it done */
} H;
/* How long it takes, for whoever wants to know (hear_measured): of the last time that somebody spoke */
static struct { hear_times t; int64_t look, sound, model, all, helped, behind, frames; uint32_t mark; bool marked; } M;
#ifdef ESP_PLATFORM
#define NOW_US() esp_timer_get_time()
#else
#include <time.h>
static int64_t NOW_US(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000LL + t.tv_nsec / 1000; }
#endif
static hear_times sums(void) {
    hear_times t = M.t; if (!t.looks) return t; t.look_ms = (int)(M.all / 1000 / t.looks); t.behind_ms = (int)(M.behind / t.looks); t.helped = (int)(M.helped / t.looks); const int64_t all = M.all > 0 ? M.all : 1; t.sound = (int)(100 * M.sound / all); t.model = (int)(100 * M.model / all); t.words = 100 - t.sound - t.model; t.frame_ms = (int)(M.model / 1000 / (M.frames ? M.frames : 1)); return t;
}
/* The last times outlive a restart, and one where it all broke off: each look leaves them in a memory that only loses them with the power, the page puts them in the settings when it is left */
#ifdef ESP_PLATFORM
#define KEPT_N ((int)(sizeof(hear_times) / sizeof(int)))
#define KEPT 0x48454152u
static RTC_NOINIT_ATTR struct { uint32_t mark; hear_times t; bool two; } kept;   /* two: both cores were at it */
static bool unsaved;
static void keep(void) { if (kept.mark != KEPT) kept.two = false; kept.t = sums(); kept.mark = KEPT; unsaved = true; }
static void key(char *k, int i) { k[0] = 'h'; k[1] = 'e'; k[2] = 'a'; k[3] = 'r'; k[4] = '_'; k[5] = (char)('a' + i); k[6] = 0; }
static void save(void) { if (!unsaved || kept.mark != KEPT) return; unsaved = false; char k[8]; for (int i = 0; i < KEPT_N; i++) { key(k, i); setting_save_int(k, ((const int *)&kept.t)[i]); } }
hear_times hear_measured(void) { if (M.t.looks) return sums(); hear_times t; char k[8]; if (kept.mark == KEPT && kept.t.looks) return kept.t; for (int i = 0; i < KEPT_N; i++) { key(k, i); ((int *)&t)[i] = setting_int(k, 0); } return t; }
bool hear_fell(void) { const bool f = kept.mark == KEPT && kept.two; if (kept.mark == KEPT) { kept.two = false; unsaved = kept.t.looks > 0; } return f; }
#else
#define keep()
hear_times hear_measured(void) { return sums(); }
#endif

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
static void a_word(void *arg, const char *w, char (*like)[EARS_WORD], int n) {
    const size_t had = strlen(H.told), len = strlen(w); if (had + len + 2 < TEXT) { if (had) H.told[had] = ' '; memcpy(H.told + had + (had > 0), w, len + 1); } if (!n) return;
    LOCK(); if (H.word_in - H.word_out == WORDS) H.word_out++; hear_word *const o = &H.words[H.word_in % WORDS]; strcpy(o->word, w); memcpy(o->like, like, n * EARS_WORD); o->n = n; H.word_in++; UNLOCK();
}
bool hear_alike(hear_word *o) { bool any = false; if (!H.sure) return false; LOCK(); if (H.sure && H.word_out != H.word_in) { *o = H.words[H.word_out++ % WORDS]; any = true; } UNLOCK(); return any; }
static const char *as_told(const char *t) { return H.told && H.told[0] ? H.told : t; }   /* t: what was heard, if nobody looked at its words */
static void untold(void) { if (H.told) memset(H.told, 0, TEXT); }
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
    M.marked = false; const int n = steps * STEP; memmove(H.pcm, H.pcm + n, sizeof *H.pcm * (H.n - n)); H.n -= n; H.many -= steps; memmove(H.loud, H.loud + steps, sizeof *H.loud * H.many); H.read = 0; H.begun = H.goes = false; memset(H.text, 0, sizeof H.text); H.first = -1; H.top = 0;
    for (int i = 0; i < H.many; i++) if (H.loud[i] > H.floor + 9 && H.loud[i] > 30) { if (H.first < 0) H.first = i; H.last = i; H.top = fmaxf(H.top, powf(10, H.loud[i] / 20)); }
}
static bool pause_now(void) { return H.first >= 0 && H.many - H.last > PAUSE; }
static bool go_on(float part, void *arg) {                  /* first when the sound has been worked out, last when the model has */
    const int64_t now = NOW_US(); if (part < .1f) { M.sound += now - M.look; M.look = now; } else if (part > .95f) { M.model += now - M.look; M.look = now; }
#ifdef ESP_PLATFORM
    if (part < .1f) vTaskDelay(1);                           /* everybody below gets a moment once in each look */
#endif
    more(); return !H.drop;
}
static void read_(void) {                                   /* all of the piece that is there; what it says stands in text */
    if (!H.gain || H.top * H.gain > 1.7f * TARGET) { H.gain = fminf(40, TARGET / fmaxf(H.top, 1)); ears_gain(H.e, H.gain); } if (!H.begun) ears_new(H.e, H.gain); H.begun = true;
    H.read = H.n; const uint32_t mark = H.out; const int64_t from = M.look = NOW_US(); if (ears_hear(H.e, H.pcm, H.n, H.text, TEXT, go_on, NULL) < 0) { H.text[0] = 0; return; }
    const int ms = (int)((NOW_US() - from) / 1000), behind = (int)((GET(H.in) - (M.marked ? M.mark : mark)) * 1000 / RATE); M.all += NOW_US() - from; M.helped += (int)(100 * ears_helped(H.e)); M.behind += behind; M.frames += ears_did(H.e); M.t.looks++; if (ms > M.t.most_ms) M.t.most_ms = ms; if (behind > M.t.behind_most_ms) M.t.behind_most_ms = behind; M.mark = mark; M.marked = true; keep();
}
static void slide(void) {                                   /* the words at its start stay as they are, and their sound goes */
    static char t[TEXT]; untold(); const int n = ears_slide(H.e, t, TEXT), steps = n / STEP; if (!n) return; const size_t k = strlen(t); const bool same = !strncmp(H.text, t, k); if (k) tell(as_told(t), true); memset(t, 0, sizeof t);
    memmove(H.pcm, H.pcm + n, sizeof *H.pcm * (H.n - n)); H.n -= n; H.read -= n; H.many -= steps; memmove(H.loud, H.loud + steps, sizeof *H.loud * H.many); H.first = H.first > steps ? H.first - steps : 0; H.last = H.last > steps ? H.last - steps : 0;
    if (same) { memmove(H.text, H.text + k + (H.text[k] == ' '), strlen(H.text + k) + (H.text[k] != ' ')); tell(H.text, false); } else H.read = 0;   /* what is left of the text is that of the sound that is left */
}
/* One round of the reading: false, there was nothing to do */
static bool round_(void) {
    more(); const bool over = H.enough && H.closed && GET(H.in) - H.out < STEP; if (H.enough && !over && H.many < STEPS - 1) return false;
    if (H.first < 0) { if (H.many > BEFORE && (!H.goes || H.quiet > LINGERS || H.many >= FULL)) cut(H.many - BEFORE); return false; } if (H.first > BEFORE && !H.begun) { cut(H.first - BEFORE); return true; }
    if (pause_now() || over) {
        const int to = H.many < H.last + BEFORE ? H.many : H.last + BEFORE; if (H.last - H.first < 5 && (!H.begun || H.goes)) { if (H.goes && !over) H.first = -1; else cut(to); return true; }
        if (!H.begun || (H.read < (H.last + HEARD) * STEP && H.read < H.n)) read_(); if (H.last + BEFORE > to && !over) return true;   /* somebody went on speaking meanwhile */
        untold(); if (H.text[0]) ears_settle(H.e, H.text, TEXT); tell(as_told(H.text), true); if (over) { cut(to); return true; }
        ears_over(H.e, (H.last + PAUSE / 2) * STEP); memset(H.text, 0, sizeof H.text); H.first = -1; H.goes = true; return true;   /* the piece goes on: the next words are heard better behind these */
    }
    if (H.n - H.read < AGAIN && H.many < STEPS - 1) return false; read_(); tell(H.text, false); if (H.many >= FULL) slide(); return true;
}

/* ---------- its memory and its tasks ---------- */
static void wipe(void *p, size_t n) { volatile uint8_t *q = p; while (n--) *q++ = 0; }
static void begin_(void) { memset(&M, 0, sizeof M); H.begun = H.goes = false; memset(H.text, 0, sizeof H.text); H.in = H.out = 0; H.n = H.many = H.read = 0; H.first = -1; H.floor = 45; H.top = H.gain = 0; H.quiet = H.word_in = H.word_out = 0; H.enough = H.drop = H.closed = false; memset(&H.way, 0, sizeof H.way); memset(H.string, 0, sizeof H.string); }
#ifdef ESP_PLATFORM
static spi_flash_mmap_handle_t map; static bool mapped;
/* The first core helps with the reading while the screen leaves it time: at the lowest priority, but above the screen for the millisecond that a part of the work takes, since the reading waits for that part */
static struct { TaskHandle_t task; volatile bool looks, ends, gone; } two; enum { TWO_WORKS = 2 }; static bool single;
void hear_single(bool on) { single = on; }
static bool two_rests(void) { return !two.looks; }           /* or else the first core would sleep until the next tick whenever it is the turn of its idle task */
static void helps(void *x) { while (ulTaskNotifyTake(pdTRUE, portMAX_DELAY), !two.ends) while (two.looks) { vTaskPrioritySet(NULL, TWO_WORKS); ears_help(H.e); vTaskPrioritySet(NULL, tskIDLE_PRIORITY); } two.gone = true; vTaskDeleteWithCaps(NULL); }
static void two_looks(bool on) { if (!two.task) return; two.looks = on; if (on) xTaskNotifyGive(two.task); }
#define NEAR_LEFT (600 * 1024)                              /* the pages need so much of the outside memory; the rest of it is for the model, which is read several times as fast from there as from the flash */
#define INSIDE_LEFT 32000                                   /* for the screen; the Wi-Fi is off while somebody speaks */
static void *outside(size_t n) { return heap_caps_aligned_alloc(16, n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT); }
#define TOLD_ROOM (TEXT + WORDS * sizeof(hear_word) + ears_like_room())
extern const uint8_t english[] asm("_binary_english_words_start"), english_end[] asm("_binary_english_words_end");
static void give_back(void) {
    wipe(H.text, sizeof H.text); if (H.ring) wipe(H.ring, 2 * RING); if (H.pcm) wipe(H.pcm, 2 * PIECE + 2 * STEP); if (H.room) wipe(H.room, ears_room()); if (H.sure) wipe(H.sure, 2 * TEXT); if (H.fast) wipe(H.fast, EARS_FAST); if (H.fast2) wipe(H.fast2, EARS_FAST); if (H.finds) wipe(H.finds, words_room()); if (H.told) wipe(H.told, TOLD_ROOM);
    LOCK(); char *const s = H.sure; H.sure = H.unsure = NULL; UNLOCK(); heap_caps_free(s); heap_caps_free(H.told); H.told = NULL; H.words = NULL; H.alike = NULL; heap_caps_free(H.ring); heap_caps_free(H.pcm); if (!big_room_give(H.room)) heap_caps_free(H.room); H.big = NULL; heap_caps_free(H.fast); heap_caps_free(H.fast2); H.fast2 = NULL; heap_caps_free(H.finds); H.finds = NULL; for (int i = 0; i < NEARS; i++) { heap_caps_free(H.near[i]); H.near[i] = NULL; } if (H.joiner) sound_room_back(H.joiner); H.joiner = NULL; H.ring = H.pcm = NULL; H.room = H.fast = NULL; H.e = NULL; if (mapped) spi_flash_munmap(map); mapped = false;
}
static hear_state open_(void) {
    H.big = ears_room() <= BIG_ROOM ? big_room_take(3000) : NULL; H.ring = outside(2 * RING); H.pcm = outside(2 * PIECE + 2 * STEP); H.sure = heap_caps_calloc(2, TEXT, MALLOC_CAP_SPIRAM); H.room = H.big ? H.big : outside(ears_room()); const size_t in = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;
    H.fast = heap_caps_get_free_size(in) > EARS_FAST + INSIDE_LEFT ? heap_caps_aligned_alloc(16, EARS_FAST, in) : NULL; if (!H.fast) H.fast = outside(EARS_FAST); if (portNUM_PROCESSORS > 1 && heap_caps_get_free_size(in) > EARS_FAST + INSIDE_LEFT) H.fast2 = heap_caps_aligned_alloc(16, EARS_FAST, in); if (!H.ring || !H.pcm || !H.sure || !H.room || !H.fast || (H.only.n && !(H.finds = outside(words_room())))) return HEAR_NO_MEMORY; H.unsure = H.sure + TEXT;
    enum { N = SPEECH_ALL / SPEECH_PAGE }; int *page = malloc(N * sizeof *page); const void *p = NULL; if (!page) return HEAR_NO_MEMORY; for (int i = 0; i < N; i++) page[i] = (int)(speech_at((uint32_t)i * SPEECH_PAGE) / SPEECH_PAGE); mapped = spi_flash_mmap_pages(page, N, SPI_FLASH_MMAP_DATA, &p, &map) == ESP_OK; free(page); if (!mapped) return HEAR_NO_MEMORY;
    const uint8_t *m = p; H.e = ears_open(m + SPEECH_MODEL_AT, SPEECH_MODEL_SIZE, m + SPEECH_LM_AT, SPEECH_LM_SIZE, H.room, H.fast); if (H.e) ears_only(H.e, H.only.n ? &H.only : NULL, H.finds); if (H.e && !H.only.n && (H.told = heap_caps_calloc(1, TOLD_ROOM, MALLOC_CAP_SPIRAM))) { H.words = (hear_word *)(H.told + TEXT); H.alike = H.words + WORDS; ears_alike(H.e, english, english_end - english, H.alike, a_word, NULL); } return H.e ? HEAR_LISTENS : HEAR_NO_FILES;
}
static void ear(void *x) {
    int32_t *raw = heap_caps_malloc(512 * 4, MALLOC_CAP_SPIRAM); int bad = 0, skip = 4; while (raw && !H.enough) { const int n = mic_rec_read(raw, 512); if (n > 0) { if (skip) skip--; else sound_in(raw, n); bad = 0; } else if (++bad > 20) { H.now = HEAR_NO_MIC; H.drop = H.enough = true; } }   /* skip: its first moment is a click */
    mic_monitor_close(); if (raw) wipe(raw, 512 * 4); heap_caps_free(raw); H.closed = true; vTaskDeleteWithCaps(NULL);
}
static void two_comes(void) {
    memset(&two, 0, sizeof two); if (H.fast2 && !single && xTaskCreatePinnedToCoreWithCaps(helps, "hear2", 6144, NULL, tskIDLE_PRIORITY, &two.task, 0, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS) { ears_shared(H.e, H.fast2); if (kept.mark != KEPT) { memset(&kept, 0, sizeof kept); kept.mark = KEPT; } kept.two = true; esp_register_freertos_idle_hook_for_cpu(two_rests, 0); } else two.task = NULL;
}
static void two_goes(void) { if (!two.task) return; esp_deregister_freertos_idle_hook_for_cpu(two_rests, 0); two.ends = true; xTaskNotifyGive(two.task); while (!two.gone) vTaskDelay(1); two.task = NULL; ears_shared(H.e, NULL); kept.two = false; }
static void comes_near(void) {
    const int64_t from = NOW_US(); size_t got = 0, n; if ((H.joiner = sound_room(&n))) got = ears_near(H.e, H.joiner, n);   /* where the sounds of a phone are put together: nobody listens for those now */
    for (int i = 0; i < NEARS; i++) {                        /* what is free lies in several pieces */
        const size_t free_ = heap_caps_get_free_size(MALLOC_CAP_SPIRAM), one = heap_caps_get_largest_free_block(MALLOC_CAP_SPIRAM); n = free_ > NEAR_LEFT ? free_ - NEAR_LEFT : 0; if (n + 64 > one) n = one > 64 ? one - 64 : 0; n &= ~(size_t)15;
        if (n < 65536 || !(H.near[i] = outside(n))) break; const size_t some = ears_near(H.e, H.near[i], n); got += some; if (!some) break;
    }
    if (got) { M.t.near_kb = (int)(got / 1024); M.t.flash_mb_s = (int)(got / (NOW_US() - from + 1)); }
    M.t.fast = esp_ptr_internal(H.fast) + (H.fast2 != NULL); M.t.inside_kb = (int)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) / 1024);
}
static void work(void *x) {
    two_comes(); comes_near(); two_looks(true); ears_ready(H.e); two_looks(false);
    while (!H.drop) { two_looks(true); const bool did = round_(); two_looks(false); if (did) continue; if (H.enough && H.closed && GET(H.in) - H.out < STEP && H.first < 0) break; if (H.quiet > HEAR_QUIET_S * RATE / STEP && !H.enough) hear_enough(); vTaskDelay(pdMS_TO_TICKS(10)); }
    two_goes(); while (!H.closed) vTaskDelay(pdMS_TO_TICKS(10)); const hear_state s = H.now; H.now = s == HEAR_NO_MIC ? s : HEAR_OFF; vTaskDeleteWithCaps(NULL);
}
/* How quick it is, with no microphone: the same made-up sound, first one second of it and then three, read by one core, by both, and by both while the page draws */
static volatile int checked; static hear_check_ms C;
static bool goes_on(float part, void *arg) { return !H.drop; }
static void check(void *x) {
    comes_near(); two_comes(); ears_ready(H.e); C.near_kb = M.t.near_kb; C.flash_mb_s = M.t.flash_mb_s; const uint32_t way = REG_READ(SPI_MEM_CTRL_REG(0)); C.lines = way & (SPI_MEM_FREAD_QIO | SPI_MEM_FREAD_QUAD) ? 4 : way & (SPI_MEM_FREAD_DIO | SPI_MEM_FREAD_DUAL) ? 2 : 1; memset(&M, 0, sizeof M); C.fast = esp_ptr_internal(H.fast) + (H.fast2 != NULL); uint32_t r = 1; for (int i = 0; i < 3 * RATE; i++) { r = r * 1664525 + 1013904223; H.pcm[i] = (int16_t)((int32_t)(r >> 20) - 2048) * (i / 1600 % 3 ? 1 : 0); }
    for (int k = 0; k < HEAR_CHECKS && !H.drop; k++) { checked = k; vTaskDelay(pdMS_TO_TICKS(400)); const bool both = k && two.task; ears_shared(H.e, both ? H.fast2 : NULL); for (int n = 0; n < 2 && !H.drop; n++) { ears_new(H.e, 1); const int64_t from = NOW_US(); if (both) two_looks(true); ears_hear(H.e, H.pcm, (n ? 3 : 1) * RATE, H.text, TEXT, goes_on, NULL); two_looks(false); C.ms[k][n] = (int)((NOW_US() - from) / 1000); } }
    two_goes(); checked = HEAR_CHECKS; H.now = HEAR_OFF; vTaskDeleteWithCaps(NULL);
}
int hear_checked(hear_check_ms *c) { *c = C; return checked; }
static bool task_go(TaskFunction_t f, const char *name, int stack, int prio) { return xTaskCreatePinnedToCoreWithCaps(f, name, stack, NULL, prio, NULL, portNUM_PROCESSORS - 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS; }
bool hear_start(int mic, const char *const *only, int only_n) {
    for (int i = 0; H.drop && i < 100 && (H.now == HEAR_LISTENS || H.now == HEAR_ENDS); i++) vTaskDelay(pdMS_TO_TICKS(10)); if (H.now == HEAR_LISTENS || H.now == HEAR_ENDS) return false; give_back(); begin_(); H.only = (word_list){ only, only ? only_n : 0 }; hear_state s = open_(); if (s == HEAR_LISTENS && !mic_rec_open(mic)) s = HEAR_NO_MIC; H.now = s; if (s != HEAR_LISTENS) { give_back(); return false; }
    if (!task_go(work, "hear", 10240, 1)) { mic_monitor_close(); H.now = HEAR_NO_MEMORY; give_back(); return false; } if (!task_go(ear, "ear", 4096, 5)) { mic_monitor_close(); H.closed = true; hear_drop(); H.now = HEAR_NO_MEMORY; return false; } return true;
}
bool hear_check(void) {
    if (H.now == HEAR_LISTENS || H.now == HEAR_ENDS) return false; give_back(); begin_(); memset(&C, 0, sizeof C); checked = 0; H.only = (word_list){ 0 }; hear_state s = open_(); H.now = s; H.closed = true; if (s == HEAR_LISTENS && task_go(check, "hear", 10240, 1)) return true; H.now = HEAR_NO_MEMORY; give_back(); return false;
}
void hear_close(void) { if (H.now == HEAR_LISTENS || H.now == HEAR_ENDS) return; give_back(); save(); }
#endif
