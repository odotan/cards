/* ui.c - the puck's screens, version 1.2, written new from the screen map Ofir approved on 2026-12-25
   (https://claude.ai/artifact/MBJe7uQDk6EmxdPLnLtR3H). No 1.1 screen code is used.

   How it is built (Ofir 04:43: "rules-based interfaces and functions ... and style sheets"):
   - Every screen is a node in one table (the map). A node lists the marbles it shows and what each opens.
   - One marble component draws every marble screen: the same physics, sizes, colours, entrance and Back.
   - One way in: the pressed marble zooms to fill the screen, and the new screen is that marble's colours.
   - One way out: Back, pinned at the bottom centre, plays the same zoom backwards into the marble.
   - Looks come from core/styles_defaults.h (the app's shared/styles.js) and defaults from
     core/settings_defaults.h (shared/settings.js), so the puck and the app match.
   The words-to-seed math, sound transfer, storage and board drivers are kept from before (core/, main/). */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include "lvgl.h"
#include "src/misc/lv_anim_private.h"   /* the time an animation has run, for the pop path */
#ifndef LCD_W
#define LCD_W 360                                          /* board.h: the panel is 360 x 360 */
#define LCD_H 360
#endif
#include "display.h"
#include "boardver.h"
#include "click.h"
#include "seedstore.h"
#include "version.h"
#include "poem.h"
#include "bip39.h"
#include "sha2.h"
#include "esp_random.h"
#include "bootloader_random.h"
#include "esp_timer.h"
#include "memzero.h"
#include "coins.h"
#include "puck_wallet.h"
#include "libs/qrcode/qrcodegen.h"
#include "audio_rx.h"
#include "wheel.h"
#include "sdcard.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "settings_defaults.h"
#include "styles_defaults.h"
#include "ui.h"
#include "sdkconfig.h"
#if CONFIG_PUCK_DEV_UPDATE
#include "update.h"
#endif

#define CR (LCD_W / 2)                                     /* the round screen's radius: 180 */

/* ---------------- colours ----------------
   A palette is a list of pairs, each a light colour and its dark partner; the first pair is the base (Base light
   blue and Base blue by default, from the app's shared/settings.js). Every pair can be used two ways (Ofir 04:46):
   normal, light with dark writing, or inverse, dark with light writing. A marble screen mixes the two looks. */
#define PAL_MAX 12
static uint32_t pal[PAL_MAX][2] = { { SET_BASE_LIGHT, SET_BASE_DARK }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 },
    { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C }, { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E },
    { 0xF0E4D3, 0x2E3642 } };                              /* Base, Glacier, Burgundy, Lavender, Sage, Citrus, Indigo, Silver, Starlight */
static int pal_n = 9;
#define BASE_LIGHT pal[0][0]
#define BASE_DARK  pal[0][1]
typedef struct { uint32_t bg, ink; } look;                  /* a fill and its writing */
static look scr = { 0, 0 };                                 /* the screen shown now; set when it is opened */
static lv_color_t hx(uint32_t c) { return lv_color_hex(c); }
static float colour_dist(uint32_t a, uint32_t b) {          /* how unlike two colours look: the redmean distance */
    float r1 = (a >> 16) & 255, g1 = (a >> 8) & 255, b1 = a & 255, r2 = (b >> 16) & 255, g2 = (b >> 8) & 255, b2 = b & 255;
    float rm = (r1 + r2) / 2, dr = r1 - r2, dg = g1 - g2, db = b1 - b2;
    return sqrtf((2 + rm / 256) * dr * dr + 4 * dg * dg + (2 + (255 - rm) / 256) * db * db);
}
static bool is_light(uint32_t c) { return ((c >> 16 & 255) * 299 + (c >> 8 & 255) * 587 + (c & 255) * 114) / 1000 > 128; }
static float lin_c(uint32_t v) { float c = v / 255.0f; return c <= 0.03928f ? c / 12.92f : powf((c + 0.055f) / 1.055f, 2.4f); }
static float lum(uint32_t c) { return 0.2126f * lin_c(c >> 16 & 255) + 0.7152f * lin_c(c >> 8 & 255) + 0.0722f * lin_c(c & 255); }
static float contrast(uint32_t a, uint32_t b) { float x = lum(a), y = lum(b); if (x < y) { float t = x; x = y; y = t; } return (x + 0.05f) / (y + 0.05f); }
static lv_color_t mixc(uint32_t a, uint32_t b, uint8_t k) { return lv_color_mix(hx(a), hx(b), k); }   /* k/255 of a */

/* ---------------- the screen's page: a soft sheen, dithered so it shows no bands ---------------- */
static uint16_t sheen_px[4 * LCD_H];
static lv_image_dsc_t sheen_img;
static uint32_t sheen_for = 1;
static const void *sheen_tile(uint32_t c) {
    if (c != sheen_for) {
        lv_color_t t = lv_color_lighten(hx(c), 18), b = lv_color_darken(hx(c), is_light(c) ? 26 : 70);
        static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
        for (int y = 0; y < LCD_H; y++) {
            float f = y / (float)(LCD_H - 1);
            float rr = t.red + (b.red - t.red) * f, gg = t.green + (b.green - t.green) * f, bb = t.blue + (b.blue - t.blue) * f;
            for (int x = 0; x < 4; x++) {
                float d = (bayer[y & 3][x] + 0.5f) / 16.0f;
                int r5 = (int)(rr / 255 * 31 + d), g6 = (int)(gg / 255 * 63 + d), b5 = (int)(bb / 255 * 31 + d);
                sheen_px[y * 4 + x] = (uint16_t)(((r5 > 31 ? 31 : r5) << 11) | ((g6 > 63 ? 63 : g6) << 5) | (b5 > 31 ? 31 : b5));
            }
        }
        sheen_img.header.magic = LV_IMAGE_HEADER_MAGIC; sheen_img.header.cf = LV_COLOR_FORMAT_RGB565;
        sheen_img.header.w = 4; sheen_img.header.h = LCD_H; sheen_img.header.stride = 8;
        sheen_img.data = (const uint8_t *)sheen_px; sheen_img.data_size = sizeof sheen_px;
        sheen_for = c; lv_image_cache_drop(&sheen_img);
    }
    return &sheen_img;
}
static lv_obj_t *page_new(look l) {                        /* a new screen in these colours */
    scr = l;
    lv_obj_t *s = lv_obj_create(NULL);
    lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(s, hx(l.bg), 0);
    lv_obj_set_style_bg_image_src(s, sheen_tile(l.bg), 0); lv_obj_set_style_bg_image_tiled(s, true, 0);
    lv_obj_set_style_text_color(s, hx(l.ink), 0);
    lv_obj_set_style_pad_all(s, 0, 0);
    return s;
}
static lv_obj_t *text(lv_obj_t *p, const char *t, const lv_font_t *f, int w, lv_color_t c) {
    lv_obj_t *l = lv_label_create(p); lv_label_set_text(l, t);
    lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, c, 0);
    lv_obj_set_width(l, w); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE);
    return l;
}
#define QUIET(k) mixc(scr.ink, scr.bg, k)                   /* the screen's writing, a little into its colour */

/* ---------------- settings (shared names and defaults with the app) ---------------- */
static int set_caps, set_inertia, set_attract;
static void settings_read(void) {
    set_caps = setting_int("caps", SET_DEF_CAPS);
    set_inertia = setting_int("inertia", SET_DEF_INERTIA);
    set_attract = setting_int("attract", SET_DEF_ATTRACT);
    phrase_ignore_caps = setting_int("ignore_caps", SET_DEF_IGNORE_CAPS);      /* the shared names, short enough for NVS */
    phrase_ignore_punct = setting_int("ignore_punct", SET_DEF_IGNORE_PUNCT);
    if (set_inertia < 1 || set_inertia > 5) set_inertia = SET_DEF_INERTIA;
    if (set_attract < 1 || set_attract > 5) set_attract = SET_DEF_ATTRACT;
    int n = setting_int("pal_n", 0);                         /* a palette chosen in Settings > Colors */
    if (n >= 3 && n <= PAL_MAX) {
        pal_n = n;
        for (int i = 0; i < n; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", i); pal[i][0] = (uint32_t)setting_int(k, (int)pal[i][0]);
            snprintf(k, sizeof k, "pd%d", i); pal[i][1] = (uint32_t)setting_int(k, (int)pal[i][1]); }
    }
}

/* ---------------- the map: every screen is a node ---------------- */
struct node;
typedef struct { const char *label; const struct node *go; void (*act)(int arg); int arg; uint32_t bg, ink; const lv_image_dsc_t *logo; } item;   /* bg, ink: its own colours, as a coin's; logo above its word */
typedef struct node {
    const char *title;                                      /* shown at the top, in capitals as the app does */
    const char *foot;                                       /* a short line under it, or NULL */
    const item *items; int n;                               /* its marbles, the one most needed first; Back is added */
    void (*build)(lv_obj_t *s, const struct node *self);    /* a screen that is not marbles draws itself */
    bool row;                                               /* its marbles sit still in a row round Back, under what it shows */
    int row_y;                                              /* with row: a straight row at this height, Back in the middle */
    bool qr;                                                /* shows a QR code: drawn on a light look, see qr_look */
} node;
static bool node_back;                                      /* the screen being drawn is one gone back to */

/* where you are: the screens you came through, each with its colours and the marble pressed to leave it */
#define NAV_MAX 12
#define MM_MAX 14
typedef struct { const node *n; look l; int pressed; bool seen; float x[MM_MAX], y[MM_MAX]; } nav_entry;
static nav_entry nav[NAV_MAX];
static int nav_top = -1;
static void show_node(bool back);
static bool same_screen;                                    /* drawing the same screen again: see show_same */

/* ---------------- marbles ----------------
   Real gravity would be 77,000 px/s^2 (the screen is 45.7 mm across); they fall at a gentler pull, scaled by Attraction,
   so they drift together instead of snapping (Ofir on 1.2.8: "sticky, less attracted to each other"). Marbles bounce
   apart when they meet fast, lie still against each other when they meet slowly, settle, and stop; a touch beside them brakes them; a quick tap presses one; a drag carries
   it and lets it glide on with the feel of Inertia. */
/* Back is the Done dome (Ofir 05:44, yes 05:57): one big marble, 500 across, whose top shows at the bottom of the
   glass with a back arrow near its top edge (Ofir 06:13: an arrow, no word). It never moves; the other marbles fall onto it and rest
   and bounce on its curve. The typing ring keeps the small round Back in its row, where the letters run round the
   bottom of the glass. */
#define DOME_R 250                                          /* the dome, for Done and for Back: see dome_draw */
#define BACK_WORD LV_SYMBOL_LEFT                            /* an arrow alone, no word (Ofir 06:13) */
#define ROW_DX 120.0f                                       /* how far out from the middle marbles under a screen's words rest */
#define BACK_DOME_TOP 294                                   /* the dome's top edge, as Done on the leaf screens */
typedef struct {
    lv_obj_t *o, *l;
    float x, y, vx, vy, r;
    int32_t sx, sy, sd;                                     /* sd: its drawn width */
    float r_full;                                           /* from the opening: it grows to this */                                         /* where it is drawn: it moves only by whole steps, so a resting marble never shivers */
    look c;
    bool back, held, glide, pinned, dome, asleep;          /* asleep: it has come to rest and stays put until something moves near it */
    float px, py; uint8_t calm;                             /* where it was a frame ago, and for how many frames it has hardly moved */                  /* dome: Back, drawn as the big dome at the bottom */
    const item *it;
} ball;
static ball mm[MM_MAX];
static int mm_n;
static lv_obj_t *mm_scr;
static lv_timer_t *mm_timer;
static uint32_t mm_t_last, mm_t0;
static int mm_still;
static bool mm_brake;
static const float INERTIA_DRAG[5] = SET_INERTIA_DRAG, INERTIA_FRIC[5] = SET_INERTIA_FRICTION, ATTRACT[5] = SET_ATTRACT_SCALE;
static bool mm_place(ball *b) {                             /* true if it moved on the screen */
    float px = b->x - b->r, py = b->y - b->r;
    int32_t d = (int32_t)lrintf(2 * b->r);
    if (b->r_full > 0 && d != b->sd) {                       /* a ball from the opening, still growing into its marble */
        b->sd = d; lv_obj_set_size(b->o, d, d);
        if (b->l) lv_obj_set_style_opa(b->l, (lv_opa_t)LV_CLAMP(0, (int)(255 * (b->r / b->r_full - 0.8f) * 5), 255), 0);
        if (b->r >= b->r_full) b->r_full = 0;
        b->sx = (int32_t)lrintf(px); b->sy = (int32_t)lrintf(py); lv_obj_set_pos(b->o, b->sx, b->sy); return true;
    }
    if (b->o && fabsf(px - b->sx) < 0.8f && fabsf(py - b->sy) < 0.8f && !b->held) return false;
    b->sx = (int32_t)lrintf(px); b->sy = (int32_t)lrintf(py); lv_obj_set_pos(b->o, b->sx, b->sy); return true;
}
static void mm_step(float dt) {
    float g = STY_PULL * ATTRACT[set_attract - 1];
    float age = (lv_tick_get() - mm_t0) / 1000.0f;
    float damp = mm_brake ? 18 : age < 0.8f ? STY_DAMP : STY_DAMP + (age - 0.8f) * 5;   /* soft from the start, then they settle */
    for (int i = 0; i < mm_n; i++) {
        ball *b = &mm[i];
        if (b->r_full > b->r) { b->r = fminf(b->r_full, b->r + 140 * dt); }   /* a ball from the opening grows into its marble */
        if (b->back || b->held || b->pinned || b->asleep) continue;
        if (b->glide) {                                     /* thrown (1.1, Ofir 01:48): it slides on like an air-hockey puck, with no
                                                               pull, slowing as Display > Inertia says; then the pull brings it back
                                                               down like every other marble (Ofir 06:33: "gravity pulling it back") */
            float sp = sqrtf(b->vx * b->vx + b->vy * b->vy);
            float gx = b->x - CR, gy = b->y - CR, gd = sqrtf(gx * gx + gy * gy), glim = CR - 5 - b->r;
            if (gd > glim) {                                /* a hard throw may fly past the edge; a spring brings it back */
                b->vx -= gx / gd * (gd - glim) * 90.0f * dt; b->vy -= gy / gd * (gd - glim) * 90.0f * dt;
            }
            if (sp < 25 && gd <= glim) { b->glide = false; continue; }
            float k = 1.0f - INERTIA_DRAG[set_inertia - 1] * dt - INERTIA_FRIC[set_inertia - 1] * dt / fmaxf(sp, 1);
            if (k < 0) k = 0;
            b->vx *= k; b->vy *= k;
        } else {
            b->vy += g * dt;
            float k = expf(-damp * dt); b->vx *= k; b->vy *= k;
            if (age > 0.8f && fabsf(b->vx) + fabsf(b->vy) < STY_REST_BELOW) b->vx = b->vy = 0;   /* slow enough: it rests */
        }
        b->x += b->vx * dt; b->y += b->vy * dt;
    }
    for (int i = 0; i < mm_n; i++) {                        /* the glass */
        ball *b = &mm[i]; if (b->back || b->pinned || b->asleep || b->glide) continue;
        float dx = b->x - CR, dy = b->y - CR, d = sqrtf(dx * dx + dy * dy), lim = CR - 2 - b->r;
        if (d > lim && d > 0) {
            float nx = dx / d, ny = dy / d; b->x = CR + nx * lim; b->y = CR + ny * lim;
            float vn = b->vx * nx + b->vy * ny;
            if (vn > 0) { float e = vn > STY_BOUNCE_ABOVE ? 1.4f : 1.0f; b->vx -= e * vn * nx; b->vy -= e * vn * ny; }   /* a fast hit bounces a little; a slow one just stops */
        }
    }
    for (int i = 0; i < mm_n; i++) for (int j = i + 1; j < mm_n; j++) {   /* each other */
        ball *a = &mm[i], *b = &mm[j];
        float dx = b->x - a->x, dy = b->y - a->y, d = sqrtf(dx * dx + dy * dy), m = a->r + b->r + 2;
        if (d >= m || d <= 0.01f) continue;
        float nx = dx / d, ny = dy / d, over = m - d;
        float rv0 = (b->vx - a->vx) * nx + (b->vy - a->vy) * ny;
        if (a->asleep && (b->held || b->glide || rv0 < -60)) { a->asleep = false; a->calm = 0; }   /* a hit wakes a sleeping one */
        if (b->asleep && (a->held || a->glide || rv0 < -60)) { b->asleep = false; b->calm = 0; }
        bool fa = a->back || a->held || a->pinned || a->asleep, fb = b->back || b->held || b->pinned || b->asleep;
        if (fa && fb) {                                     /* two that hold still: they still never overlap (Ofir 06:18) */
            bool ha = a->back || a->held || a->pinned, hb = b->back || b->held || b->pinned;   /* hard: never pushed */
            if (ha && hb) continue;
            float ka = ha ? 0 : hb ? 1 : 0.5f, kb = 1 - ka;  /* a resting one makes way */
            a->x -= nx * over * ka; a->y -= ny * over * ka; b->x += nx * over * kb; b->y += ny * over * kb;
            if (!ha && a->asleep) { a->asleep = false; a->calm = 0; }   /* woken, it settles again where it was put */
            if (!hb && b->asleep) { b->asleep = false; b->calm = 0; }
            continue;
        }
        float wa = fa ? 0 : fb ? 1 : 0.5f, wb = 1 - wa;
        a->x -= nx * over * wa; a->y -= ny * over * wa; b->x += nx * over * wb; b->y += ny * over * wb;
        float rv = (b->vx - a->vx) * nx + (b->vy - a->vy) * ny;
        if (rv < 0) {
            float e = rv < -STY_BOUNCE_ABOVE ? 0.72f : 0;                 /* fast: they keep 0.72 of their closing speed (the app's); slow: they stick */
            float jj = -(1 + e) * rv;
            if (!fa) { a->vx -= jj * wa * nx; a->vy -= jj * wa * ny; }
            if (!fb) { b->vx += jj * wb * nx; b->vy += jj * wb * ny; }
            float tx = -ny, ty = nx, rt = (b->vx - a->vx) * tx + (b->vy - a->vy) * ty, ft = rt * STY_GRIP;   /* a little grip as they touch */
            if (!fa) { a->vx += ft * wa * tx; a->vy += ft * wa * ty; }
            if (!fb) { b->vx -= ft * wb * tx; b->vy -= ft * wb * ty; }
        }
    }
}
static void mm_settle_check(uint32_t ms) {                  /* a marble that has hardly moved for six frames goes to sleep where it is */
    for (int i = 0; i < mm_n; i++) { ball *b = &mm[i];
        if (b->back || b->pinned) continue;
        float m = fabsf(b->x - b->px) + fabsf(b->y - b->py); b->px = b->x; b->py = b->y;
        if (b->held || b->glide || m > 0.35f * ms / 16) { b->calm = 0; continue; }   /* under 22 px a second */
        if (++b->calm >= 6 && !b->asleep) { b->asleep = true; b->vx = b->vy = 0; }
    }
}
/* Back's rise gives the marbles a little push up (Ofir 06:33: "the back button rising from below should kind of kick
   them a little bit"), the lower ones most, so you see that they move and fall back. */
static void mm_go(void);
static void mm_kick(void) {
    for (int i = 0; i < mm_n; i++) { ball *b = &mm[i];
        if (b->back || b->pinned || b->held) continue;
        float low = LV_CLAMP(0.0f, (b->y - CR + 60) / 180.0f, 1.0f);
        b->asleep = false; b->calm = 0; b->vy -= 120 + 260 * low + (float)lv_rand(0, 60); b->vx += (float)lv_rand(0, 80) - 40;
    }
    mm_t0 = lv_tick_get(); mm_still = 0; mm_brake = false; mm_go();
}
static void mm_stop(void) { if (mm_timer) { lv_timer_delete(mm_timer); mm_timer = NULL; } }
static void mm_remember(void) {                             /* where they rest, for coming back */
    if (nav_top < 0 || !mm_n) return;
    nav[nav_top].seen = true;
    for (int i = 0; i < mm_n && i < MM_MAX; i++) { nav[nav_top].x[i] = mm[i].x; nav[nav_top].y[i] = mm[i].y; }
}
static void mm_tick(lv_timer_t *t) {
    uint32_t ms = lv_tick_elaps(mm_t_last); mm_t_last = lv_tick_get();
    if (ms < 16) ms = 16;
    if (ms > 50) ms = 50;
    bool stirring = false; for (int i = 0; i < mm_n; i++) stirring |= mm[i].held || mm[i].glide;
    if (stirring) for (int i = 0; i < mm_n; i++) if (mm[i].asleep) { mm[i].asleep = false; mm[i].calm = 0; }   /* while one is moved, the rest
                                                               feel the pull too, so none is left hanging where another was */
    for (int k = 0; k < 12; k++) mm_step(ms / 12000.0f);
    mm_settle_check(ms);
    bool moved = false, busy = false;
    for (int i = 0; i < mm_n; i++) { moved |= mm_place(&mm[i]); busy |= mm[i].held || mm[i].glide; }
    mm_still = moved ? 0 : mm_still + 1;                     /* still on the screen, frame after frame */
    if (!busy && (mm_still > 12 || lv_tick_elaps(mm_t0) > 4500)) { mm_stop(); mm_remember(); }
}
static void mm_go(void) { mm_t_last = lv_tick_get(); if (!mm_timer) mm_timer = lv_timer_create(mm_tick, 16, NULL); }
static void mm_wake(void) { mm_t0 = lv_tick_get(); mm_still = 0; mm_brake = false; for (int i = 0; i < mm_n; i++) { mm[i].asleep = false; mm[i].calm = 0; } mm_go(); }

/* sizes: the marble most needed is biggest; together they fill about a third of the circle; none bigger than the
   style's cap (Ofir 03:53); Back is always the style's size */
static const uint8_t SIZES[7][7] = { { 60 }, { 60, 44 }, { 56, 42, 34 }, { 54, 40, 34, 28 }, { 52, 38, 32, 28, 25 },
    { 50, 36, 31, 27, 24, 22 }, { 48, 35, 30, 27, 24, 22, 20 } };
static int size_of(int n, int i) { return n <= 7 ? SIZES[n - 1][i] : 26; }   /* past seven: all alike, as 1.1 */
static const lv_font_t *font_px(float px) {               /* the puck's nearest size at or under px, 12 at least */
    return px >= 27 ? &lv_font_montserrat_28 : px >= 19.5f ? &lv_font_montserrat_20 : px >= 15.5f ? &lv_font_montserrat_16 : px >= 13.5f ? &lv_font_montserrat_14 : &lv_font_montserrat_12;
}
static int longest_word(const char *t, const lv_font_t *f) {
    int longest = 0; char w[40];
    while (*t) { int k = 0; while (t[k] && t[k] != ' ' && t[k] != '\n' && k < 39) k++; memcpy(w, t, (size_t)k); w[k] = 0;
        lv_point_t sz; lv_text_get_size(&sz, w, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); if (sz.x > longest) longest = sz.x;
        t += k; while (*t == ' ' || *t == '\n') t++; }
    return longest;
}
/* colours (styles.js marble.looks): the biggest marble takes the look that stands out most from the screen, light on
   a dark screen and dark on a light one, and the rest alternate, biggest first (Ofir 04:46: mix the two looks).
   Each takes the next palette colour that looks unlike the screen and every marble already there. */
static look used[MM_MAX + 1]; static int n_used;
static bool unused(look c) { for (int u = 0; u < n_used; u++) if (colour_dist(c.bg, used[u].bg) < STY_COLOUR_SAME) return false; return true; }
static look pick_look(int i) {
    bool inv = is_light(scr.bg) ^ ((i & 1) != 0);
    for (int pass = 0; pass < 3; pass++)                    /* the wanted look; then the other one; then any */
        for (int j = 0; j < pal_n; j++) {
            int p = (j + 1) % pal_n;                        /* the base pair last: it is Home's */
            bool v = pass == 1 ? !inv : inv;
            look c = v ? (look){ pal[p][1], pal[p][0] } : (look){ pal[p][0], pal[p][1] };
            if (pass == 2 || unused(c)) { if (n_used <= MM_MAX) used[n_used++] = c; return c; }
        }
    return (look){ pal[i % pal_n][0], pal[i % pal_n][1] };
}
static int32_t path_pop(const lv_anim_t *a) {              /* grows a touch past its size, then settles (styles.js pop.overshoot) */
    float t = a->duration ? LV_CLAMP(0.0f, (float)a->act_time / a->duration, 1.0f) : 1, k = (STY_POP_OVER - 1) * 17.0f;
    float u = t - 1, v = 1 + u * u * ((k + 1) * u + k);
    return (int32_t)lrintf(a->start_value + (a->end_value - a->start_value) * v);
}

static void mm_open(ball *b);
static void zoom_out_into(int k);

/* touch: anywhere on the screen; the marble under the finger is found by its circle */
static ball *mm_held; static lv_point_t t0p, tlast; static uint32_t t0t, tlt; static float fvx, fvy; static bool dragging;
static lv_point_t finger; static bool finger_down;          /* for the eyes */
static ball *ball_at(lv_point_t p) {
    for (int i = mm_n - 1; i >= 0; i--) { float dx = p.x - mm[i].x, dy = p.y - mm[i].y; if (dx * dx + dy * dy <= mm[i].r * mm[i].r) return &mm[i]; }
    return NULL;
}
static void back_go(void);
/* Double tap on empty space zooms in round that point, by Display > Double-tap zoom (shared tapzoom), and a
   double tap again zooms back out; while zoomed, one finger on empty space moves the view (styles.js zoom: pan,
   reset). The puck's touch has one finger, so there is no pinch. Opening a screen or going Back puts the view straight. */
static float vk = 1; static int32_t zpx = CR, zpy = CR, ztx, zty; static uint32_t ztap_t; static lv_point_t ztap_p; static bool zpan;
static lv_point_t to_view(lv_point_t p) {                   /* where a point on the glass is on the screen as drawn unzoomed */
    if (vk == 1 && !ztx && !zty) return p;
    return (lv_point_t){ (int32_t)lrintf(zpx + (p.x - ztx - zpx) / vk), (int32_t)lrintf(zpy + (p.y - zty - zpy) / vk) };
}
static void view_apply(void) {
    lv_obj_t *s = lv_screen_active(); if (!s) return;
    lv_obj_set_style_transform_pivot_x(s, zpx, 0); lv_obj_set_style_transform_pivot_y(s, zpy, 0);
    lv_obj_set_style_transform_scale(s, (int32_t)lrintf(256 * vk), 0);
    lv_obj_set_style_translate_x(s, ztx, 0); lv_obj_set_style_translate_y(s, zty, 0);
}
static void view_scale_cb(void *o, int32_t v) { vk = v / 1000.0f; view_apply(); }
static void view_reset(void) { vk = 1; zpx = zpy = CR; ztx = zty = 0; zpan = false; }
static void view_toggle(lv_point_t p) {
    float to = vk > 1.001f ? 1 : 1 + setting_int("tapzoom", SET_DEF_TAPZOOM) / 100.0f;
    if (to > 1) { zpx = p.x; zpy = p.y; ztx = zty = 0; } else { ztx = zty = 0; }
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, &vk); lv_anim_set_exec_cb(&a, view_scale_cb);
    lv_anim_set_values(&a, (int32_t)lrintf(vk * 1000), (int32_t)lrintf(to * 1000)); lv_anim_set_duration(&a, STY_OPEN_MS);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); lv_anim_start(&a);
}
static void mm_touch(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t glass; lv_indev_get_point(in, &glass);
    lv_point_t p = to_view(glass);                           /* the marbles live in the unzoomed screen */
    finger = p; finger_down = code != LV_EVENT_RELEASED && code != LV_EVENT_PRESS_LOST;
    static lv_point_t pan_last;
    if (code == LV_EVENT_PRESSED) {
        t0p = tlast = p; t0t = tlt = lv_tick_get(); fvx = fvy = 0; dragging = false;
        mm_held = ball_at(p);
        zpan = !mm_held && vk > 1.001f; pan_last = glass;      /* zoomed in: a finger on empty space moves the view */
        if (!mm_held || mm_held->back) { mm_brake = true; for (int i = 0; i < mm_n; i++) if (mm[i].glide) { mm[i].glide = false; mm[i].vx = mm[i].vy = 0; } mm_go(); }   /* a touch beside them: a thrown one stops gliding */
        return;
    }
    if (code == LV_EVENT_PRESSING) {
        uint32_t dt = lv_tick_elaps(tlt);
        if (dt > 0) { float k = 0.4f; fvx = fvx * (1 - k) + k * (p.x - tlast.x) * 1000.0f / dt; fvy = fvy * (1 - k) + k * (p.y - tlast.y) * 1000.0f / dt; }
        tlast = p; tlt = lv_tick_get();
        if (zpan) { ztx += glass.x - pan_last.x; zty += glass.y - pan_last.y; pan_last = glass; view_apply(); return; }
        if (mm_held && !mm_held->back && !mm_held->pinned && (dragging || abs(p.x - t0p.x) + abs(p.y - t0p.y) > 10)) {
            if (!dragging) for (int i = 0; i < mm_n; i++) { mm[i].asleep = false; mm[i].calm = 0; }   /* the others make room */
            dragging = true; mm_held->held = true; mm_held->glide = false;
            mm_held->x = p.x; mm_held->y = p.y; mm_held->vx = mm_held->vy = 0;
            mm_brake = false; mm_t0 = lv_tick_get(); mm_go();
        }
        return;
    }
    if (code == LV_EVENT_RELEASED) {
        bool tap = !dragging && lv_tick_elaps(t0t) < 400 && abs(p.x - t0p.x) + abs(p.y - t0p.y) < 10;
        if (mm_held && mm_held->held) {                     /* thrown: it glides on */
            mm_held->held = false;
            if (lv_tick_elaps(tlt) > 90) fvx = fvy = 0;             /* the finger stopped before it lifted: no throw (1.1) */
            float v = sqrtf(fvx * fvx + fvy * fvy), cap = v > 3000 ? 3000 / v : 1;
            if (v > 80) { mm_held->glide = true; mm_held->vx = fvx * cap; mm_held->vy = fvy * cap; }   /* thrown: it slides on */
            else { mm_held->vx = mm_held->vy = 0; }                                                  /* put down: it falls back */
            mm_t0 = lv_tick_get(); mm_still = 0; mm_brake = false; mm_go();
        } else if (tap && mm_held) {
            if (mm_held->back) { view_reset(); back_go(); } else { view_reset(); mm_open(mm_held); }
        } else if (tap && !mm_held) {                       /* a tap on empty space: a second one soon after zooms */
            if (lv_tick_elaps(ztap_t) < 350 && abs(glass.x - ztap_p.x) + abs(glass.y - ztap_p.y) < 40) { view_toggle(glass); ztap_t = 0; }
            else { ztap_t = lv_tick_get(); ztap_p = glass; }
        }
        mm_held = NULL; dragging = false; zpan = false;
    }
}

