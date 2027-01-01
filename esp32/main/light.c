/* light.c - what every screen has in common, whatever draws on it (display.c, display_strips.c): its light, and the times of its frames. */
#include <math.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_timer.h"
#include "display.h"
#include "light.h"

/* How long frames take, for About: while something moves, the time from one frame to the next, and the part of it
   spent drawing and sending. Each kind of motion (the menus' marbles, Game, Sing) keeps its newest second or more. */
typedef struct { uint32_t n, sum, worst, busy; } run_t;
static run_t run_now, run_kept[MOTION_KINDS]; static int run_kind; static int64_t frame_t0, frame_last;
static uint32_t busy_sum;
static volatile uint32_t frames;                           /* frames sent, for the frame rate in Settings */
uint32_t display_frames(void) { return frames; }
static void run_end(void) { if (run_kind && run_now.n >= 40) run_kept[run_kind] = run_now; memset(&run_now, 0, sizeof run_now); frame_last = 0; }
void display_motion(int kind) { if (kind != run_kind) { run_end(); run_kind = kind; } }
int display_moves(void) { return run_kind; }
bool display_motion_times(int kind, frame_times *t) {
    run_end(); const run_t *k = &run_kept[kind]; if (!k->n) return false;
    t->frame_us = k->sum / k->n; t->worst_us = k->worst; t->busy_us = k->busy / k->n; return true;
}
uint32_t display_busy_us(void) { return busy_sum; }
void frame_start(void) { frame_t0 = esp_timer_get_time(); }
void frame_end(void) { frame_took((uint32_t)(esp_timer_get_time() - frame_t0)); }
void frame_took(uint32_t busy) {
    frames++;
    int64_t now = esp_timer_get_time(); uint32_t gap = (uint32_t)(now - frame_last);
    busy_sum += busy;
    if (frame_last && gap < 120000) { run_now.n++; run_now.sum += gap; run_now.busy += busy; if (gap > run_now.worst) run_now.worst = gap; }
    else if (frame_last) run_end();                        /* it had stopped */
    if (run_now.n >= 600) { run_now.n /= 2; run_now.sum /= 2; run_now.busy /= 2; }   /* the newest count most */
    frame_last = now;
}

static int light = 90;                                     /* the screen light setting, while awake */
static volatile int sleep_level;                           /* 0 awake, 1 dimmed, 2 off */
static bool lit;
bool light_is_up(void) { return lit; }
/* The chip changes the light by itself, and whoever wants another light meanwhile would wait for the end of that: 1.5 s in which nothing moves and no finger is seen. So what is under way is stopped first, where it is */
static void set_duty(int percent) {
    ledc_fade_stop(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, (uint32_t)percent * 8191 / 100);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}
static void fade_duty(float percent, int ms) {              /* the chip's own fader: a smooth change, no work for us */
    ledc_fade_stop(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_set_fade_with_time(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, (uint32_t)(percent * 8191 / 100), ms);
    ledc_fade_start(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, LEDC_FADE_NO_WAIT);
}
void display_backlight(int percent) { light = percent; if (!sleep_level && lit) set_duty(percent); }
/* The light comes on once the first picture is on the glass. Before that the panel's memory holds whatever it woke up with, which
   showed as snow. */
void light_up(void) { vTaskDelay(pdMS_TO_TICKS(25)); lit = true; if (!sleep_level) fade_duty(light, 200); }
void display_sleep(int level) {
    if (level == sleep_level) return;
    sleep_level = level;
    const float to = level == 0 ? light : level == 1 ? fmaxf(light / 5.0f, fminf(3, light * .6f)) : 0;   /* always darker than before */
    fade_duty(to, level == 0 ? 150 : 1500);             /* fades down over 1.5 s, back up quickly */
}
int display_sleeping(void) { return sleep_level; }
bool display_wake(void) {
    if (!sleep_level) return false;
    display_sleep(0);
    lv_display_trigger_activity(NULL);
    return true;
}
void light_start(int pin) {
    ledc_timer_config_t t = { .speed_mode = LEDC_LOW_SPEED_MODE, .duty_resolution = LEDC_TIMER_13_BIT,
                              .timer_num = LEDC_TIMER_0, .freq_hz = 5000, .clk_cfg = LEDC_AUTO_CLK };
    ledc_timer_config(&t);
    ledc_channel_config_t ch = { .gpio_num = pin, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_0,
                                 .timer_sel = LEDC_TIMER_0, .duty = 0 };
    ledc_channel_config(&ch);
    ledc_fade_func_install(0);
}
