#pragma once
#include <stdbool.h>
#include <stdint.h>
/* safe.c: what happens when Jonemo keeps crashing. Counted is what it is stopped by: an error, or that it was stuck; not a power dip, an unplugging or a restart that was meant.
   After SAFE_FALLS in a row a version that came lately goes back to the one before it, which lies whole in the other slot, and isn't put on by itself again: the next one is. Where there is none, or that didn't help,
   the start ends on a page that offers to reset the settings (ui.c safe_page). Neither touches a seed, the PIN, its count of wrong tries or its lock */
#define SAFE_FALLS 3
void safe_start(void);                                      /* right after settings_load(), before anything else can go wrong; it may restart into the version before */
int  safe_asks(void);                                       /* how often it crashed in a row, when the page is due in place of everything else; else 0 */
void safe_poll(uint32_t up_ms);                             /* how long this run lasts already */
int  safe_left(void);                                       /* the number of the version it went back from, until safe_told(); 0: none */
void safe_told(void);
void safe_answer(bool reset);                               /* from the page: resets the settings (shared/settings.js, those that don't stay), or not, and restarts */