/* The eyes on Home, as puck 1.1 drew them (Ofir 2026-12-25 05:29): two light circles 30 across, 6 apart, at the top,
   with dark pupils 14 across that start up and to the left. While a finger is on the screen both pupils look at it;
   otherwise now and then they glide to a new spot, and once in a while the eyes blink. When the puck falls asleep they
   close slowly, and open quickly on a touch.
   The lid (Ofir 06:44-06:45: "an arc that you spin around just like the visor of a helmet"): each eye is a ball and its
   lid a shell that turns down over it about the ball's level axis. Seen from the front, the lid's edge is
   y = -cos(b) * sqrt(r^2 - x^2) for the turn b from the top: curved like the eye's top at first, straight halfway,
   then curved the other way until, shut (b = pi), it lies along the bottom of the eye and its edge is the sleeping
   arc. The lid is the screen's own colour, so it almost disappears, shaded a touch lighter where it faces you so the
   turn still reads. A blink is the same lid, quickly down and up. Each eye is drawn on its own small canvas. */
#define EYE_R 15
#define EYE_PR 7
#define EYE_GAP 6
#define EYE_Y 40
#define EYE_PX (2 * EYE_R)
static lv_obj_t *eye_w[2];
static uint8_t eye_buf[2][EYE_PX * EYE_PX * 4];
static lv_timer_t *eye_timer;
static float eye_x[2], eye_y[2], eye_tx, eye_ty, eye_sleep, eye_blink, eye_drawn[2][3]; static uint32_t eye_next, eye_blink_t0;
static bool eyes_asleep;                                    /* Screensaver: the eyes close */
static void eye_put(uint8_t *o, lv_color_t c, float a) {    /* one pixel, a = how much of it is covered, 0..1 */
    o[0] = c.blue; o[1] = c.green; o[2] = c.red; o[3] = (uint8_t)lrintf(255 * a);
}
static void eye_draw(int e, float b) {                      /* b: the lid's turn from the top, 0 open .. pi shut */
    float px = EYE_R + eye_x[e], py = EYE_R + eye_y[e];
    if (eye_drawn[e][0] == b && eye_drawn[e][1] == px && eye_drawn[e][2] == py) return;   /* nothing changed */
    eye_drawn[e][0] = b; eye_drawn[e][1] = px; eye_drawn[e][2] = py;
    lv_color_t ink = hx(scr.ink), bg = hx(scr.bg), hi = lv_color_lighten(bg, 40), rim = mixc(scr.ink, scr.bg, 170);
    float cb = cosf(b), r = EYE_R;
    for (int y = 0; y < EYE_PX; y++) for (int x = 0; x < EYE_PX; x++) {
        int n_in = 0, n_eye = 0, n_pup = 0, n_lid = 0, n_rim = 0; float lit = 0;
        for (int sy = 0; sy < 4; sy++) for (int sx = 0; sx < 4; sx++) {   /* 16 samples a pixel, for smooth edges */
            float fx = x + (sx + 0.5f) / 4 - r, fy = y + (sy + 0.5f) / 4 - r, d2 = fx * fx + fy * fy;
            if (d2 > r * r) continue;
            n_in++;
            float z = sqrtf(r * r - d2), edge = b > 0.01f ? -cb * sqrtf(fmaxf(0, r * r - fx * fx)) : -1e9f;
            if (b > 0.01f && atan2f(z, -fy) < b) {          /* under the lid */
                n_lid++; lit += z / r;
                if (fabsf(fy - edge) < 0.9f) n_rim++;      /* its edge */
            } else {
                float qx = fx + r - px, qy = fy + r - py;
                if (qx * qx + qy * qy <= EYE_PR * EYE_PR) n_pup++; else n_eye++;
            }
        }
        uint8_t *o = &eye_buf[e][(y * EYE_PX + x) * 4];
        if (!n_in) { o[0] = o[1] = o[2] = o[3] = 0; continue; }
        /* mix what the samples saw: eye, pupil, lid (shaded), rim */
        float k = 1.0f / n_in, rr = 0, gg = 0, bb = 0;
        lv_color_t lid = lv_color_mix(hi, bg, (uint8_t)lrintf(255 * 0.35f * (n_lid ? lit / n_lid : 0)));
        #define ADD(c, n) { rr += (c).red * (n) * k; gg += (c).green * (n) * k; bb += (c).blue * (n) * k; }
        ADD(ink, n_eye); ADD(bg, n_pup); ADD(lid, n_lid - n_rim); ADD(rim, n_rim);
        #undef ADD
        eye_put(o, (lv_color_t){ .red = (uint8_t)lrintf(rr), .green = (uint8_t)lrintf(gg), .blue = (uint8_t)lrintf(bb) }, n_in / 16.0f);
    }
    lv_obj_invalidate(eye_w[e]);
}
static float eye_turn(void) {                               /* how far the lids have turned now: asleep or blinking */
    float bl = 0;
    if (eye_blink_t0) {                                     /* a blink: 90 ms down, 110 ms up */
        uint32_t t = lv_tick_elaps(eye_blink_t0);
        bl = t < 90 ? t / 90.0f : t < 200 ? 1 - (t - 90) / 110.0f : (eye_blink_t0 = 0, 0);
    }
    float s = LV_MAX(eye_sleep, bl);
    return 3.14159265f * s * s * (3 - 2 * s);               /* eased */
}
static void eye_tick(lv_timer_t *t) {
    if (!eye_w[0] || !eye_w[1]) return;
    lv_indev_t *in = lv_indev_get_next(NULL); bool down = in && lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED;
    bool sleepy = eyes_asleep && !down;
    if (sleepy || eye_sleep > 0.001f) {                     /* slowly shut; quickly open */
        eye_sleep += ((sleepy ? 1.0f : 0.0f) - eye_sleep) * (sleepy ? 0.04f : 0.3f);
        if (sleepy && eye_sleep > 0.995f) eye_sleep = 1;
        if (!sleepy && eye_sleep < 0.01f) eye_sleep = 0;
    }
    float reach = EYE_R - EYE_PR - 1.5f;
    uint32_t now = lv_tick_get();
    if (!sleepy) for (int e = 0; e < 2; e++) {
        float wx, wy;
        if (down) {                                         /* look at the finger */
            lv_point_t pt; lv_indev_get_point(in, &pt);
            lv_area_t a; lv_obj_get_coords(eye_w[e], &a);
            float dx = pt.x - (a.x1 + a.x2) / 2.0f, dy = pt.y - (a.y1 + a.y2) / 2.0f, d = sqrtf(dx * dx + dy * dy);
            float k = d > 1 ? reach * LV_MIN(1.0f, d / 60.0f) / d : 0;   /* near the eye it looks less far */
            wx = dx * k; wy = dy * k;
        } else { wx = eye_tx; wy = eye_ty; }
        eye_x[e] += (wx - eye_x[e]) * (down ? 0.5f : 0.25f); eye_y[e] += (wy - eye_y[e]) * (down ? 0.5f : 0.25f);
    }
    float b = eye_turn();
    for (int e = 0; e < 2; e++) eye_draw(e, b);
    if (sleepy) return;
    if (down) { eye_next = now + 1200; return; }
    if (now < eye_next) return;
    float ang = lv_rand(0, 359) * 0.0174533f, rr = lv_rand(30, 100) / 100.0f * reach;
    eye_tx = cosf(ang) * rr; eye_ty = sinf(ang) * rr;
    if (lv_rand(0, 4) == 0) { eye_tx = 0; eye_ty = 0; }      /* sometimes straight ahead */
    if (lv_rand(0, 4) == 0) eye_blink_t0 = now;             /* a blink */
    eye_next = now + 900 + lv_rand(0, 2200);
}
static void eyes_gone(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e);
    for (int k = 0; k < 2; k++) if (eye_w[k] == o) eye_w[k] = NULL;
    if (!eye_w[0] && !eye_w[1] && eye_timer) { lv_timer_delete(eye_timer); eye_timer = NULL; }
}
static void eyes_at(lv_obj_t *s, int cx, int cy, bool hollow) {   /* hollow: only their outlines, as About shows them */
    eye_x[0] = eye_x[1] = eye_tx = -4; eye_y[0] = eye_y[1] = eye_ty = -4;   /* up and to the left at first */
    for (int e = 0; e < 2; e++) {
        int ex = cx + (e ? EYE_R + EYE_GAP / 2 : -(EYE_R + EYE_GAP / 2));
        if (hollow) {
            lv_obj_t *w = lv_obj_create(s); lv_obj_remove_style_all(w);
            lv_obj_set_size(w, EYE_PX, EYE_PX); lv_obj_set_pos(w, ex - EYE_R, cy - EYE_R);
            lv_obj_set_style_radius(w, LV_RADIUS_CIRCLE, 0); lv_obj_remove_flag(w, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_set_style_border_width(w, 2, 0); lv_obj_set_style_border_color(w, QUIET(110), 0);
            continue;
        }
        lv_obj_t *w = eye_w[e] = lv_canvas_create(s);
        lv_canvas_set_buffer(w, eye_buf[e], EYE_PX, EYE_PX, LV_COLOR_FORMAT_ARGB8888);
        lv_obj_set_pos(w, ex - EYE_R, cy - EYE_R); lv_obj_remove_flag(w, LV_OBJ_FLAG_CLICKABLE);
        eye_drawn[e][0] = -1; eye_draw(e, eye_turn());
        lv_obj_add_event_cb(w, eyes_gone, LV_EVENT_DELETE, NULL);
    }
    if (hollow) return;
    eye_next = lv_tick_get() + 1200;
    if (!eye_timer) eye_timer = lv_timer_create(eye_tick, 33, NULL);
}
static void eyes_make(lv_obj_t *s) { eyes_at(s, CR, EYE_Y, false); }

/* ---------------- a marble screen ---------------- */
#define DOME_RISE_MS 700                                    /* the dome's rise from below the glass */
static void mm_kick(void);
static void dome_risen(lv_anim_t *a) {                      /* Back arrived: on a marble screen it nudges the marbles up off it */
    for (int i = 0; i < mm_n; i++) if (mm[i].dome && mm[i].o == a->var) { mm_kick(); return; }
}
static void dome_rise(void *o, int32_t v) {                 /* v 0..1000: from below the edge up to its place */
    int top = (int)(intptr_t)lv_obj_get_user_data(o);
    float t = v / 1000.0f;
    lv_obj_set_y(o, (int32_t)lrintf(2 * CR + (top - 2 * CR) * t));
    lv_obj_t *l = lv_obj_get_child(o, 0); if (l) lv_obj_set_style_opa(l, (lv_opa_t)(255 * t * t), 0);   /* the arrow fades in as it rises */
}
/* The dome, one look for Done on every leaf screen and for Back on every marble screen (Ofir 05:44: "the back
   button should be like the done button"): a marble 500 across whose top shows at the bottom of the glass, in the
   screen's writing colour (quiet: a little into the screen's colour), its word near its top edge in the screen's
   colour. On every screen it slides up from below the edge, slowly, easing to a stop, its arrow fading in as it comes
   (Ofir 06:21: "slide up from below, kind of slowly and elegantly"). Only the strip at the bottom is redrawn. */
static void dome_draw(lv_obj_t *o, const char *t, bool quiet, int top) {
    lv_obj_set_size(o, 2 * DOME_R, 2 * DOME_R); lv_obj_set_pos(o, CR - DOME_R, top);
    lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(o, quiet ? mixc(scr.ink, scr.bg, 30) : hx(scr.ink), 0);
    lv_obj_t *l = lv_label_create(o); lv_label_set_text(l, t);
    bool arrow = !strcmp(t, LV_SYMBOL_LEFT);                /* Back's arrow is drawn a size up, as a word's height */
    const lv_font_t *f = arrow ? &lv_font_montserrat_28 : &lv_font_montserrat_20;
    lv_obj_set_style_text_color(l, quiet ? hx(scr.ink) : hx(scr.bg), 0); lv_obj_set_style_text_font(l, f, 0);
    int shown = 2 * CR - top;                               /* how much of the dome shows, down the middle */
    lv_obj_align(l, LV_ALIGN_TOP_MID, 0, (shown - lv_font_get_line_height(f)) / 2);   /* centred in it (Ofir 06:19) */
    lv_obj_set_user_data(o, (void *)(intptr_t)top);
    if (same_screen) { dome_rise(o, 1000); return; }        /* already in place */
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, dome_rise);
    lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, DOME_RISE_MS); lv_anim_set_delay(&a, 120);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_set_completed_cb(&a, dome_risen); dome_rise(o, 0); lv_anim_start(&a);
}
static lv_obj_t *ball_make(lv_obj_t *s, ball *b, const char *label) {
    lv_obj_t *o = b->o = lv_obj_create(s); lv_obj_remove_style_all(o);
    b->sx = b->sy = -10000;                                 /* not drawn yet */
    lv_obj_set_size(o, (int32_t)(2 * b->r), (int32_t)(2 * b->r)); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    if (b->dome) { dome_draw(o, BACK_WORD, false, BACK_DOME_TOP); b->l = lv_obj_get_child(o, 0); return o; }
    if (b->back) {                                          /* the typing ring's Back: an outline ring and a left chevron */
        lv_obj_set_style_border_width(o, 2, 0); lv_obj_set_style_border_color(o, hx(scr.ink), 0);
        lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    } else {                                                /* as in 1.1: its own colour at the top, deepening a little at the bottom */
        lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(o, hx(b->c.bg), 0);
        lv_obj_set_style_bg_grad_color(o, lv_color_darken(hx(b->c.bg), 40), 0);
        lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, 0);
    }
    lv_obj_t *l = b->l = lv_label_create(o);
    char up[64]; snprintf(up, sizeof up, "%s", b->back ? LV_SYMBOL_LEFT : label);
    if (set_caps && !b->back) for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
    lv_label_set_text(l, up);
    int rr = (int)b->r;                                     /* the 1.1 sizes: 20 from 70 across the radius, 16 from 50, 14 from 38 */
    const lv_font_t *f = b->back ? &lv_font_montserrat_20 : rr >= 70 ? &lv_font_montserrat_20 : rr >= 50 ? &lv_font_montserrat_16 : rr >= 38 ? &lv_font_montserrat_14 : &lv_font_montserrat_12;
    static const lv_font_t *const smaller[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    for (int k = 0; k < 3 && !b->back; k++)                  /* a long word steps down a size instead of breaking */
        if (f == smaller[k] && longest_word(up, f) > 2 * b->r - 12) f = smaller[k + 1];
    if (!b->back && set_caps && longest_word(up, f) > 2 * b->r - 12) lv_label_set_text(l, label);   /* too long in capitals: as written */
    lv_obj_set_style_text_font(l, f, 0);
    lv_obj_set_style_text_color(l, hx(b->back ? scr.ink : b->c.ink), 0);
    lv_obj_set_width(l, (int32_t)(2 * b->r - 10)); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_center(l);
    if (b->it && b->it->logo) {                             /* a coin: its logo, with its name small under it */
        lv_obj_t *im = lv_image_create(o); lv_image_set_src(im, b->it->logo);
        lv_obj_set_style_image_recolor(im, hx(b->c.ink), 0); lv_obj_set_style_image_recolor_opa(im, LV_OPA_COVER, 0);
        lv_obj_align(im, LV_ALIGN_CENTER, 0, -8); lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, 18);
        lv_obj_remove_flag(im, LV_OBJ_FLAG_CLICKABLE);
    }
    return o;
}
static void pop_size(void *o, int32_t v) {                 /* a marble popping out where it rests */
    for (int i = 0; i < mm_n; i++) if (mm[i].o == o) {
        float r = fmaxf(0, mm[i].r * v / 1000.0f);
        lv_obj_set_size(o, (int32_t)lrintf(2 * r), (int32_t)lrintf(2 * r)); lv_obj_set_pos(o, (int32_t)lrintf(mm[i].x - r), (int32_t)lrintf(mm[i].y - r));
        lv_obj_set_style_opa(mm[i].l, (lv_opa_t)LV_CLAMP(0, v * 255 / 1000, 255), 0);
        return;
    }
}
static void mm_gone(lv_event_t *e) { if (lv_event_get_target(e) == mm_scr) { mm_stop(); mm_n = 0; mm_scr = NULL; } }
static struct { int n; float x[4], y[4], vx[4], vy[4], r[4]; look c[4]; } hand;
static void marbles(lv_obj_t *s, const node *nd, bool back, int title_h) {
    mm_stop(); mm_n = 0; mm_scr = s; n_used = 0; mm_brake = false;
    used[n_used++] = scr;                                   /* no marble in the screen's own colour */
    int n = nd->n + (nav_top > 0 ? 1 : 0); if (n > MM_MAX) n = MM_MAX;
    int nitems = nav_top > 0 ? n - 1 : n;
    float area = 0;
    for (int i = 0; i < nitems; i++) area += (float)size_of(nitems, i) * size_of(nitems, i);
    float grow = sqrtf(0.34f * CR * CR / fmaxf(area, 1)); if (grow < 1) grow = 1;   /* 1.1: together about a third of the circle */
    int prev = 999, room = 999;                             /* room: the biggest radius the screen has space for */
    if (nd->row && !nd->row_y) {                            /* under what the screen shows: the space between it and the dome */
        lv_obj_update_layout(s); int lowest = 0;
        for (uint32_t c = 0; c < lv_obj_get_child_count(s); c++) { lv_area_t a; lv_obj_get_coords(lv_obj_get_child(s, (int32_t)c), &a); if (a.y2 > lowest && a.y2 < 2 * CR) lowest = a.y2; }
        for (room = STY_MARBLE_MAX_R; room > 20; room--) {   /* the biggest that rests on the dome clear of it */
            float R = DOME_R + room + 3, yc = BACK_DOME_TOP + DOME_R - sqrtf(R * R - ROW_DX * ROW_DX);
            if (yc - room >= lowest + 4) break;
        }
    }
    for (int i = 0; i < n; i++) {
        ball *b = &mm[i]; memset(b, 0, sizeof *b);
        b->back = i == nitems;
        if (b->back) {
            if (nd->row_y) { b->r = STY_BACK_R; b->x = CR; b->y = nd->row_y; }
            else { b->r = DOME_R; b->x = CR; b->y = BACK_DOME_TOP + DOME_R; b->dome = true; }
            b->c = scr; ball_make(s, b, NULL); continue;
        }
        b->it = &nd->items[i];
        int r = (int)lrintf(size_of(nitems, i) * grow);
        if (r > STY_MARBLE_MAX_R) r = STY_MARBLE_MAX_R;     /* one size rule on every screen (Ofir 06:30) */
        if (r > room) r = room;
        if (r > prev) r = prev;
        prev = r;
        char up[64]; snprintf(up, sizeof up, "%s", b->it->label); if (set_caps) for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
        int need = (longest_word(up, &lv_font_montserrat_12) + 15) / 2; if (r < need) r = need;   /* its longest word always fits */
        b->r = (float)r;
        if (b->it->bg || b->it->ink) { b->c = (look){ b->it->bg, b->it->ink }; if (n_used <= MM_MAX) used[n_used++] = b->c; }
        else if (hand.n > i && nav_top == 0) { b->c = hand.c[i]; if (n_used <= MM_MAX) used[n_used++] = b->c; }   /* the opening's ball keeps its colour */
        else b->c = pick_look(i);
        b->x = CR + (float)((i * 53) % 120 - 60); b->y = CR + 20 + (float)((i * 37) % 60);
        if (nd->row) {                                      /* at the bottom under what the screen shows */
            if (nd->row_y && r > 30) r = 30;                /* the typing row, until the swipe typing replaces it */
            b->r = (float)r; b->pinned = nd->row_y != 0;     /* only the typing row stays fixed round its letters; the rest
                                                               are marbles like any other (Ofir 06:22: "they're stuck there") */
            float side = (i % 2 ? 1 : -1), step = (float)(i / 2 + 1);
            if (nd->row_y) { b->x = CR + side * (float)(STY_BACK_R + r + 8); b->y = nd->row_y; }
            else {                                          /* resting on the dome's shoulders, one each side, then above */
                float dx = side * ROW_DX, R = DOME_R + r + 3;          /* low on the dome, clear of the words above */
                b->x = CR + dx; b->y = BACK_DOME_TOP + DOME_R - sqrtf(R * R - dx * dx);
                if (i >= 2) { b->x = CR + side * 40; b->y = BACK_DOME_TOP - r - 60; }
            }
        }
        ball_make(s, b, b->it->label);
    }
    mm_n = n;
    lv_obj_add_event_cb(s, mm_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s, mm_touch, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, mm_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, mm_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, mm_touch, LV_EVENT_PRESS_LOST, NULL);
    nav_entry *ne = &nav[nav_top];
    if (hand.n && nav_top == 0) {                           /* straight from the opening: its balls carry on as these marbles */
        for (int i = 0; i < n; i++) { ball *b = &mm[i];
            if (i < hand.n) { b->x = hand.x[i]; b->y = hand.y[i]; b->vx = hand.vx[i]; b->vy = hand.vy[i]; b->r_full = b->r; b->r = fminf(b->r, hand.r[i]); }
            else { b->x = CR; b->y = CR; b->r_full = b->r; b->r = 4; }
            b->sd = -1; mm_place(b); }
        hand.n = 0; mm_wake(); return;
    }
    if (same_screen && ne->seen) {                          /* the same screen again: everything stays where it was */
        for (int i = 0; i < n; i++) if (!mm[i].back) { mm[i].x = ne->x[i]; mm[i].y = ne->y[i]; mm[i].vx = mm[i].vy = 0; mm[i].asleep = true; }
        for (int i = 0; i < n; i++) mm_place(&mm[i]);
        return;
    }
    if (nd->row) {                                          /* they don't fall: they pop out where they are */
        for (int i = 0; i < n; i++) { ball *b = &mm[i]; mm_place(b); if (b->back) continue; pop_size(b->o, 0);
            lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b->o); lv_anim_set_exec_cb(&a, pop_size);
            lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_POP_MS); lv_anim_set_delay(&a, STY_POP_STAGGER * i);
            lv_anim_set_path_cb(&a, path_pop); lv_anim_start(&a); }
        if (!nd->row_y) mm_wake();                          /* they settle on the dome and can be pushed and thrown */
        if (back && ne->pressed >= 0 && ne->pressed < n) zoom_out_into(ne->pressed);
        return;
    }
    if (ne->seen) {                                         /* back again: from where they rested, a little nudge */
        for (int i = 0; i < n; i++) if (!mm[i].back) { mm[i].x = ne->x[i]; mm[i].y = ne->y[i]; mm[i].vx = (float)lv_rand(0, 500) - 250; mm[i].vy = -150 - (float)lv_rand(0, 450); }
        for (int i = 0; i < n; i++) mm_place(&mm[i]);
        mm_wake();
        if (back && ne->pressed >= 0 && ne->pressed < n) zoom_out_into(ne->pressed);
        return;
    }
    /* the one entrance: find where they come to rest, unseen, then each pops out there, 55 ms apart */
    mm_t0 = lv_tick_get() - 1500;
    for (int k = 0; k < 420; k++) {
        for (int j = 0; j < 12; j++) mm_step(0.016f / 12);
        mm_settle_check(16);
        bool all = true; for (int i = 0; i < n; i++) if (!mm[i].back && !mm[i].pinned && !mm[i].asleep) all = false;
        if (k > 30 && all) break;
        mm_t0 -= 16;                                        /* their clock runs with the steps */
    }
    for (int i = 0; i < n; i++) {
        ball *b = &mm[i]; b->vx = b->vy = 0; mm_place(b);
        if (b->back) continue;
        pop_size(b->o, 0);
        lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b->o); lv_anim_set_exec_cb(&a, pop_size);
        lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_POP_MS); lv_anim_set_delay(&a, STY_POP_STAGGER * i);
        lv_anim_set_path_cb(&a, path_pop); lv_anim_start(&a);
    }
    mm_remember();
    (void)title_h;
}

/* ---------------- the way in, and the way back ---------------- */
static lv_obj_t *zoom_o; static float zx, zy, zr; static look zlook; static const node *z_next; static bool z_built;
/* The zoom (Ofir 06:27: "show you that the marble is zooming in and you're looking inside that marble"): the pressed
   marble, with its word, grows from where it is until it is the whole glass, its word growing with it; then its word
   fades and the screen inside it shows through. Back runs the same zoom backwards into the marble where it rests.
   How long both take is the shared open time (styles.js open.ms), so the app moves the same way. */
