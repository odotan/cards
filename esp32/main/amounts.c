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
static const site *site_of(int coin, int nth) { const char *at; amount_token(coin, &coin, &at); for (size_t i = 0; i < sizeof SITES / sizeof SITES[0]; i++) if (SITES[i].coin == coin && !nth--) return &SITES[i]; return NULL; }
bool amounts_can(int coin) { return site_of(coin, 0) != NULL; }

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
    if (!site_of(coin, 0) || !a[0] || strlen(a) >= sizeof amounts_tab.it[0].address) return; LOCK(); good(); const uint32_t t = now(); item *p = find(coin, a);
    if (!p) { p = &amounts_tab.it[0]; for (int i = 1; i < ITEMS; i++) if (amounts_tab.it[i].used < p->used) p = &amounts_tab.it[i]; memset(p, 0, sizeof *p); p->coin = (uint8_t)coin; strcpy(p->address, a); }
    const bool want = p->want || !p->asked || t < p->asked || t - p->asked >= (p->bad ? AMOUNTS_AGAIN_S : AMOUNTS_EACH_S); if (p->used != t || want != p->want) { if (want != p->want && !p->seen && !p->bad) amounts_tab.turn++; p->used = t; p->want = want; done(); } FREE();
}
bool amounts_get(int coin, const char *a, char *b, size_t n, bool *fresh) {
    b[0] = 0; LOCK(); good(); const item *p = find(coin, a); const bool ok = p && p->seen; if (ok) { snprintf(b, n, "%s", p->text); const uint32_t t = now(); *fresh = t >= p->seen && t - p->seen < AMOUNTS_FRESH_S; } FREE(); return ok;
}
int amounts_missing(int coin, const char *a) { LOCK(); good(); const item *p = find(coin, a); const int k = !p || p->seen ? 0 : p->bad ? 2 : p->want; FREE(); return k; }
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
bool amounts_read(int coin, int nth, const char *s, char *b, size_t n) {
    const site *q = site_of(coin, nth); if (!q) return false; char units[48]; int64_t sum = 0; int net; const char *at; const token *const t = amount_token(coin, &net, &at);
    if (q->how == AMOUNTS_RPC || q->how == AMOUNTS_TRON) {                            /* hexadecimal, longer than 64 bits can hold */
        const char *p = strstr(s, "\"result\""); if (!p || !(p = strstr(p, "0x"))) return false; p += 2; while (*p == '0' && p[1] != '"') p++; uint8_t d[40] = { 0 }; int nd = 1, digits = 0;
        for (; *p && *p != '"'; p++) { const int v = *p >= '0' && *p <= '9' ? *p - '0' : (*p | 32) >= 'a' && (*p | 32) <= 'f' ? (*p | 32) - 'a' + 10 : -1; if (v < 0 || ++digits > 31) return false; int c = v; for (int i = 0; i < nd; i++) { c += d[i] * 16; d[i] = (uint8_t)(c % 10); c /= 10; } while (c) { d[nd++] = (uint8_t)(c % 10); c /= 10; } }
        if (!digits || *p != '"') return false; for (int i = 0; i < nd; i++) units[i] = (char)('0' + d[nd - 1 - i]); units[nd] = 0;
    } else if (q->how == AMOUNTS_DOGECHAIN) {               /* in whole coins, with the point: "12.50000000" */
        const char *p = strstr(s, "\"confirmed_balance\""); if (!p) return false; p += 19; while (*p == ' ' || *p == ':' || *p == '"') p++; int l = 0, after = -1; for (; (*p >= '0' && *p <= '9') || (*p == '.' && after < 0); p++) { if (*p == '.') { after = 0; continue; } if (after >= 0 && ++after > q->decimals) return false; if (l >= 30) return false; units[l++] = *p; }
        if (!l || *p != '"') return false; for (int k = after < 0 ? 0 : after; k < q->decimals; k++) units[l++] = '0'; units[l] = 0;
    } else {
        if (q->how == AMOUNTS_SOLANA && t) {                /* no account for that coin yet: nothing is there */
            const char *p = strstr(s, "\"amount\""); if (!p) { if (!strstr(s, "could not find account")) return false; } else { p += 8; while (*p == ' ' || *p == ':' || *p == '"') p++; char *e; sum = strtoll(p, &e, 10); if (e == p || *e != '"') return false; }
        } else if (q->how == AMOUNTS_XRPL) {                /* nothing was ever sent there */
            const char *p = strstr(s, "\"Balance\""); if (!p) { if (!strstr(s, "actNotFound")) return false; } else { p += 9; while (*p == ' ' || *p == ':' || *p == '"') p++; char *e; sum = strtoll(p, &e, 10); if (e == p || *e != '"') return false; }
        } else if (q->how == AMOUNTS_SOLANA) { if (!strstr(s, "\"context\"") || !number(s, "value", &sum)) return false; }
        else if (q->how == AMOUNTS_BLOCKCYPHER || q->how == AMOUNTS_BLOCKCHAIN) { if (!number(s, "final_balance", &sum)) return false; }
        else if (q->how == AMOUNTS_INSIGHT) { int64_t wait = 0; if (!number(s, "balanceSat", &sum) || !number(s, "unconfirmedBalanceSat", &wait)) return false; sum += wait; }
        else for (int k = 0; k < 2; k++) { const char *p = strstr(s, k ? "\"mempool_stats\"" : "\"chain_stats\""); int64_t in, out; if (!p || !number(p, "funded_txo_sum", &in) || !number(p, "spent_txo_sum", &out)) return false; sum += in - out; }
        if (sum < 0) return false; snprintf(units, sizeof units, "%lld", (long long)sum);
    }
    return whole(units, t ? t->decimals : q->decimals, b, n);
}

