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
#include "sdcard.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "settings_defaults.h"
#include "styles_defaults.h"
#include "ui.h"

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

/* ---------------- marbles ----------------
   Real gravity would be 77,000 px/s^2 (the screen is 45.7 mm across); they fall at a gentler pull, scaled by Attraction,
   so they drift together instead of snapping (Ofir on 1.2.8: "sticky, less attracted to each other"). Marbles bounce
   apart when they meet fast, lie still against each other when they meet slowly, settle, and stop; a touch beside them brakes them; a quick tap presses one; a drag carries
   it and lets it glide on with the feel of Inertia. */
typedef struct {
    lv_obj_t *o, *l;
    float x, y, vx, vy, r;
    int32_t sx, sy;                                         /* where it is drawn: it moves only by whole steps, so a resting marble never shivers */
    look c;
    bool back, held, glide, pinned;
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
#define MM_PULL 24000.0f                                    /* the pull at Attraction 1x scale */
static bool mm_place(ball *b) {                             /* true if it moved on the screen */
    float px = b->x - b->r, py = b->y - b->r;
    if (b->o && fabsf(px - b->sx) < 0.8f && fabsf(py - b->sy) < 0.8f && !b->held) return false;
    b->sx = (int32_t)lrintf(px); b->sy = (int32_t)lrintf(py); lv_obj_set_pos(b->o, b->sx, b->sy); return true;
}
static void mm_step(float dt) {
    float g = MM_PULL * ATTRACT[set_attract - 1];
    float age = (lv_tick_get() - mm_t0) / 1000.0f;
    float damp = mm_brake ? 18 : age < 0.8f ? 2.2f : 2.2f + (age - 0.8f) * 5;   /* soft from the start, then they settle */
    for (int i = 0; i < mm_n; i++) {
        ball *b = &mm[i];
        if (b->back || b->held || b->pinned) continue;
        if (b->glide) {                                     /* thrown: slides on, slowing as Inertia says, no gravity */
            float sp = sqrtf(b->vx * b->vx + b->vy * b->vy);
            float k = expf(-INERTIA_DRAG[set_inertia - 1] * dt), f = INERTIA_FRIC[set_inertia - 1] * dt;
            if (sp > 0) { float ns = fmaxf(0, sp * k - f); b->vx *= ns / sp; b->vy *= ns / sp; }
            if (sp < 40) b->glide = false;
        } else {
            b->vy += g * dt;
            float k = expf(-damp * dt); b->vx *= k; b->vy *= k;
            if (age > 0.8f && fabsf(b->vx) + fabsf(b->vy) < 8) b->vx = b->vy = 0;   /* slow enough: it rests */
        }
        b->x += b->vx * dt; b->y += b->vy * dt;
    }
    for (int i = 0; i < mm_n; i++) {                        /* the glass */
        ball *b = &mm[i]; if (b->back || b->pinned) continue;
        float dx = b->x - CR, dy = b->y - CR, d = sqrtf(dx * dx + dy * dy), lim = CR - 2 - b->r;
        if (d > lim && d > 0) {
            float nx = dx / d, ny = dy / d; b->x = CR + nx * lim; b->y = CR + ny * lim;
            float vn = b->vx * nx + b->vy * ny;
            if (vn > 0) { float e = vn > 120 ? 1.4f : 1.0f; b->vx -= e * vn * nx; b->vy -= e * vn * ny; }   /* a fast hit bounces a little; a slow one just stops */
        }
    }
    for (int i = 0; i < mm_n; i++) for (int j = i + 1; j < mm_n; j++) {   /* each other */
        ball *a = &mm[i], *b = &mm[j];
        float dx = b->x - a->x, dy = b->y - a->y, d = sqrtf(dx * dx + dy * dy), m = a->r + b->r + 2;
        if (d >= m || d <= 0.01f) continue;
        float nx = dx / d, ny = dy / d, over = m - d;
        bool fa = a->back || a->held || a->pinned, fb = b->back || b->held || b->pinned;
        if (fa && fb) continue;
        float wa = fa ? 0 : fb ? 1 : 0.5f, wb = 1 - wa;
        a->x -= nx * over * wa; a->y -= ny * over * wa; b->x += nx * over * wb; b->y += ny * over * wb;
        float rv = (b->vx - a->vx) * nx + (b->vy - a->vy) * ny;
        if (rv < 0) {
            float e = rv < -120 ? 0.72f : 0;                 /* fast: they keep 0.72 of their closing speed (the app's); slow: they stick */
            float jj = -(1 + e) * rv;
            if (!fa) { a->vx -= jj * wa * nx; a->vy -= jj * wa * ny; }
            if (!fb) { b->vx += jj * wb * nx; b->vy += jj * wb * ny; }
            float tx = -ny, ty = nx, rt = (b->vx - a->vx) * tx + (b->vy - a->vy) * ty, ft = rt * 0.3f;   /* a little grip as they touch */
            if (!fa) { a->vx += ft * wa * tx; a->vy += ft * wa * ty; }
            if (!fb) { b->vx -= ft * wb * tx; b->vy -= ft * wb * ty; }
        }
    }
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
    for (int k = 0; k < 12; k++) mm_step(ms / 12000.0f);
    bool moved = false, busy = false;
    for (int i = 0; i < mm_n; i++) { moved |= mm_place(&mm[i]); busy |= mm[i].held || mm[i].glide; }
    mm_still = moved ? 0 : mm_still + 1;                     /* still on the screen, frame after frame */
    if (!busy && (mm_still > 12 || lv_tick_elaps(mm_t0) > 4500)) { mm_stop(); mm_remember(); }
}
static void mm_go(void) { mm_t_last = lv_tick_get(); if (!mm_timer) mm_timer = lv_timer_create(mm_tick, 16, NULL); }
static void mm_wake(void) { mm_t0 = lv_tick_get(); mm_still = 0; mm_brake = false; mm_go(); }

/* sizes: the marble most needed is biggest; together they fill about a third of the circle; none bigger than the
   style's cap (Ofir 03:53); Back is always the style's size */
static const uint8_t SIZES[7][7] = { { 60 }, { 60, 44 }, { 56, 42, 34 }, { 54, 40, 34, 28 }, { 52, 38, 32, 28, 25 },
    { 50, 36, 31, 27, 24, 22 }, { 48, 35, 30, 27, 24, 22, 20 } };
static int size_of(int n, int i) { return n <= 7 ? SIZES[n - 1][i] : i == 0 ? 44 : 34 - (i * 8) / n; }   /* past seven: one big, the rest a little smaller each */
static const lv_font_t *font_px(float px) {               /* the puck's nearest size at or under px, 12 at least */
    return px >= 27 ? &lv_font_montserrat_28 : px >= 19.5f ? &lv_font_montserrat_20 : px >= 15.5f ? &lv_font_montserrat_16 : px >= 13.5f ? &lv_font_montserrat_14 : &lv_font_montserrat_12;
}
static const lv_font_t *font_for(int r) { return font_px(fmaxf(12, r * STY_LABEL_K)); }   /* styles.js marble.label_px */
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
static void mm_touch(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p);
    finger = p; finger_down = code != LV_EVENT_RELEASED && code != LV_EVENT_PRESS_LOST;
    if (code == LV_EVENT_PRESSED) {
        t0p = tlast = p; t0t = tlt = lv_tick_get(); fvx = fvy = 0; dragging = false;
        mm_held = ball_at(p);
        if (!mm_held || mm_held->back) { mm_brake = true; for (int i = 0; i < mm_n; i++) mm[i].glide = false; mm_go(); }   /* a touch beside them: they stop */
        return;
    }
    if (code == LV_EVENT_PRESSING) {
        uint32_t dt = lv_tick_elaps(tlt);
        if (dt > 0) { float k = 0.4f; fvx = fvx * (1 - k) + k * (p.x - tlast.x) * 1000.0f / dt; fvy = fvy * (1 - k) + k * (p.y - tlast.y) * 1000.0f / dt; }
        tlast = p; tlt = lv_tick_get();
        if (mm_held && !mm_held->back && !mm_held->pinned && (dragging || abs(p.x - t0p.x) + abs(p.y - t0p.y) > 10)) {
            dragging = true; mm_held->held = true; mm_held->x = p.x; mm_held->y = p.y; mm_held->vx = mm_held->vy = 0;
            mm_brake = false; mm_t0 = lv_tick_get(); mm_go();
        }
        return;
    }
    if (code == LV_EVENT_RELEASED) {
        bool tap = !dragging && lv_tick_elaps(t0t) < 400 && abs(p.x - t0p.x) + abs(p.y - t0p.y) < 10;
        if (mm_held && mm_held->held) {                     /* thrown: it glides on */
            mm_held->held = false; mm_held->glide = true; mm_held->vx = fvx; mm_held->vy = fvy; mm_wake();
        } else if (tap && mm_held) {
            if (mm_held->back) back_go(); else mm_open(mm_held);
        }
        mm_held = NULL; dragging = false;
    }
}

