/*
 * seedstore.c - the seeds kept inside the puck, in their own NVS namespace "seed", apart from the settings ("puck").
 * One is written only when the user picks Keep on the puck. NVS is plain flash: without flash encryption, anyone
 * who connects the puck by USB can read it out (see docs/STORAGE.md).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "esp_partition.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "seedstore.h"

static void wipe(void *p, size_t n) { volatile unsigned char *v = p; while (n--) *v++ = 0; }
static void key_of(char *b, char what, int k) { b[0] = what; b[1] = k ? (char)('0' + k) : 0; b[2] = 0; }   /* the first is "w" and "p", as when there was only one; then "w1", "p1" */

bool puck_seed_save(int k, const char *words, const char *pass) {
    nvs_handle_t h; char w[3], p[3]; key_of(w, 'w', k); key_of(p, 'p', k);
    if (nvs_open("seed", NVS_READWRITE, &h) != ESP_OK) return false;
    bool ok = nvs_set_str(h, p, pass ? pass : "") == ESP_OK && nvs_set_str(h, w, words) == ESP_OK && nvs_commit(h) == ESP_OK;   /* the words last: without them it isn't there */
    nvs_close(h);
    return ok;
}

bool puck_seed_read(int k, char *words, size_t wcap, char *pass, size_t pcap) {
    nvs_handle_t h; char w[3], p[3]; key_of(w, 'w', k); key_of(p, 'p', k);
    words[0] = pass[0] = 0;
    if (nvs_open("seed", NVS_READONLY, &h) != ESP_OK) return false;
    size_t wn = wcap, pn = pcap;
    bool ok = nvs_get_str(h, w, words, &wn) == ESP_OK && words[0];
    if (ok && nvs_get_str(h, p, pass, &pn) != ESP_OK) pass[0] = 0;
    nvs_close(h);
    if (!ok) { wipe(words, wcap); wipe(pass, pcap); }
    return ok;
}

bool puck_seed_exists(int k) {
    if (k < 0) { for (k = 0; k < SEEDS; k++) if (puck_seed_exists(k)) return true; return false; }
    nvs_handle_t h; size_t n = 0; char w[3]; key_of(w, 'w', k);
    if (nvs_open("seed", NVS_READONLY, &h) != ESP_OK) return false;
    bool ok = nvs_get_str(h, w, NULL, &n) == ESP_OK && n > 1;
    nvs_close(h);
    return ok;
}

/* NVS only marks what it erases, and the bytes stay in the flash until it needs the room. So they are written over with zeros, which flash takes without an erase; nothing that is still in use is touched.
   A page of 4096 bytes: 32 for its head, 32 that say of each entry in two bits whether it is free (3), in use (2) or erased (0), then 126 entries of 32 bytes. */
static bool scrub(void) {
    const esp_partition_t *const t = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_NVS, NVS_DEFAULT_PART_NAME); if (!t) return false;
    static const uint8_t none[32]; bool ok = true; uint8_t head[64], e[32];
    for (size_t at = 0; at + 4096 <= t->size; at += 4096) {
        if (esp_partition_read(t, at, head, sizeof head) != ESP_OK) { ok = false; continue; }
        for (int i = 0; i < 126; i++) {
            if (head[32 + i / 4] >> (i % 4 * 2) & 3) continue;
            const size_t o = at + 64 + (size_t)i * 32; if (esp_partition_read(t, o, e, sizeof e) != ESP_OK) { ok = false; continue; } if (!memcmp(e, none, sizeof e)) continue;
            if (esp_partition_write(t, o, none, sizeof none) != ESP_OK || esp_partition_read(t, o, e, sizeof e) != ESP_OK || memcmp(e, none, sizeof e)) ok = false;
        }
    }
    wipe(e, sizeof e); return ok;
}

bool puck_seed_wipe(int k) {
    nvs_handle_t h; if (nvs_open("seed", NVS_READWRITE, &h) != ESP_OK) return false; bool ok = true;
    if (k < 0) ok = nvs_erase_all(h) == ESP_OK;
    else for (int i = 0; i < 2; i++) { char b[3]; key_of(b, i ? 'p' : 'w', k); const esp_err_t e = nvs_erase_key(h, b); ok &= e == ESP_OK || e == ESP_ERR_NVS_NOT_FOUND; }
    ok &= nvs_commit(h) == ESP_OK; nvs_close(h);
    return scrub() && ok && !puck_seed_exists(k);
}

bool puck_settings_reset(bool keep_seed) {
    if (!keep_seed) { nvs_flash_deinit(); const bool ok = nvs_flash_erase() == ESP_OK; nvs_flash_init(); return ok; }
    char name[8][16]; bool ok = true;
    for (;;) {                                                /* every other namespace, a few at a time */
        int n = 0; nvs_iterator_t it = NULL; for (esp_err_t e = nvs_entry_find(NVS_DEFAULT_PART_NAME, NULL, NVS_TYPE_ANY, &it); e == ESP_OK && n < 8; e = nvs_entry_next(&it)) {
            nvs_entry_info_t q; nvs_entry_info(it, &q); bool known = !strcmp(q.namespace_name, "seed"); for (int i = 0; i < n; i++) known |= !strcmp(name[i], q.namespace_name); if (!known) snprintf(name[n++], sizeof *name, "%s", q.namespace_name);
        }
        nvs_release_iterator(it); if (!n) break;
        for (int i = 0; i < n; i++) { nvs_handle_t h; if (nvs_open(name[i], NVS_READWRITE, &h) != ESP_OK || nvs_erase_all(h) != ESP_OK || nvs_commit(h) != ESP_OK) ok = false; else nvs_close(h); }
        if (!ok) break;
    }
    return scrub() && ok;
}