static lv_obj_t *zoom_l; static float zl_r;                 /* the marble's word, and the radius it was drawn for */
static void zoom_place(float cx, float cy, float r) {
    lv_obj_set_size(zoom_o, (int32_t)lrintf(2 * r), (int32_t)lrintf(2 * r)); lv_obj_set_pos(zoom_o, (int32_t)lrintf(cx - r), (int32_t)lrintf(cy - r));
    if (zoom_l) { float k = LV_MIN(r / zl_r, 2.6f); lv_obj_set_style_transform_scale(zoom_l, (int32_t)lrintf(256 * k), 0); lv_obj_center(zoom_l); }
}
static void zoom_word(ball *b) {                            /* the marble's own word, drawn on the zoom as on the marble */
    zoom_l = NULL; zl_r = b->r;
    if (!b->l || !lv_obj_is_valid(b->l)) return;
    lv_obj_update_layout(b->l);                             /* a marble just made has no size yet */
    zoom_l = lv_label_create(zoom_o); lv_label_set_text(zoom_l, lv_label_get_text(b->l));
    lv_obj_set_style_text_font(zoom_l, lv_obj_get_style_text_font(b->l, 0), 0);
    lv_obj_set_style_text_color(zoom_l, hx(b->c.ink), 0); lv_obj_set_style_text_align(zoom_l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_width(zoom_l, lv_obj_get_width(b->l));
    lv_obj_update_layout(zoom_l);
    lv_obj_set_style_transform_pivot_x(zoom_l, lv_obj_get_width(zoom_l) / 2, 0); lv_obj_set_style_transform_pivot_y(zoom_l, lv_obj_get_height(zoom_l) / 2, 0);
}
static void zoom_in_step(void *o, int32_t v) {
    float t = v / 1000.0f;
    zoom_place(zx + (CR - zx) * t, zy + (CR - zy) * t, zr + (CR + 2 - zr) * t);
    if (t >= 0.55f && !z_built) {                           /* the new screen goes up under it */
        z_built = true;
        if (nav_top + 1 < NAV_MAX) { nav_top++; memset(&nav[nav_top], 0, sizeof nav[nav_top]); nav[nav_top].n = z_next; nav[nav_top].l = zlook; nav[nav_top].pressed = -1; }
        show_node(false);
        lv_obj_move_foreground(zoom_o);
    }
    lv_obj_set_style_bg_opa(o, (lv_opa_t)(t < 0.6f ? 255 : 255 * (1 - (t - 0.6f) / 0.4f)), 0);   /* and shows through */
    if (zoom_l) lv_obj_set_style_opa(zoom_l, (lv_opa_t)(t < 0.45f ? 255 : t > 0.6f ? 0 : 255 * (0.6f - t) / 0.15f), 0);   /* the word goes first */
}
static void zoom_done(lv_anim_t *a) { if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; } zoom_l = NULL; }
static void mm_open(ball *b) {
    if (zoom_o) return;
    int k = (int)(b - mm);
    if (!b->it->go) {                                       /* a marble that acts in place; its words may change with it */
        click_play(); if (b->it->act) b->it->act(b->it->arg);
        if (b->l && lv_obj_is_valid(b->l) && b->it->label) lv_label_set_text(b->l, b->it->label);
        return;
    }
    click_play();
    if (b->it->act) b->it->act(b->it->arg);                 /* one that goes somewhere can get ready first */
    mm_remember(); nav[nav_top].pressed = k;
    zoom_o = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(zoom_o);
    lv_obj_set_style_radius(zoom_o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(zoom_o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(zoom_o, hx(b->c.bg), 0); lv_obj_remove_flag(zoom_o, LV_OBJ_FLAG_CLICKABLE);
    zx = b->x; zy = b->y; zr = b->r; zlook = b->c; z_next = b->it->go; z_built = false;
    zoom_word(b);
    lv_obj_add_flag(b->o, LV_OBJ_FLAG_HIDDEN);
    mm_stop();
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, zoom_o); lv_anim_set_exec_cb(&a, zoom_in_step);
    lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_OPEN_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_set_completed_cb(&a, zoom_done); lv_anim_start(&a);
    zoom_in_step(zoom_o, 0);
}
static int zk = -1;
static void zoom_out_step(void *o, int32_t v) {             /* the same zoom backwards, into the marble where it rests */
    float t = v / 1000.0f, tx = zx, ty = zy, tr = zr;
    if (zk >= 0 && zk < mm_n) { tx = mm[zk].x; ty = mm[zk].y; tr = mm[zk].r; }
    zoom_place(CR + (tx - CR) * t, CR + (ty - CR) * t, CR + 2 + (tr - CR - 2) * t);
    if (zoom_l) lv_obj_set_style_opa(zoom_l, (lv_opa_t)(t < 0.4f ? 255 * t / 0.4f : 255), 0);   /* its word comes back as it shrinks */
}
static void zoom_out_done(lv_anim_t *a) {
    if (zk >= 0 && zk < mm_n) lv_obj_remove_flag(mm[zk].o, LV_OBJ_FLAG_HIDDEN);
    zk = -1; if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; } zoom_l = NULL;
}
static void zoom_out_into(int k) {
    if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; zoom_l = NULL; }
    ball *b = &mm[k];
    zoom_o = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(zoom_o);
    lv_obj_set_style_radius(zoom_o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(zoom_o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(zoom_o, hx(b->c.bg), 0); lv_obj_remove_flag(zoom_o, LV_OBJ_FLAG_CLICKABLE);
    zk = k; zx = b->x; zy = b->y; zr = b->r;
    zoom_word(b);
    lv_obj_add_flag(b->o, LV_OBJ_FLAG_HIDDEN);
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, zoom_o); lv_anim_set_exec_cb(&a, zoom_out_step);
    lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_OPEN_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_set_completed_cb(&a, zoom_out_done); lv_anim_start(&a);
    zoom_out_step(zoom_o, 0);
}
/* The same screen with new content (New words, Another poem, Next address...): drawn again as it is, the marbles
   where they are and Back already in place, with no way-in animation (Ofir 06:30: "if you're on the same screen,
   you don't need to have that animation happen again"). */
static void show_same(void) { mm_remember(); nav[nav_top].pressed = -1; same_screen = true; show_node(true); same_screen = false; }
static void back_go(void) {
    if (nav_top <= 0 || zoom_o) return;
    click_play(); mm_stop();
    nav_top--;
    show_node(true);
}

/* the version, alone at the bottom right of every screen, on a small label in the base pair: Base light blue with
   Base blue writing and a thin Base blue edge, so it shows on light screens too (Ofir: no white, ever) */
/* The version shows only in Settings > About (Ofir 06:19: "it should just be under about"), nowhere else. */

