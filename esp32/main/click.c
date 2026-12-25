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
 *
 * Sleeping sounds (Ofir 03:06, 03:11, 03:21): while the eyes sleep, one of the app's five kinds, made from tones and
 * filtered noise (see "the sleeping sounds" below).
 */
#include <math.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "board.h"
#include "click.h"

#define RATE      48000
#define FRAMES    (RATE * 12 / 1000)            /* 12 ms */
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

/* ---- the sleeping sounds ---- */
/* The app's five kinds of sleeping sound (js/circle.js, v1.0.367), the same tones made here: all low, no whistle.
   0 Soft breathing: band-passed noise, in for 1.6 to 2.2 s at 180-520 Hz, a 0.25 s gap, out for 2.2 to 2.9 s at
     140-420 Hz, then a pause of 1.2 to 2.6 s.
   1 Breathing with mm: the same, and every 3 or 4 breaths a soft "mm" (triangle 165-195 Hz, falling to 0.82 of it
     over 0.9 s).
   2 Soft purr: a 62-74 Hz sawtooth, low-passed at 420 Hz, its loudness wobbling 21 to 25 times a second, 3.4 to 4.4 s.
   3 Snore: a purring snore in (sawtooth 95 to 120 Hz, low-pass 480, 22 Hz purr), a contented "hmm-mm" every third
     breath and a mumble (220, 200, 240, 185 Hz) every fifth.
   4 Dreamy mix (the default): soft breathing, and every 3 to 5 breaths one of a sigh, a lip smack, a giggle (270, 300,
     260 Hz), a tiny yawn (190 to 280 to 150 Hz) or a mumble.
   Each tone glides exponentially from its first pitch to its last, rises to its loudness over a part of its length,
   then falls to nothing at its end, as Web Audio's ramps do. */