#if defined ESP_PLATFORM && CONFIG_ESP_WIFI_ENABLED && CONFIG_PUCK_DEV_UPDATE
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#define EACH_MS 5000                                        /* for each step of asking one server */
static bool ask(int coin, int nth, const char *a, char *b, size_t n) {
    enum { CAP = 2048 }; const site *q = site_of(coin, nth); if (!q) return false; char u[192], post[320] = ""; char *s = malloc(CAP); if (!s) return false; int len = 0, k; bool ok = false;
    int net; const char *at; const token *const t = amount_token(coin, &net, &at); char place[48];
    if (q->how == AMOUNTS_TRON) {                           /* Ethereum's questions, with the 20 bytes that are in Tron's addresses */
        char me[41], it[41] = ""; uint8_t h[20]; if (!tron_hash(a, h)) { free(s); return false; } for (int i = 0; i < 20; i++) snprintf(me + 2 * i, 3, "%02x", h[i]); if (t && tron_hash(at, h)) for (int i = 0; i < 20; i++) snprintf(it + 2 * i, 3, "%02x", h[i]);
        snprintf(u, sizeof u, "%s", q->at); if (t) snprintf(post, sizeof post, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"eth_call\",\"params\":[{\"to\":\"0x%s\",\"data\":\"0x70a08231%024d%s\"},\"latest\"]}", it, 0, me); else snprintf(post, sizeof post, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"eth_getBalance\",\"params\":[\"0x%s\",\"latest\"]}", me);
    } else if (t && q->how == AMOUNTS_RPC) { snprintf(u, sizeof u, "%s", q->at); snprintf(post, sizeof post, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"eth_call\",\"params\":[{\"to\":\"%s\",\"data\":\"0x70a08231%024d%s\"},\"latest\"]}", at, 0, a + 2); }   /* balanceOf(address) */
    else if (t) { if (!sol_token_account(a, at, place, sizeof place)) { free(s); return false; } snprintf(u, sizeof u, "%s", q->at); snprintf(post, sizeof post, "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"getTokenAccountBalance\",\"params\":[\"%s\"]}", place); }
    else if (q->how == AMOUNTS_XRPL) { snprintf(u, sizeof u, "%s/", q->at); snprintf(post, sizeof post, "{\"method\":\"account_info\",\"params\":[{\"account\":\"%s\",\"ledger_index\":\"validated\"}]}", a); }
    else if (q->how == AMOUNTS_RPC || q->how == AMOUNTS_SOLANA) { snprintf(u, sizeof u, "%s", q->at); snprintf(post, sizeof post, q->how == AMOUNTS_SOLANA ? "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"getBalance\",\"params\":[\"%s\"]}" : "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"eth_getBalance\",\"params\":[\"%s\",\"latest\"]}", a); } else snprintf(u, sizeof u, q->how == AMOUNTS_MEMPOOL || q->how == AMOUNTS_DOGECHAIN ? "%s/address/%s" : q->how == AMOUNTS_BLOCKCHAIN ? "%s/balance?active=%s" : q->how == AMOUNTS_INSIGHT ? "%s/addr/%s?noTxList=1" : "%s/addrs/%s/balance", q->at, a);
    const esp_http_client_config_t c = { .url = u, .method = post[0] ? HTTP_METHOD_POST : HTTP_METHOD_GET, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = EACH_MS, .buffer_size = 2048, .user_agent = "Jonemo", .disable_auto_redirect = true }; esp_http_client_handle_t h = esp_http_client_init(&c);
    if (h) {
        const int out = (int)strlen(post); if (out) esp_http_client_set_header(h, "Content-Type", "application/json");
        if (esp_http_client_open(h, out) == ESP_OK && (!out || esp_http_client_write(h, post, out) == out) && esp_http_client_fetch_headers(h) >= 0 && esp_http_client_get_status_code(h) == 200) { const TickType_t t0 = xTaskGetTickCount(); while (len < CAP - 1 && xTaskGetTickCount() - t0 < pdMS_TO_TICKS(EACH_MS) && (k = esp_http_client_read(h, s + len, CAP - 1 - len)) > 0) len += k; s[len] = 0; ok = amounts_read(coin, nth, s, b, n); }
        esp_http_client_close(h); esp_http_client_cleanup(h);
    }
    free(s); return ok;
}
/* One after the other, never two at once, as each that is asked learns the address. The one that answered last is asked first */
static bool ask_all(volatile bool *stop, int coin, const char *a, char *b, size_t n) {
    static uint8_t last[AC_COUNT]; int net = coin; const char *at; amount_token(coin, &net, &at); const int first = last[net]; if (ask(coin, first, a, b, n)) return true;
    for (int k = 0; !*stop && site_of(coin, k); k++) if (k != first && ask(coin, k, a, b, n)) { last[net] = (uint8_t)k; return true; } return false;
}
void amounts_ask(volatile bool *stop, int wait_ms) {
    TickType_t t0 = xTaskGetTickCount(); while (!*stop) {
        item w = { 0 }; LOCK(); good(); for (int i = 0; i < ITEMS; i++) if (amounts_tab.it[i].want && amounts_tab.it[i].used > w.used) w = amounts_tab.it[i]; FREE();   /* the one in front last comes first */
        if (!w.used) { if (xTaskGetTickCount() - t0 >= pdMS_TO_TICKS(wait_ms)) return; vTaskDelay(pdMS_TO_TICKS(100)); continue; }
        char b[24]; const bool ok = ask_all(stop, w.coin, w.address, b, sizeof b); if (!ok && *stop) return; amounts_put(w.coin, w.address, ok ? b : NULL); t0 = xTaskGetTickCount(); vTaskDelay(pdMS_TO_TICKS(350));   /* some of them allow three questions a second */
    }
}
#else
void amounts_ask(volatile bool *stop, int wait_ms) {}
#endif
