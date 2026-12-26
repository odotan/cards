/* puck poses.txt out.rgb: main/him.c draws them, in two bands as the two cores do */
#include <stdio.h>
#include <stdlib.h>
#include "him.h"
int main(int n, char **v) {
    FILE *f = fopen(v[1], "r"), *o = fopen(v[2], "wb"); him_pic *p = him_new(true); static uint16_t px[360 * 360]; char name[40]; unsigned ink, page, face, on; int edge; float cx, ey, e, turn, alpha; him_pose q; (void)n;
    while (fscanf(f, "%39s %x %x %u %u %d %f %f %f %f %f", name, &ink, &page, &face, &on, &edge, &cx, &ey, &e, &turn, &alpha) == 11) {
        for (int i = 0; i < 16; i++) if (fscanf(f, "%f", (float *)&q + i) != 1) return 1;
        const him_has h = { face & 1, face & 2, face & 4, face & 8 }; him_begin(p, lv_color_hex(ink), lv_color_hex(page)); him_alpha(p, alpha); him_shift(p, cx, ey); him_turn(p, turn); him_shift(p, -cx, -ey);
        if (on) him_dressed(p, cx, ey, e, on, h, &q);
        him_face(p, cx, ey, e, &q, h, edge); him_finish(p);
        const uint16_t bg = lv_color_to_u16(lv_color_hex(page)); for (int i = 0; i < 360 * 360; i++) px[i] = bg;
        him_rows(p, px, 360, 0, 0, 359, 150); him_rows(p, px + 151 * 360, 360, 0, 151, 200, 359); him_rows(p, px + 151 * 360 + 201, 360, 201, 151, 359, 359);
        for (int i = 0; i < 360 * 360; i++) { const unsigned c = px[i], r = c >> 11, g = c >> 5 & 63, b = c & 31; fputc(r << 3 | r >> 2, o); fputc(g << 2 | g >> 4, o); fputc(b << 3 | b >> 2, o); }
    }
    fclose(o); return 0;
}
