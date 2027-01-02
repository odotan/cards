#include "sender.h"
#include "esp_attr.h"
#include "amounts_data.h"
#include "coins.h"
#include "newer.h"
#include "words_data.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define TAG "sender"
#define CAP (256 * 1024)                                     /* the longest answer that is read: an earlier transaction can be long */
#define EACH_MS 8000
#define AGAINS 6                                             /* so often, GAP_MS apart, another server is asked whether it knows the payment: it takes them a moment to tell each other */
#define GAP_MS 2500

static EXT_RAM_BSS_ATTR sender_t st; static sender_state last; static struct { char address[MAX_ADDR], txid[65], *hex; uint64_t units; bool sends; } job;
typedef struct { int coin, how, decimals; const char *at; } site; static const site SITES[] = AMOUNTS_SITES;
static const char *site_at(int k) { for (size_t i = 0; i < sizeof SITES / sizeof SITES[0]; i++) if (SITES[i].coin == AC_BTC && SITES[i].how == AMOUNTS_MEMPOOL && !k--) return SITES[i].at; return NULL; }   /* the kind that answers about coins, fees and sending alike */
const sender_t *sender(void) { return &st; }
bool sender_busy(void) { return newer_online(); }

static bool begin(bool sends) {
    if (newer_online()) { newer_stop(); for (int i = 0; i < 400 && newer_online(); i++) vTaskDelay(pdMS_TO_TICKS(10)); } if (newer_online()) return false; job.sends = sends; st.why[0] = 0; last = SENDER_IDLE; st.state = SENDER_JOINS; if (newer_start(NEWER_SEND)) return true; st.state = SENDER_IDLE; return false;
}
bool sender_look(const char *a, uint64_t units) { sender_stop(); st.n = 0; strlcpy(job.address, a, sizeof job.address); job.units = units; return begin(false); }
bool sender_send(const char *hex, const char *txid) { char *const h = heap_caps_malloc(strlen(hex) + 1, MALLOC_CAP_SPIRAM); if (!h) return false; strcpy(h, hex); if (newer_online()) newer_stop(); for (int i = 0; i < 400 && newer_online(); i++) vTaskDelay(pdMS_TO_TICKS(10)); if (newer_online()) { free(h); return false; } free(job.hex); job.hex = h; strlcpy(job.txid, txid, sizeof job.txid); return begin(true); }
void sender_stop(void) { if (st.state == SENDER_JOINS || st.state == SENDER_LOOKS || st.state == SENDER_SENDS || st.state == SENDER_ASKS) newer_stop(); }

/* One question. Answers the server's status, 0 where nothing came, and what it said in b, n bytes and a zero */
static int ask(volatile bool *stop, const char *url, const char *post, char *b, int *n) {
    const esp_http_client_config_t c = { .url = url, .method = post ? HTTP_METHOD_POST : HTTP_METHOD_GET, .crt_bundle_attach = esp_crt_bundle_attach, .timeout_ms = EACH_MS, .buffer_size = 2048, .user_agent = "Jonemo", .disable_auto_redirect = true }; esp_http_client_handle_t h = esp_http_client_init(&c); int code = 0, len = 0, k; *n = 0; b[0] = 0; if (!h) return 0;
    const int out = post ? (int)strlen(post) : 0; if (out) esp_http_client_set_header(h, "Content-Type", "text/plain");
    if (esp_http_client_open(h, out) == ESP_OK && (!out || esp_http_client_write(h, post, out) == out) && esp_http_client_fetch_headers(h) >= 0) {
        code = esp_http_client_get_status_code(h); const TickType_t t0 = xTaskGetTickCount(); while (!*stop && len < CAP - 1 && xTaskGetTickCount() - t0 < pdMS_TO_TICKS(3 * EACH_MS) && (k = esp_http_client_read(h, b + len, CAP - 1 - len)) > 0) len += k; if (!esp_http_client_is_complete_data_received(h)) code = 0;
    }
    esp_http_client_close(h); esp_http_client_cleanup(h); b[len] = 0; *n = len; ESP_LOGI(TAG, "%s: %d, %d bytes", out ? "sent" : "asked", code, len); return *stop ? 0 : code;
}

