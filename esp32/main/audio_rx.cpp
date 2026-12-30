/*
 * audio_rx.cpp - listens through the board's microphone and turns the payment sound back into text.
 *
 * The sound is ggwave (open source, github.com/ggerganov/ggwave): short chirps of tones with error
 * correction, the same kind of data-over-sound the phone plays. Each chirp carries one frame of up to
 * 128 bytes; frames are joined and checked by sound_add (core/parts.c). Details in docs/SOUND.md.
 * The microphone runs at 24 kHz with 512-sample frames: the same tone spacing (46.875 Hz) as a phone
 * playing at 48 kHz with 1024-sample frames.
 */
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/idf_additions.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "freertos/queue.h"
#include "driver/i2s_std.h"
#include "driver/i2s_pdm.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include <new>
#include "ggwave/ggwave.h"
#include "string_wave.h"
#include "puck.h"
#include "board.h"
#include "audio_rx.h"
#include "boardver.h"
#include "puck_wallet.h"
extern "C" {
#include "memzero.h"
}

static const char *TAG = "sound";
static const int RATE = 24000, FRAME = 512;
static i2s_chan_handle_t rx;
static TaskHandle_t task;
static QueueHandle_t q;
static volatile bool running;
static bool task_caps;                                      /* its stack is in the slower memory: deleted the matching way */

/* Nothing that was heard stays in memory once it is used: it can be the words of a wallet */
static void drop(char *t) { if (t) { memzero(t, strlen(t)); free(t); } }
static void send(sound_event_kind k, int have, int count, char *text, int id = -1) {
    sound_event e = { k, have, count, text, id };
    if (xQueueSend(q, &e, 0) != pdTRUE) drop(text);
}

static bool pdm_mode;

static bool mic_open_as(bool pdm) {
    i2s_chan_config_t cc = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    if (i2s_new_channel(&cc, NULL, &rx) != ESP_OK) return false;
    esp_err_t e;
    if (pdm) {
        i2s_pdm_rx_config_t pc = {
            .clk_cfg = I2S_PDM_RX_CLK_DEFAULT_CONFIG(RATE),
            .slot_cfg = I2S_PDM_RX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = { .clk = MIC_PIN_WS, .din = MIC_PIN_DIN, .invert_flags = { .clk_inv = false } },
        };
        e = i2s_channel_init_pdm_rx_mode(rx, &pc);
    } else {
        i2s_std_config_t sc = {
            .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(RATE),
            .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO),
            .gpio_cfg = { .mclk = I2S_GPIO_UNUSED, .bclk = MIC_PIN_BCLK, .ws = MIC_PIN_WS, .dout = I2S_GPIO_UNUSED,
                          .din = MIC_PIN_DIN, .invert_flags = { .mclk_inv = false, .bclk_inv = false, .ws_inv = false } },
        };
        sc.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT;
        e = i2s_channel_init_std_mode(rx, &sc);
    }
    if (e != ESP_OK || i2s_channel_enable(rx) != ESP_OK) { i2s_del_channel(rx); rx = NULL; return false; }   /* no handle left behind */
    gpio_pulldown_en(MIC_PIN_DIN);       /* a microphone that isn't clocked lets go of the line: read it as 0, not noise */
    pdm_mode = pdm;
    return true;
}

static void mic_close(void) { if (!rx) return; i2s_channel_disable(rx); i2s_del_channel(rx); rx = NULL; }

