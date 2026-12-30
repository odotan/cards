/* speech_get.h: the files that hear.c needs, 9 MB. They come over the Wi-Fi at home once, each part is checked against the SHA-256 that is built in, and they stay where they are when a new version of Jonemo comes (speech_place.h) */
#pragma once
#include <stdbool.h>
typedef enum { SPEECH_IDLE, SPEECH_LOOKS, SPEECH_AWAY, SPEECH_THERE, SPEECH_LOADS, SPEECH_FAILED } speech_state;   /* AWAY: not all of it is there */
typedef struct { volatile speech_state state; volatile int got, total; const char *volatile msg; } speech_get;
const speech_get *speech_now(void);
bool speech_there(void);                                    /* this version has found them whole before */
int speech_missing(void);                                   /* bytes, after a look */
bool speech_look(void);                                     /* is all of it there, byte for byte? A second or two, on a task of its own */
bool speech_load(void);                                     /* gets what is missing (newer.c lends its line), and looks once more */
bool speech_packed(void);                                   /* they came with Jonemo over the cable, and are still to be put in their places: no Wi-Fi for that */
void speech_unpack(volatile bool *stop);                    /* for newer.c: does it */
void speech_line(volatile bool *stop);                      /* for newer.c: on its task, with the Wi-Fi on */
void speech_no_line(const char *why);                       /* for newer.c: the Wi-Fi did not come */
