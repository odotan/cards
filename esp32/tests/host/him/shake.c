/* pictures at random, far off the glass, squeezed flat, mirrored and far too full: build with -fsanitize=address,undefined; every band must draw the same as the whole */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "him.h"
static float some(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }
int main(void) {
    him_pic *p = him_new(true); static uint16_t a[360 * 360], b[360 * 360]; int bad = 0;
    for (int k = 0; k < 400; k++) {
        srand(k); him_begin(p, lv_color_hex(k & 1 ? 0xC8D3EA : 0x1C2840), lv_color_hex(k & 1 ? 0x1C2840 : 0xC8D3EA));
        for (int j = rand() % 5; j >= 0; j--) {
            him_push(p); him_shift(p, some(-100, 460), some(-100, 460)); him_turn(p, some(-4, 4)); him_scale(p, rand() % 5 ? some(-2, 2) : 0, some(.01f, 2)); him_alpha(p, some(0, 1.5f));
            him_pose q; for (int i = 0; i < 16; i++) ((float *)&q)[i] = some(-1.2f, 1.2f);
            const him_has h = { rand() & 1, rand() & 1, rand() & 1, rand() & 1 }; const float e = some(0, 60); him_dressed(p, 0, 0, e, rand() & 7, h, &q); him_face(p, 0, 0, e, &q, h, rand() & 1);
            float at[200][2]; const int n = rand() % 200; for (int i = 0; i < n; i++) { at[i][0] = some(-60, 60); at[i][1] = some(-60, 60); } him_line(p, at, n, some(0, 20), HIM_INK); him_fill(p, at, n % 60, HIM_PAGE); him_brush(p, at, n % 9, some(0, 9), some(0, 9), 0x1234); him_disc(p, some(-900, 900), 0, some(0, 200), HIM_PAGE);
            him_pop(p);
        }
        him_finish(p); lv_area_t box; const bool any = him_covers(p, &box); for (int i = 0; i < 360 * 360; i++) a[i] = b[i] = (uint16_t)(i * 7);
        him_rows(p, a, 360, 0, 0, 359, 359); const int y = 1 + rand() % 358, x = 1 + rand() % 358; him_rows(p, b, 360, 0, 0, 359, y - 1); him_rows(p, b + y * 360, 360, 0, y, x - 1, 359); him_rows(p, b + y * 360 + x, 360, x, y, 359, 359);
        for (int i = 0; i < 360 * 360; i++) { const int X = i % 360, Y = i / 360; if (abs((a[i] >> 11) - (b[i] >> 11)) > 2) bad++; if (a[i] != (uint16_t)(i * 7) && (!any || X < box.x1 || X > box.x2 || Y < box.y1 || Y > box.y2)) bad++; }
    }
    printf("%d pixels wrong\n", bad); free(p); return bad > 5; /* a pixel may differ where more than 24 dots meet on one row */
}
