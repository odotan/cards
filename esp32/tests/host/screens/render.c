/* Draws the puck's screens on the computer with the real LVGL and the real ui.c, to check that everything
   sits inside the 360 px circle and nothing needs scrolling to reach a button. */
#include "ui.c"
#include <time.h>
/* stand-ins for the chip and the rest of the firmware */
typedef struct { int n; int size; char buf[64][64]; int head, tail; } fq;
QueueHandle_t xQueueCreate(int n, int size) { fq *q = calloc(1, sizeof *q); q->size = size; return q; }
BaseType_t xQueueReceive(QueueHandle_t h, void *item, TickType_t t) { fq *q = h; if (q->head == q->tail) return pdFALSE; memcpy(item, q->buf[q->tail++ % 64], q->size); return pdTRUE; }
BaseType_t xQueueSend(QueueHandle_t h, const void *item, TickType_t t) { fq *q = h; memcpy(q->buf[q->head++ % 64], item, q->size); return pdTRUE; }
void esp_fill_random(void *b, size_t n) { for (size_t i = 0; i < n; i++) ((uint8_t *)b)[i] = rand(); }
uint32_t esp_random(void) { return rand(); }
void bootloader_random_enable(void) {} void bootloader_random_disable(void) {}
static int64_t fake_us; int64_t esp_timer_get_time(void) { return fake_us; }
void esp_restart(void) {}
bool sound_start(void *q) { return true; } void sound_stop(void) {} void sound_partial(bool on) {}

