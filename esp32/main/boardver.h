#pragma once
#include <stdbool.h>
#include "settings_defaults.h"
#ifdef __cplusplus
extern "C" {
#endif
/* The seller made two versions of this board, with different screen start-up settings and microphones.
   One firmware runs on both: on first start it lets you pick each by sight (see ui_setup in ui.c),
   and keeps the choice in flash. Holding BOOT for 3 seconds at any time clears it and starts setup again. */
void settings_load(void);
int  setting_screen(void);       /* 1 or 2; 0 = not chosen yet */
int  setting_mic(void);          /* 1 = I2S microphone, 2 = PDM; 0 = not chosen yet */
void setting_save_screen(int v);
void setting_save_mic(int v);
int  setting_brightness(void);   /* screen light, 5..100 percent; kept across restarts and setup */
void setting_save_brightness(int v);
static inline bool bright_caught(int v) { const float at[2] = SET_BRIGHTNESS_CATCH; return v >= at[0] - at[1] && v <= at[0] + at[1]; }   /* the middle holds a finger for longer than the other steps: shared/settings.js brightness.catch */
static inline int bright_near(int v) {   /* the step it stands on: 5, 10 ... 100, wherever its slider is */
    if (bright_caught(v)) { const float at[2] = SET_BRIGHTNESS_CATCH; return (int)at[0]; }
    v = (v + SET_STEP_BRIGHTNESS / 2) / SET_STEP_BRIGHTNESS * SET_STEP_BRIGHTNESS; return v < SET_LO_BRIGHTNESS ? SET_LO_BRIGHTNESS : v > 100 ? 100 : v;
}
int  setting_int(const char *key, int def);   /* "angle" (0..355), "dim_on", "dim_s", "off_on", "off_s" */
void setting_save_int(const char *key, int v);
bool setting_text(const char *key, char *b, size_t n);      /* false, and b empty: there is none */
void setting_save_text(const char *key, const char *t);
bool signed_load(void *b, size_t n), signed_save(void *b, size_t n);   /* the short hashes of what was signed (core/payment.c) */
void setting_erase(const char *key);
void settings_plain(bool on);  /* for the page that offers to reset the settings (safe.h): they read as their defaults, and nothing is written */
void settings_button_start(void);   /* watches BOOT: held 3 s, clears both choices and restarts */
#ifdef __cplusplus
}
#endif
