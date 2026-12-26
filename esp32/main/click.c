/*
 * click.c - the click of the click wheel, played on the headphone jack.
 *
 * The sound is made here from a formula, not copied from any recording: about 12 ms of
 *   noise x e^(-t/0.6 ms) x 0.7  +  sin(3200 Hz) x e^(-t/1.2 ms) x 0.55  +  sin(1150 Hz) x e^(-t/2.5 ms) x 0.25,
 * then a gentle high-pass (each sample minus 0.6 x the one before). The preview page plays the same formula.
 *
 * The DAC is the board's PCM5100A on I2S port 1 (the microphone has port 0). It makes its own clock
 * from BCLK, so MCLK is not driven. GPIO 48 is its mute line: high = sound on.
 * The board has no speaker: the click is heard only with headphones in the jack.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "board.h"
#include "click.h"
#include "recorder.h"

#define RATE      48000
#define FRAMES    (RATE * 12 / 1000)            /* 12 ms */
#define CHUNK     480                             /* 10 ms of a recording at a time */
#define LOUDNESS  0.45f                          /* of full scale; headphones are close to the ear */

static i2s_chan_handle_t tx;
static int16_t *sound;                           /* stereo, left and right the same */
static TaskHandle_t player;

static void make_click(void) {
    uint32_t s = 0x2545F491;                     /* fixed seed: every click sounds the same */
    float prev = 0;
    for (int k = 0; k < FRAMES; k++) {
        float t = (float)k / RATE;
        s = s * 1664525u + 1013904223u;
        float noise = ((s >> 8) / 8388608.0f) - 1.0f;
        float raw = noise * expf(-t / 0.0006f) * 0.7f
                  + sinf(2 * (float)M_PI * 3200 * t) * expf(-t / 0.0012f) * 0.55f
                  + sinf(2 * (float)M_PI * 1150 * t) * expf(-t / 0.0025f) * 0.25f;
        float v = (raw - prev * 0.6f) * LOUDNESS; prev = raw;
        if (v > 1) v = 1;
        if (v < -1) v = -1;
        sound[2 * k] = sound[2 * k + 1] = (int16_t)(v * 32767);
    }
}

static void play_task(void *arg) {
    static int16_t chunk[CHUNK * 2]; size_t done; int at = FRAMES;                                  /* at: how far a click inside a recording has come */
    for (;;) {
        uint32_t bits = 0; xTaskNotifyWait(0, 0xffffffff, &bits, rec_sounds() ? 0 : portMAX_DELAY);   /* bit 1 a click, bit 2 a recording to play */
        if (!rec_sounds()) { if (bits & 1) i2s_channel_write(tx, sound, FRAMES * 4, &done, pdMS_TO_TICKS(100)); at = FRAMES; continue; }
        if (bits & 1) at = 0;
        const int n = FRAMES - at < CHUNK ? FRAMES - at : CHUNK; memset(chunk, 0, sizeof chunk); memcpy(chunk, sound + 2 * at, n * 4); at += n;
        rec_mix(chunk, CHUNK); i2s_channel_write(tx, chunk, sizeof chunk, &done, pdMS_TO_TICKS(100));
    }
}

bool click_start(void) {
    if (player) return true;
    sound = malloc(FRAMES * 4);
    if (!sound) return false;
    make_click();
    i2s_chan_config_t cc = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_1, I2S_ROLE_MASTER);
    cc.auto_clear = true;                        /* silence between clicks */
    cc.dma_frame_num = 240;
    if (i2s_new_channel(&cc, &tx, NULL) != ESP_OK) return false;
    i2s_std_config_t sc = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(RATE),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = { .mclk = I2S_GPIO_UNUSED, .bclk = DAC_PIN_BCLK, .ws = DAC_PIN_WS,
                      .dout = DAC_PIN_DOUT, .din = I2S_GPIO_UNUSED },
    };
    if (i2s_channel_init_std_mode(tx, &sc) != ESP_OK || i2s_channel_enable(tx) != ESP_OK) {
        i2s_del_channel(tx); tx = NULL; return false;
    }
    gpio_config_t g = { .pin_bit_mask = 1ULL << DAC_PIN_MUTE, .mode = GPIO_MODE_OUTPUT };
    gpio_config(&g);
    gpio_set_level(DAC_PIN_MUTE, 1);             /* sound on */
    xTaskCreate(play_task, "click", 3072, NULL, 5, &player);
    ESP_LOGI("click", "headphone click ready");
    return true;
}

void click_play(void) { if (player) xTaskNotify(player, 1, eSetBits); }
void click_more(void) { if (player) xTaskNotify(player, 2, eSetBits); }