/* ---- the microphone test in setup: open one kind, read a short waveform, close ---- */
extern "C" bool mic_monitor_open(int kind) { if (rx) mic_close(); return mic_open_as(kind == 2); }
extern "C" void mic_monitor_close(void) { if (rx) mic_close(); }
extern "C" bool mic_rec_open(int kind) {
    for (int i = 0; (rx || task) && i < 50; i++) vTaskDelay(pdMS_TO_TICKS(10));   /* what listened last is still closing */
    return !rx && !task && mic_open_as(kind == 2);
}
extern "C" int mic_rec_read(int32_t *out, int n) {
    size_t got = 0; if (!rx || i2s_channel_read(rx, out, (size_t)n * (pdm_mode ? 2 : 4), &got, pdMS_TO_TICKS(100)) != ESP_OK) return 0;
    const int k = (int)(got / (pdm_mode ? 2 : 4));
    if (pdm_mode) for (int i = k; i-- > 0; ) out[i] = ((int16_t *)out)[i]; else for (int i = 0; i < k; i++) out[i] >>= 14;
    return k;
}
/* Is a microphone on this input? Listens for about a third of a second: a real one gives the room's quiet
   hiss, small and always changing; an input with nothing on it reads all zero, stuck at one value, or
   pinned at the ends. Returns the hiss level (above 0) or 0 when nothing real is there. */
extern "C" int mic_probe(int kind) {
    if (rx) mic_close();
    if (!mic_open_as(kind == 2)) return 0;
    static EXT_RAM_BSS_ATTR int32_t buf[FRAME];
    long long sum = 0; int n = 0, zeros = 0, rails = 0, changes = 0; int32_t last = 0x7fffffff;
    for (int f = 0; f < 18; f++) {
        size_t got = 0;
        if (i2s_channel_read(rx, buf, pdm_mode ? FRAME * 2 : FRAME * 4, &got, pdMS_TO_TICKS(60)) != ESP_OK) continue;
        if (f < 4) continue;                                /* let it settle */
        int k = (int)(got / (pdm_mode ? 2 : 4));
        for (int i = 0; i < k; i++) {
            int32_t v = pdm_mode ? ((int16_t *)buf)[i] : (buf[i] >> 14);
            int32_t a = v < 0 ? -v : v;
            if (!v) zeros++;
            if (a > 32000) rails++;
            if (v != last) changes++;
            last = v; sum += a; n++;
        }
    }
    mic_close();
    if (n < 1000) return 0;
    if (zeros > n / 2 || rails > n / 20 || changes < n / 4) return 0;
    int level = (int)(sum / n);
    return level > 0 ? level : 0;
}
/* Which microphone this board has: 1 or 2 when only one input sounds like a real microphone, 0 when it
   isn't clear (then the setup screen asks). */
extern "C" int mic_auto(void) {
    int a = mic_probe(1), b = mic_probe(2);
    ESP_LOGI(TAG, "microphone check: input 1 hiss %d, input 2 hiss %d", a, b);
    if (a && !b) return 1;
    if (b && !a) return 2;
    return 0;
}

/* The newest frame, about 21 ms, as a string (string_wave.h); answers -1 when there is none */
extern "C" int mic_monitor_read(int16_t *string) {
    static EXT_RAM_BSS_ATTR int32_t buf[FRAME]; size_t got = 0;
    if (!rx || i2s_channel_read(rx, buf, pdm_mode ? FRAME * 2 : FRAME * 4, &got, pdMS_TO_TICKS(40)) != ESP_OK || !got) return -1;
    const int k = (int)(got / (pdm_mode ? 2 : 4)); if (pdm_mode) { STRING_PICK((int16_t *)buf, k, string); } else { for (int i = 0; i < k; i++) buf[i] >>= 14; STRING_PICK(buf, k, string); }
    return k;
}

/* The singing game: how loud, and the pitch of a hum or a sung note. Reads one frame (about 21 ms)
   into a window of the newest 1024 samples and finds the period with YIN (de Cheveigne and Kawahara, 2002):
   the squared difference of the sound with itself shifted, normalised by its running mean, and the first dip below
   0.15 between 80 and 1000 Hz. Returns the loudness 0..100 and sets *hz to the pitch, or 0 when there is none. */
