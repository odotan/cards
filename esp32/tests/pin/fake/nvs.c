#include "nvs.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../../main/seedstore.h"
typedef struct { char name[16]; uint8_t b[700]; size_t n; bool on, old; } entry;   /* old: erased, its bytes still there */
static entry e[64], kept[64]; int cut, changes, broken; void (*on_change)(void); jmp_buf power;
static void change(void) { changes++; if (on_change) on_change(); if (cut && --cut == 0) longjmp(power, 1); }
static entry *find(const char *n) { for (int i = 0; i < 64; i++) if (e[i].on && !strcmp(e[i].name, n)) return &e[i]; return NULL; }
static entry *room(void) { for (int i = 0; i < 64; i++) if (!e[i].on && !e[i].old) return &e[i]; for (int i = 0; i < 64; i++) if (!e[i].on) { memset(&e[i], 0, sizeof e[i]); return &e[i]; } abort(); }
void flash_clear(void) { memset(e, 0, sizeof e); cut = broken = 0; }
void flash_copy(int back) { if (back) memcpy(e, kept, sizeof e); else memcpy(kept, e, sizeof e); }
int flash_holds(const char *t) { return memmem(e, sizeof e, t, strlen(t)) != NULL; }
void flash_flip(const char *n) { entry *const x = find(n); if (x) x->b[0] ^= 1; }
esp_err_t nvs_open(const char *r, int how, nvs_handle_t *h) { *h = 1; return ESP_OK; }
void nvs_close(nvs_handle_t h) {}
esp_err_t nvs_commit(nvs_handle_t h) { return ESP_OK; }
esp_err_t nvs_get_blob(nvs_handle_t h, const char *n, void *b, size_t *len) { const entry *const x = find(n); if (!x) return ESP_ERR_NVS_NOT_FOUND; if (b) { if (*len < x->n) return ESP_FAIL; memcpy(b, x->b, x->n); } *len = x->n; return ESP_OK; }
esp_err_t nvs_set_blob(nvs_handle_t h, const char *n, const void *b, size_t len) { change(); if (broken) return ESP_FAIL; entry *const was = find(n), *const x = room(); snprintf(x->name, 16, "%s", n); memcpy(x->b, b, len); x->n = len; x->on = true; if (was) { was->on = false; was->old = true; } return ESP_OK; }
esp_err_t nvs_erase_key(nvs_handle_t h, const char *n) { entry *const x = find(n); if (!x) return ESP_ERR_NVS_NOT_FOUND; change(); x->on = false; x->old = true; return ESP_OK; }
/* seedstore.c, over the same flash */
static const char *name(char w, int k) { static char s[2][3]; char *const o = s[w == 'p']; o[0] = w; o[1] = k ? (char)('0' + k) : 0; o[2] = 0; return o; }
bool puck_seed_save(int k, const char *w, const char *p) { return !nvs_set_blob(1, name('p', k), p, strlen(p) + 1) && !nvs_set_blob(1, name('w', k), w, strlen(w) + 1); }
bool puck_seed_read(int k, char *w, size_t wn, char *p, size_t pn) { return !nvs_get_blob(1, name('w', k), w, &wn) && !nvs_get_blob(1, name('p', k), p, &pn); }
bool puck_seed_exists(int k) { if (k < 0) { for (k = 0; k < SEEDS; k++) if (puck_seed_exists(k)) return true; return false; } return find(name('w', k)) != NULL; }
bool puck_seed_left(int k) { return find(name('w', k)) || find(name('p', k)); }
bool puck_seed_scrub(void) { for (int i = 0; i < 64; i++) if (e[i].old) { change(); memset(&e[i], 0, sizeof e[i]); } return true; }
bool puck_seed_wipe(int k) { if (k < 0) { for (int i = 0; i < 64; i++) if (e[i].on) { change(); e[i].on = false; e[i].old = true; } } else { nvs_erase_key(1, name('w', k)); nvs_erase_key(1, name('p', k)); } return puck_seed_scrub(); }
