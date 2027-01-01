/*
 * update.c - the puck's own small Wi-Fi network and the pages on it (not in the offline build: CONFIG_PUCK_DEV_UPDATE).
 *
 * It is on only while one of its two screens is open on the puck: Settings > General > Software update > Wi-Fi, where a phone says which
 * network the puck joins to look for new versions (main/newer.c), and > From a file, where a phone hands it one. The network is
 * named puck-XXXX and has a new password each time, shown as a QR code to join. The pages are at http://192.168.4.1/.
 *
 * A file is written to the other app slot (ESP-IDF OTA). Before anything is written the file must be a puck image (app description
 * magic and project name "puck"); at the end ESP-IDF checks the whole image (its checksum and SHA-256) before the puck switches to
 * it. If the new version then fails to start, the bootloader goes back to the old one (rollback).
 */
#include <string.h>
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "words_data.h"
#include "freertos/task.h"
#include "net.h"
#include "lwip/sockets.h"
#include "esp_mac.h"
#include "esp_random.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_app_desc.h"
#include "esp_app_format.h"
#include "esp_log.h"
#include "update.h"
#include "speech_place.h"
#include "version.h"
#include "boardver.h"
#include "sdcard.h"
#include "newer.h"
#include "release.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_chip_info.h"

#define TAG "update"
static update_status_t st;
static httpd_handle_t server;


static const char PAGE[] =
"<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>Jonemo: Software update</title><style>"
"body{margin:0;background:#C8D3EA;font:16px system-ui,sans-serif;color:#1C2840}"
"main{max-width:420px;margin:0 auto;padding:24px}"
".card{background:#1C2840;color:#C8D3EA;border-radius:22px;padding:22px;margin-bottom:16px}"
"h1{font-size:22px;margin:0 0 6px}p{margin:8px 0;line-height:1.4}"
"button,label.f{display:block;width:100%;box-sizing:border-box;border:0;border-radius:26px;padding:15px;font:600 17px system-ui;"
"text-align:center;background:#C8D3EA;color:#1C2840;margin-top:12px;cursor:pointer}"
"button:disabled{opacity:.5}input{display:none}progress{width:100%;height:14px;margin-top:12px}"
"</style></head><body><main>"
"<p><a href='/' style='color:#1C2840'>Jonemo</a></p><div class=card><h1>Software update</h1><p>This device runs <b id=cur>v?</b>.</p>"
"<p>Choose the new <b>jonemo-" RELEASE_BOARD "-v&hellip;.bin</b> file you downloaded. The same file as for USB works here.</p>"
"<label class=f>Choose file<input id=f type=file accept='.bin'></label>"
"<p id=info></p><button id=go disabled>Update</button><progress id=pr max=1 value=0 hidden></progress>"
"<p id=out></p></div>"
"<div class=card><p>Jonemo checks the file before it switches to it, and goes back to the old version "
"if the new one doesn't start.</p></div></main><script>"
"var buf=null;fetch('/info').then(r=>r.json()).then(j=>cur.textContent=j.version);"
"function str(u,o){var s='';for(var i=0;i<32&&u[o+i];i++)s+=String.fromCharCode(u[o+i]);return s}"
"function app(u,o){return u[o+32]==0x32&&u[o+33]==0x54&&u[o+34]==0xCD&&u[o+35]==0xAB}"
"f.onchange=async function(){out.textContent='';var a=new Uint8Array(await f.files[0].arrayBuffer()),o=-1;"
"[0,0x10000,0x190000].forEach(x=>{if(o<0&&a.length>x+0x40&&app(a,x)&&str(a,x+80)=='puck')o=x});"
"if(o<0){info.textContent='That is not a file for this device.';go.disabled=true;return}"
"buf=a.subarray(o);info.textContent='This file is '+str(a,o+48)+' ('+Math.round(buf.length/1024)+' KB).';go.disabled=false};"
"go.onclick=function(){go.disabled=true;pr.hidden=false;out.textContent='Sending...';var x=new XMLHttpRequest();"
"x.open('POST','/update');x.upload.onprogress=e=>{pr.value=e.loaded/e.total};"
"x.onload=()=>{out.textContent=x.status==200?'Done. The device is restarting with the new version.':'Not updated: '+x.responseText;"
"if(x.status!=200)go.disabled=false};x.onerror=()=>{out.textContent='The connection to the device dropped. Try again.';go.disabled=false};"
"x.send(buf)};"
"</script></body></html>";


