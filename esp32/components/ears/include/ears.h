/* ears.h: writes down English speech. An engine of our own for the Conformer-CTC model oido_v2a.tnm and its small language model oido_v2.tlm, small and fast enough to run beside Jonemo's screens.
   Written from the description of the files (README.md) and from the published papers named there. It asks for no memory by itself and knows nothing of the chip but its vector instructions (ears_math.c) */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define EARS_HZ 16000
#define EARS_MOST_S 12                                      /* so long is one piece at most: a longer speech is cut at its pauses */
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
/* What was said, from the beginning of this piece to n: asked again with more of the same sound, it does only a part of the work again.
   In small letters with spaces between the words. go: asked now and then with how far it is, 0 to 1; false stops it. -1: stopped or too long; else the letters */
int ears_hear(ears *e, const int16_t *pcm, int n, char *text, size_t cap, bool (*go)(float part, void *arg), void *arg);