/* ---------------- screens that are not marbles ---------------- */
#define TITLE_FIT 192                                       /* the glass's width at the title line, less a margin each side */
static lv_obj_t *title(lv_obj_t *s, const char *t) {    /* as 1.1: capitals at 20 pt, spaced out, a little into the screen's colour */
    char up[48]; snprintf(up, sizeof up, "%s", t); for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
    lv_point_t sz; lv_text_get_size(&sz, up, &lv_font_montserrat_20, 2, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    static const lv_font_t *const steps[4] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    const lv_font_t *f = steps[0];                          /* near the top the circle is narrow: a long title steps down */
    for (int k = 1; k < 4 && sz.x > TITLE_FIT; k++) { f = steps[k]; lv_text_get_size(&sz, up, f, 2, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); }
    lv_obj_t *l = text(s, up, f, 260, mixc(scr.ink, scr.bg, 232));
    int y = 28;                                             /* still too wide at the smallest size: a little lower, where the glass is wider */
    if (sz.x > TITLE_FIT) { float h = (sz.x + 24) / 2.0f; y = (int)lrintf(CR - sqrtf((float)CR * CR - h * h)); }
    lv_obj_set_style_text_letter_space(l, 2, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y);
    return l;
}
static void back_only(lv_obj_t *s) {                        /* Back, the same marble as everywhere */
    static const item none[1];
    node tmp = { NULL, NULL, none, 0, NULL };
    marbles(s, &tmp, false, 0);
}
/* a check mark row: the whole row is the button; a tick in a circle when on */
typedef struct { const char *label; bool *val; const char *key; } check_def;
static lv_obj_t *check_tick[4];
static const check_def *check_d[4];
static void check_paint(int i) {
    bool on = *check_d[i]->val;
    lv_obj_set_style_bg_opa(check_tick[i], on ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(check_tick[i], on ? 0 : 2, 0);
    lv_obj_t *m = lv_obj_get_child(check_tick[i], 0);
    if (on) lv_obj_remove_flag(m, LV_OBJ_FLAG_HIDDEN); else lv_obj_add_flag(m, LV_OBJ_FLAG_HIDDEN);
}
static void check_tap(lv_event_t *e) {
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    *check_d[i]->val = !*check_d[i]->val; setting_save_int(check_d[i]->key, *check_d[i]->val);
    click_play(); check_paint(i);
}
static void check_row(lv_obj_t *s, int i, const check_def *d, int y) {
    check_d[i] = d;
    lv_obj_t *row = lv_obj_create(s); lv_obj_remove_style_all(row);
    lv_obj_set_size(row, 250, 56); lv_obj_align(row, LV_ALIGN_TOP_MID, 0, y);
    lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(row, check_tap, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    lv_obj_t *c = check_tick[i] = lv_obj_create(row); lv_obj_remove_style_all(c);
    lv_obj_set_size(c, 34, 34); lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0); lv_obj_align(c, LV_ALIGN_LEFT_MID, 6, 0);
    lv_obj_set_style_bg_color(c, hx(scr.ink), 0); lv_obj_set_style_border_color(c, hx(scr.ink), 0);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *m = lv_label_create(c); lv_label_set_text(m, LV_SYMBOL_OK); lv_obj_set_style_text_color(m, hx(scr.bg), 0);
    lv_obj_set_style_text_font(m, &lv_font_montserrat_16, 0); lv_obj_center(m);
    lv_obj_t *l = lv_label_create(row); lv_label_set_text(l, d->label); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(l, hx(scr.ink), 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, 54, 0);
    check_paint(i);
}
static void build_phrase(lv_obj_t *s, const node *self) {   /* Settings > Phrase: the two check marks (Ofir 04:41) */
    title(s, self->title);
    static const check_def d[2] = { { "Ignore punctuation", &phrase_ignore_punct, "ignore_punct" }, { "Ignore capitals", &phrase_ignore_caps, "ignore_caps" } };
    check_row(s, 0, &d[0], 78); check_row(s, 1, &d[1], 138);
    lv_obj_t *h = text(s, "Accents and extra spaces never count", &lv_font_montserrat_14, 230, QUIET(170));
    lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 206);
    back_only(s);
}
static void build_next(lv_obj_t *s, const node *self) {    /* a screen on the map that comes in a later build */
    title(s, self->title);
    lv_obj_t *d = text(s, self->foot ? self->foot : "", &lv_font_montserrat_16, 240, QUIET(190));
    lv_obj_align(d, LV_ALIGN_TOP_MID, 0, 80);
    lv_obj_t *n = text(s, "Built next", &lv_font_montserrat_14, 200, QUIET(150)); lv_obj_align(n, LV_ALIGN_TOP_MID, 0, 170);
    back_only(s);
}

/* ---------------- the wallet being made or open ---------------- */
static bool have_wallet;
static char w_words[300];                                   /* its BIP-39 words, kept only in memory unless kept on the puck */
static char w_phrase[800];                                  /* the poem or text it came from, if any */
static char w_pass[200];                                    /* a hidden wallet's passphrase, only in memory */
static char w_src[800];                                    /* the text the wallet is made from: the poem as shown, or typed text */
static void go_home(void);
static const struct node n_wallet;
static void wallet_keys(void);
static void wallet_open(void) {                             /* Home with the wallet, and Your wallet open on it */
    have_wallet = true; wallet_keys();
    go_home();
    if (nav_top + 1 < NAV_MAX) { nav_top++; memset(&nav[nav_top], 0, sizeof nav[nav_top]); nav[nav_top].n = &n_wallet;
        nav[nav_top].l = (look){ pal[1][0], pal[1][1] }; nav[nav_top].pressed = -1; nav[0].pressed = 0; show_node(false); }
}

/* ---------------- the poem (Create a wallet > Any text > Make a poem) ----------------
   Made by core/poem.c, the same generator and word lists as the app. Tap any word to swap it for another from
   the same list (a rhyme for a rhyme), then Use this poem. */
#define PW_MAX 160
static char pw[PW_MAX][26]; static bool pw_break[PW_MAX]; static int pw_n;
static uint32_t rnd32(void) { return lv_rand(0, 0xFFFF) << 16 | lv_rand(0, 0xFFFF); }
static void poem_parse(const char *t) {                     /* words, and where a line ends (a double space) */
    pw_n = 0;
    while (*t && pw_n < PW_MAX) {
        while (*t == ' ' || *t == '\n') t++;
        if (!*t) break;
        int k = 0; while (t[k] && t[k] != ' ' && t[k] != '\n' && k < 25) k++;
        memcpy(pw[pw_n], t, (size_t)k); pw[pw_n][k] = 0; t += k;
        pw_break[pw_n] = (t[0] == ' ' && t[1] == ' ') || t[0] == '\n';
        pw_n++;
    }
}
static void poem_compose(char *out, size_t cap) {          /* back to the app's form: a capital at each line's start */
    size_t o = 0; bool start = true;
    for (int i = 0; i < pw_n && o + 30 < cap; i++) {
        size_t k = strlen(pw[i]); memcpy(out + o, pw[i], k);
        if (start && out[o] >= 'a' && out[o] <= 'z') out[o] = (char)(out[o] - 32);
        o += k; start = pw_break[i];
        if (i + 1 < pw_n) { out[o++] = ' '; if (pw_break[i]) out[o++] = ' '; }
    }
    out[o] = 0;
}
static void poem_new(void) {
    char t[800]; if (poem_make(12, rnd32, t, sizeof t) < 0) t[0] = 0;
    poem_parse(t);
}
static bool word_eq(const char *a, const char *b) { while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { a++; b++; } return !*a && !*b; }
/* does entry e match the poem's words from i on? returns how many words it covers, 0 if not */
static int entry_at(const char *e, int i) {
    int n = 0;
    while (*e) {
        if (i + n >= pw_n) return 0;
        char w[26]; int k = 0; while (e[k] && e[k] != ' ' && k < 25) { w[k] = e[k]; k++; } w[k] = 0;
        if (!word_eq(w, pw[i + n])) return 0;
        n++; e += k; while (*e == ' ') e++;
    }
    return n;
}
static const poem_list *poem_lists(int k) {                /* every list the poem draws from */
    static const poem_list *const fixed[] = { &P_ANIMALS, &P_POEM_INTROS, &P_POEM_VERBS, &P_SHE_NAMES, &P_HE_NAMES, &P_POEM_STARTS,
        &P_POEM_JOINERS, &P_POEM_FEELINGS, &P_POEM_COLORS, &P_RELATIVES, &P_POEM_DESCRIBE, &P_POEM_SIMPLE_COLORS, &P_POEM_ACTIONS };
    int nf = (int)(sizeof fixed / sizeof fixed[0]);
    if (k < nf) return fixed[k];
    k -= nf;
    if (k < P_RHYME_FAMILY_COUNT) return &P_RHYME_FAMILIES[k];
    k -= P_RHYME_FAMILY_COUNT;
    if (k < P_THINGS_COUNT) return &P_THINGS[k];
    k -= P_THINGS_COUNT;
    if (k < P_NAME_RHYME_COUNT) return &P_NAME_RHYMES[k].rhymes;
    return NULL;
}
static bool poem_swap(int at) {                             /* the word at this place, and the entry it is part of, changes */
    const poem_list *best = NULL; int best_start = 0, best_len = 0, best_e = -1;
    for (int k = 0; ; k++) {
        const poem_list *L = poem_lists(k); if (!L) break;
        for (int e = 0; e < L->n; e++) for (int st = at; st >= 0 && st > at - 4; st--) {
            int len = entry_at(L->w[e], st);
            if (len && st + len > at && len > best_len) { best = L; best_start = st; best_len = len; best_e = e; }
        }
    }
    if (!best || best->n < 2) return false;
    int pick = best_e;
    for (int tries = 0; tries < 40 && (pick == best_e || (best->bip && best->bip[pick])); tries++) pick = (int)lv_rand(0, (uint32_t)best->n - 1);
    if (pick == best_e) return false;
    char nw[PW_MAX][26]; bool nb[PW_MAX]; int nn = 0;    /* the words before, the new entry, the words after */
    for (int i = 0; i < best_start; i++) { strcpy(nw[nn], pw[i]); nb[nn++] = pw_break[i]; }
    const char *e = best->w[pick];
    while (*e && nn < PW_MAX) { int k = 0; while (e[k] && e[k] != ' ' && k < 25) { nw[nn][k] = e[k]; k++; } nw[nn][k] = 0; nb[nn++] = false; e += k; while (*e == ' ') e++; }
    if (nn) nb[nn - 1] = pw_break[best_start + best_len - 1];
    for (int i = best_start + best_len; i < pw_n && nn < PW_MAX; i++) { strcpy(nw[nn], pw[i]); nb[nn++] = pw_break[i]; }
    memcpy(pw, nw, sizeof pw); memcpy(pw_break, nb, sizeof pw_break); pw_n = nn;
    return true;
}
static lv_obj_t *poem_box;
static void poem_fill(bool tappable);
static void word_tap(lv_event_t *e) {
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    if (poem_swap(i)) { click_play(); poem_fill(true); }
}
static void poem_fill_at(bool tappable, const lv_font_t *f);
static void poem_fill(bool tappable) {                      /* the poem, at the biggest size that shows all of it */
    static const lv_font_t *const steps[3] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    for (int k = 0; k < 3; k++) {
        poem_fill_at(tappable, steps[k]); lv_obj_update_layout(poem_box);
        if (lv_obj_get_scroll_bottom(poem_box) <= 0) return;
    }
}
static void poem_fill_at(bool tappable, const lv_font_t *f) {   /* the poem, a word at a time, each line on its own */
    lv_obj_clean(poem_box);
    bool start = true;
    for (int i = 0; i < pw_n; i++) {
        char w[30]; snprintf(w, sizeof w, "%s", pw[i]);
        if (start && w[0] >= 'a' && w[0] <= 'z') w[0] = (char)(w[0] - 32);
        lv_obj_t *l = lv_label_create(poem_box); lv_label_set_text(l, w);
        lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
        if (tappable) { lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(l, 4); lv_obj_add_event_cb(l, word_tap, LV_EVENT_CLICKED, (void *)(intptr_t)i); }
        start = pw_break[i];
        if (pw_break[i]) { lv_obj_t *br = lv_obj_create(poem_box); lv_obj_remove_style_all(br); lv_obj_set_size(br, lv_pct(100), 0); }
    }
}
static void poem_area(lv_obj_t *s, int y, int h, bool tappable) {
    poem_box = lv_obj_create(s); lv_obj_remove_style_all(poem_box);
    lv_obj_set_size(poem_box, 262, h); lv_obj_align(poem_box, LV_ALIGN_TOP_MID, 0, y);
    lv_obj_set_flex_flow(poem_box, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(poem_box, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_column(poem_box, 5, 0); lv_obj_set_style_pad_row(poem_box, 3, 0);
    lv_obj_set_scroll_dir(poem_box, LV_DIR_VER); lv_obj_set_scrollbar_mode(poem_box, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_bg_color(poem_box, hx(scr.ink), LV_PART_SCROLLBAR); lv_obj_set_style_bg_opa(poem_box, 120, LV_PART_SCROLLBAR);
    poem_fill(tappable);
}
static void poem_another(int a) { poem_new(); poem_fill(true); }
static void build_poem(lv_obj_t *s, const struct node *self);
static void build_write(lv_obj_t *s, const struct node *self);
static const item write_items[];
static const struct node n_write;
static void use_poem(int a);
static const item poem_items[] = { { "Use this poem", &n_write, use_poem }, { "Another poem", NULL, poem_another } };
static void use_poem(int a) { poem_compose(w_src, sizeof w_src); }
static void build_poem(lv_obj_t *s, const struct node *self) {
    if (!node_back || !pw_n) poem_new();                    /* a new poem each time you come in, the same one coming back */
    title(s, self->title);
    lv_obj_t *h = text(s, "Tap a word to swap it", &lv_font_montserrat_12, 220, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 54);
    poem_area(s, 74, 172, true);
    marbles(s, self, node_back, 0);
}

/* Write it down: the poem to copy onto paper, while the puck turns it into the seed (200,000 rounds of PBKDF2,
   a few seconds); then I wrote it down opens the wallet */
static phrase_stretch w_st; static bool w_done; static int w_pct; static lv_obj_t *w_note; static lv_timer_t *w_timer;
static void write_tick(lv_timer_t *t) {
    uint8_t key[32];
    if (!w_done && phrase_stretch_step(&w_st, 4000, &w_pct, key)) {
        w_done = true;
        const char *m = mnemonic_from_data(key, 16);       /* 12 words, as the app: the first 16 bytes */
        snprintf(w_words, sizeof w_words, "%s", m ? m : ""); mnemonic_clear();
        memset(key, 0, sizeof key);
    }
    if (w_note) lv_label_set_text_fmt(w_note, w_done ? "Ready when your copy is" : "Making the wallet: %d%%", w_pct);
    if (w_done && w_timer) { lv_timer_delete(w_timer); w_timer = NULL; }
}
static void write_gone(lv_event_t *e) { w_note = NULL; if (w_timer) { lv_timer_delete(w_timer); w_timer = NULL; } }
static void wrote_it(int a) { if (w_done && w_words[0]) { snprintf(w_phrase, sizeof w_phrase, "%s", w_src); wallet_open(); } }
static void build_write(lv_obj_t *s, const struct node *self) {
    title(s, self->title);
    lv_obj_t *h = text(s, "Copy it onto paper, word for word", &lv_font_montserrat_12, 250, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 54);
    poem_parse(w_src); poem_area(s, 74, 150, false);
    w_note = text(s, "", &lv_font_montserrat_14, 220, QUIET(200)); lv_obj_align(w_note, LV_ALIGN_TOP_MID, 0, 230);
    lv_obj_add_event_cb(w_note, write_gone, LV_EVENT_DELETE, NULL);
    char n[900]; phrase_normalise(w_src, n, sizeof n);
    w_done = false; w_pct = 0; phrase_stretch_begin(&w_st, n);
    memset(n, 0, sizeof n);
    if (!w_timer) w_timer = lv_timer_create(write_tick, 20, NULL);
    write_tick(NULL);
    marbles(s, self, node_back, 0);
}
static const item write_items[] = { { "I wrote it down", NULL, wrote_it } };
static const struct node n_write = { "Write it down", NULL, write_items, 1, build_write, true };

/* ---------------- typing: the letter ring ----------------
   The letters sit round the edge of the glass, with space, delete, shift and 123; what you type is in the middle.
   Type my own takes any text. Type the words takes BIP-39 words: as you type, the words that fit show under
   it, and a tap on one takes it (a word is never picked for you, Ofir Dec 24). */
#define KEYS 30
static char ty[700]; static size_t ty_n;
static bool ty_words_mode, ty_pass_mode, ty_shift, ty_digits; static int ty_need;   /* words mode: how many words */
static lv_obj_t *ty_text, *ty_keys[KEYS], *ty_sugg[3], *ty_note;
static const char *const KEY_LET[KEYS] = { "a","b","c","d","e","f","g","h","i","j","k","l","m","n","o","p","q","r","s","t","u","v","w","x","y","z", " ", "<", "^", "123" };
static const char *const KEY_DIG[KEYS] = { "1","2","3","4","5","6","7","8","9","0",".",",","?","!","'","-",":",";","(",")","\"","@","&","/","+","=", " ", "<", "^", "abc" };
static int ty_word_count(void) { int n = 0; for (size_t i = 0; i < ty_n; i++) if (ty[i] != ' ' && (i == 0 || ty[i - 1] == ' ')) n++; return n; }
static int mnemonic_check_n(void) { char t[700]; snprintf(t, sizeof t, "%s", ty); size_t n = strlen(t); while (n && t[n - 1] == ' ') t[--n] = 0; return mnemonic_check(t); }
static const char *ty_prefix(void) { const char *p = ty + ty_n; while (p > ty && p[-1] != ' ') p--; return p; }
static void ty_paint(void);
static void ty_take(lv_event_t *e) {                        /* a suggested word, taken */
    const char *w = lv_label_get_text(lv_obj_get_child(lv_event_get_target(e), 0));
    char *p = (char *)ty_prefix(); ty_n = (size_t)(p - ty);
    size_t k = strlen(w); if (ty_n + k + 2 < sizeof ty) { memcpy(ty + ty_n, w, k); ty_n += k; ty[ty_n++] = ' '; ty[ty_n] = 0; }
    click_play(); ty_paint();
}
static void ty_key(lv_event_t *e) {
    int k = (int)(intptr_t)lv_event_get_user_data(e);
    const char *t = (ty_digits ? KEY_DIG : KEY_LET)[k];
    click_play();
    if (!strcmp(t, "<")) { if (ty_n) ty[--ty_n] = 0; }
    else if (!strcmp(t, "^")) { ty_shift = !ty_shift; }
    else if (!strcmp(t, "123") || !strcmp(t, "abc")) { ty_digits = !ty_digits; }
    else if (!strcmp(t, " ")) {
        if (ty_words_mode) {                                /* a space takes the typed word only when it is a whole BIP-39 word */
            const char *p = ty_prefix(); if (!*p) return;
            bool whole = false; for (int i = 0; i < BIP39_WORD_COUNT && !whole; i++) whole = !strcmp(BIP39_WORDLIST_ENGLISH[i], p);
            if (!whole) return;
        } else if (ty_n && ty[ty_n - 1] == ' ') return;
        if (ty_n + 1 < sizeof ty) { ty[ty_n++] = ' '; ty[ty_n] = 0; }
    } else if (ty_n + 2 < sizeof ty) {
        if (ty_words_mode && (ty_digits || ty_word_count() > ty_need || (ty_word_count() == ty_need && ty_n && ty[ty_n - 1] == ' '))) return;
        char c = t[0]; if (ty_shift && c >= 'a' && c <= 'z') { c = (char)(c - 32); ty_shift = false; }
        ty[ty_n++] = c; ty[ty_n] = 0;
    }
    ty_paint();
}
static void ty_paint(void) {
    if (!ty_text) return;
    const char *const *ks = ty_digits ? KEY_DIG : KEY_LET;
    for (int k = 0; k < KEYS; k++) {
        char lab[8]; const char *t = ks[k];
        if (!strcmp(t, " ")) t = "space"; else if (!strcmp(t, "<")) t = LV_SYMBOL_BACKSPACE; else if (!strcmp(t, "^")) t = LV_SYMBOL_UP;
        snprintf(lab, sizeof lab, "%s", t);
        if (ty_shift && lab[0] >= 'a' && lab[0] <= 'z' && !lab[1]) lab[0] = (char)(lab[0] - 32);
        lv_label_set_text(lv_obj_get_child(ty_keys[k], 0), !strcmp(t, "space") ? "_" : lab);
    }
    lv_obj_set_style_bg_opa(ty_keys[28], ty_shift ? LV_OPA_COVER : 40, 0);
    char shown[720];                                        /* the end of what is typed, with a bar where the next letter goes */
    const char *tail = ty_n > 64 ? ty + ty_n - 60 : ty; while (tail != ty && *tail != ' ') tail++;
    snprintf(shown, sizeof shown, "%s%s|", tail != ty ? "... " : "", tail);
    lv_label_set_text(ty_text, ty_n ? shown : ty_words_mode ? "Type the first word|" : ty_pass_mode ? "Type the passphrase|" : "Type any text|");
    if (ty_words_mode) {                                    /* the words that fit what is typed */
        const char *p = ty_prefix(); size_t pl = strlen(p); int m = 0;
        for (int i = 0; i < BIP39_WORD_COUNT && m < 3 && pl; i++)
            if (!strncmp(BIP39_WORDLIST_ENGLISH[i], p, pl)) { lv_label_set_text(lv_obj_get_child(ty_sugg[m], 0), BIP39_WORDLIST_ENGLISH[i]); lv_obj_remove_flag(ty_sugg[m], LV_OBJ_FLAG_HIDDEN); m++; }
        for (; m < 3; m++) lv_obj_add_flag(ty_sugg[m], LV_OBJ_FLAG_HIDDEN);
        int have = ty_word_count(); if (*p) have--;
        char note[64];
        if (have >= ty_need) snprintf(note, sizeof note, mnemonic_check_n() ? "All %d words: they add up" : "These words don't add up: check them against your paper", ty_need);
        else snprintf(note, sizeof note, "Word %d of %d", have + 1, ty_need);
        lv_label_set_text(ty_note, note);
    }
}
static void ty_gone(lv_event_t *e) { ty_text = NULL; }
static void ty_use(int a);
static const item ty_items[] = { { "Use these words", NULL, ty_use } };
static void build_keyboard(lv_obj_t *s, const struct node *self);
static const struct node n_type_kb = { "Type the words", NULL, ty_items, 1, build_keyboard, true, CR + 82 };
static const struct node n_type_text = { "Your words", NULL, ty_items, 1, build_keyboard, true, CR + 82 };
static void build_keyboard(lv_obj_t *s, const struct node *self) {
    if (!node_back) { ty[0] = 0; ty_n = 0; ty_shift = ty_digits = false; }
    for (int k = 0; k < KEYS; k++) {                        /* round the glass, starting at the top */
        int slot = k < 13 ? k : k + 1;                      /* one slot left empty, under the version label */
        float a = (float)slot / (KEYS + 1) * 6.2832f, d = CR - 19;
        lv_obj_t *b = ty_keys[k] = lv_obj_create(s); lv_obj_remove_style_all(b);
        lv_obj_set_size(b, 32, 32); lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_pos(b, (int32_t)lrintf(CR + d * sinf(a) - 16), (int32_t)lrintf(CR - d * cosf(a) - 16));
        lv_obj_set_style_bg_color(b, hx(scr.ink), 0); lv_obj_set_style_bg_opa(b, 40, 0);
        lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
        lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_ext_click_area(b, 2);
        lv_obj_add_event_cb(b, ty_key, LV_EVENT_CLICKED, (void *)(intptr_t)k);
        lv_obj_t *l = lv_label_create(b); lv_obj_set_style_text_font(l, k >= 26 ? &lv_font_montserrat_12 : &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(l, hx(scr.ink), 0); lv_obj_set_style_text_color(l, hx(scr.bg), LV_STATE_PRESSED); lv_obj_center(l);
    }
    ty_text = text(s, "", &lv_font_montserrat_16, 220, hx(scr.ink));
    lv_obj_set_height(ty_text, ty_words_mode ? 72 : 110); lv_obj_align(ty_text, LV_ALIGN_TOP_MID, 0, ty_words_mode ? 66 : 70);
    lv_label_set_long_mode(ty_text, LV_LABEL_LONG_WRAP);
    lv_obj_add_event_cb(ty_text, ty_gone, LV_EVENT_DELETE, NULL);
    ty_note = text(s, "", &lv_font_montserrat_12, 210, QUIET(170)); lv_obj_align(ty_note, LV_ALIGN_TOP_MID, 0, 46);
    for (int m = 0; m < 3; m++) {                           /* the words that fit, as small pills */
        lv_obj_t *c = ty_sugg[m] = lv_obj_create(s); lv_obj_remove_style_all(c);
        lv_obj_set_size(c, LV_SIZE_CONTENT, 30); lv_obj_set_style_pad_hor(c, 10, 0); lv_obj_set_style_radius(c, 15, 0);
        lv_obj_set_style_bg_color(c, hx(scr.ink), 0); lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
        lv_obj_add_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(c, ty_take, LV_EVENT_CLICKED, NULL);
        lv_obj_t *l = lv_label_create(c); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, hx(scr.bg), 0); lv_obj_center(l);
        lv_obj_align(c, LV_ALIGN_TOP_MID, (m - 1) * 82, 150);
    }
    if (!ty_words_mode) for (int m = 0; m < 3; m++) lv_obj_add_flag(ty_sugg[m], LV_OBJ_FLAG_HIDDEN);
    ty_paint();
    marbles(s, self, node_back, 0);
}
static void type_text_mode(int a) { ty_words_mode = false; ty_pass_mode = false; }
static void type_words_mode(int count) { ty_words_mode = true; ty_pass_mode = false; ty_need = count; }
static const struct node n_write;
static void ty_use(int a) {
    while (ty_n && ty[ty_n - 1] == ' ') ty[--ty_n] = 0;
    if (ty_words_mode) {
        if (ty_word_count() != ty_need || !mnemonic_check(ty)) return;
        snprintf(w_words, sizeof w_words, "%s", ty); w_phrase[0] = 0; wallet_open();
    } else if (ty_pass_mode) {                            /* the hidden wallet: the same words with this passphrase */
        snprintf(w_pass, sizeof w_pass, "%s", ty); memzero(ty, sizeof ty); ty_n = 0; wallet_open();
    } else {
        char n[900]; if (!phrase_normalise(ty, n, sizeof n)) return;   /* nothing that counts typed yet */
        snprintf(w_src, sizeof w_src, "%s", ty);
        if (nav_top + 1 < NAV_MAX) { nav[nav_top].pressed = 0; nav_top++; memset(&nav[nav_top], 0, sizeof nav[nav_top]); nav[nav_top].n = &n_write;
            nav[nav_top].l = mm_n ? mm[0].c : scr; nav[nav_top].pressed = -1; show_node(false); }
    }
}

/* ---------------- new words: Mnemonic phrase, and Spin a seed ----------------
   Mnemonic phrase: BIP-39 words from the chip's own random numbers (its hardware generator, with the radio's
   noise source on while it reads). Spin a seed: you spin a wheel of 32 numbers; every stop, how fast it went and
   when it stopped are mixed with the chip's random numbers, so a weak spin can never make the seed weaker. */
static char nw_words[300]; static int nw_count = 12;
static void words_grid(lv_obj_t *s, const char *words, int y0) {   /* numbered, two columns, the first half on the left */
    char ws[24][16]; int count = 0;
    for (const char *w = words; *w && count < 24; ) { int k = 0; while (w[k] && w[k] != ' ' && k < 15) { ws[count][k] = w[k]; k++; } ws[count++][k] = 0; w += k; while (*w == ' ') w++; }
    int rows = (count + 1) / 2, lh = count > 12 ? 15 : 22;
    const lv_font_t *f = count > 12 ? &lv_font_montserrat_12 : &lv_font_montserrat_16;
    for (int i = 0; i < count; i++) {
        char line[32]; snprintf(line, sizeof line, "%d  %s", i + 1, ws[i]);
        lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, line);
        lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
        lv_obj_set_pos(l, i < rows ? 70 : 190, y0 + (i % rows) * lh);
    }
}
static void chip_random(uint8_t *b, size_t n) {
    bootloader_random_enable(); esp_fill_random(b, n); bootloader_random_disable();
}
static void words_from(const uint8_t *ent, int count) {
    const char *m = mnemonic_from_data(ent, count == 24 ? 32 : 16);
    snprintf(nw_words, sizeof nw_words, "%s", m ? m : ""); mnemonic_clear();
}
static void new_words(int a) { uint8_t e[32]; chip_random(e, sizeof e); words_from(e, nw_count); memset(e, 0, sizeof e); }
static void use_new_words(int a) { snprintf(w_words, sizeof w_words, "%s", nw_words); w_phrase[0] = 0; wallet_open(); }
static lv_obj_t *nw_screen;
static void build_new_words(lv_obj_t *s, const struct node *self);
static void another_words(int a) { new_words(0); if (nw_screen) { show_same(); } }
static const item nw_items[] = { { "Use these words", NULL, use_new_words }, { "New words", NULL, another_words } };
static const struct node n_new_words = { "Your words", NULL, nw_items, 2, build_new_words, true };
static void build_new_words(lv_obj_t *s, const struct node *self) {
    nw_screen = s;
    title(s, self->title);
    lv_obj_t *h = text(s, "Write them on paper, in this order", &lv_font_montserrat_12, 250, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 54);
    words_grid(s, nw_words, nw_count > 12 ? 74 : 80);
    marbles(s, self, node_back, 0);
}
static void pick_12(int a) { nw_count = a; new_words(0); }

/* the wheel */
#define SPIN_N 32
static lv_obj_t *sp_wheel, *sp_num[SPIN_N], *sp_note; static lv_timer_t *sp_timer;
static float sp_ang, sp_vel, sp_last_a; static bool sp_down, sp_moving; static uint32_t sp_t;
static int sp_done, sp_need; static char sp_trail[64];
static SHA256_CTX sp_hash;
#define SPIN_RING_R 128                                    /* 32 numbers 25 px apart: none touch, the lowest clear of Back */
#define SPIN_CY 150                                         /* the ring's middle on the glass */
#define SPIN_RING_DY (SPIN_CY - BACK_DOME_TOP / 2)          /* from the middle of the wheel area, which ends at Back */
static void sp_paint(void) {
    for (int i = 0; i < SPIN_N; i++) {
        float a = sp_ang + i * 6.2832f / SPIN_N;             /* each number centred on the ring, the same gap between all */
        lv_obj_align(sp_num[i], LV_ALIGN_CENTER, (int32_t)lrintf(SPIN_RING_R * sinf(a)), (int32_t)lrintf(SPIN_RING_DY - SPIN_RING_R * cosf(a)));
    }
}
static int sp_top(void) {                                   /* the number under the marker at the top */
    float a = fmodf(-sp_ang, 6.2832f); if (a < 0) a += 6.2832f;
    return (int)lrintf(a / (6.2832f / SPIN_N)) % SPIN_N;
}
static void sp_stopped(void) {
    int n = sp_top();
    uint64_t now = (uint64_t)esp_timer_get_time();
    sha256_Update(&sp_hash, (const uint8_t *)&n, sizeof n); sha256_Update(&sp_hash, (const uint8_t *)&now, sizeof now);
    sp_done++;
    char t[8]; snprintf(t, sizeof t, " %d", n); size_t l = strlen(sp_trail); if (l > 40) memmove(sp_trail, sp_trail + l - 30, 31); strncat(sp_trail, t, sizeof sp_trail - strlen(sp_trail) - 1);
    if (sp_done >= sp_need) {                              /* enough: the words */
        uint8_t ex[32], d[32]; chip_random(ex, sizeof ex); sha256_Update(&sp_hash, ex, sizeof ex); sha256_Final(&sp_hash, d);
        words_from(d, nw_count); memset(d, 0, sizeof d); memset(ex, 0, sizeof ex);
        if (nav_top + 1 < NAV_MAX) { nav_top++; memset(&nav[nav_top], 0, sizeof nav[nav_top]); nav[nav_top].n = &n_new_words;
            nav[nav_top].l = (look){ scr.ink, scr.bg }; nav[nav_top].pressed = -1; show_node(false); }
        return;
    }
    lv_label_set_text_fmt(sp_note, sp_trail[0] ? "Spin %d of %d:%s" : "Spin %d of %d", sp_done + 1, sp_need, sp_trail);
}
static void sp_tick(lv_timer_t *t) {
    if (!sp_wheel) return;
    if (!sp_down && sp_moving) {
        sp_ang += sp_vel * 0.016f; sp_vel *= 0.985f;
        if (fabsf(sp_vel) < 0.4f) { sp_moving = false; sp_vel = 0; sp_stopped(); if (!sp_wheel) return; }
    }
    sp_paint();
}
static float sp_angle_of(lv_point_t p) { return atan2f((float)(p.x - CR), (float)(CR - 34 - p.y)); }
static void sp_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float a = sp_angle_of(p);
    if (c == LV_EVENT_PRESSED) { sp_down = true; sp_last_a = a; sp_t = lv_tick_get(); return; }
    if (c == LV_EVENT_PRESSING) {
        float d = a - sp_last_a; if (d > 3.1416f) d -= 6.2832f; if (d < -3.1416f) d += 6.2832f;
        uint32_t ms = lv_tick_elaps(sp_t); sp_t = lv_tick_get(); sp_last_a = a; sp_ang += d;
        if (ms) { float v = d * 1000 / ms; sp_vel = (sp_vel * (sp_vel * v > 0 ? 1 : 0)) * 0.5f + v * 0.5f; }   /* a swipe the same way adds to the spin */
        if (fabsf(d) > 0.01f) sp_moving = true;
        return;
    }
    sp_down = false;
    if (sp_moving && fabsf(sp_vel) < 0.4f) { sp_moving = false; sp_stopped(); }
}
static void sp_gone(lv_event_t *e) { sp_wheel = NULL; if (sp_timer) { lv_timer_delete(sp_timer); sp_timer = NULL; } }
static void build_spin(lv_obj_t *s, const struct node *self) {
    if (!node_back) { sp_done = 0; sp_trail[0] = 0; sp_ang = sp_vel = 0; sp_moving = false; sha256_Init(&sp_hash);
        uint8_t ex[32]; chip_random(ex, sizeof ex); sha256_Update(&sp_hash, ex, sizeof ex); memset(ex, 0, sizeof ex); }
    sp_need = (nw_count * 32 / 3 + 4) / 5;                 /* 5 bits a spin: 26 for 12 words, 52 for 24 */
    lv_obj_t *w = sp_wheel = lv_obj_create(s); lv_obj_remove_style_all(w);
    lv_obj_set_size(w, 2 * CR, BACK_DOME_TOP); lv_obj_set_pos(w, 0, 0);
    lv_obj_add_flag(w, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(w, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(w, sp_touch, LV_EVENT_RELEASED, NULL); lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_add_event_cb(w, sp_gone, LV_EVENT_DELETE, NULL);
    for (int i = 0; i < SPIN_N; i++) {
        lv_obj_t *l = sp_num[i] = lv_label_create(w); char t[4]; snprintf(t, sizeof t, "%d", i); lv_label_set_text(l, t);
        lv_obj_set_width(l, 28); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
    }
    lv_obj_t *mk = lv_label_create(w); lv_label_set_text(mk, LV_SYMBOL_UP); lv_obj_set_style_text_color(mk, hx(scr.ink), 0);
    lv_obj_align(mk, LV_ALIGN_CENTER, 0, SPIN_RING_DY - SPIN_RING_R + 22);   /* just inside the ring, under the top number */
    lv_obj_t *t = text(w, "Swipe to spin", &lv_font_montserrat_20, 180, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 104);
    sp_note = text(w, "", &lv_font_montserrat_14, 180, QUIET(180)); lv_obj_align(sp_note, LV_ALIGN_TOP_MID, 0, 134);
    lv_label_set_text_fmt(sp_note, sp_trail[0] ? "Spin %d of %d:%s" : "Spin %d of %d", sp_done + 1, sp_need, sp_trail);
    lv_obj_t *h = text(w, "Hold still to stop it. Each stop adds 5 bits, mixed with the chip's own noise.", &lv_font_montserrat_12, 170, QUIET(170));
    lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 182);              /* 1.1's words, inside the ring */
    sp_paint();
    if (!sp_timer) sp_timer = lv_timer_create(sp_tick, 16, NULL);
    back_only(s);
}

/* ---------------- Your wallet: keys, coins, addresses, the watch key ---------------- */
static hd_node w_master; static ed_node w_ed; static bool w_keys;
static void wallet_keys(void) {                             /* the keys of the open wallet, from its words and passphrase */
    uint8_t seed[64]; w_keys = seed_from_words(w_words, w_pass, seed);
    if (w_keys) { hd_from_seed(&w_master, seed, 64); ed_from_seed(&w_ed, seed); }
    memzero(seed, sizeof seed);
}
static void wallet_forget(void) {
    memzero(w_words, sizeof w_words); memzero(w_phrase, sizeof w_phrase); memzero(w_src, sizeof w_src); memzero(w_pass, sizeof w_pass);
    hd_wipe(&w_master); memzero(&w_ed, sizeof w_ed); w_keys = false; have_wallet = false;
}
/* coin marbles take palette looks like every marble, the logo in the marble's writing (Ofir: every marble is a palette
   colour and its inverse; no white) */
extern const lv_image_dsc_t logo_btc, logo_eth, logo_xrp, logo_sol, logo_trx, logo_doge, logo_xlm, logo_zec, logo_ltc, logo_near,
    logo_atom, logo_algo, logo_kas, logo_vet, logo_dash, logo_rune;
static const lv_image_dsc_t *const COIN_LOGO[AC_COUNT] = { &logo_btc, &logo_eth, &logo_xrp, &logo_sol, &logo_trx, &logo_doge, &logo_xlm,
    &logo_zec, &logo_ltc, &logo_near, &logo_atom, &logo_algo, &logo_kas, &logo_vet, &logo_dash, &logo_rune };
static const char *const COIN_TICKER[AC_COUNT] = { "BTC", "ETH", "XRP", "SOL", "TRX", "DOGE", "XLM", "ZEC", "LTC", "NEAR", "ATOM", "ALGO", "KAS", "VET", "DASH", "RUNE" };
static int coins_shown(void) { return setting_int("coins", 0x3F); }   /* Choose coins: the first six to start, as on paper */

/* A QR code has no square behind it (Ofir on 1.2.8: "QRs should not have that white square around them"): its dark
   modules are drawn straight on the screen, with the screen's own colour as the quiet zone round it. So a screen
   with a code is in a light look with dark writing at 7:1 or more, even at the bottom of its sheen: the screen's
   own look if it is light, else its inverse, else the base pair. */
static look qr_look(look l) {
    look c = is_light(l.bg) ? l : (look){ l.ink, l.bg };
    uint32_t low = lv_color_to_u32(lv_color_darken(hx(c.bg), 26)) & ((1u << 24) - 1);   /* the sheen's darkest part */
    if (!is_light(c.bg) || contrast(low, c.ink) < 7) c = (look){ BASE_LIGHT, BASE_DARK };
    return c;
}
static uint8_t *qr_buf; static int qr_px; static bool qr_on_screen;
/* A code: its dark modules in the screen's writing, the screen itself between them and round them (no square, no
   white). The quiet edge a reader needs is the plain screen, so it may lie outside box: box holds the modules alone,
   each a whole number of pixels. QR_FULL is the biggest square that fits in the glass between the title line and the
   Back dome (Ofir 06:31: a detailed code "should occupy more of the screen"); the watch key, the densest, uses it. */
#define QR_FULL 244
#define QR_FULL_Y 50
static lv_obj_t *qr_show(lv_obj_t *s, const char *text, int box, int y) {
    static uint8_t tmp[qrcodegen_BUFFER_LEN_MAX], mod[qrcodegen_BUFFER_LEN_MAX];
    if (!qrcodegen_encodeText(text, tmp, mod, qrcodegen_Ecc_LOW, 1, 40, qrcodegen_Mask_AUTO, true)) return NULL;
    int n = qrcodegen_getSize(mod), q = STY_QR_QUIET, cell = box / n; if (cell < 1) cell = 1;
    int px = cell * (n + 2 * q);
    if (!qr_buf || px > qr_px) { free(qr_buf); qr_buf = malloc((size_t)px * px * 4); qr_px = px; }
    if (!qr_buf) return NULL;
    uint32_t D = scr.ink;                                    /* the screen's writing; the screen itself shows between */
    memset(qr_buf, 0, (size_t)px * px * 4);
    for (int yy = 0; yy < n; yy++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(mod, x, yy))
        for (int dy = 0; dy < cell; dy++) for (int dx = 0; dx < cell; dx++) {
            uint8_t *o = qr_buf + (((q + yy) * cell + dy) * px + (q + x) * cell + dx) * 4;
            o[0] = D & 255; o[1] = D >> 8 & 255; o[2] = D >> 16 & 255; o[3] = 255; }
    lv_obj_t *cv = lv_canvas_create(s);
    lv_canvas_set_buffer(cv, qr_buf, px, px, LV_COLOR_FORMAT_ARGB8888); qr_on_screen = true;
    lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, y + (box - px) / 2);   /* the modules centred in box */
    lv_obj_remove_flag(cv, LV_OBJ_FLAG_CLICKABLE);
    return cv;
}

/* Coins: a marble per coin in its own colours */
static item coin_items[AC_COUNT + 1]; static struct node n_coins_dyn;
static int cur_coin; static uint32_t cur_index;
static const struct node n_address, n_choose;
static void coin_pick(int c) { cur_coin = c; cur_index = 0; }
static void coins_fill(void) {
    int n = 0, mask = coins_shown();
    for (int c = 0; c < AC_COUNT; c++) if (mask & (1 << c))
        coin_items[n++] = (item){ COIN_TICKER[c], &n_address, coin_pick, c, 0, 0, COIN_LOGO[c] };
    coin_items[n++] = (item){ "Choose coins", &n_choose };
    n_coins_dyn = (struct node){ "Coins", NULL, coin_items, n, NULL };
}
static void build_address(lv_obj_t *s, const struct node *self) {
    title(s, APP_COINS[cur_coin].name);
    char a[160] = "";
    if (!w_keys || !app_address(&w_master, &w_ed, cur_coin, cur_index, a, sizeof a)) snprintf(a, sizeof a, "No address");
    qr_show(s, a, 140, 60);
    lv_obj_t *t = text(s, a, &lv_font_montserrat_12, 230, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 222);
    char path[48]; app_path_text(cur_coin, cur_index, path, sizeof path);
    lv_obj_t *pl = text(s, path, &lv_font_montserrat_12, 200, QUIET(160)); lv_obj_align(pl, LV_ALIGN_TOP_MID, 0, 32 + 14);
    lv_obj_add_flag(pl, LV_OBJ_FLAG_HIDDEN);              /* the path is for Learn; the screen stays clear */
    marbles(s, self, node_back, 0);
}
static void next_address(int a) { cur_index++; show_same(); }
static const item address_items[] = { { "Next address", NULL, next_address } };
static const struct node n_address = { "Address", NULL, address_items, 1, build_address, true, .qr = true };
/* Choose coins: a check mark for each */
static void choose_tap(lv_event_t *e) {
    int c = (int)(intptr_t)lv_event_get_user_data(e), m = coins_shown() ^ (1 << c);
    if (!m) return;                                         /* one at least */
    setting_save_int("coins", m); click_play();
    lv_obj_t *tick = lv_obj_get_child(lv_event_get_target(e), 0);
    lv_obj_set_style_bg_opa(tick, (m >> c) & 1 ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_t *mk = lv_obj_get_child(tick, 0); if ((m >> c) & 1) lv_obj_remove_flag(mk, LV_OBJ_FLAG_HIDDEN); else lv_obj_add_flag(mk, LV_OBJ_FLAG_HIDDEN);
    coins_fill();
}
static void build_choose(lv_obj_t *s, const struct node *self) {
    title(s, self->title);
    lv_obj_t *col = lv_obj_create(s); lv_obj_remove_style_all(col);
    lv_obj_set_size(col, 240, 200); lv_obj_align(col, LV_ALIGN_TOP_MID, 0, 58);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN); lv_obj_set_scroll_dir(col, LV_DIR_VER);
    lv_obj_set_style_pad_row(col, 4, 0); lv_obj_set_scrollbar_mode(col, LV_SCROLLBAR_MODE_AUTO);
    int m = coins_shown();
    for (int c = 0; c < AC_COUNT; c++) {
        lv_obj_t *row = lv_obj_create(col); lv_obj_remove_style_all(row); lv_obj_set_size(row, 230, 34);
        lv_obj_add_flag(row, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_add_event_cb(row, choose_tap, LV_EVENT_CLICKED, (void *)(intptr_t)c);
        lv_obj_t *t = lv_obj_create(row); lv_obj_remove_style_all(t); lv_obj_set_size(t, 26, 26); lv_obj_set_style_radius(t, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_border_width(t, 2, 0); lv_obj_set_style_border_color(t, hx(scr.ink), 0); lv_obj_set_style_bg_color(t, hx(scr.ink), 0);
        lv_obj_set_style_bg_opa(t, (m >> c) & 1 ? LV_OPA_COVER : LV_OPA_TRANSP, 0); lv_obj_align(t, LV_ALIGN_LEFT_MID, 4, 0);
        lv_obj_remove_flag(t, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_t *mk = lv_label_create(t); lv_label_set_text(mk, LV_SYMBOL_OK); lv_obj_set_style_text_color(mk, hx(scr.bg), 0); lv_obj_center(mk);
        lv_obj_set_style_text_font(mk, &lv_font_montserrat_12, 0); if (!((m >> c) & 1)) lv_obj_add_flag(mk, LV_OBJ_FLAG_HIDDEN);
        lv_obj_t *im = lv_image_create(row); lv_image_set_src(im, COIN_LOGO[c]); lv_obj_set_style_image_recolor(im, hx(scr.ink), 0);
        lv_obj_set_style_image_recolor_opa(im, LV_OPA_COVER, 0); lv_image_set_scale(im, 160); lv_obj_align(im, LV_ALIGN_LEFT_MID, 36, 0);
        lv_obj_t *l = lv_label_create(row); lv_label_set_text(l, APP_COINS[c].name); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0);
        lv_obj_set_style_text_color(l, hx(scr.ink), 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, 70, 0);
    }
    back_only(s);
}
static const struct node n_choose = { "Choose coins", NULL, NULL, 0, build_choose };
static void build_coins(lv_obj_t *s, const struct node *self) {   /* the marbles change with Choose coins */
    coins_fill(); title(s, "Coins"); marbles(s, &n_coins_dyn, node_back, 0);
}
static const struct node n_coins = { "Coins", NULL, NULL, 0, build_coins };

/* Watch key: the public keys, for the app's watch-only wallet */
static void build_watch(lv_obj_t *s, const struct node *self) {
    lv_obj_t *h = text(s, "In the app: Scan watch key", &lv_font_montserrat_12, 200, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 28);   /* in the title's place */
    static char t[1400]; t[0] = 0;
    if (w_keys) view_key(&w_master, t, sizeof t);
    if (!t[0] || !qr_show(s, t, QR_FULL, QR_FULL_Y)) { lv_obj_t *l = text(s, "No watch key", &lv_font_montserrat_16, 220, hx(scr.ink)); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 120); }
    back_only(s);
}
/* Private key: asks first, shows for a short time, then hides */
static lv_timer_t *pk_timer;
static void pk_hide(lv_timer_t *t) { lv_timer_delete(pk_timer); pk_timer = NULL; back_go(); }
static void pk_gone(lv_event_t *e) { if (pk_timer) { lv_timer_delete(pk_timer); pk_timer = NULL; } }
static void build_pk_show(lv_obj_t *s, const struct node *self) {
    title(s, "Private keys");
    lv_obj_t *col = lv_obj_create(s); lv_obj_remove_style_all(col);
    lv_obj_set_size(col, 250, 200); lv_obj_align(col, LV_ALIGN_TOP_MID, 0, 58);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN); lv_obj_set_scroll_dir(col, LV_DIR_VER); lv_obj_set_style_pad_row(col, 6, 0);
    lv_obj_add_event_cb(col, pk_gone, LV_EVENT_DELETE, NULL);
    int m = coins_shown();
    for (int c = 0; c < AC_COUNT; c++) if (m & (1 << c)) {
        char k[200]; const char *kind = ""; if (!w_keys || !app_secret(&w_master, &w_ed, c, 0, k, sizeof k, &kind)) continue;
        char line[260]; snprintf(line, sizeof line, "%s (%s)\n%s", APP_COINS[c].name, kind, k); memzero(k, sizeof k);
        lv_obj_t *l = lv_label_create(col); lv_label_set_text(l, line); memzero(line, sizeof line);
        lv_obj_set_width(l, 240); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
    }
    pk_timer = lv_timer_create(pk_hide, 30000, NULL);   /* hidden again after 30 s */
    back_only(s);
}
static const struct node n_pk_show = { "Private keys", NULL, NULL, 0, build_pk_show };
static const item pk_items[] = { { "Show them for 30 s", &n_pk_show } };
static const struct node n_private = { "Private key", "Anyone who sees a private key can spend from it. Check no one is looking", pk_items, 1, NULL };
/* Remove the wallet: asks first */
static void remove_now(int a) { if (puck_seed_exists()) puck_seed_wipe(); wallet_forget(); go_home(); }
static const item remove_items[] = { { "Remove it", NULL, remove_now } };
static const struct node n_remove = { "Remove the wallet", "It goes from the puck. Your paper is the way back to it", remove_items, 1, NULL };
/* Hidden wallet: a passphrase on top of the words, typed on the ring */
static void hidden_mode(int a) { ty_words_mode = false; ty_pass_mode = true; }

/* Your wallet > Seed words and Your phrase */
static void build_seed_words(lv_obj_t *s, const struct node *self) {
    title(s, self->title);
    char ws[24][16]; int count = 0;                         /* in order, numbered, two columns as on paper */
    for (const char *w = w_words; *w && count < 24; ) { int k = 0; while (w[k] && w[k] != ' ' && k < 15) { ws[count][k] = w[k]; k++; } ws[count++][k] = 0; w += k; while (*w == ' ') w++; }
    int rows = (count + 1) / 2, lh = count > 12 ? 16 : 22;
    const lv_font_t *f = count > 12 ? &lv_font_montserrat_12 : &lv_font_montserrat_16;
    for (int i = 0; i < count; i++) {
        char line[32]; snprintf(line, sizeof line, "%d  %s", i + 1, ws[i]);
        lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, line);
        lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
        lv_obj_set_pos(l, i < rows ? 68 : 190, (count > 12 ? 56 : 66) + (i % rows) * lh);
    }
    if (!count) { lv_obj_t *l = text(s, "No words: this wallet came from the puck's own store", &lv_font_montserrat_14, 220, QUIET(170)); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 120); }
    back_only(s);
}
static void build_phrase_from(lv_obj_t *s, const struct node *self) {
    title(s, self->title);
    if (w_phrase[0]) { poem_parse(w_phrase); poem_area(s, 62, 190, false); }
    else { lv_obj_t *l = text(s, "This wallet was brought as seed words, so it has no phrase", &lv_font_montserrat_14, 220, QUIET(170)); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 120); }
    back_only(s);
}



/* ================= the 1.1 settings screens, kept as they looked (Ofir 05:29) =================
   A leaf setting is a screen of its own: a question, the choices, and Done in a dome at the bottom edge that drops
   in, growing as it falls, and rests at the rim. Its colours are the screen's own pair. */
static void dome_tap(lv_event_t *e) { click_play(); void (*f)(void) = (void (*)(void))lv_event_get_user_data(e); if (f) f(); else back_go(); }
static lv_obj_t *dome(lv_obj_t *s, const char *t, bool quiet, int top, void (*then)(void)) {
    lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_ADV_HITTEST); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(b, dome_tap, LV_EVENT_CLICKED, (void *)then);
    dome_draw(b, t, quiet, top);
    return b;
}
/* Back, the same dome on every screen (Ofir 06:13: "the done buttons are actually back buttons"): settings save as
   they change, so leaving a leaf screen is just going back. Marble screens draw it as their Back marble. */
