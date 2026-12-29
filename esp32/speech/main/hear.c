#include "hear.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "driver/i2s_pdm.h"
#include "driver/i2s_std.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "spi_flash_mmap.h"
#include "board.h"
#include "lists.h"
#include "place.h"
#include "sound.h"
#include "tasr_nemo.h"
#include "tinyasr.h"
#include "tinyasr_lm.h"
#include "words.h"
#define TAG "hear"
#define PIECES 1024
#define FRAMES (HEAR_S * 25 / 2 + 8)                        /* one for every 80 ms */
#define WORK (HEAR_S * 57000 + 520000)                      /* the outside memory that the recognizer asks for meanwhile, measured on a computer, and a little more */
#define INSIDE_LEFT 36000                                   /* the screen and the tasks need some of the inside memory too */
#define FRAME 512

static volatile hear_state now; static volatile bool enough, drop; static volatile float loud, spoke, took; static hear_kind kind;
static int mic; static int16_t *pcm; static int many; static char *text; static i2s_chan_handle_t rx; static SemaphoreHandle_t go;
static tasr_nemo_t *model; static tasr_lm_t *lm; static tasr_decoder_t *dec; static const char *piece[PIECES]; static uint8_t piece_len[PIECES];

/* ---------- memory: small and busy things inside while there is room, all else outside. The recognizer counts on finding only zeros in it ---------- */
static void *get(size_t n, int inside) {
    void *p = NULL; if (inside && n <= 48 * 1024 && heap_caps_get_free_size(MALLOC_CAP_INTERNAL) > n + INSIDE_LEFT) p = heap_caps_aligned_calloc(16, 1, n ? n : 16, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    return p ? p : heap_caps_aligned_calloc(16, 1, n ? n : 16, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
}
static void give(void *p) { heap_caps_free(p); }
static void *get_outside(unsigned n) { return heap_caps_malloc(n, MALLOC_CAP_SPIRAM); }

/* ---------- the model, in the flash beside this program ---------- */
static const uint8_t *mapped(uint32_t at, uint32_t at2, uint32_t first, uint32_t size) {   /* size bytes as one piece, of which only the first ones lie at the first place */
    const int n = (int)((size + 0xffff) >> 16); int *page = malloc(sizeof(int) * n); const void *p = NULL; spi_flash_mmap_handle_t h; if (!page) return NULL;
    for (int i = 0; i < n; i++) page[i] = (int)(((uint32_t)i << 16) < first ? (at >> 16) + i : (at2 >> 16) + i - (first >> 16));
    const esp_err_t e = spi_flash_mmap_pages(page, n, SPI_FLASH_MMAP_DATA, &p, &h); free(page); if (e != ESP_OK) ESP_LOGE(TAG, "mapping: %s", esp_err_to_name(e)); return e == ESP_OK ? p : NULL;
}
static bool pieces(const uint8_t *b) {                      /* the letters of its 1,024 pieces, each with its length before it */
    size_t p = PLACE_PIECES; for (int i = 0; i < PIECES; i++) { if (p >= PLACE_MODEL_SIZE || b[p] >= 40) return false; piece[i] = (const char *)b + p + 1; piece_len[i] = b[p]; p += 1 + b[p]; } return true;
}
static hear_state load(void) {
    const esp_partition_t *own = esp_ota_get_running_partition(); const uint8_t *m = mapped(own->address + PLACE_MODEL, PLACE_REST, PLACE_FIRST, PLACE_MODEL_SIZE), *l = mapped(PLACE_REST + PLACE_LM, 0, PLACE_LM_SIZE + 0x10000, PLACE_LM_SIZE);
    if (!m || !l || memcmp(m, "TNM1", 4)) return HEAR_NO_MODEL; model = tasr_nemo_load(m, PLACE_MODEL_SIZE); if (!model || !pieces(m)) return HEAR_NO_MODEL;
    lm = tasr_lm_load(l, PLACE_LM_SIZE); if (!lm) return HEAR_NO_MODEL; tasr_lm_to_ram(lm); dec = tasr_decoder_create(lm, PIECES + 1, 4, 6, tasr_lm_weight(lm, .3f), tasr_lm_bonus(lm, 1)); if (!dec) return HEAR_NO_MEMORY;
    const size_t left = heap_caps_get_free_size(MALLOC_CAP_SPIRAM), keep = WORK + sizeof(float) * (PIECES + 1) * FRAMES + 250000;
    const size_t moved = left > keep ? tasr_nemo_place_weights(model, left - keep) : 0;
    ESP_LOGI(TAG, "%u of %u bytes of the model in the outside memory, left: %u outside, %u inside", (unsigned)moved, (unsigned)tasr_nemo_weight_bytes(model), (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM), (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL)); return HEAR_IDLE;
}

/* ---------- the microphone: as Jonemo's own recorder opens it (main/audio_rx.cpp) ---------- */
static bool mic_open(int k) {
    i2s_chan_config_t cc = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER); if (i2s_new_channel(&cc, NULL, &rx) != ESP_OK) return false; esp_err_t e;
    if (k == 2) {
        i2s_pdm_rx_config_t c = { .clk_cfg = I2S_PDM_RX_CLK_DEFAULT_CONFIG(SOUND_IN), .slot_cfg = I2S_PDM_RX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO), .gpio_cfg = { .clk = MIC_PIN_WS, .din = MIC_PIN_DIN } };
        e = i2s_channel_init_pdm_rx_mode(rx, &c);
    } else {
        i2s_std_config_t c = { .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(SOUND_IN), .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO), .gpio_cfg = { .mclk = I2S_GPIO_UNUSED, .bclk = MIC_PIN_BCLK, .ws = MIC_PIN_WS, .dout = I2S_GPIO_UNUSED, .din = MIC_PIN_DIN } };
        c.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT; e = i2s_channel_init_std_mode(rx, &c);
    }
    if (e != ESP_OK || i2s_channel_enable(rx) != ESP_OK) { i2s_del_channel(rx); rx = NULL; return false; } gpio_pulldown_en(MIC_PIN_DIN); return true;
}
static void mic_close(void) { if (!rx) return; i2s_channel_disable(rx); i2s_del_channel(rx); rx = NULL; }
static int mic_read(int32_t *b) {
    size_t got = 0; const int each = mic == 2 ? 2 : 4; if (i2s_channel_read(rx, b, FRAME * each, &got, pdMS_TO_TICKS(100)) != ESP_OK) return 0; const int n = (int)got / each;
    if (mic == 2) for (int i = n; i-- > 0;) b[i] = ((int16_t *)b)[i]; else for (int i = 0; i < n; i++) b[i] >>= 14; return n;
}
static bool lives(int k) {                                  /* a real one is never quite still; an empty input reads one number for ever, or the ends */
    static int32_t b[FRAME]; const int had = mic; if (!mic_open(k)) return false; mic = k; int moves = 0, all = 0; for (int j = 0; j < 14; j++) { const int n = mic_read(b); if (j > 5) for (int i = 1; i < n; i++, all++) moves += b[i] != b[i - 1] && abs((int)b[i]) < 32000; } mic_close(); mic = had; return all && moves > all / 4;
}
static void listen(void) {
    static int32_t b[FRAME]; static int16_t out[FRAME]; static sound_way w; memset(&w, 0, sizeof w); many = 0; if (!mic_open(mic)) { now = HEAR_NO_MIC; return; }
    for (int i = 0; i < 4; i++) mic_read(b);                /* its first moment is a click */
    for (int idle = 0; !enough && !drop && many < HEAR_S * SOUND_OUT;) {
        const int n = mic_read(b); if (!n) { if (++idle > 20) { mic_close(); now = HEAR_NO_MIC; return; } continue; } idle = 0; const int k = sound_down(&w, b, n, out); float sum = 0;
        for (int i = 0; i < k && many < HEAR_S * SOUND_OUT; i++) { pcm[many++] = out[i]; sum += (float)out[i] * out[i]; }
        const float db = 10 * log10f(sum / (k ? k : 1) + 1); loud = loud * .6f + .4f * fmaxf(0, fminf(1, (db - 28) / 40)); spoke = (float)many / SOUND_OUT;
    }
    mic_close(); loud = 0;
}
static void think(void) {
    const int64_t t0 = esp_timer_get_time(); text[0] = 0; if (many < SOUND_OUT * 3 / 10) { now = HEAR_NOTHING; return; } sound_even(pcm, many);
    if (kind == HEAR_ANY) tasr_nemo_transcribe(model, pcm, many, dec, text, HEAR_TEXT, NULL, 0, NULL);
    else {
        float *l = heap_caps_malloc(sizeof(float) * (PIECES + 1) * FRAMES, MALLOC_CAP_SPIRAM); int frames = 0; if (!l) { now = HEAR_NO_MEMORY; return; }
        tasr_nemo_transcribe(model, pcm, many, NULL, text, HEAR_TEXT, l, FRAMES, &frames); text[0] = 0; static int16_t w[200];
        const word_list list = kind == HEAR_SEED ? (word_list){ WORDS_SEED, sizeof WORDS_SEED / sizeof *WORDS_SEED } : (word_list){ WORDS_STORY, sizeof WORDS_STORY / sizeof *WORDS_STORY };
        const int n = words_find(&list, l, frames < FRAMES ? frames : FRAMES, PIECES, piece, piece_len, w, 200, get_outside, give); heap_caps_free(l); if (n < 0) { now = HEAR_NO_MEMORY; return; }
        for (int i = 0; i < n; i++) { if (i) strlcat(text, " ", HEAR_TEXT); const size_t at = strlen(text); strlcat(text, list.word[w[i]], HEAR_TEXT); if (kind == HEAR_STORY) for (size_t j = 0; j < sizeof WORDS_NAMES / sizeof *WORDS_NAMES; j++) if (!strcmp(WORDS_NAMES[j], list.word[w[i]])) text[at] -= 32; }
    }
    memset(pcm, 0, sizeof(int16_t) * many); took = (float)(esp_timer_get_time() - t0) / 1e6f; ESP_LOGI(TAG, "%.1f s of speech read in %.1f s", spoke, took); now = text[0] ? HEAR_DONE : HEAR_NOTHING;
}
static void task(void *arg) {
    tasr_alloc = get; tasr_free = give; hear_state s = load(); if (s == HEAR_IDLE && !mic) { mic = lives(1) ? 1 : lives(2) ? 2 : 0; if (!mic) s = HEAR_NO_MIC; } now = s; if (s != HEAR_IDLE) vTaskDelete(NULL);
    for (;;) { xSemaphoreTake(go, portMAX_DELAY); listen(); if (now == HEAR_NO_MIC) continue; if (drop) { memset(pcm, 0, sizeof(int16_t) * many); now = HEAR_IDLE; continue; } now = HEAR_THINKS; think(); }
}
bool hear_begin(int m) {
    mic = m; now = HEAR_THINKS; go = xSemaphoreCreateBinary(); pcm = heap_caps_calloc(HEAR_S * SOUND_OUT, sizeof *pcm, MALLOC_CAP_SPIRAM); text = heap_caps_calloc(1, HEAR_TEXT, MALLOC_CAP_SPIRAM);
    if (!pcm || !text || !go || xTaskCreatePinnedToCore(task, "hear", 32768, NULL, 2, NULL, 1) != pdPASS) { now = HEAR_NO_MEMORY; return false; } return true;
}
void hear_listen(hear_kind k) { kind = k; enough = drop = false; loud = spoke = took = 0; now = HEAR_LISTENS; xSemaphoreGive(go); }
void hear_enough(void) { enough = true; } void hear_drop(void) { drop = true; }
hear_state hear_now(void) { return now; }
const char *hear_text(void) { return text; }
float hear_loud(void) { return loud; } float hear_spoke(void) { return spoke; } float hear_took(void) { return took; }