#define CHUNK 480                                /* 10 ms */
enum { SAW, SINE, TRI, NOISE };
typedef struct { bool on; int type; float f0, f1, t0, len, vol, att, lp, wob, wob_amt, purr, lo, ph, wph, pph, y1, y2, h1, h2; } voice;
#define NV 14
static voice vs[NV];
static volatile bool snooze;                     /* asked for */
static volatile int sz_kind = 4, sz_preview;     /* sz_preview: samples of a preview still to play */
static float sz_gain, sz_now, sz_next; static int sz_n, sz_ev_in = 4;
static uint32_t sz_rand = 0x9E3779B9;
static float rnd(float a, float b) { sz_rand = sz_rand * 1664525u + 1013904223u; return a + (b - a) * ((sz_rand >> 8) / 16777216.0f); }
static void add(voice v) { for (int i = 0; i < NV; i++) if (!vs[i].on) { v.on = true; if (!v.wob_amt) v.wob_amt = v.f0 * 0.05f; vs[i] = v; return; } }
static void tone(int type, float f0, float f1, float t0, float len, float vol, float att, float lp) {
    add((voice){ .type = type, .f0 = f0, .f1 = f1, .t0 = t0, .len = len, .vol = vol, .att = att, .lp = lp });
}
static void breath_noise(float t0, float len, float lo, float hi, float vol, float att) {
    add((voice){ .type = NOISE, .f0 = 1, .f1 = 1, .t0 = t0, .len = len, .vol = vol, .att = att, .lp = hi, .lo = lo });
}
static float soft_breath(float t) {              /* one soft breath; returns when the next may start */
    float in = rnd(1.6f, 2.2f), out = rnd(2.2f, 2.9f);
    breath_noise(t, in, 180, 520, 0.55f, 0.5f);
    breath_noise(t + in + 0.25f, out, 140, 420, 0.5f, 0.35f);
    return t + in + 0.25f + out + rnd(1.2f, 2.6f);
}
static void mumble4(float t, const float *n) { for (int i = 0; i < 4; i++) tone(TRI, n[i], n[i] * 0.9f, t + i * 0.16f, 0.14f, 0.06f, 0.3f, 900); }
static float next_sound(float t) {
    sz_n++;
    if (sz_kind == 0) return soft_breath(t);
    if (sz_kind == 1) {
        float nx = soft_breath(t);
        if (--sz_ev_in <= 0) { float f = rnd(165, 195); tone(TRI, f, f * 0.82f, nx - 1.0f, 0.9f, 0.08f, 0.3f, 900); sz_ev_in = sz_n % 2 ? 3 : 4; }
        return nx;
    }
    if (sz_kind == 2) {
        float len = rnd(3.4f, 4.4f), f = rnd(62, 74);
        add((voice){ .type = SAW, .f0 = f, .f1 = f * 0.97f, .t0 = t, .len = len, .vol = 0.2f, .att = 0.45f, .lp = 420, .purr = rnd(21, 25) });
        return t + len + rnd(0.8f, 1.6f);
    }
    if (sz_kind == 3) {
        add((voice){ .type = SAW, .f0 = 95, .f1 = 120, .t0 = t, .len = 1.3f, .vol = 0.16f, .att = 0.6f, .lp = 480, .purr = 22 });
        if (sz_n % 3 == 2) {
            add((voice){ .type = TRI, .f0 = 260, .f1 = 240, .t0 = t + 3.0f, .len = 0.32f, .vol = 0.09f, .att = 0.35f, .lp = 1200, .wob = 6, .wob_amt = 6 });
            add((voice){ .type = TRI, .f0 = 230, .f1 = 190, .t0 = t + 3.36f, .len = 0.5f, .vol = 0.08f, .att = 0.35f, .lp = 1100, .wob = 5, .wob_amt = 6 });
        }
        if (sz_n % 5 == 4) { static const float n[4] = { 220, 200, 240, 185 }; mumble4(t + 3.1f, n); }
        return t + rnd(4.2f, 4.9f);
    }
    float nx = soft_breath(t);                    /* 4: the dreamy mix */
    if (--sz_ev_in <= 0) {
        float e = nx - rnd(1.1f, 1.6f); int which = (int)rnd(0, 4.99f);
        if (which == 0) { breath_noise(e, 1.4f, 200, 600, 0.6f, 0.2f); tone(TRI, 220, 150, e + 0.1f, 1.0f, 0.04f, 0.2f, 800); }   /* a sigh */
        else if (which == 1) { breath_noise(e, 0.05f, 800, 2500, 0.5f, 0.1f); breath_noise(e + 0.12f, 0.05f, 800, 2500, 0.4f, 0.1f); }   /* a lip smack */
        else if (which == 2) { static const float g[3] = { 270, 300, 260 }; for (int i = 0; i < 3; i++) tone(TRI, g[i], g[i] * 0.95f, e + i * 0.15f, 0.1f, 0.06f, 0.3f, 1000); }   /* a giggle */
        else if (which == 3) { tone(TRI, 190, 280, e, 0.5f, 0.07f, 0.5f, 900); tone(TRI, 280, 150, e + 0.5f, 0.8f, 0.07f, 0.1f, 900); }   /* a tiny yawn */
        else { static const float n[4] = { 220, 200, 240, 185 }; mumble4(e, n); }   /* a mumble */
        sz_ev_in = 3 + (int)rnd(0, 2.99f);
    }
    return nx;
}
static float voice_step(voice *v, float dt) {
    float x = (sz_now - v->t0) / v->len;
    if (x < 0) return 0;
    if (x > 1) { v->on = false; return 0; }
    float w;
    if (v->type == NOISE) {                       /* band-passed noise: low-passed at hi, less low-passed at lo */
        sz_rand = sz_rand * 1664525u + 1013904223u; float n = ((sz_rand >> 8) / 8388608.0f) - 1.0f;
        float kh = 1 - expf(-2 * (float)M_PI * v->lp * dt), kl = 1 - expf(-2 * (float)M_PI * v->lo * dt);
        v->y1 += (n - v->y1) * kh; v->y2 += (v->y1 - v->y2) * kh;
        v->h1 += (v->y2 - v->h1) * kl; v->h2 += (v->h1 - v->h2) * kl;
        w = (v->y2 - v->h2) * 1.6f;
    } else {
        float f = v->f0 * powf(v->f1 / v->f0, x);
        if (v->wob) { v->wph += 2 * (float)M_PI * v->wob * dt; f += sinf(v->wph) * v->wob_amt; }
        v->ph += f * dt; v->ph -= floorf(v->ph);   /* phase in turns */
        float raw = v->type == SAW ? 2 * v->ph - 1 : v->type == SINE ? sinf(2 * (float)M_PI * v->ph) : 1 - 4 * fabsf(v->ph - 0.5f);
        float k = 1 - expf(-2 * (float)M_PI * v->lp * dt);   /* two one-pole low-passes, close to Web Audio's */
        v->y1 += (raw - v->y1) * k; v->y2 += (v->y1 - v->y2) * k; w = v->y2;
    }
    float g = x < v->att ? v->vol * x / v->att : v->vol * (1 - x) / (1 - v->att);
    if (v->purr) { v->pph += 2 * (float)M_PI * v->purr * dt; g += v->vol * 0.6f * sinf(v->pph); if (g < 0) g = 0; }
    return w * g;
}
static void snooze_chunk(int16_t *out, const int16_t *click, int click_n) {   /* click_n frames of click to mix in */
    const float dt = 1.0f / RATE;
    for (int k = 0; k < CHUNK; k++) {
        bool want = snooze || sz_preview > 0;
        if (sz_preview > 0) sz_preview--;
        sz_gain += ((want ? 1.0f : 0.0f) - sz_gain) * (want ? 0.0005f : 0.0003f);
        if (want && sz_now >= sz_next) sz_next = next_sound(sz_now + 0.05f);
        float v = 0;
        for (int i = 0; i < NV; i++) if (vs[i].on) v += voice_step(&vs[i], dt);
        sz_now += dt;
        v *= 1.4f * sz_gain;                     /* about a third of full scale at the loudest, for headphones */
        float c = (click && k < click_n) ? click[2 * k] / 32767.0f : 0;
        v += c;
        if (v > 1) v = 1;
        if (v < -1) v = -1;
        out[2 * k] = out[2 * k + 1] = (int16_t)(v * 32767);
    }
    if (!snooze && sz_preview <= 0 && sz_gain < 0.001f) { for (int i = 0; i < NV; i++) vs[i].on = false; sz_now = sz_next = 0; sz_n = 0; }
}
void sleep_sound_kind(int kind) { if (kind >= 0 && kind < 5) sz_kind = kind; }
void sleep_sound_preview(int kind) {             /* 9 s of that kind, from its start */
    sleep_sound_kind(kind);
    for (int i = 0; i < NV; i++) vs[i].on = false;
    sz_now = sz_next = 0; sz_n = 0; sz_ev_in = 2; sz_gain = 0.3f; sz_preview = 9 * RATE;
    if (player) xTaskNotify(player, 2, eSetBits);
}
void sleep_sound(bool on) { if (on == snooze) return; snooze = on; if (player) xTaskNotify(player, 2, eSetBits); }

static void play_task(void *arg) {
    static int16_t chunk[CHUNK * 2];
    int click_left = -1;                         /* frames of a click still to play inside the breathing */
    for (;;) {
        if (!snooze && sz_preview <= 0 && sz_gain < 0.001f) {   /* quiet: wait for a click, for sleep or for a preview */
            uint32_t bits = 0; sz_gain = 0;
            xTaskNotifyWait(0, 0xffffffff, &bits, portMAX_DELAY);
            if (bits & 1) { size_t done; i2s_channel_write(tx, sound, FRAMES * 4, &done, pdMS_TO_TICKS(100)); }
            continue;
        }
        uint32_t bits = 0;
        if (xTaskNotifyWait(0, 0xffffffff, &bits, 0) == pdTRUE && (bits & 1)) click_left = 0;
        const int16_t *c = NULL; int cn = 0;
        if (click_left >= 0) { c = sound + 2 * click_left; cn = FRAMES - click_left; click_left += CHUNK; if (click_left >= FRAMES) click_left = -1; }
        snooze_chunk(chunk, c, cn);
        size_t done; i2s_channel_write(tx, chunk, sizeof chunk, &done, pdMS_TO_TICKS(100));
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