static lv_obj_t *back_dome(lv_obj_t *s) { return dome(s, BACK_WORD, false, BACK_DOME_TOP, NULL); }
static lv_obj_t *muted(lv_obj_t *s, const char *t, const lv_font_t *f, int w) { return text(s, t, f, w, QUIET(168)); }
/* the picker's circles as 1.1 drew them: the chosen one in the screen's writing with the screen's colour on it */
static void pk_paint(lv_obj_t *b, bool on) {
    lv_obj_set_style_bg_opa(b, on ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_t *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_text_color(l, on ? hx(scr.bg) : hx(scr.ink), 0); lv_obj_set_style_text_opa(l, on ? LV_OPA_COVER : 217, 0);
}
static lv_obj_t *pk_circle(lv_obj_t *s, int d, const char *t, const lv_font_t *f, lv_event_cb_t cb, intptr_t arg) {
    lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b);
    lv_obj_set_size(b, d, d); lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(b, hx(scr.ink), 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_ext_click_area(b, 12);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_center(l);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, (void *)arg);
    return b;
}
/* Letters: Aa or AA */
static lv_obj_t *caps_b[2];
static void caps_paint(void) { for (int i = 0; i < 2; i++) pk_paint(caps_b[i], i == set_caps); }
static void caps_pick(lv_event_t *e) { set_caps = (int)(intptr_t)lv_event_get_user_data(e); setting_save_int("caps", set_caps); click_play(); caps_paint(); }
static void build_letters(lv_obj_t *s, const struct node *self) {
    lv_obj_t *t = text(s, "Words on the marbles", &lv_font_montserrat_16, 220, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 70);
    static const char *const look_[2] = { "Aa", "AA" }, *const name[2] = { "Normal", "Capitals" };
    for (int i = 0; i < 2; i++) {
        lv_obj_t *b = caps_b[i] = pk_circle(s, 84, look_[i], &lv_font_montserrat_28, caps_pick, i); lv_obj_align(b, LV_ALIGN_CENTER, i ? 56 : -56, -10);
        lv_obj_t *n = muted(s, name[i], &lv_font_montserrat_14, 100); lv_obj_align_to(n, b, LV_ALIGN_OUT_BOTTOM_MID, 0, 8);
    }
    caps_paint(); back_dome(s);
}
/* Inertia, Attraction, Double-tap zoom: numbers in a row, the chosen one bigger with its mark */
typedef struct { const char *q, *lo, *hi, *key; int n; const int *v; int def; bool mark; void (*apply)(int); } row_pick;
static const row_pick *rp; static lv_obj_t *rp_b[6];
static int rp_now(void) { return setting_int(rp->key, rp->def); }
static void rp_paint(void) {
    int cur = rp_now(), gap = rp->n > 5 ? 46 : 54;
    for (int i = 0; i < rp->n; i++) {
        bool on = rp->v[i] == cur; pk_paint(rp_b[i], on);
        int sz = on ? STY_PICKER_ON + 10 : STY_PICKER_OFF + 10;
        lv_obj_set_size(rp_b[i], sz, sz); lv_obj_align(rp_b[i], LV_ALIGN_CENTER, (int32_t)((i - (rp->n - 1) / 2.0f) * gap), -10);
        char t[12]; snprintf(t, sizeof t, on && rp->mark ? "%d" STY_PICKER_MARK : "%d", rp->v[i]);
        lv_label_set_text(lv_obj_get_child(rp_b[i], 0), t); lv_obj_center(lv_obj_get_child(rp_b[i], 0));
    }
}
static void rp_pick(lv_event_t *e) { int v = rp->v[(int)(intptr_t)lv_event_get_user_data(e)]; setting_save_int(rp->key, v); if (rp->apply) rp->apply(v); click_play(); rp_paint(); }
static void build_row_pick(lv_obj_t *s, const row_pick *d) {
    rp = d;
    lv_obj_t *t = text(s, d->q, &lv_font_montserrat_16, 230, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 70);
    for (int i = 0; i < d->n; i++) rp_b[i] = pk_circle(s, 50, "", d->n > 5 ? &lv_font_montserrat_16 : &lv_font_montserrat_20, rp_pick, i);
    if (d->lo) { lv_obj_t *a = muted(s, d->lo, &lv_font_montserrat_14, 80); lv_obj_align(a, LV_ALIGN_CENTER, -112, 34); }
    if (d->hi) { lv_obj_t *z = muted(s, d->hi, &lv_font_montserrat_14, 80); lv_obj_align(z, LV_ALIGN_CENTER, 112, 34); }
    rp_paint(); back_dome(s);
}
static void apply_inertia(int v) { set_inertia = v; } static void apply_attract(int v) { set_attract = v; }
static const int V5[] = { 1, 2, 3, 4, 5 }, VZ[] = { 10, 20, 30, 50, 100, 200 };
static const row_pick RP_INERTIA = { "How far a thrown marble glides", "Short", "Long", "inertia", 5, V5, SET_DEF_INERTIA, true, apply_inertia };
static const row_pick RP_ATTRACT = { "How strongly the marbles fall", "Light", "Strong", "attract", 5, V5, SET_DEF_ATTRACT, true, apply_attract };
static const row_pick RP_ZOOM = { "How far a double tap zooms in, in percent", "Less", "More", "tapzoom", 6, VZ, SET_DEF_TAPZOOM, false, NULL };
static void build_inertia(lv_obj_t *s, const struct node *self) { build_row_pick(s, &RP_INERTIA); }
static void build_attract(lv_obj_t *s, const struct node *self) { build_row_pick(s, &RP_ATTRACT); }
static void build_tapzoom(lv_obj_t *s, const struct node *self) { build_row_pick(s, &RP_ZOOM); }
/* Brightness: an arc round the edge, 5% steps, 5 the least */
static lv_obj_t *bright_pct;
static void bright_ev(lv_event_t *e) {
    lv_obj_t *a = lv_event_get_target(e); lv_event_code_t c = lv_event_get_code(e);
    int v = ((int)lv_arc_get_value(a) + 2) / 5 * 5; if (v < 5) v = 5;
    if (c == LV_EVENT_VALUE_CHANGED) { lv_arc_set_value(a, v); display_backlight(v); lv_label_set_text_fmt(bright_pct, "%d%%", v); }
    else if (c == LV_EVENT_RELEASED) setting_save_brightness(v);
}
/* the arc round the edge, one piece: Brightness turns it, Update software fills it as the new version arrives */
static lv_obj_t *edge_arc(lv_obj_t *s, int v, bool knob) {
    lv_obj_t *a = lv_arc_create(s);
    lv_obj_set_size(a, 320, 320); lv_obj_center(a);
    lv_arc_set_rotation(a, 135); lv_arc_set_bg_angles(a, 0, 270); lv_arc_set_range(a, 0, 100); lv_arc_set_value(a, v);
    lv_obj_set_style_arc_color(a, mixc(scr.ink, scr.bg, 30), LV_PART_MAIN); lv_obj_set_style_arc_color(a, hx(scr.ink), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(a, 16, LV_PART_MAIN); lv_obj_set_style_arc_width(a, 16, LV_PART_INDICATOR);
    if (knob) { lv_obj_set_style_bg_color(a, hx(scr.ink), LV_PART_KNOB); lv_obj_set_style_pad_all(a, 6, LV_PART_KNOB); }
    else { lv_obj_set_style_bg_opa(a, LV_OPA_TRANSP, LV_PART_KNOB); lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE); }
    return a;
}
static void build_brightness(lv_obj_t *s, const struct node *self) {
    lv_obj_t *a = edge_arc(s, setting_brightness(), true);
    lv_obj_add_event_cb(a, bright_ev, LV_EVENT_ALL, NULL);
    lv_obj_t *t = text(s, "Brightness", &lv_font_montserrat_16, 200, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_CENTER, 0, -46);
    bright_pct = text(s, "", &lv_font_montserrat_28, 200, hx(scr.ink)); lv_label_set_text_fmt(bright_pct, "%d%%", setting_brightness());
    lv_obj_align(bright_pct, LV_ALIGN_CENTER, 0, -8);
    back_dome(s);
}
#if CONFIG_PUCK_DEV_UPDATE
/* Update software, as 1.1 (development build only): a code joins the phone to the puck's own Wi-Fi, a second code
   opens the puck's page, where the new version goes up; the arc fills as it arrives, then the puck restarts into it.
   Wi-Fi is on only while this screen is open. */
static lv_obj_t *upd_head, *upd_foot, *upd_arc, *upd_qr, *upd_s; static int upd_seen = -1; static int64_t upd_done_at; static lv_timer_t *upd_timer;
#define UPD_QR 180
#define UPD_QR_Y 70
static void upd_code(const char *t) { if (upd_qr) lv_obj_delete(upd_qr); upd_qr = qr_show(upd_s, t, UPD_QR, UPD_QR_Y); }
static void upd_tick(lv_timer_t *t) {
    const update_status_t *u = update_status();
    lv_display_trigger_activity(NULL);                      /* the screen stays on while it waits for the phone */
    bool fresh = (int)u->state != upd_seen; upd_seen = u->state;
    int pct = u->total ? (int)((int64_t)u->got * 100 / u->total) : 0;
    char b[96];
    switch (u->state) {
    case UPD_WAIT_JOIN:
        if (!fresh) break;
        snprintf(b, sizeof b, "WIFI:T:WPA;S:%s;P:%s;;", u->ssid, u->pass); upd_code(b);
        lv_label_set_text(upd_head, "1. Scan to join the puck's Wi-Fi");
        lv_label_set_text_fmt(upd_foot, "%s   password %.4s %.4s", u->ssid, u->pass, u->pass + 4);
        break;
    case UPD_JOINED: case UPD_FAILED:
        if (!fresh) break;
        upd_code(UPDATE_URL);
        lv_label_set_text(upd_head, u->state == UPD_FAILED ? u->msg : "2. Scan to open the puck's page");
        lv_label_set_text(upd_foot, "192.168.4.1");
        break;
    case UPD_RECEIVING:
        if (upd_qr) { lv_obj_delete(upd_qr); upd_qr = NULL; }
        lv_obj_remove_flag(upd_arc, LV_OBJ_FLAG_HIDDEN); lv_arc_set_value(upd_arc, pct);
        lv_label_set_text_fmt(upd_head, "Receiving puck %s\n%d%%", u->new_version, pct); lv_obj_align(upd_head, LV_ALIGN_CENTER, 0, -10);
        lv_label_set_text(upd_foot, "Keep the phone close");
        break;
    case UPD_DONE:
        if (fresh) { lv_arc_set_value(upd_arc, 100); lv_label_set_text_fmt(upd_head, "Updated to puck %s\nRestarting", u->new_version); upd_done_at = esp_timer_get_time(); }
        else if (esp_timer_get_time() - upd_done_at > 1500000) { update_stop(); esp_restart(); }
        break;
    default: break;
    }
}
static void upd_gone(lv_event_t *e) { if (upd_timer) { lv_timer_delete(upd_timer); upd_timer = NULL; } update_stop(); upd_qr = NULL; upd_s = NULL; }
static void build_update(lv_obj_t *s, const struct node *self) {
    upd_s = s; upd_qr = NULL; upd_seen = -1;
    upd_arc = edge_arc(s, 0, false); lv_obj_add_flag(upd_arc, LV_OBJ_FLAG_HIDDEN);
    upd_head = text(s, "Starting Wi-Fi", &lv_font_montserrat_14, 200, hx(scr.ink)); lv_obj_align(upd_head, LV_ALIGN_TOP_MID, 0, 36);
    upd_foot = text(s, "", &lv_font_montserrat_12, 230, QUIET(200)); lv_obj_align(upd_foot, LV_ALIGN_TOP_MID, 0, UPD_QR_Y + UPD_QR + 12);
    lv_obj_add_event_cb(s, upd_gone, LV_EVENT_DELETE, NULL);
    back_dome(s);
    if (!update_start()) { update_stop(); lv_label_set_text(upd_head, "Wi-Fi did not start. Restart the puck and try again."); return; }
    upd_timer = lv_timer_create(upd_tick, 200, NULL);
}
static const struct node n_update = { NULL, NULL, NULL, 0, build_update };
#endif
/* Rotation: the dial round the edge with its mark at the picture's top; slide sideways on the numbers, 5 degrees
   for every 30 px, or turn it by the rim; the straight angles pull the last 10 degrees in */
