#include "src/misc/lv_event_private.h"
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
bool sound_start(void *q) { return true; } void sound_stop(void) {} void sound_partial(bool on) {} int sound_wave(int16_t *o, int n) { static int ph; ph++; for (int i = 0; i < n; i++) o[i] = (int16_t)(70 * sinf(i * 0.9f + ph) * sinf(i * 0.2f)); return n; }

void click_play(void) {} bool click_start(void) { return true; } void sleep_sound(bool on) {} void sleep_sound_kind(int k) {} void sleep_sound_preview(int k) {}
#include "dome.c"
static uint8_t dome_px[360*360]; static int dome_k; static bool no_dome; static uint16_t dome_tones[131072]; static int8_t dome_bends[2 * DOME_BEND * DOME_BEND]; void display_dome(int k) { dome_k = k; if (!tones) dome_room(dome_tones, dome_bends); dome_make(dome_px, k); if (lv_display_get_default()) lv_obj_invalidate(lv_screen_active()); }
void display_backlight(int p) {} void display_panel_init(int v) {}
static int fake_angle; void display_set_angle(int d) { fake_angle = d; } int display_angle(void) { return fake_angle; } uint32_t display_frames(void) { return 0; }
int touch_bus_scan(uint8_t *f, int cap) { f[0] = 0x15; return 1; }
static int fake_level; void display_sleep(int l) { fake_level = l; } int display_sleeping(void) { return fake_level; } bool display_wake(void) { if (!fake_level) return false; fake_level = 0; lv_display_trigger_activity(NULL); return true; }
#include <stdlib.h>
static struct { char k[16]; int v; } kv[200]; static int kv_n;
static int kv_find(const char *k) { for (int i = 0; i < kv_n; i++) if (!strcmp(kv[i].k, k)) return i; return -1; }
int sound_start_fail(void) { return 0; }
int setting_int(const char *k, int d) { int i = kv_find(k); return i < 0 ? d : kv[i].v; }
void setting_erase(const char *k) { int i = kv_find(k); if (i >= 0) kv[i] = kv[--kv_n]; }
static void kv_set(const char *k, int v) { int i = kv_find(k); if (i < 0) { i = kv_n++; snprintf(kv[i].k, 16, "%s", k); } kv[i].v = v; }
static void nvs_like_12(void) {      /* what a puck shows after 1.1 with a palette picked, then 1.2 with Pastels picked */
    static const unsigned p12[8][2] = { {0xC8D3EA,0x1C2840},{0xC8DDEA,0x1C3340},{0xEAC8CF,0x411A23},{0xD7C8EA,0x2C1C40},{0xDBEAC8,0x31401C},{0xF0EDC2,0x494612},{0xC8CCEA,0x1C2040},{0xE3E4E5,0x2E2C2E} };
    char k[8]; kv_set("paln", 9);
    for (int i = 0; i < 18; i++) { snprintf(k, 8, "pl%d", i); kv_set(k, (i & 1) ? 0x1C2840 : 0xC8D3EA); }   /* 1.1's own save */
    kv_set("pal_n", 8); for (int i = 0; i < 8; i++) { snprintf(k, 8, "pl%d", i); kv_set(k, p12[i][0]); snprintf(k, 8, "pd%d", i); kv_set(k, p12[i][1]); }
}

 int mic_auto(void) { return 1; } int mic_probe(int k) { return 0; } void setting_save_int(const char *k, int v) { kv_set(k, v); }
