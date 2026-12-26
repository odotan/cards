/*
 * update.c - Update software over Wi-Fi, in the DEVELOPMENT build only (CONFIG_PUCK_DEV_UPDATE).
 *
 * Wi-Fi stays off until Update software is opened on the puck, and goes off again when it closes.
 * The puck makes its own small Wi-Fi network (name puck-XXXX, a new random password each time, shown
 * as a QR code to join), and never joins any other network or the internet. On it, the puck serves
 * a small web site at http://192.168.4.1/: a home page with what the puck is running (easy to add
 * pages to: one handler and one line in update_start), and /update to upload a new version.
 *
 * The new version is written to the other app slot (ESP-IDF OTA). Before anything is written the
 * file must be a puck image (app description magic and project name "puck"); at the end ESP-IDF
 * checks the whole image (its checksum and SHA-256) before the puck switches to it. If the new
 * version then fails to start, the bootloader goes back to the old one (rollback).
 *
 * The final offline build is made with sdkconfig.offline: this file is left out and Wi-Fi is off.
 */
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_mac.h"
#include "esp_random.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_app_desc.h"
#include "esp_log.h"
#include "update.h"
#include "version.h"
#include "boardver.h"
#include "sdcard.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_chip_info.h"

#define TAG "update"
static update_status_t st;
static httpd_handle_t server;
static esp_netif_t *ap;
static bool wifi_ready;

const update_status_t *update_status(void) { return &st; }

static const char PAGE[] =
"<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>Puck: Update software</title><style>"
"body{margin:0;background:#C8D3EA;font:16px system-ui,sans-serif;color:#1C2840}"
"main{max-width:420px;margin:0 auto;padding:24px}"
".card{background:#1C2840;color:#C8D3EA;border-radius:22px;padding:22px;margin-bottom:16px}"
"h1{font-size:22px;margin:0 0 6px}p{margin:8px 0;line-height:1.4}"
"button,label.f{display:block;width:100%;box-sizing:border-box;border:0;border-radius:26px;padding:15px;font:600 17px system-ui;"
"text-align:center;background:#C8D3EA;color:#1C2840;margin-top:12px;cursor:pointer}"
"button:disabled{opacity:.5}input{display:none}progress{width:100%;height:14px;margin-top:12px}"
"</style></head><body><main>"
"<p><a href='/' style='color:#1C2840'>Puck</a></p><div class=card><h1>Update puck software</h1><p>This puck runs <b id=cur>v?</b>.</p>"
"<p>Choose the new <b>puck-v&hellip;.bin</b> file you downloaded. The same file as for USB works here.</p>"
"<label class=f>Choose file<input id=f type=file accept='.bin'></label>"
"<p id=info></p><button id=go disabled>Update</button><progress id=pr max=1 value=0 hidden></progress>"
"<p id=out></p></div>"
"<div class=card><p>The puck checks the file before it switches to it, and goes back to the old version "
"if the new one doesn't start.</p></div></main><script>"
"var buf=null;fetch('/info').then(r=>r.json()).then(j=>cur.textContent='v'+j.version);"
"function str(u,o){var s='';for(var i=0;i<32&&u[o+i];i++)s+=String.fromCharCode(u[o+i]);return s}"
"function app(u,o){return u[o+32]==0x32&&u[o+33]==0x54&&u[o+34]==0xCD&&u[o+35]==0xAB}"
"f.onchange=async function(){out.textContent='';var a=new Uint8Array(await f.files[0].arrayBuffer()),o=-1;"
"if(app(a,0))o=0;else if(a.length>0x10040&&app(a,0x10000))o=0x10000;"
"if(o<0||str(a,o+80)!='puck'){info.textContent='That is not a puck software file.';go.disabled=true;return}"
"buf=a.subarray(o);info.textContent='This file is puck v'+str(a,o+48)+' ('+Math.round(buf.length/1024)+' KB).';go.disabled=false};"
"go.onclick=function(){go.disabled=true;pr.hidden=false;out.textContent='Sending...';var x=new XMLHttpRequest();"
"x.open('POST','/update');x.upload.onprogress=e=>{pr.value=e.loaded/e.total};"
"x.onload=()=>{out.textContent=x.status==200?'Done. The puck is restarting with the new version.':'Not updated: '+x.responseText;"
"if(x.status!=200)go.disabled=false};x.onerror=()=>{out.textContent='The connection to the puck dropped. Try again.';go.disabled=false};"
"x.send(buf)};"
"</script></body></html>";


/* The home page: what the puck is, what it runs, and links to the other pages. */
static const char HOME_HEAD[] =
"<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>Puck</title><style>body{margin:0;background:#C8D3EA;font:16px system-ui,sans-serif;color:#1C2840}"
"main{max-width:420px;margin:0 auto;padding:24px}.card{background:#1C2840;color:#C8D3EA;border-radius:22px;padding:22px;margin-bottom:16px}"
"h1{font-size:24px;margin:0 0 4px}table{width:100%;border-collapse:collapse}td{padding:6px 0;border-top:1px solid #33405C}"
"td+td{text-align:right;font-weight:600}a.b{display:block;text-align:center;background:#C8D3EA;color:#1C2840;border-radius:26px;"
"padding:15px;font-weight:600;text-decoration:none;margin-top:12px}</style></head><body><main>";