#define ANGLE_BASE 90
static lv_obj_t *rot_num[5]; static int turn_start, rot_moved; static lv_point_t turn_p0; static bool rot_rim; static float turn_from;
static int user_angle(void) { return ((display_angle() - ANGLE_BASE) % 360 + 360) % 360; }
static void rot_paint(void);
static void set_user_angle(int a) {
    a = (a % 360 + 360) % 360; if (a == user_angle()) return;
    display_set_angle((a + ANGLE_BASE) % 360); setting_save_int("rot", a); click_play();
    if (rot_num[0] && lv_obj_is_valid(rot_num[0])) rot_paint();
}
static int snap90(int a) { int r = ((a % 90) + 90) % 90; return r <= 10 ? a - r : r >= 80 ? a + (90 - r) : a; }
static lv_point_t glass_point(void) {                       /* the finger on the glass, before the picture's turn */
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float r = display_angle() * 0.0174533f, c = cosf(r), sn = sinf(r), dx = p.x - CR, dy = p.y - CR;
    return (lv_point_t){ (int32_t)lrintf(CR + dx * c - dy * sn), (int32_t)lrintf(CR + dx * sn + dy * c) };
}
static float glass_angle(void) { lv_point_t g = glass_point(); return atan2f(g.y - CR, g.x - CR) * 57.29578f; }
static void rot_paint(void) {
    int a = user_angle();
    for (int k = 0; k < 5; k++) {
        int v = ((a + (k - 2) * 5) % 360 + 360) % 360;
        lv_label_set_text_fmt(rot_num[k], "%d\xC2\xB0", v); lv_obj_set_width(rot_num[k], 120);
        if (k == 0 || k == 4) { lv_obj_add_flag(rot_num[k], LV_OBJ_FLAG_HIDDEN); continue; }
        lv_obj_remove_flag(rot_num[k], LV_OBJ_FLAG_HIDDEN); lv_obj_set_style_text_align(rot_num[k], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(rot_num[k], k == 2 ? &lv_font_montserrat_48 : &lv_font_montserrat_28, 0);
        lv_obj_set_style_text_opa(rot_num[k], k == 2 ? LV_OPA_COVER : 90, 0);
        lv_obj_align(rot_num[k], LV_ALIGN_CENTER, (k - 2) * 108, k == 2 ? 0 : 4);
    }
}
static void rot_ev(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e); if (!lv_indev_active()) return;
    if (code == LV_EVENT_PRESSED) { lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); int dx = p.x - CR, dy = p.y - CR;
        rot_rim = dx * dx + dy * dy > 120 * 120; turn_from = glass_angle(); turn_p0 = glass_point(); turn_start = user_angle(); rot_moved = 0; return; }
    if (rot_rim) {                                          /* near the edge: the picture follows the finger round */
        if (code == LV_EVENT_PRESSING) { float d = glass_angle() - turn_from; while (d > 180) d -= 360; while (d < -180) d += 360;
            set_user_angle(snap90(turn_start + (int)lrintf(d / 5) * 5)); }
        return;
    }
    lv_point_t g = glass_point();
    float r = (turn_start + ANGLE_BASE) * 0.0174533f, gx = g.x - turn_p0.x, gy = g.y - turn_p0.y, side = gx * cosf(r) + gy * sinf(r);
    if (code == LV_EVENT_PRESSING) { if (fabsf(side) > 8) rot_moved = 1; set_user_angle(snap90(turn_start + (int)(-side / 30) * 5)); }
    else if (code == LV_EVENT_RELEASED && !rot_moved) {    /* a tap on a side number steps to it */
        lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); int x = p.x - CR;
        if (x > 50) set_user_angle(user_angle() + 5); else if (x < -50) set_user_angle(user_angle() - 5);
    }
}
static void rot_gone(lv_event_t *e) { rot_num[0] = NULL; }
static void build_rotation(lv_obj_t *s, const struct node *self) {
    lv_obj_t *dial = lv_arc_create(s);
    lv_obj_set_size(dial, 320, 320); lv_obj_center(dial);
    lv_arc_set_rotation(dial, 135); lv_arc_set_bg_angles(dial, 0, 270); lv_arc_set_value(dial, 0);
    lv_obj_remove_style(dial, NULL, LV_PART_KNOB); lv_obj_remove_flag(dial, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(dial, mixc(scr.ink, scr.bg, 30), LV_PART_MAIN); lv_obj_set_style_arc_width(dial, 16, LV_PART_MAIN);
    lv_obj_set_style_arc_opa(dial, LV_OPA_TRANSP, LV_PART_INDICATOR);
    lv_obj_t *knob = lv_obj_create(s); lv_obj_remove_style_all(knob);
    lv_obj_set_size(knob, 28, 28); lv_obj_set_style_radius(knob, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(knob, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(knob, hx(scr.ink), 0); lv_obj_remove_flag(knob, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(knob, CR - 14, CR - 152 - 14);
    lv_obj_t *t = text(s, "Rotation", &lv_font_montserrat_16, 200, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_CENTER, 0, -90);
    for (int k = 0; k < 5; k++) { rot_num[k] = lv_label_create(s); lv_obj_set_style_text_color(rot_num[k], hx(scr.ink), 0); }
    lv_obj_add_event_cb(rot_num[0], rot_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s, rot_ev, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(s, rot_ev, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, rot_ev, LV_EVENT_RELEASED, NULL); lv_obj_add_event_cb(s, rot_ev, LV_EVENT_PRESS_LOST, NULL);
    back_dome(s); rot_paint();
}
/* Frame rate: a small count at the top of every screen, frames sent each second, to tune the motion by (1.1's) */
static lv_obj_t *fps_label; static lv_timer_t *fps_timer; static uint32_t fps_last;
static void fps_tick(lv_timer_t *t) { uint32_t f = display_frames(); if (fps_label) lv_label_set_text_fmt(fps_label, "%u fps", (unsigned)(f - fps_last)); fps_last = f; }
static void fps_toggle(int a) {
    if (fps_label) { lv_obj_delete(fps_label); fps_label = NULL; lv_timer_delete(fps_timer); fps_timer = NULL; return; }
    fps_label = lv_label_create(lv_layer_top());
    lv_obj_set_style_text_font(fps_label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(fps_label, mixc(BASE_LIGHT, BASE_DARK, 150), 0);   /* a mid blue that reads on dark and on light */
    lv_label_set_text(fps_label, "-- fps"); lv_obj_align(fps_label, LV_ALIGN_TOP_MID, 0, 8); lv_obj_remove_flag(fps_label, LV_OBJ_FLAG_CLICKABLE);
    fps_last = display_frames(); fps_timer = lv_timer_create(fps_tick, 1000, NULL);
}
static const struct node n_letters = { NULL, NULL, NULL, 0, build_letters }, n_inertia = { NULL, NULL, NULL, 0, build_inertia },
    n_attract = { NULL, NULL, NULL, 0, build_attract }, n_brightness = { NULL, NULL, NULL, 0, build_brightness },
    n_rotation = { NULL, NULL, NULL, 0, build_rotation }, n_tapzoom = { NULL, NULL, NULL, 0, build_tapzoom };
static const item display_items[] = { { "Brightness", &n_brightness }, { "Rotation", &n_rotation }, { "Letters", &n_letters },
    { "Inertia", &n_inertia }, { "Attraction", &n_attract }, { "Double-tap zoom", &n_tapzoom }, { "Frame rate", NULL, fps_toggle } };


/* Screensaver, as 1.1 had it (Ofir 05:56: "we should just be selecting the length of time with that swiper"): one
   row for each step, its seconds on a small sideways drum. The middle number is the time; the ones a step lower and
   higher curve away to its sides on the drum, narrowing and fading as on his iOS switcher (Carousel3D.swift). Drag it
   sideways, left for more, or tap a side number to step to it. 0 turns a step off. Steps are 1 second to 10, then 5
   to 20, then 10, up to 600. Each step counts from the one before it. */
/* ---- the drum: one shared swiper for picking a number (Screensaver now; every number picker after it) ----
   The middle number is the value, in the screen's writing. The two a step lower and higher sit on a drum that turns
   on a vertical axis (Ofir 06:11: "push the 6 and 7 back even further out and maybe rotate them... so that we see
   them more from the side"): further round it they move out, turn away so they narrow, shrink as they go back, and
   shade into the screen's colour (a shaded band behind them looked like a grey box, so the numbers carry it). Drag sideways (left for more), or
   tap a side number to step to it. The drum is centred where it is placed (Ofir 06:11: "it needs to be centered"). */
#define DRUM_R 78                                           /* the drum's radius: how far out the side numbers sit */
#define DRUM_STEP 52.0f                                     /* degrees between numbers round the drum */
#define DRUM_SHOWN 70.0f                                    /* past this a number has turned out of sight */
#define DRUM_GAP 50                                         /* pixels of drag per step */
#define DRUM_H 40
typedef struct drum {
    lv_obj_t *num[5];
    int v, off, x0, moved;
    int r;                                                  /* its radius: DRUM_R, or smaller where words sit beside it */
    int (*step)(int v, int d);                              /* the next value up (d 1) or down (d -1), the same at an end */
    void (*changed)(struct drum *d, bool done);             /* while dragging, and once more when let go */
} drum;
static void drum_place(lv_obj_t *l, float deg, int R) {     /* a number on the drum of radius R at this turn from the front */
    if (deg > DRUM_SHOWN || deg < -DRUM_SHOWN) { lv_obj_add_flag(l, LV_OBJ_FLAG_HIDDEN); return; }
    lv_obj_remove_flag(l, LV_OBJ_FLAG_HIDDEN);
    float a = deg * 0.0174533f, c = cosf(a), back = 1.0f - fabsf(deg) / 150.0f;   /* back: smaller as it goes further away */
    lv_obj_set_width(l, 76); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_color(l, mixc(scr.ink, scr.bg, (uint8_t)(255 * (0.30f + 0.70f * c * c))), 0);   /* shaded */
    lv_obj_set_style_text_opa(l, (lv_opa_t)(255 * (0.25f + 0.75f * c)), 0);
    lv_obj_set_style_transform_pivot_x(l, 38, 0); lv_obj_set_style_transform_pivot_y(l, 16, 0);
    lv_obj_set_style_transform_scale_x(l, (int32_t)(256 * LV_MAX(0.10f, c * back)), 0);   /* turned away: narrow */
    lv_obj_set_style_transform_scale_y(l, (int32_t)(256 * back), 0);
    lv_obj_align(l, LV_ALIGN_CENTER, (int32_t)lrintf(R * sinf(a)), 0);
}
static void drum_paint(drum *d) {
    int v[5]; v[2] = d->v; v[1] = d->step(v[2], -1); v[0] = d->step(v[1], -1); v[3] = d->step(v[2], 1); v[4] = d->step(v[3], 1);
    for (int k = 0; k < 5; k++) {
        bool same = (k < 2 && v[k] == v[k + 1]) || (k > 2 && v[k] == v[k - 1]);   /* at an end: nothing past it */
        if (same) lv_label_set_text(d->num[k], ""); else lv_label_set_text_fmt(d->num[k], "%d", v[k]);
        drum_place(d->num[k], ((k - 2) + d->off / (float)DRUM_GAP) * DRUM_STEP, d->r);
    }
}
static void drum_ev(lv_event_t *e) {
    drum *d = lv_event_get_user_data(e); lv_event_code_t c = lv_event_get_code(e);
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (c == LV_EVENT_PRESSED) { d->x0 = p.x; d->moved = 0; d->off = 0; return; }
    if (c == LV_EVENT_PRESSING) {
        int dx = p.x - d->x0; d->x0 = p.x; d->moved += dx < 0 ? -dx : dx; d->off += dx;
        while (d->off <= -DRUM_GAP / 2) { int n = d->step(d->v, 1); if (n == d->v) { d->off = -DRUM_GAP / 2 + 1; break; } d->v = n; d->off += DRUM_GAP; click_play(); }
        while (d->off >= DRUM_GAP / 2) { int n = d->step(d->v, -1); if (n == d->v) { d->off = DRUM_GAP / 2 - 1; break; } d->v = n; d->off -= DRUM_GAP; click_play(); }
        drum_paint(d); if (d->changed) d->changed(d, false); return;
    }
    if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) {
        if (d->moved < 8) {                                 /* a tap: a number at the side steps to it */
            lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); int x = p.x - (a.x1 + a.x2) / 2;
            if (x > DRUM_GAP / 2) d->v = d->step(d->v, 1); else if (x < -DRUM_GAP / 2) d->v = d->step(d->v, -1);
            click_play();
        }
        d->off = 0; drum_paint(d); if (d->changed) d->changed(d, true);
    }
}
static lv_obj_t *drum_make(lv_obj_t *parent, drum *d, int cx, int cy) {   /* centred on (cx, cy) in parent */
    if (!d->r) d->r = DRUM_R;
    int w = 2 * d->r + 24;
    lv_obj_t *o = lv_obj_create(parent); lv_obj_remove_style_all(o);
    lv_obj_set_size(o, w, DRUM_H); lv_obj_set_pos(o, cx - w / 2, cy - DRUM_H / 2);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < 5; k++) { d->num[k] = lv_label_create(o); lv_obj_set_style_text_font(d->num[k], &lv_font_montserrat_28, 0); }
    lv_obj_add_event_cb(o, drum_ev, LV_EVENT_PRESSED, d); lv_obj_add_event_cb(o, drum_ev, LV_EVENT_PRESSING, d);
    lv_obj_add_event_cb(o, drum_ev, LV_EVENT_RELEASED, d); lv_obj_add_event_cb(o, drum_ev, LV_EVENT_PRESS_LOST, d);
    d->off = 0; drum_paint(d);
    return o;
}

/* Screensaver (Ofir 05:56: "we should just be selecting the length of time with that swiper"; 06:36: screensaver
   first, then dim, then off, with each step's words on the left of its seconds): one row for each step. 0 turns a
   step off. Steps are 1 second to 10, then 5 to 20, then 10, up to 600. Each step counts from the one before it. */
#define ST_DRUM_R 48                                        /* a smaller drum, so its words fit beside it */
static const char *const ST_KEY[4] = { "sleep_s", "dim_s", "off_s", "qr_s" };   /* the shared keys, in his order */
static drum st_d[4]; static lv_obj_t *st_lab[4];
static int st_secs(int i);                                  /* its seconds as saved; with sleep_check */
static int secs_step(int v, int d) {
    if (d > 0) v = v < 10 ? v + 1 : v < 20 ? (v / 5 + 1) * 5 : (v / 10 + 1) * 10;
    else v = v <= 10 ? v - 1 : v <= 20 ? (v - 1) / 5 * 5 : (v - 1) / 10 * 10;
    return v < 0 ? 0 : v > 600 ? 600 : v;
}
static const char *st_text(int i) {
    static const char *const words[4] = { "Screensaver after", "Dim after", "Off after", "With a QR code, wait another" };   /* Ofir 06:36 */
    return words[i];
}
static void st_changed(drum *d, bool done) {
    int i = (int)(d - st_d);
    if (done) {
        setting_save_int(ST_KEY[i], d->v);
        if (i == 1) setting_save_int("dim_on", d->v > 0);   /* 0 is off */
        if (i == 2) setting_save_int("off_on", d->v > 0);
    }
    for (int k = 0; k < 4; k++) lv_label_set_text(st_lab[k], st_text(k));
}
#define ST_ROW_Y0 (BACK_DOME_TOP / 2 - 78)                  /* first row middle: 4 rows 52 apart, centred over Back */
static void st_row(lv_obj_t *s, int i, int y) {             /* its words on the left, its seconds on the right; the row centred */
    const int gap = 8, lw = 132, dw = 2 * ST_DRUM_R + 24, uw = 14, x0 = CR - (lw + gap + dw + uw) / 2;
    lv_obj_t *l = st_lab[i] = text(s, "", &lv_font_montserrat_14, lw, hx(scr.ink));
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_align(l, LV_ALIGN_LEFT_MID, x0, y - CR);
    st_d[i].step = secs_step; st_d[i].changed = st_changed; st_d[i].r = ST_DRUM_R;
    drum_make(s, &st_d[i], x0 + lw + gap + dw / 2, y);
    lv_obj_t *u = text(s, "s", &lv_font_montserrat_16, uw, QUIET(200));   /* seconds */
    lv_obj_align(u, LV_ALIGN_LEFT_MID, x0 + lw + gap + dw, y - CR + 2);
}
static void build_timeouts(lv_obj_t *s, const struct node *self) {
    for (int i = 0; i < 4; i++) st_d[i].v = st_secs(i);    /* no title: the words say it (Ofir 06:36) */
    for (int i = 0; i < 4; i++) st_row(s, i, ST_ROW_Y0 + 52 * i);   /* the four rows centred between the top and Back */
    st_changed(&st_d[0], false);
    back_dome(s);
}

static lv_obj_t *ss_b[2], *sk_b[5];
static void sleep_paint(void) {
    int on = setting_int("sleep_sounds", SET_DEF_SLEEP_SOUNDS), kind = setting_int("sleep_kind", SET_DEF_SLEEP_KIND);
    for (int i = 0; i < 2; i++) pk_paint(ss_b[i], i == on);
    for (int i = 0; i < 5; i++) pk_paint(sk_b[i], i == kind);
}
static void ss_pick(lv_event_t *e) { setting_save_int("sleep_sounds", (int)(intptr_t)lv_event_get_user_data(e)); click_play(); sleep_paint(); }
static void sk_pick(lv_event_t *e) { int k = (int)(intptr_t)lv_event_get_user_data(e); setting_save_int("sleep_kind", k); sleep_sound_preview(k); sleep_paint(); }
static void build_sleep_sounds(lv_obj_t *s, const struct node *self) {   /* heard in headphones: the board has no speaker */
    title(s, "Sleep sounds");
    static const char *const nm[2] = { "Off", "On" };
    for (int i = 0; i < 2; i++) { ss_b[i] = pk_circle(s, 52, nm[i], &lv_font_montserrat_16, ss_pick, i); lv_obj_align(ss_b[i], LV_ALIGN_TOP_MID, i ? 34 : -34, 62); }
    static const char *const kinds[5] = { "Soft breathing", "Breathing with mm", "Soft purr", "Snore", "Dreamy mix" };
    for (int i = 0; i < 5; i++) {
        lv_obj_t *r = sk_b[i] = pk_circle(s, 28, kinds[i], &lv_font_montserrat_16, sk_pick, i);
        lv_obj_set_size(r, 200, 28); lv_obj_set_style_radius(r, 14, 0); lv_obj_align(r, LV_ALIGN_TOP_MID, 0, 124 + i * 31);
    }
    sleep_paint(); back_dome(s);
}
static const struct node n_sleep_sounds = { NULL, NULL, NULL, 0, build_sleep_sounds };
/* About, as 1.1: the eyes' outlines, the name, the version and what build it is */
static void build_about11(lv_obj_t *s, const struct node *self) {
    eyes_at(s, CR, 60, true);
    lv_obj_t *t = text(s, "puck", &lv_font_montserrat_28, 240, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 92);
    lv_obj_t *v = text(s, "Version " PUCK_VERSION, &lv_font_montserrat_20, 260, hx(scr.ink)); lv_obj_align(v, LV_ALIGN_TOP_MID, 0, 132);
#if CONFIG_PUCK_DEV_UPDATE
    lv_obj_t *d = text(s, "Development build, with software updates over Wi-Fi", &lv_font_montserrat_16, 250, QUIET(200));
#else
    lv_obj_t *d = text(s, "Offline build: no Wi-Fi in it", &lv_font_montserrat_16, 250, QUIET(200));
#endif
    lv_obj_align(d, LV_ALIGN_TOP_MID, 0, 166);
    back_dome(s);
}
/* Colors, as 1.1: the palette in use as a row of dots at the top, then its three marbles */
static void build_colors11(lv_obj_t *s, const struct node *self) {
    int n = pal_n, w = 18, gap = 6, x0 = CR - (n * w + (n - 1) * gap) / 2;
    for (int i = 0; i < n; i++) {
        lv_obj_t *d = lv_obj_create(s); lv_obj_remove_style_all(d); lv_obj_set_size(d, w, w);
        lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(d, hx(pal[i][0]), 0);
        lv_obj_set_pos(d, x0 + i * (w + gap), 72); lv_obj_remove_flag(d, LV_OBJ_FLAG_CLICKABLE);
    }
    marbles(s, self, node_back, 0);
}
/* Security > Forget on restart, as 1.1: the marble says which, and a tap turns it and says what that means */
static char forget_lab[32];
static void forget_text(void) { snprintf(forget_lab, sizeof forget_lab, setting_int("forget", 0) ? "Forget on restart: on" : "Forget on restart: off"); }
static void forget_flip(int a) {
    bool on = !setting_int("forget", 0), ok = true;
    if (have_wallet) ok = on ? (!puck_seed_exists() || puck_seed_wipe()) : puck_seed_save(w_words, w_pass);
    if (ok) setting_save_int("forget", on);
    forget_text();
}
static void build_forget(lv_obj_t *s, const struct node *self) {
    bool on = setting_int("forget", 0);
    title(s, on ? "Forget on restart" : "Kept on the puck");
    lv_obj_t *d = text(s, on ? "Seeds are never saved on the puck. They are gone when it restarts or is unplugged. Your paper is the only copy."
                             : "Seeds are kept in the puck's own storage, not on the SD card, and are there after a restart.", &lv_font_montserrat_16, 240, hx(scr.ink));
    lv_obj_align(d, LV_ALIGN_TOP_MID, 0, 90);
    back_dome(s);
}
static const struct node n_forget = { NULL, NULL, NULL, 0, build_forget };

/* ================= Settings: the screens behind each marble ================= */
static void push_node(const struct node *n) {              /* open a screen from code, in the look of the one it comes from */
    if (nav_top + 1 >= NAV_MAX) return;
    look l = scr; nav[nav_top].pressed = -1; nav_top++; memset(&nav[nav_top], 0, sizeof nav[nav_top]);
    nav[nav_top].n = n; nav[nav_top].l = l; nav[nav_top].pressed = -1; show_node(false);
}
/* a scrolling column for a settings page, under the title and above Back */
static lv_obj_t *page_column(lv_obj_t *s) {
    lv_obj_t *col = lv_obj_create(s); lv_obj_remove_style_all(col);
    lv_obj_set_size(col, 250, 212); lv_obj_align(col, LV_ALIGN_TOP_MID, 0, 58);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN); lv_obj_set_flex_align(col, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scroll_dir(col, LV_DIR_VER); lv_obj_set_style_pad_row(col, 6, 0); lv_obj_set_scrollbar_mode(col, LV_SCROLLBAR_MODE_AUTO);
    return col;
}
/* the picker, as the iOS camera's zoom picker (Ofir 2024-12-24 22:16): no frame, plain choices, the chosen one in a grey
   circle with its mark; a tap moves it */
typedef struct {
    const char *label; const char *key; int def; const int *v; const char *const *names; int n; bool mark;
    int (*get)(void); void (*set)(int v);                  /* for a setting kept somewhere else, as the brightness */
} pick_def;
#define PICK_MAX 8
static const pick_def *pk_d[PICK_MAX]; static lv_obj_t *pk_o[PICK_MAX][8]; static int pk_n;
static int pick_now(const pick_def *d) { return d->get ? d->get() : setting_int(d->key, d->def); }
static void pick_paint(int i) {
    const pick_def *d = pk_d[i]; int cur = pick_now(d);
    for (int j = 0; j < d->n; j++) {
        lv_obj_t *o = pk_o[i][j], *l = lv_obj_get_child(o, 0); bool on = d->v[j] == cur;
        char t[16]; if (d->names) snprintf(t, sizeof t, "%s", d->names[j]); else snprintf(t, sizeof t, "%d%s", d->v[j], on && d->mark ? STY_PICKER_MARK : "");
        lv_label_set_text(l, t);
        int sz = on ? STY_PICKER_ON : STY_PICKER_OFF; lv_obj_set_size(o, sz + (d->names ? 10 : 0), sz);
        lv_obj_set_style_bg_opa(o, on ? LV_OPA_COVER : LV_OPA_TRANSP, 0);   /* chosen: the screen's own pair, inverted */
        lv_obj_set_style_text_color(l, on ? hx(scr.bg) : hx(scr.ink), 0);
    }
}
static void pick_tap(lv_event_t *e) {
    int code = (int)(intptr_t)lv_event_get_user_data(e), i = code >> 4, j = code & 15; const pick_def *d = pk_d[i];
    if (d->set) d->set(d->v[j]); else setting_save_int(d->key, d->v[j]);
    click_play(); pick_paint(i);
}
static void pick_row(lv_obj_t *col, const pick_def *d) {
    if (pk_n >= PICK_MAX) return;
    int i = pk_n++; pk_d[i] = d;
    lv_obj_t *box = lv_obj_create(col); lv_obj_remove_style_all(box); lv_obj_set_size(box, 240, 66); lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *l = lv_label_create(box); lv_label_set_text(l, d->label); lv_obj_set_style_text_font(l, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(l, QUIET(200), 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_t *row = lv_obj_create(box); lv_obj_remove_style_all(row); lv_obj_set_size(row, 240, 42); lv_obj_align(row, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW); lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(row, STY_PICKER_GAP, 0); lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    for (int j = 0; j < d->n && j < 8; j++) {
        lv_obj_t *o = pk_o[i][j] = lv_obj_create(row); lv_obj_remove_style_all(o);
        lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(o, hx(scr.ink), 0);
        lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(o, pick_tap, LV_EVENT_CLICKED, (void *)(intptr_t)(i << 4 | j));
        lv_obj_set_ext_click_area(o, 4);
        lv_obj_t *t = lv_label_create(o); lv_obj_set_style_text_font(t, &lv_font_montserrat_14, 0); lv_obj_center(t);
    }
    pick_paint(i);
}
static void page_start(lv_obj_t *s, const struct node *self) { title(s, self->title); pk_n = 0; }

/* Colors: Palettes, Make one, My colors. The presets are the app's (js/circle.js PRESETS); the first pair is the base. */
typedef struct { const char *name; uint32_t pairs[8][2]; int n; } palette_def;
static const palette_def PALETTES[] = {
    { "Pastels", { { SET_BASE_LIGHT, SET_BASE_DARK }, { 0xC8DDEA, 0x1C3340 }, { 0xEAC8CF, 0x411A23 }, { 0xD7C8EA, 0x2C1C40 }, { 0xDBEAC8, 0x31401C },
        { 0xF0EDC2, 0x494612 }, { 0xC8CCEA, 0x1C2040 }, { 0xE3E4E5, 0x2E2C2E } }, 8 },
    { "Nord", { { 0xD8DEE9, 0x2E3440 }, { 0x88C0D0, 0x2E3440 }, { 0xA3BE8C, 0x2E3440 }, { 0xEBCB8B, 0x2E3440 }, { 0xD08770, 0x2E3440 }, { 0xB48EAD, 0x2E3440 }, { 0x81A1C1, 0x2E3440 } }, 7 },
    { "Catppuccin", { { 0xB4BEFE, 0x1E1E2E }, { 0x89DCEB, 0x1E1E2E }, { 0xF5C2E7, 0x1E1E2E }, { 0xA6E3A1, 0x1E1E2E }, { 0xF9E2AF, 0x1E1E2E }, { 0xFAB387, 0x1E1E2E }, { 0xCBA6F7, 0x1E1E2E } }, 7 },
    { "Solarized", { { 0xEEE8D5, 0x002B36 }, { 0x2AA198, 0xFDF6E3 }, { 0x268BD2, 0xFDF6E3 }, { 0x859900, 0xFDF6E3 }, { 0xB58900, 0xFDF6E3 }, { 0xCB4B16, 0xFDF6E3 }, { 0x6C71C4, 0xFDF6E3 } }, 7 },
    { "Dracula", { { 0xBD93F9, 0x282A36 }, { 0x8BE9FD, 0x282A36 }, { 0xFF79C6, 0x282A36 }, { 0x50FA7B, 0x282A36 }, { 0xF1FA8C, 0x282A36 }, { 0xFFB86C, 0x282A36 }, { 0xFF5555, 0x282A36 } }, 7 },
};
static void palette_use(const uint32_t (*pairs)[2], int n) {
    pal_n = n; for (int i = 0; i < n; i++) { pal[i][0] = pairs[i][0]; pal[i][1] = pairs[i][1]; }
    setting_save_int("pal_n", n);
    for (int i = 0; i < n; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", i); setting_save_int(k, (int)pal[i][0]); snprintf(k, sizeof k, "pd%d", i); setting_save_int(k, (int)pal[i][1]); }
}
static item pal_items[8];
static void pal_pick(int i) { palette_use(PALETTES[i].pairs, PALETTES[i].n); nav[nav_top].l = (look){ BASE_DARK, BASE_LIGHT }; show_same(); }
static struct node n_palettes_dyn;
static void build_palettes(lv_obj_t *s, const struct node *self) {   /* each palette a marble in its own base pair; a tap uses it at once */
    int n = (int)(sizeof PALETTES / sizeof PALETTES[0]);
    for (int i = 0; i < n; i++) pal_items[i] = (item){ PALETTES[i].name, NULL, pal_pick, i, PALETTES[i].pairs[1][1] ? PALETTES[i].pairs[1][0] : 0, PALETTES[i].pairs[1][1] };
    n_palettes_dyn = (struct node){ "Palettes", "Tap one to use it; try as many as you like", pal_items, n, NULL };
    title(s, "Palettes"); lv_obj_t *f = text(s, n_palettes_dyn.foot, &lv_font_montserrat_14, 230, QUIET(170)); lv_obj_align(f, LV_ALIGN_TOP_MID, 0, 58);
    marbles(s, &n_palettes_dyn, node_back, 0);
}
/* Make one: seven pairs from one hue, 137 degrees apart so no two neighbours look alike, as the app does */
static uint32_t hsv_hex(float h, float s1, float v1) {
    float r = 0, g = 0, b = 0; for (int c = 0; c < 3; c++) { int n = c == 0 ? 5 : c == 1 ? 3 : 1; float k = fmodf(n + h / 60.0f, 6.0f);
        float m = fminf(fminf(k, 4 - k), 1); if (m < 0) m = 0; float x = v1 - v1 * s1 * m; if (c == 0) r = x; else if (c == 1) g = x; else b = x; }
    return ((uint32_t)lrintf(r * 255) << 16) | ((uint32_t)lrintf(g * 255) << 8) | (uint32_t)lrintf(b * 255);
}
static uint32_t made[7][2]; static int make_hue;
static void make_fill(void) { for (int i = 0; i < 7; i++) { float h = fmodf((float)(make_hue + i * 137), 360); made[i][0] = hsv_hex(h, .18f, .92f); made[i][1] = hsv_hex(h, .5f, .24f); } }
static void make_again(int a) { make_hue = (make_hue + 41) % 360; make_fill(); show_same(); }
static void make_use(int a) { palette_use((const uint32_t (*)[2])made, 7); go_home(); }
static const item make_items[] = { { "Use these", NULL, make_use }, { "Another", NULL, make_again } };
static void build_make(lv_obj_t *s, const struct node *self) {
    if (!made[0][0]) { make_hue = (int)(esp_random() % 360); make_fill(); }
    title(s, self->title);
    for (int i = 0; i < 7; i++) {                           /* the seven pairs as dots, light over dark */
        lv_obj_t *d = lv_obj_create(s); lv_obj_remove_style_all(d); lv_obj_set_size(d, 34, 34); lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(d, hx(made[i][0]), 0); lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
        lv_obj_set_style_border_width(d, 5, 0); lv_obj_set_style_border_color(d, hx(made[i][1]), 0);
        lv_obj_align(d, LV_ALIGN_TOP_MID, (i - 3) * 38, 96);
    }
    marbles(s, self, node_back, 0);
}
static const struct node n_make = { "Make one", NULL, make_items, 2, build_make, true };
/* My colors: the palette in use, a marble per pair; tapping one turns its hue a little */
static item my_items[PAL_MAX]; static struct node n_my_dyn;
static void my_turn(int i) {
    if (i == 0) return;                                      /* the base pair stays */
    static int hue[PAL_MAX]; hue[i] = (hue[i] + 30) % 360; float h = (float)((i * 137 + hue[i]) % 360);
    uint32_t p[PAL_MAX][2]; for (int k = 0; k < pal_n; k++) { p[k][0] = pal[k][0]; p[k][1] = pal[k][1]; }
    p[i][0] = hsv_hex(h, .18f, .92f); p[i][1] = hsv_hex(h, .5f, .24f); palette_use((const uint32_t (*)[2])p, pal_n); show_same();
}
static void build_my(lv_obj_t *s, const struct node *self) {
    for (int i = 0; i < pal_n; i++) my_items[i] = (item){ i ? "" : "Base", NULL, my_turn, i, pal[i][0], pal[i][1] };   /* each is its colour; the line above says a tap turns it */
    n_my_dyn = (struct node){ "My colors", NULL, my_items, pal_n, NULL };
    title(s, "My colors"); lv_obj_t *f = text(s, "Tap a color to turn it", &lv_font_montserrat_14, 230, QUIET(170)); lv_obj_align(f, LV_ALIGN_TOP_MID, 0, 58);
    marbles(s, &n_my_dyn, node_back, 0);
}
static const struct node n_palettes = { "Palettes", NULL, NULL, 0, build_palettes };
static const struct node n_my = { "My colors", NULL, NULL, 0, build_my };
static const item colour_items[] = { { "Palettes", &n_palettes }, { "Make one", &n_make }, { "My colors", &n_my } };

/* ---------------- listening: Sign a payment, Seed by sound, Sound test ---------------- */
enum { LISTEN_NONE, LISTEN_PAY, LISTEN_SEED, LISTEN_TEST };
static int listen_mode; static QueueHandle_t sound_q; static lv_obj_t *listen_line, *listen_text;
static char *pay_text;                                       /* the payment heard, until it is signed or dropped */
static pay_summary pay_sum; static char pay_err[160];
static const struct node n_check, n_heard_bad;
static void listen_gone(lv_event_t *e) { if (listen_mode) { sound_stop(); sound_partial(false); listen_mode = LISTEN_NONE; } listen_line = listen_text = NULL; }
static void listen_page(lv_obj_t *s, int mode, const char *what) {
    listen_mode = mode;
    uint8_t k[32]; char t[80]; esp_fill_random(k, sizeof k); seal_set_key(k); memzero(k, sizeof k);   /* a new lock for this sound */
    seal_key_text(t, sizeof t); qr_show(s, t, 110, 70); memzero(t, sizeof t);
    listen_line = text(s, what, &lv_font_montserrat_16, 240, hx(scr.ink)); lv_obj_align(listen_line, LV_ALIGN_TOP_MID, 0, 206);
    lv_obj_add_event_cb(listen_line, listen_gone, LV_EVENT_DELETE, NULL);
    if (mode == LISTEN_TEST) { listen_text = text(s, "", &lv_font_montserrat_14, 230, QUIET(200)); lv_obj_align(listen_text, LV_ALIGN_TOP_MID, 0, 250); }
    if (!sound_q) sound_q = xQueueCreate(16, sizeof(sound_event));
    sound_partial(mode == LISTEN_TEST);
    if (!sound_start(sound_q)) lv_label_set_text(listen_line, "The microphone did not start. Settings > Sound > Set up again");
    back_only(s);
}
static void build_listen_pay(lv_obj_t *s, const struct node *self) { title(s, self->title); listen_page(s, LISTEN_PAY, "In the app: scan this lock, then play the payment"); }
static void build_listen_seed(lv_obj_t *s, const struct node *self) { title(s, self->title); listen_page(s, LISTEN_SEED, "In the app: scan this lock, then play the seed"); }
static void build_listen_test(lv_obj_t *s, const struct node *self) { title(s, self->title); listen_page(s, LISTEN_TEST, "In the app: Sound test, scan this lock, then play"); }
static const struct node n_sign = { "Sign a payment", NULL, NULL, 0, build_listen_pay, .qr = true };
static const struct node n_by_sound = { "Seed by sound", NULL, NULL, 0, build_listen_seed, .qr = true };
static const struct node n_sound_test = { "Sound test", NULL, NULL, 0, build_listen_test, .qr = true };
static bool heard_locked;
static void heard_bad(const char *why) { snprintf(pay_err, sizeof pay_err, "%s", why); push_node(&n_heard_bad); }
static void build_heard_bad(lv_obj_t *s, const struct node *self) {
    title(s, "Not used"); lv_obj_t *t = text(s, pay_err, &lv_font_montserrat_16, 240, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 90); back_only(s);
}
static const struct node n_heard_bad = { "Not used", NULL, NULL, 0, build_heard_bad };
static void heard(char *t) {
    int mode = listen_mode; heard_locked = sound_was_sealed; seal_forget();
    sound_stop(); sound_partial(false); listen_mode = LISTEN_NONE;
    if (mode == LISTEN_PAY) {
        if (strncasecmp(t, "CARDS:SIGN1:", 12)) { free(t); heard_bad("That sound wasn't a payment to sign."); return; }
        if (!w_keys || !payment_read(t, &w_master, &pay_sum, pay_err, sizeof pay_err)) { free(t); push_node(&n_heard_bad); return; }
        free(pay_text); pay_text = t; push_node(&n_check); return;
    }
    /* CARDS:SEED1:BIP39:<base32 of the words, then a newline and the passphrase if there is one> */
    const char *pre = "CARDS:SEED1:BIP39:";
    if (strncasecmp(t, pre, strlen(pre))) { memzero(t, strlen(t)); free(t); heard_bad("That sound wasn't a seed."); return; }
    char w[600]; int n = b32_decode(t + strlen(pre), strlen(t + strlen(pre)), (uint8_t *)w, sizeof w - 1);
    memzero(t, strlen(t)); free(t);
    if (n <= 0) { heard_bad("The seed sound was damaged. Play it again."); return; }
    w[n] = 0; char *nl = strchr(w, '\n'); const char *pass = ""; if (nl) { *nl = 0; pass = nl + 1; }
    if (!mnemonic_check(w)) { memzero(w, sizeof w); heard_bad("Those words don't add up as a seed."); return; }
    snprintf(w_words, sizeof w_words, "%s", w); snprintf(w_pass, sizeof w_pass, "%s", pass); w_phrase[0] = 0; memzero(w, sizeof w);
    wallet_open();
}
/* Check before you sign: everything worked out from the payment itself, on the puck */
static char tx_text[2600], tx_id[67];
static const struct node n_signed;
static void sign_now(int a) {
    if (!pay_text) return;
    bool ok = payment_sign(pay_text, &w_master, tx_text, sizeof tx_text, tx_id, pay_err, sizeof pay_err);
    free(pay_text); pay_text = NULL;
    if (!ok) { nav_top--; push_node(&n_heard_bad); return; }
}
static void line(lv_obj_t *col, const char *t, const lv_font_t *f, lv_color_t c) { lv_obj_t *l = text(col, t, f, 226, c); (void)l; }
static void group4(const char *a, char *o, size_t cap) { size_t k = 0; for (size_t i = 0; a[i] && k + 2 < cap; i++) { if (i && i % 4 == 0) o[k++] = ' '; o[k++] = a[i]; } o[k] = 0; }
static void build_check(lv_obj_t *s, const struct node *self) {
    title(s, "Check before you sign"); lv_obj_t *col = page_column(s); lv_obj_set_height(col, 176);
    const pay_summary *p = &pay_sum; const coin_info *coin = p->coin; char a[64], b[200], g[160];
    if (coin->kind == KIND_ACCOUNT) {
        snprintf(b, sizeof b, "Pay %s ETH", p->eth_value); line(col, b, &lv_font_montserrat_20, hx(scr.ink));
        group4(p->eth_to, g, sizeof g); snprintf(b, sizeof b, "To %s", g); line(col, b, &lv_font_montserrat_16, hx(scr.ink));
        snprintf(b, sizeof b, "Network fee, at most %s ETH", p->eth_fee_max); line(col, b, &lv_font_montserrat_14, QUIET(200));
    } else {
        for (int i = 0; i < p->n_sends; i++) {
            format_units(p->sends[i].amount, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "Pay %s %s", a, coin->unit); line(col, b, &lv_font_montserrat_20, hx(scr.ink));
            group4(p->sends[i].address, g, sizeof g); snprintf(b, sizeof b, "To %s", g); line(col, b, &lv_font_montserrat_16, hx(scr.ink));
        }
        format_units(p->fee, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "Network fee %s %s", a, coin->unit); line(col, b, &lv_font_montserrat_14, QUIET(200));
        if (p->change) { format_units(p->change, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "Back to you %s %s", a, coin->unit); line(col, b, &lv_font_montserrat_14, QUIET(200)); }
        if (p->warn_big_fee) line(col, "The network fee is more than a tenth of what is sent.", &lv_font_montserrat_14, hx(scr.ink));
        if (p->warn_all_change) line(col, "Everything goes back to your own change address.", &lv_font_montserrat_14, hx(scr.ink));
        if (p->warn_unknown_output) line(col, "One output goes to a kind of address the puck can't read.", &lv_font_montserrat_14, hx(scr.ink));
    }
    if (!heard_locked) line(col, "This payment came by sound unlocked, so anyone nearby could have heard it.", &lv_font_montserrat_14, hx(scr.ink));
    marbles(s, self, node_back, 0);
}
static const item check_items[] = { { "Sign it", &n_signed, sign_now } };
static const struct node n_check = { "Check before you sign", NULL, check_items, 1, build_check, true };
/* the signed payment as a QR code (one, two at most, as Ofir asked), for the app to send */
static char tx_big[2][1400]; static int tx_n, tx_at;
static bool qr_fits_text(const char *t) {                   /* a code a phone reads easily from the round screen */
    static uint8_t tmp[qrcodegen_BUFFER_LEN_MAX], mod[qrcodegen_BUFFER_LEN_MAX];
    return qrcodegen_encodeText(t, tmp, mod, qrcodegen_Ecc_LOW, 1, 22, qrcodegen_Mask_AUTO, true);
}
static int tx_split(const char *whole) {                    /* one code, or two parts the app's scanner joins (CARDS:PART) */
    size_t len = strlen(whole);
    if (len < sizeof tx_big[0] && qr_fits_text(whole)) { snprintf(tx_big[0], sizeof tx_big[0], "%s", whole); return 1; }
    static char parts[64][256]; if (text_to_parts(whole, 140, parts, 64) < 2) return 0;
    char id[5]; memcpy(id, parts[0] + 11, 4); id[4] = 0;    /* the app's id, from SHA-256 of the whole text */
    size_t piece = (len + 1) / 2;
    for (int i = 0; i < 2; i++) { size_t at = i * piece, l = at >= len ? 0 : (len - at < piece ? len - at : piece);
        snprintf(tx_big[i], sizeof tx_big[i], "CARDS:PART:%s:%d:2:%.*s", id, i + 1, (int)l, whole + at); if (!qr_fits_text(tx_big[i])) return 0; }
    return 2;
}
static void tx_next(int a) { tx_at = (tx_at + 1) % tx_n; show_same(); }
static void tx_tap(lv_event_t *e) { tx_next(0); }
static void build_signed(lv_obj_t *s, const struct node *self) {
    tx_n = tx_split(tx_text);
    char tl[64]; snprintf(tl, sizeof tl, tx_n > 1 ? "Scan code %d of %d, then tap it for the next" : "In the app, scan it to send", tx_at % (tx_n ? tx_n : 1) + 1, tx_n);
    lv_obj_t *h = text(s, tl, &lv_font_montserrat_12, 200, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 28);   /* in the title's place, as the watch key */
    if (!tx_n) { lv_obj_t *t = text(s, "Too long for two codes", &lv_font_montserrat_16, 220, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 110); back_only(s); return; }
    lv_obj_t *cv = qr_show(s, tx_big[tx_at % tx_n], QR_FULL, QR_FULL_Y);   /* a signed payment is dense: the biggest code, as the watch key */
    if (tx_n > 1 && cv) {                                   /* two codes: a tap on the code shows the other one */
        lv_obj_add_flag(cv, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(cv, tx_tap, LV_EVENT_CLICKED, NULL);
    }
    back_only(s);
}
static const struct node n_signed = { "Signed", NULL, NULL, 0, build_signed, .qr = true };

/* ---------------- Sound ---------------- */
static const int VMIC[] = { 1, 2 }; static const char *const NMIC[] = { "I2S", "PDM" };
static int get_mic(void) { return setting_mic(); } static void set_mic(int v) { setting_save_mic(v); }
/* The live sound wave: one shared piece for wherever the puck shows what it hears (Ofir 06:25: "Can you put on that
   microphone game like a waveform?"). A line across a band of the screen in the screen's writing, quietened, so it
   sits behind what moves. Only its band is redrawn. */
#define WAVE_N 48
typedef struct { lv_obj_t *line; lv_point_precise_t pt[WAVE_N]; int w, h; } wave;
static void wave_make(lv_obj_t *s, wave *wv, int w, int h, int cx, int cy) {
    wv->w = w; wv->h = h;
    wv->line = lv_line_create(s);
    lv_obj_set_size(wv->line, w, h); lv_obj_set_pos(wv->line, cx - w / 2, cy - h / 2);
    lv_obj_set_style_line_width(wv->line, 3, 0); lv_obj_set_style_line_rounded(wv->line, true, 0);
    lv_obj_set_style_line_color(wv->line, QUIET(110), 0);
    lv_obj_remove_flag(wv->line, LV_OBJ_FLAG_CLICKABLE);
    for (int i = 0; i < WAVE_N; i++) { wv->pt[i].x = (lv_value_precise_t)(i * (w - 1) / (WAVE_N - 1)); wv->pt[i].y = h / 2; }
    lv_line_set_points(wv->line, wv->pt, WAVE_N);
}
static void wave_show(wave *wv, const int16_t *v) {        /* v: WAVE_N points, -100..100 */
    for (int i = 0; i < WAVE_N; i++) wv->pt[i].y = (lv_value_precise_t)(wv->h / 2 - v[i] * (wv->h / 2 - 2) / 100);
    lv_line_set_points(wv->line, wv->pt, WAVE_N);
}

static const pick_def pk_mic = { "Used from the next start", NULL, 0, VMIC, NMIC, 2, false, get_mic, set_mic };
/* Microphone: the two inputs, and what the chosen one hears now, as 1.1's setup showed it (talk, and keep the one
   that shows your voice) */
static wave mic_wave; static lv_timer_t *mic_timer; static int mic_open_kind;
static void mic_tick(lv_timer_t *t) {
    int k = get_mic() ? get_mic() : 1;
    if (k != mic_open_kind) { mic_monitor_close(); mic_monitor_open(k); mic_open_kind = k; }   /* the other one was picked */
    int16_t v[WAVE_N]; if (mic_monitor_read(v, WAVE_N) == WAVE_N) wave_show(&mic_wave, v);
}
static void mic_gone(lv_event_t *e) { if (mic_timer) { lv_timer_delete(mic_timer); mic_timer = NULL; } mic_monitor_close(); mic_open_kind = 0; }
static void build_mic(lv_obj_t *s, const struct node *self) {
    page_start(s, self); lv_obj_t *col = page_column(s); pick_row(col, &pk_mic);
    lv_obj_t *h = text(s, "Talk, and keep the one that shows your voice", &lv_font_montserrat_12, 220, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 238);
    wave_make(s, &mic_wave, 2 * CR - 60, 90, CR, 180);
    mic_open_kind = 0; if (!mic_timer) mic_timer = lv_timer_create(mic_tick, 60, NULL);
    lv_obj_add_event_cb(s, mic_gone, LV_EVENT_DELETE, NULL);
    back_only(s);
}
static const struct node n_mic = { "Microphone", NULL, NULL, 0, build_mic };
static void setup_again(int a) { setting_save_screen(0); setting_save_mic(0); esp_restart(); }
static const item setup_again_items[] = { { "Set up again", NULL, setup_again } };
static const struct node n_setup_again = { "Set up again", "The puck starts again and asks which screen and microphone look and sound right", setup_again_items, 1, NULL };
static const item sound_items[] = { { "Microphone", &n_mic }, { "Sound test", &n_sound_test }, { "Sleep sounds", &n_sleep_sounds }, { "Set up again", &n_setup_again } };   /* Sleep sounds moved here from Screensaver (05:56) */

/* ---------------- Security ---------------- */
static char done_line[160];
static void build_done(lv_obj_t *s, const struct node *self) {
    title(s, self->title); lv_obj_t *t = text(s, done_line, &lv_font_montserrat_16, 240, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 100); back_only(s);
}
static const struct node n_done = { "Done", NULL, NULL, 0, build_done };
static void said(const char *t) { snprintf(done_line, sizeof done_line, "%s", t); nav_top--; push_node(&n_done); }
static void export_now(int a) {
    if (!have_wallet) { said("Open a wallet first."); return; }
    said(sd_mount() && seed_file_write(w_words, w_pass) ? "The words are on the SD card, in PUCK/SEED.TXT. Anyone with the card can open the wallet." : "No SD card, or it could not be written.");
}
static void delete_now(int a) { bool ok = !puck_seed_exists() || puck_seed_wipe(); wallet_forget(); said(ok ? "The seed is gone from the puck." : "It could not be deleted."); }
static void erase_sd_now(int a) { said(sd_mount() && seed_file_wipe() ? "The seed file is overwritten and gone from the SD card." : "No SD card, or no seed file on it."); }
static void factory_now(int a) { puck_seed_wipe(); puck_settings_reset(false); esp_restart(); }
static const item export_items[] = { { "Export it", NULL, export_now } }, delete_items[] = { { "Delete it", NULL, delete_now } },
    erase_items[] = { { "Erase it", NULL, erase_sd_now } }, factory_items[] = { { "Reset it all", NULL, factory_now } };
static const struct node n_export = { "Export to SD", "Writes the words to the SD card. Anyone with the card can open the wallet", export_items, 1, NULL };
static const struct node n_delete = { "Delete the seed", "Takes it out of the puck for good. Your paper is the way back to it", delete_items, 1, NULL };
static const struct node n_erase = { "Erase SD", "Overwrites the seed file on the SD card, then deletes it", erase_items, 1, NULL };
static const struct node n_factory = { "Factory reset", "Every setting and the seed go. The puck starts as new", factory_items, 1, NULL };
static const item security_items[] = { { "Export to the SD card", &n_export }, { "Delete the seed", &n_delete }, { "Erase the SD card", &n_erase },
    { forget_lab, &n_forget, forget_flip }, { "Factory reset", &n_factory } };   /* 1.1's order and words */

/* ---------------- Learn ---------------- */
static const char *learn_t;
static void learn_pick(int i);
static void build_learn_page(lv_obj_t *s, const struct node *self) {
    title(s, self->title); lv_obj_t *col = page_column(s); lv_obj_set_height(col, 210);
    line(col, learn_t, &lv_font_montserrat_14, hx(scr.ink)); back_only(s);   /* 14 pt: the whole page shows, no scrolling */
}
static struct node n_learn_page = { "Learn", NULL, NULL, 0, build_learn_page };
static const char *const LEARN_T[] = {
    "A seed is the 12 or 24 words that make a wallet; any wallet app can open it. A phrase is any text you choose, or a poem the puck "
    "makes. The puck stretches it into a seed, the same way the app does, so the same text always gives the same wallet. Write either one "
    "down on paper: that paper is the way back to the wallet.",
    "The keys are made here and stay here. The puck has no Wi-Fi in the final build and no cable to the phone: payments come in as sound and "
    "go out as a QR code. Before it signs, the puck works out from the payment itself what is paid, to whom, and the fee, and shows it to you.",
    "Everything is open source: the puck's software, the app, and each library at its exact version, with hashes. Type the same words into "
    "the app and on the puck: the addresses must match. The app's About shows how to build it yourself.",
};
static const char *const LEARN_TITLE[] = { "Phrase or seed?", "Why it is safe", "Verify it" };
static void learn_pick(int i) { learn_t = LEARN_T[i]; n_learn_page.title = LEARN_TITLE[i]; }
static const item learn_items[] = { { "Phrase or seed?", &n_learn_page, learn_pick, 0 }, { "Why it is safe", &n_learn_page, learn_pick, 1 }, { "Verify it", &n_learn_page, learn_pick, 2 } };

/* ---------------- Reset settings ---------------- */
static void reset_now(int a) { puck_settings_reset(true); esp_restart(); }
static const item reset_items[] = { { "Reset them", NULL, reset_now } };

/* ---------------- I have a wallet > Load from SD ---------------- */
static void build_load_sd(lv_obj_t *s, const struct node *self) {
    char w[300] = "", p[200] = "";
    if (sd_mount() && seed_file_read(w, sizeof w, p, sizeof p) && mnemonic_check(w)) {
        snprintf(w_words, sizeof w_words, "%s", w); snprintf(w_pass, sizeof w_pass, "%s", p); w_phrase[0] = 0;
        memzero(w, sizeof w); memzero(p, sizeof p); wallet_open(); return;
    }
    memzero(w, sizeof w); memzero(p, sizeof p);
    title(s, self->title); lv_obj_t *t = text(s, "No SD card, or no seed file on it (PUCK/SEED.TXT)", &lv_font_montserrat_16, 240, hx(scr.ink));
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 100); back_only(s);
}

/* ---------------- sleeping: Fall asleep, Dim, Go dark ---------------- */
static int sleep_stage;                                      /* bits: 1 dimmed, 2 the screensaver (eyes asleep, sleep sounds), 4 dark */
/* Screensaver, in Ofir's order (06:36): the screensaver (eyes asleep, sleep sounds) after N seconds, then dim after
   another N, then off after another N; each counts from the step before it that is on, and 0 turns a step off.
   While a code shows, its own extra wait comes first. */
static int st_secs(int i) {                                 /* row i of Settings > Screensaver, 0 when that step is off */
    if (i == 0) return setting_int("sleep_s", SET_DEF_SLEEP_S);
    if (i == 1) return setting_int("dim_on", SET_DEF_DIM_ON) ? setting_int("dim_s", SET_DEF_DIM_S) : 0;
    if (i == 2) return setting_int("off_on", SET_DEF_OFF_ON) ? setting_int("off_s", SET_DEF_OFF_S) : 0;
    return setting_int("qr_s", 60);
}
static void sleep_check(void) {
    if ((sleep_stage & 4) && !display_sleeping()) { sleep_stage = 0; lv_display_trigger_activity(NULL); }   /* a touch woke it */
    uint32_t idle = lv_display_get_inactive_time(NULL) / 1000;
    int t = qr_on_screen ? st_secs(3) : 0, want = 0;
    static const int bit[3] = { 2, 1, 4 };                   /* rows in order: the screensaver, dim, dark */
    for (int i = 0; i < 3; i++) { int v = st_secs(i); if (!v) continue; t += v; if (idle >= (uint32_t)t) want |= bit[i]; }
    if (want & 4) want = 7;                                 /* dark covers the rest */
    if (listen_mode) want = 0;                               /* never while listening */
    if (want == sleep_stage) return;
    eyes_asleep = (want & 2) != 0;
    bool snd = (want & 2) && setting_int("sleep_sounds", SET_DEF_SLEEP_SOUNDS);
    if (snd) sleep_sound_kind(setting_int("sleep_kind", SET_DEF_SLEEP_KIND));
    sleep_sound(snd);
    display_sleep(want & 4 ? 2 : want & 1 ? 1 : 0);
    sleep_stage = want;
}
/* ---------------- the map ---------------- */
#define LEAF(name, t, what) static const node name = { t, what, NULL, 0, build_next }
#define N(a) (int)(sizeof a / sizeof a[0])
static const node n_your_poem = { "Your poem", NULL, poem_items, 2, build_poem, true };
static const item any_text_items[] = { { "Make a poem", &n_your_poem }, { "Type my own", &n_type_text, type_text_mode } };
static const node n_any_text = { "Any text", "Gives a 12-word seed, the same as the app", any_text_items, N(any_text_items), NULL };
static const item mnemonic_items[] = { { "12 words", &n_new_words, pick_12, 12 }, { "24 words", &n_new_words, pick_12, 24 } };
static const node n_mnemonic = { "Mnemonic phrase", NULL, mnemonic_items, N(mnemonic_items), NULL };
static void spin_count(int a) { nw_count = a; }
static const node n_spin_wheel = { "Spin a seed", NULL, NULL, 0, build_spin };
static const item spin_items[] = { { "12 words", &n_spin_wheel, spin_count, 12 }, { "24 words", &n_spin_wheel, spin_count, 24 } };
static const node n_spin = { "Spin a seed", "26 spins make 12 words, 52 make 24", spin_items, 2, NULL };
static const item type_count_items[] = { { "12 words", &n_type_kb, type_words_mode, 12 }, { "24 words", &n_type_kb, type_words_mode, 24 } };
static const node n_type_words = { "Type the words", "How many words are on your paper?", type_count_items, 2, NULL };
static const item phone_items[] = { { "Seed by sound", &n_by_sound }, { "Type the words", &n_type_words } };
static const node n_on_phone = { "On my phone", "Make it in the app, write it down, then bring it here", phone_items, N(phone_items), NULL };
static const item create_items[] = { { "Any text", &n_any_text }, { "Mnemonic phrase", &n_mnemonic }, { "Spin a seed", &n_spin }, { "On my phone", &n_on_phone } };
static const node n_create = { "Create a wallet", "Where should the seed be made?", create_items, N(create_items), NULL };
static const node n_load_sd = { "Load from SD", NULL, NULL, 0, build_load_sd };
static const item have_items[] = { { "Type my words", &n_type_words }, { "Seed by sound", &n_by_sound }, { "Load from SD", &n_load_sd } };
static const node n_have = { "I have a wallet", "Bring its seed from your paper", have_items, N(have_items), NULL };

static const node n_seed_words = { "Seed words", NULL, NULL, 0, build_seed_words };
static const node n_phrase_from = { "Your phrase", NULL, NULL, 0, build_phrase_from };
static const node n_watch = { "Watch key", NULL, NULL, 0, build_watch, .qr = true };
static const item hidden_items[] = { { "Type the passphrase", &n_type_text, hidden_mode } };
static const node n_hidden = { "Hidden wallet", "A passphrase on top of your words opens another wallet. Write it down too", hidden_items, 1, NULL };




static const item wallet_items[] = { { "Coins", &n_coins }, { "Watch key", &n_watch }, { "Seed words", &n_seed_words }, { "Your phrase", &n_phrase_from },
    { "Hidden wallet", &n_hidden }, { "Private key", &n_private }, { "Remove the wallet", &n_remove } };
static const node n_wallet = { "Your wallet", NULL, wallet_items, N(wallet_items), NULL, false };
static const node n_phrase = { "Phrase", NULL, NULL, 0, build_phrase };
static const node n_colours = { NULL, NULL, colour_items, N(colour_items), build_colors11 };   /* 1.1: no title, the palette as dots */
static const node n_display = { "Display", NULL, display_items, N(display_items), NULL };
static const node n_saver = { NULL, NULL, NULL, 0, build_timeouts };
static const node n_sound = { "Sound", NULL, sound_items, N(sound_items), NULL };
static const node n_security = { "Security", NULL, security_items, N(security_items), NULL };
static const node n_learn = { "Learn", NULL, learn_items, N(learn_items), NULL };
/* ---------------- Extras: the marble game, Sing and the iPod, brought back from 1.1 (Ofir, Dec 25: "let's bring
   back the iPod and the game") ----------------
   Each draws on the screen's own pair, as every 1.2 screen does: nothing here has a colour of its own outside the
   palettes. A long press anywhere leaves the game and Sing; MENU on the iPod's first list leaves it. */

/* The game (1.1's Settings > Game, Ofir Dec 24): marbles in a bowl at real gravity. Drag a finger through them to
   push them, flick to throw them, tap empty space for a new marble there, tap a marble to take it away. */
#define GM_MAX 40
typedef struct { lv_obj_t *o; float x, y, vx, vy, r; } gm_ball;
static gm_ball gm[GM_MAX]; static int gm_n, gm_k; static lv_timer_t *gm_timer; static lv_obj_t *gm_scr;
static bool gm_down; static lv_point_t gm_p, gm_prev, gm_p0; static uint32_t gm_t0; static int gm_moved;
static void gm_stop(void) { if (gm_timer) { lv_timer_delete(gm_timer); gm_timer = NULL; } }
static void gm_gone(lv_event_t *e) { if (lv_event_get_target(e) == gm_scr) { gm_stop(); gm_n = 0; gm_scr = NULL; } }
static void gm_remove(int i) {
    lv_obj_delete(gm[i].o);
    memmove(&gm[i], &gm[i + 1], (size_t)(gm_n - i - 1) * sizeof gm[0]); gm_n--;
}
static void gm_add(float x, float y) {
    if (!gm_scr) return;
    if (gm_n >= GM_MAX) gm_remove(0);                       /* Ofir 23:57: always room for one more; the oldest goes */
    static const uint8_t rs[6] = { 18, 24, 30, 22, 34, 16 };
    gm_ball *b = &gm[gm_n];
    b->r = rs[gm_k % 6]; b->x = x; b->y = y; b->vx = 0; b->vy = 0;
    b->o = lv_obj_create(gm_scr); lv_obj_remove_style_all(b->o);
    lv_obj_set_size(b->o, (int)(2 * b->r), (int)(2 * b->r));
    lv_obj_set_style_radius(b->o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(b->o, LV_OPA_COVER, 0);
    int p = 1 + gm_k % (pal_n - 1);                         /* each palette colour in turn, its light and its dark */
    uint32_t c = pal[p][(gm_k / (pal_n - 1)) & 1];
    if (colour_dist(c, scr.bg) < STY_COLOUR_SAME) c = pal[p][!((gm_k / (pal_n - 1)) & 1)];
    lv_obj_set_style_bg_color(b->o, hx(c), 0);
    lv_obj_set_style_bg_grad_color(b->o, lv_color_darken(hx(c), 40), 0);   /* the marbles' own shade */
    lv_obj_set_style_bg_grad_dir(b->o, LV_GRAD_DIR_VER, 0);
    lv_obj_remove_flag(b->o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    gm_n++; gm_k++;
}
static uint32_t gm_last;
static void gm_tick(lv_timer_t *t) {
    /* 1.1's physics, unchanged, but on the real clock: 1.1 took every tick as 1/60 s, which is right only while the
       screen keeps up; a slower frame then made gravity slow and uneven. At 60 frames a second this is exactly 1.1. */
    uint32_t ms = lv_tick_elaps(gm_last); gm_last = lv_tick_get();
    if (ms < 8) ms = 8;
    if (ms > 33) ms = 33;
    const float g = 77000, e = 0.6f, dt = ms / 1000.0f / 16;   /* real gravity on this screen, 7.9 px a millimetre */
    float fvx = 0, fvy = 0;
    if (gm_down) { fvx = (gm_p.x - gm_prev.x) * 1000.0f / ms; fvy = (gm_p.y - gm_prev.y) * 1000.0f / ms; }   /* the finger's speed */
    for (int sub = 0; sub < 16; sub++) {
        float fx = gm_prev.x + (gm_p.x - gm_prev.x) * (sub + 1) / 16.0f, fy = gm_prev.y + (gm_p.y - gm_prev.y) * (sub + 1) / 16.0f;
        for (int i = 0; i < gm_n; i++) {
            gm_ball *b = &gm[i];
            b->vy += g * dt; b->x += b->vx * dt; b->y += b->vy * dt;
            float dx = b->x - CR, dy = b->y - CR, d = sqrtf(dx * dx + dy * dy), lim = CR - 4 - b->r;
            if (d > lim && d > 0.01f) {
                float nx = dx / d, ny = dy / d, vn = b->vx * nx + b->vy * ny;
                b->x = CR + nx * lim; b->y = CR + ny * lim;
                if (vn > 0) { b->vx -= (1 + e) * vn * nx; b->vy -= (1 + e) * vn * ny; b->vx *= 0.99f; b->vy *= 0.99f; }
            }
            {   /* the Back dome is a fixed marble: they land on it and roll off its curve, as on every marble screen */
                float qx = b->x - CR, qy = b->y - (BACK_DOME_TOP + DOME_R), qd = sqrtf(qx * qx + qy * qy), m = DOME_R + b->r;
                if (qd < m && qd > 0.01f) {
                    float nx = qx / qd, ny = qy / qd, vn = b->vx * nx + b->vy * ny;
                    b->x = CR + nx * m; b->y = BACK_DOME_TOP + DOME_R + ny * m;
                    if (vn < 0) { b->vx -= (1 + e) * vn * nx; b->vy -= (1 + e) * vn * ny; }
                }
            }
            if (gm_down && gm_moved) {                      /* the finger is a round pusher */
                float px = b->x - fx, py = b->y - fy, pd = sqrtf(px * px + py * py), m = b->r + 20;
                if (pd < m && pd > 0.01f) {
                    float nx = px / pd, ny = py / pd;
                    b->x = fx + nx * m; b->y = fy + ny * m;
                    float rv = (b->vx - fvx) * nx + (b->vy - fvy) * ny;
                    if (rv < 0) { b->vx -= 1.7f * rv * nx; b->vy -= 1.7f * rv * ny; }
                }
            }
        }
        for (int i = 0; i < gm_n; i++) for (int j = i + 1; j < gm_n; j++) {
            gm_ball *a = &gm[i], *c = &gm[j];
            float dx = c->x - a->x, dy = c->y - a->y, d = sqrtf(dx * dx + dy * dy), m = a->r + c->r + 1;
            if (d < 0.001f) d = 0.001f;
            if (d < m) {
                float nx = dx / d, ny = dy / d, ov = m - d, ma = a->r * a->r, mc = c->r * c->r, tot = ma + mc;
                a->x -= nx * ov * mc / tot; a->y -= ny * ov * mc / tot; c->x += nx * ov * ma / tot; c->y += ny * ov * ma / tot;
                float rv = (c->vx - a->vx) * nx + (c->vy - a->vy) * ny;
                if (rv < 0) { float jj = -(1 + e) * rv / (1 / ma + 1 / mc); a->vx -= jj * nx / ma; a->vy -= jj * ny / ma; c->vx += jj * nx / mc; c->vy += jj * ny / mc; }
            }
        }
    }
    gm_prev = gm_p;
    for (int i = 0; i < gm_n; i++) lv_obj_set_pos(gm[i].o, (int)lrintf(gm[i].x - gm[i].r), (int)lrintf(gm[i].y - gm[i].r));
}
static void gm_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p);
    if (c == LV_EVENT_PRESSED) { gm_down = true; gm_p = gm_prev = gm_p0 = p; gm_moved = 0; gm_t0 = lv_tick_get(); return; }
    if (c == LV_EVENT_PRESSING) { gm_p = p; if (LV_ABS(p.x - gm_p0.x) + LV_ABS(p.y - gm_p0.y) > 10) gm_moved = 1; return; }
    if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) {
        gm_down = false;
        if (!gm_moved && lv_tick_elaps(gm_t0) < 400) {      /* a tap: take away the marble under it, or add one */
            for (int i = gm_n - 1; i >= 0; i--) {
                float dx = p.x - gm[i].x, dy = p.y - gm[i].y;
                if (dx * dx + dy * dy < gm[i].r * gm[i].r) { gm_remove(i); click_play(); return; }
            }
            gm_add(p.x, p.y); click_play();
        }
    }
}
static void leave_hint(lv_obj_t *s, const char *t, int y) {   /* a short note that fades (Ofir 23:56: no close button) */
    lv_obj_t *h = text(s, t, &lv_font_montserrat_16, 230, hx(scr.ink));
    lv_obj_align(h, LV_ALIGN_CENTER, 0, y); lv_obj_remove_flag(h, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_fade_out(h, 600, 2200);
}
static void game_close(lv_event_t *e) { gm_stop(); back_go(); }   /* the dome's Back stops it through gm_gone */
static void build_game(lv_obj_t *s, const struct node *self) {
    gm_stop(); gm_n = 0; gm_k = 0; gm_scr = s; gm_last = lv_tick_get();
    lv_obj_set_style_bg_image_src(s, NULL, 0);              /* a plain colour, as 1.1: the sheen redrawn under every marble
                                                               each frame cost the frame rate the motion needs */
    lv_obj_add_event_cb(s, gm_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE);
    static const lv_event_code_t codes[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(s, gm_touch, codes[k], NULL);
    for (int k = 0; k < 12; k++) { gm_add(CR - 80 + (k * 47) % 160, -40.0f - k * 30); gm[k].vx = (float)((k * 53) % 7 - 3) * 120; }
    lv_obj_add_event_cb(s, game_close, LV_EVENT_LONG_PRESSED, NULL);   /* a long press leaves too, as in 1.1 */
    gm_timer = lv_timer_create(gm_tick, 16, NULL);
    back_dome(s);                                     /* Ofir 06:16: "There's no back on the game" */
}

/* Sing (1.1, Ofir 02:05): hum or sing to fly your marble. A higher note lifts it, a lower one lets it down, and with
   no sound it sinks. Gates slide in from the right; float through their gaps. Each gap passed is a point; touching
   a gate starts the count again. The little marbles behind are blown about by how loud you are. The note range
   follows your voice: its middle is the average of your notes over the last few seconds, about an octave across. */
#define SG_GATES 3
#define SG_DUST 6
#define SG_X 112
#define SG_R 15
#define SG_GAP 116
#define SG_W 26
static lv_obj_t *sg_scr, *sg_me, *sg_score, *sg_bar[SG_GATES][2], *sg_dust[SG_DUST];
static lv_timer_t *sg_timer;
static float sg_y, sg_vy, sg_mid, sg_gx[SG_GATES], sg_gy[SG_GATES], sg_dx[SG_DUST], sg_dy[SG_DUST], sg_dvx[SG_DUST], sg_dvy[SG_DUST];
static bool sg_hit[SG_GATES], sg_passed[SG_GATES]; static int sg_points, sg_flash; static uint32_t sg_last;
static wave sg_wave;
static void sg_stop(void) { if (sg_timer) { lv_timer_delete(sg_timer); sg_timer = NULL; } mic_monitor_close(); }
static void sg_gone(lv_event_t *e) { if (lv_event_get_target(e) == sg_scr) { sg_stop(); sg_scr = NULL; } }
static uint32_t sg_colour(int k) {                          /* a palette colour that stands out from the screen */
    for (int j = 0; j < pal_n; j++) { int p = 1 + (k + j) % (pal_n - 1);
        for (int v = 0; v < 2; v++) if (colour_dist(pal[p][v], scr.bg) >= STY_COLOUR_SAME && colour_dist(pal[p][v], scr.ink) >= STY_COLOUR_SAME) return pal[p][v]; }
    return scr.ink;
}
static void sg_place_gate(int g) {
    float top = sg_gy[g] - SG_GAP / 2.0f, bot = sg_gy[g] + SG_GAP / 2.0f;
    lv_obj_set_pos(sg_bar[g][0], (int)sg_gx[g], -20); lv_obj_set_height(sg_bar[g][0], (int)top + 20);
    lv_obj_set_pos(sg_bar[g][1], (int)sg_gx[g], (int)bot); lv_obj_set_height(sg_bar[g][1], 2 * CR + 20 - (int)bot);
}
static void sg_new_gate(int g, float x) {
    sg_gx[g] = x; sg_gy[g] = 120 + (float)lv_rand(0, 120); sg_hit[g] = sg_passed[g] = false;
    for (int k = 0; k < 2; k++) lv_obj_set_style_bg_color(sg_bar[g][k], hx(sg_colour(g + 2)), 0);
    sg_place_gate(g);
}
static void sg_tick(lv_timer_t *t) {
    uint32_t ms = lv_tick_elaps(sg_last); sg_last = lv_tick_get(); if (ms > 80) ms = 80;
    float dt = ms / 1000.0f;
    int hz = 0, loud = mic_pitch(&hz);
    { int16_t w[WAVE_N]; if (mic_last_wave(w, WAVE_N) == WAVE_N) wave_show(&sg_wave, w); }   /* what it heard, drawn behind */
    float top = 44, bottom = BACK_DOME_TOP - SG_R - 6;         /* above the Back dome */
    if (hz >= 80 && hz <= 1000) {                           /* a note: the marble goes to its height */
        float l = log2f((float)hz);
        sg_mid += (l - sg_mid) * 0.015f;                    /* the range follows the voice, slowly */
        float want = CR - (l - sg_mid) / 0.5f * (CR - top);
        if (want < top) want = top;
        if (want > bottom) want = bottom;
        sg_vy = (want - sg_y) * 6.0f;
        lv_display_trigger_activity(NULL);                  /* singing keeps the screen awake */
    } else sg_vy += 260 * dt;                               /* silence: it sinks */
    if (sg_vy > 300) sg_vy = 300;
    sg_y += sg_vy * dt;
    if (sg_y < top) { sg_y = top; sg_vy = 0; }
    if (sg_y > bottom) { sg_y = bottom; sg_vy = 0; }
    lv_obj_set_pos(sg_me, SG_X - SG_R, (int)lrintf(sg_y) - SG_R);
    for (int g = 0; g < SG_GATES; g++) {                    /* gates slide left, about one every 2.5 s */
        sg_gx[g] -= 72 * dt;
        if (sg_gx[g] < -SG_W - 10) {
            float far = 0; for (int h = 0; h < SG_GATES; h++) if (sg_gx[h] > far) far = sg_gx[h];
            sg_new_gate(g, far + 180);
        }
        sg_place_gate(g);
        bool over = sg_gx[g] < SG_X + SG_R && sg_gx[g] + SG_W > SG_X - SG_R;
        if (over && !sg_hit[g] && (sg_y - SG_R < sg_gy[g] - SG_GAP / 2.0f || sg_y + SG_R > sg_gy[g] + SG_GAP / 2.0f)) {
            sg_hit[g] = true; sg_points = 0; sg_flash = 12;
        }
        if (!sg_passed[g] && !sg_hit[g] && sg_gx[g] + SG_W < SG_X - SG_R) { sg_passed[g] = true; sg_points++; click_play(); }
    }
    char b[16]; snprintf(b, sizeof b, "%d", sg_points); lv_label_set_text(sg_score, b);
    lv_obj_set_style_bg_color(sg_me, sg_flash > 0 && (sg_flash / 3) % 2 ? QUIET(110) : hx(scr.ink), 0);   /* a hit: it blinks */
    if (sg_flash > 0) sg_flash--;
    for (int i = 0; i < SG_DUST; i++) {                     /* blown by a loud voice, drifting when quiet */
        float push = loud * 4.0f;
        sg_dvx[i] += ((float)lv_rand(0, 200) - 100) / 100.0f * push * dt * 10; sg_dvy[i] += ((float)lv_rand(0, 200) - 100) / 100.0f * push * dt * 10;
        sg_dvx[i] *= 0.96f; sg_dvy[i] *= 0.96f;
        sg_dx[i] += sg_dvx[i] * dt; sg_dy[i] += sg_dvy[i] * dt;
        float dx = sg_dx[i] - CR, dy = sg_dy[i] - CR, d = sqrtf(dx * dx + dy * dy);
        if (d > CR - 20) { sg_dx[i] = CR + dx / d * (CR - 20); sg_dy[i] = CR + dy / d * (CR - 20); sg_dvx[i] = -sg_dvx[i]; sg_dvy[i] = -sg_dvy[i]; }
        lv_obj_set_pos(sg_dust[i], (int)sg_dx[i] - 7, (int)sg_dy[i] - 7);
    }
}
static void sing_close(lv_event_t *e) { sg_stop(); back_go(); }
static void build_sing(lv_obj_t *s, const struct node *self) {
    sg_stop(); sg_scr = s;
    lv_obj_set_style_bg_image_src(s, NULL, 0);              /* a plain colour, as 1.1, for an even frame rate */
    lv_obj_add_event_cb(s, sg_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s, sing_close, LV_EVENT_LONG_PRESSED, NULL);
    wave_make(s, &sg_wave, 2 * CR - 40, 90, CR, CR);         /* behind everything else on the screen */
    for (int i = 0; i < SG_DUST; i++) {
        lv_obj_t *o = sg_dust[i] = lv_obj_create(s); lv_obj_remove_style_all(o);
        lv_obj_set_size(o, 14, 14); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_40, 0);
        lv_obj_set_style_bg_color(o, hx(sg_colour(i)), 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
        sg_dx[i] = 90 + (i * 61) % 180; sg_dy[i] = 90 + (i * 97) % 180; sg_dvx[i] = sg_dvy[i] = 0;
    }
    for (int g = 0; g < SG_GATES; g++) for (int k = 0; k < 2; k++) {
        lv_obj_t *o = sg_bar[g][k] = lv_obj_create(s); lv_obj_remove_style_all(o);
        lv_obj_set_width(o, SG_W); lv_obj_set_style_radius(o, SG_W / 2, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    }
    for (int g = 0; g < SG_GATES; g++) sg_new_gate(g, 2 * CR + 40 + g * 180);
    sg_me = lv_obj_create(s); lv_obj_remove_style_all(sg_me);
    lv_obj_set_size(sg_me, 2 * SG_R, 2 * SG_R); lv_obj_set_style_radius(sg_me, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(sg_me, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(sg_me, hx(scr.ink), 0); lv_obj_remove_flag(sg_me, LV_OBJ_FLAG_CLICKABLE);
    sg_y = CR; sg_vy = 0; sg_mid = log2f(200); sg_points = 0; sg_flash = 0;
    sg_score = text(s, "0", &lv_font_montserrat_28, 100, hx(scr.ink));
    lv_obj_align(sg_score, LV_ALIGN_TOP_MID, 0, 18); lv_obj_remove_flag(sg_score, LV_OBJ_FLAG_CLICKABLE);
    leave_hint(s, "Hum high to rise, low to sink", 70);
    back_dome(s);
    mic_monitor_open(setting_mic() ? setting_mic() : 1);
    sg_last = lv_tick_get();
    sg_timer = lv_timer_create(sg_tick, 33, NULL);
}

/* The iPod (1.1's click wheel, after the iPod's): MENU at the top and the back, forward and play marks round a small
   round screen with a classic list. Slide round to move (faster spins move further), tap the middle to choose, tap
   MENU to go back; MENU on the first list leaves. Just menus: nothing plays. The wheel is the screen's colour, the
   small screen its inverse, and the chosen row the wheel's colour again. */
typedef struct w_menu { const char *title; int n; const char *const *items; const struct w_menu *const *sub; } w_menu;
static const w_menu m_songs = { "Songs", 60, NULL, NULL };   /* items made as "Song 1".."Song 60" */
static const char *const music_items[] = { "Playlists", "Artists", "Albums", "Songs", "Genres" };
static const w_menu *const music_sub[] = { NULL, NULL, NULL, &m_songs, NULL };
static const w_menu m_music = { "Music", 5, music_items, music_sub };
static const char *const ip_extras_items[] = { "Clock", "Notes", "Stopwatch" };
static const w_menu m_ip_extras = { "Extras", 3, ip_extras_items, NULL };
static const char *const ip_settings_items[] = { "Clicker", "Brightness", "About" };
static const w_menu m_ip_settings = { "Settings", 3, ip_settings_items, NULL };
static const char *const top_items[] = { "Music", "Photos", "Extras", "Settings", "Shuffle", "Now playing" };
static const w_menu *const top_sub[] = { &m_music, NULL, &m_ip_extras, &m_ip_settings, NULL, NULL };
static const w_menu m_top = { "Puck", 6, top_items, top_sub };
#define W_ROWS 5                                            /* five rows fit inside the small round screen */
static const w_menu *w_path[4];
static int w_sel[4], w_depth;
static lv_obj_t *w_title, *w_row[W_ROWS], *w_lab[W_ROWS], *w_arrow[W_ROWS];
static const char *w_label(const w_menu *m, int i) {
    static char b[16];
    if (m->items) return m->items[i];
    snprintf(b, sizeof b, "Song %d", i + 1);
    return b;
}
static void w_paint(void) {
    const w_menu *m = w_path[w_depth];
    int s = w_sel[w_depth];
    int start = s - 2; if (start > m->n - W_ROWS) start = m->n - W_ROWS; if (start < 0) start = 0;
    lv_label_set_text(w_title, m->title);
    for (int k = 0; k < W_ROWS; k++) {
        int i = start + k;
        if (i >= m->n) { lv_obj_add_flag(w_row[k], LV_OBJ_FLAG_HIDDEN); continue; }
        lv_obj_remove_flag(w_row[k], LV_OBJ_FLAG_HIDDEN);
        bool on = i == s;
        lv_obj_set_style_bg_opa(w_row[k], on ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
        lv_obj_set_style_text_color(w_row[k], hx(on ? scr.ink : scr.bg), 0);
        lv_label_set_text(w_lab[k], w_label(m, i));
        lv_label_set_text(w_arrow[k], m->sub && m->sub[i] ? LV_SYMBOL_RIGHT : "");
    }
}
static void w_step(int dir) {
    const w_menu *m = w_path[w_depth];
    int ni = w_sel[w_depth] + dir;
    if (ni < 0) ni = 0;
    if (ni > m->n - 1) ni = m->n - 1;
    if (ni == w_sel[w_depth]) return;                       /* the end of the list: no click, like the original */
    w_sel[w_depth] = ni; w_paint(); click_play();
}
static void w_center(void) {
    const w_menu *m = w_path[w_depth];
    int i = w_sel[w_depth];
    click_play();
    if (m->sub && m->sub[i] && w_depth < 3) { w_path[++w_depth] = m->sub[i]; w_sel[w_depth] = 0; w_paint(); }
    else lv_label_set_text_fmt(w_title, "%s: just a menu", w_label(m, i));   /* until the next turn of the wheel */
}
static void w_ring_tap(int deg) {
    if (deg < -60 && deg > -120) {                          /* MENU, at the top */
        click_play();
        if (w_depth > 0) { w_depth--; w_paint(); }
        else back_go();                                     /* MENU on the first list leaves */
    }
}
static lv_obj_t *w_mark(lv_obj_t *parent, const char *sym, lv_align_t al, int x, int y) {
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, sym);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(l, QUIET(190), 0);
    lv_obj_align(l, al, x, y);
    return l;
}
static void build_ipod(lv_obj_t *s, const struct node *self) {
    w_depth = 0; w_path[0] = &m_top; w_sel[0] = 0;
    lv_obj_t *menu_l = w_mark(s, "MENU", LV_ALIGN_TOP_MID, 0, 18);
    lv_obj_set_style_text_font(menu_l, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_letter_space(menu_l, 2, 0);
    w_mark(s, LV_SYMBOL_PREV, LV_ALIGN_LEFT_MID, 24, 0);
    w_mark(s, LV_SYMBOL_NEXT, LV_ALIGN_RIGHT_MID, -24, 0);
    lv_obj_t *in = lv_obj_create(s);                        /* the small round screen in the middle */
    lv_obj_set_size(in, 216, 216); lv_obj_center(in);
    lv_obj_set_style_radius(in, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_clip_corner(in, true, 0);
    lv_obj_set_style_bg_color(in, hx(scr.ink), 0); lv_obj_set_style_bg_opa(in, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(in, QUIET(120), 0);
    lv_obj_set_style_border_width(in, 3, 0);
    lv_obj_set_style_pad_all(in, 0, 0);
    lv_obj_remove_flag(in, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_text_color(in, hx(scr.bg), 0);
    w_title = lv_label_create(in);
    lv_obj_set_style_text_font(w_title, &lv_font_montserrat_14, 0);
    lv_obj_align(w_title, LV_ALIGN_TOP_MID, 0, 22);
    lv_obj_t *rule = lv_obj_create(in);
    lv_obj_set_size(rule, 216, 1); lv_obj_align(rule, LV_ALIGN_TOP_MID, 0, 45);
    lv_obj_set_style_bg_color(rule, mixc(scr.bg, scr.ink, 70), 0); lv_obj_set_style_border_width(rule, 0, 0);
    lv_obj_remove_flag(rule, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < W_ROWS; k++) {
        lv_obj_t *r = lv_obj_create(in);
        lv_obj_set_size(r, 172, 26); lv_obj_align(r, LV_ALIGN_TOP_MID, 0, 50 + k * 26);
        lv_obj_set_style_radius(r, 6, 0);
        lv_obj_set_style_bg_color(r, hx(scr.bg), 0);
        lv_obj_set_style_border_width(r, 0, 0);
        lv_obj_set_style_pad_hor(r, 12, 0); lv_obj_set_style_pad_ver(r, 0, 0);
        lv_obj_remove_flag(r, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
        w_lab[k] = lv_label_create(r);
        lv_obj_set_style_text_font(w_lab[k], &lv_font_montserrat_14, 0);
        lv_obj_align(w_lab[k], LV_ALIGN_LEFT_MID, 0, 0);
        w_arrow[k] = lv_label_create(r);
        lv_obj_set_style_text_font(w_arrow[k], &lv_font_montserrat_12, 0);
        lv_obj_align(w_arrow[k], LV_ALIGN_RIGHT_MID, 0, 0);
        w_row[k] = r;
    }
    w_paint();
    static const wheel_cbs cbs = { .step = w_step, .center = w_center, .ring_tap = w_ring_tap };
    wheel_attach(s, &cbs);
    back_dome(s);                                           /* the play mark's place at the bottom is Back's, as everywhere */
}
static const struct node n_game = { NULL, NULL, NULL, 0, build_game }, n_sing = { NULL, NULL, NULL, 0, build_sing },
    n_ipod = { NULL, NULL, NULL, 0, build_ipod };
static const item extras_items[] = { { "Game", &n_game }, { "iPod", &n_ipod }, { "Sing", &n_sing } };   /* Word list practice comes back with the swipe typing */
static const node n_extras = { "Extras", NULL, extras_items, N(extras_items), NULL };
static const node n_reset = { "Reset settings", "Every setting goes back to its default. Your wallet stays", reset_items, 1, NULL };
static const node n_about = { NULL, NULL, NULL, 0, build_about11 };
static const item settings_items[] = { { "Display", &n_display }, { "Screensaver", &n_saver }, { "Colors", &n_colours }, { "Sound", &n_sound },
    { "Security", &n_security }, { "Extras", &n_extras }, { "Phrase", &n_phrase }, { "Learn", &n_learn }, { "Reset settings", &n_reset },
#if CONFIG_PUCK_DEV_UPDATE
    { "Update software", &n_update },                       /* as 1.1, development build only */
#endif
    { "About", &n_about } };
static const node n_settings = { "Settings", NULL, settings_items, N(settings_items), NULL };
static const item home_new[] = { { "Create a wallet", &n_create }, { "I have a wallet", &n_have }, { "Settings", &n_settings } };
static const item home_open[] = { { "Your wallet", &n_wallet }, { "Sign a payment", &n_sign }, { "Settings", &n_settings } };
static node n_home = { NULL, NULL, home_new, N(home_new), NULL };

static void show_node(bool back) {
    nav_entry *ne = &nav[nav_top];
    const node *nd = ne->n;
    node_back = back; qr_on_screen = false; view_reset();
    if (nd->qr) ne->l = qr_look(ne->l);
    lv_obj_t *s = page_new(ne->l);
    if (nd->build) nd->build(s, nd);
    else {
        if (nd->title) title(s, nd->title);
        if (nd->foot) { lv_obj_t *f = text(s, nd->foot, &lv_font_montserrat_12, 230, QUIET(168)); lv_obj_align(f, LV_ALIGN_TOP_MID, 0, nd->title ? 62 : 34); }   /* 1.1's muted line */
        marbles(s, nd, back, 0);
        if (nav_top == 0) eyes_make(s);
    }
    uint32_t n = lv_obj_get_child_count(s);                 /* words stay above the marbles */
    for (uint32_t i = 0; i < n; i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (lv_obj_check_type(o, &lv_label_class)) lv_obj_move_foreground(o); }
    lv_screen_load_anim(s, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}
static void go_home(void) {
    n_home.items = have_wallet ? home_open : home_new; n_home.n = have_wallet ? N(home_open) : N(home_new);
    nav_top = 0; memset(&nav[0], 0, sizeof nav[0]);
    nav[0].n = &n_home; nav[0].l = (look){ BASE_DARK, BASE_LIGHT }; nav[0].pressed = -1;   /* Home is always the base pair */
    show_node(false);
}


/* ---------------- the opening (1.1's, as Ofir asked: "keep the splash screen the same as it was") ----------------
   The ring draws itself, a ball falls onto it and settles centred on the line. Then the ring grows, its line
   passes over the ball, the ball falls through the middle and bounces on the inside of the growing ring, swelling
   and shrinking, and two more balls come out of it. When the ring is the screen's edge, the three balls carry on
   as Home's marbles, in one movement, with no fade. Real gravity and bounces, worked out step by step. */
#define OP_G 2200.0f                                        /* gravity, pixels per second squared */
#define OP_RING 70                                          /* the middle of the ring's line at the start */
#define OP_BALL 26                                          /* the ball: wider than the line, so it shows inside and out */
#define OP_GROW 2000                                        /* ms: when the ring starts to grow */
#define OP_N 2
static struct { lv_obj_t *ring, *ball, *o[OP_N]; lv_timer_t *timer; uint32_t t0, last; float x, y, vx, vy, r;
    float ox[OP_N], oy[OP_N], ovx[OP_N], ovy[OP_N]; bool inside; } op;
static const float OP_R[OP_N] = { 17, 12 };
static float op_ease(float x) { x = x < 0 ? 0 : x > 1 ? 1 : x; return x * x * (3 - 2 * x); }
static float op_radius(float ms) { float t = (ms - OP_GROW) / 1000.0f; return t <= 0 ? OP_RING : OP_RING + 25 * t + 55 * t * t; }
static float op_ball(float ms) { float t = (ms - OP_GROW) / 1000.0f; return t <= 0 ? OP_BALL : OP_BALL + 34 * (0.5f - 0.5f * cosf(t * 6.2832f / 1.2f)); }
static void op_physics(float ms, float dt) {
    float r = op_radius(ms), rdot = (op_radius(ms + 1) - r) * 1000;
    if (ms < 560) { op.x = CR; op.y = -40; op.vx = op.vy = 0; return; }   /* the ball waits above the screen while the ring draws */
    op.vy += OP_G * dt; op.x += op.vx * dt; op.y += op.vy * dt;
    float dx = op.x - CR, dy = op.y - CR, d = sqrtf(dx * dx + dy * dy);
    if (d < 0.01f) return;
    float nx = dx / d, ny = dy / d;
    if (ms < OP_GROW) {                                     /* on the outside: the ball sits centred on the line */
        if (d < r) { float vn = op.vx * nx + op.vy * ny; op.x = CR + nx * r; op.y = CR + ny * r;
            if (vn < 0) { vn = vn > -60 ? vn : vn * 1.45f; op.vx -= vn * nx; op.vy -= vn * ny; } }   /* back at 0.45, resting when slow */
        return;
    }
    if (!op.inside) { op.inside = d < r - 18; if (op.vx == 0) op.vx = 35; return; }   /* the line passes over it; a slight nudge */
    for (int k = 0; k < OP_N; k++) {                        /* the other two */
        op.ovy[k] += OP_G * dt; op.ox[k] += op.ovx[k] * dt; op.oy[k] += op.ovy[k] * dt;
        float ex = op.ox[k] - CR, ey = op.oy[k] - CR, ed = sqrtf(ex * ex + ey * ey), lim = r - 5 - OP_R[k];
        if (ed > lim && ed > 0.01f) { float ux = ex / ed, uy = ey / ed, vn = op.ovx[k] * ux + op.ovy[k] * uy;
            op.ox[k] = CR + ux * lim; op.oy[k] = CR + uy * lim; if (vn > 0) { op.ovx[k] -= 1.9f * vn * ux; op.ovy[k] -= 1.9f * vn * uy; } }
        float bx[OP_N + 1], by[OP_N + 1], br[OP_N + 1]; int nb = 0;   /* they bump into the main ball and each other */
        bx[nb] = op.x; by[nb] = op.y; br[nb++] = op_ball(ms) / 2;
        for (int j = 0; j < OP_N; j++) if (j != k) { bx[nb] = op.ox[j]; by[nb] = op.oy[j]; br[nb++] = OP_R[j]; }
        for (int j = 0; j < nb; j++) {
            float cx = op.ox[k] - bx[j], cy = op.oy[k] - by[j], cd = sqrtf(cx * cx + cy * cy), m = OP_R[k] + br[j];
            if (cd < m && cd > 0.01f) { float ux = cx / cd, uy = cy / cd, vn = op.ovx[k] * ux + op.ovy[k] * uy;
                op.ox[k] = bx[j] + ux * m; op.oy[k] = by[j] + uy * m;
                if (vn < 0) { op.ovx[k] -= 1.8f * vn * ux; op.ovy[k] -= 1.8f * vn * uy; }
                if (j == 0) { float vm = op.vx * ux + op.vy * uy; if (vm > 0) { op.vx -= 0.6f * vm * ux; op.vy -= 0.6f * vm * uy; } } }
        }
    }
    float in = r - 5 - op_ball(ms) / 2.0f;                  /* the inside edge of the 10 px line, less the ball */
    if (r < 230 && d > in) { float vrel = op.vx * nx + op.vy * ny - rdot; op.x = CR + nx * in; op.y = CR + ny * in;
        if (vrel > 0) { op.vx -= 1.75f * vrel * nx; op.vy -= 1.75f * vrel * ny; } }   /* 0.75 of its speed back */
}
static void op_tick(lv_timer_t *t) {
    uint32_t now = lv_tick_get(); float ms = (float)(uint32_t)(now - op.t0), step = (uint32_t)(now - op.last) / 1000.0f; op.last = now;
    for (float done = 0; done < step; done += 0.004f) op_physics(ms - (step - done) * 1000, LV_MIN(0.004f, step - done));
    op.r = op_radius(ms);
    lv_obj_set_size(op.ring, (int32_t)(2 * (op.r + 5)), (int32_t)(2 * (op.r + 5))); lv_obj_center(op.ring);
    lv_arc_set_value(op.ring, (int32_t)(360 * op_ease(ms / 700.0f)));
    int bd = (int)lrintf(op_ball(ms)); lv_obj_set_size(op.ball, bd, bd);
    lv_obj_set_pos(op.ball, (int32_t)lrintf(op.x) - bd / 2, (int32_t)lrintf(op.y) - bd / 2);
    for (int k = 0; k < OP_N; k++) {
        if (op.inside && ms > OP_GROW + 600) lv_obj_remove_flag(op.o[k], LV_OBJ_FLAG_HIDDEN);
        else { op.ox[k] = op.x; op.oy[k] = op.y; op.ovx[k] = k ? -220 : 260; op.ovy[k] = -300; }   /* they come out of the main ball */
        lv_obj_set_pos(op.o[k], (int32_t)lrintf(op.ox[k] - OP_R[k]), (int32_t)lrintf(op.oy[k] - OP_R[k]));
    }
    if (op.r >= CR - 8 || ms > 7000) {                      /* the ring is the screen's edge: on into Home */
        lv_timer_delete(op.timer); op.timer = NULL;
        hand.n = 1 + OP_N;
        hand.x[0] = op.x; hand.y[0] = op.y; hand.vx[0] = op.vx; hand.vy[0] = op.vy; hand.r[0] = op_ball(ms) / 2; hand.c[0] = (look){ pal[1][0], pal[1][1] };   /* Create a wallet stays Glacier */
        for (int k = 0; k < OP_N; k++) { bool out = !lv_obj_has_flag(op.o[k], LV_OBJ_FLAG_HIDDEN);
            hand.x[k + 1] = out ? op.ox[k] : op.x; hand.y[k + 1] = out ? op.oy[k] : op.y; hand.vx[k + 1] = op.ovx[k]; hand.vy[k + 1] = op.ovy[k];
            hand.r[k + 1] = OP_R[k]; hand.c[k + 1] = (look){ pal[(k + 2) % pal_n][0], pal[(k + 2) % pal_n][1] }; }
        go_home();
    }
}
static void opening(void) {
    lv_obj_t *s = page_new((look){ BASE_DARK, BASE_LIGHT });
    op.ring = lv_arc_create(s);
    lv_arc_set_rotation(op.ring, 270); lv_arc_set_bg_angles(op.ring, 0, 360); lv_arc_set_range(op.ring, 0, 360); lv_arc_set_value(op.ring, 0);
    lv_obj_remove_style(op.ring, NULL, LV_PART_KNOB); lv_obj_remove_flag(op.ring, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_opa(op.ring, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_arc_color(op.ring, hx(BASE_LIGHT), LV_PART_INDICATOR); lv_obj_set_style_arc_width(op.ring, 10, LV_PART_INDICATOR);
    op.ball = lv_obj_create(s); lv_obj_remove_style_all(op.ball);
    lv_obj_set_size(op.ball, OP_BALL, OP_BALL); lv_obj_set_style_radius(op.ball, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(op.ball, hx(pal[1][0]), 0); lv_obj_set_style_bg_opa(op.ball, LV_OPA_COVER, 0);
    lv_obj_remove_flag(op.ball, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    for (int k = 0; k < OP_N; k++) {                        /* the two that come out of it, in the next palette colours */
        lv_obj_t *o = op.o[k] = lv_obj_create(s); lv_obj_remove_style_all(o);
        lv_obj_set_size(o, (int32_t)(2 * OP_R[k]), (int32_t)(2 * OP_R[k])); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(o, hx(pal[(k + 2) % pal_n][0]), 0);
        lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    }
    op.t0 = op.last = lv_tick_get(); op.x = CR; op.y = -40; op.vx = op.vy = 0; op.r = OP_RING; op.inside = false;
    lv_screen_load_anim(s, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
    op.timer = lv_timer_create(op_tick, 16, NULL); op_tick(op.timer);
}

/* ---------------- first start: which screen settings look right (1.1's, Ofir Dec 25: "the screen blinking test") ----------------
   The seller's boards come with one of two screen settings. The puck shows "Can you see this?" with a big Tap here
   and counts down; every 5 seconds (Ofir 05:59: "let's change it to 5 seconds") it tries the other setting, so a
   screen that shows nothing blinks into a clear one. A tap keeps the setting it was on. The microphone is found by
   ear where the puck can tell (mic_auto); otherwise the first, and Settings > Sound > Microphone changes it. */
#define SETUP_S 5
static int try_screen = 1, setup_left;
static lv_obj_t *setup_count, *setup_which, *setup_ring; static lv_timer_t *setup_timer;
static void setup_stop(void) { if (setup_timer) { lv_timer_delete(setup_timer); setup_timer = NULL; } }
static void setup_tick(lv_timer_t *t) {
    if (--setup_left <= 0) {
        try_screen = try_screen == 1 ? 2 : 1;               /* the other start-up settings */
        display_panel_init(try_screen);
        setup_left = SETUP_S;
        lv_label_set_text_fmt(setup_which, "Screen setting %d of 2", try_screen);
    }
    lv_label_set_text_fmt(setup_count, "%d", setup_left);
    lv_arc_set_value(setup_ring, setup_left * 100 / SETUP_S);
}
static void setup_chosen(lv_event_t *e) {
    setup_stop();
    setting_save_screen(try_screen);
    int m = mic_auto();                                     /* the puck can hear which input has a microphone */
    setting_save_mic(m ? m : 1);
    ui_start();
}
void ui_setup(void) {
    settings_read();
    try_screen = setting_screen() ? setting_screen() : 1;
    display_panel_init(try_screen);
    lv_obj_t *s = page_new((look){ BASE_DARK, BASE_LIGHT });
    lv_obj_t *a = setup_ring = lv_arc_create(s);            /* empties as the seconds run out */
    lv_obj_set_size(a, 352, 352); lv_obj_center(a);
    lv_arc_set_rotation(a, 270); lv_arc_set_bg_angles(a, 0, 360); lv_arc_set_range(a, 0, 100); lv_arc_set_value(a, 100);
    lv_obj_remove_style(a, NULL, LV_PART_KNOB); lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(a, QUIET(70), LV_PART_MAIN); lv_obj_set_style_arc_color(a, hx(scr.ink), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(a, 8, LV_PART_MAIN); lv_obj_set_style_arc_width(a, 8, LV_PART_INDICATOR);
    lv_obj_t *t = text(s, "Can you see this?", &lv_font_montserrat_20, 220, hx(scr.ink));
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 52);
    lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b);
    lv_obj_set_size(b, 200, 200); lv_obj_center(b);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, hx(scr.ink), 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(b, setup_chosen, LV_EVENT_CLICKED, NULL);
    lv_obj_t *l = text(b, "Tap here", &lv_font_montserrat_28, 180, hx(scr.bg)); lv_obj_align(l, LV_ALIGN_CENTER, 0, -24);
    setup_count = text(b, "", &lv_font_montserrat_28, 100, hx(scr.bg)); lv_obj_align(setup_count, LV_ALIGN_CENTER, 0, 30);
    setup_which = text(s, "", &lv_font_montserrat_16, 240, hx(scr.ink)); lv_obj_align(setup_which, LV_ALIGN_BOTTOM_MID, 0, -50);
    setup_left = SETUP_S;
    lv_label_set_text_fmt(setup_count, "%d", setup_left);
    lv_label_set_text_fmt(setup_which, "Screen setting %d of 2", try_screen);
    lv_screen_load_anim(s, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
    setup_stop(); setup_timer = lv_timer_create(setup_tick, 1000, NULL);
}

void ui_start(void) {
    static bool started;
    setup_stop();                                           /* from the first-start screen test */
    settings_read();
    bool first = !started; forget_text();
    if (!started) { click_start(); started = true; }
    have_wallet = false;
    if (puck_seed_exists()) {                               /* a wallet kept on the puck (Security > Kept on the puck) */
        char p[200] = ""; if (puck_seed_read(w_words, sizeof w_words, p, sizeof p) && mnemonic_check(w_words)) {
            snprintf(w_pass, sizeof w_pass, "%s", p); have_wallet = true; wallet_keys(); }
        memzero(p, sizeof p);
    }
    if (first) opening(); else go_home();                     /* the opening, once each time the puck starts */
}

void ui_poll(void) {
    sleep_check();
    if (!sound_q) return;
    sound_event e;
    while (xQueueReceive(sound_q, &e, 0) == pdTRUE) {
        if (!listen_mode) { free(e.text); continue; }
        if (e.kind == SOUND_PROGRESS) {
            lv_display_trigger_activity(NULL);
            if (listen_line) lv_label_set_text_fmt(listen_line, "Part %d of %d", e.have, e.count);
            if (listen_mode == LISTEN_TEST && listen_text && e.text) lv_label_set_text(listen_text, e.text);
            free(e.text);
        } else if (e.kind == SOUND_BAD) { if (listen_line) lv_label_set_text(listen_line, "A part was missed, keep playing"); }
        else if (e.kind == SOUND_OTHER_KEY) { if (listen_line) lv_label_set_text(listen_line, "Locked with another lock: scan this one again"); free(e.text); }
        else if (e.kind == SOUND_DONE) {
            if (listen_mode == LISTEN_TEST) {                /* the test keeps listening */
                char b[80]; snprintf(b, sizeof b, "Heard %d characters, checked", e.text ? (int)strlen(e.text) : 0);
                if (listen_line) lv_label_set_text(listen_line, b);
                if (listen_text && e.text) lv_label_set_text(listen_text, e.text);
                free(e.text);
            } else if (e.text) heard(e.text);
        }
    }
}
