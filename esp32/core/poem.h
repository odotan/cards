/* poem.h - the rhyming poem that a new wallet can be made from in place of a story, as the web app makes it (js/poem.js), out of the same shared/poem.js.
   Two words of a poem can be in more than one of its lists, so it is not read back from its text as a story is: where its choices stand is kept beside the text, and is wiped with it. */
#pragma once
#include "story.h"
typedef struct { int n; uint16_t list[STORY_PLACES]; story_place place[STORY_PLACES]; } poem;   /* each choice: the list it is from, and where it stands; place.story: which of them it is */
/* A poem strong enough for this many seed words (12, 15, 18, 21 or 24). rnd gives 32 random bits. Writes it with two spaces between its lines; returns its bits, exactly the choices that were made, or a negative number if out is too small. */
double poem_make(int words, uint32_t (*rnd)(void), char *out, size_t cap, poem *p);
bool poem_names(const char *w);                          /* a word that names someone or something: a name, a thing, a place, one of them or many */
void poem_places(const poem *p, story *s);                  /* its choices, as story_read gives those of a story */
int poem_count(const poem *p, const story_place *at);        /* the words for a place, one after the other, as story_count and story_word */
bool poem_word(const poem *p, const char *text, const story_place *at, int k, char *out, size_t cap);
bool poem_put(poem *p, char *text, size_t cap, const story_place *at, const char *word);   /* another word there, with "a" or "an" before it */
