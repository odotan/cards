/* top_area.h: the area at the top of the glass, one part wherever there is one (shared/styles.js top_area): the lower end of a big circle that lies on the page, its edge rounded, its shadow on the page.
   As topArc() in js/circle.js */
#pragma once
#include <stdint.h>
#include "dome.h"
typedef struct { float cx, cy, far, low; int strength; uint16_t own; dome_rim rim; } top_area;
void top_area_set(top_area *q, float low, float side, uint32_t c, uint32_t page, int strength);   /* low: the row of its lowest point; side: how far beside the middle that is; c, page: its color and the page's; strength: the glass's, 0 for a flat look */
void top_area_row(const top_area *q, uint16_t *px, int x1, int x2, int y, const uint16_t *line);   /* its part of row y; px: the row's dot 0; line: what stands on it there, or NULL for its one color */
void top_area_rows(const top_area *q, uint16_t *px, int stride, int x1, int y1, int x2, int y2);   /* px: the dot x1, y1 */
int top_area_ends(float low);                              /* the first row with nothing of it, its shadow counted */
float top_area_edge(float low);                             /* how much of the shade at its edge is left so far down: all the way down it is the glass's own that shows */
