/* hear.h: what is said into the puck's microphone, as words, while it is said. One task takes the sound in, another, the lowest on the second core, reads it (components/ears) again and again as it grows, piece by piece from pause to pause.
   Nothing of it leaves this memory, and all of it is wiped at the end */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef enum { HEAR_OFF, HEAR_LISTENS, HEAR_ENDS, HEAR_NO_MIC, HEAR_NO_MEMORY, HEAR_NO_FILES } hear_state;   /* ENDS: the microphone is closed, the last words are still being read; the last three: it did not work */
bool hear_start(int mic, const char *const *only, int only_n);   /* mic: 1 or 2, boardver.h. only: the words that can have been said, small letters in the order of strcmp; NULL: any. They have to stay. false: hear_now() says why */
void hear_enough(void);                                     /* the speaking is over: what was said is read to its end, then it is OFF */
void hear_drop(void);                                       /* over at once, and what isn't sure yet is lost */
typedef struct { char word[24], like[3][24]; int n; } hear_word;   /* a word that is done with, and others that sound like it, the likeliest first */
bool hear_alike(hear_word *o);                              /* the next of those words, after hear_take; false: there is none */
hear_state hear_now(void);
/* The words that came to stay since the last time, and all of those behind them that may still change. false: nothing new */
bool hear_take(char *sure, size_t sure_n, char *unsure, size_t unsure_n);
void hear_close(void);                                      /* once it is OFF and its last words were taken: wipes and gives back its memory */
int hear_string(int16_t *out);                              /* the newest sound as a string (string_wave.h); answers how many pieces there were so far */
/* How long the reading took, the last time: looks at what was said, how long one took on average and at most, how old what is not shown yet gets, how many of a hundred parts went into the sound, the model and the words, and were done by the other core, how much of the model lay in the quicker memory, how fast the flash was read when it was brought there, what the model takes for 80 ms of sound, how many of the two quick memories lay in the chip's own, and how much of that was left */
typedef struct { int looks, look_ms, most_ms, behind_ms, behind_most_ms, sound, model, words, helped, near_kb, flash_mb_s, frame_ms, fast, inside_kb; } hear_times;
hear_times hear_measured(void);                             /* of the last time that somebody spoke, also over a restart */
bool hear_fell(void);                                       /* asked once at the start: did the puck stop while both cores were reading? */
void hear_single(bool on);                                  /* from the next time on only the second core reads */
/* The same sound every time, with no microphone, to see how quick the reading is: ms for one second of it and for three, by one core, by both, and by both while the page draws. hear_checked answers which it is at, HEAR_CHECKS when it is over; then hear_close */
#define HEAR_CHECKS 3
typedef struct { int ms[HEAR_CHECKS][2], near_kb, flash_mb_s, fast, lines; } hear_check_ms;   /* lines: so many wires the flash is read over, 4 at best */
bool hear_check(void);
int hear_checked(hear_check_ms *c);
#define HEAR_QUIET_S 60                                     /* after so long without a word it is over by itself */
