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
int  sound_string(int16_t *out) { return 0; }
bool mic_monitor_open(int kind) { return false; }
void mic_monitor_close(void) { }
int  mic_probe(int kind) { return 0; }
int  mic_auto(void) { return 0; }
int  mic_monitor_read(int16_t *string) { return -1; }
void mic_pitch_start(int mic) { }
int  mic_pitch_now(int *hz) { *hz = 0; return 0; }
void mic_pitch_stop(void) { }
int  mic_pitch(int *hz) { *hz = 0; return 0; }
bool click_start(void) { return false; }
void click_play(void) { }
bool sd_mount(void) { return false; }
bool sd_ok(void) { return false; }
bool sd_check(void) { return false; }
int card_copies(card_copy *c, int most) { return 0; }
bool card_copies_any(void) { return false; }
bool card_copy_read(const card_copy *c, char *text, size_t cap) { return false; }
bool card_copy_add(const char *text) { return false; }
bool card_copy_wipe(const card_copy *c) { return false; }
bool sd_format(void) { return false; }
