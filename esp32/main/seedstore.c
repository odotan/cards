/*
 * seedstore.c - the seed kept inside the puck, in its own NVS namespace "seed", apart from the settings ("puck").
 * It is written only when the user picks Keep on the puck. NVS is plain flash: without flash encryption, anyone
 * who connects the puck by USB can read it out (see docs/STORAGE.md).
 */
#include <string.h>
#include <stdlib.h>
#include "nvs_flash.h"
#include "nvs.h"
#include "seedstore.h"

static void wipe(void *p, size_t n) { volatile unsigned char *v = p; while (n--) *v++ = 0; }

bool puck_seed_save(const char *words, const char *pass) {
    nvs_handle_t h;
    if (nvs_open("seed", NVS_READWRITE, &h) != ESP_OK) return false;
    bool ok = nvs_set_str(h, "w", words) == ESP_OK && nvs_set_str(h, "p", pass ? pass : "") == ESP_OK && nvs_commit(h) == ESP_OK;
    nvs_close(h);
    return ok;
}

bool puck_seed_read(char *words, size_t wcap, char *pass, size_t pcap) {
    nvs_handle_t h;
    words[0] = pass[0] = 0;
    if (nvs_open("seed", NVS_READONLY, &h) != ESP_OK) return false;
    size_t wn = wcap, pn = pcap;
    bool ok = nvs_get_str(h, "w", words, &wn) == ESP_OK && words[0];
    if (ok && nvs_get_str(h, "p", pass, &pn) != ESP_OK) pass[0] = 0;
    nvs_close(h);
    if (!ok) { wipe(words, wcap); wipe(pass, pcap); }
    return ok;
}

bool puck_seed_exists(void) {
    nvs_handle_t h; size_t n = 0;
    if (nvs_open("seed", NVS_READONLY, &h) != ESP_OK) return false;
    bool ok = nvs_get_str(h, "w", NULL, &n) == ESP_OK && n > 1;
    nvs_close(h);
    return ok;
}

/* The settings are a handful of small numbers (u8 and i32) in "puck": copy them, erase, put them back. */
typedef struct { char key[16]; nvs_type_t type; int32_t v; } kept_t;
static int keep_settings(kept_t *k, int cap) {
    int n = 0;
    nvs_iterator_t it = NULL;
    esp_err_t e = nvs_entry_find(NVS_DEFAULT_PART_NAME, "puck", NVS_TYPE_ANY, &it);
    nvs_handle_t h;
    if (nvs_open("puck", NVS_READONLY, &h) != ESP_OK) { nvs_release_iterator(it); return 0; }
    while (e == ESP_OK && n < cap) {
        nvs_entry_info_t info; nvs_entry_info(it, &info);
        kept_t *x = &k[n]; strncpy(x->key, info.key, sizeof x->key - 1); x->key[sizeof x->key - 1] = 0; x->type = info.type;
        if (info.type == NVS_TYPE_U8) { uint8_t v; if (nvs_get_u8(h, info.key, &v) == ESP_OK) { x->v = v; n++; } }
        else if (info.type == NVS_TYPE_I32) { int32_t v; if (nvs_get_i32(h, info.key, &v) == ESP_OK) { x->v = v; n++; } }
        e = nvs_entry_next(&it);
    }
    nvs_release_iterator(it);
    nvs_close(h);
    return n;
}
static void put_settings(const kept_t *k, int n) {
    nvs_handle_t h;
    if (nvs_open("puck", NVS_READWRITE, &h) != ESP_OK) return;
    for (int i = 0; i < n; i++) {
        if (k[i].type == NVS_TYPE_U8) nvs_set_u8(h, k[i].key, (uint8_t)k[i].v);
        else nvs_set_i32(h, k[i].key, k[i].v);
    }
    nvs_commit(h); nvs_close(h);
}
/* The Wi-Fi network main/net.c joins: its name and password */
static void keep_net(char net[2][65], bool back) {
    static const char *const key[2] = { "ssid", "pass" }; nvs_handle_t h; if ((back && !net[0][0]) || nvs_open("net", back ? NVS_READWRITE : NVS_READONLY, &h) != ESP_OK) return;
    for (int i = 0; i < 2; i++) { size_t n = 65; if (back) nvs_set_str(h, key[i], net[i]); else if (nvs_get_str(h, key[i], net[i], &n) != ESP_OK) net[i][0] = 0; }
    if (back) nvs_commit(h); nvs_close(h);
}
static bool erase_all(void) {
    nvs_flash_deinit();
    bool ok = nvs_flash_erase() == ESP_OK;
    nvs_flash_init();
    return ok;
}

bool puck_seed_wipe(void) {
    kept_t k[64]; char net[2][65] = { "", "" };            /* the settings and the Wi-Fi network stay */
    int n = keep_settings(k, 64); keep_net(net, false);
    bool ok = erase_all();
    put_settings(k, n); keep_net(net, true); wipe(net, sizeof net);
    return ok && !puck_seed_exists();
}

bool puck_settings_reset(bool keep_seed) {
    char *w = NULL, *p = NULL; bool had = false;
    if (keep_seed) {
        w = calloc(1, 400); p = calloc(1, 300);
        if (!w || !p) { free(w); free(p); return false; }
        had = puck_seed_read(w, 400, p, 300);
    }
    bool ok = erase_all();
    if (had) ok = puck_seed_save(w, p) && ok;
    if (w) { wipe(w, 400); free(w); }
    if (p) { wipe(p, 300); free(p); }
    return ok;
}
