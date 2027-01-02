#pragma once
#include "lvgl.h"
/* dials.c: the one place where a number of many digits is set, each digit a dial of its own, as on a combination lock. The amount on Send is the first. How it looks and moves is the same as the web app's js/number-dials.js: each digit
   is a low drum, and all of them stand side by side on one wheel, with the dot between the ones and the first digit after it. Sizes: shared/styles.js dials, carousel tight and strip */
lv_obj_t *dials_make(lv_obj_t *page, int before, int after, const char *unit, const char *text, void (*set)(const char *text));   /* so many digits on each side of the dot; unit must stay in place; set: each time it changes, "" for 0 */
void dials_zero(void);                                       /* all of them turn back to 0 */
const char *dials_text(void);                                /* without the zeros that say nothing; "" for 0 */