static EXT_RAM_BSS_ATTR float win[1024];                                   /* the newest 1024 samples that mic_pitch read */
extern "C" int mic_pitch(int *hz) {
    static EXT_RAM_BSS_ATTR int32_t buf[FRAME];
    *hz = 0;
    size_t got = 0;
    if (!rx || i2s_channel_read(rx, buf, pdm_mode ? FRAME * 2 : FRAME * 4, &got, pdMS_TO_TICKS(40)) != ESP_OK) return 0;
    int k = (int)(got / (pdm_mode ? 2 : 4));
    if (k <= 0) return 0;
    if (k > 1024) k = 1024;
    memmove(win, win + k, (1024 - k) * sizeof(float));
    double sq = 0;
    for (int i = 0; i < k; i++) {
        float v = (float)(pdm_mode ? ((int16_t *)buf)[i] : (buf[i] >> 14));
        win[1024 - k + i] = v; sq += (double)v * v;
    }
    float rms = (float)sqrt(sq / k);
    int level = (int)(rms * 100 / 3000); if (level > 100) level = 100;
    if (rms < 60) return level;                           /* too quiet to have a pitch */
    const int W = 700, T0 = RATE / 1000, T1 = RATE / 80;  /* 24..300 samples */
    static float d[320];
    float mean = 0; for (int i = 0; i < 1024; i++) mean += win[i]; mean /= 1024;
    float run = 0; int best = 0;
    for (int t = 1; t <= T1; t++) {
        float acc = 0;
        for (int j = 0; j < W; j++) { float x = win[j] - win[j + t]; acc += x * x; }
        run += acc;
        d[t] = run > 0 ? acc * t / run : 1;
        if (t >= T0 + 1 && !best && d[t - 1] < 0.15f && d[t - 1] <= d[t]) best = t - 1;
    }
    (void)mean;
    if (!best) return level;
    float a = d[best - 1], b = d[best], c = d[best + 1], den = a - 2 * b + c;
    float tau = best + (den != 0 ? 0.5f * (a - c) / den : 0);   /* between samples */
    *hz = (int)lrintf(RATE / tau);
    return level;
}

/* Sing's ear: a task on the other core that reads the microphone and works out the note, so the picture never waits
   for sound (each read had held it up for as long as the sound lasts). */
static TaskHandle_t pitch_task; static volatile bool pitch_on; static volatile int pitch_hz, pitch_loud;
static void pitch_loop(void *arg) {
    while (pitch_on) { int hz = 0, loud = mic_pitch(&hz); pitch_hz = hz; pitch_loud = loud; vTaskDelay(1); }
    pitch_task = NULL; vTaskDelete(NULL);
}
extern "C" void mic_pitch_start(int mic) {
    mic_monitor_open(mic); pitch_hz = pitch_loud = 0; pitch_on = true;
    if (!pitch_task && xTaskCreatePinnedToCore(pitch_loop, "pitch", 4096, NULL, 4, &pitch_task, 1) != pdPASS) pitch_task = NULL;
}
extern "C" int mic_pitch_now(int *hz) { *hz = pitch_hz; return pitch_loud; }
extern "C" void mic_pitch_stop(void) {
    pitch_on = false;
    for (int i = 0; i < 40 && pitch_task; i++) vTaskDelay(pdMS_TO_TICKS(5));   /* it is done with the microphone before that closes */
    mic_monitor_close();
}

/* The newest frame as a string (string_wave.h), for a page that listens; answers how many frames there were in all */
static int16_t live_string[STRING_POINTS]; static volatile uint32_t live_steps;
extern "C" int sound_string(int16_t *o) { memcpy(o, live_string, sizeof live_string); return (int)live_steps; }
/* Sound test: the text so far, from the parts that have come in order from the first, as UTF-8 that
   stops before any character cut in half. Not checked yet: the check is on the whole message. */
