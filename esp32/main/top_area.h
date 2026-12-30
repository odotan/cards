/* top_area.h: the area at the top of the glass, one part wherever there is one (shared/styles.js top_area): the lower end of a big circle that lies on the page, its edge rounded, its shadow on the page.
   As topArc() in js/circle.js */
#pragma once
#include <stdint.h>
void top_area_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, float low, uint32_t c, uint32_t page, int strength);   /* px: the dot x1, y1; low: the row of its lowest point; c, page: its color and the page's; strength: the glass's, 0 for a flat look */
int top_area_ends(float low);                              /* the first row with nothing of it, its shadow counted */
