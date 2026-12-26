#include "net.h"
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs.h"
#include "esp_heap_caps.h"
#include <stdio.h>
#define TAG "net"
#define HAVE_IP 1
#define GONE    2                                           /* it was refused, or dropped */

static esp_netif_t *own, *home;
static bool up, once;                                       /* up: the radio's part has its memory; once: what is made a single time for good */
static EventGroupHandle_t ev;
static volatile int why;                                    /* the reason of the last GONE */
static volatile bool joining;
volatile bool net_phone_here;
/* Which step of turning Wi-Fi on failed, with its own name for why and the inside memory left then (all of it, and the largest piece) */
static char fault[96];
const char *net_fault(void) { return fault[0] ? fault : NULL; }
bool net_step(const char *what, esp_err_t e) {
    if (e == ESP_OK) return true;
    snprintf(fault, sizeof fault, "%s: %s, %u KB free, %u in one piece", what, esp_err_to_name(e) + (strncmp(esp_err_to_name(e), "ESP_", 4) ? 0 : 4), (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) / 1024), (unsigned)(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) / 1024));
    ESP_LOGE(TAG, "%s", fault); return false;
}

bool net_known(char *name, size_t cap) {
    char n[33] = ""; size_t len = sizeof n; nvs_handle_t h; if (nvs_open("net", NVS_READONLY, &h) != ESP_OK) return false;
    const bool ok = nvs_get_str(h, "ssid", n, &len) == ESP_OK && n[0]; nvs_close(h); if (ok && name) strlcpy(name, n, cap); return ok;
}
bool net_save(const char *name, const char *pass) {
    nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return false;
    const bool ok = nvs_set_str(h, "ssid", name) == ESP_OK && nvs_set_str(h, "pass", pass) == ESP_OK && nvs_commit(h) == ESP_OK; nvs_close(h); return ok;
}
void net_forget(void) { nvs_handle_t h; if (nvs_open("net", NVS_READWRITE, &h) != ESP_OK) return; nvs_erase_all(h); nvs_commit(h); nvs_close(h); }