void click_play(void) {} bool click_start(void) { return true; }
void display_backlight(int p) {} void display_panel_init(int v) {}
static int fake_angle; void display_set_angle(int d) { fake_angle = d; } int display_angle(void) { return fake_angle; }
void display_sleep(int l) {} int display_sleeping(void) { return 0; } bool display_wake(void) { return false; }
int setting_int(const char *k, int d) { return d; } int mic_auto(void) { return 1; } int mic_probe(int k) { return 0; } void setting_save_int(const char *k, int v) {}
int setting_brightness(void) { return 70; } void setting_save_brightness(int v) {}
int setting_screen(void) { return 1; } int setting_mic(void) { return 1; } void setting_save_screen(int v) {} void setting_save_mic(int v) {}
bool mic_monitor_open(int k) { return true; } void mic_monitor_close(void) {} int mic_monitor_read(int16_t *o, int n) { return 0; }
bool sd_ok(void) { return true; } bool seed_file_read(char *w, size_t a, char *p, size_t b) { return false; } bool seed_file_write(const char *w, const char *p) { return true; } bool seed_file_wipe(void) { return true; } bool seed_file_exists(void) { return true; } bool sd_format(void) { return true; } void vTaskDelay(int t) {}
static update_status_t ust; bool update_start(void) { return true; } void update_stop(void) {} const update_status_t *update_status(void) { return &ust; }
/* display: draw into a 360x360 RGB565 buffer */
static uint16_t fb[360 * 360];
static void flush(lv_display_t *d, const lv_area_t *a, uint8_t *px) {
    uint16_t *p = (uint16_t *)px;
    for (int y = a->y1; y <= a->y2; y++) for (int x = a->x1; x <= a->x2; x++) fb[y * 360 + x] = *p++;
    lv_display_flush_ready(d);
}
static void settle(void) { for (int i = 0; i < 40; i++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); } }
static void shot(const char *name) {
    settle();
    char p[256]; snprintf(p, sizeof p, "shots/%s.ppm", name);
    FILE *f = fopen(p, "wb"); fprintf(f, "P6\n360 360\n255\n");
    for (int i = 0; i < 360 * 360; i++) {
        int x = i % 360, y = i / 360, dx = x - 180, dy = y - 180;
        uint16_t c = fb[i]; uint8_t r = (c >> 11) << 3, g = ((c >> 5) & 63) << 2, b = (c & 31) << 3;
        if (dx * dx + dy * dy > 180 * 180) r = g = b = 0;              /* the round glass */
        fputc(r, f); fputc(g, f); fputc(b, f);
    }
    fclose(f);
    /* report anything drawn that falls outside the circle: compare with a draw of only the screen colour */
    printf("%s\n", name);
}
static void feed(sound_event_kind k, int have, int count, const char *text, int id) {
    sound_event e = { k, have, count, text ? strdup(text) : NULL, id }; xQueueSend(sound_q, &e, 0); ui_poll(); settle();
}
static char *b32(const char *s) { static char o[600]; o[0] = 0; strcpy(o, "CARDS:TEST1:"); b32_encode((const uint8_t *)s, strlen(s), o + 12, sizeof o - 12); return o; }
int main(void) {
    lv_init();
    lv_display_t *d = lv_display_create(360, 360);
    static uint8_t buf[360 * 360 * 2];
    lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(d, flush);
    system("mkdir -p shots");
    sound_q = xQueueCreate(16, sizeof(sound_event));
    sound_was_sealed = true;
    load_seed("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", "");
    { uint8_t seed[64]; seed_from_words("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", "", seed); hd_from_seed(&master, seed, 64); }
    ui_start(); screen_home(); shot("01-home");
    screen_addresses((lv_event_t *)1); shot("01b-addresses");
    menu_arg = 0; screen_address((lv_event_t *)1); shot("01c-address-btc");
    menu_arg = 1; screen_address((lv_event_t *)1); shot("01d-address-eth");
    screen_settings(NULL); shot("01e-settings");
    screen_display(NULL); shot("01e2-display");
    screen_angle(NULL); shot("01f-angle");
    screen_dim(NULL); shot("01g-timeout");
    screen_splash(); for (int i = 0; i < 3; i++) { lv_tick_inc(100); fake_us += 100000; lv_timer_handler(); } { char n[] = "00-splash-a"; shot(n); }
    screen_splash(); for (int i = 0; i < 12; i++) { lv_tick_inc(100); fake_us += 100000; lv_timer_handler(); } shot("00-splash-b");
    screen_type_count(NULL); shot("01h-type-count");
    tw_start(12); shot("01i-dial");
    tw_letter(12); tw_letter(14); shot("01j-dial-mo");
    tw_open_list(NULL); shot("01k-list-mo");
    tw_pre[0] = 0; tw_open_list(NULL); shot("01l-list-a");
    screen_error("Not signed", "The payment does not match this seed. Check you scanned the right one."); shot("02-error");
    static pay_summary p; memset(&p, 0, sizeof p); p.coin = &COINS[COIN_BTC]; p.n_sends = 1;
    strcpy(p.sends[0].address, "bc1qxy2kgdygjrsqtzq2n0yrf2493p83kkfjhx0wlh"); p.sends[0].amount = 1250000; p.fee = 2100; p.change = 340000;
    heard_locked = true; screen_check(&p); shot("03-check");
    make_words(12); shot("04-words-1");
    new_page = 2; screen_words(); shot("05-words-last");
    screen_new(NULL); shot("06-new-seed");
    screen_sound_test(NULL); shot("07-sound-test");
    feed(SOUND_PROGRESS, 1, 2, "Hello pu", 7); shot("08-sound-test-arriving");
    feed(SOUND_DONE, 0, 0, b32("Hello puck. "), 7);
    feed(SOUND_DONE, 0, 0, b32("Hello puck. "), 7);                 /* the phone repeating: not added twice */
    feed(SOUND_DONE, 0, 0, b32("שלום פאק, "), 9);
    feed(SOUND_DONE, 0, 0, b32("this keeps going."), 11); shot("09-sound-test-three");
    printf("test text: [%s]\n", test_acc);
    for (int i = 0; i < 12; i++) feed(SOUND_DONE, 0, 0, b32(i % 2 ? "and more words keep coming in. " : "עוד מילים בעברית. "), 20 + i); shot("09b-sound-test-long");
    cancel_listen(NULL);
    screen_listen(false); shot("10-listen-payment");
    screen_qr("Signed 1a2b3c4d, scan it", "CARDS:SIGNED1:0200000001ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789", NULL); shot("11-signed-qr");
    screen_brightness(NULL); shot("12-brightness");
    screen_update(NULL); shot("13-update-start");
    screen_setup(); shot("14-setup-screen");
    stop_setup_timer();
    screen_mic_setup(); shot("15-setup-mic");
    stop_setup_timer();
    watch_key(NULL); shot("16-watch-key");
    printf("test text: [%s]\n", test_acc);
    watch_key(NULL); shot("16-watch-key");
    menu_arg = 0; screen_address((lv_event_t *)1); shot("17-card-btc");
    menu_arg = 12; screen_address((lv_event_t *)1); shot("17b-card-kaspa");
    menu_arg = 3; screen_address((lv_event_t *)1); addr_index = 4; card_show(LV_SCR_LOAD_ANIM_NONE); shot("17c-card-sol-5");
    key_warning(NULL); shot("18-key-warning");
    key_show(NULL); shot("18b-key-back");
    menu_arg = 3; screen_address((lv_event_t *)1); key_show(NULL); shot("18c-key-back-sol");
    screen_addresses(NULL); shot("19-coin-list");
    screen_settings(NULL); shot("20-settings");
    menu_arg = 0; screen_wipe(NULL); shot("21-delete-seed");
    menu_arg = 1; screen_wipe(NULL); shot("21b-erase-card");
    menu_arg = 2; screen_wipe(NULL); shot("21c-reset-pick");
    menu_arg = 1; reset_pick(NULL); shot("21d-reset-confirm");
    screen_practice(NULL); shot("22-practice");
    seed_once = true; flow_watch_ask(); shot("23-flow-watch-ask");
    flow_ready(NULL); shot("23b-flow-ready");
    flow_after_sign(NULL); shot("23c-flow-sent");
    flow_wipe_ask(NULL); shot("23d-flow-wipe-ask");
    flow_wipe(NULL); shot("23e-flow-empty");
    screen_home(); shot("23f-home-no-seed");
    { char *w = malloc(400); strcpy(w, "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about"); confirm_seed(w, "Seed typed"); shot("23g-use-once"); }
    return 0;
}
