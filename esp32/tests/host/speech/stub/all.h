#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#define pdMS_TO_TICKS(x) (x)
#define pdPASS 1
#define portNUM_PROCESSORS 2
#define MALLOC_CAP_INTERNAL 0
#define MALLOC_CAP_8BIT 0
#define ESP_OK 0
#define ESP_LOGI(...)
typedef SHA256_CTX mbedtls_sha256_context; enum { NEWER_LOOK, NEWER_READY = 5, NEWER_SPEECH = 3 }; typedef struct { int state; } newer_t;
#define mbedtls_sha256_init(s)
#define mbedtls_sha256_free(s)
#define mbedtls_sha256_starts(s, x) SHA256_Init(s)
#define mbedtls_sha256_update(s, b, n) (!SHA256_Update(s, b, n))
#define mbedtls_sha256_finish(s, o) SHA256_Final(o, s)
#define heap_caps_malloc(n, c) malloc(n)
static inline void vTaskDelay(int x) {} static inline void vTaskDelete(void *x) {}
int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c);
int esp_flash_read(void *c, void *b, uint32_t a, uint32_t n); int esp_flash_write(void *c, const void *b, uint32_t a, uint32_t n); int esp_flash_erase_region(void *c, uint32_t a, uint32_t n);
void setting_save_int(const char *k, int v); int setting_int(const char *k, int v); extern void *esp_flash_default_chip; void esp_flash_set_dangerous_write_protection(void *c, bool on);
const newer_t *newer(void); bool newer_online(void); bool newer_start(int how); const char *newer_fetch(const char *file, int size, int from, int to, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg, volatile int *got);
typedef enum { NEWER_FETCHING, NEWER_CLEARING, NEWER_WRITING } newer_time; static inline int64_t esp_timer_get_time(void) { return 0; } static inline int64_t newer_spent(newer_time k, int64_t t) { return t; } static inline void newer_times(bool begin) {}
