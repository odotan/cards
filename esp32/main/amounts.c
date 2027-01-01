#include "amounts.h"
#include "coins.h"
#include "amounts_data.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef ESP_PLATFORM
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_attr.h"
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
#define LOCK() portENTER_CRITICAL(&mux)
#define FREE() portEXIT_CRITICAL(&mux)
uint64_t esp_rtc_get_time_us(void);                          /* declared for each chip apart */
static uint32_t now(void) { return (uint32_t)(esp_rtc_get_time_us() / 1000000) + 1; }   /* goes on over a restart */
#else
#include "lvgl.h"
#define RTC_NOINIT_ATTR
#define LOCK()
#define FREE()
static uint32_t now(void) { return lv_tick_get() / 1000 + 1; }
#endif

typedef struct { int coin, how, decimals; const char *at; } site;
static const site SITES[] = AMOUNTS_SITES;
static const site *site_of(int coin) { for (size_t i = 0; i < sizeof SITES / sizeof SITES[0]; i++) if (SITES[i].coin == coin) return &SITES[i]; return NULL; }
bool amounts_can(int coin) { return site_of(coin) != NULL; }

/* The last ones, each with the time it was asked and answered. The small puck's two programs hand it to each other over a restart, so it has to stand at the same place in both, which the build looks after */
#define ITEMS 12
#define MARK 0x4A4F4E31u
typedef struct { uint32_t used, asked, seen; uint8_t coin, want, bad, spare; char address[68], text[24]; } item;
static RTC_NOINIT_ATTR struct { uint32_t mark, sum, turn; item it[ITEMS]; } amounts_tab;
static uint32_t sum_of(void) { const uint8_t *p = (const uint8_t *)&amounts_tab.turn; uint32_t h = 2166136261u; for (size_t i = 0; i < sizeof amounts_tab - offsetof(__typeof__(amounts_tab), turn); i++) h = (h ^ p[i]) * 16777619u; return h; }
static void good(void) { static bool looked; if (looked) return; looked = true; if (amounts_tab.mark == MARK && amounts_tab.sum == sum_of()) return; memset(&amounts_tab, 0, sizeof amounts_tab); amounts_tab.mark = MARK; amounts_tab.sum = sum_of(); }   /* after the power was off there is anything in it */
static void done(void) { amounts_tab.sum = sum_of(); }
static item *find(int coin, const char *a) { for (int i = 0; i < ITEMS; i++) if (amounts_tab.it[i].used && amounts_tab.it[i].coin == coin && !strcmp(amounts_tab.it[i].address, a)) return &amounts_tab.it[i]; return NULL; }

void amounts_want(int coin, const char *a) {
    if (!site_of(coin) || !a[0] || strlen(a) >= sizeof amounts_tab.it[0].address) return; LOCK(); good(); const uint32_t t = now(); item *p = find(coin, a);
    if (!p) { p = &amounts_tab.it[0]; for (int i = 1; i < ITEMS; i++) if (amounts_tab.it[i].used < p->used) p = &amounts_tab.it[i]; memset(p, 0, sizeof *p); p->coin = (uint8_t)coin; strcpy(p->address, a); }
    const bool want = p->want || !p->asked || t < p->asked || t - p->asked >= (p->bad ? AMOUNTS_AGAIN_S : AMOUNTS_EACH_S); if (p->used != t || want != p->want) { p->used = t; p->want = want; done(); } FREE();
}
bool amounts_get(int coin, const char *a, char *b, size_t n, bool *fresh) {
    b[0] = 0; LOCK(); good(); const item *p = find(coin, a); const bool ok = p && p->seen; if (ok) { snprintf(b, n, "%s", p->text); const uint32_t t = now(); *fresh = t >= p->seen && t - p->seen < AMOUNTS_FRESH_S; } FREE(); return ok;
}
bool amounts_due(void) { LOCK(); good(); bool any = false; for (int i = 0; i < ITEMS; i++) any |= amounts_tab.it[i].want; FREE(); return any; }
void amounts_drop(void) { LOCK(); good(); for (int i = 0; i < ITEMS; i++) if (amounts_tab.it[i].want) { amounts_tab.it[i].want = 0; amounts_tab.it[i].bad = 1; amounts_tab.it[i].asked = now(); } done(); FREE(); }
void amounts_forget(void) { LOCK(); good(); memset(amounts_tab.it, 0, sizeof amounts_tab.it); amounts_tab.turn++; done(); FREE(); }
uint32_t amounts_turn(void) { return amounts_tab.turn; }
void amounts_put(int coin, const char *a, const char *text) {
    LOCK(); good(); item *p = find(coin, a); if (p) { const uint32_t t = now(); p->asked = t; p->want = 0; p->bad = !text; if (text) { p->seen = t; snprintf(p->text, sizeof p->text, "%s", text); } amounts_tab.turn++; done(); } FREE();
}

