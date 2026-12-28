/*
 * recorder.c - see recorder.h
 *
 * Recording: one task on core 1 reads the microphone, takes out its rumble and holds the loudest peaks, and puts the samples in a ring of 4 seconds in the outside memory. A second, lower one
 * writes them to the card in pieces of 8 KB, as a card now and then stops for a few tenths of a second. Every 5 seconds the head of the file is put right and all of it made safe, so a power cut costs
 * no more than that. Playing: the second task reads ahead into the same ring, and click.c's task, which has the headphone jack, takes it from there.
 * Both tasks have their stacks in the outside memory: the inside one is kept free for Wi-Fi.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"
#include "audio_rx.h"
#include "click.h"
#include "clock.h"
#include "recorder.h"
#ifdef ESP_PLATFORM
#include "freertos/idf_additions.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_vfs_fat.h"
static int64_t card_room(void) { uint64_t all, left; return esp_vfs_fat_info("/sdcard", &all, &left) == ESP_OK ? (int64_t)left : -1; }
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
#define LOCK() taskENTER_CRITICAL(&mux)
#define UNLOCK() taskEXIT_CRITICAL(&mux)
#else
int64_t card_room(void);                                    /* the tests' own card */
#define LOCK()
#define UNLOCK()
#endif

#define PIECE 4096                                          /* samples: 8 KB */
#define ROOM (24 * PIECE)
#define SAFE_EVERY (5 * REC_RATE)
#define KEEP_FREE (1 << 20)                                 /* it stops while the card still has this much */
#ifndef REC_LONGEST
#define REC_LONGEST (12u * 3600 * REC_RATE)
#endif
#define STEP (REC_RATE * 8 / 100)                           /* 80 ms: one bar of the live wave */
static int16_t *ring; static uint32_t in, out;              /* how many samples ever went in and came out; one task writes each */
#define GET(v) __atomic_load_n(&(v), __ATOMIC_ACQUIRE)
#define SET(v, x) __atomic_store_n(&(v), (x), __ATOMIC_RELEASE)
static bool ring_there(void) { if (!ring) ring = heap_caps_aligned_alloc(64, ROOM * 2, MALLOC_CAP_SPIRAM); return ring != NULL; }
static void ring_free(void) { heap_caps_free(ring); ring = NULL; }
#ifdef ESP_PLATFORM
static bool task_go(TaskFunction_t f, const char *name, int stack, int prio, int core) { return xTaskCreatePinnedToCoreWithCaps(f, name, stack, NULL, prio, NULL, core, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS; }
#endif

/* ---------------- recording ---------------- */
#define LIVE 64
#define BINS 80
static struct {
    volatile bool on, stop, deaf; rec_info r; FILE *f; uint32_t written, safe, lost; int64_t left, moved; uint32_t left_at;   /* deaf: the microphone is closed; left: the card's room when left_at samples were written; moved: clock_moved() when it began */
    float z1, z2; int skip, n, most; uint16_t live[LIVE]; volatile uint32_t steps;
    uint8_t bin[BINS]; int bins, per, part; uint8_t part_most;   /* the wave so far, whatever its length: per steps make a bin, and two bins become one when there are too many */
    char last[REC_NAME]; bool any; rec_why why; } R;
static struct { char name[REC_NAME]; int64_t moved; } made[40]; static int made_n;   /* those of an unsure time since the power came on */
static uint8_t tint;

/* A high-pass at 80 Hz (Butterworth, second order): the microphone's own offset, wind and steps. Up to .7 of the most a sample goes in as it is, above that it bends towards 1 and never breaks off */
static inline float clear(float x) { const float b0 = .985298f, a1 = -1.970381f, a2 = .970814f, y = b0 * x + R.z1; R.z1 = -2 * b0 * x - a1 * y + R.z2; R.z2 = b0 * x - a2 * y; return y; }
static inline float held(float x) { const float a = fabsf(x); return a <= .7f ? x : copysignf(.7f + .3f * tanhf((a - .7f) / .3f), x); }
static void step_done(int most) {
    const uint8_t v = (uint8_t)(most >> 7); R.live[R.steps % LIVE] = (uint16_t)(most > 32767 ? 32767 : most); R.steps = R.steps + 1;
    if (v > R.part_most) R.part_most = v;
    if (++R.part < R.per) return;
    if (R.bins == BINS) { for (int i = 0; i < BINS / 2; i++) R.bin[i] = R.bin[2 * i] > R.bin[2 * i + 1] ? R.bin[2 * i] : R.bin[2 * i + 1]; R.bins /= 2; R.per *= 2; if (R.part < R.per) return; }
    R.bin[R.bins++] = R.part_most; R.part = 0; R.part_most = 0;
}
void rec_feed(const int32_t *raw, int n) {                  /* raw: 16 bits and a little more, as the microphone gives them */
    uint32_t w = in; const uint32_t r = GET(out);
    for (int i = 0; i < n; i++) {
        const float y = clear(raw[i] / 32768.0f); if (R.skip > 0) { R.skip--; continue; }   /* it settles first */
        const int s = (int)lrintf(held(y) * 32767); if (w - r < ROOM) { ring[w % ROOM] = (int16_t)s; w++; } else R.lost++;
        const int a = abs(s); if (a > R.most) R.most = a; if (a > R.r.peak) R.r.peak = (uint16_t)a;
        if (++R.n == STEP) { step_done(R.most); R.n = R.most = 0; }
    }
    SET(in, w);
}
static void shape_make(void) {
    if (R.part && R.bins < BINS) R.bin[R.bins++] = R.part_most; if (!R.bins) R.bin[R.bins++] = (uint8_t)(R.most >> 7);
    int top = 1; for (int i = 0; i < R.bins; i++) if (R.bin[i] > top) top = R.bin[i];
    for (int k = 0; k < REC_BARS; k++) { int a = k * R.bins / REC_BARS, b = (k + 1) * R.bins / REC_BARS, m = 0; if (b <= a) b = a + 1; for (int i = a; i < b; i++) if (R.bin[i] > m) m = R.bin[i]; R.r.shape[k] = (uint8_t)(m * 255 / top); }
    R.r.shaped = true;
}
static bool safe(void) { R.r.samples = R.written; R.safe = R.written; if (R.lost) R.r.flags |= REC_IS_CUT; return rec_head_write(R.f, &R.r) && fflush(R.f) == 0 && fsync(fileno(R.f)) == 0; }
static void end(rec_why why) { if (R.why == REC_FINE) R.why = why; R.stop = true; }
static bool write_some(bool all) {
    const uint32_t have = GET(in) - out, n = have >= PIECE ? PIECE : all ? have : 0; if (!n) return false;
    if (R.why == REC_GONE || fwrite(ring + out % ROOM, 2, n, R.f) != n) { end(REC_GONE); SET(out, out + n); return true; }
    SET(out, out + n); R.written += n; return true;
}
bool rec_work(void) {                                       /* one round of the second task; false: the file is closed, and this recording over */
    if (R.left_at == UINT32_MAX || R.written - R.left_at > 10 * REC_RATE) { const int64_t m = card_room(); R.left = m; R.left_at = R.written; }
    const bool wrote = write_some(false);
    if (wrote && !R.stop) {
        if (R.left >= 0 && R.left - 2 * (int64_t)(R.written - R.left_at) < KEEP_FREE + ROOM * 2) { R.r.flags |= REC_IS_FULL; end(REC_ROOM_OUT); }
        else if (R.written >= REC_LONGEST) { R.r.flags |= REC_IS_LONG; end(REC_TOO_LONG); }
        else if (R.written - R.safe >= SAFE_EVERY && !safe()) end(REC_GONE);
    }
#ifndef ESP_PLATFORM
    if (R.stop && !R.deaf) { mic_monitor_close(); R.deaf = true; }
#endif
    if (wrote || !R.deaf) return true;
    write_some(true); shape_make(); if (R.why != REC_GONE) if (!safe()) end(REC_GONE);
    if (fclose(R.f) != 0) end(REC_GONE); R.f = NULL;
    if (!R.written) { char p[64]; rec_path(p, R.r.name); remove(p); R.any = false; ring_free(); R.on = false; return false; }   /* stopped at once: there is nothing to keep */
    if (R.r.unsure && R.why != REC_GONE) { if (clock_known()) rec_move(R.r.name, clock_moved() - R.moved); else if (made_n < 40) { strcpy(made[made_n].name, R.r.name); made[made_n++].moved = R.moved; } }
    strcpy(R.last, R.r.name); R.any = true; tint = R.r.tint + 1; ring_free(); R.on = false; return false;
}
#ifdef ESP_PLATFORM
static void ear(void *x) {
    int32_t *raw = heap_caps_malloc(512 * 4, MALLOC_CAP_SPIRAM); int bad = 0;
    while (raw && !R.stop) { const int n = mic_rec_read(raw, 512); if (n > 0) { rec_feed(raw, n); bad = 0; } else if (++bad > 20) end(REC_NO_MIC); }
    mic_monitor_close(); heap_caps_free(raw); R.deaf = true; vTaskDeleteWithCaps(NULL);
}
static void work(void *x) { while (rec_work()) if (GET(in) - out < PIECE) vTaskDelay(pdMS_TO_TICKS(20)); vTaskDeleteWithCaps(NULL); }
#endif
bool rec_start(int mic) {
    if (R.on) return true;
    rec_shut(); char last[REC_NAME]; strcpy(last, R.last); const bool any = R.any; memset(&R, 0, sizeof R); strcpy(R.last, last); R.any = any; R.per = 1; R.left = -1; R.left_at = UINT32_MAX; R.skip = 4 * 512;
    if (!ring_there()) { R.why = REC_NO_MEMORY; return false; }
    if (!mic_rec_open(mic)) { R.why = REC_NO_MIC; ring_free(); return false; }
    struct tm t; clock_now(&t); R.moved = clock_moved(); R.r.unsure = !clock_known(); R.r.tint = tint; mkdir(REC_ROOT, 0775); mkdir(REC_DIR, 0775); rec_name(R.r.name, &t, R.r.unsure);
    char p[64]; rec_path(p, R.r.name); R.f = fopen(p, "w+b"); if (R.f) setvbuf(R.f, NULL, _IONBF, 0);
    if (!R.f || !safe()) { if (R.f) { fclose(R.f); remove(p); } R.f = NULL; R.why = REC_NO_FILE; mic_monitor_close(); ring_free(); return false; }
    in = out = 0; R.on = true;
#ifdef ESP_PLATFORM
    static bool told; if (!told) told = esp_register_shutdown_handler(rec_stop) == ESP_OK;   /* a restart, whatever asks for it, waits until the file is whole */
    if (!task_go(work, "rec", 6144, 3, 0)) { R.deaf = R.stop = true; R.why = REC_NO_MEMORY; mic_monitor_close(); while (rec_work()) ; return false; }
    if (!task_go(ear, "ear", 4096, 5, 1)) { R.why = REC_NO_MEMORY; mic_monitor_close(); R.stop = R.deaf = true; rec_stop(); return false; }
#endif
    return true;
}
void rec_stop(void) {
    if (!R.on) return;
    R.stop = true;
#ifdef ESP_PLATFORM
    for (int i = 0; R.on && i < 700; i++) vTaskDelay(pdMS_TO_TICKS(10));
#else
    mic_monitor_close(); R.deaf = true; while (rec_work()) ;
#endif
}
bool rec_on(void) { return R.on; }
rec_why rec_ended(void) { return R.why; }
const char *rec_last(void) { return R.any ? R.last : NULL; }
float rec_seconds(void) { return GET(in) / (float)REC_RATE; }
int rec_left(void) { if (R.left < 0 || R.left_at == UINT32_MAX) return -1; const int64_t s = (R.left - KEEP_FREE - 2 * ROOM - 2 * (int64_t)(GET(in) - R.left_at)) / (2 * REC_RATE); return s < 0 ? 0 : s > 1000000 ? 1000000 : (int)s; }
int rec_live(uint16_t *o, int n) { const uint32_t s = R.steps; for (int i = 0; i < n; i++) { const int64_t k = (int64_t)s - n + i; o[i] = k < 0 || n > LIVE ? 0 : R.live[k % LIVE]; } return (int)s; }
uint8_t rec_tint(void) { return R.on ? R.r.tint : tint; }
void rec_tint_next(void) { static EXT_RAM_BSS_ATTR rec_info q; if (rec_index() && rec_read(rec_at(0), &q)) tint = q.tint + 1; }
void rec_clock(void) {
    if (!clock_known() || !made_n) return;
    for (int i = 0; i < made_n; i++) { const bool last = !strcmp(made[i].name, R.last); if (rec_move(made[i].name, clock_moved() - made[i].moved) && last) strcpy(R.last, made[i].name); }
    made_n = 0;
}

/* ---------------- playing ---------------- */
static struct { volatile bool there, on, quit, over, ended; volatile int64_t to; char name[REC_NAME]; uint32_t all; volatile uint32_t base; float gain, vol, was; FILE *f; } P;   /* over: all of it is in the ring; ended: and has been heard; to: where to go on, -1 for no change; vol: it comes and goes without a crack */
bool rec_read_on(void) {                                    /* one round of the second task; false: over */
    if (P.quit) { P.on = false; if (P.f) fclose(P.f); P.f = NULL; LOCK(); in = out = 0; UNLOCK(); ring_free(); P.there = false; return false; }
    if (P.to >= 0) { const uint32_t to = (uint32_t)P.to; P.to = -1; fseek(P.f, REC_HEAD + 2L * to, SEEK_SET); LOCK(); in = out = 0; P.base = to; P.over = P.ended = false; UNLOCK(); }
    if (P.over || in - GET(out) > ROOM - PIECE) return true;
    const uint32_t at = in % ROOM, n = ROOM - at < PIECE ? ROOM - at : PIECE; const size_t got = fread(ring + at, 2, n, P.f); LOCK(); in += (uint32_t)got; UNLOCK(); if (got < n) P.over = true;
    return true;
}
#ifdef ESP_PLATFORM
static void ahead(void *x) { while (rec_read_on()) if (P.over || in - GET(out) > ROOM / 2) vTaskDelay(pdMS_TO_TICKS(20)); vTaskDeleteWithCaps(NULL); }
#endif
bool rec_play(const rec_info *r, uint32_t from) {
    if (R.on) return false;
    if (P.there && (P.quit || strcmp(P.name, r->name))) rec_shut();
    if (P.there) { rec_seek(from); P.on = true; click_more(); return true; }
    if (!ring_there()) return false;
    char p[64]; rec_path(p, r->name); memset(&P, 0, sizeof P); P.f = fopen(p, "rb"); if (!P.f) { ring_free(); return false; } setvbuf(P.f, NULL, _IONBF, 0);
    strcpy(P.name, r->name); P.all = r->samples; P.to = from < r->samples ? from : 0; P.base = (uint32_t)P.to; P.gain = fminf(12, .45f * 32767 / (r->peak ? r->peak : 1)); in = out = 0; P.there = P.on = true;
#ifdef ESP_PLATFORM
    if (!task_go(ahead, "ahead", 5120, 3, 0)) { P.on = false; P.quit = true; rec_read_on(); return false; }
#endif
    click_more(); return true;
}
void rec_pause(void) { P.on = false; }
void rec_seek(uint32_t to) { if (P.there) { if (to >= P.all) to = P.all ? P.all - 1 : 0; if (to != rec_at_sample() || P.ended) P.to = to; } }
void rec_shut(void) {
    if (!P.there) return;
    P.on = false; P.quit = true;
#ifdef ESP_PLATFORM
    for (int i = 0; P.there && i < 200; i++) vTaskDelay(pdMS_TO_TICKS(10));
#else
    while (rec_read_on()) ;
#endif
}
bool rec_playing(void) { return P.there && P.on; }
uint32_t rec_at_sample(void) { if (!P.there) return 0; if (P.to >= 0) return (uint32_t)P.to; const uint32_t a = P.base + GET(out); return a < P.all ? a : P.all; }
bool rec_sounds(void) { return P.there && !P.quit && (P.on || P.vol > .001f); }
void rec_mix(int16_t *s, int frames) {
    if (!rec_sounds()) return;
    LOCK();
    for (int k = 0; k < frames / 2; k++) {
        const bool have = in != out && P.to < 0; if (P.on && !have) { if (P.over && P.to < 0) { P.on = false; P.ended = true; } }
        P.vol += ((P.on ? 1.0f : 0) - P.vol) * .02f; const float x = have ? ring[out % ROOM] * P.gain * P.vol : P.was * .9f; if (have) out++;
        for (int j = 0; j < 2; j++) { const float y = j ? x : (P.was + x) / 2; for (int c = 0; c < 2; c++) { int v = s[4 * k + 2 * j + c] + (int)lrintf(y); s[4 * k + 2 * j + c] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); } }   /* twice as many samples: halfway between two */
        P.was = x;
    }
    UNLOCK();
}
