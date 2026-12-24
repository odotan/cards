/* qr_screen: draws a puck QR screen as the firmware lays it out (main/ui.c v0.0.10): the round 360x360 screen,
   the QR code drawn by the same rule as draw_qr_on (4 white modules round it), and every other thing on that
   screen as a solid light block where it sits (the line above, the button below, the light arc, the edge ring).
   Writes a PPM for a standard decoder to read.   qr_screen <px> <cx_offset_y> <text> <out.ppm> */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "qrcodegen.h"
static unsigned char img[360][360][3];
static void put(int x, int y, int r, int g, int b) { if (x >= 0 && x < 360 && y >= 0 && y < 360) { img[y][x][0] = r; img[y][x][1] = g; img[y][x][2] = b; } }
static void rect(int x0, int y0, int w, int h, int r, int g, int b) { for (int y = y0; y < y0 + h; y++) for (int x = x0; x < x0 + w; x++) put(x, y, r, g, b); }
int main(int c, char **v) {
    int px = atoi(v[1]), dy = atoi(v[2]); const char *t = v[3];
    static uint8_t tmp[qrcodegen_BUFFER_LEN_MAX], qr[qrcodegen_BUFFER_LEN_MAX];
    for (int y = 0; y < 360; y++) for (int x = 0; x < 360; x++) put(x, y, 0x1C, 0x28, 0x40);          /* navy */
    for (int a = 0; a < 3600; a++) for (int r = 172; r <= 176; r++) {                                      /* edge ring */
        double an = a * M_PI / 1800; put(180 + (int)lround(r * cos(an)), 180 + (int)lround(r * sin(an)), 0x33, 0x40, 0x5C); }
    for (int a = 1500; a <= 2100; a++) for (int r = 157; r <= 165; r++) {                                 /* light arc, left */
        double an = a * M_PI / 1800; put(180 + (int)lround(r * cos(an)), 180 + (int)lround(r * sin(an)), 0xC8, 0xD3, 0xEA); }
    int x0 = 180 - px / 2, y0 = 180 - px / 2 + dy;
    rect(x0, y0, px, px, 255, 255, 255);
    if (!qrcodegen_encodeText(t, tmp, qr, qrcodegen_Ecc_LOW, 1, 14, qrcodegen_Mask_AUTO, true) || qrcodegen_getSize(qr) > 17 + 4 * 14) { fprintf(stderr, "too long\n"); return 1; }
    int n = qrcodegen_getSize(qr), cell = px / (n + 8), off = (px - cell * n) / 2;
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(qr, x, y)) rect(x0 + off + x * cell, y0 + off + y * cell, cell, cell, 0x1C, 0x28, 0x40);
    if (px == 254) { rect(85, 29, 190, 18, 0xC8, 0xD3, 0xEA); rect(130, 313, 100, 34, 0xC8, 0xD3, 0xEA); }   /* line above, button below */
    else { rect(90, 28, 180, 40, 0xC8, 0xD3, 0xEA); rect(70, 284, 220, 16, 0xC8, 0xD3, 0xEA); rect(130, 312, 100, 34, 0xC8, 0xD3, 0xEA); }
    for (int y = 0; y < 360; y++) for (int x = 0; x < 360; x++) if ((x - 180) * (x - 180) + (y - 180) * (y - 180) > 180 * 180) put(x, y, 0, 0, 0);   /* round glass */
    fprintf(stderr, "version %d, %d modules, %d px each, quiet zone %d px = %.1f modules\n", (n - 17) / 4, n, cell, off, (double)off / cell);
    FILE *f = fopen(v[4], "wb"); fprintf(f, "P6\n360 360\n255\n"); fwrite(img, 1, sizeof img, f); fclose(f);
    return 0;
}