/* From the smallest units, in decimal digits, to whole coins: up to eight digits after the point, cut and never rounded up, with no zeros at the end; the same as js/wallet.js formatAmount */
static bool whole(const char *units, int decimals, char *b, size_t n) {
    while (*units == '0' && units[1]) units++; const int len = (int)strlen(units), before = len > decimals ? len - decimals : 0; char frac[9] = ""; int k = 0; for (; k < 8 && k < decimals; k++) { const int at = len - decimals + k; frac[k] = at < 0 ? '0' : units[at]; } frac[k] = 0;
    while (k && frac[k - 1] == '0') frac[--k] = 0; const int l = snprintf(b, n, "%.*s%s%s", before ? before : 1, before ? units : "0", k ? "." : "", frac); return l > 0 && l < (int)n;
}
static bool number(const char *s, const char *key, int64_t *v) {   /* the whole number after "key": */
    char k[40]; const int l = snprintf(k, sizeof k, "\"%s\"", key); const char *p = strstr(s, k); if (!p) return false; p += l; while (*p == ' ' || *p == ':' || *p == '\n' || *p == '\t') p++; char *e; *v = strtoll(p, &e, 10); return e != p && *e != '.' && *e != 'e' && *e != 'E';
}
bool amounts_read(int coin, const char *s, char *b, size_t n) {
    const site *q = site_of(coin); if (!q) return false; char units[48]; int64_t sum = 0;
    if (q->how == AMOUNTS_RPC) {                            /* hexadecimal, longer than 64 bits can hold */
        const char *p = strstr(s, "\"result\""); if (!p || !(p = strstr(p, "0x"))) return false; p += 2; uint8_t d[40] = { 0 }; int nd = 1, digits = 0;
        for (; *p && *p != '"'; p++) { const int v = *p >= '0' && *p <= '9' ? *p - '0' : (*p | 32) >= 'a' && (*p | 32) <= 'f' ? (*p | 32) - 'a' + 10 : -1; if (v < 0 || ++digits > 31) return false; int c = v; for (int i = 0; i < nd; i++) { c += d[i] * 16; d[i] = (uint8_t)(c % 10); c /= 10; } while (c) { d[nd++] = (uint8_t)(c % 10); c /= 10; } }
        if (!digits || *p != '"') return false; for (int i = 0; i < nd; i++) units[i] = (char)('0' + d[nd - 1 - i]); units[nd] = 0;
    } else {
        if (q->how == AMOUNTS_SOLANA) { if (!strstr(s, "\"context\"") || !number(s, "value", &sum)) return false; }
        else if (q->how == AMOUNTS_BLOCKCYPHER) { if (!number(s, "final_balance", &sum)) return false; }
        else if (q->how == AMOUNTS_INSIGHT) { int64_t wait = 0; if (!number(s, "balanceSat", &sum) || !number(s, "unconfirmedBalanceSat", &wait)) return false; sum += wait; }
        else for (int k = 0; k < 2; k++) { const char *p = strstr(s, k ? "\"mempool_stats\"" : "\"chain_stats\""); int64_t in, out; if (!p || !number(p, "funded_txo_sum", &in) || !number(p, "spent_txo_sum", &out)) return false; sum += in - out; }
        if (sum < 0) return false; snprintf(units, sizeof units, "%lld", (long long)sum);
    }
    return whole(units, q->decimals, b, n);
}

#if defined ESP_PLATFORM && CONFIG_ESP_WIFI_ENABLED && CONFIG_PUCK_DEV_UPDATE
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
static bool ask(int coin, const char *a, char *b, size_t n) {
    enum { CAP = 2048 }; const site *q = site_of(coin); if (!q) return false; char u[192], post[176] = ""; char *s = malloc(CAP); if (!s) return false; int len = 0, k; bool ok = false;
    if (q->how == AMOUNTS_RPC || q->how == AMOUNTS_SOLANA) { snprintf(u, sizeof u, "%s", q->at); snprintf(post, sizeof post, q->how == AMOUNTS_SOLANA ? "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"getBalance\",\"params\":[\"%s\"]}" : "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"eth_getBalance\",\"params\":[\"%s\",\"latest\"]}", a); } else snprintf(u, sizeof u, q->how == AMOUNTS_MEMPOOL ? "%s/address/%s" : q->how == AMOUNTS_INSIGHT ? "%s/addr/%s?noTxList=1" : "%s/addrs/%s/balance", q->at, a);
    const esp_http_client_config_t c = { .url = u, .method = post[0] ? HTTP_METHOD_POST : HTTP_METHOD_GET, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = 10000, .buffer_size = 2048, .user_agent = "Jonemo", .disable_auto_redirect = true }; esp_http_client_handle_t h = esp_http_client_init(&c);
    if (h) {
        const int out = (int)strlen(post); if (out) esp_http_client_set_header(h, "Content-Type", "application/json");
        if (esp_http_client_open(h, out) == ESP_OK && (!out || esp_http_client_write(h, post, out) == out) && esp_http_client_fetch_headers(h) >= 0 && esp_http_client_get_status_code(h) == 200) { while (len < CAP - 1 && (k = esp_http_client_read(h, s + len, CAP - 1 - len)) > 0) len += k; s[len] = 0; ok = amounts_read(coin, s, b, n); }
        esp_http_client_close(h); esp_http_client_cleanup(h);
    }
    free(s); return ok;
}
void amounts_ask(volatile bool *stop, int wait_ms) {
    TickType_t t0 = xTaskGetTickCount(); while (!*stop) {
        item w = { 0 }; LOCK(); good(); for (int i = 0; i < ITEMS; i++) if (amounts_tab.it[i].want && amounts_tab.it[i].used > w.used) w = amounts_tab.it[i]; FREE();   /* the one in front last comes first */
        if (!w.used) { if (xTaskGetTickCount() - t0 >= pdMS_TO_TICKS(wait_ms)) return; vTaskDelay(pdMS_TO_TICKS(100)); continue; }
        char b[24]; const bool ok = ask(w.coin, w.address, b, sizeof b); amounts_put(w.coin, w.address, ok ? b : NULL); t0 = xTaskGetTickCount(); vTaskDelay(pdMS_TO_TICKS(350));   /* some of them allow three questions a second */
    }
}
#else
void amounts_ask(volatile bool *stop, int wait_ms) {}
#endif
