/* story.h - the story that a new wallet is made from, as the web app makes it (js/story.js), out of the same shared/story.js.
   A story is only its text: which choice a word is, and what else can stand there, is read back from it, so nothing about it is kept anywhere else. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define STORY_MOST 2                                        /* 24 seed words take two, one after the other */
#define STORY_PLACES 96                                     /* a poem for 24 seed words has up to about seventy */
typedef struct { uint16_t at, len; uint8_t story, choice; } story_place;   /* where in the text a choice stands */
typedef struct { int n, places; uint16_t pick[STORY_MOST][24]; story_place place[STORY_PLACES]; } story;
/* A story strong enough for this many seed words (12, 15, 18, 21 or 24). rnd gives 32 random bits. Writes it with two spaces between its sentences, as the app does;
   returns its bits, exactly the choices that were made, or a negative number if out is too small. */
double story_make(int words, uint32_t (*rnd)(void), char *out, size_t cap);
bool story_read(const char *text, story *s);                /* false when the text is not a story of ours, word for word */
const story_place *story_at(const story *s, int at);        /* the choice that the letter at stands in, NULL when it is none */
/* The words for the place p, one after the other: k from 0 up to story_count(p). Writes one as it would stand there; false for a word that the story already has in another place */
int story_count(const story_place *p);
bool story_names(const char *w);                         /* a word that names someone or something: a name, a thing, a place, one of them or many */
bool story_word(const story *s, const story_place *p, int k, char *out, size_t cap);
bool story_put(char *text, size_t cap, const story_place *p, const char *word);   /* another word there, and wherever the story says it again, with "a" or "an", she or he */
