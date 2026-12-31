/* alike.h: the words that were spoken into a text, each with others that sound like it, for as long as that text is written. They never leave this memory, and they are wiped with the text */
#pragma once
#include "hear.h"
void alike_add(const hear_word *w);                         /* in the order they were spoken */
bool alike_any(void);
const char *alike_of(const char *text, int from, int to, int k);   /* the k-th other for the word from one letter to another, or NULL */
void alike_took(const char *text, int from, int to, int k);   /* that one stands there from now on: the word before it is one of the others */
void alike_wipe(void);
