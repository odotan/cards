/* absent.c - a microphone, an earphone jack and a card slot, for a board that has none of them: what asks for one is told that it isn't there.
   The menus don't offer any of it (boards.c NEEDS), so this is only what the rest links with. */
#include <stddef.h>
#include "audio_rx.h"
#include "click.h"
#include "sdcard.h"
bool sound_start(void *queue) { return false; }
int  sound_start_fail(void) { return 1; }
void sound_stop(void) { }
void sound_partial(bool on) { }
int  sound_wave(int16_t *out, int n) { return 0; }
bool mic_monitor_open(int kind) { return false; }
void mic_monitor_close(void) { }
int  mic_probe(int kind) { return 0; }
int  mic_auto(void) { return 0; }
int  mic_monitor_read(int16_t *out, int n) { return 0; }
int  mic_last_wave(int16_t *out, int n) { return 0; }
void mic_pitch_start(int mic) { }
int  mic_pitch_now(int *hz) { *hz = 0; return 0; }
void mic_pitch_stop(void) { }
int  mic_pitch(int *hz) { *hz = 0; return 0; }
bool click_start(void) { return false; }
void click_play(void) { }
void sleep_sound(bool on) { }
void sleep_sound_kind(int kind) { }
void sleep_sound_preview(int kind) { }
bool sd_mount(void) { return false; }
bool sd_ok(void) { return false; }
bool seed_file_read(char *words, size_t wcap, char *pass, size_t pcap) { return false; }
bool seed_file_write(const char *words, const char *pass) { return false; }
bool seed_file_wipe(void) { return true; }
bool seed_file_exists(void) { return false; }
bool sd_format(void) { return false; }
