/* poem.h - the app's rhyming poem generator and its phrase-to-seed step, for the puck.
   The poem is random. What must match the app exactly is the step from a poem's text to the seed:
   the same clean-up of the text, then PBKDF2-SHA256 with 200,000 rounds and the salt "hiu-phrase-v1". */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef struct { const char *const *w; int n; const uint8_t *bip; } poem_list;   /* bip: BIP-39 words in each entry */
typedef struct { const char *name; char sex; poem_list rhymes; } poem_name_rhyme;
extern const poem_list P_ANIMALS, P_POEM_INTROS, P_POEM_VERBS, P_SHE_NAMES, P_HE_NAMES, P_POEM_STARTS,
    P_POEM_JOINERS, P_POEM_FEELINGS, P_POEM_COLORS, P_RELATIVES;
extern const poem_list P_RHYME_FAMILIES[]; extern const int P_RHYME_FAMILY_COUNT;
extern const poem_name_rhyme P_NAME_RHYMES[]; extern const int P_NAME_RHYME_COUNT;
/* v1.0.334: the big lists. bip marks an entry made from a BIP-39 word (left out, as the app's default does). */
extern const poem_list P_POEM_DESCRIBE, P_POEM_SIMPLE_COLORS, P_POEM_ACTIONS;
extern const poem_list P_THINGS[]; extern const int P_THINGS_COUNT;

#define POEM_ROUNDS 200000
/* A poem strong enough for this many seed words (12, 15, 18, 21 or 24), with no BIP-39 word in it (the
   app's default). rnd gives 32 random bits. Writes the text with its capitals and its double-space gaps
   between lines, as the app shows it; returns its bits, or a negative number if out is too small. */
double poem_make(int words, uint32_t (*rnd)(void), char *out, size_t cap);
/* The app's clean-up of a phrase before it becomes a seed (case not kept, punctuation kept): lower case,
   every run of spaces and line breaks one space, none at the ends. Returns the length. */
size_t phrase_normalise(const char *in, char *out, size_t cap);
size_t phrase_normalise_with(const char *in, char *out, size_t cap, bool ignore_caps, bool ignore_punct);
extern bool phrase_ignore_caps, phrase_ignore_punct;   /* the two cleanup settings, both on by default */
/* The 32 bytes of the slow stretch, in steps so a screen can show progress: begin, then call step until it
   returns true (each step does some rounds and gives the percent done), then the result is in out. */
typedef struct { uint8_t ctx[256]; uint32_t done; } phrase_stretch;
void phrase_stretch_begin(phrase_stretch *s, const char *normalised);
bool phrase_stretch_step(phrase_stretch *s, uint32_t rounds, int *percent, uint8_t out[32]);
/* The whole step, poem text to seed words: entropy bytes for the length, then BIP-39 words. */
bool phrase_seed_words(const char *text, int words, char *out, size_t cap);