static void on_wifi(void *arg, esp_event_base_t base, int32_t id, void *data) {
    if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) xEventGroupSetBits(ev, HAVE_IP);
    else if (base != WIFI_EVENT) return;
    else if (id == WIFI_EVENT_AP_STACONNECTED) net_phone_here = true;
    else if (id == WIFI_EVENT_AP_STADISCONNECTED) net_phone_here = false;
    else if (id == WIFI_EVENT_STA_DISCONNECTED && joining) { why = ((wifi_event_sta_disconnected_t *)data)->reason; xEventGroupSetBits(ev, GONE); }
}
static bool start(wifi_mode_t mode) {
    if (!once) {
        if (!net_step("Network", esp_netif_init())) return false; const esp_err_t e = esp_event_loop_create_default(); if (e != ESP_ERR_INVALID_STATE && !net_step("Events", e)) return false;
        if (!(ev = xEventGroupCreate())) return net_step("Events", ESP_ERR_NO_MEM); esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi, NULL); esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi, NULL); once = true;
    }
    if (up) return true;
    wifi_init_config_t c = WIFI_INIT_CONFIG_DEFAULT(); c.nvs_enable = false; if (!net_step("Wi-Fi", esp_wifi_init(&c))) { esp_wifi_deinit(); return false; } up = true;
    home = esp_netif_create_default_wifi_sta(); if (mode != WIFI_MODE_STA) own = esp_netif_create_default_wifi_ap();
    return net_step("Storage", esp_wifi_set_storage(WIFI_STORAGE_RAM)) && net_step("Mode", esp_wifi_set_mode(mode));
}
void net_off(void) {
    if (!up) return; joining = false; esp_wifi_stop(); if (own) esp_netif_destroy_default_wifi(own); if (home) esp_netif_destroy_default_wifi(home); own = home = NULL;
    esp_wifi_deinit(); up = net_phone_here = false; ESP_LOGI(TAG, "Wi-Fi off");
}
bool net_own(const char *name, const char *pass) {
    net_off(); if (!start(WIFI_MODE_APSTA)) { net_off(); return false; }
    wifi_config_t c = { 0 }; c.ap.ssid_len = strlcpy((char *)c.ap.ssid, name, sizeof c.ap.ssid); strlcpy((char *)c.ap.password, pass, sizeof c.ap.password);
    c.ap.channel = 6; c.ap.max_connection = 1; c.ap.authmode = WIFI_AUTH_WPA2_PSK; c.ap.pmf_cfg.required = false;
    if (!net_step("Own network", esp_wifi_set_config(WIFI_IF_AP, &c)) || !net_step("Radio", esp_wifi_start())) { net_off(); return false; } fault[0] = 0; ESP_LOGI(TAG, "own network on: %s", name); return true;
}
int net_look(net_seen_t *out, int max) {
    if (!up || esp_wifi_scan_start(NULL, true) != ESP_OK) return 0; uint16_t n = 24; wifi_ap_record_t *r = calloc(n, sizeof *r); if (!r) { esp_wifi_clear_ap_list(); return 0; }
    int k = 0; if (esp_wifi_scan_get_ap_records(&n, r) != ESP_OK) n = 0;
    for (int i = 0; i < n && k < max; i++) {                /* they come strongest first; one name with several boxes is one network */
        if (!r[i].ssid[0]) continue; int j = 0; while (j < k && strcmp(out[j].name, (char *)r[i].ssid)) j++; if (j < k) continue;
        strlcpy(out[k].name, (char *)r[i].ssid, sizeof out[k].name); out[k].strength = r[i].rssi; out[k++].open = r[i].authmode == WIFI_AUTH_OPEN;
    }
    free(r); return k;
}
net_result net_join(const char *name, const char *pass, int ms) {
    char n[33] = "", p[65] = "";
    if (name) { strlcpy(n, name, sizeof n); strlcpy(p, pass ? pass : "", sizeof p); }
    else { nvs_handle_t h; if (nvs_open("net", NVS_READONLY, &h) == ESP_OK) { size_t a = sizeof n, b = sizeof p; if (nvs_get_str(h, "ssid", n, &a) != ESP_OK) n[0] = 0; if (nvs_get_str(h, "pass", p, &b) != ESP_OK) p[0] = 0; nvs_close(h); } }
    const bool alone = !up; net_result res = NET_NO_ANSWER; if (!n[0]) return NET_NO_SUCH; if (!start(WIFI_MODE_STA)) { net_off(); return NET_NO_ANSWER; }
    wifi_config_t c = { 0 }; memcpy(c.sta.ssid, n, strnlen(n, 32)); memcpy(c.sta.password, p, strnlen(p, 64)); c.sta.threshold.authmode = p[0] ? WIFI_AUTH_WPA_PSK : WIFI_AUTH_OPEN; c.sta.scan_method = WIFI_ALL_CHANNEL_SCAN; c.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL; c.sta.pmf_cfg.capable = true;
    memset(p, 0, sizeof p); esp_wifi_disconnect(); xEventGroupClearBits(ev, HAVE_IP | GONE); if (esp_wifi_set_config(WIFI_IF_STA, &c) != ESP_OK || (alone && esp_wifi_start() != ESP_OK)) goto out;
    joining = true; if (esp_wifi_connect() != ESP_OK) goto out; const TickType_t t0 = xTaskGetTickCount(); int wrong = 0;
    for (;;) {
        const TickType_t gone = xTaskGetTickCount() - t0; if (gone >= pdMS_TO_TICKS(ms)) break; const EventBits_t b = xEventGroupWaitBits(ev, HAVE_IP | GONE, pdTRUE, pdFALSE, pdMS_TO_TICKS(ms) - gone);
        if (b & HAVE_IP) { res = NET_JOINED; break; } if (!(b & GONE)) break;
        if (why == WIFI_REASON_NO_AP_FOUND || why == WIFI_REASON_NO_AP_FOUND_IN_AUTHMODE_THRESHOLD || why == WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY) res = NET_NO_SUCH;
        else if (why == WIFI_REASON_AUTH_FAIL || why == WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT || why == WIFI_REASON_HANDSHAKE_TIMEOUT || why == WIFI_REASON_MIC_FAILURE) { res = NET_WRONG_PASSWORD; if (++wrong >= 2) break; }   /* once can be a bad moment */
        else res = NET_NO_ANSWER;
        vTaskDelay(pdMS_TO_TICKS(400)); esp_wifi_connect();
    }
out:
    joining = false; memset(&c, 0, sizeof c); if (res != NET_JOINED) { if (alone) net_off(); else esp_wifi_disconnect(); } ESP_LOGI(TAG, "join: %d (%d)", res, why); return res;
}
