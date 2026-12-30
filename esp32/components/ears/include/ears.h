/* ears.h: writes down English speech. An engine of our own for the Conformer-CTC model oido_v2a.tnm and its small language model oido_v2.tlm, small and fast enough to run beside Jonemo's screens.
   Written from the description of the files (README.md) and from the published papers named there. It asks for no memory by itself and knows nothing of the chip but its vector instructions (ears_math.c) */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define EARS_HZ 16000
#define EARS_MOST (640 * 160)                               /* so many numbers there is room for, 6.4 seconds: a longer speech slides on */
#define EARS_FAST 11264                                     /* bytes of quick memory it wants for itself, on a multiple of 16 */
typedef struct ears ears;
size_t ears_room(void);                                     /* bytes of ordinary memory it wants, on a multiple of 16 */
/* model, lm: the two files as they are, each on a multiple of 16; lm may be NULL. NULL: not these files */
ears *ears_open(const uint8_t *model, size_t model_n, const uint8_t *lm, size_t lm_n, void *room, void *fast);
/* From now on only these words can have been said: without the language model, and always whole words. room: words_room() bytes, that stay. l NULL: any words again */
typedef struct { const char *const *word; int n; } word_list;   /* small letters, sorted as strcmp does */
size_t words_room(void);
void ears_only(ears *e, const word_list *l, void *room);
/* A new piece of speech begins. Its numbers are taken times gain: the loudest of it should come to about 14,000 */
void ears_new(ears *e, float gain);
void ears_gain(ears *e, float gain);                       /* from here on, in the same piece */
/* What was said, from the beginning of this piece to n: asked again with more of the same sound, it works out only what is new and the second before it, which can still change.
   In small letters with spaces between the words. go: asked now and then with how far it is, 0 to 1; false stops it, and then the piece has to begin anew. -1: stopped or too long; else the letters */
int ears_hear(ears *e, const int16_t *pcm, int n, char *text, size_t cap, bool (*go)(float part, void *arg), void *arg);
/* The last second of what ears_hear says is a quick guess, without the language model, since it is worked out again anyway. When nothing more comes: the same text with it, right after an ears_hear. -1: there is nothing to do, that text stays */
int ears_settle(ears *e, char *text, size_t cap);
/* Makes room when a piece gets too long: answers how many numbers at its start are done with and have to go from pcm, 0 if there are too few yet. text: the words that were in them; from now on ears_hear says only those behind them */
int ears_slide(ears *e, char *text, size_t cap);
int ears_did(const ears *e);                                /* how many frames of 80 ms the last ears_hear worked out */
/* The weights are read from where they are at each look. If that is the flash: as many as fit into room, on a multiple of 16, are copied there and read from there; answers how many bytes that were */
size_t ears_near(ears *e, void *room, size_t n);
void ears_ready(ears *e);                                   /* what has to be worked out once; without it the first ears_hear does */
/* Somebody on another core can help while ears_hear is at work: ears_help does one small part of it, a millisecond or less, and answers false when there was none. He should not be held up in the middle of one, since ears_hear waits for him.
   fast: EARS_FAST bytes for him; NULL: nobody helps any more */
void ears_shared(ears *e, void *fast);
bool ears_help(ears *e);
float ears_helped(const ears *e);                           /* how much of the last ears_hear he did, 0 to 1 */
