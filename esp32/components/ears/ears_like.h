/* ears_like.h: which words of the English list sound most like what was heard. The list (english.words, tools/english_words.mjs) is a net of letters: words that begin alike or end alike share them */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "ears.h"
enum { LIKE_TOP = 14 };                                      /* so many pieces of a frame are looked at */
typedef struct { uint16_t piece[LIKE_TOP]; uint8_t n, p[LIKE_TOP], blank; } like_frame;   /* the likeliest pieces and "nothing"; how unlikely, in tenths of its logarithm */
#define LIKE_FAR 25.5f                                       /* as unlikely as it can be told */
bool like_list(const uint8_t *list, size_t n);               /* whether this is such a list */
bool like_word(const uint8_t *list, const char *w);          /* it is in the list; behind any word also 's */
/* The words of the list for these frames, the likeliest first, no more than most, without "but". p: how likely each is. Answers how many. room: like_room() bytes */
size_t like_room(void);
int like_find(const uint8_t *list, const like_frame *f, int frames, const uint8_t *const *piece, const char *but, char (*w)[EARS_WORD], float *p, int most, void *room);
/* Where each of n pieces was said: the frame it begins at, in to; p: how likely all of it is in each frame, NULL: nobody asks */
void like_places(const like_frame *f, int frames, const int16_t *piece, int n, int16_t *to, void *room);
float like_row(const like_frame *f, int frames, const int16_t *piece, int n);   /* how likely these pieces are for these frames */
