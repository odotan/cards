/*
 * forget.c - what a screen showed is wiped as LVGL gives its memory back: words, a private key and what somebody typed stand in labels, and a freed one would
 * keep them until something else happens to be written there. Linked round LVGL's own two (CMakeLists.txt, --wrap). Bigger pieces are pictures and lists, no texts.
 */
#include <stdlib.h>
#include <string.h>
#include "memzero.h"
#ifdef ESP_PLATFORM
#include "esp_heap_caps.h"
#define size_of heap_caps_get_allocated_size
#else
#include <malloc.h>
#define size_of malloc_usable_size
#endif
#define TEXTS 4096
void __real_lv_free_core(void *p); void *__real_lv_realloc_core(void *p, size_t n);
void __wrap_lv_free_core(void *p); void *__wrap_lv_realloc_core(void *p, size_t n);
void __wrap_lv_free_core(void *p) { const size_t had = p ? size_of(p) : 0; if (had && had <= TEXTS) memzero(p, had); __real_lv_free_core(p); }
void *__wrap_lv_realloc_core(void *p, size_t n) {           /* one that has to move leaves nothing behind */
    const size_t had = p ? size_of(p) : 0; if (!had || had > TEXTS || n <= had) return __real_lv_realloc_core(p, n);
    void *const q = malloc(n); if (!q) return NULL; memcpy(q, p, had); __wrap_lv_free_core(p); return q;
}
