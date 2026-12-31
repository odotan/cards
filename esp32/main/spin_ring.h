/* spin_ring.h: the wheel of Spin a seed as it looks. Its ring with the numbers, their pegs and its shade is one strip, drawn once, and each picture is that strip bent round the glass, turned by any angle and smeared by as far as it turned meanwhile:
   so its numbers turn with it, and once it flies nobody can read one. Sizes: shared/styles.js spin.look */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"
bool spin_ring_open(int n);                                  /* numbers 1 to n. false: there is no room for it */
void spin_ring_shut(void);
void spin_ring_draw(uint16_t *px, int stride, const lv_area_t *c, float ang, float smear, float lean, lv_color_t ink, lv_color_t page);   /* ang, smear: degrees; lean: of the pointer at the top, pushed by the pegs */