static volatile bool partial_on;
extern "C" void sound_partial(bool on) { partial_on = on; }
static char *partial_of(const sound_joiner *j, uint8_t *all) {
    size_t t = 0;
    for (int i = 0; i < j->count && j->got[i]; i++) { memcpy(all + t, j->data[i], j->len[i]); t += j->len[i]; }
    if (t && all[0] == SEAL_MAGIC) {                      /* locked: open what has come so far (checked only at the end) */
        static EXT_RAM_BSS_ATTR uint8_t m[SOUND_MAX_FRAMES * SOUND_FRAME_DATA];
        size_t ml = seal_peek(all, t, m);
        if (!ml) return NULL;
        memcpy(all, m, ml); memzero(m, ml); t = ml;
    }
    uint8_t *zero = (uint8_t *)memchr(all, 0, t);
    if (!zero) return NULL;
    size_t start = (size_t)(zero - all) + 1, n = t - start;
    if ((size_t)(zero - all) != 11 || (memcmp(all, "CARDS:TEST1", 11) && memcmp(all, "CARDS:TYPE1", 11))) return NULL;   /* test text, or live typing */
    size_t cut = n;                                       /* drop a last character that is not all here */
    for (size_t back = 1; back <= 3 && back <= n; back++) {
        uint8_t c = all[start + n - back];
        if ((c & 0xC0) == 0x80) continue;                 /* a continuation byte: look further back */
        int need = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
        if ((int)back < need) cut = n - back;
        break;
    }
    char *out = (char *)malloc(cut + 1);
    if (!out) return NULL;
    memcpy(out, all + start, cut);
    out[cut] = 0;
    for (size_t i = 0; i < cut; i++) if (out[i] == 0) out[i] = ' ';
    return out;
}
static char *partial(const sound_joiner *j) { static EXT_RAM_BSS_ATTR uint8_t all[SOUND_MAX_FRAMES * SOUND_FRAME_DATA]; char *const t = partial_of(j, all); memzero(all, sizeof all); return t; }

/* ggwave, in memory that is nobody else's (components/ggwave/puck.cpp): there is always room to listen, whatever else goes on */
alignas(GGWave) static uint8_t gg_at[sizeof(GGWave)];
static void listen(void *) {
    ggwave_setLogFile(NULL);                               /* no ggwave log lines on the console */
    GGWave::Parameters p = GGWave::getDefaultParameters();
    p.payloadLength = -1;                                   /* variable length, up to 140 bytes */
    p.sampleRateInp = RATE; p.sampleRateOut = RATE; p.sampleRate = RATE;
    p.samplesPerFrame = FRAME;
    p.sampleFormatInp = GGWAVE_SAMPLE_FORMAT_I16;
    p.sampleFormatOut = GGWAVE_SAMPLE_FORMAT_I16;
    p.operatingMode = GGWAVE_OPERATING_MODE_RX;
    GGWave::Protocols::rx().disableAll();
    GGWave::Protocols::rx().toggle(GGWAVE_PROTOCOL_AUDIBLE_FAST, true);   /* what the app plays; nothing slower than this, or puck.h needs more room */
    GGWave::Protocols::rx().toggle(GGWAVE_PROTOCOL_AUDIBLE_FASTEST, true);
    i2s_chan_handle_t mine = rx;                            /* the microphone this listening opened */
    GGWave *gg = new (gg_at) GGWave(p);
    ESP_LOGI(TAG, "listening (%s microphone), ggwave uses %d bytes", pdm_mode ? "PDM" : "I2S", gg->heapSize());

    static EXT_RAM_BSS_ATTR sound_joiner joiner;
    sound_reset(&joiner);
    static EXT_RAM_BSS_ATTR int32_t raw[FRAME];
    static EXT_RAM_BSS_ATTR int16_t pcm[FRAME];
    static EXT_RAM_BSS_ATTR char text[8192];
    GGWave::TxRxData got;
    while (running) {
        size_t n = 0;
        if (i2s_channel_read(rx, raw, pdm_mode ? FRAME * 2 : FRAME * 4, &n, pdMS_TO_TICKS(200)) != ESP_OK) { vTaskDelay(pdMS_TO_TICKS(20)); continue; }   /* a read that fails at once must not keep this core from the picture and the touch */
        int k = (int)(n / (pdm_mode ? 2 : 4));
        for (int i = 0; i < k; i++) {
            if (pdm_mode) pcm[i] = ((int16_t *)raw)[i];
            else {
                int32_t v = raw[i] >> 14;                   /* 24-bit microphone in a 32-bit slot, with some gain */
                pcm[i] = v > 32767 ? 32767 : v < -32768 ? -32768 : (int16_t)v;
            }
        }
        STRING_PICK(pcm, k, live_string); live_steps = live_steps + 1;
        sound_hear(*gg, pcm, k);
        int len = gg->rxTakeData(got);
        if (len > 0) {
            int id = len > 1 ? got.data()[1] : -1;             /* the message id: the phone repeats a message with the same id */
            const uint8_t *g0 = (const uint8_t *)got.data();
            if (g0[0] == 0xC6 || g0[0] == 0xC7) {              /* Type live, short: only the new letters */
                static char add[200]; static int live_id = 100000;
                int lr = live_piece(g0, (size_t)len, add, sizeof add);
                if (lr > 0) {
                    memcpy(text, "CARDS:TYPE1:", 12);
                    size_t bl = b32_encode((const uint8_t *)add, (size_t)lr, text + 12, sizeof text - 12);
                    memzero(add, sizeof add);
                    if (bl) send(SOUND_DONE, 0, 0, strdup(text), live_id++);
                    memzero(text, sizeof text);
                } else if (lr == SEAL_OTHER_KEY) send(SOUND_OTHER_KEY, 0, 0, NULL);
                else if (lr < 0) send(SOUND_BAD, 0, 0, NULL);
                memzero(got.data(), (size_t)len);
                continue;
            }
            int r = sound_add(&joiner, got.data(), (size_t)len, text, sizeof text);
            if (r == 1) send(SOUND_DONE, 0, 0, strdup(text), id);
            else if (r == 0) send(SOUND_PROGRESS, joiner.have, joiner.count, partial_on ? partial(&joiner) : NULL, id);
            else if (r == -2) send(SOUND_OTHER_KEY, 0, 0, NULL);
            else send(SOUND_BAD, 0, 0, NULL);
            if (r) memzero(text, sizeof text);
            memzero(got.data(), (size_t)len);
        } else if (len == -1) send(SOUND_BAD, 0, 0, NULL);  /* heard a chirp but couldn't decode it */
    }
    gg->~GGWave();
    sound_forget(); sound_reset(&joiner); live_reset(); memzero(gg_at, sizeof gg_at); memzero(text, sizeof text); memzero(raw, sizeof raw); memzero(pcm, sizeof pcm);   /* also after Back in the middle, and after a message that could not be read */
    if (rx == mine) mic_close();                             /* a newer listening may have opened its own already */
    bool caps = task_caps;
    task = NULL;
    if (caps) vTaskDeleteWithCaps(NULL); else vTaskDelete(NULL);
}