/* The home page: what the puck is, what it runs, and links to the other pages. */
static const char HOME_HEAD[] =
"<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>Jonemo</title><style>body{margin:0;background:#C8D3EA;font:16px system-ui,sans-serif;color:#1C2840}"
"main{max-width:420px;margin:0 auto;padding:24px}.card{background:#1C2840;color:#C8D3EA;border-radius:22px;padding:22px;margin-bottom:16px}"
"h1{font-size:24px;margin:0 0 4px}table{width:100%;border-collapse:collapse}td{padding:6px 0;border-top:1px solid}"
"td+td{text-align:right;font-weight:600}a.b{display:block;text-align:center;background:#C8D3EA;color:#1C2840;border-radius:26px;"
"padding:15px;font-weight:600;text-decoration:none;margin-top:12px}</style></head><body><main>";

static esp_err_t home_get(httpd_req_t *r) {
    char b[1200];
    const esp_partition_t *run = esp_ota_get_running_partition();
    int64_t up = esp_timer_get_time() / 1000000;
    int n = snprintf(b, sizeof b,
        "<div class=card><h1>Jonemo %s</h1><p>This network is on only while its screen is open on the device.</p>"
        "<table><tr><td>Running from</td><td>%s</td></tr>"
        "<tr><td>Screen setting</td><td>%d</td></tr><tr><td>Microphone</td><td>%s</td></tr>"
        "<tr><td>SD card</td><td>%s</td></tr><tr><td>Free memory</td><td>%u KB + %u KB PSRAM</td></tr>"
        "<tr><td>On for</td><td>%dm %02ds</td></tr></table>"
        "<a class=b href='/update'>Software update</a></div></main></body></html>",
        newer_have(), run ? run->label : "?", setting_screen(), setting_mic() == 2 ? "2 (PDM)" : "1 (I2S)",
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
    snprintf(b, sizeof b, "{\"version\":\"%s\"}", newer_have());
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
#if UPDATER
#define KEPT_SAYS W_WIFI_SEND_AGAIN   /* the version before is gone (newer.h) */
#else
#define KEPT_SAYS W_WIFI_NOTHING_CHANGED
#endif
static const char *kept(const char *why) { static char b[160]; snprintf(b, sizeof b, "%s%s", why, KEPT_SAYS); return b; }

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
    if (!slot) return fail(r, 0, W_WIFI_PUCK_HAS_NO_SECOND_PLACE);
    if (r->content_len < 0x1000 || r->content_len > APP_MOST(slot->size)) return fail(r, 0, W_WIFI_FILE_WRONG_SIZE);
    st.total = r->content_len; st.got = 0; st.state = UPD_RECEIVING; st.new_version[0] = 0;
    int left = r->content_len, waits = 0;
    bool first = true;
    cancelling = false;
    while (left > 0) {
        if (cancelling) return fail(r, h, kept(W_WIFI_CANCELLED_ON_PUCK));
        int n = httpd_req_recv(r, buf, left < (int)sizeof buf ? left : (int)sizeof buf);
        if (n == HTTPD_SOCK_ERR_TIMEOUT) { if (++waits >= 3) return fail(r, h, kept(W_WIFI_UPLOAD_STOPPED_PART_WAY)); continue; }
        waits = 0;
        if (n <= 0) return fail(r, h, kept(W_WIFI_UPLOAD_STOPPED_PART_WAY));
        if (first) {
            /* image header (24) + first segment header (8), then the app description */
            const esp_app_desc_t *d = (const esp_app_desc_t *)(buf + 32);
            if (n < 32 + (int)sizeof(esp_app_desc_t) || d->magic_word != ESP_APP_DESC_MAGIC_WORD || strncmp(d->project_name, "puck", 32) || ((const esp_image_header_t *)buf)->chip_id != CONFIG_IDF_FIRMWARE_CHIP_ID)   /* ours, and for this chip: the other board's file would never start */
                return fail(r, 0, W_WIFI_NOT_FILE_PUCK);
            snprintf(st.new_version, sizeof st.new_version, "%.32s", d->version);
            if (version_number(st.new_version) < version_number(newer_have())) {   /* the wrong file, most likely */
                char why[180];
                snprintf(why, sizeof why, W_WIFI_FILE_VERSION_OLDER_THAN, st.new_version, newer_have());
                return fail(r, 0, why);
            }
#if UPDATER
            newer_dirt(true);
#endif
            if (esp_ota_begin(slot, OTA_WITH_SEQUENTIAL_WRITES, &h) != ESP_OK) return fail(r, 0, W_WIFI_COULD_NOT_START_WRITING);
            first = false;
        }
        if (esp_ota_write(h, buf, n) != ESP_OK) return fail(r, h, W_WIFI_COULD_NOT_WRITE_NEW_VERSION);
        left -= n; st.got += n;
    }
    if (cancelling) return fail(r, h, kept(W_WIFI_CANCELLED_ON_PUCK));
    if (esp_ota_end(h) != ESP_OK) return fail(r, 0, kept(W_WIFI_FILE_FAILED_CHECK));
#if UPDATER
    newer_dirt(false);
#endif
    if (cancelling) return fail(r, 0, kept(W_WIFI_CANCELLED_ON_PUCK));
    if (esp_ota_set_boot_partition(slot) != ESP_OK) return fail(r, 0, W_WIFI_COULD_NOT_SWITCH_NEW_VERSION);
    httpd_resp_sendstr(r, "ok");
    st.state = UPD_DONE;                                  /* the screen shows it and restarts the puck */
    ESP_LOGI(TAG, "new version %s written to %s", st.new_version, slot->label);
    return ESP_OK;
}

/* ---------------- which Wi-Fi to join ---------------- */
static const char NET_PAGE[] =
"<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
"<title>Jonemo: Wi-Fi</title><style>"
"*{box-sizing:border-box}body{margin:0;background:#C8D3EA;font:17px/1.4 system-ui,sans-serif;color:#1C2840}"
"main{max-width:420px;margin:0 auto;padding:22px}h1{font-size:24px;margin:0 0 4px}p{margin:6px 0 14px}"
"button{display:block;width:100%;border:0;border-radius:26px;padding:15px 20px;margin-top:10px;font:inherit;font-weight:600;text-align:left;background:#1C2840;color:#C8D3EA;overflow-wrap:anywhere}"
"button.go{text-align:center}button.q{background:none;color:#1C2840;text-align:center;font-weight:400}button:disabled{opacity:.5}"
"input{display:block;width:100%;border:2px solid #1C2840;border-radius:26px;padding:13px 20px;margin-top:10px;font:inherit;background:#C8D3EA;color:#1C2840}[hidden]{display:none}"
"</style></head><body><main><div id=a><h1>Your Wi-Fi</h1><p id=t>Looking round&hellip;</p><div id=l></div><button class=q id=o>Another network</button><button class=q id=n>Look again</button></div>"
"<form id=b hidden><h1 id=h></h1><p id=w>Its password, once. It stays on the puck.</p><input id=m placeholder='Name of the network' autocapitalize=off autocorrect=off maxlength=32 hidden>"
"<input id=p type=password placeholder=Password autocapitalize=off autocorrect=off autocomplete=off maxlength=63><button class=go id=g>Join</button><button class=q type=button id=s>Show the password</button><button class=q type=button id=k>Another network</button></form>"
"<div id=c hidden><h1>One moment</h1><p>The puck joins your Wi-Fi now, and shows when it's done. If something isn't right, you can type it again here.</p></div></main><script>"
"var hex=s=>Array.from(new TextEncoder().encode(s),x=>x.toString(16).padStart(2,'0')).join(''),un=h=>new TextDecoder().decode(new Uint8Array((h.match(/../g)||[]).map(x=>parseInt(x,16)))),name='',own=false;"
"function see(x){a.hidden=x!=a;b.hidden=x!=b;c.hidden=x!=c}"
"function pick(q,open){own=q==null;name=q||'';h.textContent=own?'Another network':q;m.hidden=!own;p.hidden=s.hidden=!!open;w.hidden=!!open;w.textContent='Its password, once. It stays on the puck.';see(b);(own?m:p).focus()}"
"function wait(){setTimeout(()=>fetch('/how').then(r=>r.text()).then(x=>{if(x=='...')return wait();if(x!='ok'){see(b);w.hidden=false;w.textContent=x+' Try again.';if(!p.hidden)p.focus()}else c.firstChild.textContent='Done'}).catch(wait),1000)}function look(again){t.textContent='Looking round\\u2026';l.textContent='';fetch('/nets'+(again?'?again':'')).then(r=>r.json()).then(j=>{t.textContent=j.length?'Which one should Jonemo join to look for new versions?':'No network found. Look again, or type its name.';"
"j.forEach(x=>{var e=document.createElement('button');e.textContent=un(x[0]);e.onclick=()=>pick(un(x[0]),x[1]);l.appendChild(e)})}).catch(()=>{t.textContent='The puck did not answer. Look again.'})}"
"o.onclick=()=>pick(null);n.onclick=()=>look(1);k.onclick=()=>see(a);s.onclick=()=>{p.type=p.type=='password'?'text':'password';s.textContent=p.type=='password'?'Show the password':'Hide the password'};"
"b.onsubmit=e=>{e.preventDefault();var q=own?m.value:name;if(!q)return;g.disabled=true;fetch('/net',{method:'POST',body:hex(q)+'\\n'+hex(p.hidden?'':p.value)}).then(r=>{if(!r.ok)throw 0;p.value='';see(c);wait()}).catch(()=>{w.hidden=false;w.textContent='The puck did not answer. Try again.'}).then(()=>{g.disabled=false})};"
"look()</script></body></html>";

static EXT_RAM_BSS_ATTR net_seen_t seen[20]; static volatile int seen_n = -1;   /* -1: not looked yet */
static volatile bool naming;                                /* this network is on for the Wi-Fi page */
static char try_name[33], try_pass[65];

static esp_err_t net_get(httpd_req_t *r) { httpd_resp_set_type(r, "text/html"); httpd_resp_set_hdr(r, "Cache-Control", "no-store"); return httpd_resp_send(r, NET_PAGE, sizeof NET_PAGE - 1); }
static esp_err_t nets_get(httpd_req_t *r) {                 /* [["name in hex", open], ...]: a name can hold anything, so it goes as hex */
    if (strstr(r->uri, "again")) seen_n = net_look(seen, 20); for (int i = 0; seen_n < 0 && i < 60; i++) vTaskDelay(pdMS_TO_TICKS(100));
    httpd_resp_set_type(r, "application/json"); httpd_resp_set_hdr(r, "Cache-Control", "no-store"); httpd_resp_send_chunk(r, "[", 1);
    for (int i = 0; i < seen_n; i++) { char b[96]; int n = snprintf(b, sizeof b, "%s[\"", i ? "," : ""); for (const char *p = seen[i].name; *p; p++) n += snprintf(b + n, sizeof b - n, "%02x", (uint8_t)*p); n += snprintf(b + n, sizeof b - n, "\",%d]", seen[i].open); httpd_resp_send_chunk(r, b, n); }
    httpd_resp_send_chunk(r, "]", 1); return httpd_resp_send_chunk(r, NULL, 0);
}
/* How the joining goes, for the page: "..." while it tries, "ok", or why not. The phone can fall off for a moment meanwhile, as Jonemo's own network moves to the channel of the other one; the page asks on */
static esp_err_t how_get(httpd_req_t *r) { httpd_resp_set_type(r, "text/plain"); httpd_resp_set_hdr(r, "Cache-Control", "no-store"); return httpd_resp_sendstr(r, st.state == UPD_TRYING ? "..." : st.state == UPD_NET_BAD ? st.msg : "ok"); }
static bool unhex(const char *h, size_t n, char *out, size_t cap) {
    if (n % 2 || n / 2 >= cap) return false;
    for (size_t i = 0; i < n; i++) { const char c = h[i]; const int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; if (v < 0) return false; if (i & 1) out[i / 2] |= (char)v; else out[i / 2] = (char)(v << 4); }
    out[n / 2] = 0; return strlen(out) == n / 2;
}
static void try_task(void *arg) {
    vTaskDelay(pdMS_TO_TICKS(600));                         /* the phone gets its answer first */
    const net_result j = net_join(try_name, try_pass, 25000); const bool ok = j == NET_JOINED && net_save(try_name, try_pass); memset(try_pass, 0, sizeof try_pass);
    if (!ok) snprintf(st.msg, sizeof st.msg, "%s", j == NET_WRONG_PASSWORD ? W_WIFI_PASSWORD_WAS_NOT_RIGHT : j == NET_NO_SUCH ? W_WIFI_NETWORK_NOT_REACH : W_WIFI_NETWORK_DID_NOT_ANSWER);
    if (st.state == UPD_TRYING) st.state = ok ? UPD_NET_OK : UPD_NET_BAD; vTaskDelete(NULL);
}
static esp_err_t net_post(httpd_req_t *r) {
    char b[200]; int n = 0, k; if (st.state == UPD_TRYING || r->content_len >= sizeof b) { httpd_resp_set_status(r, "409 Conflict"); return httpd_resp_sendstr(r, "busy"); }
    while (n < (int)r->content_len && (k = httpd_req_recv(r, b + n, r->content_len - n)) > 0) n += k; b[n] = 0; const char *mid = strchr(b, '\n');
    const bool good = mid && unhex(b, mid - b, try_name, sizeof try_name) && try_name[0] && unhex(mid + 1, b + n - mid - 1, try_pass, sizeof try_pass); memset(b, 0, sizeof b);
    if (!good) { httpd_resp_set_status(r, "400 Bad Request"); return httpd_resp_sendstr(r, "no"); }
    strlcpy(st.net, try_name, sizeof st.net); st.state = UPD_TRYING; if (xTaskCreate(try_task, "net_try", 4096, NULL, 3, NULL) != pdPASS) { st.state = UPD_NET_BAD; strlcpy(st.msg, W_WIFI_JONEMO_BUSY_TRY_AGAIN, sizeof st.msg); }
    return httpd_resp_sendstr(r, "ok");
}
/* A phone that joins a network asks a page of its own whether there is internet. Every name leads here and every page to ours, so the phone opens it by itself */
static esp_err_t lead_here(httpd_req_t *r, httpd_err_code_t e) { httpd_resp_set_status(r, "302 Found"); httpd_resp_set_hdr(r, "Location", UPDATE_URL); return httpd_resp_send(r, NULL, 0); }
static void names_task(void *arg) {
    static EXT_RAM_BSS_ATTR uint8_t b[600]; const int s = socket(AF_INET, SOCK_DGRAM, 0); struct sockaddr_in at = { .sin_family = AF_INET, .sin_port = htons(53), .sin_addr.s_addr = htonl(INADDR_ANY) }; const struct timeval t = { .tv_usec = 400000 };
    if (s >= 0) { setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t); if (bind(s, (struct sockaddr *)&at, sizeof at) == 0) while (naming) {
        struct sockaddr_in who; socklen_t l = sizeof who; const int n = recvfrom(s, b, 512, 0, (struct sockaddr *)&who, &l); if (n < 17 || (b[2] & 0xF8) || b[4] || b[5] != 1) continue;   /* one plain question */
        int q = 12; while (q < n && b[q] && b[q] < 64) q += b[q] + 1; if (q + 5 > n || b[q]) continue; const bool v4 = !b[q + 1] && b[q + 2] == 1; q += 5; static const uint8_t here[16] = { 0xC0, 12, 0, 1, 0, 1, 0, 0, 0, 5, 0, 4, 192, 168, 4, 1 };
        b[2] = 0x84 | (b[2] & 1); b[3] = 0x80; memset(b + 6, 0, 6); if (v4) { b[7] = 1; memcpy(b + q, here, 16); q += 16; } sendto(s, b, q, 0, (struct sockaddr *)&who, l);
    } close(s); }
    vTaskDelete(NULL);
}
static void look_task(void *arg) { const int n = net_look(seen, 20); seen_n = n; vTaskDelete(NULL); }

