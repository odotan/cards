/* ears_words.h: the search of ears.c where only words of a list can have been said */
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "ears.h"
void words_start(void *room);
void words_frame(void *room, const word_list *l, const float *x, int pieces, const uint8_t *const *piece);   /* x: how each piece stands in this frame, the last one is "nothing"; piece: its length and then its letters, one that begins a word with a space first */
int words_end(void *room, const word_list *l, char *text, size_t cap);   /* the words, a space between them */
