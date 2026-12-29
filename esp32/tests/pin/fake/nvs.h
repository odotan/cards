#pragma once
/* The flash of the tests: a few names and what is kept under them. cut: the power goes at that change, before it is made; nothing after it happens until the next start */
#include <setjmp.h>
#include <stddef.h>
#include <stdint.h>
typedef int esp_err_t; typedef int nvs_handle_t;
enum { ESP_OK, ESP_FAIL, ESP_ERR_NVS_NOT_FOUND };
enum { NVS_READONLY, NVS_READWRITE };
extern int cut, changes, broken; extern jmp_buf power;
esp_err_t nvs_open(const char *room, int how, nvs_handle_t *h); void nvs_close(nvs_handle_t h); esp_err_t nvs_commit(nvs_handle_t h);
esp_err_t nvs_get_blob(nvs_handle_t h, const char *name, void *b, size_t *n); esp_err_t nvs_set_blob(nvs_handle_t h, const char *name, const void *b, size_t n);
esp_err_t nvs_erase_key(nvs_handle_t h, const char *name);
void flash_clear(void); void flash_copy(int back); int flash_holds(const char *text); void flash_flip(const char *name);