/* ---------- looking up ---------- */
static bool proved(volatile bool *stop, int first, const send_coin *q, const uint8_t *own, size_t own_n, char *b) {   /* the amount stands in the transaction that it comes from, whose number is the hash of what is in it: no server can lie about it */
    char id[65], u[160]; for (int i = 0; i < 32; i++) snprintf(id + 2 * i, 3, "%02x", q->txid[i]); int n; const char *at;
    for (int t = 0; !*stop && (at = site_at(t ? t - (t <= first) : first)); t++) { snprintf(u, sizeof u, "%s/tx/%s/raw", at, id); uint64_t v; const uint8_t *s; size_t l; if (ask(stop, u, NULL, b, &n) == 200 && payment_earlier((uint8_t *)b, (size_t)n, q->txid, q->vout, &v, &s, &l)) return v == q->value && l == own_n && !memcmp(s, own, l); }
    return false;
}
static const char *look(volatile bool *stop, char *b) {
    char u[192]; int n, k, got = -1; const char *at; uint8_t own[42]; size_t own_n; if (!send_script(&COINS[COIN_BTC], job.address, own, &own_n)) return W_PAY_NO_GOOD_ANSWER;
    for (k = 0; !*stop && got < 0 && (at = site_at(k)); k++) { snprintf(u, sizeof u, "%s/address/%s/utxo", at, job.address); if (ask(stop, u, NULL, b, &n) == 200) got = send_read_coins(b, st.coins, SEND_COINS); } if (got < 0) return W_PAY_NO_GOOD_ANSWER; const int from = k - 1;
    bool fees = false; for (k = 0; !*stop && !fees && (at = site_at(k)); k++) for (int w = 0; w < 2 && !fees && !*stop; w++) { snprintf(u, sizeof u, "%s%s", at, w ? "/fee-estimates" : "/v1/fees/recommended"); fees = ask(stop, u, NULL, b, &n) == 200 && send_read_rates(b, st.rate); } if (!fees) return W_PAY_NO_GOOD_ANSWER;
    int most = 0; for (int i = 0; i < 3; i++) { send_plan q; if (send_plan_of(&COINS[COIN_BTC], st.coins, got, job.units, st.rate[i], &q) == SEND_OK && q.inputs > most) most = q.inputs; } for (int i = 0; i < most; i++) if (!proved(stop, from, &st.coins[i], own, own_n, b)) return W_PAY_NO_GOOD_ANSWER;
    st.n = got; return NULL;
}

/* ---------- sending: the same rule as js/wallet.js broadcast ---------- */
static bool says(const char *b, const char *const *words) { for (; *words; words++) if (strcasestr(b, *words)) return true; return false; }
static bool knows(volatile bool *stop, int k, char *b) { char u[160]; int n; const char *const at = site_at(k); if (!at) return false; snprintf(u, sizeof u, "%s/tx/%s", at, job.txid); return ask(stop, u, NULL, b, &n) == 200 && strstr(b, job.txid); }
static const char *sends_it(volatile bool *stop, char *b) {       /* last: SENT or UNSURE; or why it wasn't sent, only where that is sure */
    static const char *const HAS[] = { "already in", "already known", "already have", "already exists", "known transaction", "txn-already", NULL }, *const BUSY[] = { "rate limit", "too many", "busy", "unavailable", "connection", "forbidden", "timeout", "time out", "timed out", "internal error", NULL };
    char u[96]; int n, took = -1; bool open = false; const char *at; static char why[120]; why[0] = 0;
    for (int k = 0; !*stop && took < 0 && (at = site_at(k)); k++) {
        snprintf(u, sizeof u, "%s/tx", at); const int code = ask(stop, u, job.hex, b, &n); if (code == 200 || says(b, HAS)) { took = k; break; } if (code < 400 || code >= 500) { open = true; continue; } if (says(b, BUSY)) continue;
        const char *p = strstr(b, "\"message\":\""); p = p ? p + 11 : b; int l = 0; char w[64]; for (; *p && *p != '"' && l < (int)sizeof w - 1; p++) if (isprint((unsigned char)*p)) w[l++] = *p; w[l] = 0; snprintf(why, sizeof why, W_SEND_REFUSED, w);   /* what is wrong with it is the same at the next one, but where one before may have taken it */ if (!open) return why;
    }
    st.state = SENDER_ASKS; for (int i = 0; i < AGAINS && !*stop; i++) { for (int k = 0; site_at(k) && !*stop; k++) if (k != took && knows(stop, k, b)) { last = SENDER_SENT; return NULL; } for (int t = 0; t < GAP_MS / 50 && !*stop; t++) vTaskDelay(pdMS_TO_TICKS(50)); }
    if (took < 0 && !open) return why[0] ? why : W_PAY_NO_GOOD_ANSWER; last = SENDER_UNSURE; return NULL;
}
void sender_line(volatile bool *stop, const char *bad) {
    char *const b = bad ? NULL : heap_caps_malloc(CAP, MALLOC_CAP_SPIRAM); if (!bad && !b) bad = W_COMMON_NOT_ENOUGH_MEMORY;
    if (!bad) { st.state = job.sends ? SENDER_SENDS : SENDER_LOOKS; last = SENDER_LOOKED; bad = job.sends ? sends_it(stop, b) : look(stop, b); } free(b); if (bad) { strlcpy(st.why, bad, sizeof st.why); last = SENDER_FAILED; } if (*stop) last = job.sends && st.state >= SENDER_SENDS ? SENDER_UNSURE : SENDER_IDLE;
}
void sender_over(void) { st.state = last; }