/* the eyes on Home: they follow the finger, look round on their own, and blink now and then */
/* sizes from styles.js eyes, as parts of the circle's radius */
#define EYE_D  ((int32_t)lrintf(2 * STY_EYES_R * CR))
#define EYE_P  ((int32_t)lrintf(2 * STY_EYES_PUPIL * CR))
#define EYE_DX ((int32_t)lrintf(STY_EYES_GAP * CR))
#define EYE_CY ((int32_t)lrintf(STY_EYES_Y * CR))
static lv_obj_t *eye_w[2], *eye_p[2];
static lv_timer_t *eye_timer;
static float eye_x, eye_y; static uint32_t eye_next_look, eye_blink_at;
static bool eyes_asleep;                                    /* Screensaver > Fall asleep: the eyes close */
static void eye_tick(lv_timer_t *t) {
    if (!eye_w[0]) return;
    uint32_t now = lv_tick_get();
    float tx, ty;
    if (finger_down) { tx = (finger.x - CR) / (float)CR; ty = (finger.y - (CR + EYE_CY)) / (float)CR; }
    else {
        static float lx, ly;
        if (now >= eye_next_look) { lx = (float)lv_rand(0, 200) / 100 - 1; ly = (float)lv_rand(0, 120) / 100 - 0.3f; eye_next_look = now + lv_rand(900, 2600); }
        tx = lx; ty = ly;
    }
    float m = sqrtf(tx * tx + ty * ty); if (m > 1) { tx /= m; ty /= m; }
    eye_x += (tx - eye_x) * 0.25f; eye_y += (ty - eye_y) * 0.25f;
    if (now >= eye_blink_at + 140) eye_blink_at = now + lv_rand(2500, 6000);
    bool shut = eyes_asleep || (now >= eye_blink_at && now < eye_blink_at + 140);
    for (int i = 0; i < 2; i++) {
        lv_obj_set_height(eye_w[i], shut ? 4 : EYE_D); lv_obj_align(eye_w[i], LV_ALIGN_CENTER, i ? EYE_DX : -EYE_DX, EYE_CY);
        if (shut) lv_obj_add_flag(eye_p[i], LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(eye_p[i], LV_OBJ_FLAG_HIDDEN);
        float room = EYE_D / 2.0f - EYE_P / 2.0f - 2;      /* how far a pupil can look */
        lv_obj_align(eye_p[i], LV_ALIGN_CENTER, (int32_t)lrintf(eye_x * room), (int32_t)lrintf(eye_y * room));
    }
}
static void eyes_gone(lv_event_t *e) { eye_w[0] = eye_w[1] = NULL; if (eye_timer) { lv_timer_delete(eye_timer); eye_timer = NULL; } }
static void eyes_make(lv_obj_t *s) {
    for (int i = 0; i < 2; i++) {
        lv_obj_t *w = eye_w[i] = lv_obj_create(s); lv_obj_remove_style_all(w);
        lv_obj_set_size(w, EYE_D, EYE_D); lv_obj_set_style_radius(w, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(w, hx(BASE_LIGHT), 0); lv_obj_set_style_bg_opa(w, LV_OPA_COVER, 0);
        lv_obj_remove_flag(w, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_t *p = eye_p[i] = lv_obj_create(w); lv_obj_remove_style_all(p);
        lv_obj_set_size(p, EYE_P, EYE_P); lv_obj_set_style_radius(p, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(p, hx(BASE_DARK), 0); lv_obj_set_style_bg_opa(p, LV_OPA_COVER, 0);
        lv_obj_remove_flag(p, LV_OBJ_FLAG_CLICKABLE);
    }
    lv_obj_add_event_cb(eye_w[0], eyes_gone, LV_EVENT_DELETE, NULL);
    eye_blink_at = lv_tick_get() + 3000; eye_tick(NULL);
    if (!eye_timer) eye_timer = lv_timer_create(eye_tick, 33, NULL);
}

/* ---------------- a marble screen ---------------- */
static lv_obj_t *ball_make(lv_obj_t *s, ball *b, const char *label) {
    lv_obj_t *o = b->o = lv_obj_create(s); lv_obj_remove_style_all(o);
    b->sx = b->sy = -10000;                                 /* not drawn yet */
    lv_obj_set_size(o, (int32_t)(2 * b->r), (int32_t)(2 * b->r)); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    if (b->back) {                                          /* an outline ring and a left chevron in the screen's writing */
        lv_obj_set_style_border_width(o, 2, 0); lv_obj_set_style_border_color(o, hx(scr.ink), 0);
        lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    } else {                                                /* a soft sheen: a little lighter at the top */
        lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(o, lv_color_lighten(hx(b->c.bg), is_light(b->c.bg) ? 30 : 22), 0);
        lv_obj_set_style_bg_grad_color(o, lv_color_darken(hx(b->c.bg), 14), 0);
        lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, 0);
        lv_obj_set_style_bg_main_stop(o, 0, 0); lv_obj_set_style_bg_grad_stop(o, 255, 0);
    }
    lv_obj_t *l = b->l = lv_label_create(o);
    char up[64]; snprintf(up, sizeof up, "%s", b->back ? LV_SYMBOL_LEFT : label);
    if (set_caps && !b->back) for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
    lv_label_set_text(l, up);
    const lv_font_t *f = b->back ? &lv_font_montserrat_20 : font_for((int)b->r);
    static const lv_font_t *const smaller[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    for (int k = 0; k < 3 && !b->back; k++)                  /* a long word steps down a size instead of breaking */
        if (f == smaller[k] && longest_word(up, f) > 2 * b->r - 12) f = smaller[k + 1];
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
static void marbles(lv_obj_t *s, const node *nd, bool back, int title_h) {
    mm_stop(); mm_n = 0; mm_scr = s; n_used = 0; mm_brake = false;
    used[n_used++] = scr;                                   /* no marble in the screen's own colour */
    int n = nd->n + (nav_top > 0 ? 1 : 0); if (n > MM_MAX) n = MM_MAX;
    int nitems = nav_top > 0 ? n - 1 : n;
    float area = 0;
    for (int i = 0; i < nitems; i++) area += (float)size_of(nitems, i) * size_of(nitems, i);
    float grow = sqrtf(0.30f * CR * CR / fmaxf(area, 1)); if (grow < 1) grow = 1;
    int prev = 999;
    for (int i = 0; i < n; i++) {
        ball *b = &mm[i]; memset(b, 0, sizeof *b);
        b->back = i == nitems;
        if (b->back) { b->r = STY_BACK_R; b->x = CR; b->y = nd->row_y ? nd->row_y : 2 * CR - STY_BACK_R - STY_BACK_GAP; b->c = scr; ball_make(s, b, NULL); continue; }
        b->it = &nd->items[i];
        int r = (int)lrintf(size_of(nitems, i) * grow);
        if (r > STY_MARBLE_MAX_R) r = STY_MARBLE_MAX_R;
        if (r > prev) r = prev;
        prev = r;
        char up[64]; snprintf(up, sizeof up, "%s", b->it->label); if (set_caps) for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
        int need = (longest_word(up, &lv_font_montserrat_12) + 15) / 2; if (r < need) r = need;   /* its longest word always fits */
        b->r = (float)r;
        if (b->it->bg || b->it->ink) { b->c = (look){ b->it->bg, b->it->ink }; if (n_used <= MM_MAX) used[n_used++] = b->c; }
        else b->c = pick_look(i);
        b->x = CR + (float)((i * 53) % 120 - 60); b->y = CR + 20 + (float)((i * 37) % 60);
        if (nd->row) {                                      /* still, in a row along the bottom of the glass round Back */
            if (r > (nd->row_y ? 30 : 40)) r = nd->row_y ? 30 : 40;
            b->r = (float)r; b->pinned = true;
            float side = (i % 2 ? 1 : -1), step = (float)(i / 2 + 1);
            float d = CR - r - 6, a = side * step * (float)(STY_BACK_R + r + 8) / d;   /* the angle from straight down */
            b->x = CR + d * sinf(a); b->y = CR + d * cosf(a);
            if (nd->row_y) { b->x = CR + side * (float)(STY_BACK_R + r + 8); b->y = nd->row_y; }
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
    if (nd->row) {                                          /* they don't fall: they pop out where they are */
        for (int i = 0; i < n; i++) { ball *b = &mm[i]; mm_place(b); if (b->back) continue; pop_size(b->o, 0);
            lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b->o); lv_anim_set_exec_cb(&a, pop_size);
            lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_POP_MS); lv_anim_set_delay(&a, STY_POP_STAGGER * i);
            lv_anim_set_path_cb(&a, path_pop); lv_anim_start(&a); }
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
        float fast = 0; for (int i = 0; i < n; i++) fast = fmaxf(fast, fabsf(mm[i].vx) + fabsf(mm[i].vy));
        if (k > 30 && fast < 25) break;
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
static void zoom_place(float cx, float cy, float r) {
    lv_obj_set_size(zoom_o, (int32_t)lrintf(2 * r), (int32_t)lrintf(2 * r)); lv_obj_set_pos(zoom_o, (int32_t)lrintf(cx - r), (int32_t)lrintf(cy - r));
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
}
static void zoom_done(lv_anim_t *a) { if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; } }
static void mm_open(ball *b) {
    if (zoom_o) return;
    int k = (int)(b - mm);
    if (!b->it->go) { click_play(); if (b->it->act) b->it->act(b->it->arg); return; }   /* a marble that acts in place */
    click_play();
    if (b->it->act) b->it->act(b->it->arg);                 /* one that goes somewhere can get ready first */
    mm_remember(); nav[nav_top].pressed = k;
    zoom_o = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(zoom_o);
    lv_obj_set_style_radius(zoom_o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(zoom_o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(zoom_o, hx(b->c.bg), 0); lv_obj_remove_flag(zoom_o, LV_OBJ_FLAG_CLICKABLE);
    zx = b->x; zy = b->y; zr = b->r; zlook = b->c; z_next = b->it->go; z_built = false;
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
}
static void zoom_out_done(lv_anim_t *a) {
    if (zk >= 0 && zk < mm_n) lv_obj_remove_flag(mm[zk].o, LV_OBJ_FLAG_HIDDEN);
    zk = -1; if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; }
}
static void zoom_out_into(int k) {
    if (zoom_o) { lv_obj_delete(zoom_o); zoom_o = NULL; }
    ball *b = &mm[k];
    zoom_o = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(zoom_o);
    lv_obj_set_style_radius(zoom_o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(zoom_o, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(zoom_o, hx(b->c.bg), 0); lv_obj_remove_flag(zoom_o, LV_OBJ_FLAG_CLICKABLE);
    zk = k; zx = b->x; zy = b->y; zr = b->r;
    lv_obj_add_flag(b->o, LV_OBJ_FLAG_HIDDEN);
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, zoom_o); lv_anim_set_exec_cb(&a, zoom_out_step);
    lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_OPEN_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_set_completed_cb(&a, zoom_out_done); lv_anim_start(&a);
    zoom_out_step(zoom_o, 0);
}
static void back_go(void) {
    if (nav_top <= 0 || zoom_o) return;
    click_play(); mm_stop();
    nav_top--;
    show_node(true);
}

/* the version, alone at the bottom right of every screen, on a small label in the base pair: Base light blue with
   Base blue writing and a thin Base blue edge, so it shows on light screens too (Ofir: no white, ever) */
static void version_label(void) {
    lv_obj_t *v = lv_label_create(lv_layer_top()); lv_label_set_text(v, PUCK_VERSION);
    lv_obj_set_style_text_font(v, &lv_font_montserrat_12, 0); lv_obj_set_style_text_color(v, hx(BASE_DARK), 0);
    lv_obj_set_style_bg_color(v, hx(BASE_LIGHT), 0); lv_obj_set_style_bg_opa(v, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(v, 1, 0); lv_obj_set_style_border_color(v, hx(BASE_DARK), 0); lv_obj_set_style_border_opa(v, LV_OPA_50, 0);
    lv_obj_set_style_radius(v, STY_VERSION_RADIUS, 0); lv_obj_set_style_pad_hor(v, 6, 0); lv_obj_set_style_pad_ver(v, 2, 0);
    lv_obj_remove_flag(v, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_align(v, LV_ALIGN_CENTER, 62, 152);              /* just inside the glass, below and right of the bottom */
}

/* ---------------- screens that are not marbles ---------------- */
static lv_obj_t *title(lv_obj_t *s, const char *t) {
    char up[48]; snprintf(up, sizeof up, "%s", t); for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q);
    const lv_font_t *f = font_px(STY_TITLE_K * CR + 1);   /* styles.js title.px */
    lv_point_t sz; lv_text_get_size(&sz, up, f, 2, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    bool wide = sz.x > 210;                                 /* near the top the circle is narrow: a long title is smaller */
    lv_obj_t *l = text(s, up, wide ? &lv_font_montserrat_14 : f, 240, hx(scr.ink));
    lv_obj_set_style_text_letter_space(l, wide ? 1 : 2, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 30);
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
static void build_about(lv_obj_t *s, const node *self) {
    title(s, self->title);
    lv_obj_t *t = text(s, "Puck", &lv_font_montserrat_28, 240, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 74);
    lv_obj_t *v = text(s, "Version " PUCK_VERSION, &lv_font_montserrat_20, 260, hx(scr.ink)); lv_obj_align(v, LV_ALIGN_TOP_MID, 0, 116);
    lv_obj_t *d = text(s, "Open source. The same words make the same wallet in the app and on the puck.", &lv_font_montserrat_14, 240, QUIET(170));
    lv_obj_align(d, LV_ALIGN_TOP_MID, 0, 156);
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
static void poem_fill(bool tappable) {                      /* the poem, a word at a time, each line on its own */
    lv_obj_clean(poem_box);
    bool start = true;
    for (int i = 0; i < pw_n; i++) {
        char w[30]; snprintf(w, sizeof w, "%s", pw[i]);
        if (start && w[0] >= 'a' && w[0] <= 'z') w[0] = (char)(w[0] - 32);
        lv_obj_t *l = lv_label_create(poem_box); lv_label_set_text(l, w);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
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
static void another_words(int a) { new_words(0); if (nw_screen) { show_node(true); } }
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
static void sp_paint(void) {
    for (int i = 0; i < SPIN_N; i++) {
        float a = sp_ang + i * 6.2832f / SPIN_N, d = 104;
        lv_obj_align(sp_num[i], LV_ALIGN_TOP_LEFT, (int32_t)lrintf(CR + d * sinf(a) - 14), (int32_t)lrintf(CR - 34 - d * cosf(a) - 10));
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
    lv_label_set_text_fmt(sp_note, "Spin %d of %d:%s", sp_done + 1, sp_need, sp_trail);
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
    lv_obj_set_size(w, 2 * CR, 268); lv_obj_set_pos(w, 0, 0);
    lv_obj_add_flag(w, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(w, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(w, sp_touch, LV_EVENT_RELEASED, NULL); lv_obj_add_event_cb(w, sp_touch, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_add_event_cb(w, sp_gone, LV_EVENT_DELETE, NULL);
    for (int i = 0; i < SPIN_N; i++) {
        lv_obj_t *l = sp_num[i] = lv_label_create(w); char t[4]; snprintf(t, sizeof t, "%d", i); lv_label_set_text(l, t);
        lv_obj_set_width(l, 28); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, hx(scr.ink), 0);
    }
    lv_obj_t *mk = lv_label_create(w); lv_label_set_text(mk, LV_SYMBOL_DOWN); lv_obj_set_style_text_color(mk, hx(scr.ink), 0);
    lv_obj_align(mk, LV_ALIGN_TOP_MID, 0, 26);
    lv_obj_t *t = text(w, "Swipe to spin", &lv_font_montserrat_20, 180, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 104);
    sp_note = text(w, "", &lv_font_montserrat_14, 180, QUIET(180)); lv_obj_align(sp_note, LV_ALIGN_TOP_MID, 0, 134);
    lv_label_set_text_fmt(sp_note, "Spin %d of %d:%s", sp_done + 1, sp_need, sp_trail);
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
static lv_obj_t *qr_show(lv_obj_t *s, const char *text, int box, int y) {
    static uint8_t tmp[qrcodegen_BUFFER_LEN_MAX], mod[qrcodegen_BUFFER_LEN_MAX];
    if (!qrcodegen_encodeText(text, tmp, mod, qrcodegen_Ecc_LOW, 1, 40, qrcodegen_Mask_AUTO, true)) return NULL;
    int n = qrcodegen_getSize(mod), q = STY_QR_QUIET, cell = box / (n + 2 * q); if (cell < 1) cell = 1;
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
    lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, y + (box - px) / 2);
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
    qr_show(s, a, 176, 52);
    lv_obj_t *t = text(s, a, &lv_font_montserrat_12, 230, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 232);
    char path[48]; app_path_text(cur_coin, cur_index, path, sizeof path);
    lv_obj_t *pl = text(s, path, &lv_font_montserrat_12, 200, QUIET(160)); lv_obj_align(pl, LV_ALIGN_TOP_MID, 0, 32 + 14);
    lv_obj_add_flag(pl, LV_OBJ_FLAG_HIDDEN);              /* the path is for Learn; the screen stays clear */
    marbles(s, self, node_back, 0);
}
static void next_address(int a) { cur_index++; show_node(true); }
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
    title(s, self->title);
    static char t[1400]; t[0] = 0;
    if (w_keys) view_key(&w_master, t, sizeof t);
    if (!t[0] || !qr_show(s, t, 220, 50)) { lv_obj_t *l = text(s, "No watch key", &lv_font_montserrat_16, 220, hx(scr.ink)); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 120); }
    lv_obj_t *h = text(s, "In the app: Scan watch key", &lv_font_montserrat_12, 200, QUIET(170)); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 268);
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

/* Display */
static bool b_caps;
static void set_inertia_v(int v) { set_inertia = v; setting_save_int("inertia", v); }
static void set_attract_v(int v) { set_attract = v; setting_save_int("attract", v); }
static int get_bright(void) { return setting_brightness(); }
static void set_bright(int v) { setting_save_brightness(v); display_backlight(v); }
static void set_rot(int v) { setting_save_int("rot", v); display_set_angle((v + 90) % 360); }   /* 0 is the panel turned 90 */
static void caps_tap(lv_event_t *e) { set_caps = b_caps; }
static const int V15[] = { 1, 2, 3, 4, 5 }, VBR[] = { 10, 25, 50, 75, 100 }, VROT[] = { 0, 90, 180, 270 };
static const pick_def pk_inertia = { "Inertia", NULL, 0, V15, NULL, 5, true, NULL, set_inertia_v };
static const pick_def pk_attract = { "Attraction", NULL, 0, V15, NULL, 5, true, NULL, set_attract_v };
static const pick_def pk_bright = { "Brightness", NULL, 0, VBR, NULL, 5, false, get_bright, set_bright };
static const pick_def pk_rot = { "Rotation", "rot", 0, VROT, NULL, 4, false, NULL, set_rot };
static int get_inertia(void) { return set_inertia; } static int get_attract(void) { return set_attract; }
static void build_display(lv_obj_t *s, const struct node *self) {
    page_start(s, self); lv_obj_t *col = page_column(s);
    b_caps = set_caps; static const check_def cd = { "Capital letters", &b_caps, "caps" };
    check_row(col, 0, &cd, 0); lv_obj_add_event_cb(lv_obj_get_child(col, 0), caps_tap, LV_EVENT_CLICKED, NULL);
    static pick_def a, b; a = pk_inertia; a.get = get_inertia; b = pk_attract; b.get = get_attract;
    pick_row(col, &a); pick_row(col, &b); pick_row(col, &pk_bright); pick_row(col, &pk_rot);
    back_only(s);
}

/* Screensaver: Fall asleep (the eyes close), then Dim, then Go dark; longer on a QR code; sleep sounds */
static bool b_dim_on, b_off_on, b_qr_wait;
static const int VSLEEP[] = { 10, 30, 60, 120 }, VOFF[] = { 30, 60, 120, 300 }, VSOUND[] = { 0, 1, 2, 3, 4, 5 };
static const char *const NSOUND[] = { "Off", "1", "2", "3", "4", "5" };
static int get_sound(void) { return setting_int("sleep_sounds", SET_DEF_SLEEP_SOUNDS) ? setting_int("sleep_kind", SET_DEF_SLEEP_KIND) + 1 : 0; }
static void set_sound(int v) {
    setting_save_int("sleep_sounds", v > 0); if (v > 0) { setting_save_int("sleep_kind", v - 1); sleep_sound_kind(v - 1); sleep_sound_preview(v - 1); }
}
static const pick_def pk_sleep = { "After, in seconds", "sleep_s", SET_DEF_SLEEP_S, VSLEEP, NULL, 4, false };
static const pick_def pk_dim = { "Then dim after", "dim_s", SET_DEF_DIM_S, VSLEEP, NULL, 4, false };
static const pick_def pk_off = { "Then go dark after", "off_s", SET_DEF_OFF_S, VOFF, NULL, 4, false };
static const pick_def pk_sound = { "Sleep sounds", NULL, 0, VSOUND, NSOUND, 6, false, get_sound, set_sound };
static void build_saver(lv_obj_t *s, const struct node *self) {
    page_start(s, self); lv_obj_t *col = page_column(s);
    b_dim_on = setting_int("dim_on", SET_DEF_DIM_ON); b_off_on = setting_int("off_on", SET_DEF_OFF_ON); b_qr_wait = setting_int("qr_wait", 1);
    static const check_def c1 = { "Fall asleep", &b_dim_on, "dim_on" }, c2 = { "Go dark", &b_off_on, "off_on" }, c3 = { "Wait longer on a code", &b_qr_wait, "qr_wait" };
    check_row(col, 0, &c1, 0); pick_row(col, &pk_sleep); pick_row(col, &pk_dim);
    check_row(col, 1, &c2, 0); pick_row(col, &pk_off); check_row(col, 2, &c3, 0); pick_row(col, &pk_sound);
    back_only(s);
}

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
static void pal_pick(int i) { palette_use(PALETTES[i].pairs, PALETTES[i].n); nav[nav_top].l = (look){ BASE_DARK, BASE_LIGHT }; show_node(true); }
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
static void make_again(int a) { make_hue = (make_hue + 41) % 360; make_fill(); show_node(true); }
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
    p[i][0] = hsv_hex(h, .18f, .92f); p[i][1] = hsv_hex(h, .5f, .24f); palette_use((const uint32_t (*)[2])p, pal_n); show_node(true);
}
static void build_my(lv_obj_t *s, const struct node *self) {
    for (int i = 0; i < pal_n; i++) my_items[i] = (item){ i ? "Turn" : "Base", NULL, my_turn, i, pal[i][0], pal[i][1] };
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
    seal_key_text(t, sizeof t); qr_show(s, t, 140, 58); memzero(t, sizeof t);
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
static void tx_next(int a) { tx_at = (tx_at + 1) % tx_n; show_node(true); }
static const item tx_items[] = { { "Next code", NULL, tx_next } };
static void build_signed(lv_obj_t *s, const struct node *self) {
    tx_n = tx_split(tx_text);
    char tl[40]; snprintf(tl, sizeof tl, tx_n > 1 ? "Signed, %d of %d" : "Signed", tx_at % (tx_n ? tx_n : 1) + 1, tx_n); title(s, tl);
    if (!tx_n) { lv_obj_t *t = text(s, "Too long for two codes", &lv_font_montserrat_16, 220, hx(scr.ink)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 110); back_only(s); return; }
    qr_show(s, tx_big[tx_at % tx_n], 206, 46);
    if (tx_n > 1) { marbles(s, self, node_back, 0); return; }      /* the next code is the hint */
    lv_obj_t *t = text(s, "In the app, scan it to send", &lv_font_montserrat_14, 220, QUIET(190)); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 258);
    back_only(s);
}
static const struct node n_signed = { "Signed", NULL, tx_items, 1, build_signed, true, .qr = true };

/* ---------------- Sound ---------------- */
static const int VMIC[] = { 1, 2 }; static const char *const NMIC[] = { "I2S", "PDM" };
static int get_mic(void) { return setting_mic(); } static void set_mic(int v) { setting_save_mic(v); }
static const pick_def pk_mic = { "Used from the next start", NULL, 0, VMIC, NMIC, 2, false, get_mic, set_mic };
static void build_mic(lv_obj_t *s, const struct node *self) { page_start(s, self); lv_obj_t *col = page_column(s); pick_row(col, &pk_mic); back_only(s); }
static const struct node n_mic = { "Microphone", NULL, NULL, 0, build_mic };
static void setup_again(int a) { setting_save_screen(0); setting_save_mic(0); esp_restart(); }
static const item setup_again_items[] = { { "Set up again", NULL, setup_again } };
static const struct node n_setup_again = { "Set up again", "The puck starts again and asks which screen and microphone look and sound right", setup_again_items, 1, NULL };
static const item sound_items[] = { { "Sound test", &n_sound_test }, { "Microphone", &n_mic }, { "Set up again", &n_setup_again } };

/* ---------------- Security ---------------- */
static bool b_keep, b_forget;
static void keep_tap(lv_event_t *e) {                       /* the check mark keeps the wallet inside the puck, or takes it out */
    if (b_keep && have_wallet) { if (!puck_seed_save(w_words, w_pass)) b_keep = false; }
    else if (!b_keep && puck_seed_exists()) puck_seed_wipe();
    setting_save_int("forget", !b_keep); check_paint(0);
}
static void build_keep(lv_obj_t *s, const struct node *self) {
    page_start(s, self);
    b_keep = puck_seed_exists(); static const check_def c = { "Keep it on the puck", &b_keep, "keep_seed" };
    check_row(s, 0, &c, 80); lv_obj_add_event_cb(lv_obj_get_child(s, lv_obj_get_child_count(s) - 1), keep_tap, LV_EVENT_CLICKED, NULL);
    lv_obj_t *h = text(s, have_wallet ? "Off: it stays only until the puck is turned off. Your paper is the way back to it either way"
                                      : "Open a wallet first", &lv_font_montserrat_14, 230, QUIET(170));
    lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 148);
    back_only(s);
}
static const struct node n_keep = { "Kept on the puck", NULL, NULL, 0, build_keep };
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
static const item security_items[] = { { "Kept on the puck", &n_keep }, { "Export to SD", &n_export }, { "Delete the seed", &n_delete },
    { "Erase SD", &n_erase }, { "Factory reset", &n_factory } };

/* ---------------- Learn ---------------- */
static const char *learn_t;
static void learn_pick(int i);
static void build_learn_page(lv_obj_t *s, const struct node *self) {
    title(s, self->title); lv_obj_t *col = page_column(s); lv_obj_set_height(col, 210);
    line(col, learn_t, &lv_font_montserrat_16, hx(scr.ink)); back_only(s);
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
static int sleep_stage;                                      /* 0 awake, 1 eyes asleep, 2 dimmed, 3 dark */
static void sleep_check(void) {
    if (sleep_stage >= 2 && !display_sleeping()) { sleep_stage = 0; lv_display_trigger_activity(NULL); }   /* a touch woke it */
    uint32_t idle = lv_display_get_inactive_time(NULL) / 1000;
    int k = qr_on_screen && setting_int("qr_wait", 1) ? 2 : 1;   /* a code waits twice as long */
    int t1 = setting_int("sleep_s", SET_DEF_SLEEP_S) * k, t2 = t1 + setting_int("dim_s", SET_DEF_DIM_S) * k, t3 = t2 + setting_int("off_s", SET_DEF_OFF_S) * k;
    bool on1 = setting_int("dim_on", SET_DEF_DIM_ON), on3 = setting_int("off_on", SET_DEF_OFF_ON);
    int want = !on1 ? 0 : idle >= (uint32_t)t3 && on3 ? 3 : idle >= (uint32_t)t2 ? 2 : idle >= (uint32_t)t1 ? 1 : 0;
    if (listen_mode) want = 0;                               /* never while listening */
    if (want == sleep_stage) return;
    eyes_asleep = want >= 1;
    bool snd = want >= 1 && setting_int("sleep_sounds", SET_DEF_SLEEP_SOUNDS);
    if (snd) sleep_sound_kind(setting_int("sleep_kind", SET_DEF_SLEEP_KIND));
    sleep_sound(snd);
    display_sleep(want >= 3 ? 2 : want == 2 ? 1 : 0);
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
static const node n_colours = { "Colors", NULL, colour_items, N(colour_items), NULL };
static const node n_display = { "Display", NULL, NULL, 0, build_display };
static const node n_saver = { "Screensaver", NULL, NULL, 0, build_saver };
static const node n_sound = { "Sound", NULL, sound_items, N(sound_items), NULL };
static const node n_security = { "Security", NULL, security_items, N(security_items), NULL };
static const node n_learn = { "Learn", NULL, learn_items, N(learn_items), NULL };
LEAF(n_extras, "Extras", "Word practice, Game, Sing, iPod");
static const node n_reset = { "Reset settings", "Every setting goes back to its default. Your wallet stays", reset_items, 1, NULL };
static const node n_about = { "About", NULL, NULL, 0, build_about };
static const item settings_items[] = { { "Display", &n_display }, { "Colors", &n_colours }, { "Phrase", &n_phrase }, { "Screensaver", &n_saver },
    { "Sound", &n_sound }, { "Security", &n_security }, { "Learn", &n_learn }, { "Extras", &n_extras }, { "Reset settings", &n_reset }, { "About", &n_about } };
static const node n_settings = { "Settings", NULL, settings_items, N(settings_items), NULL };
static const item home_new[] = { { "Create a wallet", &n_create }, { "I have a wallet", &n_have }, { "Settings", &n_settings } };
static const item home_open[] = { { "Your wallet", &n_wallet }, { "Sign a payment", &n_sign }, { "Settings", &n_settings } };
static node n_home = { NULL, NULL, home_new, N(home_new), NULL };

static void show_node(bool back) {
    nav_entry *ne = &nav[nav_top];
    const node *nd = ne->n;
    node_back = back; qr_on_screen = false;
    if (nd->qr) ne->l = qr_look(ne->l);
    lv_obj_t *s = page_new(ne->l);
    if (nd->build) nd->build(s, nd);
    else {
        if (nd->title) title(s, nd->title);
        if (nd->foot) { lv_obj_t *f = text(s, nd->foot, &lv_font_montserrat_14, 230, QUIET(170)); lv_obj_align(f, LV_ALIGN_TOP_MID, 0, 58); }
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

/* ---------------- first start: which screen settings look right ---------------- */
static int try_screen = 1;
static void setup_yes(int a) { setting_save_screen(try_screen); if (!setting_mic()) setting_save_mic(1); ui_start(); }
static void setup_other(int a) { try_screen = try_screen == 1 ? 2 : 1; display_panel_init(try_screen); }
static const item setup_items[] = { { "Yes, it's clear", NULL, setup_yes }, { "Try the other", NULL, setup_other } };
static const node n_setup = { "Is this clear?", "If the picture looks wrong, try the other screen settings", setup_items, N(setup_items), NULL };
void ui_setup(void) {
    settings_read(); version_label();
    try_screen = setting_screen() ? setting_screen() : 1;
    nav_top = 0; memset(&nav[0], 0, sizeof nav[0]); nav[0].n = &n_setup; nav[0].l = (look){ BASE_DARK, BASE_LIGHT }; nav[0].pressed = -1;
    show_node(false);
}

void ui_start(void) {
    static bool started;
    settings_read();
    if (!started) { click_start(); version_label(); started = true; }
    have_wallet = false;
    if (puck_seed_exists()) {                               /* a wallet kept on the puck (Security > Kept on the puck) */
        char p[200] = ""; if (puck_seed_read(w_words, sizeof w_words, p, sizeof p) && mnemonic_check(w_words)) {
            snprintf(w_pass, sizeof w_pass, "%s", p); have_wallet = true; wallet_keys(); }
        memzero(p, sizeof p);
    }
    go_home();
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
