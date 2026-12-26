/* dc.c: Display > Dome never touches a code, and what is written stays easy to read: every coin's address screen, at 1 to 3 against Off.
   Contrast (WCAG): each pixel of full ink against what differs from it most within 3 pixels. */
#include "pvh.c"
static int bad; static uint16_t off[360 * 360];
static float lum(uint16_t c) { float v[3] = { (c >> 11) / 31.0f, (c >> 5 & 63) / 63.0f, (c & 31) / 31.0f }; for (int i = 0; i < 3; i++) v[i] = v[i] <= 0.04045f ? v[i] / 12.92f : powf((v[i] + 0.055f) / 1.055f, 2.4f); return 0.2126f * v[0] + 0.7152f * v[1] + 0.0722f * v[2]; }
static float con(uint16_t a, uint16_t b) { float x = lum(a), y = lum(b); return x > y ? (x + 0.05f) / (y + 0.05f) : (y + 0.05f) / (x + 0.05f); }
static float least(uint16_t ink, int x0, int x1, int y0, int y1) {
    float m = 99; for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) { if (off[y * 360 + x] != ink) continue; float far = 0; int at = -1; for (int j = -3; j <= 3; j++) for (int i = -3; i <= 3; i++) { int p = (y + j) * 360 + x + i; const float c = con(ink, off[p]); if (c > far) { far = c; at = p; } } m = fminf(m, con(fb[y * 360 + x], fb[at])); } return m;
}
int main(void) { start(); float text[4] = { 99, 99, 99, 99 }, arc[4] = { 99, 99, 99, 99 };
    for (int c = 0; c < AC_COUNT; c++) { set_dome = 0; scr_bg = scr_ink = 0; screen_addresses(NULL); run(600); menu_arg = c; screen_address(NULL); run(2500); lv_obj_invalidate(lv_screen_active()); run(60); memcpy(off, fb, sizeof fb);
        const uint16_t bg = lv_color_to_u16(lv_color_hex(COIN_ADDRESS[c][0])), ink = lv_color_to_u16(lv_color_hex(COIN_ADDRESS[c][1])); const uint16_t ab = lv_color_to_u16(lv_obj_get_style_bg_color(mm[1].b, 0)); const uint16_t ai = lv_color_to_u16(arc_said.ink);
        for (int k = 0; k < 4; k++) { set_dome = k; dome_now(lv_screen_active()); lv_obj_invalidate(lv_screen_active()); run(60); int hit = 0; const int S = STY_ADR_CODE_BOTTOM - STY_ADR_CODE_TOP;
            for (int y = LCD_R + STY_ADR_CODE_TOP; y < LCD_R + STY_ADR_CODE_BOTTOM; y++) for (int x = LCD_R - S / 2; x < LCD_R + S / 2; x++) hit += fb[y * 360 + x] != off[y * 360 + x];
            if (hit) { bad++; printf("BAD coin %d at %d: %d pixels of the code changed\n", c, k, hit); }
            text[k] = fminf(text[k], fminf(least(ink, 40, 320, (int)(LCD_R + STY_ADDRESS_CODE_Y * LCD_R) - 10, (int)(LCD_R + STY_ADDRESS_CODE_Y * LCD_R) + 8), least(ink, 40, 320, (int)(LCD_R + STY_ADDRESS_CODE_Y * LCD_R) + 8, (int)(LCD_R + (STY_ADDRESS_CODE_Y + 1.6f * STY_ADDRESS_CODE_GAP) * LCD_R)))); const float q = least(ai, 104, 256, 318, 352); if (getenv("EACH")) printf("%s %d: %.1f%s", k ? "" : APP_COINS[c].id, k, q, k == 3 ? "\n" : "  "); arc[k] = fminf(arc[k], q); }
    }
    for (int k = 0; k < 4; k++) { printf("dome %d: least contrast, address %.1f to 1, name in the arc %.1f to 1\n", k, text[k], arc[k]); if (text[k] < 0.8f * text[0] || arc[k] < 0.65f * arc[0]) bad++; }
    printf("%d bad\n", bad); return 0; }
