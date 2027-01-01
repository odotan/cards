/* one_line.h: what stays together where a line breaks. A date, a time of day and a number with its unit are written with NB between their parts: it looks like a space, and no line ends there. */
#pragma once
#define NB "\u00a0"
/* The letters that LVGL's own fonts lack, for a language of core/lang.h: there from then on. false: no memory for them now */
#include <stdbool.h>
bool letters_for(int lang);