int setting_brightness(void) { return 70; } void setting_save_brightness(int v) {}
int setting_screen(void) { return 1; } int setting_mic(void) { return 1; } void setting_save_screen(int v) {} void setting_save_mic(int v) {}
bool mic_monitor_open(int k) { return true; } void mic_monitor_close(void) {} int mic_monitor_read(int16_t *o, int n) { return 0; }
static int fake_quiet; int mic_pitch(int *hz) { if (fake_quiet) { *hz = 0; return 1; } static int ph; ph++; float t = ph * 0.033f; *hz = (t > 9 && t < 10.5f) ? 0 : (int)(200 * powf(2, 0.42f * sinf(t * 1.1f) + 0.2f * sinf(t * 2.9f))); return 20 + (int)(30 * (0.5f + 0.5f * sinf(t * 0.7f))); }
void mic_pitch_start(int m) {} void mic_pitch_stop(void) {} int mic_pitch_now(int *hz) { static int n, h, l; if (n++ % 2 == 0) l = mic_pitch(&h); *hz = h; return l; }
void display_motion(int k) {} bool display_motion_times(int k, frame_times *t) { *t = (frame_times){ 17000 + k * 400, 24000, 11000 }; return true; } uint32_t display_busy_us(void) { return 0; }
bool sd_ok(void) { return true; } bool seed_file_read(char *w, size_t a, char *p, size_t b) { return false; } bool seed_file_write(const char *w, const char *p) { return true; } bool seed_file_wipe(void) { return true; } bool seed_file_exists(void) { return true; } bool sd_format(void) { return true; } void vTaskDelay(int t) {}
bool puck_seed_save(const char *w, const char *p) { return true; } bool puck_seed_read(char *w, size_t a, char *p, size_t b) { w[0] = p[0] = 0; return false; } bool puck_seed_exists(void) { return false; } bool puck_seed_wipe(void) { return true; } bool puck_settings_reset(bool k) { return true; }
static update_status_t ust; bool update_start(void) { return true; } void update_stop(void) {} const update_status_t *update_status(void) { return &ust; }
/* display: draw into a 360x360 RGB565 buffer */
static uint16_t fb[360 * 360];
static void flush(lv_display_t *d, const lv_area_t *a, uint8_t *px) {
    uint16_t *p = (uint16_t *)px; if (dome_k && !no_dome) dome_lay(p, a->x1, a->y1, a->x2, a->y2);
    for (int y = a->y1; y <= a->y2; y++) for (int x = a->x1; x <= a->x2; x++) fb[y * 360 + x] = *p++;
    lv_display_flush_ready(d);
}
static void settle(void) { for (int i = 0; i < 40; i++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); } }
static void shot(const char *name) {
    if (strncmp(name, "anim", 4)) settle();          /* animation frames: no extra time between them */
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

/* rim-button previews: circles of radius r biting into the screen's edge along the bottom */
static void rim_demo(int r, int n, const char **labels, const char *name) {
    lv_obj_t *s = lv_screen_active();
    lv_obj_t *last = lv_obj_get_child(s, -1);             /* the two halves of the bottom dome */
    if (last) lv_obj_delete(last);
    float D = 180 - r * 0.5f;                            /* the circle's middle, a little inside the rim */
    float need = 2 * asinf((r + 6) / D) * 57.29578f;      /* degrees between neighbours so they don't touch */
    float sp = n == 2 ? fmaxf(need, 76) : fmaxf(need, 44);
    const lv_font_t *f = r >= 60 ? &lv_font_montserrat_16 : r >= 45 ? &lv_font_montserrat_14 : &lv_font_montserrat_12;
    for (int i = 0; i < n; i++) {
        float a = (90 + (i - (n - 1) / 2.0f) * sp) * 0.0174533f;   /* 90 = straight down; left to right */
        a = (float)M_PI - a;                              /* first label on the left */
        float cx = 180 + cosf(a) * D, cy = 180 + sinf(a) * D;
        bool main = i == n - 1;
        lv_obj_t *c = lv_obj_create(s);
        lv_obj_set_size(c, 2 * r, 2 * r); lv_obj_set_pos(c, (int)lrintf(cx - r), (int)lrintf(cy - r));
        lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_border_width(c, 0, 0);
        lv_obj_set_style_bg_color(c, main ? LIGHT : QUIET, 0);
        lv_obj_add_flag(c, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING);
        lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_t *l = lv_label_create(s);
        lv_label_set_text(l, labels[i]); lv_obj_set_style_text_font(l, f, 0);
        lv_obj_set_style_text_color(l, main ? NAVY : LIGHT, 0);
        lv_obj_set_width(l, (int)(r * 1.25f)); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_add_flag(l, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING);
        lv_obj_update_layout(l);
        float lx = 180 + cosf(a) * (D - r * 0.3f), ly = 180 + sinf(a) * (D - r * 0.3f);   /* in the part on the screen */
        lv_obj_set_pos(l, (int)lrintf(lx - lv_obj_get_width(l) / 2.0f), (int)lrintf(ly - lv_obj_get_height(l) / 2.0f));
    }
    shot(name);
}

/* two round buttons side by side at the bottom: mode 0 touching each other and the rim, 1 spilling a little
   off the edge, 2 wholly inside with a small gap */
static void rim_pair(int r, int mode, const char *name) {
    lv_obj_t *s = lv_screen_active();
    lv_obj_t *last = lv_obj_get_child(s, -1);
    if (last) lv_obj_delete(last);
    static const char *lab[2] = { "Not yet", "Wipe the puck" };
    float half = mode == 2 ? r + 4 : mode == 4 ? r + 5 : mode == 5 ? r + 10 : r;   /* 4, 5: touching the edge, a 10 or 20 pixel gap between */   /* mode 3: touching each other, a small gap from the edge */                   /* the middles' distance from the centre line */
    float D = mode == 0 || mode >= 4 ? 180 - r : mode == 1 ? 180 - r * 0.7f : 180 - r - 8;
    float cy = 180 + sqrtf(D * D - half * half);
    for (int i = 0; i < 2; i++) {
        float cx = 180 + (i ? half : -half);
        lv_obj_t *c = lv_obj_create(s);
        lv_obj_set_size(c, 2 * r, 2 * r); lv_obj_set_pos(c, (int)lrintf(cx - r), (int)lrintf(cy - r));
        lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_border_width(c, 0, 0);
        lv_obj_set_style_bg_color(c, i ? LIGHT : QUIET, 0);
        lv_obj_add_flag(c, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_t *l = lv_label_create(c);
        lv_label_set_text(l, lab[i]); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(l, i ? NAVY : LIGHT, 0);
        lv_obj_set_width(l, (int)(r * 1.5f)); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_align(l, LV_ALIGN_CENTER, 0, mode == 1 ? -(int)(r * 0.2f) : 0);
    }
    shot(name);
}

/* the chosen pair (on the edge, apart), each drawn at its own scale for the pop-in previews */
static lv_obj_t *pop_c[2], *pop_l[2];
static void pop_make(int r, int gap) {
    static const char *lab[2] = { "Not yet", "Wipe the puck" };
    lv_obj_t *s = lv_screen_active();
    for (int k = 0; k < 2; k++) { lv_obj_t *last = lv_obj_get_child(s, -1); if (last) lv_obj_delete(last); }   /* the two round buttons */
    for (int i = 0; i < 2; i++) {
        pop_c[i] = lv_obj_create(s);
        lv_obj_set_style_radius(pop_c[i], LV_RADIUS_CIRCLE, 0); lv_obj_set_style_border_width(pop_c[i], 0, 0);
        lv_obj_set_style_bg_color(pop_c[i], i ? LIGHT : QUIET, 0);
        lv_obj_add_flag(pop_c[i], LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); lv_obj_remove_flag(pop_c[i], LV_OBJ_FLAG_SCROLLABLE);
        pop_l[i] = lv_label_create(pop_c[i]);
        lv_label_set_text(pop_l[i], lab[i]); lv_obj_set_style_text_color(pop_l[i], i ? NAVY : LIGHT, 0);
        lv_obj_set_style_text_align(pop_l[i], LV_TEXT_ALIGN_CENTER, 0); lv_label_set_long_mode(pop_l[i], LV_LABEL_LONG_WRAP);
        lv_obj_set_user_data(pop_c[i], (void *)(intptr_t)(i ? (r + gap / 2) : -(r + gap / 2)));
    }
    (void)r;
}
static void pop_set2(int r, float sc0, float sc1, float D, float half) {
    for (int i = 0; i < 2; i++) {
        float sc = i ? sc1 : sc0;
        float h = i ? half : -half;
        float cx = 180 + h, cy = 180 + sqrtf(fmaxf(D * D - h * h, 0));
        int rr = (int)lrintf(r * sc); if (rr < 1) rr = 1;
        lv_obj_set_size(pop_c[i], 2 * rr, 2 * rr); lv_obj_set_pos(pop_c[i], (int)lrintf(cx - rr), (int)lrintf(cy - rr));
        lv_obj_set_style_opa(pop_l[i], sc > 0.7f ? LV_OPA_COVER : (lv_opa_t)(sc / 0.7f * 255), 0);
        lv_obj_set_style_text_font(pop_l[i], sc > 0.9f ? &lv_font_montserrat_14 : &lv_font_montserrat_12, 0);
        lv_obj_set_width(pop_l[i], (int)((2 * r - 18) * sc)); lv_obj_center(pop_l[i]);
    }
}
static void pop_set(int r, float sc0, float sc1) { pop_set2(r, sc0, sc1, 180 - r, r + 10); }
static float pop_ease(float t) {                       /* 0 to 1 with a little overshoot, like a spring */
    if (t <= 0) return 0; if (t >= 1) return 1;
    return 1 + 2.12f * powf(t - 1, 3) + 1.12f * powf(t - 1, 2);   /* peaks about 6% over */
}

/* two round buttons of different sizes that roll down the inside of the rim and come to rest touching */
static void roll_demo(void) {
    char nm[40]; int f = 0;
    tw_pre[0] = 0; tw_lpre[0] = 'm'; tw_lpre[1] = 0; tw_build_list(); lv_timer_handler();
    lv_obj_t *s = lv_screen_active();
    for (int k = 0; k < 2; k++) { lv_obj_t *last = lv_obj_get_child(s, -1); if (last) lv_obj_delete(last); }
    float rr[2] = { 36, 56 }, th[2] = { -2.0f, 2.1f }, w[2] = { 0, 0 };   /* angle from straight down, radians */
    static const char *lab[2] = { LV_SYMBOL_LEFT " Letters", "Use word" };
    lv_obj_t *c[2], *l[2];
    for (int i = 0; i < 2; i++) {
        c[i] = lv_obj_create(s); lv_obj_set_size(c[i], 2 * rr[i], 2 * rr[i]);
        lv_obj_set_style_radius(c[i], LV_RADIUS_CIRCLE, 0); lv_obj_set_style_border_width(c[i], 0, 0);
        lv_obj_set_style_bg_color(c[i], i ? LIGHT : QUIET, 0);
        lv_obj_set_style_bg_grad_color(c[i], lv_color_darken(i ? LIGHT : QUIET, 40), 0); lv_obj_set_style_bg_grad_dir(c[i], LV_GRAD_DIR_VER, 0);
        lv_obj_add_flag(c[i], LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); lv_obj_remove_flag(c[i], LV_OBJ_FLAG_SCROLLABLE);
        l[i] = lv_label_create(c[i]); lv_label_set_text(l[i], lab[i]);
        lv_obj_set_style_text_font(l[i], i ? &lv_font_montserrat_16 : &lv_font_montserrat_12, 0);
        lv_obj_set_style_text_color(l[i], i ? NAVY : LIGHT, 0); lv_obj_set_width(l[i], (int)(rr[i] * 1.6f));
        lv_label_set_long_mode(l[i], LV_LABEL_LONG_WRAP); lv_obj_set_style_text_align(l[i], LV_TEXT_ALIGN_CENTER, 0); lv_obj_center(l[i]);
    }
    for (int k = 0; k < 90; k++) {
        for (int sub = 0; sub < 40; sub++) {                /* 1 ms steps: a ball rolling inside a bowl */
            float dt = 0.001f;
            for (int i = 0; i < 2; i++) { float D = 180 - rr[i]; w[i] += -(2200 / D) * sinf(th[i]) * dt; w[i] *= 0.9985f; th[i] += w[i] * dt; }
            float D0 = 180 - rr[0], D1 = 180 - rr[1];
            float x0 = 180 + D0 * sinf(th[0]), y0 = 180 + D0 * cosf(th[0]), x1 = 180 + D1 * sinf(th[1]), y1 = 180 + D1 * cosf(th[1]);
            float dx = x1 - x0, dy = y1 - y0, d = sqrtf(dx * dx + dy * dy), need = rr[0] + rr[1];
            if (d < need) {                                 /* touching: push apart along the rim, a soft bounce */
                float over = (need - d) / 2;
                th[0] -= over / D0; th[1] += over / D1;
                float v0 = w[0] * D0, v1 = w[1] * D1, m0 = rr[0] * rr[0], m1 = rr[1] * rr[1];
                if (v0 > v1) { float vc = (m0 * v0 + m1 * v1) / (m0 + m1); v0 = vc - 0.3f * (v0 - vc); v1 = vc - 0.3f * (v1 - vc); w[0] = v0 / D0; w[1] = v1 / D1; }
            }
        }
        for (int i = 0; i < 2; i++) { float D = 180 - rr[i]; lv_obj_set_pos(c[i], (int)lrintf(180 + D * sinf(th[i]) - rr[i]), (int)lrintf(180 + D * cosf(th[i]) - rr[i])); }
        lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-roll-%03d", f++); shot(nm);
    }
}
static int ft_x = 180, ft_y = 180; static bool ft_down;
static void fake_read(lv_indev_t *i, lv_indev_data_t *d) { static bool swallow; d->point.x = ft_x; d->point.y = ft_y; d->state = LV_INDEV_STATE_RELEASED; if (!ft_down) { swallow = false; return; } if (display_wake()) swallow = true; if (!swallow) d->state = LV_INDEV_STATE_PRESSED; }   /* as touch.c */
int main(void) {
    if (getenv("NVS12")) nvs_like_12();
    if (getenv("EYE")) {                                   /* Create a wallet slid up under the eyes (Ofir 07:16) */
        lv_init(); lv_display_t *d = lv_display_create(360, 360); static uint8_t buf[360 * 360 * 2];
        lv_display_set_buffers(d, buf, NULL, sizeof buf, LV_DISPLAY_RENDER_MODE_FULL); lv_display_set_flush_cb(d, flush);
        system("mkdir -p shots"); sound_q = xQueueCreate(16, sizeof(sound_event));
        ui_start(); have_seed = false; screen_home(); for (int i = 0; i < 150; i++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); }
        shot("eye-plain");
        int k = 0; for (int i = 0; i < mm_n; i++) if (mm[i].r > mm[k].r && !mm[i].home) k = i;
        for (int f = 0; f < 40; f++) { mm[k].held = true; mm[k].x = 180; mm[k].y = 40 + mm[k].r - 26; mm[k].vx = mm[k].vy = 0; lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); }
        lv_obj_set_pos(mm[k].b, (int32_t)(180 - mm[k].r), (int32_t)(14 - 20)); lv_obj_move_background(mm[k].b); lv_refr_now(NULL);
        shot("eye-under");
        screen_set_saver(NULL); for (int i = 0; i < 20; i++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); } shot("saver");
        screen_settings(NULL); for (int f = 0; f < 45; f++) { for (int q = 0; q < 2; q++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); } char nm[24]; snprintf(nm, sizeof nm, "rise-%02d", f); shot(nm); }
        screen_set_sound(NULL); for (int i = 0; i < 150; i++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); } shot("sound");
         return 0;
    }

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
    display_set_angle(90); screen_angle(NULL); shot("01f-angle");
    screen_set_saver(NULL); { char nm[40]; int f = 0; for (int rep = 0; rep < 3; rep++) for (int o = 0; o > -50; o -= 4) { drum_off[0] = o; drum_paint(0); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-odo-%03d", f++); shot(nm); } drum_off[0] = 0; drum_paint(0); } shot("01g-timeout"); { char nm[32]; int f = 0; for (int step = 0; step < 40; step++) { int dx = step < 26 ? -6 : 0; drum_off[0] += dx; while (drum_off[0] <= -DR_GAP / 2) { set_dim_s = secs_step(set_dim_s, 1); drum_off[0] += DR_GAP; } if (step >= 26 && drum_off[0] != 0) drum_off[0] = drum_off[0] * 6 / 10; drum_paint(0); lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "animdrum%02d", f++); shot(nm); } set_dim_s = 30; drum_off[0] = 0; screen_set_saver(NULL); } set_dim_on = 0; screen_set_saver(NULL); shot("01h-timeout-off-only"); set_dim_on = 1; set_dim_s = 30; screen_set_saver(NULL); screen_poem(NULL); shot("01p-poem-count"); poem_start(12); shot("01q-poem-12"); { lv_obj_t *s2 = lv_screen_active(); lv_obj_t *lb = lv_arc_create(s2); lv_obj_set_size(lb, 348, 348); lv_obj_center(lb); lv_obj_remove_style(lb, NULL, LV_PART_KNOB); lv_obj_remove_flag(lb, LV_OBJ_FLAG_CLICKABLE); lv_arc_set_bg_angles(lb, 135, 225); lv_obj_set_style_arc_color(lb, lv_color_hex(0x33405C), LV_PART_MAIN); lv_obj_set_style_arc_width(lb, 5, LV_PART_MAIN); lv_obj_set_style_arc_color(lb, LIGHT, LV_PART_INDICATOR); lv_obj_set_style_arc_width(lb, 5, LV_PART_INDICATOR);
      for (int k = 0; k < 2; k++) { int32_t top = lv_obj_get_scroll_top(poem_box), bot = lv_obj_get_scroll_bottom(poem_box), all = top + bot; int span = 60, pos = all > 0 ? (int)(top * (90 - span) / all) : 0; lv_arc_set_angles(lb, (uint16_t)(225 - pos - span), (uint16_t)(225 - pos)); lv_timer_handler(); shot(k ? "poem-two-bars-b" : "poem-two-bars-a"); lv_obj_scroll_by(poem_box, 0, -120, LV_ANIM_OFF); lv_obj_send_event(poem_box, LV_EVENT_SCROLL, NULL); } lv_obj_delete(lb); } poem_start(24); shot("01r-poem-24"); poem_written(NULL); shot("01s-poem-stretch"); while (poem_timer) { lv_tick_inc(20); lv_timer_handler(); } shot("01t-poem-seed"); screen_spin(NULL); shot("01m-spin-count"); spin_start(12); shot("01n-spin"); sp_ang = -37; sp_stopped(); sp_ang = -200; sp_stopped(); sp_ang = -95; sp_stopped(); sp_ang = -10; sp_paint(); shot("01o-spin-3"); { char nm[32]; int f = 0; lv_obj_t *fing = lv_obj_create(lv_layer_top()); lv_obj_set_size(fing, 34, 34); lv_obj_set_style_radius(fing, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(fing, lv_color_white(), 0); lv_obj_set_style_bg_opa(fing, LV_OPA_40, 0); lv_obj_set_style_border_width(fing, 0, 0); lv_obj_add_flag(fing, LV_OBJ_FLAG_HIDDEN);
    sp_vel = 0; sp_spinning = false;
    for (int k = 0; k < 7; k++) {                      /* seven swipes down the right side, each adding to the spin */
        float vf = 520;
        for (int i = 0; i < 5; i++) {                  /* the finger goes down the right side */
            lv_obj_remove_flag(fing, LV_OBJ_FLAG_HIDDEN); lv_obj_set_pos(fing, 262, 110 + i * 32);
            if (vf > fabsf(sp_vel)) sp_vel = vf; sp_spinning = true; sp_ang += sp_vel * 0.04f; sp_paint();
            lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "animspin%03d", f++); shot(nm);
        }
        { float a2 = fabsf(sp_vel); sp_vel = fmaxf(a2, vf) + 0.4f * fminf(a2, vf); if (sp_vel > SP_MAX_V) sp_vel = SP_MAX_V; }
        lv_obj_add_flag(fing, LV_OBJ_FLAG_HIDDEN);
        for (int i = 0; i < 4; i++) { sp_ang += sp_vel * 0.04f; sp_vel -= (sp_vel * 0.35f + 60) * 0.04f; sp_paint(); lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "animspin%03d", f++); shot(nm); }
    }
    for (int i = 0; i < 400 && sp_spinning; i++) { sp_ang += sp_vel * 0.04f; sp_vel -= (sp_vel * 0.35f + 60) * 0.04f; if (sp_vel <= 8) { sp_spinning = false; sp_stopped(); } else sp_paint(); lv_tick_inc(40); lv_timer_handler(); if (i % 2 == 0 || !sp_spinning) { snprintf(nm, sizeof nm, "animspin%03d", f++); shot(nm); } }
    for (int i = 0; i < 20; i++) { lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "animspin%03d", f++); shot(nm); }
    lv_obj_delete(fing); } screen_home();
    screen_splash(); for (int i = 0; i < 3; i++) { lv_tick_inc(100); fake_us += 100000; lv_timer_handler(); } { char n[] = "00-splash-a"; shot(n); }
    screen_splash(); for (int i = 0; i < 12; i++) { lv_tick_inc(100); fake_us += 100000; lv_timer_handler(); } shot("00-splash-b");
    screen_type_count(NULL); shot("01h-type-count");
    tw_start(12); shot("01i-dial"); tw_hover = 4; tw_paint(); shot("01i2-dial-hover"); { char nm[40]; int f = 0, seq[] = { 9, 10, 11, 12, 12, 12, 13, 14, 14, 14, -1 }; lv_obj_t *fing = lv_obj_create(lv_layer_top()); lv_obj_set_size(fing, 40, 40); lv_obj_set_style_radius(fing, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(fing, lv_color_white(), 0); lv_obj_set_style_bg_opa(fing, LV_OPA_50, 0); lv_obj_set_style_border_width(fing, 0, 0);
      for (int k = 0; k < 11; k++) { tw_hover = seq[k]; tw_paint(); if (seq[k] >= 0) { float a = tw_base(seq[k]) * (float)M_PI / 180.0f; lv_obj_remove_flag(fing, LV_OBJ_FLAG_HIDDEN); lv_obj_set_pos(fing, (int)lrintf(LCD_R + sinf(a) * (TW_R - 4)) - 20, (int)lrintf(LCD_R - cosf(a) * (TW_R - 4)) - 20); } else { lv_obj_add_flag(fing, LV_OBJ_FLAG_HIDDEN); tw_letter(14); }
          for (int r = 0; r < 4; r++) { lv_tick_inc(60); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-big-%03d", f++); shot(nm); } }
      lv_obj_delete(fing); tw_back(NULL); tw_hover = -1; tw_paint(); } tw_hover = -1; tw_letter(0); tw_letter(1); shot("01i3-dial-ab"); tw_back(NULL); tw_back(NULL);
    tw_letter(12); tw_letter(14); shot("01j-dial-mo");
    tw_open_list(NULL); shot("01k-list-mo");
    { static const char *pw[] = { "abandon", "ability", "able", "about", "above", "absent", "absorb", "abstract", "absurd", "abuse" };
      tw_start(12); tw_words[0] = 0; for (int k = 0; k < 10; k++) { strcat(tw_words, k ? " " : ""); strcat(tw_words, pw[k]); } tw_n = 10; tw_refresh(); lv_timer_handler(); shot("ef-0");
      tw_letter(4); lv_timer_handler(); shot("ef-1"); tw_letter(5); lv_timer_handler(); shot("ef-2");
      /* proposal A: the words so far on a line at the top */
      lv_obj_t *A = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(A); lv_obj_set_size(A, 360, 360);
      lv_obj_t *ta = lv_label_create(A); lv_label_set_text(ta, "9 absurd   10 abuse"); lv_obj_set_style_text_font(ta, &lv_font_montserrat_12, 0); lv_obj_set_style_text_color(ta, lv_color_hex(0xA3B0CC), 0); lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 8);
      lv_timer_handler(); shot("ef-propA"); lv_obj_delete(A);
      /* proposal B: a list of the words so far slides in from the left */
      for (int f = 0; f <= 12; f++) {
        lv_obj_t *B = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(B); lv_obj_set_size(B, 140, 360);
        lv_obj_set_style_bg_color(B, lv_color_hex(0x0E1526), 0); lv_obj_set_style_bg_opa(B, 235, 0);
        float t = f / 12.0f; t = 1 - (1 - t) * (1 - t); lv_obj_set_pos(B, (int)(-140 + 140 * t), 0);
        lv_obj_t *tb = lv_label_create(B); lv_label_set_text(tb, "1  abandon\n2  ability\n3  able\n4  about\n5  above\n6  absent\n7  absorb\n8  abstract\n9  absurd\n10  abuse\n11  _");
        lv_obj_set_style_text_font(tb, &lv_font_montserrat_14, 0); lv_obj_set_style_text_line_space(tb, 3, 0); lv_obj_set_style_text_color(tb, lv_color_hex(0xDDE4F2), 0); lv_obj_set_pos(tb, 40, 74);
        lv_obj_invalidate(lv_screen_active()); lv_refr_now(NULL); char nm[40]; snprintf(nm, sizeof nm, "anim-propB-%03d", f); shot(nm); lv_obj_delete(B); }
    }
    { screen_colours(NULL); for (int r = 0; r < 120; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); } shot("col-menu");
      screen_palettes(NULL); lv_timer_handler(); shot("col-list");
      menu_arg = 1; pal_pick(NULL); for (int r = 0; r < 120; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); } shot("col-nord");
      menu_arg = 0; pal_pick(NULL);
      screen_make_pal((lv_event_t *)1); for (int r = 0; r < 120; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); } shot("col-make");
      make_back(NULL); screen_my_colours((lv_event_t *)1); lv_timer_handler(); shot("col-mine"); myc_done(NULL); for (int r = 0; r < 20; r++) { lv_tick_inc(16); lv_timer_handler(); } }
    screen_wheel(NULL); lv_timer_handler(); shot("ipod"); 
    tw_pre[0] = 0; tw_open_list(NULL); shot("01l-list-a"); roll_demo(); { char nm[40]; int f = 0; tw_start(12); for (int r = 0; r < 6; r++) { snprintf(nm, sizeof nm, "anim-fast-%03d", f++); shot(nm); } int seq[] = { 10, 11, 12, 12, 12 }; for (int k = 0; k < 5; k++) { tw_hover = seq[k]; tw_paint(); for (int r = 0; r < 3; r++) { lv_tick_inc(60); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-fast-%03d", f++); shot(nm); } } tw_hover = -1; tw_letter(12); tw_lpre[0] = 'm'; tw_lpre[1] = 0; tw_slide_in = 0; tw_build_list(); for (int r = 0; r < 25; r++) { lv_tick_inc(40); fake_us += 40000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-fast-%03d", f++); shot(nm); } } { char nm[40]; int f = 0; for (int r = 0; r < 8; r++) { snprintf(nm, sizeof nm, "anim-cols-%03d", f++); shot(nm); } for (int x = 0; x >= -150; x -= 15) { tw_col_x(NULL, x); lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-cols-%03d", f++); shot(nm); } tw_lpre[0] = 'b'; tw_lpre[1] = 0; tw_slide_in = 1; tw_build_list(); for (int r = 0; r < 20; r++) { lv_tick_inc(30); fake_us += 30000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-cols-%03d", f++); shot(nm); } tw_pre[0] = 0; tw_open_list(NULL); } { char nm[40]; int f = 0; tw_pre[0] = 0; tw_open_list(NULL); lv_timer_handler(); for (int r = 0; r < 6; r++) { lv_tick_inc(60); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-snap-%03d", f++); shot(nm); } for (int x = 0; x >= -70; x -= 10) { tw_col_x(NULL, x); lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-snap-%03d", f++); shot(nm); } tw_col_anim(-70, -TW_COL_GAP, 1); for (int r = 0; r < 18; r++) { lv_tick_inc(30); fake_us += 30000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-snap-%03d", f++); shot(nm); } } tw_pre[0] = 0; tw_open_list(NULL); tw_col_x(NULL, -120); lv_timer_handler(); shot("anim-col-drag"); tw_col_anim(-120, -720, 1); for (int k = 0; k < 4; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); } shot("anim-col-in"); for (int k = 0; k < 10; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); } shot("01l2-list-b");
    screen_error("Not signed", "The payment does not match this seed. Check you scanned the right one."); shot("02-error");
    static pay_summary p; memset(&p, 0, sizeof p); p.coin = &COINS[COIN_BTC]; p.n_sends = 1;
    strcpy(p.sends[0].address, "bc1qxy2kgdygjrsqtzq2n0yrf2493p83kkfjhx0wlh"); p.sends[0].amount = 1250000; p.fee = 2100; p.change = 340000;
    heard_locked = true; screen_check(&p); shot("03-check");
    make_words(15); shot("04-words-1"); new_page = 3; screen_words(); shot("04b-words-15-last"); make_words(12); new_page = 2; screen_words(); shot("04c-words-12-last"); make_words(12);
    new_page = 2; screen_words(); shot("05-words-last");
    { make_words(24); settle(); shot("04d-list-24-top"); lv_obj_t *L = lv_obj_get_child(lv_screen_active(), 1);
      lv_obj_scroll_to_y(L, 300, LV_ANIM_OFF); lv_obj_send_event(L, LV_EVENT_SCROLL, NULL); settle(); shot("04e-list-24-mid");
      lv_obj_scroll_to_y(L, 2000, LV_ANIM_OFF); lv_obj_send_event(L, LV_EVENT_SCROLL, NULL); settle(); shot("04f-list-24-end");
      make_words(12); settle(); shot("04g-list-12"); words_saved(NULL); settle(); shot("04h-new-seed-fingerprint"); }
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
    screen_mic_setup(); settle(); shot("15-setup-mic"); { char nm[32]; int f = 0; for (int rep = 0; rep < 2; rep++) for (int m = 2; m >= 1; m--) { for (int k = 0; k < 10; k++) { snprintf(nm, sizeof nm, "anim-mic-%03d", f++); shot(nm); } try_mic = m; paint_mic_buttons(); for (int k = 0; k < 8; k++) { lv_tick_inc(25); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-mic-%03d", f++); shot(nm); } } } try_mic = 2; paint_mic_buttons(); settle(); shot("15b-setup-mic-2");
    stop_setup_timer();
    watch_key(NULL); shot("16-watch-key");
    printf("test text: [%s]\n", test_acc);
    watch_key(NULL); shot("16-watch-key");
    menu_arg = 0; screen_address((lv_event_t *)1); shot("17-card-btc");
    menu_arg = 12; screen_address((lv_event_t *)1); shot("17b-card-kaspa");
    addr_index = 2; addr_pick = (1u << 0) | (1u << 1) | (1u << 3); addr_coin = 0; address_show(); shot("17d-card-arrows");  shot("17g-card-big-qr"); screen_addresses(NULL); shot("17e-addr-picked"); screen_pick_coins(NULL); shot("17f-choose-coins"); addr_pick = 0; addr_index = 0;
    menu_arg = 3; screen_address((lv_event_t *)1); addr_index = 4; address_show(); shot("17c-card-sol-5");
    key_warning(NULL); shot("18-key-warning");
    key_show(NULL); shot("18b-key-back");
    menu_arg = 3; screen_address((lv_event_t *)1); key_show(NULL); shot("18c-key-back-sol");
    screen_addresses(NULL); shot("19-coin-list");
    screen_settings(NULL); shot("20-settings"); screen_set_sound(NULL); settle(); shot("20b-set-sound"); screen_set_seed(NULL); settle(); shot("20c-set-seed"); screen_set_extras(NULL); settle(); shot("20d-set-extras");
    menu_arg = 0; screen_wipe(NULL); shot("21-delete-seed");
    menu_arg = 1; screen_wipe(NULL); shot("21b-erase-card");
    menu_arg = 2; screen_wipe(NULL); shot("21c-reset-pick");
    menu_arg = 1; reset_pick(NULL); shot("21d-reset-confirm");
    screen_practice(NULL); shot("22-practice");
    seed_once = true; flow_watch_ask(); shot("23-flow-watch-ask");
    flow_ready(NULL); shot("23b-flow-ready");
    flow_after_sign(NULL); shot("23c-flow-sent");
    flow_wipe_ask(NULL); shot("23d-flow-wipe-ask"); { char nm[40]; flow_wipe_ask(NULL); lv_timer_handler(); pop_make(50, 8); int f = 0;      /* the buttons drop in like the ball */
      float Drest = 180 - 50 - 8, hrest = 54, rest_y = 180 + sqrtf(Drest * Drest - hrest * hrest);
      float y[2] = { -60, -60 }, vy[2] = { 0, 0 };
      for (int k = 0; k < 75; k++) { float ms = k * 40.0f;
          for (int i = 0; i < 2; i++) {
              if (ms < 200 + i * 160) { y[i] = -60; continue; }
              for (int sub = 0; sub < 10; sub++) { vy[i] += 2200 * 0.004f; y[i] += vy[i] * 0.004f;
                  if (y[i] > rest_y) { y[i] = rest_y; vy[i] = vy[i] > 60 ? -vy[i] * 0.45f : 0; } }
          }
          for (int i = 0; i < 2; i++) { float cx = 180 + (i ? hrest : -hrest); lv_obj_set_size(pop_c[i], 100, 100); lv_obj_set_pos(pop_c[i], (int)lrintf(cx - 50), (int)lrintf(y[i] - 50));
              lv_obj_set_style_text_font(pop_l[i], &lv_font_montserrat_14, 0); lv_obj_set_width(pop_l[i], 82); lv_obj_set_style_opa(pop_l[i], LV_OPA_COVER, 0); lv_obj_center(pop_l[i]); }
          lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-drop-%03d", f++); shot(nm); } }
    { char nm[40]; for (int v = 3; v <= 4; v++) { flow_wipe_ask(NULL); lv_timer_handler(); pop_make(50, 8); int f = 0;
        float Drest = 180 - 50 - 8, hrest = 54;           /* the v0.0.29 place: fully inside, 8 px in and 8 px apart */
        for (int k = 0; k < 90; k++) { float ms = k * 40.0f;
            float a0 = pop_ease((ms - 150) / 380), a1 = pop_ease((ms - 300) / 380);
            float pulse = ms > 1300 ? 0.035f * (0.5f - 0.5f * cosf((ms - 1300) / 1400 * 6.2832f)) : 0;   /* a slow breath, never past the edge */
            if (v == 3) pop_set2(50, a0 * (1 + pulse), a1 * (1 + pulse), Drest, hrest);
            else {                                       /* grow in the middle, then spring out to the edge and rest */
                float g0 = pop_ease((ms - 150) / 380), g1 = pop_ease((ms - 300) / 380), out = pop_ease((ms - 800) / 420);
                pop_set2(50, g0 * (0.75f + 0.25f * out) * (1 + pulse), g1 * (0.75f + 0.25f * out) * (1 + pulse), 70 + (Drest - 70) * out, 40 + (hrest - 40) * out);
            }
            lv_tick_inc(40); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-pop%d-%03d", v, f++); shot(nm); } } } { char nm[40]; int rs[2] = { 50, 60 }; for (int k = 0; k < 2; k++) for (int m = 0; m < 6; m++) { flow_wipe_ask(NULL); lv_timer_handler(); snprintf(nm, sizeof nm, "pair-d%d-m%d", 2 * rs[k], m); rim_pair(rs[k], m, nm); } } { static const char *two[2] = { "Not yet", "Wipe the puck" }; int rs[5] = { 30, 40, 50, 70, 100 }; char nm[40]; for (int k = 0; k < 5; k++) { flow_wipe_ask(NULL); lv_timer_handler(); snprintf(nm, sizeof nm, "rim2-r%03d", rs[k]); rim_demo(rs[k], 2, two, nm); } }
    flow_wipe(NULL); shot("23e-flow-empty");
    fps_toggle(NULL); screen_home(); for (int r = 0; r < 120; r++) { lv_tick_inc(16); lv_timer_handler(); } shot("fps-home"); fps_toggle(NULL);
    { char nm[40]; int f = 0; screen_game(NULL);
      for (int r = 0; r < 150; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); if (r % 2 == 0) { snprintf(nm, sizeof nm, "anim-game-%03d", f++); shot(nm); } }
      /* a finger sweeps through from the left */
      gm_down = true; gm_moved = 1; gm_p.x = 40; gm_p.y = 300; gm_prev = gm_p;
      for (int r = 0; r < 14; r++) { gm_p.x = 40 + r * 20; gm_p.y = 300 - r * 6; lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-game-%03d", f++); shot(nm); }
      gm_down = false;
      for (int r = 0; r < 90; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); if (r % 2 == 0) { snprintf(nm, sizeof nm, "anim-game-%03d", f++); shot(nm); } }
      gm_add(180, 80); for (int r = 0; r < 40; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); if (r % 2 == 0) { snprintf(nm, sizeof nm, "anim-game-%03d", f++); shot(nm); } }
      screen_set_extras(NULL); }
    { char nm[40]; int f = 0; screen_settings(NULL);
      for (int r = 0; r < 70; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-drag-%03d", f++); shot(nm); }
      /* the finger picks up the biggest marble and carries it to the top left; the others fill its place */
      mm_ball *b = &mm[0]; float x0 = b->x, y0 = b->y; b->held = true;
      if (!mm_timer) mm_timer = lv_timer_create(mm_tick, 16, NULL);
      for (int r = 0; r <= 40; r++) { float t = r / 40.0f; b->x = x0 + (120 - x0) * t; b->y = y0 + (150 - y0) * t; mm_still = 0;
        lv_obj_set_pos(b->b, (int)(b->x - b->r), (int)(b->y - b->r)); lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-drag-%03d", f++); shot(nm); }
      b->held = false; b->pinned = true; if (!mm_timer) mm_timer = lv_timer_create(mm_tick, 16, NULL);
      for (int r = 0; r < 80; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-drag-%03d", f++); shot(nm); }
      screen_display(NULL); settle(); screen_settings(NULL);
      for (int r = 0; r < 50; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-drag-%03d", f++); shot(nm); } }
    { char nm[40]; int f = 0; spin_start(12);
      float speeds[3] = { 900, 2600, 6000 };
      for (int k = 0; k < 3; k++) { sp_vel = speeds[k]; sp_spinning = true;
        for (int r = 0; r < 40; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-spin-%03d", f++); shot(nm); } }
      sp_vel = 0; sp_spinning = false; }
    { char nm[40]; int f = 0; screen_palettes(NULL);
      for (int k = 0; k < 4; k++) {
        for (int r = 0; r < 45; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-pal-%03d", f++); shot(nm); }
        menu_arg = (k + 1) % 5; pal_pick(NULL); }
      for (int r = 0; r < 45; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-pal-%03d", f++); shot(nm); }
      menu_arg = 0; pal_pick(NULL);  }
    { char nm[40]; int f = 0; seed_once = true; flow_watch_ask();
      for (int r = 0; r < 60; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-twodrop-%03d", f++); shot(nm); } }
    { char nm[40]; int f = 0;
      screen_qr("Signed 1a2b3c4d, scan it", "CARDS:SIGNED1:0200000001ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789", NULL);
      for (int r = 0; r < 55; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-dome-%03d", f++); shot(nm); }
      menu_arg = 0; screen_address((lv_event_t *)1);
      for (int r = 0; r < 55; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-dome-%03d", f++); shot(nm); } }
    { char nm[40]; int f = 0; tw_scroll = 3; tw_start(12); settle(); shot("28a-arc-letters");
      for (int k = 0; k < 6; k++) { snprintf(nm, sizeof nm, "anim-arc-%03d", f++); shot(nm); }
      for (int k = 0; k <= 30; k++) { tw_scroll = 3 + k * 0.33f; tw_paint(); lv_timer_handler(); snprintf(nm, sizeof nm, "anim-arc-%03d", f++); shot(nm); }
      tw_scroll = 13; tw_paint(); for (int k = 0; k < 4; k++) { snprintf(nm, sizeof nm, "anim-arc-%03d", f++); shot(nm); }
      tw_hover = 12; tw_paint(); lv_timer_handler(); shot("28b-arc-hover"); for (int k = 0; k < 8; k++) { snprintf(nm, sizeof nm, "anim-arc-%03d", f++); shot(nm); }
      tw_hover = -1; tw_letter(12); lv_timer_handler(); shot("28c-arc-typed"); for (int k = 0; k < 8; k++) { snprintf(nm, sizeof nm, "anim-arc-%03d", f++); shot(nm); } tw_scroll = 3; }
    { char nm[32]; int f = 0; make_words(24); for (int k = 0; k < 40; k++) { lv_tick_inc(20); fake_us += 20000; lv_timer_handler(); snprintf(nm, sizeof nm, "anim-wside-%03d", f++); shot(nm); } shot("29a-words-sides"); }
    { char n[40]; screen_set_extras(NULL); settle(); shot("33a-extras-sing"); screen_sing(NULL); for (int k = 0; k < 420; k++) { lv_tick_inc(33); fake_us += 33000; lv_timer_handler(); if (k % 2 == 0) { snprintf(n, sizeof n, "anim-sing-%03d", k / 2); shot(n); } } sg_stop(); } { sleep_stage = 0; screen_display(NULL); settle(); shot("32a-display-normal-case"); screen_display(NULL); settle(); shot("32b-letters"); screen_inertia(NULL); settle(); shot("32d-inertia"); screen_fall(NULL); settle(); shot("32e-attraction"); screen_set_saver(NULL); settle(); shot("32f-screensaver-menu");  screen_about(NULL); settle(); shot("32h-about"); set_caps = 1; screen_display(NULL); settle(); shot("32c-display-caps"); set_caps = 0; } { screen_about(NULL); settle(); shot("30a-about"); screen_game(NULL); for (int k = 0; k < 60; k++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); } shot("30b-game"); gm_stop(); screen_colours(NULL); settle(); shot("30c-colors"); }
    { char n[40]; int f = 0; have_seed = false; mk_style = 1; screen_splash();
      for (int k = 0; k < 150; k++) { lv_tick_inc(33); fake_us += 33000; lv_timer_handler(); snprintf(n, sizeof n, "anim-intro-%03d", f++); shot(n); }
      f = 0; shot("31a-home-roomier"); saver_show(); for (int k = 0; k < 240; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); if (k % 2 == 0) { snprintf(n, sizeof n, "anim-msav-%03d", f++); shot(n); } }
      saver_hide(); for (int k = 0; k < 50; k++) { lv_tick_inc(33); fake_us += 33000; lv_timer_handler(); snprintf(n, sizeof n, "anim-msav-%03d", f++); shot(n); }
      memset(mm_seen, 0, sizeof mm_seen); f = 0; screen_settings(NULL); for (int k = 0; k < 40; k++) { lv_tick_inc(33); fake_us += 33000; lv_timer_handler(); snprintf(n, sizeof n, "anim-grow-%03d", f++); shot(n); }
      { lv_event_t ev; memset(&ev, 0, sizeof ev); int di = 0; for (int i = 0; i < mm_n; i++) if (!strcmp(((const menu_item *)mm_items)[i].label, "Display")) di = i; ev.user_data = (void *)&((const menu_item *)mm_items)[di]; mm_grow_open(di, &ev); }
      for (int k = 0; k < 40; k++) { lv_tick_inc(25); fake_us += 25000; lv_timer_handler(); snprintf(n, sizeof n, "anim-grow-%03d", f++); shot(n); }
      for (int k = 0; k < 14; k++) { lv_tick_inc(40); fake_us += 40000; lv_timer_handler(); snprintf(n, sizeof n, "anim-grow-%03d", f++); shot(n); }
      settle(); shot("34a-display-coloured");
      { lv_event_t ev; memset(&ev, 0, sizeof ev); int di = 0; for (int i = 0; i < mm_n; i++) if (!strcmp(((const menu_item *)mm_items)[i].label, "Attraction")) di = i; ev.user_data = (void *)&((const menu_item *)mm_items)[di]; mm_grow_open(di, &ev); }
      settle(); shot("34b-attraction-coloured");
      screen_display(NULL); settle(); shot("34c-display-back");
      screen_settings(NULL); for (int k = 0; k < 40; k++) { lv_tick_inc(25); fake_us += 25000; lv_timer_handler(); snprintf(n, sizeof n, "anim-grow-%03d", f++); shot(n); }   /* Back: it zooms out */
      { lv_event_t ev; memset(&ev, 0, sizeof ev); int di = 0; for (int i = 0; i < mm_n; i++) if (!strcmp(((const menu_item *)mm_items)[i].label, "Screensaver")) di = i; ev.user_data = (void *)&((const menu_item *)mm_items)[di]; mm_grow_open(di, &ev); }
      settle(); shot("34d-screensaver-coloured");

      screen_settings(NULL); settle(); shot("34f-settings-back");
      f = 0; screen_set_saver(NULL); for (int k = 0; k < 36; k++) { lv_tick_inc(25); fake_us += 25000; lv_timer_handler(); snprintf(n, sizeof n, "anim-done-%03d", f++); shot(n); }
      f = 0; screen_home(); for (int k = 0; k < 150; k++) { lv_tick_inc(40); fake_us += 40000; lv_timer_handler(); if (k % 2 == 0) { snprintf(n, sizeof n, "anim-eyes-%03d", f++); shot(n); } }
      { lv_indev_t *fi = lv_indev_create(); lv_indev_set_type(fi, LV_INDEV_TYPE_POINTER); lv_indev_set_read_cb(fi, fake_read);
        lv_obj_t *dot = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(dot); lv_obj_set_size(dot, 36, 36); lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(dot, lv_color_white(), 0); lv_obj_set_style_bg_opa(dot, LV_OPA_40, 0); lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE);
        f = 0; ft_down = true;
        for (int k = 0; k < 120; k++) { float a = k * 0.06f; ft_x = 180 + (int)(110 * cosf(a)); ft_y = 220 + (int)(100 * sinf(a)); lv_obj_set_pos(dot, ft_x - 18, ft_y - 18); lv_tick_inc(33); fake_us += 33000; lv_timer_handler(); snprintf(n, sizeof n, "anim-look-%03d", f++); shot(n); }
        ft_down = false; lv_obj_delete(dot); for (int k = 0; k < 10; k++) { lv_tick_inc(33); lv_timer_handler(); }
        /* Ofir 01:48: throw a marble; it slides on like an air-hockey puck */
        for (int t = 0; t < 2; t++) { screen_home(); for (int k = 0; k < 160; k++) { lv_tick_inc(34); fake_us += 34000; lv_timer_handler(); }
          dot = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(dot); lv_obj_set_size(dot, 36, 36); lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(dot, lv_color_white(), 0); lv_obj_set_style_bg_opa(dot, LV_OPA_40, 0); lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE);
          int bi = t ? 1 : 0; ft_x = (int)mm[bi].x; ft_y = (int)mm[bi].y; ft_down = true; f = t ? f : 0;
          int sx = t ? -26 : 30, sy = t ? -34 : -22;
          for (int k = 0; k < 9; k++) { if (k >= 3) { ft_x += sx; ft_y += sy; } lv_obj_set_pos(dot, ft_x - 18, ft_y - 18); lv_tick_inc(34); fake_us += 34000; lv_timer_handler(); snprintf(n, sizeof n, "anim-throw-%03d", f++); shot(n); }
          ft_down = false; lv_obj_delete(dot);
          for (int k = 0; k < 45; k++) { lv_tick_inc(34); fake_us += 34000; lv_timer_handler(); snprintf(n, sizeof n, "anim-throw-%03d", f++); shot(n); } }
        lv_indev_delete(fi); }
      mk_style = 0; }
    for (int kind = 0; kind < 3; kind++) { poem_start(12); settle(); if (!kind) shot("27a-poem-tap-hint"); char sn[40];
      const char *q = poem_text; char w[40];
      while (*q) { while (*q && !isalpha((unsigned char)*q)) q++; const char *b = q; while (*q && isalpha((unsigned char)*q)) q++;
        int n = (int)(q - b); if (n <= 0 || n >= 40) continue; memcpy(w, b, n); w[n] = 0; const poem_list *L = pe_find(w);
        if (L && (kind == 0 ? L == &P_POEM_DESCRIBE : kind == 1 ? L == &P_POEM_ACTIONS : (L >= P_THINGS && L < P_THINGS + P_THINGS_COUNT))) { pe_list = L; pe_at = (int)(b - poem_text); pe_len = n;
          const char *ls = b; while (ls > poem_text && !(ls[-1] == ' ' && ls - 1 > poem_text && ls[-2] == ' ')) ls--;
          const char *le = strstr(b, "  "); size_t ll = le ? (size_t)(le - ls) : strlen(ls); if (ll >= sizeof pe_line) ll = sizeof pe_line - 1; memcpy(pe_line, ls, ll); pe_line[ll] = 0;
          pe_open(w); settle(); snprintf(sn, sizeof sn, "27b-pick-word-%d", kind); shot(sn); lv_roller_set_selected(pe_roll, lv_roller_get_selected(pe_roll) > 2 ? lv_roller_get_selected(pe_roll) - 2 : 3, LV_ANIM_OFF); lv_timer_handler(); snprintf(sn, sizeof sn, "27c-pick-moved-%d", kind); shot(sn);
          pe_use(NULL); settle(); snprintf(sn, sizeof sn, "27d-poem-changed-%d", kind); shot(sn); break; } } }
    { screen_any_text(NULL); settle(); shot("26a-any-text"); menu_arg = 0; screen_free_text(NULL); settle(); shot("26b-free-empty");
      snprintf(poem_text, sizeof poem_text, "the blue kite over the harbour at dawn"); ft_paint(); settle(); shot("26c-free-typed");
      screen_have(NULL); settle(); shot("26d-have"); screen_create_puck(NULL); settle(); shot("26e-on-this-puck"); memzero(poem_text, sizeof poem_text); }
    screen_home(); shot("23f-home-no-seed");
    { char nm[40]; int f = 0;
      void (*scr[3])(lv_event_t *) = { NULL, screen_create, screen_create_puck };
      for (int k = 0; k < 5; k++) {
        if (k == 0 || k == 4) screen_home(); else if (k == 3) screen_have(NULL); else scr[k](NULL);
        for (int r = 0; r < 95; r++) { lv_tick_inc(16); fake_us += 16000; lv_timer_handler(); if (r % 2 == 0) { snprintf(nm, sizeof nm, "anim-mm-%03d", f++); shot(nm); } }
      } }
    { char *w = malloc(400); strcpy(w, "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about"); confirm_seed(w, "Seed typed"); shot("23g-use-once"); }
    load_seed("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", ""); screen_export(NULL); shot("25a-export"); export_now(NULL); shot("25b-exported"); menu_arg = 2; screen_wipe(NULL); shot("25c-reset-list"); reset_card = 1; wipe_confirm(); shot("25d-reset-delete"); { static const char *three[3] = { "Keep the seed", "Delete the seed", "Delete seed and card" }; int rs[5] = { 30, 40, 50, 70, 100 }; char nm[40]; for (int k = 0; k < 5; k++) { wipe_confirm(); lv_timer_handler(); snprintf(nm, sizeof nm, "rim3-r%03d", rs[k]); rim_demo(rs[k], 3, three, nm); } } menu_arg = 0; screen_wipe(NULL); shot("25e-delete-seed"); forget_keys(); screen_home(); shot("25f-home-load-card");
    screen_home(); saver_show(); for (int k = 0; k < 10; k++) { lv_tick_inc(100); fake_us += 100000; lv_timer_handler(); } shot("24-screensaver");
    saver_hide();
    { char n[40];                                   /* animation frames for the preview GIFs */
      for (int st = 1; st <= 2; st++) { mk_style = st; screen_splash(); for (int k = 0; k < 110; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); snprintf(n, sizeof n, "anim-ball%d-%03d", st, k); shot(n); } screen_home(); saver_show(); for (int k = 0; k < 160; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); snprintf(n, sizeof n, "anim-bsav%d-%03d", st, k); shot(n); } saver_hide(); } mk_style = 0;
      screen_splash(); for (int k = 0; k < 110; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); snprintf(n, sizeof n, "anim-splash-%02d", k); shot(n); }
      mk_style = 1; screen_home(); saver_show(); for (int k = 0; k < 300; k++) { lv_tick_inc(50); fake_us += 50000; lv_timer_handler(); snprintf(n, sizeof n, "anim-saver-%03d", k); shot(n); }
      saver_hide(); }
    return 0;
}