/* A phone that comes or goes; asked by the screen, a few times a second */
static void joined_now(void) { if (net_phone_here && st.state == UPD_WAIT_JOIN) st.state = UPD_JOINED; else if (!net_phone_here && st.state == UPD_JOINED) st.state = UPD_WAIT_JOIN; }
const update_status_t *update_status(void) { joined_now(); return &st; }

bool update_start(bool wifi) {
    if (st.state != UPD_OFF) return true;
    memset(&st, 0, sizeof st); seen_n = -1;
    uint8_t mac[6]; esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
    snprintf(st.ssid, sizeof st.ssid, "Jonemo-%02X%02X", mac[4], mac[5]);
    for (int i = 0; i < 8; i++) st.pass[i] = (char)('0' + esp_random() % 10);   /* 8 digits, new each time: easy to type */
    if (!net_own(st.ssid, st.pass)) return false;
    httpd_config_t hc = HTTPD_DEFAULT_CONFIG();
    hc.recv_wait_timeout = 15; hc.stack_size = 8192; hc.lru_purge_enable = true;
    if (!net_step("Page", httpd_start(&server, &hc))) { net_off(); return false; }
    if (wifi) {
        const httpd_uri_t u[] = { { .uri = "/", .method = HTTP_GET, .handler = net_get }, { .uri = "/nets", .method = HTTP_GET, .handler = nets_get }, { .uri = "/net", .method = HTTP_POST, .handler = net_post }, { .uri = "/how", .method = HTTP_GET, .handler = how_get } };
        for (int i = 0; i < 4; i++) httpd_register_uri_handler(server, &u[i]); httpd_register_err_handler(server, HTTPD_404_NOT_FOUND, lead_here);
        naming = true; xTaskCreate(names_task, "names", 3072, NULL, 3, NULL); xTaskCreate(look_task, "net_look", 4096, NULL, 3, NULL);
    } else {
        const httpd_uri_t u[] = { { .uri = "/", .method = HTTP_GET, .handler = home_get }, { .uri = "/update", .method = HTTP_GET, .handler = page_get }, { .uri = "/info", .method = HTTP_GET, .handler = info_get }, { .uri = "/update", .method = HTTP_POST, .handler = update_post } };
        for (int i = 0; i < 4; i++) httpd_register_uri_handler(server, &u[i]);
    }
    st.state = UPD_WAIT_JOIN;
    return true;
}

/* Stopping the web server waits for an upload in progress to end, and turning Wi-Fi off for a network being joined, so it runs on its own little task: the screen goes on at once */
static void stop_task(void *arg) {
    httpd_stop((httpd_handle_t)arg); for (int i = 0; i < 300 && st.state == UPD_TRYING; i++) vTaskDelay(pdMS_TO_TICKS(100)); net_off(); st.state = UPD_OFF; vTaskDelete(NULL);
}
void update_stop(void) {                                    /* the network goes, and its memory comes back, a moment later: update_status() is UPD_OFF then */
    cancelling = true; naming = false; memset(st.pass, 0, sizeof st.pass); if (!server) { if (st.state != UPD_OFF) { net_off(); st.state = UPD_OFF; } return; }
    httpd_handle_t sv = server; server = NULL; if (xTaskCreate(stop_task, "upd_stop", 4096, sv, 4, NULL) != pdPASS) { httpd_stop(sv); net_off(); st.state = UPD_OFF; }
}
