#!/bin/bash
# device.sh NEWER.C CORE: the device's own newer.c (port/device.patch in), with a pretend Wi-Fi, web and memory around it. What it sends for an update over Wi-Fi, when, how often, and that the update never notices
set -e; D=$(mktemp -d); mkdir -p $D/freertos; N=$(realpath "$1"); C=$(realpath "$2")
for f in net.h clock.h boardver.h version.h freertos/FreeRTOS.h freertos/task.h esp_http_client.h esp_crt_bundle.h esp_ota_ops.h esp_app_desc.h esp_system.h esp_log.h; do echo '#include "pretend.h"' > $D/$f; done; cp "$N" "$(dirname "$N")/newer.h" $D/   # away from the real net.h and the others beside it
cat > $D/pretend.h <<'H'
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include <stdlib.h>
#define PUCK_VERSION "1.1.500"
typedef int esp_err_t; enum { ESP_OK, ESP_FAIL = -1 };
int setting_int(const char *k, int d); void setting_save_int(const char *k, int v); void clock_set_http(const char *v);
typedef enum { NET_JOINED, NET_WRONG_PASSWORD, NET_NO_SUCH, NET_NO_ANSWER } net_result; net_result net_join(const char *a, const char *b, int ms); void net_off(void);
typedef enum { HTTP_METHOD_GET, HTTP_METHOD_POST } esp_http_client_method_t; typedef enum { HTTP_EVENT_ON_HEADER = 3 } esp_http_client_event_id_t; typedef struct { esp_http_client_event_id_t event_id; char *header_key, *header_value; } esp_http_client_event_t;
typedef struct { const char *url; const char *user_agent; esp_http_client_method_t method; int timeout_ms; bool disable_auto_redirect; esp_err_t (*event_handler)(esp_http_client_event_t *); int buffer_size; esp_err_t (*crt_bundle_attach)(void *); } esp_http_client_config_t;
typedef struct web *esp_http_client_handle_t; esp_http_client_handle_t esp_http_client_init(const esp_http_client_config_t *c); esp_err_t esp_http_client_set_header(esp_http_client_handle_t h, const char *k, const char *v); esp_err_t esp_http_client_open(esp_http_client_handle_t h, int n);
int esp_http_client_write(esp_http_client_handle_t h, const char *b, int n); int64_t esp_http_client_fetch_headers(esp_http_client_handle_t h); int esp_http_client_get_status_code(esp_http_client_handle_t h); int esp_http_client_read(esp_http_client_handle_t h, char *b, int n); esp_err_t esp_http_client_close(esp_http_client_handle_t h); esp_err_t esp_http_client_cleanup(esp_http_client_handle_t h); esp_err_t esp_crt_bundle_attach(void *);
typedef struct { size_t size; } esp_partition_t; typedef uint32_t esp_ota_handle_t; enum { OTA_WITH_SEQUENTIAL_WRITES }; typedef struct { uint32_t magic_word; char version[32], project_name[32]; } esp_app_desc_t; enum { ESP_APP_DESC_MAGIC_WORD = 0x1234 };
const esp_partition_t *esp_ota_get_next_update_partition(const void *); esp_err_t esp_ota_get_partition_description(const esp_partition_t *, esp_app_desc_t *); esp_err_t esp_ota_begin(const esp_partition_t *, size_t, esp_ota_handle_t *); esp_err_t esp_ota_write(esp_ota_handle_t, const void *, size_t); esp_err_t esp_ota_abort(esp_ota_handle_t); esp_err_t esp_ota_end(esp_ota_handle_t); esp_err_t esp_ota_set_boot_partition(const esp_partition_t *); esp_err_t esp_ota_mark_app_valid_cancel_rollback(void); void esp_restart(void);
enum { pdPASS = 1 }; typedef void *TaskHandle_t; int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c); void vTaskDelay(int t); void vTaskDelete(void *t); 
#define pdMS_TO_TICKS(x) (x)
#define ESP_LOGI(t, ...) ((void)0)
H
cat > $D/test.c <<'T'
#include "pretend.h"
#include "newer.h"
#include "release.h"
#include <pthread.h>
#include <unistd.h>
#include <time.h>
struct web { char url[160], body[200], heads[200]; int method, status, at, timeout; bool redirects; };
static struct { char k[20]; int v; } mem[20]; static int n_mem, writes; int setting_int(const char *k, int d) { for (int i = 0; i < n_mem; i++) if (!strcmp(mem[i].k, k)) return mem[i].v; return d; }
void setting_save_int(const char *k, int v) { if (strlen(k) > 15) { puts("BAD a name too long for its memory"); exit(1); } writes++; for (int i = 0; i < n_mem; i++) if (!strcmp(mem[i].k, k)) { mem[i].v = v; return; } strcpy(mem[n_mem].k, k); mem[n_mem++].v = v; }
static int wifi, offs, answer = 204, sent; static bool github = true, on; static const char *latest = "1.1.500"; static struct web got, w;
net_result net_join(const char *a, const char *b, int ms) { on = !wifi; return wifi; } void net_off(void) { on = false; offs++; } void clock_set_http(const char *v) {} esp_err_t esp_crt_bundle_attach(void *c) { return 0; }
esp_http_client_handle_t esp_http_client_init(const esp_http_client_config_t *c) { if (!c->crt_bundle_attach || !on) { puts("BAD no check of the certificate, or no Wi-Fi"); exit(1); } memset(&w, 0, sizeof w); strcpy(w.url, c->url); w.method = c->method; w.timeout = c->timeout_ms; w.redirects = !c->disable_auto_redirect; return &w; }
esp_err_t esp_http_client_set_header(esp_http_client_handle_t h, const char *k, const char *v) { strcat(h->heads, k); return 0; }
esp_err_t esp_http_client_open(esp_http_client_handle_t h, int n) { if (strstr(h->url, "count.")) { sent++; got = *h; return answer ? 0 : -1; } return github ? 0 : -1; }
int esp_http_client_write(esp_http_client_handle_t h, const char *b, int n) { memcpy(h->body, b, n); got = *h; return n; } static int slow; int64_t esp_http_client_fetch_headers(esp_http_client_handle_t h) { if (h->method && slow) usleep(slow * 1000); return answer == -1 && h->method ? -1 : 0; } int esp_http_client_get_status_code(esp_http_client_handle_t h) { return h->method ? answer : 200; }
int esp_http_client_read(esp_http_client_handle_t h, char *b, int n) { if (h->at++) return 0; char z[129]; memset(z, 'a', 128); z[128] = 0; return snprintf(b, n, "{\"board\":\"" RELEASE_BOARD "\",\"version\":\"%s\",\"file\":\"jonemo-" RELEASE_BOARD "-v%s.bin\",\"sha256\":\"%.64s\",\"sig\":\"%s\"}", latest, latest, z, z); }
esp_err_t esp_http_client_close(esp_http_client_handle_t h) { return 0; } esp_err_t esp_http_client_cleanup(esp_http_client_handle_t h) { return 0; }
static bool there; esp_err_t esp_ota_get_partition_description(const esp_partition_t *p, esp_app_desc_t *d) { strcpy(d->version, latest); return there ? 0 : -1; } const esp_partition_t *esp_ota_get_next_update_partition(const void *p) { static esp_partition_t s = { 1 << 22 }; return &s; } esp_err_t esp_ota_begin(const esp_partition_t *a, size_t b, esp_ota_handle_t *c) { return 0; } esp_err_t esp_ota_write(esp_ota_handle_t a, const void *b, size_t c) { return 0; } esp_err_t esp_ota_abort(esp_ota_handle_t a) { return 0; } esp_err_t esp_ota_end(esp_ota_handle_t a) { return 0; } esp_err_t esp_ota_set_boot_partition(const esp_partition_t *p) { return 0; }
static int kept; esp_err_t esp_ota_mark_app_valid_cancel_rollback(void) { kept++; return 0; } static bool side; static volatile int again; static int then; void esp_restart(void) { then = sent; again++; } void vTaskDelay(int t) { if (side) usleep(t * 1000); } void vTaskDelete(void *t) {} static void (*job)(void *); static void *job_arg; static void *run(void *x) { job(job_arg); return NULL; } int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c) { if (!side) { f(a); return pdPASS; } job = f; job_arg = a; pthread_t t; pthread_create(&t, NULL, run, NULL); pthread_detach(t); return pdPASS; }
bool ours(const release_t *r) { return true; } void random_buffer(uint8_t *b, size_t n) { memset(b, 7, n); } void tc_fault_handler(const char *m) { abort(); }
static int bad; static void say(const char *what, bool ok) { if (!ok) bad++; printf("%s %s\n", ok ? "ok " : "BAD", what); }
static void fresh(int tried) { n_mem = 0; sent = 0; answer = 204; wifi = 0; github = true; memset(&got, 0, sizeof got); if (tried) { setting_save_int("upd_tried", tried); setting_save_int("upd_times", 1); } }
int main(void) {
    const int me = (int)release_number(PUCK_VERSION); char want[80]; snprintf(want, sizeof want, "{\"version\":\"1.1.500\",\"board\":\"%s\"}", RELEASE_BOARD);
    fresh(me); newer_started(); say("the new version stays, before anything is sent", kept == 1 && !sent); newer_start(NEWER_LOOK); say("sent at the first look after an update over Wi-Fi", sent == 1); say("only version and board", !strcmp(got.body, want) && !strcmp(got.heads, "Content-Type")); puts(got.body);
    say("to the counter, no redirects, at most 5 s", !strcmp(got.url, "https://install.jonemo.com/updated") && !got.redirects && got.timeout == 5000); say("the look says what it says", newer()->state == NEWER_LATEST && !newer_busy() && !on);
    newer_start(NEWER_LOOK); newer_started(); newer_start(NEWER_LOOK); say("once for each version", sent == 1);
    fresh(0); newer_started(); newer_start(NEWER_LOOK); say("put on with a cable: the page tells it, not the device", !sent);
    fresh(me - 1); newer_started(); newer_start(NEWER_LOOK); say("an update that was left again: the old version runs, nothing is sent", !sent && setting_int("upd_tried", 0) == me - 1);
    fresh(me); newer_started(); answer = 422; for (int i = 0; i < 3; i++) newer_start(NEWER_LOOK); say("not on the list yet: again at the next looks", sent == 3); answer = 204; newer_start(NEWER_LOOK); newer_start(NEWER_LOOK); say("until it is counted", sent == 4);
    const int answers[] = { 0, -1, 404, 429, 503, 200, 302 }; for (int a = 0; a < 7; a++) { fresh(me); newer_started(); answer = answers[a]; bool fine = true; for (int i = 0; i < 14; i++) { newer_start(NEWER_LOOK); fine = fine && newer()->state == NEWER_LATEST && !newer()->msg[0] && !newer_busy(); } char t[80]; snprintf(t, sizeof t, answer == -1 ? "answer %d (none): once" : "answer %d: ten looks, then left, and no look notices", answer); say(t, sent == (answer == -1 ? 1 : 10) && fine); }
    fresh(me); newer_started(); answer = 0; latest = "1.1.501"; newer_start(NEWER_LOOK); say("counter gone, and a newer version is still found", newer()->state == NEWER_FOUND && !strcmp(newer()->version, "1.1.501") && !newer()->msg[0]); latest = "1.1.500";
    fresh(me); newer_started(); wifi = NET_NO_SUCH; newer_start(NEWER_LOOK); say("no Wi-Fi: nothing sent, no try used up", !sent && !setting_int("upd_counts", 0)); wifi = 0; github = false; newer_start(NEWER_LOOK); say("GitHub silent: nothing sent", !sent && newer()->state == NEWER_FAILED); github = true; newer_start(NEWER_LOOK); say("and sent once both are back", sent == 1);
    const int before = writes; for (int i = 0; i < 20; i++) newer_start(NEWER_LOOK); say("nothing more is written to its memory", writes == before);
    /* right before the restart into a version that is ready. The task beside the screen's, as on the device */
    side = true; there = true; latest = "1.1.501"; const int next = me + 1; snprintf(want, sizeof want, "{\"version\":\"1.1.501\",\"board\":\"%s\"}", RELEASE_BOARD);
    #define READY() do { fresh(0); setting_save_int("upd_ready", next); again = then = slow = 0; newer_start(NEWER_TAKE); for (int i = 0; i < 100 && newer()->state != NEWER_READY; i++) usleep(10000); usleep(100000); } while (0)
    #define OVER() while (newer_busy()) usleep(10000)
    READY(); say("ready: the Wi-Fi stays on, nothing is sent yet", newer()->state == NEWER_READY && on && !sent); newer_switch(); say("sent before the restart, the new version and board", again == 1 && then == 1 && !strcmp(got.body, want) && got.timeout <= 3000); OVER(); say("and noted, so that the new one doesn't tell it again", setting_int("upd_said", 0) == next);
    READY(); newer_stop(); OVER(); say("called off: nothing sent, the Wi-Fi goes off, it stays ready", !sent && !on && newer()->state == NEWER_READY && !again); newer_switch(); say("and it still changes over later", again == 1 && !sent);
    READY(); answer = 422; newer_switch(); OVER(); say("surely not counted: left for after the restart", again == 1 && then == 1 && !setting_int("upd_said", 0) && setting_int("upd_tried", 0) == next);
    READY(); answer = 0; newer_switch(); OVER(); say("no counter: the restart comes anyway", again == 1 && !setting_int("upd_said", 0));
    READY(); answer = -1; newer_switch(); OVER(); say("sent but no answer: not made twice", again == 1 && setting_int("upd_said", 0) == next);
    READY(); slow = 6000; time_t a = time(NULL); newer_switch(); say("a counter that hangs holds the restart up 3 s at most", again == 1 && time(NULL) - a <= 4 && setting_int("upd_said", 0) == next); slow = 0; OVER();
    side = false; there = false; latest = "1.1.500"; for (int k = 0; k < 2; k++) { fresh(me); if (k) setting_save_int("upd_said", me); newer_started(); newer_start(NEWER_LOOK); say(k ? "told before the restart: nothing after it" : "not told before it: told after it", sent == !k && kept); }
    fresh(me); newer_started(); answer = -1; newer_start(NEWER_LOOK); newer_start(NEWER_LOOK); say("after the restart too, one without an answer isn't made again", sent == 1);
    printf("%d BAD\n", bad); return bad > 0;
}
T
T="$C/../components/trezor_crypto"; SRC="$C/release.c $(for f in sha2.c sha3.c memzero.c consteq.c rand.c ed25519-donna/{ed25519,curve25519-donna-32bit,curve25519-donna-helpers,curve25519-donna-scalarmult-base,ed25519-donna-32bit-tables,ed25519-donna-basepoint-table,ed25519-donna-impl-base,modm-donna-32bit}.c; do echo "$T/$f"; done)"
for b in big small; do echo "== $b"; F="-std=gnu11 -D_GNU_SOURCE -w -DRELEASE_BOARD=\"$b\" -I$D -I$C -I$T"; gcc $F -Drelease_ours=ours -c $D/newer.c -o $D/newer.o; gcc $F $D/test.c $D/newer.o $SRC -pthread -o $D/t; $D/t; done; rm -rf "$D"
