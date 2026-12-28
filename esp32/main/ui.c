/*
 * ui.c - the round screens of the puck.
 *
 *   Home        a click wheel: slide round the edge through Sign a payment, Watch key (or New seed,
 *               Seed by sound) and Click wheel; tap the middle to open
 *   Sound test  hear what the phone plays and show the text, its size, parts and time
 *   Update software  development build only: new versions over the puck's own Wi-Fi
 *   Click wheel an experiment after the iPod's menus, clicking in headphones
 *   Listening   a lock (a new key, as a QR code) for the phone to scan; a ring fills as the parts arrive
 *   Check       what the payment does, worked out on the puck: who gets what, the fee, the change
 *   QR          the signed payment (or the watch key) as one QR code; two or more in turn only when one
 *               would be too dense to scan
 *   New seed    words made on the puck, shown four at a time to write on paper, then saved to the SD card
 *
 * Colors are the app's base colors: navy #1C2840 and light blue #C8D3EA, each card one solid color.
 */
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#ifdef ESP_PLATFORM
#include "freertos/task.h"
#endif
#include "esp_random.h"
#include "bootloader_random.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "esp_attr.h"
/* EXT_RAM_BSS_ATTR: what is only read now and then lies in the outside memory. The inside one has to keep some 80 KB free for Wi-Fi: with less it did not start */
#include "crash.h"
#include "esp_timer.h"
#include "lvgl.h"
#include "src/core/lv_obj_event_private.h"      /* lv_hit_test_info_t, for the screen light arc */
#include "src/display/lv_display_private.h"      /* layer_head, for a picture of a screen (shot_rows) */
#include "src/core/lv_refr_private.h"
#include "src/misc/lv_area_private.h"            /* lv_area_intersect */
#include "libs/qrcode/qrcodegen.h"
#include "bip39.h"
#include "sha2.h"
#include "memzero.h"
#include "puck_wallet.h"
#include "coins.h"
#include "nvs_flash.h"
#include "seedstore.h"
#include "touch.h"
#include "poem.h"
#include "audio_rx.h"
#include "sdcard.h"
#include "ui.h"
#include "version.h"
#include "wheel.h"
#include "swap.h"
#include "line.h"
#include "line_data.h"
#include "carousel.h"
#include "reading_data.h"                           /* the pages to read, made from the app's shared/reading.js by tools/reading_data.mjs */
#include "circles.h"
#include "rows.h"
#include "roll.h"
#include "clock.h"
#include "recorder.h"
#include "address.h"
#include "film.h"
#include "js/jspage.h"
#include "him.h"
#include "show.h"
#include "ask.h"
#include "boardver.h"
#include "display.h"
#include "dome.h"
#include "globe.h"
#include "click.h"
#include "styles_defaults.h"     /* the looks shared with the app (shared/styles.js, tools/styles_data.mjs) */
#include "settings_defaults.h"   /* the defaults shared with the app (shared/settings.js, tools/settings_data.mjs) */
#include "sdkconfig.h"
#ifndef UPDATER
#define UPDATER 0                                   /* 1: this is the small Jonemo's updater (newer.h) */
#endif
#define UPDATES (CONFIG_PUCK_DEV_UPDATE || CONFIG_PUCK_AWAY)   /* new versions over Wi-Fi: by itself, or by the updater beside it (newer.h) */
#if CONFIG_PUCK_DEV_UPDATE
#include "update.h"
#endif
#if UPDATES
#include "net.h"
#include "newer.h"
#include "release.h"
#endif
#include "esp_system.h"
#include <math.h>

/* The palette: pairs of a light colour and its dark ink, the first pair the base (navy screens, light buttons).
   The default is the app's seven colours (PASTELS in index.html), Deep Blue first. Settings > Colours changes it. */
#define PAL_MAX 10
#include "slider.h"
#include "signs.h"
#include "quick.h"
#include "guide.h"
#include "guide_data.h"
#include "guide_lv.h"
#include "menu_defaults.h"                              /* made from the app's shared/menu.js by tools/menu_data.mjs */
static uint32_t pal_c[PAL_MAX][2] = MENU_PAL_INIT;          /* the app's palette from shared/menu.js, the base pair first */
static int pal_n = MENU_PAL_N;
static const uint32_t pal_def[MENU_PAL_N][2] = MENU_PAL_INIT;   /* the default palette, for when one runs out */
static bool pal_is_default(void) { return pal_n == MENU_PAL_N && !memcmp(pal_c, pal_def, sizeof pal_def); }
typedef struct { const char *name, *coin; uint32_t was[2], were[2]; int n; uint32_t c[PAL_MAX][2]; } palette_t;
static const palette_t PRESETS[] = MENU_PALETTE_SETS;       /* named after coins, their colours from published schemes: shared/menu.js palette.sets */
#define N_PRESETS ((int)(sizeof PRESETS / sizeof *PRESETS))
static void pal_coin(void) { for (int i = 0; i < N_PRESETS; i++) { const uint32_t *o = pal_n == MENU_PAL_N ? PRESETS[i].was : PRESETS[i].were; if (PRESETS[i].coin && (o[0] || o[1]) && pal_c[0][0] == o[0] && pal_c[0][1] == o[1]) { pal_n = PRESETS[i].n; memcpy(pal_c, PRESETS[i].c, sizeof pal_c); return; } } }   /* a coin's palette of before is that coin's new one */
/* How alike two colours look (app v1.1.376): the redmean distance, a cheap fit to the eye. Closer than
   STY_COLOUR_SAME and they count as the same colour. */
static float colour_dist(uint32_t a, uint32_t b) {
    float r1 = (a >> 16) & 255, g1 = (a >> 8) & 255, b1 = a & 255, r2 = (b >> 16) & 255, g2 = (b >> 8) & 255, b2 = b & 255;
    float rm = (r1 + r2) / 2, dr = r1 - r2, dg = g1 - g2, db = b1 - b2;
    return sqrtf((2 + rm / 256) * dr * dr + 4 * dg * dg + (2 + (255 - rm) / 256) * db * db);
}
/* Settings > Light. Light: the two colours of every circle, and so of the
   screen it opens into, change places. PAL is the one place where a pair is looked up, and pal_c stays as it was picked: which colour a circle gets is worked out as in
   the dark and only then turned round, so that light is the exact inverse. Coins keep their own colours, and a page with a full-size code is always CODE_DARK on CODE_LIGHT. */
static int set_light = SET_DEF_LIGHT;
#define PAL(i, v) pal_c[i][(v) ^ set_light]                     /* v 0: what the light colour of a pair is in the dark, 1: its dark one */
#define BASE_BG    lv_color_hex(PAL(0, 1))                  /* the palette's base pair: the home screen */
#define BASE_INK   lv_color_hex(PAL(0, 0))
#define CODE_DARK  lv_color_hex(pal_c[0][1])                /* QR codes */
#define CODE_LIGHT lv_color_hex(pal_c[0][0])
/* The screen's own pair (app v1.1.374): a screen opens in the colours of the marble tapped to reach it, so NAVY is
   the screen's colour and LIGHT its writing. 0: the base pair, dark screen and light writing, as on the home screen. */
static uint32_t scr_bg, scr_ink;
#define NAVY  lv_color_hex(scr_bg ? scr_bg : PAL(0, 1))
#define LIGHT lv_color_hex(scr_bg ? scr_ink : PAL(0, 0))
static const uint32_t COIN_INVERSE[][2] = STY_COIN_INVERSE, COIN_ADDRESS[][2] = STY_COIN_ADDRESS;   /* as a tap turns it; its address screen */
static bool pal_has(uint32_t bg, uint32_t ink) { for (int i = 0; i < pal_n; i++) if ((pal_c[i][0] == bg && pal_c[i][1] == ink) || (pal_c[i][1] == bg && pal_c[i][0] == ink)) return true; return false; }
static bool coin_pair(uint32_t bg, uint32_t ink) { for (size_t i = 0; i < sizeof COIN_ADDRESS / sizeof *COIN_ADDRESS; i++) if (COIN_ADDRESS[i][0] == bg && COIN_ADDRESS[i][1] == ink) return !pal_has(bg, ink); return false; }   /* an address screen: a coin's own colours, light or dark, unless the palette is that coin's */
static bool coin_colour(uint32_t c) {                       /* a coin's circle, whichever way it is turned */
    static const uint32_t own[] = STY_COIN_FILLS; for (size_t i = 0; i < sizeof own / sizeof *own; i++) if (own[i] == c) return true;
    for (size_t i = 0; i < sizeof COIN_INVERSE / sizeof *COIN_INVERSE; i++) if (COIN_INVERSE[i][0] == c) return true;
    for (size_t i = 0; i < sizeof COIN_ADDRESS / sizeof *COIN_ADDRESS; i++) if (COIN_ADDRESS[i][0] == c) return true; return false;
}
/* Writing a little quieter than LIGHT: the screen's writing mixed into its colour, so it reads on every screen.
   On the base pair these are the navy greys the screens always had. */
#define MUTED  fine_ink(LIGHT, NAVY, 168)                /* was 0x8D9AB8 */
#define SOFT   fine_ink(LIGHT, NAVY, 200)                /* was 0xA3B0CC */
#define SOFTER fine_ink(LIGHT, NAVY, 210)                /* was 0xA9B6D3 */
#define TITLE  lv_color_mix(LIGHT, NAVY, 232)                /* was 0xC0CBE2 */
/* The page's sheen deepens towards the bottom: a lot on a dark screen, a little on a light one, which would
   otherwise turn muddy */
/* Settings > Colors > Shading: how strong the light side of every circle, its dark
   side and a page's own fade are, in per cent of what they were */
static int set_shade[3] = { SET_DEF_SHADE_LIGHT, SET_DEF_SHADE_DARK, SET_DEF_SHADE_FADE };
static uint8_t faded(int v) { return (uint8_t)LV_MIN(255, (v * set_shade[2] + 50) / 100); }
#define SHEEN_TOP lv_color_lighten(NAVY, faded(18))
#define SHEEN_LOW lv_color_darken(NAVY, faded(lv_color_luminance(NAVY) > 128 ? 26 : 70))
#if CONFIG_PUCK_DEV_UPDATE
#define PUCK_BUILD " dev " LV_SYMBOL_WIFI          /* never mistaken for the offline build */
#else
#define PUCK_BUILD ""
#endif
#define LCD_R 180                                  /* the screen is a circle of this radius */

static QueueHandle_t sound_q;
static hd_node master;
static ed_node edm;                              /* the SLIP-10 ed25519 master, for Solana, Stellar, NEAR and Algorand */
LV_FONT_DECLARE(mono_16);
LV_FONT_DECLARE(percent_48);
LV_FONT_DECLARE(mono_14);
extern const lv_image_dsc_t *const COIN_LOGO[AC_COUNT];
static bool have_seed;
static char seed_words[300], seed_pass[260];      /* kept in memory while the seed is loaded, for Export to the SD card */
static bool seed_once;                           /* Use once: the seed is only in memory, never saved, and wiped at the end */
static uint32_t fingerprint;
static enum { LISTEN_PAYMENT, LISTEN_SEED, LISTEN_TEST } listen_mode;
static int64_t test_t0, test_t1;                 /* sound test: time of the first and the last part heard */
static int test_bad, test_parts;
static lv_obj_t *test_text, *key_qr, *key_hint, *ring, *listen_status;
/* Sound test keeps listening: each message's text is added to what is shown, until Done.
   The phone plays a message over and over with the same id, so a repeat is not added twice. */
static EXT_RAM_BSS_ATTR char test_acc[2048];                       /* all the text heard so far on this screen, UTF-8 */
static size_t test_acc_n;
static char *test_last;                           /* the last message added, and its id */
static int test_last_id = -1, test_cur_id = -1, test_heard, test_locked, test_open;
static void test_clear(void) {
    test_acc_n = 0; test_acc[0] = 0; free(test_last); test_last = NULL;
    test_last_id = test_cur_id = -1; test_heard = test_locked = test_open = 0;
}
static void test_show(const char *extra) {       /* what has been added, then the message coming in now; the newest end */
    static EXT_RAM_BSS_ATTR char b[sizeof test_acc + 520];
    size_t n = test_acc_n, x = extra ? strlen(extra) : 0;
    if (x > 512) x = 512;
    memcpy(b, test_acc, n); memcpy(b + n, extra ? extra : "", x); b[n + x] = 0;
    const char *from = b;
    if (n + x > 400) { from = b + n + x - 400; while ((*from & 0xC0) == 0x80) from++; }
    if (!test_text) return;
    lv_label_set_text(test_text, from);
    lv_obj_remove_flag(lv_obj_get_parent(test_text), LV_OBJ_FLAG_HIDDEN);
    if (key_qr) { lv_obj_add_flag(key_qr, LV_OBJ_FLAG_HIDDEN); if (listen_status) lv_obj_set_style_text_color(listen_status, LIGHT, 0); }
    if (key_hint) lv_obj_add_flag(key_hint, LV_OBJ_FLAG_HIDDEN);
}
static lv_obj_t *test_text;                     /* sound test: the text as it arrives */
static lv_font_t heb_font;                      /* DejaVu Sans 16 with Hebrew, Montserrat for symbols */
static char *pending_text;                 /* the payment being checked, or a seed heard by sound */
static lv_timer_t *qr_timer;


/* ---------------- building blocks ---------------- */

static lv_timer_t *hold_timer, *upd_timer;
static lv_timer_t *key_timer;
static lv_timer_t *wipe_timer;
static void stop_timers(void) { if (wipe_timer) { lv_timer_delete(wipe_timer); wipe_timer = NULL; } if (key_timer) { lv_timer_delete(key_timer); key_timer = NULL; } if (qr_timer) { lv_timer_delete(qr_timer); qr_timer = NULL; } if (hold_timer) { lv_timer_delete(hold_timer); hold_timer = NULL; } if (upd_timer) { lv_timer_delete(upd_timer); upd_timer = NULL; } }
void ui_start(void);

static bool keep_awake;                          /* screens with a QR code or listening stay lit */
static void glass_shade(lv_event_t *e) {                    /* the dome on a screen's ground, before anything stands on it */
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    dome_lay((uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * (l->draw_buf->header.stride / 2) + (c->x1 - b->x1), l->draw_buf->header.stride / 2, c->x1, c->y1, c->x2, c->y2);
}
static void pad_none(void);
static lv_obj_t *new_screen(void) {
    stop_timers(); pad_none();
    keep_awake = false;
    lv_obj_t *s = lv_obj_create(NULL);
    lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);           /* the dome reaches past the screen's edge */
    lv_obj_set_style_bg_color(s, SHEEN_TOP, 0);    /* a soft sheen, like the app: lighter at the top, */
    lv_obj_set_style_bg_grad_color(s, SHEEN_LOW, 0);   /* the navy deepening towards the bottom */
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_text_color(s, LIGHT, 0);
    lv_obj_set_scrollbar_mode(s, LV_SCROLLBAR_MODE_OFF); lv_obj_add_event_cb(s, glass_shade, LV_EVENT_DRAW_MAIN, NULL);
    return s;
}
#define LCD_F ((float)LCD_R)
typedef struct { float at, lo, hi, each, page; } turns_t;    /* in parts of the glass's radius; each: how far apart things stand that it stops on, or 0; page: how far a tap on an arrow goes then */
typedef struct { lv_obj_t *o; void (*read)(lv_obj_t *o, turns_t *q); void (*turn)(lv_obj_t *o, float at, bool done); roll_t r; } pad_way;   /* one way of the pad: what it moves there */
#define PAD_LIFTS 5
static float mixf(float a, float b, float t) { return a + (b - a) * t; }
/* The pad in the bottom arc, on every screen that has something to move: [0] sideways, [1] up and down. want: what the screen being made has; ax: what the one up now has;
   dim: how much of each arrow shows, less where it is at its end; big: how much taller the arc is under a finger, and lift: what makes room for it then, and by how much */
static struct { pad_way want[2], ax[2]; lv_obj_t *scr; roll_finger g; bool held; float opa, big, dim[4]; uint32_t last; lv_timer_t *t; struct { lv_obj_t *o; int by; } lift[PAD_LIFTS], lift_want[PAD_LIFTS]; int lifts, lifts_want; } aw;
static int dome_top = STY_DOME_TOP;                          /* where the arc's top is on the screen being made, in pixels: low where it is only tapped, higher with a pad */
static float arc_top = STY_ARC_TOP;                          /* where the top of arc.o is now, in radii under the middle */
#define ARC_HIDDEN (1.04f - arc_top) * LCD_R             /* how far out it waits before it pushes in */
static void pad_none(void) { memset(aw.want, 0, sizeof aw.want); aw.lifts_want = 0; dome_top = STY_DOME_TOP; }
static void pad_room(void) { if (STY_PAD_ON > 0) dome_top = STY_PAD_TOP_PX; }   /* this screen has a pad: said before anything takes its place over the arc */
static void pad_lift(lv_obj_t *o, int by) { if (aw.lifts_want < PAD_LIFTS) { aw.lift_want[aw.lifts_want].o = o; aw.lift_want[aw.lifts_want++].by = by; } }
#define PAD_LIFT ((int)((STY_PAD_TOP - STY_PAD_HELD_TOP) * LCD_R))   /* as far as the arc comes up */
#define DOME_R STY_DOME_R                                    /* the arc's circle, and its top edge where it is at the bottom: the app's shared/styles.js bottom_arc */
#define DOME_TOP dome_top
#define WAITS LV_OBJ_FLAG_LAYOUT_2                           /* it comes once he, the guide, has spoken */
#define FADES LV_OBJ_FLAG_USER_3                            /* on a screen of circles: it fades in once the screen is there, as it has no place in the way there */
/* ---------------- from circle to circle ----------------
   Every screen is a circle, and a tapped one slides in and grows until it covers the whole glass; Back is where the
   circle you came from really is; the arcs come only once the new screen is all the way in. The numbers are
   shared/styles.js map and arc; circles.c works out where the circles stand, film.c draws the way. */
static int edge_size = SET_DEF_EDGE_SIZE, edge_gap = SET_DEF_EDGE_GAP, set_hand = SET_DEF_HAND;   /* Settings > Edge circles: 0 to 100, how big the circles are that peek in from the edge, and how far apart; Display > Held in: 1 in the left hand */
static float ease_soft(float t) { t = LV_CLAMP(0.0f, t, 1.0f); return t * t * (3 - 2 * t); }

/* The words of a circle or a screen: their breaks, letters and place, as big and as near the middle as the room allows. */
typedef struct { char text[100]; const lv_font_t *font; float x, y, w, h; } words_t;   /* x, y: their middle on the glass */
static void words_size(words_t *q) { lv_point_t z; lv_text_get_size(&z, q->text, q->font, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); q->w = z.x; q->h = z.y; }
static int words_breaks(const char *name, char out[][64], int max) {   /* every way to set a name in one, two or three lines, the fewest lines first */
    int sp[8], ns = 0, n = 0; const int len = LV_MIN((int)strlen(name), 63); for (int i = 0; i < len && ns < 8; i++) if (name[i] == ' ') sp[ns++] = i;
    #define BREAK(...) do { if (n < max) { memcpy(out[n], name, len); out[n][len] = 0; const int at[] = { __VA_ARGS__ }; for (size_t q = 0; q < sizeof at / sizeof at[0]; q++) if (at[q] >= 0) out[n][at[q]] = '\n'; n++; } } while (0)
    BREAK(-1); for (int a = ns - 1; a >= 0; a--) BREAK(sp[a]); for (int a = 0; a < ns; a++) for (int b = a + 1; b < ns; b++) BREAK(sp[a], sp[b]);
    #undef BREAK
    return n;
}
static float corner_far(float dx, float dy, float w, float h) { const float x = fabsf(dx) + w / 2, y = fabsf(dy) + h / 2; return sqrtf(x * x + y * y); }
/* The words of a circle that is only partly on the glass, or an arc: clear of its edge and of the glass's. bx, by, br: the circle; mx, my: where they stand best */
static bool words_in(words_t *q, const char *name, const lv_font_t *const *step, int steps, float bx, float by, float br, float mx, float my, float reach, bool near_it) {
    static EXT_RAM_BSS_ATTR char way[24][64]; const int ways = words_breaks(name, way, 24); float best = -1e9f, room = -1e9f;
    for (int k = 0; k < steps && room < 0; k++) for (int w = 0; w < ways; w++) {
        words_t t = { .font = step[k] }; memcpy(t.text, way[w], sizeof way[w]); words_size(&t);
        for (int i = -16; i <= 16; i++) for (int j = -16; j <= 16; j++) {
            const float X = mx + i * reach / 16, Y = my + j * reach / 16, m = LV_MIN((near_it ? .968f : .95f) * LCD_R - corner_far(X - LCD_R, Y - LCD_R, t.w, t.h * .86f), br - (near_it ? .012f : .03f) * LCD_R - corner_far(X - bx, Y - by, t.w, t.h * .86f)),
                        v = near_it ? LV_MIN(m, .03f * LCD_R) - hypotf(X - mx, Y - my) * .1f : m;
            if (v > best) { best = v; room = m; t.x = X; t.y = Y; *q = t; }
        }
    }
    return room >= 0;
}

/* The arc on the screen now being made, or up now: Back. It is always at the bottom, on every screen, and nothing else ever lies there. Two screens use it for something of their own (arc_action): Home, which has nothing to go back to, for Settings, and
   the payment to check, for Hold to sign. It is never split in two. */
typedef struct { const char *name; lv_color_t bg, ink; } arc_to;   /* name NULL: Home */
static struct { lv_obj_t *o, *scr, *word, *smile; lv_event_cb_t cb; bool same, own; int item; arc_to to; words_t at; float eye; } arc;   /* same: the screen replaced one with the same Back, so it stands there already; own: not the way back but something this screen does, cb is where Back leads all the same; item: which of the screen's circles it is, or -1; at: its words' place on the glass; eye: his eyes' radius there */
static float look_x = -.7f, look_y = -.7f, eyes_lid;          /* where his eyes look, -1 to 1, and how far shut their lids are, 0 to 1: one gaze, on Home and in an arc */
static lv_event_cb_t arc_up_cb;                              /* Back of the screen up now */
static void arc_mid(float out, float *x, float *y) { *x = LCD_R; *y = LCD_R + (arc_top + STY_ARC_R) * LCD_R + out; }
/* His smile on Home's arc, which speaks and hops there as the guide, and which starts as a small mouth close under his eyes. As drawSmile() in js/circle.js; the numbers are shared/styles.js home_smile. x, v: how far it
   goes along with a finger; m, mv: how much wider it is under one; t: how long he has been naming it, hint: how much of the swipe sign shows then; up: 1 under his eyes, 0 on the arc, high: it waits up there, comes: it is
   on its way, and the arc comes up to it; away: not in this picture; o: what of it is on the page and not on the arc */
static struct { lv_obj_t *o, *scr; lv_color_t ink, page; float x, v, m, mv, to, t, hint, talk, up, upv, drawn[6]; int x0; bool held, high, comes, away; } smi;   /* x to mv, x0, held: the smile on any other screen's arc too */
static bool smiles(const lv_obj_t *s) { return smi.o && smi.scr == s; }
static void smi_place(void), smi_high(void); static float smi_up(void);
static void arc_out(float out) {                            /* out: how far it still is from its place, in pixels */
    if (!arc.o) return;
    if (smiles(arc.scr) && smi.comes) out = ARC_HIDDEN * smi_up();   /* it comes up as his mouth comes down to it */
    float x, y; arc_mid(out, &x, &y); lv_obj_set_pos(arc.o, (int)lrintf(x - DOME_R), (int)lrintf(y - DOME_R));
}

/* The circle, or the arc, just pressed: a screen shown while its press is still being handled comes out of it. */
enum { CAME_NOWHERE, CAME_IN, CAME_BACK };
typedef struct { int how; float x, y, r; lv_color_t bg, ink; words_t name; bool coin, cover; lv_event_cb_t cb; } came_t;   /* cover: it comes up out of the arc, over the screen it leaves; eye: his eyes in place of a name, their radius; coin: a logo in place of a name; cb: what the arc does */
static came_t came;
static void came_over(void *p) { came.how = CAME_NOWHERE; }
static void came_left(void);                                 /* and what is on the screen it is on */
static void came_by(const came_t *c) { came = *c; came_left(); lv_async_call_cancel(came_over, NULL); lv_async_call(came_over, NULL); }
/* Buttons get a slight shade, their own colour at the top deepening a little at the bottom, so they stand up
   from the page. Done once a screen is built, from each button's own colour, so every button gets it. */
static int flat = SET_DEF_FLAT;                              /* Display > Flat look, key "flat": plain colours, no shading or sheen */
/* Display > Dome: the glass shaded round its rim (dome.c), on each screen's own ground, so that a circle, a word or
   an arc on top of it hides it.
   Not with Flat look, and not over a code that fills the glass, whose corners reach the rim. */
static int set_dome = SET_DEF_DOME;                          /* 0 on a board without the memory for a ready picture of every ball */
#define CODE_FILLS LV_OBJ_FLAG_USER_1                       /* on a screen with such a code */
static lv_obj_t *ap_scr;                                    /* the address screen, while it is up */
static void dome_now(lv_obj_t *s) {
    display_dome(flat || (s && lv_obj_has_flag(s, CODE_FILLS)) ? 0 : set_dome);
}
/* A marble or a coin with the dome on it: a ready picture in its own colour (dome.c), kept by size, colour and strength, drawn in
   place of its plain circle, so a moving one costs what it did. Its words and logo are drawn on top, in their own ink. While it
   pops up or swells, the picture of its full size is drawn smaller. With the dome Off it has its soft shade, with Flat look none. */
#define IS_BALL LV_OBJ_FLAG_USER_2
#define PICS 72
static EXT_RAM_BSS_ATTR struct { lv_image_dsc_t img; uint32_t rgb, used; int16_t w; int k; } pics[PICS]; static uint32_t pics_at;
static int balls_dome(void) { return flat ? 0 : set_dome; }
static const lv_image_dsc_t *ball_pic(int w, lv_color_t c) {
    const uint32_t rgb = lv_color_to_u32(c) & 0xFFFFFF; const int k = balls_dome(), as = k + 4 * dome_much_n(); int old = 0; size_t all = 0;   /* as: the strength and the shading it was made with */
    if (w < 8 || w > 2 * LCD_R || !k) return NULL;
    for (int i = 0; i < PICS; i++) { if (pics[i].img.data && pics[i].w == w && pics[i].rgb == rgb && pics[i].k == as) { pics[i].used = ++pics_at; return &pics[i].img; } if (pics[i].used < pics[old].used) old = i; all += pics[i].img.data ? pics[i].img.data_size : 0; }
    const size_t size = 3 * (size_t)w * w;
    while (all + size > 1500000) { int o = -1; for (int i = 0; i < PICS; i++) if (pics[i].img.data && (o < 0 || pics[i].used < pics[o].used)) o = i; if (o < 0) break; all -= pics[o].img.data_size; free((void *)pics[o].img.data); pics[o].img.data = NULL; pics[o].used = 0; old = o; }
    free((void *)pics[old].img.data); pics[old].img.data = NULL; pics[old].used = 0;
    uint8_t *px = heap_caps_malloc(size, OUTSIDE_MEM); if (!px) return NULL;
    if (!dome_ball(px, w, rgb, k)) { free(px); return NULL; }
    pics[old].img = (lv_image_dsc_t){ .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565A8, .w = (uint16_t)w, .h = (uint16_t)w, .stride = (uint16_t)(2 * w) }, .data_size = size, .data = px };
    lv_image_cache_drop(&pics[old].img); pics[old].rgb = rgb; pics[old].w = (int16_t)w; pics[old].k = as; pics[old].used = ++pics_at;
    return &pics[old].img;
}
void ui_spare(void) { for (int i = 0; i < PICS; i++) { free((void *)pics[i].img.data); pics[i].img.data = NULL; pics[i].used = 0; } }   /* the ready pictures give their memory back; they are made again when needed */
static int ball_full(lv_obj_t *o);                          /* how wide it is when it's done growing */
static void ball_paint(lv_layer_t *layer, const lv_area_t *a, int full, lv_color_t c, lv_opa_t opa) {   /* the picture of a ball that is full across, to fill a */
    const int w = lv_area_get_width(a); const lv_image_dsc_t *p = w > 0 ? ball_pic(full, c) : NULL; if (!p) return;
    if (layer->color_format == LV_COLOR_FORMAT_RGB565) {   /* straight into the picture: LVGL's own way to draw one smaller took half of all the time (1.1.423 to 1.1.425) */
        const lv_area_t *c = &layer->_clip_area, *b = &layer->buf_area; const int stride = layer->draw_buf->header.stride / 2;
        dome_put((uint16_t *)layer->draw_buf->data + (c->y1 - b->y1) * stride + (c->x1 - b->x1), stride, c->x1, c->y1, c->x2, c->y2, (const uint16_t *)p->data, full, a->x1, a->y1, w, opa); return;
    }
    lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src = p; d.opa = opa; lv_area_t at = *a;
    if (w != full) { d.scale_x = d.scale_y = 256 * w / full; d.pivot.x = d.pivot.y = 0; d.antialias = 1; at.x2 = at.x1 + full - 1; at.y2 = at.y1 + full - 1; }
    lv_draw_image(layer, &d, &at);
}
static void ball_draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); if (!balls_dome()) return;
    lv_area_t a; lv_obj_get_coords(o, &a); int full = ball_full(o); if (!full) full = (int)(intptr_t)lv_event_get_user_data(e);
    ball_paint(lv_event_get_layer(e), &a, full ? full : lv_area_get_width(&a), lv_obj_get_style_bg_color(o, LV_PART_MAIN), lv_obj_get_style_opa(o, LV_PART_MAIN));
}
static void ball_shade(lv_obj_t *o) {                       /* as Advanced > Dome and Flat look are now */
    const int k = balls_dome(); lv_obj_set_style_bg_opa(o, k ? LV_OPA_TRANSP : LV_OPA_COVER, 0);
    if (k) lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_NONE, 0);
}
static void came_note(lv_event_t *e);
static void ball_make(lv_obj_t *o, int full) {              /* full: its full width where it opens smaller, 0 for as wide as it is */
    if (!lv_obj_has_flag(o, IS_BALL)) { lv_obj_add_flag(o, IS_BALL); lv_obj_add_event_cb(o, ball_draw, LV_EVENT_DRAW_MAIN_BEGIN, (void *)(intptr_t)full); if (lv_obj_check_type(o, &lv_button_class)) for (int i = 0; i < 2; i++) lv_obj_add_event_cb(o, came_note, (i ? LV_EVENT_CLICKED : LV_EVENT_SHORT_CLICKED) | LV_EVENT_PREPROCESS, NULL); }
    ball_shade(o);
}
static bool ball_like(lv_obj_t *o) {                        /* a filled round button that isn't the arc */
    const int32_t w = lv_obj_get_style_width(o, 0); return w > 0 && w == lv_obj_get_style_height(o, 0) && w <= 2 * LCD_R && lv_obj_get_style_radius(o, 0) == LV_RADIUS_CIRCLE && lv_obj_get_style_bg_opa(o, 0) == LV_OPA_COVER;
}
#define IS_ARC LV_OBJ_FLAG_USER_4                           /* a circle as big as the arc: shaded as it is, not as a marble */
static void shade_tree(lv_obj_t *o) {
    if (lv_obj_check_type(o, &lv_button_class)) {
        lv_color_t c = lv_obj_get_style_bg_color(o, LV_PART_MAIN);
        lv_obj_set_style_bg_grad_color(o, lv_color_darken(c, 40), 0);
        lv_obj_set_style_bg_grad_dir(o, flat || o == arc.o || lv_obj_has_flag(o, IS_ARC) || lv_obj_get_parent(o) == arc.o ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0);
        if (ball_like(o)) ball_make(o, 0);
    }
    if (lv_obj_has_flag(o, IS_BALL)) ball_shade(o);
    uint32_t n = lv_obj_get_child_count(o);
    for (uint32_t i = 0; i < n; i++) shade_tree(lv_obj_get_child(o, i));
}
static lv_screen_load_anim_t show_anim = LV_SCR_LOAD_ANIM_FADE_IN;   /* the next screen slides in instead, for sideways moves */
/* The page's sheen without banding: the 16-bit screen has too few shades for a smooth fade, so the
   fade shows as stripes. A 16-pixel-wide strip of the whole fade is worked out with ordered dithering (a 4x4 Bayer
   pattern mixes the two nearest shades pixel by pixel) and tiled across the page. Made again when the palette
   changes. */
#define SHEEN_W (ROOMY ? 16 : 4)                           /* wide enough that laying the strips side by side costs little; plain.c lays the narrow ones itself */
#define SHEENS (ROOMY ? 1 : 2)                              /* where the next screen comes in over the one before (way_plain below), each keeps its own */
static uint16_t sheens_px[SHEENS][SHEEN_W * 360]; static lv_image_dsc_t sheens_img[SHEENS]; static uint32_t sheens_for[SHEENS]; static int sheen_k;
#define sheen_px sheens_px[sheen_k]
#define sheen_img sheens_img[sheen_k]
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
static void sheen_fill(lv_color_t t, lv_color_t b) {         /* t: the top's colour, b: the foot's */
    uint32_t key = lv_color_to_u32(t) ^ (lv_color_to_u32(b) << 1);
    for (int k = 0; k < SHEENS; k++) if (sheens_img[k].data && sheens_for[k] == key) { sheen_k = k; return; }
    {
        sheen_k = (sheen_k + 1) % SHEENS;
        for (int y = 0; y < 2 * LCD_R; y++) {
#if !ROOMY                                                   /* the same in whole numbers */
            enum { L = 2 * LCD_R - 1 }; const int r = t.red * L + (b.red - t.red) * y, g = t.green * L + (b.green - t.green) * y, u = t.blue * L + (b.blue - t.blue) * y;
            for (int x = 0; x < SHEEN_W; x++) { const int d = (2 * bayer[y & 3][x & 3] + 1) * L * 255, all = L * 255 * 32; sheen_px[y * SHEEN_W + x] = (uint16_t)(LV_MIN(31, (r * 31 * 32 + d) / all) << 11 | LV_MIN(63, (g * 63 * 32 + d) / all) << 5 | LV_MIN(31, (u * 31 * 32 + d) / all)); }
            continue;
#endif
            float f = y / (float)(2 * LCD_R - 1);
            float rr = t.red + (b.red - t.red) * f, gg = t.green + (b.green - t.green) * f, bb = t.blue + (b.blue - t.blue) * f;
            for (int x = 0; x < SHEEN_W; x++) {
                if (x > 3) { sheen_px[y * SHEEN_W + x] = sheen_px[y * SHEEN_W + (x & 3)]; continue; }
                float d = (bayer[y & 3][x & 3] + 0.5f) / 16.0f;
                int r5 = (int)(rr / 255.0f * 31 + d), g6 = (int)(gg / 255.0f * 63 + d), b5 = (int)(bb / 255.0f * 31 + d);
                if (r5 > 31) r5 = 31;
                if (g6 > 63) g6 = 63;
                if (b5 > 31) b5 = 31;
                sheen_px[y * SHEEN_W + x] = (uint16_t)((r5 << 11) | (g6 << 5) | b5);
            }
        }
        sheen_img.header.magic = LV_IMAGE_HEADER_MAGIC; sheen_img.header.cf = LV_COLOR_FORMAT_RGB565;
        sheen_img.header.w = SHEEN_W; sheen_img.header.h = 2 * LCD_R; sheen_img.header.stride = SHEEN_W * 2;
        sheen_img.data = (const uint8_t *)sheen_px; sheen_img.data_size = sizeof sheen_px;
        sheens_for[sheen_k] = key;
        lv_image_cache_drop(&sheen_img);
    }
}
static const void *sheen_tile(void) { sheen_fill(SHEEN_TOP, SHEEN_LOW); return &sheen_img; }
/* the page's own colour at height y, as the sheen paints it there (before the dithering) */
static lv_color_t sheen_of(lv_color_t page, int y) {
    if (flat) return page;
    lv_color_t t = lv_color_lighten(page, faded(18)), b = lv_color_darken(page, faded(lv_color_luminance(page) > 128 ? 26 : 70));
    float f = LV_CLAMP(0, y, 2 * LCD_R - 1) / (float)(2 * LCD_R - 1);
    return lv_color_make((uint8_t)lrintf(t.red + (b.red - t.red) * f), (uint8_t)lrintf(t.green + (b.green - t.green) * f), (uint8_t)lrintf(t.blue + (b.blue - t.blue) * f));
}
static lv_color_t sheen_at(int y) { return sheen_of(NAVY, y); }
/* Every screen has Back in its bottom arc. The only
   exceptions are on shared/menu.js bottom_arc.no_back, each with its reason; a screen names its own with no_back(). A screen
   that has neither gets a Back to Home here, so none can ever be a dead end; tests/host/render11/walk12.c finds those. */
static lv_obj_t *free_scr;                      /* the last screen given its arc; the last one on the no-Back list */
static void done_cb(lv_event_t *e);
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);
static int no_back_made;                                    /* how often the safety net below had to help: the walk wants 0 */
static void no_back(lv_obj_t *s, const char *id) {
    for (int i = 0; i < MENU_NO_BACK_N; i++) if (!strcmp(MENU_NO_BACK[i], id)) { free_scr = s; return; }
}
static bool page_usual(lv_obj_t *s) { return lv_obj_get_style_bg_grad_dir(s, 0) == LV_GRAD_DIR_VER && lv_color_eq(lv_obj_get_style_bg_color(s, 0), SHEEN_TOP); }
static void page_face(lv_obj_t *s) {                        /* the usual page: the dithered sheen, or one plain colour in the flat look */
    dome_page(lv_color_to_u32(NAVY) & 0xFFFFFF); lv_obj_set_style_bg_image_src(s, flat ? NULL : sheen_tile(), 0); lv_obj_set_style_bg_image_tiled(s, !flat, 0);
    lv_obj_set_style_bg_color(s, flat ? NAVY : SHEEN_TOP, 0); if (!flat) lv_obj_set_style_bg_grad_color(s, SHEEN_LOW, 0);
    lv_obj_set_style_bg_grad_dir(s, flat ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0);
}
static lv_obj_t *mm_scr_now(void);
static bool film_goes(lv_obj_t *s); static void arrive(lv_obj_t *s); static float mt_had, mt_dim[4];   /* mt_had: how much of a pad shows in the arc that Back comes out of */
static int set_guide = SET_DEF_GUIDE;                      /* Settings > Guide */
static lv_obj_t *body_made, *foot_l, *foot_scr;            /* the page of text, and the line under a name, made last */
static void body_gone(lv_event_t *e) { if (lv_event_get_target(e) == body_made) body_made = NULL; }   /* it went with its screen: show() must not read it again */
static void guide_waits(lv_obj_t *s); static void guide_here(int id); static void guide_shut(void); static bool guide_on(void); static void guide_flip(lv_event_t *e); static bool gd_event(int line);
static bool wake_due;                                      /* he is to wake up on Home, once it has come to rest */
static bool wake_first;                                    /* the puck was just switched on: his eyes are shut, and he wakes up when Home comes up */
/* A text longer than its area: a round
   arrow floats over it while there is more below, a tap on it goes on, and a short line stands under its last row. One part for all of them, shared/styles.js scroll. */
static void arc_turns(int way, lv_obj_t *o, void (*read)(lv_obj_t *, turns_t *), void (*turn)(lv_obj_t *, float, bool)); static void aw_list(lv_obj_t *o, turns_t *q); static void aw_list_to(lv_obj_t *o, float at, bool done);
static struct { lv_obj_t *box, *arrow; lv_timer_t *t; float up; } more;
static void more_tick(lv_timer_t *t) {
    const float to = more.box && more.box != aw.ax[1].o && lv_obj_get_scroll_bottom(more.box) > 3 ? 1 : 0;   /* with a pad, that says it */ if (more.up == to) return;
    more.up += LV_CLAMP(-.12f, to - more.up, .12f); if (fabsf(more.up - to) < .01f) more.up = to;
    lv_obj_update_flag(more.arrow, LV_OBJ_FLAG_HIDDEN, more.up <= 0); lv_obj_set_style_bg_opa(more.arrow, (lv_opa_t)(230 * more.up), 0); lv_obj_set_style_text_opa(more.arrow, (lv_opa_t)(255 * more.up), 0);
}
static void more_gone(lv_event_t *e) { if (lv_event_get_target(e) != more.arrow) return; if (more.t) lv_timer_delete(more.t); memset(&more, 0, sizeof more); }
static void more_on(lv_event_t *e) { if (more.box) lv_obj_scroll_by_bounded(more.box, 0, -(int32_t)(lv_obj_get_height(more.box) * STY_SCROLL_PAGE), LV_ANIM_ON); }
static void pad_late(lv_obj_t *s, lv_obj_t *box);
static void more_make(lv_obj_t *s, lv_obj_t *box) {          /* does nothing where all of it shows */
    lv_obj_update_layout(box); if (lv_obj_get_scroll_bottom(box) <= 3) return;
    pad_late(s, box); arc_turns(1, box, aw_list, aw_list_to);
    lv_obj_t *m = lv_obj_create(box); lv_obj_remove_style_all(m); lv_obj_set_size(m, STY_SCROLL_END_W, STY_SCROLL_END_H); lv_obj_set_style_bg_opa(m, 150, 0); lv_obj_set_style_bg_color(m, LIGHT, 0); lv_obj_remove_flag(m, LV_OBJ_FLAG_CLICKABLE);
    lv_area_t a; lv_obj_get_coords(box, &a); const int d = (int)(2 * STY_SCROLL_ARROW_R * .74f); lv_obj_t *b = lv_button_create(s); lv_obj_remove_style_all(b); lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); lv_obj_set_size(b, d, d); lv_obj_set_pos(b, LCD_R - d / 2, a.y2 - d - 1);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(b, lv_color_hex(STY_PICKER_ON_BG), 0); lv_obj_set_ext_click_area(b, 12); lv_obj_add_event_cb(b, more_on, LV_EVENT_CLICKED, NULL); lv_obj_add_event_cb(b, more_gone, LV_EVENT_DELETE, NULL);
    lv_obj_set_style_text_color(b, lv_color_brightness(LIGHT) > lv_color_brightness(NAVY) ? LIGHT : NAVY, 0); lv_obj_t *l = lv_label_create(b); lv_label_set_text_static(l, LV_SYMBOL_DOWN); lv_obj_set_style_text_font(l, &lv_font_montserrat_14, 0); lv_obj_center(l); lv_obj_align(l, LV_ALIGN_CENTER, 0, 1);
    if (more.t) lv_timer_delete(more.t); more = (typeof(more)){ box, b, lv_timer_create(more_tick, 33, NULL), 0 }; lv_obj_add_flag(b, LV_OBJ_FLAG_HIDDEN);
}
/* ---------------- what the pad in the arc moves ---------------- */
static bool film_runs(void); static void arc_place_words(void); static void arc_word_put(void);
static void aw_list(lv_obj_t *o, turns_t *q) { const int up = lv_obj_get_scroll_top(o); *q = (turns_t){ up / LCD_F, 0, LV_MAX(0, up + lv_obj_get_scroll_bottom(o)) / LCD_F, 0, lv_obj_get_height(o) * STY_SCROLL_PAGE / LCD_F }; }
static void aw_list_to(lv_obj_t *o, float at, bool done) { const int by = (int)lrintf(at * LCD_R) - lv_obj_get_scroll_y(o); if (by) lv_obj_scroll_by(o, 0, -by, LV_ANIM_OFF); }
static void aw_car(lv_obj_t *o, turns_t *q) { const float each = carousel_finger(o) / LCD_F; const bool loop = carousel_loops(o); *q = (turns_t){ carousel_pos(o) * each, loop ? -1e6f : 0, loop ? 1e6f : LV_MAX(0, carousel_n(o) - 1) * each, each }; }
static void aw_car_to(lv_obj_t *o, float at, bool done) { carousel_roll(o, at / (carousel_finger(o) / LCD_F), done); }
static bool pad_up(void) { return aw.t && arc.o && arc.scr == aw.scr; }   /* the screen up now has a pad */
static float pad_opa(void) { return pad_up() ? aw.opa : 0; }
static void aw_left(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); for (int i = 0; i < 2; i++) { if (o == aw.want[i].o) aw.want[i].o = NULL; if (o == aw.ax[i].o) aw.ax[i].o = NULL; }
    for (int i = 0; i < aw.lifts; i++) if (aw.lift[i].o == o) aw.lift[i].o = NULL; if (!aw.ax[0].o && !aw.ax[1].o && aw.t) { lv_timer_delete(aw.t); aw.t = NULL; aw.scr = NULL; aw.lifts = 0; }
}
static void arc_turns(int way, lv_obj_t *o, void (*read)(lv_obj_t *, turns_t *), void (*turn)(lv_obj_t *, float, bool)) { if (STY_PAD_ON > 0) aw.want[way] = (pad_way){ .o = o, .read = read, .turn = turn }; }   /* the screen now being made: said before show(), after pad_room(). way: 0 sideways, 1 up and down */
static void pad_dims(bool now, float dt) { for (int k = 0; k < 4; k++) { const pad_way *w = &aw.ax[k / 2]; const float to = !w->o ? 0 : roll_end(&w->r, k & 1 ? 1 : -1) ? STY_PAD_FAINT : 1; aw.dim[k] = now ? to : aw.dim[k] + (to - aw.dim[k]) * LV_MIN(1.0f, dt * 12); if (fabsf(aw.dim[k] - to) < .01f) aw.dim[k] = to; } }
static void pad_tall(void) {                                 /* the arc as tall as it is now, and all that makes room for it */
    arc_top = mixf(STY_PAD_TOP, STY_PAD_HELD_TOP, aw.big); arc_out(0); arc_word_put(); for (int i = 0; i < aw.lifts; i++) if (aw.lift[i].o) lv_obj_set_style_translate_y(aw.lift[i].o, -(int)lrintf(aw.lift[i].by * aw.big), 0);
}
static void aw_tick(lv_timer_t *t) {
    const float dt = LV_CLAMP(1u, lv_tick_elaps(aw.last), 50u) / 1000.0f; aw.last = lv_tick_get(); if (film_runs() || aw.scr != lv_screen_active() || !pad_up()) return;
    for (int i = 0; i < 2; i++) {
        pad_way *w = &aw.ax[i]; if (!w->o) continue; turns_t q; w->read(w->o, &q); w->r.lo = q.lo; w->r.hi = q.hi; w->r.each = q.each;
        if (roll_turning(&w->r)) { roll_step(&w->r, dt); const bool on = roll_turning(&w->r); w->turn(w->o, w->r.at, !on); lv_display_trigger_activity(NULL); if (!aw.t) return; } else w->r.at = q.at;   /* a finger on the screen itself, or its own motion, moves the pad along */
    }
    float was[4]; memcpy(was, aw.dim, sizeof was); pad_dims(false, dt); float ax, ay; arc_mid(0, &ax, &ay); const float up = lv_obj_get_y(arc.o) > ay - STY_DOME_R + 1 ? aw.opa : LV_MIN(1.0f, aw.opa + dt * 1000 / STY_PAD_FADE_MS),   /* the arrows come once the arc has risen */
        to = aw.held && (aw.g.how == ROLL_X || aw.g.how == ROLL_Y || aw.g.how == ROLL_NONE) ? 1 : 0;
    if (aw.big != to) { aw.big += (to - aw.big) * (1 - expf(-dt * STY_PAD_GROW)); if (fabsf(aw.big - to) < .02f) aw.big = to; aw.opa = up; pad_tall(); return; }   /* it grows under a finger that moves on it */
    if (up == aw.opa && !memcmp(was, aw.dim, sizeof was)) return; aw.opa = up; const lv_area_t a = { 40, (int)((1 + arc_top) * LCD_R), 2 * LCD_R - 41, 2 * LCD_R - 1 }; lv_obj_invalidate_area(arc.o, &a);
}
static void aw_start(lv_obj_t *s) {                          /* the screen is made, with its arc */
    pad_way w[2]; memcpy(w, aw.want, sizeof w); memset(aw.want, 0, sizeof aw.want); if (arc.scr != s || !arc.o || arc.own) return; bool any = false;
    for (int i = 0; i < 2; i++) if (w[i].o) { if (lv_obj_get_screen(w[i].o) != s) { w[i].o = NULL; continue; } lv_obj_update_layout(w[i].o); turns_t q; w[i].read(w[i].o, &q); if (q.hi - q.lo < .02f) { w[i].o = NULL; continue; } roll_make(&w[i].r, q.lo, q.hi, q.each); w[i].r.at = q.at; any = true; }
    if (!any) return; memcpy(aw.ax, w, sizeof w); aw.scr = s; if (!aw.t || show_anim != LV_SCR_LOAD_ANIM_NONE) aw.opa = 0; aw.big = 0; aw.held = false; aw.last = lv_tick_get(); aw.lifts = aw.lifts_want; memcpy(aw.lift, aw.lift_want, sizeof aw.lift); pad_dims(true, 0);
    for (int i = 0; i < 2; i++) if (aw.ax[i].o) lv_obj_add_event_cb(aw.ax[i].o, aw_left, LV_EVENT_DELETE, NULL); for (int i = 0; i < aw.lifts; i++) lv_obj_add_event_cb(aw.lift[i].o, aw_left, LV_EVENT_DELETE, NULL);
    if (aw.t) lv_timer_delete(aw.t); aw.t = lv_timer_create(aw_tick, 16, NULL); arc_place_words();
}
/* A finger on an arc with a pad; answers whether it is the pad's, and nothing else's */
static bool aw_finger(lv_obj_t *o, lv_event_code_t code, lv_point_t p, bool *tap) {
    *tap = true; if (!pad_up() || o != arc.o) return false; const float x = p.x / LCD_F - 1, y = p.y / LCD_F - 1; const uint32_t ms = lv_tick_get(); roll_t *const ax[2] = { aw.ax[0].o ? &aw.ax[0].r : NULL, aw.ax[1].o ? &aw.ax[1].r : NULL };
    lv_obj_remove_state(o, LV_STATE_PRESSED);               /* it does not darken: most of what a finger does here is not a press */
    if (code == LV_EVENT_PRESSED) { roll_touch(&aw.g, ax, x, y, ms); aw.held = true; return false; }
    if (!aw.held) return false; if (code == LV_EVENT_PRESSING) { const int how = roll_move(&aw.g, ax, x, y, ms); return how != ROLL_UP; }
    aw.held = false; *tap = roll_leave(&aw.g, ax, ms); int a, way; if (*tap && code == LV_EVENT_RELEASED && pad_arrow(aw.g.x0, aw.g.y0, &a, &way) && ax[a]) { turns_t q; aw.ax[a].read(aw.ax[a].o, &q); roll_go(ax[a], way, q.page); *tap = false; click_play(); return true; }   /* on an arrow: one step that way */
    return aw.g.how != ROLL_WAITS && aw.g.how != ROLL_UP;
}
/* A page of text that turned out longer than its room once its arc was there: the arc is taller, and all over it goes up as far */
static void pad_late(lv_obj_t *s, lv_obj_t *box) {
    if (STY_PAD_ON <= 0 || dome_top == STY_PAD_TOP_PX || arc.scr != s || !arc.o || arc.own) return; const int by = dome_top - STY_PAD_TOP_PX; pad_room(); lv_obj_set_height(box, lv_obj_get_height(box) - by); arc_top = STY_PAD_TOP; arc_out(arc.same ? 0 : ARC_HIDDEN); arc_word_put();
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (lv_obj_has_flag(o, LV_OBJ_FLAG_USER_1)) { lv_obj_set_style_translate_y(o, -by, 0); pad_lift(o, PAD_LIFT + by); } }
}
static void texts_even(lv_obj_t *o);
static const char *const SHADE_KEY[3] = { "shade_light", "shade_dark", "shade_fade" };
#define SHADE_STEP 5
#define SHADE_MOST 150
static int set_curve = SET_DEF_SHADE_CURVE;                 /* which way circles go: out, in or mixed */
static void shade_on(void) { dome_much(set_shade[0], set_shade[1]); dome_curve(set_curve); }
static void show(lv_obj_t *s) {
    wake_first = wake_due = false;
    crash_place(__builtin_return_address(0));
    if (arc.scr != s && free_scr != s) { no_back_made++; add_back(s, done_cb); }
    arc_up_cb = arc.scr == s ? arc.cb : NULL; texts_even(s); if (body_made && lv_obj_get_parent(body_made) == s) more_make(s, body_made); aw_start(s); guide_waits(s);
    if (page_usual(s)) page_face(s);
    if (flat) lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);
    shade_tree(s);
    if (show_anim == LV_SCR_LOAD_ANIM_FADE_IN && film_goes(s)) return;   /* it comes out of the circle that was pressed */
    dome_now(s);
    lv_screen_load_anim(s, show_anim, show_anim == LV_SCR_LOAD_ANIM_NONE ? 0 : show_anim == LV_SCR_LOAD_ANIM_FADE_IN ? 150 : 220, 0, true);
    show_anim = LV_SCR_LOAD_ANIM_FADE_IN;
    arrive(s);
}

/* A row: its label and what a tap does; optionally a logo and its own colours (bg 0: the usual light row).
   A row labelled Back is always the quiet dark one, so it never looks like a choice. */
typedef struct { const char *label; void (*go)(lv_event_t *); int arg; const lv_image_dsc_t *icon; uint32_t bg, ink; uint8_t look, inv; bool here; uint8_t r; bool (*on)(void), (*asks)(void); int (*at)(void); const char *const *pick; uint8_t pick_n; const char *why, *const *says; float edge; uint8_t arc; const char *id; bool bulb, drops; float own[3]; uint8_t sign; const menu_screen *of; } menu_item;   /* of: the menu it is from */   /* own: at the edge, but round and at a place of its own (shared/menu.js cheeks) */   /* drops: it can be let go into the arc */   /* arc: 1, it lies in the bottom arc; 2, it is the circle above, which shows as an arc at the top */   /* edge: it peeks in from the edge of the glass, with this weight (shared/menu.js edge) */   /* pick: a picker in the marble; at: which one is on, -1 while it can't be chosen, and then why says so; says: a line for what each choice does */   /* on: a toggle (shared/menu.js): a tap flips it here, and its state's word stands under its name; asks: whether this tap needs its question first */   /* r: a size of its own, 0 for the screen's; here: a tap acts on this screen, no zoom into another */   /* look: 1 + the colour's place in shared/menu.js, 0 for none */
static bool row_is_back(const menu_item *it) { return it && !strcmp(it->label, "Back"); }
static bool is_sign(const menu_item *it) { return it->here && (it->on || it->pick_n || it->sign); }   /* it does its one thing right there: a switch, a pick or a sign, in rows under the page's name with no circle round it (signs.c) */
static bool in_arc(const menu_item *it) { return row_is_back(it) || (it && it->arc == 1); }   /* it lies in the bottom arc, not among the circles: Back, or on Home Settings (shared/menu.js arc) */
/* The bottom dome: the wide marble that rises from below at the foot of a screen. It holds a
   button, mostly Back as a left arrow, or a message with no button, as Welcome on Home. */
/* Round-screen scrolling, as on round watches: rows shrink and fade as they move away from the middle,
   so nothing sits cut off by the edge of the circle. */
static void round_scroll_now(lv_obj_t *c) {
    /* the rows sit on a drum: the one in the middle faces you, full width and light; further round they lean
       away, so they get narrower and darker. Only widths and colours change, no transparency or scaling,
       so nothing has to be drawn twice: scrolling stays smooth */
    lv_area_t ca; lv_obj_get_coords(c, &ca);
    int32_t mid = ca.y1 + lv_area_get_height(&ca) / 2, r = LCD_R;
    uint32_t n = lv_obj_get_child_count(c);
    for (uint32_t i = 0; i < n; i++) {
        lv_obj_t *ch = lv_obj_get_child(c, i);
        lv_area_t a; lv_obj_get_coords(ch, &a);
        int32_t d = LV_ABS(a.y1 + lv_area_get_height(&a) / 2 - mid);
        float th = d / (r * 0.95f); if (th > 1.45f) th = 1.45f;
        float cs = cosf(th);                               /* 1 in the middle, near 0 at the drum's edge */
        uint8_t mix = (uint8_t)(255 * cs);
        if (lv_obj_check_type(ch, &lv_button_class)) {
            int32_t w = (int32_t)(244 * (0.72f + 0.28f * cs));
            if (lv_obj_get_width(ch) != w) lv_obj_set_width(ch, w);
            const menu_item *it = lv_obj_get_user_data(ch);
            bool back = row_is_back(it);
            lv_color_t bg = back ? NAVY : it && it->bg ? lv_color_hex(it->bg) : LIGHT;
            lv_color_t ink = back ? LIGHT : it && it->bg ? lv_color_hex(it->ink) : NAVY;
            lv_color_t face = lv_color_mix(bg, back ? lv_color_darken(NAVY, 30) : lv_color_mix(LIGHT, NAVY, 44), mix);
            lv_obj_set_style_bg_color(ch, face, 0);
            lv_obj_set_style_bg_grad_color(ch, lv_color_mix(lv_color_white(), face, back ? 30 : 110), 0);   /* a sheen at the top */
            lv_obj_set_style_bg_grad_dir(ch, flat ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0);
            lv_obj_set_style_bg_main_stop(ch, 255, 0); lv_obj_set_style_bg_grad_stop(ch, 0, 0);
            lv_color_t tc = lv_color_mix(ink, MUTED, mix);
            for (uint32_t k = 0; k < lv_obj_get_child_count(ch); k++) {
                lv_obj_t *x = lv_obj_get_child(ch, k);
                if (lv_obj_check_type(x, &lv_image_class)) lv_obj_set_style_image_recolor(x, tc, 0);
                else lv_obj_set_style_text_color(x, tc, 0);
            }
        } else lv_obj_set_style_text_color(ch, lv_color_mix(LIGHT, lv_color_mix(LIGHT, NAVY, 62), mix), 0);
    }
}
/* Shadows at the top and bottom of a list, as on the curve of a drum: the dark blue, a little darker,
   fading into the screen. Touches go through them. */
/* A list's top and bottom fade: a soft dark band that rises from nothing at the list's edge and fades away
   again inward, so neither end shows a line. */
static void drum_shade(lv_obj_t *s, int top, int bottom, int h) {
    int up = h / 3;                                          /* the short rise at the edge, then the long fade */
    for (int k = 0; k < 2; k++) for (int j = 0; j < 2; j++) {
        lv_obj_t *o = lv_obj_create(s);
        int hh = j ? h - up : up, y = k ? (j ? bottom - h : bottom - up) : (j ? top + up : top);
        lv_obj_set_size(o, 2 * LCD_R, hh); lv_obj_set_pos(o, 0, y);
        lv_obj_set_style_radius(o, 0, 0); lv_obj_set_style_border_width(o, 0, 0);
        lv_obj_set_style_bg_color(o, lv_color_darken(NAVY, 100), 0); lv_obj_set_style_bg_grad_color(o, lv_color_darken(NAVY, 100), 0);
        lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_VER, 0);
        bool dark_top = (k == 0) == (j == 1);                /* the piece's darker end: where the rise meets the fade */
        lv_obj_set_style_bg_main_opa(o, dark_top ? LV_OPA_50 : LV_OPA_TRANSP, 0);
        lv_obj_set_style_bg_grad_opa(o, dark_top ? LV_OPA_TRANSP : LV_OPA_50, 0);
        lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    }
}
static void round_scroll(lv_event_t *e) { round_scroll_now(lv_event_get_current_target(e)); }   /* the list itself, not a row whose event bubbled up */

/* ---------------- round-screen layout ----------------
   As on round watches (Wear OS's edge button, Galaxy Watch): the main action is the bottom of the circle
   itself, a flat-topped segment that the round edge finishes off, always in place; a second choice is an
   outlined pill just above it; the text sits in the middle, where the circle is widest, and only the text
   scrolls, never the buttons. Text is always light on the dark blue (or dark blue on light). */
#define QUIET lv_color_mix(LIGHT, NAVY, 30)                /* the base's light colour, a little of it in the navy */
#define PILL_Y 224                                 /* a second choice, above the bottom action */
#define BODY_MAIN (STY_DOME_TOP - 116)                              /* words above one main round button that rests on the bottom arc end here */
#define BODY_TOP 52

/* The text of a screen, between BODY_TOP and bottom: it scrolls if it has to, kept inside the circle. */
static lv_obj_t *body(lv_obj_t *parent, int bottom) {
    lv_obj_t *c = body_made = lv_obj_create(parent); lv_obj_add_event_cb(c, body_gone, LV_EVENT_DELETE, NULL);
    lv_obj_set_size(c, 272, bottom - BODY_TOP);
    lv_obj_align(c, LV_ALIGN_TOP_MID, 0, BODY_TOP);
    lv_obj_set_style_bg_opa(c, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(c, 0, 0);
    lv_obj_set_style_radius(c, 0, 0);
    lv_obj_set_style_text_color(c, LIGHT, 0);            /* the theme's own text color is black */
    lv_obj_set_style_pad_all(c, 0, 0);
    lv_obj_set_style_pad_top(c, 6, 0);
    lv_obj_set_style_pad_bottom(c, 10, 0);
    lv_obj_set_style_pad_row(c, 8, 0);
    lv_obj_set_flex_flow(c, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(c, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scrollbar_mode(c, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_snap_y(c, LV_SCROLL_SNAP_NONE);
    lv_obj_add_event_cb(c, round_scroll, LV_EVENT_SCROLL, NULL);
    lv_obj_add_event_cb(c, round_scroll, LV_EVENT_LAYOUT_CHANGED, NULL);
    return c;
}
/* his moods, in the order of STY_FACE_MOODS (shared/styles.js face): how something went, shown over a screen's title */
enum { MOOD_REST, MOOD_HEAR, MOOD_WORK, MOOD_GOOD, MOOD_CARE, MOOD_HUH, MOOD_NAP };
static int him_over(lv_obj_t *s, int mood);
static void him_tell(const char *t, int mood);
static void him_says(lv_obj_t *s, const char *t, int mood, float part);
static lv_obj_t *column(lv_obj_t *parent) { return body(parent, STY_DOME_TOP - 6); }
/* the same with his face over the title, so the words start under him */
static lv_obj_t *body_with(lv_obj_t *parent, int bottom, int mood) {
    lv_obj_t *c = body(parent, bottom); const int top = LV_MAX(BODY_TOP, him_over(parent, mood));
    lv_obj_set_height(c, bottom - top); lv_obj_align(c, LV_ALIGN_TOP_MID, 0, top); return c;
}
/* Every text is broken by one rule (main/rows.c): its rows are about equally long and none comes near the glass's shaded edge. It is done when a screen is
   ready to show, where its texts have their places, and again whenever a text that is up changes. */
#define EVEN_ROWS LV_OBJ_FLAG_LAYOUT_1
static bool same_words(const char *a, const char *b) { for (; *a && *b; a++, b++) { const char x = *a == '\n' ? ' ' : (char)tolower((unsigned char)*a), y = *b == '\n' ? ' ' : (char)tolower((unsigned char)*b); if (x != y) return false; } return *a == *b; }   /* but for where their rows break */
static bool says_now(lv_obj_t *l, const char *t) { return same_words(lv_label_get_text(l), t); }
/* A title that has no room for one row where it stands gets smaller letters, and only if none are small enough does it take two (shared/styles.js rows.title_px says the same of the web app) */
static const lv_font_t *title_font(lv_obj_t *l, const char *t) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_20, &lv_font_montserrat_16 }; const lv_font_t *const f = lv_obj_get_style_text_font(l, 0); int k = 0; while (k < 2 && step[k] != f) k++;
    if (step[k] != f || k == 2 || strchr(t, '\n') || strlen(t) > 40) return f;
    lv_area_t a; lv_obj_update_layout(l); lv_obj_get_coords(l, &a);
    for (int q = k; q < 3; q++) { lv_point_t z; const int lh = lv_font_get_line_height(step[q]); lv_text_get_size(&z, t, step[q], lv_obj_get_style_text_letter_space(l, 0), 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
        if (z.x <= LV_MIN((float)lv_obj_get_content_width(l), 2 * rows_half(a.y1 + lh / 2.0f - LCD_R, lh * .33f, LCD_R))) { if (q != k) { lv_obj_set_style_text_font(l, step[q], 0); lv_obj_update_layout(l); } return step[q]; } }
    return f;
}
static int rows_break(char *p, char *end, const lv_font_t *f, int gap, rows_at *o) {   /* the words from p to end, broken in place; answers how many rows, and o goes on under them */
    lv_point_t z; lv_text_get_size(&z, " ", f, gap, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); const float space = z.x + gap; float w[ROWS_WORDS]; char *at[ROWS_WORDS]; int n = 0;
    for (char *q = p; q < end && n < ROWS_WORDS;) { char *e = q; while (e < end && *e != ' ') e++; const char c = *e; *e = 0; lv_text_get_size(&z, q, f, gap, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); *e = c; w[n] = z.x; at[n++] = q; q = e < end ? e + 1 : end; }
    uint8_t row[ROWS_MAX]; const int rows = rows_fit(w, n, space, o, row); for (int i = 0, k = 0; i < rows - 1; i++) { k += row[i]; at[k][-1] = '\n'; } o->y += LV_MAX(rows, 1) * o->lh; return rows;
}
static void rows_even(lv_obj_t *l) {
    if (!lv_obj_has_flag(l, EVEN_ROWS) || lv_obj_has_flag(l, LV_OBJ_FLAG_HIDDEN)) return;
    const char *const was = lv_label_get_text(l); const size_t len = strlen(was); if (!strchr(was, ' ') || len >= 400) return;
    const lv_font_t *const f = title_font(l, was); const int gap = lv_obj_get_style_text_letter_space(l, 0), lh = lv_font_get_line_height(f) + lv_obj_get_style_text_line_space(l, 0);
    lv_area_t a; lv_obj_update_layout(l); lv_obj_get_coords(l, &a);
    rows_at o = { .y = a.y1 + lh / 2.0f - LCD_R, .lh = lh, .R = LCD_R, .high = lh * .33f, .most = lv_obj_get_content_width(l) };
    for (lv_obj_t *q = lv_obj_get_parent(l); q; q = lv_obj_get_parent(q)) if (lv_obj_has_flag(q, LV_OBJ_FLAG_SCROLLABLE) && lv_obj_get_parent(q)) { lv_area_t p; lv_obj_get_coords(q, &p); o.low = p.y1 + lh / 2.0f - LCD_R; o.down = p.y2 - lh / 2.0f - LCD_R; break; }
    if (LV_ABS((a.x1 + a.x2 + 1) / 2 - LCD_R) > 4 || rows_half(o.y, o.high, LCD_R) < 40) { o.y = 0; o.R = 1e6f; }   /* beside the middle, or not on the glass now: only alike */
    char now[400]; memcpy(now, was, len + 1); bool new_ = false;
    for (char *p = now; *p;) { char *const end = strchr(p, '\n') ? strchr(p, '\n') : p + strlen(p); new_ |= rows_break(p, end, f, gap, &o) > 1; p = *end ? end + 1 : end; }   /* each line that was given as one */
    if (new_) { lv_label_set_text(l, now); lv_obj_update_layout(l); }
}
static void texts_even(lv_obj_t *o) { for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *c = lv_obj_get_child(o, (int32_t)i); if (lv_obj_check_type(c, &lv_label_class)) rows_even(c); else if (!lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) texts_even(c); } }   /* from the top down: what stands under a text moves with it */
static void label_says(lv_obj_t *l, const char *t) { lv_label_set_text(l, t); if (lv_obj_has_flag(l, EVEN_ROWS) && lv_obj_get_screen(l) == lv_screen_active()) rows_even(l); }
#define lv_label_set_text(l, t) label_says(l, t)
static lv_obj_t *text(lv_obj_t *parent, const char *t, const lv_font_t *f, int width) {
    lv_obj_t *l = lv_label_create(parent); lv_obj_add_flag(l, EVEN_ROWS);
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(l, width);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(l, f, 0);
    lv_label_set_text(l, t);
    return l;
}
/* No text is ever cut short with "...": a line too long for its room gets a smaller font, and only if
   it still doesn't fit does it wrap onto a second line. */
static const lv_font_t *const FIT_FONTS[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
static int text_w(const char *t, const lv_font_t *f) {
    lv_point_t p; lv_text_get_size(&p, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return p.x;
}
static void fit_line(lv_obj_t *l, int w) {
    const lv_font_t *own = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l);
    int i = 0;
    while (i < 3 && FIT_FONTS[i]->line_height > own->line_height) i++;
    for (; i < 4; i++) if (text_w(t, FIT_FONTS[i]) <= w) { lv_obj_set_style_text_font(l, FIT_FONTS[i], 0); return; }
    lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);   /* wraps */
}
/* The line above a full-size QR code: where the circle is narrow, so one line where it fits, else two. */
static int code_up;                                         /* how much higher a code that fills the glass stands, to be clear of the bottom arc: its line of text with it */
static void fit_top(lv_obj_t *l) {
    if (!l) return;
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); const char *const t = lv_label_get_text(l), *const br = strchr(t, '\n'); lv_obj_set_width(l, 260);
    if (br) {                                                /* two lines, as they are written */
        char a[64]; snprintf(a, sizeof a, "%.*s", (int)(br - t), t); lv_obj_remove_flag(l, EVEN_ROWS);
        for (int k = 0; k < 2; k++) { const lv_font_t *const f = k ? &lv_font_montserrat_12 : &lv_font_montserrat_14; const int lh = lv_font_get_line_height(f), y = 62 - 2 * lh - code_up; if (!k && (text_w(a, f) > 2 * rows_half(y + lh / 2.0f - LCD_R, lh * .33f, LCD_R) || text_w(br + 1, f) > 2 * rows_half(y + 1.5f * lh - LCD_R, lh * .33f, LCD_R))) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y); return; }
    }
    lv_obj_set_width(l, 220);
    for (int k = 0; k < 2; k++) { const lv_font_t *const f = k ? &lv_font_montserrat_12 : &lv_font_montserrat_14; const int lh = lv_font_get_line_height(f), y = 62 - lh - code_up; if (text_w(t, f) > 2 * rows_half(y + lh / 2.0f - LCD_R, lh * .33f, LCD_R)) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y); return; }
    lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 33 - code_up);
}
static lv_obj_t *button(lv_obj_t *parent, const char *t, lv_event_cb_t cb, lv_event_code_t when, bool inverted) {
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, 210, 52);
    lv_obj_set_style_radius(b, 26, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_bg_color(b, inverted ? NAVY : LIGHT, 0);
    lv_obj_set_style_border_color(b, LIGHT, 0);
    lv_obj_set_style_border_width(b, inverted ? 2 : 0, 0);
    lv_obj_add_event_cb(b, cb, when, NULL);
    lv_obj_t *l = lv_label_create(b);
    lv_obj_set_style_text_color(l, inverted ? LIGHT : NAVY, 0);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
    lv_label_set_text(l, t);
    lv_obj_center(l);
    return b;
}
/* The main action: the bottom of the circle below top (light, or quiet dark for Cancel and Done). */
/* The main action: a dome rising from the bottom of the circle, its top at top. It is the top of a large
   circle centred below the screen, so it bulges up in the middle and curves down to the round edge; only
   touches inside the dome press it. */
/* The arc: Back, at the bottom of every screen, and what it says: the two
   small eyes for Home or the page's name for any other (shared/menu.js bottom_arc.pages), never the word Back. It is in that page's own colours, or in its
   pair turned round where it would not show on this screen. The web app does the same. */
static uint32_t code_bg, code_ink; static bool code_on;     /* see code_page() */
static float mm_hold; static const char *mm_drop_word;       /* how far a coin that is held brings the arc up, and what the arc says then */
static arc_to arc_said;                                     /* the last one asked for: the walk test holds it against the screen Back opens */
static arc_to arc_leads(lv_event_cb_t back, lv_color_t own);  /* at the end of this file, where every screen is known; own: the colour of the screen the arc is on */
static bool alike(lv_color_t a, lv_color_t b) { const int r = a.red - b.red, g = a.green - b.green, u = a.blue - b.blue; return r * r + g * g + u * u < STY_DOME_ALIKE * STY_DOME_ALIKE; }
static void dot(lv_obj_t *p, float x, float y, float r, lv_color_t c) {
    lv_obj_t *o = lv_obj_create(p); lv_obj_remove_style_all(o); const int d = (int)lrintf(2 * r); lv_obj_set_size(o, d, d); lv_obj_set_pos(o, (int)lrintf(x - r), (int)lrintf(y - r));
    lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(o, c, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
}
#define ARC_ROOM_PAD 128                                    /* and between the arrows of a pad */
#define ARC_ROOM 158                                        /* how wide the arc shows at the bottom at its words' height, less a little air */
static void dome_colours(lv_obj_t *b, const arc_to *to) { lv_obj_set_style_bg_color(b, to->bg, 0); lv_obj_set_style_bg_color(b, lv_color_mix(to->bg, to->ink, 200), LV_STATE_PRESSED); }
static void arc_shade(lv_event_t *e) {                      /* its rounded edge, and a side circle's, inside the screen: at the rim it hides the glass's own */
    lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565 || flat || !set_dome) return;
    dome_rim q; dome_rim_set(&q, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, (a.x2 - a.x1 + 1) / 2.0f, dome_look(lv_color_to_u32(lv_obj_get_style_bg_color(lv_event_get_target(e), 0)) & 0xFFFFFF), set_dome, 1); const int w = l->draw_buf->header.stride / 2;
    for (int y = c->y1; y <= c->y2; y++) dome_rim_row(&q, (uint16_t *)l->draw_buf->data + (y - b->y1) * w - b->x1, c->x1, c->x2, y);
}
static void arc_arrows(lv_event_t *e) {                     /* the pad's, on it */
    lv_obj_t *o = lv_event_get_target(e); if (!pad_up() || o != arc.o || aw.opa <= 0) return; lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    lv_area_t a; lv_obj_get_coords(o, &a); float x, y, opa[4]; arc_mid(0, &x, &y); for (int k = 0; k < 4; k++) opa[k] = aw.dim[k] * aw.opa; const float out = (a.y1 - lrintf(y - DOME_R)) / LCD_F; if (out > .1f) return;
    pad_rows((uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * (l->draw_buf->header.stride / 2) + (LV_MAX(0, c->x1) - b->x1), l->draw_buf->header.stride / 2, LV_MAX(0, c->x1), c->y1, LV_MIN(2 * LCD_R - 1, c->x2), c->y2, lv_color_to_u32(arc.to.ink) & 0xFFFFFF, arc_top + out, opa);
}
static void eyes_on(void);
static void arc_word_put(void) {                            /* in the middle of what shows of the arc, however tall it is now */
    if (!arc.word) return; float x, y; arc_mid(0, &x, &y); arc.at.x = LCD_R; arc.at.y = LCD_R + (1 + arc_top) / 2 * LCD_R;
    lv_obj_set_pos(arc.word, (int)lrintf(arc.at.x - (x - DOME_R) - arc.at.w / 2), (int)lrintf(arc.at.y - (y - DOME_R) - arc.at.h / 2));
}
/* The way back is his smile, on every screen: the bottom arc is the circle you came from, and his smile lies on it, in place of that screen's name. The name of the screen you
   are on stands at its top. A word is there only where the arc does something of its own, or a coin is held over it. As arcSmile() in js/circle.js */
typedef struct { float x, y, w, deep, open, line; } smile_is; static smile_is smi_now(void);   /* px: its lowest point, half its width, how deep, how far open, how thick */
static void smile_draw(lv_event_t *e, smile_is q, lv_color_t ink, lv_color_t page); static bool smile_pic(smile_is q, lv_color_t ink, lv_color_t page); static void smile_row(lv_event_t *e);
static void arc_smile_ev(lv_event_t *e) {
    if (!arc.o || lv_event_get_target(e) != arc.smile) return; lv_area_t a; lv_obj_get_coords(arc.o, &a); const float x = (a.x1 + a.x2 + 1) / 2.0f, y = (a.y1 + a.y2 + 1) / 2.0f; const smile_is q = smi_now(); if (smi.away) return;
    if (smi_up() <= .002f) { smile_draw(e, q, arc.to.ink, arc.to.bg); return; }
    lv_layer_t *const l = lv_event_get_layer(e); const lv_area_t c = l->_clip_area, all = c; if (q.y + q.open + q.line < a.y1 || !smile_pic(q, arc.to.ink, arc.to.bg)) return;   /* on its way over the arc's edge: only what is on it is in its ink, the rest is on the page (smi_draw) */
    for (int r = LV_MAX(c.y1, a.y1); r <= c.y2; r++) { const float d = r + .5f - y, w = d * d < DOME_R * DOME_R ? sqrtf(DOME_R * DOME_R - d * d) : 0; l->_clip_area = (lv_area_t){ LV_MAX(all.x1, (int)ceilf(x - w)), r, LV_MIN(all.x2, (int)floorf(x + w) - 1), r }; if (l->_clip_area.x1 <= l->_clip_area.x2) smile_row(e); }
    l->_clip_area = all;
}
static void arc_word_shows(void) {                          /* the word or the smile */
    const bool says = (arc.own && !smiles(arc.scr)) || (mm_drop_word && mm_hold > .5f); if (arc.word) lv_obj_update_flag(arc.word, LV_OBJ_FLAG_HIDDEN, !says); if (arc.smile) lv_obj_update_flag(arc.smile, LV_OBJ_FLAG_HIDDEN, says);
}
static void arc_place_words(void) {                         /* its words on it, in the middle of what shows of it; a long name in smaller letters, then on two lines, never in a bigger arc */
    if (arc.word) lv_obj_delete(arc.word); arc.word = NULL; arc.at.text[0] = 0; const bool pad = pad_up(); const int room = pad ? ARC_ROOM_PAD : ARC_ROOM;
    {
        static const lv_font_t *const step[] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; snprintf(arc.at.text, sizeof arc.at.text, "%s", arc.to.name);
        for (int k = pad ? 1 : 0; k < 3; k++) { arc.at.font = step[k]; words_size(&arc.at); if (arc.at.w <= room) break; }
        if (arc.at.w > room && !pad) { static EXT_RAM_BSS_ATTR char way[24][64]; const int n = words_breaks(arc.to.name, way, 24); words_t t = arc.at; for (int i = 1; i < n; i++) { memcpy(t.text, way[i], sizeof way[i]); words_size(&t); if (t.h < 40 && t.w < arc.at.w) arc.at = t; } }
    }
    lv_obj_t *l = arc.word = lv_label_create(arc.o); lv_label_set_text(l, arc.at.text); lv_obj_set_style_text_font(l, arc.at.font, 0); lv_obj_set_style_text_color(l, arc.to.ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); arc_word_put();
    if ((!arc.own || smiles(arc.scr)) && !arc.smile) {
        #define SMILE_W 176
        lv_obj_t *o = arc.smile = lv_obj_create(arc.o); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, SMILE_W, (int)((1 - STY_ARC_TOP) * LCD_R) + 2);
        lv_obj_set_pos(o, (int)DOME_R - SMILE_W / 2, 0); lv_obj_add_event_cb(o, arc_smile_ev, LV_EVENT_DRAW_MAIN, NULL);
    } else if (arc.own && !smiles(arc.scr) && arc.smile) { lv_obj_delete(arc.smile); arc.smile = NULL; }
    arc_word_shows();
}
#define MARK_R 70                                  /* the middle of the mark's ring line */
#define MARK_Y LCD_R                               /* the mark's centre: the centre of the screen */
#define BALL 26                                    /* the ball: wider than the line, so it shows equally inside and out */
static lv_obj_t *last_pill;
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);   /* Back: the bottom arc, on any screen */
/* Pick: two round buttons 100 across, wholly on the screen, 8 pixels in
   from its edge and 8 pixels apart. The quiet one on the left, the main one on the right. */
#define ROUND_RESTS LV_OBJ_FLAG_USER_1                  /* a round button that rests on the bottom arc when the screen has one */
#define RB_R 64                                    /* Much bigger, the pair fills the bottom half */
#define RB_GAP 8
#define RB_EDGE 8
/* Every round button drops in like the marbles: from above the screen to its place, with a bounce,
   the main one a moment after the other. */
static void drop_y_cb(void *o, int32_t v) { lv_obj_set_y(o, v); }
static void drop_in(lv_obj_t *b, int y, int delay) {
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b); lv_anim_set_exec_cb(&a, drop_y_cb);
    lv_anim_set_values(&a, -lv_obj_get_height(b) - 10, y); lv_anim_set_duration(&a, 520); lv_anim_set_delay(&a, delay);
    lv_anim_set_path_cb(&a, lv_anim_path_bounce);
    lv_obj_set_y(b, -lv_obj_get_height(b) - 10); lv_anim_start(&a);
}
/* Where a circle of radius r comes to rest over the bottom arc: in its corner, against the rim, as the web app's roll there */
#define CORNER_AIR 2
static void arc_corner(int r, bool right, int *cx, int *cy) {
    const float Y = DOME_TOP - LCD_R + DOME_R, a = LCD_R - r - CORNER_AIR, b = DOME_R + r + CORNER_AIR, y = (a * a - b * b + Y * Y) / (2 * Y), x = sqrtf(LV_MAX(0.0f, a * a - y * y)); *cx = LCD_R + (int)lrintf(right ? x : -x); *cy = LCD_R + (int)lrintf(y);
}
/* A name in a round button: the biggest letters that leave every row clear of its edge */
static float name_in(words_t *q, const char *name, const lv_font_t *f, float r);
static void round_words(lv_obj_t *l, int r) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; char t[64]; snprintf(t, sizeof t, "%s", lv_label_get_text(l)); for (char *q = t; *q; q++) if (*q == '\n') *q = ' ';
    words_t q = { 0 }; int k = strlen(t) > 12 || r < 56 ? 1 : 0; while (k < 5 && name_in(&q, t, step[k], r) > r) k++; lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_width(l, LV_SIZE_CONTENT);
}
static void round_choice(lv_obj_t *b, bool right, bool quiet) {
    /* sized by importance: the main choice (right) bigger than the quiet one, both inside the rim, 8 px apart */
    int r = right ? RB_R + 6 : RB_R - 8, ro = right ? RB_R - 8 : RB_R + 6;
    float half_w = (r + ro + RB_GAP) / 2.0f, D = LCD_R - r - RB_EDGE;
    float off = right ? half_w + (r - ro) / 2.0f : -(half_w + (r - ro) / 2.0f);
    float cx = LCD_R + off, cy = LCD_R + sqrtf(LV_MAX(0.0f, D * D - off * off));
    lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_ADV_HITTEST | ROUND_RESTS);
    lv_obj_set_size(b, 2 * r, 2 * r);
    lv_obj_align(b, LV_ALIGN_TOP_LEFT, (int)lrintf(cx - r), (int)lrintf(cy - r));
    drop_in(b, (int)lrintf(cy - r), right ? 140 : 0);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_shadow_width(b, 0, 0); lv_obj_set_style_border_width(b, 0, 0); lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_set_style_bg_color(b, quiet ? QUIET : LIGHT, 0);
    lv_obj_set_style_bg_color(b, quiet ? lv_color_mix(LIGHT, NAVY, 68) : lv_color_mix(LIGHT, NAVY, 200), LV_STATE_PRESSED);
    lv_obj_t *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_text_color(l, quiet ? LIGHT : NAVY, 0);
    round_words(l, r - 1);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(l);
}
static lv_obj_t *act_base(lv_obj_t *s, int r, lv_event_cb_t cb, lv_event_code_t when, bool quiet) {   /* what the arc and the round main button share */
    lv_obj_t *b = lv_button_create(s);
    lv_obj_set_size(b, 2 * r, 2 * r);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_ADV_HITTEST | LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_border_width(b, 0, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_set_style_bg_color(b, quiet ? QUIET : LIGHT, 0);
    lv_obj_set_style_bg_color(b, quiet ? lv_color_mix(LIGHT, NAVY, 68) : lv_color_mix(LIGHT, NAVY, 200), LV_STATE_PRESSED);
    if (cb) lv_obj_add_event_cb(b, cb, when, NULL);
    return b;
}
/* The arc of a screen. Its place is shared/styles.js bottom_arc, so no caller says where it is.
   quiet: the dark one, for the light disc round a full-size code. */
static void pull_ev(lv_event_t *e); static bool pull_was; static lv_obj_t *pull_o;   /* the finger pulls the next screen in: further down. pull_was: it did, so its press is no tap */
static void came_note(lv_event_t *e);
static void arc_gone(lv_event_t *e) { if (lv_event_get_target(e) == arc.scr) { arc.o = arc.word = arc.scr = arc.smile = NULL; } }
static const lv_event_code_t pull_when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
static void pull_on(lv_obj_t *s) { lv_obj_remove_event_cb(s, pull_ev); lv_obj_add_flag(s, LV_OBJ_FLAG_PRESS_LOCK); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(s, pull_ev, pull_when[i], NULL); }   /* the page itself: a drag that starts beside everything */
static lv_obj_t *arc_make(lv_obj_t *s, lv_event_cb_t cb, bool quiet) {
    arc_top = dome_top == STY_PAD_TOP_PX ? STY_PAD_TOP : STY_ARC_TOP;
    lv_obj_t *b = act_base(s, DOME_R, cb, LV_EVENT_CLICKED, quiet);
    arc.o = b; arc.scr = s; arc.word = arc.smile = NULL; arc.cb = cb; arc.own = false; arc.item = -1; arc.same = cb && cb == arc_up_cb;
    if (!smi.o || smi.scr != s) smi.x = smi.v = smi.m = smi.mv = 0; smi.held = false; arc.to = arc_leads(cb, quiet ? LIGHT : lv_obj_get_style_bg_color(s, 0)); dome_colours(b, &arc.to); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, arc_arrows, LV_EVENT_DRAW_MAIN, NULL);
    arc_place_words(); arc_out(arc.same ? 0 : ARC_HIDDEN);
    lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    lv_obj_add_event_cb(s, arc_gone, LV_EVENT_DELETE, NULL);
    pull_on(s); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(b, pull_ev, pull_when[i], NULL);
    return b;
}
/* The arc as something the screen does, with its own words and colours. back: where the screen's way back leads, for the circle that has it now, or NULL */
static lv_obj_t *arc_action(lv_obj_t *s, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t back) {
    lv_obj_t *b = arc_make(s, back, false); lv_obj_remove_event_cb(b, back); lv_obj_remove_event_cb(b, came_note); for (int i = 0; i < 4; i++) lv_obj_remove_event_cb(b, pull_ev);
    arc.own = true; arc.to = (arc_to){ word, bg, ink }; dome_colours(b, &arc.to); arc_place_words(); arc.same = false; arc_out(ARC_HIDDEN); return b;
}
/* A circle that peeks in at the left or the right edge, beside a page's own things (shared/styles.js side): on the right the next step, on the
   left the way out where the arc is something else. It is a circle of the map in every way: its size, its rounded edge, the way its screen comes out of it.
   small: beside a code that fills the glass, clear of its corners; at: how far down its middle is */
static lv_obj_t *side_circle(lv_obj_t *s, bool left, bool small, float at, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t cb) {
    const float R = STY_SIDE_R * LCD_R, in = (small ? STY_SIDE_SMALL : STY_SIDE_PEEK) * LCD_R, D = LCD_R - in + R, up = at * LCD_R, out = sqrtf(D * D - up * up), x = LCD_R + (left ? -out : out), y = LCD_R + up; const float ux = (x - LCD_R) / D, uy = up / D, mid = LCD_R - in / 2 - 2; const int r = (int)lrintf(R);
    lv_obj_t *b = act_base(s, r, cb, LV_EVENT_CLICKED, false); const arc_to to = { word, bg, ink }; dome_colours(b, &to); lv_obj_set_pos(b, (int)lrintf(x) - r, (int)lrintf(y) - r);
    lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    static const lv_font_t *const step[] = { &lv_font_montserrat_14, &lv_font_montserrat_12 }; words_t q; words_in(&q, word, step, 2, x, y, R, LCD_R + ux * mid, LCD_R + uy * mid, in / 2, true);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(l, (int)lrintf(q.x - q.w / 2 - x) + r, (int)lrintf(q.y - q.h / 2 - y) + r); return b;
}
static lv_obj_t *side_back;                                 /* the one that is the way back, where the arc is something else */
static void side_back_gone(lv_event_t *e) { if (lv_event_get_target(e) == side_back) side_back = NULL; }
static void side_out(lv_obj_t *s, const char *word, lv_event_cb_t cb) { const arc_to a = arc_leads(cb, lv_obj_get_style_bg_color(s, 0)); side_back = side_circle(s, true, false, STY_SIDE_Y, word, a.bg, a.ink, cb); lv_obj_add_event_cb(side_back, side_back_gone, LV_EVENT_DELETE, NULL); }
static lv_obj_t *side_next(lv_obj_t *s, const char *word, lv_event_cb_t go, bool quiet) { return side_circle(s, false, quiet, STY_SIDE_Y, word, quiet ? NAVY : LIGHT, quiet ? LIGHT : NAVY, go); }   /* quiet: on the light disc round a code */
/* A screen's one main choice: a round marble at the bottom, which add_back() then rests on the arc. */
static lv_obj_t *round_main(lv_obj_t *s, const char *t, lv_event_cb_t cb, lv_event_code_t when) {
    lv_obj_t *b = act_base(s, 66, cb, when, false);
    lv_obj_add_flag(b, ROUND_RESTS);
    lv_obj_set_pos(b, LCD_R - 66, 2 * LCD_R - 10 - 132);
    drop_in(b, 2 * LCD_R - 10 - 132, 60);
    lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_VER, 0);
    lv_obj_t *l = lv_label_create(b);
    lv_label_set_text(l, t);
    lv_obj_set_style_text_color(l, NAVY, 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    round_words(l, 65);
    lv_obj_center(l);
    if (last_pill && lv_obj_is_valid(last_pill) && lv_obj_get_parent(last_pill) == s) {   /* two choices: two round buttons */
        round_choice(last_pill, false, true);
        round_choice(b, true, false);
        last_pill = NULL;
    }
    return b;
}
/* A second choice: an outlined pill just above the bottom action. */
static lv_obj_t *pill(lv_obj_t *s, const char *t, lv_event_cb_t cb, lv_event_code_t when) {
    lv_obj_t *b = button(s, t, cb, when, true);
    lv_obj_set_size(b, 168, 42);
    lv_obj_set_style_radius(b, 21, 0);
    lv_obj_set_style_text_font(lv_obj_get_child(b, 0), &lv_font_montserrat_16, 0);
    lv_obj_align(b, LV_ALIGN_TOP_MID, 0, PILL_Y);
    {   /* round, like every button now; on its own it sits at the bottom, and a round_main() after it
           makes the two of them a pair of round buttons */
        lv_obj_set_size(b, 120, 120); lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
        lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_ADV_HITTEST);
        lv_obj_align(b, LV_ALIGN_TOP_LEFT, LCD_R - 60, 2 * LCD_R - 10 - 120);
        lv_obj_set_style_border_width(b, 0, 0); lv_obj_set_style_bg_color(b, QUIET, 0);
        lv_obj_t *l = lv_obj_get_child(b, 0);
        lv_obj_set_width(l, 100); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(l, LIGHT, 0);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0); lv_obj_center(l);
    }
    last_pill = b;
    return b;
}
/* ---------------- the progress bar ----------------
   The app's own, as while a poem's strength is worked out: a round-ended bar with a few words under it (shared/styles.js meter). Everything on the puck that
   shows how far something is uses this one. */
static lv_obj_t *meter(lv_obj_t *parent) {
    lv_obj_t *a = lv_bar_create(parent); lv_obj_remove_style_all(a); lv_obj_set_size(a, STY_METER_W, STY_METER_H); lv_bar_set_range(a, 0, 1000);
    const lv_color_t ink = lv_obj_get_style_text_color(parent, 0);
    for (int k = 0; k < 2; k++) { const lv_part_t p = k ? LV_PART_INDICATOR : LV_PART_MAIN; lv_obj_set_style_radius(a, LV_RADIUS_CIRCLE, p); lv_obj_set_style_bg_color(a, ink, p); lv_obj_set_style_bg_opa(a, k ? LV_OPA_COVER : (lv_opa_t)(255 * STY_METER_TRACK), p); }
    lv_obj_set_style_anim_duration(a, STY_METER_MS, 0); return a;
}
static void meter_at(lv_obj_t *a, float part) { if (a) lv_bar_set_value(a, (int)(1000 * LV_CLAMP(0.0f, part, 1.0f)), part > 0 ? LV_ANIM_ON : LV_ANIM_OFF); }   /* 0 to 1 */
static lv_obj_t *meter_words(lv_obj_t *parent, const char *t) { return text(parent, t, &lv_font_montserrat_12, 200); }
/* A page's title that makes room for the bar while something is held: letting go early brings the title back. */
static struct { lv_obj_t *box, *title, *bar, *l; } held;
static void held_gone(lv_event_t *e) { if (lv_event_get_target(e) == held.box) held.box = NULL; }
static void held_title(lv_obj_t *c, const char *t, const lv_font_t *f) {
    lv_obj_t *b = held.box = lv_obj_create(c); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE);
    held.title = text(b, t, f, 240); lv_obj_update_layout(held.title); const int h = LV_MAX(lv_obj_get_height(held.title), STY_METER_H + STY_METER_GAP + 15); lv_obj_set_size(b, 240, h); lv_obj_center(held.title);
    held.bar = meter(b); lv_obj_align(held.bar, LV_ALIGN_TOP_MID, 0, (h - STY_METER_H - STY_METER_GAP - 15) / 2); held.l = meter_words(b, ""); lv_obj_align_to(held.l, held.bar, LV_ALIGN_OUT_BOTTOM_MID, 0, STY_METER_GAP);
    lv_obj_add_flag(held.bar, LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(held.l, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(b, held_gone, LV_EVENT_DELETE, NULL);
}
static void held_at(float part, const char *words) {         /* below 0: not held */
    if (!held.box) return;
    const bool on = part >= 0; lv_obj_update_flag(held.title, LV_OBJ_FLAG_HIDDEN, on); lv_obj_update_flag(held.bar, LV_OBJ_FLAG_HIDDEN, !on); lv_obj_update_flag(held.l, LV_OBJ_FLAG_HIDDEN, !on);
    if (on) { lv_bar_set_value(held.bar, (int)(1000 * LV_MIN(1.0f, part)), LV_ANIM_OFF); if (!says_now(held.l, words)) lv_label_set_text(held.l, words); lv_obj_scroll_to_y(lv_obj_get_parent(held.box), 0, LV_ANIM_ON); }
}

/* A page with a full-size code is in the base pair from edge to edge, as its code is (the sun: the page kept the colours of the marble that opened it, and only the code and its disc were in the base pair). Called round the building of such a page; the screens before and after keep theirs. */
static void code_page(void) { code_bg = scr_bg; code_ink = scr_ink; code_on = true; scr_bg = pal_c[0][1]; scr_ink = pal_c[0][0]; }
static void code_page_end(void) { scr_bg = code_bg; scr_ink = code_ink; code_on = false; }
/* Screen light: a short arc on the left edge of the circle (slide up for brighter), on every screen
   that shows a QR code, since a bright screen can wash the code out for a phone camera. Kept across restarts. */
static void bright_sun(lv_obj_t *a);
static void bright_ev(lv_event_t *e) {
    lv_obj_t *a = lv_event_get_target(e);
    lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_HIT_TEST) {                          /* only the left edge takes a touch */
        lv_hit_test_info_t *hi = lv_event_get_hit_test_info(e);
        int dx = hi->point->x - 180, dy = hi->point->y - 180, d2 = dx * dx + dy * dy;
        hi->res = hi->point->x < 80 && d2 > 130 * 130 && d2 < 182 * 182;
    } else if (c == LV_EVENT_VALUE_CHANGED) { int v = (int)lv_arc_get_value(a); if (v < 5) { v = 5; lv_arc_set_value(a, v); } display_backlight(v); bright_sun(a); }
    else if (c == LV_EVENT_RELEASED) setting_save_brightness((int)lv_arc_get_value(a));
}
static bool bright_dark;                                  /* the bar sits on navy, not on the light disc */
static void bright_sun(lv_obj_t *a) {                     /* put the sun just inside the end of the lit part */
    lv_obj_t *sun = lv_obj_get_user_data(a); if (!sun) return;
    float an = (150 + 60 * lv_arc_get_value(a) / 100.0f) * 0.0174533f;
    lv_obj_set_pos(sun, LCD_R + (int)lrintf(cosf(an) * 161) - 13, LCD_R + (int)lrintf(sinf(an) * 161) - 13);   /* on the bar, as its knob */
}
static lv_obj_t *bright_arc(lv_obj_t *s) {
    lv_obj_t *a = lv_arc_create(s);
    lv_obj_set_size(a, 330, 330); lv_obj_center(a);
    lv_arc_set_rotation(a, 0);
    lv_arc_set_bg_angles(a, 150, 210);                    /* the left edge, from lower to upper */
    lv_arc_set_range(a, 0, 100);                          /* 0 to 100 along the arc, so 50 is its middle; 5 is the least */
    lv_arc_set_value(a, setting_brightness());
    lv_obj_add_flag(a, LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_set_style_arc_color(a, (bright_dark ? QUIET : lv_color_mix(NAVY, LIGHT, 50)), LV_PART_MAIN);   /* a clear track, */
    lv_obj_set_style_arc_color(a, bright_dark ? LIGHT : NAVY, LV_PART_INDICATOR);   /* the lit part solid, no thin edges */
    lv_obj_set_style_arc_width(a, 8, LV_PART_MAIN);
    lv_obj_set_style_arc_width(a, 8, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(a, NAVY, LV_PART_KNOB);
    lv_obj_set_style_pad_all(a, 5, LV_PART_KNOB);
    lv_obj_add_event_cb(a, bright_ev, LV_EVENT_ALL, NULL);
    {   /* the sun is the bar's knob: it sits at the end of the lit part and moves with it */
        static lv_point_precise_t ray[8][2];
        lv_obj_set_style_bg_opa(a, LV_OPA_TRANSP, LV_PART_KNOB); lv_obj_set_style_shadow_width(a, 0, LV_PART_KNOB);
        lv_obj_t *sun = lv_obj_create(s);
        lv_obj_remove_style_all(sun);
        lv_obj_set_size(sun, 26, 26);
        lv_obj_set_style_radius(sun, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(sun, bright_dark ? NAVY : LIGHT, 0); lv_obj_set_style_bg_opa(sun, LV_OPA_COVER, 0);
        lv_obj_remove_flag(sun, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_t *dot = lv_obj_create(sun);
        lv_obj_set_size(dot, 10, 10); lv_obj_set_pos(dot, 8, 8);
        lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(dot, bright_dark ? LIGHT : NAVY, 0); lv_obj_set_style_border_width(dot, 0, 0);
        lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
        for (int k = 0; k < 8; k++) {
            float r = k * 0.785398f;
            ray[k][0].x = 13 + cosf(r) * 8; ray[k][0].y = 13 + sinf(r) * 8;
            ray[k][1].x = 13 + cosf(r) * 12; ray[k][1].y = 13 + sinf(r) * 12;
            lv_obj_t *l = lv_line_create(sun);
            lv_line_set_points(l, ray[k], 2);
            lv_obj_set_style_line_color(l, bright_dark ? LIGHT : NAVY, 0); lv_obj_set_style_line_width(l, 2, 0); lv_obj_set_style_line_rounded(l, true, 0);
            lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE);
        }
        lv_obj_set_user_data(a, sun);
        bright_sun(a);
    }
    return a;
}

/* A warning: a round card in the screen's own pair inverted, painted as every marble is, just big enough for its words. */
static void note(lv_obj_t *parent, const char *t) {
    const lv_font_t *f = &lv_font_montserrat_16; int d = 130; lv_point_t q;
    for (; d < 250; d += 6) { const int w = d * 78 / 100; lv_text_get_size(&q, t, f, 0, lv_font_get_line_height(f) / 8, w, LV_TEXT_FLAG_NONE); if (q.y <= d * 58 / 100) break; }   /* the words fill the circle's own box */
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_remove_style_all(c); lv_obj_set_size(c, d, d); lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(c, LIGHT, 0);   /* the screen's pair inverted (yellow on white was unreadable) */
    lv_obj_set_style_bg_grad_color(c, lv_color_darken(LIGHT, 40), 0); lv_obj_set_style_bg_grad_dir(c, flat ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *l = text(c, t, f, d * 78 / 100);
    lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_center(l);
}
/* An address on a page of its own things: rows of the same length, in the largest letters that fit (address.c) */
static void addr_ev(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); char *a = lv_obj_get_user_data(o); if (lv_event_get_code(e) == LV_EVENT_DELETE) { lv_free(a); return; }
    lv_area_t at; lv_obj_get_coords(o, &at); address_cut c; const float room[ADDRESS_ROWS] = { STY_ADDRESS_ROOM * LCD_R, STY_ADDRESS_ROOM * LCD_R, STY_ADDRESS_ROOM * LCD_R }; address_fit(&c, a, STY_ADDRESS_ROWS, STY_ADDRESS_PX, room);
    const float line = address_line(&c); address_draw(lv_event_get_layer(e), &c, a, (at.x1 + at.x2 + 1) / 2.0f, at.y1 + line / 2, line, lv_obj_get_style_text_color(o, 0));
}
static lv_obj_t *address_rows(lv_obj_t *p, const char *a) {
    const float room[ADDRESS_ROWS] = { STY_ADDRESS_ROOM * LCD_R, STY_ADDRESS_ROOM * LCD_R, STY_ADDRESS_ROOM * LCD_R }; address_cut c; address_fit(&c, a, STY_ADDRESS_ROWS, STY_ADDRESS_PX, room);
    lv_obj_t *o = lv_obj_create(p); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, (int)(STY_ADDRESS_ROOM * LCD_R) + 8, (int)lrintf(address_line(&c) * c.rows) + 2);   /* the last row's y and g hang lower than its line */
    lv_obj_set_user_data(o, lv_strdup(a)); lv_obj_add_event_cb(o, addr_ev, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, addr_ev, LV_EVENT_DELETE, NULL); return o;
}

/* ---------------- seed ---------------- */

static bool load_seed(const char *words, const char *pass) {
    uint8_t seed[64];
    if (!seed_from_words(words, pass, seed)) return false;
    hd_from_seed(&master, seed, 64);
    ed_from_seed(&edm, seed);
    memzero(seed, sizeof seed);
    fingerprint = hd_fingerprint(&master);
    snprintf(seed_words, sizeof seed_words, "%s", words); snprintf(seed_pass, sizeof seed_pass, "%s", pass ? pass : "");
    have_seed = true;
    return true;
}

static void screen_home(void);
static void screen_new(lv_event_t *e);
static void screen_spin(lv_event_t *e);
static void screen_poem(lv_event_t *e);
static void screen_type_count(lv_event_t *e);
static void screen_set_extras(lv_event_t *e);
static void screen_set_seed(lv_event_t *e);
static void settings_back(lv_event_t *e);
static void screen_any_text(lv_event_t *e);
static void screen_create_puck(lv_event_t *e);
static void flow_after_sign(lv_event_t *e);
static void confirm_seed(char *words, const char *title);
static lv_obj_t *small_round(lv_obj_t *s, const char *t, lv_event_cb_t cb, intptr_t arg, int cx, int cy, int r);
static lv_obj_t *act_sign(lv_obj_t *s, const char *label, sign_icon icon, lv_event_cb_t cb, float x, float y, float size);
static void screen_error(const char *title, const char *msg);
static void screen_note(int mood, const char *title, const char *msg, lv_event_cb_t back);

/* ---------------- QR codes ---------------- */

#define QR_PX 254                                  /* the largest square inside the circle; text goes above and below it */
#define QR_MAXVER 15                               /* 77 modules + 2 light modules each side: 3 pixels each at QR_PX */
#define QR_MARGIN 2                                /* light modules round the code: readers need far less than 4 on a plain surround */
#define SCR (2 * LCD_R)                            /* full-screen QR canvases: the light disc fills the whole round screen */
#define QR_MAXN 12
#define QR_CAP 900
static lv_obj_t *qr_canvas, *qr_label;
static char (*qr_parts)[256];                      /* scratch for text_to_parts, which names the parts */
static char (*qr_big)[QR_CAP];                     /* what is shown: one QR code, or a few when one would be too dense */
static int qr_n, qr_i;

static uint8_t qr_tmp[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_MAXVER)], qr_mod[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_MAXVER)];
static bool qr_fits(const char *t) {
    return qrcodegen_encodeText(t, qr_tmp, qr_mod, qrcodegen_Ecc_LOW, 1, QR_MAXVER, qrcodegen_Mask_AUTO, true);
}
/* A QR code in the screen's own colours: dark blue modules on the light blue, no white square. On a
   full-screen canvas (px == SCR) the light fills the round screen and the code sits square in the middle,
   with a 2-module margin; the app's reader (zxing) reads that as well as the old 4-module white square
   (tests/host/qr_fill.py). */
static int qr_side = QR_PX;                                 /* how big the one that fills the glass came out */
/* A square's side is a whole number of the glass's own dots, or a reader would see soft edges: of the page's where the glass has as many, else of
   the smaller glass's, each one and a half of the page's (display_strips.c). So sides are given in half dots of the page. */
static int code_side(int room, int n) { return ROOMY ? 2 * (room / n) : 3 * LV_MAX(2, (room * 2 / 3 + 2) / n); }   /* for n squares in so many dots of the page */
static int code_at(int mid, int side2, int n) { const int v = (4 * mid - side2 * n) / 4; return ROOMY ? v : (v + 1) / 3 * 3; }   /* where the first one starts, for the middle of them all to be at mid */
static void squares(lv_layer_t *l, const uint8_t *mod, int x0, int y0, int side2, uint16_t ink) {
    const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int n = qrcodegen_getSize(mod), stride = l->draw_buf->header.stride / 2;
    for (int y = LV_MAX(c->y1, y0); y <= c->y2 && 2 * (y - y0) / side2 < n; y++) {
        uint16_t *px = (uint16_t *)l->draw_buf->data + (y - b->y1) * stride - b->x1; const int row = 2 * (y - y0) / side2;
        for (int m = 0; m < n; m++) if (qrcodegen_getModule(mod, m, row)) for (int x = LV_MAX(c->x1, x0 + (m * side2 + 1) / 2), last = LV_MIN(c->x2, x0 + ((m + 1) * side2 + 1) / 2 - 1); x <= last; x++) px[x] = ink;
    }
}
typedef struct { uint8_t mod[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_MAXVER)]; int n, side2, x, y; } code_t;   /* n: squares each way, 0 for none; x, y: where the first one is */
static void code_paint(lv_event_t *e) {                    /* drawn anew from its squares each time, so no picture of it is kept: that took 253 KB */
    lv_layer_t *l = lv_event_get_layer(e); const code_t *q = lv_event_get_user_data(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    lv_area_t a, o; lv_obj_get_coords(lv_event_get_target(e), &o); if (!lv_area_intersect(&a, &o, &l->_clip_area)) return;
    const uint16_t pale = lv_color_to_u16(CODE_LIGHT), dark = lv_color_to_u16(CODE_DARK);   /* QR codes in the base pair, on every screen (styles.js qr_display) */
    const int stride = l->draw_buf->header.stride / 2;
    for (int y = a.y1; y <= a.y2; y++) {
        uint16_t *px = (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * stride - l->buf_area.x1; for (int x = a.x1; x <= a.x2; x++) px[x] = pale;
    }
    if (q->n) squares(l, q->mod, o.x1 + q->x, o.y1 + q->y, q->side2, dark);
}
static const char code_tag; static bool is_code(lv_obj_t *o) { return lv_obj_get_user_data(o) == &code_tag; }
static lv_obj_t *code_make(lv_obj_t *s, code_t *q) {
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, SCR, SCR); lv_obj_set_pos(o, 0, 0);
    q->n = 0; lv_obj_set_user_data(o, (void *)&code_tag); lv_obj_add_event_cb(o, code_paint, LV_EVENT_DRAW_MAIN, q); return o;
}
static void code_says(lv_obj_t *cv, code_t *q, const char *t) {
    lv_obj_add_flag(lv_obj_get_screen(cv), CODE_FILLS); q->n = 0;
    if (qr_fits(t)) {
        const int n = qrcodegen_getSize(qr_mod), side2 = code_side(QR_PX * n / (n + 2 * QR_MARGIN), n), all = side2 * n / 2, off = code_at(SCR / 2, side2, n); qr_side = all + 2; code_up = LV_MAX(0, off + all + 4 - DOME_TOP); if (!ROOMY) code_up = (code_up + 2) / 3 * 3;
        memcpy(q->mod, qr_mod, sizeof q->mod); q->n = n; q->side2 = side2; q->x = off; q->y = off - code_up;
    }
    lv_obj_invalidate(cv);
}
static code_t qr_code; static void draw_qr(const char *t) { code_says(qr_canvas, &qr_code, t); }

/* Locked sound: a new key for each listen, shown as a QR code for the phone to scan (see core/seal.c). */
static code_t key_face;                             /* the whole round screen, like the payment QR codes */
static lv_obj_t *key_qr, *key_hint;
static bool heard_locked;
static lv_obj_t *key_code(lv_obj_t *s, int y) {
    uint8_t k[32]; char t[80];
    esp_fill_random(k, sizeof k);
    seal_set_key(k); memzero(k, sizeof k);
    seal_key_text(t, sizeof t);
    key_qr = code_make(s, &key_face); (void)y;
    code_says(key_qr, &key_face, t);
    memzero(t, sizeof t);
    return key_qr;
}

/* One QR code when the whole text fits at a size a phone reads easily; otherwise as few parts as that
   allows (CARDS:PART:<id>:<n>:<total>:<piece>, as the app's scanner joins). Returns the count, 0 if too long. */
static int qr_split(const char *whole) {
    size_t len = strlen(whole);
    if (len < QR_CAP && qr_fits(whole)) { strcpy(qr_big[0], whole); return 1; }
    if (text_to_parts(whole, 140, qr_parts, 64) < 2) return 0;
    char id[5]; memcpy(id, qr_parts[0] + 11, 4); id[4] = 0;          /* the app's id: from SHA-256 of the whole text */
    for (int n = 2; n <= QR_MAXN; n++) {
        size_t piece = (len + n - 1) / n;
        bool ok = piece + 32 < QR_CAP;
        for (int i = 0; ok && i < n; i++) {
            size_t at = i * piece, l = at >= len ? 0 : (len - at < piece ? len - at : piece);
            snprintf(qr_big[i], QR_CAP, "CARDS:PART:%s:%d:%d:%.*s", id, i + 1, n, (int)l, whole + at);
            ok = qr_fits(qr_big[i]);
        }
        if (ok) return n;
    }
    return 0;
}
/* Under the code, over the arc: one line */
static void fit_low(lv_obj_t *l) {
    const char *const t = lv_label_get_text(l); const int from = LCD_R + qr_side / 2 - code_up, y = (from + (int)((1 + STY_ARC_TOP) * LCD_R)) / 2; for (int k = 0; k < 2; k++) { const lv_font_t *const f = k ? &lv_font_montserrat_12 : &lv_font_montserrat_14; if (!k && (text_w(t, f) > 1.86f * sqrtf(LCD_R * LCD_R - (y + 6 - LCD_R) * (y + 6 - LCD_R)))) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y - lv_font_get_line_height(f) / 2); return; }
}
static lv_obj_t *low_line(lv_obj_t *s, const char *t) { lv_obj_t *l = text(s, t, &lv_font_montserrat_14, 250); lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_remove_flag(l, EVEN_ROWS); fit_low(l); return l; }
/* One line of text in the band above a full-size QR code, and a button in the band below it. */
static char qr_title[64];
static lv_obj_t *top_line(lv_obj_t *s, const char *t) {
    lv_obj_t *l = text(s, t, &lv_font_montserrat_14, 210);
    lv_obj_set_style_text_color(l, NAVY, 0);                   /* on the light disc */
    fit_top(l);
    return l;
}
static lv_obj_t *qr_low; static const char *qr_foot;
static void qr_part(void) { if (qr_n > 1 && qr_low) { lv_label_set_text_fmt(qr_low, "%d of %d%s%s", qr_i + 1, qr_n, qr_foot ? ". " : "", qr_foot ? qr_foot : ""); fit_low(qr_low); } }   /* which of its parts shows */
static void qr_tick(lv_timer_t *t) {
    qr_i = (qr_i + 1) % qr_n;
    draw_qr(qr_big[qr_i]);
    qr_part();
}
#if UPDATER
static void away_home(void); static void done_cb(lv_event_t *e) { away_home(); }   /* the updater has no Home: back to the main program */
#else
static void done_cb(lv_event_t *e) { screen_home(); }
#endif
static lv_event_cb_t qr_back = done_cb, qr_next;         /* under a full-size QR code: where Back goes, and Next when there is more to do */

static int qr_line = -1;                                   /* what he says of the next one, GD_S_ */
static void screen_qr(const char *title, const char *whole, const char *foot) {
    code_page();
    lv_obj_t *s = new_screen();
    keep_awake = true;
    if (!qr_parts) qr_parts = heap_caps_malloc(64 * 256, OUTSIDE_MEM);
    if (!qr_big) qr_big = heap_caps_malloc(QR_MAXN * QR_CAP, OUTSIDE_MEM);
    qr_n = qr_parts && qr_big ? qr_split(whole) : 0; if (!ROOMY) { heap_caps_free(qr_parts); qr_parts = NULL; }
    qr_i = 0;
    if (qr_n <= 0) { code_page_end(); qr_back = done_cb; qr_next = NULL; screen_error("Too long", "This text is too long to show as QR codes."); return; }
    snprintf(qr_title, sizeof qr_title, "%s", title);
    qr_canvas = code_make(s, &qr_code);
    qr_label = top_line(s, title);                        /* above the code, never on it */
    bright_arc(s);
    arc_make(s, qr_back, true); if (qr_next) side_next(s, "Next", qr_next, true);
    qr_back = done_cb; qr_next = NULL;
    draw_qr(qr_big[0]);
    fit_top(qr_label); qr_foot = foot; qr_low = foot || qr_n > 1 ? low_line(s, foot ? foot : "") : NULL; qr_part(); if (qr_n > 1) qr_timer = lv_timer_create(qr_tick, 800, NULL);
    guide_here(qr_line); qr_line = -1; show(s); code_page_end();
}

/* ---------------- listening ---------------- */

static void flow_ready(lv_event_t *e);
static void screen_have(lv_event_t *e);
static void screen_create_phone(lv_event_t *e);
static bool listen_from_phone;                              /* Seed by sound began under Create a wallet > On my phone */
static void screen_set_sound(lv_event_t *e);
static void cancel_listen(lv_event_t *e) {                 /* Back: one screen back, to where the listening started */
    sound_stop(); sound_partial(false); seal_forget(); test_text = NULL; key_qr = key_hint = NULL; test_clear();
    if (listen_mode == LISTEN_SEED) { if (listen_from_phone) screen_create_phone(NULL); else screen_have(NULL); }   /* back to where it began */
    else if (listen_mode == LISTEN_TEST) screen_set_sound(NULL);
    else flow_ready(NULL);
}
/* ---------------- a wave ----------------
   Every one there is, shared/styles.js wave: while a page listens, while the microphone is picked, and in the voice recorder. As bars() and fit() in js/circle-recorder.js */
static void wave_fit(const uint16_t *in, uint8_t *out, int n) {   /* how loud, 0 to 32767, as how high, 0 to 255: the loudest in view fills it */
    float top = STY_WAVE_FLOOR; for (int i = 0; i < n; i++) top = LV_MAX(top, (float)in[i]); for (int i = 0; i < n; i++) out[i] = (uint8_t)lrintf(255 * powf(in[i] / top, STY_WAVE_CURVE));
}
static void wave_bars(lv_event_t *e, const uint8_t *v, int n, float step, float y, float h, int lit) {   /* lit: how many are in full; the rest are fainter */
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = lv_obj_get_style_text_color(lv_event_get_target_obj(e), 0); d.width = LV_MAX(2, (int)lrintf(STY_WAVE_BAR * LCD_R)); d.round_start = d.round_end = 1; lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area;
    for (int i = 0; i < n; i++) {
        const float u = (i - (n - 1) / 2.0f) * step, x = LCD_R + u * LCD_R, room = sqrtf(LV_MAX(0.0f, STY_WAVE_GLASS * STY_WAVE_GLASS - u * u)) - fabsf(y), q = LV_MAX(.004f, v[i] / 255.0f * LV_MIN(h, LV_MAX(0.0f, room))) * LCD_R; if (x + d.width < c->x1 || x - d.width > c->x2) continue;
        d.opa = i < lit ? LV_OPA_COVER : (lv_opa_t)(255 * STY_REC_WHOLE_REST); d.p1.x = d.p2.x = x; d.p1.y = LCD_R + y * LCD_R - q; d.p2.y = LCD_R + y * LCD_R + q; lv_draw_line(l, &d);
    }
}
/* What the microphone hears right now, so that it is plain that Jonemo is listening: levels is asked for it, and answers how many steps there were */
#define LW_N 38
_Static_assert(LW_N == STY_WAVE_LISTEN_BARS && LW_N == STY_WAVE_MIC_BARS, "one width for both");
static struct { lv_obj_t *o; lv_timer_t *t; int (*levels)(uint16_t *, int); int steps; float step, y, h; uint8_t v[LW_N]; } lw;
static void lw_tick(lv_timer_t *t) { uint16_t q[LW_N]; const int s = lw.levels(q, LW_N); if (s == lw.steps) return; lw.steps = s; wave_fit(q, lw.v, LW_N); lv_obj_invalidate(lw.o); }
static void lw_draw(lv_event_t *e) { if (lv_event_get_target(e) == lw.o) wave_bars(e, lw.v, LW_N, lw.step, lw.y, lw.h, LW_N); }
static void lw_gone(lv_event_t *e) { if (lv_event_get_target(e) != lw.o) return; lv_timer_delete(lw.t); memset(&lw, 0, sizeof lw); }
static void live_wave(lv_obj_t *s, lv_color_t c, int (*levels)(uint16_t *, int), float step, float y, float h) {
    if (lw.t) lv_timer_delete(lw.t); lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); const int w = (int)(LW_N * step * LCD_R) + 6, high = (int)(2 * h * LCD_R) + 6;
    lv_obj_set_size(o, w, high); lv_obj_set_pos(o, LCD_R - w / 2, LCD_R + (int)(y * LCD_R) - high / 2); lv_obj_set_style_text_color(o, c, 0); lv_obj_add_event_cb(o, lw_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, lw_gone, LV_EVENT_DELETE, NULL);
    lw = (typeof(lw)){ .o = o, .levels = levels, .steps = -1, .step = step, .y = y, .h = h, .t = lv_timer_create(lw_tick, 33, NULL) };
}
static void listen_wave(lv_obj_t *s) { live_wave(s, NAVY, sound_levels, STY_WAVE_LISTEN_STEP, STY_WAVE_LISTEN_Y, STY_WAVE_LISTEN_H); }
static void listen_says(const char *t) { if (listen_status) { lv_label_set_text(listen_status, t); fit_low(listen_status); } }   /* one line, under the code */
static void listen_quiet(bool on) { if (on) guide_shut(); if (listen_status) lv_obj_update_flag(listen_status, LV_OBJ_FLAG_HIDDEN, on); if (lw.o) lv_obj_update_flag(lw.o, LV_OBJ_FLAG_HIDDEN, on); }   /* while he says it */

/* Sound test: one whole message heard. Add its text, unless it is the phone playing the last one again. */
static void test_add(char *t, int id) {
    const char *pre = "CARDS:TEST1:";                     /* CARDS:TYPE1: (live typing) is read the same way */
    char *msg = NULL;
    if (!strncasecmp(t, pre, strlen(pre)) || !strncasecmp(t, "CARDS:TYPE1:", 12)) {
        size_t el = strlen(t) - strlen(pre);
        msg = malloc(el + 1);
        int n = msg ? b32_decode(t + strlen(pre), el, (uint8_t *)msg, el) : -1;
        if (n < 0) { free(msg); msg = NULL; }
        else { msg[n] = 0; for (int i = 0; i < n; i++) if ((unsigned char)msg[i] < 32 && msg[i] != '\n') msg[i] = ' '; }
    } else {                                              /* not a test text (a payment, say): note what it was */
        const char *last = strrchr(t, ':');
        int kl = last ? (int)(last - t) : 0;
        msg = malloc(80);
        if (msg) snprintf(msg, 80, " [%.*s, %u characters] ", kl > 30 ? 30 : kl, t, (unsigned)strlen(t));
    }
    memzero(t, strlen(t)); free(t);
    if (!msg) { test_bad++; listen_says("That one was damaged, keep playing"); return; }
    if (id == test_last_id && test_last && !strcmp(msg, test_last)) { free(msg); test_show(NULL); return; }   /* a repeat */
    size_t m = strlen(msg);
    if (m >= sizeof test_acc) { free(msg); return; }
    if (test_acc_n + m >= sizeof test_acc) {              /* full: let the oldest text go */
        size_t drop = test_acc_n + m + 1 - sizeof test_acc;
        while (drop < test_acc_n && (test_acc[drop] & 0xC0) == 0x80) drop++;
        memmove(test_acc, test_acc + drop, test_acc_n - drop); test_acc_n -= drop;
    }
    memcpy(test_acc + test_acc_n, msg, m); test_acc_n += m; test_acc[test_acc_n] = 0;
    free(test_last); test_last = msg; test_last_id = id;
    test_heard++; if (sound_was_sealed) test_locked++; else test_open++;
    test_show(NULL);
    if (listen_status) {
        float secs = test_t1 > test_t0 ? (test_t1 - test_t0) / 1e6f : 0;
        char b[64];
        int l = snprintf(b, sizeof b, "%d heard, %s", test_heard, !test_open ? "locked" : !test_locked ? "unlocked" : "some unlocked");
        if (secs > 0.5f) snprintf(b + l, sizeof b - l, ", %.0f a second", m / secs);
        listen_says(b);
    }
    if (ring) { lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); if (lw.o) lv_obj_remove_flag(lw.o, LV_OBJ_FLAG_HIDDEN); }
}

/* the listening did not start: why, in its own words (1.1.343-11), so a second try isn't told to set up a microphone
   that works */
static void mic_failed(void) {
    if (sound_start_fail() == 2) screen_note(MOOD_CARE, "Not enough memory", "Jonemo could not start listening. Restart it and try again.", cancel_listen);
    else screen_note(MOOD_CARE, "No microphone", "The microphone did not start. Hold BOOT for 3 seconds to set it up again.", cancel_listen);
}
static void screen_listen(bool seed_mode) {
    listen_mode = seed_mode ? LISTEN_SEED : LISTEN_PAYMENT;
    sound_partial(false);
    test_text = NULL;
    code_page();
    lv_obj_t *s = new_screen();
    keep_awake = true;
    ring = NULL;                                           /* he shows it, once something is heard: him_says */
    key_code(s, 0);
    bright_arc(s);
    listen_status = low_line(s, MENU_CODE_LISTEN);
    listen_wave(s);
    arc_make(s, cancel_listen, true);
    guide_here(seed_mode ? GD_S_SCREEN_LISTEN_A_SEED : GD_S_SCREEN_LISTEN_A_PAYMENT); show(s); code_page_end();
    if (!sound_start(sound_q)) mic_failed();
}


/* ---------------- sound test: hear anything the phone plays and say how it went ---------------- */
/* The phone's test sends CARDS:TEST1:<base32 of the typed text's UTF-8 bytes>. A real payment sound
   (CARDS:SIGN1:...) works here too: the puck only reports its size and timing, and signs nothing. */

static void screen_sound_test(lv_event_t *e) {
    listen_mode = LISTEN_TEST; test_t0 = test_t1 = 0; test_bad = 0; test_parts = 0;
    test_clear();
    code_page();
    lv_obj_t *s = new_screen();
    keep_awake = true;
    code_page_end(); lv_obj_set_style_text_color(s, NAVY, 0); code_page(); ring = NULL;
    key_hint = NULL;
    key_code(s, 0);
    bright_arc(s);
    lv_obj_t *box = lv_obj_create(s);                     /* the text, newest line at the bottom; older lines go off the top */
    lv_obj_set_size(box, 244, 190);
    lv_obj_align(box, LV_ALIGN_CENTER, 0, 6);
    lv_obj_set_style_bg_opa(box, LV_OPA_TRANSP, 0); lv_obj_set_style_border_width(box, 0, 0);
    lv_obj_set_style_pad_all(box, 0, 0); lv_obj_set_style_radius(box, 0, 0);
    lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(box, LV_OBJ_FLAG_HIDDEN);
    test_text = text(box, "", &heb_font, 236);
    lv_obj_set_style_text_color(test_text, LIGHT, 0);
    lv_obj_align(test_text, LV_ALIGN_BOTTOM_MID, 0, 0);
    listen_status = low_line(s, MENU_CODE_SOUND_TEST);
    listen_wave(s);
    lv_obj_t *over = lv_obj_create(s); lv_obj_remove_style_all(over); lv_obj_remove_flag(over, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_size(over, STY_METER_W, STY_METER_H); lv_obj_set_pos(over, LCD_R - STY_METER_W / 2, 18); lv_obj_set_style_text_color(over, NAVY, 0); ring = meter(over); lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN);   /* in the wave's place while a message comes */
    arc_make(s, cancel_listen, true);          /* it keeps listening until this */
    guide_here(GD_S_SCREEN_SOUND_TEST); show(s); code_page_end();
    sound_partial(true);
    if (!sound_start(sound_q)) mic_failed();
}


/* ---------------- checking and signing ---------------- */

static void sign_cb(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR char out[8192]; char txid[67], err[160];
    if (!pending_text) return;
    bool ok = payment_sign(pending_text, &master, out, sizeof out, txid, err, sizeof err);
    free(pending_text); pending_text = NULL;
    if (!ok) { screen_note(MOOD_CARE, "Not signed", err, flow_ready); return; }
    him_tell("Transaction signed", MOOD_GOOD);                  /* he says it when Home opens next */
    (void)txid;
    qr_back = flow_ready; qr_next = seed_once ? flow_after_sign : NULL;   /* a kept seed: Back is Sign a payment, where Next would go too */
    qr_line = GD_S_SCREEN_QR_SIGNED; screen_qr(MENU_CODE_SIGNED, out, MENU_CODE_SIGNED_LOW);
}
static void dont_sign_cb(lv_event_t *e) { free(pending_text); pending_text = NULL; flow_ready(NULL); }

/* Hold to sign: the bar at the top fills over 1.5 seconds, clear of the finger; letting go early empties it, and nothing is signed. */
#define HOLD_MS 1500
static uint32_t hold_t0; static bool hold_full;
static void hold_tick(lv_timer_t *t) {
    if (hold_full) { lv_timer_delete(hold_timer); hold_timer = NULL; hold_full = false; sign_cb(NULL); return; }   /* it said so in the picture before this one */
    const float part = (float)lv_tick_elaps(hold_t0) / HOLD_MS; hold_full = part >= 1; held_at(part, hold_full ? "Signing" : "Keep holding");
}
static void guide_let_go(void);
static void hold_cb(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_PRESSED && !hold_timer) { hold_t0 = lv_tick_get(); hold_full = false; held_at(0, "Keep holding"); hold_timer = lv_timer_create(hold_tick, 30, NULL); }
    if ((c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) && hold_timer && !hold_full) {
        lv_timer_delete(hold_timer); hold_timer = NULL; held_at(-1, NULL); guide_let_go();
    }
}

static void screen_check(const pay_summary *p) {
    lv_obj_t *s = new_screen(), *c = body_with(s, DOME_TOP - 2, MOOD_CARE);   /* the amount and the whole address in sight: Hold to sign is on the arc, not over them */ lv_obj_set_style_pad_row(c, 3, 0);
    char a[64], b[160];
    held_title(c, "Check before you sign", &lv_font_montserrat_20);
    const coin_info *coin = p->coin; const bool eth = coin->kind == KIND_ACCOUNT;   /* what is wrong with it comes first, and all that decides is in view */
    if (!heard_locked) text(c, MENU_CHECK_OPEN, &lv_font_montserrat_14, 260);
    if (!eth && p->warn_big_fee) text(c, MENU_CHECK_BIG_FEE, &lv_font_montserrat_14, 260);
    if (!eth && p->warn_all_change) text(c, MENU_CHECK_ALL_BACK, &lv_font_montserrat_14, 260);
    if (!eth && p->warn_unknown_output) text(c, MENU_CHECK_UNKNOWN, &lv_font_montserrat_14, 260);
    if (eth) {
        snprintf(b, sizeof b, "%s ETH", p->eth_value); text(c, b, &lv_font_montserrat_28, 260);
        snprintf(b, sizeof b, "Fee at most %s ETH", p->eth_fee_max); text(c, b, &lv_font_montserrat_14, 260);
        snprintf(b, sizeof b, "From your address %u to", (unsigned)p->eth_index + 1); text(c, b, &lv_font_montserrat_14, 230); address_rows(c, p->eth_to);
    } else {
        for (int i = 0; i < p->n_sends; i++) {
            format_units(p->sends[i].amount, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "%s %s", a, coin->unit); text(c, b, &lv_font_montserrat_28, 260);
            if (p->n_sends == 1) { format_units(p->fee, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "Fee %s %s", a, coin->unit); text(c, b, &lv_font_montserrat_14, 260); }
            text(c, "To", &lv_font_montserrat_14, 220); address_rows(c, p->sends[i].address);
        }
        if (p->n_sends != 1) { format_units(p->fee, coin->decimals, a, sizeof a); snprintf(b, sizeof b, "Fee %s %s", a, coin->unit); text(c, b, &lv_font_montserrat_14, 240); }
    }
    lv_obj_t *h = arc_action(s, "Hold to sign", LIGHT, NAVY, dont_sign_cb); static const lv_event_code_t when[3] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 3; i++) lv_obj_add_event_cb(h, hold_cb, when[i], NULL);   /* a short tap signs nothing: only holding counts */
    lv_obj_add_flag(h, LV_OBJ_FLAG_PRESS_LOCK); lv_obj_remove_flag(h, LV_OBJ_FLAG_PRESS_LOCK);
    side_out(s, "Don't sign", dont_sign_cb);                 /* there is always a way to refuse */
    guide_here(GD_S_SCREEN_CHECK); show(s);
}

/* ---------------- seed by sound ---------------- */

static void flow_watch_ask(void);
/* The seed waiting in pending_text ("words" or "words\npassphrase"): keep it inside the puck, or only in memory.
   Nothing goes on the SD card here: that is only ever Export to the SD card, which the user starts. */
static void take_seed(bool keep) {
    if (!pending_text) return;
    char *nl = strchr(pending_text, '\n');
    const char *pass = "";
    if (nl) { *nl = 0; pass = nl + 1; }
    bool ok = load_seed(pending_text, pass) && (!keep || puck_seed_save(pending_text, pass));
    memzero(pending_text, strlen(pending_text) + (nl ? strlen(pass) + 1 : 0));
    free(pending_text); pending_text = NULL;
    if (!ok) { screen_error(keep ? "Not saved" : "Not a seed", keep ? "The seed could not be kept inside Jonemo. It is in memory for now." : "Those words are not a valid BIP-39 seed."); return; }
    seed_once = !keep; him_tell("Wallet ready", MOOD_GOOD);
    flow_watch_ask();
}
static void save_heard_seed(lv_event_t *e) { take_seed(true); }
static void use_seed_once(lv_event_t *e) { take_seed(false); }

static bool seed_made;                                      /* the seed on the screen was made on the puck, not brought */
static void screen_create_puck(lv_event_t *e);
static void seed_drop(lv_event_t *e) {
    if (pending_text) { memzero(pending_text, strlen(pending_text)); free(pending_text); pending_text = NULL; }
    if (seed_made) screen_create_puck(NULL); else screen_have(NULL);   /* one screen back: where a seed is made, or brought */
}
/* words: malloc'd "words" or "words\npassphrase", already checked. Shows the fingerprint, then saves on a tap. */
static void confirm_seed(char *words, const char *title) {
    char w[300] = { 0 }; const char *pass = "";
    char *nl = strchr(words, '\n');
    if (nl) { *nl = 0; pass = nl + 1; }
    snprintf(w, sizeof w, "%s", words);
    uint8_t seed[64];
    bool ok = seed_from_words(w, pass, seed);
    memzero(w, sizeof w);
    if (nl) *nl = '\n';
    if (!ok) { memzero(words, strlen(words)); free(words); screen_error("Not a seed", "Those words are not a valid BIP-39 seed."); return; }
    hd_node m; hd_from_seed(&m, seed, 64); memzero(seed, 64);
    uint32_t fp = hd_fingerprint(&m); hd_wipe(&m);
    pending_text = words;
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_GOOD);
    char b[120];
    text(c, title, &lv_font_montserrat_28, 240);
    /* No Keep or Use once choice here. The seed starts in memory only, wiped at the end; Keep on the puck
       is offered later, in Settings > Seed and card. A seed made here has no paper yet, so the fingerprint goes on it. */
    bool made = seed_made = !strcmp(title, "New seed") || !strcmp(title, "Poem seed");
    snprintf(b, sizeof b, "%08X", (unsigned)fp);           /* Much bigger, much shorter */
    text(c, b, &lv_font_montserrat_40, 260);
    text(c, made ? "Write it by your words" : "Check it on your paper", &lv_font_montserrat_20, 270);
    /* Kept on the puck by default, so a seed is not lost by unplugging after money was sent to it.
       Settings > Seed and card > Forget on restart makes it memory only. */
    bool forget = setting_int("forget", 0);
    if (forget) text(c, "Never saved", &lv_font_montserrat_16, 220);   /* kept is the usual: no words for it */
    add_back(s, seed_drop); side_next(s, "Next", forget ? use_seed_once : save_heard_seed, false);   /* Back drops the seed, nothing kept */
    guide_here(GD_S_SCREEN_WORDS_ITS_NUMBER); show(s);
}

static void heard(char *t) {
    key_qr = key_hint = NULL;
    heard_locked = sound_was_sealed;
    seal_forget();
    if (listen_mode == LISTEN_TEST) { test_add(t, -1); return; }
    if (listen_mode == LISTEN_PAYMENT) {
        if (strncasecmp(t, "CARDS:SIGN1:", 12)) { free(t); screen_note(MOOD_HUH, "Not a transaction", "That sound wasn't a transaction to sign.", cancel_listen); return; }
        static pay_summary p; char err[160];
        if (!payment_read(t, &master, &p, err, sizeof err)) { free(t); screen_note(MOOD_CARE, "Can't sign this", err, cancel_listen); return; }
        pending_text = t;
        screen_check(&p);
        return;
    }
    /* CARDS:SEED1:BIP39:<words, optional newline and passphrase>; the words arrive as base32 */
    const char *pre = "CARDS:SEED1:BIP39:";
    if (strncasecmp(t, pre, strlen(pre))) { memzero(t, strlen(t)); free(t); screen_note(MOOD_HUH, "Not a seed", "That sound wasn't a seed.", cancel_listen); return; }
    char *words = malloc(400);
    int n = b32_decode(t + strlen(pre), strlen(t + strlen(pre)), (uint8_t *)words, 399);
    memzero(t, strlen(t)); free(t);
    if (n <= 0) { free(words); screen_note(MOOD_HUH, "Not a seed", "The seed sound was damaged.", cancel_listen); return; }
    words[n] = 0;
    char w[300] = { 0 }; const char *pass = "";
    char *nl = strchr(words, '\n');
    if (nl) { *nl = 0; pass = nl + 1; }
    snprintf(w, sizeof w, "%s", words);
    uint8_t seed[64];
    if (!seed_from_words(w, pass, seed)) { memzero(words, 400); free(words); screen_error("Not a seed", "Those words are not a valid BIP-39 seed."); return; }
    memzero(seed, 64);
    memzero(w, sizeof w);
    if (nl) *nl = '\n';
    confirm_seed(words, "Seed heard");
}

/* ---------------- new seed made on the puck ---------------- */

static char new_words[300];
static int new_count, new_page;
static void screen_words(void);

static void words_next(lv_event_t *e) { new_page++; screen_words(); }
static void words_saved(lv_event_t *e) {          /* written down: now Use once or Keep on the puck, as for typed words */
    char *w = malloc(400);
    if (!w) return;
    snprintf(w, 400, "%s", new_words);
    memzero(new_words, sizeof new_words);
    confirm_seed(w, "New seed");
}
static int count_mode;                                   /* 0 type your words, 1 new seed, 2 spin a seed */
static void words_cancel(lv_event_t *e) { memzero(new_words, sizeof new_words); if (count_mode == 2) screen_spin(NULL); else screen_new(NULL); }

/* One list of all the words, scrolled with a finger, not pages of four. Cancel and Written down rest at
   the sides. */
static lv_obj_t *small_round(lv_obj_t *s, const char *t, lv_event_cb_t cb, intptr_t arg, int cx, int cy, int r);
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);
static void wl_fade(lv_obj_t *l) {                          /* rows fade out toward the top and bottom of the list: no hard edge */
    lv_area_t la; lv_obj_get_coords(l, &la); int mid = (la.y1 + la.y2) / 2, half = (la.y2 - la.y1) / 2;
    for (uint32_t i = 0; i < lv_obj_get_child_count(l); i++) {
        lv_obj_t *r = lv_obj_get_child(l, i); lv_area_t ra; lv_obj_get_coords(r, &ra);
        float d = fabsf((ra.y1 + ra.y2) / 2.0f - mid) / half;   /* 0 in the middle, 1 at the edge */
        lv_obj_set_style_opa(r, (lv_opa_t)(255 * LV_CLAMP(0.0f, 1.4f - d * d * 1.5f, 1.0f)), 0);
    }
}
static void wl_scrolled(lv_event_t *e) {
    lv_obj_t *l = lv_event_get_target(e);
    wl_fade(l);
}
static void screen_words(void) {
    lv_obj_t *s = new_screen(); pad_room();
    lv_obj_t *t = text(s, "WRITE ON PAPER", &lv_font_montserrat_12, 220);
    lv_obj_set_style_text_letter_space(t, 2, 0); lv_obj_set_style_text_color(t, SOFT, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 42);
    lv_obj_t *l = lv_obj_create(s);
    lv_obj_remove_style_all(l);
    lv_obj_set_size(l, 196, DOME_TOP - 102); lv_obj_set_pos(l, LCD_R - 98, 60);
    lv_obj_set_flex_flow(l, LV_FLEX_FLOW_COLUMN); lv_obj_set_style_pad_row(l, 2, 0);
    lv_obj_set_style_pad_ver(l, 30, 0);
    lv_obj_set_scroll_dir(l, LV_DIR_VER); lv_obj_set_scrollbar_mode(l, LV_SCROLLBAR_MODE_ON);
    lv_obj_set_style_bg_color(l, LIGHT, LV_PART_SCROLLBAR); lv_obj_set_style_bg_opa(l, LV_OPA_50, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(l, 4, LV_PART_SCROLLBAR);
    char tmp[300]; snprintf(tmp, sizeof tmp, "%s", new_words); char *save, *w = strtok_r(tmp, " ", &save); int i = 0;
    while (w) {
        lv_obj_t *row = lv_obj_create(l); lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 180, 40); lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_flag(row, LV_OBJ_FLAG_EVENT_BUBBLE);
        lv_obj_t *nb = lv_label_create(row); lv_label_set_text_fmt(nb, "%d", ++i);
        lv_obj_set_style_text_font(nb, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(nb, lv_color_mix(LIGHT, NAVY, 150), 0);
        lv_obj_set_width(nb, 30); lv_obj_set_style_text_align(nb, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_align(nb, LV_ALIGN_LEFT_MID, 0, 2);
        lv_obj_t *wd = lv_label_create(row); lv_label_set_text(wd, w);
        lv_obj_set_style_text_font(wd, &lv_font_montserrat_28, 0); lv_obj_set_style_text_color(wd, LIGHT, 0);
        lv_obj_align(wd, LV_ALIGN_LEFT_MID, 40, 0);
        w = strtok_r(NULL, " ", &save);
    }
    memzero(tmp, sizeof tmp);
    lv_obj_add_event_cb(l, wl_scrolled, LV_EVENT_SCROLL, NULL); arc_turns(1, l, aw_list, aw_list_to);
    lv_obj_t *n = text(s, "Anyone who sees these words can spend.", &lv_font_montserrat_12, 260);
    lv_obj_set_style_text_color(n, MUTED, 0); lv_obj_align(n, LV_ALIGN_TOP_MID, 0, DOME_TOP - 38); pad_lift(n, PAD_LIFT);   /* between the list and the arc */
    add_back(s, words_cancel); side_next(s, "Next", words_saved, false);   /* as on the other seed screens: no Cancel */
    guide_here(GD_S_SCREEN_WORDS); show(s);
    lv_obj_update_layout(l); wl_fade(l);
}

static void make_words(int count) {
    uint8_t ent[32], mix[32];
    bootloader_random_enable();                          /* hardware noise source on, as the radio is off */
    esp_fill_random(ent, sizeof ent);
    bootloader_random_disable();
    int64_t t = esp_timer_get_time();
    SHA256_CTX x; sha256_Init(&x); sha256_Update(&x, ent, 32); sha256_Update(&x, (uint8_t *)&t, sizeof t);
    esp_fill_random(mix, sizeof mix); sha256_Update(&x, mix, 32); sha256_Final(&x, ent);
    const char *m = mnemonic_from_data(ent, count / 3 * 4);   /* 12 words: 16 bytes ... 24 words: 32 */
    snprintf(new_words, sizeof new_words, "%s", m);
    mnemonic_clear(); memzero(ent, sizeof ent); memzero(mix, sizeof mix);
    new_count = count; new_page = 0;
    screen_words();
}
/* ---------------- spin a seed: a wheel of 16 numbers, flicked like a prize wheel ---------------- */
/* Each spin stops on one of 16 numbers, 4 bits: 32 spins for 12 words, 64 for 24. Every spin, its speed, the
   exact moment it was let go and the finger's path go into one SHA-256, and at the end the chip's own noise
   goes in too, so a weak or lazy spin can never make the seed weaker than the chip alone. */
#define SP_N 32
static SHA256_CTX sp_hash;
static int sp_need, sp_done, sp_count;
static float sp_ang, sp_vel;                                /* degrees, degrees a second */
#define SP_MAX_V 21600.0f                                   /* 60 turns a second: no real cap */
static bool sp_dragging, sp_spinning;
static int64_t sp_last;
static lv_obj_t *sp_lab[SP_N], *sp_status, *sp_last_l, *sp_hint, *sp_blur;
#define SP_SPOKES 6
static lv_obj_t *sp_spoke[SP_SPOKES]; static lv_point_precise_t sp_spk[SP_SPOKES][2];
static lv_timer_t *sp_timer;
static char sp_trail[80];
static int sp_under(void) {                                 /* the number under the pointer at 12 o'clock */
    float a = fmodf(-sp_ang, 360); if (a < 0) a += 360;
    return (int)lrintf(a / (360.0f / SP_N)) % SP_N;
}
static void sp_paint(void) {
    int u = sp_under();
    float fast = sp_spinning ? fabsf(sp_vel) : 0;
    /* Motion blur: once the wheel turns more than about half a number each frame, a number can't be followed and
       would seem to jump or turn back, so the numbers fade into a light blur ring, as a fast wheel looks. */
    float bl = LV_CLAMP(0.0f, (fast - 500) / 1500, 1.0f);
    lv_opa_t o = (lv_opa_t)(255 * (1 - 0.85f * bl));
    if (sp_blur) lv_obj_set_style_arc_opa(sp_blur, (lv_opa_t)(90 * bl), LV_PART_MAIN);
    for (int k = 0; k < SP_SPOKES; k++) {                  /* the hub's spokes turn with it, so the middle spins too */
        float a = (k * 360.0f / SP_SPOKES + sp_ang) * 0.0174533f;
        sp_spk[k][0].x = LCD_R + sinf(a) * 34; sp_spk[k][0].y = LCD_R - cosf(a) * 34;
        sp_spk[k][1].x = LCD_R + sinf(a) * 128; sp_spk[k][1].y = LCD_R - cosf(a) * 128;
        lv_line_set_points(sp_spoke[k], sp_spk[k], 2);
        lv_obj_set_style_line_opa(sp_spoke[k], (lv_opa_t)(110 * (1 - 0.7f * bl)), 0);
    }
    for (int i = 0; i < SP_N; i++) {
        float a = (i * 360.0f / SP_N + sp_ang) * 0.0174533f;
        lv_obj_set_pos(sp_lab[i], (int)lrintf(LCD_R + sinf(a) * (LCD_R - 22)) - 18, (int)lrintf(LCD_R - cosf(a) * (LCD_R - 22)) - 18);
        float off = fmodf(i * 360.0f / SP_N + sp_ang, 360); if (off < 0) off += 360; if (off > 180) off -= 360;
        bool under = fabsf(off) < 180.0f / SP_N;                       /* on the light pointer: dark, so it shows as it passes */
        lv_obj_set_style_text_color(sp_lab[i], under ? NAVY : LIGHT, 0);
        lv_obj_set_style_text_opa(sp_lab[i], under ? LV_OPA_COVER : o, 0);
    }
    lv_label_set_text_fmt(sp_status, "Spin %d of %d", LV_MIN(sp_done + 1, sp_need), sp_need);
    lv_label_set_text(sp_last_l, sp_trail[0] ? sp_trail : "");
}
static void sp_finish(void) {
    uint8_t hw[32], ent[32];
    bootloader_random_enable(); esp_fill_random(hw, sizeof hw); bootloader_random_disable();   /* the chip's noise, too */
    sha256_Update(&sp_hash, hw, sizeof hw); sha256_Final(&sp_hash, ent);
    const char *m = mnemonic_from_data(ent, sp_count / 3 * 4);
    snprintf(new_words, sizeof new_words, "%s", m);
    mnemonic_clear(); memzero(ent, sizeof ent); memzero(hw, sizeof hw); memzero(sp_trail, sizeof sp_trail);
    new_count = sp_count; new_page = 0;
    screen_words();
}
static void sp_stopped(void) {
    int v = sp_under();
    sp_ang = -v * (360.0f / SP_N);                          /* settle exactly on the number */
    int64_t t = esp_timer_get_time();
    uint8_t rec[16]; memcpy(rec, &t, 8); rec[8] = (uint8_t)v; memcpy(rec + 9, &sp_count, 1);
    uint32_t r = esp_random(); memcpy(rec + 10, &r, 4); rec[14] = (uint8_t)sp_done; rec[15] = 0xA5;
    sha256_Update(&sp_hash, rec, sizeof rec); memzero(rec, sizeof rec);
    sp_done++;
    size_t l = strlen(sp_trail);                            /* the last few numbers, so a spin shows it counted */
    if (l > 60) { memmove(sp_trail, sp_trail + 3, l - 2); l = strlen(sp_trail); }
    snprintf(sp_trail + l, sizeof sp_trail - l, "%s%d", l ? " " : "", v + 1);
    click_play();
    if (sp_done >= sp_need) { lv_timer_delete(sp_timer); sp_timer = NULL; sp_finish(); return; }
    lv_label_set_text(sp_hint, "Swipe again");             /* the wheel is free for the next swipe at once */
    sp_paint();
}
/* The whole screen turns the wheel, like a hand on a real wheel: a swipe pushes it the way the swipe goes
   round the middle (down on the left turns it anticlockwise, down on the right clockwise, and so on). The
   wheel keeps its spin between swipes, and a swipe the same way adds to it, so swipe after swipe builds it up.
   A finger held still on it brakes it. Each time it comes to rest, the number under the pointer counts. */
static bool sp_down;
static float sp_fv;                                         /* the finger's push, degrees a second, smoothed */
static int64_t sp_ft, sp_fmoved;
static lv_point_t sp_fp;
static void sp_tick(lv_timer_t *t) {
    int64_t now = esp_timer_get_time();
    float dt = (now - sp_last) / 1e6f; sp_last = now;
    if (dt <= 0 || dt > 0.2f) return;
    if (sp_down && now - sp_fmoved > 150000) sp_vel *= powf(0.02f, dt);   /* held still: it stops in about a second */
    if (!sp_spinning) return;
    int before = sp_under();
    sp_ang += sp_vel * dt;
    float sgn = sp_vel > 0 ? 1 : -1;                        /* air drag and a little friction, like a real wheel */
    if (!sp_down) sp_vel -= sgn * (fabsf(sp_vel) * 0.35f + 60) * dt;
    if (sp_vel * sgn <= 8 && !sp_down) { sp_vel = 0; sp_spinning = false; sp_stopped(); return; }
    if (sp_under() != before) click_play();
    sp_paint();
}
static void sp_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    int64_t now = esp_timer_get_time();
    if (c == LV_EVENT_PRESSED) {
        sp_down = true; sp_fp = p; sp_ft = now; sp_fmoved = now; sp_fv = 0;
        return;
    }
    if (!sp_down) return;
    if (c == LV_EVENT_PRESSING) {
        float rx = sp_fp.x - LCD_R, ry = sp_fp.y - LCD_R, r = sqrtf(rx * rx + ry * ry);
        float dx = p.x - sp_fp.x, dy = p.y - sp_fp.y, dt = (now - sp_ft) / 1e6f;
        if (dt <= 0) { sp_fp = p; sp_ft = now; return; }
        /* The point under the finger moves with the finger, at its speed, anywhere on the wheel: the
           angle the finger turns round the middle. Close to the middle that angle runs away, so inside 70 px it is
           taken as at 70 px, plus a sideways push like a hand flat on the hub (right turns it clockwise). */
        float rr = LV_MAX(r, 70.0f);
        float d = (rx * dy - ry * dx) / (rr * rr) * 57.29578f;
        if (r < 70) d += (1 - r / 70) * dx / 70.0f * 57.29578f;
        if (dx || dy) sp_fmoved = now;
        float v = d / dt;
        sp_fv = sp_fv * 0.6f + v * 0.4f;
        if (fabsf(sp_fv) > 30) {
            bool same = sp_vel == 0 || (sp_fv > 0) == (sp_vel > 0);
            if (same) { if (fabsf(sp_fv) > fabsf(sp_vel)) sp_vel = sp_fv; }   /* pushing faster than it turns: it goes with you */
            else sp_vel = sp_vel * 0.85f + sp_fv * 0.15f;     /* pushing against it slows it, then turns it round */
            sp_spinning = true;
        }
        if (fabsf(sp_vel) > SP_MAX_V) sp_vel = sp_vel > 0 ? SP_MAX_V : -SP_MAX_V;
        sha256_Update(&sp_hash, (uint8_t *)&p, sizeof p); sha256_Update(&sp_hash, (uint8_t *)&now, sizeof now);   /* the finger's path */
        sp_fp = p; sp_ft = now;
        lv_label_set_text(sp_hint, "");
        return;
    }
    if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) {
        sp_down = false;
        if (now - sp_fmoved < 80000 && fabsf(sp_fv) > 120 && (sp_vel == 0 || (sp_fv > 0) == (sp_vel > 0))) {
            float a = fabsf(sp_vel), f = fabsf(sp_fv);         /* a flick the same way builds on the spin it has */
            float v = LV_MAX(a, f) + 0.4f * LV_MIN(a, f);
            if (v > SP_MAX_V) v = SP_MAX_V;
            sp_vel = sp_fv > 0 ? v : -v; sp_spinning = true;
        }
        sha256_Update(&sp_hash, (uint8_t *)&sp_vel, sizeof sp_vel); sha256_Update(&sp_hash, (uint8_t *)&now, sizeof now);
        if (!sp_spinning) { sp_vel = 0; }
        if (sp_spinning && fabsf(sp_vel) <= 8) { sp_vel = 0; sp_spinning = false; sp_stopped(); }   /* held to a stop: it counts */
    }
}
static void sp_gone(lv_event_t *e) { if (sp_timer) { lv_timer_delete(sp_timer); sp_timer = NULL; } sp_blur = NULL; }
static void sp_cancel(lv_event_t *e) { memzero(&sp_hash, sizeof sp_hash); memzero(sp_trail, sizeof sp_trail); sp_spinning = false; screen_spin(NULL); }   /* one screen back: how many words */
static void spin_start(int count) {
    sp_count = count; sp_need = (count * 32 / 3 + 4) / 5;     /* 5 bits a spin (32 numbers): 12 words 26 spins ... 24 words 52 */ sp_done = 0; sp_ang = 0; sp_vel = 0; sp_spinning = sp_dragging = sp_down = false; sp_trail[0] = 0;
    sha256_Init(&sp_hash);
    { int64_t t = esp_timer_get_time(); uint32_t r = esp_random(); sha256_Update(&sp_hash, (uint8_t *)&t, sizeof t); sha256_Update(&sp_hash, (uint8_t *)&r, sizeof r); }
    lv_obj_t *s = new_screen();
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_add_event_cb(s, sp_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *band = lv_arc_create(s);                      /* the wheel's rim, its inner edge marking it out */
    lv_obj_set_size(band, 2 * LCD_R, 2 * LCD_R); lv_obj_center(band);
    lv_arc_set_bg_angles(band, 0, 360);
    lv_obj_remove_style(band, NULL, LV_PART_KNOB); lv_obj_remove_style(band, NULL, LV_PART_INDICATOR);
    lv_obj_remove_flag(band, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(band, QUIET, LV_PART_MAIN); lv_obj_set_style_arc_width(band, 44, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(band, false, LV_PART_MAIN);
    sp_blur = lv_arc_create(s);                             /* the blur of the numbers when it turns fast */
    lv_obj_set_size(sp_blur, 2 * LCD_R - 8, 2 * LCD_R - 8); lv_obj_center(sp_blur);
    lv_arc_set_bg_angles(sp_blur, 0, 360);
    lv_obj_remove_style(sp_blur, NULL, LV_PART_KNOB); lv_obj_remove_style(sp_blur, NULL, LV_PART_INDICATOR);
    lv_obj_remove_flag(sp_blur, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(sp_blur, LIGHT, LV_PART_MAIN); lv_obj_set_style_arc_width(sp_blur, 28, LV_PART_MAIN);
    lv_obj_set_style_arc_opa(sp_blur, 0, LV_PART_MAIN); lv_obj_set_style_arc_rounded(sp_blur, false, LV_PART_MAIN);
    for (int k = 0; k < SP_SPOKES; k++) {
        sp_spoke[k] = lv_line_create(s);
        lv_obj_set_style_line_width(sp_spoke[k], 8, 0); lv_obj_set_style_line_rounded(sp_spoke[k], true, 0);
        lv_obj_set_style_line_color(sp_spoke[k], lv_color_mix(LIGHT, NAVY, 60), 0);
        lv_obj_remove_flag(sp_spoke[k], LV_OBJ_FLAG_CLICKABLE);
    }
    lv_obj_t *hub = lv_obj_create(s);                       /* the hub, a soft disc behind the words */
    lv_obj_remove_style_all(hub); lv_obj_set_size(hub, 76, 76); lv_obj_center(hub);
    lv_obj_set_style_radius(hub, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(hub, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(hub, lv_color_mix(LIGHT, NAVY, 40), 0);
    lv_obj_remove_flag(hub, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *ptr = lv_obj_create(s);                       /* the pointer at 12 o'clock */
    lv_obj_set_size(ptr, 46, 46); lv_obj_set_pos(ptr, LCD_R - 23, 22 - 23);
    lv_obj_set_style_radius(ptr, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(ptr, LIGHT, 0); lv_obj_set_style_border_width(ptr, 0, 0);
    lv_obj_remove_flag(ptr, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    for (int i = 0; i < SP_N; i++) {
        sp_lab[i] = lv_label_create(s);
        lv_obj_set_size(sp_lab[i], 36, 36);
        lv_obj_set_style_text_align(sp_lab[i], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(sp_lab[i], &lv_font_montserrat_16, 0);
        lv_obj_set_style_pad_top(sp_lab[i], (36 - lv_font_get_line_height(&lv_font_montserrat_16)) / 2, 0);
        lv_label_set_text_fmt(sp_lab[i], "%d", i + 1);
        lv_obj_remove_flag(sp_lab[i], LV_OBJ_FLAG_CLICKABLE);
    }
    lv_obj_t *t = text(s, "Spin a seed", &lv_font_montserrat_16, 200);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 62);
    sp_status = text(s, "", &lv_font_montserrat_28, 200);
    lv_obj_align(sp_status, LV_ALIGN_TOP_MID, 0, 92);
    sp_last_l = text(s, "", &lv_font_montserrat_14, 200);
    lv_obj_set_style_text_color(sp_last_l, SOFT, 0);
    lv_obj_align(sp_last_l, LV_ALIGN_TOP_MID, 0, 136);
    sp_hint = text(s, "Swipe round to spin it", &lv_font_montserrat_14, 190);
    lv_obj_align(sp_hint, LV_ALIGN_TOP_MID, 0, 176);
    lv_obj_t *n = text(s, "Hold still to stop it. Each stop adds 5 bits, mixed with the chip's own noise.", &lv_font_montserrat_12, 190);
    lv_obj_set_style_text_color(n, MUTED, 0);
    lv_obj_align(n, LV_ALIGN_TOP_MID, 0, 202);
    add_back(s, sp_cancel);                                 /* Leaving is the bottom arc, no small round X */
    sp_paint();
    sp_last = esp_timer_get_time();
    sp_timer = lv_timer_create(sp_tick, 16, NULL);
    guide_here(GD_S_SCREEN_SPIN); show(s);
}

/* ---------------- home and errors ---------------- */

static void listen_pay(lv_event_t *e) { screen_listen(false); }
static void listen_seed(lv_event_t *e) { listen_from_phone = false; screen_listen(true); }
static void listen_seed_phone(lv_event_t *e) { listen_from_phone = true; screen_listen(true); }
static void watch_key(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR char vk[1200];
    if (!view_key(&master, vk, sizeof vk)) { screen_error("Watch key", "Could not make the watch key."); return; }
    qr_line = GD_S_WATCH_KEY; screen_qr(MENU_CODE_WATCH, vk, MENU_CODE_WATCH_LOW);
}

/* A screen of words with nothing to choose: what happened, and Back in the bottom arc to where it began. */
static void screen_note(int mood, const char *title, const char *msg, lv_event_cb_t back) {
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, mood);
    text(c, title, &lv_font_montserrat_28, 240);
    text(c, msg, &lv_font_montserrat_16, 240);
    add_back(s, back);
    show(s);
}
static void screen_error(const char *title, const char *msg) { screen_note(MOOD_CARE, title, msg, done_cb); }


#if UPDATES
/* ---------------- Update software (shared/menu.js update; main/net.c, newer.c, update.c) ----------------
   New versions come over the Wi-Fi at home while the puck rests on Home, and it changes over then too: never while anyone uses it, in the middle of something, or with a wallet in it
   that a restart would clear. Two screens need a phone beside it, on the puck's own small network: the one that asks which Wi-Fi to join, and the one that takes a file. */
enum { UPD_AUTO, UPD_ASK, UPD_NEVER };
#if UPDATER
static void away_home(void); static void upd_over(lv_event_t *e) { away_home(); }   /* the updater has no menu: that is in the main program, and so is everything after it */
#define screen_upd upd_over
#else
static void screen_upd(lv_event_t *e);
#endif
static void screen_settings(lv_event_t *e); static void screen_net(lv_event_t *e); static void screen_net_new(lv_event_t *e); static void screen_update(lv_event_t *e); static void screen_look(lv_event_t *e); static bool on_home(void); static void upd_offer(lv_event_cb_t back, bool goes);
static void upd_home(lv_event_t *e) { if (NEWER_ON) screen_upd(NULL); else screen_settings(NULL); }   /* where all of it leads back to: a menu that isn't in use yet never shows */
static const char *upd_have(char b[40], const char *new_) { const char *v = newer_have(); if (!strcmp(v, "0.0.0")) v = ""; snprintf(b, 40, "%s%s%s%s%s", *v ? MENU_UPD_HAVE " " : "", v, *v && new_ ? "\n" : "", new_ ? MENU_UPD_CAN_GET " " : "", new_ ? new_ : ""); return b; }   /* the version that runs, and under it the one there is: said the same way everywhere */
/* A restart would clear a wallet that isn't kept, so nothing changes over then */
static bool upd_would_lose(void) { return have_seed && seed_once; }
static int upd_mode_at(void) { return LV_CLAMP(0, setting_int("upd_mode", UPD_AUTO), 2); }
static bool upd_goes(void) { return upd_mode_at() == UPD_AUTO && !newer_left(newer()->version); }
static bool upd_waits(lv_event_cb_t back) {                /* true: it can't come now, and a page says why */
    if (!upd_would_lose() && release_key_there()) return false;
    char b[40]; lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_GOOD); text(c, MENU_UPD_OFFER, &lv_font_montserrat_20, 240); text(c, upd_have(b, newer()->version), &lv_font_montserrat_16, 240);
    text(c, upd_would_lose() ? "Finish with your wallet first: it isn't kept on Jonemo, and a restart clears it." : "This Jonemo takes it from a file: Settings, Update software, From a file.", &lv_font_montserrat_14, 236); add_back(s, back); show(s); return true;
}
static void net_drop(lv_event_t *e) { net_forget(); screen_note(MOOD_GOOD, "Forgotten", "Jonemo joins no Wi-Fi any more.", screen_upd); }
static void screen_net(lv_event_t *e) {
    char n[33]; if (!net_known(n, sizeof n)) { screen_net_new(NULL); return; }
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_GOOD); text(c, "Your Wi-Fi", &lv_font_montserrat_28, 240); lv_label_set_long_mode(text(c, n, &lv_font_montserrat_16, 230), LV_LABEL_LONG_DOT); text(c, "Jonemo joins it only to look for a new version.", &lv_font_montserrat_14, 230);
    round_choice(button(s, "Forget", net_drop, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, "Change", screen_net_new, LV_EVENT_CLICKED, false), true, false); add_back(s, screen_upd); show(s);
}
#endif

#if CONFIG_PUCK_DEV_UPDATE
static lv_obj_t *upd_title, *upd_foot;
static int upd_shown = -1; static bool upd_wifi;   /* upd_wifi: this phone picks the Wi-Fi */
static int64_t upd_done_at;
static void upd_cancel(lv_event_t *e) { update_stop(); upd_home(NULL); }
static bool upd_codes;                              /* this page has the look of one with codes */
static uint32_t upd_arc[2];                          /* the light's arc among the page's things: it belongs to the light disc a code stands on */
static void upd_on_code(bool on) { lv_obj_t *s = lv_obj_get_parent(upd_title); lv_obj_update_flag(qr_canvas, LV_OBJ_FLAG_HIDDEN, !on); if (on) lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(s, CODE_FILLS); lv_obj_set_style_text_color(upd_title, on ? CODE_DARK : lv_obj_get_style_text_color(s, 0), 0); lv_obj_set_style_text_color(upd_foot, on ? CODE_DARK : lv_obj_get_style_text_color(s, 0), 0); for (uint32_t i = upd_arc[0]; i < upd_arc[1]; i++) lv_obj_update_flag(lv_obj_get_child(s, (int32_t)i), LV_OBJ_FLAG_HIDDEN, !on); }
static void hv_again(lv_obj_t *s); static bool film_runs(void);
static void upd_face(void) { if (upd_codes) code_page(); hv_again(lv_obj_get_parent(upd_title)); if (upd_codes) code_page_end(); }
static void upd_code(const char *code, const char *say, const char *foot) {   /* a line, a code under it, a line under that */
    upd_on_code(true); draw_qr(code); lv_obj_remove_flag(upd_title, EVEN_ROWS); lv_obj_remove_flag(upd_foot, EVEN_ROWS); lv_label_set_text(upd_title, say); fit_top(upd_title); lv_label_set_text(upd_foot, foot); fit_low(upd_foot); upd_face();
}
static void upd_says(const char *say, const char *foot, float part) {   /* the line alone in the middle, and how far it is; part below 0: no bar */
    upd_on_code(false); lv_obj_add_flag(upd_title, EVEN_ROWS); if (!lv_obj_has_flag(upd_foot, EVEN_ROWS)) { lv_obj_add_flag(upd_foot, EVEN_ROWS); lv_obj_set_width(upd_foot, 240); } lv_obj_update_flag(ring, LV_OBJ_FLAG_HIDDEN, part < 0); if (part >= 0) meter_at(ring, part); if (strcmp(lv_label_get_text(upd_title), say)) { lv_label_set_text(upd_title, say); lv_obj_set_width(upd_title, 220); lv_obj_set_style_text_font(upd_title, &lv_font_montserrat_16, 0); lv_obj_align(upd_title, LV_ALIGN_CENTER, 0, -14); } lv_label_set_text(upd_foot, foot); lv_obj_align(upd_foot, LV_ALIGN_CENTER, 0, 64); upd_face();
}
static void upd_tick(lv_timer_t *t) {
    if (film_runs()) return; const update_status_t *u = update_status(); char b[160], b0[80]; const bool fresh = (int)u->state != upd_shown; if (!fresh && u->state != UPD_RECEIVING && u->state != UPD_DONE) return; upd_shown = u->state;
    snprintf(b0, sizeof b0, "WIFI:T:WPA;S:%s;P:%s;;", u->ssid, u->pass);   /* the puck's own network, as a phone's camera joins it */
    switch (u->state) {
    case UPD_WAIT_JOIN: { char f[64]; snprintf(f, sizeof f, "%s   password %.4s %.4s", u->ssid, u->pass, u->pass + 4);   /* 4827 1593: type it without the space */
        upd_code(b0, upd_wifi ? MENU_CODE_WIFI : MENU_CODE_WIFI_BIG, f); break; }
    case UPD_JOINED: upd_code(UPDATE_URL, upd_wifi ? MENU_CODE_PAGE : MENU_CODE_PAGE_BIG, upd_wifi ? MENU_CODE_PAGE_LOW : MENU_CODE_PAGE_BIG_LOW); break;
    case UPD_FAILED: upd_code(UPDATE_URL, u->msg, MENU_CODE_AGAIN); break;
    case UPD_NET_BAD: upd_code(b0, u->msg, MENU_CODE_WIFI_AGAIN); break;
    case UPD_RECEIVING: snprintf(b, sizeof b, "Receiving Jonemo %s\n%d%%", u->new_version, u->total ? (int)((int64_t)u->got * 100 / u->total) : 0); upd_says(b, upd_have(b0, NULL), u->total ? (float)u->got / u->total : 0); break;
    case UPD_TRYING: snprintf(b, sizeof b, "Joining %s", u->net); upd_says(b, "", -1); break;
    case UPD_NET_OK: update_stop(); him_tell("Wi-Fi is set", MOOD_GOOD);
#if UPDATER
        if (newer()->held) { lv_timer_pause(t); while (update_status()->state != UPD_OFF) vTaskDelay(1); upd_offer(upd_over, true); break; }
#endif
        screen_note(MOOD_GOOD, "It's on your Wi-Fi", UPDATER ? "Jonemo looks for a new version now and then while its screen is dark. It joins your Wi-Fi only for that." : "Jonemo looks for a new version every time it starts. It joins your Wi-Fi only for that.", upd_home); break;
    case UPD_DONE:
        if (fresh) { snprintf(b, sizeof b, "Updated to Jonemo %s\nRestarting", u->new_version); upd_says(b, "", 1); upd_done_at = esp_timer_get_time(); }
        else if (esp_timer_get_time() - upd_done_at > 1500000) { update_stop(); esp_restart(); }
        break;
    default: break;
    }
}
static lv_obj_t *upd_page(const char *say, lv_event_cb_t back, bool codes) {   /* codes: it will show some, so it has the look of every screen with a code */
    upd_codes = codes; if (codes) code_page(); lv_obj_t *s = new_screen(); keep_awake = true;
    qr_canvas = code_make(s, &qr_code); lv_obj_add_flag(qr_canvas, LV_OBJ_FLAG_HIDDEN);
    ring = meter(s); lv_obj_align(ring, LV_ALIGN_CENTER, 0, 34); lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); upd_title = top_line(s, ""); upd_foot = text(s, "", &lv_font_montserrat_12, 220); upd_arc[0] = upd_arc[1] = lv_obj_get_child_count(s);
    if (codes) { bright_arc(s); upd_arc[1] = lv_obj_get_child_count(s); } upd_says(say, "", -1); add_back(s, back); show(s); if (codes) code_page_end(); return s;
}
static void upd_open(bool wifi) {
    if (newer_busy()) { newer_stop(); screen_note(MOOD_CARE, "One moment", "Jonemo is looking for a new version right now. Try again in a few seconds.", upd_home); return; }
    upd_wifi = wifi; upd_page("Starting Wi-Fi", upd_cancel, true); upd_shown = -1;
    if (!update_start(wifi)) { update_stop(); lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_CARE); text(c, "Wi-Fi did not start", &lv_font_montserrat_20, 240); text(c, "Unplug Jonemo, plug it in again and try once more.", &lv_font_montserrat_16, 240); if (net_fault()) lv_obj_set_style_text_color(text(c, net_fault(), &lv_font_montserrat_12, 230), SOFT, 0); add_back(s, upd_home); show(s); return; }
    upd_timer = lv_timer_create(upd_tick, 200, NULL);
}
static void screen_update(lv_event_t *e) { upd_open(false); }
static void screen_net_new(lv_event_t *e) { upd_open(true); }
/* A new version, on one screen. It downloads at once, which is checked before it is said to be there, and then counts down, installs and starts again. With Ask it is offered first and nothing comes before Update.
   Back, the bottom arc, asks what is to happen: go on, leave it until the next start, or pass this version over for good. The countdown waits meanwhile, the download goes on */
static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e);
#define LAST_S (newer()->held ? 3 : 10)                     /* nothing to call off any more: only so that it can be read */
#define DOT_MS 400                                         /* from one dot of Restarting... to the next */
enum { NV_OFFER, NV_LOAD, NV_LAST, NV_GO };
static struct { lv_obj_t *s, *ring, *title, *ver, *what, *num, *got, *size, *speed, *hint, *take, *dots; lv_timer_t *t; int page, shown; bool over; float left, pace, slow; uint32_t last, pace_t, from_t; int pace_got, from_got, pace_n, step; lv_event_cb_t back; } nv;   /* left: seconds of the countdown; pace: bytes a second, evened out, slow: over about ten seconds; from: when and where the download was first seen; step: the time that is said to be left, 1 to 5 tens of seconds, then minutes, 0 while it isn't known */
static void nv_open(void); static void nv_no(const char *msg);
static void nv_gone(lv_event_t *e) { if (lv_event_get_target(e) != nv.s) return; if (nv.t) lv_timer_delete(nv.t); nv.t = NULL; nv.s = nv.ring = nv.title = nv.ver = nv.what = nv.num = nv.got = nv.size = nv.speed = nv.hint = nv.take = nv.dots = NULL; }
static void nv_says(lv_obj_t *l, const char *t) { if (strcmp(lv_label_get_text(l), t)) lv_label_set_text(l, t); }
static void nv_version(void) { const char *v = newer()->version; char b[40]; if (*v) { snprintf(b, sizeof b, MENU_UPD_VERSION " %s", v); nv_says(nv.ver, b); } }   /* it may be known only a while after the page is there */
/* How long it still takes, as a Mac says it of a file it copies: from a slow average, in steps of ten seconds, from a minute on in whole minutes, once five seconds or a twentieth of it have gone by. It counts down calmly,
   and goes up only when the line really got slower, by more than a whole step */
static void nv_time(int got, int total, char *out, int cap) {
    const uint32_t now = lv_tick_get(); if (!nv.from_t || got < nv.from_got) { nv.from_t = now | 1; nv.from_got = got; nv.step = 0; }
    if (nv.slow > 500 && (now - nv.from_t >= 5000 || got >= total / 20)) { const float s = (float)(total - got) / nv.slow, at = s < 60 ? s / 10 : 5 + s / 60, off = at - (float)nv.step; if (!nv.step || off < -.7f || off > 1.1f) nv.step = LV_CLAMP(1, (int)lrintf(at), 99); }
    char t[32]; if (nv.step > 5) snprintf(t, sizeof t, "%d %s", nv.step - 5, nv.step > 6 ? MENU_UPD_MINUTES : MENU_UPD_MINUTE); else snprintf(t, sizeof t, "%d " MENU_UPD_SECONDS, 10 * nv.step); if (nv.step) snprintf(out, cap, MENU_UPD_TIME_LEFT, t); else snprintf(out, cap, "%s", MENU_UPD_TIME);
}
static void nv_size(int got, int total) {                  /* how much of it is here, in megabytes, and how long the rest takes. In two labels with the seam in one place, so that nothing moves as the digits change */
    lv_obj_update_flag(nv.got, LV_OBJ_FLAG_HIDDEN, total <= 0); lv_obj_update_flag(nv.size, LV_OBJ_FLAG_HIDDEN, total <= 0); if (total <= 0) { nv.pace = 0; nv.pace_t = 0; } lv_obj_update_flag(nv.speed, LV_OBJ_FLAG_HIDDEN, nv.pace <= 0); if (total <= 0) return;
    char b[96], t[48]; const int g = got / 100000, all = (total + 50000) / 100000; snprintf(b, sizeof b, "%d.%d", LV_MIN(g, all) / 10, LV_MIN(g, all) % 10); nv_says(nv.got, b); nv_time(got, total, t, sizeof t);
    snprintf(b, sizeof b, " " MENU_UPD_OF " %d.%d " MENU_UPD_MB ", %s", all / 10, all % 10, t); if (!strcmp(lv_label_get_text(nv.size), b)) return; lv_label_set_text(nv.size, b);
    const int a = text_w("0.0", &lv_font_montserrat_14), rest = text_w(b, &lv_font_montserrat_14), x = LCD_R + (a - rest) / 2, y = lv_obj_get_style_y(nv.got, 0);   /* the seam: so that the two together stand in the middle */
    lv_obj_set_width(nv.got, a + 8); lv_obj_set_style_text_align(nv.got, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_align(nv.got, LV_ALIGN_RIGHT_MID, x - 2 * LCD_R, y); lv_obj_set_width(nv.size, rest + 8); lv_obj_set_style_text_align(nv.size, LV_TEXT_ALIGN_LEFT, 0); lv_obj_align(nv.size, LV_ALIGN_LEFT_MID, x, y);
}
static void nv_pace(int got) {                              /* how fast it comes, said anew once a second */
    const uint32_t now = lv_tick_get(); if (!nv.pace_t || got < nv.pace_got) { nv.pace_t = now | 1; nv.pace_got = got; return; } const uint32_t ms = now - nv.pace_t; if (ms < 1000) return;
    const float v = 1000.0f * (float)(got - nv.pace_got) / (float)ms; nv.pace = nv.pace > 0 ? .5f * nv.pace + .5f * v : v; nv.pace_n = LV_MIN(nv.pace_n + 1, 10); nv.slow += (v - nv.slow) / nv.pace_n; nv.pace_t = now | 1; nv.pace_got = got; char b[32]; snprintf(b, sizeof b, MENU_UPD_SPEED_KB, (int)lrintf(nv.pace / 1000)); nv_says(nv.speed, b);
}
static void nv_held(void) {                                /* the old one is gone, so there is no way back from here: no arc, and what matters now in its place */
    if (!newer()->held || !nv.hint) return; nv_says(nv.hint, MENU_UPD_PLUGGED); if (arc.o && arc.scr == nv.s) lv_obj_add_flag(arc.o, LV_OBJ_FLAG_HIDDEN);
}
static void nv_at(int page) {
    nv_size(0, 0); if (page != nv.page) { nv.from_t = 0; nv.pace_n = nv.step = 0; nv.slow = 0; nv.page = page; nv.left = LAST_S; if (page == NV_LOAD && newer()->state != NEWER_READY) newer_start(NEWER_TAKE); } nv.shown = -1; const bool offer = page == NV_OFFER;
    nv_says(nv.title, page == NV_LAST ? MENU_UPD_LOADED : MENU_UPD_OFFER); nv_says(nv.what, page == NV_LAST ? MENU_UPD_INSTALLS : MENU_UPD_LOADING); nv_says(nv.hint, offer ? MENU_UPD_SWIPE_OFFER : MENU_UPD_SWIPE); nv_held();
    lv_obj_t *const both[] = { nv.what, nv.num, nv.ring }; for (int i = 0; i < 3; i++) lv_obj_update_flag(both[i], LV_OBJ_FLAG_HIDDEN, offer); lv_obj_update_flag(nv.take, LV_OBJ_FLAG_HIDDEN, !offer);
}
static void nv_take(lv_event_t *e) { if (!nv.over && nv.page == NV_OFFER) { click_play(); nv_at(NV_LOAD); } }
static void nv_keep(lv_event_t *e) { nv_open(); }
static void nv_ask(lv_event_t *e); static lv_obj_t *nv_line(const char *t, const lv_font_t *f, float y);
static void nv_stays(void) { lv_indev_enable(NULL, true); nv.over = true; nv_no("Jonemo could not change over."); }
static void nv_goes(void) {                                /* Restarting, with room for its three dots, so that the word stands still */
    if (!newer_switch()) { nv_stays(); return; } lv_indev_enable(NULL, false); nv.page = NV_GO; nv.left = 0; lv_obj_t *const off[] = { nv.what, nv.num, nv.ring, nv.hint, nv.got, nv.size, nv.speed }; for (int i = 0; i < 7; i++) lv_obj_add_flag(off[i], LV_OBJ_FLAG_HIDDEN);
    const lv_font_t *const f = &lv_font_montserrat_28; const int w = text_w(MENU_UPD_RESTARTS, f), d = text_w("...", f), x = LCD_R - (w + d) / 2; lv_obj_t *l = nv_line(MENU_UPD_RESTARTS, f, 6); nv.dots = nv_line("", f, 6);
    lv_obj_set_width(l, w + 2); lv_obj_align(l, LV_ALIGN_LEFT_MID, x, lv_obj_get_style_y(nv.dots, 0)); lv_obj_set_width(nv.dots, d + 4); lv_obj_set_style_text_align(nv.dots, LV_TEXT_ALIGN_LEFT, 0); lv_obj_align(nv.dots, LV_ALIGN_LEFT_MID, x + w, lv_obj_get_style_y(nv.dots, 0));
}
static void nv_tick(lv_timer_t *t) {
    const float dt = lv_tick_elaps(nv.last) / 1000.0f; nv.last = lv_tick_get(); if (nv.over || film_runs() || lv_screen_active() != nv.s) return; const newer_t *n = newer(); char b[12]; nv_version();
    if (nv.page == NV_LOAD) {
        const bool busy = newer_busy(); if (n->state == NEWER_READY) { nv_at(NV_LAST); return; }
        if (!busy) { nv.over = true; if (n->state == NEWER_LATEST) { char h[44], b0[40]; snprintf(h, sizeof h, "%s.", upd_have(b0, NULL)); screen_note(MOOD_GOOD, "All up to date", h, nv.back); } else nv_no(n->state != NEWER_SOON && n->msg[0] ? n->msg : "The new version did not come."); return; }
        const float part = n->state == NEWER_LOADING && n->total ? (float)n->got / n->total : 0; lv_arc_set_value(nv.ring, (int)(1000 * part)); snprintf(b, sizeof b, "%d%%", (int)(100 * part)); nv_says(nv.num, b); if (n->state == NEWER_LOADING && n->total) nv_pace(n->got); nv_size(n->got, n->state == NEWER_LOADING ? n->total : 0); nv_held(); return;
    }
    if (nv.page == NV_GO) {                                 /* it checks the new one and restarts by itself: the dots come one by one, go and come again, until the screen is dark */
        nv.left += dt; static const char *const D[4] = { "", ".", "..", "..." }; nv_says(nv.dots, D[(int)(nv.left * 1000 / DOT_MS) % 4]); if (n->state == NEWER_FAILED) nv_stays(); return;
    }
    if (nv.page != NV_LAST) return; nv.left -= dt; const int left = LV_MAX(0, (int)ceilf(nv.left)); lv_arc_set_value(nv.ring, (int)(1000 * LV_MAX(0.0f, nv.left / LAST_S)));
    if (left > 0) { if (left != nv.shown) { nv.shown = left; lv_label_set_text_fmt(nv.num, "%d", left); } return; }
    nv_goes();
}
static lv_obj_t *nv_line(const char *t, const lv_font_t *f, float y) { lv_obj_t *l = text(nv.s, t, f, 300); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(y * STY_GLASS)); lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE | EVEN_ROWS); return l; }
static void nv_open(void) {
    scr_bg = scr_ink = 0; lv_obj_t *s = new_screen(); keep_awake = true; nv.s = s;
    lv_obj_t *a = nv.ring = lv_arc_create(s); lv_obj_set_size(a, 2 * LCD_R - 8, 2 * LCD_R - 8); lv_obj_center(a); lv_arc_set_rotation(a, 135); lv_arc_set_bg_angles(a, 0, 270); lv_arc_set_range(a, 0, 1000); lv_arc_set_value(a, nv.page == NV_LAST ? (int)(1000 * nv.left / LAST_S) : 0);
    lv_obj_remove_style(a, NULL, LV_PART_KNOB); lv_obj_set_style_arc_color(a, QUIET, LV_PART_MAIN); lv_obj_set_style_arc_color(a, LIGHT, LV_PART_INDICATOR); lv_obj_set_style_arc_width(a, 7, LV_PART_INDICATOR); lv_obj_set_style_arc_width(a, 7, LV_PART_MAIN); lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
    nv.title = nv_line(MENU_UPD_OFFER, &lv_font_montserrat_20, -132); nv.ver = nv_line("", &lv_font_montserrat_28, -94); nv_version(); char had[40]; nv_line(upd_have(had, NULL), &lv_font_montserrat_14, -64);
    const sign_what q = { .label = MENU_UPD_TAKE, .icon = SIGN_CHECK, .big = true }; nv.take = sign_make(s, &q, LCD_R, LCD_R + 10 * STY_GLASS, LIGHT, NAVY, false); lv_obj_add_event_cb(nv.take, nv_take, LV_EVENT_CLICKED, NULL);
    nv.what = nv_line("", &lv_font_montserrat_14, -30); nv.num = nv_line("0%", &percent_48, 6); nv.got = nv_line("", &lv_font_montserrat_14, 46); nv.size = nv_line("", &lv_font_montserrat_14, 46); nv.speed = nv_line("", &lv_font_montserrat_14, 68); nv.hint = nv_line("", &lv_font_montserrat_14, 106); lv_obj_set_style_text_color(nv.hint, SOFT, 0); nv_at(nv.page);
    lv_obj_add_event_cb(s, nv_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL); add_back(s, nv_ask); nv_held(); nv.last = lv_tick_get(); nv.t = lv_timer_create(nv_tick, 50, NULL); show(s);
}
#if UPDATER
/* The main program is only half there, or doesn't start. There is no going back, so the page has the ways on: once more, another Wi-Fi, or a file from a phone */
static void held_again(lv_event_t *e) { esp_restart(); }
static void held_page(const char *msg) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CARE); text(c, "Not there yet", &lv_font_montserrat_24, 240); text(c, msg, &lv_font_montserrat_14, 230); text(c, "Jonemo needs a new version to start. Back tries again.", &lv_font_montserrat_14, 230);
    round_choice(button(s, "Wi-Fi", screen_net_new, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, "File", screen_update, LV_EVENT_CLICKED, false), true, false); add_back(s, held_again); show(s);
}
#endif
static void nv_no(const char *msg) {                       /* it didn't come */
#if UPDATER
    if (newer()->held) { held_page(msg); return; }
#endif
    screen_note(MOOD_CARE, "Not this time", msg, nv.back);
}
static void upd_offer(lv_event_cb_t back, bool goes) {     /* a new version is there; goes: it downloads at once */
    if (upd_waits(back)) return;
    nv.back = back; nv.over = false; nv.page = goes ? NV_LOAD : NV_OFFER; nv.left = LAST_S; nv.from_t = 0; nv.pace_n = nv.step = 0; nv.slow = 0; if (goes && newer()->state != NEWER_READY) newer_start(NEWER_TAKE); nv_open();
}
static int look_soons;
static void look_tick(lv_timer_t *t) {
    static uint32_t since; const newer_t *n = newer(); char b[100], b0[40]; if (newer_busy()) return;
    if (n->state == NEWER_SOON) {                           /* not signed yet: it says so, and looks again by itself */
        if (upd_shown != NEWER_SOON) { if (look_soons++ >= NEWER_AGAINS) { screen_note(MOOD_CARE, "Not this time", "The new version isn't ready yet. Jonemo looks again later.", screen_upd); return; } upd_shown = NEWER_SOON; since = lv_tick_get(); snprintf(b, sizeof b, MENU_UPD_SOON, n->version); upd_says(b, MENU_UPD_AGAIN, -1); }
        else if (lv_tick_elaps(since) >= NEWER_AGAIN_MS) { upd_shown = -1; newer_start(NEWER_LOOK); }
        return;
    }
    if (n->state == NEWER_LATEST) { snprintf(b, sizeof b, "%s, " MENU_UPD_NEWEST ".", upd_have(b0, NULL)); screen_note(MOOD_GOOD, "All up to date", b, screen_upd); }
    else if (n->state == NEWER_FOUND || n->state == NEWER_READY) upd_offer(screen_upd, upd_goes()); else if (n->state == NEWER_FAILED) screen_note(MOOD_CARE, "Not this time", n->msg, screen_upd);
}
static void look_stop(lv_event_t *e) { newer_stop(); screen_upd(NULL); }
static void screen_look(lv_event_t *e) { if (!net_known(NULL, 0)) { screen_net_new(NULL); return; } upd_page("Looking for a new version", look_stop, false); upd_shown = -1; look_soons = 0; upd_timer = lv_timer_create(look_tick, 200, NULL); newer_start(NEWER_LOOK); }
#endif
#if CONFIG_PUCK_AWAY
/* On the small Jonemo all of that is in the updater, so this one only goes there */
static void upd_away(int what, lv_event_cb_t back) {
    if (upd_would_lose()) { upd_waits(back); return; } lv_refr_now(NULL); display_backlight(0); if (newer_away(what)) return;
    display_backlight(setting_brightness()); screen_note(MOOD_CARE, "Not this time", "Put the newest version on over the cable once, at jonemo.com/install.", back);
}
static void upd_offer(lv_event_cb_t back, bool goes) { upd_away(goes ? AWAY_TAKE : AWAY_ASK, back); }
static void screen_update(lv_event_t *e) { upd_away(AWAY_FILE, screen_upd); }
static void screen_net_new(lv_event_t *e) { upd_away(AWAY_WIFI, screen_upd); }
static void screen_look(lv_event_t *e) { if (net_known(NULL, 0)) upd_away(AWAY_LOOK, screen_upd); else screen_net_new(NULL); }
#endif


/* ---------------- screen light ---------------- */
static lv_obj_t *bright_pct;
static void big_bright_ev(lv_event_t *e) {
    lv_obj_t *a = lv_event_get_target(e);
    lv_event_code_t c = lv_event_get_code(e);
    int v = ((int)lv_arc_get_value(a) + 2) / 5 * 5;          /* 5% steps */
    if (v < 5) v = 5;
    if (c == LV_EVENT_VALUE_CHANGED) { lv_arc_set_value(a, v); display_backlight(v); lv_label_set_text_fmt(bright_pct, "%d%%", v); }
    else if (c == LV_EVENT_RELEASED) setting_save_brightness(v);
}
static void screen_settings(lv_event_t *e);
static void screen_set_saver(lv_event_t *e);

static void screen_clock(lv_event_t *e);
static void screen_brightness(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    lv_obj_t *a = lv_arc_create(s);
    lv_obj_set_size(a, 320, 320); lv_obj_center(a);
    lv_arc_set_rotation(a, 135);
    lv_arc_set_bg_angles(a, 0, 270);
    lv_arc_set_range(a, 0, 100);                          /* 0 to 100 along the arc, so 50 is its middle; 5 is the least */
    lv_arc_set_value(a, setting_brightness());
    lv_obj_set_style_arc_color(a, QUIET, LV_PART_MAIN);
    lv_obj_set_style_arc_color(a, LIGHT, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(a, 16, LV_PART_MAIN);
    lv_obj_set_style_arc_width(a, 16, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(a, LIGHT, LV_PART_KNOB);
    lv_obj_set_style_pad_all(a, 6, LV_PART_KNOB);
    lv_obj_add_event_cb(a, big_bright_ev, LV_EVENT_ALL, NULL);
    lv_obj_t *t = text(s, "Brightness", &lv_font_montserrat_16, 200);
    lv_obj_align(t, LV_ALIGN_CENTER, 0, -46);
    bright_pct = text(s, "", &lv_font_montserrat_28, 200);
    lv_label_set_text_fmt(bright_pct, "%d%%", setting_brightness());
    lv_obj_align(bright_pct, LV_ALIGN_CENTER, 0, -8);
    add_back(s, settings_back);  /* in the ring's gap at the bottom */
    show(s);
}

/* ---------------- type your words, with a letter ring ---------------- */
/* The 26 letters sit still round the rim, A just left of 12 o'clock and Z just right of it. Touch the rim
   and the letter under the finger swells, like the Mac's Dock, its neighbours a little; slide along the rim
   to move it, and lift to write that letter. Only letters that can come next in a BIP-39 word are lit; the
   rest are grey and do nothing. The words that still fit show in the middle (15 or fewer
   ones after one letter, all of them after two, scrolling if they don't fit): tap one, or keep typing. Four letters always settle the word, and often
   fewer: then the word is written for you. */
#define TW_STEP 15.0f                                  /* degrees between letters on the left-edge arc */
#define TW_MID (90.0f)                                  /* the arc's middle: 3 o'clock (on the right, like the iPhone's index) */
#define TW_HALF 62.0f                                   /* the arc reaches this far up and down from its middle */
#define TW_BAND 44                                       /* the letter ring, from the screen's edge inwards */
#define TW_R (LCD_R - TW_BAND / 2)                       /* the letters' centre line */
#define TW_MAXC 30                                     /* the most words shown in the middle; scroll for the rest */
static int tw_count, tw_n, tw_hover = -1;
static char tw_words[300], tw_pre[12];
static bool tw_ok[26];
static lv_obj_t *tw_lab[26], *tw_word, *tw_pre_l, *tw_bubble, *tw_box, *tw_big, *tw_big_l;
static const char *tw_cand_w[TW_MAXC];
static void screen_type(void);
static void tw_open_list(lv_event_t *e);

static float tw_wrap(float a) { while (a > 180) a -= 360; while (a <= -180) a += 360; return a; }
/* The letters on a quarter arc along the left edge, not the whole ring (the A-B-C columns stay). The
   letters slide along the arc under a finger, 1:1; a tap on one writes it. tw_scroll is the letter at the middle. */
static float tw_scroll = 3.0f, tw_s0, tw_a0; static bool tw_drag, tw_down;
static float tw_base(int i) { return TW_MID + (i - tw_scroll) * TW_STEP; }    /* degrees clockwise from 12 o'clock */
static bool tw_shown(int i) { return fabsf(tw_base(i) - TW_MID) <= TW_HALF - 4; }
static int tw_matches(const char *pre, const char **out, int max) {   /* BIP-39 words starting with pre */
    int n = 0, l = (int)strlen(pre);
    for (int i = 0; i < BIP39_WORD_COUNT; i++) {
        const char *w = mnemonic_get_word(i);
        if (!strncmp(w, pre, l)) { if (n < max) out[n] = w; n++; }
    }
    return n;
}
/* How much of a letter on the ring shows, off degrees from the ring's middle. One that doesn't is put away and not moved: all of them moving at once had the whole screen drawn each time */
static bool ring_shows(lv_obj_t *l, float off) {
    const lv_opa_t o = off > TW_HALF - 4 ? 0 : off > TW_HALF - 20 ? (lv_opa_t)(255 * (TW_HALF - 4 - off) / 16) : 255; if (!o) { if (!lv_obj_has_flag(l, LV_OBJ_FLAG_HIDDEN)) lv_obj_add_flag(l, LV_OBJ_FLAG_HIDDEN); return false; }
    if (lv_obj_has_flag(l, LV_OBJ_FLAG_HIDDEN)) lv_obj_remove_flag(l, LV_OBJ_FLAG_HIDDEN); if (lv_obj_get_style_opa(l, 0) != o) lv_obj_set_style_opa(l, o, 0); return true;
}
static void tw_paint(void) {
    for (int i = 0; i < 26; i++) {
        if (!ring_shows(tw_lab[i], fabsf(tw_base(i) - TW_MID))) continue;   /* letters fade out toward the arc's rounded ends */
        int d = tw_hover < 0 ? 9 : abs(i - tw_hover);
        const lv_font_t *f = d == 0 ? &lv_font_montserrat_28 : d == 1 ? &lv_font_montserrat_20 : &lv_font_montserrat_16;
        float r = d == 0 ? TW_R - 10 : d == 1 ? TW_R - 3 : TW_R, a = tw_base(i) * (float)M_PI / 180.0f;
        if (lv_obj_get_style_text_font(tw_lab[i], 0) != f) lv_obj_set_style_text_font(tw_lab[i], f, 0);
        const int top = (36 - lv_font_get_line_height(f)) / 2; if (lv_obj_get_style_pad_top(tw_lab[i], 0) != top) lv_obj_set_style_pad_top(tw_lab[i], top, 0);
        lv_obj_set_pos(tw_lab[i], (int)lrintf(LCD_R + sinf(a) * r) - 18, (int)lrintf(LCD_R - cosf(a) * r) - 18);
        const lv_color_t ink = !tw_ok[i] ? lv_color_mix(LIGHT, NAVY, 62) : d == 0 ? NAVY : LIGHT; if (!lv_color_eq(lv_obj_get_style_text_color(tw_lab[i], 0), ink)) lv_obj_set_style_text_color(tw_lab[i], ink, 0);
    }
    if (tw_hover < 0) lv_obj_add_flag(tw_bubble, LV_OBJ_FLAG_HIDDEN);
    else {                                               /* a round light behind the letter under the finger */
        float a = tw_base(tw_hover) * (float)M_PI / 180.0f, r = TW_R - 10;
        lv_obj_set_pos(tw_bubble, (int)lrintf(LCD_R + sinf(a) * r) - 25, (int)lrintf(LCD_R - cosf(a) * r) - 25);
        lv_obj_set_style_bg_color(tw_bubble, tw_ok[tw_hover] ? LIGHT : QUIET, 0);
        lv_obj_remove_flag(tw_bubble, LV_OBJ_FLAG_HIDDEN);
    }
    if (tw_big) {                                        /* the finger hides the letter, so it shows big in the middle too */
        if (tw_hover < 0) lv_obj_add_flag(tw_big, LV_OBJ_FLAG_HIDDEN);
        else {
            char t[2] = { (char)('A' + tw_hover), 0 };
            lv_label_set_text(tw_big_l, t);
            lv_obj_set_style_bg_color(tw_big, tw_ok[tw_hover] ? LIGHT : QUIET, 0);
            lv_obj_set_style_bg_grad_color(tw_big, tw_ok[tw_hover] ? lv_color_darken(LIGHT, 40) : lv_color_darken(QUIET, 40), 0);
            lv_obj_set_style_text_color(tw_big_l, tw_ok[tw_hover] ? NAVY : lv_color_mix(LIGHT, NAVY, 117), 0);
            lv_obj_remove_flag(tw_big, LV_OBJ_FLAG_HIDDEN);
        }
    }
}
#define TT_Y 158                                         /* the middle of the typing screen's word window */
static void tw_cand_cb(lv_event_t *e);
static void tw_big_gone(lv_event_t *e) { tw_big = tw_big_l = NULL; }
static lv_obj_t *tw_troll, *tw_hint, *tw_mid_l;   /* the typing screen's carousel of words; hint; middle button's label */
static EXT_RAM_BSS_ATTR char tw_ropts[3000];
static void tw_troll_gone(lv_event_t *e) { tw_troll = tw_hint = tw_mid_l = NULL; }
static void tw_add_word(const char *w);
/* The wheel in the arc: the words that fit once there are letters, and before that the letters round the edge */
#define TW_EACH (TW_STEP * (float)M_PI / 180 * TW_R / LCD_F)
static void aw_type(lv_obj_t *o, turns_t *q) { if (tw_pre[0]) aw_car(o, q); else *q = (turns_t){ tw_scroll * TW_EACH, 0, 25 * TW_EACH, TW_EACH }; }
static void aw_type_to(lv_obj_t *o, float at, bool done) { if (tw_pre[0]) aw_car_to(o, at, done); else { tw_scroll = LV_CLAMP(0.0f, at / TW_EACH, 25.0f); tw_hover = -1; tw_paint(); } }
#define TYPE_BG (scr_bg ? scr_bg : PAL(0, 1))           /* the screen's own colour, as its writing: it was always the base's, so in another pair the words hardly showed */                                 /* one flat shade, so the fades have no edge */
static void tw_use_or_list(lv_event_t *e) {
    if (tw_pre[0] && tw_troll) { char w[16]; carousel_line(tw_troll, w, sizeof w); tw_add_word(w); }
    else tw_open_list(e);
}
static void tw_refresh(void) {
    char t[12];
    for (int i = 0; i < 26; i++) {
        snprintf(t, sizeof t, "%s%c", tw_pre, 'a' + i);
        const char *w[1];
        tw_ok[i] = tw_matches(t, w, 1) > 0;
    }
    lv_label_set_text_fmt(tw_word, "Word %d of %d", tw_n + 1, tw_count);
    lv_label_set_text(tw_pre_l, tw_pre[0] ? tw_pre : "_");
    int l = (int)strlen(tw_pre);                          /* every word that fits the letters so far, under the window */
    size_t o = 0; int n = 0;
    if (l) for (int i = 0; i < BIP39_WORD_COUNT; i++) {
        const char *w = mnemonic_get_word(i);
        if (strncmp(w, tw_pre, l)) continue;
        o += (size_t)snprintf(tw_ropts + o, sizeof tw_ropts - o, "%s%s", o ? "\n" : "", w); n++;
    }
    if (tw_troll) {
        if (n) carousel_fill(tw_troll, tw_ropts, 0);
        if (n) lv_obj_remove_flag(tw_troll, LV_OBJ_FLAG_HIDDEN); else lv_obj_add_flag(tw_troll, LV_OBJ_FLAG_HIDDEN);
        if (tw_hint) { if (n) lv_obj_add_flag(tw_hint, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(tw_hint, LV_OBJ_FLAG_HIDDEN); }
        if (tw_mid_l) lv_label_set_text(tw_mid_l, n ? "Use" : "List");   /* the middle button takes the word in the window */
    }
    tw_paint();
}
static void tw_finish(void);
static void tw_add_word(const char *w) {
    size_t l = strlen(tw_words);
    snprintf(tw_words + l, sizeof tw_words - l, "%s%s", l ? " " : "", w);
    tw_n++; tw_pre[0] = 0;
    click_play();
    if (tw_n >= tw_count) { tw_finish(); return; }
    tw_refresh();
}
static void tw_letter(int i) {
    if (!tw_ok[i]) return;
    size_t l = strlen(tw_pre);
    if (l + 1 >= sizeof tw_pre) return;
    tw_pre[l] = 'a' + i; tw_pre[l + 1] = 0;
    click_play();                                         /* even when the letters leave one word, it waits for a tap on it */
    tw_refresh();
}
static void tw_back(lv_event_t *e) {
    size_t l = strlen(tw_pre);
    if (l) tw_pre[l - 1] = 0;
    else if (tw_n) {                                      /* take the last word back */
        char *sp = strrchr(tw_words, ' ');
        if (sp) *sp = 0; else tw_words[0] = 0;
        tw_n--;
    }
    tw_refresh();
}
static bool tw_practice;                                  /* from Settings: type words to try the ring; nothing is read, kept or saved */
static void tw_cancel(lv_event_t *e) { memzero(tw_words, sizeof tw_words); memzero(tw_pre, sizeof tw_pre); screen_type_count(NULL); }   /* one screen back: how many words */
static void tw_cand_cb(lv_event_t *e) {
    int k = (int)(intptr_t)lv_event_get_user_data(e);
    if (k >= 0 && k < TW_MAXC && tw_cand_w[k]) tw_add_word(tw_cand_w[k]);
}
static int tw_letter_at(lv_point_t p) {                  /* the letter under a finger on the rim, or -1 */
    float rx = p.x - LCD_R, ry = p.y - LCD_R;
    if (rx * rx + ry * ry < (LCD_R - TW_BAND - 18) * (LCD_R - TW_BAND - 18)) return -1;
    float a = atan2f(rx, -ry) * 180.0f / (float)M_PI, bd = 999; int pick = -1;
    if (fabsf(tw_wrap(a - TW_MID)) > TW_HALF + 6) return -1;   /* only the arc on the left */
    for (int i = 0; i < 26; i++) { if (!tw_shown(i)) continue; float d = fabsf(tw_wrap(tw_base(i) - a)); if (d < bd) { bd = d; pick = i; } }
    return bd <= TW_STEP * 0.6f ? pick : -1;
}
static void tw_touch(lv_event_t *e) {                    /* the rim: swell the letter under the finger, write it on lifting */
    lv_event_code_t c = lv_event_get_code(e);
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float rx = p.x - LCD_R, ry = p.y - LCD_R, a = atan2f(rx, -ry) * 180.0f / (float)M_PI;
    if (c == LV_EVENT_PRESSED) {
        tw_down = tw_letter_at(p) >= 0 || (rx * rx + ry * ry > (LCD_R - TW_BAND - 18) * (LCD_R - TW_BAND - 18) && fabsf(tw_wrap(a - TW_MID)) <= TW_HALF + 6);
        tw_drag = false; tw_s0 = tw_scroll; tw_a0 = a;
        tw_hover = tw_letter_at(p); tw_paint(); return;
    }
    if (c == LV_EVENT_PRESSING) {
        if (!tw_down) return;
        float da = tw_wrap(a - tw_a0);
        if (!tw_drag && fabsf(da) > 5) { tw_drag = true; tw_hover = -1; }
        if (tw_drag) {                                    /* the letters move with the finger */
            tw_scroll = LV_CLAMP(0.0f, tw_s0 - da / TW_STEP, 25.0f);
            tw_paint();
        }
        return;
    }
    if (c == LV_EVENT_RELEASED) {
        if (tw_drag) { tw_scroll = roundf(tw_scroll); tw_drag = false; tw_hover = -1; tw_paint(); return; }   /* settles on a letter */
        int h = tw_hover; tw_hover = -1; if (h >= 0) tw_letter(h); tw_paint();
    }
    else if (c == LV_EVENT_PRESS_LOST) { tw_hover = -1; tw_drag = false; tw_scroll = roundf(tw_scroll); tw_paint(); }
}
static void screen_type(void) {
    lv_obj_t *s = new_screen(); pad_room();
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s, tw_touch, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, tw_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, tw_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, tw_touch, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_t *band = lv_arc_create(s);                    /* the letter ring, right out to the edge */
    lv_obj_set_size(band, 2 * LCD_R, 2 * LCD_R); lv_obj_center(band);
    lv_arc_set_bg_angles(band, (uint16_t)(360 - TW_HALF), (uint16_t)TW_HALF);   /* the left quarter, rounded ends */
    lv_obj_remove_style(band, NULL, LV_PART_KNOB); lv_obj_remove_style(band, NULL, LV_PART_INDICATOR);
    lv_obj_remove_flag(band, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(band, QUIET, LV_PART_MAIN);
    lv_obj_set_style_arc_width(band, TW_BAND, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(band, true, LV_PART_MAIN);
    tw_bubble = lv_obj_create(s);
    lv_obj_set_size(tw_bubble, 50, 50); lv_obj_set_style_radius(tw_bubble, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(tw_bubble, 0, 0);
    lv_obj_remove_flag(tw_bubble, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    for (int i = 0; i < 26; i++) {
        char t[2] = { (char)('A' + i), 0 };
        tw_lab[i] = lv_label_create(s);
        lv_obj_set_size(tw_lab[i], 36, 36);
        lv_obj_set_style_text_align(tw_lab[i], LV_TEXT_ALIGN_CENTER, 0);
        lv_label_set_text(tw_lab[i], t);
        lv_obj_remove_flag(tw_lab[i], LV_OBJ_FLAG_CLICKABLE);
    }
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);  /* one flat shade (no sharp lines) */
    lv_obj_set_style_bg_color(s, lv_color_hex(TYPE_BG), 0);
    tw_word = text(s, "", &lv_font_montserrat_12, 160);
    lv_obj_set_style_text_color(tw_word, SOFT, 0);
    lv_obj_align(tw_word, LV_ALIGN_TOP_MID, 0, 54);
    tw_pre_l = text(s, "", &lv_font_montserrat_28, 200);   /* every letter typed for this word, not just the last */
    lv_obj_align(tw_pre_l, LV_ALIGN_TOP_MID, 0, 64);
    lv_obj_add_flag(tw_pre_l, LV_OBJ_FLAG_CLICKABLE);    /* tap the letters for the word list */
    lv_obj_add_event_cb(tw_pre_l, tw_open_list, LV_EVENT_CLICKED, NULL);
    tw_troll = carousel_make(s, LCD_R, TT_Y, &(carousel){ .up = true, .runs = true, .wide = 210, .lines = "", .ink = LIGHT }, 0);   /* the words that fit */
    lv_obj_add_event_cb(tw_troll, tw_troll_gone, LV_EVENT_DELETE, NULL);
    tw_hint = text(s, "Tap a letter on the right, or slide them for more", &lv_font_montserrat_14, 170);
    lv_obj_set_style_text_color(tw_hint, MUTED, 0);
    lv_obj_align(tw_hint, LV_ALIGN_TOP_MID, 0, TT_Y - 14);
    static const char *const bl[2] = { LV_SYMBOL_BACKSPACE, "List" };
    lv_event_cb_t bc[2] = { tw_back, tw_use_or_list };
    for (int i = 0; i < 2; i++) {                         /* back one letter (or word), and the word list: resting on the bottom arc, which leaves */
        lv_obj_t *b = button(s, bl[i], bc[i], LV_EVENT_CLICKED, i != 1);
        int cx = LCD_R + (i ? 36 : -36), cy = DOME_TOP - RB_GAP - 32;
        lv_obj_set_size(b, 64, 64); lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_border_width(b, 0, 0);
        lv_obj_set_style_bg_color(b, i == 1 ? LIGHT : QUIET, 0);
        lv_obj_set_style_text_color(lv_obj_get_child(b, 0), i == 1 ? NAVY : LIGHT, 0);
        lv_obj_add_flag(b, LV_OBJ_FLAG_ADV_HITTEST);
        lv_obj_set_style_text_font(lv_obj_get_child(b, 0), i == 1 ? &lv_font_montserrat_16 : &lv_font_montserrat_20, 0);
        lv_obj_align(b, LV_ALIGN_TOP_LEFT, cx - 32, cy - 32);
        lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0);
        if (i == 1) tw_mid_l = lv_obj_get_child(b, 0);
        pad_lift(b, PAD_LIFT);
    }
    arc_turns(1, tw_troll, aw_type, aw_type_to);
    add_back(s, tw_cancel);                                /* Leaving is the bottom arc, no small round X */
    tw_big = lv_obj_create(s);                           /* the letter under the finger, big in the middle, over the words */
    lv_obj_set_size(tw_big, 120, 120); lv_obj_center(tw_big);
    lv_obj_set_style_radius(tw_big, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_border_width(tw_big, 0, 0);
    lv_obj_set_style_bg_grad_dir(tw_big, LV_GRAD_DIR_VER, 0);
    lv_obj_remove_flag(tw_big, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    tw_big_l = lv_label_create(tw_big);
    lv_obj_set_style_text_font(tw_big_l, &lv_font_montserrat_48, 0); lv_obj_center(tw_big_l);
    lv_obj_add_flag(tw_big, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_event_cb(tw_big, tw_big_gone, LV_EVENT_DELETE, NULL);
    tw_hover = -1;
    tw_refresh();
    guide_here(GD_S_SCREEN_TYPE); show(s);
}
/* The word list, in columns: one column for each first letter (or the words that fit the letters typed so
   far). The next columns peek in at the sides with their letters: swipe left or right, or tap a side, for the
   next letter's column; up and down to move in it. The word in the middle band is the one Use word takes. */
static lv_obj_t *tw_roller, *tw_head;
static lv_point_t tw_sw0;
static char *tw_list, tw_lpre[12];
static void tw_build_list(void);
static void tw_list_use(lv_event_t *e) {
    char w[16]; carousel_line(tw_roller, w, sizeof w);
    free(tw_list); tw_list = NULL; lv_anim_delete(&tw_sw0, NULL); tw_roller = tw_head = NULL;
    screen_type();
    tw_add_word(w);
}
static void tw_list_back(lv_event_t *e) { free(tw_list); tw_list = NULL; lv_anim_delete(&tw_sw0, NULL); tw_roller = tw_head = NULL; screen_type(); }
static char tw_next_letter(char c, int step);
/* The column follows the finger sideways: let go past a third of the way (or with a flick) and it slides
   off and the next letter's column slides in; otherwise it springs back. */
static lv_point_t tw_swp; static int64_t tw_swt; static int tw_swmode, tw_slide_in;   /* 0 undecided, 1 sideways, 2 up and down */
#define TW_COL_GAP 125                                   /* the distance between the columns, and their headings */
#define TW_WIN_Y 164
static lv_obj_t *tw_side_o[4];                           /* the side columns' headings and words, which move with the drag */
static void tw_col_x(void *v, int32_t x) {
    if (tw_roller) lv_obj_set_style_translate_x(tw_roller, x, 0);
    if (tw_head) lv_obj_set_style_translate_x(tw_head, x, 0);
    for (int k = 0; k < 4; k++) if (tw_side_o[k]) lv_obj_set_style_translate_x(tw_side_o[k], x, 0);
}
static void tw_side_gone(lv_event_t *e) { for (int k = 0; k < 4; k++) if (tw_side_o[k] == lv_event_get_target(e)) tw_side_o[k] = NULL; }
static void tw_col_next(lv_anim_t *a) {
    int dir = (int)(intptr_t)lv_anim_get_user_data(a);
    tw_lpre[0] = tw_next_letter(tw_lpre[0], dir); tw_lpre[1] = 0;
    click_play();
    tw_slide_in = 0;
    show_anim = LV_SCR_LOAD_ANIM_NONE;                    /* the next column is already in the middle: swap straight in, no fade */
    tw_build_list();
}
static void tw_col_anim(int from, int to, int dir) {
    lv_anim_t a; lv_anim_init(&a);
    lv_anim_set_var(&a, &tw_sw0); lv_anim_set_exec_cb(&a, tw_col_x);
    lv_anim_set_values(&a, from, to); lv_anim_set_duration(&a, 170);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);       /* settles into place, no overshoot */
    if (dir) { lv_anim_set_user_data(&a, (void *)(intptr_t)dir); lv_anim_set_completed_cb(&a, tw_col_next); }
    lv_anim_start(&a);
}
static void tw_col_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p);
    int64_t now = esp_timer_get_time();
    if (c == LV_EVENT_PRESSED) { tw_sw0 = tw_swp = p; tw_swt = now; tw_swmode = 0; lv_anim_delete(&tw_sw0, NULL); return; }
    int dx = p.x - tw_sw0.x, dy = p.y - tw_sw0.y;
    if (c == LV_EVENT_PRESSING) {
        if (!tw_swmode && (LV_ABS(dx) > 10 || LV_ABS(dy) > 10)) tw_swmode = LV_ABS(dx) > LV_ABS(dy) ? 1 : 2;
        if (tw_swmode == 1) tw_col_x(NULL, dx);         /* the roller only scrolls up and down, so sideways is ours */
        if (now - tw_swt > 40000) { tw_swp = p; tw_swt = now; }
        return;
    }
    if ((c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) && tw_swmode == 1) {
        tw_swmode = 0;
        float ms = (now - tw_swt) / 1000.0f, v = ms > 1 ? (p.x - tw_swp.x) / ms : 0;   /* pixels a millisecond */
        bool go = LV_ABS(dx) > 90 || (LV_ABS(dx) > 30 && fabsf(v) > 0.5f && (v < 0) == (dx < 0));
        if (go) tw_col_anim(dx, dx < 0 ? -TW_COL_GAP : TW_COL_GAP, dx < 0 ? 1 : -1);   /* slide the next column into the middle */
        else tw_col_anim(dx, 0, 0);                       /* not far enough: spring back */
    }
}
/* Sideways on the pad: the column beside this one, one at a time */
static void aw_col(lv_obj_t *o, turns_t *q) { const float one = TW_COL_GAP / LCD_F; *q = (turns_t){ 0, -one - .1f, one + .1f, one }; }   /* a little past it, so that its arrow stays as it was on the way */
static void aw_col_to(lv_obj_t *o, float at, bool done) {
    const int x = -(int)lrintf(at * LCD_R); if (!done || LV_ABS(x) < TW_COL_GAP / 2) { tw_col_x(NULL, done ? 0 : x); return; }
    tw_lpre[0] = tw_next_letter(tw_lpre[0], x < 0 ? 1 : -1); tw_lpre[1] = 0; click_play(); tw_slide_in = 0; show_anim = LV_SCR_LOAD_ANIM_NONE; tw_build_list();
}
static void tw_open_list(lv_event_t *e) {
    snprintf(tw_lpre, sizeof tw_lpre, "%s", tw_pre[0] ? tw_pre : "a");
    tw_build_list();
}
static char tw_next_letter(char c, int step) {           /* the next letter some word starts with */
    for (int k = 0; k < 26; k++) {
        c = (char)('a' + ((c - 'a' + step) % 26 + 26) % 26);
        char t[2] = { c, 0 }; const char *w[1];
        if (tw_matches(t, w, 1)) break;
    }
    return c;
}
static void tw_side_tap(lv_event_t *e) {
    tw_lpre[0] = tw_next_letter(tw_lpre[0], (int)(intptr_t)lv_event_get_user_data(e)); tw_lpre[1] = 0;
    click_play(); tw_build_list();
}
static void tw_build_list(void) {
    size_t l = strlen(tw_lpre), cap = 256 * 9;   /* the longest column, S, has 250 words of 8 letters at most */
    if (!tw_list) tw_list = malloc(cap);
    if (!tw_list) return;
    size_t o = 0;
    for (int i = 0; i < BIP39_WORD_COUNT; i++) {
        const char *w = mnemonic_get_word(i);
        if (strncmp(w, tw_lpre, l)) continue;
        o += (size_t)snprintf(tw_list + o, cap - o, "%s%s", o ? "\n" : "", w);
    }
    lv_obj_t *s = new_screen(); pad_room();
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(s, tw_col_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[k], NULL);
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);  /* one flat shade on this screen */
    lv_obj_set_style_bg_color(s, lv_color_hex(TYPE_BG), 0);
    for (int k = 0; k < 2; k++) {                         /* the columns either side, like a spreadsheet: their heading and their first words */
        char c = tw_next_letter(tw_lpre[0], k ? 1 : -1), hb[2] = { (char)(c - 32), 0 }; static char side[2][48]; size_t o = 0; int n = 0;
        for (int i = 0; i < BIP39_WORD_COUNT && n < 3; i++) {
            const char *w = mnemonic_get_word(i);
            if (w[0] == c) o += (size_t)snprintf(side[k] + o, sizeof side[k] - o, "%s%s", n++ ? "\n" : "", w);
        }
        int cx = k ? TW_COL_GAP : -TW_COL_GAP;            /* each column sits exactly where it will be once it is in the middle */
        lv_obj_t *h = tw_side_o[k * 2] = text(s, hb, &lv_font_montserrat_28, 60);   /* its heading, level with ours */
        lv_obj_set_style_text_color(h, lv_color_mix(LIGHT, NAVY, 117), 0);
        lv_obj_align(h, LV_ALIGN_TOP_MID, cx, 54);
        lv_obj_t *f = tw_side_o[k * 2 + 1] = carousel_make(s, LCD_R + cx, TW_WIN_Y, &(carousel){ .up = true, .five = true, .wide = 210, .lines = side[k], .n = n, .ink = MUTED }, 0);   /* and its first words, as they will stand there */
        lv_obj_remove_flag(f, LV_OBJ_FLAG_CLICKABLE);
        for (int j = 0; j < 2; j++) lv_obj_add_event_cb(tw_side_o[k * 2 + j], tw_side_gone, LV_EVENT_DELETE, NULL);
    }
    for (int k = 0; k < 2; k++) {                         /* tap either side for that column (no shading) */
        lv_obj_t *p = lv_obj_create(s);
        lv_obj_remove_style_all(p);
        lv_obj_set_size(p, 80, 2 * LCD_R); lv_obj_align(p, k ? LV_ALIGN_RIGHT_MID : LV_ALIGN_LEFT_MID, 0, 0);
        lv_obj_add_flag(p, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p, tw_side_tap, LV_EVENT_CLICKED, (void *)(intptr_t)(k ? 1 : -1));
    }
    char up[12]; snprintf(up, sizeof up, "%s", tw_lpre); for (char *q = up; *q; q++) *q = (char)(*q - 32);
    lv_obj_t *h = tw_head = text(s, up, &lv_font_montserrat_28, 200);    /* the column's letter, as a heading */
    lv_obj_align(h, LV_ALIGN_TOP_MID, 0, 54);                 /* in one row with the side columns' headings */
    lv_obj_t *t = text(s, "", &lv_font_montserrat_12, 200);
    lv_label_set_text_fmt(t, "Word %d of %d", tw_n + 1, tw_count);
    lv_obj_set_style_text_color(t, SOFT, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 37);
    tw_roller = carousel_make(s, LCD_R, TW_WIN_Y, &(carousel){ .up = true, .five = true, .runs = true, .wide = 210, .ink = LIGHT, .lines = "" }, 0);
    carousel_fill(tw_roller, tw_list, 0);
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(tw_roller, tw_col_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[k], NULL);
    arc_turns(0, tw_head, aw_col, aw_col_to); arc_turns(1, tw_roller, aw_car, aw_car_to); add_back(s, tw_list_back); side_circle(s, false, false, STY_SIDE_LOW, "Use", LIGHT, NAVY, tw_list_use);   /* below the next column's words */   /* Back to the letters, or use this word */
    show(s);
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) {   /* flat buttons too, for now */
        lv_obj_t *b = lv_obj_get_child(s, i);
        if (lv_obj_check_type(b, &lv_button_class)) lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0);
    }
    if (tw_slide_in) { int from = tw_slide_in * 160; tw_slide_in = 0; tw_col_x(NULL, from); tw_col_anim(from, 0, 0); }   /* the new column slides in */
}

static void tw_start(int count) { tw_count = count; tw_n = 0; tw_words[0] = 0; tw_pre[0] = 0; screen_type(); }
static void practice_done(lv_event_t *e) { tw_practice = false; screen_set_extras(NULL); }
static void tw_finish(void) {
    if (tw_practice) {                                    /* say whether they'd make a seed, then forget them */
        bool ok = mnemonic_check(tw_words);
        memzero(tw_words, sizeof tw_words);
        lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, ok ? MOOD_GOOD : MOOD_CARE);
        text(c, "Practice done", &lv_font_montserrat_28, 240);
        text(c, ok ? "Those words make a valid seed. Nothing was saved." : "Those words don't make a valid seed: the last word is a check on the others. Nothing was saved.", &lv_font_montserrat_16, 240);
        add_back(s, practice_done);
        show(s);
        return;
    }
    char *w = malloc(400);
    if (!w) return;
    snprintf(w, 400, "%s", tw_words);
    memzero(tw_words, sizeof tw_words);
    if (!mnemonic_check(w)) {
        memzero(w, 400); free(w);
        screen_note(MOOD_CARE, "Check the words", "Those words don't make a valid seed: the last word is a check on the others. Compare each word with your paper.", screen_type_count);
        return;
    }
    confirm_seed(w, "Seed typed");
}

/* ---------------- menus: a list you swipe anywhere ---------------- */
/* As on round watches: one column of big rows; swipe up or down anywhere on the screen, the row nearest
   the middle is biggest and brightest and the others shrink and fade towards the edge (round_scroll);
   tap a row to open it. */


static int menu_arg;                                    /* the arg of the row last tapped */
/* Like a watch's touch bezel (Galaxy Watch): a finger moving round the rim, the outer 40 pixels, turns the
   list, clockwise for further down. Inside the rim, ordinary up and down swipes scroll as before. */
static float rim_last, rim_turned;
static bool rim_on;
static void rim_ev(lv_event_t *e) {
    lv_obj_t *c = lv_event_get_current_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active();
    if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p);
    float dx = p.x - LCD_R, dy = p.y - LCD_R;
    if (code == LV_EVENT_PRESSED) {
        rim_turned = 0;
        rim_on = dx * dx + dy * dy > (float)(LCD_R - 40) * (LCD_R - 40);
        if (rim_on) { rim_last = atan2f(dy, dx); lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE); }
    } else if (code == LV_EVENT_PRESSING && rim_on) {
        float a = atan2f(dy, dx), d = a - rim_last;
        if (d > 3.14159f) d -= 6.28318f;
        if (d < -3.14159f) d += 6.28318f;
        rim_last = a; rim_turned += fabsf(d);
        int px = (int)(d * 150);
        if (px) lv_obj_scroll_by_bounded(c, 0, -px, LV_ANIM_OFF);
    } else if ((code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) && rim_on) {
        rim_on = false;
        lv_obj_add_flag(c, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_update_snap(c, LV_ANIM_ON);
    }
}
static void menu_go(const menu_item *it, lv_event_t *e) { click_play(); menu_arg = it->arg; it->go(e); }
static void menu_tap(lv_event_t *e) {
    if (rim_turned > 0.15f) { rim_turned = 0; return; }   /* that was a turn of the rim, not a tap */
    menu_go(lv_event_get_user_data(e), e);
}
/* ---------------- the way from one screen to the next ----------------
   One move for all of them, z 0 to 1. The circles are on a wheel: the new screen comes over the old one out of its own circle, or from below for Back, and gets as
   big as the glass; the old one goes up over the top and behind, a little smaller and darker; then it comes back from below as the bottom arc, in its own colour.
   Back is the same move again, with what was on that screen where it was left. js/circle.js drawFilm() is the same, with the same numbers, shared/styles.js
   wheel and map.way. film.c draws it, on a screen of its own; what is on the two screens comes from a picture of each. */
void lv_inv_area(lv_display_t *disp, const lv_area_t *area_p);   /* LVGL's own: with NULL, nothing waits to be drawn */
typedef struct { float x, y, r, lx, ly; bool rim; } spot_t; /* a circle at rest; lx, ly: where the fall that brought it there ends */
typedef struct { lv_obj_t *scr; bool map, arc, own; int n; spot_t at[CIRCLES_MAX]; words_t head; float eye; lv_color_t top, low, ink; const circle_fall *fall; float arc_top; lv_obj_t *arc_o, *drawn[2]; /* its own arc, and what the film draws itself: its name and his two eyes. Kept from then, as the next screen has its own by the time of the picture */ } scene_t;   /* what is on a screen. map: one of circles; arc, own: it has an arc, one that is not the way back */
static scene_t left;                                         /* the screen being left, as it stood */
static void scene_of(lv_obj_t *s, scene_t *q); static void mm_rest(lv_obj_t *s); static void look_door(void); static came_t came_ball(int k); static came_t came_arc(void); static void film_tapped(lv_obj_t *s, lv_point_t p);   /* further down */
typedef struct { lv_obj_t *s; uint16_t *px; int row; bool done; uint16_t *cut; float cx, cy; int cw, ch; } shot_t;   /* the picture of a screen, drawn a few rows at a time; its arc once more below it (ARC_ROWS); cut: what stands with its name */
#define ARC_ROWS (2 * LCD_R - STY_PAD_TOP_PX + 1)           /* the tallest one a film shows */
typedef struct { int n; film_word w[8]; float a[8][2], b[8][2], k0, k1; bool pair, joins; words_t from, to; } wset_t;   /* the words of a name, from the way they stand in one place to the way they stand in another. a, b: from the middle of it; k0, k1: their size; joins: they come onto one line */
static struct {
    lv_obj_t *net, *disc; lv_color_t dye;                   /* the plain way, below; dye: its colour now */
    bool on, up, pulled, known; lv_obj_t *scr, *from, *to; film_t *f; scene_t q[2]; shot_t shot[2]; came_t door; uint16_t *logo; int logo_w;   /* q, shot: the old screen's and the new one's; up: the way back, where the new screen comes from below as it was left; known: both are there; door: the circle the new one comes out of, the arc on the way back */
    float s, d, s0, v, D, t, z0, z1; uint32_t last; lv_timer_t *timer; wset_t says, head; bool tap, swipe; lv_point_t tap_at; } fm;   /* s: how far, 0 to 1; z0, z1: where on the way the new screen got known, and its picture was ready; says: the door's name, head: the new screen's alone */
static bool show_on(void); static void him_turned(void); static bool him_tapped(lv_point_t p); static void show_here(lv_obj_t *s, lv_event_cb_t go);   /* his show, at the end of this file */
static bool him_no_eyes;                                    /* the film draws his two eyes itself, so this picture is without them */
static words_t head_at; static lv_obj_t *head_scr, *head_l; static float head_eye;   /* the title of the screen of circles made last, and where it stands; head_eye: his eyes in its place on Home */
static void look_at(float x, float y); static void mm_stop(void); static void mm_wake(void); static lv_obj_t *him_on(lv_obj_t *s); static void eyes_again(void);
static lv_color_t mixc(lv_color_t a, lv_color_t b, float t) { t = LV_CLAMP(0.0f, t, 1.0f); return lv_color_make((uint8_t)lrintf(mixf(a.red, b.red, t)), (uint8_t)lrintf(mixf(a.green, b.green, t)), (uint8_t)lrintf(mixf(a.blue, b.blue, t))); }

/* ---------- names ---------- */
static void label_words(lv_obj_t *l, words_t *q) {           /* a label's words with the breaks it shows them with */
    const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l); const int wide_ = lv_obj_get_style_width(l, 0) == LV_SIZE_CONTENT ? LV_COORD_MAX : lv_obj_get_content_width(l); int n = 0, at = -1, from = 0;
    for (; t[n] && n < (int)sizeof q->text - 1; n++) {
        q->text[n] = t[n]; if (t[n] == '\n') { from = n + 1; at = -1; continue; } if (t[n] == ' ') { at = n; continue; }
        if (at < 0) continue;
        char b[100]; const int m = n + 1 - from; memcpy(b, q->text + from, m); b[m] = 0; int e = n + 1; while (t[e] && t[e] != ' ' && t[e] != '\n') e++;   /* with the whole of this word */
        snprintf(b, sizeof b, "%.*s", LV_MIN(e - from, 99), t + from); if (text_w(b, f) > wide_) { q->text[at] = '\n'; from = at + 1; at = -1; }
    }
    q->text[n] = 0; q->font = f; words_size(q); lv_area_t a; lv_obj_get_coords(l, &a); q->x = (a.x1 + a.x2 + 1) / 2.0f; q->y = (a.y1 + a.y2 + 1) / 2.0f;
}
static int words_spots(const words_t *q, float out[8][2], const char *start[8], int len[8]) {   /* each word's middle, from the middle of them all */
    int n = 0; const float lh = lv_font_get_line_height(q->font); int lines = 1; for (const char *p = q->text; *p; p++) lines += *p == '\n'; int k = 0;
    for (const char *p = q->text; *p && n < 8; k++) {
        const char *e = strchr(p, '\n'); const int m = e ? (int)(e - p) : (int)strlen(p); char b[100]; snprintf(b, sizeof b, "%.*s", m, p); const float L = -text_w(b, q->font) / 2.0f, y = (k - (lines - 1) / 2.0f) * lh;
        for (int i = 0; i < m && n < 8;) {
            int j = i; while (j < m && p[j] != ' ') j++;
            if (j > i) { char w[100]; snprintf(w, sizeof w, "%.*s", j, p); const float to = text_w(w, q->font); snprintf(w, sizeof w, "%.*s", i, p); const float at = i ? text_w(w, q->font) : 0; out[n][0] = L + (at + to) / 2; out[n][1] = y; if (start) { start[n] = p + i; len[n] = j - i; } n++; }
            i = j + 1;
        }
        p += m; if (*p) p++;
    }
    return n;
}
static void wset_free(wset_t *q) { for (int i = 0; i < q->n; i++) heap_caps_free(q->w[i].a); q->n = 0; q->pair = false; }
static bool wset_make(wset_t *q, const words_t *from, const words_t *to) {   /* its words as pictures, in the bigger of the two letters it goes between; true if both are the same name */
    wset_free(q); if (!from || !from->text[0]) return false;
    q->pair = to && to->text[0] && same_words(from->text, to->text); q->from = *from; q->to = q->pair ? *to : *from; const char *at[8]; int len[8];
    const float h0 = lv_font_get_line_height(q->from.font), h1 = lv_font_get_line_height(q->to.font); const lv_font_t *big = h1 > h0 ? q->to.font : q->from.font; const float h = LV_MAX(h0, h1); q->k0 = h0 / h; q->k1 = h1 / h;
    q->n = words_spots(from, q->a, at, len); words_spots(&q->to, q->b, NULL, NULL); q->joins = q->n && q->a[q->n - 1][1] > q->b[q->n - 1][1] + 1;
    for (int i = 0; i < q->n; i++) if (!film_mask(&q->w[i], at[i], len[i], big)) { q->n = i; break; }
    return q->pair;
}
/* Its words with their middle at x, y, u of the way from the one place to the other. Words that come onto one line go along first and then up or down,
   words that part go up or down first, so they never cross. k: bigger still */
static void wset_put(film_screen *s, const wset_t *q, float x, float y, float u, float k, float opa, lv_color_t ink) {
    if (opa <= .01f) return;
    const float first = ease_soft(u * 2), then = ease_soft(u * 1.6f - .6f), along = q->joins ? first : then, down = q->joins ? then : first; const uint16_t c = lv_color_to_u16(ink);
    for (int i = 0; i < q->n && s->words < FILM_WORDS; i++) {
        film_word *w = &s->word[s->words++]; *w = q->w[i]; w->x = x + mixf(q->a[i][0], q->b[i][0], along) * k; w->y = y + mixf(q->a[i][1], q->b[i][1], down) * k; w->s = mixf(q->k0, q->k1, u) * k; w->opa = LV_MIN(1.0f, opa); w->ink = c;
    }
}

/* ---------- the pictures ---------- */
static void shot_drop(int k) { heap_caps_free(fm.shot[k].cut); fm.shot[k].cut = NULL; }
static bool shot_open(shot_t *t, lv_obj_t *s) {
    if (!t->px) t->px = heap_caps_malloc(2 * FILM_W * (FILM_W + ARC_ROWS), OUTSIDE_MEM);
    t->s = s; t->row = 0; t->done = false; return t->px != NULL;
}
static bool is_ground(const lv_obj_t *s, int x, int y, uint16_t v, bool sheen, uint16_t plain) { (void)s; return v == (sheen ? sheen_px[y * SHEEN_W + (x & (SHEEN_W - 1))] : plain); }
static void shot_cut(shot_t *t, const scene_t *q) {          /* what is on a screen of circles beside them and its name: his face and his things, a line, the dots. Or, on a page, everything but its ground */
    lv_obj_t *const s = t->s; const bool sheen = !flat && lv_obj_get_style_bg_image_src(s, 0) != NULL; const uint16_t plain = lv_color_to_u16(lv_obj_get_style_bg_color(s, 0));
    if (!q->map) {
        for (int y = 0; y < FILM_W; y++) { uint16_t *p = t->px + y * FILM_W; for (int x = 0; x < FILM_W; x++) if (is_ground(s, x, y, p[x], sheen, plain)) p[x] = FILM_KEY; else if (p[x] == FILM_KEY) p[x] = FILM_KEY + 1; }
        return;
    }
    lv_area_t a = { FILM_W, FILM_W, -1, -1 };
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) {
        lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) || lv_obj_has_flag(o, IS_BALL) || o == q->arc_o || o == q->drawn[0]) continue;
        lv_area_t b; lv_obj_get_coords(o, &b); a.x1 = LV_MIN(a.x1, b.x1); a.y1 = LV_MIN(a.y1, b.y1); a.x2 = LV_MAX(a.x2, b.x2); a.y2 = LV_MAX(a.y2, b.y2);
    }
    a.x1 = LV_MAX(a.x1, 0); a.y1 = LV_MAX(a.y1, 0); a.x2 = LV_MIN(a.x2, FILM_W - 1); a.y2 = LV_MIN(a.y2, FILM_W - 1); const int w = lv_area_get_width(&a), h = lv_area_get_height(&a); if (w < 1 || h < 1) return;
    t->cut = heap_caps_malloc(2 * (size_t)w * h, OUTSIDE_MEM); if (!t->cut) return;
    t->cw = w; t->ch = h; t->cx = a.x1 + w / 2.0f; t->cy = a.y1 + h / 2.0f; uint16_t *o = t->cut;
    for (int y = a.y1; y <= a.y2; y++) {
        uint32_t near_ = 0; for (int i = 0; i < q->n; i++) if (fabsf(y + .5f - q->at[i].y) < q->at[i].r + 1) near_ |= 1u << i;
        for (int x = a.x1; x <= a.x2; x++) {
            const uint16_t v = t->px[y * FILM_W + x]; bool on = !is_ground(s, x, y, v, sheen, plain);
            for (uint32_t k = on ? near_ : 0; k && on; k &= k - 1) { const spot_t *b = &q->at[__builtin_ctz(k)]; const float dx = x + .5f - b->x, dy = y + .5f - b->y; on = dx * dx + dy * dy > (b->r + 1) * (b->r + 1); }
            *o++ = !on ? FILM_KEY : v == FILM_KEY ? FILM_KEY + 1 : v;
        }
    }
}
static void film_page(lv_obj_t *s, lv_color_t *top, lv_color_t *low) {   /* a screen's own colours, at its top and at its foot */
    *top = lv_obj_get_style_bg_color(s, 0); *low = lv_obj_get_style_bg_grad_dir(s, 0) == LV_GRAD_DIR_VER ? lv_obj_get_style_bg_grad_color(s, 0) : *top;
}
static void logo_cut(void) {                                 /* a coin's logo and ticker, out of its circle on the old screen */
    const came_t *c = &fm.door; const uint16_t *const px = fm.shot[1].px; const int w = (int)(1.68f * c->r); if (!c->coin || !px || fm.logo || w < 8) return;   /* px: those rows with it still there */
    fm.logo = heap_caps_malloc(2 * (size_t)w * w, OUTSIDE_MEM); if (!fm.logo) return;
    fm.logo_w = w; const uint16_t own = lv_color_to_u16(c->bg); const int x0 = (int)lrintf(c->x - w / 2.0f), y0 = (int)lrintf(c->y - w / 2.0f); const float R = .84f * c->r;
    for (int y = 0; y < w; y++) for (int x = 0; x < w; x++) {
        const int X = x0 + x, Y = y0 + y; const float dx = x + .5f - w / 2.0f, dy = y + .5f - w / 2.0f; uint16_t v = FILM_KEY; if (X >= 0 && Y >= 0 && X < FILM_W && Y < FILM_W && dx * dx + dy * dy < R * R) v = px[Y * FILM_W + X];
        if (abs((v >> 11) - (own >> 11)) <= 1 && abs((v >> 5 & 63) - (own >> 5 & 63)) <= 1 && abs((v & 31) - (own & 31)) <= 1) v = FILM_KEY;   /* the circle's own colour */
        fm.logo[y * w + x] = v;
    }
}
static void rows_of(lv_obj_t *s, uint16_t *px, int row, int rows) {   /* these rows of a screen into a picture 360 across, as LVGL draws them */
    lv_draw_buf_t d; lv_draw_buf_init(&d, FILM_W, FILM_W, LV_COLOR_FORMAT_RGB565, 2 * FILM_W, px, 2 * FILM_W * FILM_W);
    lv_layer_t l; lv_memzero(&l, sizeof l); l.draw_buf = &d; l.buf_area = (lv_area_t){ 0, 0, FILM_W - 1, FILM_W - 1 }; l.color_format = LV_COLOR_FORMAT_RGB565; l._clip_area = l.phy_clip_area = (lv_area_t){ 0, row, FILM_W - 1, LV_MIN(row + rows, FILM_W) - 1 };
    lv_display_t *const was_on = lv_refr_get_disp_refreshing(), *const disp = lv_obj_get_display(s); lv_layer_t *const head = disp->layer_head; disp->layer_head = &l; lv_refr_set_disp_refreshing(disp);
    lv_obj_redraw(&l, s); while (l.draw_task_head) { lv_draw_dispatch_wait_for_request(); lv_draw_dispatch(); }
    disp->layer_head = head; lv_refr_set_disp_refreshing(was_on ? was_on : disp);
}
static lv_obj_t *door_on(lv_obj_t *s, const scene_t *q) {      /* the circle that the new screen grows out of: that is the new screen, so the picture is without it */
    for (uint32_t i = 0; !fm.up && i < lv_obj_get_child_count(s); i++) {
        lv_obj_t *const o = lv_obj_get_child(s, (int32_t)i); lv_area_t a; lv_obj_get_coords(o, &a); if (o == q->arc_o || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) || !lv_obj_has_flag(o, IS_BALL)) continue;
        if (fabsf((a.x1 + a.x2 + 1) / 2.0f - fm.door.x) < 1.5f && fabsf((a.y1 + a.y2 + 1) / 2.0f - fm.door.y) < 1.5f && fabsf(lv_area_get_width(&a) / 2.0f - fm.door.r) < 1.5f) return o;
    }
    return NULL;
}
static void globe_back(lv_event_t *e);
static void hides(lv_obj_t *const *o, int n, bool on) { for (int i = 0; i < n; i++) if (o[i]) lv_obj_update_flag(o[i], LV_OBJ_FLAG_HIDDEN, on); }
static void shot_rows(int k, int rows) {                     /* the next rows of that screen's picture, by LVGL; with the last ones it is ready to use. Its arc is in the rows below it and not in the picture itself */
    shot_t *t = &fm.shot[k]; const scene_t *q = &fm.q[k]; if (t->done || !t->s) return;
    #define THERE(o) ((o) && lv_obj_is_valid(o) && !lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) ? (o) : NULL)
    lv_obj_t *const s = t->s, *const low = THERE(q->arc_o); if (!t->row) { lv_obj_update_layout(s); t->cut = NULL; }
    lv_obj_t *const hid[3] = { k && !fm.up ? THERE(q->drawn[0]) : NULL, k ? NULL : door_on(s, q), low }; him_no_eyes = THERE(q->drawn[1]) != NULL;
    const bool sheen = lv_obj_get_style_bg_image_src(s, 0) == &sheen_img; if (sheen) sheen_fill(q->top, q->low);   /* its own sheen: the other screen has another */
    hides(hid, 3, true); rows_of(s, t->px, t->row, rows); t->row += rows;
    if (t->row >= FILM_W) {
        if (low) { hides(hid + 2, 1, false); rows_of(s, t->px + ARC_ROWS * FILM_W, FILM_W - ARC_ROWS, ARC_ROWS); hides(hid + 2, 1, true); }
        if (hid[1] && fm.door.coin && fm.shot[1].px) { const int y = LV_MAX(0, (int)(fm.door.y - fm.door.r)); hides(hid + 1, 1, false); rows_of(s, fm.shot[1].px, y, (int)(2 * fm.door.r) + 2); logo_cut(); }
        if (k && !fm.up) shot_cut(t, q);
        t->done = true; if (k) fm.z1 = fm.s;
    }
    hides(hid, 3, false); him_no_eyes = false;
}

/* ---------- where everything is ---------- */
static film_eyes hv_film; static bool hv_way; static lv_color_t hv_to[2];   /* his eyes over the two screens, on the way: the only ones; hv_to: their colours on the one they go to */
static film_ball arc_ball(const shot_t *t, const scene_t *q, float out) { return (film_ball){ .px = t->px + ARC_ROWS * FILM_W, .x = LCD_R, .y = LCD_R + (q->arc_top + STY_ARC_R) * LCD_R, .r = DOME_R, .dy = (int)lrintf(out * (1.04f - q->arc_top) * LCD_R) }; }   /* the bottom arc of a screen, out of its place */
static void film_pose(void) {
    film_t *f = fm.f; film_screen *B = &f->fresh; const scene_t *a = &fm.q[0], *b = &fm.q[1]; const shot_t *A = &fm.shot[0], *q = &fm.shot[1]; const came_t D = fm.door; const bool kb = fm.known;
    const float L = LCD_R, z = LV_CLAMP(0.0f, fm.s, 1.0f), g = ease_soft(z / STY_WAY_COVER), k0 = set_dome && !flat ? 1 : 0; const lv_color_t deep = lv_color_hex(PAL(0, 1)), pale = lv_color_hex(PAL(0, 0));
    f->x = mixf(D.x, L, g); f->y = mixf(D.y, L, g); f->r = mixf(D.r, 1.02f * L, g); f->under = g < 1; f->shadow = flat || g <= 0 || g >= 1 ? 0 : LV_MIN(1.0f, 8 * LV_MIN(g, 1 - g)); f->space = lv_color_to_u16(mixc(deep, pale, STY_WHEEL_SPACE));
    B->balls = B->words = 0; B->page = f->arc[0].px = f->arc[1].px = f->back.px = NULL; for (int i = 0; i < 3; i++) B->piece[i].px = NULL;

    /* the old screen goes up and behind; its arc goes down, unless that is what the new one comes out of */
    f->old = (film_card){ A->px, L, L - STY_WHEEL_UP * g * L, mixf(1, STY_WHEEL_FAR, g), 1, STY_WHEEL_DIM * g };
    { const float out = ease_soft(z / STY_WHEEL_ARC_OUT); if (a->arc && (fm.up ? a->own : !D.cover) && out < 1) f->arc[0] = arc_ball(A, a, out); }

    /* the new one's ground: from its circle's one colour to its own */
    const float g0 = fm.z0 > 0 ? ease_soft(fm.z0 / STY_WAY_COVER) : 0, gb = !kb ? 0 : g0 < 1 ? LV_CLAMP(0.0f, (g - g0) / (1 - g0), 1.0f) : 1, page = ease_soft(2 * g - 1);   /* gb: the same way from where it got known, when a finger had pulled it in before that */
    B->top = kb ? b->top : D.bg; B->low = kb ? b->low : D.bg; B->to = D.bg; B->become = kb ? 1 - ease_soft(2 * gb - .6f) : 0;
    dome_rim_set(&B->rim[1], f->x, f->y, f->r, dome_look(lv_color_to_u32(D.bg) & 0xFFFFFF), set_dome, k0 * (1 - page)); dome_rim_set(&B->rim[0], L, L, L, DOME_SCREEN, set_dome, k0 * page);
    if (kb && q->done) {                                    /* the circle that went away comes from below, last of all */
        const float up = ease_soft((z - STY_WHEEL_ARC) / (1 - STY_WHEEL_ARC)); if (up > 0 && b->arc) { f->arc[1] = arc_ball(q, b, 1 - up); f->arc_opa = 1; }
    }
    if (fm.up) {                                            /* back: all that was on it comes along with it */
        if (kb && q->done) f->back = (film_card){ q->px, f->x, f->y, f->r / (1.02f * L), fm.z1 < .1f ? 1 : LV_CLAMP(0.0f, (z - fm.z1) / .08f, 1.0f), 0 };
        return;
    }
    const lv_color_t ink = mixc(D.ink, kb ? b->ink : D.ink, gb); const float from = LV_MAX(STY_WAY_EDGE, fm.z0), show = kb ? ease_soft((z - from) / LV_MAX(.01f, 1 - from)) : 0, gone = 1 - ease_soft(g / .7f), big = mixf(1, 1.35f, g); float sx = 0, sy = 0;
    if (fm.says.pair && kb) {                               /* the circle's name becomes the screen's */
        const float x0 = fm.says.from.x - D.x, y0 = fm.says.from.y - D.y, x1 = b->head.x - L, y1 = b->head.y - L; wset_put(B, &fm.says, f->x + mixf(x0, x1, gb), f->y + mixf(y0, y1, gb), gb, 1, 1, ink); sx = f->x - L + (x0 - x1) * (1 - gb); sy = f->y - L + (y0 - y1) * (1 - gb);
    } else {
        const float k = D.cover ? 1 : big; if (fm.says.n) wset_put(B, &fm.says, f->x + (fm.says.from.x - D.x) * k, f->y + (fm.says.from.y - D.y) * k, 0, k, kb ? gone : 1, ink);
        if (fm.logo) B->piece[1] = (film_piece){ fm.logo, fm.logo_w, fm.logo_w, f->x, f->y, big, kb ? gone : 1 };
        if (kb && fm.head.n) wset_put(B, &fm.head, b->head.x, b->head.y, 0, 1, show, ink);
    }
    if (!kb || !q->done) return;
    if (q->cut) { const float from = LV_MAX(.7f, fm.z0); B->piece[0] = (film_piece){ q->cut, q->cw, q->ch, q->cx + sx, q->cy + sy, 1, fm.says.pair ? ease_soft((z - from) / (1 - from)) : show }; }
    const float p2 = LV_MAX(STY_WAY_DROP, fm.z0), e1 = (z - from) / LV_MAX(.01f, 1 - from), e2 = (z - p2) / LV_MAX(.01f, 1 - p2); int in = 0;
    for (int rim = 1; rim >= 0; rim--) for (int i = 0; i < b->n; i++) {   /* its circles: the ones at the edge come in over it, the others fall */
        const spot_t *p = &b->at[i]; if (p->rim != rim) continue;
        const int j = rim ? 0 : in++; if ((rim ? e1 : e2) <= 0 || B->balls == FILM_BALLS) continue;
        film_ball *o = &B->ball[B->balls++]; *o = (film_ball){ .px = q->px, .x = p->x, .y = p->y, .r = p->r }; float dx, dy;
        if (rim) { const float x = p->x - L, y = p->y - L, M = LV_MAX(1.0f, hypotf(x, y)), g = ((1 + STY_MAP_OUT) * L + p->r - M) * (1 - ease_soft(e1)) / M; dx = x * g; dy = y * g; }
        else if (b->fall && fall_there(b->fall) && j < b->fall->n) { const float at = LV_MIN(1.0f, e2) * (b->fall->steps - 1); const int c = LV_MIN((int)at, b->fall->steps - 2); const float v = at - c; dx = L + mixf(fall_at(b->fall, c, j, 0), fall_at(b->fall, c + 1, j, 0), v) * L - p->lx; dy = L + mixf(fall_at(b->fall, c, j, 1), fall_at(b->fall, c + 1, j, 1), v) * L - p->ly; }
        else { dx = 0; dy = -(1 - ease_soft(e2)) * 2 * L; }
        o->dx = (int)lrintf(dx); o->dy = (int)lrintf(dy);
    }
    if (!b->map) { B->page = q->px; B->page_opa = show; B->dx = B->dy = 0; }
}
static struct { float opa[4], top; uint32_t ink; } mt_way;   /* the pad in the arc that Back came out of: it goes as the arc rises */
static void hv_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* his eyes: on each of the two screens in the colours they have there, as the edge between them passes */
    const film_t *f = fm.f; film_eyes on = hv_film, off = hv_film; on.ink = hv_to[0]; on.own = hv_to[1];   /* the screen they go to is the circle on top */
    for (int y = LV_MAX(y1, (int)(hv_film.y - hv_film.r) - 2), e = LV_MIN(y2, (int)(hv_film.y + hv_film.r) + 2); y <= e; y++) {
        const float Y = y + .5f - f->y, w2 = f->r * f->r - Y * Y; int a = x2 + 1, b = x2; if (w2 > 0) { const float w = sqrtf(w2); a = (int)LV_CLAMP(x1, lrintf(LV_MAX(f->x - w, -9.0f)), x2 + 1); b = (int)LV_CLAMP(a - 1, lrintf(LV_MIN(f->x + w, 999.0f)) - 1, x2); }
        uint16_t *const row = px + (y - y1) * stride; if (a > x1) eyes_rows(&off, row, stride, x1, y, a - 1, y); if (a <= b) eyes_rows(&on, row + a - x1, stride, a, y, b, y); if (b < x2 && a <= x2) eyes_rows(&off, row + b + 1 - x1, stride, b + 1, y, x2, y);
    }
}
static void film_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) { film_rows(fm.f, px, stride, x1, y1, x2, y2); if (mt_way.top > 0) pad_rows(px, stride, x1, y1, x2, y2, mt_way.ink, mt_way.top, mt_way.opa); if (hv_way) hv_rows(px, stride, x1, y1, x2, y2); }   /* on both cores at once: only reads fm.f */
static void film_draw(lv_event_t *e) {                      /* the same through LVGL, when it wants the screen again */
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (!fm.on) return;
    film_paint((uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * (l->draw_buf->header.stride / 2) + (c->x1 - b->x1), l->draw_buf->header.stride / 2, c->x1, c->y1, c->x2, c->y2);
}
static void hv_step(void);
static bool film_runs(void) { return fm.on; }
static void film_press(lv_event_t *e);
/* The plain way, on a board without the memory for a picture of each screen: the pressed circle, or the arc on the way back, grows over the
   screen in its own colour, which is the next screen's, and that one stands there once all is covered. LVGL draws it. */
static bool way_plain(void) { return !board_has(HAS_OUTSIDE); }
static struct { float x, y, r; uint16_t c; bool any; } pd;     /* the circle as it lies on the glass now */
static void plain_ev(lv_event_t *e) {
    const float x = pd.x, y = pd.y, r = pd.r;
    if (lv_event_get_code(e) == LV_EVENT_COVER_CHECK) {     /* what lies under it needs no drawing */
        lv_cover_check_info_t *const q = lv_event_get_param(e); const lv_area_t *a = q->area; const float dx = LV_MAX(fabsf(a->x1 - x), fabsf(a->x2 + 1 - x)), dy = LV_MAX(fabsf(a->y1 - y), fabsf(a->y2 + 1 - y)), in = r - 1.5f; q->res = in > 0 && dx * dx + dy * dy < in * in ? LV_COVER_RES_COVER : LV_COVER_RES_NOT_COVER; return;
    }
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_opa = LV_OPA_COVER; d.bg_color = fm.dye; const int w = (int)lrintf(2 * r); const lv_area_t a = { (int)lrintf(x - w / 2.0f), (int)lrintf(y - w / 2.0f), (int)lrintf(x - w / 2.0f) + w - 1, (int)lrintf(y - w / 2.0f) + w - 1 }; lv_draw_rect(lv_event_get_layer(e), &d, &a);
}
static float wide_at(float y0, float y, float r) { const float d = r * r - (y - y0) * (y - y0); return d > 0 ? sqrtf(d) : 0; }   /* half as wide as the circle is there */
/* Only what changes is drawn: its rim, band by band, and all of it only when its colour has gone on to the next one that the glass can show. */
static void plain_show(void) {
    const float t = ease_soft(fm.s / .92f), r = mixf(fm.door.r, 0, t) + t * (LCD_R + hypotf(fm.door.x - LCD_R, fm.door.y - LCD_R) * (1 - t) + 6), x = mixf(fm.door.x, LCD_R, t), y = mixf(fm.door.y, LCD_R, t);
    fm.dye = lv_color_mix(fm.known ? fm.q[1].top : fm.door.bg, fm.door.bg, (uint8_t)lrintf(255 * t)); const uint16_t c = lv_color_to_u16(fm.dye); const bool grows = pd.any && r >= pd.r && hypotf(x - pd.x, y - pd.y) <= r - pd.r + .01f, same = grows && c == pd.c; const float ox = pd.x, oy = pd.y, or = pd.r;
    if (pd.any && !grows) lv_obj_invalidate(fm.net);        /* pulled back by the finger: the page shows again */
    pd.x = x; pd.y = y; pd.r = r; pd.c = c; pd.any = true; if (!grows) { lv_obj_invalidate(fm.disc); if (same) return; }
    enum { BAND = 36 }; const bool up = display_bands_upright(); const float X = up ? y : x, Y = up ? x : y, oX = up ? oy : ox, oY = up ? ox : oy;   /* in the bands that go to the glass one after the other; upright, across and down change places */
    if (grows) for (int a = 0; a < 2 * LCD_R; a += BAND) {
        const int b = LV_MIN(2 * LCD_R, a + BAND); const float top = LV_MAX(a, Y - r - 1), low = LV_MIN(b, Y + r + 1); if (top >= low) continue;
        const float out = wide_at(Y, LV_CLAMP(top, Y, low), r) + 2, in = LV_MIN(wide_at(Y, top, r), wide_at(Y, low, r)) - 2; const int L = (int)floorf(X - out), R = (int)ceilf(X + out), y1 = (int)floorf(top), y2 = LV_MIN(b, (int)ceilf(low)) - 1;
        #define PART(p, q) do { const int p1 = p, p2 = q; const lv_area_t part = up ? (lv_area_t){ y1, p1, y2, p2 } : (lv_area_t){ p1, y1, p2, y2 }; if (p2 >= p1) lv_obj_invalidate_area(fm.disc, &part); } while (0)
        float l = X - in, m = X + in; if (same) { const float was = LV_MIN(wide_at(oY, top, or), wide_at(oY, low, or)) - 2; l = oX - was; m = oX + was; if (was < 12) l = m; }   /* what was its colour already stays */
        if (m - l < 24 || (!same && in < 12)) { PART(L, R); continue; }
        PART(L, (int)ceilf(l) - 1); PART((int)floorf(m) + 1, R); if (!same) PART((int)ceilf(l), (int)floorf(m));
        #undef PART
    }
}
static bool plain_over(void) { return fm.net && hypotf(pd.x - LCD_R, pd.y - LCD_R) + LCD_R < pd.r; }   /* all is covered */
static void plain_open(const came_t *c) {
    fm.door = *c; pd.any = false; fm.net = lv_obj_create(fm.from); lv_obj_remove_style_all(fm.net); lv_obj_add_flag(fm.net, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_set_size(fm.net, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(fm.net, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(fm.net, film_press, LV_EVENT_ALL, NULL); lv_obj_add_flag(fm.net, LV_OBJ_FLAG_PRESS_LOCK);
    fm.disc = lv_obj_create(fm.net); lv_obj_remove_style_all(fm.disc); lv_obj_remove_flag(fm.disc, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(fm.disc, 2 * LCD_R, 2 * LCD_R); lv_obj_add_event_cb(fm.disc, plain_ev, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(fm.disc, plain_ev, LV_EVENT_COVER_CHECK, NULL); display_as_told(true);
}
static void film_show(void) {
    if (fm.net) { plain_show(); return; }
    const float z = fm.s;                                   /* the other screen's picture is drawn on the way, before anything of it shows */
    if (fm.known && !fm.shot[1].done) { const bool now = z > (fm.up ? .06f : STY_WAY_DROP - .03f); do shot_rows(1, fm.up ? 90 : 30); while (now && !fm.shot[1].done); }
    hv_step(); film_pose(); film_ready(fm.f);
    const float had = fm.up ? mt_had * LV_CLAMP(0.0f, 1 - z / .2f, 1.0f) : 0; mt_way.top = 0; if (had > 0) { for (int k = 0; k < 4; k++) mt_way.opa[k] = had * mt_dim[k]; mt_way.ink = lv_color_to_u32(fm.door.ink) & 0xFFFFFF; mt_way.top = (fm.f->y - fm.f->r) / LCD_F - 1; }
    display_paint(film_paint);
}
static void film_words(void) {                              /* the names, once more when the other screen is known */
    if (fm.net) return;
    const scene_t *b = &fm.q[1]; const bool kb = fm.known; if (fm.up) return;   /* back: they are in its picture */
    const bool one = !fm.door.coin && wset_make(&fm.says, &fm.door.name, kb ? &b->head : NULL); if (kb && !one) wset_make(&fm.head, &b->head, NULL); else wset_free(&fm.head);
}
static void film_step(lv_timer_t *t);
static void pull_arc(void);                                 /* the arc's screen, as a swipe on it opens it */
static bool near_arc(lv_point_t p) { return hypotf(p.x - LCD_R, p.y - LCD_R - (arc_top + STY_ARC_R) * LCD_R) < (STY_ARC_R + STY_MAP_F_NEAR) * LCD_R; }   /* on the bottom arc, or just beside it */
static void film_press(lv_event_t *e) {                      /* a tap or a swipe up on the arc once the next screen is nearly there waits, and then counts; one before that doesn't, so that a double tap doesn't go two screens */
    static bool counts; static lv_point_t p0; lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p); const lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_PRESSED) { counts = fm.on && !fm.pulled && fm.known && fabsf(fm.s - fm.s0) > .6f * fabsf(fm.d); p0 = p; if (counts) { fm.tap = true; fm.tap_at = p; } return; }
    if (!counts || (c != LV_EVENT_PRESSING && c != LV_EVENT_RELEASED)) return;
    if (near_arc(p0) && p0.y - p.y >= STY_MAP_F_SURE * LCD_R && p0.y - p.y > LV_ABS(p.x - p0.x)) { counts = false; if (fm.on) { fm.tap = false; fm.swipe = true; } else pull_arc(); }
}
static void drops_done(lv_obj_t *s) {                        /* the round buttons of a screen that comes in this way are where they belong: they come with it */
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); lv_anim_t *d = lv_anim_get(o, drop_y_cb); if (d) { const int y = (int)d->end_value; lv_anim_delete(o, drop_y_cb); lv_obj_set_y(o, y); } }
}
static void guide_left(void);
static bool film_open(const came_t *c) {                     /* from this screen: its picture, with everything where it is; true if there is room for it */
    lv_obj_t *s = lv_screen_active(); if (fm.on || !s || s == fm.scr) return false;
    guide_left();
    if (!way_plain() && !fm.f) fm.f = heap_caps_calloc(1, sizeof *fm.f, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!way_plain() && !fm.f) return false;
    const bool back = c->how == CAME_BACK; fm.up = back; mt_had = back && arc.scr == s ? pad_opa() : 0; memcpy(mt_dim, aw.dim, sizeof mt_dim); if (left.scr != s) scene_of(s, &left);
    fm.q[0] = left; if (!way_plain() && (!shot_open(&fm.shot[1], NULL) || !shot_open(&fm.shot[0], s))) return false;
    if (!fm.scr && !way_plain()) { fm.scr = lv_obj_create(NULL); lv_obj_remove_style_all(fm.scr); lv_obj_set_style_bg_opa(fm.scr, LV_OPA_TRANSP, 0); lv_obj_remove_flag(fm.scr, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(fm.scr, film_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(fm.scr, film_press, LV_EVENT_ALL, NULL); lv_obj_add_flag(fm.scr, LV_OBJ_FLAG_PRESS_LOCK); }
    mm_stop(); fm.on = true; fm.pulled = fm.known = fm.tap = fm.swipe = false; fm.from = s; fm.to = NULL; fm.s = 0; fm.z0 = fm.z1 = 0; fm.shot[1].cut = NULL;
    if (way_plain()) { plain_open(c); display_motion(MOTION_MENU); film_show(); return true; }
    fm.door = *c; if (fm.up) fm.door.cover = true;
    shot_rows(0, FILM_W); film_words(); display_motion(MOTION_MENU); lv_screen_load(fm.scr); lv_inv_area(NULL, NULL); film_show();   /* not through LVGL: both cores draw it */
    return true;
}
static void film_to(lv_obj_t *s) {                           /* the screen at the other end */
    if (fm.to && fm.to != s) lv_obj_delete_async(fm.to);
    fm.to = s; fm.known = true; fm.z0 = fm.s; shot_drop(1); mm_rest(s); drops_done(s); arc_out(0); scene_of(s, &fm.q[1]); if (fm.net) return; shot_open(&fm.shot[1], s);
    if (fm.up && fm.q[1].eye > 0) look_door();   /* back on Home he looks at the circle you come out of */
    film_words(); if (fm.from) { lv_obj_delete_async(fm.from); fm.from = NULL; }
}
static void film_run(float to, float v) {                    /* on from where it is, gently at both ends; v: the finger's pace as it let go */
    fm.s0 = fm.s; fm.d = to - fm.s; fm.D = STY_WAY_MS / 1000.0f * LV_MAX(.35f, sqrtf(fabsf(fm.d))); fm.v = v * fm.d > 0 ? (fm.d > 0 ? 1 : -1) * LV_MIN(3 * fabsf(fm.d), fabsf(v * fm.D)) : 0; fm.t = 0; fm.last = lv_tick_get(); fm.pulled = false;
    if (!fm.timer) fm.timer = lv_timer_create(film_step, 16, NULL);
}
static bool film_goes(lv_obj_t *s) {
    if (fm.on) { film_to(s); return true; }                 /* pulled in by the finger, or another screen came up on the way */
    if (came.how == CAME_NOWHERE || (arc.scr == s && arc.same)) return false;
    const came_t c = came; if (!film_open(&c)) return false;
    film_to(s); film_run(1, 0); return true;
}
static uint32_t home_since;                                  /* when the last way back was over */
static void film_end(void) {
    if (fm.timer) { lv_timer_delete(fm.timer); fm.timer = NULL; }
    wset_free(&fm.says); wset_free(&fm.head); heap_caps_free(fm.logo); fm.logo = NULL; for (int k = 0; k < 2; k++) { shot_drop(k); fm.shot[k].s = NULL; }
    lv_obj_t *s = fm.s > .5f && fm.to ? fm.to : fm.from; const bool in = s == fm.to, plain = fm.net; if (plain) { display_as_told(false); lv_obj_delete(fm.net); fm.net = fm.disc = NULL; if (in && fm.from) lv_obj_delete_async(fm.from); } fm.on = false; fm.from = fm.to = NULL; left.scr = NULL; if (!s) return;
    if (plain && in && !fm.swipe && !fm.tap) { arrive(s); if (arc.scr == s && !arc.same) arc_out(ARC_HIDDEN); }   /* the page is there; now its arc pushes in and its circles fall */
    dome_now(s); lv_screen_load(s); eyes_again(); if (!in) mm_wake();
    if (in && fm.up) home_since = lv_tick_get();
    if (in && fm.swipe) pull_arc(); else if (in && fm.tap) film_tapped(s, fm.tap_at);
}
static void film_step(lv_timer_t *t) {
    if (!fm.on || fm.pulled) return;
    const uint32_t gone = lv_tick_elaps(fm.last); fm.last = lv_tick_get(); fm.t += LV_MIN(gone, 60u) / 1000.0f / fm.D * (fm.tap ? 1.8f : 1); const float u = fm.t;   /* a slow frame, as the one that makes a screen, is not skipped over; a tap that waits hurries it */
    const bool over = fm.d > 0 && fm.known && plain_over();   /* the plain way ends there */
    if (u >= 1 || over) { fm.s = fm.s0 + fm.d; film_show(); film_end(); return; }
    fm.s = fm.s0 + fm.d * u * u * (3 - 2 * u) + fm.v * u * (1 - u) * (1 - u); film_show();
}
/* What was pressed, for the screen it opens */
static lv_obj_t *label_of(lv_obj_t *o) { for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *c = lv_obj_get_child(o, (int32_t)i); if (lv_obj_check_type(c, &lv_label_class) && !lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) return c; } return NULL; }
static lv_color_t own_bg(lv_obj_t *o) { lv_style_value_t v; return lv_obj_get_local_style_prop(o, LV_STYLE_BG_COLOR, &v, 0) == LV_STYLE_RES_FOUND ? v.color : lv_obj_get_style_bg_color(o, 0); }
static came_t came_of(lv_obj_t *o) {
    came_t c = { .how = CAME_IN }; lv_area_t a; lv_obj_get_coords(o, &a); c.x = (a.x1 + a.x2 + 1) / 2.0f; c.y = (a.y1 + a.y2 + 1) / 2.0f; c.r = (a.x2 - a.x1 + 1) / 2.0f; c.bg = own_bg(o);
    lv_obj_t *l = label_of(o); if (l) { label_words(l, &c.name); c.ink = lv_obj_get_style_text_color(l, 0); }
    return c;
}
static came_t came_arc(void) {
    came_t c = { .how = CAME_BACK, .r = DOME_R, .bg = own_bg(arc.o), .ink = arc.to.ink, .cb = arc.cb }; arc_mid(0, &c.x, &c.y);
    if (arc.own) { const arc_to t = arc_leads(arc.cb, lv_obj_get_style_bg_color(arc.scr, 0)); c.bg = t.bg; c.ink = t.ink; return c; }   /* the way back is a circle at the side here */
    c.name = arc.at;
    return c;
}
static void came_note(lv_event_t *e) {                      /* before the press does anything */
    lv_obj_t *o = lv_event_get_target(e);
    const bool pulled = pull_was && o == pull_o; pull_was = false; if (pulled) { lv_event_stop_processing(e); return; }   /* the finger pulled: no tap */
    came_t c; if (o == arc.o || o == side_back) c = came_arc(); else c = came_of(o);
    came_by(&c);
}
/* ---------------- a screen arrives ----------------
   With no way there, as when the puck starts: the arc and the circles at the edge push in, each from its own side, and what lies inside drops in. */
static struct { lv_obj_t *scr; uint32_t t0, last; bool first, circles; lv_timer_t *timer; } arr;
static lv_obj_t *mm_scr_now(void); static bool mm_arrive(uint32_t ms);      /* the circles, ms after they start; true while they go on */
static void arr_gone(lv_event_t *e) { if (lv_event_get_target(e) == arr.scr) { arr.scr = NULL; if (arr.timer) { lv_timer_delete(arr.timer); arr.timer = NULL; } } }
static void arrive_step(uint32_t ms) {
    arc_out(arc.scr == arr.scr && !arc.same ? ARC_HIDDEN * (1 - ease_soft((float)ms / STY_MAP_AGAIN_MS)) : 0);
    const bool more = arr.circles && mm_arrive(ms);
    if (ms >= STY_MAP_AGAIN_MS && !more && arr.timer) { lv_timer_delete(arr.timer); arr.timer = NULL; }
}
static void draw_now(void) { if (ROOMY) lv_refr_now(NULL); }   /* one step, one picture; without outside memory whatever else moves goes into the same one, since a picture takes longer there */
static void arrive_tick(lv_timer_t *t) {
    if (!arr.scr) return;
    uint32_t gone = lv_tick_elaps(arr.last); arr.last = lv_tick_get(); if (arr.first) { arr.first = false; arr.t0 = arr.last; } else if (gone > 60) arr.t0 += gone - 60;   /* a slow frame, as the first one of a new screen, is not skipped over */
    arrive_step(lv_tick_elaps(arr.t0)); draw_now();
}
static void arrive(lv_obj_t *s) {
    if (arr.scr) lv_obj_remove_event_cb(arr.scr, arr_gone);
    if (arr.timer) lv_timer_delete(arr.timer);
    arr.scr = s; arr.first = true; arr.circles = s == mm_scr_now(); arr.t0 = arr.last = lv_tick_get(); lv_obj_add_event_cb(s, arr_gone, LV_EVENT_DELETE, NULL);
    if (arr.circles) mm_arrive(0);
    arr.timer = lv_timer_create(arrive_tick, 16, NULL);
}
/* ---------------- the finger pulls the next screen in ----------------
   A drag that starts on a circle at the edge brings that one in; one away from the arc, from anywhere on the page, brings Back in; so does one towards
   the middle from an edge circle's side. Past a third of the way, or a quarter for Back, or with a flick, it goes on by itself; else it goes back. */
static struct { bool on, no, own; float most; lv_point_t p0; float x0, y0, wx, wy, len, p, v, pv; uint32_t t, t0; int k; } pull;   /* k: which circle, -1 for Back; p: how far it is pulled, most: the furthest it was; v: its pace, pv: the finger's own; own: it began on the circle that it pulls in */
static int pull_pick(lv_obj_t *o, float ux, float uy, came_t *c, float *wx, float *wy, float *len);
static void pull_go(int k);                                 /* opens it, as its tap does */
static float pull_first(void) { return pull.p0.y > LCD_R + STY_MAP_F_LOW * LCD_R ? LV_MIN(STY_MAP_F_START * LCD_R, STY_MAP_F_ARC_PX) : STY_MAP_F_START * LCD_R; }   /* so far a finger goes before it means something */
static bool pull_begin(lv_obj_t *o, lv_point_t p) {
    const float dx = p.x - pull.p0.x, dy = p.y - pull.p0.y, L = LV_MAX(1.0f, hypotf(dx, dy));
    came_t c; pull.k = pull_pick(o, dx / L, dy / L, &c, &pull.wx, &pull.wy, &pull.len); came_left(); if (pull.k == -2 || !film_open(&c)) { pull.no = true; return false; }
    pull.on = fm.pulled = pull_was = true; pull.x0 = p.x; pull.y0 = p.y; pull.p = pull.v = pull.pv = 0; pull.t = lv_tick_get(); return true;
}
static void pull_move(lv_point_t p) {
    const float ms = LV_MAX(4u, lv_tick_elaps(pull.t)), q = LV_CLAMP(0.0f, ((p.x - pull.x0) * pull.wx + (p.y - pull.y0) * pull.wy) / pull.len, 1.0f), s = LV_MIN(q, .999f);
    if (q == pull.p && ms < 60) return;
    pull.v += ((s - fm.s) * 1000 / ms - pull.v) * .6f; pull.pv += ((q - pull.p) * 1000 / ms - pull.pv) * .6f; pull.t = lv_tick_get(); pull.p = q; pull.most = LV_MAX(pull.most, q); fm.s = s; film_show();
}
static void pull_end(lv_point_t p, bool let_go);
/* A swipe up that starts in the lower part of the screen is Back wherever it starts there: on a circle, on a row of numbers, on a page's own words. The finger has been the page's own until then: it is taken from
   it, which it takes for a finger gone astray, and followed here to its end. shared/styles.js map.finger low, low_page, slant */
static struct { bool on; lv_obj_t *o; lv_timer_t *t; } low;   /* on: it may still become a swipe up */
static bool low_mine(lv_obj_t *o);                          /* a finger there is for something else: the arc, the screen itself, which has it already, a coin on its way */
static void low_tick(lv_timer_t *t) {
    lv_indev_t *in = lv_timer_get_user_data(t); lv_point_t p; lv_indev_get_point(in, &p); const bool down = lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED;
    if (pull.on && !low.on) { if (down) { pull_move(p); return; } pull_end(p, true); }
    else if (down && low.on && !fm.on && lv_obj_is_valid(low.o) && lv_obj_get_screen(low.o) == lv_screen_active()) {
        const float dx = p.x - pull.p0.x, dy = p.y - pull.p0.y, L = hypotf(dx, dy); if (L < pull_first()) return;
        low.on = false; if (-dy >= STY_MAP_F_SLANT * L) { lv_obj_send_event(low.o, LV_EVENT_PRESS_LOST, in); if (!fm.on && pull_begin(arc.scr, p)) { lv_indev_wait_release(in); return; } }
    }
    lv_timer_delete(t); low.t = NULL; low.on = false;
}
static void low_ev(lv_event_t *e) {                         /* every finger that comes down, whatever it is on */
    lv_indev_t *in = lv_event_get_target(e); lv_point_t p; lv_indev_get_point(in, &p); lv_obj_t *const o = lv_event_get_param(e); if (low.t || !o || fm.on || !arc.o || arc.own || arc.scr != lv_screen_active()) return;
    const bool circle = mm_scr_now() == lv_screen_active() && lv_obj_check_type(o, &lv_button_class); if (p.y <= LCD_R + (circle ? STY_MAP_F_LOW : STY_MAP_F_LOW_PAGE) * LCD_R || low_mine(o)) return;
    low.on = true; low.o = o; pull.on = pull.no = pull.own = false; pull.most = 0; pull.p0 = p; pull.t0 = lv_tick_get(); low.t = lv_timer_create(low_tick, 10, in);
}
static void pull_ev(lv_event_t *e) {
    const lv_event_code_t code = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p); lv_obj_t *o = lv_event_get_target(e); bool tap; const bool wheel = aw_finger(o, code, p, &tap);
    if (code == LV_EVENT_PRESSED) { if (o == arc.o) eyes_on(); pull.on = false; pull.no = fm.on; pull.own = false; pull.most = 0; pull.p0 = p; pull.t0 = lv_tick_get(); pull_was = false; pull_o = o; return; }
    if (code == LV_EVENT_PRESSING) {
        if (pull.no || wheel) return;
        if (!pull.on && (hypotf(p.x - pull.p0.x, p.y - pull.p0.y) < pull_first() || !pull_begin(o, p))) return;
        pull_move(p); return;
    }
    if (!tap && !pull.on) pull_was = true;                  /* it turned the wheel, or stopped it */
    if (pull.on) pull_end(p, code == LV_EVENT_RELEASED);
}
static void pull_end(lv_point_t p, bool let_go) {
    pull.on = false; const bool held = lv_tick_elaps(pull.t) > 90; float flick = held ? 0 : pull.pv; const uint32_t all = lv_tick_elaps(pull.t0); if (!held && all < 250) flick = LV_MAX(flick, ((p.x - pull.p0.x) * pull.wx + (p.y - pull.p0.y) * pull.wy) / pull.len * 1000 / LV_MAX(20u, all));   /* a quick one is over before its pace is known: then the whole of it counts */ const float way = (p.x - pull.p0.x) * pull.wx + (p.y - pull.p0.y) * pull.wy; const bool back = pull.k < 0,
        yes = let_go && (pull.own ? pull.p >= .6f * pull.most && (way >= STY_MAP_F_SURE * LCD_R || all < STY_MAP_F_QUICK_MS) : flick > (back ? STY_MAP_F_FLICK_BACK : STY_MAP_F_FLICK) || (pull.p > (back ? STY_MAP_F_BACK : STY_MAP_F_GO) && flick > -.5f));   /* from the arc or an edge circle itself a short way is enough, and so is any quick one; only a slow, tiny one or a finger that turned round drops it */
    if (yes) { came_t c = fm.door; came_by(&c); pull_go(pull.k); }
    if (!fm.on) return;                                     /* nothing left to do */
    film_run(yes && fm.to ? 1 : 0, held ? 0 : LV_CLAMP(-6.0f, LV_MAX(pull.v, flick), 6.0f));
}
/* ---------------- marble buttons (every screen's choices drop in like marbles) ----------------
   The choices are round buttons of different sizes, the first and biggest the way most people go. They drop
   in from the top one after another, bounce off each other and the round edge like rubber marbles in a bowl,
   and settle at the bottom. They can be tapped while they fall. The same drop every time: no randomness. */
#define MM_MAX 18                                  /* up to 7 choices sized by importance; more (coins) all alike */
/* The app's palette (PASTELS in index.html: seven colours, light and dark of each). The puck's own navy and
   light blue are Deep Blue's pair. A marble takes one pair: the light colour with the dark one for its words. */
typedef struct { lv_obj_t *b; float x, y, vx, vy, r; int t0; bool in, held, pinned, thrown, home; float r_to; uint32_t bg, ink; bool touch, lay, may_out, out, aimed; float glide, pull; float ax, ay; bool sign; bool rim; float sx, sy, sr, gx, gy, gr; } mm_ball;   /* home: the arc, Back; rim: a circle at the edge of the glass; sx, sy, sr: where those two stand, gx, gy, gr: where one glides from */
/* The splash hands its balls to Home, which carries on with them as its marbles */
static float eye_sleep;                                  /* 0 awake, 1 with his eyelids down */
static struct { bool on; float x, y; } mm_hand;
static mm_ball mm[MM_MAX]; static int mm_n, mm_frame, mm_still; static lv_timer_t *mm_timer; static lv_obj_t *mm_scr;
/* The marbles always settle soon. The physics follows the real clock (a slow frame takes a bigger step), and
   after 1.6 s without a finger on them they are slowed down until they stop, by 2.6 s at most. */
static uint32_t mm_t_start, mm_t_last;
/* A touch hits the brakes: moving marbles slow to a stop within a fraction of a second, where they are */
static bool mm_brake;
/* How the marbles move: shared/styles.js motion has the rule and the numbers, and the web app's step() does the same. Interaction
   sets Inertia (how far a throw slides, 1 to 5), Fall time (from the top to the bottom, in hundredths of a second; Gravity is the same number seen as a pull) and Elasticity
   (0 to 10 tenths of the height given back). */
static int set_inertia = SET_DEF_INERTIA, set_fall = SET_DEF_FALL_TIME, set_elastic = SET_DEF_ELASTIC;
static const float mm_drag[5] = SET_INERTIA_DRAG;
static float mo_fall(void) { return LV_CLAMP(10, set_fall, 160) / 100.0f; }
static float mo_gravity(void) { return 4 * LCD_R / (mo_fall() * mo_fall()); }
static float mo_rest_drag(float calm) { return (STY_MO_REST_DRAG + calm) / mo_fall(); }   /* a slow world comes to rest slower too, or a marble would stop halfway down a slope */
static float mo_eased(float v) {                            /* a finger's speed to a marble's, in radii a second: its own while gentle, held back more and more when fast */
    return v <= STY_MO_THROW_REAL ? v : LV_MIN(STY_MO_THROW_MAX, STY_MO_THROW_REAL * powf(v / STY_MO_THROW_REAL, logf(STY_MO_THROW_MAX / STY_MO_THROW_REAL) / logf(STY_MO_THROW_HARD / STY_MO_THROW_REAL)));
}
static float mo_bounce(void) { return sqrtf(LV_CLAMP(0, set_elastic, 10) / 10.0f); }   /* the share of the speed: the height goes with its square */
/* At Elasticity 1 the marbles keep all their energy. The small steps and the pushing apart would add or lose a little, so
   it is measured each frame (ke, and pe from the height) and the speeds are set right by this factor. hold: a finger, the
   bottom arc or an arriving marble is changing it now, so what there is now counts. */
static float mo_keep(float ke, float pe, float *e0, bool hold) {
    if (hold) { *e0 = NAN; return 1; }
    if (isnan(*e0)) { *e0 = ke + pe; return 1; }
    float want = *e0 - pe; return want > 0 && ke > 0 ? LV_CLAMP(0.9f, sqrtf(want / ke), 1.1f) : 1;
}
static uint32_t fs_t0; static float fs_at(int k);              /* how the first screen comes in, right after the opening: when that began, 0 once it is all there; fs_at: how far on, 0 to 1 */
enum { FS_GATHER, FS_SPLIT, FS_LOOK, FS_SMILE };
static bool mm_gliding, mm_handed;                          /* every circle glides to its place; straight from the opening */
static const menu_item *home_items_now(void);
/* A tunnel: one marble that takes in another one dragged or thrown onto it. Only a marble with a logo that a finger holds
   or has just thrown goes in; one that rolls or settles against it is a neighbour like any other. */
static const menu_item *mm_items;                          /* the list this screen's marbles were made from, one for one */
/* The arc and the circles at the edge stay where they are: the others bounce off them. gx, gy, gr: where one of them glides from, over glide_ms */
static uint32_t mm_glide_t; static int mm_glide_ms, mm_glide_gap;   /* 0: nothing glides; gap: each a little after the one before */
static void mm_seat(mm_ball *b) {
    const float f = mm_glide_ms ? ease_soft(((float)(int32_t)(lv_tick_get() - mm_glide_t) - mm_glide_gap * (int)(b - mm)) / mm_glide_ms) : 1;
    b->vx = b->vy = 0; b->x = b->gx + (b->sx - b->gx) * f; b->y = b->gy + (b->sy - b->gy) * f; b->in = true;
    if (!b->home) b->r = b->gr + (b->sr - b->gr) * f;
}
static void mm_glide_all(int ms) { mm_glide_t = lv_tick_get(); mm_glide_ms = ms; mm_glide_gap = 0; for (int i = 0; i < mm_n; i++) { mm[i].gx = mm[i].x; mm[i].gy = mm[i].y; mm[i].gr = mm[i].r; } }
static int ball_full(lv_obj_t *o) { for (int i = 0; i < mm_n; i++) if (mm[i].b == o) { return (int)(2 * LV_MAX(mm[i].r, mm[i].r_to)); } return 0; }
static lv_obj_t *mm_tunnel; static bool (*mm_tunnel_takes)(int arg); static bool mm_tunnel_open;
static int mm_tunnel_at(void) { if (mm_tunnel) for (int i = 0; i < mm_n; i++) if (mm[i].b == mm_tunnel) return i; return -1; }
static bool mm_goes(int k) { return mm_items[k].icon || mm_items[k].drops; }   /* one that can be let go into another: a coin, a person of the swap wheel */
static bool mm_flies(int k) { return (mm[k].held || (mm[k].thrown && mm[k].aimed)) && !mm[k].home && mm_goes(k); }
static bool mm_over(int k, int t) {                         /* one's middle over the other: a big coin can't come as far down as a small tunnel */
    float dx = mm[k].x - mm[t].x, dy = mm[k].y - mm[t].y, m = mm_items[t].arc ? mm[t].r + .6f * mm[k].r : LV_MAX(mm[k].r, mm[t].r); return dx * dx + dy * dy < m * m;
}
static void mm_tunnel_look(int t, bool open) {              /* open: its colours the other way round, while a coin is over it */
    if (t < 0 || open == mm_tunnel_open || mm_items[t].arc) return;
    mm_tunnel_open = open;
    lv_obj_t *l = lv_obj_get_child(mm[t].b, 0); lv_color_t face = lv_color_hex(open ? mm[t].ink : mm[t].bg);
    lv_obj_set_style_bg_color(mm[t].b, face, 0); lv_obj_set_style_bg_grad_color(mm[t].b, lv_color_darken(face, 40), 0);
    if (l) lv_obj_set_style_text_color(l, lv_color_hex(open ? mm[t].bg : mm[t].ink), 0);
}
static int mm_eating;                                       /* coins on their way in: the tunnel stays open for them */
static float mm_eat_x, mm_eat_y, mm_eat_r; static int32_t mm_eat_s;
static void mm_eat_step(void *o, int32_t v) {               /* v: 0 to 1000, sinking into the tunnel's middle, smaller and smaller */
    int t = mm_tunnel_at(); if (t < 0) return;
    if (mm_items[t].arc) { lv_obj_set_y(o, (int)lrintf(mm_eat_y - mm_eat_r - v / 1000.0f * (mm_eat_y + mm_eat_r + 8))); return; }   /* on up, through the arc and out of sight */
    float f = v / 1000.0f, r = mm_eat_r * (1 - f), x = mm_eat_x + (mm[t].x - mm_eat_x) * LV_MIN(1.0f, f * 2), y = mm_eat_y + (mm[t].y - mm_eat_y) * LV_MIN(1.0f, f * 2);
    lv_obj_t *l = lv_obj_get_child(o, 0), *im = lv_obj_get_child(o, 1);
    if (l) lv_obj_set_style_opa(l, (lv_opa_t)(255 * LV_MAX(0.0f, 1 - f * 3)), 0);
    if (im) { lv_image_set_scale(im, (uint32_t)LV_MAX(1, mm_eat_s * (1 - f))); lv_obj_align(im, LV_ALIGN_CENTER, 0, 0); }
    lv_obj_set_size(o, (int)(2 * r), (int)(2 * r)); lv_obj_set_pos(o, (int)lrintf(x - r), (int)lrintf(y - r));
}
static void mm_eat_done(lv_anim_t *a) { if (mm_eating) mm_eating--; if (!mm_eating) mm_tunnel_look(mm_tunnel_at(), false); lv_obj_delete_async(a->var); }
static void mm_clock(void); static void mm_play(lv_timer_t *t);
/* While a coin is held, or on its way in, the circle it can be dropped into comes a little nearer, and says so (docs/coins-circle-above-preview.html travel) */
static void arc_name(lv_obj_t *l, const char *t, float nearer);
static float mm_nearer; static void (*mm_drops)(int k);   /* mm_drops: a coin let go over the bottom arc goes in there */
static mm_ball mm_take(int k) {                             /* marble k leaves the others: it is no longer one of them */
    const mm_ball b = mm[k]; menu_item *items = (menu_item *)mm_items;   /* a list with a tunnel is the screen's own, not a constant */
    memmove(&mm[k], &mm[k + 1], (size_t)(mm_n - k - 1) * sizeof mm[0]); memmove(&items[k], &items[k + 1], (size_t)(mm_n - k - 1) * sizeof items[0]); mm_n--;
    lv_obj_remove_flag(b.b, LV_OBJ_FLAG_CLICKABLE); lv_obj_move_foreground(b.b); return b;
}
static void mm_on(void) {                                    /* the rest move into the gap */
    mm_still = 0; mm_clock(); if (mm_frame > mm[mm_n - 1].t0 + 11) mm_frame = mm[mm_n - 1].t0 + 11;
    if (!mm_timer) mm_timer = lv_timer_create(mm_play, 16, NULL);
}
static bool mm_eat(int k) {                                 /* marble k goes into the tunnel, and the rest close the gap */
    mm[k].held = mm[k].thrown = false;
    if (!mm_tunnel_takes(mm_items[k].arg)) { mm_tunnel_look(mm_tunnel_at(), false); return false; }
    const mm_ball b = mm_take(k); lv_obj_t *im = lv_obj_get_child(b.b, 1);
    mm_eat_x = b.x; mm_eat_y = b.y; mm_eat_r = b.r; mm_eat_s = im ? lv_image_get_scale(im) : 256;
    mm_eating++; mm_tunnel_look(mm_tunnel_at(), true);
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b.b); lv_anim_set_exec_cb(&a, mm_eat_step);
    lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, 380); lv_anim_set_path_cb(&a, lv_anim_path_ease_in); lv_anim_set_completed_cb(&a, mm_eat_done);
    lv_anim_start(&a); mm_on();
    return true;
}
static void mm_clock(void) { mm_t_start = mm_t_last = lv_tick_get(); }
static void mm_stop(void) { if (mm_timer) { lv_timer_delete(mm_timer); mm_timer = NULL; } }
/* Where each screen's marbles came to rest, so going back to a screen starts them there with a little jiggle
   instead of dropping them all again. Kept until the puck restarts. */
#define MM_SEEN 16
static EXT_RAM_BSS_ATTR struct { const void *items; int n; int16_t x[MM_MAX], y[MM_MAX]; int8_t opened; uint32_t bg, ink, when; char name[24]; } mm_seen[MM_SEEN];   /* name: what the arc of a screen that leads back to it says; when: the last seen of two with one name counts */   /* bg, ink: the screen's own colours */
static char mm_name[24]; static const char *mm_called;      /* the marble screen up now by its name: its title's, or mm_called set just before for one with no title */
static uint32_t mm_cur_bg, mm_cur_ink;                  /* the colours the marble screen up now was opened in */   /* opened: the marble tapped to leave, -1 none */
static int mm_seen_find(const void *items, int n) { for (int i = 0; i < MM_SEEN; i++) if (mm_seen[i].items == items && mm_seen[i].n == n) return i; return -1; }
static void mm_remember(void) {
    if (!mm_items || !mm_n) return;
    int k = mm_seen_find(mm_items, mm_n);
    if (k < 0) { static int next; k = next++ % MM_SEEN; mm_seen[k].opened = -1; }
    mm_seen[k].items = mm_items; mm_seen[k].n = mm_n; mm_seen[k].bg = mm_cur_bg; mm_seen[k].ink = mm_cur_ink; static uint32_t when; mm_seen[k].when = ++when; memcpy(mm_seen[k].name, mm_name, sizeof mm_name);
    for (int i = 0; i < mm_n; i++) { mm_seen[k].x[i] = (int16_t)lrintf(mm[i].x); mm_seen[k].y[i] = (int16_t)lrintf(mm[i].y); }
}
static void mm_gone(lv_event_t *e) { if (lv_event_get_target(e) != mm_scr) return; mm_stop(); mm_n = 0; mm_scr = NULL; }   /* the old screen goes after the new one is up */
/* One step, one frame: the picture is drawn right after the marbles have moved. On timers of their own, 16 ms for the
   marbles and 15 for the picture, a frame now and then showed no step, or two. */
static void mm_tick(lv_timer_t *t);
static bool screen_dark(void);
static void mm_play(lv_timer_t *t) {
    mm_tick(t); draw_now();
}
static bool mm_hurry; static float mm_e0 = NAN;
static void mm_tick(lv_timer_t *t) {
    /* The same gravity from the moment a marble is let go until it lies still, by the clock. mm_hurry:
       finding out, unseen, where a new screen's marbles will rest; the pull is strong there, so that it takes no time. */
    uint32_t ms = lv_tick_elaps(mm_t_last); mm_t_last = lv_tick_get();
    ms = mm_hurry ? 16 : LV_CLAMP(1, ms, 50);
    if (mm_brake) for (int i = 0; i < mm_n; i++) if (!mm[i].held && !mm[i].thrown) { mm[i].vx *= 0.7f; mm[i].vy *= 0.7f; }
    const int subs = (int)LV_MAX(16, ms), il = LV_CLAMP(1, set_inertia, 5) - 1;   /* steps of a thousandth of a second or less, so a slow frame moves as a fast one does */
    const bool ever = !mm_hurry && set_elastic >= 10;   /* Elasticity 1: nothing is lost */
    const float g = mm_hurry ? 50000 : mo_gravity(), e = mm_hurry ? 0.72f : mo_bounce(), dt = ms / 1000.0f / subs;
    /* a touch slower than this is a rest: it doesn't bounce, and what rests loses its speed. Without it a packed pile, as the
       coins under Addresses, trembled. */
    static const float set_s[2] = STY_MO_SETTLE_FALLS, set_d[2] = STY_MO_SETTLE_DRAG;
    uint32_t age = lv_tick_elaps(mm_t_start);
    bool busy = false; for (int i = 0; i < mm_n; i++) busy |= mm[i].held || mm[i].thrown;
    const float longer = 1000 * mo_fall(), slow = 2.5f * g * dt + sqrtf(2 * g * STY_MO_REST_HOP * LCD_R),
                calm = busy || mm_hurry || age < set_s[0] * longer ? 0 : set_d[age < set_s[1] * longer ? 0 : 1],
                roll = ever ? 1 : expf(-(mm_hurry ? 2 * STY_MO_REST_DRAG : mo_rest_drag(calm)) * dt), slide = ever ? 1 : expf(-mm_drag[il] * dt);
    for (int i = 0; i < mm_n; i++) mm[i].lay = false;
    float energy = 0;
    /* pinned: only while a finger's touch holds them still in the air (mm_brake); let go, they fall (mm_let_fall) */
    const int tun = mm_tunnel_at(); int eat = -1;
    if (mm_drop_word) {                                     /* the circle above, or in the arc the one below, comes nearer and says what a drop does */
        bool up = mm_eating > 0; for (int i = 0; i < mm_n; i++) up |= mm[i].held && mm_goes(i);
        mm_hold = LV_CLAMP(0.0f, mm_hold + (up ? ms / 220.0f : ms / -300.0f), 1.0f); mm_nearer = roundf(ease_soft(mm_hold) * STY_ARC_NEARER * LCD_R);
        const bool drop = mm_hold > .5f; lv_obj_t *const w = tun >= 0 ? lv_obj_get_child(mm[tun].b, 0) : arc.scr == mm_scr ? arc.word : NULL; const char *t = drop ? mm_drop_word : tun >= 0 ? mm_items[tun].label : arc.at.text;
        if (w) { if (tun >= 0) arc_name(w, t, mm_nearer); else { arc_out(-mm_nearer); arc_word_shows(); if (arc.smile) lv_obj_set_style_opa(arc.smile, (lv_opa_t)(255 * LV_MAX(0.0f, 1 - 2 * mm_hold)), 0); if (strcmp(lv_label_get_text(w), t)) lv_label_set_text(w, t); const float wide = text_w(t, arc.at.font); lv_obj_set_pos(w, (int)lrintf(DOME_R - wide / 2), (int)lrintf(((1 - STY_ARC_TOP) * LCD_R + mm_nearer) / 2 - arc.at.h / 2)); } lv_obj_set_style_opa(w, (lv_opa_t)(255 * fabsf(2 * mm_hold - 1)), 0); }
    }
    for (int sub = 0; sub < subs; sub++) {
        for (int i = 0; i < mm_n; i++) {
            mm_ball *b = &mm[i]; if (b->t0 > mm_frame) continue;
            if (b->home || b->rim || mm_gliding) { mm_seat(b); if (i == tun) b->y += mm_nearer;
            } else if (b->held || b->pinned) { b->vx = b->vy = 0; }   /* under the finger, or held still by a touch */
            else {
                float gx = 0, gy = mm_brake && !b->thrown ? 0 : g, ux = b->x - LCD_R, uy = b->y - LCD_R;
                b->glide = LV_MAX(0.0f, b->glide - dt);
                if (b->out) { float ud = LV_MAX(1.0f, sqrtf(ux * ux + uy * uy)); ux /= ud; uy /= ud; gx = -ux * b->pull; gy = -uy * b->pull;
                    float side = (b->vy * ux - b->vx * uy) * LV_MIN(1.0f, 3 * dt); b->vx += side * uy; b->vy -= side * ux; }   /* past the edge, down is towards the circle */
                else if (b->thrown && b->aimed && tun >= 0) {   /* thrown towards the tunnel, it is drawn in: no need to aim to the pixel */
                    float tx = mm[tun].x - b->x, ty = mm[tun].y - b->y, td = sqrtf(tx * tx + ty * ty), v = sqrtf(b->vx * b->vx + b->vy * b->vy);
                    if (td > 1 && td < 170 && v > 1 && (b->vx * tx + b->vy * ty) > 0.8f * v * td) {
                        float w = LV_MAX(v, 400.0f), k = LV_MIN(1.0f, 12 * dt); gy = 0;
                        b->vx += (tx / td * w - b->vx) * k; b->vy += (ty / td * w - b->vy) * k;
                    }
                }
                if (b->touch && b->thrown && b->glide <= 0) { b->thrown = b->may_out = false; mm_clock(); }   /* landed: from now on it settles */
                if (b->touch) { float f = b->glide > 0 ? slide : roll; b->vx *= f; b->vy *= f; }
                b->x += (b->vx + gx * dt / 2) * dt; b->y += (b->vy + gy * dt / 2) * dt; b->vx += gx * dt; b->vy += gy * dt;
            }
            b->touch = false;
            float dx = b->x - LCD_R, dy = b->y - LCD_R, d = sqrtf(dx * dx + dy * dy), lim = LCD_R * (1 - 1.5f * STY_MAP_GAP) - b->r;
            if (d > lim && !b->home && !b->rim && !mm_gliding && !b->out && (b->in || b->y > LCD_R - 60)) {
                float nx = dx / d, ny = dy / d, vn = b->vx * nx + b->vy * ny;
                if (b->may_out && vn > STY_MO_BREAK_OUT * LCD_R && dy < STY_MO_OUT_BELOW * LCD_R) {   /* a throw flies on past the edge, and comes back */
                    b->out = true; b->may_out = false; b->pull = LV_MAX(g, (b->vx * b->vx + b->vy * b->vy) / (2 * STY_MO_OUT_MOST_PUCK * LCD_R)); }
                else {
                    b->x = LCD_R + nx * lim; b->y = LCD_R + ny * lim;
                    bool rest = vn <= slow; b->lay |= rest; b->touch = rest;
                    if (!rest) b->may_out = false;
                    if (vn > 0) { float ee = rest && !ever ? 0 : e; b->vx -= (1 + ee) * vn * nx; b->vy -= (1 + ee) * vn * ny; }
                }
            }
            if (b->out && d < lim) b->out = false;
            if (d < lim) b->in = true;
        }
        for (int i = 0; i < mm_n; i++) for (int j = i + 1; j < mm_n; j++) {
            mm_ball *a = &mm[i], *c = &mm[j]; if (a->t0 > mm_frame || c->t0 > mm_frame || a->out || c->out) continue;   /* one past the edge meets nobody, so nothing can keep it out */
            if (mm_drops && ((a->home && c->held) || (c->home && a->held))) continue;   /* one under the finger may lie over the arc it is dropped into */
            float dx = c->x - a->x, dy = c->y - a->y, d2 = dx * dx + dy * dy, m = a->r + c->r + STY_MAP_GAP * LCD_R; if (mm_gliding || ((a->home || a->rim) && (c->home || c->rim))) continue;
            if (d2 < m * m) {
                if (tun >= 0 && ((i == tun && mm_flies(j)) || (j == tun && mm_flies(i)))) {   /* over the tunnel, not against it; thrown, it falls in */
                    int k = i == tun ? j : i; if (mm[k].thrown && mm_over(k, tun)) eat = k;
                    continue;
                }
                if (tun >= 0 && ((a->thrown && a->aimed && !c->home) || (c->thrown && c->aimed && !a->home))) continue;   /* and it flies over the coins in between */
                float d = LV_MAX(sqrtf(d2), 0.001f);
                float nx = dx / d, ny = dy / d, ov = m - d, ma = a->r * a->r, mc = c->r * c->r;
                bool fa = a->held || a->pinned || a->home || a->rim, fc = c->held || c->pinned || c->home || c->rim;
                if (fa) ma = 1e9f;                                  /* a held or placed marble, or Back, pushes the others aside */
                if (fc) mc = 1e9f;
                if (fa && fc) { ma = mc = 1; if (a->home || a->rim) ma = 1e9f; if (c->home || c->rim) mc = 1e9f; }
                float tot = ma + mc;
                float rv = (c->vx - a->vx) * nx + (c->vy - a->vy) * ny; bool rest = -rv <= slow;
                if (rest) a->touch = c->touch = a->lay = c->lay = true;
                if (!fa && !fc) ov = LV_MAX(0.0f, ov - 0.3f) * 0.8f;   /* a hair of overlap is left, and the rest let out softly: no trembling */
                a->x -= nx * ov * mc / tot; a->y -= ny * ov * mc / tot; c->x += nx * ov * ma / tot; c->y += ny * ov * ma / tot;
                if (rv < 0) { float jj = -(1 + (rest && !ever ? 0 : e)) * rv / (1 / ma + 1 / mc); a->vx -= jj * nx / ma; a->vy -= jj * ny / ma; c->vx += jj * nx / mc; c->vy += jj * ny / mc; }
            }
        }
    }
    for (int i = 0; i < mm_n; i++) {
        mm_ball *b = &mm[i];
        if (b->t0 > mm_frame || b->home) continue;
        if (lv_obj_has_flag(b->b, LV_OBJ_FLAG_HIDDEN)) lv_obj_remove_flag(b->b, LV_OBJ_FLAG_HIDDEN);
        int w = (int)(2 * b->r); bool grown = lv_obj_get_width(b->b) != w;
        if (grown) {                /* a growing marble: its size, and its word fading in */
            lv_obj_set_size(b->b, w, w); lv_obj_t *l = lv_obj_get_child(b->b, 0);
            if (l && b->r_to > 0) lv_obj_set_style_opa(l, (lv_opa_t)(255 * LV_MIN(1.0f, b->r / b->r_to)), 0);
        }
        float px = b->x - b->r, py = b->y - b->r;             /* drawn in a new place only when it has really moved, never back and forth between two */
        if (grown || fabsf(px - lv_obj_get_x_aligned(b->b)) > 0.75f || fabsf(py - lv_obj_get_y_aligned(b->b)) > 0.75f) lv_obj_set_pos(b->b, (int)lrintf(px), (int)lrintf(py));
        energy += b->vx * b->vx + b->vy * b->vy;
    }
    if (tun >= 0) {
        if (eat >= 0 && mm_eat(eat)) return;
        bool over = false; for (int i = 0; i < mm_n; i++) if (mm_flies(i) && mm_over(i, tun)) over = true;
        if (over || !mm_eating) mm_tunnel_look(tun, over);
    }
    mm_frame++;
    bool holding = mm_drop_word && mm_hold > 0, lay = true;                       /* lay: every one rests on something; one in the air is never stopped */
    for (int i = 0; i < mm_n; i++) { holding |= mm[i].held || mm[i].thrown; if (!mm[i].home && !mm[i].rim && !mm[i].lay) lay = false; }
    if (ever) {
        bool hold = mm_brake || mm_frame <= mm[mm_n - 1].t0 + 10; float ke = 0, pe = 0;
        for (int i = 0; i < mm_n; i++) if (!mm[i].home && !mm[i].rim) { mm_ball *b = &mm[i]; float m = b->r * b->r / 2000; hold |= b->held || b->out || b->r_to > b->r; ke += m * (b->vx * b->vx + b->vy * b->vy) / 2; pe -= m * g * b->y; }
        float f = mo_keep(ke, pe, &mm_e0, hold); if (f != 1) for (int i = 0; i < mm_n; i++) { mm[i].vx *= f; mm[i].vy *= f; }
    }
    mm_still = !holding && (lay || mm_hurry) && mm_frame > mm[mm_n - 1].t0 + 10 && energy < (mm_hurry ? 2500 : 16) * mm_n ? mm_still + 1 : 0;
    if (mm_brake && !holding && (energy < 400 * mm_n || age > 400)) {   /* stopped: each stays where it is */
        for (int i = 0; i < mm_n; i++) { mm[i].vx = mm[i].vy = 0; mm[i].pinned = true; }
        mm_brake = false; mm_remember(); mm_stop(); return;
    }
    static uint32_t rest_t;                                 /* nobody moved a pixel in 0.4 seconds, a little more once settling: at rest */
    const float near = !ever && age > set_s[0] * longer ? STY_MO_STILL * LCD_R : 1;
    if (lv_tick_elaps(rest_t) >= 400) {
        bool lie = lay && mm_frame > mm[mm_n - 1].t0 + 10;
        for (int i = 0; i < mm_n; i++) { mm_ball *b = &mm[i]; if (fabsf(b->x - b->ax) + fabsf(b->y - b->ay) > near || b->r_to > b->r) lie = false; b->ax = b->x; b->ay = b->y; }
        rest_t = lv_tick_get(); if (lie) mm_still = 21;
    }
    if (mm_glide_ms) { if ((int32_t)(lv_tick_get() - mm_glide_t) >= mm_glide_ms + mm_glide_gap * mm_n + 20) { mm_glide_ms = 0; for (int i = 0; i < mm_n; i++) { mm[i].gx = mm[i].sx; mm[i].gy = mm[i].sy; mm[i].gr = mm[i].sr; } fs_t0 = 0; if (mm_gliding) { mm_gliding = mm_handed = false; mm_remember(); mm_stop(); } } return; }
    if (!holding && (mm_still > 20 || (lay && !ever && age > 8 * LV_MAX(1000.0f, longer)))) { mm_e0 = NAN; mm_remember(); mm_stop(); }   /* settled */
}
static int set_caps;                                    /* set further down, with the other display settings */
static void face_load(void);
static lv_obj_t *mm_scr_now(void) { return mm_scr; }
/* Every marble falls again: a touch had stopped them where they were, or one was carried off the pile and let go. */
static void mm_let_fall(void) {
    bool any = mm_brake; mm_brake = false;
    for (int i = 0; i < mm_n; i++) { any |= mm[i].pinned; mm[i].pinned = false; }
    if (!any) return;
    mm_wake();
}
static void mm_wake(void) { if (!mm_scr || !mm_n) return; mm_still = 0; mm_clock(); if (!mm_timer) mm_timer = lv_timer_create(mm_play, 16, NULL); }
/* A circle opens its screen: the way there starts from where it shows (see film_goes). */
static came_t came_ball(int k) {
    came_t c = { .how = CAME_IN, .x = mm[k].x, .y = mm[k].y, .r = mm[k].r, .bg = lv_color_hex(mm[k].bg), .ink = lv_color_hex(mm[k].ink), .coin = mm_items[k].icon != NULL };
    if (mm[k].home) { c.cover = true; c.name = arc.at; return c; }   /* the arc itself, and its name comes where his smile was */
    lv_obj_t *l = label_of(mm[k].b); if (l && !c.coin) label_words(l, &c.name); return c;
}
static void mm_open(int k, lv_event_t *e) {
    const menu_item *it = &mm_items[k]; if (!it->go || (mm[k].home && lv_tick_elaps(home_since) < STY_DOME_WAIT_MS)) return;   /* Back led Home a moment ago: a second tap on the same spot opens nothing (shared/styles.js bottom_arc.wait_ms) */
    if (rim_turned > 0.15f) { rim_turned = 0; return; }
    const came_t c = came_ball(k); came_by(&c); mm_remember(); { const int n = mm_seen_find(mm_items, mm_n); if (n >= 0) mm_seen[n].opened = (int8_t)k; }
    scr_bg = mm[k].bg; scr_ink = mm[k].ink; menu_go(it, e);  /* app v1.1.374: the screen opens in the colour the marble showed */
    if (mm_scr && lv_screen_active() == mm_scr && !fm.on) { scr_bg = mm_cur_bg; scr_ink = mm_cur_ink; }   /* its tap stayed on this screen */
}
static void pull_go(int k) {
    if (k >= 0) { home_since = lv_tick_get() - STY_DOME_WAIT_MS; mm_open(k, NULL); return; }   /* a swipe is never the second half of a double tap: it needs no wait */
    if (arc.o && arc.cb) { click_play(); menu_arg = 0; arc.cb(NULL); }
}
static void pull_arc(void) { if (arc.o && (!arc.own || arc.item >= 0) && arc.scr == lv_screen_active()) pull_go(arc.item >= 0 && mm_scr == arc.scr ? arc.item : -1); }
static bool low_mine(lv_obj_t *o) {
    if (o == arc.o || o == lv_screen_active() || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) return true; for (int i = 0; i < mm_n && mm_scr == lv_screen_active(); i++) if (mm[i].b == o) return mm[i].rim || mm[i].sign || mm_goes(i); return false;
}
static int pull_pick(lv_obj_t *o, float ux, float uy, came_t *c, float *wx, float *wy, float *len) {
    const bool circles = mm_scr && lv_screen_active() == mm_scr, has_back = arc.o && !arc.own && arc.scr == lv_screen_active(); int k = -2; float most = .88f; const float home = has_back ? -uy : -1;
    const bool low_start = pull.p0.y > LCD_R + STY_MAP_F_LOW * LCD_R; if (low_start) most = STY_MAP_F_SLANT;
    const bool on_arc = arc.o && arc.scr == lv_screen_active() && (o == arc.o || (o == arc.scr && near_arc(pull.p0)));
    if (has_back && on_arc) { if (home > .35f) { k = -1; pull.own = true; } }
    else if (on_arc && arc.item >= 0 && circles) { if (-uy > .35f) { k = arc.item; pull.own = true; } }
    else {
        if (home > most) { most = home; k = -1; pull.own = low_start; }   /* from low down a short way is enough, as from the arc */
        else if (low_start && circles && !has_back && arc.item >= 0 && arc.scr == lv_screen_active() && -uy > most) { most = -uy; k = arc.item; pull.own = true; }
        for (int i = 0; circles && i < mm_n; i++) if (mm[i].rim && mm_items[i].go && !mm_items[i].here) {
            const float bx = LCD_R - mm[i].x, by = LCD_R - mm[i].y, L = LV_MAX(1.0f, hypotf(bx, by)), d = (ux * bx + uy * by) / L; if (mm[i].b == o && d > .35f) { if (k != -1 || home <= d) { k = i; pull.own = true; break; } } else if (d > most) { most = d; k = i; pull.own = false; }
        }
    }
    if (k == -2) return k;
    if (k >= 0 && mm[k].home) { *c = came_ball(k); *wx = 0; *wy = -1; *len = (STY_ARC_TOP + STY_ARC_R) * LCD_R; return k; }
    if (k == -1) { *c = came_arc(); *wx = 0; *wy = -1; *len = (arc_top + STY_ARC_R) * LCD_R; }
    else { *c = came_ball(k); const float bx = LCD_R - mm[k].x, by = LCD_R - mm[k].y, L = LV_MAX(1.0f, hypotf(bx, by)); *wx = bx / L; *wy = by / L; *len = LV_MAX(.7f * LCD_R, L); }
    return k;
}
/* Moving the marbles: a finger can drag a marble anywhere; the others make room. Let go, it drops back
   to the pile, or slides first if it was thrown. Only a quick tap presses it: let go within 0.4 s, having moved less than 10 px. A drag never presses. */
static lv_point_t mm_p0, mm_grab, mm_pl; static uint32_t mm_t0, mm_tl; static bool mm_dragging;
static float mm_fvx, mm_fvy;                           /* the finger's speed, smoothed, for the throw */
static void mm_word(const menu_item *it, int i); static void mm_loose(void);
static void signs_again(void) { for (int i = 0; mm_scr && mm_scr == lv_screen_active() && i < mm_n; i++) if (mm[i].sign) mm_word(&mm_items[i], i); }
static void sign_tap(int k, lv_point_t p, lv_event_t *e) {
    menu_item one = mm_items[k]; if (one.asks && one.asks()) { mm_open(k, e); return; }
    if (one.pick_n) { if (one.at() < 0) return; one.arg = sign_choice(mm[k].b, p.x); }
    menu_go(&one, e); signs_again();
}
static void mm_touch(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *o = lv_event_get_target(e);
    int k = -1; for (int i = 0; i < mm_n; i++) if (mm[i].b == o) k = i;
    if (k < 0) return;
    mm_ball *b = &mm[k]; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (b->rim || b->home) {                                /* at the edge, or in the arc: a tap opens it, a drag pulls its screen in */
        const bool was = pull.on; if (code == LV_EVENT_PRESSED) { mm_p0 = p; mm_t0 = lv_tick_get(); }
        pull_ev(e); if (was || pull.on || code != LV_EVENT_RELEASED) return;
        if (LV_ABS(p.x - mm_p0.x) + LV_ABS(p.y - mm_p0.y) < 12 && !fm.on) { if (b->sign) sign_tap(k, p, e); else if (mm_items[k].here) menu_go(&mm_items[k], e); else mm_open(k, e); }
        return;
    }
    if (mm_gliding || fm.on) return;
    if (code == LV_EVENT_PRESSED && mm_timer) { mm_brake = true; mm_clock(); }
    if (code == LV_EVENT_PRESSED) { mm_p0 = mm_pl = p; mm_t0 = mm_tl = lv_tick_get(); mm_fvx = mm_fvy = 0; b->thrown = b->may_out = b->out = false; mm_dragging = false; mm_grab.x = (int32_t)(p.x - b->x); mm_grab.y = (int32_t)(p.y - b->y); return; }
    if (code == LV_EVENT_PRESSING) {
        uint32_t el = lv_tick_elaps(mm_tl);
        if (el >= 8) {                                     /* the finger's speed over the last moments */
            float ivx = (p.x - mm_pl.x) * 1000.0f / el, ivy = (p.y - mm_pl.y) * 1000.0f / el;
            mm_fvx = 0.5f * ivx + 0.5f * mm_fvx; mm_fvy = 0.5f * ivy + 0.5f * mm_fvy; mm_pl = p; mm_tl = lv_tick_get();
        }
        if (!mm_dragging && LV_ABS(p.x - mm_p0.x) + LV_ABS(p.y - mm_p0.y) < 10) return;
        if (!mm_dragging) { mm_loose(); mm_dragging = true; mm_brake = false; for (int i = 0; i < mm_n; i++) mm[i].pinned = false; b->held = true; lv_obj_remove_state(o, LV_STATE_PRESSED); }
        float lim = LCD_R * (1 - 1.5f * STY_MAP_GAP) - b->r, nx = p.x - mm_grab.x, ny = p.y - mm_grab.y, dx = nx - LCD_R, dy = ny - LCD_R, d = sqrtf(dx * dx + dy * dy);
        if (d > lim) { nx = LCD_R + dx / d * lim; ny = LCD_R + dy / d * lim; }   /* kept on the screen */
        for (int i = 0; i < mm_n && !mm_drops; i++) if (mm[i].home) {   /* and above the bottom arc */
            float hx = nx - mm[i].x, hy = ny - mm[i].y, hd = sqrtf(hx * hx + hy * hy), hm = mm[i].r + b->r + 4;
            if (hd < hm && hd > 0.01f) { nx = mm[i].x + hx / hd * hm; ny = mm[i].y + hy / hd * hm; }
        }
        b->x = nx; b->y = ny; b->in = true;
        lv_obj_set_pos(o, (int)lrintf(b->x - b->r), (int)lrintf(b->y - b->r));
        mm_still = 0; mm_clock(); if (mm_frame > mm[mm_n - 1].t0 + 11) mm_frame = mm[mm_n - 1].t0 + 11;
        if (!mm_timer) mm_timer = lv_timer_create(mm_play, 16, NULL);   /* the others move out of the way */
        return;
    }
    if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
        if (mm_dragging) {
            int tun = mm_tunnel_at(); bool drop = tun >= 0 && k != tun && mm_flies(k) && mm_over(k, tun);
            b->held = false; mm_dragging = false; float ax, ay; arc_mid(0, &ax, &ay);
            if (mm_drops && arc.scr == mm_scr && mm_goes(k) && hypotf(b->x - ax, b->y - ay) < DOME_R + .6f * b->r) { mm_drops(k); return; }
            if (drop && mm_eat(k)) return;                  /* let go over the tunnel */
            if (lv_tick_elaps(mm_tl) > 90) mm_fvx = mm_fvy = 0;      /* the finger stopped before it lifted: no throw */
            static const float by[5] = STY_MO_GLIDE_BY_INERTIA;
            float v = sqrtf(mm_fvx * mm_fvx + mm_fvy * mm_fvy), cap = v > 1 ? mo_eased(v / LCD_R) * LCD_R / v * LV_MIN(1, sqrtf(SET_DEF_FALL_TIME / 100.0f / mo_fall())) : 1;
            if (v > 80) {
                float tx = tun >= 0 ? mm[tun].x - b->x : 0, ty = tun >= 0 ? mm[tun].y - b->y : 0;
                b->aimed = tun >= 0 && k != tun && mm_items[k].icon && mm_fvx * tx + mm_fvy * ty > 0.8f * v * sqrtf(tx * tx + ty * ty);
                b->thrown = b->may_out = true; b->vx = mm_fvx * cap; b->vy = mm_fvy * cap;   /* thrown: up, slower, down, a bounce */
                b->glide = LV_MIN(STY_MO_GLIDE_MAX_S, STY_MO_GLIDE_S + v * cap / LCD_R * STY_MO_GLIDE_PER_SPEED) * by[LV_CLAMP(1, set_inertia, 5) - 1]; }
            mm_still = 0; mm_clock(); if (mm_frame > mm[mm_n - 1].t0 + 11) mm_frame = mm[mm_n - 1].t0 + 11;
            if (!mm_timer) mm_timer = lv_timer_create(mm_play, 16, NULL);
            return;
        }
        const menu_item *it = &mm_items[k];
        if (code == LV_EVENT_RELEASED && lv_tick_elaps(mm_t0) < 400 && it->here && !(it->asks && it->asks())) {
            menu_go(it, e);
            mm_let_fall();
        }
        else if (code == LV_EVENT_RELEASED && lv_tick_elaps(mm_t0) < 400) { mm_open(k, e); if (mm_scr && !fm.on && lv_screen_active() == mm_scr) mm_let_fall(); }   /* a quick tap */
        else mm_let_fall();
    }
}
/* Marble words in normal case by default; Display > Letters can switch them to capitals (key "caps") */
static int set_caps = SET_DEF_CAPS;
static void mm_screen_press(lv_event_t *e) {
    if (lv_event_get_target(e) != mm_scr) return;
    if (lv_event_get_code(e) == LV_EVENT_SHORT_CLICKED) { lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); him_tapped(p); return; }
    if (lv_event_get_code(e) != LV_EVENT_PRESSED) { mm_let_fall(); return; }   /* the finger is gone */
    if (mm_timer && !mm_glide_ms) { mm_brake = true; mm_clock(); }
    static uint32_t last;                                 /* a double tap beside the marbles goes up a level, like Back */
    if (last && lv_tick_elaps(last) < 350 && mm_items) {
        last = 0;
        if (arc.scr == mm_scr && arc.o && !arc.own) { const came_t c = came_arc(); came_by(&c); pull_go(-1); }
        return;
    }
    last = lv_tick_get();
}
static uint32_t mm_used[2 * MM_MAX]; static int mm_nused;
static const uint32_t *mm_shown(const uint32_t *c, bool inv) { static uint32_t two[2]; two[0] = c[set_light ^ inv]; two[1] = c[!(set_light ^ inv)]; return two; }   /* a pair of the palette, as it shows now */
static const uint32_t *mm_pick_colour(bool inv) {             /* the next palette pair that looks unlike the screen and the marbles so far */
    for (int pass = 0; pass < 2; pass++) {
        int m = pass ? MENU_PAL_N : pal_n;
        for (int j = 0; j < m; j++) {
            const uint32_t *c = pass ? pal_def[j] : pal_c[j];
            bool same = false;
            for (int u = 0; u < mm_nused && !same; u++) same = colour_dist(c[inv], mm_used[u]) < STY_COLOUR_SAME;
            if (!same) { if (mm_nused < 2 * MM_MAX) mm_used[mm_nused++] = c[inv]; return mm_shown(c, inv); }
        }
    }
    return mm_shown(pal_c[mm_nused % pal_n], inv);                          /* every colour used: start the palette again */
}
/* The menus come from the app's shared/menu.js: each screen's marbles in order, their words and looks, and
   which build shows each. Here is only what a marble does, by its id. An id the file has for the puck but nothing here
   does is left out (Update software in a build without Wi-Fi), and so is one that needs a part this board hasn't got (boards.c). */
typedef struct { const char *id; void (*go)(lv_event_t *); int arg; bool (*on)(void), (*asks)(void); int (*at)(void); } menu_do;   /* on, asks: a toggle's, see menu_item */
static const menu_screen *menu_find(const char *key) {
    for (int i = 0; i < MENU_SCREENS_N; i++) if (!strcmp(MENU_SCREENS[i].key, key)) return &MENU_SCREENS[i];
    return NULL;
}
static int menu_from(const char *key, const menu_do *does, int nd, menu_item *out, int max) {
    const menu_screen *sc = menu_find(key); int n = 0;
    for (int i = 0; sc && i < sc->n && n < max; i++)
        for (int j = 0; j < nd; j++)
            if (!sc->items[i].away && !strcmp(does[j].id, sc->items[i].id)) {
                if (does[j].go && board_can(does[j].id)) {
                    out[n] = (menu_item){ sc->items[i].label, does[j].go, does[j].arg, NULL, 0, 0, (uint8_t)(sc->items[i].ci + 1), sc->items[i].inv };
                    if (sc->items[i].state[0] && does[j].on) { out[n].here = true; out[n].on = does[j].on; out[n].asks = does[j].asks; out[n].bulb = sc->items[i].bulb; }
                    if (sc->items[i].pick_n && does[j].at) { out[n].here = true; out[n].at = does[j].at; out[n].pick = sc->items[i].pick; out[n].pick_n = sc->items[i].pick_n; out[n].why = sc->items[i].why; out[n].says = sc->items[i].says; out[n].r = sc->items[i].r; }
                    if (sc->items[i].sign) { out[n].here = true; out[n].sign = sc->items[i].sign; } out[n].edge = sc->items[i].edge; out[n].arc = sc->items[i].arc; out[n].id = sc->items[i].id; out[n].of = sc; if (sc->cheeks[0] > 0 && sc->items[i].edge > 0) { bool second = false; for (int q = 0; q < n; q++) second |= out[q].edge > 0; out[n].own[0] = sc->cheeks[0]; out[n].own[1] = second ? sc->cheeks[1] : -sc->cheeks[1]; out[n].own[2] = sc->cheeks[2]; }
                    n++;
                }
                break;
            }
    return n;
}
static const char *menu_title(const char *key) {           /* the screen's title from the file */
    static char buf[2][40]; static int k; char *b = buf[k ^= 1];
    const menu_screen *sc = menu_find(key); snprintf(b, sizeof buf[0], "%s", sc ? sc->title : "");
    return b[0] ? b : NULL;
}
#define MENU_N(a) ((int)(sizeof (a) / sizeof (a)[0]))
#define MENU_TITLE_Y 34                                     /* a menu title's middle line, from the top of the glass */
static lv_obj_t *menu_heading(lv_obj_t *s, const char *title, int y) {   /* every screen's title, one look (bigger, for bad eyesight) */
    lv_obj_t *t = text(s, title, &lv_font_montserrat_20, 240);
    lv_obj_set_style_text_letter_space(t, 2, 0);
    static const lv_font_t *const steps[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    for (int k = 0; k < 4; k++) {                           /* in one line, inside the round glass at its own height */
        lv_point_t z; lv_text_get_size(&z, title, steps[k], 2, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
        float d = LCD_R - (y - z.y / 2.0f); lv_obj_set_style_text_font(t, steps[k], 0);
        if (z.x + 16 <= 2 * sqrtf(LV_MAX(0.0f, (float)LCD_R * LCD_R - d * d))) break;
    }
    lv_obj_set_style_text_color(t, TITLE, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, y - 6);
    return t;
}
static menu_item menu_back(void (*go)(lv_event_t *)) { return (menu_item){ "Back", go, 0 }; }   /* the dome, as a left arrow */
static bool mm_taken(uint32_t c) { for (int u = 0; u < mm_nused; u++) if (colour_dist(c, mm_used[u]) < STY_COLOUR_SAME) return true; return false; }
static const uint32_t *mm_place(int ci) { ci %= pal_n; return pal_c[pal_n == MENU_PAIRS ? MENU_PAIR_PLACE[ci] : pal_n >= MENU_PAL_N && ci < MENU_PAL_N ? MENU_DEF_PLACE[ci] : ci]; }   /* the app's place, on the puck's palette, where the base pair comes first */
static void mm_look(int ci, bool inv, uint32_t out[2]) {   /* the app's tintBalls (v1.1.395), word for word: the file's look, or the rule in shared/menu.js */
    int n = pal_is_default() ? MENU_PAL_N : pal_n, tries = 0; ci %= n;
#define LOOK0(c, v) (mm_place(c)[(v) ? 1 : 0])
    while (mm_taken(LOOK0(ci, inv)) && mm_taken(LOOK0(ci, !inv)) && tries++ < n) ci = (ci + 1) % n;   /* both looks taken: the next colour */
    if (mm_taken(LOOK0(ci, inv)) && !mm_taken(LOOK0(ci, !inv))) inv = !inv;                            /* this look taken: its other look */
    out[0] = LOOK0(ci, inv); out[1] = LOOK0(ci, !inv);
#undef LOOK0
    if (mm_taken(out[0])) mm_nused = 1;   /* every color is used: the palette starts again, and only the screen's own stays out */
    if (mm_nused < 2 * MM_MAX) mm_used[mm_nused++] = out[0];
    if (set_light) { const uint32_t t = out[0]; out[0] = out[1]; out[1] = t; }
}
/* The choices of a menu that are not here (only on the web, or no part for it on this board) keep their colors too, so that each one that is here has the same color on every kind of Jonemo */
static void mm_missing(const menu_item *it, const menu_screen **of, int *at) {
    if (!it->of) return;
    if (*of != it->of) { *of = it->of; *at = 0; }
    for (; *at < it->of->n; ) { const menu_look *q = &it->of->items[(*at)++]; uint32_t c[2]; if (q->id == it->id) return; if (!q->acts && !q->arc) mm_look(q->ci, q->inv, c); }
}
enum { F_BROW, F_LASH, F_NOSE, F_MOUTH, F_TIE, F_PHONES, F_HAT, F_HAIR, F_BUDS, F_SHOW_BUDS, F_SHOW_PHONES, F_N };   /* the last two: whether his ears and his headphones come into his show */
static const char *const FACE_KEY[F_N] = { "brow", "lash", "nose", "mouth", "tie", "headphones", "hat", "hair", "buds", "show_buds", "show_headphones" };
static int face_set[F_N] = { SET_DEF_BROW, SET_DEF_LASH, SET_DEF_NOSE, SET_DEF_MOUTH, SET_DEF_TIE, SET_DEF_HEADPHONES, SET_DEF_HAT, SET_DEF_HAIR, SET_DEF_BUDS, SET_DEF_SHOW_BUDS, SET_DEF_SHOW_HEADPHONES };
static bool him_talks, hv_bare;                                      /* as the guide he has a small mouth of his own */
static bool face_on(int k) { return face_set[k] != 0 && !hv_bare && !(him_talks && k == F_MOUTH); }   /* hv_bare: the two eyes over a screen, and nothing else of him */
static float face_top(void) { return face_on(F_BROW) ? STY_FACE_TOPS_BROW : face_on(F_LASH) ? STY_FACE_TOPS_LASH : STY_FACE_TOPS_EYE; }
static lv_obj_t *him_for;                                   /* the screen he stands on, or is being put on */
static him_has him_face_has(void) { return (him_has){ .brow = face_on(F_BROW), .lash = face_on(F_LASH), .nose = face_on(F_NOSE), .mouth = face_on(F_MOUTH) && !(him_for && smiles(him_for)) }; }
static unsigned him_wears(void) { return (face_set[F_TIE] ? HIM_TIE : 0) | (face_set[F_PHONES] ? HIM_PHONES : 0) | (face_set[F_HAT] ? HIM_HAT : 0) | (face_set[F_HAIR] ? HIM_HAIR : 0) | (face_set[F_BUDS] ? HIM_BUDS : 0); }   /* on Home and on the Face page */
static float face_low(void) { return face_on(F_MOUTH) ? STY_FACE_BOTTOMS_MOUTH : face_on(F_NOSE) ? STY_FACE_BOTTOMS_NOSE : STY_FACE_BOTTOMS_EYE; }
/* ---------------- where a screen's circles stand ----------------
   Nothing has a place of its own: the ones at the edge roll in first, then the ones inside fall between them, always the same way (circles.c). Then the
   screen's name goes as near the middle, and as big, as they leave room for. If there is none, the ones inside get a little smaller and it is done again. */
#define MM_SIZE(n, i) ((n) <= 7 ? mm_sizes[(n) - 1][i] : 26)
static const uint8_t mm_sizes[7][7] = { { 60 }, { 60, 44 }, { 56, 42, 34 }, { 54, 40, 34, 28 }, { 52, 38, 32, 28, 25 }, { 50, 36, 31, 27, 24, 22 }, { 48, 35, 30, 27, 24, 22, 20 } };
/* A name inside a circle of radius r px: in as few rows as fit, each of them clear of the edge; answers how big the circle has to be for it. r 0: the smallest there is */
static float name_in(words_t *q, const char *name, const lv_font_t *f, float r) {
    static EXT_RAM_BSS_ATTR char way[24][64]; const int ways = words_breaks(name, way, 24), lh = lv_font_get_line_height(f); float best = 1e9f;
    for (int k = 0; k < ways; k++) {
        float w[3] = { 0 }; int rows = 0; for (const char *p = way[k]; rows < 3; ) { const char *e = strchr(p, '\n'); lv_point_t z; char t[64]; snprintf(t, sizeof t, "%.*s", e ? (int)(e - p) : 63, p); lv_text_get_size(&z, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); w[rows++] = z.x; if (!e) break; p = e + 1; }
        float far = 0; for (int i = 0; i < rows; i++) far = LV_MAX(far, corner_far(0, (i - (rows - 1) / 2.0f) * lh, w[i], .72f * lh)); far += .025f * LCD_R;
        if (far < best) { best = far; if (q) { q->font = f; memcpy(q->text, way[k], sizeof way[k]); } } if (r > 0 && best <= r) break;
    }
    return best;
}
static void name_caps(char *up, size_t n, const char *t) { snprintf(up, n, "%s", t); if (set_caps) for (char *q = up; *q; q++) *q = (char)toupper((unsigned char)*q); }
#define COIN_LEAST 24.6f                                    /* its ticker, in the smallest letters there are, clear of its edge */
static float mm_tight = 1;                                  /* how much smaller than usual the smallest may be, on a screen with more circles than fit (map_lay) */
static int mm_least(const menu_item *it) {                  /* big enough for all of its name at 12 pt, and never tiny */
    if (it->icon) return 0; static EXT_RAM_BSS_ATTR struct { uint32_t of; int r; } had[64]; uint32_t h = 2166136261u ^ (uint32_t)(set_caps != 0); for (const char *p = it->label; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u; if (!h) h = 1;
    typeof(had[0]) *const c = &had[h % 64]; if (c->of != h) { char up[64]; name_caps(up, sizeof up, it->label); c->r = (int)ceilf(name_in(NULL, up, &lv_font_montserrat_12, 0)); c->of = h; } return LV_MAX(c->r, (int)lrintf(STY_MAP_WORDS_LEAST * mm_tight * LCD_R));
}
static EXT_RAM_BSS_ATTR menu_item set_items[MM_MAX];
#ifndef MENU_SETTINGS_INSIDE_NOW
#define MENU_SETTINGS_INSIDE_NOW MENU_SETTINGS_INSIDE
#endif
static float mm_share(const menu_item *items) { return items == set_items ? MENU_SETTINGS_INSIDE_NOW : STY_MAP_INSIDE; }   /* how much of the glass the ones inside take together; Settings is fuller (shared/menu.js inside) */
static float map_open(const menu_item *items, int n);
static void mm_radii(const menu_item *items, int n, float *out) {   /* the ones that lie inside, by their place in the list, together their share of the glass */
    float area = 0; int prev = 999, m = n, j = 0; for (int i = 0; i < n; i++) m -= is_sign(&items[i]);   /* the signs have rows of their own, and the circles under them are all alike */
    for (int i = 0; i < n; i++) if (!is_sign(&items[i]) && !in_arc(&items[i]) && !items[i].arc && !items[i].edge) { const float r = items[i].r ? items[i].r : m < n ? 40 : MM_SIZE(m, j); area += r * r; j++; } j = 0;
    const float open = area > 0 ? map_open(items, n) : 1, grow = LV_MAX(sqrtf(open), sqrtf(mm_share(items) * open * LCD_R * LCD_R / LV_MAX(1.0f, area)));   /* Never this full; room to move without jostling */
    int coins = 0, coin = 0; for (int i = 0; i < n; i++) coins += (items[i].icon || items[i].drops) && !items[i].r;
    for (int i = 0; i < n; i++) {
        if ((items[i].icon || items[i].drops) && !items[i].r) { out[i] = LV_MIN(STY_COINS_BASE, sqrtf(STY_COINS_SHARE / coins)) * (1 + (STY_COINS_BIGGEST - 1) * (coins > 1 ? 1 - coin / (coins - 1.0f) : 1)) * LCD_R; if (items[i].icon) out[i] = LV_MAX(out[i], COIN_LEAST); coin++; continue; }   /* coins: as much of the glass together, however many; the first the biggest */
        if (is_sign(&items[i]) || in_arc(&items[i]) || items[i].arc || items[i].edge) { out[i] = 0; continue; }
        int r = LV_MIN((int)lrintf((m < n ? 40 : MM_SIZE(m, j++)) * grow), STY_MARBLE_MAX_R);   /* None bigger than halfway between I have a wallet and the old Create a wallet */
        r = LV_MIN(r, prev); prev = r; r = LV_MAX(r, mm_least(&items[i])); out[i] = items[i].r ? LV_MAX(items[i].r, mm_least(&items[i])) : r;
    }
}
static struct { float x[MM_MAX], y[MM_MAX], r[MM_MAX]; circle_fall fall; words_t head, foot; float eye; } lay;   /* fall: the way the ones inside come down, in radii */
#define SPOTS (29 * 41)
/* Room for a block w by h pixels: the spot nearest the middle that is clear of every circle, or nothing */
#if ROOMY
static EXT_RAM_BSS_ATTR struct { float x, y; } head_spots[SPOTS]; static bool head_spots_made;
static int spot_order(const void *a, const void *b) { const float *p = a, *q = b, d = hypotf(p[0] * 1.6f, p[1]) - hypotf(q[0] * 1.6f, q[1]); return d < 0 ? -1 : d > 0; }
static bool head_room(int n, float w, float h, float air, float *x, float *y) {
    if (!head_spots_made) { int k = 0; for (int i = -14; i <= 14; i++) for (int j = -20; j <= 20; j++) { head_spots[k].x = i * .04f; head_spots[k++].y = j * .04f - .02f; } qsort(head_spots, k, sizeof head_spots[0], spot_order); head_spots_made = true; }
    float ax = 0, ay = 0; arc_mid(0, &ax, &ay);   /* the arc's place is kept free on Home too, where there is none */
    for (int s = 0; s < SPOTS; s++) {
        const float X = LCD_R + head_spots[s].x * LCD_R, Y = LCD_R + head_spots[s].y * LCD_R; if (.93f * LCD_R - corner_far(X - LCD_R, Y - LCD_R, w, h) < air) continue;
        #define FAR(cx, cy, r) (hypotf(LV_MAX(0.0f, fabsf((cx) - X) - w / 2), LV_MAX(0.0f, fabsf((cy) - Y) - h / 2)) - (r))
        bool ok = FAR(ax, ay, DOME_R) >= air; for (int i = 0; i < n && ok; i++) if (lay.r[i] > 0) ok = FAR(lay.x[i], lay.y[i], lay.r[i]) >= air;
        if (ok) { *x = X; *y = Y; return true; }
    }
    return false;
}
#else
/* The same spots in the same order, looked through in whole numbers, 40ths of a pixel; only where it is a matter of less than one of them the sum is done as above */
static struct { int8_t i, j; } head_spots[SPOTS]; static bool head_spots_made; typedef struct { float far; int8_t i, j; } spot_t0;
static int spot_order(const void *a, const void *b) { const float d = ((const spot_t0 *)a)->far - ((const spot_t0 *)b)->far; return d < 0 ? -1 : d > 0; }
static bool head_room(int n, float w, float h, float air, float *x, float *y) {
    if (!head_spots_made) {
        spot_t0 *const q = lv_malloc(SPOTS * sizeof *q); if (!q) return false; int k = 0; for (int i = -14; i <= 14; i++) for (int j = -20; j <= 20; j++) q[k++] = (spot_t0){ hypotf(i * .04f * 1.6f, j * .04f - .02f), (int8_t)i, (int8_t)j };
        qsort(q, SPOTS, sizeof *q, spot_order); for (k = 0; k < SPOTS; k++) { head_spots[k].i = q[k].i; head_spots[k].j = q[k].j; } lv_free(q); head_spots_made = true;
    }
    float ax = 0, ay = 0; arc_mid(0, &ax, &ay); const int W = (int)lrintf(w * 20), H = (int)lrintf(h * 20); struct { float x, y, r; int X, Y; int32_t in, out; } c[MM_MAX + 1]; int m = 0;
    for (int i = -1; i < n; i++) if (i < 0 || lay.r[i] > 0) { c[m].x = i < 0 ? ax : lay.x[i]; c[m].y = i < 0 ? ay : lay.y[i]; c[m].r = i < 0 ? DOME_R : lay.r[i]; const int R = (int)lrintf((c[m].r + air) * 40); c[m].X = (int)lrintf(c[m].x * 40); c[m].Y = (int)lrintf(c[m].y * 40); c[m].in = LV_MAX(0, R - 2) * LV_MAX(0, R - 2); c[m++].out = (R + 2) * (R + 2); }
    const int edge = (int)lrintf((.93f * LCD_R - air) * 40);
    for (int s = 0; s < SPOTS; s++) {
        const int X = LCD_R * 40 + head_spots[s].i * 288, Y = LCD_R * 40 + head_spots[s].j * 288 - 144, ex = LV_ABS(X - LCD_R * 40) + W, ey = LV_ABS(Y - LCD_R * 40) + H, e2 = ex * ex + ey * ey; if (e2 > (edge + 2) * (edge + 2)) continue;
        const float fx = LCD_R + head_spots[s].i * .04f * LCD_R, fy = LCD_R + (head_spots[s].j * .04f - .02f) * LCD_R; if (e2 > (edge - 2) * (edge - 2) && .93f * LCD_R - corner_far(fx - LCD_R, fy - LCD_R, w, h) < air) continue;
        bool ok = true; for (int i = 0; i < m && ok; i++) {
            const int dx = LV_MAX(0, LV_ABS(c[i].X - X) - W), dy = LV_MAX(0, LV_ABS(c[i].Y - Y) - H), d2 = dx * dx + dy * dy;
            ok = d2 >= c[i].out || (d2 > c[i].in && hypotf(LV_MAX(0.0f, fabsf(c[i].x - fx) - w / 2), LV_MAX(0.0f, fabsf(c[i].y - fy) - h / 2)) - c[i].r >= air);
        }
        if (ok) { *x = fx; *y = fy; return true; }
    }
    return false;
}
#endif
static void foot_wrap(words_t *q, const char *t, int w) {   /* a line under a title, in rows about as long as each other and no wider than w */
    q->font = &lv_font_montserrat_12; snprintf(q->text, sizeof q->text, "%s", t); rows_at o = { .R = 1e6f, .lh = 1, .most = w }; rows_break(q->text, q->text + strlen(q->text), q->font, 0, &o); words_size(q);
}
static bool head_fits(int n, const char *title, const char *foot) {
    lay.head.text[0] = lay.foot.text[0] = 0; lay.eye = 0; float x, y;
    if (!title) return true;
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14 }; static EXT_RAM_BSS_ATTR char way[24][64]; const int ways = words_breaks(title, way, 24);
    for (int f = 0; f < 4; f++) for (int w = 0; w < LV_MIN(ways, 4); w++) {
        words_t t = { .font = step[f] }; memcpy(t.text, way[w], sizeof way[w]); words_size(&t); words_t u = { 0 }; static const int wrap[3] = { 230, 160, 120 };
        for (int k = 0; k < (foot ? 3 : 1); k++) {
            if (foot) foot_wrap(&u, foot, wrap[k]);
            const float W = LV_MAX(t.w, u.w), H = t.h * .86f + (foot ? 4 + u.h : 0); if (!head_room(n, W, H, .05f * LCD_R, &x, &y)) continue;
            t.x = u.x = x; t.y = y - H / 2 + t.h * .43f; u.y = y + H / 2 - u.h / 2; lay.head = t; if (foot) lay.foot = u; return true;
        }
    }
    return false;
}
static bool eyes_fit(int n) {                                /* Home: he in the middle, as big as the circles leave room for, with all that he has on */
    him_has h = him_face_has(); h.mouth = false; const unsigned on = him_wears(); const float up = him_up(h, on), low = him_down(h, on), out = him_out(on); lay.head.text[0] = lay.foot.text[0] = 0;
    for (float r = on ? LV_MIN(STY_MAP_EYES * LCD_R, STY_FACE_EYE_PX) : STY_MAP_EYES * LCD_R; r >= 9; r -= 1) {
        const float a = up * r, b = low * r; float x, y; if (!head_room(n, 2 * out * r, a + b, .05f * LCD_R, &x, &y)) continue;
        lay.eye = r; lay.head.x = x; lay.head.y = y + (a - b) / 2; return true;
    }
    return false;
}
static int map_circles(const menu_item *items, int n, const float *r, float small, circle_at *c, int *at) {   /* what circles_settle is asked; at: which row each one is */
    int m = 0; memset(c, 0, MM_MAX * sizeof *c);
    for (int i = 0; i < n; i++) {
        if (in_arc(&items[i]) || is_sign(&items[i])) continue;
        if (items[i].arc) { c[m].r = STY_ARC_R; c[m].above = true; } else if (items[i].edge) { c[m].edge = items[i].edge; memcpy(c[m].own, items[i].own, sizeof c[m].own); } else c[m].r = LV_MAX(r[i] * small, LV_MAX(mm_least(&items[i]), items[i].r ? items[i].r * .85f : items[i].icon ? COIN_LEAST : 24)) / LCD_R; at[m++] = i;
    }
    return m;
}
static float map_open(const menu_item *items, int n) { float r[MM_MAX] = { 0 }; circle_at c[MM_MAX]; int at[MM_MAX]; return LV_MIN(1.0f, circles_open(c, map_circles(items, n, r, 1, c, at)) / .7f); }   /* where many peek in there is less room inside, and the ones there are smaller for it */
static bool map_soon(const menu_item *items, int n, float small) { float r[MM_MAX]; circle_at c[MM_MAX]; int at[MM_MAX]; mm_radii(items, n, r); return circles_soon(c, map_circles(items, n, r, small, c, at)); }   /* a screen that may be opened next */
/* The signs' places, in the list's own order: rows of three, or of two and two. The name goes at the top, and the circles have what is left under them. layFor in js/circle.js */
static int sign_rows(const menu_item *items, int n, float *low) {
    int all = 0, k = 0; bool tall = false; for (int i = 0; i < n; i++) if (is_sign(&items[i])) { all++; tall |= items[i].says != NULL; } if (!all) return 0;
    const int rows = (all + STY_SIGNS_ACROSS_N - 1) / STY_SIGNS_ACROSS_N, each = (all + rows - 1) / rows;
    for (int i = 0; i < n; i++) if (is_sign(&items[i])) { const int row = k / each, m = LV_MIN(each, all - row * each), c = k++ - row * each; lay.x[i] = LCD_R + (c - (m - 1) / 2.0f) * (m > 2 ? STY_SIGNS_X3 : STY_SIGNS_X2) * LCD_R; lay.y[i] = LCD_R + (STY_SIGNS_TOP + row * STY_SIGNS_ROW) * LCD_R; lay.r[i] = 0; }
    *low = STY_SIGNS_TOP + (rows - 1) * STY_SIGNS_ROW + STY_SIGNS_UNDER + (tall ? .09f : 0); return all;
}
static bool sign_fits(int n, const char *title, int signs, float low) {   /* do the circles leave the signs alone? */
    lay.head = lay.foot = (words_t){ 0 }; lay.eye = 0; if (title) { words_t *const t = &lay.head; snprintf(t->text, sizeof t->text, "%s", title); t->font = &lv_font_montserrat_20; words_size(t); t->x = LCD_R; t->y = LCD_R + STY_SIGNS_TITLE_Y * LCD_R; }
    const float wide = signs > 1 ? STY_SIGNS_WIDE : STY_SIGNS_WIDE / 2;
    for (int i = 0; i < n; i++) if (lay.r[i] > 0) { const float x = lay.x[i] / LCD_R - 1, y = lay.y[i] / LCD_R - 1, r = lay.r[i] / LCD_R; if (y - r <= low - .01f && y <= 1 && hypotf(LV_MAX(0.0f, fabsf(x) - wide), LV_MAX(0.0f, y - low)) <= r) return false; }
    return true;
}
static void map_lay(const menu_item *items, int n, const char *title, const char *foot, bool eyes) {
    float r[MM_MAX], low = 0; mm_tight = 1; const int signs = sign_rows(items, n, &low); mm_radii(items, n, r); float small = 1, had = -1;
    for (int k = 0; k < 12; k++, small *= .95f) {
        circle_at c[MM_MAX]; int at[MM_MAX]; int m; float sum; for (;;) { m = map_circles(items, n, r, small, c, at); sum = 0; for (int j = 0; j < m; j++) sum += c[j].r; if (sum != had || mm_tight < .5f) break; mm_tight *= .95f; }   /* none got smaller any more: then the smallest may be smaller too, down to what their names need */
        if (sum == had) break; had = sum; for (int i = 0; i < n; i++) lay.r[i] = 0;
        #ifdef MAP_TIME
        MAP_TIME(title, m, k);
        #endif
        circles_settle(c, m, &lay.fall);
        for (int j = 0; j < m; j++) { lay.x[at[j]] = LCD_R + c[j].x * LCD_R; lay.y[at[j]] = LCD_R + c[j].y * LCD_R; lay.r[at[j]] = c[j].r * LCD_R; }
        bool all = true; for (int j = 0; j < m; j++) if (!(c[j].d > 0) && !c[j].above) all &= hypotf(c[j].x, c[j].y) + c[j].r < 1.02f;   /* one that found no way in would be missing */
        if (all && (signs ? sign_fits(n, title, signs, low) : eyes ? eyes_fit(n) : head_fits(n, title, foot))) return;
    }
    #ifdef MAP_FULL
    MAP_FULL(title);                                        /* no room for it all: the test wants none of these */
    #endif
    if (foot) { map_lay(items, n, title, NULL, eyes); return; }
    if (title && !signs) { words_t *const t = &lay.head; snprintf(t->text, sizeof t->text, "%s", title); t->font = &lv_font_montserrat_16; words_size(t); t->x = LCD_R; t->y = LCD_R + STY_SIGNS_TITLE_Y * LCD_R; }   /* never another page's */
}
/* A marble's words: its name. Again when that changes. */
static void arc_name(lv_obj_t *l, const char *t, float nearer) {   /* the words on the circle above, in the middle of what shows of it; nearer: how much more of it does */
    words_t q = { 0 }; static const lv_font_t *const step[] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; snprintf(q.text, sizeof q.text, "%s", t); for (int k = 0; k < 3; k++) { q.font = step[k]; words_size(&q); if (q.w <= ARC_ROOM) break; }
    if (strcmp(lv_label_get_text(l), t) || lv_obj_get_style_text_font(l, 0) != q.font) { lv_label_set_text(l, t); lv_obj_set_style_text_font(l, q.font, 0); }
    lv_obj_set_width(l, (int)q.w + 2); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(l, (int)lrintf(DOME_R - q.w / 2) - 1, (int)lrintf(2 * DOME_R - ((1 - STY_ARC_TOP) * LCD_R + nearer) / 2 - q.h / 2));
}
/* The sign of Invert colors, in place of On and Off: Home, tiny, as a tap makes it, or as it is now (sign_now; shared/styles.js mode_icon). After a press it turns round once, and all the colours change at its edge */
static uint32_t bulb_t0; static lv_obj_t *bulb_o; static void (*bulb_turns)(void);
#define SIGN_PX(z) (2 * (int)ceilf((STY_MODE_R + STY_MODE_LINE / 2) * (z)) + 2)
static int sign_now = SET_DEF_SIGN_NOW;
static const lv_image_dsc_t *sign_pic(lv_color_t ink, float z) {   /* ink: that of the page it stands on, for the line round it; z: so much bigger */
    static uint8_t *px[3]; static lv_image_dsc_t pic[3]; static struct { lv_color_t c[3]; float z; } of[3]; static int at; const lv_color_t c[3] = { sign_now ? BASE_BG : BASE_INK, sign_now ? BASE_INK : BASE_BG, ink };
    for (int k = 0; k < 3; k++) if (px[k] && of[k].z == z && !memcmp(of[k].c, c, sizeof c)) return &pic[k];
    const int k = at, side = SIGN_PX(z); at = (at + 1) % 3; const size_t bytes = (size_t)side * side * 4; uint8_t *o = malloc(bytes); if (!o) return px[k] ? &pic[k] : NULL; free(px[k]); px[k] = o; memcpy(of[k].c, c, sizeof c); of[k].z = z;
    for (int y = 0; y < side; y++) for (int x = 0; x < side; x++, o += 4) {
        int n[3] = { 0 }; for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { const float u = (x + (i + .5f) / 4 - side / 2.0f) / z, v = (y + (j + .5f) / 4 - side / 2.0f) / z, d = hypotf(u, v), r = STY_MODE_BODY * STY_MODE_R; if (fabsf(d - STY_MODE_R) < STY_MODE_LINE / 2) n[2]++; else if (d < r) n[hypotf(u, v - (STY_MODE_ARC_TOP + STY_MODE_ARC_R) * r) < STY_MODE_ARC_R * r]++; }
        const int all = n[0] + n[1] + n[2]; int r = 0, g = 0, b = 0; for (int q = 0; q < 3; q++) { r += n[q] * c[q].red; g += n[q] * c[q].green; b += n[q] * c[q].blue; } if (all) { r /= all; g /= all; b /= all; } o[0] = (uint8_t)b; o[1] = (uint8_t)g; o[2] = (uint8_t)r; o[3] = (uint8_t)(all * 255 / 16);
    }
    pic[k] = (lv_image_dsc_t){ .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_ARGB8888, .w = side, .h = side, .stride = side * 4 }, .data_size = bytes, .data = px[k] }; lv_image_cache_drop(&pic[k]); return &pic[k];
}
static void bulb_gone(lv_event_t *e) { if (lv_event_get_target(e) == bulb_o) bulb_o = NULL; }
static void bulb_tick(lv_timer_t *t) {
    const float ms = (float)lv_tick_elaps(bulb_t0); if (ms >= STY_MODE_IN_MS && bulb_turns) { void (*f)(void) = bulb_turns; bulb_turns = NULL; f(); bulb_t0 = lv_tick_get() - STY_MODE_IN_MS; return; }   /* the new screen may take a while to make: it comes back from when that is there */
    const float a = ms < STY_MODE_IN_MS ? ms / STY_MODE_IN_MS : 1 - LV_MIN(1.0f, (ms - STY_MODE_IN_MS) / STY_MODE_OUT_MS), w = LV_MAX(.02f, cosf(a * a * 1.5707963f));
    if (bulb_o) lv_image_set_scale_x(bulb_o, (uint32_t)lrintf(256 * w)); if (ms >= STY_MODE_IN_MS + STY_MODE_OUT_MS) lv_timer_delete(t);
}
static void bulb_press(void (*turns)(void)) { if (bulb_turns) return; bulb_turns = turns; bulb_t0 = lv_tick_get(); lv_timer_create(bulb_tick, 16, NULL); }
static void sign_image(lv_obj_t *b, lv_color_t ink) {   /* the sign of Invert colors, in the middle of its place */
    lv_obj_t *o = lv_image_create(b); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(o, bulb_gone, LV_EVENT_DELETE, NULL); if (bulb_t0 && lv_tick_elaps(bulb_t0) < 600) lv_image_set_scale_x(o, 6); bulb_o = o;
    lv_image_set_src(o, sign_pic(ink, STY_GLASS)); lv_image_set_scale_y(o, 256); lv_obj_set_style_text_color(o, ink, 0); static const float tap[3] = STY_SIGNS_TAP; lv_obj_align(o, LV_ALIGN_TOP_MID, 0, (int)lrintf((tap[1] - tap[2]) * LCD_R) - SIGN_PX(STY_GLASS) / 2);
}
static void mm_word(const menu_item *it, int i) {
    if (mm[i].sign) { sign_again(mm[i].b, set_caps != 0); if (it->bulb) { lv_obj_t *const o = lv_obj_get_child(mm[i].b, 0); lv_image_set_src(o, sign_pic(lv_obj_get_style_text_color(o, 0), STY_GLASS)); } return; }
    lv_obj_t *b = mm[i].b, *l = lv_obj_get_child(b, 0); int r = (int)lrintf(mm[i].rim || mm_gliding ? mm[i].sr : mm[i].r);   /* as big as it will be: on its way it can be smaller */
    static const lv_font_t *const steps[] = { &lv_font_montserrat_20, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };
    char up[64]; name_caps(up, sizeof up, it->label); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); if (it->icon) lv_label_set_text(l, up);
    if (it->arc) { arc_name(l, up, 0); return; }
    if (mm[i].rim) {                                        /* one at the edge: clear of its own edge and of the glass's */
        words_t q; static const lv_font_t *const e[] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; const mm_ball *m = &mm[i];
        words_in(&q, up, e, 3, m->sx, m->sy, m->sr, m->sx, m->sy, m->sr, false); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_set_align(l, LV_ALIGN_TOP_LEFT);
        lv_obj_set_pos(l, (int)lrintf(q.x - q.w / 2 - (m->sx - m->sr)), (int)lrintf(q.y - q.h / 2 - (m->sy - m->sr))); return;
    }
    lv_obj_set_width(l, LV_SIZE_CONTENT); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    if (it->icon) { int k = r >= 70 ? 0 : r >= 50 ? 1 : r >= 38 ? 2 : 3; while (k < 3 && text_w(up, steps[k]) > 2 * r - 12) k++; lv_obj_set_style_text_font(l, steps[k], 0); lv_obj_center(l); return; }
    words_t q = { 0 }; for (int k = r >= 70 ? 0 : r >= 50 ? 1 : r >= 38 ? 2 : 3; k < 4 && name_in(&q, up, steps[k], r) > r; k++) ;
    lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0);
    lv_obj_center(l);
}
/* Letters, Flat look or the size of the circles changed on this very screen: the circles glide to where they stand now, and take their new words */
static const char *mm_title, *mm_foot; static bool mm_falling;   /* of the screen up now */
static void head_put(void) {
    if (head_l && lay.head.text[0]) { lv_label_set_text(head_l, lay.head.text); lv_obj_set_style_text_font(head_l, lay.head.font, 0); lv_obj_set_width(head_l, (int)lay.head.w + 2); lv_obj_set_pos(head_l, (int)lrintf(lay.head.x - lay.head.w / 2) - 1, (int)lrintf(lay.head.y - lay.head.h / 2)); }
    head_at = lay.head; head_eye = lay.eye;
}
static void mm_again(void) {
    map_lay(mm_items, mm_n, mm_title, mm_foot, mm_items == home_items_now());
    for (int i = 0; i < mm_n; i++) if (!mm[i].home) { mm[i].sx = lay.x[i]; mm[i].sy = lay.y[i]; mm[i].sr = mm[i].r_to = lay.r[i]; mm[i].pinned = mm[i].held = mm[i].thrown = false; }
    mm_glide_all(STY_MAP_AGAIN_MS); mm_gliding = true; for (int i = 0; i < mm_n; i++) if (!mm[i].home || mm[i].sign) mm_word(&mm_items[i], i);
    head_put(); mm_wake();
}
static void mm_show_at(mm_ball *b);
static void mm_now(void) {                                   /* the same at once, while a slider is moved */
    map_lay(mm_items, mm_n, mm_title, mm_foot, mm_items == home_items_now()); mm_falling = mm_gliding = false; mm_glide_ms = 0;
    for (int i = 0; i < mm_n; i++) if (!mm[i].home) { mm_ball *b = &mm[i]; b->sx = b->gx = b->x = lay.x[i]; b->sy = b->gy = b->y = lay.y[i]; b->sr = b->gr = b->r = b->r_to = lay.r[i]; mm_show_at(b); mm_word(&mm_items[i], i); } head_put(); mm_remember();
}
static void mm_show_at(mm_ball *b) {                        /* a circle where it is now */
    const int w = (int)lrintf(2 * b->r); if (lv_obj_get_width(b->b) != w) lv_obj_set_size(b->b, w, w);
    lv_obj_set_pos(b->b, (int)lrintf(b->x - b->r), (int)lrintf(b->y - b->r)); lv_obj_remove_flag(b->b, LV_OBJ_FLAG_HIDDEN);
}
/* The circles of a screen that comes up with no way there: the ones at the edge push in from outside it, each from its own side, and the ones inside drop
   in and settle, the way circles.c worked out. A finger on one that is still falling sets them all free, with the pace they have. */
static bool mm_arrive(uint32_t ms) {
    if (!mm_n || mm_handed) return false;
    const float e = ease_soft((float)ms / STY_MAP_AGAIN_MS), u = LV_MIN(1.0f, (float)ms / STY_MAP_DROP_MS); int in = 0;
    if (arc.scr == mm_scr && arc.same) { for (int i = 0; i < mm_n; i++) if (!mm[i].home) mm_show_at(&mm[i]); return false; }   /* the same screen again: they stand there already */
    if (!ms) mm_falling = true;
    for (int i = 0; i < mm_n; i++) {
        mm_ball *b = &mm[i]; if (b->home) continue;
        if (b->rim) { const float dx = b->sx - LCD_R, dy = b->sy - LCD_R, d = LV_MAX(1.0f, hypotf(dx, dy)), far = LCD_R * (1 + STY_MAP_OUT) + b->sr, m = far + (d - far) * e; b->x = LCD_R + dx / d * m; b->y = LCD_R + dy / d * m; mm_show_at(b); continue; }
        const int k = in++; if (!fall_there(&lay.fall)) { mm_show_at(b); continue; }
        if (!mm_falling) continue;
        const float at = u * (lay.fall.steps - 1); const int q = LV_MIN((int)at, lay.fall.steps - 2); const float p[2] = { fall_at(&lay.fall, q, k, 0), fall_at(&lay.fall, q, k, 1) }, g[2] = { fall_at(&lay.fall, q + 1, k, 0), fall_at(&lay.fall, q + 1, k, 1) }, f = at - q, s = LCD_R * (lay.fall.steps - 1) * 1000.0f / STY_MAP_DROP_MS;
        b->x = LCD_R + (p[0] + (g[0] - p[0]) * f) * LCD_R; b->y = LCD_R + (p[1] + (g[1] - p[1]) * f) * LCD_R; b->vx = (g[0] - p[0]) * s; b->vy = (g[1] - p[1]) * s; mm_show_at(b);
    }
    if (u >= 1) { if (mm_falling) for (int i = 0; i < mm_n; i++) mm[i].vx = mm[i].vy = 0; mm_falling = false; }
    return u < 1;
}
static void smi_make(lv_obj_t *s);
static circle_fall fell; static lv_obj_t *fell_scr;         /* the fall of the screen of circles before this one */
static void eyes_at(float *x, float *y, float *r);
static void scene_of(lv_obj_t *s, scene_t *q) {
    memset(q, 0, sizeof *q); q->scr = s; q->map = s == mm_scr && mm_n > 0; q->arc = arc.o && arc.scr == s; q->own = q->arc && arc.own; q->arc_o = q->arc ? arc.o : NULL; q->arc_top = arc_top; q->ink = lv_obj_get_style_text_color(s, 0); film_page(s, &q->top, &q->low); if (hv_bare) q->drawn[1] = him_on(s); if (!q->map) return;
    if (head_scr == s) { q->head = head_at; q->eye = head_eye; q->drawn[0] = head_l; if (head_eye > 0) { q->drawn[1] = him_on(s); if (q->drawn[1]) { eyes_at(&q->head.x, &q->head.y, &q->eye); } } }   /* where he is now: he may be up, as the guide */
    q->fall = fall_there(&lay.fall) ? &lay.fall : NULL; for (int i = 0; i < mm_n; i++) if (!mm[i].home) q->at[q->n++] = (spot_t){ mm[i].x, mm[i].y, mm[i].r, mm[i].sx, mm[i].sy, mm[i].rim };
}
static void came_left(void) { scene_of(lv_screen_active(), &left); }
static void mm_rest(lv_obj_t *s) {                          /* all in their places, for the picture of a screen that is on its way */
    if (left.fall == &lay.fall && fell_scr == left.scr) left.fall = &fell;
    if (fm.q[1].fall == &lay.fall && fell_scr == fm.q[1].scr) fm.q[1].fall = &fell;
    if (s != mm_scr) return;
    mm_falling = false; for (int i = 0; i < mm_n; i++) if (!mm[i].home) mm_show_at(&mm[i]);
}
static int mm_door(void) { const int k = mm_seen_find(mm_items, mm_n), n = k < 0 ? -1 : mm_seen[k].opened; return n >= 0 && n < mm_n ? n : -1; }   /* the circle that was tapped to leave the screen up now */
static void look_door(void) { const int n = mm_door(); if (n >= 0) look_at(mm[n].x, mm[n].y); }
static void film_tapped(lv_obj_t *s, lv_point_t p) {        /* a tap that waited for this screen */
    if (hypotf(p.x - LCD_R, p.y - LCD_R) >= LCD_R || s != lv_screen_active()) return;
    float x, y; arc_mid(0, &x, &y); if (arc.o && arc.scr == s && !arc.own && hypotf(p.x - x, p.y - y) < DOME_R) { const came_t c = came_arc(); came_by(&c); pull_go(-1); return; }
    if (s == mm_scr) for (int i = mm_n - 1; i >= 0; i--) { if (mm[i].sign) { lv_area_t a; lv_obj_get_coords(mm[i].b, &a); if (p.x >= a.x1 && p.x <= a.x2 && p.y >= a.y1 && p.y <= a.y2) { sign_tap(i, p, NULL); return; } } else if (!mm[i].home && hypotf(p.x - mm[i].x, p.y - mm[i].y) < mm[i].r) { if (!mm_items[i].here) mm_open(i, NULL); return; } }
}
static void mm_loose(void) { if (!mm_falling) return; mm_falling = false; for (int i = 0; i < mm_n; i++) { mm_ball *b = &mm[i]; if (b->rim || b->home) continue; b->in = hypotf(b->x - LCD_R, b->y - LCD_R) + b->r < LCD_R; b->vx = LV_CLAMP(-900, b->vx, 900); b->vy = LV_CLAMP(-900, b->vy, 900); } mm_wake(); }   /* from here on they move by themselves */
static lv_obj_t *marble_menu(lv_obj_t *s, const char *title, const menu_item *items, int n, const char *foot) {
    if (mm_scr && mm_n) mm_remember();                    /* the screen left: its name and colours */
    if (fall_there(&lay.fall)) { fell = lay.fall; fell_scr = mm_scr; lay.fall.xy = NULL; lay.fall.ready = NULL; }   /* and how its circles fell, for the way back */
    snprintf(mm_name, sizeof mm_name, "%s", mm_called ? mm_called : title ? title : ""); mm_called = NULL;
    display_motion(MOTION_MENU);
    mm_stop(); mm_brake = mm_falling = mm_gliding = false; mm_glide_ms = 0; mm_tunnel = NULL; mm_tunnel_open = false; mm_eating = 0; mm_drop_word = NULL; mm_drops = NULL; mm_hold = mm_nearer = 0; if (n > MM_MAX) n = MM_MAX; mm_n = n; mm_frame = 12; mm_still = 0; mm_clock(); mm_scr = s;
    {   /* back on a screen seen before: it shows in the colours it was opened in */
        const int k = came.how == CAME_IN ? -1 : mm_seen_find(items, n);
        if (k >= 0 && (mm_seen[k].bg != scr_bg || mm_seen[k].ink != scr_ink)) {
            scr_bg = mm_seen[k].bg; scr_ink = mm_seen[k].ink;
            lv_obj_set_style_bg_color(s, SHEEN_TOP, 0); lv_obj_set_style_bg_grad_color(s, SHEEN_LOW, 0);
            lv_obj_set_style_text_color(s, LIGHT, 0);
        }
        mm_cur_bg = scr_bg; mm_cur_ink = scr_ink;
        mm_nused = 0;
        mm_used[mm_nused++] = lv_color_to_u32(set_light && !coin_pair(scr_bg, scr_ink) ? LIGHT : NAVY) & 0xFFFFFF;   /* no marble in the screen's own colour, in the dark one's */
    }
    lv_obj_add_event_cb(s, mm_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_PRESSED, NULL);   /* a touch beside the marbles brakes them too, while it lasts */
    lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_RELEASED, NULL); lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_PRESS_LOST, NULL); lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_SHORT_CLICKED, NULL);
    arc.o = NULL; const bool own_place = !title && items[0].r && ap_scr == s;   /* the address page keeps its one marble beside its code */
    for (int i = 0; i < n; i++) if (row_is_back(&items[i])) arc_make(s, items[i].go, false);
        else if (items[i].arc == 1) {                            /* this screen's own: a tap opens it, and so does a finger that pulls it up */
            uint32_t c[2]; mm_look(items[i].look - 1, items[i].inv, c); lv_obj_t *b = arc_action(s, items[i].label, lv_color_hex(c[0]), lv_color_hex(c[1]), NULL); arc.item = i;
            for (int k = 0; k < 4; k++) lv_obj_add_event_cb(b, mm_touch, pull_when[k], (void *)&items[i]);
            if (items == home_items_now()) smi_make(s);
        }
    if (!arc.o) pull_on(s);
    const bool eyes = items == home_items_now(); mm_title = title; mm_foot = foot;
    if (own_place) { memset(&lay.head, 0, sizeof lay.head); lay.foot.text[0] = 0; lay.eye = 0; memset(&lay.fall, 0, sizeof lay.fall); lay.x[0] = STY_ADR_KEY_X; lay.y[0] = STY_ADR_KEY_Y; lay.r[0] = items[0].r; }
    else map_lay(items, n, title, foot, eyes);
    head_scr = s; head_l = foot_l = NULL;
    if (lay.head.text[0]) { head_l = lv_label_create(s); lv_obj_set_style_text_color(head_l, LIGHT, 0); lv_obj_set_style_text_align(head_l, LV_TEXT_ALIGN_CENTER, 0); }
    head_put();
    if (lay.foot.text[0]) {
        lv_obj_t *f = foot_l = lv_label_create(s); foot_scr = s; lv_label_set_text(f, lay.foot.text); lv_obj_set_style_text_font(f, lay.foot.font, 0); lv_obj_set_style_text_align(f, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(f, MUTED, 0);
        lv_obj_set_pos(f, (int)lrintf(lay.foot.x - lay.foot.w / 2), (int)lrintf(lay.foot.y - lay.foot.h / 2)); lv_obj_add_flag(f, FADES);
    }
    int main_i = -1; for (int j = 0; j < n; j++) if (!items[j].look && !items[j].bg && !items[j].ink && !in_arc(&items[j]) && (main_i < 0 || lay.r[j] > lay.r[main_i])) main_i = j;
    const menu_screen *miss_of = NULL; int miss_at = 0;
    for (int i = 0; i < n; i++) {
        if (in_arc(&items[i])) {                            /* the arc */
            mm[i] = (mm_ball){ .b = arc.o, .r = DOME_R, .home = true, .in = true, .bg = lv_color_to_u32(arc.to.bg) & 0xFFFFFF, .ink = lv_color_to_u32(arc.to.ink) & 0xFFFFFF }; arc_mid(0, &mm[i].sx, &mm[i].sy); mm[i].x = mm[i].gx = mm[i].sx; mm[i].y = mm[i].gy = mm[i].sy; continue;
        }
        if (is_sign(&items[i])) {
            const menu_item *it = &items[i]; const sign_what w = { it->label, set_caps != 0, it->on, it->at, it->pick, it->pick_n, it->says, (sign_icon)it->sign }; const lv_color_t ink = LIGHT, paper = NAVY;
            lv_obj_t *b = sign_make(s, &w, lay.x[i], lay.y[i], ink, paper, it->bulb); for (int k = 0; k < 4; k++) lv_obj_add_event_cb(b, mm_touch, pull_when[k], (void *)it); if (it->bulb) sign_image(b, ink);
            mm[i] = (mm_ball){ .b = b, .home = true, .sign = true, .in = true, .bg = mm_cur_bg, .ink = mm_cur_ink, .x = -9999, .y = -9999, .sx = -9999, .sy = -9999, .gx = -9999, .gy = -9999 }; continue;
        }
        const float r = lay.r[i];
        lv_obj_t *b = lv_button_create(s);
        lv_obj_set_size(b, (int)lrintf(2 * r), (int)lrintf(2 * r));
        lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_set_style_pad_all(b, 0, 0);
        uint32_t own[2] = { items[i].bg, items[i].ink };      /* the row's own colours, as a coin's */
        bool has_own = items[i].bg || items[i].ink;
        uint32_t looked[2];                                   /* a look from shared/menu.js, kept clear of the screen and the marbles so far */
        if (!has_own && items[i].look) { mm_missing(&items[i], &miss_of, &miss_at); mm_look(items[i].look - 1, items[i].inv, looked); }
        if (items[i].arc) { own[0] = scr_ink ? scr_ink : lv_color_to_u32(LIGHT) & 0xFFFFFF; own[1] = scr_bg ? scr_bg : lv_color_to_u32(NAVY) & 0xFFFFFF; has_own = true; }   /* the circle above: this page's pair turned round */
        const uint32_t *pc = has_own ? own : items[i].look ? looked : mm_pick_colour(i != main_i);   /* screens not in the file yet: the palette in order. The biggest circle, the one to begin with, is the light one of its pair, the others the dark one */
        if (has_own && mm_nused < 2 * MM_MAX) mm_used[mm_nused++] = items[i].bg;
        lv_obj_set_style_bg_color(b, lv_color_hex(pc[0]), 0);
        lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0); if (items[i].arc) { lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_flag(b, IS_ARC); }
        lv_obj_set_style_bg_color(b, lv_color_mix(lv_color_hex(pc[1]), lv_color_hex(pc[0]), 40), LV_STATE_PRESSED);   /* pressed: a touch towards its words' colour, never white */
        lv_obj_add_flag(b, LV_OBJ_FLAG_ADV_HITTEST | LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(b, LV_OBJ_FLAG_GESTURE_BUBBLE);    /* a drag on a marble is not a swipe of the screen */
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESSED, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESSING, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_RELEASED, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESS_LOST, (void *)&items[i]);
        lv_obj_t *l = lv_label_create(b); lv_obj_set_style_text_color(l, lv_color_hex(pc[1]), 0);
        mm[i] = (mm_ball){ .b = b, .x = lay.x[i], .y = lay.y[i], .r = r, .in = true, .rim = items[i].edge > 0 || items[i].arc, .bg = pc[0], .ink = pc[1] };
        mm[i].sx = mm[i].gx = mm[i].x; mm[i].sy = mm[i].gy = mm[i].y; mm[i].sr = mm[i].gr = mm[i].r_to = r;
        mm_word(&items[i], i);
    }
    mm_items = items; mm_handed = false;
    if (mm_hand.on) {                                       /* straight from the opening: they come out from behind him and grow until they stick out over the edge */
        for (int i = 0; i < n; i++) { mm_ball *b = &mm[i]; if (b->home) continue; b->r = .5f; b->x = mm_hand.x; b->y = mm_hand.y; }
        mm_hand.on = false; mm_handed = mm_gliding = true; mm_glide_all(fs_t0 ? STY_FIRST_MS : STY_MAP_HAND_MS); if (fs_t0) { mm_glide_t = fs_t0 + STY_FIRST_CIRCLES; mm_glide_gap = STY_FIRST_GAP_MS; } for (int i = 0; i < n; i++) if (!mm[i].home) mm_show_at(&mm[i]);
        mm_wake();
    }
    mm_remember();
    return s;
}

static lv_obj_t *marble_menu(lv_obj_t *s, const char *title, const menu_item *items, int n, const char *foot);
/* items must stay in place while the screen is shown (static storage) */
static lv_obj_t *menu_list(lv_obj_t *s, const char *title, const menu_item *items, int n, const char *foot, int start) {
    lv_obj_t *c = lv_obj_create(s);
    lv_obj_set_size(c, 300, 2 * LCD_R);
    lv_obj_center(c);
    lv_obj_set_style_bg_opa(c, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(c, 0, 0);
    lv_obj_set_style_radius(c, 0, 0);
    lv_obj_set_style_text_color(c, LIGHT, 0);
    lv_obj_set_style_pad_all(c, 0, 0);
    lv_obj_set_style_pad_top(c, LCD_R - 29, 0);              /* so the first and last rows can reach the middle */
    lv_obj_set_style_pad_bottom(c, LCD_R - 29, 0);
    lv_obj_set_style_pad_row(c, 10, 0);
    lv_obj_set_flex_flow(c, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(c, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scrollbar_mode(c, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_dir(c, LV_DIR_VER);
    lv_obj_set_scroll_snap_y(c, LV_SCROLL_SNAP_CENTER);
    lv_obj_add_event_cb(c, round_scroll, LV_EVENT_SCROLL, NULL);
    lv_obj_add_event_cb(c, round_scroll, LV_EVENT_LAYOUT_CHANGED, NULL);
    lv_obj_add_flag(c, LV_OBJ_FLAG_SCROLL_ELASTIC | LV_OBJ_FLAG_SCROLL_MOMENTUM);   /* the ends give like a rubber band */
    lv_obj_add_event_cb(c, rim_ev, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(c, rim_ev, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(c, rim_ev, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(c, rim_ev, LV_EVENT_PRESS_LOST, NULL);
    if (title) {
        lv_obj_t *t = text(c, title, &lv_font_montserrat_14, 220);
        lv_obj_set_style_text_letter_space(t, 2, 0);
        lv_obj_set_style_text_color(t, SOFT, 0);
    }
    lv_obj_t *first = NULL;
    for (int i = 0; i < n; i++) {
        lv_obj_t *b = lv_button_create(c);
        lv_obj_set_size(b, 244, 58);
        lv_obj_set_style_radius(b, 29, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_set_style_bg_color(b, LIGHT, 0);
        lv_obj_set_style_bg_color(b, lv_color_mix(LIGHT, NAVY, 200), LV_STATE_PRESSED);
        lv_obj_set_user_data(b, (void *)&items[i]);
        lv_obj_add_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE);          /* so a press that starts on a row can still turn the rim */
        lv_obj_add_event_cb(b, menu_tap, LV_EVENT_CLICKED, (void *)&items[i]);
        if (row_is_back(&items[i])) { lv_obj_set_style_border_width(b, 2, 0); lv_obj_set_style_border_color(b, lv_color_mix(LIGHT, NAVY, 92), 0); }
        lv_obj_set_flex_flow(b, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(b, 10, 0);
        if (items[i].icon) {
            lv_obj_t *im = lv_image_create(b);
            lv_image_set_src(im, items[i].icon);
            lv_obj_set_style_image_recolor_opa(im, LV_OPA_COVER, 0);
        }
        lv_obj_t *l = lv_label_create(b);
        lv_obj_set_style_text_color(l, NAVY, 0);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
        lv_label_set_text(l, items[i].label);
        fit_line(l, items[i].icon ? 160 : 204);
        lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
        if (text_w(items[i].label, lv_obj_get_style_text_font(l, 0)) > (items[i].icon ? 160 : 204)) lv_obj_set_width(l, items[i].icon ? 160 : 204);
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
        if (i == start) first = b;
    }
    if (foot) {
        lv_obj_t *f = text(c, foot, &lv_font_montserrat_12, 220);
        lv_obj_set_style_text_color(f, MUTED, 0);
    }
    lv_obj_update_layout(c);
    if (first) lv_obj_scroll_to_view(first, LV_ANIM_OFF);
    round_scroll_now(c);
    drum_shade(s, 0, 2 * LCD_R, 90);
    return c;
}

/* How many words: every BIP-39 length, 12, 15, 18, 21 or 24, for typing, a new seed or spinning one. */
static void tw_start(int count);
static void tw_cancel(lv_event_t *e);
static void poem_start(int words);
static void count_pick(lv_event_t *e) {
    int n = menu_arg;
    if (count_mode == 0) tw_start(n); else if (count_mode == 1) make_words(n); else if (count_mode == 2) spin_start(n); else poem_start(n);
}
static void poem_cancel(lv_event_t *e);
static void screen_have(lv_event_t *e);
static void screen_create_puck(lv_event_t *e);
static bool type_from_phone;                                /* Type the words began under Create a wallet > On my phone */
static void screen_set_extras(lv_event_t *e);
static void count_back(lv_event_t *e) {                     /* Back goes back one screen, not Home */
    if (count_mode == 0) {
        memzero(tw_words, sizeof tw_words);
        if (tw_practice) { tw_practice = false; screen_set_extras(NULL); } else if (type_from_phone) screen_create_phone(NULL); else screen_have(NULL);
    }
    else screen_create_puck(NULL);
}
static void screen_count(int mode, const char *title, const char *foot) {
    count_mode = mode; static const menu_do does[] = { { "twelve", count_pick, 12 }, { "twentyfour", count_pick, 24 }, { "eighteen", count_pick, 18 }, { "fifteen", count_pick, 15 }, { "twentyone", count_pick, 21 } };
    static EXT_RAM_BSS_ATTR menu_item it[6]; int n = menu_from("count", does, MENU_N(does), it, 5); it[n++] = menu_back(count_back);
    lv_obj_t *s = new_screen(); marble_menu(s, title, it, n, foot);
    guide_here(mode ? GD_S_SCREEN_NEW : GD_S_SCREEN_TYPE_COUNT); show(s);
}
static void screen_new(lv_event_t *e) { screen_count(1, PAGE_COUNT, "Made from the chip's own noise, for you to write on paper"); }
static void screen_spin(lv_event_t *e) { screen_count(2, PAGE_COUNT, "A wheel of 16 numbers, 4 bits a spin: 32 spins for 12 words, 64 for 24"); }
static void screen_any_text(lv_event_t *e);
static void screen_poem(lv_event_t *e) { screen_any_text(e); }   /* No word count to pick */

/* ---------------- make a poem: the app's rhyming poem, and its seed ---------------- */
/* The puck makes a poem as the app does (core/poem.c, from the app's own word lists), for you to write on
   paper. The poem is the backup: the seed comes from it by the app's slow stretch (PBKDF2-SHA256, 200,000
   rounds), so the same poem typed into the app gives the same seed. */
static char poem_text[2048];
static int poem_words;
static phrase_stretch poem_st;
static bool ft_typed_have;                                  /* the text was typed under I have a wallet: check, don't write */
static lv_timer_t *poem_timer;
static lv_obj_t *poem_pct;
static uint32_t poem_rnd(void) { return esp_random(); }
static void poem_cancel(lv_event_t *e) {
    if (poem_timer) { lv_timer_delete(poem_timer); poem_timer = NULL; }
    memzero(poem_text, sizeof poem_text); memzero(&poem_st, sizeof poem_st); screen_home();
}
static void poem_show(void);
static void poem_again(lv_event_t *e) { poem_start(poem_words); }
static void poem_written(lv_event_t *e);
static void poem_tick(lv_timer_t *t) {                      /* the stretch, a little at a time, with the bar */
    uint8_t k[32]; int pct = 0;
    bool done = phrase_stretch_step(&poem_st, 3000, &pct, k);
    meter_at(ring, pct / 100.0f); if (!ROOMY) lv_display_trigger_activity(NULL);   /* a slower chip takes longer than he stays awake */
    if (poem_pct) lv_label_set_text_fmt(poem_pct, "%d%%", pct);
    if (!done) return;
    lv_timer_delete(poem_timer); poem_timer = NULL; ring = NULL; poem_pct = NULL;
    const char *m = mnemonic_from_data(k, poem_words / 3 * 4);
    char *w = malloc(400);
    if (w) snprintf(w, 400, "%s", m);
    mnemonic_clear(); memzero(k, sizeof k); memzero(poem_text, sizeof poem_text);
    if (w) confirm_seed(w, ft_typed_have ? "Seed from your text" : "Poem seed"); else screen_home();
}
static void poem_stop_making(lv_event_t *e) {             /* Back while the seed is made: stop, and back to the text */
    if (poem_timer) { lv_timer_delete(poem_timer); poem_timer = NULL; }
    memzero(&poem_st, sizeof poem_st); ring = NULL; poem_pct = NULL;
    if (ft_typed_have) { memzero(poem_text, sizeof poem_text); screen_have(NULL); } else if (poem_text[0]) poem_show(); else screen_any_text(NULL);
}
static void poem_written(lv_event_t *e) {
    char n[2048];
    phrase_normalise(poem_text, n, sizeof n);
    phrase_stretch_begin(&poem_st, n);
    memzero(n, sizeof n);
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_WORK);
    text(c, "Making the seed", &lv_font_montserrat_28, 240);
    poem_pct = text(c, "0%", &percent_48, 200);
    ring = meter(c);
    /* Bigger and fewer words: why it takes time */
    text(c, "Slow on purpose, so every guess at your text is slow too", &lv_font_montserrat_20, 240);
    add_back(s, poem_stop_making);
    show(s);
    poem_timer = lv_timer_create(poem_tick, 10, NULL);
}
static lv_obj_t *poem_box;
static void screen_create_puck(lv_event_t *e);
static void screen_any_text(lv_event_t *e);
static void poem_back(lv_event_t *e) { memzero(poem_text, sizeof poem_text); screen_any_text(NULL); }   /* one screen back */   /* A way out, the poem dropped */
static void lw_null_cb(lv_event_t *e) { lv_obj_t **pp = lv_event_get_user_data(e); if (pp && *pp == lv_event_get_target(e)) *pp = NULL; }
/* Change a poem word: tap a
   describing word or a rhyming word and pick another from the same list, so the poem still reads and rhymes.
   The seed is made from the poem as it stands when you tap Written down, so the words you write are the seed.
   Only words from the app's lists with no BIP-39 word in them, and none already in the poem. */
static const poem_list *pe_list; static int pe_at, pe_len; static EXT_RAM_BSS_ATTR char pe_opts[4096]; static lv_obj_t *pe_roll;
static char pe_line[300];
static bool pe_in_poem(const char *w) {                     /* the word already stands somewhere in the poem */
    size_t n = strlen(w);
    for (const char *q = poem_text; *q; q++)
        if (strncasecmp(q, w, n) == 0 && (q == poem_text || !isalpha((unsigned char)q[-1])) && !isalpha((unsigned char)q[n])) return true;
    return false;
}
static const poem_list *pe_find(const char *w) {
    /* v1.0.334: the big lists first (describing words, colours, actions, rhyming things), then the older ones
       that a name's opening pair still uses */
    const poem_list *L[5] = { &P_POEM_DESCRIBE, &P_POEM_SIMPLE_COLORS, &P_POEM_ACTIONS, &P_POEM_FEELINGS, &P_POEM_COLORS };
    for (int k = 0; k < 5; k++) for (int i = 0; i < L[k]->n; i++) if (!strcasecmp(L[k]->w[i], w)) return L[k];
    for (int f = 0; f < P_THINGS_COUNT; f++) for (int i = 0; i < P_THINGS[f].n; i++) if (!strcasecmp(P_THINGS[f].w[i], w)) return &P_THINGS[f];
    for (int f = 0; f < P_RHYME_FAMILY_COUNT; f++) for (int i = 0; i < P_RHYME_FAMILIES[f].n; i++) if (!strcasecmp(P_RHYME_FAMILIES[f].w[i], w)) return &P_RHYME_FAMILIES[f];
    return NULL;
}
static bool pe_vowel(const char *w) { return strncasecmp(w, "uni", 3) && strncasecmp(w, "use", 3) && strncasecmp(w, "eu", 2) && strchr("aeiouAEIOU", w[0]); }
/* Another word in place of the one at at, len long, in the poem or in one line of it: with "a" or "an" before it by its sound, as the app writes them. Answers how much further along the word is now */
static int word_put(char *in, size_t max, int at, int len, const char *w) {
    const size_t nl = strlen(w), n = strlen(in); if (n - len + nl + 2 >= max) return 0;
    memmove(in + at + nl, in + at + len, n - at - len + 1); memcpy(in + at, w, nl);
    #define GAP_AT(i) (in[i] == ' ' || in[i] == '\n')
    int b = at - 1; while (b > 0 && GAP_AT(b)) b--;
    if (b < 0 || at == 0) return 0;
    const bool an_now = b >= 1 && (b < 2 || GAP_AT(b - 2)) && !strncasecmp(in + b - 1, "an", 2), a_now = !an_now && (b < 1 || GAP_AT(b - 1)) && (in[b] == 'a' || in[b] == 'A'), an = pe_vowel(w);
    #undef GAP_AT
    if (an && a_now) { memmove(in + b + 2, in + b + 1, strlen(in + b + 1) + 1); in[b + 1] = 'n'; return 1; }
    if (!an && an_now) { memmove(in + b, in + b + 1, strlen(in + b + 1) + 1); return -1; }
    return 0;
}
static int pe_options(const char *word, int *sel) {          /* the words that fit in its place, one a line in pe_opts, written as it is; answers how many */
    size_t o = 0; int cnt = 0; *sel = 0; const bool big = isupper((unsigned char)word[0]);
    for (int i = 0; i < pe_list->n; i++) {
        const char *c = pe_list->w[i];
        if ((pe_list->bip && pe_list->bip[i]) || strchr(c, ' ')) continue;   /* the app's default: no BIP-39 words in a poem */
        const bool same = !strcasecmp(c, word); if (!same && pe_in_poem(c)) continue;
        const size_t l = strlen(c); if (o + l + 2 >= sizeof pe_opts) break;
        if (same) *sel = cnt;
        if (o) pe_opts[o++] = '\n';
        memcpy(pe_opts + o, c, l); if (big) pe_opts[o] = (char)toupper((unsigned char)pe_opts[o]); o += l; cnt++;
    }
    pe_opts[o] = 0; return cnt;
}
static void pe_opt(int i, char *b, size_t size) { const char *q = pe_opts; while (i-- > 0 && q) { q = strchr(q, '\n'); if (q) q++; } const size_t n = q ? LV_MIN(strcspn(q, "\n"), size - 1) : 0; if (n) memcpy(b, q, n); b[n] = 0; }
static uint32_t rnd_below(uint32_t n) { if (n < 2) return 0; const uint32_t top = UINT32_MAX - UINT32_MAX % n; uint32_t v; do v = poem_rnd(); while (v >= top); return v % n; }   /* every one as likely as the next */
static int pe_other(int n, int not_) { if (n < 2) return not_; const int q = (int)rnd_below((uint32_t)n - 1); return q >= not_ ? q + 1 : q; }

/* ---- the big wheel: a finger rests on a word ---- */
static lv_obj_t *pe_ln; static int pe_in, pe_n;              /* the line it stands in, as it would read; where in that line */
static void pe_keep(lv_event_t *e) { poem_show(); }
static void pe_use(lv_event_t *e) { char w[40]; carousel_line(pe_roll, w, sizeof w); word_put(poem_text, sizeof poem_text, pe_at, pe_len, w); memzero(w, sizeof w); click_play(); poem_show(); }
static void pe_reads(void) { char l[340], w[40]; snprintf(l, sizeof l, "%s", pe_line); for (char *q = l; *q; q++) if (*q == '\n') *q = ' '; carousel_line(pe_roll, w, sizeof w); word_put(l, sizeof l, pe_in, pe_len, w); lv_label_set_text(pe_ln, l); memzero(l, sizeof l); memzero(w, sizeof w); }
static void pe_turned(void *ctx, int i, bool done) { if (done && pe_ln) pe_reads(); }
static void pe_random(lv_event_t *e) { carousel_fill(pe_roll, pe_opts, pe_other(pe_n, carousel_at(pe_roll))); pe_reads(); }
static void pe_open(const char *word) {
    lv_obj_t *s = new_screen(); pad_room(); int sel; pe_n = pe_options(word, &sel);
    pe_ln = text(s, pe_line, &lv_font_montserrat_12, 260); lv_obj_set_style_text_color(pe_ln, SOFT, 0); lv_obj_align(pe_ln, LV_ALIGN_TOP_MID, 0, 52); lv_obj_add_event_cb(pe_ln, lw_null_cb, LV_EVENT_DELETE, &pe_ln);
    pe_roll = carousel_make(s, LCD_R, 192, &(carousel){ .up = true, .tall = true, .runs = true, .wide = 220, .ink = LIGHT, .lines = "", .turned = pe_turned }, 0); carousel_fill(pe_roll, pe_opts, sel);
    add_back(s, pe_keep); side_next(s, "Use", pe_use, false); if (pe_n > 1) act_sign(s, "Another", SIGN_AGAIN, pe_random, 46, 184, 0);   /* Back keeps the word as it was */
    arc_turns(1, pe_roll, aw_car, aw_car_to); pe_reads(); show(s);
}

/* ---- a word that changes where it stands (the web app's swap in js/circle-poem.js, shared/styles.js poem.swap) ----
   A tap: another at random rolls in within its row, past a few others. A finger that moves up or down on it rolls through all that fit, on the carousel at the size of the poem, and the rest of
   the poem goes dim meanwhile. A finger that rests on it: the big wheel. The rows stay broken where they were; the word's room grows and shrinks softly. */
static struct {
    lv_obj_t *l, *o, *clip, *wheel; lv_timer_t *t; uint32_t last, t0;
    int at, len, n, y0, lh, row, px; char was[40], seq[200];
    float k, k0, v, w, dim, near; bool pressed, held, rolls, tap; int last_y; uint32_t last_t;
} pw;
static int poem_line_at(int line) { const char *p = poem_text; while (line-- > 0 && *p) { const char *g = strstr(p, "  "); if (!g) return (int)strlen(poem_text); p = g; while (*p == ' ') p++; } return (int)(p - poem_text); }   /* where in the poem its line begins */
static void pw_front(char *b, size_t n) { if (pw.tap) { const char *q = strrchr(pw.seq, '\n'); snprintf(b, n, "%s", q ? q + 1 : pw.seq); } else pe_opt(LV_CLAMP(0, (int)lrintf(pw.k), pw.n - 1), b, n); }
static void pw_dims(float d) { for (uint32_t i = 0; poem_box && i < lv_obj_get_child_count(poem_box); i++) { lv_obj_t *c = lv_obj_get_child(poem_box, (int32_t)i); if (c != pw.o && c != pw.l) lv_obj_set_style_text_opa(c, (lv_opa_t)(255 * (1 - STY_SWAP_DIM * d)), 0); } }
static void pw_put(void) {                                   /* what is in front now is the word: in the poem, and in its line */
    char w[40]; pw_front(w, sizeof w); if (!w[0] || !strcmp(w, pw.was)) return;
    char l[340]; snprintf(l, sizeof l, "%s", lv_label_get_text(pw.l)); const int line = poem_line_at((int)lv_obj_get_index(pw.l)); word_put(poem_text, sizeof poem_text, line + pw.at, pw.len, w); const int by = word_put(l, sizeof l, pw.at, pw.len, w);
    (lv_label_set_text)(pw.l, l); pw.at += by; pw.len = (int)strlen(w); snprintf(pw.was, sizeof pw.was, "%s", w); memzero(l, sizeof l); lv_obj_update_layout(pw.l); if (!pw.tap) click_play();
}
static void pw_gone(lv_event_t *e) { if (lv_event_get_target(e) != pw.o) return; if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); }
static void pw_end(void) {
    if (!pw.o) return; pw_put(); lv_obj_t *const l = pw.l; pw_dims(0); lv_obj_set_style_text_opa(l, LV_OPA_COVER, 0); lv_obj_delete(pw.o);
    rows_even(l);                                            /* a longer word may need another row */
}
static void pw_parts(char *pre, char *post, size_t size) {   /* its row, before it and after it, with "a" or "an" as what is in front wants it */
    char l[340], w[40]; snprintf(l, sizeof l, "%s", lv_label_get_text(pw.l)); pw_front(w, sizeof w); const int at = pw.at + word_put(l, sizeof l, pw.at, pw.len, w), len = (int)strlen(w);
    int a = at, b = at + len; while (a > 0 && l[a - 1] != '\n') a--; while (l[b] && l[b] != '\n') b++;
    snprintf(pre, size, "%.*s", at - a, l + a); snprintf(post, size, "%.*s", b - at - len, l + at + len); memzero(l, sizeof l);
}
static void pw_draw(lv_event_t *e) {
    lv_area_t a; lv_obj_get_coords(pw.o, &a); lv_layer_t *la = lv_event_get_layer(e); lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = LIGHT; d.font = lv_obj_get_style_text_font(pw.l, 0); d.text_local = 1; d.flag = LV_TEXT_FLAG_EXPAND;
    const char *t = lv_label_get_text(pw.l); int y = a.y1 + STY_CAR_FIVE_R; char row[200];   /* the rows it is not in */
    for (int k = 0; *t; k++, y += pw.lh) { const size_t n = strcspn(t, "\n"); if (k != pw.row) { snprintf(row, sizeof row, "%.*s", (int)n, t); const int w = text_w(row, d.font); const lv_area_t q = { LCD_R - w / 2, y, LCD_R - w / 2 + w + 2, y + pw.lh - 1 }; d.text = row; d.opa = (lv_opa_t)(255 * (1 - STY_SWAP_DIM * pw.dim)); lv_draw_label(la, &d, &q); } t += n; if (*t) t++; }
    char pre[160], post[160]; pw_parts(pre, post, sizeof pre); const int wl = text_w(pre, d.font), wr = text_w(post, d.font), x0 = (int)lrintf(LCD_R - (wl + pw.w + wr) / 2), yy = a.y1 + STY_CAR_FIVE_R + pw.row * pw.lh; d.opa = (lv_opa_t)(255 * (1 - .45f * STY_SWAP_DIM * pw.dim));
    if (pre[0]) { const lv_area_t q = { x0, yy, x0 + wl + 2, yy + pw.lh - 1 }; d.text = pre; lv_draw_label(la, &d, &q); }
    if (post[0]) { const int x = (int)lrintf(x0 + wl + pw.w); const lv_area_t q = { x, yy, x + wr + 2, yy + pw.lh - 1 }; d.text = post; lv_draw_label(la, &d, &q); }
}
static void pw_place(void) {                                 /* the wheel stands in its word's room */
    char pre[160], post[160]; pw_parts(pre, post, sizeof pre); const lv_font_t *f = lv_obj_get_style_text_font(pw.l, 0); const float wl = text_w(pre, f), wr = text_w(post, f), mid = LCD_R + (wl - wr) / 2; lv_area_t a; lv_obj_get_coords(pw.o, &a);
    lv_obj_set_x(pw.clip, (int)lrintf(mid - lv_obj_get_width(pw.clip) / 2.0f) - a.x1); lv_obj_invalidate(pw.o);
}
static void pw_tick(lv_timer_t *t) {
    const float dt = LV_CLAMP(1, lv_tick_elaps(pw.last), 50) / 1000.0f; pw.last = lv_tick_get(); if (pw.pressed && !pw.held && !pw.o) { if (lv_tick_elaps(pw.t0) >= STY_SWAP_HOLD_MS) { lv_obj_t *const l = pw.l; char w[40]; snprintf(w, sizeof w, "%s", pw.was); pe_at = poem_line_at((int)lv_obj_get_index(l)) + pw.at; pe_len = pw.len; pe_in = pw.at; snprintf(pe_line, sizeof pe_line, "%s", lv_label_get_text(l)); lv_timer_delete(pw.t); memzero(&pw, sizeof pw); lv_indev_wait_release(lv_indev_active()); pe_open(w); memzero(w, sizeof w); } return; }
    if (!pw.o) return;
    const float want = pw.held || (pw.rolls && !pw.tap) ? 1 : 0; pw.dim += (want - pw.dim) * LV_MIN(1.0f, dt * STY_SWAP_DIM_SPEED); pw_dims(pw.dim);
    if (pw.tap) {
        const float u = LV_MIN(1.0f, lv_tick_elaps(pw.t0) / (float)STY_SWAP_TAP_MS), p = ease_soft(1 - powf(1 - u, 1.6f)) * (pw.n - 1); carousel_go(pw.wheel, p); if (u >= 1) { pw_end(); return; }
    } else if (!pw.held && pw.rolls) {
        if (fabsf(pw.v) > STY_CAR_SNAP_SPEED) { pw.k += pw.v * dt; pw.v *= expf(-STY_CAR_DRAG * dt); } else { const float to = lrintf(pw.k); pw.v = 0; pw.k += (to - pw.k) * LV_MIN(1.0f, dt * STY_CAR_SETTLE); if (fabsf(to - pw.k) < .02f) { pw.k = to; pw.rolls = false; pw_put(); } }
        if (pw.k < 0 || pw.k > pw.n - 1) { pw.k = LV_CLAMP(0.0f, pw.k, (float)pw.n - 1); pw.v = 0; } carousel_go(pw.wheel, pw.k);
    }
    char w[40]; pw_front(w, sizeof w); const float to = text_w(w, lv_obj_get_style_text_font(pw.l, 0)); pw.w += (to - pw.w) * LV_MIN(1.0f, dt * STY_SWAP_WIDE_SPEED); pw_place();
    if (!pw.held && !pw.rolls && !pw.tap && pw.dim < .03f && fabsf(to - pw.w) < .6f) pw_end();
}
static void pw_up(bool tap) {                                /* the wheel comes up in the word's place */
    lv_obj_t *const l = pw.l; const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l); pw.lh = lv_font_get_line_height(f) + lv_obj_get_style_text_line_space(l, 0); pw.px = f == &lv_font_montserrat_16 ? 16 : 14; pw.row = 0; for (int i = 0; i < pw.at; i++) pw.row += t[i] == '\n';
    lv_area_t a, b; lv_obj_get_coords(l, &a); lv_obj_get_content_coords(poem_box, &b); const int sx = lv_obj_get_scroll_left(poem_box), sy = lv_obj_get_scroll_top(poem_box), up = STY_CAR_FIVE_R;
    pw.tap = tap; pw.w = text_w(pw.was, f); pw.t0 = pw.last = lv_tick_get();
    lv_obj_t *o = pw.o = lv_obj_create(poem_box); lv_obj_remove_style_all(o); lv_obj_add_flag(o, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R - 8, a.y2 - a.y1 + 1 + 2 * up); lv_obj_set_pos(o, -b.x1 + 4 + sx, a.y1 - b.y1 + sy - up);
    lv_obj_add_event_cb(o, pw_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, pw_gone, LV_EVENT_DELETE, NULL); lv_obj_set_style_text_opa(l, LV_OPA_TRANSP, 0);
    const int R = (int)lrintf(STY_CAR_FIVE_R * pw.px / 28.0f), h = tap ? pw.lh + 2 : 2 * R, W = 200; lv_obj_t *c = pw.clip = lv_obj_create(o); lv_obj_remove_style_all(c); lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(c, W, h); lv_obj_set_y(c, up + pw.row * pw.lh + pw.lh / 2 - h / 2);
    pw.wheel = carousel_make(c, W / 2, h / 2, &(carousel){ .up = true, .five = true, .px = pw.px, .wide = W, .ink = LIGHT, .lines = "" }, 0); lv_obj_remove_flag(pw.wheel, LV_OBJ_FLAG_CLICKABLE); carousel_fill(pw.wheel, tap ? pw.seq : pe_opts, tap ? 0 : (int)pw.k); lv_obj_update_layout(o); pw_place();
    if (!pw.t) pw.t = lv_timer_create(pw_tick, 16, NULL);
}
static void pw_random(void) {                                /* a tap: another at random, past a few others */
    int sel; const int n = pe_options(pw.was, &sel); if (n < 2) { if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); return; }
    const int to = pe_other(n, sel); size_t o = (size_t)snprintf(pw.seq, sizeof pw.seq, "%s", pw.was); pw.n = 1; char w[40];
    for (int i = STY_SWAP_THROUGH; i >= 0; i--) { const int q = ((to - i) % n + n) % n; if (q == sel || (i && q == to)) continue; pe_opt(q, w, sizeof w); if (o + strlen(w) + 2 < sizeof pw.seq) { o += (size_t)snprintf(pw.seq + o, sizeof pw.seq - o, "\n%s", w); pw.n++; } }
    pw_up(true);
}
static lv_obj_t *pe_hint;
static bool pe_word_at(lv_obj_t *l, lv_point_t p, int *at, int *len, char *w, size_t size) {   /* the word under the finger, or the nearest a finger's width away, that can be another one */
    lv_area_t a; lv_obj_get_coords(l, &a); const char *t = lv_label_get_text(l); const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const int lh = lv_font_get_line_height(f); float best = 17; bool got = false; const poem_list *in = NULL;
    for (int i = 0; t[i];) { if (!isalpha((unsigned char)t[i])) { i++; continue; } int e = i; while (isalpha((unsigned char)t[e]) || (t[e] == '\'' && isalpha((unsigned char)t[e + 1]))) e++;
        lv_point_t q; lv_label_get_letter_pos(l, (uint32_t)i, &q); char v[40]; const int n = e - i; if (n < (int)sizeof v) { memcpy(v, t + i, n); v[n] = 0; const int x1 = a.x1 + q.x, x2 = x1 + text_w(v, f), y1 = a.y1 + q.y, y2 = y1 + lh; const float d = hypotf(LV_MAX(0, LV_MAX(x1 - p.x, p.x - x2)), 1.3f * LV_MAX(0, LV_MAX(y1 - p.y, p.y - y2)));
            if (d < best) { const poem_list *k = pe_find(v); if (k) { best = d; in = k; got = true; *at = i; *len = n; snprintf(w, size, "%s", v); } } }
        i = e; }
    if (got) pe_list = in; return got;
}
static void pw_touch(lv_event_t *e) {
    lv_obj_t *l = lv_event_get_target(e); const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (c == LV_EVENT_PRESSED) {
        int at, len; char w[40]; const poem_list *was = pe_list; if (!pe_word_at(l, p, &at, &len, w, sizeof w)) { if (pw.o) pw_end(); if (pe_hint) lv_label_set_text(pe_hint, "Tap a describing word, an action or a rhyme"); return; }
        lv_obj_remove_flag(poem_box, LV_OBJ_FLAG_SCROLLABLE);   /* this finger is the word's */
        if (pw.o && !pw.tap && pw.l == l && at == pw.at && pe_list == was) { pw.held = pw.pressed = true; pw.rolls = true; pw.k0 = pw.k; pw.y0 = pw.last_y = p.y; pw.last_t = lv_tick_get(); pw.v = 0; return; }
        if (pw.o) { pw_end(); if (!pe_word_at(l, p, &at, &len, w, sizeof w)) return; }
        if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); pw.l = l; pw.at = at; pw.len = len; snprintf(pw.was, sizeof pw.was, "%s", w); pw.y0 = pw.last_y = p.y; pw.t0 = pw.last = pw.last_t = lv_tick_get(); pw.pressed = true; pw.t = lv_timer_create(pw_tick, 16, NULL); return;
    }
    if (!pw.pressed || pw.l != l) return;
    if (c == LV_EVENT_PRESSING) {
        if (!pw.held) { if (LV_ABS(p.y - pw.y0) < STY_SWAP_MOVE_PX) return; int sel; pw.n = pe_options(pw.was, &sel); if (pw.n < 2) { pw.pressed = false; return; } pw.k = pw.k0 = sel; pw.held = pw.rolls = true; pw_up(false); }
        const uint32_t ms = lv_tick_elaps(pw.last_t); const float z = STY_CAR_FIVE_FINGER * pw.px / 28.0f; if (ms >= 8) { pw.v = .5f * pw.v - .5f * (p.y - pw.last_y) * 1000.0f / ms / z; pw.last_y = p.y; pw.last_t = lv_tick_get(); }
        pw.k = LV_CLAMP(-.4f, pw.k0 - (p.y - pw.y0) / z, pw.n - .6f); carousel_go(pw.wheel, pw.k); return;
    }
    if (c != LV_EVENT_RELEASED && c != LV_EVENT_PRESS_LOST) return;
    lv_obj_add_flag(poem_box, LV_OBJ_FLAG_SCROLLABLE); pw.pressed = false; if (pw.held) { pw.held = false; if (lv_tick_elaps(pw.last_t) > 80) pw.v = 0; pw.v = LV_CLAMP(-STY_CAR_FASTEST, pw.v, STY_CAR_FASTEST); return; }
    if (c == LV_EVENT_RELEASED) pw_random(); else { if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); }
}
/* A line too long for its row is split into rows of about equal length, not left with a word alone on the last (shared/styles.js poem, as the app's): the narrowest label that still takes as few rows. */
static void poem_balance(lv_obj_t *l) {
    const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l); int w = lv_obj_get_width(l), lo = 40, hi = w;
    lv_point_t p; lv_text_get_size(&p, t, f, 0, 0, w, LV_TEXT_FLAG_NONE); int rows = p.y;
    if (rows <= f->line_height) return;                     /* it fits one row */
    while (lo < hi) { int m = (lo + hi) / 2; lv_text_get_size(&p, t, f, 0, 0, m, LV_TEXT_FLAG_NONE); if (p.y <= rows && p.x <= m) hi = m; else lo = m + 1; }
    lv_obj_set_width(l, hi);
}
static void poem_fade(lv_event_t *e) {                       /* a line fades as it goes past the edge of its area */
    lv_area_t b; lv_obj_get_coords(poem_box, &b); for (uint32_t i = 0; i < lv_obj_get_child_count(poem_box); i++) { lv_obj_t *c = lv_obj_get_child(poem_box, (int32_t)i); lv_area_t a; lv_obj_get_coords(c, &a); const float h = LV_MIN(lv_area_get_height(&a), 26), in = LV_MIN(a.y2 - b.y1, b.y2 - a.y1) / h;
        const lv_opa_t o = (lv_opa_t)(255 * LV_CLAMP(0.0f, in, 1.0f)); if (lv_obj_get_style_opa(c, 0) != o) lv_obj_set_style_opa(c, o, 0); }
}
#define POEM_GAP(f) ((int)lrintf(STY_POEM_GAP_EM * (f)))    /* between two real lines; the rows of one line sit tight */
static void poem_show(void) {
    static const uint32_t own[2] = STY_POEM_PAIR, other[2] = STY_POEM_OTHER; const bool violet = STY_POEM_OWN && pal_is_default(); if (violet) { scr_bg = own[set_light]; scr_ink = own[!set_light]; }   /* two colors of its own */
    lv_obj_t *s = new_screen();
    /* No small heading lines; the poem gets the room */
    poem_box = lv_obj_create(s);                            /* the poem, scrolling between the heading and the buttons */
    lv_obj_set_size(poem_box, 2 * LCD_R, 194);   /* down to its two circles */ lv_obj_align(poem_box, LV_ALIGN_TOP_MID, 0, 40);   /* the whole width: lines reach to the rim */
    lv_obj_set_style_bg_opa(poem_box, LV_OPA_TRANSP, 0); lv_obj_set_style_border_width(poem_box, 0, 0);
    lv_obj_set_style_pad_all(poem_box, 4, 0); lv_obj_set_style_pad_row(poem_box, 8, 0); lv_obj_set_style_pad_bottom(poem_box, 30, 0);
    lv_obj_set_style_pad_top(poem_box, 22, 0);              /* the first line starts clear of the top fade */
    lv_obj_set_flex_flow(poem_box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(poem_box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scroll_dir(poem_box, LV_DIR_VER); lv_obj_set_scrollbar_mode(poem_box, LV_SCROLLBAR_MODE_OFF);
    char line[300]; const char *p = poem_text;
    while (*p) {                                            /* one line of the poem a row */
        const char *gap = strstr(p, "  ");
        size_t l = gap ? (size_t)(gap - p) : strlen(p);
        if (l >= sizeof line) l = sizeof line - 1;
        memcpy(line, p, l); line[l] = 0;
        lv_obj_t *t = text(poem_box, line, &lv_font_montserrat_16, 250);
        lv_obj_set_style_text_color(t, LIGHT, 0);
        lv_obj_add_flag(t, LV_OBJ_FLAG_CLICKABLE);         /* tap a word to change it */
        static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 4; k++) lv_obj_add_event_cb(t, pw_touch, on[k], NULL); lv_obj_set_ext_click_area(t, 8);
        p += l; while (*p == ' ') p++;
    }
    memzero(line, sizeof line);
    /* Each line as wide as the round screen is at its height, less a margin, so lines wrap less and
       a poem fits on one screen. Laid out twice, as a wider line takes fewer rows and moves the ones below it up.
       A poem still too long to fit scrolls, at the width of the screen's narrowest visible row. */
    bool fits = false;
    lv_obj_set_style_pad_row(poem_box, POEM_GAP(16), 0); lv_obj_set_style_pad_top(poem_box, 8, 0);
    for (int pass = 0; pass < 6 && !fits; pass++) {
        if (pass == 3) {                                    /* still too long at 16: one size smaller before it has to scroll */
            for (uint32_t i = 0; i < lv_obj_get_child_count(poem_box); i++) lv_obj_set_style_text_font(lv_obj_get_child(poem_box, (int32_t)i), &lv_font_montserrat_14, 0);
            lv_obj_set_style_pad_row(poem_box, POEM_GAP(14), 0);
        }
        lv_obj_update_layout(poem_box);
        uint32_t n = lv_obj_get_child_count(poem_box);
        for (uint32_t i = 0; i < n; i++) {
            lv_obj_t *t = lv_obj_get_child(poem_box, (int32_t)i); lv_area_t a; lv_obj_get_coords(t, &a);
            int y0 = a.y1 - LCD_R, y1 = a.y2 - LCD_R; int ym = LV_MAX(LV_ABS(y0), LV_ABS(y1)); if (ym > LCD_R - 4) ym = LCD_R - 4;
            int w = 2 * (int)sqrtf((float)(LCD_R * LCD_R - ym * ym)) - 28;   /* at the row's narrower end */
            lv_obj_set_width(t, LV_CLAMP(150, w, 330));
        }
        lv_obj_update_layout(poem_box);
        fits = lv_obj_get_scroll_bottom(poem_box) <= 0;
    }
    if (!fits) for (uint32_t i = 0; i < lv_obj_get_child_count(poem_box); i++) lv_obj_set_width(lv_obj_get_child(poem_box, (int32_t)i), 268);
    lv_obj_update_layout(poem_box);
    for (uint32_t i = 0; i < lv_obj_get_child_count(poem_box); i++) poem_balance(lv_obj_get_child(poem_box, (int32_t)i));
    if (!fits) { pad_room(); lv_obj_set_style_pad_top(poem_box, 0, 0); lv_obj_set_y(poem_box, 54); lv_obj_set_height(poem_box, DOME_TOP - 130); }   /* from under his eyes to over its two circles, which stand higher over the taller arc */
    lv_obj_set_style_pad_bottom(poem_box, fits ? 0 : 30, 0);
    {   /* another one is a sign, since it stays on this page; Written down leads on, so it is a circle, in the other corner of the bottom arc */
        int cx, cy; arc_corner(STY_POEM_USE_R, false, &cx, &cy); pad_lift(act_sign(s, "New poem", SIGN_AGAIN, poem_again, cx + 4, cy - 6, 0), PAD_LIFT);
        arc_corner(STY_POEM_USE_R, true, &cx, &cy); lv_obj_t *b = small_round(s, "Written down", poem_written, 0, cx, cy, STY_POEM_USE_R); pad_lift(b, PAD_LIFT);
        lv_obj_set_style_text_font(lv_obj_get_child(b, 0), &lv_font_montserrat_14, 0); lv_obj_set_width(lv_obj_get_child(b, 0), 2 * STY_POEM_USE_R - 12);
        lv_obj_set_style_text_align(lv_obj_get_child(b, 0), LV_TEXT_ALIGN_CENTER, 0); lv_obj_center(lv_obj_get_child(b, 0));   /* its two words in the middle of it */
        lv_obj_set_style_bg_color(b, LIGHT, 0); lv_obj_set_style_text_color(lv_obj_get_child(b, 0), NAVY, 0);
    }
    if (!fits) { more_make(s, poem_box); lv_obj_add_event_cb(poem_box, poem_fade, LV_EVENT_SCROLL, NULL); }
    pe_hint = text(s, "Tap a word\nto change it", &lv_font_montserrat_12, 120);   /* Make it clear the poem can be changed */
    lv_obj_set_style_text_color(pe_hint, MUTED, 0); lv_obj_update_layout(pe_hint); lv_obj_align(pe_hint, LV_ALIGN_TOP_MID, 0, (lv_obj_get_y(poem_box) + lv_obj_get_height(poem_box) + DOME_TOP - lv_obj_get_height(pe_hint)) / 2); pad_lift(pe_hint, PAD_LIFT / 2);   /* between the two circles, always whole */
    lv_obj_add_event_cb(pe_hint, lw_null_cb, LV_EVENT_DELETE, &pe_hint);
    add_back(s, poem_back);                                 /* Back: the bottom arc */
    if (violet) { arc.to.bg = LIGHT; arc.to.ink = NAVY; dome_colours(arc.o, &arc.to); arc_place_words(); }   /* in the page's two colors, the other way round */
    if (!fits) poem_fade(NULL);
    guide_here(GD_S_SCREEN_POEM); show(s);
}
/* Any text: type any words at all, a
   sentence or a poem of your own, on a ring of letters with a space; the seed comes from it the slow way, the same
   as the app, as a 12-word seed. Tap a letter on the rim; the middle shows the text so far. */
#define FT_N 27
static lv_obj_t *ft_lab[FT_N], *ft_text, *ft_count;
static int ft_from;                                         /* 0 creating, 1 I have a wallet */
static const char *ft_key(int i) { static char k[2]; if (i == 26) return "_"; k[0] = (char)('a' + i); k[1] = 0; return k; }
static void ft_paint(void) {
    size_t n = strlen(poem_text);
    const char *t = n > 70 ? poem_text + n - 70 : poem_text;   /* the end of it, as much as fits */
    lv_label_set_text_fmt(ft_text, "%s%s_", n > 70 ? "..." : "", t);
    int words = 0; bool in = false; for (const char *q = poem_text; *q; q++) { if (*q != ' ' && !in) words++; in = *q != ' '; }
    lv_label_set_text_fmt(ft_count, words == 1 ? "%d word" : "%d words", words);
}
/* The same left-edge arc as the word typing: slide the letters, tap one; "space" after z. */
static float ft_scroll = 3.0f, ft_s0, ft_a0; static bool ft_drag, ft_down;
static float ft_ang(int i) { return TW_MID + (i - ft_scroll) * TW_STEP; }
static void ft_place(void) {
    for (int i = 0; i < FT_N; i++) {
        if (!ft_lab[i]) continue;
        float d = ft_ang(i), a = d * 0.0174533f; if (!ring_shows(ft_lab[i], fabsf(d - TW_MID))) continue;
        int w = lv_obj_get_width(ft_lab[i]), h = lv_obj_get_height(ft_lab[i]);
        lv_obj_set_pos(ft_lab[i], (int)lrintf(LCD_R + sinf(a) * TW_R) - w / 2, (int)lrintf(LCD_R - cosf(a) * TW_R) - h / 2);
    }
}
static void ft_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float rx = p.x - LCD_R, ry = p.y - LCD_R, a = atan2f(rx, -ry) * 57.29578f;
    bool on_arc = rx * rx + ry * ry > (LCD_R - TW_BAND - 18) * (LCD_R - TW_BAND - 18) && fabsf(tw_wrap(a - TW_MID)) <= TW_HALF + 6;
    if (c == LV_EVENT_PRESSED) { ft_down = on_arc; ft_drag = false; ft_s0 = ft_scroll; ft_a0 = a; return; }
    if (!ft_down) return;
    if (c == LV_EVENT_PRESSING) {
        float da = tw_wrap(a - ft_a0);
        if (!ft_drag && fabsf(da) > 5) ft_drag = true;
        if (ft_drag) { ft_scroll = LV_CLAMP(0.0f, ft_s0 - da / TW_STEP, (float)(FT_N - 1)); ft_place(); }
        return;
    }
    if (c == LV_EVENT_PRESS_LOST || (c == LV_EVENT_RELEASED && ft_drag)) { ft_drag = false; ft_scroll = roundf(ft_scroll); ft_place(); return; }
    if (c != LV_EVENT_RELEASED) return;
    int i = -1; float bd = 999;
    for (int k = 0; k < FT_N; k++) { if (fabsf(ft_ang(k) - TW_MID) > TW_HALF - 4) continue; float d = fabsf(tw_wrap(ft_ang(k) - a)); if (d < bd) { bd = d; i = k; } }
    if (i < 0 || bd > TW_STEP * 0.6f) return;
    size_t n = strlen(poem_text);
    if (n + 2 >= sizeof poem_text) return;
    if (i == 26) { if (n && poem_text[n - 1] != ' ') { poem_text[n] = ' '; poem_text[n + 1] = 0; } }
    else { poem_text[n] = (char)('a' + i); poem_text[n + 1] = 0; }
    click_play(); ft_paint();
}
static void ft_back(lv_event_t *e) { size_t n = strlen(poem_text); if (n) { poem_text[n - 1] = 0; click_play(); ft_paint(); } }
static void ft_leave(lv_event_t *e) {
    memzero(poem_text, sizeof poem_text);
    if (ft_from) screen_have(NULL); else screen_any_text(NULL);
}
static void ft_done(lv_event_t *e) {
    size_t n = strlen(poem_text); while (n && poem_text[n - 1] == ' ') poem_text[--n] = 0;
    if (!n) return;
    poem_words = 12; ft_typed_have = ft_from == 1; poem_written(NULL);
}
static void ft_type(lv_obj_t *o, turns_t *q) { *q = (turns_t){ ft_scroll * TW_EACH, 0, (FT_N - 1) * TW_EACH, TW_EACH }; }   /* the wheel in the arc turns the letters */
static void ft_type_to(lv_obj_t *o, float at, bool done) { ft_scroll = LV_CLAMP(0.0f, at / TW_EACH, (float)(FT_N - 1)); ft_place(); }
static void screen_free_text(lv_event_t *e) {
    ft_from = menu_arg; memzero(poem_text, sizeof poem_text);
    lv_obj_t *s = new_screen(); pad_room();
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(s, ft_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[k], NULL);
    lv_obj_t *band = lv_arc_create(s);                    /* the left quarter, rounded ends, as the word typing */
    lv_obj_set_size(band, 2 * LCD_R, 2 * LCD_R); lv_obj_center(band);
    lv_arc_set_bg_angles(band, (uint16_t)(360 - TW_HALF), (uint16_t)TW_HALF);
    lv_obj_remove_style(band, NULL, LV_PART_KNOB); lv_obj_remove_style(band, NULL, LV_PART_INDICATOR);
    lv_obj_remove_flag(band, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(band, QUIET, LV_PART_MAIN); lv_obj_set_style_arc_width(band, TW_BAND, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(band, true, LV_PART_MAIN);
    for (int i = 0; i < FT_N; i++) {
        ft_lab[i] = lv_label_create(s); lv_label_set_text(ft_lab[i], i == 26 ? "space" : ft_key(i));
        lv_obj_set_style_text_font(ft_lab[i], i == 26 ? &lv_font_montserrat_12 : &lv_font_montserrat_20, 0);
        lv_obj_set_style_text_color(ft_lab[i], LIGHT, 0);
        lv_obj_update_layout(ft_lab[i]);
        lv_obj_remove_flag(ft_lab[i], LV_OBJ_FLAG_CLICKABLE);
    }
    ft_place();
    ft_text = text(s, "", &lv_font_montserrat_20, 220);
    lv_label_set_long_mode(ft_text, LV_LABEL_LONG_WRAP); lv_obj_align(ft_text, LV_ALIGN_CENTER, -18, -36);
    ft_count = text(s, "", &lv_font_montserrat_14, 200);
    lv_obj_set_style_text_color(ft_count, SOFT, 0); lv_obj_align(ft_count, LV_ALIGN_CENTER, 0, 30);
    lv_obj_t *b;
    b = act_sign(s, "", SIGN_ERASE, ft_back, LCD_R - 62, LCD_R + 78, 0);
    pad_lift(b, PAD_LIFT); b = small_round(s, "Next", ft_done, 0, LCD_R + 4, LCD_R + 74, 32); pad_lift(b, PAD_LIFT); pad_lift(ft_count, PAD_LIFT); lv_obj_set_style_bg_color(b, LIGHT, 0); lv_obj_set_style_text_color(lv_obj_get_child(b, 0), NAVY, 0);
    arc_turns(1, ft_lab[0], ft_type, ft_type_to); add_back(s, ft_leave);                                  /* Back: the bottom arc */
    ft_paint();
    guide_here(GD_S_SCREEN_FREE_TEXT); show(s);
}
static void any_poem(lv_event_t *e) { ft_typed_have = false; poem_start(12); }
static void screen_any_text(lv_event_t *e) {                 /* Create a wallet > On this puck > Any text */
    static const menu_do does[] = { { "poem", any_poem }, { "type", screen_free_text } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("any", does, MENU_N(does), it, 2); it[n++] = menu_back(screen_create_puck);
    lv_obj_t *s = new_screen();
    marble_menu(s, menu_title("any"), it, n, "Gives a 12-word seed, the same as the app");
    guide_here(GD_S_SCREEN_ANY_TEXT); show(s);
}
static void poem_start(int words) {
    poem_words = words;
    bootloader_random_enable();                             /* the chip's true noise for every pick */
    double bits = poem_make(words, poem_rnd, poem_text, sizeof poem_text);
    bootloader_random_disable();
    if (bits < 0) { screen_note(MOOD_HUH, "No poem", "The poem did not fit. Try again.", screen_any_text); return; }
    poem_show();
}
static void screen_type_count(lv_event_t *e) {
    screen_count(0, tw_practice ? "Word list practice" : PAGE_COUNT,
                 tw_practice ? "Try the letter ring and the word list. Nothing is saved." : "How many words are in your seed?");
}
static void screen_practice(lv_event_t *e) { tw_practice = true; screen_type_count(NULL); }
static void type_have(lv_event_t *e) { tw_practice = type_from_phone = false; screen_type_count(NULL); }
static void type_phone(lv_event_t *e) { tw_practice = false; type_from_phone = true; screen_type_count(NULL); }

/* ---------------- your addresses ---------------- */
/* Every coin the app shows, in its order, each a marble in the colour its project is known by (shared/styles.js coin_colours). Its address screen is that colour, with the code and the address straight on it. The eye marble
   shows the private key and its path, after a question; it hides by itself after 10 seconds. */
static const uint32_t COIN_FILL[] = STY_COIN_FILLS, COIN_INK[] = STY_COIN_INKS;
_Static_assert(sizeof COIN_FILL / sizeof *COIN_FILL == AC_COUNT && sizeof COIN_INK == sizeof COIN_FILL, "shared/styles.js coin_colours: one for each coin");
static int addr_coin, addr_index;
static void screen_addresses(lv_event_t *e);
static void screen_address(lv_event_t *e);
#define KEY_QR 128
static uint16_t *key_qr_buf;                             /* a private key's code; wiped when it leaves the screen */
/* a small QR drawn into a picture w wide, its box's top left corner at x0, y0; margin: the empty cells the box keeps round it */
static bool qr_into(uint16_t *buf, int w, int x0, int y0, int box, int margin, const char *t, enum qrcodegen_Ecc ecc, uint32_t ink) {
    if (!qrcodegen_encodeText(t, qr_tmp, qr_mod, ecc, 1, 10, qrcodegen_Mask_AUTO, true)) return false;
    int n = qrcodegen_getSize(qr_mod), cell = LV_MAX(2, box / (n + 2 * margin)), at = (box - cell * n) / 2;
    uint16_t d = lv_color_to_u16(lv_color_hex(ink));
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(qr_mod, x, y))
        for (int j = 0; j < cell; j++) for (int i = 0; i < cell; i++) buf[(y0 + at + y * cell + j) * w + x0 + at + x * cell + i] = d;
    return true;
}
/* The same without a picture of it, for a board with little memory: from its squares each time. What it says is wiped with it */
typedef struct { int at, side2; uint16_t bg, ink; uint8_t mod[qrcodegen_BUFFER_LEN_FOR_VERSION(10)]; } small_code;
static void small_code_paint(lv_event_t *e) {
    const small_code *q = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    lv_area_t a, o; lv_obj_get_coords(lv_event_get_target(e), &o); if (!lv_area_intersect(&a, &o, &l->_clip_area)) return; const int stride = l->draw_buf->header.stride / 2;
    for (int y = a.y1; y <= a.y2; y++) { uint16_t *px = (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * stride - l->buf_area.x1; for (int x = a.x1; x <= a.x2; x++) px[x] = q->bg; }
    squares(l, q->mod, o.x1 + q->at, o.y1 + q->at, q->side2, q->ink);
}
static void small_code_gone(lv_event_t *e) { small_code *q = lv_event_get_user_data(e); memzero(q, sizeof *q); heap_caps_free(q); }
static lv_obj_t *small_code_make(lv_obj_t *s, int box, int margin, const char *t, uint32_t bg, uint32_t ink) {   /* as qr_into() */
    small_code *q = heap_caps_malloc(sizeof *q, OUTSIDE_MEM); if (!q) return NULL;
    if (!qrcodegen_encodeText(t, qr_tmp, qr_mod, qrcodegen_Ecc_LOW, 1, 10, qrcodegen_Mask_AUTO, true)) { heap_caps_free(q); return NULL; }
    const int n = qrcodegen_getSize(qr_mod), cell = LV_MAX(2, box / (n + 2 * margin)); q->side2 = 2 * cell; q->at = (box - cell * n) / 2; q->bg = lv_color_to_u16(lv_color_hex(bg)); q->ink = lv_color_to_u16(lv_color_hex(ink)); memcpy(q->mod, qr_mod, sizeof q->mod);
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, box, box); lv_obj_add_event_cb(o, small_code_paint, LV_EVENT_DRAW_MAIN, q); lv_obj_add_event_cb(o, small_code_gone, LV_EVENT_DELETE, q); return o;
}
static bool key_qr_draw(lv_obj_t *s, const char *t, int y, uint32_t bg, uint32_t ink) {
    if (!ROOMY) { lv_obj_t *o = small_code_make(s, KEY_QR, QR_MARGIN, t, bg, ink); if (o) lv_obj_align(o, LV_ALIGN_TOP_MID, 0, y); return o != NULL; }
    if (!key_qr_buf) key_qr_buf = heap_caps_malloc(KEY_QR * KEY_QR * 2, OUTSIDE_MEM);
    if (!key_qr_buf) return false;
    uint16_t b = lv_color_to_u16(lv_color_hex(bg)); for (int i = 0; i < KEY_QR * KEY_QR; i++) key_qr_buf[i] = b;
    if (!qr_into(key_qr_buf, KEY_QR, 0, 0, KEY_QR, QR_MARGIN, t, qrcodegen_Ecc_LOW, ink)) return false;
    lv_obj_t *cv = lv_canvas_create(s);
    lv_canvas_set_buffer(cv, key_qr_buf, KEY_QR, KEY_QR, LV_COLOR_FORMAT_RGB565);
    lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, y);
    return true;
}
/* a long code in equal rows, monospaced like the app's cards */
static lv_obj_t *code_rows(lv_obj_t *s, const char *t, int rows, const lv_font_t *f, int y, uint32_t ink) {
    char b[260]; size_t n = strlen(t), per = (n + rows - 1) / rows, o = 0;
    for (size_t i = 0; i < n && o + 2 < sizeof b; i++) { if (i && i % per == 0) b[o++] = '\n'; b[o++] = t[i]; }
    b[o] = 0;
    lv_obj_t *l = lv_label_create(s);
    lv_obj_set_style_text_font(l, f, 0);
    lv_obj_set_style_text_color(l, lv_color_hex(ink), 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_LEFT, 0);
    lv_label_set_text(l, b);
    memzero(b, sizeof b);
    lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y);
    return l;
}
static void wipe_label(lv_event_t *e) { char *t = lv_label_get_text(lv_event_get_target(e)); if (t) memzero(t, strlen(t)); }
static lv_obj_t *key_cv;                                  /* the key QR now on screen, if any */
static void wipe_key_qr(lv_event_t *e) { if (lv_event_get_target(e) == key_cv) { key_cv = NULL; if (key_qr_buf) memzero(key_qr_buf, KEY_QR * KEY_QR * 2); } }
/* The coins shown: a bit for each coin, kept in the settings. A new puck starts with a few, from shared/settings.js; Add
   coins puts more there. */
static uint32_t addr_pick = SET_DEF_COINS;
static EXT_RAM_BSS_ATTR menu_item addr_items[AC_COUNT + 2];
static bool coin_shown(int i) { return addr_pick >> i & 1; }
static void key_warning(lv_event_t *e);
/* An open coin : the code and the whole address straight on the coin's own colour, the coins on a carousel
   at the top and its addresses on one at the bottom. The coins turn sideways, their colours going over into each other; the addresses turn sideways with their
   carousel, or up and down with a finger anywhere else on the page. Sizes: shared/styles.js addresses and address. */
#define AP_W 312                                            /* a page: its code and its address, as wide as the widest row */
#define AP_CODE (LCD_R + STY_ADR_CODE_TOP)                  /* the code is in the middle of the glass, its address over it */
#define AP_ROW0 ((int)(LCD_R + STY_ADDRESS_CODE_Y * LCD_R - STY_ADDRESS_CODE_GAP * LCD_R / 2) - 4)
#define AP_ROWS ((int)(STY_ADDRESS_ROWS_CODE * STY_ADDRESS_CODE_GAP * LCD_R) + 8)
#define AP_TOP LV_MIN(AP_ROW0, AP_CODE)
#define AP_H (LV_MAX(AP_ROW0 + AP_ROWS, LCD_R + STY_ADR_CODE_BOTTOM) - AP_TOP)
#define AP_N 8                                              /* the pages kept drawn: this one and the ones it can turn to */
#define AP_LAST 9999
enum { AP_ASKED = 1, AP_CODED, AP_READY };                  /* asked for; its code is there, not its letters yet; all of it */
typedef struct { uint8_t *px; int coin, index; uint32_t used; volatile uint8_t state; char text[128]; address_cut cut; } ap_page;   /* how much ink each pixel has; the one longest unused makes room */
/* A drawn page is 56 KB. Without outside memory px holds only the code's own squares, 0.4 KB, and they and the letters are drawn each time. */
#define AP_SMALL qrcodegen_BUFFER_LEN_FOR_VERSION(10)
static ap_page ap[AP_N]; static uint32_t ap_use; static uint16_t *ap_ink; static lv_timer_t *ap_timer;
static int ap_index[AC_COUNT];                              /* each coin keeps the address it was left on */
static int ap_coins[AC_COUNT], ap_coins_n;                  /* the coins it turns through: those under Addresses, in their order */
static lv_obj_t *ap_pad, *ap_wheel[2];                      /* the page itself; the coins, and the addresses */
static float ap_at[2]; static leaf_t ap_leaf; static bool ap_across, ap_turns; static uint32_t ap_tm;   /* ap_at: where each stands, between two as well; ap_leaf: the address under a finger; ap_across: the addresses turn sideways; ap_turns: a carousel is being turned by the page, not by a finger */
static int ap_coin_at(int c) { for (int i = 0; i < ap_coins_n; i++) if (ap_coins[i] == c) return i; return 0; }
static ap_page *ap_find(int coin, int index) { for (int i = 0; i < AP_N; i++) if (ap[i].px && ap[i].used && ap[i].coin == coin && ap[i].index == index) return &ap[i]; return NULL; }
/* What takes long, working out the address and its code, is done by the other half of the chip, beside all that moves: at 0.1 seconds an address it was felt in every turn. It
   touches nothing but its page, the seed, which it only reads, and buffers of its own */
static void ap_code(ap_page *p) {
    if (!app_address(&master, &edm, p->coin, (uint32_t)p->index, p->text, sizeof p->text)) snprintf(p->text, sizeof p->text, "?");   /* in the letters that coin's own rules give it: nothing here changes them */
    memset(p->px, 0, ROOMY ? AP_W * AP_H : AP_SMALL); const size_t len = qrcodegen_BUFFER_LEN_FOR_VERSION(10); uint8_t *b = heap_caps_malloc(2 * len, OUTSIDE_MEM);
    if (b && qrcodegen_encodeText(p->text, b, b + len, strlen(p->text) > 42 ? qrcodegen_Ecc_LOW : qrcodegen_Ecc_MEDIUM, 1, 10, qrcodegen_Mask_AUTO, true)) {
        if (!ROOMY) memcpy(p->px, b + len, len); else {
        const int box = STY_ADR_CODE_BOTTOM - STY_ADR_CODE_TOP, n = qrcodegen_getSize(b + len), one = LV_MAX(2, box / n), at = (box - one * n) / 2;
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(b + len, x, y)) for (int j = 0; j < one; j++) memset(p->px + (AP_CODE - AP_TOP + at + y * one + j) * AP_W + (AP_W - box) / 2 + at + x * one, 255, one);
        }
    }
    heap_caps_free(b);
}
#ifdef ESP_PLATFORM
static TaskHandle_t ap_hand; static ap_page *volatile ap_job; static volatile bool ap_quit;
static void ap_work(void *x) {
    while (!ap_quit) { ulTaskNotifyTake(pdTRUE, portMAX_DELAY); ap_page *p = ap_job; if (!p) continue; ap_code(p); __sync_synchronize(); p->state = AP_CODED; ap_job = NULL; }
    ap_hand = NULL; vTaskDelete(NULL);
}
static void ap_wait(void) { while (ap_job) vTaskDelay(1); }
static void ap_hands(bool on) {                             /* there while an address screen is up */
    if (on) { while (ap_quit && ap_hand) vTaskDelay(1); ap_quit = false; if (!ap_hand && xTaskCreatePinnedToCore(ap_work, "address", 10240, NULL, 1, &ap_hand, portNUM_PROCESSORS - 1) != pdPASS) ap_hand = NULL; }
    else if (ap_hand) { ap_quit = true; xTaskNotifyGive(ap_hand); }
}
static bool ap_give(ap_page *p) { if (!ap_hand || ap_quit) { ap_code(p); p->state = AP_CODED; return true; } if (ap_job) return false; ap_job = p; xTaskNotifyGive(ap_hand); return true; }
#else
static void ap_wait(void) {}
static void ap_hands(bool on) {}
static bool ap_give(ap_page *p) { ap_code(p); p->state = AP_CODED; return true; }
#endif
static ap_page *ap_ask(int coin, int index) {               /* that page, at whatever it has come to; one nobody has asked for yet is begun, if nothing else is */
    ap_page *p = ap_find(coin, index); if (p) { p->used = ++ap_use; return p; }
#ifdef ESP_PLATFORM
    if (ap_job) return NULL;
#endif
    p = &ap[0]; for (int i = 1; i < AP_N; i++) if (ap[i].used < p->used) p = &ap[i];
    if (!p->px) p->px = heap_caps_malloc(ROOMY ? AP_W * AP_H : AP_SMALL, OUTSIDE_MEM);
    if (!p->px) return NULL;
    p->coin = coin; p->index = index; p->used = ++ap_use; p->state = AP_ASKED; ap_give(p); return p;
}
static void ap_letters(ap_page *p) {                        /* the letters are LVGL's to draw, so here */
    if (p->state != AP_CODED) return;
    float room[ADDRESS_ROWS]; for (int i = 0; i < ADDRESS_ROWS; i++) { const float y = STY_ADDRESS_CODE_Y + (i + .35f) * STY_ADDRESS_CODE_GAP, in = 1 - STY_ADDRESS_CODE_EDGE; room[i] = 2 * LCD_R * sqrtf(LV_MAX(0.0f, in * in - y * y)); }   /* the rim is nearest at a row's foot */
    address_fit(&p->cut, p->text, STY_ADDRESS_ROWS_CODE, STY_ADDRESS_CODE_PX, room); if (!ROOMY) { p->state = AP_READY; return; }
    const int y0 = AP_ROW0 - AP_TOP, h = AP_ROWS;
    if (!ap_ink) ap_ink = heap_caps_malloc(AP_W * AP_ROWS * 2, OUTSIDE_MEM);
    if (!ap_ink) return;
    memset(ap_ink, 0, AP_W * h * 2);
    static lv_draw_buf_t db; lv_draw_buf_init(&db, AP_W, h, LV_COLOR_FORMAT_RGB565, AP_W * 2, ap_ink, AP_W * h * 2); lv_obj_t *cv = lv_canvas_create(lv_layer_top()); lv_obj_add_flag(cv, LV_OBJ_FLAG_HIDDEN); lv_canvas_set_draw_buf(cv, &db); lv_layer_t la; lv_canvas_init_layer(cv, &la);
    address_draw(&la, &p->cut, p->text, AP_W / 2.0f, LCD_R + STY_ADDRESS_CODE_Y * LCD_R - AP_TOP - y0, STY_ADDRESS_CODE_GAP * LCD_R, lv_color_white()); lv_canvas_finish_layer(cv, &la); lv_obj_delete(cv);
    uint8_t *o = p->px + y0 * AP_W; for (int i = 0; i < AP_W * h; i++) { const uint8_t v = (uint8_t)((ap_ink[i] >> 5 & 63) * 255 / 63); if (v) o[i] = v; }
    p->state = AP_READY;
}
static const ap_page *ap_of(int coin, int index) {          /* that page, to put on the glass: nothing when it isn't ready, and then it comes a moment later */
    ap_page *p = ap_ask(coin, index); if (p && p->state == AP_READY) return p;
    if (ap_timer) lv_timer_resume(ap_timer);
    return NULL;
}
static const ap_page *ap_now(int coin, int index) {         /* that page, at once: for the one the screen opens with */
    ap_page *p = NULL; for (int i = 0; i < 3 && (!p || p->state == AP_ASKED); i++) { ap_wait(); p = ap_ask(coin, index); ap_wait(); } if (p) ap_letters(p); return p;
}
static void ap_forget(void) { ap_wait(); for (int i = 0; i < AP_N; i++) ap[i].used = 0; }
static void ap_pair(lv_color_t *bg, lv_color_t *ink) {      /* the colours now: the coin's, or between two the mix of theirs */
    const int i = LV_CLAMP(0, (int)floorf(ap_at[0] + 1e-4f), ap_coins_n - 1), j = LV_MIN(i + 1, ap_coins_n - 1); const float t = roundf(LV_CLAMP(0.0f, ap_at[0] - i, 1.0f) * 16) / 16;
    *bg = mixc(lv_color_hex(COIN_ADDRESS[ap_coins[i]][0]), lv_color_hex(COIN_ADDRESS[ap_coins[j]][0]), t); *ink = mixc(lv_color_hex(COIN_ADDRESS[ap_coins[i]][1]), lv_color_hex(COIN_ADDRESS[ap_coins[j]][1]), t);
}
/* letters, code: how far to the side its letters and its code are; dy: how far it is up or down, and then it shows only between the two carousels, with soft ends */
static void ap_blit(lv_layer_t *l, const ap_page *p, int letters, int code, int dy, lv_color_t ink) {
    static const int BAND[4] = STY_ADR_BAND; if (!p || l->color_format != LV_COLOR_FORMAT_RGB565 || LV_MIN(LV_ABS(letters), LV_ABS(code)) > LCD_R + AP_W / 2) return;
    if (!ROOMY) {
        const int box = STY_ADR_CODE_BOTTOM - STY_ADR_CODE_TOP, n = qrcodegen_getSize(p->px), side2 = code_side(box, n); const lv_area_t was = l->_clip_area; if (dy) { l->_clip_area.y1 = LV_MAX(was.y1, BAND[1]); l->_clip_area.y2 = LV_MIN(was.y2, BAND[2]); }
        if (l->_clip_area.y1 <= l->_clip_area.y2) { address_draw(l, &p->cut, p->text, LCD_R + letters, LCD_R + STY_ADDRESS_CODE_Y * LCD_R + dy, STY_ADDRESS_CODE_GAP * LCD_R, ink); squares(l, p->px, code_at(LCD_R + code, side2, n), code_at(LCD_R + (STY_ADR_CODE_TOP + STY_ADR_CODE_BOTTOM) / 2 + dy, side2, n), side2, lv_color_to_u16(ink)); }
        l->_clip_area = was; return;
    }
    const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int Y = AP_TOP + dy, y1 = LV_MAX3(c->y1, Y, dy ? BAND[0] : 0), y2 = LV_MIN3(c->y2, Y + AP_H - 1, dy ? BAND[3] : 2 * LCD_R - 1), w = l->draw_buf->header.stride / 2; const uint16_t k = lv_color_to_u16(ink);
    for (int y = y1; y <= y2; y++) {
        const int X = LCD_R - AP_W / 2 + (y - dy < AP_CODE - 2 ? letters : code), x1 = LV_MAX(c->x1, X), x2 = LV_MIN(c->x2, X + AP_W - 1); uint16_t *const o = (uint16_t *)l->draw_buf->data + (y - b->y1) * w - b->x1; const uint8_t *const a = p->px + (y - Y) * AP_W - X;
        const uint32_t opa = !dy || (y >= BAND[1] && y <= BAND[2]) ? 256 : y < BAND[1] ? 256 * (y - BAND[0]) / (BAND[1] - BAND[0]) : 256 * (BAND[3] - y) / (BAND[3] - BAND[2]);
        for (int x = x1; x <= x2; x++) { if (a[x] < 8) continue; const uint32_t v = a[x] * opa >> 8; o[x] = v > 247 ? k : lv_color_16_16_mix(k, o[x], (uint8_t)v); }
    }
}
static void ap_two(lv_layer_t *l, const ap_page *a, const ap_page *b, float t, bool across, lv_color_t ink) {   /* from a to b, t of the way */
    if (!across) { ap_blit(l, a, 0, 0, (int)lrintf(-t * STY_ADR_PAGE_DOWN), ink); ap_blit(l, b, 0, 0, (int)lrintf((1 - t) * STY_ADR_PAGE_DOWN), ink); return; }
    const float wa = a ? a->cut.wide / 2 : 0, wb = b ? b->cut.wide / 2 : wa, far = LV_MAX((float)STY_ADR_PAGE, (a ? wa : wb) + wb + STY_ADR_PAGE_GAP);   /* the letters are wider than the code: they stand a little further apart, and arrive together */
    ap_blit(l, a, (int)lrintf(-t * far), (int)lrintf(-t * STY_ADR_PAGE), 0, ink); ap_blit(l, b, (int)lrintf((1 - t) * far), (int)lrintf((1 - t) * STY_ADR_PAGE), 0, ink);
}
static const ap_page *ap_there(int coin, int i) { return i < 0 || i > AP_LAST ? NULL : ap_of(coin, i); }
static void ap_paint(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); lv_color_t bg, ink; ap_pair(&bg, &ink); const int i = LV_CLAMP(0, (int)floorf(ap_at[0] + 1e-4f), ap_coins_n - 1); const float t = ap_at[0] - i;
    if (fabsf(t) > .002f) { const int p = ap_coins[i], q = i + 1 < ap_coins_n ? ap_coins[i + 1] : -1; ap_two(l, ap_of(p, ap_index[p]), q < 0 ? NULL : ap_of(q, ap_index[q]), t, true, ink); return; }
    const int p = (int)floorf(ap_at[1] + .002f); const float s = LV_MAX(0.0f, ap_at[1] - p); ap_two(l, ap_there(addr_coin, p), s > .002f ? ap_there(addr_coin, p + 1) : NULL, s, ap_across, ink);
}
static void ap_look(void) {                                 /* the screen in the colours it has now */
    static uint32_t was; lv_color_t bg, ink; ap_pair(&bg, &ink); const uint32_t k = lv_color_to_u32(bg); if (!ap_scr) { was = 0; return; }
    if (k != was || !lv_color_eq(lv_obj_get_style_bg_color(ap_scr, 0), bg)) { was = k; lv_obj_set_style_bg_color(ap_scr, bg, 0); for (int i = 0; i < 2; i++) if (ap_wheel[i]) carousel_ink(ap_wheel[i], ink); }
    static const int BAND[4] = STY_ADR_BAND; const lv_area_t a = { 0, LV_MIN(BAND[0], AP_TOP), 2 * LCD_R - 1, BAND[3] }; lv_obj_invalidate_area(ap_pad, &a);   /* the pages' own part of the glass; the carousels see to theirs */
}
static void ap_settled(void) {                              /* the coin and the address in front are the ones open now */
    addr_index = ap_index[addr_coin]; const uint32_t bg = COIN_ADDRESS[addr_coin][0], ink = COIN_ADDRESS[addr_coin][1]; scr_bg = mm_cur_bg = bg; scr_ink = mm_cur_ink = ink;
    for (int i = 0; i < MM_SEEN; i++) if (mm_seen[i].items == addr_items) mm_seen[i].opened = (int8_t)ap_coin_at(addr_coin);   /* Back goes into this coin's circle */
    if (ap_timer) lv_timer_resume(ap_timer);                /* and the ones next to it are made ready */
}
static void ap_coin_item(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { *pic = COIN_LOGO[ap_coins[i]]; }
static void ap_number_item(void *x, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d", i + 1); }
static void ap_turned(void *x, int i, bool done) {
    if (x) { if (addr_coin != ap_coins[i]) { addr_coin = ap_coins[i]; ap_turns = true; carousel_go(ap_wheel[1], ap_index[addr_coin]); ap_turns = false; ap_at[1] = ap_index[addr_coin]; } } else ap_index[addr_coin] = i;
    if (!done) click_play();
    ap_settled();
}
static void ap_rolls(void *x, float at) { if (!ap_turns) { leaf_stop(&ap_leaf); if (!x) ap_across = true; } ap_at[x ? 0 : 1] = at; ap_look(); }
static void ap_go(float at) {                               /* the address moves, and its number with it; the one nearest the middle is in front */
    ap_turns = true; ap_at[1] = at; carousel_go(ap_wheel[1], at); ap_turns = false; const int i = LV_CLAMP(0, (int)lrintf(at), AP_LAST); if (i != ap_index[addr_coin]) { ap_index[addr_coin] = addr_index = i; click_play(); } ap_look();
}
static void ap_tick(lv_timer_t *tm) {                       /* moves on after a finger let go, then draws the ones next to it, one a step */
    if (fm.on) return;                                      /* nothing beside a move between screens: it needs the whole chip */
    const float dt = LV_MIN(lv_tick_elaps(ap_tm), 50u) / 1000.0f; ap_tm = lv_tick_get(); if (ap_leaf.on && !ap_leaf.held) { const bool over = leaf_step(&ap_leaf, dt); ap_go(ap_leaf.at); if (over) ap_settled(); }
    const int k = ap_coin_at(addr_coin), n = ap_index[addr_coin]; const int want[7][2] = { { addr_coin, n }, { addr_coin, n + 1 }, { addr_coin, n - 1 }, { k + 1 < ap_coins_n ? ap_coins[k + 1] : -1, 0 }, { k > 0 ? ap_coins[k - 1] : -1, 0 }, { addr_coin, n + 2 }, { addr_coin, n - 2 } };
    for (int i = 0; i < AP_N; i++) if (ap[i].used && ap[i].state == AP_CODED) { ap_letters(&ap[i]); lv_obj_invalidate(ap_pad); return; }
    for (int i = 0; i < 7; i++) { const int c = want[i][0], q = i < 3 || i > 4 ? want[i][1] : c < 0 ? 0 : ap_index[c]; if (c < 0 || q < 0 || q > AP_LAST) continue; const ap_page *p = ap_ask(c, q); if (!p || p->state != AP_READY) return; }
    if (ap_leaf.on || fm.on || carousel_turns(ap_wheel[0]) || carousel_turns(ap_wheel[1])) return;
    lv_timer_pause(ap_timer);                               /* all drawn and still: nothing more to do until a touch */
}
static void ap_touch(lv_event_t *e) {                       /* anywhere but on a carousel, up and down or left and right */
    static lv_point_t p0; static bool told; const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const uint32_t ms = lv_tick_get();
    if (c == LV_EVENT_PRESSED) { p0 = p; ap_leaf.lo = 0; ap_leaf.hi = AP_LAST; if ((told = ap_leaf.on)) leaf_grab(&ap_leaf, ap_at[1], ms); return; }   /* one that still moves stops under the finger, and goes on the way it went */
    if (c == LV_EVENT_PRESSING) {
        const int X = LV_ABS(p.x - p0.x), Y = LV_ABS(p.y - p0.y); if (!told) { if (LV_MAX(X, Y) < STY_LEAF_START) return; told = true; ap_across = X > Y; leaf_grab(&ap_leaf, ap_index[addr_coin], ms); }
        if (!ap_leaf.held) return; const float was = ap_leaf.at; leaf_drag(&ap_leaf, ap_across ? (p0.x - p.x) / (float)STY_ADR_PAGE : (p0.y - p.y) / (float)STY_ADR_PAGE_DOWN, ms); if (ap_leaf.at != was) ap_go(ap_leaf.at); return;
    }
    if (!ap_leaf.held) return; leaf_let_go(&ap_leaf, c != LV_EVENT_RELEASED, ms); ap_tm = ms; if (ap_timer) lv_timer_resume(ap_timer);
}
static void ap_gone(lv_event_t *e) { if (lv_event_get_target(e) != ap_scr) return; ap_scr = ap_pad = ap_wheel[0] = ap_wheel[1] = NULL; if (ap_timer) { lv_timer_delete(ap_timer); ap_timer = NULL; } ap_hands(false); }
static void address_show(void) {
    const uint32_t bg = COIN_ADDRESS[addr_coin][0], ink = COIN_ADDRESS[addr_coin][1]; scr_bg = bg; scr_ink = ink;
    static EXT_RAM_BSS_ATTR menu_item items[2]; const menu_do does[] = { { "key", key_warning, 0 } };   /* shared/menu.js address: on the puck only the private key's marble */
    int n = menu_from("address", does, MENU_N(does), items, 1); items[0].r = STY_ADR_MARBLE_R; items[n++] = menu_back(screen_addresses);
    int k = mm_seen_find(items, 2); if (k >= 0) { mm_seen[k].bg = bg; mm_seen[k].ink = ink; }   /* another coin's since */
    lv_obj_t *s = new_screen(), *old = ap_scr; pad_room(); keep_awake = true;   /* a code on the screen */
    if (old) { lv_obj_remove_event_cb(old, ap_gone); lv_timer_delete(ap_timer); ap_timer = NULL; }
    ap_scr = s; ap_across = ap_turns = false; leaf_stop(&ap_leaf); ap_forget(); ap_hands(true);   /* drawn anew: another seed may be open since */
    ap_coins_n = 0; for (int i = 0; i < AC_COUNT; i++) if (coin_shown(i) || i == addr_coin) ap_coins[ap_coins_n++] = i;
    ap_at[0] = ap_coin_at(addr_coin); ap_at[1] = ap_index[addr_coin];
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);   /* plain, as the pages move over it */
    lv_obj_add_event_cb(s, ap_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *pad = ap_pad = lv_obj_create(s); lv_obj_remove_style_all(pad); lv_obj_set_size(pad, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(pad, LV_OBJ_FLAG_GESTURE_BUBBLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(pad, ap_paint, LV_EVENT_DRAW_MAIN, NULL);
    static const lv_event_code_t on[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
    for (int i = 0; i < 4; i++) lv_obj_add_event_cb(pad, ap_touch, on[i], NULL);
    const carousel coins = { .n = ap_coins_n, .runs = true, .item = ap_coin_item, .turned = ap_turned, .rolls = ap_rolls, .ctx = ap, .ink = lv_color_hex(ink) }, numbers = { .n = AP_LAST + 1, .runs = true, .item = ap_number_item, .turned = ap_turned, .rolls = ap_rolls, .ink = lv_color_hex(ink) };
    ap_wheel[0] = carousel_make(s, LCD_R, LCD_R + STY_ADR_COINS_Y, &coins, ap_coin_at(addr_coin)); ap_wheel[1] = carousel_make(s, LCD_R, LCD_R + STY_ADR_NUMBERS_Y, &numbers, ap_index[addr_coin]);
    mm_called = PAGE_ADDRESS; marble_menu(s, NULL, items, 2, NULL);
    lv_obj_remove_event_cb(s, pull_ev); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(s, ap_touch, on[i], NULL);   /* while his guide speaks the codes wait, and a finger lands on the page itself: it turns them just the same */
    lv_obj_t *eye = lv_obj_get_child(mm[0].b, 0); lv_label_set_text(eye, LV_SYMBOL_EYE_OPEN); lv_obj_set_style_text_font(eye, &lv_font_montserrat_20, 0); lv_obj_center(eye);
    ap_now(addr_coin, addr_index); ap_timer = lv_timer_create(ap_tick, 16, NULL); ap_settled(); ap_look();
    arc_turns(0, ap_wheel[1], aw_car, aw_car_to); arc_turns(1, ap_wheel[0], aw_car, aw_car_to); pad_lift(ap_wheel[1], STY_PAD_HELD_NUMBERS);   /* sideways the addresses, up and down the coins */ guide_here(GD_S_SCREEN_ADDRESS); show(s);
    lv_obj_set_style_bg_color(mm[0].b, lv_color_hex(mm[0].bg), 0);
}
static void screen_address(lv_event_t *e) {
    addr_coin = menu_arg;                                   /* always from its marble, which zooms open with no event */
    address_show();
}
static void key_hide(lv_event_t *e) { if (key_timer) { lv_timer_delete(key_timer); key_timer = NULL; } address_show(); }
static void key_timeout(lv_timer_t *t) { key_timer = NULL; lv_timer_delete(t); address_show(); }
/* The private key: in the address screen's colours, the key's QR and the key, and its path. */
static void key_show(lv_event_t *e) {
    uint32_t bg, ink; bg = COIN_ADDRESS[addr_coin][0]; ink = COIN_ADDRESS[addr_coin][1];
    char k[200], b[96], path[48]; const char *kind = "hex";
    lv_obj_t *s = new_screen();
    keep_awake = true;
    lv_obj_set_style_bg_color(s, lv_color_hex(bg), 0);  lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);   /* one plain colour, so its code has no square round it */
    if (!app_secret(&master, &edm, addr_coin, (uint32_t)addr_index, k, sizeof k, &kind)) snprintf(k, sizeof k, "?");
    app_path_text(addr_coin, (uint32_t)addr_index, path, sizeof path);
    snprintf(b, sizeof b, "%s #%d private key", APP_COINS[addr_coin].name, addr_index + 1); { const size_t at = strlen(path); snprintf(path + at, sizeof path - at, ", %s", kind); }
    lv_obj_t *t = text(s, b, &lv_font_montserrat_14, 230);
    lv_obj_set_style_text_color(t, lv_color_hex(ink), 0); fit_line(t, 162);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 59);
    lv_obj_t *pl = text(s, path, &lv_font_montserrat_12, 230);
    lv_obj_set_style_text_color(pl, lv_color_hex(ink), 0); lv_obj_align(pl, LV_ALIGN_TOP_MID, 0, 77);
    if (key_qr_draw(s, k, 95, bg, ink)) { key_cv = lv_obj_get_child(s, -1); lv_obj_add_event_cb(key_cv, wipe_key_qr, LV_EVENT_DELETE, NULL); }
    size_t n = strlen(k);
    lv_obj_t *r = code_rows(s, k, n > 66 ? 4 : 3, n > 66 ? &mono_14 : &mono_16, 222, ink);
    lv_obj_add_event_cb(r, wipe_label, LV_EVENT_DELETE, NULL);
    memzero(k, sizeof k);
    arc_make(s, key_hide, false);                           /* in the address page's colours, turned round: this page has them too */
    show(s);
    key_timer = lv_timer_create(key_timeout, 10000, NULL);
}
static void key_warning(lv_event_t *e) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CARE);
    text(c, "Show the private key?", &lv_font_montserrat_20, 240);
    text(c, "Anyone who sees this key can take everything at this address. Show it only where no one, and no camera, can see the screen.", &lv_font_montserrat_14, 236);
    round_main(s, "Show key", key_show, LV_EVENT_CLICKED);
    add_back(s, key_hide);
    show(s);
}
static void screen_pick_coins(lv_event_t *e);
/* Coin marbles show the coin's logo, with its ticker small underneath. */
static void mm_dress_pair(const menu_item *it, int i, lv_color_t face, lv_color_t ink) {   /* with no label the logo is alone, in the middle */
    lv_obj_t *b = mm[i].b, *l = lv_obj_get_child(b, 0), *im = lv_obj_get_child(b, 1); int r = (int)lrintf(mm[i].r);
    if (!im) {
        if (l) { lv_obj_set_style_text_font(l, r >= 50 ? &lv_font_montserrat_16 : &lv_font_montserrat_12, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, r * 2 / 5 + 1); }
        im = lv_image_create(b); lv_image_set_src(im, it->icon);
        const bool alone = !it->label[0]; int px = alone ? r >= 45 ? 48 : 32 : r >= 50 ? 44 : LV_MIN(30, r * 9 / 10);    /* the logos are drawn 32 across */
        lv_image_set_scale(im, (uint32_t)(256 * px / 32));
        lv_obj_remove_flag(im, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_align(im, LV_ALIGN_CENTER, 0, alone ? 0 : -r / 5 - 2);
    }
    lv_obj_set_style_bg_color(b, face, 0); lv_obj_set_style_bg_grad_color(b, lv_color_darken(face, 40), 0);
    lv_obj_set_style_image_recolor(im, ink, 0); lv_obj_set_style_image_recolor_opa(im, LV_OPA_COVER, 0);
    if (l) lv_obj_set_style_text_color(l, ink, 0);
    mm[i].bg = lv_color_to_u32(face) & 0xFFFFFF; mm[i].ink = lv_color_to_u32(ink) & 0xFFFFFF;
}
static void mm_dress_coin(const menu_item *it, int i, int c, bool picked) { mm_dress_pair(it, i, lv_color_hex(picked ? COIN_INVERSE[c][0] : COIN_FILL[c]), lv_color_hex(picked ? COIN_INVERSE[c][1] : COIN_INK[c])); }   /* picked: the pair the other way round */
static void mm_dress_logo(const menu_item *it, int i, bool picked) { mm_dress_coin(it, i, it->arg, picked); }
static void mm_dress_logos(const menu_item *items, int n) { for (int i = 0; i < n && i < mm_n; i++) if (items[i].icon) mm_dress_logo(&items[i], i, false); }
static lv_obj_t *coins_l;                                   /* the words where there are no coins */
static void coins_l_gone(lv_event_t *e) { if (lv_event_get_target(e) == coins_l) coins_l = NULL; }
static void coins_say(lv_obj_t *s, const char *t) {
    if (!coins_l) { coins_l = text(s, t, &lv_font_montserrat_18, 260); lv_obj_add_event_cb(coins_l, coins_l_gone, LV_EVENT_DELETE, NULL); } else lv_label_set_text(coins_l, t);
    lv_obj_set_style_text_font(coins_l, &lv_font_montserrat_18, 0); lv_obj_set_style_text_line_space(coins_l, 3, 0); lv_obj_center(coins_l);
}
static int addresses_rows(menu_item *to);
static void coins_soon(void) { static EXT_RAM_BSS_ATTR menu_item it[AC_COUNT + 2]; map_soon(it, addresses_rows(it), 1); }   /* another set of coins: where they stand is worked out before anyone goes there */
static bool coin_away(int c) {                             /* dropped into More coins: off this screen, and there to add again */
    addr_pick &= ~(1u << c); setting_save_int("coins", (int32_t)addr_pick); click_play(); coins_soon();
    if (!addr_pick) { if (head_scr == mm_scr && head_l) lv_obj_add_flag(head_l, LV_OBJ_FLAG_HIDDEN); coins_say(mm_scr, "Tap More coins\nto add some"); }
    return true;
}
static int addresses_rows(menu_item *to) {
    int n = 0;
    /* Marbles, each coin in its own colour; tap one for its address card. More coins brings in the ones not here. */
    for (int i = 0; i < AC_COUNT; i++) {
        if (!coin_shown(i)) continue;
        static char tick[AC_COUNT][8];
        snprintf(tick[i], sizeof tick[i], "%s", APP_COINS[i].id); for (char *q = tick[i]; *q; q++) *q = (char)toupper((unsigned char)*q);
        to[n++] = (menu_item){ tick[i], screen_address, i, COIN_LOGO[i], COIN_FILL[i], COIN_INK[i] };
    }
    to[n++] = (menu_item){ "More coins", screen_pick_coins, 0, .arc = 2 };   /* the circle above */
    to[n++] = (menu_item){ "Back", done_cb, 0 };
    return n;
}
static void addresses_soon(lv_timer_t *t) {                 /* Home has come to rest: where the coins stand is worked out now, so that Addresses opens at once */
    if (fm.on || mm_dragging || lv_display_get_inactive_time(NULL) < 300) return;
    lv_timer_delete(t); if (mm_scr == lv_screen_active() && mm_items == home_items_now()) map_soon(addr_items, addresses_rows(addr_items), 1);
}
static void screen_addresses(lv_event_t *e) {
    lv_obj_t *s = new_screen(); const int n = addresses_rows(addr_items), coins = n - 2;
    if (!coins) mm_called = PAGE_ADDRESSES;
    marble_menu(s, coins ? "Addresses" : NULL, addr_items, n, NULL); if (!coins) coins_say(s, "Tap More coins\nto add some");
    mm_dress_logos(addr_items, n);
    mm_tunnel = mm[n - 2].b; mm_tunnel_takes = coin_away; mm_drop_word = "Drop to remove"; lv_obj_move_background(mm_tunnel);   /* coins pass in front of it, and fall in */
    guide_here(GD_S_SCREEN_ADDRESSES); show(s);
}
/* More coins, the circle above: every coin that isn't under Addresses. A tap on one adds it: its colours turn round and it goes down through the arc, to the others
. With the last one gone it says so, and goes back by itself. */
static char pick_text[AC_COUNT][8];
static EXT_RAM_BSS_ATTR menu_item pick_items[AC_COUNT + 1];
static lv_timer_t *pick_back; static lv_obj_t *pick_line;
static void pick_leave(lv_event_t *e) { click_play(); screen_addresses(NULL); }
static void pick_gone(lv_event_t *e) { if (lv_event_get_target(e) != lv_event_get_user_data(e)) return; if (pick_back) { lv_timer_delete(pick_back); pick_back = NULL; } pick_line = NULL; }
static void pick_home(lv_timer_t *t) {                      /* it has been read: back the way it came, unless a finger is at work */
    lv_indev_t *in = lv_indev_active(); (void)in; if (fm.on || pull.on || mm_dragging || lv_screen_active() != mm_scr || mm_items != pick_items) { lv_timer_set_period(t, 100); return; }
    lv_timer_delete(t); pick_back = NULL; const came_t c = came_arc(); came_by(&c); pull_go(-1);
}
static void pick_all(void) {                                /* all of them are added */
    if (pick_line) lv_obj_add_flag(pick_line, LV_OBJ_FLAG_HIDDEN);
    coins_say(mm_scr, "You've added\nall the coins"); if (!pick_back) pick_back = lv_timer_create(pick_home, STY_COINS_READ_MS, NULL);
}
static void pick_landed(lv_anim_t *a) { lv_obj_delete_async(a->var); }
static void pick_fall(void *o, int32_t v) { const float t = v / 1000.0f, y0 = (float)(intptr_t)lv_obj_get_user_data(o); lv_obj_set_y(o, (int)lrintf(y0 + 144 * t + mo_gravity() * t * t / 2)); }   /* it falls as everything here does */
static void pick_drop(int k) {                              /* down through the arc */
    const int c = pick_items[k].arg; mm_dress_logo(&pick_items[k], k, true); mm[k].held = mm[k].thrown = false; const mm_ball b = mm_take(k); lv_obj_set_user_data(b.b, (void *)(intptr_t)lrintf(b.y - b.r));
    addr_pick |= 1u << c; setting_save_int("coins", (int32_t)addr_pick); click_play(); coins_soon();
    const float v = 144, g = mo_gravity(), far = 2 * LCD_R + 8 - (b.y - b.r), s_ = (sqrtf(v * v + 2 * g * far) - v) / g;
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b.b); lv_anim_set_exec_cb(&a, pick_fall); const int ms = (int)(s_ * 1000); lv_anim_set_values(&a, 0, ms); lv_anim_set_duration(&a, ms); lv_anim_set_delay(&a, STY_COINS_TURN_MS); lv_anim_set_completed_cb(&a, pick_landed); lv_anim_start(&a);
    if (mm_n < 2) pick_all();
    mm_on();
}
static void pick_tap(lv_event_t *e) { for (int i = 0; i < mm_n; i++) if (!mm[i].home && pick_items[i].arg == menu_arg) { pick_drop(i); return; } }
static void screen_pick_coins(lv_event_t *e) {
    lv_obj_t *s = new_screen(); int n = 0;
    for (int i = 0; i < AC_COUNT; i++) {
        if (coin_shown(i)) continue;
        snprintf(pick_text[i], sizeof pick_text[i], "%s", APP_COINS[i].id);   /* the ticker: it fits a small marble */
        for (char *q = pick_text[i]; *q; q++) *q = (char)toupper((unsigned char)*q);
        pick_items[n++] = (menu_item){ pick_text[i], pick_tap, i, COIN_LOGO[i], COIN_FILL[i], COIN_INK[i], .here = true };
    }
    pick_items[n++] = (menu_item){ "Back", pick_leave, 0 };
    mm_called = "More coins"; marble_menu(s, NULL, pick_items, n, NULL); lv_obj_add_event_cb(s, pick_gone, LV_EVENT_DELETE, s);
    pick_line = text(s, "Tap a coin to add it", &lv_font_montserrat_16, 260); lv_obj_align(pick_line, LV_ALIGN_CENTER, 0, (int)(STY_COINS_LINE_Y * LCD_R));
    mm_dress_logos(pick_items, n); mm_drop_word = "Drop to add"; mm_drops = pick_drop;
    if (n < 2) pick_all();
    show(s);
}

/* ---------------- settings ---------------- */
/* Settings > Screensaver, seconds after the last touch, each on its own: Start screensaver (dim_on, sleep_s), Dim screen (dim_s),
   Screen off (off_on, off_s), and Show QR (qr_on, qr_s), before which none of them happens on a screen with a code. 0 is Off */
static int set_sleep_s = SET_DEF_SLEEP_S, set_dim_on, set_dim_s, set_off_on, set_off_s, set_qr_on, set_qr_s;
static int secs_near(int v) { return v <= 10 ? v : v < 23 ? (v + 2) / 5 * 5 : LV_MIN(600, (v + 5) / 10 * 10); }   /* the nearest step on the wheel */
/* Times saved while each counted from the one before are carried over, once (shared/settings.js sleep_v): one still at its old default
   takes the new one, a changed one becomes the sum it stood for, and a row that was Off stays Off and adds nothing. Older ones than that take the defaults, as they would have.
   From 1.1.469 or before (5): a time still at its default of then takes the new one, and one he chose stays */
static void saver_carry(void) {
    const int v = setting_int("sleep_v", 0); if (v >= SET_DEF_SLEEP_V) return;
    if (v == 5) {
        static const char *const key[4] = { "sleep_s", "dim_s", "off_s", "qr_s" }; static const float was[4] = SET_SLEEP_V_WAS_5; static const int now[4] = { SET_DEF_SLEEP_S, SET_DEF_DIM_S, SET_DEF_OFF_S, SET_DEF_QR_S };
        for (int i = 0; i < 4; i++) if (setting_int(key[i], (int)was[i]) == (int)was[i]) setting_save_int(key[i], now[i]);
        setting_save_int("sleep_v", SET_DEF_SLEEP_V); return;
    }
    int on[3] = { SET_DEF_DIM_ON, SET_DEF_OFF_ON, SET_DEF_QR_ON }, t[4] = { SET_DEF_SLEEP_S, SET_DEF_DIM_S, SET_DEF_OFF_S, SET_DEF_QR_S };
    if (v == 4) {
        static const float was[4] = SET_SLEEP_V_WAS;
        on[0] = setting_int("dim_on", on[0]); on[1] = setting_int("off_on", on[1]); on[2] = setting_int("qr_on", on[2]);
        const int nap = on[0] ? LV_MAX(0, setting_int("sleep_s", (int)was[0])) : 0, dim = LV_MAX(0, setting_int("dim_s", (int)was[1])),
                  off = on[1] ? LV_MAX(0, setting_int("off_s", (int)was[2])) : 0, qr = on[2] ? LV_MAX(0, setting_int("qr_s", (int)was[3])) : 0;
        const int had[4] = { nap, dim, off, qr }, sum[4] = { nap, nap + dim, nap + dim + off, nap + qr };
        for (int i = 0; i < 4; i++) if (!had[i]) t[i] = 0; else if (had[i] != (int)was[i]) t[i] = secs_near(sum[i]);
        on[0] = nap > 0; on[1] = off > 0; on[2] = qr > 0;
    }
    setting_save_int("dim_on", on[0]); setting_save_int("off_on", on[1]); setting_save_int("qr_on", on[2]);
    setting_save_int("sleep_s", t[0]); setting_save_int("dim_s", t[1]); setting_save_int("off_s", t[2]); setting_save_int("qr_s", t[3]);
    setting_erase("sav_on"); setting_erase("sav_s"); setting_save_int("sleep_v", SET_DEF_SLEEP_V);
}
static void settings_read(void) {
    /* Once, after the 1.2 test builds: 1.2 kept its palette as pal_n,
       pl0. (light) and pd0. (dark), over the pl keys this build reads as light and dark in turn (paln, pl0, pl1...).
       Where 1.2's keys are found, every palette key goes, so the puck starts from the default palette again and
       Settings > Colours saves a new one as usual. The seed, the screen and microphone settings and the rest stay. */
    if (setting_int("pal_n", -1) != -1 || setting_int("pd0", -1) != -1) {
        char k[8];
        setting_erase("pal_n"); setting_erase("paln");
        for (int i = 0; i < 18; i++) { snprintf(k, sizeof k, "pl%d", i); setting_erase(k); snprintf(k, sizeof k, "pd%d", i); setting_erase(k); }
    }
    addr_pick = (uint32_t)setting_int("coins", 0); if (!addr_pick) addr_pick = SET_DEF_COINS;   /* 0: none was ever chosen */
    saver_carry();
    face_load(); { const int old = setting_int("circle_size", -1); if (old >= 0) { static const uint8_t was[3] = { 28, 52, 80 }; setting_save_int("edge_size", was[LV_MIN(old, 2)]); setting_erase("circle_size"); } }   /* Small, Medium and Large were before the sliders */
    edge_size = LV_CLAMP(0, setting_int("edge_size", SET_DEF_EDGE_SIZE), 100); edge_gap = LV_CLAMP(0, setting_int("edge_gap", SET_DEF_EDGE_GAP), 100); set_hand = setting_int("hand", SET_DEF_HAND) != 0; sign_now = setting_int("sign_now", SET_DEF_SIGN_NOW) != 0; circles_look(edge_size, edge_gap, set_hand);
     flat = setting_int("flat", SET_DEF_FLAT); set_guide = setting_int("guide", SET_DEF_GUIDE) != 0; set_curve = LV_CLAMP(0, setting_int("shade_curve", SET_DEF_SHADE_CURVE), 2); set_light = setting_int("light", SET_DEF_LIGHT) != 0; set_dome = board_can("dome") ? LV_CLAMP(0, setting_int("dome", SET_DEF_DOME), 3) : 0; for (int i = 0; i < 3; i++) set_shade[i] = LV_CLAMP(0, setting_int(SHADE_KEY[i], set_shade[i]), SHADE_MOST); shade_on(); for (int i = 0; i < 3; i++) { static const char *const gone[3] = { "screen_edge", "coin_edge", "arc_edge" }; if (setting_int(gone[i], 0)) setting_erase(gone[i]); } set_caps = setting_int("caps", SET_DEF_CAPS);   /* no sleep sounds */   /* the app's keys */ set_inertia = setting_int("inertia", SET_DEF_INERTIA); set_elastic = LV_CLAMP(0, setting_int("elastic", SET_DEF_ELASTIC), 10); { int was = setting_int("fall", 0); set_fall = LV_CLAMP(10, setting_int("fall_time", was && was != 10 ? was * 10 : SET_DEF_FALL_TIME), 160); }   /* "fall", in tenths, was the key until 1.1.408; 10 was its default */
    set_sleep_s = setting_int("sleep_s", SET_DEF_SLEEP_S);
    set_dim_on = setting_int("dim_on", SET_DEF_DIM_ON); set_dim_s = setting_int("dim_s", SET_DEF_DIM_S);
    set_off_on = setting_int("off_on", SET_DEF_OFF_ON); set_off_s = setting_int("off_s", SET_DEF_OFF_S);
    if (setting_int("paln", 0) >= 2) {                     /* a palette chosen in Settings > Colours */
        pal_n = setting_int("paln", 7); if (pal_n > PAL_MAX) pal_n = PAL_MAX;
        for (int i = 0; i < pal_n; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", 2 * i); pal_c[i][0] = (uint32_t)setting_int(k, 0xC8D3EA); snprintf(k, sizeof k, "pl%d", 2 * i + 1); pal_c[i][1] = (uint32_t)setting_int(k, 0x1C2840); }
        pal_coin();
    }
    set_qr_on = setting_int("qr_on", SET_DEF_QR_ON); set_qr_s = setting_int("qr_s", SET_DEF_QR_S);
}
static void screen_settings(lv_event_t *e);


/* Screen angle: turns the whole picture. The board has no motion sensor, so the picture stays at the angle
   you set. The angle shown is the user's: 0 is the way you hold the puck, which is the panel turned 90. */
#define ANGLE_BASE board->turned
#define ANGLE_STEP (board_has(HAS_OUTSIDE) ? 5 : 90)          /* turning by less takes the whole picture, in memory */
static lv_obj_t *rot_wheel;                                  /* the carousel of angles, 5 degrees apart */
static int user_angle(void) { return ((display_angle() - ANGLE_BASE) % 360 + 360) % 360; }
static void set_user_angle(int a) {
    a = (a % 360 + 360) % 360;
    if (a == user_angle()) return;
    display_set_angle((a + ANGLE_BASE) % 360);
    click_play();
}
static int snap90(int a) {                                /* straight angles pull the last 10 degrees in */
    int r = ((a % 90) + 90) % 90;
    if (r && r <= 10) return a - r;
    if (r >= 80) return a + 90 - r;
    return a;
}
static void angle_done(lv_event_t *e) { setting_save_int(board->turn_key, user_angle()); settings_back(NULL); }
/* Two ways to turn it with a finger. Round the edge: the picture follows the finger, in 5-degree steps, snapping to the
   straight angles. On the carousel in the middle: 5 degrees from one number to the next.
   Both follow the finger on the glass itself, so the picture turning under it doesn't make it jump. */
static float turn_from; static int turn_start; static bool turn_rim;
static lv_point_t glass_point(void) {                     /* the finger on the glass, before the picture's turn */
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    float r = display_angle() * 0.0174533f, c = cosf(r), sn = sinf(r), dx = p.x - LCD_R, dy = p.y - LCD_R;
    lv_point_t g = { (int32_t)lrintf(LCD_R + dx * c - dy * sn), (int32_t)lrintf(LCD_R + dx * sn + dy * c) };
    return g;
}
static float glass_angle(void) { lv_point_t g = glass_point(); return atan2f(g.y - LCD_R, g.x - LCD_R) * 57.29578f; }
static void angle_turn(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (!lv_indev_active()) return;
    if (code == LV_EVENT_PRESSED) {
        lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); int dx = p.x - LCD_R, dy = p.y - LCD_R;
        turn_rim = dx * dx + dy * dy > 120 * 120; turn_from = glass_angle(); turn_start = user_angle();
    } else if (code == LV_EVENT_PRESSING && turn_rim) {
        float d = glass_angle() - turn_from;
        while (d > 180) d -= 360;
        while (d < -180) d += 360;
        set_user_angle(snap90(turn_start + (int)lrintf(d / ANGLE_STEP) * ANGLE_STEP)); carousel_set(rot_wheel, user_angle() / ANGLE_STEP);
    } else if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) turn_rim = false;
}
/* Rotation: the carousel, nothing else on the screen but the dial round it. The slide is read on the glass, along "sideways"
   as the picture was when the finger came down, so the picture turning under the finger doesn't make it jump. */
static float rot_along(void *ctx, bool down) {
    static float c, n; if (down) { float r = (user_angle() + ANGLE_BASE) * 0.0174533f; c = cosf(r); n = sinf(r); }
    lv_point_t g = glass_point(); return g.x * c + g.y * n;
}
static void rot_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d°", i * ANGLE_STEP); }
static void rot_turned(void *ctx, int i, bool done) { set_user_angle(i * ANGLE_STEP); }
static void screen_angle(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    lv_obj_t *dial = lv_arc_create(s);                    /* the dial round the edge, as before */
    lv_obj_set_size(dial, 320, 320); lv_obj_center(dial);
    lv_arc_set_rotation(dial, 135); lv_arc_set_bg_angles(dial, 0, 270); lv_arc_set_value(dial, 0);
    lv_obj_remove_style(dial, NULL, LV_PART_KNOB); lv_obj_remove_flag(dial, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(dial, QUIET, LV_PART_MAIN); lv_obj_set_style_arc_width(dial, 16, LV_PART_MAIN);
    lv_obj_set_style_arc_opa(dial, LV_OPA_TRANSP, LV_PART_INDICATOR);
    lv_obj_t *knob = lv_obj_create(s);                    /* its mark, always at the picture's top */
    lv_obj_set_size(knob, 28, 28); lv_obj_set_style_radius(knob, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(knob, LIGHT, 0); lv_obj_set_style_border_width(knob, 0, 0);
    lv_obj_remove_flag(knob, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(knob, LCD_R - 14, LCD_R - 152 - 14);
    lv_obj_t *t = text(s, "Rotation", &lv_font_montserrat_16, 200);
    lv_obj_align(t, LV_ALIGN_CENTER, 0, -90);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESS_LOST, NULL);
    rot_wheel = carousel_make(s, LCD_R, LCD_R, &(carousel){ .n = 360 / ANGLE_STEP, .loop = true, .item = rot_item, .turned = rot_turned, .along = rot_along, .ink = LIGHT }, user_angle() / ANGLE_STEP);
    lv_obj_set_ext_click_area(rot_wheel, 30);
    add_back(s, angle_done);   /* the dome, in the dial's gap at the bottom */
    show(s);
}
/* The Screensaver's seconds: 1 apart up to 10, 5 up to 20, then 10 up to 600; slide a step to 0 to turn it off */
#define SECS_N 71
static int secs_of(int i) { return i <= 10 ? i : i <= 12 ? 5 * i - 40 : 10 * i - 100; }
static int secs_at(int v) { return v <= 10 ? LV_MAX(0, v) : v < 23 ? (LV_MIN(20, v) + 42) / 5 : LV_MIN(SECS_N - 1, (v + 105) / 10); }
static void again_screen(lv_event_t *e) { setting_save_screen(0); setting_save_mic(0); esp_restart(); }
static void stop_setup_timer(void);
static void screen_mic_setup(void);
static bool mic_from_settings;                              /* the microphone picked again from Settings > Sound, not at the first start */
static void again_mic(lv_event_t *e) { mic_from_settings = true; screen_mic_setup(); }
static bool at_hand;                                        /* the page was opened from the quick button on Home: Back goes there */
static void go_home(lv_event_t *e);
static lv_event_cb_t up_or_home(lv_event_cb_t up) { return at_hand ? go_home : up; }
#if UPDATER
static void settings_back(lv_event_t *e) { away_home(); }
#else
static void settings_back(lv_event_t *e) { screen_settings(NULL); }
#endif
static void screen_sound_test(lv_event_t *e);
static void screen_practice(lv_event_t *e);
static void screen_wipe(lv_event_t *e);
/* Export to the SD card: only ever when the user asks. The words go on the card as plain text, so the card
   becomes a second copy to keep as safe as the paper. */
static void export_now(lv_event_t *e) {
    bool ok = sd_ok() && have_seed && seed_file_write(seed_words, seed_pass);
    screen_note(ok ? MOOD_GOOD : MOOD_CARE, ok ? "Exported" : "Not exported", ok ? "The words are on the SD card in JONEMO/SEED.TXT. Take the card out and keep it as safe as your paper." :
                "The SD card could not be written. Check it is in properly and try again.", screen_set_seed);
}
static void screen_export(lv_event_t *e) {
    if (!have_seed) { screen_note(MOOD_HUH, "No seed", "Bring your seed to Jonemo first.", screen_set_seed); return; }
    if (!sd_ok()) { screen_note(MOOD_HUH, "No SD card", "Put an SD card in, then try again.", screen_set_seed); return; }
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CARE);
    text(c, "Export to the SD card?", &lv_font_montserrat_20, 240);
    text(c, seed_file_exists() ? "This writes your words on the SD card as plain text, over the copy already there. Anyone with the card has your coins." :
                                 "This writes your words on the SD card as plain text. Anyone with the card has your coins, so keep it as safe as your paper.", &lv_font_montserrat_14, 236);
    round_main(s, "Export", export_now, LV_EVENT_CLICKED);
    add_back(s, screen_set_seed);
    show(s);
}
/* Load from the SD card: a copy exported earlier, read only when the user asks. */
static void load_from_card(lv_event_t *e) {
    char words[300], pass[260];
    if (!seed_file_read(words, sizeof words, pass, sizeof pass)) { screen_note(MOOD_HUH, "No seed", "There is no seed on this SD card.", screen_have); return; }
    char *w = malloc(600);
    if (w) snprintf(w, 600, pass[0] ? "%s\n%s" : "%s", words, pass);
    memzero(words, sizeof words); memzero(pass, sizeof pass);
    if (w) confirm_seed(w, "From the SD card");
}

/* ---------------- Settings > Colours: the palette ----------------
   A palette is a list of pairs, a light colour and its dark ink, the first pair the base: the screens take its
   dark colour and the main buttons its light one. The same shape as the app's PASTELS. Pick one of a few
   well-known palettes, make one from a colour, or set each colour yourself, and add or take away colours. */
static uint32_t pal_keep[PAL_MAX][2]; static int pal_keep_n;   /* the palette before a try, for Back */
static void pal_save(void) {
    setting_save_int("paln", pal_n);
    for (int i = 0; i < pal_n; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", 2 * i); setting_save_int(k, (int)pal_c[i][0]); snprintf(k, sizeof k, "pl%d", 2 * i + 1); setting_save_int(k, (int)pal_c[i][1]); }
}
static uint32_t hex_of(lv_color_t c) { return ((uint32_t)c.red << 16) | ((uint32_t)c.green << 8) | c.blue; }
static void pal_pair_from_hue(int i, int hue) {          /* a soft light colour and a deep ink of the same hue */
    pal_c[i][0] = hex_of(lv_color_hsv_to_rgb((uint16_t)hue, 18, 92));
    pal_c[i][1] = hex_of(lv_color_hsv_to_rgb((uint16_t)hue, 50, 24));
}
/* A new palette recolours the screens already open too (Palettes and the screens under it kept the old palette's colours until opened again). As the app's repaint(): each
   kept pair of colours is found again as a place in the palette and a look, and takes that place's new colours. */
static struct { int8_t ci, inv; } pal_was[MM_SEEN + 1];
static void pal_find(int k, uint32_t bg, uint32_t ink) {
    pal_was[k].ci = -1; if (!bg) return;
    for (int c = 0; c < pal_n && pal_was[k].ci < 0; c++) for (int v = 0; v < 2; v++) if (mm_place(c)[v] == bg && mm_place(c)[!v] == ink) { pal_was[k].ci = (int8_t)c; pal_was[k].inv = (int8_t)v; }
}
static void pal_put(int k, uint32_t *bg, uint32_t *ink) {
    if (pal_was[k].ci < 0) return;
    const uint32_t *c = mm_place(pal_was[k].ci % pal_n); int v = pal_was[k].inv; *bg = c[v]; *ink = c[!v];
}
static void pal_begin(void) {                             /* before the palette changes */
    for (int i = 0; i < MM_SEEN; i++) pal_find(i, mm_seen[i].bg, mm_seen[i].ink);
    pal_find(MM_SEEN, scr_bg, scr_ink);
}
static void pal_end(void) {                               /* after */
    for (int i = 0; i < MM_SEEN; i++) pal_put(i, &mm_seen[i].bg, &mm_seen[i].ink);
    pal_put(MM_SEEN, &scr_bg, &scr_ink); mm_cur_bg = scr_bg; mm_cur_ink = scr_ink;
}
static void screen_advanced(lv_event_t *e);
static void settings_back(lv_event_t *e);
static void screen_palettes(lv_event_t *e); static void mine_open(lv_event_t *e);
static int pal_on(void) {                                 /* which ready palette is on now, -1 for one of his own */
    if (pal_is_default()) return 0;
    for (int i = 0; i < N_PRESETS; i++) if (pal_n == PRESETS[i].n && !memcmp(pal_c, PRESETS[i].c, (size_t)pal_n * sizeof pal_c[0])) return i;
    return -1;
}
static void pal_pick(lv_event_t *e) {                       /* Put it on and stay here, to try the next one */
    const palette_t *p = &PRESETS[menu_arg];
    scr_bg = mm_cur_bg; scr_ink = mm_cur_ink;               /* this screen stays, in its own colours, not the tapped marble's */
    pal_begin(); pal_n = p->n; memcpy(pal_c, p->c, sizeof pal_c); pal_save(); pal_end();
    screen_palettes(NULL);                                /* the same screen in the new colours, the marbles where they were */
}
/* Random: another of the schemes (shared/menu.js palette.schemes), with another of its colors as the base one and the rest in another order, so that nearly every tap is new. anyScheme in js/circle.js */
static void pal_random(lv_event_t *e) {
    static const uint32_t all[MENU_SCHEMES_N][MENU_PAIRS][2] = MENU_SCHEMES; static int last = -1; int k; do k = (int)(esp_random() % MENU_SCHEMES_N); while (k == last); last = k;
    scr_bg = mm_cur_bg; scr_ink = mm_cur_ink; pal_begin(); pal_n = MENU_PAIRS; memcpy(pal_c, all[k], sizeof all[k]);
    for (int i = MENU_PAIRS - 1; i > 0; i--) { const int j = (int)(esp_random() % (uint32_t)(i + 1)); uint32_t t[2]; memcpy(t, pal_c[i], sizeof t); memcpy(pal_c[i], pal_c[j], sizeof t); memcpy(pal_c[j], t, sizeof t); }
    pal_save(); pal_end(); click_play(); screen_palettes(NULL);
}
static void screen_palettes(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; static const menu_do does[] = { { "random", pal_random, 0 }, { "mine", mine_open, 0 } }; static const uint8_t big[2] = STY_PALETTE_R; const int on = pal_on(); int coin[N_PRESETS];
    for (int i = 0; i < N_PRESETS; i++) {                   /* one named after a coin is in the colours its Home gets, with the coin's logo alone; Jonemo's is in its own base pair. The one that is on is bigger */
        coin[i] = -1; for (int c = 0; PRESETS[i].coin && c < AC_COUNT; c++) if (!strcmp(APP_COINS[c].id, PRESETS[i].coin)) coin[i] = c; const int c = coin[i];
        it[i] = (menu_item){ c < 0 ? PRESETS[i].name : "", pal_pick, i, c < 0 ? NULL : COIN_LOGO[c], PRESETS[i].c[0][c < 0 ? set_light : !set_light], PRESETS[i].c[0][c < 0 ? !set_light : set_light], .r = big[i == on] };
    }
    int n = menu_from("palettes", does, 2, it + N_PRESETS, MM_MAX - N_PRESETS - 1) + N_PRESETS; for (int i = N_PRESETS; i < n; i++) it[i].r = big[0] + 4; it[n++] = menu_back(up_or_home(settings_back));
    lv_obj_t *s = new_screen();
    marble_menu(s, PAGE_PALETTES, it, n, NULL);
    for (int i = 0; i < N_PRESETS; i++) if (coin[i] >= 0) mm_dress_pair(&it[i], i, lv_color_hex(it[i].bg), lv_color_hex(it[i].ink));
    show(s);
}
/* My colours: each colour in turn, big in the middle; tap a colour on the rim to change it. */
static int myc_i; static lv_obj_t *myc_big, *myc_big_l, *myc_lab, *myc_dots;
static float myc_gap(void) { return LV_MIN(STY_PDOT_GAP, STY_PDOT_ROOM / pal_n); }
static void myc_dots_draw(lv_event_t *e) {                  /* every colour of the palette, the one shown bigger (shared/styles.js palette_dots) */
    lv_area_t a; lv_obj_get_coords(myc_dots, &a); const float y = (a.y1 + a.y2) / 2.0f, x0 = (a.x1 + a.x2) / 2.0f - (pal_n - 1) / 2.0f * myc_gap();
    for (int i = 0; i < pal_n; i++) {
        const float r = i == myc_i ? STY_PDOT_ON : STY_PDOT_R, x = x0 + i * myc_gap(); lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = lv_color_hex(PAL(i, 0)); d.border_color = lv_color_hex(PAL(i, 1)); d.border_width = 1;
        lv_area_t o = { (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r), (int)lrintf(y + r) }; lv_draw_rect(lv_event_get_layer(e), &d, &o);
    }
}
static void myc_paint(void) {                              /* two texts: one format took the wrong number ("Color 1 of 1") */
    lv_obj_set_style_bg_color(myc_big, lv_color_hex(PAL(myc_i, 0)), 0);
    lv_obj_set_style_text_color(myc_big, lv_color_hex(PAL(myc_i, 1)), 0); lv_obj_set_style_text_color(myc_big_l, lv_color_hex(PAL(myc_i, 1)), 0);   /* on the circle too: his eyes on it are in its pair */
    if (myc_i == 0) lv_label_set_text_fmt(myc_lab, "Base color, 1 of %d", pal_n);
    else lv_label_set_text_fmt(myc_lab, "Color %d of %d", myc_i + 1, pal_n);
    lv_obj_invalidate(myc_dots);
}
static void screen_my_colours(lv_event_t *e); static void hv_again(lv_obj_t *s);
static void myc_step(int d) { myc_i = (myc_i + d + pal_n) % pal_n; click_play(); myc_paint(); hv_again(lv_screen_active()); }
static int myc_far;                                         /* how far the finger went, for the big one: a tap opens it, a swipe doesn't */
static void myc_touch(lv_event_t *e) {                      /* a swipe sideways: the next colour; a tap on a dot: that one */
    static lv_point_t p0; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (lv_event_get_code(e) == LV_EVENT_PRESSED) { p0 = p; return; }
    const int dx = p.x - p0.x, dy = p.y - p0.y; myc_far = LV_MAX(LV_ABS(dx), LV_ABS(dy)); if (LV_ABS(dx) > 24 && LV_ABS(dx) > LV_ABS(dy)) { myc_step(dx < 0 ? 1 : -1); return; }
    if (LV_ABS(dx) > 9 || LV_ABS(dy) > 9 || LV_ABS(p.y - LCD_R - STY_PDOT_Y) > 16) return;
    const int i = (int)lrintf((p.x - LCD_R) / myc_gap() + (pal_n - 1) / 2.0f); if (i >= 0 && i < pal_n && i != myc_i) myc_step(i - myc_i);
}
static void myc_add(lv_event_t *e) { if (pal_n >= PAL_MAX) return; myc_i = pal_n++; pal_pair_from_hue(myc_i, (myc_i * 137) % 360); click_play(); screen_my_colours(NULL); }
static void myc_remove(lv_event_t *e) { if (pal_n <= 2 || myc_i == 0) return; memmove(pal_c[myc_i], pal_c[myc_i + 1], (size_t)(pal_n - myc_i - 1) * sizeof pal_c[0]); pal_n--; if (myc_i >= pal_n) myc_i = pal_n - 1; click_play(); screen_my_colours(NULL); }
static void myc_done(lv_event_t *e) { pal_save(); screen_palettes(NULL); }
static lv_obj_t *small_round(lv_obj_t *s, const char *t, lv_event_cb_t cb, intptr_t arg, int cx, int cy, int r) {
    lv_obj_t *b = lv_button_create(s);
    lv_obj_set_size(b, 2 * r, 2 * r); lv_obj_set_pos(b, cx - r, cy - r);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_bg_color(b, QUIET, 0); lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, (void *)arg);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, t); lv_obj_set_style_text_color(l, LIGHT, 0);
    if (r >= 36) { lv_obj_set_width(l, 2 * r - 12); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); }
    lv_obj_center(l);
    return b;
}
/* What does its one thing where it stands, on a page of its own making: a sign with its name under it. x, y: its middle. The web app's is act() in js/circle.js */
static lv_obj_t *act_sign(lv_obj_t *s, const char *label, sign_icon icon, lv_event_cb_t cb, float x, float y, float size) {
    const sign_what w = { .label = label, .caps = set_caps != 0, .icon = icon, .size = size }; lv_obj_t *b = sign_make(s, &w, x, y, LIGHT, NAVY, false); lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL); return b;
}
/*A small Back at the upper left, where a screen has none */
#define ARC_REST_K 0.78f                                    /* round buttons resting on the bottom arc: this part of their usual size */
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb) {   /* No small round Back anywhere; Back is an arc */
    lv_obj_t *b = arc_make(s, cb, false); lv_obj_update_layout(s);   /* their sizes are read below */
    uint32_t n = lv_obj_get_child_count(s);
    for (uint32_t i = 0; i < n; i++) {                      /* round buttons at the bottom move up to rest on the arc */
        lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (o == b || !lv_obj_has_flag(o, ROUND_RESTS)) continue;
        lv_anim_t *drop = lv_anim_get(o, drop_y_cb);         /* where it was dropping to */
        int r0 = lv_obj_get_width(o) / 2, x = lv_obj_get_x_aligned(o), y = drop ? (int)drop->end_value : lv_obj_get_y_aligned(o);
        lv_anim_delete(o, drop_y_cb);
        int r = (int)lrintf(r0 * ARC_REST_K);                /* smaller, so the words above keep their room */
        float off = (x + r0 - LCD_R) * ARC_REST_K, ay = DOME_TOP + DOME_R, d = DOME_R + r + RB_GAP;
        lv_obj_set_size(o, 2 * r, 2 * r); lv_obj_set_x(o, (int)lrintf(LCD_R + off - r)); y += r0 - r;
        lv_obj_t *l = lv_obj_get_child(o, 0);
        if (l && lv_obj_check_type(l, &lv_label_class)) { round_words(l, r - 1); lv_obj_center(l); }
        int cy = (int)lrintf(ay - sqrtf(LV_MAX(0.0f, d * d - off * off)));
        int top = LV_MIN(y, cy - r);
        if (top < 0) top = y;
        lv_obj_set_y(o, top); drop_in(o, top, off > 0 ? 140 : 0);
    }
    return b;
}
/* ---------------- the color globe ----------------
   My colors > the big color. The page has the color that is his, the one in the ring in the
   globe's middle, so the page and all on it change with every turn. A finger turns the globe, which glides on; a tap brings the color under it to the middle; the slider at the right edge goes
   inward, to gray. globe.c draws it. On a board with two cores each picture goes straight to the glass, drawn by both; else LVGL draws the page again. */
static struct { lv_obj_t *scr, *o; lv_timer_t *t; globe_at at, from, to; uint32_t page[2], last, t0, h_t[5]; float x, y, x0, y0, far, vx, vy, h_x[5], h_y[5]; int h_n, how; bool goes, dirty; globe_view v; const uint16_t *sheen; uint16_t *arc; } gl;   /* page: My colors' own pair; how: what the finger does; h: where it was in the last moments; vx, vy: the glide, radii a second; goes: on its way to a place that was tapped; arc: the bottom arc, ready to be laid over a picture */
enum { GL_FREE, GL_SPIN, GL_SLIDE };
#define GL_ARC_Y (STY_DOME_TOP - 2)
static void screen_my_colours(lv_event_t *e); static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e);
static void globe_back(lv_event_t *e);
static bool gl_straight(void) { return board_has(HAS_TWO_CORES | HAS_OUTSIDE) && !arr.timer; }
static void gl_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* the whole page, past LVGL; both cores at once: only reads gl */
    const uint16_t own = lv_color_to_u16(NAVY); uint16_t *p = px; for (int y = y1; y <= y2; y++, p += stride) for (int x = x1; x <= x2; x++) p[x - x1] = gl.sheen ? gl.sheen[y * SHEEN_W + x % SHEEN_W] : own;
    dome_lay(px, stride, x1, y1, x2, y2); globe_rows(&gl.v, px, stride, x1, y1, x2, y2); const float R = DOME_R, cy = STY_DOME_TOP + DOME_R;
    for (int y = LV_MAX(y1, GL_ARC_Y); y <= y2; y++) {
        const float Y = y + .5f - cy, w2 = R * R - Y * Y; if (w2 <= 0) continue; const float w = sqrtf(w2); const int a = LV_MAX(x1, (int)ceilf(LCD_R - w)), b = LV_MIN(x2, (int)floorf(LCD_R + w) - 1); if (a > b) continue;
        memcpy(px + (y - y1) * stride + a - x1, gl.arc + (y - GL_ARC_Y) * FILM_W + a, 2 * (size_t)(b - a + 1));
    }
}
static void gl_view(void) { globe_look(&gl.v, &gl.at, lv_color_to_u32(NAVY) & 0xFFFFFF, lv_color_to_u32(LIGHT) & 0xFFFFFF, flat ? 0 : set_dome); }
static void gl_draw(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int stride = l->draw_buf->header.stride / 2;
    globe_rows(&gl.v, (uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * stride + (c->x1 - b->x1), stride, c->x1, c->y1, c->x2, c->y2);
}
static void gl_show(void) {                                  /* the page as it is now */
    gl.dirty = false; lv_obj_t *const s = gl.scr; const bool straight = gl_straight(); lv_display_t *const d = lv_obj_get_display(s); gl_view(); if (straight) lv_display_enable_invalidation(d, false);   /* LVGL knows the new colours too, for whatever it draws next */
    page_face(s); lv_obj_set_style_text_color(s, LIGHT, 0); const arc_to a = arc_leads(globe_back, NAVY);
    if (arc.scr == s && arc.o && !lv_color_eq(a.bg, arc.to.bg)) { arc.to = a; dome_colours(arc.o, &arc.to); arc_place_words(); heap_caps_free(gl.arc); gl.arc = NULL; }   /* in his color it wouldn't show: its pair turns round */
    if (straight) lv_display_enable_invalidation(d, true); else { lv_obj_invalidate(s); return; }
    const int rows = 2 * LCD_R - GL_ARC_Y; if (!gl.arc) { gl.arc = heap_caps_malloc(2 * FILM_W * rows, OUTSIDE_MEM); if (!gl.arc) { lv_obj_invalidate(s); return; } lv_obj_update_layout(s); rows_of(s, gl.arc - GL_ARC_Y * FILM_W, GL_ARC_Y, rows); }
    gl.sheen = flat ? NULL : (const uint16_t *)((const lv_image_dsc_t *)sheen_tile())->data; display_paint(gl_paint);
}
static void gl_new(void) {                                   /* another place: its color is his, and the writing on it goes with it */
    const uint32_t c = globe_color(&gl.at), ink = dome_ink(c); if (c == scr_bg && ink == scr_ink) { gl.dirty = true; return; }
    pal_c[myc_i][set_light] = scr_bg = c; pal_c[myc_i][!set_light] = scr_ink = ink; gl.dirty = true;
}
static void gl_turn(float dx, float dy) { const float R = globe_size(&gl.at); gl.at.lon -= dx / R / LV_MAX(.35f, cosf(gl.at.lat)); gl.at.lat = LV_CLAMP(-1.5708f, gl.at.lat + dy / R, 1.5708f); gl_new(); }
static void gl_slide(float x, float y) { gl.at.vivid = LV_CLAMP(0.0f, (STY_GLOBE_SLIDE_TO - atan2f(y, x) * 57.29578f) / (STY_GLOBE_SLIDE_TO - STY_GLOBE_SLIDE_FROM) * 1.05f - .025f, 1.0f); gl_new(); }   /* a little past either end still counts as the end */
static int gl_there(float x, float y) { return hypotf(x, y) > STY_GLOBE_SLIDE_NEAR && fabsf(atan2f(y, x) * 57.29578f) < STY_GLOBE_SLIDE_REACH ? GL_SLIDE : hypotf(x - STY_GLOBE_X, y - STY_GLOBE_Y) <= STY_GLOBE_R ? GL_SPIN : GL_FREE; }
static void gl_hit(lv_event_t *e) { lv_hit_test_info_t *q = lv_event_get_param(e); q->res = gl_there(q->point->x / LCD_F - 1, q->point->y / LCD_F - 1) != GL_FREE; }   /* beside the two a drag is the page's: up is Back */
static void gl_finger(lv_event_t *e) {
    const lv_event_code_t code = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in || !gl.scr) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = p.x / LCD_F - 1, y = p.y / LCD_F - 1; const uint32_t now = lv_tick_get();
    if (code == LV_EVENT_PRESSED) { gl.vx = gl.vy = 0; gl.goes = false; gl.how = fm.on ? GL_FREE : gl_there(x, y); gl.x = gl.x0 = x; gl.y = gl.y0 = y; gl.far = 0; gl.h_n = 0; if (gl.how == GL_SLIDE) gl_slide(x, y); }
    if (gl.how == GL_FREE) return;
    if (code == LV_EVENT_PRESSED || code == LV_EVENT_PRESSING) {
        if (gl.h_n == 5) { memmove(gl.h_x, gl.h_x + 1, sizeof gl.h_x - sizeof(float)); memmove(gl.h_y, gl.h_y + 1, sizeof gl.h_y - sizeof(float)); memmove(gl.h_t, gl.h_t + 1, sizeof gl.h_t - sizeof(uint32_t)); gl.h_n--; }
        if (!gl.h_n || x != gl.h_x[gl.h_n - 1] || y != gl.h_y[gl.h_n - 1]) { gl.h_x[gl.h_n] = x; gl.h_y[gl.h_n] = y; gl.h_t[gl.h_n++] = now; }
        if (code == LV_EVENT_PRESSED) return;
        if (gl.how == GL_SLIDE) { if (x != gl.x || y != gl.y) { gl.x = x; gl.y = y; gl_slide(x, y); } return; }
        gl.far = LV_MAX(gl.far, hypotf(x - gl.x0, y - gl.y0)); if (gl.far < STY_GLOBE_TAP || (x == gl.x && y == gl.y)) return;
        gl_turn(x - gl.x, y - gl.y); gl.x = x; gl.y = y; return;
    }
    const int how = gl.how; gl.how = GL_FREE; if (how != GL_SPIN || code != LV_EVENT_RELEASED) return;
    if (gl.far < STY_GLOBE_TAP) { if (globe_under(&gl.at, x, y, &gl.to)) { gl.from = gl.at; gl.t0 = now; gl.goes = true; } return; }
    int a = 0; while (a < gl.h_n - 1 && now - gl.h_t[a] > 100) a++;
    const float s = (now - gl.h_t[a]) / 1000.0f; if (a >= gl.h_n - 1 || s < .01f || now - gl.h_t[gl.h_n - 1] > 80) return;
    gl.vx = LV_CLAMP(-STY_GLOBE_FASTEST, (gl.h_x[gl.h_n - 1] - gl.h_x[a]) / s, STY_GLOBE_FASTEST); gl.vy = LV_CLAMP(-STY_GLOBE_FASTEST, (gl.h_y[gl.h_n - 1] - gl.h_y[a]) / s, STY_GLOBE_FASTEST);   /* it glides on, as a globe does */
}
static void gl_tick(lv_timer_t *t) {
    const float dt = LV_CLAMP(1u, lv_tick_elaps(gl.last), 50u) / 1000.0f; gl.last = lv_tick_get(); if (!gl.scr || lv_screen_active() != gl.scr || fm.on) return;
    if (gl.how == GL_FREE && (gl.vx != 0 || gl.vy != 0 || gl.goes)) for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) if (lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED) { gl.vx = gl.vy = 0; gl.goes = false; }   /* a finger anywhere stops it */
    if (gl.goes) { const float u = LV_MIN(1.0f, lv_tick_elaps(gl.t0) / (float)STY_GLOBE_TURN_MS), k = ease_soft(u); gl.at.lon = mixf(gl.from.lon, gl.to.lon, k); gl.at.lat = mixf(gl.from.lat, gl.to.lat, k); if (u >= 1) gl.goes = false; gl_new(); lv_display_trigger_activity(NULL); }
    else if (gl.vx != 0 || gl.vy != 0) {
        gl_turn(gl.vx * dt, gl.vy * dt); gl.vx *= expf(-STY_GLOBE_DRAG * dt); gl.vy *= expf(-2 * STY_GLOBE_DRAG * dt); lv_display_trigger_activity(NULL);
        if (hypotf(gl.vx, gl.vy) < STY_GLOBE_STILL || (fabsf(gl.at.lat) > 1.57f && fabsf(gl.vx) < STY_GLOBE_STILL)) gl.vx = gl.vy = 0;
    }
    if (gl.dirty) gl_show();
}
static void gl_gone(lv_event_t *e) { if (lv_event_get_target(e) != gl.scr) return; if (gl.t) lv_timer_delete(gl.t); heap_caps_free(gl.arc); gl.t = NULL; gl.arc = NULL; gl.scr = gl.o = NULL; }
static void globe_back(lv_event_t *e) { gl.vx = gl.vy = 0; gl.goes = false; scr_bg = gl.page[0]; scr_ink = gl.page[1]; pal_end(); screen_my_colours(NULL); }   /* the screens that had this colour of the palette have the new one */
static void screen_globe(lv_event_t *e) {
    if (gl.t) lv_timer_delete(gl.t); heap_caps_free(gl.arc); memset(&gl, 0, offsetof(__typeof__(gl), v)); gl.arc = NULL; gl.sheen = NULL;
    pal_begin(); gl.page[0] = lv_color_to_u32(NAVY) & 0xFFFFFF; gl.page[1] = lv_color_to_u32(LIGHT) & 0xFFFFFF; scr_bg = PAL(myc_i, 0); scr_ink = PAL(myc_i, 1); globe_find(scr_bg, &gl.at); gl_view();
    lv_obj_t *s = gl.scr = new_screen(), *o = gl.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_add_event_cb(o, gl_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, gl_hit, LV_EVENT_HIT_TEST, NULL); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, gl_finger, when[i], NULL);
    lv_obj_add_event_cb(s, gl_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);   /* no room for his eyes beside the globe */
    add_back(s, globe_back); gl.last = lv_tick_get(); gl.t = lv_timer_create(gl_tick, 16, NULL); show(s);
}
static void myc_open(lv_event_t *e) { if (myc_far < 10) screen_globe(e); }   /* a swipe on it goes to the next colour */
static void screen_my_colours(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    myc_lab = text(s, "", &lv_font_montserrat_14, 236); lv_obj_set_style_text_color(myc_lab, SOFT, 0); lv_obj_align(myc_lab, LV_ALIGN_CENTER, 0, STY_PDOT_WORDS_Y);
    myc_big = act_base(s, STY_PDOT_BIG_R, myc_open, LV_EVENT_CLICKED, false); ball_make(myc_big, 0); lv_obj_align(myc_big, LV_ALIGN_CENTER, 0, STY_PDOT_BIG_Y); for (int i = 0; i < 2; i++) lv_obj_add_event_cb(myc_big, myc_touch, i ? LV_EVENT_RELEASED : LV_EVENT_PRESSED, NULL);   /* the big one opens the globe */
    myc_big_l = lv_label_create(myc_big); lv_label_set_text(myc_big_l, "Aa");
    lv_obj_set_style_text_font(myc_big_l, &lv_font_montserrat_28, 0); lv_obj_center(myc_big_l);
    myc_dots = lv_obj_create(s); lv_obj_remove_style_all(myc_dots); lv_obj_set_size(myc_dots, 240, 2 * (int)STY_PDOT_ON + 4); lv_obj_align(myc_dots, LV_ALIGN_CENTER, 0, STY_PDOT_Y); lv_obj_remove_flag(myc_dots, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(myc_dots, myc_dots_draw, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(s, myc_touch, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(s, myc_touch, LV_EVENT_RELEASED, NULL);
    act_sign(s, "Add", SIGN_ADD, myc_add, LCD_R - STY_PDOT_BUTTONS_X, LCD_R + STY_PDOT_BUTTONS_Y, 0); act_sign(s, "Take away", SIGN_TAKE, myc_remove, LCD_R + STY_PDOT_BUTTONS_X, LCD_R + STY_PDOT_BUTTONS_Y, 0);
    add_back(s, myc_done);                                  /* the colors stay as you left them */
    myc_paint();
    show(s);
}
static void mine_open(lv_event_t *e) { myc_i = 0; screen_my_colours(NULL); }
static void screen_shading(lv_event_t *e); static void screen_advanced(lv_event_t *e);

/* The games (Game, Sing) and the iPod have no bottom arc: they need the whole glass, and a long press leaves them, one screen back
. shared/menu.js bottom_arc.no_back lists them, and has the pop-up's words. */
static void game_popup(lv_obj_t *s) {
    lv_obj_t *c = lv_obj_create(s);
    lv_obj_remove_style_all(c);
    lv_obj_set_size(c, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(c, LIGHT, 0); lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);   /* the screen's pair inverted */
    lv_obj_set_style_radius(c, POPUP_R, 0); lv_obj_set_style_pad_hor(c, POPUP_PAD_X, 0); lv_obj_set_style_pad_ver(c, POPUP_PAD_Y, 0);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *l = lv_label_create(c); lv_label_set_text(l, MENU_GAME_POPUP);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0); lv_obj_set_style_text_color(l, NAVY, 0);
    lv_obj_align(c, LV_ALIGN_CENTER, 0, POPUP_Y);
    lv_obj_fade_out(c, POPUP_FADE_MS, POPUP_SHOWS_MS); lv_obj_delete_delayed(c, POPUP_SHOWS_MS + POPUP_FADE_MS + 100);
}
static void game_exit(void) {                              /* back to Extras; the finger still down presses nothing there */
    lv_indev_t *in = lv_indev_active(); if (in) lv_indev_wait_release(in);
    screen_set_extras(NULL);
}
/* ---------------- Extras > Game: marbles in a bowl ----------------
   The round screen is a bowl of marbles in the palette's colours, falling at real gravity (1 g at this screen's
   7.9 px a millimetre). Drag a finger through them to push them; flick to throw them. Tap empty space for a new
   marble there, tap a marble to take it away. A long press, the finger still, goes back to Extras.
   Steady since 1.1.398: the marbles follow the real clock, where they had
   counted every frame as a sixtieth of a second however long it took; a slow touch no longer bounces, so a pile stops
   trembling; and a pile at rest stands still until something touches it. */
/* The numbers of all three, GM_, SG_, POD_ and POPUP_, are shared/styles.js game, sing, click_wheel and popup, their words shared/menu.js, for the web app too */
#define GM_MAX GM_MOST
typedef struct { lv_obj_t *o; float x, y, vx, vy, r, ax, ay; int px, py; bool touch; bool lay; } gm_ball;   /* ax, ay: where it was when the rest was last looked at; px, py: where it is drawn */
static uint32_t gm_last, gm_rest_t; static bool gm_rest;   /* the pile at rest: nothing moves until a touch */
static void gm_wake(void) { gm_rest = false; gm_rest_t = lv_tick_get(); }
static EXT_RAM_BSS_ATTR gm_ball gm[GM_MAX]; static int gm_n; static lv_timer_t *gm_timer; static lv_obj_t *gm_scr;
static void screen_set_extras(lv_event_t *e);
static bool gm_down; static lv_point_t gm_p, gm_prev, gm_p0; static int64_t gm_t0; static int gm_moved;
static void gm_stop(void) { if (gm_timer) { lv_timer_delete(gm_timer); gm_timer = NULL; } }
static void gm_gone(lv_event_t *e) { if (lv_event_get_target(e) == gm_scr) { gm_stop(); gm_n = 0; gm_scr = NULL; } }
static void gm_remove(int i);
static void gm_add(float x, float y) {
    if (!gm_scr) return;
    if (gm_n >= GM_MAX) gm_remove(0);                       /* Always room for one more; the oldest goes */
    static const uint8_t rs[6] = GM_SIZES;
    gm_ball *b = &gm[gm_n];
    b->r = rs[gm_n % 6]; b->x = x; b->y = y; b->vx = 0; b->vy = 0; b->ax = b->ay = -999; b->px = b->py = -999; gm_wake();
    b->o = lv_obj_create(gm_scr);
    lv_obj_remove_style_all(b->o);
    lv_obj_set_size(b->o, (int)(2 * b->r), (int)(2 * b->r));
    lv_obj_set_style_radius(b->o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(b->o, LV_OPA_COVER, 0);
    static uint8_t next; uint32_t c; do { c = PAL(next / 2 % pal_n, next % 2); next = (next + 1) % (2 * pal_n); } while (colour_dist(c, scr_bg ? scr_bg : PAL(0, 1)) < STY_COLOUR_SAME);   /* the palette's looks and their inverses in turn, as on every screen, but the page's own */
    lv_obj_set_style_bg_color(b->o, lv_color_hex(c), 0);
    lv_obj_set_style_bg_grad_color(b->o, lv_color_darken(lv_color_hex(c), 50), 0);   /* a little roundness */
    lv_obj_set_style_bg_grad_dir(b->o, flat ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0); ball_make(b->o, 0);
    lv_obj_remove_flag(b->o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    gm_n++;
}
static void gm_remove(int i) {
    lv_obj_delete(gm[i].o);
    memmove(&gm[i], &gm[i + 1], (size_t)(gm_n - i - 1) * sizeof gm[0]); gm_n--; gm_wake();
}
static float gm_e0 = NAN;
static void gm_tick(lv_timer_t *t) {
    uint32_t ms = lv_tick_elaps(gm_last); gm_last = lv_tick_get(); ms = LV_CLAMP(4, ms, 50);
    if (gm_rest) { gm_prev = gm_p; return; }
    const int subs = (int)LV_MAX(16, ms);                   /* as on the menus: a thousandth of a second a step, or less */
    const bool ever = set_elastic >= 10;                    /* Interaction's Fall time and Elasticity, as on the menus */
    const float g = mo_gravity(), e1 = mo_bounce(), dt = ms / 1000.0f / subs, slow = 2.5f * g * dt + sqrtf(2 * g * STY_MO_REST_HOP * LCD_R);   /* slower than this, a touch is a rest and does not bounce */
    const float roll = ever ? 1 : expf(-mo_rest_drag(0) * dt);
    for (int i = 0; i < gm_n; i++) gm[i].lay = false;
    float fvx = 0, fvy = 0;
    if (gm_down) { fvx = (gm_p.x - gm_prev.x) * 1000.0f / ms; fvy = (gm_p.y - gm_prev.y) * 1000.0f / ms; }   /* the finger's speed */
    for (int sub = 0; sub < subs; sub++) {
        float fx = gm_prev.x + (gm_p.x - gm_prev.x) * (sub + 1) / (float)subs, fy = gm_prev.y + (gm_p.y - gm_prev.y) * (sub + 1) / (float)subs;
        for (int i = 0; i < gm_n; i++) {
            gm_ball *b = &gm[i];
            if (b->touch) { b->vx *= roll; b->vy *= roll; b->touch = false; }
            b->x += b->vx * dt; b->y += (b->vy + g * dt / 2) * dt; b->vy += g * dt;
            float dx = b->x - LCD_R, dy = b->y - LCD_R, d2 = dx * dx + dy * dy, lim = LCD_R - GM_RIM - b->r;
            if (d2 > lim * lim) {
                float d = sqrtf(d2), nx = dx / d, ny = dy / d, vn = b->vx * nx + b->vy * ny;
                b->x = LCD_R + nx * lim; b->y = LCD_R + ny * lim; bool rest = vn <= slow; b->touch = rest; b->lay |= rest;
                if (vn > 0) { float e = rest && !ever ? 0 : e1; b->vx -= (1 + e) * vn * nx; b->vy -= (1 + e) * vn * ny; }
            }
            if (gm_down && gm_moved) {                    /* the finger is a round pusher */
                float px = b->x - fx, py = b->y - fy, p2 = px * px + py * py, m = b->r + GM_FINGER;
                if (p2 < m * m && p2 > 0.0001f) {
                    float pd = sqrtf(p2), nx = px / pd, ny = py / pd;
                    b->x = fx + nx * m; b->y = fy + ny * m;
                    float rv = (b->vx - fvx) * nx + (b->vy - fvy) * ny;
                    if (rv < 0) { b->vx -= GM_PUSH * rv * nx; b->vy -= GM_PUSH * rv * ny; }
                }
            }
        }
        for (int i = 0; i < gm_n; i++) for (int j = i + 1; j < gm_n; j++) {
            gm_ball *a = &gm[i], *c = &gm[j];
            float dx = c->x - a->x, dy = c->y - a->y, d2 = dx * dx + dy * dy, m = a->r + c->r + 1;
            if (d2 >= m * m) continue;
            float d = LV_MAX(sqrtf(d2), 0.001f), nx = dx / d, ny = dy / d, ma = a->r * a->r, mc = c->r * c->r, tot = ma + mc;
            float ov = LV_MAX(0.0f, m - d - 0.3f) * 0.8f;   /* a hair of overlap is left, and the rest let out softly: no trembling */
            a->x -= nx * ov * mc / tot; a->y -= ny * ov * mc / tot; c->x += nx * ov * ma / tot; c->y += ny * ov * ma / tot;
            float rv = (c->vx - a->vx) * nx + (c->vy - a->vy) * ny; bool rest = -rv <= slow; if (rest) a->touch = c->touch = a->lay = c->lay = true;
            if (rv < 0) { float e = rest && !ever ? 0 : e1, jj = -(1 + e) * rv / (1 / ma + 1 / mc); a->vx -= jj * nx / ma; a->vy -= jj * ny / ma; c->vx += jj * nx / mc; c->vy += jj * ny / mc; }
        }
    }
    gm_prev = gm_p;
    if (ever) {
        static int was; bool hold = gm_down || was != gm_n; was = gm_n; float ke = 0, pe = 0;
        for (int i = 0; i < gm_n; i++) { gm_ball *b = &gm[i]; float m = b->r * b->r / 2000; ke += m * (b->vx * b->vx + b->vy * b->vy) / 2; pe -= m * g * b->y; }
        float f = mo_keep(ke, pe, &gm_e0, hold); if (f != 1) for (int i = 0; i < gm_n; i++) { gm[i].vx *= f; gm[i].vy *= f; }
    }
    for (int i = 0; i < gm_n; i++) {                        /* drawn in a new place only when it has really moved, never back and forth between two */
        gm_ball *b = &gm[i]; float nx = b->x - b->r, ny = b->y - b->r;
        if (fabsf(nx - b->px) > 0.75f || fabsf(ny - b->py) > 0.75f) { b->px = (int)lrintf(nx); b->py = (int)lrintf(ny); lv_obj_set_pos(b->o, b->px, b->py); }
    }
    if (lv_tick_elaps(gm_rest_t) >= GM_LOOK_MS) {                  /* nobody moved 2 px in a quarter of a second, no finger: at rest */
        bool still = !gm_down;
        for (int i = 0; i < gm_n; i++) { gm_ball *b = &gm[i]; if (fabsf(b->x - b->ax) + fabsf(b->y - b->ay) > GM_STILL_PX || !b->lay) still = false; b->ax = b->x; b->ay = b->y; }
        gm_rest_t = lv_tick_get();
        if (still) { gm_rest = true; for (int i = 0; i < gm_n; i++) gm[i].vx = gm[i].vy = 0; }
    }
}
static void gm_play(lv_timer_t *t) { bool lay = gm_rest; gm_tick(t); if (!lay) draw_now(); }   /* one step, one frame, as mm_play */
static void gm_touch(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p);
    if (c == LV_EVENT_LONG_PRESSED) { if (!gm_moved) { gm_down = false; gm_stop(); game_exit(); } return; }   /* a finger pushing marbles never leaves */
    if (c == LV_EVENT_PRESSED) { gm_down = true; gm_p = gm_prev = gm_p0 = p; gm_moved = 0; gm_t0 = esp_timer_get_time(); return; }
    if (c == LV_EVENT_PRESSING) { gm_p = p; if (LV_ABS(p.x - gm_p0.x) + LV_ABS(p.y - gm_p0.y) > 10) { gm_moved = 1; gm_wake(); } return; }
    if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) {
        gm_down = false;
        if (!gm_moved && esp_timer_get_time() - gm_t0 < 400000) {   /* a tap: take away the marble under it, or add one */
            for (int i = gm_n - 1; i >= 0; i--) {
                float dx = p.x - gm[i].x, dy = p.y - gm[i].y;
                if (dx * dx + dy * dy < gm[i].r * gm[i].r) { gm_remove(i); click_play(); return; }
            }
            gm_add(p.x, p.y); click_play();
        }
    }
}
static void screen_game(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    gm_stop(); gm_n = 0; gm_scr = s; gm_down = false; gm_last = lv_tick_get(); gm_wake();
    no_back(s, "game");
    lv_obj_add_event_cb(s, gm_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE);
    for (int k = 0; k < 5; k++) lv_obj_add_event_cb(s, gm_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST, LV_EVENT_LONG_PRESSED }[k], NULL);
    for (int k = 0; k < GM_START; k++) { gm_add(LCD_R - 80 + (k * 47) % 160, -40.0f - k * 30); gm[k].vx = (float)((k * 53) % 7 - 3) * 120; }
    game_popup(s);
    display_motion(MOTION_GAME);
    gm_timer = lv_timer_create(gm_play, 16, NULL);
    show(s);
}
/* ---------------- Sing: the microphone game ----------------
   Hum or sing to fly your marble: a higher note lifts it, a lower one lets it down, and with no sound it sinks.
   Gates slide in from the right; float through their gaps. Each gap passed is a point; touching a gate starts the
   count again. The little marbles behind are blown about by how loud you are. The note range follows your voice:
   its middle is the average of your notes over the last few seconds, and the screen spans about an octave.
   A long press goes back to Extras. */
static lv_obj_t *sg_scr, *sg_me, *sg_score, *sg_bar[SG_GATES][2], *sg_dust[SG_DUST];
static lv_timer_t *sg_timer;
static float sg_y, sg_vy, sg_mid, sg_gx[SG_GATES], sg_gy[SG_GATES], sg_dx[SG_DUST], sg_dy[SG_DUST], sg_dvx[SG_DUST], sg_dvy[SG_DUST];
static float sg_amp;                                       /* how loud, smoothed, 0..1 */
static float sg_want;                                      /* the height the voice asks for, smoothed: the pitch read from a voice trembles */
static bool sg_hit[SG_GATES], sg_passed[SG_GATES]; static int sg_points, sg_flash; static uint32_t sg_last;
#define SG_W SG_WIDE
static void sg_stop(void) { if (sg_timer) { lv_timer_delete(sg_timer); sg_timer = NULL; } mic_pitch_stop(); }
static void sg_gone(lv_event_t *e) { if (lv_event_get_target(e) == sg_scr) { sg_stop(); sg_scr = NULL; } }
static void sg_place_gate(int g) {
    float top = sg_gy[g] - SG_GAP / 2.0f, bot = sg_gy[g] + SG_GAP / 2.0f;
    lv_obj_set_pos(sg_bar[g][0], (int)sg_gx[g], -20); lv_obj_set_height(sg_bar[g][0], (int)top + 20);
    lv_obj_set_pos(sg_bar[g][1], (int)sg_gx[g], (int)bot); lv_obj_set_height(sg_bar[g][1], 2 * LCD_R + 20 - (int)bot);
}
static void sg_new_gate(int g, float x) {
    sg_gx[g] = x; sg_gy[g] = SG_GAP_Y0 + (float)lv_rand(0, SG_GAP_Y1 - SG_GAP_Y0); sg_hit[g] = sg_passed[g] = false;
    static uint8_t next; const uint32_t page = scr_bg ? scr_bg : PAL(0, 1); uint32_t c[2]; next = (next + 1) % pal_n; for (int k = 0; k < 2; k++) c[k] = PAL(next, k);
    const uint32_t bar = colour_dist(c[0], page) > colour_dist(c[1], page) ? c[0] : c[1];   /* each in the palette's next look, in that of its two colours that stands clear of the page */
    for (int k = 0; k < 2; k++) lv_obj_set_style_bg_color(sg_bar[g][k], lv_color_hex(bar), 0);
    sg_place_gate(g);
}
static void sg_tick(lv_timer_t *t) {
    uint32_t ms = lv_tick_elaps(sg_last); sg_last = lv_tick_get(); if (ms > 80) ms = 80;
    float dt = ms / 1000.0f;
    int hz = 0, loud = mic_pitch_now(&hz);
    float top = SG_EDGE, bottom = 2 * LCD_R - SG_EDGE;
    if (hz >= SG_HZ0 && hz <= SG_HZ1) {                         /* a note: the marble goes to its height, and the screen stays lit */
        lv_display_trigger_activity(NULL);
        float l = log2f((float)hz);
        sg_mid += (l - sg_mid) * 0.45f * dt;                  /* the range follows the voice, slowly */
        float want = LCD_R - (l - sg_mid) / 0.5f * (LCD_R - top);
        if (want < top) want = top;
        if (want > bottom) want = bottom;
        sg_want += (want - sg_want) * LV_MIN(1.0f, 9.0f * dt);
        sg_vy = (sg_want - sg_y) * 7.0f;
    } else { sg_vy += SG_SINK * dt; sg_want = sg_y; }                             /* silence: it sinks */
    if (sg_vy > 300) sg_vy = 300;
    sg_y += sg_vy * dt;
    if (sg_y < top) { sg_y = top; sg_vy = 0; }
    if (sg_y > bottom) { sg_y = bottom; sg_vy = 0; }
    lv_obj_set_pos(sg_me, SG_X - SG_R, (int)lrintf(sg_y) - SG_R);
    for (int g = 0; g < SG_GATES; g++) {                  /* gates slide left, about one every 2.5 s */
        sg_gx[g] -= SG_PACE * dt;
        if (sg_gx[g] < -SG_W - 10) {
            float far = 0; for (int h = 0; h < SG_GATES; h++) if (sg_gx[h] > far) far = sg_gx[h];
            sg_new_gate(g, far + SG_APART);
        }
        sg_place_gate(g);
        bool over = sg_gx[g] < SG_X + SG_R && sg_gx[g] + SG_W > SG_X - SG_R;
        if (over && !sg_hit[g] && (sg_y - SG_R < sg_gy[g] - SG_GAP / 2.0f || sg_y + SG_R > sg_gy[g] + SG_GAP / 2.0f)) {
            sg_hit[g] = true; sg_points = 0; sg_flash = 12;
        }
        if (!sg_passed[g] && !sg_hit[g] && sg_gx[g] + SG_W < SG_X - SG_R) { sg_passed[g] = true; sg_points++; click_play(); }
    }
    char b[16]; snprintf(b, sizeof b, "%d", sg_points); lv_label_set_text(sg_score, b);
    lv_obj_set_style_bg_color(sg_me, sg_flash > 0 && (sg_flash / 3) % 2 ? MUTED : LIGHT, 0);
    if (sg_flash > 0) sg_flash--;
    /* the little marbles lie at the bottom while it is quiet; your voice blows them up and about, the louder the higher
       and the bigger (they barely moved for a soft hum).
       The square root of the loudness, so that a soft hum shows too. */
    sg_amp += (sqrtf(LV_MIN(loud, 100) / 100.0f) - sg_amp) * LV_MIN(1.0f, 8.0f * dt);
    float blow = sg_amp < 0.12f ? 0 : sg_amp, keep = expf(-1.3f * dt); int dr = SG_DUST_R + (int)(blow * 6);
    for (int i = 0; i < SG_DUST; i++) {
        sg_dvy[i] += (SG_SINK - blow * 1100 * (sg_dy[i] / (2 * LCD_R)) * (0.4f + lv_rand(0, 100) / 100.0f)) * dt;   /* strongest near the bottom: the louder, the higher they float */
        sg_dvx[i] += blow * 1800 * ((float)lv_rand(0, 200) - 100) / 100.0f * dt;
        for (int k = 0; k < i; k++) {                       /* they lie beside each other, never on top */
            float dx = sg_dx[i] - sg_dx[k], dy = sg_dy[i] - sg_dy[k], d = sqrtf(dx * dx + dy * dy), over = 2 * dr + 2 - d;
            if (over <= 0) continue;
            if (d < 0.1f) { dx = 1; dy = 0; d = 1; }
            float p = over * 0.5f / d; sg_dx[i] += dx * p; sg_dy[i] += dy * p; sg_dx[k] -= dx * p; sg_dy[k] -= dy * p;
        }
        sg_dvx[i] *= keep; sg_dvy[i] *= keep;
        sg_dx[i] += sg_dvx[i] * dt; sg_dy[i] += sg_dvy[i] * dt;
        float dx = sg_dx[i] - LCD_R, dy = sg_dy[i] - LCD_R, d = sqrtf(dx * dx + dy * dy), lim = LCD_R - 6 - dr;
        if (d > lim) {
            float nx = dx / d, ny = dy / d, vn = sg_dvx[i] * nx + sg_dvy[i] * ny;
            sg_dx[i] = LCD_R + nx * lim; sg_dy[i] = LCD_R + ny * lim;
            if (vn > 0) { sg_dvx[i] -= 1.3f * vn * nx; sg_dvy[i] -= 1.3f * vn * ny; }
            if (!blow) { sg_dvx[i] *= 0.9f; sg_dvy[i] *= 0.9f; }
        }
    }
    for (int i = 0; i < SG_DUST; i++) {
        int x = (int)lrintf(sg_dx[i]) - dr, y = (int)lrintf(sg_dy[i]) - dr;
        if (!blow && LV_ABS(x - lv_obj_get_x(sg_dust[i])) < 2 && LV_ABS(y - lv_obj_get_y(sg_dust[i])) < 2) continue;   /* quiet: they lie still */
        lv_obj_set_size(sg_dust[i], 2 * dr, 2 * dr); lv_obj_set_pos(sg_dust[i], x, y);
    }
}
static void sg_play(lv_timer_t *t) { sg_tick(t); lv_refr_now(NULL); }
static void sing_close(lv_event_t *e) { sg_stop(); game_exit(); }
static void screen_sing(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    sg_stop(); sg_scr = s; no_back(s, "sing");
    lv_obj_add_event_cb(s, sg_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s, sing_close, LV_EVENT_LONG_PRESSED, NULL);
    for (int i = 0; i < SG_DUST; i++) {
        lv_obj_t *o = sg_dust[i] = lv_obj_create(s); lv_obj_remove_style_all(o);
        lv_obj_set_size(o, 2 * SG_DUST_R, 2 * SG_DUST_R); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, SG_DUST_OPA, 0);
        lv_obj_set_style_bg_color(o, lv_color_hex(PAL(i % pal_n, 0)), 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
        sg_dx[i] = 90 + (i * 61) % 180; sg_dy[i] = 90 + (i * 97) % 180; sg_dvx[i] = sg_dvy[i] = 0;
    }
    for (int g = 0; g < SG_GATES; g++) for (int k = 0; k < 2; k++) {
        lv_obj_t *o = sg_bar[g][k] = lv_obj_create(s); lv_obj_remove_style_all(o);
        lv_obj_set_width(o, SG_W); lv_obj_set_style_radius(o, SG_W / 2, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    }
    for (int g = 0; g < SG_GATES; g++) sg_new_gate(g, 2 * LCD_R + 40 + g * SG_APART);
    sg_me = lv_obj_create(s); lv_obj_remove_style_all(sg_me);
    lv_obj_set_size(sg_me, 2 * SG_R, 2 * SG_R); lv_obj_set_style_radius(sg_me, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(sg_me, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(sg_me, LIGHT, 0); lv_obj_remove_flag(sg_me, LV_OBJ_FLAG_CLICKABLE); ball_make(sg_me, 0);
    sg_y = sg_want = LCD_R; sg_vy = 0; sg_amp = 0; sg_mid = log2f(SG_MIDDLE_HZ); sg_points = 0; sg_flash = 0;
    sg_score = text(s, "0", &lv_font_montserrat_28, 100);
    lv_obj_set_style_text_color(sg_score, LIGHT, 0); lv_obj_align(sg_score, LV_ALIGN_TOP_MID, 0, 18); lv_obj_remove_flag(sg_score, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *h = text(s, MENU_SING_HOW, &lv_font_montserrat_16, 230);
    lv_obj_set_style_text_color(h, LIGHT, 0); lv_obj_align(h, LV_ALIGN_CENTER, 0, 70);
    lv_obj_remove_flag(h, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_fade_out(h, SG_WORDS_FADE_MS, SG_WORDS_MS);
    game_popup(s);
    mic_pitch_start(setting_mic() ? setting_mic() : 1);   /* it listens on its own, so the picture never waits for it */
    sg_last = lv_tick_get();
    display_motion(MOTION_SING);
    sg_timer = lv_timer_create(sg_play, 16, NULL);
    show(s);
}
static void screen_wheel(lv_event_t *e);
/* Settings, as marbles: six at most on a screen, so the settings come in groups. */
/* Sleep sounds are gone: the eyes sleep in silence. */
/* A picker's choice, the iOS-camera way: the chosen one in a grey circle, the others plain,
   in the screen's writing a little faded. The writing is the screen's own light, not white. */
static void pick_paint(lv_obj_t *b, bool on) {
    lv_obj_set_style_bg_opa(b, on ? STY_PICKER_ON_OPA : LV_OPA_TRANSP, 0);
    lv_obj_t *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_text_color(l, !on || lv_color_brightness(LIGHT) > lv_color_brightness(NAVY) ? LIGHT : NAVY, 0);   /* on the grey: the paler of the screen's two colours, as in a marble */
    lv_obj_set_style_text_opa(l, on ? LV_OPA_COVER : 217, 0);
}
/* Settings > Screensaver: 1.2.20's screen of wheels, on 1.1's keys and steps. Four rows, each
   its words on two lines at the left and a wheel of seconds; the wheels all in one column down the middle of the
   puck. Slide a wheel sideways, or tap a number beside the middle; 0 is off. Each saves as it stops.
   What each row does: set_sleep_s above, and sleep_check. */
#define SV_X (LCD_R + STY_ROWS_WHEEL_X)                     /* the wheels' middle; their words end at SV_LAB_END, from shared/styles.js wheel.rows */
#define SV_LAB_W 120                                        /* room for the words */
#define SV_LAB_END (LCD_R + STY_ROWS_WORDS_X)
#define SV_WORDS MENU_SAVER_WORDS                           /* the rows' words, from shared/menu.js */
static void sv_save(int i) {
    setting_save_int("dim_on", set_dim_on); setting_save_int("sleep_s", set_sleep_s);
    setting_save_int("dim_s", set_dim_s);
    setting_save_int("off_on", set_off_on); setting_save_int("off_s", set_off_s);
    setting_save_int("qr_on", set_qr_on); setting_save_int("qr_s", set_qr_s);
}
static void unit_word(lv_obj_t *s, int x, int y, const char *t) {   /* the word right of a wheel whose middle is at x, y */
    lv_obj_t *u = lv_label_create(s); lv_label_set_text(u, t); lv_obj_set_style_text_font(u, &lv_font_montserrat_14, 0); lv_obj_set_style_text_color(u, LIGHT, 0);
    lv_obj_set_style_text_opa(u, (lv_opa_t)(255 * STY_CAR_UNIT_INK), 0); lv_obj_align(u, LV_ALIGN_LEFT_MID, x + STY_CAR_WORDS_RIGHT, y - LCD_R);
}
static int *const sv_s[4] = { &set_sleep_s, &set_dim_s, &set_off_s, &set_qr_s }, *const sv_on[4] = { &set_dim_on, NULL, &set_off_on, &set_qr_on };   /* each row's seconds, and what 0 turns off */
static void sv_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d", secs_of(i)); }
static void sv_turned(void *ctx, int i, bool done) { const int k = (int)(intptr_t)ctx; *sv_s[k] = secs_of(i); if (done) { if (sv_on[k]) *sv_on[k] = *sv_s[k] > 0; sv_save(k); } }
/* One row of such a page: its words, its wheel and the unit after it. Screensaver and Interaction are made of these, and nothing else */
static lv_obj_t *wheel_at(lv_obj_t *s, int y, const char *words, const char *unit, const carousel *c, int at) {
    lv_obj_t *const w = carousel_make(s, SV_X, y, c, at); if (unit) unit_word(s, SV_X, y, unit);
    lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, words);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_14, 0); lv_obj_set_style_text_color(l, LIGHT, 0);
    lv_obj_set_width(l, SV_LAB_W); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_update_layout(l);
    lv_obj_set_pos(l, SV_LAB_END - SV_LAB_W, y - lv_obj_get_height(l) / 2);   /* just left of the wheel's side numbers */
    return w;
}
static lv_obj_t *wheel_row(lv_obj_t *s, int i, const char *words, const char *unit, const carousel *c, int at) { return wheel_at(s, LCD_R + STY_ROWS_FIRST_Y + STY_ROWS_STEP_Y * i, words, unit, c, at); }
static void sv_row(lv_obj_t *s, int i) { wheel_row(s, i, SV_WORDS[i], "seconds", &(carousel){ .n = SECS_N, .item = sv_item, .turned = sv_turned, .ctx = (void *)(intptr_t)i, .ink = LIGHT }, secs_at(*sv_s[i])); }
static void screen_set_saver(lv_event_t *e) {
    lv_obj_t *s = new_screen();
    menu_heading(s, menu_title("screensaver"), MENU_TITLE_Y);   /* Wanted: the title (the file has it) */
    if (!set_dim_on) set_sleep_s = 0;                       /* a step that is off shows 0 */
    if (!set_off_on) set_off_s = 0;
    for (int i = 0; i < 4; i++) sv_row(s, i);
    add_back(s, screen_advanced);   /* the dome at the bottom, as every 1.1 page */
    guide_here(GD_S_SCREEN_SET_SAVER); show_here(s, screen_set_saver); show(s);
}
static void screen_set_sound(lv_event_t *e) {
    static const menu_do does[] = { { "microphone", again_mic, 0 }, { "sound_test_puck", screen_sound_test, 0 }, { "setup_again", again_screen, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("sound", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); marble_menu(s, menu_title("sound"), it, n, NULL); show(s);
}
/* Settings > Colors > Shading: Screensaver's page with three rows. The page it stands on shows each change at once */
static void sh_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d", i * SHADE_STEP); }
/* The wheel goes first: it used to stand still at every number while the whole glass was shaded and drawn again. Now a number
   only says that the page is out of date; between two pictures of the wheel one band of the page follows, so all of it a quarter of a second after the last number. */
#define SH_ROWS 24
#define SH_BANDS (2 * LCD_R / SH_ROWS)
static struct { lv_obj_t *s; lv_timer_t *t; int left, at, ready, ground; } sh;   /* left: how many bands are out of date; ground: in how many of them the ground is too, and not only what is shaded, at the rim and on the arc; at: the next one; ready: how many rows dome.c has got ready for this */
static void sh_tick(lv_timer_t *t) {
    if (!sh.s || lv_screen_active() != sh.s || fm.on) return;   /* a move between screens needs the whole chip */
    if (sh.ready < 2 * LCD_R) { display_dome_keep(sh.ready, sh.ready + SH_ROWS / 2 - 1); sh.ready += SH_ROWS / 2; return; }
    if (!sh.left) return;
    lv_area_t a = { 0, sh.at * SH_ROWS, 2 * LCD_R - 1, (sh.at + 1) * SH_ROWS - 1 }; display_dome_rows(a.y1, a.y2, sh.left == 1);
    const float in = LCD_R * (1 - 2 * STY_EDGE), y = LV_MAX(LV_ABS(a.y1 - LCD_R), LV_ABS(a.y2 + 1 - LCD_R)); const int flat_w = sh.ground || a.y2 >= dome_top || y >= in ? 0 : (int)sqrtf(in * in - y * y);   /* half as wide as the flat middle of that band */
    if (flat_w) { a.x2 = LCD_R - flat_w; lv_obj_invalidate_area(sh.s, &a); a.x1 = LCD_R + flat_w - 1; a.x2 = 2 * LCD_R - 1; } lv_obj_invalidate_area(sh.s, &a);
    sh.at = (sh.at + 1) % SH_BANDS; sh.left--; if (sh.ground) sh.ground--;
}
static void sh_gone(lv_event_t *e) { if (lv_event_get_target(e) != sh.s) return; lv_timer_delete(sh.t); dome_drop(); memset(&sh, 0, sizeof sh); }
static void sh_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx, v = i * SHADE_STEP;
    if (set_shade[k] != v) {
        set_shade[k] = v; shade_on(); sh.left = SH_BANDS;
        if (k == 2 && sh.s) { sh.ground = SH_BANDS; lv_display_t *const d = lv_obj_get_display(sh.s); lv_display_enable_invalidation(d, false); page_face(sh.s); lv_display_enable_invalidation(d, true); }   /* the ground's new colours, which its bands take on one after another */
    }
    if (done) setting_save_int(SHADE_KEY[k], v);
}
static void way_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%s", MENU_SHADE_WAYS[i]); }
static void way_turned(void *ctx, int i, bool done) {
    if (set_curve != i) { set_curve = i; shade_on(); sh.left = sh.ground = SH_BANDS; if (sh.s && arc.scr == sh.s) lv_obj_invalidate(arc.o); } if (done) setting_save_int("shade_curve", i);
}
static void screen_shading(lv_event_t *e) {
    lv_obj_t *s = new_screen(); menu_heading(s, menu_title("shading"), MENU_TITLE_Y);
    const float y0 = STY_ROWS_FIRST_Y + .3f * STY_ROWS_STEP_Y; wheel_at(s, LCD_R + (int)(y0 + 3 * STY_ROWS_STEP_Y), MENU_SHADE_WAY, NULL, &(carousel){ .n = 3, .item = way_item, .turned = way_turned, .ink = LIGHT }, set_curve);
    for (int i = 0; i < 3; i++) wheel_at(s, LCD_R + (int)(y0 + STY_ROWS_STEP_Y * i), MENU_SHADE_WORDS[i], MENU_SHADE_UNIT, &(carousel){ .n = SHADE_MOST / SHADE_STEP + 1, .item = sh_item, .turned = sh_turned, .ctx = (void *)(intptr_t)i, .ink = LIGHT }, set_shade[i] / SHADE_STEP);
    if (sh.t) lv_timer_delete(sh.t); dome_drop(); memset(&sh, 0, sizeof sh); sh.s = s; sh.t = lv_timer_create(sh_tick, 16, NULL); lv_obj_add_event_cb(s, sh_gone, LV_EVENT_DELETE, NULL);
    add_back(s, screen_advanced); show_here(s, screen_shading); show(s);
}
static void screen_set_seed(lv_event_t *e);
/* Forget on restart, a toggle: on, a seed lives in memory only. Turning it on deletes the seed kept on the puck, so with one
   kept it asks first; every other change is at once. */
static bool forget_on(void) { return setting_int("forget", 0) != 0; }
static bool forget_asks(void) { return !forget_on() && puck_seed_exists(); }
static void forget_set(bool on) {
    bool ok = true;
    if (on) ok = !puck_seed_exists() || puck_seed_wipe(); else if (have_seed) ok = puck_seed_save(seed_words, seed_pass);
    if (!ok) { screen_note(MOOD_CARE, "Not changed", on ? "The kept seed could not be deleted from Jonemo." : "The seed could not be kept inside Jonemo.", screen_set_seed); return; }
    setting_save_int("forget", on); if (have_seed) seed_once = on;
}
static void forget_yes(lv_event_t *e) { forget_set(true); if (forget_on()) screen_set_seed(NULL); }
static void forget_flip(lv_event_t *e) {
    if (!forget_asks()) { forget_set(!forget_on()); return; }
    lv_obj_t *s = new_screen(), *c = body(s, BODY_MAIN);
    text(c, "Forget on restart?", &lv_font_montserrat_20, 240);
    text(c, "This deletes the seed kept on Jonemo. It works until Jonemo restarts or is unplugged. After that, your paper is the only copy.", &lv_font_montserrat_14, 236);
    round_main(s, "Turn on", forget_yes, LV_EVENT_CLICKED);
    add_back(s, screen_set_seed);
    show(s);
}
/* The pages to read, Phrase or seed? and Why it is safe, as in the web app (js/circle-pages.js, words in shared/reading.js): each part is a page, a swipe sideways or a tap at a side turns it, a dot for each stands under the name. */
static struct { const reading_page *all; int at[8], n, i; lv_obj_t *s, *pg, *side, *dots; float dx, from, to; int way; bool on; lv_point_t p0; uint32_t t0; } rg;
#define RG_DOTS_Y 54
static lv_obj_t *rg_page(int i) {
    const reading_page *p = &rg.all[rg.at[i]]; const int top = RG_DOTS_Y + 14, room = DOME_TOP - 10 - top;
    lv_obj_t *const aside = lv_obj_create(NULL), *o = lv_obj_create(aside); lv_obj_remove_style_all(o);   /* made off the glass: a text on it is cut into rows at once, where it doesn't stand yet */
    lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    static const lv_font_t *const f[][2] = { { &lv_font_montserrat_16, &lv_font_montserrat_14 }, { &lv_font_montserrat_16, &lv_font_montserrat_12 } };
    for (int k = 0; k < 2; k++) {
        lv_obj_clean(o); lv_obj_t *h = text(o, p->h, f[k][0], 236), *t = text(o, p->p, f[k][1], 292); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, top); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, top + 34); texts_even(o); lv_obj_update_layout(o);
        const int a = lv_obj_get_height(h), all = a + 8 + lv_obj_get_height(t); if (all > room && !k) continue;
        const int y = top + (int)(LV_MAX(0, room - all) * .42f); lv_obj_clean(o); h = text(o, p->h, f[k][0], 236); lv_obj_align(h, LV_ALIGN_TOP_MID, 0, y); texts_even(o); lv_obj_update_layout(o);   /* again where they come to stand: how wide a row may be is another there */
        t = text(o, p->p, f[k][1], 292); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, y + lv_obj_get_height(h) + 8); texts_even(o); lv_obj_update_layout(o);
        if (k || y + lv_obj_get_height(h) + 8 + lv_obj_get_height(t) <= top + room) break;
    }
    lv_obj_set_parent(o, rg.s); lv_obj_move_to_index(o, 0); lv_obj_delete(aside); return o;
}
static void rg_put(lv_obj_t *o, float d) {                  /* a page d turns from the front, on the drum of the web app's pages */
    if (!o) return; const float a = LV_CLAMP(-1.0f, d, 1.0f) * (float)M_PI / 2; lv_obj_set_style_translate_x(o, (int)lrintf(STY_READ_TURN * LCD_R * sinf(a)), 0); lv_obj_set_style_text_opa(o, (lv_opa_t)lrintf(255 * LV_MAX(0.0f, 1 - fabsf(d) * 1.6f)), 0);
}
static void rg_show(float dx) {
    if (rg.on && dx * rg.way < 0 && rg.side) { lv_obj_delete(rg.side); rg.side = NULL; }
    if (dx != 0) { const int way = dx < 0 ? 1 : -1, j = rg.i + way; if (!rg.side && j >= 0 && j < rg.n) { rg.side = rg_page(j); rg.way = -way; } }
    rg.dx = dx; rg_put(rg.pg, dx); if (rg.side) rg_put(rg.side, dx - rg.way); lv_obj_invalidate(rg.dots);
}
static void rg_land(void) {
    if (rg.to != 0 && rg.side) { lv_obj_delete(rg.pg); rg.pg = rg.side; rg.side = NULL; rg.i -= (int)rg.to; click_play(); } else if (rg.side) { lv_obj_delete(rg.side); rg.side = NULL; }
    rg.to = 0; rg_show(0); hv_again(rg.s);
}
static void rg_step(void *s, int32_t v) { rg_show(rg.from + (rg.to - rg.from) * v / 1000.0f); }
static void rg_landed(lv_anim_t *a) { rg_land(); }
static void rg_go(float to) {
    rg.from = rg.dx; rg.to = to; lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, rg.s); lv_anim_set_exec_cb(&a, rg_step); lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_READ_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_set_completed_cb(&a, rg_landed); lv_anim_start(&a);
}
static bool rg_has(int i) { return i >= 0 && i < rg.n; }
static void rg_touch(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const int dx = p.x - rg.p0.x, dy = p.y - rg.p0.y;
    if (c == LV_EVENT_PRESSED) { if (lv_anim_delete(rg.s, rg_step)) rg_land(); rg.p0 = p; rg.on = false; rg.t0 = lv_tick_get(); return; }
    if (c == LV_EVENT_PRESSING) {
        if (!rg.on) { if (LV_ABS(dx) < 9 || LV_ABS(dx) < LV_ABS(dy)) return; rg.on = true; }
        float t = dx / (LCD_R * 1.1f); if (!rg_has(rg.i - (t < 0 ? -1 : 1))) t *= .2f; rg_show(LV_CLAMP(-.98f, t, .98f)); return;
    }
    if (!rg.on) { if (c == LV_EVENT_RELEASED && LV_ABS(dy) < 9 && LV_ABS(p.x - LCD_R) > LCD_R * .44f && p.y < DOME_TOP) { const int to = p.x < LCD_R ? 1 : -1; if (rg_has(rg.i - to)) rg_go(to); } return; }
    rg.on = false; const int to = rg.dx < 0 ? -1 : 1; const float v = LV_ABS(dx) / (float)LV_MAX(16u, lv_tick_elaps(rg.t0)); rg_go(c == LV_EVENT_RELEASED && rg_has(rg.i - to) && (fabsf(rg.dx) > .35f || (v > .3f && fabsf(rg.dx) > .04f)) ? to : 0);
}
static void rg_dots(lv_event_t *e) {
    lv_area_t a; lv_obj_get_coords(rg.dots, &a); const float y = (a.y1 + a.y2) / 2.0f, x0 = (a.x1 + a.x2) / 2.0f - (rg.n - 1) / 2.0f * STY_READ_DOT_GAP; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE;
    for (int i = 0; i < rg.n; i++) {
        const float near_ = LV_MAX(0.0f, 1 - fabsf(i - (rg.i - rg.dx))), r = STY_READ_DOT_R + near_, x = x0 + i * STY_READ_DOT_GAP; d.bg_color = lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * (.3f + .7f * near_)));
        const lv_area_t o = { (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r) - 1, (int)lrintf(y + r) - 1 }; lv_draw_rect(lv_event_get_layer(e), &d, &o);
    }
}
static void screen_read(lv_event_t *e) {
    static const struct { const reading_page *all; int n; const char *name; } what[] = { { READING_PHRASE_OR_SEED, MENU_N(READING_PHRASE_OR_SEED), PAGE_PHRASE_OR_SEED }, { READING_WHY_SAFE, MENU_N(READING_WHY_SAFE), PAGE_WHY_SAFE } };
    const int k = menu_arg == 1; lv_obj_t *s = new_screen(); memset(&rg, 0, sizeof rg); rg.s = s; rg.all = what[k].all; for (int i = 0; i < what[k].n; i++) if (!rg.all[i].needs || board_has(rg.all[i].needs)) rg.at[rg.n++] = i;
    lv_obj_t *t = text(s, what[k].name, &lv_font_montserrat_14, 200); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 26);
    rg.dots = lv_obj_create(s); lv_obj_remove_style_all(rg.dots); lv_obj_set_size(rg.dots, (int)(rg.n * STY_READ_DOT_GAP), 12); lv_obj_align(rg.dots, LV_ALIGN_TOP_MID, 0, RG_DOTS_Y - 6); lv_obj_remove_flag(rg.dots, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(rg.dots, rg_dots, LV_EVENT_DRAW_MAIN, NULL);
    add_back(s, screen_set_seed); rg.pg = rg_page(0);
    static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(s, rg_touch, on[i], NULL);
    show(s);
}
static void screen_set_seed(lv_event_t *e) {
    static const menu_do does[] = { { "why_safe", screen_read, 1 }, { "phrase_or_seed", screen_read, 0 }, { "export_sd", screen_export, 0 }, { "delete_seed_now", screen_wipe, 0 }, { "erase_sd", screen_wipe, 1 },
                                    { "forget", forget_flip, 0, forget_on, forget_asks }, { "factory_reset", screen_wipe, 2 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("security", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); marble_menu(s, menu_title("security"), it, n, NULL); show(s);
}
static void screen_set_extras(lv_event_t *e);
static void home_logo(lv_obj_t *s, int cx, int cy);
static void screen_about(lv_event_t *e) {                   /* The version, under Extras > About */
    lv_obj_t *s = new_screen();
    home_logo(s, LCD_R, 60);
    lv_obj_t *t = text(s, "Jonemo", &lv_font_montserrat_28, 240); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 92);
    lv_obj_t *v = text(s, "Version " PUCK_VERSION, &lv_font_montserrat_20, 260); lv_obj_align(v, LV_ALIGN_TOP_MID, 0, 132);
    char w[100]; lv_obj_t *d = text(s, board_asks() ? board_about(w, sizeof w) : PUCK_BUILD[0] ? "Development build, with software updates over Wi-Fi" : "Final build, no Wi-Fi", &lv_font_montserrat_16, 250);
    lv_obj_set_style_text_color(d, SOFT, 0); lv_obj_align(d, LV_ALIGN_TOP_MID, 0, 166);
    /* No GitHub address on any screen for now */
    char b[320] = "Move some marbles, then look here for the frame times."; int o = 0;   /* how smooth the newest motion was, to read out to us */
    static const char *const kind[MOTION_KINDS] = { NULL, "Menus", "Game", "Sing" };
    for (int k = 1; k < MOTION_KINDS; k++) { frame_times m;
        if (display_motion_times(k, &m) && m.frame_us) o += snprintf(b + o, sizeof b - (size_t)o, "%s%s: %u fps, %u ms, slowest %u ms", o ? "\n" : "", kind[k],
                                                       (unsigned)(1000000 / m.frame_us), (unsigned)(m.frame_us + 500) / 1000, (unsigned)(m.worst_us + 500) / 1000); }
    if (crash_last()) o += snprintf(b + o, sizeof b - (size_t)o, "%s%s", o ? "\n" : "", crash_last());
#if CONFIG_PUCK_DEV_UPDATE
    if (net_fault() && o < (int)sizeof b) snprintf(b + o, sizeof b - (size_t)o, "%s%s", o ? "\n" : "", net_fault());
#endif
    display_motion(MOTION_OTHER);
    lv_obj_t *f = text(s, b, &lv_font_montserrat_14, 290); lv_obj_set_style_text_color(f, SOFT, 0); lv_obj_align(f, LV_ALIGN_TOP_MID, 0, 220);
    add_back(s, screen_set_extras); show_here(s, screen_about);
    show(s);
}
/* ---------------- the swap wheel ----------------
   Extras > Swap wheel. SAMPLES ONLY: no real coin moves, nothing is signed, and the first page and the button say so. swap.c has the rules and the
   picture of the wheel, shared/styles.js swap the numbers, shared/menu.js swap the words; the web app's js/circle-swap.js is the same. The wheels stay until it restarts. */
static EXT_RAM_BSS_ATTR swap_wheel swp_w[STY_TRAY_WHEELS_N]; static int swp_n, swp_i, swp_slot; static uint8_t swp_step = 3;   /* swp_i: the wheel that is open, swp_slot: the slot whose page is; swp_step: the amount set last */
typedef struct { float x, y, r; bool on, row, first; uint8_t n; int8_t slot; } swp_spot;
static struct {                                              /* the page of a wheel, while it is up. Lengths are in radii of the glass, from its middle */
    lv_obj_t *scr, *o, *top, *top_l; lv_timer_t *t; uint32_t last; swap_wheel *w;
    float big, nf, pos, look, glide, fade; int shift;         /* big: how many times its usual size; pos: how far the tray has turned, clicks; look: how far he looked round, radians; fade: the tray still has some of the colours the coins came from */
    bool spins; float p0, p1, at, T; bool shows; float shown; int clicks; int8_t coin[SWAP_SLOTS]; uint8_t step[SWAP_SLOTS];   /* a spin; then what landed, as it comes apart */
    int how, held, hover; bool all, moved; float hx, hy, hr, hold, x0, y0, a0, h_a[6]; uint32_t h_t[6], t0; int h_n; int slot, on; bool ring, map;   /* the finger */
    float seat[SWAP_PEOPLE][3]; swp_spot spot[SWAP_PEOPLE]; uint16_t c[SWAP_SLOTS], tray[SWAP_SLOTS]; uint32_t pair[SWAP_SLOTS][2]; bool busy; swap_ray ray[];                                /* room for four rings of rays, by how many slots it has */
} *swp;
enum { SW_FREE, SW_IDLE, SW_HUB, SW_TURN, SW_HOLD };
typedef struct { float R, cy, step, map, hub, hubr, inner, people, coins; } swp_geo_t;
static swap_wheel *swp_now(void) { if (!swp_n) { swp_n = 2; swap_make(&swp_w[0], 3); swap_make(&swp_w[1], 2); static const int8_t a[4] = { 0, 1, 1, 2 }, c[5][2] = { { 0, 3 }, { 2, 7 }, { 1, 4 }, { 2, 6 }, { 1, 5 } }; for (int p = 0; p < 4; p++) swp_w[0].who[p] = a[p]; swp_w[1].who[0] = 0; swp_w[1].who[1] = 1; for (int i = 0; i < 5; i++) { swap_wheel *w = &swp_w[i > 2]; const int k = i > 2 ? i - 3 : i; w->coin[k] = c[i][0]; w->step[k] = (uint8_t)c[i][1]; } } return &swp_w[swp_i]; }
static float swp_big(int n) { return n > STY_TRAY_WHOLE_N ? LV_MAX(STY_TRAY_GROW, n / STY_TRAY_WHOLE) : 1; }   /* up to so many slots all of it is in view; with more it grows instead, and a small picture of the whole wheel lies round the button */
static swp_geo_t swp_geo(void) {
    const float R = STY_TRAY_R * swp->big, cy = R - STY_TRAY_R, k = LV_CLAMP(0.0f, (swp->big - 1) / .5f, 1.0f);
    return (swp_geo_t){ R, cy, 6.2831853f / swp->nf, k, LV_MIN(cy, STY_TRAY_HUB_Y), STY_TRAY_HUB_R + (STY_TRAY_HUB_R_SMALL - STY_TRAY_HUB_R) * k, R - STY_TRAY_RING - STY_TRAY_TRAY, R - STY_TRAY_RING / 2, R - STY_TRAY_RING - STY_TRAY_TRAY / 2 };
}
static float swp_wrap(float a) { return a - 6.2831853f * floorf(a / 6.2831853f + .5f); }
static float swp_near(float v, float to, float rate, float dt) { return v + (to - v) * (1 - expf(-rate * dt)); }
static void swp_xy(const swp_geo_t *g, float a, float d, float *x, float *y) { *x = sinf(a) * d; *y = g->cy - cosf(a) * d; }   /* a: from the top, clockwise */
static int swp_slot_at(const swp_geo_t *g, float x, float y) { const int n = swp->w->n, i = (int)lrintf((atan2f(x, g->cy - y) - swp->look) / g->step); return ((i % n) + n) % n; }
static void swp_colours(void) {                              /* the palette's, as long as it has enough; then round the whole circle of colours */
    static const uint8_t order[] = STY_TRAY_ORDER; const int n = swp->w->n; int few = 0; uint8_t use[STY_TRAY_ORDER_N]; for (int i = 0; i < STY_TRAY_ORDER_N; i++) if (order[i] < pal_n) use[few++] = order[i];
    for (int i = 0; i < n; i++) for (int v = 0; v < 2; v++) swp->pair[i][v] = n <= few ? mm_place(use[i])[v ^ set_light] : swap_hue(i, n, v ^ set_light);
    for (int i = 0; i < n; i++) swp->c[i] = lv_color_to_u16(lv_color_hex(swp->pair[i][0]));
}
static float swp_crowd(const swp_geo_t *g, int n, bool *row) { const float room = g->step * g->people - .02f, r = LV_MIN(STY_TRAY_PERSON, (room / n - STY_TRAY_BETWEEN) / 2); *row = r >= STY_TRAY_PERSON_LEAST || n == 1; return *row ? LV_MAX(.012f, r) : LV_MIN(STY_TRAY_PERSON, room / 2 - .006f); }   /* how n people fit into one slot: beside each other, or as one coin with their number */
static void swp_place(float dt) {                            /* everyone goes to where they sit; dt 0: they are there */
    const swp_geo_t g = swp_geo(); swap_wheel *const w = swp->w; for (int p = 0; p < SWAP_PEOPLE; p++) swp->spot[p].on = false;
    for (int i = 0; i < w->n; i++) {
        int n = 0, j = 0; for (int p = 0; p < SWAP_PEOPLE; p++) n += w->who[p] == i && !(swp->how == SW_HOLD && (p == swp->held || (swp->all && w->who[swp->held] == i))); if (!n) continue; bool row; const float r = swp_crowd(&g, n, &row);
        for (int p = 0; p < SWAP_PEOPLE; p++) {
            if (w->who[p] != i || (swp->how == SW_HOLD && (p == swp->held || (swp->all && w->who[swp->held] == i)))) continue; float *s = swp->seat[p]; const float to = i * g.step + (row ? (j - (n - 1) / 2.0f) * (2 * r + STY_TRAY_BETWEEN) / g.people : 0);
            if (s[2] <= 0 || dt <= 0) { s[0] = to; s[1] = g.people; s[2] = r; } else { const float d = swp_wrap(to - s[0]); if (fabsf(d) > .002f || fabsf(s[1] - g.people) > .002f || fabsf(s[2] - r) > .001f) swp->busy = true; s[0] = swp_near(s[0], s[0] + d, STY_TRAY_SETTLE, dt); s[1] = swp_near(s[1], g.people, STY_TRAY_SETTLE, dt); s[2] = swp_near(s[2], r, STY_TRAY_SETTLE, dt); }
            float x, y; swp_xy(&g, swp->look + s[0], s[1], &x, &y); if (swp->how == SW_HOLD) { const float dx = x - swp->hx, dy = y - swp->hy, d = LV_MAX(1e-3f, hypotf(dx, dy)), m = s[2] + swp->hr + .01f - d; if (m > 0) { x += dx / d * m; y += dy / d * m; } }   /* the one under the finger pushes the others out of its way */
            swp->spot[p] = (swp_spot){ x, y, s[2], true, row, j == 0, (uint8_t)n, (int8_t)i }; j++;
        }
    }
}
/* ---------- drawn into LVGL's picture, a few rows at a time ---------- */
static void swp_word(lv_layer_t *la, const char *t, float x, float y, int most, int high, uint32_t c, lv_opa_t opa) {   /* the biggest letters that fit; a name too long even so loses its end */
    static const lv_font_t *const F[] = { &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; char b[24]; snprintf(b, sizeof b, "%s", t); int k = 0; while (k < 4 && (F[k]->line_height * 10 / 12 > high || text_w(b, F[k]) > most)) k++;
    for (int n = (int)strlen(b); n > 2 && text_w(b, F[k]) > most + 6; n--) b[n - 1] = 0;
    lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.text = b; d.text_local = 1; d.font = F[k]; d.color = lv_color_hex(c); d.opa = opa; d.flag = LV_TEXT_FLAG_EXPAND; const int w = text_w(b, F[k]), X = (int)lrintf(LCD_R + x * LCD_F - w / 2.0f), Y = (int)lrintf(LCD_R + y * LCD_F - F[k]->line_height / 2.0f);
    const lv_area_t a = { X, Y, X + w + 2, Y + F[k]->line_height - 1 }; lv_draw_label(la, &d, &a);
}
static bool swp_seen(lv_layer_t *la, float x, float y, float r) { const lv_area_t *c = &la->_clip_area; const float X = LCD_R + x * LCD_F, Y = LCD_R + y * LCD_F, R = r * LCD_F + 1; return X + R >= c->x1 && X - R <= c->x2 && Y + R >= c->y1 && Y - R <= c->y2; }
static void swp_ball(lv_layer_t *la, float x, float y, float r, float full, uint32_t c, lv_opa_t opa) {
    const int w = LV_MAX(2, (int)lrintf(2 * r * LCD_F)), f = LV_MAX(w, (int)lrintf(2 * full * LCD_F)), X = (int)lrintf(LCD_R + (x - r) * LCD_F), Y = (int)lrintf(LCD_R + (y - r) * LCD_F); const lv_area_t a = { X, Y, X + w - 1, Y + w - 1 };
    if (balls_dome() && w >= 8) { ball_paint(la, &a, f, lv_color_hex(c), opa); return; }
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = lv_color_hex(c); d.bg_opa = opa; lv_draw_rect(la, &d, &a);
}
static void swp_logo(lv_layer_t *la, int c, float x, float y, float px, uint32_t ink, lv_opa_t opa) {   /* the logos are drawn 32 across */
    lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src = COIN_LOGO[c]; d.recolor = lv_color_hex(ink); d.recolor_opa = LV_OPA_COVER; d.opa = opa; d.scale_x = d.scale_y = (int)(256 * px / 32); d.pivot.x = d.pivot.y = 16; d.antialias = 1; const int X = (int)lrintf(LCD_R + x * LCD_F) - 16, Y = (int)lrintf(LCD_R + y * LCD_F) - 16;
    const lv_area_t a = { X, Y, X + 31, Y + 31 }; lv_draw_image(la, &d, &a);
}
static void swp_coin(lv_layer_t *la, float x, float y, float r, int coin, int step) {
    if (!swp_seen(la, x, y, r)) return; const int c = swap_coin(coin); swp_ball(la, x, y, r, r, COIN_FILL[c], LV_OPA_COVER); if (r < .085f) { swp_logo(la, c, x, y, r * 1.2f * LCD_F, COIN_INK[c], LV_OPA_COVER); return; }
    char b[12]; swap_amount(coin, step, 1, b, sizeof b); swp_logo(la, c, x, y - r * .3f, r * .84f * LCD_F, COIN_INK[c], LV_OPA_COVER); swp_word(la, b, x, y + r * .46f, (int)(r * 1.5f * LCD_F), 14, COIN_INK[c], LV_OPA_COVER);
}
static void swp_person(lv_layer_t *la, float x, float y, float r, uint32_t c, uint32_t ink, const char *name, const char *under, lv_opa_t opa) {
    if (!swp_seen(la, x, y, r)) return; swp_ball(la, x, y, r, r, c, opa); if (r < .05f) return; if (!under) { swp_word(la, name, x, y, (int)(r * 1.75f * LCD_F), (int)(r * .8f * LCD_F), ink, opa); return; }
    swp_word(la, name, x, y - r * .24f, (int)(r * 1.6f * LCD_F), (int)(r * .75f * LCD_F), ink, opa); swp_word(la, under, x, y + r * .32f, (int)(r * 1.95f * LCD_F), 10, ink, opa);
}
static uint32_t swp_mix(uint32_t a, uint32_t b, float t) { return lv_color_to_u32(mixc(lv_color_hex(a), lv_color_hex(b), t)) & 0xFFFFFF; }
static void swp_draw(lv_event_t *e) {
    lv_layer_t *const la = lv_event_get_layer(e); if (!swp || la->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_area_t *c = &la->_clip_area, *bf = &la->buf_area; const int stride = la->draw_buf->header.stride / 2; const swp_geo_t g = swp_geo(); swap_wheel *const w = swp->w; const int n = w->n, dome = balls_dome();
    const float L = LCD_F, cy = L + g.cy * L; const uint32_t paper = lv_color_to_u32(NAVY) & 0xFFFFFF, ink = lv_color_to_u32(LIGHT) & 0xFFFFFF; const uint16_t ground = lv_color_to_u16(lv_color_hex(swp_mix(paper, 0, .28f))), own = lv_color_to_u16(NAVY);
    /* between two numbers of slots its rays stand as they will */
    swap_ring q[4]; int rings = 2; for (int i = 0; i < n; i++) swp->tray[i] = swp->fade > 0 && swp->shift ? lv_color_to_u16(mixc(lv_color_hex(swp->pair[i][0]), lv_color_hex(swp->pair[swap_from(n, i, swp->shift)][0]), ease_soft(swp->fade))) : swp->c[i];
    const uint16_t was = swp->c[LV_MAX(0, swp->hover)]; if (swp->how == SW_HOLD && swp->hover >= 0) swp->c[swp->hover] = lv_color_to_u16(mixc(lv_color_hex(swp->pair[swp->hover][0]), lv_color_hex(swp->pair[swp->hover][1]), .28f));
    swap_ring_set(&q[0], L, cy, (g.R - STY_TRAY_RING) * L, g.R * L, n, swp->look, swp->c, swp->ray, dome); swap_ring_set(&q[1], L, cy, g.inner * L, (g.R - STY_TRAY_RING - STY_TRAY_GAP) * L, n, swp->look + swp->pos * g.step, swp->tray, swp->ray + SWAP_RAYS(n), dome);
    if (g.map > .5f) {                                       /* the whole wheel, small, round the button */
        static const float m[3] = STY_TRAY_MAP_W; const float r1 = STY_TRAY_MAP_R, r2 = r1 - m[2], hy = L + g.hub * L; rings = 4;
        swap_ring_set(&q[2], L, hy, (r1 - m[1] / 2) * L, (r1 + m[1] / 2) * L, n, swp->look, swp->c, swp->ray + 2 * SWAP_RAYS(n), 0); swap_ring_set(&q[3], L, hy, (r2 - m[1] / 2) * L, (r2 + m[1] / 2) * L, n, swp->look + swp->pos * g.step, swp->tray, swp->ray + 3 * SWAP_RAYS(n), 0);
    }
    dome_rim in; dome_rim_set(&in, L, cy, (g.inner - STY_TRAY_GAP) * L, dome_look(paper), dome, 1); if (dome < 1) in.k = 0;
    for (int y = c->y1; y <= c->y2; y++) {
        uint16_t *const px = (uint16_t *)la->draw_buf->data + (y - bf->y1) * stride - bf->x1; swap_disc_row(L, cy, (g.R + .008f) * L, px, c->x1, c->x2, y, ground); for (int k = 0; k < 2; k++) swap_ring_row(&q[k], px, c->x1, c->x2, y, ground);
        swap_disc_row(L, cy, (g.inner - STY_TRAY_GAP) * L, px, c->x1, c->x2, y, own); if (dome > 0) dome_rim_row(&in, px, c->x1, c->x2, y); for (int k = 2; k < rings; k++) swap_ring_row(&q[k], px, c->x1, c->x2, y, own);
    }
    swp->c[LV_MAX(0, swp->hover)] = was; float x, y;
    const float cr = LV_MIN(STY_TRAY_COIN, LV_MAX(.01f, g.step * g.coins / 2 - .008f)), T1 = STY_TRAY_SPLIT_FROM_MS / 1000.0f, T2 = STY_TRAY_SPLIT_TO_MS / 1000.0f, t = swp->shows ? swp->shown : 0;
    for (int i = 0; i < n; i++) if (w->coin[i] >= 0) { swp_xy(&g, swp->look + (i + swp->pos) * g.step, g.coins, &x, &y); if (fabsf(x) < 1.2f && fabsf(y) < 1.2f) swp_coin(la, x, y, cr, w->coin[i], w->step[i]); }
    for (int p = 0; p < SWAP_PEOPLE; p++) {
        const swp_spot *const s = &swp->spot[p]; if (!s->on || (!s->row && !s->first) || fabsf(s->x) > 1.2f || fabsf(s->y) > 1.2f) continue; const uint32_t light = swp->pair[s->slot][0], dark = swp->pair[s->slot][1]; char k[8]; snprintf(k, sizeof k, "%d", s->n);
        const bool got = swp->shows && t > T2 && swp->coin[s->slot] >= 0; const float m = got ? ease_soft((t - T2) / .25f) : 0; if (m < 1) swp_person(la, s->x, s->y, s->r, dark, light, s->row ? swap_name(p) : k, s->row ? NULL : "people", LV_OPA_COVER);
        if (got) { char a[12], cd[8]; swap_amount(swp->coin[s->slot], swp->step[s->slot], s->n, a, sizeof a); snprintf(cd, sizeof cd, "%s", APP_COINS[swap_coin(swp->coin[s->slot])].id); for (char *z = cd; *z; z++) *z = (char)toupper((unsigned char)*z); swp_person(la, s->x, s->y, s->r, dark, light, a, cd, (lv_opa_t)(255 * m)); }
        if (swp->shows && t > T1 && t < T2 + .05f && swp->coin[s->slot] >= 0) { const float z = ease_soft((t - T1) / (T2 - T1)); swp_xy(&g, swp->look + s->slot * g.step, g.coins, &x, &y); swp_coin(la, x + (s->x - x) * z, y + (s->y - y) * z, .07f, swp->coin[s->slot], 0); }   /* it comes apart, one part to each */
    }
    { const bool on = swp->how == SW_HUB; const float r = g.hubr * (on ? .95f : 1); if (swp_seen(la, 0, g.hub, r)) { swp_ball(la, 0, g.hub, r, g.hubr, on ? swp_mix(ink, paper, .4f) : ink, LV_OPA_COVER); swp_word(la, MENU_SWAP_SPIN, 0, g.hub - r * .26f, (int)(r * 1.7f * L), 16, paper, LV_OPA_COVER); swp_word(la, MENU_SWAP_SPIN_NOTE, 0, g.hub + r * .24f, (int)(r * 1.9f * L), 10, paper, LV_OPA_COVER); } }
}
static void swp_over(lv_event_t *e) {                        /* the one under the finger, over everything */
    if (!swp || swp->how != SW_HOLD) return; char k[8]; int n = 0; for (int p = 0; p < SWAP_PEOPLE; p++) n += swp->w->who[p] == swp->w->who[swp->held]; snprintf(k, sizeof k, "%d", n); const bool many = swp->all && n > 1; const uint32_t *const c = swp->pair[LV_MAX(0, swp->w->who[swp->held])];
    swp_person(lv_event_get_layer(e), swp->hx, swp->hy, swp->hr, c[1], c[0], many ? k : swap_name(swp->held), many ? "people" : NULL, LV_OPA_COVER);
}
static void swp_dirty(bool all) {                            /* only the tray while it turns: less than half of the glass to send */
    if (all || swp->big > 1) { lv_obj_invalidate(swp->scr); return; } const int r = (int)ceilf((STY_TRAY_R - STY_TRAY_RING) * LCD_F) + 2; const lv_area_t a = { LCD_R - r, LCD_R - r, LCD_R + r, LCD_R + r }; lv_obj_invalidate_area(swp->o, &a);
}
/* ---------- it turns ---------- */
static void swp_theirs(void) { if (!swp->shows) return; swap_landed(swp->w, swp->clicks); const int n = swp->w->n; swp->shift = ((swp->clicks % n) + n) % n; swp->fade = 1; swp->pos = 0; swp->shows = false; }   /* the split has been seen: it is theirs now, and lies before them */
static void swp_run(float to) { swp_theirs(); const float d = fabsf(to - swp->pos); swp->p0 = swp->pos; swp->p1 = to; swp->at = 0; swp->T = d < .6f ? .3f : swap_time(LV_MAX(1, (int)lrintf(d))); swp->spins = true; }
static void swp_go(void) { swp_theirs(); swp_run(swp->w->clicks ? swp->w->clicks : swap_any(swp->w->n, esp_random())); }
static void swp_tick(lv_timer_t *t) {
    const float dt = LV_CLAMP(1u, lv_tick_elaps(swp->last), 50u) / 1000.0f; swp->last = lv_tick_get(); if (lv_screen_active() != swp->scr || fm.on) return; const int n = swp->w->n; bool all = swp->busy || swp->how >= SW_HUB; swp->busy = false; const float hold = swp->hold, look = swp->look;
    swp->hold = LV_CLAMP(0.0f, swp->hold + (swp->how == SW_HOLD ? dt / .22f : -dt / .3f), 1.0f);
    if (swp->hold != hold) {                                  /* the circle above comes nearer, and says what a drop does */
        const float up = ease_soft(swp->hold) * STY_ARC_NEARER * LCD_F; lv_obj_set_y(swp->top, (int)lrintf(LCD_R - (STY_ARC_TOP + STY_ARC_R) * LCD_F - DOME_R + up)); int k = 0; for (int p = 0; p < SWAP_PEOPLE; p++) k += swp->w->who[p] >= 0; const char *say = swp->hold > .5f ? MENU_SWAP_REMOVE : k ? MENU_SWAP_PEOPLE : MENU_SWAP_ADD_PEOPLE;
        if (strcmp(lv_label_get_text(swp->top_l), say)) lv_label_set_text(swp->top_l, say); lv_obj_set_style_opa(swp->top_l, (lv_opa_t)(255 * fabsf(2 * swp->hold - 1)), 0); lv_obj_align(swp->top_l, LV_ALIGN_BOTTOM_MID, 0, -(int)lrintf(((1 - STY_ARC_TOP) * LCD_F + up) / 2 - lv_font_get_line_height(lv_obj_get_style_text_font(swp->top_l, 0)) / 2));
    }
    if (swp->how != SW_TURN && !swp->spins) { const swp_geo_t g = swp_geo(); const float to = -roundf(-swp->look / g.step) * g.step; swp->look += swp->glide * dt; swp->glide *= expf(-STY_TRAY_DRAG * dt); if (fabsf(swp->glide) * g.people < .5f) { swp->glide = 0; swp->look = fabsf(to - swp->look) < 1e-3f ? to : swp_near(swp->look, to, 8, dt); } }   /* looked round, it comes to rest on a slot */
    all |= look != swp->look; bool tray = swp->spins || swp->fade > 0; if (swp->fade > 0) swp->fade = LV_MAX(0.0f, swp->fade - dt / (STY_TRAY_FADE_MS / 1000));
    if (swp->spins) {
        swp->at += dt; swp->pos = swap_at(swp->p0, swp->p1, swp->at, swp->T); lv_display_trigger_activity(NULL);
        if (swp->at >= swp->T) { const int c = (int)lrintf(swp->p1); swp->spins = false; swp->pos = c; if (c) { swp->shows = true; swp->shown = 0; swp->clicks = c; for (int i = 0; i < n; i++) { const int f = swap_from(n, i, c); swp->coin[i] = swp->w->coin[f]; swp->step[i] = swp->w->step[f]; } click_play(); } }
    }
    if (swp->shows) { const float was = swp->shown; swp->shown += dt; all |= was < STY_TRAY_SPLIT_TO_MS / 1000.0f + .3f; lv_display_trigger_activity(NULL); if (swp->shown > STY_TRAY_SHOWN_MS / 1000) { swp_theirs(); all = true; } }
    if (all) swp_place(dt); if (all || tray) swp_dirty(all);
}
/* ---------- the finger ---------- */
static bool swp_off(float x, float y) { return hypotf(x, y + STY_ARC_TOP + STY_ARC_R - .1f * swp->hold) < STY_ARC_R; }
static int swp_over_slot(float x, float y) {
    const swp_geo_t g = swp_geo(); const float d = hypotf(x, y - g.cy), s = 1 - STY_SIDE_PEEK + STY_SIDE_R; if (swp_off(x, y) || d > g.R + .12f || d < g.inner || hypotf(x, y - STY_ARC_TOP - STY_ARC_R) < STY_ARC_R - .06f || hypotf(fabsf(x) - s, y) < STY_SIDE_R - .06f) return -1; return swp_slot_at(&g, x, y);
}
static int swp_who(float x, float y) {
    const swp_geo_t g = swp_geo(); int best = -1; float least = hypotf(x, y - g.cy) < g.R - STY_TRAY_RING ? 0 : .035f; for (int p = 0; p < SWAP_PEOPLE; p++) { const swp_spot *s = &swp->spot[p]; if (!s->on || (!s->row && !s->first)) continue; const float d = hypotf(x - s->x, y - s->y) - s->r; if (d < least) { least = d; best = p; } } return best;
}
static void swp_hit(lv_event_t *e) {                         /* beside the wheel a finger is the page's: up is Back */
    lv_hit_test_info_t *q = lv_event_get_param(e); const float x = q->point->x / LCD_F - 1, y = q->point->y / LCD_F - 1; q->res = false; if (!swp) return; const swp_geo_t g = swp_geo(); q->res = hypotf(x, y - g.cy) < g.R + .03f || hypotf(x, y - g.hub) < STY_TRAY_MAP_R + .06f;
}
static void screen_swap_slot(lv_event_t *e);
static void swp_finger(lv_event_t *e) {
    const lv_event_code_t code = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in || !swp) return; lv_point_t p; lv_indev_get_point(in, &p); const float x = p.x / LCD_F - 1, y = p.y / LCD_F - 1; const swp_geo_t g = swp_geo(); const uint32_t now = lv_tick_get();
    if (code == LV_EVENT_PRESSED) {
        if (fm.on || swp->spins) { swp->how = SW_IDLE; return; } if (swp->shows) { swp_theirs(); swp->busy = true; } swp_place(0); swp->glide = 0; const float d = hypotf(x, y - g.cy); swp->x0 = x; swp->y0 = y; swp->t0 = now; swp->moved = false; swp->h_n = 0; swp->hover = -1;
        if (hypotf(x, y - g.hub) < g.hubr + .02f) { swp->how = SW_HUB; return; }
        swp->map = g.map > .5f && hypotf(x, y - g.hub) < STY_TRAY_MAP_R + .06f; if (d < g.inner && !swp->map) { swp->how = SW_IDLE; return; }
        swp->on = swp_who(x, y); swp->ring = d > g.R - STY_TRAY_RING && g.map > .5f; swp->slot = d > g.inner ? swp_slot_at(&g, x, y) : -1; swp->how = SW_IDLE; swp->a0 = atan2f(x, (swp->map ? g.hub : g.cy) - y); swp->held = -1; return;
    }
    if (code == LV_EVENT_PRESSING) {
        if (swp->how == SW_IDLE && swp->t0 && !swp->moved && hypotf(x - swp->x0, y - swp->y0) > .045f && (swp->on >= 0 || swp->slot >= 0 || swp->map)) {
            swp->moved = true; if (swp->on >= 0) { static const float r[2] = STY_TRAY_HELD; const swp_spot *s = &swp->spot[swp->on]; swp->all = !s->row; swp->hr = LV_CLAMP(r[0], s->r, r[1]); swp->held = swp->on; swp->how = SW_HOLD; } else swp->how = SW_TURN;
        }
        if (swp->how == SW_HOLD) { const float m = hypotf(x, y), k = m > .97f ? .97f / m : 1; swp->hx = x * k; swp->hy = y * k; swp->hover = swp_over_slot(swp->hx, swp->hy); return; }
        if (swp->how != SW_TURN) return; const float a = atan2f(x, (swp->map ? g.hub : g.cy) - y), d = swp_wrap(a - swp->a0); swp->a0 = a;
        if (swp->h_n == 6) { memmove(swp->h_a, swp->h_a + 1, 5 * sizeof(float)); memmove(swp->h_t, swp->h_t + 1, 5 * sizeof(uint32_t)); swp->h_n--; } swp->h_a[swp->h_n] = d; swp->h_t[swp->h_n++] = now; if (swp->ring) swp->look += d; else swp->pos += d / g.step; return;   /* close up, the outer ring is for looking round the wheel. Anywhere else a finger pushes the tray */
    }
    const int how = swp->how; const bool lost = code == LV_EVENT_PRESS_LOST; swp->how = SW_FREE; swp->busy = true;
    if (how == SW_HUB) { if (!lost && hypotf(x, y - g.hub) < g.hubr + .1f) { click_play(); swp_go(); } return; }
    if (how == SW_HOLD) {
        const int h = swp->held, from = swp->w->who[h], to = lost ? -1 : swp_over_slot(swp->hx, swp->hy); const bool off = !lost && swp_off(swp->hx, swp->hy); swp->hover = -1;
        for (int i = 0; i < SWAP_PEOPLE; i++) if (i == h || (swp->all && from >= 0 && swp->w->who[i] == from)) { swp->seat[i][0] = atan2f(swp->hx, g.cy - swp->hy) - swp->look; swp->seat[i][1] = hypotf(swp->hx, swp->hy - g.cy); swp->seat[i][2] = swp->hr; if (off) { swap_seat(swp->w, i, -1); swp->seat[i][2] = 0; } else if (to >= 0) swap_seat(swp->w, i, to); }
        if (off || to >= 0) click_play(); return;
    }
    if (how == SW_TURN) {
        int a = 0; while (a < swp->h_n - 1 && now - swp->h_t[a] > 90) a++; float s = 0; for (int i = a + 1; i < swp->h_n; i++) s += swp->h_a[i]; const float T = swp->h_n - a > 1 && now - swp->h_t[swp->h_n - 1] < 80 ? LV_MAX(.016f, (swp->h_t[swp->h_n - 1] - swp->h_t[a]) / 1000.0f) : 0, v = T > 0 && !lost ? s / T : 0;
        if (swp->ring) swp->glide = LV_CLAMP(-9.0f, v, 9.0f); else swp_run(fabsf(v / g.step) < STY_TRAY_FLICK ? roundf(swp->pos) : swap_pushed(swp->pos, v / g.step, swp->w->n, esp_random())); return;   /* let go slowly it falls into the nearest slot; fast, it runs on by its speed and by chance */
    }
    if (how == SW_IDLE && !lost && !swp->moved && swp->t0 && swp->slot >= 0 && now - swp->t0 < 600) {   /* a tap on a slot: what is put in there */
        swp_slot = swp->slot; const came_t c = { .how = CAME_IN, .x = p.x, .y = p.y, .r = .1f * LCD_F, .bg = lv_color_hex(swp->pair[swp_slot][0]), .ink = lv_color_hex(swp->pair[swp_slot][1]) }; came_by(&c); scr_bg = swp->pair[swp_slot][0]; scr_ink = swp->pair[swp_slot][1]; click_play(); screen_swap_slot(NULL);
    }
}
/* ---------- the pages ---------- */
static void swp_page(bool light) { scr_bg = PAL(0, light ? 0 : 1); scr_ink = PAL(0, light ? 1 : 0); }   /* the base pair everywhere but in the slots; the wheel's own page is the dark one, those round it the light one */
static void swp_gone(lv_event_t *e) { if (!swp || lv_event_get_target(e) != swp->scr) return; lv_timer_delete(swp->t); heap_caps_free(swp); swp = NULL; }
static void screen_swaps(lv_event_t *e); static void screen_swap(lv_event_t *e);
static void swap_leave(lv_event_t *e) { if (swp && swp->shows) swp_theirs(); screen_swaps(NULL); }
static lv_obj_t *circle_above(lv_obj_t *s, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t cb) {   /* the bottom arc turned over, on a page that is no menu */
    lv_obj_t *b = act_base(s, DOME_R, cb, LV_EVENT_CLICKED, false); const arc_to to = { word, bg, ink }; dome_colours(b, &to); lv_obj_add_flag(b, IS_ARC); lv_obj_set_pos(b, LCD_R - DOME_R, (int)lrintf(LCD_R - (STY_ARC_TOP + STY_ARC_R) * LCD_F - DOME_R)); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, word); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_align(l, LV_ALIGN_BOTTOM_MID, 0, -(int)lrintf((1 - STY_ARC_TOP) * LCD_F / 2 - lv_font_get_line_height(&lv_font_montserrat_16) / 2)); return b;
}
static void swp_light(void (*go)(lv_event_t *)) { if (swp && (swp->spins || swp->how)) return; if (swp) swp_theirs(); swp_page(true); go(NULL); }
static void screen_swap_people(lv_event_t *e); static void screen_swap_slots(lv_event_t *e); static void screen_swap_clicks(lv_event_t *e);
static void swp_people(lv_event_t *e) { swp_light(screen_swap_people); } static void swp_slots(lv_event_t *e) { swp_light(screen_swap_slots); } static void swp_clicks(lv_event_t *e) { swp_light(screen_swap_clicks); }
static void screen_swap(lv_event_t *e) {
    swp_page(false); swap_wheel *const w = swp_now(); lv_obj_t *s = new_screen(); if (swp) { lv_timer_delete(swp->t); heap_caps_free(swp); } swp = heap_caps_calloc(1, sizeof *swp + 4 * SWAP_RAYS(w->n) * sizeof(swap_ray), OUTSIDE_MEM); if (!swp) { screen_set_extras(NULL); return; }
    swp->scr = s; swp->w = w; swp->nf = w->n; swp->big = swp_big(w->n); swp->hover = swp->held = -1; swp_colours(); swp_place(0); int k = 0; for (int p = 0; p < SWAP_PEOPLE; p++) k += w->who[p] >= 0; char b[24]; const lv_color_t bg = LIGHT, ink = NAVY;
    lv_obj_t *o = swp->o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_add_event_cb(o, swp_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, swp_hit, LV_EVENT_HIT_TEST, NULL); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, swp_finger, when[i], NULL);
    lv_obj_add_event_cb(s, swp_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);
    swp->top = circle_above(s, k ? MENU_SWAP_PEOPLE : MENU_SWAP_ADD_PEOPLE, bg, ink, swp_people); swp->top_l = lv_obj_get_child(swp->top, 0);
    snprintf(b, sizeof b, "%d %s", w->n, MENU_SWAP_SLOTS); side_circle(s, true, false, 0, b, bg, ink, swp_slots); if (w->clicks) snprintf(b, sizeof b, "%d %s", w->clicks, w->clicks == 1 ? MENU_SWAP_CLICK : MENU_SWAP_CLICKS); else snprintf(b, sizeof b, "%s %s", MENU_SWAP_ANY, MENU_SWAP_ANY_NOTE); side_circle(s, false, false, 0, b, bg, ink, swp_clicks);
    add_back(s, swap_leave); lv_obj_t *h = lv_obj_create(s); lv_obj_remove_style_all(h); lv_obj_set_size(h, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(h, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(h, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_add_event_cb(h, swp_over, LV_EVENT_DRAW_MAIN, NULL);
    swp->last = lv_tick_get(); swp->t = lv_timer_create(swp_tick, 16, NULL); show(s);
}
static void swp_open(lv_event_t *e) { if (menu_arg >= swp_n) { if (swp_n >= STY_TRAY_WHEELS_N) return; swap_make(&swp_w[swp_n++], 3); } swp_i = menu_arg; screen_swap(NULL); }
static void screen_swaps(lv_event_t *e) {                   /* every wheel, and a new one */
    static EXT_RAM_BSS_ATTR char name[STY_TRAY_WHEELS_N][12]; static EXT_RAM_BSS_ATTR menu_item it[STY_TRAY_WHEELS_N + 2]; swp_now(); swp_page(true); int n = 0; const uint32_t bg = scr_ink, ink = scr_bg;
    for (int i = 0; i < swp_n; i++) { snprintf(name[i], sizeof name[i], "Wheel %d", i + 1); it[n++] = (menu_item){ name[i], swp_open, i, .bg = bg, .ink = ink }; } if (swp_n < STY_TRAY_WHEELS_N) it[n++] = (menu_item){ MENU_SWAP_NEW_WHEEL, swp_open, swp_n, .bg = bg, .ink = ink };
    it[n++] = menu_back(screen_set_extras); lv_obj_t *s = new_screen(); marble_menu(s, PAGE_SWAPS, it, n, MENU_SWAP_SAMPLES); show(s);
}
/* People: who isn't on the wheel. A tap puts one into the slot with the fewest, and so does a drop into the arc: the same as More coins */
static EXT_RAM_BSS_ATTR menu_item swp_items[STY_TRAY_WAITING_N + 1]; static lv_obj_t *swp_line; static void screen_swap_people(lv_event_t *e);
static void swp_line_gone(lv_event_t *e) { if (lv_event_get_target(e) == lv_event_get_user_data(e)) swp_line = NULL; }
static void swp_all_on(lv_obj_t *s) { coins_say(s, MENU_SWAP_ALL_ON); }
static void swp_drop(int k) {
    const int p = swp_items[k].arg; mm[k].held = mm[k].thrown = false; const mm_ball b = mm_take(k); lv_obj_set_user_data(b.b, (void *)(intptr_t)lrintf(b.y - b.r)); swap_wheel *const w = swp_now(); swap_seat(w, p, swap_emptiest(w)); click_play();
    const float v = 144, g = mo_gravity(), far = 2 * LCD_R + 8 - (b.y - b.r), s_ = (sqrtf(v * v + 2 * g * far) - v) / g; lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, b.b); lv_anim_set_exec_cb(&a, pick_fall); const int ms = (int)(s_ * 1000); lv_anim_set_values(&a, 0, ms); lv_anim_set_duration(&a, ms); lv_anim_set_completed_cb(&a, pick_landed); lv_anim_start(&a);
    int left = 0; for (int i = 0; i < SWAP_PEOPLE; i++) left += w->who[i] < 0; if (mm_n < 2) { if (left) { screen_swap_people(NULL); return; } if (swp_line) lv_obj_add_flag(swp_line, LV_OBJ_FLAG_HIDDEN); swp_all_on(mm_scr); } mm_on();
}
static void swp_tap(lv_event_t *e) { for (int i = 0; i < mm_n; i++) if (!mm[i].home && swp_items[i].arg == menu_arg) { swp_drop(i); return; } }
static void screen_swap_people(lv_event_t *e) {
    swp_page(true); swap_wheel *const w = swp_now(); lv_obj_t *s = new_screen(); int n = 0; for (int p = 0; p < SWAP_PEOPLE && n < STY_TRAY_WAITING_N; p++) if (w->who[p] < 0) swp_items[n++] = (menu_item){ swap_name(p), swp_tap, p, .bg = scr_ink, .ink = scr_bg, .here = true, .drops = true };
    swp_items[n++] = menu_back(screen_swap); mm_called = PAGE_SWAP_PEOPLE; marble_menu(s, NULL, swp_items, n, NULL); lv_obj_add_event_cb(s, swp_line_gone, LV_EVENT_DELETE, s); swp_line = text(s, MENU_SWAP_TAP, &lv_font_montserrat_16, 260); lv_obj_align(swp_line, LV_ALIGN_CENTER, 0, (int)(STY_COINS_LINE_Y * LCD_R));
    mm_drop_word = MENU_SWAP_ADD_PEOPLE; mm_drops = swp_drop; if (n < 2) { lv_obj_add_flag(swp_line, LV_OBJ_FLAG_HIDDEN); swp_all_on(s); } show(s);
}
/* Slots, and how far Spin moves it: one carousel each. A slot's page: which coin is put in, and how much */
static lv_obj_t *swp_unit, *swp_note;
static void swp_num(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { if (ctx) { if (i) snprintf(b, n, "%d", i); else snprintf(b, n, "%s", MENU_SWAP_ANY); } else snprintf(b, n, "%d", i + STY_TRAY_LEAST); }
static void swp_said(int c) { lv_label_set_text(swp_unit, !c ? "" : c == 1 ? MENU_SWAP_CLICK : MENU_SWAP_CLICKS); lv_label_set_text(swp_note, c ? MENU_SWAP_PUSH : MENU_SWAP_CHANCE); }
static void swp_turned(void *ctx, int i, bool done) { swap_wheel *w = swp_now(); if (ctx) { w->clicks = (uint8_t)i; swp_said(i); } else swap_set_slots(w, i + STY_TRAY_LEAST); }
static void swp_number(const char *title, bool clicks) {
    swp_page(true); swap_wheel *const w = swp_now(); lv_obj_t *s = new_screen(); pad_room(); menu_heading(s, title, MENU_TITLE_Y);
    lv_obj_t *c = carousel_make(s, LCD_R, LCD_R, &(carousel){ .n = clicks ? STY_TRAY_MOST_CLICKS_N + 1 : STY_TRAY_MOST - STY_TRAY_LEAST + 1, .runs = true, .item = swp_num, .turned = swp_turned, .ctx = (void *)(intptr_t)clicks, .ink = LIGHT }, clicks ? w->clicks : w->n - STY_TRAY_LEAST);
    unit_word(s, LCD_R, LCD_R, clicks ? MENU_SWAP_CLICKS : MENU_SWAP_SLOTS); if (clicks) { swp_unit = lv_obj_get_child(s, -1); swp_note = text(s, MENU_SWAP_PUSH, &lv_font_montserrat_14, 240); lv_obj_align(swp_note, LV_ALIGN_CENTER, 0, 62); swp_said(w->clicks); } arc_turns(0, c, aw_car, aw_car_to); add_back(s, screen_swap); show(s);
}
static void screen_swap_slots(lv_event_t *e) { swp_number(MENU_SWAP_ASK_SLOTS, false); }
static void screen_swap_clicks(lv_event_t *e) { swp_number(MENU_SWAP_ASK_CLICKS, true); }
static lv_obj_t *swp_car;
static void swp_coin_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%s", i ? APP_COINS[swap_coin(i - 1)].id : MENU_SWAP_NONE); if (i) for (char *q = b; *q; q++) *q = (char)toupper((unsigned char)*q); }
static void swp_much_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int c = swp_now()->coin[swp_slot]; swap_amount(c < 0 ? 0 : c, i, 1, b, n); }
static void swp_coin_turned(void *ctx, int i, bool done) { swap_wheel *w = swp_now(); w->coin[swp_slot] = (int8_t)(i - 1); w->step[swp_slot] = swp_step; carousel_set(swp_car, swp_step); }
static void swp_much_turned(void *ctx, int i, bool done) { swp_step = (uint8_t)i; swp_now()->step[swp_slot] = swp_step; }
static void screen_swap_slot(lv_event_t *e) {
    swap_wheel *const w = swp_now(); if (w->coin[swp_slot] >= 0) swp_step = w->step[swp_slot]; lv_obj_t *s = new_screen(); menu_heading(s, MENU_SWAP_PUT_IN, MENU_TITLE_Y); char b[80] = ""; const int n = swap_in(w, swp_slot); int k = 0;
    if (n > 4) snprintf(b, sizeof b, "%d people %s", n, MENU_SWAP_SPLIT); else if (!n) snprintf(b, sizeof b, "%s", MENU_SWAP_EMPTY); else { for (int p = 0; p < SWAP_PEOPLE; p++) if (w->who[p] == swp_slot) { const size_t l = strlen(b); snprintf(b + l, sizeof b - l, "%s%s", !k ? "" : k == n - 1 ? " and " : ", ", swap_name(p)); k++; } const size_t l = strlen(b); if (n > 1) snprintf(b + l, sizeof b - l, " %s", MENU_SWAP_SPLIT); else snprintf(b + l, sizeof b - l, " %c%s", tolower((unsigned char)MENU_SWAP_ALONE[0]), &MENU_SWAP_ALONE[1]); }
    lv_obj_t *l = text(s, b, &lv_font_montserrat_14, 250); lv_obj_set_style_text_color(l, MUTED, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, MENU_TITLE_Y + 28);
    wheel_at(s, LCD_R - 6, MENU_SWAP_COIN, NULL, &(carousel){ .n = STY_TRAY_COINS_N + 1, .item = swp_coin_item, .turned = swp_coin_turned, .ink = LIGHT }, w->coin[swp_slot] + 1); swp_car = wheel_at(s, LCD_R - 6 + STY_ROWS_STEP_Y, MENU_SWAP_AMOUNT, NULL, &(carousel){ .n = STY_TRAY_STEPS_N, .item = swp_much_item, .turned = swp_much_turned, .ink = LIGHT }, swp_step);
    add_back(s, screen_swap); show(s);
}
#if ROOMY                                                   /* a board without outside memory has no microphone either */
#include "recorder_ui.inc"
#endif
/* ---------------- Extras > Line stories: the fellow who is one line acts out poems made on the spot ----------------
   He himself is line.c, his poems line_poem.c, what happens in them the app's shared/line-story.js. This is the page: the picture, the words under the ground, a tap for another
   story, a long press to leave. The same as js/circle-line.js. */
static struct { lv_obj_t *scr, *o, *row[3]; lv_timer_t *t; uint32_t last, over; int alone; bool ended; } ls;
static const lv_font_t *ls_font;
static int ls_wide(const char *s, int n) { return (int)lv_text_get_width(s, (uint32_t)n, ls_font, 0); }
static void ls_say(const char *s) {                          /* the words, in as few rows as they need */
    int at[3] = { 0 }, n = 0; static const lv_font_t *const size[2] = { &lv_font_montserrat_16, &lv_font_montserrat_14 }; if (s) for (int i = 0; i < 2 && !n; i++) { ls_font = size[i]; n = line_rows(s, ls_wide, at); } if (s && !n) n = 1;
    for (int i = 0; i < 3; i++) { if (i >= n) { lv_label_set_text_static(ls.row[i], ""); continue; } char b[80]; snprintf(b, sizeof b, "%.*s", i + 1 < n ? at[i + 1] - at[i] - 1 : (int)strlen(s) - at[i], s + at[i]); lv_obj_set_style_text_font(ls.row[i], ls_font, 0); lv_label_set_text(ls.row[i], b); lv_obj_align(ls.row[i], LV_ALIGN_CENTER, 0, LINE_WORDS_Y + i * LINE_WORDS_ROW); }
}
static void ls_draw(lv_event_t *e) {
    lv_layer_t *const la = lv_event_get_layer(e); if (la->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_area_t *c = &la->_clip_area, *b = &la->buf_area; const int stride = la->draw_buf->header.stride / 2;
    uint16_t ink[17]; for (int i = 0; i <= 16; i++) ink[i] = lv_color_to_u16(mixc(NAVY, LIGHT, i / 16.0f)); line_paint((uint16_t *)la->draw_buf->data + (c->y1 - b->y1) * stride + (c->x1 - b->x1), stride, c->x1, c->y1, c->x2, c->y2, ink);
}
static void ls_show(bool all) { line_area a[15]; const int n = line_shape(a); if (all) { lv_obj_invalidate(ls.o); return; } for (int i = 0; i < n; i++) { const lv_area_t q = { a[i].x1, a[i].y1, a[i].x2, a[i].y2 }; lv_obj_invalidate_area(ls.o, &q); } }
static void ls_start(void) { line_story(); ls.ended = false; ls_say(NULL); }
static void ls_tick(lv_timer_t *t) {
    const uint32_t ms = lv_tick_elaps(ls.last); if (ms < 1000 / (ROOMY ? LINE_FPS : LINE_FPS_SMALL) - 2) return; ls.last = lv_tick_get(); if (ls.alone < LINE_ALONE) lv_display_trigger_activity(NULL);   /* left alone for some stories, the screen may dim and sleep as elsewhere */
    if (line_step(LV_MIN(ms, 100) / 1000.0f)) ls_say(line_words());
    if (line_over()) { if (!ls.ended) { ls.ended = true; ls.over = ls.last; ls_say(MENU_LINE_NEXT); } else if (lv_tick_elaps(ls.over) >= LINE_PAUSE_MS) { ls.alone++; ls_start(); } }
    ls_show(false); lv_refr_now(NULL);
}
static void ls_gone(lv_event_t *e) { if (lv_event_get_target(e) != ls.scr) return; if (ls.t) lv_timer_delete(ls.t); memset(&ls, 0, sizeof ls); line_close(); }
static void ls_tap(lv_event_t *e) { ls.alone = 0; click_play(); ls_start(); }
static void ls_leave(lv_event_t *e) { if (ls.t) { lv_timer_delete(ls.t); ls.t = NULL; } game_exit(); }
static void screen_line(lv_event_t *e) {
    swp_page(false); lv_obj_t *s = new_screen(); if (ls.scr) { if (ls.t) lv_timer_delete(ls.t); memset(&ls, 0, sizeof ls); line_close(); }
    if (!line_open(!ROOMY)) { screen_note(MOOD_CARE, "Not enough memory", "Restart Jonemo and try again.", screen_set_extras); return; }
    ls.scr = s; no_back(s, "line"); lv_obj_add_event_cb(s, ls_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);   /* he has eyes of his own */
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_event_cb(s, ls_leave, LV_EVENT_LONG_PRESSED, NULL); lv_obj_add_event_cb(s, ls_tap, LV_EVENT_SHORT_CLICKED, NULL);
    lv_obj_t *o = ls.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(o, ls_draw, LV_EVENT_DRAW_MAIN, NULL);
    for (int i = 0; i < 3; i++) { ls.row[i] = lv_label_create(s); lv_obj_set_style_text_color(ls.row[i], LIGHT, 0); lv_obj_remove_flag(ls.row[i], LV_OBJ_FLAG_CLICKABLE); }
    game_popup(s); ls_start(); ls_show(true); ls.last = lv_tick_get(); ls.t = lv_timer_create(ls_tick, 8, NULL); show(s);
}
#if ROOMY
/* ---------------- pages of the web app itself ----------------
   Create avatar is js/circle-avatar.js, the same lines as in the web app (js/jspage.h). Here is only its place on the glass: its newest picture, the finger, and Back. */
static struct { lv_obj_t *scr, *o; lv_timer_t *t; const uint16_t *pic; uint32_t since, saved; void (*back)(lv_event_t *); } jp;
static void jp_draw(lv_event_t *e) {
    lv_layer_t *const la = lv_event_get_layer(e); if (!jp.pic || la->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_area_t *c = &la->_clip_area, *bf = &la->buf_area; const int stride = la->draw_buf->header.stride / 2, x1 = LV_MAX(c->x1, 0), x2 = LV_MIN(c->x2, 2 * LCD_R - 1);
    if (x2 >= x1) for (int y = LV_MAX(c->y1, 0); y <= LV_MIN(c->y2, 2 * LCD_R - 1); y++) memcpy((uint16_t *)la->draw_buf->data + (y - bf->y1) * stride + x1 - bf->x1, jp.pic + y * 2 * LCD_R + x1, (x2 - x1 + 1) * 2);
}
static bool jp_look(void) { bool fresh; const uint16_t *p = jspage_picture(&fresh); if (fresh) jp.pic = p; return fresh; }
static void jp_tick(lv_timer_t *t) {
    if (display_sleeping()) return; if (jp_look()) lv_obj_invalidate(jp.o); if (lv_tick_elaps(jp.saved) > 1000) { jp.saved = lv_tick_get(); jspage_keep(); }
    if ((!jp.pic && lv_tick_elaps(jp.since) > 5000) || jspage_full()) { jp.since = lv_tick_get(); screen_note(MOOD_CARE, "Not enough memory", "Restart Jonemo and try again.", jp.back); }
}
static void jp_finger(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p = { 0 }; lv_indev_t *d = lv_indev_active(); if (d) lv_indev_get_point(d, &p); static lv_point_t was; if (c == LV_EVENT_PRESSING && p.x == was.x && p.y == was.y) return; was = p;
    jspage_finger(c == LV_EVENT_PRESSED ? 0 : c == LV_EVENT_PRESSING ? 1 : 2, p.x, p.y);
}
static void jp_gone(lv_event_t *e) { if (lv_event_get_target(e) != jp.scr) return; lv_timer_delete(jp.t); jspage_close(); memset(&jp, 0, sizeof jp); }
static void jp_open(const char *file, const char *page, bool light, void (*back)(lv_event_t *)) {
    swp_page(light); lv_obj_t *s = new_screen(); if (jp.scr) { lv_timer_delete(jp.t); jspage_close(); memset(&jp, 0, sizeof jp); }
    if (!jspage_open(file, page, 2 * LCD_R)) { screen_note(MOOD_CARE, "Not enough memory", "Restart Jonemo and try again.", back); return; }
    jp.scr = s; jp.back = back; lv_obj_add_event_cb(s, jp_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *o = jp.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK);   /* a swipe up from low down is Back all the same (low_ev) */
    lv_obj_add_event_cb(o, jp_draw, LV_EVENT_DRAW_MAIN, NULL); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, jp_finger, when[i], NULL);
    add_back(s, back); jp.since = jp.saved = lv_tick_get(); while (!jp_look() && lv_tick_elaps(jp.since) < 600) vTaskDelay(1); jp.t = lv_timer_create(jp_tick, 8, NULL); show(s);   /* its first picture is there before it comes in */
}
static void screen_avatar(lv_event_t *e) { jp_open("CIRCLE_AVATAR", "avatar", true, screen_set_extras); }
#endif
static void screen_face(lv_event_t *e);
static void screen_set_extras(lv_event_t *e) {
    static const menu_do does[] = {
#if ROOMY
                                    { "avatar", screen_avatar, 0 }, { "recorder", screen_recorder, 0 },
#endif
                                    { "face", screen_face, 0 }, { "clock", screen_clock, 0 }, { "swap", screen_swaps, 0 }, { "practice", screen_practice, 0 }, { "line", screen_line, 0 }, { "game", screen_game, 0 }, { "sing", screen_sing, 0 }, { "ipod", screen_wheel, 0 }, { "advanced", screen_advanced, 0 }, { "about", screen_about, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("extras", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); marble_menu(s, menu_title("extras"), it, n, NULL); show(s);
}
static void screen_set_saver(lv_event_t *e);
static void screen_interaction(lv_event_t *e);
#if UPDATES
static void upd_mode_pick(lv_event_t *e) { setting_save_int("upd_mode", menu_arg); }
#if !UPDATER
static void screen_upd(lv_event_t *e) {
    static const menu_do does[] = { { "update_mode", upd_mode_pick, 0, NULL, NULL, upd_mode_at }, { "wifi", screen_net, 0 }, { "look_now", screen_look, 0 }, { "from_file", screen_update, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("update", does, MENU_N(does), it, MM_MAX - 1);
#if CONFIG_PUCK_AWAY
    static const char *says[3]; for (int i = 0; i < n; i++) if (it[i].says) { memcpy(says, it[i].says, sizeof says); says[0] = MENU_UPD_RESTING; it[i].says = says; }
#endif
    it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); static char say[80]; char b[40]; const newer_t *w = newer(); const bool there = w->version[0] && release_newer(w->version, PUCK_VERSION);
    snprintf(say, sizeof say, "%s%s", upd_have(b, there ? w->version : NULL), !there && w->state == NEWER_LATEST ? ", " MENU_UPD_NEWEST : ""); marble_menu(s, menu_title("update"), it, n, say); show(s);
}
#endif
#endif
/* Settings > Edge circles: how big the circles are that peek in, and how far apart, two sliders. The circles round them are the ones they are for, and go along as they move */
static float ed_get(void *k) { return (k ? edge_gap : edge_size) / 100.0f; }
static void ed_set(void *k, float v, bool done) {
    int *const it = k ? &edge_gap : &edge_size, to = (int)lrintf(100 * v); if (*it != to) { *it = to; circles_look(edge_size, edge_gap, set_hand); mm_now(); } if (done) setting_save_int(k ? "edge_gap" : "edge_size", to);
}
static void ed_say(void *k, float v, char *b, size_t n) { snprintf(b, n, "%d", (int)lrintf(100 * v)); }
static void ed_none(lv_event_t *e) {}
static void screen_edges(lv_event_t *e) {
    static const char *const word[] = MENU_EDGES_DEMO; static const uint8_t look[] = { 1, 3, 4, 5 }; static EXT_RAM_BSS_ATTR menu_item it[MENU_EDGES_DEMO_N + 1]; int n = 0;
    for (int i = 0; i < MENU_EDGES_DEMO_N; i++) it[n++] = (menu_item){ .label = word[i], .go = ed_none, .look = look[i & 3] + 1, .inv = i > 0, .here = true, .edge = 1 - .08f * i }; it[n++] = menu_back(screen_advanced);
    lv_obj_t *s = new_screen(); mm_called = menu_title("edges"); marble_menu(s, NULL, it, n, NULL); lv_obj_t *t = text(s, menu_title("edges"), &lv_font_montserrat_20, 220); lv_obj_update_layout(t); lv_obj_align(t, LV_ALIGN_CENTER, 0, (int)(STY_EDGES_TITLE_Y * LCD_R));
    static const char *const name[2] = { MENU_EDGES_SIZE, MENU_EDGES_GAP }; for (int k = 0; k < 2; k++) slider_make(s, LCD_R + (int)((k ? 1 : -1) * STY_EDGES_X * LCD_R), LCD_R + (int)(STY_EDGES_Y * LCD_R), (int)(STY_EDGES_LEN * LCD_R), &(slider){ name[k], ed_get, ed_set, ed_say, (void *)(intptr_t)k, true, LIGHT });
    hv_none = s; show(s);
}
static bool light_on(void); static void light_flip(lv_event_t *e);
static bool flat_on(void); static void flat_flip(lv_event_t *e);
static const menu_do set_does[] = {                         /* Settings: what each marble in shared/menu.js does on the puck */
    { "guide", guide_flip, 0, guide_on }, { "light", light_flip, 0, light_on }, { "flat", flat_flip, 0, flat_on }, { "colors", screen_palettes, 0 }, { "brightness", screen_brightness, 0 }, { "rotation", screen_angle, 0 },
    { "sound", screen_set_sound, 0 }, { "security", screen_set_seed, 0 },  
#if UPDATES
    { "update", NEWER_ON ? screen_upd : screen_update, 0 },
#endif
    { "extras", screen_set_extras, 0 },
};
static EXT_RAM_BSS_ATTR menu_item set_items[MM_MAX]; static int set_n;
/* Frame rate: a small count in the corner of every screen, frames sent each second, to tune scrolling by. */
static lv_obj_t *fps_label; static lv_timer_t *fps_timer; static uint32_t fps_last, fps_busy;   /* the ms: drawing and sending one frame */
static void fps_tick(lv_timer_t *t) {
    uint32_t f = display_frames(), b = display_busy_us(), n = f - fps_last;
    if (fps_label) { if (n) lv_label_set_text_fmt(fps_label, "%u fps, %u ms", (unsigned)n, (unsigned)((b - fps_busy) / n + 500) / 1000); else lv_label_set_text(fps_label, "0 fps"); }
    fps_last = f; fps_busy = b;
}
static void fps_toggle(lv_event_t *e) {
    if (fps_label) { lv_obj_delete(fps_label); fps_label = NULL; lv_timer_delete(fps_timer); fps_timer = NULL; return; }
    fps_label = lv_label_create(lv_layer_top());
    lv_obj_set_style_text_font(fps_label, &lv_font_montserrat_16, 0);   /* like the app's other numbers: no box, the base blues */
    lv_obj_set_style_text_color(fps_label, lv_color_mix(LIGHT, NAVY, 150), 0);   /* a mid blue that reads on the navy and on the light disc */
    lv_label_set_text(fps_label, "-- fps");
    lv_obj_align(fps_label, LV_ALIGN_TOP_MID, 0, 8);
    lv_obj_remove_flag(fps_label, LV_OBJ_FLAG_CLICKABLE);
    fps_last = display_frames(); fps_busy = display_busy_us();
    fps_timer = lv_timer_create(fps_tick, 1000, NULL);
}
/* Letters and Flat look, toggles: a tap changes the marbles on this very screen */
static bool letters_on(void) { return set_caps != 0; }
static void letters_flip(lv_event_t *e) { set_caps = !set_caps; setting_save_int("caps", set_caps); mm_again(); }
static bool sign_now_on(void) { return sign_now != 0; } static void sign_now_flip(lv_event_t *e) { sign_now = !sign_now; setting_save_int("sign_now", sign_now); mm_again(); }   /* the icon of Invert colors */
static bool hand_on(void) { return set_hand != 0; }           /* Held in: in the left hand every screen's circles stand the other way round, left and right */
static void hand_flip(lv_event_t *e) { set_hand = !set_hand; setting_save_int("hand", set_hand); circles_look(edge_size, edge_gap, set_hand); mm_again(); }
static bool flat_on(void) { return flat != 0; }
static void flat_flip(lv_event_t *e) { flat = !flat; setting_save_int("flat", flat); page_face(mm_scr); shade_tree(mm_scr); dome_now(mm_scr); }
static bool light_on(void) { return set_light != 0; }
static void turn_pair(uint32_t *bg, uint32_t *ink) { if (coin_pair(*bg, *ink)) return; const uint32_t t = *bg; *bg = *ink; *ink = t; }   /* 0, 0, the base pair, stays 0, 0 */
static void light_turn(void) {                              /* every screen that has been open, all at once */
    set_light = !set_light; setting_save_int("light", set_light);
    for (int i = 0; i < MM_SEEN; i++) turn_pair(&mm_seen[i].bg, &mm_seen[i].ink);
    turn_pair(&scr_bg, &scr_ink); turn_pair(&mm_cur_bg, &mm_cur_ink);
}
static void light_turns(void) {                             /* the one up now is made anew, in its place: no fade */
    if (lv_screen_active() == mm_scr && mm_items == home_items_now() && !fm.on) { light_turn(); screen_home(); return; }
    if (lv_screen_active() != mm_scr || mm_items != set_items || fm.on) return;
    if (mm_cur_bg) { scr_bg = mm_cur_bg; scr_ink = mm_cur_ink; }   /* this screen's, not the tapped circle's */
    light_turn(); mm_cur_bg = scr_bg; mm_cur_ink = scr_ink; screen_settings(NULL);
}
static void light_flip(lv_event_t *e) { bulb_press(light_turns); }
static int dome_at(void) { return flat ? -1 : set_dome; }
static void dome_pick(lv_event_t *e) { set_dome = menu_arg; setting_save_int("dome", set_dome); shade_tree(mm_scr); dome_now(mm_scr); }
static bool fps_on(void) { return fps_label != NULL; }
static void say_fall(char *b, size_t n, int v) { snprintf(b, n, "%d.%02d", v / 100, v % 100); }
static void say_pull(char *b, size_t n, int v) {            /* as the web app's pullText: 1 is the default */
    float g = 2500.0f / (v * v); int c = (int)lrintf(g * 100); if (g < 0.995f) snprintf(b, n, "0.%02d", c); else if (g < 9.95f) snprintf(b, n, "%d.%d", (int)lrintf(g * 10) / 10, (int)lrintf(g * 10) % 10); else snprintf(b, n, "%d", (int)lrintf(g));
}
static void say_tenths(char *b, size_t n, int v) { snprintf(b, n, "%d.%d", v / 10, v % 10); }
/* ---------------- Settings > Interaction ----------------
   The page of Screensaver with Fall time, Gravity, Elasticity and Inertia on it, and behind the numbers balls that fall as these say: "two balls drop, one on the left
   and one on the right of the carousel", "every time you make a change, a new one drops", "every time you tap, anywhere.. another one drops from that spot". Gravity and Fall time turn the one
   saved number, so they can't disagree. shared/styles.js drops; the web app's dropAt, dropSide, dropStep. */
#define IN_FALL_LO 10
#define IN_FALL_HI 160
#define DROP_R (STY_DROPS_R * LCD_R)
static struct { lv_obj_t *scr, *o[STY_DROPS_MOST], *wheel[4]; float x[STY_DROPS_MOST], y[STY_DROPS_MOST], vx[STY_DROPS_MOST], vy[STY_DROPS_MOST]; uint32_t t0, last, ms; int next, side, colour, first; bool still; lv_timer_t *t; } dr;
static int in_of(int k, int i) { return k == MENU_INTER_FALL ? IN_FALL_LO + 5 * i : k == MENU_INTER_GRAVITY ? IN_FALL_HI - 5 * i : k == MENU_INTER_ELASTICITY ? i : i + 1; }
static int in_at(int k) { return k == MENU_INTER_FALL ? (LV_CLAMP(IN_FALL_LO, set_fall, IN_FALL_HI) - IN_FALL_LO) / 5 : k == MENU_INTER_GRAVITY ? (IN_FALL_HI - LV_CLAMP(IN_FALL_LO, set_fall, IN_FALL_HI)) / 5 : k == MENU_INTER_ELASTICITY ? LV_CLAMP(0, set_elastic, 10) : LV_CLAMP(1, set_inertia, 5) - 1; }
static void in_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int k = (int)(intptr_t)ctx, v = in_of(k, i); if (k == MENU_INTER_FALL) say_fall(b, n, v); else if (k == MENU_INTER_GRAVITY) say_pull(b, n, v); else if (k == MENU_INTER_ELASTICITY) say_tenths(b, n, v); else snprintf(b, n, "%d", v); }
static void drop_at(float X, float Y, float vx) {            /* a ball lets go there; the oldest makes room */
    const float dx = X - LCD_R, dy = Y - LCD_R, d = LV_MAX(1.0f, hypotf(dx, dy)), m = LV_MIN(1.0f, (LCD_R - DROP_R - 6) / d); const int k = dr.next; dr.next = (k + 1) % STY_DROPS_MOST;
    const uint32_t page = lv_color_to_u32(NAVY) & 0xFFFFFF; uint32_t c; int tries = 0; do c = PAL(dr.colour++ % pal_n, 0); while (c == page && tries++ < pal_n);
    lv_obj_t *o = dr.o[k]; if (!o) { o = dr.o[k] = lv_obj_create(dr.scr); lv_obj_remove_style_all(o); lv_obj_set_size(o, (int)(2 * DROP_R), (int)(2 * DROP_R)); lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_style_opa(o, (lv_opa_t)(255 * STY_DROPS_INK), 0); lv_obj_move_to_index(o, 0); }
    lv_obj_set_style_bg_color(o, lv_color_mix(lv_color_hex(c), NAVY, (lv_opa_t)(255 * STY_DROPS_INK)), 0); lv_obj_set_style_opa(o, LV_OPA_COVER, 0);   /* mixed with the page and not see-through: the glass draws it as fast as any marble */
    dr.x[k] = LCD_R + dx * m; dr.y[k] = LCD_R + dy * m; dr.vx[k] = vx; dr.vy[k] = 0; dr.still = false; lv_obj_set_pos(o, (int)lrintf(dr.x[k] - DROP_R), (int)lrintf(dr.y[k] - DROP_R));
}
static void drop_side(bool push) {
    if (dr.last && lv_tick_elaps(dr.last) < STY_DROPS_GAP_MS) return;
    dr.last = lv_tick_get(); dr.side = dr.side == 1 ? -1 : 1; const float X = STY_DROPS_X * LCD_R, h = LCD_R * (1 - STY_DROPS_R) - 6; drop_at(LCD_R - dr.side * X, LCD_R - sqrtf(LV_MAX(0.0f, h * h - X * X)), push ? dr.side * STY_DROPS_PUSH * LCD_R * (.4f + .3f * set_inertia) : 0);
}
static void in_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx, v = in_of(k, i); int *const at = k == MENU_INTER_ELASTICITY ? &set_elastic : k == MENU_INTER_INERTIA ? &set_inertia : &set_fall; const bool new_ = *at != v; *at = v;
    if (new_) { if (k == MENU_INTER_FALL || k == MENU_INTER_GRAVITY) carousel_set(dr.wheel[k == MENU_INTER_FALL ? MENU_INTER_GRAVITY : MENU_INTER_FALL], in_at(k == MENU_INTER_FALL ? MENU_INTER_GRAVITY : MENU_INTER_FALL)); drop_side(k == MENU_INTER_INERTIA); }
    if (done) setting_save_int(k == MENU_INTER_ELASTICITY ? "elastic" : k == MENU_INTER_INERTIA ? "inertia" : "fall_time", v);
}
static void drop_tick(lv_timer_t *t) {
    if (!dr.scr || lv_screen_active() != dr.scr || fm.on) { dr.ms = dr.t0 = lv_tick_get(); return; }
    if (dr.first < 2 && lv_tick_elaps(dr.t0) >= (dr.first ? STY_DROPS_FIRST_MS : 0)) { dr.first++; dr.t0 = lv_tick_get(); dr.last = 0; drop_side(false); }
    const uint32_t ms = LV_CLAMP(1, lv_tick_elaps(dr.ms), 50); dr.ms = lv_tick_get(); if (dr.still) return;
    const float g = mo_gravity(), e = mo_bounce(), dt = .002f, R = LCD_R - DROP_R - 2, arc_y = DOME_TOP + DOME_R, near = DOME_R + DROP_R + 1, hop = sqrtf(2 * g * STY_MO_REST_HOP * LCD_R) + 2.5f * g * dt; const int n = (int)(ms + 1) / 2;
    for (int q = 0; q < n; q++) for (int i = 0; i < STY_DROPS_MOST; i++) if (dr.o[i]) {
        dr.vy[i] += g * dt; dr.x[i] += dr.vx[i] * dt; dr.y[i] += dr.vy[i] * dt; dr.vx[i] *= 1 - .25f * dt;
        for (int w = 0; w < 2; w++) {                       /* the edge of the glass, and the arc they come to lie on */
            const float dx = dr.x[i] - LCD_R, dy = dr.y[i] - (w ? arc_y : LCD_R), d = LV_MAX(.01f, hypotf(dx, dy)); if (w ? d >= near : d <= R) continue;
            const float ux = dx / d * (w ? -1 : 1), uy = dy / d * (w ? -1 : 1), v = dr.vx[i] * ux + dr.vy[i] * uy; dr.x[i] = LCD_R + dx / d * (w ? near : R); dr.y[i] = (w ? arc_y : LCD_R) + dy / d * (w ? near : R);
            if (v > 0) { const float b = v < hop && set_elastic < 10 ? 1 : 1 + e; dr.vx[i] -= b * v * ux; dr.vy[i] -= b * v * uy; dr.vx[i] *= .999f; }
        }
        for (int j = 0; j < i; j++) if (dr.o[j]) {          /* each other */
            const float dx = dr.x[i] - dr.x[j], dy = dr.y[i] - dr.y[j], d = LV_MAX(.01f, hypotf(dx, dy)); if (d >= 2 * DROP_R) continue;
            const float ux = dx / d, uy = dy / d, in = (2 * DROP_R - d) / 2, v = (dr.vx[i] - dr.vx[j]) * ux + (dr.vy[i] - dr.vy[j]) * uy; dr.x[i] += ux * in; dr.y[i] += uy * in; dr.x[j] -= ux * in; dr.y[j] -= uy * in;
            if (v < 0) { const float b = (-v < hop ? 1 : 1 + e) * v / 2; dr.vx[i] -= b * ux; dr.vy[i] -= b * uy; dr.vx[j] += b * ux; dr.vy[j] += b * uy; }
        }
    }
    bool moves = dr.first < 2; for (int i = 0; i < STY_DROPS_MOST; i++) if (dr.o[i]) { const int X = (int)lrintf(dr.x[i] - DROP_R), Y = (int)lrintf(dr.y[i] - DROP_R); if (X != lv_obj_get_x_aligned(dr.o[i]) || Y != lv_obj_get_y_aligned(dr.o[i])) { lv_obj_set_pos(dr.o[i], X, Y); moves = true; } moves |= fabsf(dr.vx[i]) + fabsf(dr.vy[i]) > 12; }
    static int calm; calm = moves ? 0 : calm + 1; dr.still = calm > 20;
}
static void drop_tap(lv_event_t *e) {                        /* a tap anywhere, on a number too */
    lv_point_t p; lv_indev_t *in = lv_indev_active(); if (!in || !dr.scr || lv_screen_active() != dr.scr || fm.on) return;
    lv_indev_get_point(in, &p); if (hypotf(p.x - LCD_R, p.y - (DOME_TOP + DOME_R)) > DOME_R) drop_at(p.x, p.y, 0);
}
static void drop_gone(lv_event_t *e) { if (dr.t) lv_timer_delete(dr.t); memset(&dr, 0, sizeof dr); }
/* ---------------- the clock ----------------
   The page of Screensaver: a row each for the month, the day, the hour and the minute. What is turned to is the time at once. A screen that needs the right time opens it with clock_ask(), where to go on afterwards. */
static struct { lv_obj_t *wheel[4], *utc; lv_timer_t *t; void (*next)(void); } ck;
static int month_days(int mon, int year) { static const uint8_t d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; const int y = year + 1900; return d[mon] + (mon == 1 && y % 4 == 0 && (y % 100 || y % 400 == 0)); }
static int ck_of(int k, const struct tm *t) { return k == 0 ? t->tm_mon : k == 1 ? t->tm_mday - 1 : k == 2 ? t->tm_hour : t->tm_min; }
static void ck_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int k = (int)(intptr_t)ctx; if (k == 0) snprintf(b, n, "%s", MENU_MONTHS[i]); else snprintf(b, n, k == 1 ? "%d" : "%02d", k == 1 ? i + 1 : i); }
static void ck_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx; struct tm t; clock_now(&t); if (ck_of(k, &t) == i && !done) return;
    if (k == 0) t.tm_mon = i; else if (k == 1) t.tm_mday = i + 1; else if (k == 2) t.tm_hour = i; else t.tm_min = i;
    const int most = month_days(t.tm_mon, t.tm_year); if (t.tm_mday > most) { t.tm_mday = most; carousel_set(ck.wheel[1], most - 1); } if (done) clock_set(&t);
}
static void ck_tick(lv_timer_t *q) { struct tm t; clock_now(&t); if (ck.utc) lv_obj_update_flag(ck.utc, LV_OBJ_FLAG_HIDDEN, !clock_utc()); for (int k = 0; k < 4; k++) if (carousel_turns(ck.wheel[k])) return; for (int k = 0; k < 4; k++) if (carousel_at(ck.wheel[k]) != ck_of(k, &t)) carousel_set(ck.wheel[k], ck_of(k, &t)); }   /* it goes on while the page is open */
static void ck_gone(lv_event_t *e) { if (ck.t) lv_timer_delete(ck.t); memset(&ck, 0, sizeof ck); }
static void ck_next(lv_event_t *e) { void (*f)(void) = ck.next; struct tm t; clock_now(&t); clock_set(&t); if (f) f(); }   /* going on says that it is right */
static void clock_page(void (*next)(void), lv_event_cb_t back, const char *word, void (*top)(lv_obj_t *s)) {   /* next: the setup or a screen that asked goes on there, with word at the side; back: and it has a way back; top: what stands in the title's place */
    lv_obj_t *s = new_screen(); if (top) top(s); else menu_heading(s, menu_title("clock"), MENU_TITLE_Y); if (ck.t) lv_timer_delete(ck.t); struct tm t; clock_now(&t);
    static const int n[4] = { 12, 31, 24, 60 }; for (int k = 0; k < 4; k++) ck.wheel[k] = wheel_row(s, k, MENU_CLOCK_WORDS[k], NULL, &(carousel){ .n = n[k], .loop = true, .runs = k == 3, .item = ck_item, .turned = ck_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, ck_of(k, &t));
    ck.utc = text(s, "UTC", &lv_font_montserrat_14, 60); lv_obj_set_style_text_color(ck.utc, TITLE, 0); lv_obj_align(ck.utc, LV_ALIGN_TOP_MID, 0, MENU_TITLE_Y + 16); lv_obj_update_flag(ck.utc, LV_OBJ_FLAG_HIDDEN, !clock_utc());   /* until somebody sets it */
    ck.next = next; ck.t = lv_timer_create(ck_tick, 1000, NULL); lv_obj_add_event_cb(s, ck_gone, LV_EVENT_DELETE, NULL);
    if (next) { if (back) add_back(s, back); else no_back(s, "clock_setup"); side_next(s, word, ck_next, false); } else { add_back(s, screen_set_extras); show_here(s, screen_clock); }
    show(s);
}
static void clock_ask(void (*next)(void)) { clock_page(next, NULL, "Next", NULL); }
static void screen_clock(lv_event_t *e) { clock_page(NULL, NULL, NULL, NULL); }
/* Display > Face: one page with a check box for each part, and he is at the top wearing what is checked, so each change shows on him at once
. He starts with eyebrows and a mouth. The boxes and their words are shared/menu.js face. */
typedef struct { const char *key, *label, *group; } check_box; static const check_box face_box[MENU_CHECKS_FACE_N] = MENU_CHECKS_FACE;
#define FACE_BOXES (ROOMY ? MENU_CHECKS_FACE_N : MENU_CHECKS_FACE_N - 2)   /* the last two are about his show, which a board without outside memory doesn't have */
static void face_logo(lv_obj_t *s);
/* a page of check boxes: shared/styles.js checks */
static void check_draw(lv_event_t *e) {                     /* the box, filled when it is checked, with its mark in the screen's own colour */
    lv_obj_t *o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); lv_layer_t *l = lv_event_get_layer(e); const bool on = lv_obj_has_state(o, LV_STATE_CHECKED);
    const int y = (a.y1 + a.y2 + 1) / 2 - STY_CHECK_BOX / 2; const lv_area_t b = { a.x1 + 8, y, a.x1 + 8 + STY_CHECK_BOX - 1, y + STY_CHECK_BOX - 1 };
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = STY_CHECK_RADIUS; d.bg_color = LIGHT; d.bg_opa = on ? LV_OPA_COVER : LV_OPA_TRANSP; d.border_color = LIGHT; d.border_width = STY_CHECK_LINE; lv_draw_rect(l, &d, &b); if (!on) return;
    static const float mark[3][2] = STY_CHECK_MARK; lv_draw_line_dsc_t n; lv_draw_line_dsc_init(&n); n.color = NAVY; n.width = STY_CHECK_LINE + 1; n.round_start = n.round_end = 1; const float cx = b.x1 + STY_CHECK_BOX / 2.0f, cy = b.y1 + STY_CHECK_BOX / 2.0f;
    for (int i = 0; i < 2; i++) { n.p1.x = cx + mark[i][0] * STY_CHECK_BOX; n.p1.y = cy + mark[i][1] * STY_CHECK_BOX; n.p2.x = cx + mark[i + 1][0] * STY_CHECK_BOX; n.p2.y = cy + mark[i + 1][1] * STY_CHECK_BOX; lv_draw_line(l, &n); }
}
/* The boxes go row by row; more rows than fit scroll up under him and fade out there, and the next one peeks out over the bottom arc. */
static void check_fade(lv_event_t *e) {
    lv_obj_t *p = lv_event_get_target(e); const int y = lv_obj_get_scroll_y(p);
    for (uint32_t i = 0; i < lv_obj_get_child_count(p); i++) { lv_obj_t *o = lv_obj_get_child(p, (int32_t)i); const float t = 1 + (lv_obj_get_style_y(o, 0) - y) / (STY_CHECK_ROW * 0.6f); const lv_opa_t a = (lv_opa_t)(255 * LV_CLAMP(0.0f, t, 1.0f)); if (lv_obj_get_style_opa(o, 0) != a) lv_obj_set_style_opa(o, a, 0); }
}
static lv_obj_t *check_page(lv_obj_t *s) {
    lv_obj_t *p = lv_obj_create(s); lv_obj_remove_style_all(p); const int top = (int)lrintf(LCD_R + STY_CHECK_Y - STY_CHECK_ROW / 2); lv_obj_set_pos(p, 0, top); lv_obj_set_size(p, 2 * LCD_R, 2 * LCD_R - top);
    lv_obj_set_style_pad_bottom(p, (int)lrintf(2 * LCD_R - top - STY_CHECK_SHOW * STY_CHECK_ROW), 0); lv_obj_set_scroll_dir(p, LV_DIR_VER); lv_obj_set_scrollbar_mode(p, LV_SCROLLBAR_MODE_OFF); lv_obj_remove_flag(p, LV_OBJ_FLAG_SCROLL_CHAIN | LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(p, check_fade, LV_EVENT_SCROLL, NULL); return p;
}
static lv_obj_t *check_make(lv_obj_t *p, int i, const char *label, bool on, lv_event_cb_t cb) {
    static const int cx[STY_CHECK_COLS] = STY_CHECK_X; const int row = i / STY_CHECK_COLS, c = i % STY_CHECK_COLS, w = (c + 1 < STY_CHECK_COLS ? cx[c + 1] - cx[c] : 150 - cx[c]);   /* the last column has the room to the circle's side */
    lv_obj_t *o = lv_obj_create(p); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(o, w, (int)STY_CHECK_ROW); lv_obj_set_pos(o, LCD_R + cx[c] - 8, (int)lrintf(row * STY_CHECK_ROW)); if (on) lv_obj_add_state(o, LV_STATE_CHECKED);
    lv_obj_add_event_cb(o, check_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    lv_obj_t *l = lv_label_create(o); lv_label_set_text(l, label); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, 8 + STY_CHECK_BOX + STY_CHECK_GAP, 0);
    return o;
}
static int face_key(const char *key) { int k = 0; while (k < F_N && strcmp(FACE_KEY[k], key)) k++; return k; }
static void face_keep(void) { for (int i = 0; i < F_N; i++) setting_save_int(FACE_KEY[i], face_set[i]); }   /* all of them, so that what he didn't touch stays as it was then, whatever a new version starts with */
static void face_put(lv_obj_t *o, int i, int on) { const int k = face_key(face_box[i].key); if (k == F_N || face_set[k] == on) return; face_set[k] = on; face_keep(); lv_obj_set_state(o, LV_STATE_CHECKED, on); lv_obj_invalidate(o); }
static void face_flip(lv_event_t *e) {                      /* of a group, only one is checked at a time */
    lv_obj_t *o = lv_event_get_target(e), *p = lv_obj_get_parent(o); const int i = (int)(intptr_t)lv_event_get_user_data(e), k = face_key(face_box[i].key), on = k < F_N && !face_set[k]; click_play();
    if (on && face_box[i].group) for (int j = 0; j < FACE_BOXES; j++) if (j != i && face_box[j].group && !strcmp(face_box[j].group, face_box[i].group)) face_put(lv_obj_get_child(p, j), j, 0);
    face_put(o, i, on); face_logo(lv_obj_get_screen(o));
}
static void screen_face(lv_event_t *e) {
    lv_obj_t *s = new_screen(), *p = check_page(s);
    for (int i = 0; i < FACE_BOXES; i++) { const int k = face_key(face_box[i].key); check_make(p, i, face_box[i].label, k < F_N && face_set[k], face_flip); }
    lv_obj_update_layout(p); if (lv_obj_get_scroll_bottom(p) > 3) { pad_room(); arc_turns(1, p, aw_list, aw_list_to); }   /* more rows than fit */
    add_back(s, screen_set_extras); face_logo(s); show_here(s, screen_face); show(s);
}
/* What is there to try things out, and nobody needs: Extras > Advanced */
static void screen_advanced(lv_event_t *e) {
    static const menu_do does[] = { { "letters", letters_flip, 0, letters_on }, { "hand", hand_flip, 0, hand_on }, { "sign_now", sign_now_flip, 0, sign_now_on }, { "screensaver", screen_set_saver, 0 }, { "circle_size", screen_edges, 0 }, { "dome", dome_pick, 0, NULL, NULL, dome_at }, { "shading", screen_shading, 0 }, { "fps", fps_toggle, 0, fps_on }, { "interaction", screen_interaction, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("advanced", does, MENU_N(does), it, MM_MAX - 1); for (int i = 0; flat && i < n; i++) if (it[i].go == screen_shading) { memmove(it + i, it + i + 1, (n - i - 1) * sizeof *it); n--; }   /* nothing to shade with Flat look */
    it[n++] = menu_back(screen_set_extras); lv_obj_t *s = new_screen(); marble_menu(s, menu_title("advanced"), it, n, NULL); show(s);
}
/* Beside Fall time */
static void screen_interaction(lv_event_t *e) {
    lv_obj_t *s = new_screen(); menu_heading(s, menu_title("interaction"), MENU_TITLE_Y); if (dr.t) lv_timer_delete(dr.t);
    memset(&dr, 0, sizeof dr); dr.scr = s; dr.ms = dr.t0 = lv_tick_get(); lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(s, drop_tap, LV_EVENT_SHORT_CLICKED, NULL); lv_obj_add_event_cb(s, drop_gone, LV_EVENT_DELETE, NULL);
    for (int i = 0; i < 4; i++) { const int most = i == MENU_INTER_ELASTICITY ? 11 : i == MENU_INTER_INERTIA ? 5 : (IN_FALL_HI - IN_FALL_LO) / 5 + 1;
        dr.wheel[i] = wheel_row(s, i, MENU_INTER_WORDS[i], i == MENU_INTER_FALL ? "seconds" : NULL, &(carousel){ .n = most, .item = in_item, .turned = in_turned, .ctx = (void *)(intptr_t)i, .ink = LIGHT }, in_at(i)); lv_obj_add_event_cb(dr.wheel[i], drop_tap, LV_EVENT_SHORT_CLICKED, NULL); }
    add_back(s, screen_advanced); dr.t = lv_timer_create(drop_tick, 16, NULL); show_here(s, screen_interaction); show(s);
}
/* ---------------- delete the seed, erase the card, factory reset ---------------- */
/* Each one says what goes and what that means, then needs the button held for 3 seconds while a ring fills
   round the edge, so it can't happen by a stray tap. The seed file is overwritten with zeros before it is
   deleted, and the keys are wiped from the puck's memory. An SD card moves its blocks about inside, so an
   old copy may still sit in its chips: for full certainty, keep the card safe or destroy it. */
static int wipe_what;                                     /* 0 the seed, 1 the whole card, 2 factory reset */
static int reset_card;                                    /* factory reset: 0 keep the card, 1 delete the seed, 2 erase the card */
static lv_obj_t *wipe_btn;
static int wipe_ms;
static void forget_keys(void) {
    memzero(&master, sizeof master); memzero(&edm, sizeof edm);
    have_seed = false; fingerprint = 0; seed_once = false; him_tell(NULL, 0);   /* no news of a wallet that is gone */
    memzero(seed_words, sizeof seed_words); memzero(seed_pass, sizeof seed_pass);
    if (pending_text) { memzero(pending_text, strlen(pending_text)); free(pending_text); pending_text = NULL; }
}
static void wipe_now(void) {
    bool ok = true;
    /* wipe_what 0: the seed inside the puck; 1: the SD card; 2: factory reset, with reset_card 0 keep the seed,
       1 delete it, 2 delete it and erase the SD card too */
    if (wipe_what == 0) { ok = puck_seed_wipe(); forget_keys(); }
    else if (wipe_what == 1) ok = sd_format();
    if (wipe_what == 2) {                                 /* every setting back as it came, then start again */
        bool card_ok = reset_card < 2 || (sd_ok() && sd_format());
        ok = puck_settings_reset(reset_card == 0) && card_ok;
        if (reset_card) forget_keys();
        lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_WORK);
        text(c, ok ? "Reset" : "Reset, but the card was not erased", &lv_font_montserrat_20, 240);
        text(c, "Restarting", &lv_font_montserrat_16, 240);
        no_back(s, "restarting"); show(s); lv_refr_now(NULL);
        vTaskDelay(pdMS_TO_TICKS(1200));
        esp_restart();
    }
    if (!ok) { screen_note(MOOD_CARE, "Not done", wipe_what == 1 ? "The SD card could not be erased. Check it is in properly and try again." : "The seed could not be deleted from Jonemo. Try again.", screen_set_seed); return; }
    screen_note(MOOD_GOOD, wipe_what == 1 ? "SD card erased" : "Seed deleted", wipe_what == 1 ? "The SD card is empty now. Your words on paper still bring your keys back." :
                "The keys are gone from Jonemo. Your words on paper still bring them back.", screen_set_seed);
}
static void wipe_tick(lv_timer_t *t) {
    bool down = wipe_btn && lv_obj_has_state(wipe_btn, LV_STATE_PRESSED);
    wipe_ms = down ? wipe_ms + 50 : 0;
    held_at(down ? wipe_ms / 3000.0f : -1, "Keep holding");
    if (wipe_ms >= 3000) { lv_timer_delete(wipe_timer); wipe_timer = NULL; wipe_btn = NULL; wipe_now(); }
}
static void wipe_leave(lv_event_t *e) { if (wipe_timer) { lv_timer_delete(wipe_timer); wipe_timer = NULL; } wipe_btn = NULL; if (wipe_what == 2) { menu_arg = 2; screen_wipe(NULL); } else screen_set_seed(NULL); }   /* one screen back */
#if !ROOMY
static const char *rec_too(void) { return ""; }
#endif
static void wipe_confirm(void) {
    static const char *title[3] = { "Delete the seed?", "Erase the SD card?", "Factory reset?" };
    char b[400];
    static const char *const say[5] = { MENU_WIPE_SEED, MENU_WIPE_CARD, MENU_WIPE_RESET_KEEP, MENU_WIPE_RESET_SEED, MENU_WIPE_RESET_ALL }; const int k = wipe_what == 2 ? 2 + reset_card : wipe_what;
    snprintf(b, sizeof b, say[k], k == 1 || k == 4 ? rec_too() : "");
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CARE);   /* ends above the hold button, so nothing covers it */
    held_title(c, title[wipe_what], &lv_font_montserrat_20);
    text(c, b, &lv_font_montserrat_16, 250);                 /* plain words in the screen's own colours, no card, and all of them in view */
    wipe_btn = round_main(s, MENU_WIPE_HOLD, wipe_leave, LV_EVENT_SHORT_CLICKED);
    lv_obj_remove_event_cb(wipe_btn, wipe_leave);         /* a short tap does nothing here: only holding counts */
    add_back(s, wipe_leave);
    wipe_ms = 0;
    show(s);                                               /* he is quiet here: the page says it all */
    wipe_timer = lv_timer_create(wipe_tick, 50, NULL);
}
static void reset_pick(lv_event_t *e) { reset_card = menu_arg; wipe_confirm(); }
static const menu_do reset_does[] = { { "keep_seed", reset_pick, 0 }, { "delete_seed", reset_pick, 1 }, { "delete_all", reset_pick, 2 } };
static EXT_RAM_BSS_ATTR menu_item reset_items[MM_MAX]; static int reset_n;
static void screen_wipe(lv_event_t *e) {
    wipe_what = menu_arg;
    if (wipe_what == 2) {                                 /* first: what happens to the card */
        lv_obj_t *s = new_screen();
        reset_n = menu_from("factory_reset", reset_does, MENU_N(reset_does), reset_items, MM_MAX - 1); reset_items[reset_n++] = menu_back(screen_set_seed);
        marble_menu(s, menu_title("factory_reset"), reset_items, reset_n, "Settings go back. And the seed?");
        show(s);
        return;
    }
    if (wipe_what == 1 && !sd_check()) { screen_note(MOOD_HUH, "No SD card", "Put the SD card in first.", screen_set_seed); return; }
    if (wipe_what == 0 && !puck_seed_exists() && !have_seed) { screen_note(MOOD_HUH, "No seed", "Jonemo holds no seed.", screen_set_seed); return; }
    wipe_confirm();
}

static int settings_rows(menu_item *to) { int n = menu_from("settings", set_does, MENU_N(set_does), to, MM_MAX - 1); to[n++] = menu_back(done_cb); return n; }
/* Its circles are as large as the room under its name lets them be, which map_lay finds by trying: five times over, 0.9 seconds in all. So it is worked out during the opening, one size at a time, beside everything else */
static void settings_soon(lv_timer_t *t) {
    static float small = 1; static int k; if (map_soon(set_items, set_n = settings_rows(set_items), small)) { small *= .95f; if (++k > 5) lv_timer_delete(t); }
}
static void screen_settings(lv_event_t *e) {
    if (!scr_bg) {                                          /* swiped to from Home: the colours of Home's Settings marble, as when it is tapped */
        const menu_screen *h = menu_find(have_seed ? "home_kept" : "home");
        for (int i = 0; h && i < h->n; i++) if (!strcmp(h->items[i].id, "settings")) {
            const uint32_t *c = mm_place(h->items[i].ci); bool v = h->items[i].inv; scr_bg = c[v ^ set_light]; scr_ink = c[!v ^ set_light]; }
    }
    lv_obj_t *s = new_screen();
    set_n = settings_rows(set_items);
    marble_menu(s, menu_title("settings"), set_items, set_n, NULL);   /* The version is in Extras > About */
    show(s);
}

/* ---------------- start-up ---------------- */
/* The puck mark, with a little physics. The ring draws itself, the ball falls onto it and settles centred on
   the line, and "puck" shows inside. Then the ring grows, its line passes over the ball, the ball falls through
   the middle and bounces on the inside of the growing ring, losing a little each bounce, until the ring is past
   the round edge and the ball drops out of sight. Real gravity and bounces, worked out step by step. */
#define G_PX (mk.loop ? 2200.0f : STY_OPEN_GRAVITY)    /* gravity, pixels per second squared; the opening's times and speeds are shared/styles.js opening */
typedef struct {
    lv_obj_t *ring, *ball, *name;
    lv_timer_t *timer;
    lv_obj_t *two;                                         /* his other eye, when the first ball has split */
    uint32_t t0, last, t1;                                 /* t1: since when they gather, 0 before */
    float x, y, vx, vy, r, energy, bx, by, br;             /* bx, by, br: where the first ball was then */
    bool inside, loop, out, small[2];
    void (*done)(void);
} mark_t;
static mark_t mk;
/* The screensaver: every few seconds a ball gets a sudden kick and flies up hard, nearly to the
   top, then slowly settles back. Two more balls in the palette's colours bounce with it and off each other. */
#define SV_N 2
static lv_obj_t *sv_o[SV_N]; static bool sv_free[SV_N];   /* free: in the opening, out of the first ball and moving by itself */
static float sv_x[SV_N], sv_y[SV_N], sv_vx[SV_N], sv_vy[SV_N], sv_kick[SV_N + 1], mk_base;
static const float sv_r[SV_N] = { 17, 12 };
static float fs_at(int k) { static const float AT[4][2] = STY_FIRST_AT; return fs_t0 ? LV_CLAMP(0.0f, ((float)lv_tick_elaps(fs_t0) - AT[k][0]) / (AT[k][1] - AT[k][0]), 1.0f) : 1; }
static float mk_ease(float x) { x = x < 0 ? 0 : x > 1 ? 1 : x; return x * x * (3 - 2 * x); }
#define MK_GROW (mk.loop ? 2000.0f : STY_OPEN_GROW_MS)   /* ms: when the ring starts to grow */
#define MK_SAVER_R 150                             /* the screensaver's ring stops growing here, just inside the edge */
static float mk_radius(float ms) {
    float t = (ms - MK_GROW) / 1000.0f;
    if (t <= 0) return MARK_R;
    if (mk.loop) return MARK_R + (MK_SAVER_R - MARK_R) * mk_ease(t / 1.2f);
    static const float g[2] = STY_OPEN_GROW; return MARK_R + g[0] * t + g[1] * t * t;
}
/* The ball's size. Style 0: always 26. Style 1: once it is inside the ring it swells to 60 and back, again and
   again. Style 2: it grows with the ring, up to the size of a round button (120), and in the screensaver it
   swells and shrinks slowly between 26 and 120. */
static int mk_style = 1;                           /* The ball grows and shrinks (style 1) */
static float mk_ball(float ms) {
    float t = (ms - MK_GROW) / 1000.0f;
    if (mk_style == 0 || t <= 0) return BALL;
    if (!mk.loop) return BALL + STY_OPEN_SWELL_PX * (0.5f - 0.5f * cosf(t * 6283.2f / STY_OPEN_SWELL_MS));   /* the opening: it swells once, and the others come out of it */
    if (mk_style == 1) return BALL + 34 * (0.5f - 0.5f * cosf(t * 6.2832f / 1.2f));
    if (mk.loop) return BALL + 94 * (0.5f - 0.5f * cosf(t * 6.2832f / 4.0f));
    float d = BALL + (mk_radius(ms) - MARK_R) * 0.6f;
    return d > 120 ? 120 : d;
}
static void mk_reset(void) {
    mk.t0 = mk.last = lv_tick_get();
    mk.x = LCD_R; mk.y = -40; mk.vx = mk.vy = 0; mk.r = MARK_R; mk.inside = false; mk.t1 = 0;
}
static void mk_physics(float ms, float dt) {
    float r = mk_radius(ms), rdot = (mk_radius(ms + 1) - r) * 1000;
    if (ms < (mk.loop ? 560 : STY_OPEN_DROP_MS)) { mk.x = LCD_R; mk.y = -40; mk.vx = mk.vy = 0; return; }   /* the ball waits above the screen while the ring draws */
    mk.vy += G_PX * dt; mk.x += mk.vx * dt; mk.y += mk.vy * dt;
    float dx = mk.x - LCD_R, dy = mk.y - MARK_Y, d = sqrtf(dx * dx + dy * dy);
    if (d < 0.01f) return;
    float nx = dx / d, ny = dy / d;
    if (ms < MK_GROW) {                            /* on the outside: the ball sits centred on the line */
        if (d < r) {
            float vn = mk.vx * nx + mk.vy * ny;
            mk.x = LCD_R + nx * r; mk.y = MARK_Y + ny * r;
            if (vn < 0) { vn = vn > -60 ? vn : vn * 1.45f; mk.vx -= vn * nx; mk.vy -= vn * ny; }   /* bounce back at 0.45, rest when slow */
        }
        return;
    }
    if (!mk.inside) {                              /* the ring has started to grow: the ball comes off the top */
        mk.inside = d < r - 18;
        if (mk.inside) { mk.energy = 0.5f * (mk.vx * mk.vx + mk.vy * mk.vy) - G_PX * mk.y + 0.5f * 260 * 260; mk_base = mk.energy; }   /* the screensaver keeps this much, plus a lift */
        if (mk.vx == 0) mk.vx = 35;                /* a slight nudge, so it doesn't bounce straight up and down */
        return;
    }
    float in = r - 5 - mk_ball(ms) / 2.0f;         /* inside edge of the 10 px line, less the ball */
    if (mk.loop) {
        if (ms > sv_kick[SV_N]) {                  /* a sudden kick: up hard, nearly to the top of the ring */
            float top = MARK_Y - in * (0.75f + lv_rand(0, 20) / 100.0f), h = mk.y - top;
            if (h > 20) { mk.vy = -sqrtf(2 * G_PX * h); mk.vx += (float)lv_rand(0, 500) - 250; }
            mk.energy = 0.5f * (mk.vx * mk.vx + mk.vy * mk.vy) - G_PX * mk.y;
            sv_kick[SV_N] = ms + 1500 + lv_rand(0, 2500);
        }
        mk.energy -= (mk.energy - mk_base) * dt * 0.35f;   /* and it slowly settles back to its usual bounce */
    }
    {
        for (int k = 0; k < SV_N; k++) {           /* the other balls */
            if (!sv_o[k] || (!mk.loop && !sv_free[k])) continue;
            sv_vy[k] += G_PX * dt; sv_x[k] += sv_vx[k] * dt; sv_y[k] += sv_vy[k] * dt;
            float ex = sv_x[k] - LCD_R, ey = sv_y[k] - MARK_Y, ed = sqrtf(ex * ex + ey * ey), lim = r - 5 - sv_r[k];
            if (ed > lim && ed > 0.01f) {
                float ux = ex / ed, uy = ey / ed, vn = sv_vx[k] * ux + sv_vy[k] * uy;
                sv_x[k] = LCD_R + ux * lim; sv_y[k] = MARK_Y + uy * lim;
                if (vn > 0) { sv_vx[k] -= 1.9f * vn * ux; sv_vy[k] -= 1.9f * vn * uy; }
            }
            if (mk.loop && ms > sv_kick[k]) {
                float top = MARK_Y - lim * (0.7f + lv_rand(0, 25) / 100.0f), h = sv_y[k] - top;
                if (h > 20) { sv_vy[k] = -sqrtf(2 * G_PX * h); sv_vx[k] += (float)lv_rand(0, 600) - 300; }
                sv_kick[k] = ms + 1200 + lv_rand(0, 2800);
            }
            float bx[SV_N + 1], by[SV_N + 1], br[SV_N + 1]; int nb = 0;   /* bump into the main ball and each other */
            bx[nb] = mk.x; by[nb] = mk.y; br[nb++] = mk_ball(ms) / 2;
            for (int j = 0; j < SV_N; j++) if (j != k && sv_o[j] && (mk.loop || sv_free[j])) { bx[nb] = sv_x[j]; by[nb] = sv_y[j]; br[nb++] = sv_r[j]; }
            for (int j = 0; j < nb; j++) {
                float cx = sv_x[k] - bx[j], cy = sv_y[k] - by[j], cd = sqrtf(cx * cx + cy * cy), m = sv_r[k] + br[j];
                if (cd < m && cd > 0.01f) {
                    float ux = cx / cd, uy = cy / cd, vn = sv_vx[k] * ux + sv_vy[k] * uy;
                    sv_x[k] = bx[j] + ux * m; sv_y[k] = by[j] + uy * m;
                    if (vn < 0) { sv_vx[k] -= 1.8f * vn * ux; sv_vy[k] -= 1.8f * vn * uy; }
                    if (j == 0) { float vm = mk.vx * ux + mk.vy * uy; if (vm > 0) { mk.vx -= 0.6f * vm * ux; mk.vy -= 0.6f * vm * uy; } }
                }
            }
        }
    }
    if (r < 230 && d > in) {
        float vrel = mk.vx * nx + mk.vy * ny - rdot;
        mk.x = LCD_R + nx * in; mk.y = MARK_Y + ny * in;
        if (vrel > 0) {
            if (!mk.loop) { mk.vx -= 1.75f * vrel * nx; mk.vy -= 1.75f * vrel * ny; }   /* 0.75 of the speed back */
            else {                                 /* the screensaver: a full bounce, the speed set so it never runs down */
                mk.vx -= 2 * vrel * nx; mk.vy -= 2 * vrel * ny;
                float k = 2 * (mk.energy + G_PX * mk.y), v = sqrtf(mk.vx * mk.vx + mk.vy * mk.vy);
                if (k > 0 && v > 1) { float f = sqrtf(k) / v; mk.vx *= f; mk.vy *= f; }
            }
        }
    }
}
/* In the opening a coloured ball slides out from behind the first one, growing to its size as it comes, and then moves on by itself:
   every ball is seen coming from somewhere. */
static void mk_split(int k, float ms, float br) {
    static const float at[SV_N] = STY_OPEN_SPLIT_MS, way[SV_N][2] = { { 0.8f, -0.6f }, { -0.8f, -0.6f } }; float r = sv_r[k];
    if (!sv_free[k]) {
        const float t = (ms - STY_OPEN_GROW_MS - at[k]) / STY_OPEN_SLIDE_MS; if (!mk.inside || t <= 0) return;
        const float e = mk_ease(t), d = (br - r * STY_OPEN_FROM) + (r * (1 + STY_OPEN_FROM) + 1) * e; r *= STY_OPEN_FROM + (1 - STY_OPEN_FROM) * e;
        sv_x[k] = mk.x + way[k][0] * d; sv_y[k] = mk.y + way[k][1] * d; const float dx = sv_x[k] - LCD_R, dy = sv_y[k] - MARK_Y, f = sqrtf(dx * dx + dy * dy), lim = mk.r - 5 - r; if (f > lim) { sv_x[k] = LCD_R + dx * lim / f; sv_y[k] = MARK_Y + dy * lim / f; }
        lv_obj_remove_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN); lv_obj_set_size(sv_o[k], (int)lrintf(2 * r), (int)lrintf(2 * r));
        if (t >= 1) { sv_free[k] = true; sv_vx[k] = mk.vx + way[k][0] * STY_OPEN_SPEED; sv_vy[k] = mk.vy + way[k][1] * STY_OPEN_SPEED; }
    }
    lv_obj_set_pos(sv_o[k], (int)lrintf(sv_x[k] - r), (int)lrintf(sv_y[k] - r));
}
static void mk_tick(lv_timer_t *t) {
    uint32_t now = lv_tick_get();
    float ms = (float)(uint32_t)(now - mk.t0), step = (uint32_t)(now - mk.last) / 1000.0f;
    mk.last = now;
    for (float done = 0; done < step; done += 0.004f) mk_physics(ms - (step - done) * 1000, LV_MIN(0.004f, step - done));
    mk.r = mk_radius(ms);
    lv_obj_set_size(mk.ring, (int)(2 * (mk.r + 5)), (int)(2 * (mk.r + 5))); lv_obj_center(mk.ring);
    lv_arc_set_value(mk.ring, (int)(360 * mk_ease(ms / (mk.loop ? 700.0f : STY_OPEN_RING_MS))));
    int bd = (int)lrintf(mk_ball(ms));
    lv_obj_set_size(mk.ball, bd, bd);
    lv_obj_set_pos(mk.ball, (int)lrintf(mk.x) - bd / 2, (int)lrintf(mk.y) - bd / 2);
    for (int k = 0; k < SV_N; k++) if (sv_o[k]) {
        if (!mk.loop) { mk_split(k, ms, bd / 2.0f); continue; }
        if (mk.inside && ms > MK_GROW + 600) lv_obj_remove_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN);
        else { sv_x[k] = mk.x; sv_y[k] = mk.y; sv_vx[k] = k ? -220 : 260; sv_vy[k] = -300; }   /* they come out of the main ball */
        lv_obj_set_pos(sv_o[k], (int)lrintf(sv_x[k] - sv_r[k]), (int)lrintf(sv_y[k] - sv_r[k]));
    }
    float name = mk_ease((ms - 900) / 400.0f) * (1 - mk_ease((ms - MK_GROW) / 250.0f));
    lv_obj_set_style_opa(mk.name, (lv_opa_t)(255 * name), 0);
    if (!mk.loop && !mk.t1 && mk.r >= LCD_R - 8 && mk.done == screen_home) {   /* the ring is the screen's edge now: its balls gather where he will be, and the first one splits into his eyes */
        mk.t1 = now; mk.bx = mk.x; mk.by = mk.y; mk.br = bd / 2.0f; mk.out = hypotf(mk.x - LCD_R, mk.y - LCD_R) > LCD_R + mk.br; if (mk.out) { mk.bx = mk.by = LCD_R; mk.br = 1; }
        lv_obj_add_flag(mk.ring, LV_OBJ_FLAG_HIDDEN); for (int k = 0; k < SV_N; k++) mk.small[k] = sv_o[k] && !lv_obj_has_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN) && !mk.out; fs_t0 = now ? now : 1;
        mk.two = lv_obj_create(lv_obj_get_parent(mk.ball)); lv_obj_remove_style_all(mk.two); lv_obj_set_style_radius(mk.two, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(mk.two, LIGHT, 0); lv_obj_set_style_bg_opa(mk.two, LV_OPA_COVER, 0); lv_obj_add_flag(mk.two, LV_OBJ_FLAG_HIDDEN);
    }
    if (mk.t1) {
        const float g = ease_soft(fs_at(FS_GATHER)), h = ease_soft(fs_at(FS_SPLIT)), X = lay.head.x, Y = lay.head.y, E = lay.eye, r = mixf(mk.br, E, .5f * g + .5f * h);
        for (int k = 0; k < SV_N; k++) if (sv_o[k]) { const float q = sv_r[k] * (1 - .7f * g); lv_obj_update_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN, !mk.small[k] || g >= 1); lv_obj_set_size(sv_o[k], (int)lrintf(2 * q), (int)lrintf(2 * q)); lv_obj_set_pos(sv_o[k], (int)lrintf(mixf(sv_x[k], X, g) - q), (int)lrintf(mixf(sv_y[k], Y, g) - q)); }
        lv_obj_t *const both[2] = { mk.ball, mk.two }; lv_obj_update_flag(mk.two, LV_OBJ_FLAG_HIDDEN, h <= 0); for (int k = 0; k < 2; k++) { lv_obj_set_size(both[k], (int)lrintf(2 * r), (int)lrintf(2 * r)); lv_obj_set_pos(both[k], (int)lrintf(mixf(mk.bx, X, g) + (k ? 1 : -1) * STY_FACE_APART * E * h - r), (int)lrintf(mixf(mk.by, Y, g) - r)); }
        if (h < 1) return;
        mm_hand.x = X; mm_hand.y = Y;                       /* Home's circles come out from behind him */
        lv_timer_delete(mk.timer); mk.timer = NULL;
        mm_hand.on = true; mk.t1 = 0; eye_sleep = 0;
        show_anim = LV_SCR_LOAD_ANIM_NONE;                 /* no fade: one movement from the splash into Home */
        lv_display_trigger_activity(NULL);                 /* the time to the screensaver starts now, not at power on: it began a second after the opening */
        screen_home(); smi_high();
        return;
    }
    if ((mk.y > 2 * LCD_R + BALL && mk.r > 200) || (!mk.loop && ms > 7000)) {   /* gone off the bottom */
        if (mk.loop) mk_reset();                   /* should not happen: the screensaver's ring keeps the ball in */
        else { void (*d)(void) = mk.done; lv_timer_delete(mk.timer); mk.timer = NULL; if (d) d(); }
    }
}
static void mk_gone(lv_event_t *e) { if (mk.timer) { lv_timer_delete(mk.timer); mk.timer = NULL; } for (int k = 0; k < SV_N; k++) sv_o[k] = NULL; }   /* its screen went away */
static void mk_make(lv_obj_t *parent, bool loop, void (*done)(void)) {
    mk.ring = lv_arc_create(parent);
    lv_obj_add_event_cb(mk.ring, mk_gone, LV_EVENT_DELETE, NULL);
    lv_arc_set_rotation(mk.ring, 270); lv_arc_set_bg_angles(mk.ring, 0, 360); lv_arc_set_range(mk.ring, 0, 360); lv_arc_set_value(mk.ring, 0);
    lv_obj_remove_style(mk.ring, NULL, LV_PART_KNOB); lv_obj_remove_flag(mk.ring, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_opa(mk.ring, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_arc_color(mk.ring, LIGHT, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(mk.ring, 10, LV_PART_INDICATOR);
    mk.ball = lv_obj_create(parent);
    lv_obj_set_size(mk.ball, BALL, BALL); lv_obj_set_style_radius(mk.ball, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(mk.ball, LIGHT, 0); lv_obj_set_style_border_width(mk.ball, 0, 0); lv_obj_set_style_pad_all(mk.ball, 0, 0);
    lv_obj_remove_flag(mk.ball, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    mk.name = text(parent, "", &lv_font_montserrat_28, 200);   /* The mark alone, no word (the name is not final) */
    lv_obj_set_style_text_letter_space(mk.name, 4, 0); lv_obj_set_style_text_color(mk.name, LIGHT, 0);
    lv_obj_align(mk.name, LV_ALIGN_CENTER, 2, 0);
    for (int k = 0; k < SV_N; k++) {
        sv_o[k] = NULL;
        lv_obj_t *o = sv_o[k] = lv_obj_create(parent);   /* the screensaver's balls, and the splash's, which become Home's marbles */
        lv_obj_remove_style_all(o);
        lv_obj_set_size(o, (int)(2 * sv_r[k]), (int)(2 * sv_r[k]));
        lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(o, lv_color_hex(PAL((k + 1) % pal_n, 0)), 0); ball_make(o, (int)(2 * sv_r[k]));
        lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE); sv_free[k] = false; if (!loop) lv_obj_move_background(o);   /* the opening's come out from behind the first */
    }
    mk.loop = loop;
    for (int k = 0; k <= SV_N; k++) sv_kick[k] = MK_GROW + 2500 + k * 900;
    mk.done = done;
    mk_reset();
    if (mk.timer) lv_timer_delete(mk.timer);
    mk.timer = lv_timer_create(mk_tick, 16, NULL);
    mk_tick(mk.timer);
}
static void mk_stop(void) { if (mk.timer) { lv_timer_delete(mk.timer); mk.timer = NULL; } }
static void home_ready(void); static lv_obj_t *hv_none;       /* a screen without him: the opening */
static void hv_none_gone(lv_event_t *e) { if (hv_none == lv_event_get_target(e)) hv_none = NULL; }   /* else a later screen that gets its place in the memory would be without him */
static void screen_splash(void) {
    home_ready();   /* where Home's circles come to rest takes 70 ms the first time: now, and not in the middle of the opening */
    lv_obj_t *s = new_screen();
    no_back(s, "splash");
    mk_make(s, false, screen_home); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);
    show(s); wake_first = true;
}

/* ---------------- the guided flow (docs/FLOW.md) ----------------
   Each step says at the top where the next thing happens, ON THE PUCK or ON THE PHONE, then the one thing to
   do, with one main button. */
static lv_obj_t *step_label(lv_obj_t *s, const char *where) {
    lv_obj_t *l = text(s, where, &lv_font_montserrat_12, 200);
    lv_obj_set_style_text_letter_space(l, 2, 0);
    lv_obj_set_style_text_color(l, SOFT, 0);
    lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 54);              /* his eyes stand over it, below the shine at the edge */
    foot_l = l; foot_scr = s;                              /* it makes way while he speaks, as the line under a name does */
    return l;
}
static lv_obj_t *step_screen(const char *where, const char *title, const char *line) {
    lv_obj_t *s = new_screen();
    step_label(s, where);
    lv_obj_t *c = body(s, PILL_Y - 6);
    lv_obj_set_style_pad_top(c, 27, 0);
    text(c, title, &lv_font_montserrat_28, 240);
    text(c, line, &lv_font_montserrat_16, 272);
    return s;
}
static void flow_ready(lv_event_t *e);
static void flow_wipe_ask(lv_event_t *e);
static void flow_watch_back(lv_event_t *e) { flow_watch_ask(); }
static void flow_show_watch(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR char vk[1200];
    if (!view_key(&master, vk, sizeof vk)) { screen_error("Watch key", "Could not make the watch key."); return; }
    qr_back = flow_watch_back; qr_next = flow_ready;
    qr_line = GD_S_WATCH_KEY; screen_qr(MENU_CODE_WATCH, vk, MENU_CODE_WATCH_LOW);
}
static void flow_watch_ask(void) {
    lv_obj_t *s = step_screen("ON THE PHONE", "Watch key", "Does Jonemo on your phone have this watch key yet?");
    pill(s, "The phone has it", flow_ready, LV_EVENT_CLICKED);
    round_main(s, "Show the watch key", flow_show_watch, LV_EVENT_CLICKED);
    add_back(s, done_cb);
    show(s);
}
static void flow_ready(lv_event_t *e) {
    lv_obj_t *s = step_screen("ON THE PHONE", "Sign a transaction", "In Jonemo on your phone, create it and tap Play to Jonemo. Then tap Listen.");
    if (seed_once) pill(s, "Wipe Jonemo", flow_wipe_ask, LV_EVENT_CLICKED);   /* a kept seed has Listen alone: Back is Home */
    round_main(s, "Listen", listen_pay, LV_EVENT_CLICKED);
    add_back(s, done_cb);                                   /* A way back, to Home */
    guide_here(GD_S_FLOW_READY); show(s);
}
static void flow_empty(void) {
    lv_obj_t *s = step_screen("ON JONEMO", "Jonemo is empty", "The seed is wiped from Jonemo. You can turn it off, or bring your seed again for another transaction.");
    add_back(s, done_cb);                                   /* the wipe is done: Back is Home, to start again */
    show(s);
}
static void flow_wipe(lv_event_t *e) { forget_keys(); seed_once = false; flow_empty(); }
static void (*wipe_ask_back)(lv_event_t *) = NULL;      /* one screen back: Sign a payment, or Home when it was asked from there */
static void wipe_ask(void) {
    lv_obj_t *s = step_screen("ON JONEMO", "Wipe Jonemo?", "This wipes the seed from Jonemo's memory. Your words on paper bring it back next time.");
    round_main(s, "Wipe Jonemo", flow_wipe, LV_EVENT_CLICKED);
    add_back(s, wipe_ask_back);
    show(s);
}
static void flow_wipe_ask(lv_event_t *e) { wipe_ask_back = flow_ready; wipe_ask(); }
static void home_wipe_ask(lv_event_t *e) { wipe_ask_back = done_cb; wipe_ask(); }
static void flow_after_sign(lv_event_t *e) {
    if (seed_once) {
        lv_obj_t *s = step_screen("ON THE PHONE", "Sent?", "Once the app has sent the transaction, wipe Jonemo, or sign another transaction first.");
        pill(s, "Another transaction", flow_ready, LV_EVENT_CLICKED);
        round_main(s, "Wipe Jonemo", flow_wipe, LV_EVENT_CLICKED);
        add_back(s, flow_ready);
        guide_here(GD_S_SENT_); show(s);
    } else flow_ready(NULL);
}

/* ---------------- home ---------------- */
static void screen_settings(lv_event_t *e);
static EXT_RAM_BSS_ATTR menu_item home_items[8]; static const menu_item *home_items_now(void) { return home_items; }
static int home_n;
static void go_home(lv_event_t *e) { screen_home(); }
static void screen_create_puck(lv_event_t *e);
static void screen_create_phone(lv_event_t *e);
static void screen_create(lv_event_t *e) {                /* Create a wallet: where the seed is made */
    static const menu_do does[] = { { "on_puck", screen_create_puck }, { "on_phone", screen_create_phone } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("create", does, MENU_N(does), it, 2); it[n++] = menu_back(go_home);
    lv_obj_t *s = new_screen();
    marble_menu(s, menu_title("create"), it, n, "Where should the seed be made?");
    guide_here(GD_S_SCREEN_CREATE); show(s);
}
static void screen_create_puck(lv_event_t *e) {
    static const menu_do does[] = { { "any", screen_any_text }, { "spin", screen_spin }, { "mnem", screen_new } }; static EXT_RAM_BSS_ATTR menu_item it[4]; int n = menu_from("ways", does, MENU_N(does), it, 3); it[n++] = menu_back(screen_create);
    lv_obj_t *s = new_screen();
    marble_menu(s, "On Jonemo", it, n, "How should it be made? You write it on paper");
    guide_here(GD_S_SCREEN_CREATE_PUCK); show(s);
}
#define PHONE_QR 150                                        /* six points to a square: no room is lost round it, the page is one plain color */
static void screen_create_phone(lv_event_t *e) {           /* a code that opens the web app at Create a wallet, its address under it; then the two ways to bring it here, at the sides */
    const uint32_t was_bg = scr_bg, was_ink = scr_ink; scr_bg = lv_color_to_u32(CODE_LIGHT) & 0xFFFFFF; scr_ink = lv_color_to_u32(CODE_DARK) & 0xFFFFFF;   /* dark on light, light mode or not: every camera reads that */
    lv_obj_t *s = new_screen(); lv_obj_t *a = text(s, MENU_PHONE_SCAN, &lv_font_montserrat_12, 260); lv_obj_align(a, LV_ALIGN_TOP_MID, 0, 46);
    static uint16_t *px; if (!px && ROOMY) px = heap_caps_malloc(PHONE_QR * PHONE_QR * 2, OUTSIDE_MEM);
    if (!ROOMY) { lv_obj_t *o = small_code_make(s, PHONE_QR, 0, MENU_APP_CREATE, scr_bg, scr_ink); if (o) lv_obj_align(o, LV_ALIGN_TOP_MID, 0, 78); }
    if (px) {
        const uint16_t bg = lv_color_to_u16(lv_color_hex(scr_bg)); for (int i = 0; i < PHONE_QR * PHONE_QR; i++) px[i] = bg;
        if (qr_into(px, PHONE_QR, 0, 0, PHONE_QR, 0, MENU_APP_CREATE, qrcodegen_Ecc_LOW, scr_ink)) { lv_obj_t *cv = lv_canvas_create(s); lv_canvas_set_buffer(cv, px, PHONE_QR, PHONE_QR, LV_COLOR_FORMAT_RGB565); lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, 78); }
    }
    lv_obj_t *b = text(s, MENU_APP_ADDRESS, &lv_font_montserrat_20, 260); lv_obj_align(b, LV_ALIGN_TOP_MID, 0, 78 + PHONE_QR + 5);
    lv_obj_t *c = text(s, MENU_PHONE_BRING, &lv_font_montserrat_14, 260); lv_obj_align(c, LV_ALIGN_TOP_MID, 0, 78 + PHONE_QR + 31);
    if (board_has(HAS_MIC)) side_circle(s, true, false, STY_SIDE_Y, MENU_PHONE_SOUND, LIGHT, NAVY, listen_seed_phone); side_circle(s, false, false, STY_SIDE_Y, MENU_PHONE_TYPE, LIGHT, NAVY, type_phone);
    add_back(s, screen_create); guide_here(GD_S_SCREEN_CREATE_PHONE); show(s); scr_bg = was_bg; scr_ink = was_ink;
}
static void screen_have(lv_event_t *e) {                  /* I have a wallet: bring its seed */
    const menu_do does[] = { { "type_text", screen_free_text, 1 }, { "type_words", type_have }, { "sound", board_has(HAS_MIC) ? listen_seed : NULL }, { "sd", sd_ok() && seed_file_exists() ? load_from_card : NULL } };   /* type_words: a 12 to 24 word mnemonic phrase */
    static EXT_RAM_BSS_ATTR menu_item it[5]; int n = menu_from("have", does, MENU_N(does), it, 4); it[n++] = menu_back(go_home);
    lv_obj_t *s = new_screen();
    marble_menu(s, menu_title("have"), it, n, "Bring its seed from your paper");
    guide_here(GD_S_SCREEN_HAVE); show(s);
}
/* The puck's mark: the start-up ring with its ball on top, in the same proportions (ring 70 px to the middle of a
   10 px line, ball 26 across), drawn at any size. */
/* The mark is two eyes at the top. While a finger is on the screen, dragging a marble
   or anywhere else, both pupils look at it; otherwise now and then they glide to a new spot, and once in a while the
   eyes blink. One lid comes down from above and rests low, as on someone asleep (shared/styles.js eyelids has the shape and the times, the web app draws the same). The eye stays a true circle. */
/* Where he looks:
   the finger while it is down, then the last spot it touched, for STY_LOOK_HOLD_MS; after that his eyes wander and blink as before, through the same easing,
   so nothing jumps. The same for his eyes on Home and the small ones in an arc, one gaze for both. */
static float look_a = -.7f, look_b = -.7f, look_tx = -.7f, look_ty = -.7f, touch_x, touch_y; static uint32_t look_idle = 1u << 30;
static void look_at(float x, float y) { touch_x = x; touch_y = y; look_idle = 0; }
static bool guide_looks(float *x, float *y);
static bool eyes_where(float *x, float *y, const float **own);   /* their middle on the glass; own: where a mood of his looks by itself */
static uint32_t eye_next, eye_blink;
static void look_step(uint32_t gone) {
    lv_indev_t *in = lv_indev_get_next(NULL); const bool down = in && lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED; const uint32_t now = lv_tick_get();
    if (down) { lv_point_t p; lv_indev_get_point(in, &p); look_at(p.x, p.y); } else if (!fm.on && look_idle < 1u << 30) look_idle += gone;
    float cx = LCD_R, cy = LCD_R; const float *own = NULL; eyes_where(&cx, &cy, &own);
    if (!down && guide_looks(&look_tx, &look_ty)) eye_next = now + 400;   /* as the guide he looks at what he speaks of */
    else if (own && !down) { look_tx = own[0]; look_ty = own[1]; eye_next = now + 1200; }
    else if (look_idle < STY_LOOK_HOLD_MS) {
        const float dx = touch_x - cx, dy = touch_y - cy, d = LV_MAX(1.0f, hypotf(dx, dy)), k = LV_MIN(1.0f, d / (STY_LOOK_NEAR * LCD_R)) / d; look_tx = dx * k; look_ty = dy * k; eye_next = now + 1200;   /* near the eyes they look less far */
    } else if (now >= eye_next) {
        static const float spot[6][2] = { { -.7f, -.7f }, { .7f, -.7f }, { 0, .9f }, { -.9f, .2f }, { .9f, .25f }, { 0, 0 } }; const float *q = spot[lv_rand(0, 5)]; look_tx = q[0]; look_ty = q[1];
        if (mm_n && mm_scr == lv_screen_active() && lv_rand(0, 99) < 45) { const mm_ball *b = &mm[lv_rand(0, mm_n - 1)]; const float dx = b->x - cx, dy = b->y - cy, d = LV_MAX(1.0f, hypotf(dx, dy)); look_tx = dx / d; look_ty = dy / d; }   /* often at one of the circles */
        eye_next = now + STY_LOOK_GLANCE_MIN + lv_rand(0, STY_LOOK_GLANCE_MAX - STY_LOOK_GLANCE_MIN);
    }
    const float dt = gone / 1000.0f, a = LV_MIN(1.0f, dt * STY_LOOK_PACE), b = 1 - expf(-dt * STY_LOOK_EASE); look_a += (look_tx - look_a) * a; look_b += (look_ty - look_b) * a; look_x += (look_a - look_x) * b; look_y += (look_b - look_y) * b;
    static uint32_t blink_at; if (!blink_at || now >= blink_at) { if (blink_at && !eye_blink) eye_blink = LV_MAX(now, 1u); blink_at = now + STY_LOOK_BLINK_MIN + lv_rand(0, STY_LOOK_BLINK_MAX - STY_LOOK_BLINK_MIN); }
}
static lv_obj_t *him_o, *him_c; static lv_timer_t *eye_timer;   /* he on this screen, one object, drawn by him.c; him_c: what he wears, behind the circles */
static int eye_r, eye_at; static lv_color_t eye_bg, eye_ink;  /* an eye's radius, the height of their middle; the two colours of the page he is on */
static float lid_cover(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
static int him_x0 = LCD_R, him_r0, him_y0;                                  /* his size and height where he sits on this screen, while the bar is shut */
/* The rest of him: eyebrows, eyelashes, a nose and a mouth, each on or off under Settings > Display > Face.
   Lines with round ends, in radii of an eye from its middle, down being more; the numbers are shared/styles.js face and the drawing is the web app's
   js/circle-face.js. Two layers: under the eyes a thin edge in the page's own colour, which keeps him in sight over a marble, and over them the lines. */
typedef struct { float px, py, pr, bl, br, tilt, mw, mc, mo, mx, wave; } face_pose;   /* shared/styles.js face says what each is */
static const face_pose MOODS[] = STY_FACE_MOODS;
/* With a mouth he now and then smiles, and now and then frowns, by himself: shared/styles.js face.self */
static int self_face = -1; static uint32_t self_t, self_ms;  /* which of them he does now, -1 none; since when, and for how long */
static void self_step(bool can) {
    if (!can) { self_face = -1; self_ms = 0; return; }
    if (self_ms && lv_tick_elaps(self_t) < self_ms) return;
    if (self_ms && self_face < 0) { static const float f[STY_FACE_SELF_N][3] = STY_FACE_SELF; float at = lv_rand(0, 999) / 1000.0f; for (self_face = 0; self_face < STY_FACE_SELF_N - 1 && at >= f[self_face][0]; self_face++) at -= f[self_face][0]; } else self_face = -1;
    self_t = lv_tick_get(); self_ms = self_face < 0 ? lv_rand(STY_FACE_SELF_EVERY_MIN, STY_FACE_SELF_EVERY_MAX) : lv_rand(STY_FACE_SELF_FOR_MIN, STY_FACE_SELF_FOR_MAX);
}
static face_pose pose_of(int m) { face_pose p = MOODS[m]; static const float f[STY_FACE_SELF_N][3] = STY_FACE_SELF; if (m == MOOD_REST && self_face >= 0) { p.mw = f[self_face][1]; p.mc = f[self_face][2]; } return p; }
static face_pose face_now = { .pr = STY_FACE_PUPIL }; static int face_mood; static int him_x; static bool him_light; static lv_opa_t him_worn_opa;   /* him_light: on a page or a circle that isn't the screen's own; him_worn_opa: how much of what he wears shows */
/* him.c draws him, straight into LVGL's picture over what is there already. The list of his shapes is made anew when something about him has changed */
static him_pic *him_p, *him_cp; static bool him_new_p, him_new_c; static him_pose him_was;
static him_pose him_now(void) {
    const float z = eye_sleep; const face_pose *const f = &face_now, *const n = &MOODS[MOOD_NAP]; him_pose q = HIM_REST;
    #define FACE_MIX(v) (f->v + (n->v - f->v) * z)
    q.lid = q.lidR = eyes_lid; q.px = look_x; q.py = look_y; q.pr = f->pr; q.tilt = f->tilt * (1 - z); q.bl = FACE_MIX(bl); q.br = FACE_MIX(br); q.mw = FACE_MIX(mw); q.mc = FACE_MIX(mc); q.mo = FACE_MIX(mo); q.mx = FACE_MIX(mx); q.wave = FACE_MIX(wave);
    if (fs_t0) q.pr *= fs_at(FS_LOOK); q.tm = q.wave > .005f ? (lv_tick_get() % 1000000) / 1000.0f : 0; return q;
}
static void him_into(lv_event_t *e, const him_pic *p, lv_opa_t opa, bool no_eyes) {
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; if (l->color_format != LV_COLOR_FORMAT_RGB565 || opa < 8 || !him_covers(p, &a) || !lv_area_intersect(&a, &a, &l->_clip_area)) return;
    while (l->draw_task_head) { lv_draw_dispatch_wait_for_request(); lv_draw_dispatch(); }   /* what lies under him is there first */
    const int st = (int)(l->draw_buf->header.stride / 2); uint16_t *out = (uint16_t *)l->draw_buf->data + (a.y1 - l->buf_area.y1) * st + (a.x1 - l->buf_area.x1);
    if (opa >= LV_OPA_MAX && !no_eyes) { him_rows(p, out, st, a.x1, a.y1, a.x2, a.y2); return; }
    static uint16_t row[2 * LCD_R]; const int w = lv_area_get_width(&a); const float R = eye_r + 1.5f;
    for (int y = a.y1; y <= a.y2; y++, out += st) {
        memcpy(row, out, 2 * (size_t)w); him_rows(p, row, w, a.x1, y, a.x2, y); const float d = y + .5f - eye_at, half = no_eyes && fabsf(d) < R ? sqrtf(R * R - d * d) : -1;
        for (int i = 0; i < w; i++) { if (half > 0 && fabsf(fabsf(a.x1 + i + .5f - him_x) - STY_FACE_APART * eye_r) < half) continue; if (row[i] != out[i]) out[i] = opa >= LV_OPA_MAX ? row[i] : lv_color_16_16_mix(row[i], out[i], opa); }
    }
}
static void him_draw(lv_event_t *e) {
    if (!him_p && !(him_p = him_new(false))) return;
    if (him_new_p) { him_new_p = false; const him_has h = him_face_has(); him_begin(him_p, eye_ink, eye_bg); him_face(him_p, him_x, eye_at, eye_r, &him_was, h, !h.brow && !h.lash && !h.nose && !h.mouth && !him_c); him_finish(him_p); }
    him_into(e, him_p, LV_OPA_COVER, him_no_eyes);
}
static void him_worn_draw(lv_event_t *e) {
    if (!him_cp && !(him_cp = him_new(false))) return;
    if (him_new_c) { him_new_c = false; him_begin(him_cp, eye_ink, eye_bg); him_dressed(him_cp, him_x0, him_y0, him_r0, him_wears(), him_face_has(), &him_was); him_finish(him_cp); }
    him_into(e, him_cp, him_worn_opa, false);
}
static void him_again(void) { him_new_p = true; if (him_o) lv_obj_invalidate(him_o); }
static void him_look_again(void) {                          /* drawn anew when anything about him is another than it was */
    const him_pose q = him_now(); if (!memcmp(&q, &him_was, sizeof q)) return;
    const bool lips = q.mc != him_was.mc || q.mo != him_was.mo; him_was = q; him_again(); if (him_c && lips) { him_new_c = true; lv_obj_invalidate(him_c); }   /* his bow tie makes way for an open mouth */
}
/* The eyes sleep while the screen is dimmed or the screensaver runs: the lids close slowly, and open
   quickly on the waking touch */
static lv_obj_t *bar_o, *bar_l; static float bar_open; static bool bar_want; static uint32_t home_at;   /* the bar he stretches out into, further down; home_at: when Home opened */
static int sleep_stage; static uint32_t eye_last; static bool eyes_asleep;   /* eye_blink: when a blink began, 0 for none */    /* eyes_asleep: set by sleep_check */
static void him_step(uint32_t gone);
static bool eyes_where(float *x, float *y, const float **own) {
    if (him_o) { *x = him_x; *y = eye_at; static float w[2]; if (face_mood != MOOD_REST && face_mood != MOOD_HEAR) { w[0] = MOODS[face_mood].px; w[1] = MOODS[face_mood].py; *own = w; } return true; }
    return false;
}
static void him_guides(uint32_t ms); static bool guide_busy(void), gd_talks_here(void); static void smi_step(float dt);
static void eye_tick(lv_timer_t *t) {
    if (show_on()) { eye_last = lv_tick_get(); return; }     /* his show has his eyes */
    him_guides(LV_MIN(lv_tick_elaps(eye_last), 100u));
    const bool him = him_o != NULL; if (!him && !fm.on && !guide_busy() && !smi.held) { if (lv_tick_elaps(eye_last) > 5000) { lv_timer_delete(eye_timer); eye_timer = NULL; } return; }
    bool sleepy = (sleep_stage >= 1 || eyes_asleep || wake_due) && !(lv_indev_get_next(NULL) && lv_indev_get_state(lv_indev_get_next(NULL)) == LV_INDEV_STATE_PRESSED);
    uint32_t gone = lv_tick_elaps(eye_last); eye_last = lv_tick_get(); gone = LV_MIN(gone, 100u);
    eye_sleep = lid_cover(eye_sleep + (sleepy ? (float)gone / STY_LID_SLEEP_MS : -(float)gone / STY_LID_WAKE_MS));
    float bl = 0;
    if (eye_blink) {
        uint32_t t = lv_tick_elaps(eye_blink);
        if (t < STY_LID_BLINK_DOWN_MS) bl = (float)t / STY_LID_BLINK_DOWN_MS;
        else if (t < STY_LID_BLINK_DOWN_MS + STY_LID_BLINK_UP_MS) bl = 1 - (float)(t - STY_LID_BLINK_DOWN_MS) / STY_LID_BLINK_UP_MS;
        else eye_blink = 0;
    }
    eyes_lid = LV_MAX(eye_sleep, bl);
    if (!fm.on) smi_step(gone / 1000.0f);
    if (him && !fm.on) him_step(gone);                      /* on the way film.c draws his eyes */
    if (!sleepy) look_step(gone);
    if (him && !fm.on) him_look_again();
}
static void eyes_again(void) { if (eye_timer) eye_tick(eye_timer); }   /* at once, as he looks now */
static lv_obj_t *him_on(lv_obj_t *s) { return him_o && lv_obj_get_screen(him_o) == s ? him_o : NULL; }   /* he, when he is on that screen */
static void eyes_on(void) { if (!eye_timer) { eye_last = lv_tick_get(); eye_timer = lv_timer_create(eye_tick, 33, NULL); } }
static void him_gone(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); if (o == him_c) { him_c = NULL; if (!ROOMY) { him_free(him_cp); him_cp = NULL; } } if (o != him_o) return;   /* the list of what he wears takes 22 KB, and only Home has it */
   
    him_o = NULL; bar_o = bar_l = NULL; bar_open = 0; bar_want = false;
}
static void him_box(lv_obj_t *o, float cx, float cy, float r, unsigned on) {   /* the part of the screen he can take there */
    const him_has h = him_face_has(); const int w = (int)ceilf((LV_MAX(him_out(on), 2 * STY_FACE_APART + .6f) + .5f) * r) + 3, up = (int)ceilf((him_up(h, on) + .5f) * r) + 3, low = (int)ceilf((him_down(h, on) + (on ? 1.2f : .5f)) * r) + 3;
    lv_obj_set_size(o, 2 * w, up + low); lv_obj_set_pos(o, (int)lrintf(cx) - w, (int)lrintf(cy) - up); lv_obj_invalidate(o);
}
/* Puts him there, at that size: his eyes' middle at cx, cy and an eye r across to its edge. */
static void him_put(int cx, int cy, int r) {
    if (!him_o || (r == eye_r && cy == eye_at && cx == him_x)) return;
    him_x = cx; eye_at = cy; eye_r = r; him_was = him_now(); him_new_p = true; him_box(him_o, cx, cy, r, 0);
}
static lv_obj_t *him_layer(lv_obj_t *s, lv_event_cb_t draw) {
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, him_gone, LV_EVENT_DELETE, NULL); return o;
}
static void him_make(lv_obj_t *s, int cx, int cy, int r) {
    him_light = code_on; eye_bg = code_on ? LIGHT : NAVY; eye_ink = code_on ? NAVY : LIGHT; bar_o = bar_l = NULL; bar_open = 0; bar_want = false;
    eyes_lid = eye_sleep; him_o = him_layer(s, him_draw); eye_r = 0; him_put(cx, cy, r);   /* still asleep if he was */
    eyes_on();
}
static float smi_up(void) { return LV_CLAMP(0.0f, smi.up, 1.0f); }
static smile_is smi_now(void) {                              /* on the arc; when Jonemo starts, and back from the show, close under his eyes, the small mouth of shared/guide.js how.mouth, and then on its way down: always the same one */
    const float hop = smi.t > 0 && fmodf(smi.t, 4 * STY_SMILE_HOP_S) < 2 * STY_SMILE_HOP_S ? STY_SMILE_HOP * fabsf(sinf(smi.t * 3.14159f / STY_SMILE_HOP_S)) : 0, R = LCD_R;
    const float u = LV_CLAMP(-.05f, smi.up, 1.05f), big = fs_t0 ? LV_MAX(.02f, fs_at(FS_SMILE)) : 1, E = him_x0 ? eye_r : 20; float y = R + STY_SMILE_ARC_Y * R; if (!smi.comes && arc.o) { lv_area_t a; lv_obj_get_coords(arc.o, &a); y = (a.y1 + a.y2 + 1) / 2.0f + (STY_SMILE_ARC_Y - STY_ARC_TOP - STY_ARC_R) * R; }
    return (smile_is){ .x = mixf(R, him_x, u) + STY_SMILE_FOLLOW * smi.x / 180 * R, .y = mixf(y - (hop + STY_SMILE_OPEN * smi.talk) * R, eye_at + (GD_MOUTH_Y + GD_MOUTH_CURVE / 4) * E, u), .w = mixf(STY_SMILE_ARC_W * (1 + STY_SMILE_WIDER * smi.m + STY_SMILE_TALKS * smi.talk) * R, (GD_MOUTH_W0 + GD_MOUTH_W1 * smi.talk) * E, u) * big,
        .deep = mixf(STY_SMILE_ARC_DEEP * R, GD_MOUTH_CURVE / 2 * E, u) * big, .open = mixf(STY_SMILE_OPEN * R, GD_MOUTH_OPEN * E, u) * smi.talk, .line = mixf(STY_SMILE_LINE * R, GD_MOUTH_LINE * E, u) };
}
typedef struct { float y, r, half; } smile_arc;             /* a smile as a piece of a circle: its middle, its radius, how far it goes to either side */
static smile_arc arc_through(float y, float w, float d) { const float r = (w * w + d * d) / (2 * d); return (smile_arc){ y - r, r, atan2f(w, r - d) }; }
static bool smile_begin(lv_color_t ink, lv_color_t page) { if (!him_p && !(him_p = him_new(false))) return false; him_new_p = true; him_begin(him_p, ink, page); return true; }   /* made anew each time, in the list of his face, which is then made anew too */
static void smile_done(lv_event_t *e, lv_opa_t opa) { him_finish(him_p); him_into(e, him_p, opa, false); }
static void smile_row(lv_event_t *e) { him_into(e, him_p, LV_OPA_COVER, false); }
static bool smile_pic(smile_is q, lv_color_t ink, lv_color_t page) {   /* one line with round ends; open, it is full. As smile() in js/circle-face.js */
    enum { N = 20 }; float p[2 * N + 3][2]; const bool open = q.open > .02f * q.w; if (!smile_begin(ink, page)) return false;
    for (int k = 0; k <= open; k++) { const smile_arc a = arc_through(q.y + k * q.open, q.w, q.deep + k * q.open); for (int i = 0; i <= N; i++) { const float t = a.half * (2.0f * i / N - 1) * (k ? -1 : 1); float *const o = p[k * (N + 1) + i]; o[0] = q.x + a.r * sinf(t); o[1] = a.y + a.r * cosf(t); } }
    if (open) { p[2 * N + 2][0] = p[0][0]; p[2 * N + 2][1] = p[0][1]; him_fill(him_p, p, 2 * N + 2, HIM_INK); } him_line(him_p, p, open ? 2 * N + 3 : N + 1, q.line, HIM_INK); him_finish(him_p); return true;
}
static void smile_draw(lv_event_t *e, smile_is q, lv_color_t ink, lv_color_t page) { if (smile_pic(q, ink, page)) him_into(e, him_p, LV_OPA_COVER, false); }
static void smi_draw(lv_event_t *e) { if (!smi.away && (!fs_t0 || fs_at(FS_SMILE) > .02f)) smile_draw(e, smi_now(), smi.ink, smi.page); }   /* what of it is on the page: the arc lies over the rest */
static void smi_place(void) {                               /* drawn again only when it is a third of a pixel different */
    const smile_is q = smi_now(); const float now[6] = { q.x, q.y, q.w, q.deep, q.open, smi_up() > .002f }; bool same = true; for (int i = 0; i < 6; i++) same &= fabsf(now[i] - smi.drawn[i]) < .34f; if (same) return;
    memcpy(smi.drawn, now, sizeof now); if (arc.smile) lv_obj_invalidate(arc.smile); lv_obj_update_flag(smi.o, LV_OBJ_FLAG_HIDDEN, !now[5]); if (!now[5]) return;
    const float l = q.line / 2 + 1; const int x1 = (int)floorf(q.x - q.w - l), x2 = (int)ceilf(q.x + q.w + l), y1 = (int)floorf(q.y - q.deep - l), y2 = (int)ceilf(q.y + q.open + l); lv_obj_set_pos(smi.o, x1, y1); lv_obj_set_size(smi.o, x2 - x1 + 1, y2 - y1 + 1); lv_obj_invalidate(smi.o);
}
/* Close under his eyes, with the arc still below: from there it goes down as the arc comes up (smi_step) */
static void smi_high(void) { if (!smi.o || smi.scr != arc.scr) return; smi.high = smi.comes = true; smi.up = 1; smi.upv = 0; arc_out(ARC_HIDDEN); smi_place(); }
static void smi_gone(lv_event_t *e) { if (lv_event_get_target(e) == smi.o) smi.o = smi.scr = NULL; }
static void smi_make(lv_obj_t *s) {                         /* Home's arc leads on, to Settings, and has his smile like every other: an arc alone, round at its top, looks like a mouth turned down (shared/styles.js bottom_arc) */
    memset(&smi, 0, sizeof smi); smi.scr = s; smi.ink = LIGHT; smi.page = NAVY; smi.o = lv_obj_create(s); lv_obj_remove_style_all(smi.o); lv_obj_remove_flag(smi.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(smi.o, smi_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(smi.o, smi_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_flag(smi.o, LV_OBJ_FLAG_HIDDEN); lv_obj_move_to_index(smi.o, lv_obj_get_index(arc.o)); arc_place_words(); smi_place();
}
static bool smi_named(void); static float gd_opened(void); static bool gd_open_here(void), gd_to_come(void);
/* A swipe up: a wide chevron that goes up a little and back, in his smile's line and as wide as it is, while he names it. As swipeSign() in js/circle.js */
static struct { lv_obj_t *o; } smh;
#define SMH_LINE (STY_SMILE_LINE * LCD_R)
static void smh_draw(lv_event_t *e) {
    lv_area_t a; lv_obj_get_coords(smh.o, &a); const float x = LCD_R, y = a.y1 + SMH_LINE / 2 + 1 + STY_SMILE_SWIPE_UP * LCD_R - STY_SMILE_SWIPE_UP * LCD_R * powf(sinf(3.14159f * fmodf(smi.t, STY_SMILE_SWIPE_S) / STY_SMILE_SWIPE_S), 2), w = STY_SMILE_ARC_W * LCD_R, h = STY_SMILE_SWIPE_HIGH * LCD_R;
    const float p[3][2] = { { x - w, y + h }, { x, y }, { x + w, y + h } }; if (!smile_begin(smi.ink, smi.page)) return; him_line(him_p, p, 3, SMH_LINE, HIM_INK); smile_done(e, (lv_opa_t)(255 * smi.hint));
}
static void smh_gone(lv_event_t *e) { smh.o = NULL; }
static void smi_hints(float dt) {
    const bool on = smi.t > 0 && smi.up < .3f; smi.hint = LV_CLAMP(0.0f, smi.hint + (on ? dt : -dt) * 5, 1.0f); if (smi.hint <= 0) { if (smh.o) lv_obj_delete(smh.o); return; }
    if (!smh.o) {
        const int l = (int)ceilf(SMH_LINE / 2) + 1, w = (int)(STY_SMILE_ARC_W * LCD_R) + l; smh.o = lv_obj_create(smi.scr); lv_obj_remove_style_all(smh.o); lv_obj_remove_flag(smh.o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(smh.o, 2 * w, (int)ceilf((STY_SMILE_SWIPE_HIGH + STY_SMILE_SWIPE_UP) * LCD_R) + 2 * l);
        lv_obj_set_pos(smh.o, LCD_R - w, (int)(LCD_R + (STY_SMILE_SWIPE_Y - STY_SMILE_SWIPE_UP) * LCD_R) - l); lv_obj_add_event_cb(smh.o, smh_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(smh.o, smh_gone, LV_EVENT_DELETE, NULL);
    }
    lv_obj_invalidate(smh.o);
}
static void smi_step(float dt) {                            /* under a finger it gets wider and goes along; as the guide he speaks with it, and it hops when he names it */
    const bool home = smi.o && smi.scr == lv_screen_active() && arc.scr == smi.scr; if (!home && !(arc.smile && arc.scr == lv_screen_active())) return;
    const bool held = lv_obj_has_state(arc.o, LV_STATE_PRESSED); lv_point_t p = { 0 }; if (held && lv_indev_get_next(NULL)) lv_indev_get_point(lv_indev_get_next(NULL), &p); if (held && !smi.held) smi.x0 = p.x; smi.held = held; smi.to = held ? p.x - smi.x0 : 0;
    for (int n = LV_MAX(1, (int)ceilf(dt * 120)), i = 0; i < n; i++) { const float d = dt / n; smi.v += ((smi.to - smi.x) * 256 - 2 * .55f * 16 * smi.v) * d; smi.x += smi.v * d; smi.mv += ((held - smi.m) * 484 - 2 * .6f * 22 * smi.mv) * d; smi.m += smi.mv * d; }
    if (!home) { if (fabsf(smi.x - smi.drawn[1]) + 8 * fabsf(smi.m - smi.drawn[2]) > .2f) { smi.drawn[1] = smi.x; smi.drawn[2] = smi.m; lv_obj_invalidate(arc.smile); } return; }
    if (smi.high && (!fs_t0 || lv_tick_elaps(fs_t0) >= STY_FIRST_SLIDE) && !fm.on && !show_on() && !wake_due) smi.high = false;
    if (smi.comes) {
        static const float TAKE[2] = STY_SMILE_TAKE; for (int n = LV_MAX(1, (int)ceilf(dt * 120)), i = 0; i < n; i++) { const float d = dt / n; smi.upv += ((smi.high - smi.up) * TAKE[0] * TAKE[0] - 2 * TAKE[1] * TAKE[0] * smi.upv) * d; smi.up += smi.upv * d; }
        const bool there = !smi.high && fabsf(smi.up) < .004f && fabsf(smi.upv) < .02f; if (there) { smi.up = smi.upv = 0; smi.comes = false; } arc_out(0);
    }
    smi.t = smi_named() ? smi.t + dt : 0; smi.talk = gd_opened(); smi_place(); smi_hints(dt);
}
static void hv_keep(void);
static void him_unclothe(void) { if (him_c) lv_obj_delete(him_c); }
static void him_off(void) { hv_keep(); hv_bare = false; if (him_o) lv_obj_delete(him_o); }
/* What he wears, on Home and on the Face page: shared/styles.js clothes. On Home it is behind the circles; while the bar is open it is put away. */
static void him_clothe(lv_obj_t *s) {
    him_unclothe(); if (!him_wears()) return;
    him_c = him_layer(s, him_worn_draw); him_worn_opa = LV_OPA_COVER; him_new_c = true; him_box(him_c, him_x0, him_y0, him_r0, him_wears()); lv_obj_move_to_index(him_c, 0); him_again();
}
static void him_worn_show(float a) { const lv_opa_t o = (lv_opa_t)(255 * lid_cover(a)); if (!him_c || o == him_worn_opa) return; him_worn_opa = o; lv_obj_invalidate(him_c); }
static void eyes_at(float *x, float *y, float *r) { *x = him_x; *y = eye_at; *r = eye_r; }
static bool him_worn;                                       /* he wears his things on this screen: the headphones' band needs its room over his face */
static void home_logo(lv_obj_t *s, int cx, int cy) {        /* cy: the eyes' middle with nothing over them; with brows or lashes he sits as low as they need */
    him_unclothe(); him_off(); him_for = s; him_x0 = cx; face_mood = MOOD_REST; face_now = pose_of(MOOD_REST);   /* one of him at a time */
    float e, y; him_place(him_face_has(), him_worn ? him_wears() : 0, &e, &y); him_r0 = (int)e; him_y0 = LV_MAX(cy, (int)lrintf(y));
    him_make(s, cx, him_y0, him_r0);
}
/* His face over a screen's title, in that mood; answers where the words can start. */
static int him_over(lv_obj_t *s, int mood) { home_logo(s, LCD_R, (int)STY_FACE_EYE_Y); face_mood = mood; return (int)lrintf(him_y0 + face_low() * him_r0) + 2; }

/* ---------------- the bar he stretches out into ----------------
   His face and a few words in one pill, from
   shared/styles.js face.bar, as js/circle-face.js bar() draws it: news on Home, and what goes on while the puck listens. It never covers a title, a marble
   or anything to read: on Home it waits until the marbles are out of its way and shuts if one comes, and while listening it stands in the line's place. */
static float bar_cx, bar_my, bar_wide, bar_hh; static uint32_t bar_at; static char bar_say[40]; static int bar_e;
static char news[40]; static int news_mood; static uint32_t news_t;
static float bar_mix(float a, float b) { return a + (b - a) * bar_open; }
static void bar_draw(lv_event_t *e) {                       /* its edge */
    lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); a.x1 += 3; a.x2 -= 3; a.y1 += 3; a.y2 -= 3;
    lv_draw_rect_dsc_t b; lv_draw_rect_dsc_init(&b); b.bg_opa = LV_OPA_TRANSP; b.radius = LV_RADIUS_CIRCLE; b.border_width = LV_MAX(1, (int)lrintf(STY_FACE_BAR_LINE)); b.border_color = eye_ink; b.border_opa = (lv_opa_t)(255 * lid_cover(bar_open * 1.5f)); lv_draw_rect(lv_event_get_layer(e), &b, &a);
}
static void bar_lay(void) {                                 /* the pill, the words and him, as far open as it is now */
    const float e = bar_mix(him_r0, bar_e), fw = STY_FACE_BAR_FACE_W * e, span = face_top() + face_low(), full = STY_FACE_BAR_FACE_W * bar_e + lv_obj_get_width(bar_l) + STY_FACE_BAR_PAD,
                w = bar_mix(fw + 6, full), h = bar_mix(LV_MIN(bar_hh, span * e + 6), bar_hh),
                y = bar_mix(him_y0 + (face_low() - face_top()) / 2 * him_r0, bar_my), x = bar_mix(him_x0, bar_cx) - w / 2;
    lv_obj_set_size(bar_o, (int)lrintf(w) + 6, (int)lrintf(h) + 6); lv_obj_set_pos(bar_o, (int)lrintf(x) - 3, (int)lrintf(y - h / 2) - 3); lv_obj_invalidate(bar_o);
    lv_obj_set_pos(bar_l, (int)lrintf(x + fw + STY_FACE_BAR_GAP), (int)lrintf(y - lv_obj_get_height(bar_l) / 2.0f)); lv_obj_set_style_opa(bar_l, (lv_opa_t)(255 * lid_cover(bar_open * 4 - 3)), 0);
    him_put((int)lrintf(x + fw / 2 + bar_mix(3, 4)), (int)lrintf(y - (face_low() - face_top()) / 2 * e), LV_MAX(4, (int)lrintf(e)));
}
static bool bar_set(lv_obj_t *s, const char *t, float my, float h) {   /* the words, in the biggest letters that fit there; false when none do */
    static const lv_font_t *const step[] = { &lv_font_montserrat_14, &lv_font_montserrat_12 }; int k = 0, tw = 0;
    bar_e = (int)LV_MIN(STY_FACE_BAR_EYE_PX, STY_FACE_BAR_ROOM * h / STY_FACE_BAR_H / (face_top() + face_low()));
    for (; k < 2; k++) { const float all = (tw = text_w(t, step[k])) + STY_FACE_BAR_FACE_W * bar_e + STY_FACE_BAR_PAD; if (head_room(mm_n, all, h, 4, &bar_cx, &my)) break; }
    if (k == 2) return false;
    bar_my = my; bar_hh = h;
    if (!bar_o) {
        bar_o = lv_obj_create(s); lv_obj_remove_style_all(bar_o); lv_obj_remove_flag(bar_o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(bar_o, bar_draw, LV_EVENT_DRAW_MAIN, NULL);
        bar_l = lv_label_create(s); lv_obj_set_style_text_color(bar_l, eye_ink, 0); lv_label_set_text(bar_l, "");
    }
    if (!says_now(bar_l, t)) { lv_label_set_text(bar_l, t); lv_obj_set_style_text_font(bar_l, step[k], 0); lv_obj_update_layout(bar_l); }
    return true;
}
/* Something that goes on, over a code that fills the glass: his eyes, the progress bar and a few words under it, in the place of the line there. part: how much is
   done, 0 to 1, or -1 for the words alone. */
static struct { lv_obj_t *box, *bar, *l; } says; static void says_gone(lv_event_t *e) { if (lv_event_get_target(e) == says.box) says.box = NULL; }
static void him_says(lv_obj_t *s, const char *t, int mood, float part) {
    guide_shut();                                          /* what has been heard comes first */
    if (!says.box || lv_obj_get_screen(says.box) != s) {
        him_off(); face_mood = mood; face_now = MOODS[mood]; code_page(); const float up = face_top() + face_low(); him_r0 = (int)LV_MIN(STY_METER_EYES_PX, STY_METER_EYES_ROOM / up); him_x0 = LCD_R; him_y0 = (int)lrintf(STY_METER_EYES_Y + (face_top() - face_low()) / 2 * him_r0); him_make(s, him_x0, him_y0, him_r0); code_page_end();
        lv_obj_t *b = says.box = lv_obj_create(s); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_style_text_color(b, eye_ink, 0); lv_obj_set_size(b, 220, 34); lv_obj_set_pos(b, LCD_R - 110, (int)(STY_METER_Y - STY_METER_H / 2)); lv_obj_add_event_cb(b, says_gone, LV_EVENT_DELETE, NULL);
        says.bar = meter(b); lv_obj_align(says.bar, LV_ALIGN_TOP_MID, 0, 0); says.l = meter_words(b, "");
    }
    face_mood = mood; lv_obj_update_flag(says.bar, LV_OBJ_FLAG_HIDDEN, part < 0); if (part >= 0) meter_at(says.bar, part);
    if (!says_now(says.l, t)) lv_label_set_text(says.l, t);
    lv_obj_align(says.l, LV_ALIGN_TOP_MID, 0, part < 0 ? 2 : STY_METER_H + STY_METER_GAP);
}
static void him_tell(const char *t, int mood) { snprintf(news, sizeof news, "%s", t ? t : ""); news_mood = mood; news_t = lv_tick_get(); }   /* news for Home, said when it opens next */
static void him_step(uint32_t gone) {
    self_step(face_on(F_MOUTH) && face_mood == MOOD_REST && !eyes_asleep);
    const float f = 1 - expf(-(float)gone * (face_mood == MOOD_REST ? STY_FACE_SELF_EASE : STY_FACE_FOLLOW) / 1000); float *now = (float *)&face_now; const face_pose want = pose_of(face_mood); const float *to = (const float *)&want;
    for (int i = 0; i < (int)(sizeof(face_pose) / sizeof(float)); i++) if (now[i] != to[i]) { now[i] += (to[i] - now[i]) * f; if (fabsf(to[i] - now[i]) < 0.003f) now[i] = to[i]; }
    if (news[0] && mm_items == home_items && him_on(mm_scr) && lv_screen_active() == mm_scr) {
        bool free_ = lv_tick_elaps(home_at) > 900 && !eyes_asleep && !mm_glide_ms && !mm_falling && !fm.on;
        if (!bar_o && lv_tick_elaps(news_t) > 600000) news[0] = 0;   /* no longer news */
        else if (!bar_o) { if (free_) { if (bar_set(mm_scr, news, STY_FACE_BAR_Y, STY_FACE_BAR_H)) { bar_want = true; bar_at = lv_tick_get(); face_mood = news_mood; } else news[0] = 0; } }
        else if (bar_want && (!free_ || lv_tick_elaps(bar_at) > STY_FACE_BAR_HOLD_MS)) { bar_want = false; face_mood = MOOD_REST; news[0] = 0; }
    }
    him_worn_show(1 - bar_open * 2);                        /* no room for them under the bar */
    if (!bar_o || (bar_want && bar_open == 1)) return;
    bar_open += ((bar_want ? 1 : 0) - bar_open) * (1 - expf(-(float)gone * STY_FACE_BAR_SPEED / 1000)); if (bar_want && bar_open > 0.99f) bar_open = 1;
    if (!bar_want && bar_open < 0.02f) { bar_open = 0; lv_obj_delete(bar_o); lv_obj_delete(bar_l); bar_o = bar_l = NULL; him_put(him_x0, him_y0, him_r0); return; }
    bar_lay();
}
static void face_logo(lv_obj_t *s) {                        /* him as he is set now, with what he wears: on Home and on the Face page */
    if (head_scr == s && head_eye > 0) {                    /* Home: in the middle, where the circles leave him room */
        him_unclothe(); him_off(); face_mood = MOOD_REST; face_now = pose_of(MOOD_REST); him_x0 = (int)lrintf(head_at.x); him_y0 = (int)lrintf(head_at.y); him_r0 = (int)lrintf(head_eye); him_make(s, him_x0, him_y0, him_r0); him_clothe(s); return;
    }
    him_worn = true; home_logo(s, LCD_R, (int)STY_FACE_EYE_Y); him_clothe(s); him_worn = false;
}
static void face_load(void) {                               /* someone who has been on the Face page keeps what he chose there: until 1.1.423 only what changed was saved, and the rest was off */
    /* Only his eyes to start with since 1.1.426. Who still has exactly what 1.1.424 or 1.1.425
       started with, eyebrows and a mouth and nothing else, never chose anything of his own: once, that becomes the new start too. */
    static const char *const GONE[4] = { "shirt", "jacket", "earphones", "earbuds" };   /* until 1.1.427; whoever had something in his ears has the headphones now */
    if (setting_int("face_v", 0) < 426) {
        bool as_it_came = true; for (int i = 0; i < F_HAT; i++) as_it_came &= setting_int(FACE_KEY[i], -1) == (i == F_BROW || i == F_MOUTH);   /* the Face page saves them all at once */
        for (int i = 0; i < 4; i++) as_it_came &= setting_int(GONE[i], -1) == 0;
        if (as_it_came) { for (int i = 0; i < F_N; i++) setting_erase(FACE_KEY[i]); setting_erase("smile"); }
        setting_save_int("face_v", 426);
    }
    if (setting_int("earphones", 0) > 0 || setting_int("earbuds", 0) > 0) setting_save_int(FACE_KEY[F_PHONES], 1);
    for (int i = 0; i < 4; i++) if (setting_int(GONE[i], -1) >= 0) setting_erase(GONE[i]);
    bool been = setting_int("smile", -1) >= 0; int v[F_N]; for (int i = 0; i < F_N; i++) { v[i] = setting_int(FACE_KEY[i], -1); been |= v[i] >= 0; }
    if (!been) return;
    for (int i = 0; i < F_N; i++) if (i < F_SHOW_BUDS || v[i] >= 0) face_set[i] = v[i] > 0;                 /* the mouth's Smile of 1.1.424, a 2, is a mouth too */
    if (setting_int("smile", 0) == 1) { face_set[F_MOUTH] = 1; setting_save_int("smile", 0); face_keep(); }
}
/* ---------------- his eyes on every screen ----------------
   A screen with no
   face of its own has his two eyes near the top, over whatever is there, shut while the screensaver is on. They are as big as the room lets them be and never cover a
   word: they get smaller first, then stand on a circle, always on the middle line, and where that has no room they stay away. On the way to another screen they stay in sight. Only his eyes,
   without what he wears. */
#define HV_C (MM_MAX + 24)                                   /* more than any page has */
typedef struct { float x1, y1, x2, y2; } hv_box;
static struct { hv_box b[72]; int n; struct { float x, y, r; uint32_t bg, ink; } c[HV_C]; int circles; float rim; } hv;   /* what is in the way: words and things; circles; how far out the glass is free */
static struct { float x, y, r; lv_color_t ink, own; lv_obj_t *scr; } hv_at;  /* where they were last, for the way to the next screen */
static void hv_add(float x1, float y1, float x2, float y2) { if (hv.n < 72 && x2 > x1 && y2 > y1) hv.b[hv.n++] = (hv_box){ x1 - LCD_R, y1 - LCD_R, x2 - LCD_R, y2 - LCD_R }; }
static void hv_words(lv_obj_t *l, const lv_area_t *in) {    /* only as wide as its words are */
    lv_area_t a; lv_obj_get_coords(l, &a); lv_point_t z; const int w = lv_area_get_width(&a); lv_text_get_size(&z, lv_label_get_text(l), lv_obj_get_style_text_font(l, 0), lv_obj_get_style_text_letter_space(l, 0), lv_obj_get_style_text_line_space(l, 0), LV_MAX(w, 1), LV_TEXT_FLAG_NONE);
    if (z.x < 8) z.x = LV_MIN(w, 60);                        /* nothing there yet */
    const int al = lv_obj_get_style_text_align(l, 0); const float x = al == LV_TEXT_ALIGN_CENTER ? (a.x1 + a.x2 + 1 - z.x) / 2.0f : al == LV_TEXT_ALIGN_RIGHT ? a.x2 + 1 - z.x : a.x1;
    hv_add(x, LV_MAX(a.y1, in->y1), x + z.x, LV_MIN(a.y2, in->y2) + 1);
}
static void hv_look(lv_obj_t *o, const lv_area_t *in, int deep) {
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) && !lv_obj_has_flag(o, WAITS)) return;
    lv_area_t a, k; lv_obj_get_coords(o, &a); if (!lv_area_intersect(&k, &a, in)) return;
    if (lv_obj_check_type(o, &lv_label_class)) { hv_words(o, in); return; }
    const int w = lv_area_get_width(&a), h = lv_area_get_height(&a);
    if (lv_obj_check_type(o, &lv_arc_class)) {                /* a band along the rim, where it passes the top */
        const float from = lv_arc_get_bg_angle_start(o), to = lv_arc_get_bg_angle_end(o); if (w < 2 * LCD_R - 60 || (from <= to ? !(from < 315 && to > 225) : !(from < 315 || to > 225))) return;
        hv.rim = LV_MIN(hv.rim, w / 2.0f - lv_obj_get_style_arc_width(o, LV_PART_MAIN) - 3); return;
    }
    if (is_code(o) && w >= 2 * LCD_R) { hv_add(LCD_R - qr_side / 2, LCD_R - qr_side / 2 - code_up, LCD_R + qr_side / 2, LCD_R + qr_side / 2 - code_up); return; }   /* a code that fills the glass */
    if (lv_obj_get_style_radius(o, 0) == LV_RADIUS_CIRCLE && w == h && w >= 24 && (lv_obj_get_style_bg_opa(o, 0) > 100 || lv_obj_has_flag(o, IS_BALL)) && hv.circles < HV_C) {
        hv.c[hv.circles].x = (a.x1 + a.x2 + 1) / 2.0f - LCD_R; hv.c[hv.circles].y = (a.y1 + a.y2 + 1) / 2.0f - LCD_R; hv.c[hv.circles].r = w / 2.0f; hv.c[hv.circles].bg = lv_color_to_u32(own_bg(o)) & 0xFFFFFF; hv.c[hv.circles++].ink = lv_color_to_u32(lv_obj_get_style_text_color(o, 0)) & 0xFFFFFF;
    } else if (w < 2 * LCD_R - 4 && (!lv_obj_get_child_count(o) || lv_obj_get_style_bg_opa(o, 0) > 100 || lv_obj_check_type(o, &lv_canvas_class) || lv_obj_check_type(o, &lv_image_class))) { hv_add(k.x1, k.y1, k.x2 + 1, k.y2 + 1); return; }
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_SCROLLABLE) && w < 2 * LCD_R - 4 && lv_obj_get_scroll_bottom(o) + lv_obj_get_scroll_top(o) > 4) { hv_add(k.x1, k.y1, k.x2 + 1, k.y2 + 1); return; }   /* its words go by there */
    if (deep < 4) for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) hv_look(lv_obj_get_child(o, (int32_t)i), &k, deep + 1);
}
#define HV_W(r) ((STY_FACE_APART + 1) * (r))                 /* half as wide as his two eyes are */
static float hv_free(float x, float y, float r, bool over, int *on) {   /* how much room there is round them, or less than 0; over: they may stand on a circle, clear of its words */
    const float w = HV_W(r); float m = hv.rim - hypotf(fabsf(x) + w - r * .3f, fabsf(y) + r * .8f); *on = -1;
    for (int i = 0; i < hv.n && m > -1; i++) m = LV_MIN(m, LV_MAX(LV_MAX(hv.b[i].x1 - (x + w), x - w - hv.b[i].x2), LV_MAX(hv.b[i].y1 - (y + r), y - r - hv.b[i].y2)) - 2);
    for (int i = 0; i < hv.circles && m > -1; i++) {
        const float dx = hv.c[i].x - x, dy = hv.c[i].y - y, out = hypotf(LV_MAX(0.0f, fabsf(dx) - w), LV_MAX(0.0f, fabsf(dy) - r)) - hv.c[i].r - 2, in = hv.c[i].r - 9 - hypotf(fabsf(dx) + w - r * .3f, fabsf(dy) + r * .8f);
        if (over && in > 0) { *on = i; m = LV_MIN(m, in); } else m = LV_MIN(m, out);
    }
    return m;
}
static float hv_room(float x, float y, float r, bool over, int *on) { const float m = hv_free(x, y, r, over, on); return LV_MIN(m, 9.0f); }   /* a little air is better than none; more than that is no better */
static bool hv_find(float *X, float *Y, float *R, int *on) {
    /* always on the middle line: near the top, as big as they can be; else lower; else on a circle; and where that has no room he stays away */
    static const struct { uint8_t from, to; bool over; int16_t low; } go[] = STY_HOVER_TRIES;
    for (int g = 0; g < (int)(sizeof go / sizeof go[0]); g++) for (int r = go[g].from; r >= go[g].to; r--) {
        float best = -1; int at;
        for (int y = -LCD_R + r + 4; y <= go[g].low; y += 2) {
            const float m = hv_room(0, y, r, go[g].over, &at); if (m < 0) continue;
            const float v = m - (y + LCD_R) * .1f + 30; if (v > best) { best = v; *X = LCD_R; *Y = LCD_R + y; *R = r; *on = at; }
        }
        if (best >= 0) return true;
    }
    return false;
}
static void him_turned(void) { if (him_light) { const lv_color_t c = eye_bg; eye_bg = eye_ink; eye_ink = c; } else { eye_bg = NAVY; eye_ink = LIGHT; } him_new_p = him_new_c = true; }   /* the page under him changed to light or dark */
static void hv_keep(void) { if (him_o) { hv_at.scr = lv_obj_get_screen(him_o); hv_at.x = him_x; hv_at.y = eye_at; hv_at.r = eye_r; hv_at.ink = eye_ink; hv_at.own = him_light ? eye_bg : sheen_of(eye_bg, eye_at);   /* its own page's: the next screen's colours may be set by now */ } }
static void hv_put(lv_obj_t *s) {                            /* a screen is made: if it has no face of its own, his eyes come over it */
    if (s == hv_none) { him_off(); him_unclothe(); return; }
    if (him_on(s) && !hv_bare) return;
    lv_obj_update_layout(s); hv.n = hv.circles = 0; hv.rim = STY_HOVER_RIM; const lv_area_t all = { 0, 0, 2 * LCD_R - 1, 2 * LCD_R - 1 };
    if (s == mm_scr) for (int i = 0; i < mm_n; i++) {        /* where its circles come to rest */
        const mm_ball *b = &mm[i]; if (b->sign) { hv_add(0, lay.y[i] - .17f * LCD_R, 2 * LCD_R, lay.y[i] + (STY_SIGNS_UNDER + .02f) * LCD_R); continue; }   /* among the signs his eyes would look like one of them */
        const float x = b->home ? b->sx : lay.x[i], y = b->home ? b->sy : lay.y[i], r = b->home ? DOME_R : lay.r[i];
        hv.c[hv.circles].x = x - LCD_R; hv.c[hv.circles].y = y - LCD_R; hv.c[hv.circles].r = r; hv.c[hv.circles].bg = b->bg; hv.c[hv.circles++].ink = b->ink;
        for (uint32_t k = 0; !b->home && k < lv_obj_get_child_count(b->b); k++) { lv_obj_t *l = lv_obj_get_child(b->b, (int32_t)k); lv_area_t a, p; lv_obj_get_coords(b->b, &p); lv_obj_get_coords(l, &a); const float dx = x - r - p.x1, dy = y - r - p.y1; hv_add(a.x1 + dx, a.y1 + dy, a.x2 + dx + 1, a.y2 + dy + 1); }
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); bool ball = false; for (int k = 0; s == mm_scr && k < mm_n; k++) ball |= mm[k].b == o; if (ball || o == arc.o || o == him_o || o == him_c) continue; hv_look(o, &all, 0); }
    if (s == ap_scr) { const float code = STY_ADR_CODE_BOTTOM - STY_ADR_CODE_TOP; hv_add(LCD_R - code / 2, AP_CODE, LCD_R + code / 2, AP_CODE + code); hv_add(LCD_R - AP_W / 2, AP_ROW0, LCD_R + AP_W / 2, AP_ROW0 + AP_ROWS); }   /* the pages that glide by there */
    float x, y, r; int on; him_off(); him_unclothe();
    if (!hv_find(&x, &y, &r, &on)) {
        #ifdef MM_REPORT
        MM_REPORT(9, hv.n);                                 /* no room for him */
        #endif
        return;
    }
    const uint32_t bg = scr_bg, ink = scr_ink; const bool code = code_on;
    if (on >= 0) { scr_bg = hv.c[on].bg; scr_ink = hv.c[on].ink; code_on = false; }
    face_mood = MOOD_REST; face_now = pose_of(MOOD_REST); hv_bare = true; him_make(s, (int)lrintf(x), (int)lrintf(y), (int)r); if (on >= 0) { him_light = true; eye_bg = lv_color_hex(hv.c[on].bg); } eyes_on();
    scr_bg = bg; scr_ink = ink; code_on = code;
}

/* On the way: from where they were to where they are on the other screen */
static void hv_again(lv_obj_t *s) { if (s == lv_screen_active() && !fm.on) hv_put(s); }   /* the words on a page changed: his eyes find their place anew */
static float hv_known;                                      /* how far the way was when the other screen got known */
static void hv_step(void) {
    static struct { float x, y, r; lv_color_t ink, own; } a; if (fm.s <= 0 && !fm.known) { if (him_on(fm.from)) hv_keep(); const bool was = hv_at.scr == fm.from; a.x = hv_at.x; a.y = hv_at.y; a.r = was ? hv_at.r : 0; a.ink = hv_at.ink; a.own = hv_at.own; hv_known = 0; }   /* where they were on the screen that goes; the next one may be made already, and have them */
    const bool there = fm.known && him_on(fm.to); if (!fm.known) hv_known = LV_CLAMP(0.0f, fm.s, .9f);
    const float t = ease_soft((fm.s - hv_known) / (1 - hv_known)), x = there && a.r <= 0 ? him_x : a.x, y = there && a.r <= 0 ? eye_at : a.y, r = there ? eye_r : fm.known ? 0 : a.r;   /* a screen without room for him: they get smaller where they are, and grow again where he next is */
    hv_film = (film_eyes){ there ? mixf(x, him_x, t) : x, there ? mixf(y, eye_at, t) : y, mixf(a.r, r, t), look_x, look_y, eyes_lid, a.ink, a.own }; hv_way = hv_film.r > 1;
    hv_to[0] = there ? eye_ink : fm.door.ink; hv_to[1] = there ? him_light ? eye_bg : sheen_of(eye_bg, eye_at) : fm.door.bg;
}

/* ---------------- he guides you ----------------
   Guide.c has the order of things, core/guide_data.h what he says, from the app's shared/guide.js, and guide_lv.c draws his words and his mouth. Here is what they
   need to know of the screens, and his eyes. A screen says with guide_here() which of his lines are its own. On a screen of circles he stands where its name is. What
   else is on a page waits for him: a code, a wheel or a poem comes once he has spoken; a page of text goes down under him and comes up again.
   Off (Settings > Guide): every screen as it was without him. The place near the top is also where his eyes go to sleep. */
static struct {
    lv_obj_t *scr; int id; bool map, open, done, waits, home, lent; uint32_t page, ink;   /* the screen that was made last and which it is, -1 for one where he is quiet; its own colours */
    lv_obj_t *body; int body_y, body_h; float low;          /* a page of text: where it stands, and how far down it is, 0 to 1 */
    bool up; float x0, y0, r0; int eye; lv_obj_t *foot;     /* his eyes are on their way or there, and from where, and how big they get */
    float title;                                            /* how much of the name shows */
    uint32_t heard; bool told; uint8_t let_go;              /* listening: since when nothing has been heard, and has he said so; Hold to sign: how often it was let go */
} gd = { .id = -1, .title = 1 };
static int gd_id = -1; static uint8_t gd_seen[GD_SCREENS];
static bool guide_on(void) { return set_guide != 0; }
static void guide_here(int id) { gd_id = id; }              /* before show() */
static int gd_count(int id) { char k[8]; snprintf(k, sizeof k, "gd%d", id); if (gd_seen[id] <= GD_FIRST) setting_save_int(k, ++gd_seen[id]); return gd_seen[id]; }
static bool gd_has(int circle) { for (int i = 0; i < mm_n; i++) if (mm_items[i].id && !strcmp(mm_items[i].id, GD_CIRCLE_ID[circle])) return true; return false; }
static int gd_which(int circle) { for (int i = 0; i < mm_n; i++) if (mm_items[i].id && !strcmp(mm_items[i].id, GD_CIRCLE_ID[circle])) return i; return -1; }
static bool gd_quiet_press;                                 /* he was quiet when the finger came down */
static void fs_end(void) { if (!fs_t0 || mk.t1) return; fs_t0 = 0; if (mm_glide_ms) mm_glide_t = lv_tick_get() - mm_glide_ms - mm_glide_gap * mm_n - 40; }   /* a press: all of the first screen is there at once */
static bool guide_talking(void) { const int p = guide_is()->phase; return gd.open && p >= GUIDE_WAIT && p <= GUIDE_BETWEEN; }
static void gd_press(lv_event_t *e) {                       /* any press, on anything: he makes way; a tap on his eyes or on the screen's name: he says it again */
    lv_indev_t *in = lv_event_get_target(e); lv_point_t p; lv_indev_get_point(in, &p); if (lv_event_get_code(e) == LV_EVENT_PRESSED) fs_end(); if (!gd.open || fm.on || lv_screen_active() != gd.scr) return;
    if (lv_event_get_code(e) == LV_EVENT_PRESSED) { gd_quiet_press = !guide_talking(); guide_press(); return; }
    if (!gd_quiet_press || !gd.map || gd.waits) return;
    const bool eyes = him_on(gd.scr) && hypotf((p.x - him_x) / 2.4f, p.y - eye_at) < eye_r + 6, name = head_l && head_scr == gd.scr && lay.head.text[0] && fabsf(p.x - lay.head.x) < lay.head.w / 2 + 6 && fabsf(p.y - lay.head.y) < lay.head.h / 2 + 6;
    if ((eyes && !gd.home) || name) guide_again();          /* on Home a tap on his eyes is for his show */
}
static bool gd_round(const lv_obj_t *o) { return o == arc.o || (lv_obj_check_type(o, &lv_button_class) && lv_obj_get_width(o) >= 90); }   /* a circle that stays while the rest waits: the arc, one at the side, a round main button */
static void gd_show_all(void) {                             /* what waited is there */
    if (!gd.waits) return;
    gd.waits = false; for (uint32_t i = 0; i < lv_obj_get_child_count(gd.scr); i++) { lv_obj_t *o = lv_obj_get_child(gd.scr, (int32_t)i); if (lv_obj_has_flag(o, WAITS)) lv_obj_remove_flag(o, WAITS | LV_OBJ_FLAG_HIDDEN); }
}
static void gd_hides(void) {                                /* what is on the page waits */
    lv_obj_t *const s = gd.scr; gd.waits = true;
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (!gd_round(o) && o != him_o && o != him_c && !lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) lv_obj_add_flag(o, WAITS | LV_OBJ_FLAG_HIDDEN); }
}
static void gd_body(void) {                                 /* the page of text, where it is now: under his words, as far as they reach, or in its own place */
    if (!gd.body) return;
    const int under = LCD_R + GD_LINE_Y1 + 18, top = (int)lrintf(mixf(gd.body_y, under, ease_soft(gd.low))), h = gd.body_y + gd.body_h - top;
    lv_obj_update_flag(gd.body, LV_OBJ_FLAG_HIDDEN, gd.low > 0.3f && gd.body_y + gd.body_h - under < 70);   /* no room under his words, as over two buttons: it waits out of sight */
    if (lv_obj_get_y_aligned(gd.body) == top) return;
    lv_obj_set_height(gd.body, h); lv_obj_align(gd.body, LV_ALIGN_TOP_MID, 0, top);
}
static void guide_waits(lv_obj_t *s) {                      /* a screen is made, before anything of it shows */
    if (gd.open && gd.scr && gd.scr != s && !fm.on) guide_shut();
    hv_put(s);
    const int id = gd_id; gd_id = -1; gd = (typeof(gd)){ .scr = s, .id = guide_on() ? id : -1, .map = s == mm_scr && s != ap_scr, .title = 1, .page = lv_color_to_u32(NAVY) & 0xFFFFFF, .ink = lv_color_to_u32(LIGHT) & 0xFFFFFF, .foot = foot_l && foot_scr == s ? foot_l : NULL }; him_talks = false;
    gd.home = gd.map && mm_items == home_items; if (gd.id < 0) return;
    eyes_on(); if (gd.map) return;
    if (gd_seen[id] >= GD_FIRST) { gd.id = -1; return; }     /* a page to read: he doesn't come back to it by himself */
    if (GD_LINE[GD_SCREEN[id].line].before) {
        gd_hides();
    } else if (body_made && lv_obj_get_parent(body_made) == s) { gd.body = body_made; lv_obj_update_layout(s); gd.body_y = lv_obj_get_y_aligned(gd.body); gd.body_h = lv_obj_get_height(gd.body); gd.low = 1; gd_body(); }
}
/* His eyes, u of the way from where the screen has them to where he speaks */
static bool gd_stays(void) { return gd.home && him_up(him_face_has(), him_wears()) < 1.7f; }   /* on Home his eyes stay in the middle and the words stand over them; with a hat or hair on he goes up as elsewhere */
static void gd_eyes(float u, float nod) {
    if (gd.lent && u <= .002f && !guide_talking() && gd.up) { gd.lent = gd.up = false; him_off(); return; }
    if (!him_on(gd.scr)) return;
    if (u > .002f && gd_stays()) { if (!gd.up) { gd.up = true; gd.x0 = him_x; gd.y0 = eye_at; gd.r0 = eye_r; } him_put((int)gd.x0, (int)lrintf(gd.y0 + nod * .5f), (int)gd.r0); return; }
    if (u <= 0.002f) { if (!gd.up) return; gd.up = false; him_put((int)gd.x0, (int)gd.y0, (int)gd.r0); return; }
    if (!gd.up) { gd.up = true; gd.x0 = him_x; gd.y0 = eye_at; gd.r0 = eye_r; }
    him_put((int)lrintf(mixf(gd.x0, LCD_R, u)), (int)lrintf(mixf(gd.y0, LCD_R + GD_EYES_Y, u) + nod), (int)lrintf(mixf(gd.r0, gd.eye, u)));
    him_worn_show(1 - 3 * u);                               /* his clothes stay behind */
}
static void gd_name(float a) {                              /* the screen's name, and the line under it */
    a = LV_CLAMP(0.0f, a, 1.0f); if (fabsf(a - gd.title) < .004f) return;
    gd.title = a; if (head_l && head_scr == gd.scr && gd.map) lv_obj_set_style_text_opa(head_l, (lv_opa_t)lrintf(255 * a), 0); if (gd.foot) lv_obj_set_style_text_opa(gd.foot, (lv_opa_t)lrintf(255 * a), 0);
}
static void guide_shut(void) {                              /* at once, as if he had never come */
    if (!gd.open) return;
    guide_close(); for (int i = 0; i < 60 && guide_is()->busy; i++) guide_step(50);
    guide_lv_draw(); guide_lv_hand(0, NULL); gd.open = false; him_talks = false; gd_eyes(0, 0); if (hv_bare || gd.home) face_mood = MOOD_REST; gd_name(1); gd_show_all(); gd.low = 0; gd_body();
}
static void guide_left(void) { if (!gd.open || gd.scr != lv_screen_active()) return; if (gd.home) guide_close(); else guide_shut(); }   /* on Home he goes on from where he is */
static bool gd_talks_here(void) { return gd.open && gd.home && gd.scr == lv_screen_active() && guide_talking(); }
static bool gd_open_here(void) { return gd.open && gd.home && gd.scr == lv_screen_active(); }
static bool gd_to_come(void) { return gd.scr == lv_screen_active() && gd.home && gd.id >= 0 && !gd.done; }   /* he is about to speak */
static float gd_opened(void) { return gd_talks_here() ? fmaxf(0, guide_is()->open) : 0; }   /* how far open he has his mouth to speak */
static bool smi_named(void) { return gd_talks_here() && guide_is()->line >= 0 && GD_LINE[guide_is()->line].circle == GD_C_SETTINGS; }
static void lips_draw(lv_event_t *e, float x, float y, float r, const him_pose *q, float w, lv_color_t ink, lv_color_t page) { if (!smile_begin(ink, page)) return; him_mouth(him_p, x, y, r, q, w); smile_done(e, LV_OPA_COVER); }   /* only a mouth */
static void gd_lips(lv_event_t *e, float x, float y, float mw, float mc, float mo) { const him_pose q = { .mw = mw, .mc = mc, .mo = mo }; lips_draw(e, x, y, GD_EYE_PX, &q, GD_MOUTH_LINE, lv_color_hex(gd.ink), lv_color_hex(gd.page)); }   /* his small mouth, on the other screens */
static bool gd_spot(int circle, guide_circle *c) {          /* where his hand points */
    const int i = gd_which(circle); if (i < 0) return false; if (mm[i].home && !smiles(gd.scr)) return false;
    float free_[2] = { 999, 999 }; if (mm[i].home) for (int k = 0; k < 2; k++) for (int j = 0; j < mm_n; j++) if (!mm[j].home) free_[k] = LV_MIN(free_[k], hypotf(mm[j].x - LCD_R - (k ? 1 : -1) * GD_HAND_SMILE_X, mm[j].y - LCD_R - GD_HAND_UNDER) - mm[j].r);   /* beside his smile, on the side with more room */
    *c = mm[i].home ? (guide_circle){ free_[1] > free_[0] + 1 ? GD_HAND_SMILE_X : -GD_HAND_SMILE_X, GD_HAND_SMILE_Y, GD_HAND_SMILE_R } : (guide_circle){ mm[i].x - LCD_R, mm[i].y - LCD_R, mm[i].r }; return true;
}
static void gd_hand(lv_event_t *e, float x, float y, float turn, int side, float U) {
    if (!him_p && !(him_p = him_new(false))) return; him_new_p = true; him_begin(him_p, lv_color_hex(gd.ink), lv_color_hex(gd.page)); show_hand(him_p, x, y, turn, side, U, 1, 1, 1); him_finish(him_p); him_into(e, him_p, LV_OPA_COVER, false);
}
static bool gd_opens(void) {                                /* it has come to rest: he may speak. Not where a circle stands in his place */
    static guide_circle c[MM_MAX + 4]; int n = 0; lv_obj_t *const s = gd.scr; bool free_ = true;
    if (gd.map) for (int i = 0; i < mm_n; i++) c[n++] = mm[i].home ? (guide_circle){ mm[i].sx - LCD_R, mm[i].sy - LCD_R, DOME_R } : (guide_circle){ mm[i].x - LCD_R, mm[i].y - LCD_R, mm[i].r };
    else for (uint32_t i = 0; i < lv_obj_get_child_count(s) && n < MM_MAX; i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (!gd_round(o) || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) continue; lv_area_t a; lv_obj_get_coords(o, &a); c[n++] = (guide_circle){ (a.x1 + a.x2 + 1) / 2.0f - LCD_R, (a.y1 + a.y2 + 1) / 2.0f - LCD_R, (a.x2 - a.x1 + 1) / 2.0f }; }
    for (gd.eye = GD_EYE_PX; gd.eye >= GD_EYE_LEAST; gd.eye--) { free_ = true; for (int i = 0; i < n; i++) free_ &= hypotf(LV_MAX(0.0f, fabsf(c[i].x) - (STY_FACE_APART + 1) * gd.eye), LV_MAX(0.0f, fabsf(c[i].y - GD_EYES_Y) - gd.eye)) >= c[i].r + 2; if (free_ || gd_stays()) { free_ = true; break; } }   /* smaller where a circle is near */
    gd.done = true; if (!free_) { gd_show_all(); return false; }
    if (!him_on(s)) { gd.lent = true; him_make(s, LCD_R, LCD_R + GD_EYES_Y, 2); }   /* a screen without his eyes: they come with him and go again, never his mouth alone */
    guide_open(gd.id, gd.home, arc.scr == s && !arc.own && !strcmp(arc.to.name, PAGE_HOME), (arc.scr == s && arc.own) || !gd.map, false);
    guide_lv_open(s, lv_color_hex(gd.ink), lv_color_hex(gd.page), c, n, smiles(s) ? NULL : gd_lips, gd_stays()); gd.open = true; gd.heard = lv_tick_get(); return true;
}
static bool guide_busy(void) { return gd.scr && gd.scr == lv_screen_active() && ((gd.id >= 0 && !gd.done) || (gd.open && (guide_is()->phase != GUIDE_OFF || guide_is()->busy)) || gd.low > 0 || gd.up); }
static bool gd_event(int line) {                             /* something happened: he says so. Over a code, which waits meanwhile */
    if (!gd.open || gd.scr != lv_screen_active() || fm.on || !guide_event(line)) return false;
    if (lv_obj_has_flag(gd.scr, CODE_FILLS)) gd_hides();
    eyes_on(); return true;
}
static void him_guides(uint32_t ms) {
    lv_obj_t *const s = lv_screen_active(); if (fm.on || !gd.scr || gd.scr != s) return;
    const bool sleeps = eyes_asleep || sleep_stage > 0;
    if (sleeps && gd.open) guide_shut();
    if (!gd.open && gd.id >= 0 && !gd.done && !sleeps && !wake_due && !arr.timer && !pull.on && !(gd.map && (mm_glide_ms || mm_gliding || mm_falling || mm_dragging || mm_handed)) && !(gd.home && (news[0] || bar_o))) gd_opens();
    if (gd.open) {
        if (guide_step(ms) && guide_lv_draw()) guide_press();
        static const guide_hand hand = { gd_spot, gd_hand }; guide_lv_hand(ms, &hand);
        const guide_now *g = guide_is(); const bool talks = guide_talking(); if (talks) lv_display_trigger_activity(NULL);   /* the light stays on while he speaks */
        him_talks = g->up > 0; if (gd.waits && !talks) gd_show_all();
        const float low = gd.body && talks ? 1 : 0; if (gd.low != low) { gd.low = low > gd.low ? LV_MIN(low, gd.low + ms / 350.0f) : LV_MAX(low, gd.low - ms / 350.0f); gd_body(); }
        gd_name(1 - 3 * g->up); static const int mood[4] = { MOOD_REST, MOOD_CARE, MOOD_GOOD, MOOD_HUH }; if (gd.up && (hv_bare || gd.home)) face_mood = mood[guide_mood()];
        if ((gd.id == GD_S_SCREEN_LISTEN_A_PAYMENT || gd.id == GD_S_SCREEN_LISTEN_A_SEED) && !says.box && !gd.told && !talks) { if (lv_tick_elaps(gd.heard) > 10000) { gd.told = true; gd_event(GD_EV_QUIET); } } else if (talks) gd.heard = lv_tick_get();
        gd_eyes(g->up, g->nod);
    } else gd_eyes(0, 0);
}
static bool guide_looks(float *x, float *y) {
    if (!guide_talking()) return false;
    int c = -1; const int at = guide_look(&c); if (at < 0) return false;
    float tx = him_x, ty = eye_at, ax, ay; arc_mid(0, &ax, &ay); const float mid = LCD_R + (1 + arc_top) / 2 * LCD_R;
    if (at == GD_LOOK_YOU) { *x = *y = 0; return true; }
    if (at == GD_LOOK_BACK || at == GD_LOOK_ACT) { tx = LCD_R; ty = mid; }
    else if (at == GD_LOOK_PAGE) { tx = LCD_R; ty = LCD_R + 60; }
    else if (at == GD_LOOK_CIRCLE && gd_which(c) >= 0) { const mm_ball *b = &mm[gd_which(c)]; tx = b->x; ty = b->y; }
    else { int n = 0; for (int i = 0; i < mm_n; i++) n += !mm[i].home; if (n && gd.map) { int k = (int)(lv_tick_get() / 700) % n; for (int i = 0; i < mm_n; i++) if (!mm[i].home && !k--) { tx = mm[i].x; ty = mm[i].y; } } else ty = LCD_R + 60; }
    const float dx = tx - him_x, dy = ty - eye_at, d = LV_MAX(1.0f, hypotf(dx, dy)); *x = dx / d; *y = dy / d; return true;
}
static void guide_let_go(void) { if (++gd.let_go == 2) { gd.let_go = 0; gd_event(GD_EV_LET_GO); } }
static void guide_flip(lv_event_t *e) { set_guide = !set_guide; setting_save_int("guide", set_guide); if (!set_guide) guide_shut(); }
static void guide_begin(void) {
    static const guide_api api = { guide_on, gd_count, gd_has, pad_up }; guide_start(&api);
    for (int i = 0; i < GD_SCREENS; i++) { char k[8]; snprintf(k, sizeof k, "gd%d", i); gd_seen[i] = (uint8_t)LV_CLAMP(0, setting_int(k, 0), GD_FIRST + 1); }
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) { lv_indev_add_event_cb(in, low_ev, LV_EVENT_PRESSED, NULL); lv_indev_add_event_cb(in, gd_press, LV_EVENT_PRESSED, NULL); lv_indev_add_event_cb(in, gd_press, LV_EVENT_SHORT_CLICKED, NULL); }
}
static void home_menu(void) {                                /* what stands on Home now */
    if (have_seed) {                                      /* a seed kept: shared/menu.js home_kept; Wipe only for a seed used once */
        const menu_do does[] = { { "sign", flow_ready, 0 }, { "watch_key", watch_key, 0 }, { "addresses", screen_addresses, 0 },
                                 { "wipe", seed_once ? home_wipe_ask : NULL, 0 }, { "settings", screen_settings, 0 } };
        home_n = menu_from("home_kept", does, MENU_N(does), home_items, 7);
    } else {                                              /* the first question: create a wallet, or bring the one you have */
        const menu_do does[] = { { "create", screen_create, 0 }, { "have", screen_have, 0 }, { "settings", screen_settings, 0 } };
        home_n = menu_from("home", does, MENU_N(does), home_items, 7);
    }
}
static void home_ready(void) { home_menu(); map_lay(home_items, home_n, NULL, NULL, true); }
/* The quick button at Home's top: quick.c */
static bool show_on(void);
static bool quick_rests(void) { const int p = guide_is()->phase; return !fs_t0 && !fm.on && !show_on() && !arr.timer && !mm_glide_ms && !mm_falling && !smi.comes && !sleep_stage && !bar_o && !gd_to_come() && (p == GUIDE_OFF || p == GUIDE_IDLE); }

static void quick_go(const char *id) { at_hand = strcmp(id, "invert"); if (!at_hand) light_turns(); else screen_palettes(NULL); }
static void quick_here(lv_obj_t *s) { static const quick_api api = { quick_rests, quick_go, sign_pic }; quick_make(s, NAVY, LIGHT, &api); }
static void screen_home(void) {
    at_hand = false; scr_bg = scr_ink = 0;                                  /* home is always in the base pair */
    lv_obj_t *s = new_screen();
    char b[120];
    home_menu();
    (void)b;                                                /* No question, version, dev or Wi-Fi line; the version is in Settings > Update software */
    no_back(s, "home"); marble_menu(s, NULL, home_items, home_n, NULL); home_at = lv_tick_get();
    face_logo(s); quick_here(s);
    guide_here(have_seed ? GD_S_SCREEN_HOME_A_SEED_IS_KEPT : GD_S_SCREEN_HOME); const bool wakes = wake_first && !fs_t0 && set_dim_on && set_sleep_s > 0; show(s); wake_due = wakes; if (wakes) { eye_sleep = eyes_lid = 1; smi_high(); } for (int i = 0; i < home_n; i++) if (home_items[i].go == screen_addresses) lv_timer_create(addresses_soon, 400, NULL);
}

/* ---------------- iPod: the click wheel, after the iPod's (Settings > iPod) ---------------- */
/* A light grey wheel with MENU at the top and the back, forward and play marks, round a small screen
   with a classic list. Slide round to move (faster spins move further), tap the middle to choose,
   tap MENU to go back; from the first list that is Extras. A long press leaves for Extras from anywhere. Just menus:
   nothing plays. */

#define W_ROWS POD_ROWS                                       /* the hint has the room of the sixth */
static const pod_list *w_path[4];                     /* shared/menu.js ipod.lists */
static int w_sel[4], w_depth;
static lv_obj_t *w_title, *w_row[W_ROWS], *w_lab[W_ROWS], *w_hint;

static const char *w_label(const pod_list *m, int i) {
    static char b[16];
    if (m->rows) return m->rows[i].name;
    snprintf(b, sizeof b, "%s %d", m->each, i + 1);
    return b;
}
static void w_paint(void) {
    const pod_list *m = w_path[w_depth];
    int s = w_sel[w_depth];
    int start = s - 2; if (start > m->n - W_ROWS) start = m->n - W_ROWS; if (start < 0) start = 0;
    lv_label_set_text(w_title, m->title);
    for (int k = 0; k < W_ROWS; k++) {
        int i = start + k;
        if (i >= m->n) { lv_obj_add_flag(w_row[k], LV_OBJ_FLAG_HIDDEN); continue; }
        lv_obj_remove_flag(w_row[k], LV_OBJ_FLAG_HIDDEN);
        bool on = i == s;
        lv_obj_set_style_bg_opa(w_row[k], on ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
        lv_obj_set_style_text_color(w_row[k], on ? LIGHT : NAVY, 0);
        lv_label_set_text(w_lab[k], w_label(m, i));
    }
}
static void w_step(int dir) {
    const pod_list *m = w_path[w_depth];
    int ni = w_sel[w_depth] + dir;
    if (ni < 0) ni = 0;
    if (ni > m->n - 1) ni = m->n - 1;
    if (ni == w_sel[w_depth]) return;                  /* the end of the list: no click, like the original */
    w_sel[w_depth] = ni; w_paint(); click_play();
}
static void w_center(void) {
    const pod_list *m = w_path[w_depth];
    int i = w_sel[w_depth];
    click_play();
    if (m->rows && m->rows[i].opens >= 0 && w_depth < 3) { w_path[++w_depth] = &POD_LISTS[m->rows[i].opens]; w_sel[w_depth] = 0; w_paint(); }
    else lv_label_set_text_fmt(w_hint, MENU_POD_ONLY, w_label(m, i));
}
static void w_back(lv_event_t *e) {                    /* MENU: one list back; from the first list, to Extras */
    click_play();
    if (w_depth > 0) { w_depth--; w_paint(); lv_label_set_text(w_hint, MENU_POD_HOW); }
    else screen_set_extras(NULL);
}
static void w_ring_tap(int deg) {
    if (deg < -60 && deg > -120) w_back(NULL);         /* MENU, at the top */
}

static lv_obj_t *w_mark(lv_obj_t *parent, const char *sym, lv_align_t al, int x, int y) {
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, sym);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(l, LIGHT, 0);
    lv_obj_align(l, al, x, y);
    return l;
}

static void screen_wheel(lv_event_t *e) {
    keep_awake = false;
    lv_obj_t *s = new_screen();
    w_depth = 0; w_path[0] = &POD_LISTS[0]; w_sel[0] = 0;

    lv_obj_t *menu_l = w_mark(s, MENU_POD_MENU, LV_ALIGN_TOP_MID, 0, 18);
    lv_obj_set_style_text_font(menu_l, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_letter_space(menu_l, 2, 0);
    w_mark(s, LV_SYMBOL_PREV, LV_ALIGN_LEFT_MID, 24, 0);
    w_mark(s, LV_SYMBOL_NEXT, LV_ALIGN_RIGHT_MID, -24, 0);
    w_mark(s, LV_SYMBOL_PLAY " " LV_SYMBOL_PAUSE, LV_ALIGN_BOTTOM_MID, 0, -20);

    lv_obj_t *scr = lv_obj_create(s);                  /* the small round screen in the middle: the page's pair the other way round */
    lv_obj_set_size(scr, POD_SCREEN, POD_SCREEN); lv_obj_center(scr);
    lv_obj_set_style_radius(scr, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_clip_corner(scr, true, 0);
    lv_obj_set_style_bg_color(scr, LIGHT, 0);
    lv_obj_set_style_border_width(scr, 0, 0);
    lv_obj_set_style_pad_all(scr, 0, 0);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_text_color(scr, NAVY, 0);

    w_title = lv_label_create(scr);
    lv_obj_set_style_text_font(w_title, &lv_font_montserrat_14, 0);
    lv_obj_align(w_title, LV_ALIGN_TOP_MID, 0, 22);
    lv_obj_t *rule = lv_obj_create(scr);
    lv_obj_set_size(rule, POD_SCREEN, 1); lv_obj_align(rule, LV_ALIGN_TOP_MID, 0, POD_LINE_Y);
    lv_obj_set_style_bg_color(rule, lv_color_mix(NAVY, LIGHT, 60), 0); lv_obj_set_style_border_width(rule, 0, 0);
    lv_obj_remove_flag(rule, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < W_ROWS; k++) {
        lv_obj_t *r = lv_obj_create(scr);
        lv_obj_set_size(r, POD_ROW_W, POD_ROW); lv_obj_align(r, LV_ALIGN_TOP_MID, 0, POD_ROW_Y + k * POD_ROW);
        lv_obj_set_style_radius(r, 6, 0);
        lv_obj_set_style_bg_color(r, NAVY, 0);
        lv_obj_set_style_border_width(r, 0, 0);
        lv_obj_set_style_pad_hor(r, 12, 0); lv_obj_set_style_pad_ver(r, 0, 0);
        lv_obj_remove_flag(r, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
        w_lab[k] = lv_label_create(r);
        lv_obj_set_style_text_font(w_lab[k], &lv_font_montserrat_14, 0);
        lv_obj_align(w_lab[k], LV_ALIGN_LEFT_MID, 0, 0);
        w_row[k] = r;
    }
    w_hint = lv_label_create(scr);
    lv_obj_set_style_text_font(w_hint, &lv_font_montserrat_12, 0);
    lv_obj_set_style_text_color(w_hint, lv_color_mix(NAVY, LIGHT, 190), 0);
    lv_label_set_text(w_hint, MENU_POD_HOW); lv_obj_set_width(w_hint, 150); lv_label_set_long_mode(w_hint, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(w_hint, LV_TEXT_ALIGN_CENTER, 0); lv_obj_align(w_hint, LV_ALIGN_TOP_MID, 0, 184);

    w_paint();
    static const wheel_cbs cbs = { .step = w_step, .center = w_center, .ring_tap = w_ring_tap, .hold = game_exit };
    wheel_attach(s, &cbs);
    no_back(s, "ipod");                                    /* No Back on it, so all of the wheel can be pressed; a long press leaves, as in the games */
    game_popup(s);
    show(s);
}


/* ---------------- first-start setup: pick the screen settings and the microphone by sight ---------------- */

static lv_obj_t *count_label, *version_label, *mic_btn[2], *count_ring; static uint32_t count_t0;
static lv_timer_t *setup_timer;
static int try_screen = 1, countdown, try_mic = 1;

static void stop_setup_timer(void) { if (setup_timer) { lv_timer_delete(setup_timer); setup_timer = NULL; } }
static void screen_mic_setup(void);

#define TRY_MS 10000                                         /* a screen setting shows this long, then the other one */
static void screen_tick(lv_timer_t *t) {
    if (lv_tick_elaps(count_t0) >= TRY_MS) {
        try_screen = try_screen == 1 ? 2 : 1;            /* the other start-up settings */
        display_panel_init(try_screen); count_t0 = lv_tick_get(); countdown = 0;
        lv_label_set_text_fmt(version_label, "Screen setting %d of 2", try_screen);
    }
    const uint32_t gone = LV_MIN(lv_tick_elaps(count_t0), TRY_MS); const int left = (int)(TRY_MS - gone + 999) / 1000;
    lv_arc_set_value(count_ring, (int)gone); if (left != countdown) lv_label_set_text_fmt(count_label, "%d", countdown = left);
}
static void screen_chosen(lv_event_t *e) {
    stop_setup_timer();
    setting_save_screen(try_screen);
    int m = mic_auto();                                  /* the puck can hear which input has a microphone */
    if (m) { setting_save_mic(m); clock_ask(ui_start); return; }  /* clear: no question. Then the time of day */
    screen_mic_setup();                                   /* not clear: you pick, by the waveform */
}
/* The first screen of all:  which is where Home has them, and "something
   around the circumference.. that fills up" for the 10 seconds: a ring along the edge of the glass, full when the other setting comes. A tap anywhere says yes. */
static void screen_setup(void) {
    lv_obj_t *s = new_screen(); no_back(s, "screen_setup"); lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(s, screen_chosen, LV_EVENT_CLICKED, NULL);
    home_ready(); him_x0 = (int)lrintf(lay.head.x); him_y0 = (int)lrintf(lay.head.y); him_r0 = (int)lrintf(lay.eye); him_unclothe(); him_off(); face_mood = MOOD_REST; face_now = pose_of(MOOD_REST); him_make(s, him_x0, him_y0, him_r0);
    count_ring = lv_arc_create(s); lv_obj_set_size(count_ring, 2 * LCD_R - 8, 2 * LCD_R - 8); lv_obj_center(count_ring); lv_arc_set_rotation(count_ring, 270); lv_arc_set_bg_angles(count_ring, 0, 360); lv_arc_set_range(count_ring, 0, TRY_MS); lv_arc_set_value(count_ring, 0);
    lv_obj_remove_style(count_ring, NULL, LV_PART_KNOB); lv_obj_remove_flag(count_ring, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < 2; k++) { const lv_part_t p = k ? LV_PART_INDICATOR : LV_PART_MAIN; lv_obj_set_style_arc_width(count_ring, STY_METER_H + 2, p); lv_obj_set_style_arc_color(count_ring, LIGHT, p); lv_obj_set_style_arc_opa(count_ring, k ? LV_OPA_COVER : (lv_opa_t)(255 * STY_METER_TRACK), p); }   /* the progress bar's look, bent round */
    lv_obj_t *t = text(s, "Can you see this?", &lv_font_montserrat_20, 220); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, him_y0 - him_r0 - 74);
    version_label = text(s, "", &lv_font_montserrat_14, 220); lv_obj_set_style_text_color(version_label, SOFT, 0); lv_obj_align(version_label, LV_ALIGN_TOP_MID, 0, him_y0 - him_r0 - 44);
    lv_obj_t *b = act_base(s, 60, screen_chosen, LV_EVENT_CLICKED, false), *l = lv_label_create(b); lv_obj_set_pos(b, LCD_R - 60, him_y0 + him_r0 + 18);
    lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0); lv_label_set_text(l, "Tap here"); lv_obj_align(l, LV_ALIGN_CENTER, 0, -15);
    count_label = lv_label_create(b); lv_obj_set_style_text_color(count_label, NAVY, 0); lv_obj_set_style_text_font(count_label, &lv_font_montserrat_28, 0); lv_obj_align(count_label, LV_ALIGN_CENTER, 0, 17);
    countdown = 0; count_t0 = lv_tick_get(); lv_label_set_text_fmt(version_label, "Screen setting %d of 2", try_screen);
    show(s); screen_tick(NULL); setup_timer = lv_timer_create(screen_tick, 33, NULL);
}

static struct { uint16_t v[LW_N]; int n; } mic_v;
static int mic_levels(uint16_t *o, int n) { const int l = mic_monitor_read(); if (l >= 0) mic_v.v[mic_v.n++ % LW_N] = (uint16_t)l; for (int i = 0; i < n; i++) o[i] = mic_v.n - n + i < 0 ? 0 : mic_v.v[(mic_v.n - n + i) % LW_N]; return mic_v.n; }
/* The two microphones, like the iOS camera's zoom picker: no frame. The one not chosen is just its
   number; the chosen one has a gray circle round it. Tap the other, or swipe, and the circle moves to it. This is
   the puck's way for small either-or choices. */
static void mic_size_cb(void *o, int32_t v) { lv_obj_set_size(o, v, v); lv_obj_align(o, LV_ALIGN_CENTER, lv_obj_get_style_x(o, 0), 0); }
static void paint_mic_buttons(void) {
    for (int i = 0; i < 2; i++) {
        bool on = try_mic == i + 1;
        lv_obj_set_style_bg_color(mic_btn[i], lv_color_hex(STY_PICKER_ON_BG), 0);
        lv_obj_set_style_bg_opa(mic_btn[i], on ? 220 : LV_OPA_TRANSP, 0);
        lv_obj_set_style_bg_grad_dir(mic_btn[i], LV_GRAD_DIR_NONE, 0);
        lv_obj_t *l = lv_obj_get_child(mic_btn[i], 0);
        lv_label_set_text(l, i ? "2" : "1");
        lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_set_style_text_opa(l, on ? LV_OPA_COVER : 170, 0);
        lv_obj_set_style_text_font(l, on ? &lv_font_montserrat_20 : &lv_font_montserrat_16, 0);
        lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, mic_btn[i]); lv_anim_set_exec_cb(&a, mic_size_cb);
        lv_anim_set_values(&a, lv_obj_get_width(mic_btn[i]), on ? 52 : 40); lv_anim_set_duration(&a, 160);
        lv_anim_set_path_cb(&a, lv_anim_path_overshoot);  /* a little snap as it grows */
        lv_anim_start(&a);
    }
}
static int mic_x0;
static void mic_swipe(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (c == LV_EVENT_PRESSED) { mic_x0 = p.x; return; }
    if (c == LV_EVENT_RELEASED && LV_ABS(p.x - mic_x0) > 24) {
        int want = p.x < mic_x0 ? 2 : 1;                  /* swipe left for 2, right for 1 */
        if (want != try_mic) { try_mic = want; click_play(); mic_monitor_open(try_mic); paint_mic_buttons(); }
    }
}
static void mic_pick(lv_event_t *e) {
    if ((int)(intptr_t)lv_event_get_user_data(e) == try_mic) return;
    click_play();
    try_mic = (int)(intptr_t)lv_event_get_user_data(e);
    mic_monitor_open(try_mic);
    paint_mic_buttons();
}
static void mic_chosen(lv_event_t *e) {
    stop_setup_timer();
    mic_monitor_close();
    setting_save_mic(try_mic);
    if (mic_from_settings) { mic_from_settings = false; screen_set_sound(NULL); } else clock_ask(ui_start);
}
static void mic_leave(lv_event_t *e) { stop_setup_timer(); mic_monitor_close(); mic_from_settings = false; screen_set_sound(NULL); }   /* the microphone stays as it was */
static void screen_mic_setup(void) {
    lv_obj_t *s = new_screen();
    const int top = him_over(s, MOOD_HEAR);                 /* his eyes over the words, as on every page with a title, and clear of them */
    lv_obj_t *t = text(s, "Talk, and keep the one that shows your voice", &lv_font_montserrat_16, 240);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, top + 2);
    memset(&mic_v, 0, sizeof mic_v); live_wave(s, LIGHT, mic_levels, STY_WAVE_MIC_STEP, STY_WAVE_MIC_Y, STY_WAVE_MIC_H);
    lv_obj_t *pill = lv_obj_create(s);                       /* an invisible strip to swipe on: no frame */
    lv_obj_remove_style_all(pill);
    lv_obj_set_size(pill, 150, 70); lv_obj_align(pill, LV_ALIGN_CENTER, 0, 10);
    lv_obj_add_flag(pill, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(pill, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(pill, mic_swipe, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(pill, mic_swipe, LV_EVENT_RELEASED, NULL);
    for (int i = 0; i < 2; i++) {
        mic_btn[i] = lv_button_create(pill);
        lv_obj_remove_style_all(mic_btn[i]);
        lv_obj_set_style_bg_opa(mic_btn[i], LV_OPA_COVER, 0);
        lv_obj_set_style_radius(mic_btn[i], LV_RADIUS_CIRCLE, 0);
        lv_obj_set_size(mic_btn[i], 40, 40);
        lv_obj_set_style_x(mic_btn[i], i ? 34 : -34, 0);
        lv_obj_align(mic_btn[i], LV_ALIGN_CENTER, i ? 34 : -34, 0);
        lv_obj_t *l = lv_label_create(mic_btn[i]); lv_obj_center(l);
        lv_obj_add_flag(mic_btn[i], LV_OBJ_FLAG_EVENT_BUBBLE);
        lv_obj_add_event_cb(mic_btn[i], mic_pick, LV_EVENT_CLICKED, (void *)(intptr_t)(i + 1));
    }
    if (mic_from_settings) { add_back(s, mic_leave); side_next(s, "Use", mic_chosen, false); }
    else { no_back(s, "mic_setup"); round_main(s, "This one hears me", mic_chosen, LV_EVENT_CLICKED); }
    try_mic = setting_mic() ? setting_mic() : 1;
    mic_monitor_open(try_mic);
    paint_mic_buttons();
    guide_here(GD_S_SCREEN_MIC_SETUP); show(s);
}

#if UPDATER
void ui_setup(void) { }
#else
void ui_setup(void) {
    sound_q = xQueueCreate(16, sizeof(sound_event));
    try_screen = setting_screen() ? setting_screen() : 1;
    guide_begin(); screen_setup();
}
#endif

/* ---------------- start and loop ---------------- */

#if UPDATES
/* While the puck rests: asked by sleep_check(), which knows how long nobody touched it. stage: 0 awake, 1 dim, 2 dark */
#ifndef UPD_FIRST_MS
#define UPD_NOTE_MS 6000                                    /* how long "New version updated" stays, unless it is tapped away */
#define UPD_FIRST_MS 60000                                  /* the first look after the power came on */
#endif
static uint32_t upd_next = UPD_FIRST_MS; static bool upd_self;   /* upd_self: the look that goes on now was begun here */
/* At every start: it lives without a battery, so it is seldom on for long. Once Home is there it looks, and if there is a new version it shows it: on Yes it downloads at once, on Ask it waits for Update.
   Someone who has gone on to do something isn't stopped: it waits until Home is back. The version that runs stays whole until the new one is written and checked, so the power may go at any moment (newer.c) */
#ifndef UPD_UP_MS
#define UPD_UP_MS 9000                                      /* not before main.c has kept this version: until then no other can be written */
#endif
static enum { UP_DUE, UP_ON, UP_OVER } upd_up; static uint32_t upd_up_next = UPD_UP_MS; static int upd_up_tries, upd_soons; static bool upd_fresh; static lv_obj_t *upd_note; static uint32_t upd_note_t;   /* upd_fresh: another version than last time */
#if CONFIG_PUCK_DEV_UPDATE
static void nv_do(lv_event_t *e) {                          /* what the question was answered with: 0 go on, 1 not now, 2 never this one */
    if (newer()->held) { nv_open(); return; }               /* too late meanwhile */
    if (!menu_arg) { if (nv.page == NV_OFFER) { nv.page = NV_LOAD; nv.left = LAST_S; if (newer()->state != NEWER_READY) newer_start(NEWER_TAKE); } nv_open(); return; }
    if (menu_arg == 2) setting_save_int("upd_skip", (int)release_number(newer()->version)); newer_stop(); nv.over = true; nv.back(NULL);   /* and the Wi-Fi goes off; one that is here already stays ready */
}
static void nv_ask(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR menu_item it[4]; const bool offer = nv.page == NV_OFFER; const uint32_t bg = PAL(0, 1), ink = PAL(0, 0); scr_bg = ink; scr_ink = bg;
    it[0] = (menu_item){ offer ? MENU_UPD_NOW : MENU_UPD_KEEP, nv_do, 0, .bg = bg, .ink = ink, .r = 54 }; it[1] = (menu_item){ offer ? MENU_UPD_LATER : MENU_UPD_CANCEL, nv_do, 1, .bg = bg, .ink = ink, .r = 42 }; it[2] = (menu_item){ MENU_UPD_SKIP, nv_do, 2, .bg = bg, .ink = ink, .r = 42 }; it[3] = menu_back(nv_keep);
    lv_obj_t *s = new_screen(); keep_awake = true; mm_called = PAGE_UPDATE; marble_menu(s, offer ? MENU_UPD_STOP_OFFER : MENU_UPD_STOP, it, 4, NULL); show(s);
}
#endif
static bool upd_there(int stage) {                          /* one was found: it is offered once, unless it was to be skipped */
    const newer_t *n = newer(); if (setting_int("upd_skip", 0) == (int)release_number(n->version)) return false; if (!on_home() || fm.on || stage) return true;
    upd_up = UP_OVER; upd_self = false; upd_next = lv_tick_get() + 360 * 60000u; upd_offer(done_cb, upd_goes()); return true;
}
static bool upd_start(int stage) {                          /* true: it is at it, and the looking at rest waits */
    const newer_t *n = newer(); const bool home = on_home() && !fm.on; const uint32_t now = lv_tick_get();
    if (upd_note_t && !fm.on) {                             /* the page that says so is up, and goes by itself */
        if (home || (upd_note && upd_note != lv_screen_active())) { upd_note = NULL; upd_note_t = 0; } else { upd_note = lv_screen_active(); if (now - upd_note_t > UPD_NOTE_MS) { upd_note = NULL; upd_note_t = 0; done_cb(NULL); return true; } }
    }
    if (upd_fresh && home && !stage) { char b[40]; upd_fresh = false; screen_note(MOOD_GOOD, MENU_UPD_UPDATED, upd_have(b, NULL), done_cb); upd_note_t = now | 1; return true; }
    if (upd_up == UP_OVER) return false;
    if (upd_up == UP_DUE) {
        if ((int32_t)(now - upd_up_next) < 0) return true; if (stage || upd_mode_at() == UPD_NEVER || !net_known(NULL, 0)) { upd_up = UP_OVER; upd_next = now; return false; }   /* nobody there any more: that is for the looking at rest */
        if (home && !newer_busy() && !keep_awake && !upd_would_lose()) upd_up = newer_start(NEWER_LOOK) ? UP_ON : UP_OVER; return true;
    }
    if (newer_busy()) return true; if (n->state == NEWER_FOUND && upd_there(stage)) return true;
    if (n->state == NEWER_SOON && upd_soons++ < NEWER_AGAINS) { upd_up = UP_DUE; upd_up_next = now + NEWER_AGAIN_MS; return true; }   /* it is being signed: in a minute */
    if (n->state == NEWER_FAILED && ++upd_up_tries < 3) { upd_up = UP_DUE; upd_up_next = now + 30000; return true; }
    upd_up = UP_OVER; upd_soons = 0; if (n->state != NEWER_FAILED) upd_next = now + (n->state == NEWER_SOON ? 60 : 360) * 60000u; return false;
}
static void upd_rest(int stage) {                           /* and while nobody touched it for long, some hours later: only a look, and what it finds is offered once somebody is there */
    if (upd_start(stage) || newer_busy()) return; const newer_t *n = newer(); const uint32_t now = lv_tick_get();
    if (upd_self) { if (n->state == NEWER_FOUND && upd_there(stage)) return; upd_self = false; upd_next = now + (n->state == NEWER_SOON && upd_soons++ < NEWER_AGAINS ? NEWER_AGAIN_MS : (n->state == NEWER_FAILED || n->state == NEWER_SOON ? 60 : 360) * 60000u); if (n->state != NEWER_SOON) upd_soons = 0; }
    if (stage < (set_off_on ? 2 : 1) || !on_home() || keep_awake || (int32_t)(now - upd_next) < 0) return;
    if (upd_would_lose() || upd_mode_at() == UPD_NEVER || !net_known(NULL, 0) || !(upd_self = newer_start(NEWER_LOOK))) upd_next = now + 600000;
}
/* The first start of another version: it says so */
static void upd_begin(void) {
#if CONFIG_PUCK_AWAY
    upd_up = UP_OVER; upd_self = ui_dark() || newer()->state == NEWER_FOUND;   /* it was just looked for, or is still to be offered. No look at the start: that would be a restart under somebody's finger */
#endif
    const int now = (int)release_number(PUCK_VERSION), was = setting_int("ver_seen", 0); if (was == now) return;
    setting_save_int("ver_seen", now); if (was) upd_fresh = true;
}
#endif
#if UPDATER
static bool peeks; static uint32_t peek_t;                  /* it looks with the screen dark */
static void away_home(void) { newer_home(false); }
bool ui_dark(void) { return setting_int("away", 0) == AWAY_GLANCE && !newer_dirty(); }
void ui_start(void) {
    settings_read(); const int what = setting_int("away", 0); setting_save_int("away", AWAY_NOTHING);   /* once: after a power cut the main one comes back */
    if (newer_dirty()) { if (net_known(NULL, 0)) upd_offer(upd_over, true); else held_page("The new version did not come whole."); return; } if (!newer_whole()) { held_page("The new version did not start."); return; }
    switch (what) {
    case AWAY_FILE: screen_update(NULL); break; case AWAY_WIFI: screen_net_new(NULL); break; case AWAY_LOOK: screen_look(NULL); break; case AWAY_ASK: upd_offer(upd_over, false); break; case AWAY_TAKE: upd_offer(upd_over, true); break;
    case AWAY_GLANCE: peeks = newer_start(NEWER_LOOK); peek_t = lv_tick_get(); if (peeks) break; /* fall through */
    default: newer_home(false);
    }
}
void ui_poll(void) {
    clock_keep(false); if (!peeks) return; const bool woken = lv_display_get_inactive_time(NULL) + 300 < lv_tick_elaps(peek_t); if (woken) newer_stop(); if (woken || !newer_busy()) newer_home(!woken);
}
static bool show_on(void) { return false; }
static void show_here(lv_obj_t *s, lv_event_cb_t go) { }
static bool him_tapped(lv_point_t p) { return false; }
#else
void ui_start(void) {
    settings_read(); guide_begin(); lv_timer_create(settings_soon, 60, NULL);
#if LV_FONT_DEJAVU_16_PERSIAN_HEBREW
    heb_font = lv_font_dejavu_16_persian_hebrew;
#endif
    heb_font.fallback = &lv_font_montserrat_16;
    click_start();                               /* headphone click; the puck works without it */
    /* no version on the screens: only in Settings > About */
    if (!sound_q) sound_q = xQueueCreate(16, sizeof(sound_event));
    {   /* only a seed the user chose to keep inside the puck; an SD card is read only on Load from the SD card */
        char words[300], pass[260];
        if (puck_seed_read(words, sizeof words, pass, sizeof pass) && !load_seed(words, pass))
            { memzero(words, sizeof words); memzero(pass, sizeof pass); screen_error("Kept seed", "The seed kept inside Jonemo is not a valid BIP-39 seed. Delete it in Settings."); return; }
        memzero(words, sizeof words); memzero(pass, sizeof pass);
    }
    if (ui_dark()) { home_ready(); screen_home(); sleep_stage = 2; display_sleep(2); } else screen_splash();
#if UPDATES
    upd_begin();
#endif
}

/* Dim the screen after a while without a touch, then turn its light off; a tap wakes it (display.c, touch.c). */
/* ---------------- his show, the screensaver ----------------
   Show.c knows what he does and what a touch means, him.c draws him; here is what the screen has to do with it, as js/circle.js does it in the app. The eyes on the screen are
   the eyes of the show: they stay where they are while all the rest fades into the page, and only then go slowly to the middle; on the way back the rest fades in round
   them. While it plays LVGL draws nothing: whole pictures go past it to the glass, by both cores, and the screen lies under it as it was. */
enum { SHOW_BEGIN = -1, SHOW_WAKE = -2 };                   /* how it starts: from the beginning, or he only wakes up; else straight at a stage */
static struct {
    bool on, own, here, still, waking, later, eyes_too; lv_obj_t *scr, *net; lv_timer_t *clock; show_light light;   /* own: his eyes were on the screen; here: he wakes up on the screen, at his place there, and nothing else of it changes; still: he is in the middle from the start; waking: he only wakes up; later: the picture of the screen is made when it's needed */
    float x, y, e, t, out, f, u, f0, u0; int rounds; uint32_t last; uint16_t *page, *under; him_pic *eyes, *pic; lv_color_t ink, paper; film_word tip[4]; int part, off0; float low, small; him_pose lips; bool home, had; lv_obj_t *wheel;   /* x, y, e: his eyes on the screen, from its middle; f: how much of the page is there; u: how far he is on his way to the middle; page: the page with nothing on it; under: the screen; tip: the words of ask.c, off, on, how to wake him, and the per cent, which are at part; low, small: where he stands and how big while they are up; wheel: the seconds until it dims, under the bulb; off0: Screen off as it was when the show began */
} sw;
static lv_obj_t *plays; static lv_event_cb_t plays_go; static void show_here(lv_obj_t *s, lv_event_cb_t go) { plays = s; plays_go = go; }   /* a page without circles where he may play too, and what opens it */
static float show_random(void) { return esp_random() / 4294967296.0f; }
static float in_out(float t) { return ease_soft(t); }
static bool on_home(void) { return mm_scr && mm_scr == lv_screen_active() && mm_items == home_items; }
static bool show_on(void) { return sw.on; }
static bool show_can(bool moving) {                         /* moving: whatever still moves there doesn't matter. Never over a screen in the middle of something (shared/menu.js middle), a code, or while anything moves */
    lv_obj_t *const s = lv_screen_active(); if (sw.on || fm.on || keep_awake || !s || (s != mm_scr && s != plays) || lv_obj_has_flag(s, CODE_FILLS) || mm_dragging || pull.on || bar_o || gd.up || gd.low > 0 || guide_talking()) return false;
    if (!moving && (arr.timer || mm_glide_ms || mm_falling)) return false;
    if (s == mm_scr) for (int i = 0; i < MENU_MIDDLE_N; i++) if (!strcasecmp(mm_name, MENU_MIDDLE[i])) return false;
    if (way_plain()) return false;                          /* his show needs both pictures */
    return shot_open(&fm.shot[0], NULL) && shot_open(&fm.shot[1], NULL) && (sw.pic || (sw.pic = him_new(true))) && (sw.eyes || (sw.eyes = him_new(false)));
}
static void show_page(void) {                               /* the page alone, in the colors of the screen he comes over, with nothing on it */
    lv_obj_t *o = lv_obj_create(NULL); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); page_face(o); sw.paper = NAVY; sw.ink = LIGHT;
    lv_obj_add_event_cb(o, glass_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_update_layout(o); rows_of(o, sw.page, 0, FILM_W); lv_obj_delete(o);
}
static inline uint16_t mix32(uint16_t a, uint16_t b, uint32_t m) {   /* m: how much of b, 0 to 32 */
    const uint32_t p = (a | (uint32_t)a << 16) & 0x07E0F81F, q = (b | (uint32_t)b << 16) & 0x07E0F81F, r = (p + ((q - p) * m >> 5)) & 0x07E0F81F; return (uint16_t)(r | r >> 16);
}
static void show_him(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* him; while something is up over him nothing of him comes out of his own smaller circle */
    if (sw.small >= 1) { him_rows(sw.pic, px, stride, x1, y1, x2, y2); return; }
    const float r = LCD_R * sw.small; for (int y = y1; y <= y2; y++) { const float d = y + .5f - LCD_R - sw.low, h = r * r - d * d; if (h <= 0) continue; const int w = (int)sqrtf(h), a = LV_MAX(x1, LCD_R - w), b = LV_MIN(x2, LCD_R + w - 1); if (a <= b) him_rows(sw.pic, px + (y - y1) * stride + a - x1, stride, a, y, b, y); }
}
static void show_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* on both cores at once: only reads sw */
    const int w = x2 - x1 + 1; const uint32_t m = (uint32_t)(sw.f * 32 + .5f);
    for (int y = y1; y <= y2; y++) {
        uint16_t *const o = px + (y - y1) * stride; const uint16_t *const g = sw.page + y * FILM_W + x1, *const b = sw.under + y * FILM_W + x1;
        if (sw.here) { memcpy(o, b, 2 * (size_t)w); continue; }
        if (m >= 32) { memcpy(o, g, 2 * (size_t)w); continue; }
        if (!m) memcpy(o, b, 2 * (size_t)w); else for (int x = 0; x < w; x++) o[x] = mix32(b[x], g[x], m);
        uint16_t row[FILM_W]; memcpy(row, o, 2 * (size_t)w); show_him(row, w, x1, y, x2, y); dome_over(row, w, o, w, x1, y, x2, y); for (int x = 0; x < w; x++) if (row[x] != o[x]) o[x] = mix32(o[x], row[x], m);
    }
    if (m >= 32 || sw.here) { show_him(px, stride, x1, y1, x2, y2); dome_over(px, stride, (sw.here ? sw.under : sw.page) + y1 * FILM_W + x1, FILM_W, x1, y1, x2, y2); }   /* the glass is over him too, not only over the page */
    if (sw.eyes_too || ask_shows()) him_rows(sw.eyes, px, stride, x1, y1, x2, y2);
    for (int i = 0; i < 4; i++) if (sw.tip[i].a && sw.tip[i].opa > .02f) film_word_rows(&sw.tip[i], px, stride, x1, y1, x2, y2);
    if (sw.wheel && ask_wheel() * sw.f > .02f) carousel_rows(sw.wheel, lv_color_to_u16(sw.ink), ask_wheel() * sw.f, px, stride, x1, y1, x2, y2);
}
static void show_word(int i, ask_word w, float much) { film_word *const t = &sw.tip[i]; t->x = LCD_R + w.x; t->y = LCD_R + w.y; t->opa = w.opa * much; t->ink = lv_color_to_u16(sw.ink); }
static void show_lips(float x, float y, float e) {           /* from the show's mouth to the small one of shared/guide.js how.mouth, as smi_now() has it under his eyes */
    const float k = in_out(sw.out / (STY_SHOW_BACK_MS / 1000.0f) / .7f); him_pose q = sw.lips; if (!sw.had) q.mc = q.mo = 0; const float deep = mixf(q.mc * STY_FACE_MOUTH_BEND, GD_MOUTH_CURVE / 2, k), low = mixf(STY_FACE_MOUTH_Y + q.mc * STY_FACE_MOUTH_BEND / 2, GD_MOUTH_Y + GD_MOUTH_CURVE / 4, k);
    q.mw = mixf(sw.had ? q.mw : .05f, GD_MOUTH_W0, k); q.mo *= 1 - k; q.mx *= 1 - k; q.wave *= 1 - k; q.mc = deep / STY_FACE_MOUTH_BEND; him_mouth(sw.eyes, x, y + (low - deep / 2) * e, e, &q, mixf(STY_FACE_MOUTH_W, GD_MOUTH_LINE, k));
}
static void show_picture(void) {                            /* over the screen: the page fades in, then he on it */
    if (sw.home && sw.out > 0) show_mouthless(); float x, y, e; show_eye(&x, &y, &e); const float u = sw.u, E = mixf(sw.e, e, u), X = mixf(sw.x, x, u), Y = mixf(sw.y, y, u), k = E / e;
    ask_room(&sw.low, &sw.small); const float s = sw.small, l = sw.low;
    him_begin(sw.pic, sw.ink, sw.paper); show_draw(sw.pic, u < 1 || s < 1, (X - x * k) * s, (Y - y * k) * s + l, k * s); him_finish(sw.pic);
    sw.eyes_too = sw.own && !sw.here && (u < 1 || sw.f < 1);            /* his eyes never fade: they are the same ones all the way. Nor does his mouth on the way to Home: it gets to be the one that goes down onto the arc there */
    him_begin(sw.eyes, sw.ink, sw.paper); if (sw.eyes_too) { him_pose q; show_pose(&q); him_face(sw.eyes, LCD_R + X * s, LCD_R + Y * s + l, E * s, &q, (him_has){ 0 }, false); if (sw.home && sw.out > 0) show_lips(LCD_R + X * s, LCD_R + Y * s + l, E * s); } ask_draw(sw.eyes, sw.f); him_finish(sw.eyes);   /* and what a touch brought up, over all of him, with its words */
    const float much = sw.f; show_word(0, ask_said(), sw.light.kept ? 0 : much); show_word(1, ask_said(), sw.light.kept ? much : 0); show_word(2, ask_wake(), much); show_word(3, ask_part(), much);
    const int part = (int)lrintf(ask_bright() * 100); if (sw.tip[3].opa > .02f && part != sw.part) { char b[24]; const int n = snprintf(b, sizeof b, MENU_SHOW_BRIGHT, part); heap_caps_free(sw.tip[3].a); sw.tip[3].a = NULL; film_mask(&sw.tip[3], b, n, &lv_font_montserrat_14); show_word(3, ask_part(), much); sw.part = part; }
    display_paint(show_paint);
}
static void show_says(void) {                               /* what the light does while the bulb is off, with the seconds: the first of the two that comes */
    const int off = set_off_on ? set_off_s : 0; const bool dims = set_dim_s > 0 && (!off || set_dim_s < off); char b[48]; if (dims || off) snprintf(b, sizeof b, dims ? MENU_SHOW_DIM : MENU_SHOW_OFF, dims ? set_dim_s : off); else strlcpy(b, MENU_SHOW_ON, sizeof b);
    heap_caps_free(sw.tip[0].a); sw.tip[0].a = NULL; film_mask(&sw.tip[0], b, (int)strlen(b), &lv_font_montserrat_14); show_word(0, ask_said(), sw.light.kept ? 0 : sw.f);
}
static void show_turned(void *ctx, int i, bool done) {      /* Settings > Screensaver > Dim screen itself. Screen off stays later than that, and is again what it was when there is room for it */
    set_dim_s = secs_of(i); if (set_off_on && sw.off0 > 0) set_off_s = set_dim_s >= sw.off0 ? secs_of(LV_MIN(i + 1, SECS_N - 1)) : sw.off0; sw.light.dim_s = set_dim_s; sw.light.off_s = set_off_on ? set_off_s : 0; light_stay(&sw.light); show_says(); if (done) sv_save(1);
}
static void show_shut(void) {                               /* it is over, and LVGL has its screen back */
    if (!sw.on) return;
    dome_page(lv_color_to_u32(NAVY) & 0xFFFFFF); sw.on = false; if (sw.clock) { lv_timer_delete(sw.clock); sw.clock = NULL; } sw.wheel = NULL; if (sw.net) { lv_obj_delete(sw.net); sw.net = NULL; }
    lv_display_enable_invalidation(NULL, true); lv_obj_invalidate(lv_screen_active()); lv_obj_invalidate(lv_layer_top()); lv_obj_invalidate(lv_layer_sys());
    for (int i = 0; i < 4; i++) { heap_caps_free(sw.tip[i].a); sw.tip[i].a = NULL; }
    him_free(sw.pic); sw.pic = NULL; him_new_p = him_new_c = true; if (sleep_stage < 2) lv_display_trigger_activity(NULL);
}
static void show_level(int level) { if (level == sleep_stage && level == display_sleeping()) return; sleep_stage = level; if (level >= 2) clock_keep(true);   /* it goes dark: a good moment to save the time */
    display_sleep(level); }
static void show_under(void) {                              /* the screen as it is now, without his two eyes, which are there already: there is never a second pair. here: without him. Home is without his mouth too, and its arc is still below: he brings the one and is followed by the other (smi_step) */
    lv_obj_t *const him = sw.here ? him_on(sw.scr) : NULL; if (him) lv_obj_add_flag(him, LV_OBJ_FLAG_HIDDEN);
    if (sw.home) { smi_high(); smi.away = true; } him_no_eyes = sw.own; lv_obj_update_layout(sw.scr); rows_of(sw.scr, sw.under, 0, FILM_W); him_no_eyes = smi.away = false; if (him) lv_obj_remove_flag(him, LV_OBJ_FLAG_HIDDEN);
}
static void show_eyes_back(void) {                          /* his eyes go on as they are in the show */
    him_pose q; show_pose(&q); if (sw.own) { look_x = look_a = look_tx = q.px; look_y = look_b = look_ty = q.py; } eye_next = lv_tick_get() + 900; eye_blink = 0; eye_sleep = eyes_lid = sw.here ? LV_CLAMP(0.0f, LV_MAX(q.lid, q.lidR), 1.0f) : 0;
}
static void show_over(void) {                               /* back: his eyes to their place, and the screen round them */
    if (!sw.on || sw.out > 0) return;
    if (sw.here) { show_eyes_back(); show_shut(); return; }
    sw.out = 1e-6f; sw.f0 = sw.f; sw.u0 = sw.u; show_pose(&sw.lips); if (sw.home) sw.had = show_mouthless(); show_level(0); if (sw.later || sw.own) { sw.later = false; show_under(); }
    lv_obj_remove_flag(sw.net, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(sw.wheel, LV_OBJ_FLAG_CLICKABLE); for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) lv_indev_wait_release(in);   /* this touch presses nothing */
    sw.last = lv_tick_get();
}
static float show_bright(void) { return setting_brightness() / 100.0f; }   /* the one of Settings > Brightness */
static void show_leave(void) {                              /* a swipe up. On Home he wakes up when it had been dark, tired after a long time; elsewhere, and in the light, he only goes back */
    if (sw.light.slept > 0 && on_home()) { sw.waking = true; sw.light.offer = false; show_wake(sw.light.slept >= 60, (him_has){ .mouth = sw.home }); sw.last = lv_tick_get(); } else show_over();
}
static void show_does(ask_event what, bool done) {          /* the rules of a touch are ask.c's */
    if (what == ASK_END) { show_leave(); return; } if (what == ASK_BULB) show_nod();
    if (what == ASK_BRIGHT) { const int v = LV_CLAMP(5, (int)lrintf(ask_bright() * 100), 100); display_backlight(v); if (done) setting_save_brightness(v); }
}
static void show_touched(lv_event_t *e) {
    if (!sw.on || sw.out > 0) return; const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const float x = p.x - LCD_R, y = p.y - LCD_R;
    if (sw.waking) { if (c == LV_EVENT_PRESSED) show_over(); return; }
    if (c == LV_EVENT_PRESSED) show_does(ask_down(&sw.light, x, y, show_bright()), false); else if (c == LV_EVENT_PRESSING) show_does(ask_move(&sw.light, x, y), false); else show_does(ask_up(&sw.light, x, y, c == LV_EVENT_PRESS_LOST), true);
}
static void show_lit(void) {                                /* touch.c brought the light back: that touch is his too */
    if (sw.waking) { show_over(); return; } ask_down(&sw.light, 0, 0, show_bright()); ask_up(&sw.light, 0, 0, true); show_level(0);
}
static void show_tick(lv_timer_t *t) {
    if (lv_screen_active() != sw.scr || fm.on) { show_shut(); return; }   /* another screen came up meanwhile */
    const float dt = LV_MIN(lv_tick_elaps(sw.last), 150u) / 1000.0f; sw.last = lv_tick_get(); if (dt <= 0) return;
    if (!sw.out && display_sleeping() < sleep_stage) { show_lit(); if (!sw.on) return; }
    if (sw.out > 0) {
        sw.out += dt; const float s = sw.out / (STY_SHOW_BACK_MS / 1000.0f); sw.u = sw.u0 * (1 - in_out(s / .7f)); sw.f = sw.f0 * (1 - in_out((s - .35f) / .65f));
        if (s >= 1) { show_eyes_back(); show_shut(); return; }
    } else if (sw.here) sw.t += dt; else { sw.t += dt; sw.f = in_out(sw.t * 1000 / STY_SHOW_FADE_MS); sw.u = sw.still ? 1 : in_out((sw.t * 1000 - STY_SHOW_FADE_MS) / STY_SHOW_MOVE_MS); }
    if (!sw.out && !sw.waking) { light_tick(&sw.light, dt); show_level(sw.light.level); }
    if (!sw.out) { lv_obj_update_flag(sw.wheel, LV_OBJ_FLAG_CLICKABLE, carousel_turns(sw.wheel) || ask_wheel() > .6f); if (carousel_turns(sw.wheel)) light_stay(&sw.light); }
    if (sleep_stage == 2) return;                           /* nobody can see him: he goes on when the light is back */
    for (float left = dt; left > .0005f; left -= .05f) { show_step(LV_MIN(left, .05f)); if (!sw.out) ask_step(&sw.light, LV_MIN(left, .05f), ask_held() ? ask_bright() : show_bright()); }
    if (show_rounds() != sw.rounds) { sw.rounds = show_rounds(); light_ended(&sw.light); }
    if (sw.waking ? !show_waking() : !light_playing(&sw.light)) { show_over(); if (!sw.on) return; }
    show_picture();
}
static void show_start(int how, bool slept) {               /* slept: he really has, so waking up takes him longer */
    lv_obj_t *const s = lv_screen_active(); if (!show_can(how == SHOW_WAKE || how >= 0)) return;
    guide_shut(); if (how != SHOW_WAKE) lv_refr_now(NULL); sw.on = true; sw.scr = s; sw.page = fm.shot[1].px; sw.under = fm.shot[0].px; sw.net = NULL; sw.waking = how == SHOW_WAKE; sw.still = sw.waking; sw.out = 0;
    sw.own = him_on(s) && !him_light; sw.home = sw.own && smiles(s); sw.here = sw.waking && sw.own && !sleep_stage; sw.x = sw.own ? him_x - LCD_R : 0; sw.y = (sw.own ? eye_at : STY_FACE_EYE_Y) - LCD_R; sw.e = sw.own ? eye_r : STY_FACE_EYE_PX;
    const bool lit = !sw.waking || !sleep_stage; if (sw.here) show_under(); else if (lit) display_picture(sw.under); sw.later = !sw.here && (sw.waking || mm_timer || arr.timer); sw.t = lit ? 0 : 100; sw.f = sw.u = lit ? 0 : 1; show_page();
    light_init(&sw.light, set_dim_on ? set_sleep_s : 0, set_dim_s, set_off_on ? set_off_s : 0); sw.light.sure_s = STY_SHOW_SURE_S; sw.light.idle = sw.waking ? 0 : lv_display_get_inactive_time(NULL) / 1000.0f; ask_open(); sw.off0 = set_off_s; show_says(); { const char *const say[3] = { NULL, MENU_SHOW_ON, MENU_SHOW_WAKE }; for (int i = 1; i < 3; i++) film_mask(&sw.tip[i], say[i], (int)strlen(say[i]), &lv_font_montserrat_14); sw.part = -1; }
    show_look look = { .day = lv_color_brightness(sw.paper) > lv_color_brightness(sw.ink), .fall_s = mo_fall(), .random = show_random }; look.dark = look.day ? sw.ink : sw.paper; look.light = look.day ? sw.paper : sw.ink;
    for (int i = 0; i < 5; i++) { look.marbles[i] = lv_color_to_u16(lv_color_hex(pal_def[i + 1][0])); look.deep[i] = lv_color_to_u16(lv_color_hex(pal_def[i + 1][1])); }   /* Glacier, Burgundy, Lavender, Sage, Citrus */
    show_open((show_parts){ { true, true, true, true }, true, HIM_TIE | HIM_HAT | HIM_HAIR | (face_set[F_SHOW_PHONES] ? HIM_PHONES : 0) | (face_set[F_SHOW_BUDS] ? HIM_BUDS : 0) }, &look); him_pose was = him_now(); was.lid = was.lidR = 0; was.pr = STY_FACE_PUPIL;
    if (sw.waking) { him_has face = sw.here ? him_face_has() : (him_has){ 0 }; face.mouth |= sw.home; show_wake(slept, face); show_settled(); } else { if (how >= 0) { show_goto(how); light_play(&sw.light); light_keep(&sw.light, true); } else { static const float hello[2] = STY_SHOW_HELLO; show_begin(); light_hello(&sw.light, hello[0], hello[1]); } show_settled(); show_step(1 / 60.0f); if (sw.own) show_take(&was); }
    sw.rounds = show_rounds(); lv_display_enable_invalidation(NULL, false); show_level(sw.light.level); if (sw.waking) lv_display_trigger_activity(NULL);
    lv_obj_t *n = sw.net = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(n); lv_obj_set_size(n, 2 * LCD_R, 2 * LCD_R); lv_obj_add_flag(n, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(n, LV_OBJ_FLAG_SCROLLABLE); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(n, show_touched, pull_when[i], NULL);   /* catches every touch */
    sw.wheel = carousel_make(n, LCD_R, LCD_R + (int)STY_ASK_WHEEL_Y, &(carousel){ .n = SECS_N, .item = sv_item, .turned = show_turned, .px = (int)STY_ASK_WHEEL_PX, .ink = LIGHT }, secs_at(set_dim_s)); lv_obj_remove_flag(sw.wheel, LV_OBJ_FLAG_CLICKABLE); lv_obj_update_layout(n);
    sw.last = lv_tick_get(); sw.clock = lv_timer_create(show_tick, 16, NULL); display_motion(MOTION_MENU); show_picture();
}
static bool him_tapped(lv_point_t p) {                      /* a tap on his eyes on Home: he dances right away */
    if (!on_home() || !him_on(mm_scr) || hypotf(p.x - him_x, p.y - eye_at) >= LV_MAX(2.4f * eye_r, 24.0f) || !show_can(true)) return false;
    show_start(show_stage("headphones"), false); return sw.on;
}
/* v1.1.411: the screensaver, the dimming and the screen going off each count from the last touch on their own,
   in any order, the lowest first; with a code on the screen none of them comes before Show QR's seconds. sleep_stage is
   display_sleep's level: 0 lit, 1 dimmed, 2 off. Once it is off nothing more starts. A touch brings the screen back. While his show
   plays its own rules hold (show_light in show.c). A screen where he can't play has his eyes shut meanwhile. */
static bool screen_dark(void) { return sleep_stage >= 2; }
#if CONFIG_PUCK_AWAY
bool ui_dark(void) { static int8_t was = -1; if (was < 0 && (was = setting_int("away_dark", 0) ? 1 : 0)) setting_save_int("away_dark", 0); return was; }   /* back from a look in the dark: the screen stays so until somebody touches it */
#else
bool ui_dark(void) { return false; }
#endif
static bool sleep_due(bool on, int s, uint32_t idle) {
    return on && s > 0 && idle > (uint32_t)LV_MAX(s, keep_awake && set_qr_on ? set_qr_s : 0) * 1000;
}
static void sleep_check(void) {
    static uint32_t dark_t;                                 /* since when it is dark */
    /* A finger held still on the screen counts as using it, so the screensaver never starts under it */
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in))
        if (lv_indev_get_type(in) == LV_INDEV_TYPE_POINTER && lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED) lv_display_trigger_activity(NULL);
#if UPDATES
    if (NEWER_ON) upd_rest(sleep_stage);
#endif
#if CONFIG_PUCK_AWAY
    static bool lit; if (ui_dark() && !lit && !(lit = lv_display_get_inactive_time(NULL) + 1000 < lv_tick_get())) return;
#endif
    if (sw.on) { eyes_asleep = false; if (sleep_stage < 2) dark_t = lv_tick_get(); return; }
    const uint32_t idle = lv_display_get_inactive_time(NULL); const bool nap = sleep_due(set_dim_on, set_sleep_s, idle);
    const int target = sleep_due(set_off_on, set_off_s, idle) ? 2 : sleep_due(true, set_dim_s, idle) ? 1 : 0;
    if (wake_due && idle < 100 && lv_indev_get_next(NULL) && lv_indev_get_state(lv_indev_get_next(NULL)) == LV_INDEV_STATE_PRESSED) wake_due = false;   /* a finger is there before he has woken up: his eyes are open at once */
    if (wake_due && on_home()) { if (mm_timer || !show_can(false)) return; wake_due = false; show_start(SHOW_WAKE, true); if (sw.on) return; }   /* once the opening's balls have come to rest as Home's circles */
    if (sleep_stage >= 2 && target < 2 && on_home() && set_dim_on && set_sleep_s > 0) { show_start(SHOW_WAKE, lv_tick_elaps(dark_t) >= 60000); if (sw.on) return; }
    eyes_asleep = nap; if (nap && target < 2) { show_start(SHOW_BEGIN, false); if (sw.on) return; }
    if (target == sleep_stage) return;
    if (target >= 2) dark_t = lv_tick_get();
    sleep_stage = target;
    if (target) display_sleep(target); else if (display_sleeping()) display_wake();   /* woken: the light comes back */
}

void ui_poll(void) {
    sound_event e; clock_keep(false);
    sleep_check();
#if ROOMY
    rec_watch();
#endif
    while (xQueueReceive(sound_q, &e, 0) == pdTRUE) {
        if (e.kind == SOUND_PROGRESS || e.kind == SOUND_DONE) lv_display_trigger_activity(NULL);   /* hearing the phone counts as using it */
        if (e.kind == SOUND_PROGRESS && listen_mode == LISTEN_TEST) {
            int64_t now = esp_timer_get_time();
            if (e.id != test_cur_id) { test_cur_id = e.id; test_t0 = now; }   /* a new message starts its own clock */
            test_t1 = now; test_parts = e.count;
            if (e.text) {                                  /* added text, then this message so far; not a repeat of the last one */
                bool repeat = e.id == test_last_id && test_last && !strncmp(test_last, e.text, strlen(e.text));
                test_show(repeat ? NULL : e.text);
            }
        } else if (e.kind == SOUND_BAD && listen_mode == LISTEN_TEST) test_bad++;
        if (e.kind == SOUND_PROGRESS && listen_status && !(listen_mode == LISTEN_TEST && e.id == test_last_id)) {
            if (ring) { lv_obj_remove_flag(ring, LV_OBJ_FLAG_HIDDEN); if (lw.o) lv_obj_add_flag(lw.o, LV_OBJ_FLAG_HIDDEN); meter_at(ring, e.count ? (float)e.have / e.count : 0); }
            char part[24]; snprintf(part, sizeof part, "Part %d of %d", e.have, e.count);
            if (listen_mode == LISTEN_TEST) { lv_label_set_text_fmt(listen_status, "%d of %d, not checked", e.have, e.count); fit_low(listen_status); }
            else { listen_quiet(true); him_says(lv_obj_get_screen(listen_status), part, MOOD_HEAR, e.count ? (float)e.have / e.count : 0); }   /* in the place of the line and the wave */
        }
        if (e.kind == SOUND_PROGRESS && e.text) free(e.text); else if (e.kind == SOUND_BAD && listen_status) {
            if (listen_mode != LISTEN_TEST && gd_event(GD_EV_MISSED)) ; else if (listen_mode != LISTEN_TEST) { listen_quiet(true); him_says(lv_obj_get_screen(listen_status), "Play it again", MOOD_HUH, -1); }   /* a part was missed */
            else listen_says("A part was missed, keep playing");
        } else if (e.kind == SOUND_OTHER_KEY && listen_mode == LISTEN_TEST) {
            listen_says("Locked with another key: scan again");
        } else if (e.kind == SOUND_OTHER_KEY) {
            sound_stop(); sound_partial(false); seal_forget(); test_text = NULL; key_qr = key_hint = NULL; ring = NULL; listen_status = NULL;
            screen_note(MOOD_HUH, "Can't open it", "That sound was locked with another key. Scan the lock on Jonemo again, then play it.", cancel_listen);
        } else if (e.kind == SOUND_DONE && listen_mode == LISTEN_TEST) {   /* keep listening: add it and wait for the next */
            int64_t now = esp_timer_get_time();
            if (e.id != test_cur_id) { test_cur_id = e.id; test_t0 = now; }
            test_t1 = now;
            test_add(e.text, e.id);
        } else if (e.kind == SOUND_DONE) {
            sound_stop();
            ring = NULL; listen_status = NULL;
            heard(e.text);
        }
    }
}

#endif
/* ---------------- where each Back leads ---------------- */
static const char *back_count(void) { return count_mode ? PAGE_ON_PUCK : tw_practice ? PAGE_EXTRAS : type_from_phone ? PAGE_ON_PHONE : PAGE_HAVE; }
static const char *back_listen(void) { return listen_mode == LISTEN_TEST ? PAGE_SOUND : listen_mode == LISTEN_SEED ? (listen_from_phone ? PAGE_ON_PHONE : PAGE_HAVE) : PAGE_READY; }
static const char *back_making(void) { return ft_typed_have ? PAGE_HAVE : poem_text[0] ? PAGE_POEM : PAGE_ANY; }
static const char *back_text(void) { return ft_from ? PAGE_HAVE : PAGE_ANY; }
static const char *back_letters(void) { return tw_practice ? PAGE_PRACTICE : PAGE_COUNT; }
static const char *back_seed(void) { return seed_made ? PAGE_ON_PUCK : PAGE_HAVE; }
static const char *back_wipe(void) { return wipe_what == 2 ? PAGE_FACTORY_RESET : PAGE_SECURITY; }
static arc_to arc_leads(lv_event_cb_t back, lv_color_t own) {
    static const struct { lv_event_cb_t back; const char *name; const char *(*says)(void); } to[] = {   /* a Back that isn't here says nothing, and tests/host/render11/walk12.c fails on it */
#if !UPDATER
        { sp_cancel, PAGE_COUNT }, { tw_cancel, NULL, back_letters }, { words_cancel, PAGE_COUNT }, { screen_type_count, PAGE_COUNT }, { count_back, NULL, back_count }, { cancel_listen, NULL, back_listen }, { poem_stop_making, NULL, back_making },
        { poem_back, PAGE_ANY }, { ft_leave, NULL, back_text }, { pe_keep, PAGE_POEM }, { tw_list_back, PAGE_LETTERS }, { seed_drop, NULL, back_seed },
        { screen_create, PAGE_CREATE }, { screen_create_puck, PAGE_ON_PUCK }, { screen_create_phone, PAGE_ON_PHONE }, { screen_have, PAGE_HAVE }, { screen_any_text, PAGE_ANY },
        { screen_addresses, PAGE_ADDRESSES }, { pick_leave, PAGE_ADDRESSES }, { key_hide, PAGE_ADDRESS },
#endif
        { settings_back, PAGE_SETTINGS },
#if CONFIG_PUCK_DEV_UPDATE
        { nv_ask, PAGE_HOME }, { nv_keep, PAGE_UPDATE },
        { upd_cancel, NEWER_ON ? PAGE_UPDATE : PAGE_SETTINGS }, { upd_home, NEWER_ON ? PAGE_UPDATE : PAGE_SETTINGS }, { look_stop, PAGE_UPDATE }, { screen_upd, PAGE_UPDATE },
#endif
#if !UPDATER
        { angle_done, PAGE_SETTINGS }, { screen_interaction, PAGE_INTERACTION },
        { myc_done, PAGE_PALETTES }, { globe_back, PAGE_MYCOL }, { screen_set_sound, PAGE_SOUND }, { mic_leave, PAGE_SOUND }, { screen_set_extras, PAGE_EXTRAS }, { screen_advanced, PAGE_ADVANCED }, { screen_swaps, PAGE_SWAPS }, { swap_leave, PAGE_SWAPS }, { screen_swap, PAGE_SWAP }, { practice_done, PAGE_EXTRAS },
#if ROOMY
        { screen_recorder, PAGE_RECORDER }, { rc_back, PAGE_RECORDER }, { rl_back, NULL, back_older }, { rv_back, PAGE_RECORDINGS }, { rv_page, NULL, back_recording }, { rc_clock_back, PAGE_RECORDING },
#endif
        { screen_set_seed, PAGE_SECURITY }, { wipe_leave, NULL, back_wipe }, { flow_ready, PAGE_READY }, { dont_sign_cb, PAGE_READY }, { flow_watch_back, PAGE_WATCH_KEY },
#endif
    };
    if (back == done_cb
#if !UPDATER
        || back == go_home
#endif
        ) { arc_to a = { PAGE_HOME, BASE_BG, BASE_INK };   /* by name, as every page: his eyes are on every screen, and there is never a second pair */
        if (alike(a.bg, own)) { a.bg = BASE_INK; a.ink = BASE_BG; } return arc_said = a; }
    arc_to a = { "", lv_color_hex(0), lv_color_hex(0) }; uint32_t bg = code_on ? code_bg : scr_bg, ink = code_on ? code_ink : scr_ink, when = 0;
    for (size_t i = 0; i < sizeof to / sizeof to[0]; i++) if (to[i].back == back) a.name = to[i].says ? to[i].says() : to[i].name;
    if (a.name[0]) for (int i = 0; i < MM_SEEN; i++) if (mm_seen[i].when > when && !strcasecmp(mm_seen[i].name, a.name)) { when = mm_seen[i].when; bg = mm_seen[i].bg; ink = mm_seen[i].ink; }   /* a marble screen has its own colours; any other keeps those of the screen before */
    a.bg = bg ? lv_color_hex(bg) : BASE_BG; a.ink = bg ? lv_color_hex(ink) : BASE_INK;
#if !UPDATER
    if (back == key_hide) { a.bg = lv_color_hex(COIN_ADDRESS[addr_coin][0]); a.ink = lv_color_hex(COIN_ADDRESS[addr_coin][1]); }   /* an address: its coin's, whichever was in front last */
#if ROOMY
    { uint32_t c[2]; if (rec_leads(back, c)) { a.bg = lv_color_hex(c[0]); a.ink = lv_color_hex(c[1]); } }
#endif
    if (back == globe_back) { uint32_t b = gl.page[0], i = gl.page[1]; pal_put(MM_SEEN, &b, &i); a.bg = lv_color_hex(b); a.ink = lv_color_hex(i); }   /* My colors, whose own colour may be the one that is changing */
    if (back == screen_swap) { a.bg = lv_color_hex(PAL(0, 1)); a.ink = lv_color_hex(PAL(0, 0)); }   /* the wheel's page is always the base pair's dark one */
#endif
    if (alike(a.bg, own)) { lv_color_t t = a.bg; a.bg = a.ink; a.ink = t; }
    return arc_said = a;
}