static esp_err_t home_get(httpd_req_t *r) {
    char b[1200];
    const esp_partition_t *run = esp_ota_get_running_partition();
    int64_t up = esp_timer_get_time() / 1000000;
    int n = snprintf(b, sizeof b,
        "<div class=card><h1>Puck v%s dev</h1><p>Development build. Wi-Fi is on only while Update software is open on the puck.</p>"
        "<table><tr><td>Running from</td><td>%s</td></tr>"
        "<tr><td>Screen setting</td><td>%d</td></tr><tr><td>Microphone</td><td>%s</td></tr>"
        "<tr><td>SD card</td><td>%s</td></tr><tr><td>Free memory</td><td>%u KB + %u KB PSRAM</td></tr>"
        "<tr><td>On for</td><td>%dm %02ds</td></tr></table>"
        "<a class=b href='/update'>Update software</a></div></main></body></html>",
        PUCK_VERSION, run ? run->label : "?", setting_screen(), setting_mic() == 2 ? "2 (PDM)" : "1 (I2S)",
        sd_ok() ? "in" : "not found",
        (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024), (unsigned)(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024),
        (int)(up / 60), (int)(up % 60));
    httpd_resp_set_type(r, "text/html");
    httpd_resp_set_hdr(r, "Cache-Control", "no-store");
    httpd_resp_send_chunk(r, HOME_HEAD, sizeof HOME_HEAD - 1);
    httpd_resp_send_chunk(r, b, n);
    return httpd_resp_send_chunk(r, NULL, 0);
}

static esp_err_t page_get(httpd_req_t *r) {
    httpd_resp_set_type(r, "text/html");
    httpd_resp_set_hdr(r, "Cache-Control", "no-store");
    return httpd_resp_send(r, PAGE, sizeof PAGE - 1);
}
static esp_err_t info_get(httpd_req_t *r) {
    char b[64];
    snprintf(b, sizeof b, "{\"version\":\"%s\"}", PUCK_VERSION);
    httpd_resp_set_type(r, "application/json");
    return httpd_resp_send(r, b, HTTPD_RESP_USE_STRLEN);
}
static esp_err_t fail(httpd_req_t *r, esp_ota_handle_t h, const char *why) {
    if (h) esp_ota_abort(h);
    snprintf(st.msg, sizeof st.msg, "%s", why);
    st.state = UPD_FAILED;
    httpd_resp_set_status(r, "400 Bad Request");
    return httpd_resp_send(r, why, HTTPD_RESP_USE_STRLEN);
}

/* Cancel on the puck sets this; the upload loop sees it within a moment and throws the half-written copy
   away. Nothing switches over unless the whole file arrived, passed its check and nobody cancelled. */
static volatile bool cancelling;

/* "0.0.11" -> 11 + 0 * 1000 + 0 * 1000000; anything unreadable counts as 0 */
static long version_number(const char *v) {
    long a = 0, b = 0, c = 0;
    if (sscanf(v, "%ld.%ld.%ld", &a, &b, &c) < 3) return 0;
    return a * 1000000 + b * 1000 + c;
}

static esp_err_t update_post(httpd_req_t *r) {
    static EXT_RAM_BSS_ATTR char buf[4096];
    esp_ota_handle_t h = 0;
    const esp_partition_t *slot = esp_ota_get_next_update_partition(NULL);
    if (!slot) return fail(r, 0, "This puck has no second app slot. Flash it once by USB.");
    if (r->content_len < 0x1000 || r->content_len > slot->size) return fail(r, 0, "The file is the wrong size.");
    st.total = r->content_len; st.got = 0; st.state = UPD_RECEIVING; st.new_version[0] = 0;
    int left = r->content_len, waits = 0;
    bool first = true;
    cancelling = false;
    while (left > 0) {
        if (cancelling) return fail(r, h, "Cancelled on the puck, so nothing changed.");
        int n = httpd_req_recv(r, buf, left < (int)sizeof buf ? left : (int)sizeof buf);
        if (n == HTTPD_SOCK_ERR_TIMEOUT) { if (++waits >= 3) return fail(r, h, "The upload stopped part way."); continue; }
        waits = 0;
        if (n <= 0) return fail(r, h, "The upload stopped part way.");
        if (first) {
            /* image header (24) + first segment header (8), then the app description */
            const esp_app_desc_t *d = (const esp_app_desc_t *)(buf + 32);
            if (n < 32 + (int)sizeof(esp_app_desc_t) || d->magic_word != ESP_APP_DESC_MAGIC_WORD || strncmp(d->project_name, "puck", 32))
                return fail(r, 0, "That is not a puck software file.");
            snprintf(st.new_version, sizeof st.new_version, "%.32s", d->version);
            if (version_number(st.new_version) < version_number(PUCK_VERSION)) {   /* the wrong file, most likely */
                char why[96];
                snprintf(why, sizeof why, "That file is v%s, older than this puck's v%s, so nothing changed.", st.new_version, PUCK_VERSION);
                return fail(r, 0, why);
            }
            if (esp_ota_begin(slot, OTA_WITH_SEQUENTIAL_WRITES, &h) != ESP_OK) return fail(r, 0, "Could not start writing.");
            first = false;
        }
        if (esp_ota_write(h, buf, n) != ESP_OK) return fail(r, h, "Could not write the new version.");
        left -= n; st.got += n;
    }
    if (cancelling) return fail(r, h, "Cancelled on the puck, so nothing changed.");
    if (esp_ota_end(h) != ESP_OK) return fail(r, 0, "The file failed its check, so nothing changed.");
    if (cancelling) return fail(r, 0, "Cancelled on the puck, so nothing changed.");
    if (esp_ota_set_boot_partition(slot) != ESP_OK) return fail(r, 0, "Could not switch to the new version.");
    httpd_resp_sendstr(r, "ok");
    st.state = UPD_DONE;                                  /* the screen shows it and restarts the puck */
    ESP_LOGI(TAG, "new version %s written to %s", st.new_version, slot->label);
    return ESP_OK;
}

