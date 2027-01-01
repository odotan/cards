#pragma once
/* lang.c: every text of the device in the language that was chosen. The English text is its own key, as in the web app's lang/: one that a language hasn't got stays English.
   The texts are in core/lang_data.h, made by tools/lang_data.mjs from lang/. */
#include <stdbool.h>
#include <stdint.h>
#define LT(s) lang_text(s)
const char *lang_text(const char *en) __attribute__((format_arg(1)));   /* NULL stays NULL. What it answers stays where it is as long as the device is on */
int lang_now(void), lang_count(void);                       /* 0 is English */
bool lang_take(int k);                                       /* false: there is no memory for it now, and the one before stays */
const char *lang_code(int k), *lang_name(int k), *lang_choose(int k);   /* two letters; its own name; the word Choose in it */
uint32_t lang_letter(const char **t);                        /* the next letter of a text, 0 at its end */
void lang_caps(char *t);                                     /* in capitals, where it stands: no letter takes more room so */
bool lang_unpack(const uint8_t *pack, uint32_t small, void *to, uint32_t size);   /* deflated, whole */
bool lang_right(void);                                       /* the language now runs from right to left */
int lang_of(const char *code);                               /* 0 for one that isn't there */
