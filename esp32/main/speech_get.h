/* speech_get.h: Settings > Extras > Advanced > Speech test. The speech test is a program of its own (../speech): this brings it and its model over the Wi-Fi at home, checks both and starts it.
   It lies in the app slot that isn't running and behind the settings (../speech/main/place.h), so a new version of Jonemo writes over a part of it, and the page gets that part again. */
#pragma once
#include <stdbool.h>
typedef enum { SPEECH_IDLE, SPEECH_LOOKS, SPEECH_AWAY, SPEECH_THERE, SPEECH_LOADS, SPEECH_FAILED, SPEECH_GOES } speech_state;   /* AWAY: not all of it is there */
typedef struct { volatile speech_state state; volatile int got, total; const char *volatile msg; } speech_get;
const speech_get *speech_now(void);
bool speech_look(void);                                     /* is all of it there, byte for byte? A second or two, on a task of its own */
bool speech_load(void);                                     /* gets what is missing (newer.c lends its line), and looks once more */
bool speech_go(void);                                       /* SPEECH_THERE: looks once more, and restarts into it. The program comes back by a restart, whatever happens to it */
void speech_line(volatile bool *stop);                      /* for newer.c: on its task, with the Wi-Fi on */
void speech_no_line(const char *why);                       /* for newer.c: the Wi-Fi did not come */