/* Why the last start failed, in a few words, for the screen that says so: 0 none, 1 the microphone would not open,
   2 no memory for the listening. */
static int start_fail;
extern "C" int sound_start_fail(void) { return start_fail; }
extern "C" bool sound_start(void *queue) {
    if (running) return true;
    q = (QueueHandle_t)queue;
    start_fail = 0;
    for (int i = 0; task && i < 50; i++) vTaskDelay(pdMS_TO_TICKS(10));   /* the last listening is still closing: let it finish */
    if (task) { ESP_LOGE(TAG, "the last listening did not stop"); start_fail = 1; return false; }
    mic_close();
    bool open = mic_open_as(setting_mic() == 2);
    if (!open) { vTaskDelay(pdMS_TO_TICKS(60)); open = mic_open_as(setting_mic() == 2); }   /* once more, after a moment */
    if (!open) { ESP_LOGE(TAG, "microphone did not start"); start_fail = 1; return false; }
    running = true;
    live_reset();
    task_caps = false;
    if (xTaskCreatePinnedToCore(listen, "listen", 16384, NULL, 5, &task, 1) == pdPASS) return true;
    task_caps = true;
    /* not enough fast memory for its stack: the slower memory does as well for this */
    if (xTaskCreatePinnedToCoreWithCaps(listen, "listen", 16384, NULL, 5, &task, 1, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT) == pdPASS) return true;
    ESP_LOGE(TAG, "no memory to listen"); task = NULL;
    running = false; mic_close(); start_fail = 2;
    return false;
}

extern "C" void sound_stop(void) { running = false; }
