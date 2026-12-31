/*
 * boardver.c - the two choices that differ between the seller's board versions, kept in flash (NVS).
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include <string.h>
#include "nvs.h"
#include "driver/gpio.h"
#include "esp_system.h"
#include "esp_log.h"
#include "board.h"
#include "boards.h"
#include "boardver.h"
#include "settings_defaults.h"

static const char *TAG = "settings";
static uint8_t screen, mic, bright; static bool plain;
static bool resets(const char *key) { static const char *const all[] = { SET_RESETS, "paln" }; for (size_t i = 0; i < sizeof all / sizeof *all; i++) if (!strcmp(all[i], key)) return true; return false; }
void settings_plain(bool on) { plain = on; }

static uint8_t get(const char *k) {
    uint8_t v = 0; nvs_handle_t h;
    if (nvs_open("puck", NVS_READONLY, &h) == ESP_OK) { nvs_get_u8(h, k, &v); nvs_close(h); }
    return (v == 1 || v == 2) ? v : 0;
}
static void put(const char *k, uint8_t v) {
    nvs_handle_t h;
    if (nvs_open("puck", NVS_READWRITE, &h) == ESP_OK) {
        if (v) nvs_set_u8(h, k, v); else nvs_erase_key(h, k);
        nvs_commit(h); nvs_close(h);
    }
}

void settings_load(void) {
    esp_err_t e = nvs_flash_init();
    if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) { nvs_flash_erase(); nvs_flash_init(); }
    screen = get("screen"); mic = get("mic");
    { nvs_handle_t h; uint8_t v = 0;
      if (nvs_open("puck", NVS_READONLY, &h) == ESP_OK) { nvs_get_u8(h, "bright", &v); nvs_close(h); }
      bright = v ? bright_near(v) : 0; }
    ESP_LOGI(TAG, "screen setting %d, microphone %d (0 = not chosen yet)", screen, mic);
}
int setting_screen(void) { return screen; }
int setting_mic(void) { return mic; }
void setting_save_screen(int v) { screen = (uint8_t)v; put("screen", screen); }
void setting_save_mic(int v) { mic = (uint8_t)v; put("mic", mic); }
int setting_brightness(void) { return bright && !plain ? bright : SET_DEF_BRIGHTNESS; }   /* 50% to start, from shared/settings.js; a factory reset goes back to it */
void setting_save_brightness(int v) {
    v = bright_near(v); if (plain || v == setting_brightness()) return;
    bright = (uint8_t)v;
    nvs_handle_t h;
    if (nvs_open("puck", NVS_READWRITE, &h) == ESP_OK) { nvs_set_u8(h, "bright", bright); nvs_commit(h); nvs_close(h); }
}

/* Settings that are whole numbers: the screen angle and the dim and turn-off timers. */
int setting_int(const char *key, int def) {
    int32_t v = def; nvs_handle_t h; if (plain && resets(key)) return def;
    if (nvs_open("puck", NVS_READONLY, &h) == ESP_OK) { if (nvs_get_i32(h, key, &v) != ESP_OK) v = def; nvs_close(h); }
    return (int)v;
}
void setting_save_int(const char *key, int v) {
    nvs_handle_t h; if (plain) return;
    if (nvs_open("puck", NVS_READWRITE, &h) == ESP_OK) { nvs_set_i32(h, key, v); nvs_commit(h); nvs_close(h); }
}

/* A short text: the name of a wallet */
bool setting_text(const char *key, char *b, size_t n) { nvs_handle_t h; b[0] = 0; if (nvs_open("puck", NVS_READONLY, &h) != ESP_OK) return false; if (nvs_get_str(h, key, b, &n) != ESP_OK) b[0] = 0; nvs_close(h); return b[0]; }
void setting_save_text(const char *key, const char *t) { nvs_handle_t h; if (plain || nvs_open("puck", NVS_READWRITE, &h) != ESP_OK) return; if (nvs_set_str(h, key, t) == ESP_OK) nvs_commit(h); nvs_close(h); }

/* What was signed, for payment.c: hashes only */
bool signed_load(void *b, size_t n) { nvs_handle_t h; size_t k = n; if (nvs_open("puck", NVS_READONLY, &h) != ESP_OK) return false; const bool ok = nvs_get_blob(h, "signed", b, &k) == ESP_OK && k == n; nvs_close(h); if (!ok) memset(b, 0, n); return ok; }
bool signed_save(void *b, size_t n) { nvs_handle_t h; if (nvs_open("puck", NVS_READWRITE, &h) != ESP_OK) return false; const bool ok = nvs_set_blob(h, "signed", b, n) == ESP_OK && nvs_commit(h) == ESP_OK; nvs_close(h); return ok; }

void setting_erase(const char *key) {                       /* a setting gone: it reads as its default again */
    nvs_handle_t h; if (plain) return;
    if (nvs_open("puck", NVS_READWRITE, &h) == ESP_OK) { if (nvs_erase_key(h, key) == ESP_OK) nvs_commit(h); nvs_close(h); }
}

static void watch(void *arg) {
    int held = 0;
    for (;;) {
        held = gpio_get_level(board->boot) == 0 ? held + 50 : 0;
        if (held >= 3000) {
            ESP_LOGI(TAG, "BOOT held: setup again");
            put("screen", 0); put("mic", 0);
            vTaskDelay(pdMS_TO_TICKS(100));
            esp_restart();
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void settings_button_start(void) {
    gpio_config_t g = { .pin_bit_mask = 1ULL << board->boot, .mode = GPIO_MODE_INPUT, .pull_up_en = GPIO_PULLUP_ENABLE };
    gpio_config(&g);
    xTaskCreate(watch, "button", 4096, NULL, 3, NULL);
}
