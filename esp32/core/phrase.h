/* phrase.h - from any words to the seed, exactly as the web app does it: the same clean-up of the text, then
   PBKDF2-SHA256 with 200,000 rounds and the salt "hiu-phrase-v1". Nothing here may ever change: wallets rest on it. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define PHRASE_ROUNDS 200000
/* The app's clean-up of a phrase before it becomes a seed (case not kept, punctuation kept): lower case,
   every run of spaces and line breaks one space, none at the ends. Returns the length. */
size_t phrase_normalise(const char *in, char *out, size_t cap);
/* The 32 bytes of the slow stretch, in steps so a screen can show progress: begin, then call step until it
   returns true (each step does some rounds and gives the percent done), then the result is in out. */
typedef struct { uint8_t ctx[256]; uint32_t done; } phrase_stretch;
void phrase_stretch_begin(phrase_stretch *s, const char *normalised);
bool phrase_stretch_step(phrase_stretch *s, uint32_t rounds, int *percent, uint8_t out[32]);
/* The whole step, text to seed words: entropy bytes for the length, then BIP-39 words. */
bool phrase_seed_words(const char *text, int words, char *out, size_t cap);
