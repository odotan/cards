#pragma once
#include <stdbool.h>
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
int  bright_near(int v);          /* the step it stands on: 5, 10 ... 100, wherever its slider is */
int  setting_int(const char *key, int def);   /* "angle" (0..355), "dim_on", "dim_s", "off_on", "off_s" */
void setting_save_int(const char *key, int v);
void setting_erase(const char *key);
void settings_button_start(void);   /* watches BOOT: held 3 s, clears both choices and restarts */
#ifdef __cplusplus
}
#endif
