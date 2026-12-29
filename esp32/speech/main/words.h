/* words.h: what was said, when only the words of a list can have been said. The recognizer says for every 80 ms how likely each of its 1,024 pieces of words is; this finds the
   most likely row of whole words from the list. */
#pragma once
#include <stdint.h>
typedef struct { const char *const *word; int n; } word_list;           /* sorted by strcmp, small letters */
/* logits: frames rows of pieces + 1 numbers, the last one is "nothing". piece, len: the pieces' letters; one that begins a word begins with a space. Answers how many words, their numbers in out; -1: no memory */
int words_find(const word_list *l, const float *logits, int frames, int pieces, const char *const *piece, const uint8_t *len, int16_t *out, int max, void *(*get)(unsigned), void (*give)(void *));