static void on_wifi(void *arg, esp_event_base_t base, int32_t id, void *data) {
    if (id == WIFI_EVENT_AP_STACONNECTED && st.state == UPD_WAIT_JOIN) st.state = UPD_JOINED;
    else if (id == WIFI_EVENT_AP_STADISCONNECTED && st.state == UPD_JOINED) st.state = UPD_WAIT_JOIN;
}

bool update_start(void) {
    if (st.state != UPD_OFF) return true;
    memset(&st, 0, sizeof st);
    if (!wifi_ready) {
        if (esp_netif_init() != ESP_OK) return false;
        esp_err_t e = esp_event_loop_create_default();
        if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) return false;
        if (!ap) ap = esp_netif_create_default_wifi_ap();   /* once: a second one, after a start that failed, stopped the puck */
        wifi_init_config_t ic = WIFI_INIT_CONFIG_DEFAULT();
        if (esp_wifi_init(&ic) != ESP_OK) return false;
        esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi, NULL);
        esp_wifi_set_storage(WIFI_STORAGE_RAM);
        wifi_ready = true;
    }
    uint8_t mac[6]; esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
    snprintf(st.ssid, sizeof st.ssid, "puck-%02X%02X", mac[4], mac[5]);
    static const char abc[] = "abcdefghjkmnpqrstuvwxyz23456789";   /* no look-alike letters */
    for (int i = 0; i < 8; i++) st.pass[i] = (char)('0' + esp_random() % 10);   /* 8 digits, new each time: easy to type */
    st.pass[8] = 0;
    (void)abc;
    wifi_config_t wc = { 0 };
    memcpy(wc.ap.ssid, st.ssid, strlen(st.ssid)); wc.ap.ssid_len = strlen(st.ssid);
    memcpy(wc.ap.password, st.pass, strlen(st.pass));
    wc.ap.channel = 6; wc.ap.max_connection = 1; wc.ap.authmode = WIFI_AUTH_WPA2_PSK;
    wc.ap.pmf_cfg.required = false;
    if (esp_wifi_set_mode(WIFI_MODE_AP) != ESP_OK || esp_wifi_set_config(WIFI_IF_AP, &wc) != ESP_OK || esp_wifi_start() != ESP_OK)
        return false;
    httpd_config_t hc = HTTPD_DEFAULT_CONFIG();
    hc.recv_wait_timeout = 15; hc.stack_size = 8192;
    if (httpd_start(&server, &hc) != ESP_OK) { esp_wifi_stop(); return false; }
    httpd_uri_t u0 = { .uri = "/", .method = HTTP_GET, .handler = home_get };
    httpd_register_uri_handler(server, &u0);
    httpd_uri_t u1 = { .uri = "/update", .method = HTTP_GET, .handler = page_get };
    httpd_uri_t u2 = { .uri = "/info", .method = HTTP_GET, .handler = info_get };
    httpd_uri_t u3 = { .uri = "/update", .method = HTTP_POST, .handler = update_post };
    httpd_register_uri_handler(server, &u1);
    httpd_register_uri_handler(server, &u2);
    httpd_register_uri_handler(server, &u3);
    st.state = UPD_WAIT_JOIN;
    ESP_LOGI(TAG, "Wi-Fi on: %s", st.ssid);
    return true;
}

/* Stopping the web server waits for an upload in progress to end, so it runs on its own little task:
   the screen goes back home at once instead of waiting. */
static void stop_task(void *arg) {
    httpd_handle_t sv = arg;
    httpd_stop(sv);
    vTaskDelete(NULL);
}
void update_stop(void) {
    cancelling = true;
    if (server) {
        httpd_handle_t sv = server; server = NULL;
        if (xTaskCreate(stop_task, "upd_stop", 4096, sv, 4, NULL) != pdPASS) httpd_stop(sv);
    }
    if (wifi_ready) esp_wifi_stop();
    memset(st.pass, 0, sizeof st.pass);
    st.state = UPD_OFF;
    ESP_LOGI(TAG, "Wi-Fi off");
}
