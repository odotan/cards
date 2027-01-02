/*
 * ui.c - the round screens of the puck.
 *
 *   Home        a click wheel: slide round the edge through Sign a payment, Watch key (or New seed,
 *               Listen for seed) and Click wheel; tap the middle to open
 *   Sound test  hear what the phone plays and show the text, its size, parts and time
 *   Software update  development build only: new versions over the puck's own Wi-Fi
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
#include "esp_flash.h"
#include "esp_partition.h"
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
#include "pinstore.h"
#include "pinwork.h"
#include "touch.h"
#include "phrase.h"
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
#include "tour_data.h"                              /* What is Jonemo?, made from the app's shared/tour.js by tools/tour_data.mjs */
#include "reading_data.h"                           /* the pages to read, made from the app's shared/reading.js by tools/reading_data.mjs */
#include "circles.h"
#include "rows.h"
#include "roll.h"
#include "clock.h"
#include "one_line.h"
#include "lang.h"
#include "misc/lv_bidi.h"
#include "misc/lv_bidi_private.h"
#include "misc/lv_text_private.h"
#include "recorder.h"
#include "address.h"
#include "top_area.h"
#include "amounts.h"
#include "sender.h"
#include "dials.h"
#include "film.h"
#include "js/jspage.h"
#include "him.h"
#include "show.h"
#include "wake.h"
#include "bulb.h"
#include "boardver.h"
#include "display.h"
#include "dome.h"
#include "globe.h"
#include "click.h"
#include "styles_defaults.h"     /* the looks shared with the app (shared/styles.js, tools/styles_data.mjs) */
#include "settings_defaults.h"   /* the defaults shared with the app (shared/settings.js, tools/settings_data.mjs) */
#include "sdkconfig.h"
#ifndef UPDATER
#define UPDATER 0                                   /* 1: this is the small puck's updater (newer.h) */
#endif
#define UPDATES (CONFIG_PUCK_DEV_UPDATE || CONFIG_PUCK_AWAY)   /* new versions over Wi-Fi: by itself, or by the updater beside it (newer.h) */
#define UPD_LINE (CONFIG_PUCK_DEV_UPDATE && !UPDATER)        /* this program joins the Wi-Fi itself, with a wallet in it */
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
   The default is the app's seven colours (PASTELS in index.html), Deep Blue first. Settings > Screen > Colors changes it. */
#define PAL_MAX 10
#include "slider.h"
#include "keyboard.h"
#include "roam.h"
#include "scroll_text.h"
#if CONFIG_PUCK_DEV_UPDATE && CONFIG_IDF_TARGET_ESP32S3
#include "speech_get.h"
#include "hear.h"
#include "alike.h"
#define SPEAKS (CONFIG_PUCK_DEV_UPDATE && CONFIG_IDF_TARGET_ESP32S3)   /* words can be spoken in place of typed */
#endif
#include "signs.h"
#include "edge.h"
#include "quick.h"
#include "guide.h"
#include "guide_data.h"
#include "guide_lv.h"
#include "menu_defaults.h"                              /* made from the app's shared/menu.js by tools/menu_data.mjs */
#include "words_data.h"
#include "news_data.h"
#include "safe.h"
#include "names_data.h"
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
/* Settings > Screen > Invert colors. Light: the two colours of every circle, and so of the
   screen it opens into, change places. PAL is the one place where a pair is looked up, and pal_c stays as it was picked: which colour a circle gets is worked out as in
   the dark and only then turned round, so that light is the exact inverse. A coin's own pair does the same (coin_own, coin_adr, coin_inv).
   Only a page with a full-size code is always CODE_DARK on CODE_LIGHT. */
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
/* A coin's own pair, k 0 its circle or its page and 1 the logo or the writing on it, the other way round once the colours are inverted: own: its circle; adr: its address screen; inv: its circle after a tap.
   Black is said as nearly black, since 0 is a colour that isn't set */
static const uint32_t COIN_FILL[] = STY_COIN_FILLS, COIN_INK[] = STY_COIN_INKS, COIN_INVERSE[][2] = STY_COIN_INVERSE, COIN_ADDRESS[][2] = STY_COIN_ADDRESS;
static uint32_t is_set(uint32_t c) { return c ? c : 0x010101; }
static uint32_t coin_own(int c, int k) { return is_set(k ^ set_light ? COIN_INK[c] : COIN_FILL[c]); }
static uint32_t coin_adr(int c, int k) { return is_set(COIN_ADDRESS[c][k ^ set_light]); }
static uint32_t coin_inv(int c, int k) { return is_set(COIN_INVERSE[c][k ^ set_light]); }
/* Writing a little quieter than LIGHT: the screen's writing mixed into its colour, so it reads on every screen.
   On the base pair these are the navy greys the screens always had. */
#define MUTED  fine_ink(LIGHT, NAVY, 168)                /* was 0x8D9AB8 */
#define SOFT   fine_ink(LIGHT, NAVY, 200)                /* was 0xA3B0CC */
#define SOFTER fine_ink(LIGHT, NAVY, 210)                /* was 0xA9B6D3 */
#define TITLE  lv_color_mix(LIGHT, NAVY, 232)                /* was 0xC0CBE2 */
/* The page's sheen deepens towards the bottom: a lot on a dark screen, a little on a light one, which would
   otherwise turn muddy */
#define SHEEN_TOP lv_color_lighten(NAVY, 18)
#define SHEEN_LOW lv_color_darken(NAVY, lv_color_luminance(NAVY) > 128 ? 26 : 70)
#if UPDATES
#define ON_OR_OFF W_PAGES_ONLINE                      /* whether this program has Wi-Fi in it, on About */
#else
#define ON_OR_OFF W_PAGES_OFFLINE
#endif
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
#define QUICK __attribute__((optimize("O2")))                /* goes over many pixels; all the rest here is built small (CMakeLists.txt) */
LV_FONT_DECLARE(percent_48);
LV_FONT_DECLARE(mono_18);
extern const lv_image_dsc_t *const COIN_LOGO[AC_COUNT];
static bool have_seed;
static char seed_words[300], seed_pass[260];      /* kept in memory while the seed is loaded, for Export to the SD card */
static bool seed_once;                           /* Use once: the seed is only in memory, never saved, and wiped at the end */
static uint32_t fingerprint;
static enum { LISTEN_PAYMENT, LISTEN_SEED, LISTEN_TEST, LISTEN_GO, LISTEN_TO, LISTEN_SIGNED, LISTEN_WATCH } listen_mode;
static int64_t test_t0, test_t1;                 /* sound test: time of the first and the last part heard */
static int test_bad, test_parts;
static lv_obj_t *test_text, *key_qr, *key_hint, *ring, *listen_status;
/* Sound test keeps listening: each message's text is added to what is shown, until Done.
   The phone plays a message over and over with the same id, so a repeat is not added twice. */
static EXT_RAM_BSS_ATTR char test_acc[2048];                       /* all the text heard so far on this screen, UTF-8 */
static size_t test_acc_n;
static char *test_last;                           /* the last message added, and its id */
static void drop_text(char **s) { if (*s) { memzero(*s, strlen(*s)); free(*s); *s = NULL; } }   /* every text that can hold words, a key or what was heard goes this way */
static int test_last_id = -1, test_cur_id = -1, test_heard, test_locked, test_open;
static void test_clear(void) {
    test_acc_n = 0; memzero(test_acc, sizeof test_acc); drop_text(&test_last);
    test_last_id = test_cur_id = -1; test_heard = test_locked = test_open = 0;
}
static void test_show(const char *extra) {       /* what has been added, then the message coming in now; the newest end */
    static EXT_RAM_BSS_ATTR char b[sizeof test_acc + 520];
    size_t n = test_acc_n, x = extra ? strlen(extra) : 0;
    if (x > 512) x = 512;
    memcpy(b, test_acc, n); memcpy(b + n, extra ? extra : "", x); b[n + x] = 0;
    const char *from = b;
    if (n + x > 400) { from = b + n + x - 400; while ((*from & 0xC0) == 0x80) from++; }
    if (test_text) lv_label_set_text(test_text, from);
    memzero(b, sizeof b); if (!test_text) return;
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
static void stop_timers(void) { if (key_timer) { lv_timer_delete(key_timer); key_timer = NULL; } if (qr_timer) { lv_timer_delete(qr_timer); qr_timer = NULL; } if (hold_timer) { lv_timer_delete(hold_timer); hold_timer = NULL; } if (upd_timer) { lv_timer_delete(upd_timer); upd_timer = NULL; } }
void ui_start(void);

static bool keep_awake;                          /* screens with a QR code or listening stay lit */
static void glass_shade(lv_event_t *e) {                    /* the dome on a screen's ground, before anything stands on it */
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    dome_lay((uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * (l->draw_buf->header.stride / 2) + (c->x1 - b->x1), l->draw_buf->header.stride / 2, c->x1, c->y1, c->x2, c->y2);
}
static void pad_none(void);
/* The sheet from above comes over every page. no: not over this one, where a finger turns, types, plays or has to finish; s, go: this one can be made anew by go alone, so the sheet goes on down over it to Settings, and up again to it. Over any other page it stops at the lights */
static struct { lv_obj_t *no, *s; lv_event_cb_t go, pull; } sheet_on;   /* pull: what a pull from the top brings over this page, where that isn't Settings */
static void sheet_none(lv_obj_t *s) { sheet_on.no = s; }
static void page_is(lv_obj_t *s, lv_event_cb_t go) { sheet_on.s = s; sheet_on.go = go; sheet_on.pull = NULL; }
static void page_pulls(lv_event_cb_t pull) { sheet_on.pull = pull; }
static void sheet_pair(uint32_t c[2]) {                     /* the colors of what comes down over the page that is up, ground and ink, its edge and all that stands on it too: Settings is in the base pair, a page's own sheet in that page's pair turned round */
    const bool own = sheet_on.pull != NULL; c[0] = own ? lv_color_to_u32(LIGHT) & 0xFFFFFF : PAL(0, 0); c[1] = own ? lv_color_to_u32(NAVY) & 0xFFFFFF : PAL(0, 1);
}
enum { HV_TOP, HV_RIGHT, HV_MIDDLE };
static struct { lv_obj_t *s, *l; int place, held; const char *most; } hv_own;   /* a page's own place for him, and a line of it with the widest that will stand there: said before show() */
static void hv_clear_of(int r) { hv_own.held = r; }          /* from there out to the rim something is held and turned: he stays clear of its whole way round */
static void hv_place(lv_obj_t *s, int place, lv_obj_t *l, const char *most) { hv_own.s = s; hv_own.place = place; hv_own.l = l; hv_own.most = most; }
static lv_obj_t *new_screen(void) {
    stop_timers(); pad_none(); memset(&sheet_on, 0, sizeof sheet_on); memset(&hv_own, 0, sizeof hv_own);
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
static circles_set cs = CIRCLES_SET; static int set_size = SET_DEF_SIZE;   /* General > Developer > Simulator, and Settings > Screen > Mirror: how the circles of every screen lie; set_size: how big the ones inside are */
static void sim_load(void);
static int look_ease = 100;                                 /* set wider apart than there is room for on the screen up now, the circles stand closer there: so much of it */
static void look_now(void) { circles_set w = cs; if (look_ease < 100) { w.gap = w.gap * look_ease / 100; w.edge_gap = w.edge_gap * look_ease / 100; } circles_look(&w); }
static float look_fill(void) { static const float f[2] = STY_PULL_FILL; return set_size == SET_DEF_SIZE ? 1 : f[0] + (f[1] - f[0]) * set_size / 100; }
static float ease_soft(float t) { t = LV_CLAMP(0.0f, t, 1.0f); return t * t * (3 - 2 * t); }

/* The words of a circle or a screen: their breaks, letters and place, as big and as near the middle as the room allows. */
typedef struct { char text[300]; const lv_font_t *font; float x, y, w, h; int gap; } words_t;   /* x, y: their middle on the glass */
static void words_size(words_t *q) { lv_point_t z; lv_text_get_size(&z, q->text, q->font, 0, q->gap, LV_COORD_MAX, LV_TEXT_FLAG_NONE); q->w = z.x; q->h = z.y; }
#define WAYS 64
static int words_breaks(const char *name, char out[][64], int max) {   /* every way to set a name in one, two or three lines, the fewest lines first; a long name in four as well, so that its longest word alone can say how wide it is (STY_NAME_FOUR) */
    int sp[8], ns = 0, n = 0; const int len = LV_MIN((int)strlen(name), 63); for (int i = 0; i < len && ns < 8; i++) if (name[i] == ' ') sp[ns++] = i;
    #define BREAK(...) do { if (n < max) { memcpy(out[n], name, len); out[n][len] = 0; const int at[] = { __VA_ARGS__ }; for (size_t q = 0; q < sizeof at / sizeof at[0]; q++) if (at[q] >= 0) out[n][at[q]] = '\n'; n++; } } while (0)
    BREAK(-1); for (int a = ns - 1; a >= 0; a--) BREAK(sp[a]); for (int a = 0; a < ns; a++) for (int b = a + 1; b < ns; b++) BREAK(sp[a], sp[b]);
    if (len >= STY_NAME_FOUR) for (int a = 0; a < ns; a++) for (int b = a + 1; b < ns; b++) for (int c = b + 1; c < ns; c++) BREAK(sp[a], sp[b], sp[c]);
    #undef BREAK
    return n;
}
/* No word lies on the shaded edge of its circle: it is as wide here as dome.c draws it. words_shade: the edge of a circle of radius r px; words_hold: how big a circle has to be for words that reach so far from its middle. shade and holds in js/circle-map.js */
static float words_shade(float r) { return LV_MIN(2 * STY_EDGE * r, STY_EDGE_MOST * LCD_R); }
static float words_hold(float far) { return LV_MIN(far / (1 - 2 * STY_EDGE), far + STY_EDGE_MOST * LCD_R) + STY_EDGE_AIR * LCD_R; }
static float corner_far(float dx, float dy, float w, float h) { const float x = fabsf(dx) + w / 2, y = fabsf(dy) + h / 2; return sqrtf(x * x + y * y); }
/* The words of a circle that is only partly on the glass, or an arc: clear of its edge and of the glass's. bx, by, br: the circle; mx, my: where they stand best */
static bool words_in(words_t *q, const char *name, const lv_font_t *const *step, int steps, float bx, float by, float br, float mx, float my, float reach, bool near_it) {
    static EXT_RAM_BSS_ATTR char way[WAYS][64]; const int ways = words_breaks(name, way, WAYS); float best = -1e9f, room = -1e9f;
    for (int k = 0; k < steps && room < 0; k++) for (int w = 0; w < ways; w++) {
        words_t t = { .font = step[k] }; memcpy(t.text, way[w], sizeof way[w]); words_size(&t);
        for (int i = -16; i <= 16; i++) for (int j = -16; j <= 16; j++) {
            const float X = mx + i * reach / 16, Y = my + j * reach / 16, m = LV_MIN((near_it ? .968f * LCD_R : LCD_R - words_shade(LCD_R)) - corner_far(X - LCD_R, Y - LCD_R, t.w, t.h * .86f), br - words_shade(br) - corner_far(X - bx, Y - by, t.w, t.h * .86f)),
                        v = near_it ? LV_MIN(m, .03f * LCD_R) - hypotf(X - mx, Y - my) * .1f : m;
            if (v > best) { best = v; room = m; t.x = X; t.y = Y; *q = t; }
        }
    }
    return room >= 0;
}

/* The arc on the screen now being made, or up now: Back. It is always at the bottom, on every screen, and nothing else ever lies there. Two screens use it for something of their own (arc_action): Home, which has nothing to go back to, for Settings, and
   the payment to check, for Hold to sign. It is never split in two. */
typedef struct { const char *name; lv_color_t bg, ink; } arc_to;   /* name NULL: Home */
static struct { lv_obj_t *o, *scr, *word, *bar; lv_event_cb_t cb; bool same, own, bare; int item; arc_to to; words_t at; float eye, edge; bool shut, pulls;   /* edge: only a finger that starts so far from the middle, on the home bar, goes back; 0: any from low down. shut: no way back for now. pulls: and still the sheet comes from the top */ } arc;   /* same: the screen replaced one with the same Back, so it stands there already; own: not the way back but something this screen does, cb is where Back leads all the same; bare: Home's, which is never seen: nothing comes up from below there, and it only holds what the pull from the top opens; bar: the home bar, which stands for it on every page where it is the way back: the arc itself is hidden then, and comes up only while a coin is held that can go into it; item: which of the screen's circles it is, or -1; at: its words' place on the glass; eye: his eyes' radius there */
static float look_x = -.7f, look_y = -.7f, eyes_lid;          /* where his eyes look, -1 to 1, and how far shut their lids are, 0 to 1: one gaze, on Home and in an arc */
static lv_event_cb_t arc_up_cb;                              /* Back of the screen up now */
static void arc_mid(float out, float *x, float *y) { *x = LCD_R; *y = LCD_R + (arc_top + STY_ARC_R) * LCD_R + out; }
/* scr: Home, while it is there, for what its top shows, top: tp */
static struct { lv_obj_t *scr, *top; lv_color_t ink, page; } smi;
static struct { float at, sign, hang; bool said, due, first; int known; } tp;   /* what goes on there: top_step. hang: when the sheet shows itself next, in seconds of the arrow; first: Settings is down for the first time ever, and says how it goes away */
static void arc_out(float out) {                            /* out: how far it still is from its place, in pixels */
    if (!arc.o) return;
    float x, y; arc_mid(out, &x, &y); lv_obj_set_pos(arc.o, (int)lrintf(x - DOME_R), (int)lrintf(y - DOME_R));
}

/* The circle, or the arc, just pressed: a screen shown while its press is still being handled comes out of it. */
enum { CAME_NOWHERE, CAME_IN, CAME_BACK };
typedef struct { int how; lv_color_t bg, ink; lv_event_cb_t cb; float x, y, r; } came_t;   /* x, y, r: the circle it comes out of, r 0 where there is none; bg, ink: the colours of the screen it leads to; cb: what the arc does */
static came_t came;
static void came_over(void *p) { came.how = CAME_NOWHERE; }
static void came_left(void);                                 /* and what is on the screen it is on */
static void came_by(const came_t *c) { came = *c; came_left(); lv_async_call_cancel(came_over, NULL); lv_async_call(came_over, NULL); }
/* Buttons get a slight shade, their own colour at the top deepening a little at the bottom, so they stand up
   from the page. Done once a screen is built, from each button's own colour, so every button gets it. */
static int flat = SET_DEF_FLAT;                              /* Settings > Screen > Flat look, key "flat": plain colours, no shading or sheen */
/* The glass shaded round its rim (dome.c), on each screen's own ground, so that a circle, a word or
   an arc on top of it hides it.
   Not with Flat look, and not over a code that fills the glass, whose corners reach the rim. */
static int set_dome;                                        /* STY_DOME_IS, or 0 on a board without the memory for a ready picture of every ball */
#define CODE_FILLS LV_OBJ_FLAG_USER_1                       /* on a screen with such a code */
static lv_obj_t *ap_scr, *ab_scr;                            /* an address, while it is up: its front and its back, the two sides of one page */
static void dome_now(lv_obj_t *s) {
    display_dome(flat || (s && lv_obj_has_flag(s, CODE_FILLS)) ? 0 : set_dome);
}
/* A marble or a coin with the dome on it: a ready picture in its own colour (dome.c), kept by size, colour and strength, drawn in
   place of its plain circle, so a moving one costs what it did. Its words and logo are drawn on top, in their own ink. While it
   pops up or swells, the picture of its full size is drawn smaller. With Flat look it has none. */
#define IS_BALL LV_OBJ_FLAG_USER_2
#define PICS 72
#define PICS_LEAVE (700 * 1024)                             /* so much of the outside memory stays free for the page itself: its lists, codes and words. The ready pictures give way first */
/* Simulator > Glass: how much of its own color is gone from a circle that is made of glass, in per cent; its edge, its highlight and its words stay. Only those marked with it: the Simulator's own and the two that are held */
static int set_glass;
#define IS_GLASS LV_OBJ_FLAG_USER_3
static int glass_of(const lv_obj_t *o) { return lv_obj_has_flag(o, IS_GLASS) ? set_glass : 0; }
static EXT_RAM_BSS_ATTR struct { lv_image_dsc_t img; uint32_t rgb, used; int16_t w; int k; } pics[PICS]; static uint32_t pics_at;
static void pics_spare(void) { for (int i = 0; i < PICS; i++) { free((void *)pics[i].img.data); pics[i].img.data = NULL; pics[i].used = 0; } }
static int balls_dome(void) { return flat ? 0 : set_dome; }
static const lv_image_dsc_t *ball_pic(int w, lv_color_t c, int glass) {
    const uint32_t rgb = lv_color_to_u32(c) & 0xFFFFFF; const int k = balls_dome(), as = k + 4 * glass; int old = 0; size_t all = 0;
    if (w < 8 || w > 2 * LCD_R || !k) return NULL;
    for (int i = 0; i < PICS; i++) { if (pics[i].img.data && pics[i].w == w && pics[i].rgb == rgb && pics[i].k == as) { pics[i].used = ++pics_at; return &pics[i].img; } if (pics[i].used < pics[old].used) old = i; all += pics[i].img.data ? pics[i].img.data_size : 0; }
    const size_t size = 3 * (size_t)w * w;
    while (all + size > 1500000 || (ROOMY && all && heap_caps_get_free_size(OUTSIDE_MEM) < size + PICS_LEAVE)) { int o = -1; for (int i = 0; i < PICS; i++) if (pics[i].img.data && (o < 0 || pics[i].used < pics[o].used)) o = i; if (o < 0) break; all -= pics[o].img.data_size; free((void *)pics[o].img.data); pics[o].img.data = NULL; pics[o].used = 0; old = o; }
    free((void *)pics[old].img.data); pics[old].img.data = NULL; pics[old].used = 0;
    uint8_t *px = heap_caps_malloc(size, OUTSIDE_MEM); if (!px && ROOMY) { pics_spare(); px = heap_caps_malloc(size, OUTSIDE_MEM); } if (!px) return NULL;   /* none left: the other ready pictures go, this page's are made again as they are drawn */
    if (!dome_ball(px, w, rgb, k, glass / 100.0f)) { free(px); return NULL; }
    pics[old].img = (lv_image_dsc_t){ .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565A8, .w = (uint16_t)w, .h = (uint16_t)w, .stride = (uint16_t)(2 * w) }, .data_size = size, .data = px };
    lv_image_cache_drop(&pics[old].img); pics[old].rgb = rgb; pics[old].w = (int16_t)w; pics[old].k = as; pics[old].used = ++pics_at;
    return &pics[old].img;
}
static void film_spare(void);
void ui_spare(void) { pics_spare(); film_spare(); }   /* the ready pictures give their memory back; they are made again when needed */
static int ball_full(lv_obj_t *o);                          /* how wide it is when it's done growing */
static void ball_paint(lv_layer_t *layer, const lv_area_t *a, int full, lv_color_t c, lv_opa_t opa, int glass) {   /* the picture of a ball that is full across, to fill a */
    const int w = lv_area_get_width(a); const lv_image_dsc_t *p = w > 0 ? ball_pic(full, c, glass) : NULL; if (!p) { if (w >= 8 && balls_dome()) { lv_draw_rect_dsc_t r; lv_draw_rect_dsc_init(&r); r.bg_color = c; r.bg_opa = (lv_opa_t)(opa * (100 - glass) / 100); r.radius = LV_RADIUS_CIRCLE; lv_draw_rect(layer, &r, a); } return; }   /* no memory for its picture: a plain circle */
    if (layer->color_format == LV_COLOR_FORMAT_RGB565) {   /* straight into the picture: LVGL's own way to draw one smaller took half of all the time (1.1.423 to 1.1.425) */
        const lv_area_t *c = &layer->_clip_area, *b = &layer->buf_area; const int stride = layer->draw_buf->header.stride / 2;
        (glass ? dome_put_clear : dome_put)((uint16_t *)layer->draw_buf->data + (c->y1 - b->y1) * stride + (c->x1 - b->x1), stride, c->x1, c->y1, c->x2, c->y2, (const uint16_t *)p->data, full, a->x1, a->y1, w, opa); return;
    }
    lv_draw_image_dsc_t d; lv_draw_image_dsc_init(&d); d.src = p; d.opa = opa; lv_area_t at = *a;
    if (w != full) { d.scale_x = d.scale_y = 256 * w / full; d.pivot.x = d.pivot.y = 0; d.antialias = 1; at.x2 = at.x1 + full - 1; at.y2 = at.y1 + full - 1; }
    lv_draw_image(layer, &d, &at);
}
static void ball_draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); if (!balls_dome()) return;
    lv_area_t a; lv_obj_get_coords(o, &a); int full = ball_full(o); if (!full) full = (int)(intptr_t)lv_event_get_user_data(e);
    ball_paint(lv_event_get_layer(e), &a, full ? full : lv_area_get_width(&a), lv_obj_get_style_bg_color(o, LV_PART_MAIN), lv_obj_get_style_opa(o, LV_PART_MAIN), glass_of(o));
}
static void ball_shade(lv_obj_t *o) {                       /* as Flat look is now */
    const int k = balls_dome(); lv_obj_set_style_bg_opa(o, k ? LV_OPA_TRANSP : (lv_opa_t)(255 * LV_MAX(STY_SIM_GLASS_FLAT, 100 - glass_of(o)) / 100), 0);
    if (k) lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_NONE, 0);
}
static void came_note(lv_event_t *e);
static void ball_make(lv_obj_t *o, int full) {              /* full: its full width where it opens smaller, 0 for as wide as it is */
    if (!lv_obj_has_flag(o, IS_BALL)) { lv_obj_add_flag(o, IS_BALL); lv_obj_add_event_cb(o, ball_draw, LV_EVENT_DRAW_MAIN_BEGIN, (void *)(intptr_t)full); if (lv_obj_check_type(o, &lv_button_class)) for (int i = 0; i < 2; i++) lv_obj_add_event_cb(o, came_note, (i ? LV_EVENT_CLICKED : LV_EVENT_SHORT_CLICKED) | LV_EVENT_PREPROCESS, NULL); }
    ball_shade(o);
}
static void glass_make(lv_obj_t *o, uint32_t bg, uint32_t ink, uint32_t page, uint32_t page_ink) {   /* its words in its own ink as long as they read well, then in the page's, which shows through */
    lv_obj_add_flag(o, IS_GLASS); const uint32_t seen = lv_color_to_u32(lv_color_mix(lv_color_hex(page), lv_color_hex(bg), (uint8_t)(255 * glass_of(o) / 100))) & 0xFFFFFF; const lv_color_t c = lv_color_hex(dome_reads(seen, ink, page_ink) ? ink : page_ink);
    for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *const l = lv_obj_get_child(o, i); if (lv_obj_check_type(l, &lv_label_class)) lv_obj_set_style_text_color(l, c, 0); } if (lv_obj_has_flag(o, IS_BALL)) ball_shade(o); lv_obj_invalidate(o);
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
#define SHEEN_W FILM_TILE                                  /* wide enough that laying the strips side by side costs little; plain.c lays the narrow ones itself */
#define SHEENS (ROOMY ? 1 : 2)                              /* where the next screen comes in over the one before (way_plain below), each keeps its own */
static EXT_RAM_BSS_ATTR uint16_t sheens_px[SHEENS][SHEEN_W * 360]; static lv_image_dsc_t sheens_img[SHEENS]; static uint32_t sheens_for[SHEENS]; static int sheen_k;
#define sheen_px sheens_px[sheen_k]
#define sheen_img sheens_img[sheen_k]
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
static inline uint16_t mix_dots(int a, int b, int much, int dot) {   /* a with so much of b, 0 to 256, in a dot of the pattern above */
    const int r = a >> 11, g = a >> 5 & 63, l = a & 31, d = dot * 16 + 8; return (uint16_t)((r * 256 + ((b >> 11) - r) * much + d) >> 8 << 11 | (g * 256 + ((b >> 5 & 63) - g) * much + d) >> 8 << 5 | (l * 256 + ((b & 31) - l) * much + d) >> 8);
}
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
    lv_color_t t = lv_color_lighten(page, 18), b = lv_color_darken(page, lv_color_luminance(page) > 128 ? 26 : 70);
    float f = LV_CLAMP(0, y, 2 * LCD_R - 1) / (float)(2 * LCD_R - 1);
    return lv_color_make((uint8_t)lrintf(t.red + (b.red - t.red) * f), (uint8_t)lrintf(t.green + (b.green - t.green) * f), (uint8_t)lrintf(t.blue + (b.blue - t.blue) * f));
}
static lv_color_t sheen_at(int y) { return sheen_of(NAVY, y); }
/* Every screen has Back in its bottom arc. The only
   exceptions are on shared/menu.js bottom_arc.no_back, each with its reason; a screen names its own with no_back(). A screen
   that has neither gets a Back to Home here, so none can ever be a dead end; tests/host/render11/walk12.c finds those. */
static lv_obj_t *free_scr;                      /* the last screen given its arc; the last one on the no-Back list */
static bool from_address;                                    /* Sign a transaction was opened from an address, and its Back leads there again */
static void address_again(lv_event_t *e);
static void done_cb(lv_event_t *e);
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);
static int no_back_made;                                    /* how often the safety net below had to help: the walk wants 0 */
static void no_back(lv_obj_t *s, const char *id) {
    for (int i = 0; i < MENU_NO_BACK_N; i++) if (!strcmp(MENU_NO_BACK[i], id)) { free_scr = s; return; }
}
static bool page_usual(lv_obj_t *s) { return lv_obj_get_style_bg_grad_dir(s, 0) == LV_GRAD_DIR_VER && lv_color_eq(lv_obj_get_style_bg_color(s, 0), SHEEN_TOP); }
static void page_ground(lv_obj_t *s, bool flat) {
    lv_obj_set_style_bg_image_src(s, flat ? NULL : sheen_tile(), 0); lv_obj_set_style_bg_image_tiled(s, !flat, 0);
    lv_obj_set_style_bg_color(s, flat ? NAVY : SHEEN_TOP, 0); if (!flat) lv_obj_set_style_bg_grad_color(s, SHEEN_LOW, 0);
    lv_obj_set_style_bg_grad_dir(s, flat ? LV_GRAD_DIR_NONE : LV_GRAD_DIR_VER, 0);
}
static void page_face(lv_obj_t *s) { page_ground(s, flat); }   /* the usual page: the dithered sheen, or one plain colour in the flat look */
static lv_obj_t *mm_scr_now(void);
typedef struct { lv_obj_t *s; float x, y, r; lv_color_t ink, bg; bool worn; } eyes_t;   /* he on a page: where, how big, its two colours, and whether with what he wears */
static eyes_t hv_at; static lv_obj_t *hv_worn;              /* where he was last on the page that is up, and whether with what he wears, for the way from there */
static void eyes_leave(lv_obj_t *s), eyes_out_of(lv_obj_t *s, uint16_t *px, const eyes_t *e), eyes_come(lv_obj_t *s), eyes_move(void), eyes_land(void), eyes_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2), him_stays(void), him_glides(eyes_t from), him_goes(lv_obj_t *s, eyes_t from); static bool is_home(lv_obj_t *s); static eyes_t eyes_here(void), eyes_away(eyes_t e); static const eyes_t *eyes_from(void); static bool eyes_seen(lv_obj_t *s); static lv_obj_t *him_hides(lv_obj_t *s, int k);
static bool film_goes(lv_obj_t *s); static void arrive(lv_obj_t *s); static float mt_had, mt_dim[4];   /* mt_had: how much of a pad shows in the arc that Back comes out of */
static int set_guide = SET_DEF_GUIDE;                      /* Settings > Display > Show tips */
static int page_eyes = SET_DEF_PAGE_EYES, page_av = SET_DEF_PAGE_AV, page_clock = SET_DEF_PAGE_CLOCK, page_hands = SET_DEF_PAGE_HANDS, page_size = SET_DEF_PAGE_SIZE; static bool face_off(void) { return !page_eyes && !page_clock; }   /* Settings > Display > On every page: his eyes, or with av those of the avatar he made; the time, in digits or with hands, in their place or with both right under them; with neither nothing, and what he tells stands without him */
static lv_obj_t *body_made, *foot_l, *foot_scr;            /* the page of text, and the line under a name, made last */
static void body_gone(lv_event_t *e) { if (lv_event_get_target(e) == body_made) body_made = NULL; }   /* it went with its screen: show() must not read it again */
static void guide_waits(lv_obj_t *s); static void guide_here(int id); static void guide_shut(void); static bool guide_on(void); static void guide_flip(lv_event_t *e); static bool gd_event(int line);
static bool wake_due;                                      /* he is to wake up on Home, once it has come to rest */
static bool wake_first;                                    /* the puck was just switched on: his eyes are shut, and he wakes up when Home comes up */
/* A text longer than its area: it goes softly into the page at an edge past which there is more, whatever ground lies there. One part for all of them, shared/styles.js scroll. */
static void arc_turns(int way, lv_obj_t *o, void (*read)(lv_obj_t *, turns_t *), void (*turn)(lv_obj_t *, float, bool)); static void aw_list(lv_obj_t *o, turns_t *q); static void aw_list_to(lv_obj_t *o, float at, bool done);
#define SOFT_ROWS ((int)STY_SCROLL_FADE)
static EXT_RAM_BSS_ATTR uint16_t soft_ground[2 * SOFT_ROWS][2 * LCD_R];
QUICK static void soft_ev(lv_event_t *e) {                        /* before the text its ground is kept, and after it the text is laid under that again, the more the nearer to the edge */
    lv_obj_t *const o = lv_event_get_target(e); lv_layer_t *const l = lv_event_get_layer(e); const lv_area_t *const c = &l->_clip_area, *const b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    const bool after = lv_event_get_code(e) == LV_EVENT_DRAW_POST; const int more[2] = { lv_obj_get_scroll_top(o), lv_obj_get_scroll_bottom(o) }, w = l->draw_buf->header.stride / 2, x1 = LV_MAX(c->x1, 0), x2 = LV_MIN(c->x2, 2 * LCD_R - 1); lv_area_t a; lv_obj_get_coords(o, &a);
    for (int k = 0; k < 2; k++) for (int i = 0; more[k] > 0 && i < SOFT_ROWS && x1 <= x2; i++) {
        const int y = k ? a.y2 - i : a.y1 + i; if (y < c->y1 || y > c->y2) continue; uint16_t *px = (uint16_t *)l->draw_buf->data + (y - b->y1) * w + x1 - b->x1, *g = soft_ground[k * SOFT_ROWS + i] + x1;
        if (!after) { memcpy(g, px, (size_t)(x2 - x1 + 1) * 2); continue; }
        const float t = (i + .5f) / SOFT_ROWS; const uint32_t of = (uint32_t)lrintf(32 * (1 - t * t * (3 - 2 * t)) * LV_MIN(1.0f, (float)more[k] / SOFT_ROWS)); if (!of) continue;
        for (int x = x1; x <= x2; x++, px++, g++) if (*px != *g) { const uint32_t p = (*px | (uint32_t)*px << 16) & 0x07E0F81F, q = (*g | (uint32_t)*g << 16) & 0x07E0F81F, r = ((p * (32 - of) + q * of) >> 5) & 0x07E0F81F; *px = (uint16_t)(r | r >> 16); }
    }
}
static void soft_fade(lv_obj_t *box) { lv_obj_add_event_cb(box, soft_ev, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(box, soft_ev, LV_EVENT_DRAW_POST, NULL); }
static void soft_edges(lv_obj_t *box) { soft_fade(box); arc_turns(1, box, aw_list, aw_list_to); }
static void pad_late(lv_obj_t *s, lv_obj_t *box);
static lv_obj_t *story_box;
static void more_make(lv_obj_t *s, lv_obj_t *box) {          /* does nothing where all of it shows */
    lv_obj_update_layout(box); if (lv_obj_get_scroll_bottom(box) <= 3) return;
    pad_late(s, box); soft_edges(box);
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
static void texts_even(lv_obj_t *o); static void page_fits(lv_obj_t *c);
static void bar_over(lv_obj_t *s);
static void show(lv_obj_t *s) {
    wake_first = wake_due = false;
    crash_place(__builtin_return_address(0));
    if (arc.scr != s && free_scr != s) { no_back_made++; add_back(s, done_cb); }
    arc_up_cb = arc.scr == s ? arc.cb : NULL; texts_even(s); if (body_made && lv_obj_get_parent(body_made) == s) { page_fits(body_made); more_make(s, body_made); } aw_start(s); guide_waits(s);
    if (page_usual(s)) page_face(s); bar_over(s);
    if (flat) lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);
    shade_tree(s);
    if (show_anim == LV_SCR_LOAD_ANIM_FADE_IN && film_goes(s)) return;   /* it comes out of the circle that was pressed */
    lv_obj_t *const old = lv_screen_active(); const eyes_t was = hv_at; const bool had = old && old != s && hv_at.s == old, has = eyes_seen(s), goes = show_anim == LV_SCR_LOAD_ANIM_FADE_IN && old && old != s && (had || (has && !is_home(s))); hv_at.s = NULL; if (goes) show_anim = LV_SCR_LOAD_ANIM_NONE;   /* he goes on from where he is */
    dome_now(s);
    lv_screen_load_anim(s, show_anim, show_anim == LV_SCR_LOAD_ANIM_NONE ? 0 : show_anim == LV_SCR_LOAD_ANIM_FADE_IN ? 150 : 220, 0, true);
    show_anim = LV_SCR_LOAD_ANIM_FADE_IN;
    arrive(s); if (goes && has) him_glides(had ? was : eyes_away(eyes_here())); else if (goes) him_goes(s, was);
}

/* A row: its label and what a tap does; optionally a logo and its own colours (bg 0: the usual light row).
   A row labelled Back is always the quiet dark one, so it never looks like a choice. */
typedef struct { const char *label; void (*go)(lv_event_t *); int arg; const lv_image_dsc_t *icon; uint32_t bg, ink; uint8_t look, inv; bool here; uint8_t r; bool (*on)(void), (*asks)(void); int (*at)(void); const char *const *pick; uint8_t pick_n; const char *why, *const *says; float edge; uint8_t arc; const char *id; bool drops; uint8_t sign; bool box; uint8_t row; bool (*over)(void); const menu_screen *of; } menu_item;   /* row, over: see signs.h */   /* of: the menu it is from */   /* drops: it can be let go into the arc */   /* arc: 1, it lies in the bottom arc; 2, it is the circle above, which shows as an arc at the top */   /* edge: it peeks in from the edge of the glass, with this weight (shared/menu.js edge) */   /* pick: a picker in the marble; at: which one is on, -1 while it can't be chosen, and then why says so; says: a line for what each choice does */   /* on: a toggle (shared/menu.js): a tap flips it here, and its state's word stands under its name; asks: whether this tap needs its question first */   /* r: a size of its own, 0 for the screen's; here: a tap acts on this screen, no zoom into another */   /* look: 1 + the colour's place in shared/menu.js, 0 for none */
static bool row_is_back(const menu_item *it) { return it && !strcmp(it->label, W_COMMON_BACK); }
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
        lv_obj_set_style_text_color(ch, lv_color_mix(LIGHT, lv_color_mix(LIGHT, NAVY, 62), mix), 0);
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
#define BODY_MAIN (STY_DOME_TOP - 94)                               /* words above one main round button that rests on the bottom arc end here */
#ifndef EYES_GAP
#define EYES_GAP 12                                         /* the air between his eyes and what stands under them: one number for every page, since his eyes and a page's name are one header */
#endif
#define BODY_TOP (52 + EYES_GAP)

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
enum { MOOD_REST, MOOD_HEAR, MOOD_WORK, MOOD_GOOD, MOOD_CARE, MOOD_HUH, MOOD_CALM, MOOD_NAP };
static int him_over(lv_obj_t *s, int mood);
static void him_tell(const char *t, int mood);
static void him_says(lv_obj_t *s, const char *t, int mood, float part);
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
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_20, &lv_font_montserrat_18 }; const lv_font_t *const f = lv_obj_get_style_text_font(l, 0); int k = 0; while (k < 2 && step[k] != f) k++;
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
#define GLASS_PX (LCD_R / 180.0f)                           /* one px of the 360 glass */
/* A page of text keeps letters that are easy to read: what stands under the title goes down to 18 px where that is enough to have all of it on the glass, and else it turns under the title, as every long text does (main/scroll_text.c).
   A page where something is chosen has no such way out, or a choice would be out of sight: there the letters go down to 16 px, then the title gets smaller, and last the gaps close. BODY_WHOLE: such a page of words alone, its choices being the circles under it */
#define BODY_WHOLE LV_OBJ_FLAG_USER_2
#define ROUND_RESTS LV_OBJ_FLAG_USER_1                  /* a round button that rests at the foot of the glass */
static int lands_at(lv_obj_t *o);
static void typed_text(lv_obj_t *l, const char *is, void (*tap)(int letter), bool kept, int lead);
static lv_obj_t *turns_in(lv_obj_t *s, int top, int end) {   /* the room of a text that turns */
    lv_obj_t *const l = lv_obj_create(s); lv_obj_remove_style_all(l); lv_obj_set_scroll_dir(l, LV_DIR_VER); lv_obj_set_scrollbar_mode(l, LV_SCROLLBAR_MODE_OFF); lv_obj_set_flex_flow(l, LV_FLEX_FLOW_COLUMN); lv_obj_set_flex_align(l, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER); lv_obj_set_size(l, 2 * LCD_R, end - top); lv_obj_set_pos(l, 0, top); return l;
}
static int low_end(lv_obj_t *s) { int end = DOME_TOP - 14; for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *const o = lv_obj_get_child(s, (int32_t)i); if (lv_obj_has_flag(o, ROUND_RESTS)) end = LV_MIN(end, lands_at(o) - 5); } return end; }   /* down to where a text may go, over the circles */
static void page_turns(lv_obj_t *c, lv_obj_t *const *l, int n) {   /* the texts under the title l[0], one after the other */
    size_t all = 1; for (int i = 1; i < n; i++) all += strlen(lv_label_get_text(l[i])) + 2; char *const t = lv_malloc(all); if (!t) return; size_t m = 0;
    for (int i = 1; i < n; i++) { const size_t from = m ? m + 2 : 0; m += (size_t)snprintf(t + m, all - m, "%s%s", m ? "\n\n" : "", lv_label_get_text(l[i])); for (size_t k = from; k < m; k++) if (t[k] == '\n') t[k] = ' '; lv_obj_add_flag(l[i], LV_OBJ_FLAG_HIDDEN); }
    lv_area_t a; lv_obj_t *const s = lv_obj_get_parent(c); lv_obj_update_layout(s); lv_obj_get_coords(l[0], &a); const int end = low_end(s);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE); typed_text(turns_in(s, a.y2 + 6, end), t, NULL, true, 0); memzero(t, all); lv_free(t);
}
#define FIT_TEXTS 8
#define BODY_AIR 10                                         /* between the end of a page's words and the circles under it there is more than this */
static void page_fits(lv_obj_t *c) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_24, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16 }; enum { STEPS = 5 };
    lv_obj_t *l[FIT_TEXTS]; int n = 0; bool turns = !lv_obj_has_flag(c, BODY_WHOLE); for (uint32_t i = 0; i < lv_obj_get_child_count(c); i++) { lv_obj_t *const o = lv_obj_get_child(c, (int32_t)i); if (!lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) && (!lv_obj_check_type(o, &lv_label_class) || !lv_obj_has_flag(o, EVEN_ROWS) || lv_obj_has_flag(o, LV_OBJ_FLAG_CLICKABLE))) turns = false; }
    int least = turns ? 3 : STEPS - 1; for (uint32_t i = 0; i < lv_obj_get_child_count(c) && n < FIT_TEXTS; i++) { lv_obj_t *const o = lv_obj_get_child(c, (int32_t)i); if (lv_obj_check_type(o, &lv_label_class) && lv_obj_has_flag(o, EVEN_ROWS) && !lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) l[n++] = o; }
    #define OVER() (lv_obj_update_layout(c), lv_obj_get_scroll_bottom(c) > 3)
    #define SMALLER(o) ({ const lv_font_t *const f = lv_obj_get_style_text_font(o, 0); int k = 0; while (k < STEPS && step[k] != f) k++; const bool can = k < least; if (can) { (lv_obj_set_style_text_font)(o, step[k + 1], 0); char *const t = lv_strdup(lv_label_get_text(o)); if (t) { const size_t len = strlen(t); for (char *q = t; *q; q++) if (*q == '\n') *q = ' '; (lv_label_set_text)(o, t); memzero(t, len); lv_free(t); rows_even(o); } } can; })
    if (OVER()) lv_obj_set_style_pad_bottom(c, 0, 0);
    for (bool more_ = true; more_ && OVER();) { more_ = false; for (int i = n - 1; i > 0 && OVER(); i--) more_ |= SMALLER(l[i]); }
    if (turns && n > 1 && OVER() && lv_obj_get_scroll_bottom(c) > BODY_AIR) { page_turns(c, l, n); return; }
    if (n && OVER()) while (OVER() && lv_obj_get_style_text_font(l[0], 0) != &lv_font_montserrat_18 && SMALLER(l[0])) ;
    if (OVER()) { lv_obj_set_style_pad_row(c, 3, 0); lv_obj_set_style_pad_top(c, 0, 0); }
    for (int i = 0; i < n; i++) rows_even(l[i]);
    const int past = (OVER(), lv_obj_get_scroll_bottom(c)); if (past > 0 && past <= BODY_AIR) lv_obj_set_height(c, lv_obj_get_height(c) + past); if (past <= BODY_AIR) lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE);   /* its last row is never cut: it may stand a little lower, still clear of what is under it */
    #undef OVER
    #undef SMALLER
}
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
static int set_caps;                                       /* set further down, with the other display settings */
static void name_caps(char *up, size_t n, const char *t) { snprintf(up, n, "%s", t); if (set_caps) lang_caps(up); }   /* a title or a name, in capitals when Settings > General > Developer > Capitals is on */
static const char *lettered(const char *t) { static EXT_RAM_BSS_ATTR char kept[4][96]; static int k; if (!set_caps || !t) return t; char *const b = kept[k++ & 3]; name_caps(b, sizeof kept[0], t); return b; }
static lv_obj_t *headline(lv_obj_t *parent, const char *t, const lv_font_t *f, int width) { return text(parent, lettered(t), f, width); }   /* the title of a page of words */
/* No text is ever cut short with "...": a line too long for its room gets a smaller font, and only if
   it still doesn't fit does it wrap onto a second line. */
static const lv_font_t *const FIT_FONTS[] = { &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16 };
#define FITS 3
static int text_w(const char *t, const lv_font_t *f) {
    lv_point_t p; lv_text_get_size(&p, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return p.x;
}
static const lv_font_t *row_font(const char *t, const lv_font_t *f, float room) {   /* for a name in a row: that one, or the largest smaller one it has room in */
    static const lv_font_t *const less[] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; for (int k = 0; k < 3 && text_w(t, f) > room; k++) if (less[k]->line_height < f->line_height) f = less[k]; return f;
}
/* A line that waits: its words, and after them dots: one, two, three, and from one again. The words stand still meanwhile. One component for every page that waits for something */
#define DOT_MS 400                                         /* from one dot to the next */
static void waits_dots(lv_timer_t *t) {
    lv_obj_t *const b = lv_timer_get_user_data(t), *const d = lv_obj_get_child(b, 1); if (lv_obj_get_user_data(b)) return; lv_label_set_text(d, &"..."[2 - strlen(lv_label_get_text(d)) % 3]);
}
static void waits_gone(lv_event_t *e) { if (lv_event_get_target(e) == lv_event_get_current_target(e)) lv_timer_delete(lv_event_get_user_data(e)); }
static void waits_says(lv_obj_t *b, const char *t, int room) {   /* in the biggest letters it has room for, from its own size down */
    lv_obj_t *const l = lv_obj_get_child(b, 0), *const d = lv_obj_get_child(b, 1); const lv_font_t *f = lv_obj_get_style_text_font(b, 0); for (int k = 0; k < FITS && text_w(t, f) + text_w("...", f) > room; k++) if (lv_font_get_line_height(FIT_FONTS[k]) < lv_font_get_line_height(f)) f = FIT_FONTS[k];
    const int dots = lv_obj_get_user_data(b) ? 0 : text_w("...", f), w = LV_MIN(text_w(t, f), room - dots); if (!dots) lv_label_set_text(d, ""); if (strcmp(lv_label_get_text(l), t)) lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_font(d, f, 0); lv_obj_set_width(l, w); lv_obj_update_layout(l);
    const char *last = t; int row = 0; for (const char *q = t; *q; row++) { last = q; const uint32_t n = lv_text_get_next_line(q, f, 0, w, NULL, LV_TEXT_FLAG_NONE); if (!n) break; q += n; }   /* one that is too long even then goes on in a row under it */
    const int end = LV_MIN(text_w(last, f), w), y = lv_font_get_line_height(f) * LV_MAX(0, row - 1); const bool right = lv_bidi_detect_base_dir(t) == LV_BASE_DIR_RTL;   /* the dots are where that row ends: on its left in a language that runs from the right */
    lv_obj_set_size(b, w + dots + 2, lv_obj_get_height(l)); lv_obj_set_width(d, dots); lv_obj_set_style_text_align(d, right ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT, 0); lv_obj_set_pos(l, right ? dots + 2 : 0, 0); lv_obj_set_pos(d, right ? w + 2 - end : end, y);
}
static lv_obj_t *waits_line(lv_obj_t *s, const char *t, const lv_font_t *f, int room) {
    lv_obj_t *b = lv_obj_create(s); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_style_text_font(b, f, 0); for (int i = 0; i < 2; i++) lv_label_set_text(lv_label_create(b), "");
    waits_says(b, t, room); lv_obj_add_event_cb(b, waits_gone, LV_EVENT_DELETE, lv_timer_create(waits_dots, DOT_MS, b)); return b;
}
static void waits_over(lv_obj_t *b, bool over) { lv_obj_set_user_data(b, over ? b : NULL); }   /* over: what it says next is done, or counts down by itself: no dots */
static void fit_line(lv_obj_t *l, int w) {
    const lv_font_t *own = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l);
    int i = 0;
    while (i < FITS - 1 && FIT_FONTS[i]->line_height > own->line_height) i++;
    for (; i < FITS; i++) if (text_w(t, FIT_FONTS[i]) <= w) { lv_obj_set_style_text_font(l, FIT_FONTS[i], 0); return; }
    lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0);   /* wraps */
}
/* The line above a full-size QR code: where the circle is narrow, so one line where it fits, else two. */
static int code_up;                                         /* how much higher a code that fills the glass stands, to be clear of the bottom arc: its line of text with it */
static void fit_top(lv_obj_t *l) {
    if (!l) return;
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP); const char *const t = lv_label_get_text(l), *const br = strchr(t, '\n'); lv_obj_set_width(l, 260);
    if (br) {                                                /* two lines, as they are written */
        char a[64]; snprintf(a, sizeof a, "%.*s", (int)(br - t), t); lv_obj_remove_flag(l, EVEN_ROWS);
        for (int k = 0; k < 2; k++) { const lv_font_t *const f = k ? &lv_font_montserrat_16 : &lv_font_montserrat_18; const int lh = lv_font_get_line_height(f), y = 62 - 2 * lh - code_up; if (!k && (text_w(a, f) > 2 * rows_half(y + lh / 2.0f - LCD_R, lh * .33f, LCD_R) || text_w(br + 1, f) > 2 * rows_half(y + 1.5f * lh - LCD_R, lh * .33f, LCD_R))) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y); return; }
    }
    lv_obj_set_width(l, 220);
    for (int k = 0; k < 2; k++) { const lv_font_t *const f = k ? &lv_font_montserrat_16 : &lv_font_montserrat_18; const int lh = lv_font_get_line_height(f), y = 62 - lh - code_up; if (text_w(t, f) > 2 * rows_half(y + lh / 2.0f - LCD_R, lh * .33f, LCD_R)) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, y); return; }
    lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 25 - code_up);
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
static bool arc_hides(const arc_to *a, lv_color_t own) {    /* the arc can't be told from its screen, as the colours are now or once they are inverted */
    const lv_color_t p = NAVY, q = LIGHT; if (lv_color_eq(own, SHEEN_TOP)) own = p;   /* a page's color, not the shade at its top */
    if (alike(a->bg, own)) return true; if (lv_color_eq(own, p)) return alike(a->ink, q); if (lv_color_eq(own, q)) return alike(a->ink, p);
    for (int i = 0; i < pal_n; i++) for (int k = 0; k < 2; k++) if (lv_color_eq(own, lv_color_hex(pal_c[i][k]))) return alike(a->ink, lv_color_hex(pal_c[i][!k])); return false;
}
static void dot(lv_obj_t *p, float x, float y, float r, lv_color_t c) {
    lv_obj_t *o = lv_obj_create(p); lv_obj_remove_style_all(o); const int d = (int)lrintf(2 * r); lv_obj_set_size(o, d, d); lv_obj_set_pos(o, (int)lrintf(x - r), (int)lrintf(y - r));
    lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); lv_obj_set_style_bg_color(o, c, 0); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
}
#define ARC_ROOM_PAD 128                                    /* and between the arrows of a pad */
#define ARC_ROOM 158                                        /* how wide the arc shows at the bottom at its words' height, less a little air */
static void dome_colours(lv_obj_t *b, const arc_to *to) { lv_obj_set_style_bg_color(b, to->bg, 0); lv_obj_set_style_bg_color(b, lv_color_mix(to->bg, to->ink, 200), LV_STATE_PRESSED); }
QUICK static void arc_shade(lv_event_t *e) {                      /* its rounded edge, and a side circle's, inside the screen: at the rim it hides the glass's own */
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
/* The home bar, shared/styles.js home_bar: a curved bar on the glass's own middle, in the page's ink. It is a thing that lies there, as solid as a circle: light on its upper edge, its own shade on the lower one, and its shadow on the page.
   It slides in from past the rim and out again: up, how far in it is, for the eye and for the circles alike; lit, how far it is lit; way: -1 upside down, as at the top of Home. A finger on it is the page's way back like any that goes up from low, and a tap does nothing. As homeBar() in js/circle.js */
static int set_bar = SET_DEF_BAR_LOOK, set_bar_fades = SET_DEF_BAR_FADES, bar_on = SET_DEF_BAR_ON;   /* set_bar: 0 solid, 1 see-through, or none at all: nothing rests on it; bar_on: there is one */
static void home_bar_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, lv_color_t ink, lv_color_t page, float up, float lit, float seen, int way) {   /* seen: how much of it shows */
    if (up <= 0 || seen <= 0) return; const float R = LCD_F * (STY_BAR_R + (1 - up) * STY_BAR_SINKS), hw = STY_BAR_LINE * LCD_F / 2, half = hw + .5f, sn = sinf(STY_BAR_HALF), cs = cosf(STY_BAR_HALF), drop = way * STY_BAR_DROP * LCD_F, soft = half * STY_BAR_WIDE + 1, room = soft + fabsf(drop);
    const int c = (int)ceilf(R * sn + room), top = (int)floorf(LCD_R + R * cs - room); const bool solid = !flat;
    const lv_color_t own = lv_color_mix(ink, page, (uint8_t)(255 * (STY_BAR_INK + lit * (1 - STY_BAR_INK)))), side[2] = { lv_color_mix(lv_color_white(), own, (uint8_t)(255 * STY_BAR_HIGH)), lv_color_mix(lv_color_black(), own, (uint8_t)(255 * STY_BAR_LOW)) }; const uint16_t shade = lv_color_to_u16(lv_color_hex(0x0A101E));
    for (int y = LV_MAX(y1, top), e = LV_MIN(y2, (int)ceilf(LCD_R + R + room)); y <= e; y++) for (int x = LV_MAX(x1, LCD_R - c), f = LV_MIN(x2, LCD_R + c); x <= f; x++) {
        const float X = fabsf(x + .5f - LCD_R), Y = y + .5f - LCD_R, far = sqrtf(X * X + Y * Y), d = X * cs <= Y * sn ? fabsf(far - R) : hypotf(X - R * sn, Y - R * cs); uint16_t *const p = px + (y - y1) * stride + x - x1;
        if (solid && d > half - 1) { const float V = Y - drop, q = X * cs <= V * sn ? fabsf(sqrtf(X * X + V * V) - R) : hypotf(X - R * sn, V - R * cs), a = LV_CLAMP(0.0f, (soft - q) / (soft - half * .6f), 1.0f); if (a > 0) *p = lv_color_16_16_mix(shade, *p, (uint8_t)(255 * a * seen * STY_BAR_DARK)); }
        const float a = LV_MIN(1.0f, half - d); if (a <= 0) continue; lv_color_t col = own; if (solid) { const float t = way * (far - R) / hw, u = LV_CLAMP(0.0f, (fabsf(t) - .1f) / .5f, 1.0f); col = lv_color_mix(side[t > 0], own, (uint8_t)(255 * u)); }
        *p = lv_color_16_16_mix(lv_color_to_u16(col), *p, (uint8_t)(255 * a * seen));
    }
}
/* It rests: a while after the page came up it is gone, until the next page. The one at the top of Home goes the same way, and any touch brings it back; a page has only one of them. shared/styles.js home_bar rests, shared/settings.js bar_look and bar_fades */
static struct { float t, much, lit, up, rise; uint32_t last; lv_timer_t *timer; bool goes; } hb = { .much = 1, .up = 1 };   /* t: seconds since then; much: how much of its way in it has come; lit: how far it is lit, while the swipe up is explained; up: how far in it is, as a floor for the circles and, at the top, as it is drawn; goes: it was switched off and is on its way out; rise: how far in from its place it is under a finger, in px of 360 */
#define BAR_FLOOR (set_bar ? 0.0f : hb.up)                 /* the circles rest on a solid one, and go down with it */
static void bar_new(void) { hb.goes = false; hb.t = 0; hb.much = hb.up = 1; hb.rise = 0; }
static void bar_floor(void);
static bool top_hides(void), film_runs(void), up_told(void); static lv_obj_t *top_now(void);
static float bar_finger(void);                              /* how far such a finger has gone, or -1 */
static void bar_again(void) { if (top_now()) hb.t = 0; }
static void bar_rests(lv_timer_t *t) {
    const uint32_t since = lv_tick_elaps(hb.last); const float dt = LV_MIN(since, 100u) / 1000.0f, was = hb.much + hb.lit + hb.rise; hb.last = lv_tick_get(); lv_obj_t *const top = top_now(), *const o = top ? top : arc.bar; if (film_runs()) { hb.t = 0; return; } if (!o || lv_obj_get_screen(o) != lv_screen_active()) return;
    const float finger = top || !set_bar ? -1 : bar_finger(); if (finger >= 0) { hb.t = 0; hb.much = LV_MIN(1.0f, hb.much + dt / STY_BAR_BACK_S); hb.rise = LV_MIN(finger * STY_BAR_FOLLOWS, STY_BAR_LIFT); }
    const bool told = !top && up_told(); hb.lit = LV_CLAMP(0.0f, hb.lit + (told ? dt : -dt) / STY_BAR_BACK_S, 1.0f); if (told) hb.t = 0; if (hb.goes) { hb.much = LV_MAX(0.0f, hb.much - dt * 1000 / STY_CHANGE_MS); hb.goes = hb.much > 0; } else if (top && top_hides()) hb.t = hb.much = 0; else { hb.t += dt; hb.much = LV_CLAMP(0.0f, hb.much + (hb.t < STY_BAR_SHOW_S || (!top && !set_bar_fades) ? dt * 1000 / STY_BAR_RISE_MS : -(hb.much < 1 ? since / 1000.0f : dt) / STY_BAR_LEAVE_S), 1.0f); }   /* however slow the pictures come, as while a new version is loading, it is gone in time */ if (finger < 0) hb.rise = LV_MAX(0.0f, hb.rise - dt * STY_BAR_LIFT / STY_BAR_BACK_S); if (o == arc.bar) bar_floor(); if (hb.much + hb.lit + hb.rise != was) lv_obj_invalidate(o); lv_timer_set_period(t, hb.rise > 0 || (hb.much > 0 && hb.much < 1) ? 16 : 30);
}
static void bar_room(lv_event_t *e) { lv_event_set_ext_draw_size(e, LCD_R / 15); }   /* it goes out of its own place */
static void home_bar_now(uint16_t *px, int stride, int x1, int y1, int x2, int y2, lv_color_t ink, lv_color_t page) { if (bar_on || hb.goes) home_bar_rows(px, stride, x1, y1, x2, y2, ink, page, ease_soft(hb.much) - mm_hold + hb.rise / (180 * STY_BAR_SINKS), hb.lit, set_bar ? mixf(STY_BAR_SEEN, 1, hb.lit) : 1, 1); }   /* the one at the bottom as it is now: every page that has one draws it with this */
QUICK static void home_bar_draw(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return; const int w = l->draw_buf->header.stride / 2; lv_obj_t *const o = lv_event_get_target(e);
    home_bar_now((uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * w + c->x1 - b->x1, w, c->x1, c->y1, c->x2, c->y2, lv_obj_get_style_text_color(o, 0), lv_obj_get_style_bg_color(lv_obj_get_screen(o), 0));
}
static void arc_word_shows(void) { if (arc.word) lv_obj_update_flag(arc.word, LV_OBJ_FLAG_HIDDEN, !arc.own && mm_hold <= 0); }
static void arc_place_words(void) {                         /* its words on it, in the middle of what shows of it; a long name in smaller letters, then on two lines, never in a bigger arc */
    if (arc.word) lv_obj_delete(arc.word); arc.word = NULL; arc.at.text[0] = 0; const bool pad = pad_up(); const int room = pad ? ARC_ROOM_PAD : ARC_ROOM;
    {
        static const lv_font_t *const step[] = { &lv_font_montserrat_18, &lv_font_montserrat_16 }; snprintf(arc.at.text, sizeof arc.at.text, "%s", arc.to.name);
        for (int k = pad ? 1 : 0; k < 2; k++) { arc.at.font = step[k]; words_size(&arc.at); if (arc.at.w <= room) break; }
        if (arc.at.w > room && !pad) { static EXT_RAM_BSS_ATTR char way[WAYS][64]; const int n = words_breaks(arc.to.name, way, WAYS); words_t t = arc.at; for (int i = 1; i < n; i++) { memcpy(t.text, way[i], sizeof way[i]); words_size(&t); if (t.h < 40 && t.w < arc.at.w) arc.at = t; } }
    }
    lv_obj_t *l = arc.word = lv_label_create(arc.o); lv_label_set_text(l, arc.at.text); lv_obj_set_style_text_font(l, arc.at.font, 0); lv_obj_set_style_text_color(l, arc.to.ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); arc_word_put();
    arc_word_shows();
}
#define MARK_R 70                                  /* the middle of the mark's ring line */
#define MARK_Y LCD_R                               /* the mark's centre: the centre of the screen */
#define BALL 26                                    /* the ball: wider than the line, so it shows equally inside and out */
static lv_obj_t *last_pill;
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);   /* Back: the bottom arc, on any screen */
/* Pick: two round buttons 100 across, wholly on the screen, 8 pixels in
   from its edge and 8 pixels apart. The quiet one on the left, the main one on the right. */
/* A round button takes a touch where it is seen, not in the corners of the square round it, which lie over its neighbors */
static void round_hit(lv_event_t *e) {
    lv_hit_test_info_t *const h = lv_event_get_hit_test_info(e); lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a);
    const float x = h->point->x - (a.x1 + a.x2) / 2.0f, y = h->point->y - (a.y1 + a.y2) / 2.0f, r = (a.x2 - a.x1) / 2.0f + 2; if (x * x + y * y > r * r) h->res = false;
}
static bool on_the_stripe(lv_point_t p) { static const float own[2] = STY_BAR_OWN; const float x = p.x - LCD_R, y = p.y - LCD_R; return y > 0 && hypotf(x, y) >= (STY_BAR_R - own[0]) * LCD_R && fabsf(atan2f(x, y)) <= STY_BAR_HALF + own[1]; }   /* its own place, whatever lies there */
static bool on_the_bar(lv_point_t p) { return LV_ABS(p.x - LCD_R) <= STY_BAR_TOUCH_HALF * LCD_R && p.y >= (1 + STY_BAR_TOUCH_TOP) * LCD_R; }
static bool edge_ok(lv_point_t p) { return !arc.edge || (p.y > LCD_R && hypotf(p.x - LCD_R, p.y - LCD_R) >= arc.edge * LCD_R && fabsf(atan2f(p.x - LCD_R, p.y - LCD_R)) <= STY_BAR_HALF + .1f); }   /* on a page that is swiped all over, Back begins only there */
static bool low_there(void);
static void bar_hit(lv_event_t *e) {                         /* a circle that lies beside it has the finger first */
    lv_hit_test_info_t *const h = lv_event_get_hit_test_info(e); lv_obj_t *const o = lv_event_get_target(e), *const s = lv_obj_get_parent(o); if (!edge_ok(*h->point)) { h->res = false; return; }
    if (!low_there() && on_the_stripe(*h->point)) return; for (uint32_t i = 0; i < lv_obj_get_child_count(s) && h->res; i++) { lv_obj_t *const b = lv_obj_get_child(s, (int32_t)i); if (b != o && lv_obj_has_flag(b, LV_OBJ_FLAG_CLICKABLE) && lv_obj_has_flag(b, LV_OBJ_FLAG_ADV_HITTEST) && lv_obj_is_visible(b) && lv_obj_hit_test(b, h->point)) h->res = false; }
}
static void round_touch(lv_obj_t *o) { lv_obj_add_flag(o, LV_OBJ_FLAG_ADV_HITTEST); lv_obj_add_event_cb(o, round_hit, LV_EVENT_HIT_TEST, NULL); }
#define ROUND_REST_K 0.78f                                  /* the round buttons of a page with a way back: this part of their usual size, so that the words over them have room */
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
/* Where a circle of radius r, its middle so far beside the glass's, comes to rest: on the home bar, or at the foot of the glass on a page without one. The one place that
   says so for every round button of a page, and the same as for the circles of a menu, which fall there by themselves (circles.c). Answers how low its middle is */
static float rest_at(float beside, float r, bool bar) { return LCD_R + LCD_R * circles_rest(beside / LCD_R, r / LCD_R, bar); }
static int lands_at(lv_obj_t *o) { const lv_anim_t *const a = lv_anim_get(o, drop_y_cb); return a ? a->end_value : lv_obj_get_y_aligned(o); }   /* where a circle that still falls comes to rest */
static bool barred(lv_obj_t *o) { return arc.bar && arc.scr == lv_obj_get_screen(o); }
/* A round button of a page falls to where it rests there */
static struct { bool took; lv_obj_t *moved; } loose;   /* moved: the page on which one lies elsewhere than it fell */
static void round_loose(lv_obj_t *b);
static void round_falls(lv_obj_t *b, float beside, int delay) { const int r = lv_obj_get_style_width(b, 0) / 2, y = (int)lrintf(rest_at(beside, r, barred(b))) - r; lv_obj_set_pos(b, (int)lrintf(LCD_R + beside) - r, y); drop_in(b, y, delay); lv_obj_add_flag(b, ROUND_RESTS); round_loose(b); }   /* and a finger can move it, as any circle of a menu */
/* A name in a round button: the biggest letters that leave every row clear of its edge */
static float name_in(words_t *q, const char *name, const lv_font_t *f, float r);
static void round_words(lv_obj_t *l, int r) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_28, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; char t[64]; snprintf(t, sizeof t, "%s", lv_label_get_text(l)); for (char *q = t; *q; q++) if (*q == '\n') *q = ' ';
    words_t q = { 0 }; int k = strlen(t) > 12 || r < 56 ? 1 : 0; while (k < 5 && name_in(&q, t, step[k], r) > r) k++; if (k == 5) name_in(&q, t, step[k], r); lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_width(l, LV_SIZE_CONTENT);
}
static void round_two(lv_obj_t *b, bool right, bool quiet, int more) {
    /* side by side inside the rim, 8 px apart, the right one so much bigger and the left one so much smaller */
    int r = right ? RB_R + more : RB_R - more, ro = right ? RB_R - more : RB_R + more;
    const float half_w = (r + ro + RB_GAP) / 2.0f, off = right ? half_w + (r - ro) / 2.0f : -(half_w + (r - ro) / 2.0f);
    lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); round_touch(b);
    lv_obj_set_size(b, 2 * r, 2 * r);
    lv_obj_align(b, LV_ALIGN_TOP_LEFT, 0, 0); round_falls(b, off, right ? 140 : 0);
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
static void round_choice(lv_obj_t *b, bool right, bool quiet) { round_two(b, right, quiet, 7); }   /* sized by importance: the main choice is the right one */
static lv_obj_t *act_base(lv_obj_t *s, int r, lv_event_cb_t cb, lv_event_code_t when, bool quiet) {   /* what the arc and the round main button share */
    lv_obj_t *b = lv_button_create(s);
    lv_obj_set_size(b, 2 * r, 2 * r);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); round_touch(b);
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
static void arc_gone(lv_event_t *e) { if (lv_event_get_target(e) == arc.scr) { arc.o = arc.word = arc.scr = arc.bar = NULL; } }
static const lv_event_code_t pull_when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
static void pull_on(lv_obj_t *s) { lv_obj_remove_event_cb(s, pull_ev); lv_obj_add_flag(s, LV_OBJ_FLAG_PRESS_LOCK); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(s, pull_ev, pull_when[i], NULL); }   /* the page itself: a drag that starts beside everything */
static void round_pulls(lv_obj_t *b) { for (int i = 0; i < 4; i++) lv_obj_add_event_cb(b, pull_ev, pull_when[i], NULL); }   /* a swipe up from the home bar that lies on it */
static void bar_tap(lv_event_t *e);
static lv_obj_t *arc_make(lv_obj_t *s, lv_event_cb_t cb, bool quiet) {
    arc_top = dome_top == STY_PAD_TOP_PX ? STY_PAD_TOP : STY_ARC_TOP; bar_new(); if (!hb.timer) { hb.last = lv_tick_get(); hb.timer = lv_timer_create(bar_rests, 30, NULL); }
    lv_obj_t *b = act_base(s, DOME_R, cb, LV_EVENT_CLICKED, quiet);
    arc.o = b; arc.scr = s; arc.word = arc.bar = NULL; arc.cb = cb; arc.own = arc.bare = arc.shut = arc.pulls = false; arc.edge = 0; arc.item = -1; arc.same = cb && cb == arc_up_cb;
    arc.to = arc_leads(cb, quiet ? LIGHT : lv_obj_get_style_bg_color(s, 0)); dome_colours(b, &arc.to); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, arc_arrows, LV_EVENT_DRAW_MAIN, NULL);
    arc_place_words(); arc_out(arc.same ? 0 : ARC_HIDDEN);
    lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    lv_obj_add_event_cb(s, arc_gone, LV_EVENT_DELETE, NULL);
    pull_on(s); round_pulls(b);
    lv_obj_add_flag(b, LV_OBJ_FLAG_HIDDEN); const int w = (int)(STY_BAR_TOUCH_HALF * LCD_R), y = (int)((1 + STY_BAR_TOUCH_TOP) * LCD_R);   /* the home bar, with room for a finger */
    lv_obj_t *const o = arc.bar = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_add_flag(o, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_PRESS_LOCK); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * w, 2 * LCD_R - y); lv_obj_set_pos(o, LCD_R - w, y);
    lv_obj_set_style_text_color(o, quiet ? NAVY : LIGHT, 0); lv_obj_add_event_cb(o, home_bar_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, bar_room, LV_EVENT_REFR_EXT_DRAW_SIZE, NULL); lv_obj_refresh_ext_draw_size(o); lv_obj_add_flag(o, LV_OBJ_FLAG_ADV_HITTEST); lv_obj_add_event_cb(o, bar_hit, LV_EVENT_HIT_TEST, NULL); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, pull_ev, pull_when[i], NULL); lv_obj_add_event_cb(o, bar_tap, LV_EVENT_CLICKED, NULL);
    return b;
}
/* The arc as something the screen does, with its own words and colours. back: where the screen's way back leads, for the circle that has it now, or NULL */
static lv_obj_t *arc_action(lv_obj_t *s, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t back) {
    lv_obj_t *b = arc_make(s, back, false); lv_obj_remove_event_cb(b, back); lv_obj_remove_event_cb(b, came_note); for (int i = 0; i < 4; i++) lv_obj_remove_event_cb(b, pull_ev); lv_obj_delete(arc.bar); arc.bar = NULL; lv_obj_remove_flag(b, LV_OBJ_FLAG_HIDDEN);
    arc.own = true; arc.to = (arc_to){ word, bg, ink }; dome_colours(b, &arc.to); arc_place_words(); arc.same = false; arc_out(ARC_HIDDEN); return b;
}
/* A circle that peeks in at the left or the right edge, beside a page's own things (shared/styles.js side): on the right the next step, on the
   left the way out where the arc is something else. It is a circle of the map in every way: its size, its rounded edge, the way its screen comes out of it.
   small: beside a code that fills the glass, clear of its corners; at: how far down its middle is */
static lv_obj_t *side_circle(lv_obj_t *s, bool left, bool small, float at, const char *word, lv_color_t bg, lv_color_t ink, lv_event_cb_t cb) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_18, &lv_font_montserrat_16 }; const float R = STY_SIDE_R * LCD_R, up = at * LCD_R; float in = (small ? STY_SIDE_SMALL : STY_SIDE_PEEK) * LCD_R, x, y; words_t q;
    for (const float most = in + (small ? .1f : .2f) * LCD_R; ; in += .02f * LCD_R) {   /* further in where its words have no room beside the shaded edges */
        const float D = LCD_R - in + R, out = sqrtf(D * D - up * up), mid = LCD_R - in / 2 - 2; x = LCD_R + (left ? -out : out); y = LCD_R + up;
        if (words_in(&q, word, step, 2, x, y, R, LCD_R + (x - LCD_R) / D * mid, LCD_R + up / D * mid, in / 2, true) || in > most) break;
    }
    const int r = (int)lrintf(R);
    lv_obj_t *b = act_base(s, r, cb, LV_EVENT_CLICKED, false); const arc_to to = { word, bg, ink }; dome_colours(b, &to); lv_obj_set_pos(b, (int)lrintf(x) - r, (int)lrintf(y) - r);
    lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(l, (int)lrintf(q.x - q.w / 2 - x) + r, (int)lrintf(q.y - q.h / 2 - y) + r); return b;
}
/* Under a keyboard, the circle that comes up from the bottom edge and does what the page is for, over the arc's place: faded until there is something for it to do. The home bar comes on top of it, so add_back() after it */
static struct { lv_obj_t *o, *l; bool on; } lc; static bool low_there(void) { return lc.o != NULL; }
static struct { bool can, was, pads; float up; uint8_t does; lv_point_t p0, p; uint32_t t; } kp;   /* that circle on a page where something is typed: it comes up over the keys, by up, 0 to 1, while the space bar is held. does: what the finger does, was: it did more than tap. pads: on the page of a large text it is a pad all the time and no button, which moves the place of the next letter. It stays small, but for as long as the space bar is held */
static void low_gone(lv_event_t *e) { if (lv_event_get_target(e) == lc.o) { lc.o = NULL; memset(&kp, 0, sizeof kp); } }
static void low_pre(lv_event_t *e) { if (lc.on && !kp.was) came_note(e); else lv_event_stop_processing(e); }
static void low_ready(bool on) {
    if (!lc.o) return; lc.on = on; const lv_color_t c = on ? LIGHT : lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * STY_LOW_OFF)); dome_colours(lc.o, &(arc_to){ NULL, c, NAVY }); if (!on) lv_obj_set_style_bg_color(lc.o, c, LV_STATE_PRESSED);
    lv_obj_set_style_text_color(lc.l, on ? NAVY : lv_color_mix(LIGHT, c, (uint8_t)(255 * STY_LOW_OFF_WORD)), 0);
}
static void low_word(const char *word) { if (lc.o && strcmp(lv_label_get_text(lc.l), word)) lv_label_set_text(lc.l, word); }
QUICK static void low_shade(lv_event_t *e) {                      /* its edge, darker toward the rim and never lighter than itself. Worked out in full colors and then dotted, or the screen's own few would tint it */
    static const float much[2][2] = STY_LOW_EDGE; static const uint8_t dots[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
    lv_obj_t *const o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    const float X = (a.x1 + a.x2 + 1) / 2.0f, Y = (a.y1 + a.y2 + 1) / 2.0f, r = (a.x2 - a.x1 + 1) / 2.0f; const int w = l->draw_buf->header.stride / 2, on = lc.on; const lv_color_t own = lv_obj_get_style_bg_color(o, 0), deep = on ? NAVY : lv_color_black();
    const float from[3] = { own.red, own.green, own.blue }, to[3] = { deep.red, deep.green, deep.blue }, light[3] = { LIGHT.red, LIGHT.green, LIGHT.blue }, in = LV_MAX(0.0f, r - STY_LOW_EDGE_PX - 3); uint16_t plain[4][4];   /* plain: inside its edge */
    for (int i = 0; i < 16; i++) { int is[3]; for (int k = 0; k < 3; k++) is[k] = LV_MIN((int)(from[k] / (k == 1 ? 4 : 8) + (dots[i / 4][i % 4] + .5f) / 16), k == 1 ? 63 : 31); plain[i / 4][i % 4] = (uint16_t)(is[0] << 11 | is[1] << 5 | is[2]); }
    for (int y = c->y1; y <= c->y2; y++) for (int x = c->x1; x <= c->x2; x++) {
        const float u = x + .5f - X, v = y + .5f - Y, d2 = u * u + v * v; if (d2 >= (r + .5f) * (r + .5f)) continue; if (d2 < in * in) { ((uint16_t *)l->draw_buf->data)[(y - b->y1) * w + x - b->x1] = plain[y & 3][x & 3]; continue; } const float d = sqrtf(d2), wide = STY_LOW_EDGE_PX - 2 * v / d, t = LV_MAX(0.0f, (d - r + wide) / wide), cover = LV_MIN(1.0f, r + .5f - d);
        const float dark = flat ? 0 : t < .5f ? 2 * t * much[on][0] : much[on][0] + (2 * LV_MIN(t, 1.0f) - 1) * (much[on][1] - much[on][0]), line = on ? 0 : STY_LOW_LINE * LV_CLAMP(0.0f, d - r + STY_LOW_LINE_PX / 2 + .5f, 1.0f), dot = (dots[y & 3][x & 3] + .5f) / 16;
        uint16_t *const p = (uint16_t *)l->draw_buf->data + (y - b->y1) * w + x - b->x1; const uint16_t was = *p; const float had[3] = { (was >> 11) * 8, (was >> 5 & 63) * 4, (was & 31) * 8 }; int is[3];
        for (int i = 0; i < 3; i++) { float q = from[i] + (to[i] - from[i]) * dark; q += (light[i] - q) * line; if (cover < 1) q = had[i] + cover * (q - from[i]); is[i] = (int)(LV_MAX(0.0f, q) / (i == 1 ? 4 : 8) + dot); } *p = (uint16_t)(LV_MIN(is[0], 31) << 11 | LV_MIN(is[1], 63) << 5 | LV_MIN(is[2], 31));
    }
}
static lv_obj_t *low_circle(lv_obj_t *s, const char *word, lv_event_cb_t go) {
    const int r = (int)lrintf(STY_LOW_R * LCD_R), top = LCD_R + (int)lrintf(STY_LOW_TOP * LCD_R); lv_obj_t *const b = lc.o = act_base(s, r, go, LV_EVENT_CLICKED, false), *const l = lv_label_create(b); lc.l = l; lv_obj_set_pos(b, LCD_R - r, top); memset(&kp, 0, sizeof kp);
    lv_obj_add_event_cb(b, low_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, low_pre, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL); lv_obj_add_event_cb(b, low_gone, LV_EVENT_DELETE, NULL); round_pulls(b);
    lv_label_set_text(l, word); lv_obj_set_style_text_font(l, STY_LOW_FONT, 0); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, (int)lrintf((STY_LOW_WORD_Y - STY_LOW_TOP) * LCD_R) - lv_font_get_line_height(STY_LOW_FONT) / 2); low_ready(true); return b;
}
static lv_obj_t *side_back;                                 /* the one that is the way back, where the arc is something else */
static void side_back_gone(lv_event_t *e) { if (lv_event_get_target(e) == side_back) side_back = NULL; }
static void side_out(lv_obj_t *s, const char *word, lv_event_cb_t cb) { const arc_to a = arc_leads(cb, lv_obj_get_style_bg_color(s, 0)); side_back = side_circle(s, true, false, STY_SIDE_Y, word, a.bg, a.ink, cb); lv_obj_add_event_cb(side_back, side_back_gone, LV_EVENT_DELETE, NULL); }
static lv_obj_t *side_next(lv_obj_t *s, const char *word, lv_event_cb_t go, bool quiet) { return side_circle(s, false, quiet, STY_SIDE_Y, word, quiet ? NAVY : LIGHT, quiet ? LIGHT : NAVY, go); }   /* only where the foot isn't free: beside a code, which it is quiet to, and where the swipe up is shown */
/* The next step of a page that is full of words: one smaller circle, that falls in, rests at the foot and can be carried, as every other. Before add_back(), on whose bar it comes to rest */
static lv_obj_t *round_of(lv_obj_t *s, const char *t, lv_event_cb_t cb, lv_event_code_t when, int r);
static int one_top(void) { return (int)rest_at(0, STY_ONE_R, true) - STY_ONE_R; }   /* how far down the page goes that has one */
#define LOW_AREA_TOP one_top()
static lv_obj_t *low_button(lv_obj_t *s, const char *word, lv_event_cb_t go) { return round_of(s, word, go, LV_EVENT_CLICKED, STY_ONE_R); }
static void low_next(lv_obj_t *s, const char *word, lv_event_cb_t go, lv_event_cb_t back) { low_button(s, word, go); add_back(s, back); }
/* A screen's one main choice: a round marble at the bottom, which add_back() then rests on the home bar. */
static lv_obj_t *round_of(lv_obj_t *s, const char *t, lv_event_cb_t cb, lv_event_code_t when, int r) {
    lv_obj_t *b = act_base(s, r, cb, when, false);
    round_falls(b, 0, 60);
    lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_VER, 0);
    lv_obj_t *l = lv_label_create(b);
    lv_label_set_text(l, t);
    lv_obj_set_style_text_color(l, NAVY, 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    round_words(l, r - 1);
    lv_obj_center(l);
    if (last_pill && lv_obj_is_valid(last_pill) && lv_obj_get_parent(last_pill) == s) {   /* two choices: two round buttons */
        round_choice(last_pill, false, true);
        round_choice(b, true, false);
        last_pill = NULL;
    }
    return b;
}
static lv_obj_t *round_main(lv_obj_t *s, const char *t, lv_event_cb_t cb, lv_event_code_t when) { return round_of(s, t, cb, when, 66); }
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
        lv_obj_add_flag(b, LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); round_touch(b);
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
   The app's own, as while a story's strength is worked out: a round-ended bar with a few words under it (shared/styles.js meter). Everything on the puck that
   shows how far something is uses this one. */
static lv_obj_t *meter(lv_obj_t *parent) {
    lv_obj_t *a = lv_bar_create(parent); lv_obj_remove_style_all(a); lv_obj_set_size(a, STY_METER_W, STY_METER_H); lv_bar_set_range(a, 0, 1000);
    const lv_color_t ink = lv_obj_get_style_text_color(parent, 0);
    for (int k = 0; k < 2; k++) { const lv_part_t p = k ? LV_PART_INDICATOR : LV_PART_MAIN; lv_obj_set_style_radius(a, LV_RADIUS_CIRCLE, p); lv_obj_set_style_bg_color(a, ink, p); lv_obj_set_style_bg_opa(a, k ? LV_OPA_COVER : (lv_opa_t)(255 * STY_METER_TRACK), p); }
    lv_obj_set_style_anim_duration(a, STY_METER_MS, 0); return a;
}
static void meter_at(lv_obj_t *a, float part) { if (a) lv_bar_set_value(a, (int)(1000 * LV_CLAMP(0.0f, part, 1.0f)), part > 0 ? LV_ANIM_ON : LV_ANIM_OFF); }   /* 0 to 1 */
static lv_obj_t *meter_words(lv_obj_t *parent, const char *t) { return text(parent, t, &lv_font_montserrat_18, 200); }
/* A page's title that makes room for the bar while something is held: letting go early brings the title back. */
static struct { lv_obj_t *box, *title, *bar, *l; } held;
static void held_gone(lv_event_t *e) { if (lv_event_get_target(e) == held.box) held.box = NULL; }
static void held_title(lv_obj_t *c, const char *t, const lv_font_t *f) {
    lv_obj_t *b = held.box = lv_obj_create(c); lv_obj_remove_style_all(b); lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE);
    held.title = headline(b, t, f, 240); lv_obj_update_layout(held.title); const int low = lv_font_get_line_height(&lv_font_montserrat_20), h = LV_MAX(lv_obj_get_height(held.title), STY_METER_H + STY_METER_GAP + low); lv_obj_set_size(b, 240, h); lv_obj_center(held.title);
    held.bar = meter(b); lv_obj_align(held.bar, LV_ALIGN_TOP_MID, 0, (h - STY_METER_H - STY_METER_GAP - low) / 2); held.l = meter_words(b, ""); lv_obj_set_style_text_font(held.l, &lv_font_montserrat_20, 0); lv_obj_align_to(held.l, held.bar, LV_ALIGN_OUT_BOTTOM_MID, 0, STY_METER_GAP);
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
    } else if (c == LV_EVENT_VALUE_CHANGED) { if (lv_arc_get_value(a) < SET_LO_BRIGHTNESS) lv_arc_set_value(a, SET_LO_BRIGHTNESS); display_backlight(bright_near((int)lv_arc_get_value(a))); bright_sun(a); }
    else if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) { const int v = bright_near((int)lv_arc_get_value(a)); lv_arc_set_value(a, v); bright_sun(a); display_backlight(v); setting_save_brightness(v); }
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

/* Only another device's watch key is here: its coins, their amounts and payments for that one to sign, and nothing that needs a key. It is kept in the settings until it is forgotten, and steps back while a seed phrase is here */
static bool watching; static bool seen_take(const char *t) { if (have_seed || !app_watch(&master, &edm, t)) return false; fingerprint = hd_fingerprint(&master); return watching = true; }
static void seen_aside(void) { if (!watching) return; watching = false; app_watch_forget(); memzero(&master, sizeof master); fingerprint = 0; }
static bool load_seed(const char *words, const char *pass) {
    uint8_t seed[64];
    const bool ok = seed_from_words(words, pass, seed); seed_forget(); if (!ok) return false;
    seen_aside();
    hd_from_seed(&master, seed, 64);
    ed_from_seed(&edm, seed);
    memzero(seed, sizeof seed);
    fingerprint = hd_fingerprint(&master);
    snprintf(seed_words, sizeof seed_words, "%s", words); snprintf(seed_pass, sizeof seed_pass, "%s", pass ? pass : "");
    have_seed = true;
    return true;
}

/* Every kept seed goes through these four: with a PIN on they are pinstore.c's, and reading or keeping one takes the PIN's key, which is here only for the one thing that the PIN was typed for (pin_ui.inc) */
static struct { bool on, unread, locked, held, busy, late; uint8_t key[32]; lv_obj_t *scr, *page; } pn;   /* on: a PIN is set; unread: but this version can't read its lock; locked: it has to be typed before anything else; held: the key is here; busy: something with the key or the PIN goes on beside the screen; late: the key goes as soon as that is over; scr: the page that the key is kept for; page: the one of the lock that is up */
static bool kept_there(int k) { if (!pn.on) return puck_seed_exists(k); if (k >= 0) return pin_has(k); for (k = 0; k < SEEDS; k++) if (pin_has(k)) return true; return false; }
static bool kept_read(int k, char *w, size_t wn, char *p, size_t pn_) { return pn.on ? pn.held && pin_read(pn.key, k, w, wn, p, pn_) : puck_seed_read(k, w, wn, p, pn_); }
static bool kept_save(int k, const char *w, const char *p) { return pn.on ? pn.held && pin_keep(pn.key, k, w, p) : puck_seed_save(k, w, p); }
static bool kept_wipe(int k) { return pn.on ? pin_drop(k) : puck_seed_wipe(k); }
static void pin_act(bool (*does)(void), void (*then)(void), lv_event_cb_t back), copy_ask(void (*then)(void), lv_event_cb_t back), quiz(const char *t, bool words, void (*then)(void), void (*skip)(void), lv_event_cb_t back); static bool act_open(void);

/* More than one wallet, only in Settings > Security, as in the web app (js/circle-many.js). Each has a place, 0 to SEEDS - 1, and a name of its own, a word from shared/names.js taken at random, until another is typed; one from before there were names is Wallet and its place.
   A kept one is read from the flash when it is opened. One that isn't kept lies here while another is open, and is gone at a restart */
static struct { bool on, kept; char *words, *pass; } wal[SEEDS]; static int wal_at; static bool wal_adding;   /* wal_at: the one that is open; wal_adding: another one is being made or brought, and it stays open until that one is here */
static int wal_count(void) { int n = 0; for (int k = 0; k < SEEDS; k++) n += wal[k].on; return n; }
static bool wal_several(void) { return wal_count() > 1; }
#define WAL_NAME 20
static EXT_RAM_BSS_ATTR char wal_names[SEEDS][WAL_NAME], wal_next[WAL_NAME]; static bool card_has_name(const char *n);   /* wal_next: the name of the one that is on its way in */
static const char *wal_name(int k) { static char b[2][WAL_NAME]; static int i; if (wal_names[k][0]) return wal_names[k]; i = !i; snprintf(b[i], sizeof b[i], "%s %d", MENU_MANY_WALLET, k + 1); return b[i]; }
static void wal_named(int k, const char *n) { char key[] = "wname0"; key[5] += k; snprintf(wal_names[k], WAL_NAME, "%s", n); if (n[0]) setting_save_text(key, wal_names[k]); else setting_erase(key); }
static bool wal_unnamed(const char *n) { const char *const w = MENU_MANY_WALLET; const size_t k = strlen(w); return !strncmp(n, w, k) && n[k] == ' '; }   /* the name that one without a name gets */
static bool wal_has_name(const char *n, int but) { for (int k = 0; k < SEEDS; k++) if (k != but && wal[k].on && !strcasecmp(wal_name(k), n)) return true; return false; }
static const char *wal_coming(void) {                       /* one that neither a wallet here nor a copy on the card has */
    for (int i = 0; !wal_next[0] && i < 64; i++) {           /* how it is and what it is, each at random, as in Fluffy accordion: nothing of it comes from the seed */
        char n[WAL_NAME]; const char *const what = NAMES[esp_random() % NAMES_N]; snprintf(n, sizeof n, "%s %c%s", NAME_KINDS[esp_random() % NAME_KINDS_N], tolower((unsigned char)what[0]), what + 1); if (!wal_has_name(n, -1) && !card_has_name(n)) snprintf(wal_next, WAL_NAME, "%s", n);
    }
    return wal_next;
}
static void wal_open_is(int k) { wal_at = k; if (setting_int("wal_at", 0) != k) setting_save_int("wal_at", k); }
static bool wal_aside(void) {                                /* the open one is about to make room: what is nowhere else is put here first */
    if (!have_seed || !wal[wal_at].on || wal[wal_at].kept) return true; char *w = strdup(seed_words), *p = strdup(seed_pass); if (!w || !p) { drop_text(&w); drop_text(&p); return false; }
    drop_text(&wal[wal_at].words); drop_text(&wal[wal_at].pass); wal[wal_at].words = w; wal[wal_at].pass = p; return true;
}
static bool wal_open(int k) {                                /* false: the one before is still open */
    static EXT_RAM_BSS_ATTR char w[300], p[260]; bool ok = wal[k].kept ? kept_read(k, w, sizeof w, p, sizeof p) : wal[k].words != NULL; if (ok && !wal[k].kept) { snprintf(w, sizeof w, "%s", wal[k].words); snprintf(p, sizeof p, "%s", wal[k].pass); }
    ok = ok && wal_aside() && load_seed(w, p); memzero(w, sizeof w); memzero(p, sizeof p); if (!ok) { if (have_seed) { drop_text(&wal[wal_at].words); drop_text(&wal[wal_at].pass); } return false; }
    drop_text(&wal[k].words); drop_text(&wal[k].pass); wal_open_is(k); seed_once = !wal[k].kept; return true;
}
/* the wallets that were kept without a copy, one bit for each: Backup says so until there is one */
static bool copy_skipped; static int late_k;                /* copy_skipped: the one that comes in now is one of them */
static bool copy_lacks(int k) { return wal[k].on && wal[k].kept && setting_int("no_copy", 0) >> k & 1; }
static void copy_lacks_set(int k, bool on) { const int was = setting_int("no_copy", 0), is = on ? was | 1 << k : was & ~(1 << k); if (is != was) setting_save_int("no_copy", is); }
/* the wallets whose watch key was out once, one bit for each: Home then leads to signing. A seed that was brought here has its watch key out already */
static bool seed_made_here;
static bool watch_out(int k) { return setting_int("watch_out", 0) >> k & 1; }
static void watch_out_set(int k, bool on) { const int was = setting_int("watch_out", 0), is = on ? was | 1 << k : was & ~(1 << k); if (is != was) setting_save_int("watch_out", is); }
static int copy_lacking(void) { if (copy_lacks(wal_at)) return wal_at; for (int k = 0; k < SEEDS; k++) if (copy_lacks(k)) return k; return -1; }
static bool wal_begin(void) {                                /* when it starts: the one that was open last. false: one is kept, but it can't be read */
    int first = -1; for (int k = 0; k < SEEDS; k++) { char key[] = "wname0"; key[5] += k; wal[k].on = wal[k].kept = kept_there(k); if (setting_text(key, wal_names[k], WAL_NAME) && !wal[k].on) wal_named(k, ""); if (wal[k].on && first < 0) first = k; } if (first < 0) return true;
    const int last = LV_CLAMP(0, setting_int("wal_at", 0), SEEDS - 1); if (pn.on && !pn.held) { wal_at = wal[last].on ? last : first; return pn.locked = true; } if (wal[last].on && wal_open(last)) return true; for (int k = 0; k < SEEDS; k++) if (wal[k].on && wal_open(k)) return true; return false;
}
static int wal_place(void) { for (int k = 0; k < SEEDS; k++) if (!wal[k].on) return k; return -1; }   /* where the next one goes: always a place that nobody has, so that nothing is written over */
static bool wal_take(const char *words, const char *pass, bool keep, bool *saved) {   /* one that was made or brought is the open one now. It is written before anything else changes */
    const int k = wal_place(); if (k < 0 || !wal_aside()) return false; static EXT_RAM_BSS_ATTR char was_w[300], was_p[260]; const bool had = have_seed; memcpy(was_w, seed_words, sizeof was_w); memcpy(was_p, seed_pass, sizeof was_p);
    const bool ok = load_seed(words, pass); if (ok) { *saved = keep && kept_save(k, words, pass); wal[k].on = true; wal[k].kept = *saved; wal_open_is(k); wal_named(k, wal_coming()); wal_next[0] = 0; seed_once = !*saved; wal_adding = false; } else if (had && !(pn.on && wal[wal_at].kept && wal_open(wal_at))) load_seed(was_w, was_p);
    memzero(was_w, sizeof was_w); memzero(was_p, sizeof was_p); return ok;
}
static bool keys_away(void) {                                /* with a PIN on, of the open wallet only what is public stays here: its addresses, the watch key and reading a payment need no more. An open one that isn't kept has no other copy, so it stays */
    if (!pn.on || !have_seed || !wal[wal_at].on || !wal[wal_at].kept) return true; if (!hd_shut(&master)) { memzero(&master, sizeof master); have_seed = false; } ed_shut(&edm, fingerprint);
    memzero(seed_words, sizeof seed_words); memzero(seed_pass, sizeof seed_pass); return have_seed;
}

static void screen_home(void);
static void screen_new(lv_event_t *e);
static void screen_spin(lv_event_t *e);
static void screen_story(lv_event_t *e);
static void screen_type_count(lv_event_t *e);
static void screen_general(lv_event_t *e), screen_screen(lv_event_t *e), screen_about(lv_event_t *e), screen_face(lv_event_t *e), screen_page_face(lv_event_t *e);
static void screen_testing(lv_event_t *e); static bool tests_shown(void);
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

static EXT_RAM_BSS_ATTR uint8_t qr_tmp[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_MAXVER)], qr_mod[qrcodegen_BUFFER_LEN_FOR_VERSION(QR_MAXVER)];
static void qr_forget(void) { memzero(qr_tmp, sizeof qr_tmp); memzero(qr_mod, sizeof qr_mod); }   /* after a code that nobody else may see */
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
QUICK static void squares(lv_layer_t *l, const uint8_t *mod, int x0, int y0, int side2, uint16_t ink) {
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
static EXT_RAM_BSS_ATTR code_t qr_code; static void draw_qr(const char *t) { code_says(qr_canvas, &qr_code, t); }

/* Locked sound: a new key for each listen, shown as a QR code for the phone to scan (see core/seal.c). */
static EXT_RAM_BSS_ATTR code_t key_face;                             /* the whole round screen, like the payment QR codes */
static lv_obj_t *key_qr, *key_hint;
static bool heard_locked;
static lv_obj_t *key_code(lv_obj_t *s, const char *link) {   /* link: the code is one of the web app's own, with the lock behind it, so that any phone's camera opens the page that plays what is wanted here */
    uint8_t k[32]; char t[120], q[80];
    esp_fill_random(k, sizeof k);
    seal_set_key(k); memzero(k, sizeof k);
    seal_key_text(q, sizeof q); snprintf(t, sizeof t, "%s%s", link ? link : "", q + (link ? 11 : 0)); memzero(q, sizeof q);
    key_qr = code_make(s, &key_face);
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
static void fit_low(lv_obj_t *l) {                          /* one row in the middle of what is free under the code, or two */
    const char *const t = lv_label_get_text(l); const int from = LCD_R + qr_side / 2 - code_up, rows = strchr(t, '\n') ? 2 : 1, y = LV_MAX((from + (int)((1 + STY_ARC_TOP) * LCD_R)) / 2, from + 15);
    for (int k = rows - 1; k < 2; k++) {
        const lv_font_t *const f = k ? &lv_font_montserrat_16 : &lv_font_montserrat_18; const int lh = lv_font_get_line_height(f), top = LV_MAX(y - rows * lh / 2, rows > 1 ? from + 4 : 0), low = top + rows * lh - lh / 2 + 6 - LCD_R;
        if (!k && text_w(t, f) > 1.86f * sqrtf(LCD_R * LCD_R - low * low)) continue; lv_obj_set_style_text_font(l, f, 0); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, top); return;
    }
}
static lv_obj_t *low_line(lv_obj_t *s, const char *t) { lv_obj_t *l = text(s, t, &lv_font_montserrat_18, 250); lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_remove_flag(l, EVEN_ROWS); fit_low(l); return l; }
/* One line of text in the band above a full-size QR code, and a button in the band below it. */
static char qr_title[64];
static lv_obj_t *top_line(lv_obj_t *s, const char *t) {
    lv_obj_t *l = text(s, t, &lv_font_montserrat_18, 210);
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
static void done_cb(lv_event_t *e) { from_address = false; screen_home(); }
#endif
static lv_event_cb_t qr_back = done_cb, qr_next;         /* under a full-size QR code: where Back goes, and Next when there is more to do */

static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e);
static void screen_qr(const char *title, const char *whole, const char *foot) {
    code_page();
    lv_obj_t *s = new_screen();
    keep_awake = true;
    if (!qr_parts) qr_parts = heap_caps_malloc(64 * 256, OUTSIDE_MEM);
    if (!qr_big) qr_big = heap_caps_malloc(QR_MAXN * QR_CAP, OUTSIDE_MEM);
    qr_n = qr_parts && qr_big ? qr_split(whole) : 0; if (!ROOMY) { heap_caps_free(qr_parts); qr_parts = NULL; }
    qr_i = 0;
    if (qr_n <= 0) { code_page_end(); qr_back = done_cb; qr_next = NULL; screen_error(W_CODE_TOO_LONG, W_CODE_TEXT_TOO_LONG_SHOW_AS_QR_CODES); return; }
    snprintf(qr_title, sizeof qr_title, "%s", title);
    qr_canvas = code_make(s, &qr_code);
    qr_label = top_line(s, title);                        /* above the code, never on it */
    bright_arc(s);
    arc_make(s, qr_back, true); if (qr_next) side_next(s, W_COMMON_NEXT, qr_next, true);
    qr_back = done_cb; qr_next = NULL;
    draw_qr(qr_big[0]);
    fit_top(qr_label); qr_foot = foot; qr_low = foot || qr_n > 1 ? low_line(s, foot ? foot : "") : NULL; qr_part(); if (qr_n > 1) qr_timer = lv_timer_create(qr_tick, 800, NULL);
    hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL); show(s); code_page_end();   /* the code fills the glass, and what to do is written there: he leaves over the top edge and says nothing */
}

/* ---------------- listening ---------------- */

static void flow_ready(lv_event_t *e);
static void screen_have(lv_event_t *e);
static void screen_create_phone(lv_event_t *e);
static bool listen_from_phone;                              /* Receive by sound began under Create a seed phrase > On my phone */
static void screen_set_sound(lv_event_t *e);
static void seen_heard(char *t), send_unheard(void), send_heard(char *t), send_held(void), send_back(lv_event_t *e);   /* send_ui.inc */
static void cancel_listen(lv_event_t *e) {                 /* Back: one screen back, to where the listening started */
    sound_stop(); sound_partial(false); seal_forget(); test_text = NULL; key_qr = key_hint = NULL; test_clear();
    if (listen_mode == LISTEN_SEED) { if (listen_from_phone) screen_create_phone(NULL); else screen_have(NULL); }   /* back to where it began */
    else if (listen_mode == LISTEN_TEST) screen_set_sound(NULL);
    else if (listen_mode == LISTEN_WATCH) screen_have(NULL);
    else if (listen_mode == LISTEN_TO || listen_mode == LISTEN_SIGNED) send_unheard();
    else flow_ready(NULL);
}
/* ---------------- a wave ----------------
   Every one there is, shared/styles.js wave: while a page listens, while the microphone is picked, and in the voice recorder. A string from side to side. As follow() and string() in js/circle-recorder.js */
#define LW_N STRING_POINTS
_Static_assert(LW_N == STY_WAVE_POINTS, "one string everywhere");
typedef struct { float floor, amp, s[LW_N]; uint32_t at, heard; int steps; } string_t;   /* floor: how loud it is when nothing is to be heard; amp: how far the string swings now, 0 to 1; s: in what shape */
static bool string_follow(string_t *g, const int16_t *in, int steps) {   /* in: the newest piece of sound; answers whether the string moved */
    const uint32_t now = lv_tick_get(); const float ms = LV_CLAMP(1.0f, (float)(now - g->at), 200.0f), was = g->amp; g->at = now; g->amp *= expf(-ms / STY_WAVE_FALL_MS); if (g->amp < .004f) g->amp = 0;
    if (steps != g->steps) {
        const float since = g->heard ? LV_CLAMP(1.0f, (float)(now - g->heard), 200.0f) : 0; g->heard = now; g->steps = steps; float peak = 1; for (int i = 0; i < LW_N; i++) peak = LV_MAX(peak, fabsf((float)in[i]));
        g->floor = LV_CLAMP(STY_WAVE_LEAST, g->floor ? g->floor + (peak - g->floor) * (1 - expf(-since / (peak < g->floor ? STY_WAVE_DROP_MS : STY_WAVE_RISE_MS))) : peak, STY_WAVE_MOST);
        const float least = g->floor * STY_WAVE_GATE; if (peak > least) { g->amp = LV_MAX(g->amp, powf(LV_MIN(1.0f, logf(peak / least) / logf(STY_WAVE_LOUD / least)), STY_WAVE_CURVE)); for (int i = 0; i < LW_N; i++) g->s[i] = in[i] / peak; }
    }
    return g->amp || was;
}
static void string_draw(lv_event_t *e, const float *s, int n, float amp, float w, float y, float h, bool held, float lit) {   /* held: at both its ends; lit: how much of it is in full, 0 to 1; the rest is fainter */
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = lv_obj_get_style_text_color(lv_event_get_target_obj(e), 0); d.width = LV_MAX(2, (int)lrintf(STY_WAVE_LINE * LCD_R)); d.round_start = d.round_end = 1; lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area;
    const int more = amp ? 3 : 1, all = (n - 1) * more; float x0 = 0, y0 = 0;
    for (int k = 0; k <= all; k++) {
        const int i = LV_MIN(k / more, n - 2); const float t = (k - i * more) / (float)more, u = k / (float)all, X = (u - .5f) * w, a = s[LV_MAX(i - 1, 0)], b = s[i], p = s[i + 1], q = s[LV_MIN(i + 2, n - 1)];
        const float v = b + .5f * t * (p - a + t * (2 * a - 5 * b + 4 * p - q + t * (3 * (b - p) + q - a))), room = LV_MAX(0.0f, sqrtf(LV_MAX(0.0f, STY_WAVE_GLASS * STY_WAVE_GLASS - X * X)) - fabsf(y));
        const float x1 = LCD_R + X * LCD_R, y1 = LCD_R + (y + LV_CLAMP(-1.0f, v, 1.0f) * amp * LV_MIN(h, room) * (held ? powf(LV_MAX(0.0f, sinf(u * 3.14159f)), .6f) : 1)) * LCD_R;
        if (k && x1 + d.width >= c->x1 && x0 - d.width <= c->x2) { d.opa = u <= lit + .001f ? LV_OPA_COVER : (lv_opa_t)(255 * STY_REC_WHOLE_REST); d.p1.x = x0; d.p1.y = y0; d.p2.x = x1; d.p2.y = y1; lv_draw_line(l, &d); }
        x0 = x1; y0 = y1;
    }
}
/* What the microphone hears right now, so that it is plain that Jonemo is listening: hear is asked for it, and answers how many pieces of sound there were */
static struct { lv_obj_t *o; lv_timer_t *t; int (*hear)(int16_t *); float w, y, h; string_t g; } lw;
static void lw_tick(lv_timer_t *t) { int16_t q[LW_N]; const int s = lw.hear(q); if (string_follow(&lw.g, q, s)) lv_obj_invalidate(lw.o); }
static void lw_draw(lv_event_t *e) { if (lv_event_get_target(e) == lw.o) string_draw(e, lw.g.s, LW_N, lw.g.amp, lw.w, lw.y, lw.h, true, 1); }
static void lw_gone(lv_event_t *e) { if (lv_event_get_target(e) != lw.o) return; lv_timer_delete(lw.t); memset(&lw, 0, sizeof lw); }
static void live_wave(lv_obj_t *s, lv_color_t c, int (*hear)(int16_t *), float w, float y, float h) {
    if (lw.t) lv_timer_delete(lw.t); lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); const int wide = (int)(w * LCD_R) + 8, high = (int)(2 * h * LCD_R) + 8;
    lv_obj_set_size(o, wide, high); lv_obj_set_pos(o, LCD_R - wide / 2, LCD_R + (int)(y * LCD_R) - high / 2); lv_obj_set_style_text_color(o, c, 0); lv_obj_add_event_cb(o, lw_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, lw_gone, LV_EVENT_DELETE, NULL);
    lw = (typeof(lw)){ .o = o, .hear = hear, .w = w, .y = y, .h = h, .t = lv_timer_create(lw_tick, 33, NULL) };
}
static void listen_wave(lv_obj_t *s) { live_wave(s, NAVY, sound_string, STY_WAVE_LISTEN_W, STY_WAVE_LISTEN_Y, STY_WAVE_LISTEN_H); }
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
        char chars[40]; snprintf(chars, sizeof chars, W_LISTEN_N_CHARACTERS, (int)strlen(t)); if (msg) snprintf(msg, 80, " [%.*s, %s] ", kl > 30 ? 30 : kl, t, chars);
    }
    drop_text(&t);
    if (!msg) { test_bad++; listen_says(W_LISTEN_ONE_WAS_DAMAGED_KEEP_PLAYING); return; }
    if (id == test_last_id && test_last && !strcmp(msg, test_last)) { drop_text(&msg); test_show(NULL); return; }   /* a repeat */
    size_t m = strlen(msg);
    if (m >= sizeof test_acc) { drop_text(&msg); return; }
    if (test_acc_n + m >= sizeof test_acc) {              /* full: let the oldest text go */
        size_t drop = test_acc_n + m + 1 - sizeof test_acc;
        while (drop < test_acc_n && (test_acc[drop] & 0xC0) == 0x80) drop++;
        memmove(test_acc, test_acc + drop, test_acc_n - drop); test_acc_n -= drop;
    }
    memcpy(test_acc + test_acc_n, msg, m); test_acc_n += m; test_acc[test_acc_n] = 0;
    drop_text(&test_last); test_last = msg; test_last_id = id;
    test_heard++; if (sound_was_sealed) test_locked++; else test_open++;
    test_show(NULL);
    if (listen_status) {
        float secs = test_t1 > test_t0 ? (test_t1 - test_t0) / 1e6f : 0;
        char b[64];
        int l = snprintf(b, sizeof b, W_LISTEN_N_HEARD_HOW, test_heard, !test_open ? W_LISTEN_LOCKED : !test_locked ? W_LISTEN_UNLOCKED : W_LISTEN_SOME_UNLOCKED);
        if (secs > 0.5f) snprintf(b + l, sizeof b - l, W_LISTEN_N_A_SECOND, (int)lrintf(m / secs));
        listen_says(b);
    }
    if (ring) { lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); if (lw.o) lv_obj_remove_flag(lw.o, LV_OBJ_FLAG_HIDDEN); }
}

/* the listening did not start: why, in its own words (1.1.343-11), so a second try isn't told to set up a microphone
   that works */
static void mic_failed(void) {
    if (sound_start_fail() == 2) screen_note(MOOD_CARE, W_COMMON_NOT_ENOUGH_MEMORY, W_LISTEN_JONEMO_COULD_NOT_START, cancel_listen);
    else screen_note(MOOD_CARE, W_LISTEN_NO_MICROPHONE, W_LISTEN_MICROPHONE_DID_NOT_START_HOLD, cancel_listen);
}
static void listen_on(void) {                              /* listening comes first: whatever is on the Wi-Fi by itself lets go of it, and nothing goes there until Home is back (upd_alone) */
    if (newer_online()) newer_stop(); if (sound_start(sound_q)) return;
    for (int i = 0; i < 300 && newer_online(); i++) vTaskDelay(pdMS_TO_TICKS(10)); if (!sound_start(sound_q)) mic_failed();
}
static void listen_page(const char *low, int guide) {      /* the lock's code fills the glass, and the wave shows that it listens */
    sound_partial(false);
    test_text = NULL;
    code_page();
    lv_obj_t *s = new_screen();
    keep_awake = true;
    ring = NULL;                                           /* he shows it, once something is heard: him_says */
    key_code(s, listen_mode == LISTEN_TO ? MENU_APP_TO : NULL);
    bright_arc(s);
    listen_status = low_line(s, low);
    listen_wave(s);
    arc_make(s, cancel_listen, true);
    if (guide >= 0) guide_here(guide); show(s); code_page_end();
    listen_on();
}
static void screen_listen(bool seed_mode) { listen_mode = seed_mode ? LISTEN_SEED : LISTEN_PAYMENT; listen_page(seed_mode ? MENU_CODE_LISTEN_SEED : MENU_CODE_LISTEN, seed_mode ? GD_S_SCREEN_LISTEN_A_SEED : GD_S_SCREEN_LISTEN_A_PAYMENT); }   /* nobody speaks the words: a device plays them */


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
    listen_on();
}


/* ---------------- checking and signing ---------------- */

/* A Solana payment that was agreed to waits here for its go signal (core/coins.h payment_keep): for as long as this page is there, and no longer than GO_MS */
#define GO_MS 180000
static lv_timer_t *go_t;
static void go_over(lv_timer_t *t) { cancel_listen(NULL); }
static void go_gone(lv_event_t *e) { if (lv_event_get_target(e) != lv_event_get_user_data(e)) return; payment_drop(); if (go_t) { lv_timer_delete(go_t); go_t = NULL; } }
static void screen_go(void) {
    listen_mode = LISTEN_GO; lv_obj_t *const s = new_screen(), *const c = body_with(s, STY_DOME_TOP - 6, MOOD_CALM); keep_awake = true; ring = listen_status = NULL; lv_obj_add_event_cb(s, go_gone, LV_EVENT_DELETE, s);
    headline(c, W_SIGN_GET_GO_SIGNAL, &lv_font_montserrat_28, 240); text(c, W_SIGN_GO_SIGNAL_SAYS, &lv_font_montserrat_18, 240); live_wave(s, LIGHT, sound_string, STY_WAVE_GO_W, STY_WAVE_GO_Y, STY_WAVE_GO_H); add_back(s, cancel_listen); if (go_t) lv_timer_delete(go_t); go_t = lv_timer_create(go_over, GO_MS, NULL); show(s); listen_on();
}
static void go_heard(char *t) {
    static EXT_RAM_BSS_ATTR char out[160]; const bool ok = payment_go(t, out, sizeof out); drop_text(&t); if (!ok) { listen_on(); return; }   /* the payment once more, or something else: it goes on listening */
    him_tell(W_SIGN_TRANSACTION_SIGNED, MOOD_GOOD); qr_back = flow_ready; qr_next = seed_once ? flow_after_sign : NULL; screen_qr(W_SIGN_SCAN_IT_NOW, out, W_SIGN_GOOD_HALF_A_MINUTE);
}
static void sign_now(void) {
    static EXT_RAM_BSS_ATTR char out[8192]; char txid[67], err[160];
    if (!pending_text) return;
    if (payment_in_two(pending_text)) { const bool kept = payment_keep(pending_text, &master, &edm, err, sizeof err); drop_text(&pending_text); if (kept) screen_go(); else screen_note(MOOD_CARE, W_SIGN_NOT_SIGNED, err, flow_ready); return; }
    bool ok = payment_sign(pending_text, &master, out, sizeof out, txid, err, sizeof err);
    drop_text(&pending_text);
    if (!ok) { screen_note(MOOD_CARE, W_SIGN_NOT_SIGNED, err, flow_ready); return; }
    him_tell(W_SIGN_TRANSACTION_SIGNED, MOOD_GOOD);                  /* he says it when Home opens next */
    (void)txid;
    qr_back = flow_ready; qr_next = seed_once ? flow_after_sign : NULL;   /* a kept seed: Back is Sign a payment, where Next would go too */
    screen_qr(MENU_CODE_SIGNED, out, MENU_CODE_SIGNED_LOW);
}
static void dont_sign_cb(lv_event_t *e) { drop_text(&pending_text); flow_ready(NULL); }
static void sign_cb(lv_event_t *e) { pin_act(act_open, sign_now, dont_sign_cb); }   /* always asked for, however short ago it was typed */

/* Hold to sign: the bar at the top fills, clear of the finger, and says how much longer; the payment stays in sight. Letting go early empties it, and nothing is signed; it signs when the finger lifts after the end. */
#define HOLD_MS (int)(STY_ERASE_HOLD_S * 1000)               /* as every hold that confirms something */
static uint32_t hold_t0; static bool hold_full, check_sends;   /* check_sends: the payment was made here, and the hold sends it */
static void hold_tick(lv_timer_t *t) {
    if (hold_full) return; const uint32_t ms = lv_tick_elaps(hold_t0); if ((hold_full = ms >= HOLD_MS)) { click_play(); held_at(1, W_COMMON_LET_GO_NOW); return; }
    char b[60]; snprintf(b, sizeof b, "%s %d", W_COMMON_KEEP_HOLDING, (int)((HOLD_MS - ms + 999) / 1000)); held_at((float)ms / HOLD_MS, b);
}
static void guide_let_go(void);
static void hold_cb(lv_event_t *e) {
    lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_PRESSED && !hold_timer) { hold_t0 = lv_tick_get(); hold_full = false; hold_timer = lv_timer_create(hold_tick, 30, NULL); hold_tick(NULL); }
    if ((c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) && hold_timer) {
        lv_timer_delete(hold_timer); hold_timer = NULL; if (hold_full && c == LV_EVENT_RELEASED) { hold_full = false; held_at(1, check_sends ? W_SEND_SENDING : W_SIGN_SIGNING); lv_refr_now(NULL); if (check_sends) send_held(); else sign_cb(NULL); return; } hold_full = false; held_at(-1, NULL); guide_let_go();
    }
}

static void check_sum(lv_obj_t *c, const char *sum, const char *unit, const char *net) {   /* "1.5 USDC on Base", in one row if it fits large enough */
    char a[64], b[128]; snprintf(a, sizeof a, "%s %s", sum, unit); snprintf(b, sizeof b, W_WALLET_COIN_ON_NETWORK, a, net); enum { WIDE = 236 };
    if (text_w(b, &lv_font_montserrat_28) <= WIDE) text(c, b, &lv_font_montserrat_28, 260); else if (text_w(b, &lv_font_montserrat_22) <= WIDE) text(c, b, &lv_font_montserrat_22, 260);
    else { text(c, sum, text_w(sum, &lv_font_montserrat_28) <= WIDE ? &lv_font_montserrat_28 : text_w(sum, &lv_font_montserrat_22) <= WIDE ? &lv_font_montserrat_22 : &lv_font_montserrat_18, 260); snprintf(b, sizeof b, W_WALLET_COIN_ON_NETWORK, unit, net); text(c, b, &lv_font_montserrat_20, 260); }
}
enum { FEE_WIDE = 204 }; static bool fee_late(const char *t) { return text_w(t, &lv_font_montserrat_18) > FEE_WIDE; }   /* beside "Don't sign" there is room for so much; a longer one stands under the address */
static void check_page(const pay_summary *p, const char *title, const char *hold, const char *dont, lv_event_cb_t back, lv_event_cb_t tap) {   /* tap: nothing is signed or sent yet, so a tap is enough */
    lv_obj_t *s = new_screen(), *c = body_with(s, DOME_TOP - 2, MOOD_CALM); sheet_none(s);   /* the amount and the whole address in sight: Hold to sign is on the arc, not over them */ lv_obj_set_style_pad_row(c, 3, 0);
    char a[64], b[160];
    held_title(c, title, &lv_font_montserrat_20);
    const coin_info *coin = p->coin; const bool eth = coin->kind == KIND_ACCOUNT;   /* what is wrong with it comes first, and all that decides is in view */
    if (!heard_locked && !check_sends) text(c, MENU_CHECK_OPEN, &lv_font_montserrat_18, 260);
    if (!eth && p->warn_odd_fee) text(c, W_PAY_FEE_FAR_TOO_HIGH, &lv_font_montserrat_18, 260);
    if (!eth && p->warn_big_fee) text(c, MENU_CHECK_BIG_FEE, &lv_font_montserrat_18, 260);
    if (!eth && p->warn_all_change) text(c, MENU_CHECK_ALL_BACK, &lv_font_montserrat_18, 260);
    if (!eth && p->warn_unknown_output) text(c, MENU_CHECK_UNKNOWN, &lv_font_montserrat_18, 260);
    if (eth) {
        token_place(p->token, p->net->coin, a, sizeof a); check_sum(c, p->eth_value, p->token ? p->token->unit : p->net->unit, a);
        snprintf(a, sizeof a, "%s %s", p->eth_fee_max, p->net->unit); snprintf(b, sizeof b, p->fee_about ? W_SIGN_FEE_ABOUT_FEE : W_SIGN_FEE_AT_MOST_FEE, a); const bool late = fee_late(b); if (!late) text(c, b, &lv_font_montserrat_18, FEE_WIDE);
        char from[64]; snprintf(from, sizeof from, W_SIGN_FROM_ADDRESS_N, (unsigned)p->eth_index + 1); text(c, from, &lv_font_montserrat_18, 230); address_rows(c, p->eth_to); if (late) text(c, b, &lv_font_montserrat_18, 260);
    } else {
        for (int i = 0; i < p->n_sends; i++) {
            char f[160] = ""; bool late = false;
            format_units(p->sends[i].amount, p->token ? p->token->decimals : coin->decimals, a, sizeof a); if (p->token) check_sum(c, a, p->token->unit, coin->name); else { snprintf(b, sizeof b, "%s %s", a, coin->unit); text(c, b, &lv_font_montserrat_28, 260); }
            if (p->n_sends == 1) { format_units(p->fee, coin->decimals, a, sizeof a); if (p->fee_about || p->fee_most) { char q[72]; snprintf(q, sizeof q, "%s %s", a, coin->unit); snprintf(f, sizeof f, p->fee_most ? W_SIGN_FEE_AT_MOST_FEE : W_SIGN_FEE_ABOUT_FEE, q); } else if (check_sends && coin->id == COIN_BTC) { snprintf(a, sizeof a, "%llu", (unsigned long long)p->fee); snprintf(f, sizeof f, W_SEND_FEE_N_SATOSHIS, a); } else snprintf(f, sizeof f, W_SIGN_FEE_FEE_UNIT, a, coin->unit); late = fee_late(f); if (!late) text(c, f, &lv_font_montserrat_18, FEE_WIDE); }
            text(c, W_COMMON_TO, &lv_font_montserrat_18, 220); address_rows(c, p->sends[i].address); if (coin->kind == KIND_XRP) { char q[12]; snprintf(q, sizeof q, "%u", (unsigned)p->tag); if (p->has_tag) snprintf(b, sizeof b, W_SIGN_TAG_N, q); text(c, p->has_tag ? b : W_SIGN_NO_TAG, &lv_font_montserrat_18, 240); } if (late) text(c, f, &lv_font_montserrat_18, 260);
        }
        if (p->n_sends != 1) { format_units(p->fee, coin->decimals, a, sizeof a); snprintf(b, sizeof b, W_SIGN_FEE_FEE_UNIT, a, coin->unit); text(c, b, &lv_font_montserrat_18, 240); }
    }
    lv_obj_t *h = arc_action(s, hold, LIGHT, NAVY, back); static const lv_event_code_t when[3] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; if (tap) lv_obj_add_event_cb(h, tap, LV_EVENT_CLICKED, NULL); else for (int i = 0; i < 3; i++) lv_obj_add_event_cb(h, hold_cb, when[i], NULL);   /* a short tap signs nothing: only holding counts */
    lv_obj_add_flag(h, LV_OBJ_FLAG_PRESS_LOCK); lv_obj_remove_flag(h, LV_OBJ_FLAG_PRESS_LOCK);
    side_out(s, dont, back);                                     /* there is always a way to refuse */
    guide_here(GD_S_SCREEN_CHECK); show(s);
}
static void screen_check(const pay_summary *p) { check_sends = false; check_page(p, W_SIGN_CHECK_BEFORE_SIGN, W_SIGN_HOLD_TO_SIGN, W_SIGN_DONT_SIGN, dont_sign_cb, NULL); }

/* ---------------- seed by sound ---------------- */

static EXT_RAM_BSS_ATTR char made_text[2048];   /* with a PIN on: the text that the seed waiting there was made from, for the look at its copy */
/* The seed waiting in pending_text ("words" or "words\npassphrase"): keep it inside the puck, or only in memory.
   Nothing goes on the SD card here: that is only ever Export to the SD card, which the user starts. */
static bool card_was_locked;                                /* the seed on the screen came from a copy on the card that is locked: that is no copy to rest a PIN on */
static struct { bool ok, saved; } tk; static const char *seed_title;
static void card_page(bool in, int mood, const char *title, const char *msg, const char *waits, void (*then)(void), lv_event_cb_t back, lv_event_cb_t next), screen_addresses(lv_event_t *e);
static void all_set(lv_event_t *e);
static bool card_kept;                                      /* the copy that the setup's answer wants on a card is there, or was left for later */
static void take_in(bool keep) {
    tk.ok = tk.saved = false; if (!pending_text) return;
    char *nl = strchr(pending_text, '\n');
    const char *pass = "";
    if (nl) { *nl = 0; pass = nl + 1; }
    tk.ok = wal_take(pending_text, pass, keep, &tk.saved); if (tk.ok) watch_out_set(wal_at, !seed_made_here); keys_away();
    memzero(pending_text, strlen(pending_text) + (nl ? strlen(pass) + 1 : 0));
    free(pending_text); pending_text = NULL;
}
static void take_out(bool keep) {
    card_kept = false; memzero(made_text, sizeof made_text); if (!tk.ok || (keep && !tk.saved)) { screen_error(tk.ok ? W_SEED_NOT_SAVED : W_SEED_NOT_A_SEED, tk.ok ? W_SEED_SEED_COULD_NOT_KEPT_INSIDE : W_SEED_THOSE_WORDS_ARE_NOT_VALID_BIP); return; }
    const bool skipped = copy_skipped; copy_skipped = false; if (tk.saved) copy_lacks_set(wal_at, skipped); all_set(NULL);
}
static void confirm_again(lv_event_t *e); static lv_obj_t *type_page(keyboard k, lv_event_cb_t back);
static void take_seed(bool keep) { if (!pending_text) return; take_in(keep); take_out(keep); }
static bool take_does(void) { take_in(true); return true; }
static void take_then(void) { take_out(true); }
static void take_checked(void) { pin_act(take_does, take_then, confirm_again); }
static void pin_for_seed(void), card_keep(void (*then)(void)); static void save_seed(void); static void use_seed(void);   /* pin_ui.inc, card_ui.inc */
static void take_on(void) { if (pn.on) take_checked(); else pin_for_seed(); }   /* behind the PIN there is, or behind the first one, which goes on with it */
static void take_next(lv_event_t *e) { take_on(); }
static bool card_due(void) { return !card_kept && pending_text && setting_int("keep_card", 0) && board_has(HAS_CARD) && strcmp(seed_title, W_CARD_FROM_SD_CARD); }
static bool card_still(void) { return setting_int("keep_card", 0) && !strcmp(seed_title, W_CARD_FROM_SD_CARD) && sd_check(); }   /* it came from there, and the card is not to stay in the device */
static void save_heard_seed(lv_event_t *e) {                /* behind a PIN with a copy that was looked at, or without one after a hold. One that came from the card has its copy there */
    if (card_due()) { card_keep(save_seed); return; } if (pn.unread || (!pn.on && !setting_int("pin_first", 0))) { copy_skipped = false; take_seed(true); return; } if (strcmp(seed_title, W_CARD_FROM_SD_CARD) || card_was_locked) { copy_ask(take_on, confirm_again); return; }
    copy_skipped = false; if (sd_check()) card_page(false, MOOD_GOOD, MENU_COPY_CARD_OUT, MENU_COPY_CARD_OUT_SAYS, MENU_COPY_CARD_WAIT_OUT, take_on, confirm_again, take_next); else take_on();
}
static void save_seed(void) { save_heard_seed(NULL); }
static void take_once(void) { copy_skipped = false; take_seed(false); }
static void once_next(lv_event_t *e) { take_once(); }
static void use_seed_once(lv_event_t *e) {
    if (card_due()) { card_keep(use_seed); return; } if (card_still()) { card_page(false, MOOD_GOOD, MENU_COPY_CARD_OUT, card_was_locked ? "" : MENU_COPY_CARD_OUT_SAYS, MENU_COPY_CARD_WAIT_OUT, take_once, confirm_again, once_next); return; } take_once();
}
static void use_seed(void) { use_seed_once(NULL); }

static bool seed_made;                                      /* the seed on the screen was made on the puck, not brought; what its page says over it */
static void screen_create_puck(lv_event_t *e);
static void seed_drop(lv_event_t *e) {
    card_kept = false; memzero(made_text, sizeof made_text); seed_forget();
    drop_text(&pending_text);
    if (seed_made) screen_create_puck(NULL); else screen_have(NULL);   /* one screen back: where a seed is made, or brought */
}
/* A passphrase to words that were typed: another number, another wallet. Every letter and space of it counts, big or small */
static char pass_text[101]; static bool pass_can(const char *title) { return !strcmp(title, W_TYPING_SEED_TYPED); }   /* a passphrase goes with seed words only: a text of one's own is the whole secret */
static void pass_leave(lv_event_t *e) { memzero(pass_text, sizeof pass_text); confirm_again(NULL); }
static void pass_done(void) {
    char *const w = pending_text ? malloc(400) : NULL; if (!w) { pass_leave(NULL); return; } const int n = (int)strcspn(pending_text, "\n"); snprintf(w, 400, "%.*s%s%s", n, pending_text, pass_text[0] ? "\n" : "", pass_text); drop_text(&pending_text); pending_text = w; pass_leave(NULL);
}
static void pass_open(lv_event_t *e) {
    if (!pending_text) return; const char *nl = strchr(pending_text, '\n'); snprintf(pass_text, sizeof pass_text, "%s", nl ? nl + 1 : "");
    show(lv_obj_get_screen(type_page((keyboard){ .title = W_HIDDEN_PASSPHRASE, .hint = W_TYPING_TYPE_PASSPHRASE, .text = pass_text, .room = sizeof pass_text, .least = nl ? 0 : 1, .hides = true, .done = pass_done }, pass_leave)));
}
/* words: malloc'd "words" or "words\npassphrase", already checked. Shows the fingerprint, then saves on a tap. */
static void words_shown(lv_event_t *e); static char new_words[300];
static void asks_leave(const char *title, const char *says, lv_event_cb_t drop, const char *on, lv_event_cb_t stay); static void typed_leave(const char *says, lv_event_cb_t drop, lv_event_cb_t stay);
/* One page back from a seed phrase that waits to be taken: asked first, where it was made or typed here */
static void seed_leave(lv_event_t *e) {
    if (seed_made) { asks_leave(W_SEED_DELETE_TEXT, W_SEED_DELETE_TEXT_SAYS, seed_drop, W_SEED_KEEP_IT, confirm_again); return; }
    if (!strcmp(seed_title, W_MAKING_SEED_FROM_TEXT)) { asks_leave(W_SEED_DELETE_TYPED, W_TYPING_TEXT_DELETED, seed_drop, W_SEED_KEEP_IT, confirm_again); return; }
    if (!pass_can(seed_title) || !pending_text) { seed_drop(NULL); return; } static char says[80]; int n = 1; for (const char *p = pending_text; *p && *p != '\n'; p++) n += *p == ' '; snprintf(says, sizeof says, W_TYPING_ALL_WORDS_DELETED, n); asks_leave(W_SEED_DELETE_WORDS, says, seed_drop, W_SEED_KEEP_THEM, confirm_again);
}
/* Its number says that no letter is wrong, for whatever has nothing else to say so: a passphrase and a text of one's own open some wallet however they are typed. Words alone check each other, and need no such page */
static bool seed_needs(const char *title, const char *pass) { return *pass || !strcmp(title, W_COMMON_STORY_SEED) || !strcmp(title, W_COMMON_POEM_SEED) || !strcmp(title, W_MAKING_SEED_FROM_TEXT); }
static void confirm_seed(char *words, const char *title) {
    char w[300] = { 0 }; const char *pass = "";
    char *nl = strchr(words, '\n');
    if (nl) { *nl = 0; pass = nl + 1; }
    snprintf(w, sizeof w, "%s", words);
    uint8_t seed[64];
    bool ok = seed_from_words(w, pass, seed);
    memzero(w, sizeof w);
    if (nl) *nl = '\n';
    if (!ok) { memzero(seed, 64); seed_forget(); drop_text(&words); screen_error(W_SEED_NOT_A_SEED, W_SEED_THOSE_WORDS_ARE_NOT_VALID_BIP); return; }
    hd_node m; hd_from_seed(&m, seed, 64); memzero(seed, 64);
    uint32_t fp = hd_fingerprint(&m); hd_wipe(&m);
    pending_text = words; seed_title = title; const bool number = seed_needs(title, pass), made = seed_made = !strcmp(title, W_SEED_NEW_SEED) || !strcmp(title, W_COMMON_STORY_SEED) || !strcmp(title, W_COMMON_POEM_SEED), forget = setting_int("forget", 0);   /* kept on the device or not, as the first setup was answered: Settings > Security > Save seed to device memory */
    lv_event_cb_t const on = forget ? use_seed_once : save_heard_seed; if (!number && !pass_can(title)) { on(NULL); return; }
    lv_obj_t *s = new_screen(), *c = body_with(s, pass_can(title) ? STY_DOME_TOP - 6 : LOW_AREA_TOP - 6, MOOD_GOOD);
    char b[120];
    headline(c, title, &lv_font_montserrat_28, 240);
    if (number) { snprintf(b, sizeof b, "%08X", (unsigned)fp); text(c, b, &lv_font_montserrat_40, 260); }
    text(c, !number ? W_SEED_PASS_NOW : made ? W_SEED_WRITE_BY_WORDS : W_SEED_CHECK_PAPER, &lv_font_montserrat_18, 260);
    if (!number && pass_can(title)) text(c, W_SEED_PASS_LOSE, &lv_font_montserrat_18, 260);
    if (forget && !setting_int("keep_card", 0)) text(c, W_SEED_NEVER_SAVED, &lv_font_montserrat_18, 220);   /* kept is the usual: no words for it */
    if (pass_can(title)) round_two(button(s, *pass ? W_TYPING_CHANGE_PASSPHRASE : W_HIDDEN_ADD_PASSPHRASE, pass_open, LV_EVENT_CLICKED, true), false, true, 0);   /* both of one size: the long word needs it */
    if (pass_can(title)) { round_two(button(s, W_COMMON_NEXT, on, LV_EVENT_CLICKED, false), true, false, 0); add_back(s, seed_leave); } else low_next(s, W_COMMON_NEXT, on, seed_leave);   /* Back drops the seed, nothing kept */
    guide_here(GD_S_SCREEN_WORDS_ITS_NUMBER); show(s);
}

static void confirm_again(lv_event_t *e) { char *const w = pending_text; pending_text = NULL; if (!w) { screen_home(); return; }
    const char *const nl = strchr(w, '\n'); if (seed_needs(seed_title, nl ? nl + 1 : "") || pass_can(seed_title)) { confirm_seed(w, seed_title); return; }
    if (strcmp(seed_title, W_SEED_NEW_SEED)) { pending_text = w; seed_drop(NULL); return; } snprintf(new_words, sizeof new_words, "%s", w); drop_text(&w); words_shown(NULL);   /* no page of its own: back to the words */
}
static void heard(char *t) {
    key_qr = key_hint = NULL;
    heard_locked = sound_was_sealed;
    seal_forget();
    if (listen_mode == LISTEN_TEST) { test_add(t, -1); return; }
    if (listen_mode == LISTEN_GO) { go_heard(t); return; }
    if (listen_mode == LISTEN_TO || listen_mode == LISTEN_SIGNED) { send_heard(t); return; }
    if (listen_mode == LISTEN_WATCH) { seen_heard(t); return; }
    if (listen_mode == LISTEN_PAYMENT) {
        if (strncasecmp(t, "CARDS:SIGN1:", 12)) { drop_text(&t); screen_note(MOOD_HUH, W_SEED_NOT_A_TRANSACTION, W_SEED_SOUND_WASNT_TRANSACTION_SIGN, cancel_listen); return; }
        static EXT_RAM_BSS_ATTR pay_summary p; char err[160];
        if (!payment_read(t, &master, &edm, &p, err, sizeof err)) { drop_text(&t); screen_note(MOOD_CARE, W_SEED_CANT_SIGN_THIS, err, cancel_listen); return; }
        pending_text = t;
        screen_check(&p);
        return;
    }
    /* CARDS:SEED1:BIP39:<words, optional newline and passphrase>; the words arrive as base32 */
    const char *pre = "CARDS:SEED1:BIP39:";
    if (strncasecmp(t, pre, strlen(pre))) { drop_text(&t); screen_note(MOOD_HUH, W_SEED_NOT_A_SEED, W_SEED_SOUND_WASNT_SEED, cancel_listen); return; }
    char *words = malloc(400);
    int n = b32_decode(t + strlen(pre), strlen(t + strlen(pre)), (uint8_t *)words, 399);
    drop_text(&t);
    if (n <= 0) { memzero(words, 400); free(words); screen_note(MOOD_HUH, W_SEED_NOT_A_SEED, W_SEED_SEED_SOUND_WAS_DAMAGED, cancel_listen); return; }
    words[n] = 0;
    char w[300] = { 0 }; const char *pass = "";
    char *nl = strchr(words, '\n');
    if (nl) { *nl = 0; pass = nl + 1; }
    snprintf(w, sizeof w, "%s", words);
    uint8_t seed[64];
    if (!seed_from_words(w, pass, seed)) { memzero(seed, 64); seed_forget(); memzero(w, sizeof w); memzero(words, 400); free(words); screen_error(W_SEED_NOT_A_SEED, W_SEED_THOSE_WORDS_ARE_NOT_VALID_BIP); return; }
    memzero(seed, 64);
    memzero(w, sizeof w);
    if (nl) *nl = '\n';
    confirm_seed(words, W_SEED_SEED_HEARD);
}

/* ---------------- new seed made on the puck ---------------- */

static int new_count, new_page; static lv_event_cb_t words_back, words_on; static const char *words_pass;   /* the words of a wallet that is there already: where its two ways lead, and its passphrase */
static void screen_words(void);

static void wipe_label(lv_event_t *e), make_words(int count);
static void words_again(lv_event_t *e) { memzero(new_words, sizeof new_words); make_words(new_count); }
static void words_next(lv_event_t *e) { new_page++; screen_words(); }
static void words_right(void) {                             /* written down: now Use once or Keep on the puck, as for typed words */
    char *w = malloc(400);
    if (!w) return;
    snprintf(w, 400, "%s", new_words);
    memzero(new_words, sizeof new_words);
    confirm_seed(w, W_SEED_NEW_SEED);
}
static void words_shown(lv_event_t *e) { screen_words(); }
static void words_saved(lv_event_t *e) { quiz(new_words, true, words_right, words_right, words_shown); }
static int count_mode;                                   /* 0 type your words, 1 new seed, 2 spin a seed */
static void words_drop(lv_event_t *e) { memzero(new_words, sizeof new_words); if (count_mode == 2) screen_spin(NULL); else screen_new(NULL); }   /* to how many words, also after the wheel */
static void words_cancel(lv_event_t *e) { asks_leave(W_SEED_DELETE_WORDS, W_SEED_DELETE_WORDS_SAYS, words_drop, W_SEED_KEEP_THEM, words_shown); }

/* One list of all the words, scrolled with a finger, not pages of four. Cancel and Written down rest at
   the sides. */
static lv_obj_t *small_round(lv_obj_t *s, const char *t, lv_event_cb_t cb, intptr_t arg, int cx, int cy, int r);
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb);
/* All the words of a mnemonic at once, in columns that follow the round glass, numbered as on the paper, between y0 and y1 and as big as fits. tap: what a tap on one does, its number less one being the event's own */
static void wipe_label(lv_event_t *e);
static void word_cols(lv_obj_t *s, const char *words, int y0, int y1, lv_event_cb_t tap) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_24, &lv_font_montserrat_22, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14 }; enum { STEPS = 6, MOST = 24 };
    static EXT_RAM_BSS_ATTR char all[300]; snprintf(all, sizeof all, "%s", words); const char *w[MOST]; int n = 0; char *save; for (char *t = strtok_r(all, " ", &save); t && n < MOST; t = strtok_r(NULL, " ", &save)) w[n++] = t;
    const int cols = 3, rows = (n + cols - 1) / cols; float high = 0; int wide[3], num = 0, gap = 0, k = 0;   /* numbered across, three to a row whatever their number: three side by side read as a row, two could be read downwards */
    for (; k < STEPS; k++) {
        const int lh = lv_font_get_line_height(step[k]); high = LV_MIN((float)(y1 - y0) / rows, lh * 1.3f); if (high < lh - 2 && k < STEPS - 1) continue; gap = lh * 2 / 3; num = text_w(n > 9 ? "24" : "9", &lv_font_montserrat_14) + 5; int total = (cols - 1) * gap;
        for (int c = 0; c < cols; c++) { wide[c] = 0; for (int i = c; i < n; i += cols) wide[c] = LV_MAX(wide[c], text_w(w[i], step[k])); total += wide[c] + num; }
        const float top = (y0 + y1) / 2.0f - high * rows / 2 + 3, low = top + high * rows - 6, d = LV_MAX(LCD_R - top, low - LCD_R), at = .86f * LCD_R; if (d < at && total <= 2 * sqrtf(at * at - d * d)) break;
    }
    k = LV_MIN(k, STEPS - 1); int x = 0; for (int c = 0; c < cols; c++) x += wide[c] + num; x = LCD_R - (x + (cols - 1) * gap) / 2; const float y = (y0 + y1) / 2.0f - high * rows / 2;
    for (int c = 0; c < cols; x += wide[c] + num + gap, c++) for (int r = 0, i = c; i < n; r++, i += cols) {
        lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE); lv_obj_set_size(o, wide[c] + num, (int)high); lv_obj_set_pos(o, x, (int)lrintf(y + high * r));
        if (tap) { lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(o, gap / 2); lv_obj_add_event_cb(o, tap, LV_EVENT_CLICKED, (void *)(intptr_t)i); }
        lv_obj_t *const a = lv_label_create(o), *const b = lv_label_create(o); lv_label_set_text_fmt(a, "%d", i + 1); lv_obj_set_style_text_font(a, &lv_font_montserrat_14, 0); lv_obj_set_style_text_color(a, lv_color_mix(LIGHT, NAVY, 150), 0); lv_obj_set_width(a, num - 5); lv_obj_set_style_text_align(a, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_align(a, LV_ALIGN_LEFT_MID, 0, k < 4 ? 1 : 0);
        lv_label_set_text(b, w[i]); lv_obj_set_style_text_font(b, step[k], 0); lv_obj_set_style_text_color(b, LIGHT, 0); lv_obj_align(b, LV_ALIGN_LEFT_MID, num, 0); lv_obj_add_event_cb(b, wipe_label, LV_EVENT_DELETE, NULL);
    }
    memzero(all, sizeof all);
}
static void screen_words(void) {
    lv_obj_t *s = new_screen(); lv_obj_t *t = headline(s, W_SEED_WRITE_ON_PAPER, &lv_font_montserrat_18, 220);
    lv_obj_set_style_text_letter_space(t, set_caps ? 2 : 0, 0); lv_obj_set_style_text_color(t, SOFT, 0); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 55 + EYES_GAP);
    const bool others = !words_back && count_mode == 1;   /* then the line has its place beside that sign */
    int low = LOW_AREA_TOP - 2, count = 1; for (const char *q = new_words; *q; q++) count += *q == ' '; if (others || count <= STY_WORDS_SECRET_MOST) {
        lv_obj_t *n = text(s, W_SEED_KEEP_SECRET, &lv_font_montserrat_16, others ? STY_WORDS_SECRET_W : 230); lv_obj_set_style_text_color(n, MUTED, 0); lv_obj_remove_flag(n, EVEN_ROWS); lv_obj_set_style_text_align(n, LV_TEXT_ALIGN_CENTER, 0); lv_obj_update_layout(n); low -= 3 + lv_obj_get_height(n); lv_obj_align(n, LV_ALIGN_TOP_MID, others ? STY_WORDS_SECRET_X : 0, low);
    }
    if (words_back && words_pass && *words_pass) { lv_obj_t *pl = text(s, words_pass, &lv_font_montserrat_18, 260); lv_obj_add_event_cb(pl, wipe_label, LV_EVENT_DELETE, NULL); lv_obj_update_layout(pl); low -= lv_obj_get_height(pl) + 2; lv_obj_align(pl, LV_ALIGN_TOP_MID, 0, low); }
    word_cols(s, new_words, 78 + EYES_GAP, others ? LV_MIN(low, LCD_R + 62) - 3 : low - 3, NULL);
    low_next(s, W_COMMON_NEXT, words_back ? words_on : words_saved, words_back ? words_back : words_cancel);   /* as on the other seed screens: no Cancel */
    if (others) { static const float at[2] = STY_SIGN_AT_STORY; act_sign(s, W_MAKING_ANOTHER, SIGN_AGAIN, words_again, LCD_R * (1 + at[0]), LCD_R * (1 + at[1]), 0); }   /* others, as many */
    guide_here(GD_S_SCREEN_WORDS); show(s);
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
/* ---------------- spin a seed: a wheel of 64 numbers, flicked like a prize wheel ---------------- */
/* Each spin stops on one of 64 numbers, 6 bits: 22 spins for 12 words, 43 for 24. Every spin, its speed, the
   exact moment it was let go and the finger's path go into one SHA-256, and at the end the chip's own noise
   goes in too, so a weak or lazy spin can never make the seed weaker than the chip alone. */
#include "spin_wheel.h"
#include "spin_ring.h"
static uint16_t *layer_at(lv_event_t *e, int *stride, lv_area_t *c);
static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e);
#define SP_N STY_SPIN_N
#define SP_BITS 6
_Static_assert(SP_N == 1 << SP_BITS, "each number is so many bits");
static SHA256_CTX sp_hash;
static int sp_need, sp_done, sp_count;
static spin_wheel sp; static int64_t sp_last;
static lv_obj_t *sp_o, *sp_status, *sp_last_l, *sp_hint, *sp_number;
static spin_sight sp_eye; static struct { float ang, smear, bend, back; } sp_seen;   /* the wheel as it is drawn: smeared by as far as it turned since the picture before; bend: how far the pegs push the pointer's tip aside, back: how fast it springs */
static lv_timer_t *sp_timer;
static char sp_trail[80];
static int sp_under(void) {                                 /* the number in the window */
    float a = fmodf(SPIN_AT - sp.ang, 360); if (a < 0) a += 360;
    return (int)lrintf(a / (360.0f / SP_N)) % SP_N;
}
static void sp_plain(lv_layer_t *l) {                       /* the wheel without its ready dots, where there is no memory for them: a ring with a light side, a peg between any two numbers, and the pointer */
    lv_draw_arc_dsc_t a; lv_draw_arc_dsc_init(&a); a.color = LIGHT; a.center = (lv_point_t){ LCD_R, LCD_R }; a.radius = (int)STY_SPIN_LOOK_OUT; a.width = (int)(STY_SPIN_LOOK_OUT - STY_SPIN_LOOK_IN);
    for (int i = 0; i < 24; i++) { const float at = sp_seen.ang - 90 + i * 15; a.opa = (lv_opa_t)(255 * (STY_SPIN_LOOK_SHADE0 + (STY_SPIN_LOOK_SHADE1 - STY_SPIN_LOOK_SHADE0) * powf(.5f + .5f * cosf(i * (float)M_PI / 12), 2))); a.start_angle = fmodf(at - 7.5f + 1080, 360); a.end_angle = fmodf(at + 7.5f + 1080, 360); lv_draw_arc(l, &a); }
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = LIGHT; d.radius = LV_RADIUS_CIRCLE;
    for (int i = 0; i < SP_N; i++) { const float at = (sp_seen.ang - 90 + (i + .5f) * 360 / SP_N) * (float)M_PI / 180; const int x = (int)(LCD_R + STY_SPIN_LOOK_PEG_AT * cosf(at)), y = (int)(LCD_R + STY_SPIN_LOOK_PEG_AT * sinf(at)); lv_draw_rect(l, &d, &(lv_area_t){ x - 3, y - 3, x + 3, y + 3 }); }
    lv_draw_triangle_dsc_t t; lv_draw_triangle_dsc_init(&t); t.bg_color = LIGHT; t.p[0] = (lv_point_precise_t){ LCD_R + STY_SPIN_LOOK_TIP_AT, LCD_R - STY_SPIN_LOOK_TIP_W }; t.p[1] = (lv_point_precise_t){ LCD_R + STY_SPIN_LOOK_TIP_AT, LCD_R + STY_SPIN_LOOK_TIP_W }; t.p[2] = (lv_point_precise_t){ LCD_R + STY_SPIN_LOOK_TIP_AT + STY_SPIN_LOOK_TIP, LCD_R + sp_seen.bend }; lv_draw_triangle(l, &t);
}
static void sp_draw(lv_event_t *e) {
    if (!spin_ring_there()) { sp_plain(lv_event_get_layer(e)); return; } int stride; lv_area_t c; uint16_t *const px = layer_at(e, &stride, &c); spin_ring_draw(px, stride, &c, sp_seen.ang, sp_seen.smear, sp_seen.bend, LIGHT, NAVY);
}
static uint32_t sp_asked;
static void sp_room(bool first) {                           /* the wheel's ready dots. What is only kept to be quick gives way to them, and without room they are asked for again every second */
    if (spin_ring_there() || (!first && lv_tick_elaps(sp_asked) < 1000)) return; sp_asked = lv_tick_get(); if (spin_ring_open(SP_N)) return; ui_spare(); spin_ring_open(SP_N);
}
static void sp_hints(const char *t) { if (strcmp(lv_label_get_text(sp_hint), t)) lv_label_set_text(sp_hint, t); }
/* The pegs at the pointer: the one that comes takes its tip along until it has passed the middle, which is where the number changes too; then it springs back and shivers out. Where they come too fast for that, they hold it aside. */
static float sp_push(float ang) {                            /* how far aside the nearest peg holds the tip */
    const float at = ang * SP_N / 360 + .5f, x = (at - floorf(at + .5f)) * 6.2831853f * STY_SPIN_LOOK_PEG_AT / SP_N, k = STY_SPIN_LOOK_TIP / (STY_SPIN_LOOK_PEG_AT - STY_SPIN_LOOK_TIP_AT), by = LV_MAX(0.0f, STY_SPIN_PEGS_REACH - fabsf(x)) * k * k; return x > 0 ? -by : by;
}
static void sp_pegs(float dt, float from, float to, float v, float fast) {
    const float most = sp_push(180.0f / SP_N - .01f), w = 6.2831853f * STY_SPIN_PEGS_HZ; const int n = LV_CLAMP(1, (int)(dt * 500), 40); const float h = dt / n;
    for (int i = 1; i <= n; i++) {
        const float off = sp_push(from + to * i / n), goal = off + ((v > 0 ? most : -most) * .85f - off) * fast;
        if (goal * v > 0 && fabsf(goal) > fabsf(sp_seen.bend) && goal * sp_seen.bend >= 0) { sp_seen.bend = goal; sp_seen.back = 0; continue; }
        sp_seen.back += (w * w * (goal - sp_seen.bend) - 2 * STY_SPIN_PEGS_DAMP * w * sp_seen.back) * h; sp_seen.bend += sp_seen.back * h;
    }
    const float off = sp_push(from + to); if (!v && fabsf(sp_seen.back) < 6 && fabsf(sp_seen.bend - off) < .2f) { sp_seen.bend = off; sp_seen.back = 0; }
}
static void sp_paint(float dt) {
    sp_room(false);
    if (dt > 0) spin_seen(&sp_eye, &sp, dt); else { sp_eye.ang = sp.ang + sp_eye.off; sp_eye.step = 0; } const float v = sp.turns || sp.down ? sp.v : 0, to = sp_eye.step, by = fabsf(to), bl = LV_CLAMP(0.0f, (fabsf(v) - STY_SPIN_BLUR0) / (STY_SPIN_BLUR1 - STY_SPIN_BLUR0), 1.0f);
    sp_seen.ang = sp_eye.ang - to / 2; sp_seen.smear = LV_MAX(by * .9f, 720.0f / SP_N * LV_CLAMP(0.0f, (by - 2) / 2.5f, 1.0f));   /* from where the numbers would seem to go back they run into each other */
    sp_pegs(dt, sp_eye.ang - to, to, v, bl);
    lv_obj_invalidate(sp_o); lv_label_set_text_fmt(sp_number, "%d", sp_under() + 1); const lv_opa_t o = spin_ring_there() ? 0 : 255; if (lv_obj_get_style_text_opa(sp_number, 0) != o) lv_obj_set_style_text_opa(sp_number, o, 0);   /* the wheel draws it itself */ if (bl >= 1) sp_hints(W_SPIN_HOLD_STILL_STOP_EACH_STOP_ADDS);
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
    sp.ang = SPIN_AT - v * (360.0f / SP_N);                          /* settle exactly on the number */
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
    lv_label_set_text_fmt(sp_status, W_SPIN_SPIN_N_ALL, sp_done + 1, sp_need); lv_label_set_text(sp_last_l, sp_trail);
    lv_label_set_text(sp_hint, W_SPIN_SWIPE_AGAIN);             /* the wheel is free for the next swipe at once */
    sp_paint(0);
}
/* The whole screen turns the wheel, like a hand on a real wheel: a swipe throws it the way the swipe goes round the middle (down on the left turns it anticlockwise, down on the right clockwise, and so on), for many whole
   turns. A finger put on it stops it in the same picture. Each time it comes to rest, the number in the window counts; what was no real swipe lets it go back, and nothing counts. */
static lv_point_t sp_fp;
static void sp_tick(lv_timer_t *t) {
    const int64_t now = esp_timer_get_time(); const float dt = LV_CLAMP(0.0f, (now - sp_last) / 1e6f, .2f); sp_last = now; if (dt <= 0) return;
    const float was = sp.ang; const int before = sp_under(); const spin_says is = spin_step(&sp, dt, now / 1e6); if (is == SPIN_STOPS) { sp_stopped(); return; } if (is == SPIN_BACK) sp_hints(W_SPIN_REAL_SWIPE);
    if (sp_under() != before || (sp.turns && fabsf(sp.v) >= STY_SPIN_BLUR1)) click_play(); if (sp.turns) lv_display_trigger_activity(NULL);
    if (sp.ang != was || sp_seen.back || sp_eye.off) sp_paint(dt);
}
static void sp_touch(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const int64_t now = esp_timer_get_time();
    if (c == LV_EVENT_PRESSED) { sp_fp = p; const bool ran = sp.turns; spin_down(&sp, now / 1e6); if (ran) { sp_eye.off = 0; sp_paint(0); lv_refr_now(NULL); } return; } if (!sp.down) return;
    if (c == LV_EVENT_PRESSING) {
        if (p.x == sp_fp.x && p.y == sp_fp.y) return; spin_move(&sp, spin_way(sp_fp.x - LCD_R, sp_fp.y - LCD_R, p.x - sp_fp.x, p.y - sp_fp.y), now / 1e6); sp_fp = p;
        sha256_Update(&sp_hash, (uint8_t *)&p, sizeof p); sha256_Update(&sp_hash, (uint8_t *)&now, sizeof now);   /* the finger's path */
        sp_paint(0); return;
    }
    if (c != LV_EVENT_RELEASED && c != LV_EVENT_PRESS_LOST) return;
    if (p.x != sp_fp.x || p.y != sp_fp.y) { spin_move(&sp, spin_way(sp_fp.x - LCD_R, sp_fp.y - LCD_R, p.x - sp_fp.x, p.y - sp_fp.y), now / 1e6); sp_fp = p; }   /* where it left the glass: of a short hit that may be all */
    spin_up(&sp, now / 1e6, esp_random() / 4294967296.0f); sha256_Update(&sp_hash, (uint8_t *)&sp.v, sizeof sp.v); sha256_Update(&sp_hash, (uint8_t *)&now, sizeof now);
}
static lv_obj_t *sp_s;
static void sp_gone(lv_event_t *e) { if (lv_event_get_target(e) != sp_s) return; sp_s = NULL; if (sp_timer) { lv_timer_delete(sp_timer); sp_timer = NULL; } spin_ring_shut(); }
static void sp_drop(lv_event_t *e) { memzero(&sp_hash, sizeof sp_hash); memzero(sp_trail, sizeof sp_trail); memset(&sp, 0, sizeof sp); screen_spin(NULL); }   /* one screen back: how many words */
static void spin_page(void);
static void sp_on(lv_event_t *e) { const float ang = SPIN_AT - sp_under() * (360.0f / SP_N); memset(&sp, 0, sizeof sp); sp.ang = ang; spin_page(); }   /* every spin that counted is still there; one that was under way isn't */
static void sp_cancel(lv_event_t *e) {
    if (!sp_done) { sp_drop(NULL); return; } static char says[120]; if (sp_done == 1) snprintf(says, sizeof says, W_SPIN_ONE_SPIN_DELETED, sp_need); else snprintf(says, sizeof says, W_SPIN_SPINS_DELETED, sp_done, sp_need); asks_leave(W_TYPING_GO_BACK, says, sp_drop, W_SPIN_KEEP_SPINNING, sp_on);
}
static void spin_start(int count) {
    sp_count = count; sp_need = (count * 32 / 3 + SP_BITS - 1) / SP_BITS; sp_done = 0; memset(&sp, 0, sizeof sp); sp.ang = SPIN_AT; sp_trail[0] = 0;
    sha256_Init(&sp_hash);
    { int64_t t = esp_timer_get_time(); uint32_t r = esp_random(); sha256_Update(&sp_hash, (uint8_t *)&t, sizeof t); sha256_Update(&sp_hash, (uint8_t *)&r, sizeof r); }
    spin_page();
}
static void spin_page(void) {
    memset(&sp_seen, 0, sizeof sp_seen); memset(&sp_eye, 0, sizeof sp_eye); if (sp_timer) { lv_timer_delete(sp_timer); sp_timer = NULL; } lv_obj_t *s = sp_s = new_screen(); sheet_none(s);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, sp_touch, LV_EVENT_PRESS_LOST, NULL);
    lv_obj_add_event_cb(s, sp_gone, LV_EVENT_DELETE, NULL);
    sp_o = lv_obj_create(s); lv_obj_remove_style_all(sp_o); lv_obj_set_size(sp_o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(sp_o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(sp_o, sp_draw, LV_EVENT_DRAW_MAIN, NULL); spin_ring_shut(); sp_room(true);
    hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);   /* the wheel fills the page */
    const struct { lv_obj_t **l; const char *t; const lv_font_t *f; float y; bool soft; } say[] = { { NULL, W_SPIN_SPIN_A_SEED, STY_SPIN_SAY_TITLE_FONT, STY_SPIN_SAY_TITLE_Y, true }, { &sp_status, "", STY_SPIN_SAY_AT_FONT, STY_SPIN_SAY_AT_Y, false }, { &sp_number, "1", STY_SPIN_SAY_NUMBER_FONT, STY_SPIN_SAY_NUMBER_Y, false }, { &sp_last_l, "", STY_SPIN_SAY_LAST_FONT, STY_SPIN_SAY_LAST_Y, true }, { &sp_hint, W_SPIN_SWIPE_AROUND_SPIN, STY_SPIN_SAY_HINT_FONT, STY_SPIN_SAY_HINT_Y, false } };
    for (size_t i = 0; i < sizeof say / sizeof *say; i++) { lv_obj_t *const l = text(s, say[i].t, say[i].f, (int)STY_SPIN_SAY_W); if (say[i].soft) lv_obj_set_style_text_color(l, SOFT, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)say[i].y); if (say[i].l) *say[i].l = l; }
    lv_label_set_text_fmt(sp_status, W_SPIN_SPIN_N_ALL, sp_done + 1, sp_need); if (sp_done) { lv_label_set_text(sp_last_l, sp_trail); lv_label_set_text(sp_hint, W_SPIN_SWIPE_AGAIN); }
    add_back(s, sp_cancel); arc.edge = STY_SPIN_EDGE;       /* a swipe up over the ring turns it: back goes only from the home bar itself */
    sp_paint(0);
    sp_last = esp_timer_get_time();
    sp_timer = lv_timer_create(sp_tick, 16, NULL);
    if (!sp_done) guide_here(GD_S_SCREEN_SPIN); show(s);
}

/* ---------------- home and errors ---------------- */

static void listen_pay(lv_event_t *e) { screen_listen(false); }
static void listen_seed(lv_event_t *e) { listen_from_phone = false; screen_listen(true); }
static void listen_watch(lv_event_t *e) { listen_mode = LISTEN_WATCH; listen_page(W_WATCH_PLAY_HERE, -1); }
static void listen_seed_phone(lv_event_t *e) { listen_from_phone = true; screen_listen(true); }
static void watch_key(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR char vk[1200];
    uint8_t sol[33]; if (!view_key(&master, app_public(&master, &edm, AC_SOL, 0, sol) ? sol : NULL, vk, sizeof vk)) { screen_error(W_COMMON_WATCH_KEY, W_COMMON_COULD_NOT_MAKE_WATCH_KEY); return; }
    watch_out_set(wal_at, true); screen_qr(MENU_CODE_WATCH, vk, MENU_CODE_WATCH_LOW);
}

/* A screen of words with nothing to choose: what happened, and Back in the bottom arc to where it began. */
static void note_tap(lv_event_t *e) {                       /* a finger that went somewhere is no tap */
    static lv_point_t p0; lv_indev_t *const in = lv_indev_active(); lv_point_t p; if (!in) return; lv_indev_get_point(in, &p); if (lv_event_get_code(e) == LV_EVENT_PRESSED) { p0 = p; return; }
    if (!film_runs() && hypotf(p.x - p0.x, p.y - p0.y) < 12) ((lv_event_cb_t)lv_event_get_user_data(e))(e);
}
static void screen_note(int mood, const char *title, const char *msg, lv_event_cb_t back) {
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, mood);
    headline(c, title, &lv_font_montserrat_28, 240);
    text(c, msg, &lv_font_montserrat_18, 240);
    add_back(s, back); lv_obj_t *const on[] = { s, c }; for (int i = 0; i < 2; i++) { lv_obj_add_flag(on[i], LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(on[i], note_tap, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(on[i], note_tap, LV_EVENT_SHORT_CLICKED, (void *)back); }   /* the way back is all there is: a tap anywhere takes it too */
    show(s);
}
static void screen_error(const char *title, const char *msg) { screen_note(MOOD_CARE, title, msg, done_cb); }
/* The same with an OK, which leads where the way back leads. As big as the OK of the PIN's numbers */
#define OK_R 49                                             /* before it comes to rest, as round_main's 66 */
#define BODY_OK (STY_DOME_TOP - 66)
static void note_low(int mood, const char *title, const char *msg, lv_event_cb_t go) {   /* the same with the arc as its button */
    lv_obj_t *s = new_screen(), *c = body_with(s, LOW_AREA_TOP - 6, mood); lv_obj_set_style_pad_row(c, 6, 0); lv_obj_set_style_pad_bottom(c, 0, 0); headline(c, title, &lv_font_montserrat_24, 240); text(c, msg, &lv_font_montserrat_20, 250); low_next(s, MENU_PIN_OK, go, go); show(s);
}
static void note_ok(int mood, const char *title, const char *msg, lv_event_cb_t go) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_OK, mood); lv_obj_set_style_pad_row(c, 5, 0); lv_obj_set_style_pad_bottom(c, 0, 0); headline(c, title, &lv_font_montserrat_24, 240); text(c, msg, &lv_font_montserrat_18, 250);
    round_of(s, MENU_PIN_OK, go, LV_EVENT_CLICKED, OK_R); add_back(s, go); show(s);
}


#if UPDATES
/* ---------------- Software update (shared/menu.js update; main/net.c, newer.c, update.c) ----------------
   New versions come over the Wi-Fi at home while the puck rests on Home, and it changes over then too: never while anyone uses it, in the middle of something, or with a wallet in it
   that a restart would clear. Two screens need a phone beside it, on the puck's own small network: the one that asks which Wi-Fi to join, and the one that takes a file. */

#if UPDATER
static void away_home(void); static void upd_over(lv_event_t *e) { away_home(); }   /* the updater has no menu: that is in the main program, and so is everything after it */
#define screen_upd upd_over
#else
static void screen_upd(lv_event_t *e);
#endif
static bool upd_yes, upd_needs_pin(void), upd_free_on(void); static void upd_forget(void), upd_pin(void (*then)(void), lv_event_cb_t back);   /* pin_ui.inc */
static void screen_settings(lv_event_t *e); static void screen_net(lv_event_t *e); static void screen_net_new(lv_event_t *e); static void screen_update(lv_event_t *e); static void screen_look(lv_event_t *e); static bool on_home(void); static void upd_offer(lv_event_cb_t back, bool goes);
/* What needs a Wi-Fi leads into connecting to one, and everything about it ends in upd_home. net_wants: the switch that was turned on without one, which only goes on once there is one; net_then: where the first setup goes on */
static enum { WANTS_NONE, WANTS_LOOK, WANTS_AUTO } net_wants; static void (*net_then)(void);
static bool net_there(void) { return net_known(NULL, 0); }
static bool wifi_own;                                        /* it was opened from its own place in Settings, so that is where it ends too */
#if SPEAKS
static void speech_offer(void);
static bool net_mine(void) { return net_then == speech_offer; }   /* it was asked for in the middle of something, which goes on at once */
#else
static bool net_mine(void) { return false; }
#endif
static void upd_home(lv_event_t *e) {
    if (net_then) { void (*const then)(void) = net_then; net_then = NULL; then(); return; }
    const int wants = net_wants; net_wants = WANTS_NONE; if (wants && !net_there()) { note_ok(MOOD_CARE, W_WIFI_UPDATES_OFF, W_WIFI_UPDATES_NEED_WI_FI, upd_home); return; }
    if (wants) { setting_save_int("upd_look", 1); if (wants == WANTS_AUTO) { setting_save_int("upd_auto", 1); setting_save_int("upd_said", 1); } } if (wifi_own) { if (net_there()) screen_net(NULL); else settings_back(NULL); return; } if (NEWER_ON) screen_upd(NULL); else screen_general(NULL);   /* a menu that isn't in use yet never shows */
}
#define UPD_HAVE_ROOM 80
static const char *upd_have(char b[UPD_HAVE_ROOM], const char *new_) { const char *v = newer_have(); if (!strcmp(v, "0.0.0")) v = ""; snprintf(b, UPD_HAVE_ROOM, "%s%s%s%s%s%s%s", *v ? MENU_UPD_HAVE : "", *v ? NB "v" : "", v, *v && new_ ? "\n" : "", new_ ? MENU_UPD_CAN_GET : "", new_ ? NB "v" : "", new_ ? new_ : ""); return b; }   /* the version that runs, and under it the one there is: said the same way everywhere */
/* A restart would clear a wallet that isn't kept, so nothing changes over then */
static bool upd_would_lose(void) { for (int k = 0; k < SEEDS; k++) if (wal[k].on && !wal[k].kept) return true; return have_seed && seed_once; }
static bool upd_look_on(void) { return setting_int("upd_look", SET_DEF_UPD_LOOK) != 0; }
static bool upd_auto_on(void) { return setting_int("upd_auto", SET_DEF_UPD_AUTO) != 0; }
static void upd_said(bool look, bool goes) { setting_save_int("upd_look", look); setting_save_int("upd_auto", goes); setting_save_int("upd_said", 1); }   /* the two were chosen, so nobody has to be asked */
static void upd_carry(void) {                               /* until 1.1.531 it was one choice of three, 0 Yes, 1 Ask, 2 No, and Yes where nobody had chosen */
    if (setting_int("upd_look", -1) >= 0) return; const int was = setting_int("upd_mode", setting_int("ver_seen", 0) ? 0 : -1); if (was < 0) return; setting_save_int("upd_auto", was == 0); setting_save_int("upd_look", was != 2);
}
static bool upd_goes(void) { return upd_auto_on() && !newer_left(newer()->version); }
static bool upd_waits(lv_event_cb_t back) {                /* true: it can't come now, and a page says why */
    if (!upd_would_lose() && release_key_there()) return false;
    char b[UPD_HAVE_ROOM]; lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_GOOD); headline(c, MENU_UPD_OFFER, &lv_font_montserrat_20, 240); text(c, upd_have(b, newer()->version), &lv_font_montserrat_18, 240);
    text(c, upd_would_lose() ? W_WIFI_FINISH_WALLET_FIRST_ISNT_KEPT : W_WIFI_PUCK_TAKES_FROM_FILE, &lv_font_montserrat_18, 236); add_back(s, back); show(s); return true;
}
static void net_drop(lv_event_t *e) { net_forget(); screen_note(MOOD_GOOD, W_WIFI_FORGOTTEN, W_WIFI_PUCK_JOINS_NO_WI_FI_ANY_MORE, settings_back); }
static void screen_net(lv_event_t *e) {
    net_wants = WANTS_NONE; wifi_own = true; char n[33]; if (!net_known(n, sizeof n)) { screen_net_new(NULL); return; }
    lv_obj_t *s = new_screen(); page_is(s, screen_net); lv_obj_t *c = body_with(s, BODY_MAIN, MOOD_GOOD); headline(c, W_WIFI_YOUR_WI_FI, &lv_font_montserrat_28, 240); fit_line(text(c, n, &lv_font_montserrat_18, 230), 230);
    round_choice(button(s, W_WIFI_FORGET, net_drop, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_WIFI_CHANGE, screen_net_new, LV_EVENT_CLICKED, false), true, false); add_back(s, settings_back); show(s);
}
#endif

/* A ring that fills clockwise. x, y, r: its middle and that of its line, w wide; from, all: where it starts, in degrees from the right, and how far round it goes; track: what it fills */
static lv_obj_t *fill_ring(lv_obj_t *s, int x, int y, float r, float w, int from, int all, lv_color_t track) {
    lv_obj_t *a = lv_arc_create(s); const int R = (int)lrintf(r + w / 2), line = (int)lrintf(w); lv_obj_set_size(a, 2 * R, 2 * R); lv_obj_set_pos(a, x - R, y - R); lv_obj_add_flag(a, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_arc_set_rotation(a, from); lv_arc_set_bg_angles(a, 0, all); lv_arc_set_range(a, 0, 1000); lv_arc_set_value(a, 0);
    lv_obj_remove_style(a, NULL, LV_PART_KNOB); lv_obj_set_style_arc_color(a, track, LV_PART_MAIN); lv_obj_set_style_arc_color(a, LIGHT, LV_PART_INDICATOR); lv_obj_set_style_arc_width(a, line, LV_PART_INDICATOR); lv_obj_set_style_arc_width(a, line, LV_PART_MAIN); lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE); return a;
}
#if CONFIG_PUCK_DEV_UPDATE
/* It is on a Wi-Fi: that it is, and, until it was answered once, whether new versions may go on by themselves */
static void screen_look(lv_event_t *e); static bool look_first; static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e); static void first_go(lv_event_t *e);   /* look_first: the first setup waits behind the look */
static void itself_no(lv_event_t *e) { net_wants = WANTS_NONE; upd_said(upd_look_on(), false); upd_home(NULL); }
static void itself_yes(lv_event_t *e) { net_wants = WANTS_NONE; upd_said(true, true); if (net_then && net_mine()) { upd_home(NULL); return; } look_first = net_then != NULL; net_then = NULL; screen_look(NULL); }
static void net_sign(lv_event_t *e) { sign_draw(lv_event_get_layer(e), SIGN_CHECK, LCD_R, LCD_R + STY_ITSELF_SIGN_Y * LCD_R, STY_ITSELF_SIGN_PX / 24, LIGHT, LV_OPA_COVER); }
static void net_is_on(void) {
    if (setting_int("upd_said", 0) || upd_auto_on() || net_wants == WANTS_AUTO) { him_tell(W_WIFI_WI_FI_SET, MOOD_GOOD); note_ok(MOOD_GOOD, W_WIFI_WI_FI, W_WIFI_CONNECTED, upd_home); return; }
    lv_obj_t *s = new_screen(), *l; sheet_none(s); lv_obj_add_event_cb(s, net_sign, LV_EVENT_DRAW_MAIN, NULL);
    l = headline(s, W_WIFI_CONNECTED, &lv_font_montserrat_24, 240); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(STY_ITSELF_SAYS_Y * LCD_R)); l = headline(s, W_WIFI_ASK_ITSELF, &lv_font_montserrat_24, 270); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(STY_ITSELF_ASK_Y * LCD_R));
    round_choice(button(s, W_WIFI_ASK_NO, itself_no, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_WIFI_ASK_YES, itself_yes, LV_EVENT_CLICKED, false), true, false); add_back(s, upd_home); show(s);
}
static lv_obj_t *upd_title, *upd_foot, *upd_wait;
static int upd_shown = -1; static bool upd_wifi;   /* upd_wifi: this phone picks the Wi-Fi */
static int64_t upd_done_at;
static void upd_cancel(lv_event_t *e) { update_stop(); upd_home(NULL); }
static bool upd_codes;                              /* this page has the look of one with codes */
static uint32_t upd_arc[2];                          /* the light's arc among the page's things: it belongs to the light disc a code stands on */
static void upd_on_code(bool on) { lv_obj_t *s = lv_obj_get_parent(upd_title); lv_obj_remove_flag(upd_title, LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(upd_wait, LV_OBJ_FLAG_HIDDEN); lv_obj_update_flag(qr_canvas, LV_OBJ_FLAG_HIDDEN, !on); if (on) lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(s, CODE_FILLS); lv_obj_set_style_text_color(upd_title, on ? CODE_DARK : lv_obj_get_style_text_color(s, 0), 0); lv_obj_set_style_text_color(upd_foot, on ? CODE_DARK : lv_obj_get_style_text_color(s, 0), 0); for (uint32_t i = upd_arc[0]; i < upd_arc[1]; i++) lv_obj_update_flag(lv_obj_get_child(s, (int32_t)i), LV_OBJ_FLAG_HIDDEN, !on); }
static void hv_again(lv_obj_t *s); static bool film_runs(void), hand_busy(void);
static void upd_face(void) { if (upd_codes) code_page(); hv_again(lv_obj_get_parent(upd_title)); if (upd_codes) code_page_end(); }
static void upd_code(const char *code, const char *say, const char *foot) {   /* a line, a code under it, a line under that */
    upd_on_code(true); draw_qr(code); lv_obj_remove_flag(upd_title, EVEN_ROWS); lv_obj_remove_flag(upd_foot, EVEN_ROWS); lv_label_set_text(upd_title, say); fit_top(upd_title); lv_label_set_text(upd_foot, foot); fit_low(upd_foot); upd_face();
}
static void upd_says(const char *say, const char *foot, float part) {   /* the line alone in the middle, and how far it is; part below 0: no bar, and with nothing under it, it is something to wait for */
    upd_on_code(false); lv_obj_add_flag(upd_title, EVEN_ROWS); if (!lv_obj_has_flag(upd_foot, EVEN_ROWS)) { lv_obj_add_flag(upd_foot, EVEN_ROWS); lv_obj_set_width(upd_foot, 240); } lv_obj_update_flag(ring, LV_OBJ_FLAG_HIDDEN, part < 0); if (part >= 0) meter_at(ring, part); if (strcmp(lv_label_get_text(upd_title), say)) { lv_label_set_text(upd_title, say); lv_obj_set_width(upd_title, 220); lv_obj_set_style_text_font(upd_title, &lv_font_montserrat_16, 0); lv_obj_align(upd_title, LV_ALIGN_CENTER, 0, -14); } lv_label_set_text(upd_foot, foot); lv_obj_align(upd_foot, LV_ALIGN_CENTER, 0, 64); if (part < 0 && !foot[0]) { lv_obj_add_flag(upd_title, LV_OBJ_FLAG_HIDDEN); waits_says(upd_wait, say, 280); lv_obj_align(upd_wait, LV_ALIGN_CENTER, 0, -14); lv_obj_remove_flag(upd_wait, LV_OBJ_FLAG_HIDDEN); } upd_face();
}
static int nv_drawn;                                       /* the step that stands on the page; once the glass has it newer.c is told, which waits for that */
static void nv_seen(lv_event_t *e) { if (nv_drawn) { newer_seen((newer_step)nv_drawn); nv_drawn = 0; } }
static void nv_stands(int k) { static bool told; if (!told) { told = true; lv_display_add_event_cb(lv_display_get_default(), nv_seen, LV_EVENT_REFR_READY, NULL); } nv_drawn = k; }
static const char *upd_step(int k) {                       /* the words of each step, k: a newer_step */
    switch (k) { case NEWER_SIGN_CHECKS: return MENU_UPD_CHECKS; case NEWER_SIGN_GOOD: case NEWER_COPY_GOOD: return MENU_UPD_VALID; case NEWER_COPY_CHECKS: return MENU_UPD_COPY; case NEWER_SWAPS: return MENU_UPD_SWAPS; case NEWER_SWAPPED: return MENU_UPD_SWAPPED; default: return ""; }
}
static void upd_tick(lv_timer_t *t) {
    if (film_runs()) return; const update_status_t *u = update_status(); char b[160], b0[80]; const bool fresh = (int)u->state != upd_shown, steps = u->state == UPD_WRITING && newer()->step; waits_over(upd_wait, steps && newer()->step % 2 == 0); if (steps) { if (newer()->step >= NEWER_SWAPS) lv_indev_enable(NULL, false); upd_says(upd_step(newer()->step), "", -1); nv_stands(newer()->step); return; }   /* no way back from the swap */ if (!fresh && u->state != UPD_RECEIVING && u->state != UPD_WRITING && u->state != UPD_DONE) return; upd_shown = u->state;
    snprintf(b0, sizeof b0, "WIFI:T:WPA;S:%s;P:%s;;", u->ssid, u->pass);   /* the puck's own network, as a phone's camera joins it */
    switch (u->state) {
    case UPD_WAIT_JOIN: { char f[96]; char pw4[12]; snprintf(pw4, sizeof pw4, "%.4s %.4s", u->pass, u->pass + 4); snprintf(f, sizeof f, W_WIFI_NAME_PASSWORD_WORD, u->ssid, pw4);   /* 4827 1593: type it without the space */
        upd_code(b0, upd_wifi ? MENU_CODE_WIFI : MENU_CODE_WIFI_BIG, f); break; }
    case UPD_JOINED: upd_code(UPDATE_URL, upd_wifi ? MENU_CODE_PAGE : MENU_CODE_PAGE_BIG, upd_wifi ? MENU_CODE_PAGE_LOW : MENU_CODE_PAGE_BIG_LOW); break;
    case UPD_FAILED: lv_indev_enable(NULL, true); upd_code(UPDATE_URL, u->msg, MENU_CODE_AGAIN); break;
    case UPD_NET_BAD: upd_code(b0, u->msg, MENU_CODE_WIFI_AGAIN); break;
    case UPD_RECEIVING: case UPD_WRITING: snprintf(b, sizeof b, u->state == UPD_WRITING ? W_WIFI_WRITING_JONEMO_VERSION_N : newer()->turns ? W_WIFI_RECEIVING_WRITING_JONEMO_VERSION_N : W_WIFI_RECEIVING_JONEMO_VERSION_N, u->new_version, u->total ? (int)((int64_t)u->got * 100 / u->total) : 0); upd_says(b, upd_have(b0, NULL), u->total ? (float)u->got / u->total : 0); break;
    case UPD_TRYING: snprintf(b, sizeof b, W_WIFI_JOINING_NAME, u->net); upd_says(b, "", -1); break;
    case UPD_NET_OK: update_stop();
#if UPDATER
        if (newer()->held) { lv_timer_pause(t); while (update_status()->state != UPD_OFF) vTaskDelay(1); upd_offer(upd_over, true); break; }
#endif
        net_is_on(); break;
    case UPD_DONE:
        if (fresh) { snprintf(b, sizeof b, W_WIFI_UPDATED_JONEMO_VERSION, u->new_version); upd_says(b, "", 1); upd_done_at = esp_timer_get_time(); }
        else if (esp_timer_get_time() - upd_done_at > 1500000) { update_stop(); esp_restart(); }
        break;
    default: break;
    }
}
static lv_obj_t *upd_page(const char *say, lv_event_cb_t back, bool codes) {   /* codes: it will show some, so it has the look of every screen with a code */
    upd_codes = codes; if (codes) code_page(); lv_obj_t *s = new_screen(); keep_awake = true;
    qr_canvas = code_make(s, &qr_code); lv_obj_add_flag(qr_canvas, LV_OBJ_FLAG_HIDDEN);
    ring = meter(s); lv_obj_align(ring, LV_ALIGN_CENTER, 0, 34); lv_obj_add_flag(ring, LV_OBJ_FLAG_HIDDEN); upd_title = top_line(s, ""); upd_foot = text(s, "", &lv_font_montserrat_18, 220); upd_wait = waits_line(s, "", &lv_font_montserrat_18, 300); upd_arc[0] = upd_arc[1] = lv_obj_get_child_count(s);
    if (codes) { bright_arc(s); upd_arc[1] = lv_obj_get_child_count(s); } upd_says(say, "", -1); add_back(s, back); show(s); if (codes) code_page_end(); return s;
}
/* The puck itself is on the Wi-Fi just now, for a look or the amounts: that is called off, the page says One moment, and what was asked for comes as soon as the line is free. Only if it isn't after a while does it say to try again */
static struct { lv_obj_t *s; lv_timer_t *t; void (*then)(void); uint32_t t0; } lf;
static void lf_gone(lv_event_t *e) { if (lv_event_get_target(e) != lf.s) return; if (lf.t) lv_timer_delete(lf.t); lf.t = NULL; lf.s = NULL; }
static void lf_tick(lv_timer_t *t) {
    if (newer_online()) { if (lv_tick_elaps(lf.t0) < 20000) return; lv_timer_delete(t); lf.t = NULL; screen_note(MOOD_CALM, W_WIFI_ONE_MOMENT, W_WIFI_PUCK_WI_FI_RIGHT_NOW_TRY, upd_home); return; }
    void (*const then)(void) = lf.then; lv_timer_delete(t); lf.t = NULL; then();
}
static bool line_waits(void (*then)(void)) {
    if (!newer_online()) return false; newer_stop(); lv_obj_t *const s = new_screen(); keep_awake = true; lv_obj_center(waits_line(s, W_WIFI_ONE_MOMENT, &lv_font_montserrat_20, 300)); if (lf.t) lv_timer_delete(lf.t);
    lf.s = s; lf.then = then; lf.t0 = lv_tick_get(); lf.t = lv_timer_create(lf_tick, 100, NULL); lv_obj_add_event_cb(s, lf_gone, LV_EVENT_DELETE, NULL); add_back(s, upd_home); show(s); return true;
}
static bool upd_open_wifi; static void upd_open(bool wifi); static void upd_open_again(void) { upd_open(upd_open_wifi); }
static void upd_open(bool wifi) {
    upd_open_wifi = wifi; if (line_waits(upd_open_again)) return;
    upd_wifi = wifi; upd_page(W_WIFI_STARTING_WI_FI, upd_cancel, true); upd_shown = -1;
    if (!update_start(wifi)) { update_stop(); lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_CARE); headline(c, W_WIFI_WI_FI_DID_NOT_START, &lv_font_montserrat_20, 240); text(c, W_WIFI_UNPLUG_PUCK_PLUG_AGAIN_TRY, &lv_font_montserrat_18, 240); if (net_fault()) lv_obj_set_style_text_color(text(c, net_fault(), &lv_font_montserrat_18, 230), SOFT, 0); add_back(s, upd_home); show(s); return; }
    upd_timer = lv_timer_create(upd_tick, 200, NULL);
}
#if UPDATER
static void screen_update(lv_event_t *e) { upd_open(false); }
static void screen_net_new(lv_event_t *e) { upd_open(true); }
#else
static void upd_file(void) { ui_spare(); upd_open(false); }   /* the pictures kept ready give their memory back: the file comes through all of it that is free */
static void screen_update(lv_event_t *e) { if (pn.unread || upd_free_on()) upd_file(); else pin_act(NULL, upd_file, upd_home); }
/* Which Wi-Fi to join: the ones round here in a list, and the password on the keyboard. The phone's page is the last line of the list, for a name that these letters can't write */
static EXT_RAM_BSS_ATTR struct { lv_obj_t *wait, *list; lv_timer_t *t; net_seen_t seen[20]; int n; bool own, open; char name[33], pass[65], shown[20 * 40]; } nw;   /* own: the name was typed too; open: it has no password; shown: the names as the list has them */
static void nw_open(void), nw_join(void), nw_type_pass(void);
static lv_obj_t *type_kb;
static void nw_end(void) { if (nw.t) lv_timer_delete(nw.t); nw.t = NULL; nw.wait = nw.list = NULL; }
static void nw_leave(lv_event_t *e) { nw_end(); net_ask_stop(); memzero(nw.pass, sizeof nw.pass); upd_home(NULL); }
static void nw_again(lv_event_t *e) { nw_open(); }
static void nw_retype(lv_event_t *e) { nw_type_pass(); }
static void nw_to_list(lv_event_t *e) { memzero(nw.pass, sizeof nw.pass); nw_open(); }
static void nw_phone(void) { nw_end(); net_ask_stop(); upd_open(true); }
static void nw_waits(const char *say, lv_event_cb_t back) { lv_obj_t *s = new_screen(); keep_awake = true; nw.wait = waits_line(s, say, &lv_font_montserrat_20, 300); lv_obj_center(nw.wait); add_back(s, back); show(s); }
static void nw_failed(const char *title, const char *why, lv_event_cb_t back) { nw_end(); screen_note(MOOD_CARE, title, why, back); }
static void screen_restart(lv_event_t *e);
static void nw_fault(void) {                                /* the radio itself didn't start: a restart is what helps, so that is right here */
    nw_end(); lv_obj_t *const s = new_screen(), *const c = body_with(s, BODY_MAIN, MOOD_CARE); headline(c, W_WIFI_WI_FI_DID_NOT_START, &lv_font_montserrat_24, 250); text(c, net_fault() ? net_fault() : W_WIFI_UNPLUG_PUCK_PLUG_AGAIN_TRY, &lv_font_montserrat_18, 250);
    round_main(s, W_UPDATE_RESTART, screen_restart, LV_EVENT_CLICKED); add_back(s, upd_home); show(s);
}
static void nw_named(void) { nw.open = false; nw_type_pass(); }
static void nw_type_name(void) { show(lv_obj_get_screen(type_page((keyboard){ .title = W_WIFI_YOUR_WI_FI, .hint = W_WIFI_ITS_NAME, .text = nw.name, .room = sizeof nw.name, .least = 1, .done = nw_named }, nw_to_list))); }
static void nw_type_pass(void) { show(lv_obj_get_screen(type_page((keyboard){ .title = nw.name, .hint = W_WIFI_ENTER_PASSWORD, .text = nw.pass, .room = 64, .least = nw.own ? 0 : 8, .hides = true, .word = W_WIFI_CONNECT, .done = nw_join }, nw_to_list))); }
static void nw_pick(lv_event_t *e) {
    const int i = nw.list ? carousel_at(nw.list) : -1; if (i < 0) return; nw_end(); memzero(nw.pass, sizeof nw.pass); nw.own = i == nw.n; if (i > nw.n) { nw_phone(); return; } if (nw.own) { nw.name[0] = 0; nw_type_name(); return; }
    snprintf(nw.name, sizeof nw.name, "%s", nw.seen[i].name); nw.open = nw.seen[i].open; if (nw.open || net_pass(nw.name, nw.pass, sizeof nw.pass)) nw_join(); else nw_type_pass();   /* one that it was let into before: with that password first */
}
static int line_under(lv_obj_t *l, int gap) { lv_obj_update_layout(l); return lv_obj_get_y(l) + lv_obj_get_height(l) + gap; }   /* where the next line of text begins under this one. The gaps are shared/styles.js lines: one place for every page */
static lv_obj_t *sign_only(lv_obj_t *s, int cx, int cy, int r, lv_event_cb_t tap, lv_event_cb_t draw) {   /* a sign alone: it acts at once, so it has a circle's room for the finger and no circle */
    lv_obj_t *const b = lv_obj_create(s); lv_obj_remove_style_all(b); lv_obj_set_size(b, 2 * r, 2 * r); lv_obj_set_pos(b, cx - r, cy - r); lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(b, tap, LV_EVENT_CLICKED, NULL); lv_obj_add_event_cb(b, draw, LV_EVENT_DRAW_MAIN, NULL); return b;
}
static lv_obj_t *under_circles(lv_obj_t *o) { lv_obj_move_to_index(o, 0); return o; }   /* it lies on the page itself: a circle that flies by passes over it, and there the touch is the circle's */
static void nw_sign(lv_event_t *e) { lv_obj_t *const o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); sign_draw(lv_event_get_layer(e), SIGN_AGAIN, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_JOIN_AGAIN_PX / 24, LIGHT, lv_obj_has_state(o, LV_STATE_PRESSED) ? LV_OPA_50 : LV_OPA_COVER); }
static lv_obj_t *long_wheel(lv_obj_t *s, int cx, lv_color_t ink, bool runs, bool soft) {   /* the long wheel of a list to pick from, one above another: the Wi-Fi names, the words of a letter. One size and one place for all (shared/styles.js join). soft: with others beside it, blurred toward the sides of the glass */
    static const float side[2] = STY_TYPING_LIST_SOFT;
    return carousel_make(s, cx, LCD_R + (int)lrintf(STY_JOIN_Y * LCD_R), &(carousel){ .up = true, .high = (int)lrintf(STY_JOIN_HIGH * LCD_R), .step_deg = STY_JOIN_STEP, .beside = STY_JOIN_BESIDE, .mag = STY_JOIN_MAG, .runs = runs, .wide = (int)lrintf(STY_JOIN_WIDE * LCD_R), .soft = { soft ? side[0] : 0, soft ? side[1] : 0 }, .ink = ink, .lines = "" }, 0);
}
static void nw_list(void) {
    nw_end(); size_t o = 0; for (int i = 0; i < nw.n; i++) {   /* these letters are plain ones: another stands as a question mark */
        for (const char *q = nw.seen[i].name; *q && o < sizeof nw.shown - 80; q++) { if ((*q & 0xC0) == 0x80) continue; nw.shown[o++] = *q < 32 || *q > 126 ? '?' : *q; } nw.shown[o++] = '\n'; }
    snprintf(nw.shown + o, sizeof nw.shown - o, "%s\n%s", W_WIFI_ANOTHER_ONE, W_WIFI_ON_MY_PHONE);
    lv_obj_t *s = new_screen(); sheet_none(s); lv_obj_t *const h = headline(s, W_WIFI_CONNECT_TO, STY_JOIN_FONT, 240); lv_obj_remove_flag(h, EVEN_ROWS); lv_obj_align(h, LV_ALIGN_CENTER, 0, (int)lrintf(STY_JOIN_TITLE_Y * LCD_R));
    nw.list = long_wheel(s, LCD_R, LIGHT, true, false); carousel_fill(nw.list, nw.shown, 0); arc_turns(1, nw.list, aw_car, aw_car_to);
    round_pulls(sign_only(s, LCD_R + (int)lrintf(STY_JOIN_AGAIN_X * LCD_R), LCD_R + (int)lrintf(STY_JOIN_AGAIN_Y * LCD_R), (int)lrintf(STY_JOIN_AGAIN_R * LCD_R), nw_again, nw_sign));   /* the sign alone, at the right edge where the glass is widest, with a circle's room for the finger */
    low_next(s, W_COMMON_NEXT, nw_pick, nw_leave); show(s);
}
static void nw_tick(lv_timer_t *t) {
    if (film_runs() || net_asked() == NET_ASK_BUSY) return; const net_ask_state a = net_asked();
    if (a == NET_ASK_SEEN) { nw.n = net_ask_seen(nw.seen, 20); nw_list(); }
    else if (a == NET_ASK_JOINED) { nw_end(); memzero(nw.pass, sizeof nw.pass); net_is_on(); }
    else if (a == NET_ASK_WRONG) { nw_end(); nw_type_pass(); if (type_kb) keyboard_wrong(type_kb, W_WIFI_WRONG_PASSWORD); }   /* as a phone does: back at the password, which is still there, to add what was missing */
    else if (a == NET_ASK_NO_SUCH) nw_failed(nw.name, W_WIFI_NETWORK_NOT_REACH, nw.own ? nw_retype : nw_to_list); else if (a == NET_ASK_NO_ANSWER) nw_failed(nw.name, W_WIFI_NETWORK_DID_NOT_ANSWER, nw.open ? nw_to_list : nw_retype);
    else if (a == NET_ASK_FAULT) nw_fault();
}
static void nw_join(void) { static char say[64]; nw_end(); snprintf(say, sizeof say, W_WIFI_JOINING_NAME, nw.name); nw_waits(say, nw_leave); net_ask_join(nw.name, nw.open ? "" : nw.pass); nw.t = lv_timer_create(nw_tick, 200, NULL); }
static void nw_open(void) {
    nw_end(); if (line_waits(nw_open)) return;
    nw_waits(W_WIFI_LOOKING_WI_FI, nw_leave); net_ask_look(); nw.t = lv_timer_create(nw_tick, 200, NULL);
}
static void screen_net_new(lv_event_t *e) { nw_open(); }
#endif
/* A new version, on one page, whoever or whatever found it: a press on Check now, he himself, at a start, in use or in the dark. It downloads at once, which is checked before it is said to be there, and then counts down, installs and starts again.
   Without Auto update, or where an open wallet would close, it has Install and Not now in place of the countdown. (The small one can't keep a download, so it asks before.)
   Back, the bottom arc, asks what is to happen: go on, not now, or pass this version over for good. The countdown waits meanwhile, the download goes on */
#define LAST_S (newer()->held ? 3 : nv.itself ? SET_DEF_UPD_COUNT : 10)   /* held: nothing to call off any more, only so that it can be read; itself: he may be far from it */
enum { NV_OFFER, NV_LOAD, NV_LAST, NV_GO, NV_SPEECH };       /* SPEECH: the same page while the speech test's files come */
#if SPEAKS
static void speech_back(lv_event_t *e); static bool speech_over(void);
#else
static bool speech_packed(void) { return false; }
#endif
static uint32_t upd_hand;                                   /* when a finger was last on the glass, 0: none since a version was last offered by itself */
#define UPD_HERE_MS 20000                                   /* no touch for longer: nobody is there any more */
#define NV_NOW_R 42                                        /* Update now, px */
static struct { lv_obj_t *s, *ring, *title, *ver, *when, *what, *num, *got, *size, *time, *hint, *yes, *no, *now, *auto_, *mark; lv_timer_t *t; uint32_t valid_t; int page, shown; bool over, alone, itself, full; float left, pace, slow, even; uint32_t last, pace_t, from_t, even_t; int even_from, pace_got, from_got, pace_n, step, says_b, pace_k, seen; bool coded, due, starts; uint32_t seen_t; char known[16]; lv_event_cb_t back; } nv;   /* due: the download waits for the look that goes on just now; itself: nobody asked for it; alone: and nobody has touched it yet; full: it woke the screen, and has all of its light until then, so that it is seen; left: seconds of the countdown; pace: bytes a second, evened out, slow: over about ten seconds; even: how far the page says it is, from even_from at even_t on; from: when and where the download was first seen; step: the time that is said to be left, 1 to LEFT_N steps of LEFT_S seconds, then minutes, 0 while it isn't known */
static void nv_open(void); static void nv_no(const char *msg); static void upd_failed(void);
#define NV_CRAWLS 20000                                     /* bytes a second: under it the page shows the numbers */
static void nv_gone(lv_event_t *e) { if (lv_event_get_target(e) != nv.s) return; if (nv.t) lv_timer_delete(nv.t); nv.t = NULL; nv.s = nv.ring = nv.title = nv.ver = nv.when = nv.what = nv.num = nv.got = nv.size = nv.time = nv.hint = nv.yes = nv.no = nv.now = nv.auto_ = nv.mark = NULL; }
static void nv_takes(void) { nv.due = false; if (newer()->state == NEWER_READY || upd_needs_pin()) return; ui_spare(); nv.due = !newer_start(NEWER_TAKE) && newer_busy(); }   /* the pictures kept ready give their memory back first: the file comes through all of it that is free */
static void nv_says(lv_obj_t *l, const char *t) { if (strcmp(lv_label_get_text(l), t)) lv_label_set_text(l, t); }
static void nv_does(const char *t, bool waits) { if (!strcmp(lv_label_get_text(lv_obj_get_child(nv.what, 0)), t) && !lv_obj_get_user_data(nv.what) == waits) return; waits_over(nv.what, !waits); waits_says(nv.what, t, 300); lv_obj_align(nv.what, LV_ALIGN_CENTER, 0, (int)lrintf(STY_UPDATE_WHAT_Y * STY_GLASS)); }   /* what goes on: with dots while it does, without them once it is done */
static int when_says(char *b, size_t n, const struct tm *t);
static void nv_version(void) { const char *v = newer()->version; char b[40]; if (!*v) v = nv.known; if (*v) { snprintf(b, sizeof b, "%s %s", MENU_UPD_VERSION, v); nv_says(nv.ver, b); } const int64_t at = newer_when(); if (at) { struct tm t; clock_shows(at, &t); when_says(b, sizeof b, &t); nv_says(nv.when, b); } }   /* known: from the look, as the download asks again */
/* How long it still takes, as a Mac says it of a file it copies: from a slow average, in steps of five seconds, from a minute on in whole minutes, once five seconds or a twentieth of it have gone by. It counts down calmly,
   and goes up only when the line really got slower: by more than eleven seconds, or by more than a whole minute */
#define LEFT_S 5                                            /* one step, in seconds */
#define LEFT_N (60 / LEFT_S - 1)                           /* so many steps stay under a minute */
static void nv_time(int got, int total, char *out, int cap) {
    const uint32_t now = lv_tick_get(); if (!nv.from_t || got < nv.from_got) { nv.from_t = now | 1; nv.from_got = got; nv.step = 0; }
    if (nv.slow > 500 && (now - nv.from_t >= 5000 || got >= total / 20)) { const float s = (float)(total - got) / nv.slow, at = s < 60 ? s / LEFT_S : LEFT_N + s / 60; const bool few = nv.step <= LEFT_N;
        if (!nv.step || at < nv.step - .7f || s > (few ? LEFT_S * nv.step + 11 : 60 * (nv.step - LEFT_N) + 66)) nv.step = LV_CLAMP(1, (int)lrintf(at), 99); }
    char t[32]; if (nv.step > LEFT_N) snprintf(t, sizeof t, "%d" NB "%s", nv.step - LEFT_N, nv.step > LEFT_N + 1 ? MENU_UPD_MINUTES : MENU_UPD_MINUTE); else snprintf(t, sizeof t, "%d" NB "%s", LEFT_S * nv.step, MENU_UPD_SECONDS); if (nv.step) snprintf(out, cap, MENU_UPD_TIME_LEFT, t); else out[0] = 0;
}
static void nv_size(int got, int total) {                  /* two lines: how much of it is here and how fast it comes, and under it how long the rest takes, which is empty until that is known. The first is two labels with the seam in one place, so that nothing moves as the digits change */
    if (total <= 0) { nv.pace = 0; nv.pace_t = 0; nv_says(nv.got, ""); nv_says(nv.size, ""); nv_says(nv.time, ""); return; }
    char b[48]; const int g = got / 100000, all = (total + 50000) / 100000; snprintf(b, sizeof b, "%d.%d", LV_MIN(g, all) / 10, LV_MIN(g, all) % 10); nv_says(nv.got, b);
    int n = snprintf(b, sizeof b, " %s %d.%d %s", MENU_UPD_OF, all / 10, all % 10, MENU_UPD_MB); const int end = n; if (nv.pace_n) b[n] = ' ', snprintf(b + n + 1, sizeof b - n - 1, nv.says_b < 1000 ? MENU_UPD_SPEED_B : MENU_UPD_SPEED_KB, nv.says_b < 1000 ? nv.says_b : (nv.says_b + 500) / 1000); nv_says(nv.size, b);   /* under 1 KB a second in bytes, 0 too: then nothing comes */
    b[end] = ' '; snprintf(b + end + 1, sizeof b - end - 1, MENU_UPD_SPEED_KB, 100); const lv_font_t *const f = &lv_font_montserrat_18; const int a = text_w("0.0", f), rest = text_w(b, f), x = LCD_R + (a - rest) / 2, y = lv_obj_get_style_y(nv.got, 0);
    lv_obj_set_width(nv.got, a + 8); lv_obj_set_style_text_align(nv.got, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_align(nv.got, LV_ALIGN_RIGHT_MID, x - 2 * LCD_R, y); lv_obj_set_width(nv.size, rest + 24); lv_obj_set_style_text_align(nv.size, LV_TEXT_ALIGN_LEFT, 0); lv_obj_align(nv.size, LV_ALIGN_LEFT_MID, x, y);
    nv_time(got, total, b, sizeof b); nv_says(nv.time, b);
}
static void nv_pace(int got) {                              /* how fast it comes, said anew once a second */
    const uint32_t now = lv_tick_get(); if (!nv.pace_t || got < nv.pace_got) { nv.pace_t = now | 1; nv.pace_got = got; return; } const uint32_t ms = now - nv.pace_t; if (ms < 1000) return;
    const float v = 1000.0f * (float)(got - nv.pace_got) / (float)ms; nv.pace = nv.pace_n ? .75f * nv.pace + .25f * v : v; nv.pace_n = LV_MIN(nv.pace_n + 1, 10); nv.slow += (v - nv.slow) / nv.pace_n; nv.pace_t = now | 1; nv.pace_got = got; if (nv.pace_n == 1 || !(++nv.pace_k % 3)) nv.says_b = (int)nv.pace;
    if (nv.hint && nv.page == NV_LOAD && !newer()->held && nv.pace_n >= 6) { if (nv.says_b < NV_CRAWLS) { char c[48]; newer_code(c, sizeof c, 0); nv_says(nv.hint, c); nv.coded = true; } else if (nv.coded) { nv_says(nv.hint, MENU_UPD_SWIPE); nv.coded = false; } }   /* a file that crawls shows the same numbers a failed one does, in place of the hint */   /* over the last few seconds, and said anew every third: a file comes in bursts, with the flash written in between */
}
static void nv_held(void) {                                /* the old one is gone, so there is no way back from here: no arc, and what matters now in its place */
    if (!newer()->held || !nv.hint) return; nv_says(nv.hint, MENU_UPD_PLUGGED); if (arc.bar && arc.scr == nv.s) { lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN); arc.shut = true; }
}
static void nv_off(lv_obj_t **o) { if (*o) { lv_obj_add_flag(*o, LV_OBJ_FLAG_HIDDEN); lv_obj_delete_async(*o); *o = NULL; } }
static void nv_yes(lv_event_t *e); static void nv_not(lv_event_t *e); static void nv_now(lv_event_t *e);
static void nv_touched(void);
static void nv_auto(lv_event_t *e) { click_play(); nv_touched(); upd_said(true, !upd_auto_on()); if (nv.auto_) sign_again(nv.auto_, set_caps != 0); }
static void nv_round(lv_obj_t *b) { shade_tree(b); round_pulls(b); }
static void nv_rounds(int page) {                          /* its circles fall in at the bottom, as on every page: Install beside Not now, or Update now alone. What stands over them makes room */
    const bool offer = page == NV_OFFER, now = page == NV_LAST && !newer()->held; if (!offer) { nv_off(&nv.yes); nv_off(&nv.no); nv_off(&nv.auto_); } if (!now) nv_off(&nv.now);
    if (offer && !nv.yes) { const bool asks = !upd_auto_on() && !upd_would_lose(); const int more = asks ? 0 : 7; round_two(nv.no = button(nv.s, MENU_UPD_CANCEL, nv_not, LV_EVENT_CLICKED, true), false, true, more); round_two(nv.yes = button(nv.s, MENU_UPD_INSTALL, nv_yes, LV_EVENT_CLICKED, false), true, false, more); nv_round(nv.no); nv_round(nv.yes);
        if (asks) { const sign_what w = { .label = MENU_UPD_ITSELF, .caps = set_caps != 0, .on = upd_auto_on }; nv.auto_ = sign_make(nv.s, &w, LCD_R, LCD_R + STY_OFFER_AUTO_Y * LCD_R, LIGHT, NAVY); lv_obj_add_event_cb(nv.auto_, nv_auto, LV_EVENT_CLICKED, NULL); } }   /* why it asks: the same switch as in Software update, for the next ones */
    if (now && !nv.now) { nv.now = round_of(nv.s, MENU_UPD_NOW, nv_now, LV_EVENT_CLICKED, NV_NOW_R); round_falls(nv.now, 0, 60); nv_round(nv.now); }
    lv_obj_align(nv.hint, LV_ALIGN_CENTER, 0, (int)lrintf((offer ? STY_UPDATE_CLOSES_Y : now ? STY_UPDATE_SWIPE_LOW_Y : STY_UPDATE_SWIPE_Y) * STY_GLASS));
}
static bool nv_steps(int k);
static void nv_at(int page) {
    if (page == NV_SPEECH) { nv_says(nv.title, ""); nv_does(speech_packed() ? "" : MENU_UPD_LOADING, !speech_packed()); nv_says(nv.hint, speech_packed() ? "" : MENU_UPD_SWIPE); nv_size(0, 0); return; }
    nv_size(0, 0); if (page != nv.page) { nv.from_t = 0; nv.pace_n = nv.step = 0; nv.slow = 0; nv.page = page; nv.left = LAST_S; if (page == NV_LOAD) nv_takes(); } nv.shown = -1; nv_steps(0); const bool offer = page == NV_OFFER;
    nv_says(nv.title, newer()->state == NEWER_READY ? MENU_UPD_LOADED : MENU_UPD_OFFER); char to[64]; snprintf(to, sizeof to, MENU_UPD_INSTALLS, *newer()->version ? newer()->version : nv.known); nv_does(page == NV_LAST ? to : MENU_UPD_LOADING, page != NV_LAST); nv_says(nv.hint, !offer ? MENU_UPD_SWIPE : upd_would_lose() ? MENU_UPD_CLOSES : ""); nv_held();
    lv_obj_t *const both[] = { nv.what, nv.num, nv.ring }; for (int i = 0; i < 3; i++) lv_obj_update_flag(both[i], LV_OBJ_FLAG_HIDDEN, offer); nv_rounds(page);
}
static void nv_touched(void) { nv.alone = false; if (nv.full) { nv.full = false; display_backlight(setting_brightness()); } }
static void nv_typed(void) { upd_yes = true; nv.page = newer()->state == NEWER_READY ? NV_LAST : NV_LOAD; nv.left = .05f; nv_takes(); nv_open(); }   /* the PIN was right: it goes on to the end */
static void nv_keep(lv_event_t *e);
static void nv_pin(void) { nv.page = NV_OFFER; upd_pin(nv_typed, nv_keep); }
static void nv_yes(lv_event_t *e) { if (nv.over || nv.page != NV_OFFER) return; click_play(); nv_touched(); if (upd_needs_pin()) { nv_pin(); return; } const bool here = newer()->state == NEWER_READY; nv_at(here ? NV_LAST : NV_LOAD); if (here) nv.left = 0.05f; }
static void nv_now(lv_event_t *e) { if (nv.over || nv.page != NV_LAST || newer()->held) return; click_play(); nv_touched(); nv.left = 0.05f; }   /* no need to wait for the rest of the countdown */
static void upd_put_off(void);
static void nv_leaves(void) { nv_touched(); upd_forget(); newer_stop(); nv.over = true; upd_put_off(); nv.back(NULL); }   /* and the Wi-Fi goes off; one that is here already stays ready */
static void nv_not(lv_event_t *e) { if (nv.over || nv.page != NV_OFFER) return; click_play(); nv_leaves(); }
static void nv_keep(lv_event_t *e) { nv_open(); }
static void nv_ask(lv_event_t *e); static lv_obj_t *nv_line(const char *t, const lv_font_t *f, float y);
static void nv_stays(void) { lv_indev_enable(NULL, true); nv.over = true; nv_no(newer()->msg[0] ? newer()->msg : W_UPDATE_JONEMO_COULD_NOT_CHANGE_OVER); }
static void upd_mark(const char *v, int64_t at) { setting_save_int("upd_at", (int)at); setting_save_int("upd_at_v", (int)release_number(v)); }   /* when the device changed over to that version */
static void nv_tick(lv_timer_t *t); static void nv_shows(void) { nv_tick(NULL); lv_refr_now(NULL); }
static void nv_goes(void) {                                /* the swap, and then Restarting. No way back from here */
    if (upd_needs_pin()) { nv_pin(); return; }
    upd_mark(nv.known, clock_utc()); lv_indev_enable(NULL, false); nv.page = NV_GO; nv.left = 0; nv.starts = false; lv_obj_add_flag(nv.hint, LV_OBJ_FLAG_HIDDEN); nv_off(&nv.now); if (arc.bar && arc.scr == nv.s) lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN);
    nv_steps(NEWER_SWAPS); lv_refr_now(NULL); newer_shows(nv_shows); if (!newer_switch()) nv_stays();   /* on the glass before it begins */
}
static void nv_starts(void) {
    nv_stands(NEWER_RESTARTS); if (nv.starts) return; nv.starts = true; lv_obj_t *const off[] = { nv.what, nv.num, nv.ring, nv.mark, nv.got, nv.size, nv.time }; for (int i = 0; i < 7; i++) lv_obj_add_flag(off[i], LV_OBJ_FLAG_HIDDEN);
    lv_obj_align(waits_line(nv.s, MENU_UPD_RESTARTS, &lv_font_montserrat_28, 300), LV_ALIGN_CENTER, 0, (int)lrintf(6 * STY_GLASS));
}
static void nv_lit(int at) {                       /* from the start of a download to the restart the light stays on, and he doesn't start his show; not when nothing has come for a minute, or the screen would be lit all night */
    if (at != nv.seen || !nv.seen_t) { nv.seen = at; nv.seen_t = lv_tick_get() | 1; } if (nv.page != NV_OFFER && lv_tick_elaps(nv.seen_t) < 60000) lv_display_trigger_activity(NULL);
}
/* The speech files, and a new version where there isn't room for all of it, come half a megabyte at a time, and nothing comes while that is written; what is written goes on 64 KB at a time. So what the page says goes on at the average pace there was, a bit faster or slower by how far it is off from what is really done: never back,
   and it waits when nothing more is done */
#define EVEN_BY (256 * 1024.0f)
static int nv_even(int got, int total) {
    const uint32_t now = lv_tick_get(); static uint32_t was; const float dt = LV_MIN(.5f, (now - was) / 1000.0f), done = newer_done(got); was = now; if (total <= 0) { nv.even_t = 0; return got; }
    if (!nv.even_t || got + 2 * EVEN_BY < nv.even) { nv.even_t = now | 1; nv.even = nv.even_from = (int)done; } const float s = LV_MAX(1.0f, (now - nv.even_t) / 1000.0f), pace = (done - nv.even_from) / s;
    nv.even = LV_MIN((float)total, nv.even + pace * dt * LV_CLAMP(0.0f, 1 + (done - nv.even) / EVEN_BY, 3.0f)); return (int)nv.even;
}
static void nv_part(int got, int total) { char b[12]; got = nv_even(got, total); const float part = total ? (float)got / total : 0; lv_arc_set_value(nv.ring, (int)(1000 * part)); snprintf(b, sizeof b, "%d%%", (int)(100 * part)); nv_says(nv.num, b); if (total) nv_pace(got); nv_size(got, total); }   /* the ring round the screen, the per cent, how much, how fast and how long still */
/* The steps that have no per cent, the signature's check, the copy's check and the swap: a check mark that is not lit yet in the middle, and once the step has come out well that pops in, as every check mark does */
static void nv_mark(lv_event_t *e) {
    lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); const float go = !nv.valid_t ? 0 : LV_MIN(1.0f, lv_tick_elaps(nv.valid_t) / (float)STY_CHECK_MS); mark_draw(lv_event_get_layer(e), (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_UPDATE_MARK * STY_GLASS, go <= 0 || go >= 1 ? go : 1 + go, LIGHT, 255);
}
static bool nv_steps(int k) {                               /* k: a newer_step. Answers whether one is on */
    lv_obj_update_flag(nv.num, LV_OBJ_FLAG_HIDDEN, k); lv_obj_update_flag(nv.mark, LV_OBJ_FLAG_HIDDEN, !k); if (!k) { nv.valid_t = 0; return false; }
    nv_stands(k); nv_size(0, 0); lv_arc_set_value(nv.ring, 1000); nv_does(upd_step(k), k % 2); if (k % 2) { if (nv.valid_t) lv_obj_invalidate(nv.mark); nv.valid_t = 0; } else { if (!nv.valid_t) { nv.valid_t = LV_MAX(lv_tick_get(), 1); click_play(); } if (lv_tick_elaps(nv.valid_t) < STY_CHECK_MS + 200) lv_obj_invalidate(nv.mark); } return true;
}
static void nv_tick(lv_timer_t *t) {
    const float dt = lv_tick_elaps(nv.last) / 1000.0f; nv.last = lv_tick_get(); if (nv.over || film_runs() || lv_screen_active() != nv.s) return;
#if SPEAKS
    if (nv.page == NV_SPEECH) { const speech_get *g = speech_now(); nv_lit(g->got); if (g->state == SPEECH_LOADS) nv_part(g->got, g->total); else nv.over = speech_over(); return; }
#endif
    const newer_t *n = newer(); nv_version(); nv_lit(n->got + n->put + n->state + n->step);
    if (nv.page == NV_OFFER && nv.alone && upd_needs_pin() && lv_display_get_inactive_time(NULL) > UPD_HERE_MS + 10000) { nv.over = true; nv.back(NULL); return; }   /* nobody is there for it: it comes again with the next touch */
    if (nv.page == NV_LOAD) {
        const bool busy = newer_busy(); if (nv.due) { if (!busy) nv_takes(); return; } if (n->state == NEWER_READY) { if (upd_yes) { nv_goes(); return; } nv_at(!UPDATER && (!upd_goes() || upd_would_lose()) ? NV_OFFER : NV_LAST); return; }
        if (!busy) { nv.over = true; if (n->state == NEWER_LATEST && !nv.alone) { char h[UPD_HAVE_ROOM + 4], b0[UPD_HAVE_ROOM]; snprintf(h, sizeof h, "%s.", upd_have(b0, NULL)); screen_note(MOOD_GOOD, W_UPDATE_ALL_UP_DATE, h, nv.back); } else nv_no(n->state != NEWER_SOON && n->msg[0] ? n->msg : W_UPDATE_NEW_VERSION_DID_NOT_COME); return; }
        const bool comes = n->state == NEWER_LOADING, writes = comes && n->writes; if (nv_steps(comes ? n->step : 0)) return; nv_does(writes ? MENU_UPD_WRITES : n->again && !n->got ? MENU_UPD_TRIES : comes && n->turns ? MENU_UPD_BOTH : MENU_UPD_LOADING, true); nv_part(!comes ? 0 : writes ? n->put : n->got, comes ? n->total : 0); nv_held(); return;   /* two steps, each from nothing to all */
    }
    if (nv.page == NV_GO) {                                 /* it swaps and restarts by itself: then the dots come one by one, go and come again, until the screen is dark */
        if (n->state == NEWER_FAILED) nv_stays(); else if (n->step == NEWER_RESTARTS) nv_starts(); else nv_steps(n->step); return;
    }
    if (nv.page != NV_LAST) return; nv.left -= dt; const int left = LV_MAX(0, (int)ceilf(nv.left)); lv_arc_set_value(nv.ring, (int)(1000 * LV_MAX(0.0f, nv.left / LAST_S)));
    if (left > 0) { if (left != nv.shown) { nv.shown = left; lv_label_set_text_fmt(nv.num, "%d", left); } return; }
    nv_goes();
}
static lv_obj_t *nv_line(const char *t, const lv_font_t *f, float y) { lv_obj_t *l = text(nv.s, t, f, 300); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(y * STY_GLASS)); lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE | EVEN_ROWS); return l; }
static void nv_open(void) {
    scr_bg = scr_ink = 0; lv_obj_t *s = new_screen(); keep_awake = true; nv.s = s;
    nv.ring = fill_ring(s, LCD_R, LCD_R, LCD_R - 7.5f, 7, 135, 270, QUIET); lv_arc_set_value(nv.ring, nv.page == NV_LAST ? (int)(1000 * nv.left / LAST_S) : 0);
    nv.title = nv_line(MENU_UPD_OFFER, &lv_font_montserrat_20, STY_UPDATE_TITLE_Y); nv.ver = nv_line("", &lv_font_montserrat_28, STY_UPDATE_VERSION_Y); nv.when = nv_line("", &lv_font_montserrat_18, STY_UPDATE_WHEN_Y); char had[UPD_HAVE_ROOM] = ""; if (nv.page != NV_SPEECH) { nv_version(); upd_have(had, NULL); } else snprintf(had, sizeof had, "%s", speech_packed() ? W_SPEECH_GETS_READY : W_SPEECH_GETTING_IT); nv_line(had, &lv_font_montserrat_18, STY_UPDATE_HAVE_Y);
    nv.what = waits_line(s, "", &lv_font_montserrat_18, 300); nv.num = nv_line("0%", &percent_48, STY_UPDATE_PART_Y); hv_place(s, HV_RIGHT, nv.num, "100%"); { lv_obj_t *const m = nv.mark = lv_obj_create(s); lv_obj_remove_style_all(m); const int w = (int)lrintf(STY_UPDATE_MARK * 1.6f * STY_GLASS); lv_obj_set_size(m, w, w); lv_obj_align(m, LV_ALIGN_CENTER, 0, (int)lrintf(STY_UPDATE_MARK_Y * STY_GLASS)); lv_obj_remove_flag(m, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_flag(m, LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(m, nv_mark, LV_EVENT_DRAW_MAIN, NULL); nv.valid_t = 0; } nv.got = nv_line("", &lv_font_montserrat_18, STY_UPDATE_GOT_Y); nv.size = nv_line("", &lv_font_montserrat_18, STY_UPDATE_GOT_Y); nv.time = nv_line("", &lv_font_montserrat_18, STY_UPDATE_LEFT_Y); nv.hint = nv_line("", &lv_font_montserrat_18, STY_UPDATE_SWIPE_Y); lv_obj_set_style_text_color(nv.hint, SOFT, 0); nv_at(nv.page);
    lv_obj_add_event_cb(s, nv_gone, LV_EVENT_DELETE, NULL);
#if SPEAKS
    if (nv.page == NV_SPEECH) add_back(s, speech_back); else
#endif
    add_back(s, nv_ask); nv_held(); nv.last = lv_tick_get(); nv.t = lv_timer_create(nv_tick, 50, NULL); show(s);
}
#if UPDATER
/* The main program is only half there, or doesn't start. There is no going back, so the page has the ways on: once more, another Wi-Fi, or a file from a phone */
static void held_again(lv_event_t *e) { esp_restart(); }
static void held_page(const char *msg) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CARE); headline(c, W_UPDATE_NOT_THERE_YET, &lv_font_montserrat_24, 240); text(c, msg, &lv_font_montserrat_18, 230); text(c, W_UPDATE_JONEMO_NEEDS_NEW_VERSION_START, &lv_font_montserrat_18, 230);
    round_choice(button(s, W_COMMON_WI_FI, screen_net_new, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_UPDATE_FILE, screen_update, LV_EVENT_CLICKED, false), true, false); add_back(s, held_again); show(s);
}
#endif
static void nv_no(const char *msg) {                       /* it didn't come; nobody asked, nobody is told */
#if UPDATER
    if (newer()->held) { held_page(msg); return; }
#endif
    upd_forget(); if (nv.itself) upd_failed(); if (nv.alone) { nv_touched(); nv.back(NULL); } else screen_note(MOOD_CARE, W_UPDATE_NOT_THIS_TIME, msg, nv.back);
}
static void nv_begin(lv_event_cb_t back, bool itself, bool loads) {
    strlcpy(nv.known, newer()->version, sizeof nv.known); nv.back = back; nv.over = false; nv.itself = nv.alone = itself; nv.due = false; upd_forget(); nv.page = loads && !upd_needs_pin() ? NV_LOAD : NV_OFFER; nv.left = LAST_S; nv.from_t = nv.seen_t = 0; nv.pace_n = nv.step = 0; nv.slow = 0; if (nv.page == NV_LOAD) nv_takes(); nv_open();
}
static void upd_offer(lv_event_cb_t back, bool goes) { if (!upd_waits(back)) nv_begin(back, false, goes || !UPDATER); }   /* a new version is there, and somebody asked; goes: it downloads at once */
static int look_soons;
static void look_tick(lv_timer_t *t) {
    static uint32_t since; const newer_t *n = newer(); char b[200], b0[UPD_HAVE_ROOM]; if (newer_busy() || hand_busy()) return;
    if (look_first) { if (film_runs()) return; look_first = false; if (n->state == NEWER_FOUND || n->state == NEWER_READY) upd_offer(first_go, true); else first_go(NULL); return; }   /* nothing new, or it can't be had now: the setup goes on */
    if (n->state == NEWER_SOON) {                           /* not signed yet: it says so, and looks again by itself */
        if (upd_shown != NEWER_SOON) { if (look_soons++ >= NEWER_AGAINS) { screen_note(MOOD_CARE, W_UPDATE_NOT_THIS_TIME, W_UPDATE_NEW_VERSION_ISNT_READY_YET, screen_upd); return; } upd_shown = NEWER_SOON; since = lv_tick_get(); snprintf(b, sizeof b, MENU_UPD_SOON, n->version); upd_says(b, MENU_UPD_AGAIN, -1); }
        else if (lv_tick_elaps(since) >= NEWER_AGAIN_MS) { upd_shown = -1; newer_start(NEWER_LOOK); }
        return;
    }
    if (n->state == NEWER_LATEST) { snprintf(b, sizeof b, "%s.", upd_have(b0, NULL)); screen_note(MOOD_GOOD, W_UPDATE_ALL_UP_DATE, b, screen_upd); }
    else if (n->state == NEWER_FOUND || n->state == NEWER_READY) upd_offer(screen_upd, upd_goes()); else if (n->state == NEWER_FAILED) screen_note(MOOD_CARE, W_UPDATE_NOT_THIS_TIME, n->msg, screen_upd);
}
static void look_stop(lv_event_t *e) { newer_stop(); if (look_first) { look_first = false; first_go(NULL); } else screen_upd(NULL); }
static void reset_open(lv_event_t *e); static bool kept_there(int k);
static void look_joins(lv_event_t *e) { net_wants = WANTS_NONE; screen_net_new(NULL); }
static void look_offline(void) {                            /* there are keys here that were never on a Wi-Fi: how a new version comes without that changing */
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_GOOD); headline(c, W_UPDATE_STAY_OFFLINE, &lv_font_montserrat_28, 240); text(c, W_UPDATE_STAY_OFFLINE_STEPS, &lv_font_montserrat_18, 270);
    round_choice(button(s, W_UPDATE_GO_ONLINE, look_joins, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_UPDATE_STAY_OFFLINE_RESET, reset_open, LV_EVENT_CLICKED, false), true, false); add_back(s, screen_upd); show(s);
}
static void screen_look(lv_event_t *e) { if (!net_known(NULL, 0)) { if (have_seed || kept_there(-1)) look_offline(); else look_joins(NULL); return; } upd_page(W_UPDATE_LOOKING_NEW_VERSION, look_stop, false); upd_shown = -1; look_soons = 0; upd_timer = lv_timer_create(look_tick, 200, NULL); newer_start(NEWER_LOOK); }
#endif
#if CONFIG_PUCK_AWAY
/* On the small puck all of that is in the updater, so this one only goes there */
static void upd_away(int what, lv_event_cb_t back) {
    if (upd_would_lose()) { upd_waits(back); return; } lv_refr_now(NULL); display_backlight(0); if (newer_away(what)) return;
    display_backlight(setting_brightness()); screen_note(MOOD_CARE, W_UPDATE_NOT_THIS_TIME, W_UPDATE_PUT_NEWEST_VERSION_OVER_CABLE, back);
}
static void upd_offer(lv_event_cb_t back, bool goes) { upd_away(goes ? AWAY_TAKE : AWAY_ASK, back); }
static void screen_update(lv_event_t *e) { upd_away(AWAY_FILE, screen_upd); }
static void screen_net_new(lv_event_t *e) { upd_away(AWAY_WIFI, screen_upd); }
static void screen_look(lv_event_t *e) { if (net_known(NULL, 0)) upd_away(AWAY_LOOK, screen_upd); else screen_net_new(NULL); }
#endif


static void screen_settings(lv_event_t *e);
static void screen_timing(lv_event_t *e);

static void screen_clock(lv_event_t *e);
/* ---------------- typing, on the one keyboard (main/keyboard.c) ---------------- */
/* A page where something is typed: k says what, the page's look comes from here. Leaving is the home bar, as everywhere */
static bool keys_move_on(void) { return setting_int("keys_move", SET_DEF_KEYS_MOVE) != 0; }
static bool guide_on(void); static lv_obj_t *type_kb; static void type_gone(lv_event_t *e) { if (lv_event_get_target(e) == type_kb) type_kb = NULL; }
static void type_slid(void) { setting_save_int("slid", 1); }
#if SPEAKS
static struct { keyboard k; lv_event_cb_t back; } on_page;       /* the page where something is typed now */
static struct { keyboard k; lv_event_cb_t back; bool words; int from, at; lv_obj_t *o; lv_timer_t *t; const char *note; } sa;   /* the page that words are spoken into: what it types, where its Back leads, where its caret is, and from where a word is picked; o: the keyboard that hears; note: what to say on the way back; words: those of a mnemonic, and nothing else, are listened for */
static void say_tap(void); static void say_back(lv_event_t *e);
#endif
static void type_go(lv_event_t *e) {
#if SPEAKS
    if (sa.o) { hear_enough(); return; }
#endif
    if (type_kb) keyboard_go(type_kb);
}
static void hv_drawn(lv_obj_t *o, lv_event_cb_t adds), hv_add(float x1, float y1, float x2, float y2), hv_ring(float x, float y, float r);   /* his eyes keep clear of what a page draws itself */
static void type_drawn(lv_event_t *e) { hv_add(0, LCD_R + STY_HOVER_TYPING, 2 * LCD_R, 2 * LCD_R); }
/* The circle at the foot pulled up over the keys: all of it is then for the finger, which moves the place of the next letter in every direction. Down again, the keys are back */
enum { TP_WAITS, TP_NOTHING, TP_SWIPES };
static bool pull_runs(void);                                /* a swipe has taken hold of the page: the way back, or a sheet */
static void kp_set(float up) {
    if (!lc.o || !type_kb) return; kp.up = up; const float r = mixf(STY_LOW_R * LCD_R, STY_TYPING_PAD_R * LCD_R / 180, up), top = LCD_R + STY_LOW_TOP * LCD_R - STY_TYPING_PAD_UP * LCD_R / 180 * up; const int R = (int)lrintf(r);
    lv_obj_set_size(lc.o, 2 * R, 2 * R); lv_obj_set_pos(lc.o, LCD_R - R, (int)lrintf(top)); lv_obj_set_style_text_opa(lc.l, (lv_opa_t)(255 * LV_CLAMP(0.0f, 1 - up / .6f, 1.0f)), 0); lv_obj_invalidate(lc.o);
    if (arc.bar && arc.scr == lv_obj_get_screen(lc.o)) { lv_obj_update_flag(arc.bar, LV_OBJ_FLAG_HIDDEN, up > 0); arc.shut = up > 0; } keyboard_pad(type_kb, up);   /* no way back while the space bar is held: a swipe up is the text's */
}
static void kp_goes(void *o, int32_t v) { kp_set(v / 1024.0f); }
static void kp_to(bool up) {
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, lc.o); lv_anim_set_exec_cb(&a, kp_goes); lv_anim_set_values(&a, (int32_t)lrintf(kp.up * 1024), up ? 1024 : 0); lv_anim_set_duration(&a, STY_TYPING_PAD_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_start(&a);
}
static void kp_touch(lv_event_t *e) {
    static const float fast[3] = STY_TYPING_PAD_FAST; const lv_event_code_t c = lv_event_get_code(e); lv_indev_t *const in = lv_indev_active(); if (!in || !type_kb) return; lv_point_t p; lv_indev_get_point(in, &p); const float S = LCD_R / 180.0f;
    if (c == LV_EVENT_PRESSED) { kp.was = kp.up > 0 || kp.pads; kp.p0 = kp.p = p; kp.t = lv_tick_get(); kp.does = kp.can && kp.pads && !kp.up ? TP_WAITS : TP_NOTHING; if (kp.was) lv_obj_remove_state(lc.o, LV_STATE_PRESSED); return; }   /* where the area has a word on it, it is a button and nothing else */
    if (kp.does == TP_NOTHING) return; const uint32_t ms = lv_tick_elaps(kp.t);
    if (c == LV_EVENT_PRESSING) {
        if (kp.does == TP_WAITS) {
            if (hypotf(p.x - kp.p0.x, p.y - kp.p0.y) < STY_TYPING_PAD_FROM * S) return; if (on_the_bar(kp.p0) || pull_runs()) { kp.does = TP_NOTHING; return; }   /* from the very foot it is the way back */
            kp.does = TP_SWIPES; kp.p0 = kp.p = p; kp.t = lv_tick_get(); keyboard_swipe_from(type_kb); if (!setting_int("slid", 0)) type_slid(); return;
        }
        if (!ms) return; lv_display_trigger_activity(NULL); const float mx = (p.x - kp.p.x) / S, my = (p.y - kp.p.y) / S; kp.p = p; kp.t = lv_tick_get();
        const float now = hypotf(mx, my) * 1000 / ms, much = 1 + (fast[2] - 1) * LV_CLAMP(0.0f, (now - fast[0]) / (fast[1] - fast[0]), 1.0f); keyboard_swipe(type_kb, mx * much, my * LV_MIN(much, 1.4f)); return;   /* a quick finger goes further */
    }
    kp.does = TP_NOTHING;
}
static void kp_signs(lv_layer_t *l, float y, float dx, float dy, float z, float wide, lv_color_t ink, lv_opa_t opa) {   /* the four ways the finger can go, round a middle at y */
    lv_draw_line_dsc_t q; lv_draw_line_dsc_init(&q); q.color = ink; q.opa = opa; q.width = (int)lrintf(wide); q.round_start = q.round_end = 1;
    for (int i = 0; i < 4; i++) { const int ux = i == 0 ? 1 : i == 1 ? -1 : 0, uy = i == 2 ? 1 : i == 3 ? -1 : 0; const float x = LCD_R + ux * dx, Y = y + uy * dy; for (int s = -1; s <= 1; s += 2) { q.p1.x = x + ux * z * .5f; q.p1.y = Y + uy * z * .5f; q.p2.x = x - ux * z * .5f + s * uy * z; q.p2.y = Y - uy * z * .5f + s * ux * z; lv_draw_line(l, &q); } }
}
static void kp_draw(lv_event_t *e) {                        /* up over the keys, for as long as the space bar is held, it is a pad and nothing else: it shows where the finger can go. A pad that is there all the time shows the same ways at rest, smaller */
    static const float at[3] = STY_TYPING_PAD_SIGNS, is[3] = STY_TYPING_PAD_SIGN, rest[5] = STY_TYPING_PAD_REST; lv_layer_t *const l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(lc.o, &a); const float S = LCD_R / 180.0f, on = (kp.up - .4f) / .6f, low = 1 - kp.up / .4f; const lv_color_t ink = lv_obj_get_style_text_color(lc.l, 0);
    if (kp.pads && low > 0) kp_signs(l, a.y1 + rest[2] * S, rest[0] * S, rest[1] * S, rest[3] * S, is[1] * S * .8f, ink, (lv_opa_t)(255 * low * is[2] * (kp.can ? 1 : rest[4])));
    if (kp.can && on > 0) kp_signs(l, a.y1 + at[2] * S, at[0] * S, at[1] * S, is[0] * S, is[1] * S, ink, (lv_opa_t)(255 * on * is[2]));
}
static void kp_can(bool on) { if (!lc.o || kp.can == on) return; kp.can = on; lv_obj_invalidate(lc.o); }
static void kp_held(bool on) { if (lc.o && kp.can) kp_to(on); }
static lv_obj_t *type_page(keyboard k, lv_event_cb_t back) {
    k.keyed = k.plain && !k.fits;                            /* a large text: the area at the foot is its pad, and the page's word is a key */
#if SPEAKS
    if (back == say_back) k.keyed = false;                   /* while it is spoken the keys are away, and the area ends it */
#endif
    lv_obj_t *s = new_screen(); page_ground(s, true); sheet_none(s); k.moves = keys_move_on(); k.ink = LIGHT; k.paper = NAVY; if (!k.ready) k.ready = k.keyed ? NULL : low_ready; k.pulls = k.fits ? NULL : kp_can; k.holds = k.fits ? NULL : kp_held; if (!setting_int("slid", 0)) { k.slid = type_slid; if (guide_on() && k.keyed) k.tip = W_TYPING_PAD_TO_MOVE; }   /* the tip only where a text is large enough to move about in */
    low_circle(s, k.keyed ? "" : k.word ? k.word : W_COMMON_NEXT, type_go); kp.pads = k.keyed; if (!k.fits) { static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(lc.o, kp_touch, when[i], NULL); lv_obj_add_event_cb(lc.o, kp_draw, LV_EVENT_DRAW_MAIN, NULL); }
#if SPEAKS
    if (board_has(HAS_MIC) && !net_mine()) { k.speak = say_tap; if (k.plain) k.hint = W_SPEECH_TYPE_OR_SPEAK; } if (back != say_back) { on_page.k = k; on_page.back = back; }   /* net_mine: the Wi-Fi is being set up for just that */
#endif
    lv_obj_t *const o = type_kb = keyboard_make(s, &k); if (o) { lv_obj_add_event_cb(o, type_gone, LV_EVENT_DELETE, NULL); hv_drawn(o, type_drawn); } lv_obj_move_to_index(o, 0); add_back(s, back); if (arc.bar) lv_obj_set_style_text_color(arc.bar, NAVY, 0); return o;
}
#if SPEAKS
/* ---------- spoken in place of typed ----------
   Wherever something is typed a microphone stands beside it. Tapped, it opens a page with the same text on the same keyboard, whose keys are away: the words come while they are spoken (hear.c), paler as long as they may still change.
   Done, or a minute of quiet, leads back, with the caret behind the last word; a swipe up does so at once, with what stands there. For a mnemonic only its 2,048 words are listened for, it ends by itself with the last one, and all of them are shown to compare before anything opens */
static const char SAY_FULL[] = "";                           /* a note: the text has no more room */
static void say_words(const char *note); static bool say_count(void); static const char *tw_title(void);
static void say_page(void) { if (sa.words) { const char *const n = sa.note; sa.note = NULL; say_words(n); return; } lv_obj_t *const o = type_page(sa.k, sa.back); if (!o) return; keyboard_pick(o, sa.from, sa.at); if (sa.note) keyboard_says(o, sa.note == SAY_FULL ? NULL : sa.note); sa.note = NULL; show(lv_obj_get_screen(o)); }
static void say_clears(lv_timer_t *t) { const hear_state s = hear_now(); if (s == HEAR_LISTENS || s == HEAR_ENDS) return; if (!sa.o) hear_close(); lv_timer_delete(t); }   /* its memory comes back once its tasks are gone */
static void say_drops(void) { hear_drop(); lv_timer_create(say_clears, 50, NULL); }
static void say_ends(void) { lv_timer_delete(sa.t); sa.t = NULL; sa.o = NULL; say_drops(); }
static void say_gone(lv_event_t *e) { if (lv_event_get_target(e) == sa.o) say_ends(); }
static bool say_take(bool all) {                             /* all: what isn't sure counts too. false: no more room */
    static EXT_RAM_BSS_ATTR char sure[600], tail[KEYBOARD_TAIL], last[KEYBOARD_TAIL]; bool room = true;
    while (room && hear_take(sure, sizeof sure, tail, sizeof tail)) { room = keyboard_heard(sa.o, sure, tail); strcpy(last, tail); if (!sure[0]) break; }
    for (hear_word w; hear_alike(&w);) { if (sa.k.alike) alike_add(&w); memzero(&w, sizeof w); }
    if (all) { if (room && last[0]) room = keyboard_heard(sa.o, last, ""); memzero(last, sizeof last); } memzero(sure, sizeof sure); memzero(tail, sizeof tail); return room;
}
static void say_over(const char *note) { say_take(true); if (!note && sa.k.alike && alike_any() && setting_int("alike_said", 0) < 2) { setting_save_int("alike_said", setting_int("alike_said", 0) + 1); note = W_SPEECH_TAP_WORD; } sa.at = keyboard_where(sa.o); sa.from = keyboard_from(sa.o); sa.note = note; say_ends(); say_page(); }   /* back to the keys */
static void say_back(lv_event_t *e) { if (sa.o) say_over(NULL); }
static void say_tick(lv_timer_t *t) {
    if (!sa.o || film_runs()) return; const bool room = say_take(false); const hear_state s = hear_now(); if (sa.words && say_count()) { say_over(NULL); return; } if (!room) { say_over(SAY_FULL); return; } if (s == HEAR_LISTENS) { lv_display_trigger_activity(NULL); return; }
    if (s == HEAR_ENDS) { keyboard_hears(sa.o, W_WIFI_ONE_MOMENT); low_ready(false); return; } say_over(s == HEAR_NO_MIC ? W_LISTEN_NO_MICROPHONE : keyboard_where(sa.o) == sa.at && keyboard_from(sa.o) == sa.from ? W_SPEECH_NOTHING_HEARD : NULL);
}
static void say_starts(void) {
    keyboard k = sa.k; k.word = W_SPEECH_DONE; k.hides = false; lv_obj_t *o = NULL; if (newer_online()) newer_stop(); ui_spare(); hear_single(setting_int("hear_one", 0) == (int)release_number(PUCK_VERSION)); if (!hear_start(setting_mic() ? setting_mic() : 1, sa.words ? BIP39_WORDLIST_ENGLISH : NULL, BIP39_WORD_COUNT)) sa.note = hear_now() == HEAR_NO_MIC ? W_LISTEN_NO_MICROPHONE : W_COMMON_NOT_ENOUGH_MEMORY;
    else if (!(o = type_page(k, say_back))) { say_drops(); return; } else { keyboard_pick(o, sa.from, sa.at); if (!keyboard_hears(o, sa.words ? tw_title() : W_SPEECH_LISTENING)) { say_drops(); sa.note = W_COMMON_NOT_ENOUGH_MEMORY; } } if (sa.note) { say_page(); return; }
    sa.o = o; sa.t = lv_timer_create(say_tick, 50, NULL); lv_obj_add_event_cb(o, say_gone, LV_EVENT_DELETE, NULL); lv_obj_t *const s = lv_obj_get_screen(o); keep_awake = true; low_ready(true); live_wave(s, LIGHT, hear_string, STY_TYPING_HEAR_WAVE_W, STY_TYPING_HEAR_WAVE_Y, STY_TYPING_HEAR_WAVE_H); lv_timer_set_period(lw.t, 60); show(s);   /* half as often as elsewhere: reading the words needs the time */
}
/* The files it needs (speech_get.h): looked at once in every version, and got over the Wi-Fi at home the first time */
static struct { lv_obj_t *s; bool came; } sg;
static void speech_shows(void);
static void speech_back(lv_event_t *e) { if (speech_now()->state == SPEECH_LOADS) newer_stop(); say_page(); }
static void speech_loads(lv_event_t *e); static void speech_offer(void);
static bool speech_over(void) {                             /* it stopped being busy: what came of it. False: not yet */
    const speech_get *const g = speech_now(); if (g->state == SPEECH_LOOKS || g->state == SPEECH_LOADS) return false; if (g->state == SPEECH_FAILED) screen_note(MOOD_CARE, W_COMMON_WI_FI, g->msg, speech_back);
    else if (g->state != SPEECH_THERE) { if (!speech_packed() || newer()->state == NEWER_READY) speech_offer(); else if (newer_online()) { newer_stop(); return false; } else speech_loads(NULL); }
    else if (sg.came) { sa.note = W_SPEECH_TAP_MIC; say_page(); } else say_starts(); return true;
}
static void speech_tick(lv_timer_t *t) { if (film_runs() || lv_screen_active() != sg.s) return; if (speech_now()->state == SPEECH_LOADS) speech_shows(); else speech_over(); }
static lv_obj_t *speech_line_at(const char *t, const lv_font_t *f, int y, int wide) { lv_obj_t *l = text(sg.s, t, f, wide); lv_obj_align(l, LV_ALIGN_CENTER, 0, y); lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE); return l; }
static void speech_page(void) { sg.s = new_screen(); page_ground(sg.s, true); sheet_none(sg.s); }
static void speech_waits(void) { speech_page(); keep_awake = true; lv_obj_center(waits_line(sg.s, W_WIFI_ONE_MOMENT, &lv_font_montserrat_20, 300)); add_back(sg.s, speech_back); upd_timer = lv_timer_create(speech_tick, 50, NULL); show(sg.s); }
static void speech_loads(lv_event_t *e) {
    const bool packed = speech_packed(); if (!packed && !net_known(NULL, 0) && sa.back == nw_to_list) { sa.note = W_SPEECH_NEEDS_WI_FI; say_page(); return; }
    if (!packed && !net_known(NULL, 0)) { net_then = speech_offer; screen_net_new(NULL); return; } if (newer()->state == NEWER_READY) { screen_note(MOOD_CALM, W_COMMON_WI_FI, W_SPEECH_VERSION_WAITS, speech_back); return; }
    if (!speech_load()) { newer_stop(); screen_note(MOOD_CALM, W_WIFI_ONE_MOMENT, W_WIFI_PUCK_WI_FI_RIGHT_NOW_TRY, speech_back); return; } speech_shows();
}
static void speech_shows(void) { sg.came = true; nv.over = nv.itself = nv.alone = false; nv.page = NV_SPEECH; nv.from_t = nv.seen_t = 0; nv.pace_n = nv.step = 0; nv.slow = 0; nv_open(); }   /* how far it is, on the page of a new version */
static void speech_offer(void) {
    char b[160]; const int all = speech_missing(); snprintf(b, sizeof b, W_SPEECH_IS_AWAY, (all + 500000) / 1000000); speech_page(); low_button(sg.s, W_SPEECH_GET_IT, speech_loads); speech_line_at(b, &lv_font_montserrat_22, -30, 250); add_back(sg.s, speech_back); show(sg.s);
}
static void say_words_begin(void);
static void say_tap(void) {
    sa.k = on_page.k; sa.back = on_page.back; sa.at = keyboard_where(type_kb); sa.from = keyboard_from(type_kb); sa.words = on_page.k.fits != NULL; if (sa.words) say_words_begin();
    sg.came = false; if (speech_there()) say_starts(); else { speech_look(); speech_waits(); }
}
#endif
/* What was typed, whole, to hold beside the paper: a tap on a word leads back to it. title over it, low under it; next is NULL where it can't go on like this */
static void wipe_label(lv_event_t *e);
/* All of a typed text, to be read: main/scroll_text.c draws it, the list it is in moves it. A short one stands still in the middle; a longer one goes from its first row to its last, neither further from the middle than can be read well */
#define READ_ROWS 240
typedef struct { char *t; size_t size; uint16_t row[READ_ROWS + 1]; int rows; void (*tap)(int letter); bool kept; int lead; } read_text;
static scroll_text read_view(lv_obj_t *o) {
    const read_text *const d = lv_obj_get_user_data(o); lv_obj_t *const l = lv_obj_get_parent(o); const float px = LCD_R / 180.0f; lv_area_t a; lv_obj_get_coords(l, &a);
    scroll_text q = { .t = d->t, .row = d->row, .rows = d->rows, .f = STY_SCROLL_TEXT_READ_FONT, .step = STY_SCROLL_TEXT_READ_STEP, .mid = ((a.y1 + a.y2 + 1) / 2.0f - LCD_R) / px, .half = (a.y2 - a.y1 + 1) / 2.0f / px, .turns = true, .kept = d->kept, .lead_f = STY_SCROLL_TEXT_LEAD_FONT, .lead = d->lead };
    q.w = scroll_text_wide(((a.y1 + a.y2 + 1) / 2.0f - lv_obj_get_style_translate_y(l, 0) - LCD_R) / px, q.step); const float clear = scroll_text_clear(&q), last = d->rows - 1; q.roll = last <= 2 * clear ? last / 2 : clear + lv_obj_get_scroll_y(l) / px / q.step; return q;
}
static void read_ev(lv_event_t *e) {
    lv_obj_t *const o = lv_event_get_target(e); read_text *const d = lv_obj_get_user_data(o); const lv_event_code_t c = lv_event_get_code(e); if (c == LV_EVENT_DELETE) { memzero(d->t, d->size); lv_free(d->t); lv_free(d); return; } const scroll_text q = read_view(o);
    if (c == LV_EVENT_DRAW_MAIN) { for (int r = 0; r < q.rows; r++) scroll_text_draw(lv_event_get_layer(e), &q, r, q.row[r], q.row[r + 1], LIGHT, lv_obj_get_style_opa_recursive(o, 0) / 255.0f); return; }
    lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const float px = LCD_R / 180.0f; const int r = scroll_text_row(&q, (p.y - LCD_R) / px); scroll_at a; if (scroll_text_at(&q, r, &a)) d->tap(scroll_text_letter(&q, r, (p.x - LCD_R) / px / a.s));
}
static void typed_text(lv_obj_t *l, const char *is, void (*tap)(int letter), bool kept, int lead) {   /* a text in it. lead: so many letters at its start are larger. tap: on a letter of it. kept: an explanation, no text of one's own: its letters keep their own room */
    read_text *const d = lv_malloc_zeroed(sizeof *d); if (!d) return; d->size = strlen(is) + 1; d->t = lv_malloc(d->size); if (!d->t) { lv_free(d); return; } memcpy(d->t, is, d->size); d->tap = tap; d->kept = kept; d->lead = lead;
    lv_obj_t *const o = lv_obj_create(l); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_user_data(o, d); d->rows = 1; d->row[1] = (uint16_t)(d->size - 1); lv_obj_update_layout(l); scroll_text q = read_view(o); d->rows = scroll_text_break(&q, d->row, READ_ROWS, true);
    const float more = d->rows - 1 - 2 * scroll_text_clear(&q); lv_obj_set_size(o, 2 * LCD_R, lv_obj_get_height(l) + (int)lrintf(LV_MAX(0.0f, more) * q.step * LCD_R / 180.0f)); lv_obj_add_event_cb(o, read_ev, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, read_ev, LV_EVENT_DELETE, NULL); if (tap) lv_obj_add_event_cb(o, read_ev, LV_EVENT_CLICKED, NULL);
    lv_obj_update_layout(l); if (more > 0) arc_turns(1, l, aw_list, aw_list_to);
}
static lv_obj_t *typed_page(const char *title, const char *low, lv_event_cb_t back, lv_event_cb_t next, lv_obj_t **in) {
    lv_obj_t *s = new_screen(); pad_room(); lv_obj_t *t = headline(s, title, &lv_font_montserrat_18, 220); lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 55 + EYES_GAP);
        lv_obj_t *n = low ? text(s, low, &lv_font_montserrat_18, 280) : NULL; if (n) lv_obj_set_style_text_color(n, SOFT, 0); lv_obj_update_layout(s); const int top = lv_obj_get_y(t) + lv_obj_get_height(t) + 6, h = n ? lv_obj_get_height(n) : 0, end = LV_MIN(next ? LOW_AREA_TOP - 5 : DOME_TOP - 14, DOME_TOP - 8) - h;   /* low: a line over the arc, all of it clear of the arc where that is a pad; none on a page that is only read */
    *in = turns_in(s, top, end - 6); if (n) { lv_obj_align(n, LV_ALIGN_TOP_MID, 0, end); pad_lift(n, PAD_LIFT); } if (next) low_next(s, W_COMMON_NEXT, next, back); else add_back(s, back); return s;
}
/* A longer explanation, wherever there is one: the page before it stays short, and this is the text, turning like any long one. The parts: shared/reading.js */
static lv_obj_t *tells_more(lv_obj_t *s, const char *t, lv_event_cb_t go) {   /* a line to tap, underlined as all words are that can be tapped */
    lv_obj_t *const l = text(s, t, &lv_font_montserrat_16, LV_SIZE_CONTENT); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_style_text_decor(l, LV_TEXT_DECOR_UNDERLINE, 0); lv_obj_add_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(l, 14); lv_obj_add_event_cb(l, go, LV_EVENT_CLICKED, NULL); return l;
}
static char *reading_all(const reading_part *p, int n) {     /* its parts one after the other, those that this board is for; to be freed */
    size_t all = 1; for (int i = 0; i < n; i++) all += strlen(LT(p[i].p)) + 2; char *const t = lv_malloc(all); if (!t) return NULL; size_t m = 0; t[0] = 0; for (int i = 0; i < n; i++) if (!p[i].needs || board_has(p[i].needs)) m += (size_t)snprintf(t + m, all - m, "%s%s", m ? "\n\n" : "", LT(p[i].p)); return t;
}
static void reading_in(lv_obj_t *l, const reading_part *p, int n) { char *const t = reading_all(p, n); if (!t) return; typed_text(l, t, NULL, true, n && p[0].lead ? (int)strlen(LT(p[0].p)) : 0); lv_free(t); }
static void long_page(const char *title, const reading_part *p, int n, lv_event_cb_t back) { lv_obj_t *l, *s = typed_page(title, NULL, back, NULL, &l); reading_in(l, p, n); show(s); }
/* The same in place, on a page whose circles have to stay: an arrow stands before a heading, and a tap on that line unfolds the long text under it, over the circles, where it turns. Another tap folds it, and so does the swipe that leads back. A page may have two such headings:
   the one that is tapped goes to the top. Called when everything else of the page is there. Numbers: shared/styles.js unfold */
typedef struct { lv_obj_t *head, *in; const reading_part *p; int n; float up; } unfold_part;   /* head: the heading that is tapped, in: its long text, made when it is first asked for; up: so far the heading goes up for it */
static struct { lv_obj_t *s, *c; unfold_part part[2]; int n, at, low; bool open; float u; } uf;   /* at: the one that is unfolded, or was last; low: where the room for the long text ends; u: how far it is unfolded */
static void unfold_gone(lv_event_t *e) { if (lv_event_get_target(e) == uf.s) memset(&uf, 0, sizeof uf); }
static void unfold_sign(lv_event_t *e) {                    /* the arrow before a heading: the way the text runs, and down once it is unfolded */
    lv_obj_t *const o = lv_event_get_target(e); static const float z[2] = STY_UNFOLD_SIGN; lv_layer_t *const la = lv_event_get_layer(e); lv_area_t a; lv_obj_get_content_coords(o, &a); lv_point_t w; lv_text_get_size(&w, lv_label_get_text(o), lv_obj_get_style_text_font(o, 0), 0, 0, lv_area_get_width(&a), LV_TEXT_FLAG_NONE);
    const float t = uf.n && o == uf.part[uf.at].head ? 1.5708f * ease_soft(uf.u) : 0, to = lang_right() ? -1 : 1, x = (a.x1 + a.x2 + 1 - to * w.x) / 2.0f - to * (STY_UNFOLD_SIGN_GAP + z[0]), y = a.y1 + lv_font_get_line_height(lv_obj_get_style_text_font(o, 0)) / 2.0f, c = cosf(t), s = sinf(t);
    lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = lv_obj_get_style_text_color(o, 0); d.opa = lv_obj_get_style_opa_recursive(o, 0); d.width = STY_UNFOLD_LINE * GLASS_PX; d.round_start = d.round_end = 1; d.p2 = (lv_point_precise_t){ x + to * z[0] * c, y + z[0] * s };
    for (int k = -1; k < 2; k += 2) { d.p1 = (lv_point_precise_t){ x - to * (z[0] * c + k * z[1] * s), y - z[0] * s + k * z[1] * c }; lv_draw_line(la, &d); }
}
static void unfold_put(void *o, int32_t v) {
    if (o != uf.s) return; uf.u = v / 1000.0f; unfold_part *const p = &uf.part[uf.at]; const float out = ease_soft(LV_MIN(1.0f, uf.u / STY_UNFOLD_OVER)), in = ease_soft(LV_MAX(0.0f, (uf.u - 1 + STY_UNFOLD_OVER) / STY_UNFOLD_OVER));
    for (uint32_t i = 0; i < lv_obj_get_child_count(uf.c); i++) { lv_obj_t *const q = lv_obj_get_child(uf.c, (int32_t)i); const bool own = q == p->head; lv_obj_set_style_opa(q, own ? LV_OPA_COVER : (lv_opa_t)lrintf(255 * (1 - out)), 0); lv_obj_set_style_translate_y(q, -(int32_t)lrintf(own ? p->up * ease_soft(uf.u) : STY_UNFOLD_UP * out), 0); }
    lv_obj_invalidate(p->head); if (!p->in) return; lv_obj_set_style_opa(p->in, (lv_opa_t)lrintf(255 * in), 0); lv_obj_set_style_translate_y(p->in, (int32_t)lrintf(STY_UNFOLD_FROM * (1 - in)), 0); lv_obj_update_flag(p->in, LV_OBJ_FLAG_HIDDEN, in <= 0); lv_obj_invalidate(p->in);
}
static void unfold_to(bool open) {
    if (uf.open == open) return; unfold_part *const p = &uf.part[uf.at]; click_play();
    if (open && !p->in) { lv_area_t a, b; lv_obj_update_layout(uf.s); lv_obj_get_coords(uf.part[0].head, &a); lv_obj_get_coords(p->head, &b); p->up = b.y1 - a.y1; p->in = turns_in(uf.s, a.y1 + lv_area_get_height(&b) + STY_UNFOLD_GAP, uf.low); reading_in(p->in, p->p, p->n); }
    uf.open = open; if (open) lv_obj_scroll_to_y(p->in, 0, LV_ANIM_OFF); for (int i = 0; i < uf.n; i++) lv_obj_update_flag(uf.part[i].head, LV_OBJ_FLAG_CLICKABLE, !open || i == uf.at); lv_anim_delete(uf.s, unfold_put);
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, uf.s); lv_anim_set_exec_cb(&a, unfold_put); lv_anim_set_values(&a, (int32_t)lrintf(1000 * uf.u), open ? 1000 : 0); lv_anim_set_duration(&a, STY_UNFOLD_MS); lv_anim_start(&a);
}
static bool unfold_back(void) { if (!uf.open || uf.s != lv_screen_active()) return false; unfold_to(false); return true; }   /* the way back folds what is unfolded, and goes no further */
static void unfold_tap(lv_event_t *e) { const int i = (int)(intptr_t)lv_event_get_user_data(e); if (uf.u > 0 && i != uf.at) return; uf.at = i; unfold_to(!uf.open); }
static void unfolds(lv_obj_t *s, lv_obj_t *c, lv_obj_t *head, const reading_part *p, int n) {
    if (uf.s != s) { memset(&uf, 0, sizeof uf); uf.s = s; uf.c = c; uf.low = low_end(s); lv_obj_add_event_cb(s, unfold_gone, LV_EVENT_DELETE, NULL); } static const float z[2] = STY_UNFOLD_SIGN; const int i = uf.n++; uf.part[i] = (unfold_part){ .head = head, .p = p, .n = n };
    if (lang_right()) lv_obj_set_style_pad_right(head, 2 * z[0] + STY_UNFOLD_SIGN_GAP, 0); else lv_obj_set_style_pad_left(head, 2 * z[0] + STY_UNFOLD_SIGN_GAP, 0); lv_obj_add_flag(head, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(head, STY_UNFOLD_TOUCH); lv_obj_add_event_cb(head, unfold_sign, LV_EVENT_DRAW_POST, NULL); lv_obj_add_event_cb(head, unfold_tap, LV_EVENT_CLICKED, (void *)(intptr_t)i);
}
/* What a switch changes in a line of text: the old words go up and out, the new ones come in from under them. shared/styles.js change */
typedef struct { const char *to; bool there; } says_new;
static void says_moves(void *o, int32_t v) {
    lv_obj_t *const l = o; says_new *const q = lv_obj_get_user_data(l); if (!q) return; if (v >= 500 && !q->there) { q->there = true; lv_label_set_text(l, q->to); } const float u = v < 500 ? v / 500.0f : (1000 - v) / 500.0f, m = ease_soft(u);
    lv_obj_set_style_opa(l, (lv_opa_t)lrintf(255 * (1 - m)), 0); lv_obj_set_style_translate_y(l, (int32_t)lrintf((v < 500 ? -1 : 1) * STY_CHANGE_SLIDE * m), 0);
}
static void says_ends(lv_event_t *e) { lv_obj_t *const l = lv_event_get_target(e); lv_free(lv_obj_get_user_data(l)); lv_obj_set_user_data(l, NULL); }
static void says_change(lv_obj_t *l, const char *to) {      /* to: a text that stays, not one that is made anew */
    says_new *q = lv_obj_get_user_data(l); if (!q) { q = lv_malloc_zeroed(sizeof *q); if (!q) { lv_label_set_text(l, to); return; } lv_obj_set_user_data(l, q); lv_obj_add_event_cb(l, says_ends, LV_EVENT_DELETE, NULL); } q->to = to; q->there = false;
    lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, l); lv_anim_set_exec_cb(&a, says_moves); lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_CHANGE_MS); lv_anim_start(&a);
}
/* A small word that a switch brings or takes away: u of it is there */
static void grown(lv_obj_t *l, float u) { lv_obj_set_style_transform_pivot_x(l, lv_pct(50), 0); lv_obj_set_style_transform_pivot_y(l, lv_pct(50), 0); lv_obj_set_style_transform_scale(l, LV_MAX(1, (int)lrintf(256 * u)), 0); lv_obj_set_style_opa(l, (lv_opa_t)lrintf(255 * u), 0); }
/* One page back from where something was typed, or spun: asked first, since nothing of it is kept. Back from the question is to go on */
static void asks_leave(const char *title, const char *says, lv_event_cb_t drop, const char *on, lv_event_cb_t stay) {
    lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_REST); headline(c, title, text_w(title, &lv_font_montserrat_24) > 220 ? &lv_font_montserrat_22 : &lv_font_montserrat_24, 250); text(c, says, &lv_font_montserrat_18, 250);
    round_choice(button(s, W_TYPING_DELETE, drop, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, on, stay, LV_EVENT_CLICKED, false), true, false); add_back(s, stay); show(s);
}
static void typed_leave(const char *says, lv_event_cb_t drop, lv_event_cb_t stay) { asks_leave(W_TYPING_GO_BACK, says, drop, W_TYPING_KEEP_TYPING, stay); }
/* ---------- a mnemonic phrase: only letters that lead to a word, and the words that still fit ---------- */
static int tw_count, tw_n, tw_fix = -1;                      /* tw_fix: that word alone is typed anew, from the page that shows them all */
static char tw_words[300], tw_pre[12]; static lv_obj_t *tw_kb;
static void screen_type(void); static void tw_open_list(void); static void tw_finish(void); static void tw_check(lv_event_t *e);
static bool tw_turned; static char tw_kept[9];             /* turned: the place that is typed anew was picked in the rows over the keys, or is the last one once all words are there: the keys stay after it. Otherwise it was tapped on the page with all of them, and leads back there; kept: what was typed of that next word meanwhile */
static int tw_fits(const char *pre, uint16_t next[26], const char *words[3]) {
    const size_t l = strlen(pre); int n = 0; for (int i = 0; i < BIP39_WORD_COUNT; i++) { const char *w = mnemonic_get_word(i); if (strncmp(w, pre, l)) continue; if (w[l]) next[w[l] - 'a']++; if (n < 3) words[n] = w; n++; } return n;
}
static bool tw_any(char c) { uint16_t l[26]; const char *w[3]; const char t[2] = { c, 0 }; return tw_fits(t, l, w) > 0; }
#define TW_NONE "."                                          /* stands in tw_words for a place whose word was taken away */
static const char *tw_raw(int k, char *b, size_t size) {     /* what stands at k, or NULL behind the last */
    const char *p = tw_words; while (k-- > 0 && p) { p = strchr(p, ' '); if (p) p++; } if (!p || !*p) return NULL; const size_t n = strcspn(p, " "); snprintf(b, size, "%.*s", (int)n, p); return b;
}
static const char *tw_word(int k, char *b, size_t size) { const char *const w = tw_raw(k, b, size); return w && strcmp(w, TW_NONE) ? w : NULL; }   /* the word at k, or NULL */
static const char *tw_title(void) { static char t[48]; snprintf(t, sizeof t, W_TYPING_WORD_N_ALL, (tw_fix >= 0 ? tw_fix : tw_n) + 1, tw_count); return t; }
static void tw_put(int k, const char *w) {                   /* another word at k */
    char all[300] = "", b[12]; size_t n = 0; for (int i = 0; i < tw_count; i++) { const char *q = i == k ? w : tw_raw(i, b, sizeof b); if (q) n += (size_t)snprintf(all + n, sizeof all - n, "%s%s", n ? " " : "", q); } memcpy(tw_words, all, sizeof all); memzero(all, sizeof all); memzero(b, sizeof b);
}
static void tw_keys(void) { if (tw_kb) keyboard_again(tw_kb, tw_title()); else screen_type(); }
static int tw_empty(int from, int to) { char b[12]; for (int i = from; i < to; i++) if (!tw_word(i, b, sizeof b)) return i; return -1; }   /* the first place without a word, or -1 */
static void tw_at(int k) {                                   /* the place that is typed from here on: one that had its turn, to keep or to type anew, or the next new one, as far as it had come */
    if (k < tw_n) { if (tw_fix < 0) snprintf(tw_kept, sizeof tw_kept, "%s", tw_pre); tw_fix = k; tw_turned = true; if (!tw_word(k, tw_pre, sizeof tw_pre)) tw_pre[0] = 0; return; }
    tw_fix = -1; tw_turned = false; snprintf(tw_pre, sizeof tw_pre, "%s", tw_kept); memzero(tw_kept, sizeof tw_kept);
}
static void tw_on(int k) { int to = tw_empty(k + 1, tw_n); if (to < 0 && tw_n < tw_count) to = tw_n; if (to < 0) to = tw_empty(0, tw_n); tw_at(to < 0 ? k : to); }   /* after place k: the next one without a word. With all of them there it stays: they can be looked through, and Next leads on */
static void tw_add(const char *w) { const size_t l = strlen(tw_words); snprintf(tw_words + l, sizeof tw_words - l, "%s%s", l ? " " : "", w); tw_n++; }   /* behind those that are there */
static bool tw_all(void) { char b[12]; const bool all = tw_n >= tw_count && tw_empty(0, tw_count) < 0 && tw_fix >= 0 && !strcmp(tw_word(tw_fix, b, sizeof b), tw_pre); memzero(b, sizeof b); return all; }   /* every place has its word, and the one that is typed is whole */
static const char *tw_wrong(void) { return tw_all() && !mnemonic_check(tw_words) ? W_TYPING_WORD_WRONG : NULL; }   /* all of them, and they are no seed */
static bool tw_stands(void) {                               /* a whole word in a place that has had its turn, or in the last one, goes in without a tap. It is still offered while longer ones begin like it and other places wait, as the way on */
    uint16_t l[26]; const char *w[3]; char b[12]; const int n = tw_fits(tw_pre, l, w); if (!n || strcmp(w[0], tw_pre) || (tw_fix < 0 && tw_n < tw_count - 1)) return false;
    if (tw_fix < 0) { tw_add(tw_pre); tw_fix = tw_n - 1; tw_turned = true; } else { const char *const had = tw_word(tw_fix, b, sizeof b); if (!had || strcmp(had, tw_pre)) tw_put(tw_fix, tw_pre); } memzero(b, sizeof b); return n == 1 || tw_all();
}
static void tw_add_word(const char *w) {
    char keep[12]; snprintf(keep, sizeof keep, "%s", w); tw_pre[0] = 0; click_play(); const int k = tw_fix >= 0 ? tw_fix : tw_n;
    if (tw_fix >= 0) { tw_put(k, keep); memzero(keep, sizeof keep); if (!tw_turned) { tw_fix = -1; tw_check(NULL); return; } }
    else { tw_add(keep); memzero(keep, sizeof keep); }
    tw_on(k); tw_keys();
}
static void tw_ready(bool on) {                              /* after every change. A row that was emptied stays empty; Next is pale until every place has its word, and with a wrong one among them the same page is there to check them */
    if (tw_fix >= 0 && tw_turned && !tw_pre[0]) tw_put(tw_fix, TW_NONE); const bool all = tw_all(); if (all != lc.on) low_ready(all); low_word(tw_wrong() ? W_TYPING_CHECK_WORDS : W_COMMON_NEXT);
}
static void tw_go(void) { if (tw_n < tw_count || tw_empty(0, tw_count) >= 0) return; tw_fix = -1; tw_turned = false; tw_pre[0] = 0; tw_check(NULL); }
static const char *tw_had(int k) { static char b[12]; return k < 0 || k >= tw_n ? NULL : tw_word(k, b, sizeof b) ? b : ""; }
static int tw_place(void) { return tw_fix >= 0 ? tw_fix : tw_n; }
static void tw_turn(int k) { if (!tw_kb || k < 0 || k > tw_n || k >= tw_count || k == tw_place()) return; tw_at(k); click_play(); tw_keys(); }   /* the rows over the keys were turned to place k */
static struct { int8_t of; uint8_t at[26]; } tw_cols = { .of = -1 };   /* where each letter's column was left, in words from its first one, while one word is looked for: the next word starts at the top of them all. of: that word's place */
static void tw_wipe(void) { memzero(&tw_cols, sizeof tw_cols); tw_cols.of = -1; memzero(tw_words, sizeof tw_words); memzero(tw_pre, sizeof tw_pre); tw_fix = -1; tw_n = 0; tw_turned = false; memzero(tw_kept, sizeof tw_kept); }
static void tw_drop(lv_event_t *e) { tw_wipe(); screen_type_count(NULL); }
static void tw_stay(lv_event_t *e) { screen_type(); }
static void tw_cancel(lv_event_t *e) {                       /* one page back: all of them, or how many words */
    if (tw_fix >= 0 && !tw_turned) { tw_fix = -1; tw_pre[0] = 0; tw_check(NULL); return; }
    int n = 0; char b[12]; for (int i = 0; i < tw_n; i++) n += tw_word(i, b, sizeof b) != NULL; memzero(b, sizeof b); if (!n && !tw_pre[0] && !tw_kept[0]) { tw_drop(NULL); return; }
    char says[80]; if (!n) snprintf(says, sizeof says, "%s", W_TYPING_LETTERS_DELETED); else if (n >= tw_count) snprintf(says, sizeof says, W_TYPING_ALL_WORDS_DELETED, tw_count); else if (n == 1) snprintf(says, sizeof says, W_TYPING_ONE_WORD_DELETED, tw_count); else snprintf(says, sizeof says, W_TYPING_N_WORDS_DELETED, n, tw_count); typed_leave(says, tw_drop, tw_stay);
}
static void tw_kb_gone(lv_event_t *e) { if (lv_event_get_target(e) == tw_kb) tw_kb = NULL; }
static void screen_type(void) {
    tw_kb = type_page((keyboard){ .title = tw_title(), .hint = W_TYPING_FIRST_LETTERS, .text = tw_pre, .room = 9, .fits = tw_fits, .take = tw_add_word, .list = tw_open_list, .had = tw_had, .all = tw_count, .place = tw_place, .turn = tw_turn, .stands = tw_stands, .wrong = tw_wrong, .ready = tw_ready, .done = tw_go }, tw_cancel); if (tw_kb) lv_obj_add_event_cb(tw_kb, tw_kb_gone, LV_EVENT_DELETE, NULL);
    guide_here(GD_S_SCREEN_TYPE); show(lv_obj_get_screen(tw_kb));
}
#if SPEAKS
/* The words of a mnemonic that are spoken go behind those that are there, or, where one is typed anew, only that one */
static char tw_one[40];
static int tw_many(const char *t) { int n = 0; while (*(t += strspn(t, " "))) { n++; t += strcspn(t, " "); } return n; }
static void say_words_begin(void) { memzero(tw_one, sizeof tw_one); memzero(tw_pre, sizeof tw_pre); sa.k.fits = NULL; sa.k.take = NULL; sa.k.list = NULL; sa.k.had = NULL; sa.k.place = NULL; sa.k.turn = NULL; sa.k.stands = NULL; sa.k.wrong = NULL; sa.k.ready = NULL; sa.k.done = NULL; sa.k.text = tw_fix >= 0 ? tw_one : tw_words; sa.k.room = tw_fix >= 0 ? sizeof tw_one : sizeof tw_words; sa.from = sa.at = (int)strlen(sa.k.text); }
static bool say_count(void) {                                /* so many are there now; true: that is all of them */
    if (tw_fix >= 0) return tw_one[0]; const int n = tw_many(tw_words); if (n != tw_n) { tw_n = LV_MIN(n, tw_count - 1); keyboard_hears(sa.o, tw_title()); } return n >= tw_count;
}
static void say_words(const char *note) {                    /* back to the keys, or on to all of them */
    if (tw_fix >= 0 && tw_one[0]) { tw_one[strcspn(tw_one, " ")] = 0; tw_add_word(tw_one); memzero(tw_one, sizeof tw_one); return; }
    if (tw_fix < 0) { char *p = tw_words; int n = 0; while (n < tw_count && *p) { p += strcspn(p, " "); n++; if (*p && n < tw_count) p++; } memzero(p, sizeof tw_words - (size_t)(p - tw_words)); if ((tw_n = n) >= tw_count) { const int k = tw_empty(0, tw_n); if (k < 0) { tw_check(NULL); return; } tw_at(k); } } if (tw_fix >= 0 && tw_turned) tw_at(tw_fix); screen_type(); if (note) keyboard_says(tw_kb, note);
}
#endif
static void tw_again(lv_event_t *e) { tw_fix = (int)(intptr_t)lv_event_get_user_data(e); tw_turned = false; tw_pre[0] = 0; screen_type(); }
static void tw_again_last(lv_event_t *e) { tw_fix = -1; tw_pre[0] = 0; tw_at(tw_count - 1); screen_type(); }   /* Back from all of them: the last one */
static void tw_next(lv_event_t *e) { tw_finish(); }
static void tw_check(lv_event_t *e) {                        /* all the words, numbered as on the paper; a tap on one types it anew */
    const bool ok = mnemonic_check(tw_words); lv_obj_t *l, *s = typed_page(ok ? W_TYPING_COMPARE : W_TYPING_WORD_WRONG, ok ? NULL : W_TYPING_TAP_WRONG_ONE, tw_again_last, ok ? tw_next : NULL, &l);
    lv_obj_update_layout(l); word_cols(s, tw_words, lv_obj_get_y(l), lv_obj_get_y(l) + lv_obj_get_height(l), tw_again); lv_obj_delete(l); show(s);
}
/* The word list, in columns: one column for each first letter (or the words that fit the letters typed so
   far). The next columns peek in at the sides with their letters: swipe left or right, or tap a side, for the
   next letter's column; up and down to move in it. The word in the middle band is the one Use word takes. */
static lv_obj_t *tw_roller, *tw_head;
static lv_point_t tw_sw0;
static char *tw_list, tw_lpre[12];
static void tw_build_list(void), tw_col_left(void);
static void tw_list_use(lv_event_t *e) {
    char w[16]; carousel_line(tw_roller, w, sizeof w);
    drop_text(&tw_list); lv_anim_delete(&tw_sw0, NULL); tw_roller = tw_head = NULL; tw_kb = NULL;
    tw_add_word(w);
}
static void tw_list_back(lv_event_t *e) { tw_col_left(); drop_text(&tw_list); lv_anim_delete(&tw_sw0, NULL); tw_roller = tw_head = NULL; screen_type(); }
static char tw_next_letter(char c, int step);
static uint8_t *tw_col_place(char c) { if (tw_cols.of != tw_place()) { memset(&tw_cols, 0, sizeof tw_cols); tw_cols.of = (int8_t)tw_place(); } return &tw_cols.at[c - 'a']; }
static int tw_col_first(const char *pre) { int n = 0; for (int i = 0; i < BIP39_WORD_COUNT; i++) { const char *w = mnemonic_get_word(i); if (w[0] != pre[0]) continue; if (!strncmp(w, pre, strlen(pre))) break; n++; } return n; }   /* how many words of its letter stand before those that begin with pre */
static void tw_col_left(void) { if (tw_roller) *tw_col_place(tw_lpre[0]) = (uint8_t)(tw_col_first(tw_lpre) + carousel_at(tw_roller)); }
static void tw_col_go(int dir) { tw_col_left(); tw_lpre[0] = tw_next_letter(tw_lpre[0], dir); tw_lpre[1] = 0; click_play(); }   /* the column beside this one */
/* The column follows the finger sideways: let go past a third of the way (or with a flick) and it slides
   off and the next letter's column slides in; otherwise it springs back. */
static lv_point_t tw_swp; static int64_t tw_swt; static int tw_swmode, tw_slide_in;   /* 0 undecided, 1 sideways, 2 up and down */
#define TW_COL_GAP 125                                   /* the distance between the columns, and their headings */
#define TW_HEAD_Y (48 + EYES_GAP)                        /* the letters over the columns: where a page has its name */
static lv_obj_t *tw_side_o[4];                           /* the side columns' headings and words, which move with the drag */
static void tw_col_x(void *v, int32_t x) {
    if (tw_roller) lv_obj_set_style_translate_x(tw_roller, x, 0);
    if (tw_head) lv_obj_set_style_translate_x(tw_head, x, 0);
    for (int k = 0; k < 4; k++) if (tw_side_o[k]) lv_obj_set_style_translate_x(tw_side_o[k], x, 0);
}
static void tw_side_gone(lv_event_t *e) { for (int k = 0; k < 4; k++) if (tw_side_o[k] == lv_event_get_target(e)) tw_side_o[k] = NULL; }
static void tw_col_next(lv_anim_t *a) {
    int dir = (int)(intptr_t)lv_anim_get_user_data(a);
    tw_col_go(dir);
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
    tw_col_go(x < 0 ? 1 : -1); tw_slide_in = 0; show_anim = LV_SCR_LOAD_ANIM_NONE; tw_build_list();
}
static void tw_open_list(void) {
    snprintf(tw_lpre, sizeof tw_lpre, "%s", tw_pre[0] ? tw_pre : "a");
    tw_build_list();
}
static char tw_next_letter(char c, int step) {           /* the next letter some word starts with */
    for (int k = 0; k < 26; k++) {
        c = (char)('a' + ((c - 'a' + step) % 26 + 26) % 26); if (tw_any(c)) break;
    }
    return c;
}
static void tw_side_touch(lv_event_t *e) {                  /* a finger that starts beside the column moves it all the same, sideways and up and down */
    tw_col_touch(e); lv_indev_t *in = lv_indev_active(); lv_point_t p; if (!in || !tw_roller) return; lv_indev_get_point(in, &p); carousel_touch(tw_roller, lv_event_get_code(e), p);
}
static void tw_side_tap(lv_event_t *e) {
    { lv_indev_t *in = lv_indev_active(); lv_point_t p; if (in) { lv_indev_get_point(in, &p); if (LV_ABS(p.x - tw_sw0.x) > 10 || LV_ABS(p.y - tw_sw0.y) > 10) return; } }   /* that was a swipe */
    tw_col_go((int)(intptr_t)lv_event_get_user_data(e)); tw_build_list();
}
static void tw_build_list(void) {
    size_t l = strlen(tw_lpre), cap = 256 * 9;   /* the longest column, S, has 250 words of 8 letters at most */
    if (!tw_list) tw_list = malloc(cap);
    if (!tw_list) return;
    size_t o = 0; int in = 0;
    for (int i = 0; i < BIP39_WORD_COUNT; i++) {
        const char *w = mnemonic_get_word(i);
        if (strncmp(w, tw_lpre, l)) continue;
        in++; o += (size_t)snprintf(tw_list + o, cap - o, "%s%s", o ? "\n" : "", w);
    }
    lv_obj_t *s = new_screen(); sheet_none(s); pad_room();
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(s, tw_col_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[k], NULL);
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);  /* one flat shade on this screen */
    lv_obj_set_style_bg_color(s, lv_color_hex(scr_bg ? scr_bg : PAL(0, 1)), 0);
    for (int k = 0; k < 2; k++) {                         /* the columns either side, like a spreadsheet: their heading and the words round the place where they were left */
        char c = tw_next_letter(tw_lpre[0], k ? 1 : -1), hb[2] = { (char)(c - 32), 0 }; static char side[2][96]; size_t o = 0; int n = 0; const int there = *tw_col_place(c), from = LV_MAX(0, there - 4); int skip = from;
        for (int i = 0; i < BIP39_WORD_COUNT && n < 9; i++) {
            const char *w = mnemonic_get_word(i);
            if (w[0] == c && skip-- <= 0) o += (size_t)snprintf(side[k] + o, sizeof side[k] - o, "%s%s", n++ ? "\n" : "", w);
        }
        int cx = k ? TW_COL_GAP : -TW_COL_GAP;            /* each column sits exactly where it will be once it is in the middle */
        lv_obj_t *h = tw_side_o[k * 2] = text(s, hb, &lv_font_montserrat_28, 60);   /* its heading, level with ours */
        lv_obj_set_style_text_color(h, lv_color_mix(LIGHT, NAVY, STY_TYPING_LIST_BESIDE), 0);
        lv_obj_align(h, LV_ALIGN_TOP_MID, cx, TW_HEAD_Y);
        lv_obj_t *f = tw_side_o[k * 2 + 1] = long_wheel(s, LCD_R + cx, lv_color_mix(LIGHT, NAVY, STY_TYPING_LIST_BESIDE), false, true); carousel_fill(f, side[k], there - from);   /* and its words, as they will stand there, only just to be seen */
        lv_obj_remove_flag(f, LV_OBJ_FLAG_CLICKABLE);
        for (int j = 0; j < 2; j++) lv_obj_add_event_cb(tw_side_o[k * 2 + j], tw_side_gone, LV_EVENT_DELETE, NULL);
    }
    for (int k = 0; k < 2; k++) {                         /* tap either side for that column (no shading) */
        lv_obj_t *p = lv_obj_create(s);
        lv_obj_remove_style_all(p);
        lv_obj_set_size(p, 80, 2 * LCD_R); lv_obj_align(p, k ? LV_ALIGN_RIGHT_MID : LV_ALIGN_LEFT_MID, 0, 0);
        lv_obj_add_flag(p, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(p, tw_side_tap, LV_EVENT_CLICKED, (void *)(intptr_t)(k ? 1 : -1));
        for (int j = 0; j < 4; j++) lv_obj_add_event_cb(p, tw_side_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[j], NULL);
    }
    char up[12]; snprintf(up, sizeof up, "%s", tw_lpre); for (char *q = up; *q; q++) *q = (char)(*q - 32);
    lv_obj_t *h = tw_head = text(s, up, &lv_font_montserrat_28, 200);    /* the column's letter, as a heading */
    lv_obj_align(h, LV_ALIGN_TOP_MID, 0, TW_HEAD_Y);          /* in one row with the side columns' headings, under his eyes: the letter is this page's name */
    tw_roller = long_wheel(s, LCD_R, LIGHT, true, true);
    const int left = *tw_col_place(tw_lpre[0]) - tw_col_first(tw_lpre); carousel_fill(tw_roller, tw_list, left >= 0 && left < in ? left : 0);
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(tw_roller, tw_col_touch, (lv_event_code_t[]){ LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }[k], NULL);
    arc_turns(0, tw_head, aw_col, aw_col_to); arc_turns(1, tw_roller, aw_car, aw_car_to); low_next(s, W_COMMON_USE, tw_list_use, tw_list_back);   /* Back to the letters, or use this word */
    show(s);
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) {   /* flat buttons too, for now */
        lv_obj_t *b = lv_obj_get_child(s, i);
        if (lv_obj_check_type(b, &lv_button_class)) lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0);
    }
    if (tw_slide_in) { int from = tw_slide_in * 160; tw_slide_in = 0; tw_col_x(NULL, from); tw_col_anim(from, 0, 0); }   /* the new column slides in */
}

static void tw_start(int count) { tw_wipe(); tw_count = count; screen_type(); }
static void screen_testing(lv_event_t *e), screen_advanced(lv_event_t *e), screen_avatars(lv_event_t *e);
static void tw_finish(void) {                                /* they are a seed: tw_check() said so */
    char *w = malloc(400); if (!w) return; snprintf(w, 400, "%s", tw_words); tw_wipe(); confirm_seed(w, W_TYPING_SEED_TYPED);
}

static int menu_arg;                                    /* the arg of the row last tapped */
static void menu_go(const menu_item *it, lv_event_t *e) { click_play(); menu_arg = it->arg; it->go(e); }
/* ---------------- the way from one screen to the next ----------------
   One move for all of them: a page is a stiff sheet as big as the glass, hung over it. A new one drops in from above, over the one that is there, and gives once as it lands; Back lifts it off again, and the one
   under it is there as it was left. A finger moves it the same way. js/circle.js drawFilm() is the same, with the same numbers, shared/styles.js sheet. film.c draws it, on a screen of its own, from a picture of each page. */
void lv_inv_area(lv_display_t *disp, const lv_area_t *area_p);   /* LVGL's own: with NULL, nothing waits to be drawn */
typedef struct { float x, y, r, lx, ly; bool rim; } spot_t; /* a circle at rest; lx, ly: where the fall that brought it there ends */
typedef struct { lv_obj_t *scr; bool map, arc, own; int n; spot_t at[CIRCLES_MAX]; lv_color_t top, low; const circle_fall *fall; float arc_top; lv_obj_t *arc_o; arc_to to; lv_event_cb_t cb; } scene_t;   /* what is on a screen. map: one of circles; arc, own: it has an arc, one that is not the way back; arc_top, arc_o, to, cb: that one, kept from then, as the next screen has its own by the time of the picture */
static EXT_RAM_BSS_ATTR scene_t left;                                         /* the screen being left, as it stood */
static void scene_of(lv_obj_t *s, scene_t *q); static void mm_rest(lv_obj_t *s); static void look_door(void); static came_t came_ball(int k); static came_t came_arc(void); static void film_tapped(lv_obj_t *s, lv_point_t p);   /* further down */
typedef struct { lv_obj_t *s; uint16_t *px; int row; bool bare; } shot_t;   /* the picture of a page, drawn a few rows at a time from its foot up, as the way there needs them: row, the last one done; bare: without the circles that are still to fall. A sheet's is without its arc, which is once more below it (ARC_ROWS) */
#define ARC_ROWS (2 * LCD_R + 1 - (int)((1 + STY_PAD_HELD_TOP) * LCD_R))   /* the tallest one there is, under a finger */
#define SHOT_ROWS (FILM_W + ARC_ROWS)
#define UNDERS 3
static struct {
    lv_obj_t *net, *disc; film_sheet flat[2]; int dy;       /* the plain way, below; flat: the sheet and the page under it, each in its own colour; dy: where the sheet is on the glass now */
    bool on, up, pulled, known, stiff, home; lv_obj_t *scr, *from, *to; film_t *f; scene_t q[2]; shot_t shot[3]; bool turns; came_t door;   /* turns: it is one page, turned over like a coin; q, shot: the old screen's and the new one's; shot[2]: the new one with its circles, out of which they fall; up: the way back, where the old one is the sheet and goes up; pulled: a finger has it; known: both are there; stiff: its circles lie on it already; home: Settings was pulled down and goes back up, over Home as it was */
    struct { bool on; float x, y, r, from, t, T; bool goes; } g; sheet_way w; float fall; uint32_t last; lv_timer_t *timer; bool tap, swipe; lv_point_t tap_at;   /* w: where the sheet is and how it goes; fall: for how long its circles have been falling */
    struct { uint16_t *px; lv_event_cb_t cb; lv_color_t bg; } under[UNDERS]; int unders; uint16_t *bare; } fm;   /* under: how a menu looked that a Back leads to, for a finger that pushes the page off it before it is made anew. Known by what that Back does, and its colours */
static bool show_on(void); static void him_turned(void); static bool him_tapped(lv_point_t p); static void show_here(lv_obj_t *s, lv_event_cb_t go);   /* his show, at the end of this file */
static words_t head_at; static lv_obj_t *head_scr, *head_l; static float head_eye;   /* the title of the screen of circles made last, and where it stands; head_eye: his eyes in its place on Home */
static lv_obj_t *him_stands(void); static void arr_still(void); static void look_at(float x, float y); static void mm_stop(void); static void mm_wake(void); static lv_obj_t *him_on(lv_obj_t *s); static void eyes_again(void);
static lv_color_t mixc(lv_color_t a, lv_color_t b, float t) { t = LV_CLAMP(0.0f, t, 1.0f); return lv_color_make((uint8_t)lrintf(mixf(a.red, b.red, t)), (uint8_t)lrintf(mixf(a.green, b.green, t)), (uint8_t)lrintf(mixf(a.blue, b.blue, t))); }

/* ---------- the pictures ---------- */
static bool shot_open(shot_t *t, lv_obj_t *s) {
    if (!t->px) t->px = heap_caps_malloc(2 * FILM_W * SHOT_ROWS, OUTSIDE_MEM);
    t->s = s; t->row = FILM_W; t->bare = false; return t->px != NULL;
}
static void film_page(lv_obj_t *s, lv_color_t *top, lv_color_t *low) {   /* a screen's own colours, at its top and at its foot */
    *top = lv_obj_get_style_bg_color(s, 0); *low = lv_obj_get_style_bg_grad_dir(s, 0) == LV_GRAD_DIR_VER ? lv_obj_get_style_bg_grad_color(s, 0) : *top;
}
static void rows_of(lv_obj_t *s, uint16_t *px, int row, int rows) {   /* these rows of a screen into a picture 360 across, as LVGL draws them */
    lv_draw_buf_t d; lv_draw_buf_init(&d, FILM_W, FILM_W, LV_COLOR_FORMAT_RGB565, 2 * FILM_W, px, 2 * FILM_W * FILM_W);
    lv_layer_t l; lv_memzero(&l, sizeof l); l.draw_buf = &d; l.buf_area = (lv_area_t){ 0, 0, FILM_W - 1, FILM_W - 1 }; l.color_format = LV_COLOR_FORMAT_RGB565; l._clip_area = l.phy_clip_area = (lv_area_t){ 0, row, FILM_W - 1, LV_MIN(row + rows, FILM_W) - 1 };
    lv_display_t *const was_on = lv_refr_get_disp_refreshing(), *const disp = lv_obj_get_display(s); lv_layer_t *const head = disp->layer_head; disp->layer_head = &l; lv_refr_set_disp_refreshing(disp);
    lv_obj_redraw(&l, s); while (l.draw_task_head) { lv_draw_dispatch_wait_for_request(); lv_draw_dispatch(); }
    disp->layer_head = head; lv_refr_set_disp_refreshing(was_on ? was_on : disp);
}
static uint32_t rgb_of(lv_color_t c) { return lv_color_to_u32(c) & 0xFFFFFF; }
static void globe_back(lv_event_t *e);
static void hides(lv_obj_t *const *o, int n, bool on) { for (int i = 0; i < n; i++) if (o[i]) lv_obj_update_flag(o[i], LV_OBJ_FLAG_HIDDEN, on); }
static int mm_loose_ones(lv_obj_t **o);                     /* the circles that fall, and his eyes if they stand on one */
static bool sheet_is(void) { return !fm.g.on && !fm.turns; }   /* it is the sheet, neither a circle that grows nor a page that turns */
static void sheet_bare(const scene_t *q) {                   /* its ground, four dots across, to tell what stands on it from it */
    if (flat || (!fm.bare && !(fm.bare = heap_caps_malloc(2 * 4 * FILM_W, OUTSIDE_MEM)))) return; sheen_fill(q->top, q->low); const uint16_t *const t = (const uint16_t *)sheen_img.data; for (int y = 0; y < FILM_W; y++) memcpy(fm.bare + 4 * y, t + FILM_TILE * y, 8);
}
static void shot_rows(int k, int to) {                       /* that page's picture down from its last row to row to, by LVGL. k: 0 the old page, 1 the new one, 2 the new one's circles */
    shot_t *t = &fm.shot[k]; const scene_t *q = &fm.q[k > 0]; if (!t->s || t->row <= to) return;
    lv_obj_t *const s = t->s, *const low = fm.g.on || !fm.up == !k || !q->arc_o || !lv_obj_is_valid(q->arc_o) || lv_obj_has_flag(q->arc_o, LV_OBJ_FLAG_HIDDEN) ? NULL : q->arc_o; const bool first = t->row == FILM_W; if (first) lv_obj_update_layout(s);   /* low: it is the sheet, whose arc is not on it */
    lv_obj_t *hid[26]; int n = t->bare ? mm_loose_ones(hid) : 0; for (int i = 0; i < 2; i++) if ((hid[n] = him_hides(s, i))) n++;
    if (lv_obj_get_style_bg_image_src(s, 0) == &sheen_img) sheen_fill(q->top, q->low);   /* its own sheen: the other screen has another */
    const bool bare = sheet_is() && !fm.up == (k > 0); if (bare) dome_quiet(true);   /* the sheet: the glass's shade comes over it as it lands */
    if (first && low && k < 2) rows_of(s, t->px + ARC_ROWS * FILM_W, FILM_W - ARC_ROWS, ARC_ROWS);
    hid[n++] = low; hides(hid, n, true); rows_of(s, t->px, to, t->row - to); t->row = to; hides(hid, n, false); if (bare) dome_quiet(false);
}
static void film_spare(void) { for (int i = 0; i < UNDERS && !(fm.on && (fm.up || fm.pulled)); i++) { heap_caps_free(fm.under[i].px); fm.under[i].px = NULL; } }   /* the pages under it, kept for a finger that pushes a page off them: without one its ground shows until it is made anew */
static uint16_t *under_find(lv_event_cb_t cb, lv_color_t bg) { for (int i = 0; i < UNDERS; i++) if (fm.under[i].px && fm.under[i].cb == cb && lv_color_eq(fm.under[i].bg, bg)) return fm.under[i].px; return NULL; }
static bool over_is(lv_event_cb_t cb);                      /* the way back from Settings to a page that it was pulled down over */
static void under_keep(void) {                              /* the page that has just been covered, for the way back to it. The buffers change places */
    const scene_t *q = &fm.q[1]; if ((!fm.q[0].map && !over_is(q->cb)) || q->own || !q->cb || !fm.shot[0].px) return;
    int k = 0; while (k < UNDERS && !(fm.under[k].px && fm.under[k].cb == q->cb && lv_color_eq(fm.under[k].bg, q->to.bg))) k++; if (k == UNDERS) k = fm.unders++ % UNDERS;
    uint16_t *const t = fm.under[k].px; fm.under[k].px = fm.shot[0].px; fm.under[k].cb = q->cb; fm.under[k].bg = q->to.bg; fm.shot[0].px = t;
}

/* ---------- the circle a page grows out of ----------
   Kept by what the page's Back does, so that the page goes back into it. A page that was pulled down from the top has none: it is a sheet, both ways */
static struct { lv_event_cb_t cb; lv_color_t bg; float x, y, r; } doors[12]; static int doors_n;
static int door_find(lv_event_cb_t cb, lv_color_t bg) { for (int i = 0; i < 12; i++) if (doors[i].cb == cb && cb && lv_color_eq(doors[i].bg, bg)) return i; return -1; }
static void door_put(lv_event_cb_t cb, lv_color_t bg, float x, float y, float r) { int i = door_find(cb, bg); if (!cb || (i < 0 && r <= 0)) return; if (i < 0) i = doors_n++ % 12; doors[i].cb = r > 0 ? cb : NULL; doors[i].bg = bg; doors[i].x = x; doors[i].y = y; doors[i].r = r; }
static int mm_door(void); static bool door_at(float *x, float *y, float *r);   /* that circle where it lies now, on the menu made last */
/* ---------- where everything is ---------- */
static film_ball arc_ball(const shot_t *t, const scene_t *q) { return (film_ball){ .px = q->arc ? t->px + ARC_ROWS * FILM_W : NULL, .x = LCD_R, .y = LCD_R + (q->arc_top + STY_ARC_R) * LCD_R, .r = DOME_R }; }
static bool film_falls(void) { return !fm.up && !fm.stiff && !fm.home && fm.known && fm.shot[2].s; }   /* the circles of a page that a tap opened fall onto it, as gravity has them */
static void film_pose(void) {
    film_t *f = fm.f; const bool lift = fm.up || fm.home; const int top = fm.up ? 0 : 1; const scene_t *b = &fm.q[1]; const shot_t *full = &fm.shot[2];
    f->top = (film_sheet){ .px = fm.shot[top].px, .dy = sheet_dy(fm.w.p), .shade = sheet_shade(fm.w.p) }; f->arc = arc_ball(&fm.shot[top], &fm.q[top]); f->balls = 0;
    f->own = lv_color_to_u16(fm.door.bg); f->tile = NULL; f->under = fm.up ? fm.known ? fm.shot[1].px : under_find(fm.q[0].cb, fm.door.bg) : fm.shot[0].px; f->grow.on = false;
    if (fm.turns) {                                         /* the other side only once its picture is all there; of the way back it may be kept */
        const uint16_t *const two = fm.known && !fm.shot[1].row ? fm.shot[1].px : fm.up ? under_find(fm.q[0].cb, fm.door.bg) : NULL; const float z = LV_CLAMP(0.0f, fm.up ? 1 - fm.w.p : fm.w.p, 1.0f);
        f->top.dy = 0; f->top.shade = 0; f->arc.px = NULL; f->turn = (film_turn){ .on = true, .one = fm.shot[0].px, .two = two, .z = two ? z : LV_MIN(z, .49f), .dark = flat ? 0 : STY_TURN_DARK }; return;
    }
    f->turn.on = false; f->top.area = !fm.g.on;
    if (!fm.g.on) { const float e = SHEET_H + f->top.dy; top_area_set(&f->top.at, e, 0, rgb_of(fm.q[top].low), rgb_of(top ? fm.q[0].top : fm.known ? fm.q[1].top : fm.door.bg), flat ? 0 : set_dome); f->top.bare = flat ? NULL : fm.bare; f->top.glass = 1 - top_area_edge(e); }
    if (fm.g.on) {
        const float p = LV_CLAMP(0.0f, fm.w.p, 1.0f), r = fm.g.r + (LCD_R - fm.g.r) * p; if (fm.up && fm.shot[1].row) { const uint16_t *const kept = under_find(fm.q[0].cb, fm.door.bg); f->under = kept; }
        f->top.dy = 0; f->top.shade = 0; f->arc.px = NULL; if (p < 1) f->grow = (film_grow){ .on = true, .x = LCD_R + (fm.g.x - LCD_R) * (1 - p), .y = LCD_R + (fm.g.y - LCD_R) * (1 - p), .r = r, .much = fm.shot[top].row ? 0 : ease_soft((p - STY_GROW_PAGE_FROM) / (STY_GROW_PAGE_TO - STY_GROW_PAGE_FROM)), .word = 1 - ease_soft(p / STY_GROW_WORD), .ball = f->under, .bx = fm.g.x, .by = fm.g.y, .br = fm.g.r, .own = lv_color_to_u16(fm.up ? fm.q[0].top : fm.door.bg), .shade = LV_MIN(1.0f, 8 * p) };
    }
    if (lift || !film_falls()) return;
    const float L = LCD_R, e1 = ease_soft(fm.fall * 1000 / STY_MAP_AGAIN_MS), e2 = LV_MIN(1.0f, fm.fall * 1000 / STY_MAP_DROP_MS); if (fm.fall <= 0) return; shot_rows(2, 0);
    for (int rim = 1; rim >= 0; rim--) for (int i = 0, in = 0; i < b->n; i++) {   /* the ones at the edge come in over it, the others fall */
        const spot_t *p = &b->at[i]; if (p->rim != rim) continue; const int j = rim ? 0 : in++; if (f->balls == FILM_BALLS) continue;
        film_ball *o = &f->ball[f->balls++]; *o = (film_ball){ .px = full->px, .x = p->x, .y = p->y, .r = p->r }; float dx, dy;
        if (rim) { const float x = p->x - L, y = p->y - L, M = LV_MAX(1.0f, hypotf(x, y)), g = ((1 + STY_MAP_OUT) * L + p->r - M) * (1 - e1) / M; dx = x * g; dy = y * g; }
        else if (b->fall && fall_there(b->fall) && j < b->fall->n) { const float at = e2 * (b->fall->steps - 1); const int c = LV_MIN((int)at, b->fall->steps - 2); const float v = at - c; dx = L + mixf(fall_at(b->fall, c, j, 0), fall_at(b->fall, c + 1, j, 0), v) * L - p->lx; dy = L + mixf(fall_at(b->fall, c, j, 1), fall_at(b->fall, c + 1, j, 1), v) * L - p->ly; }
        else { dx = 0; dy = -(1 - ease_soft(e2)) * 2 * L; }
        o->dx = (int)lrintf(dx); o->dy = (int)lrintf(dy);
    }
}
static void film_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) { film_rows(fm.f, px, stride, x1, y1, x2, y2); eyes_paint(px, stride, x1, y1, x2, y2); }   /* on both cores at once: only reads */
static uint16_t *layer_at(lv_event_t *e, int *stride, lv_area_t *c) { lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *b = &l->buf_area; *c = l->_clip_area; *stride = l->draw_buf->header.stride / 2; return (uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * *stride + (c->x1 - b->x1); }   /* where LVGL draws now, and which part */
static void film_draw(lv_event_t *e) { int stride; lv_area_t c; uint16_t *const px = layer_at(e, &stride, &c); if (fm.on) film_paint(px, stride, c.x1, c.y1, c.x2, c.y2); }   /* the same through LVGL, when it wants the screen again */
static bool film_runs(void) { return fm.on; }
static bool hand_busy(void) { if (fm.on) return true; for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) if (lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED) return true; return false; }   /* a page is on its way, or a finger is there: nothing else comes up by itself now */
static void film_press(lv_event_t *e);
/* The plain way, on a board without the memory for a picture of each page: the sheet that comes down is in its page's one colour, and the page stands there once all is covered. On the way up the page
   itself is the sheet: it stays as it is, and under its edge is the colour of the one below. LVGL draws it. */
static bool way_plain(void) { return !board_has(HAS_OUTSIDE); }
static void plain_ev(lv_event_t *e) {
    int stride; lv_area_t c; uint16_t *const px = layer_at(e, &stride, &c); fm.flat[0].dy = fm.dy; fm.flat[0].shade = sheet_shade(fm.w.p); c.x1 = LV_MAX(c.x1, 0); c.x2 = LV_MIN(c.x2, FILM_W - 1);
    if (fm.up) film_lifted_rows(&fm.flat[0], &fm.flat[1], px, stride, c.x1, c.y1, c.x2, c.y2); else film_sheet_rows(&fm.flat[0], px, stride, c.x1, c.y1, c.x2, c.y2);
}
/* What lies between the sheet's edge as it is and as it was, with its shadow, band by band. The glass takes one band after the other; upright, across and down change places. o: what is drawn there */
static void edge_moved(lv_obj_t *o, int was, int now) {
    enum { BAND = 36 }; const int hi = LV_MIN(was, now), lo = LV_MAX(was, now) + (int)(STY_SHEET_SHADE * LCD_R) + 2, C = LCD_R; const bool up = display_bands_upright();
    #define REACH(v) ((v) <= 0 ? -1.0f : (v) >= LCD_R ? 0.0f : sqrtf((float)LCD_R * LCD_R - (float)(v) * (v)))   /* so far out the edge is that much under the sheet's middle */
    for (int a = 0; a < 2 * LCD_R; a += BAND) {
        const int b = LV_MIN(2 * LCD_R, a + BAND) - 1; lv_area_t part;
        if (up) {                                           /* a band of columns: from the edge at its outer side, as it was, to the one at its inner side */
            const float far = LV_MIN(LCD_F, LV_MAX(LV_ABS(a - C), LV_ABS(b + 1 - C))), near_ = a <= C && b >= C ? 0 : LV_MIN(LV_ABS(a - C), LV_ABS(b + 1 - C)); part = (lv_area_t){ a, LV_MAX(0, (int)(C + hi + sqrtf(LCD_F * LCD_F - far * far)) - 1), b, LV_MIN(2 * LCD_R - 1, (int)(C + lo + sqrtf(LCD_F * LCD_F - near_ * near_)) + 1) }; if (part.y1 <= part.y2) lv_obj_invalidate_area(o, &part); continue;
        }
        const float out = a - C - lo <= 0 ? LCD_F : REACH(a - C - lo), in = b - C - hi >= LCD_R ? 0 : LV_MAX(0.0f, REACH(b - C - hi)); if (a - C - lo >= LCD_R || b - C - hi <= 0) continue;
        const int l = LV_MAX(0, (int)(C - out) - 1), r = LV_MIN(2 * LCD_R - 1, (int)(C + out) + 1); if (in < 14) { part = (lv_area_t){ l, a, r, b }; lv_obj_invalidate_area(o, &part); continue; }
        part = (lv_area_t){ l, a, (int)(C - in) + 1, b }; lv_obj_invalidate_area(o, &part); part = (lv_area_t){ (int)(C + in) - 1, a, r, b }; lv_obj_invalidate_area(o, &part);
    }
    #undef REACH
}
static const uint16_t *tile_of(lv_color_t top, lv_color_t low) { if (lv_color_eq(top, low)) return NULL; sheen_fill(top, low); return sheen_px; }
static film_sheet flat_of(lv_color_t top, lv_color_t low, bool has, lv_color_t arc_bg, float top_) { return (film_sheet){ .tile = tile_of(top, low), .own = lv_color_to_u16(top), .arc = lv_color_to_u16(arc_bg), .ay = has ? LCD_R + (top_ + STY_ARC_R) * LCD_R : 0 }; }
static void plain_open(void) {
    fm.dy = sheet_dy(fm.w.p); fm.flat[0] = fm.flat[1] = flat_of(sheen_of(fm.door.bg, 0), sheen_of(fm.door.bg, FILM_W - 1), false, fm.door.bg, 0); fm.net = lv_obj_create(fm.from); lv_obj_remove_style_all(fm.net); lv_obj_add_flag(fm.net, LV_OBJ_FLAG_FLOATING | LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_set_size(fm.net, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(fm.net, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(fm.net, film_press, LV_EVENT_ALL, NULL); lv_obj_add_flag(fm.net, LV_OBJ_FLAG_PRESS_LOCK);
    fm.disc = lv_obj_create(fm.net); lv_obj_remove_style_all(fm.disc); lv_obj_remove_flag(fm.disc, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(fm.disc, 2 * LCD_R, 2 * LCD_R); lv_obj_add_event_cb(fm.disc, plain_ev, LV_EVENT_DRAW_MAIN, NULL); display_as_told(true); lv_obj_update_layout(fm.net); lv_inv_area(NULL, NULL);
}
static void film_show(void) {
    if (fm.net) { const int dy = sheet_dy(fm.w.p); if (dy != fm.dy) { edge_moved(fm.disc, fm.dy, dy); fm.dy = dy; } return; }
    /* the new page's picture is drawn on the way, before anything of it shows: of a sheet its foot comes first, of the page under one too */
    if (fm.g.on && fm.known) { shot_rows(1, LV_MAX(0, fm.shot[1].row - 60)); if (film_falls() && !fm.shot[1].row) shot_rows(2, LV_MAX(0, fm.shot[2].row - 60)); }
    else if (fm.known && !fm.home) { const int now = fm.up ? LV_MAX(0, LCD_R + sheet_dy(fm.w.p)) : LV_MAX(0, -sheet_dy(fm.w.p)); shot_rows(1, now); shot_rows(1, LV_MAX(0, fm.shot[1].row - 40)); if (film_falls() && !fm.shot[1].row) shot_rows(2, LV_MAX(0, fm.shot[2].row - 60)); }
    if (fm.w.there && !fm.up && !fm.home) eyes_land(); film_pose(); eyes_move(); film_ready(fm.f); display_paint(film_paint);
}
static void film_step(lv_timer_t *t);
static void pull_arc(void);                                 /* the arc's screen, as a swipe on it opens it */
static bool near_arc(lv_point_t p) { return hypotf(p.x - LCD_R, p.y - LCD_R - (arc_top + STY_ARC_R) * LCD_R) < (STY_ARC_R + STY_MAP_F_NEAR) * LCD_R; }   /* on the bottom arc, or just beside it */
static void film_press(lv_event_t *e) {                      /* a tap, or a swipe up on the arc, once the next screen is nearly there waits, and then counts; one before that doesn't, so that a double tap doesn't go two screens */
    static bool counts; static lv_point_t p0; lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p); const lv_event_code_t c = lv_event_get_code(e);
    if (c == LV_EVENT_PRESSED) { counts = fm.on && !fm.pulled && !fm.home && fm.known && fm.w.goes == !fm.up && (fm.up ? 1 - fm.w.p : fm.w.p) > .5f; p0 = p; if (counts) { fm.tap = true; fm.tap_at = p; } return; }
    if (!counts || (c != LV_EVENT_PRESSING && c != LV_EVENT_RELEASED)) return;
    if (near_arc(p0) && p0.y - p.y >= STY_MAP_F_SURE * LCD_R && p0.y - p.y > LV_ABS(p.x - p0.x)) { counts = false; if (fm.on) { fm.tap = false; fm.swipe = true; } else pull_arc(); }
}
static void drops_done(lv_obj_t *s) {                        /* the round buttons of a screen that comes in this way are where they belong: they come with it */
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); lv_anim_t *d = lv_anim_get(o, drop_y_cb); if (d) { const int y = (int)d->end_value; lv_anim_delete(o, drop_y_cb); lv_obj_set_y(o, y); } }
}
static void guide_left(void);
static bool turn_next;                                      /* this one is the other side of the page that is up */
static float film_at = -1;                                   /* the sheet is there already, so far down, and shot[0] is the page under it: a finger pulls Settings on from the lights */
static bool shots_open(lv_obj_t *s) { return shot_open(&fm.shot[1], NULL) && (!s || shot_open(&fm.shot[0], s)); }
static bool jp_still(void); static void jp_goes(void);       /* a page drawn by a script stands still, so that there is room for the way to the next one; it goes on, if that one never came */
static void loose_end(void);
static bool film_open(const came_t *c) {                     /* from this screen, as it is on the glass; true if there is room for it */
    loose_end();
    lv_obj_t *s = lv_screen_active(); if (fm.on || !s || s == fm.scr) return false;
    guide_left(); const bool plain = way_plain(), begun = film_at >= 0;
    if (!plain && !fm.f) fm.f = heap_caps_calloc(1, sizeof *fm.f, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!plain && !fm.f) return false;
    if (left.scr != s) scene_of(s, &left); fm.q[0] = left; fm.up = c->how == CAME_BACK; if (!plain && !shots_open(begun ? NULL : s) && !(jp_still() && shots_open(begun ? NULL : s))) return false;
    if (!fm.scr && !plain) { fm.scr = lv_obj_create(NULL); lv_obj_remove_style_all(fm.scr); lv_obj_set_style_bg_opa(fm.scr, LV_OPA_TRANSP, 0); lv_obj_remove_flag(fm.scr, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(fm.scr, film_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(fm.scr, film_press, LV_EVENT_ALL, NULL); lv_obj_add_flag(fm.scr, LV_OBJ_FLAG_PRESS_LOCK); }
    mm_stop(); fm.on = true; fm.pulled = fm.known = fm.tap = fm.swipe = fm.home = fm.w.there = false; fm.stiff = begun; fm.w.goes = !fm.up; fm.from = s; fm.to = NULL; fm.w.p = fm.up ? 1 : begun ? film_at : 0; fm.w.v = fm.fall = 0; fm.shot[2].s = NULL; fm.door = *c; film_at = -1; { const int d = fm.up ? door_find(c->cb, c->bg) : -1; fm.turns = !plain && !begun && (turn_next || (fm.up && s == ab_scr)); turn_next = false; fm.g.on = fm.turns || (!plain && !begun && (fm.up ? d >= 0 : c->r > 0)); if (fm.g.on) { fm.g.x = d < 0 ? c->x : doors[d].x; fm.g.y = d < 0 ? c->y : doors[d].y; fm.g.r = LV_MAX(6.0f, d < 0 ? c->r : doors[d].r); if (fm.up) fm.shot[0].row = 0; } } display_motion(MOTION_MENU);
    if (plain) { plain_open(); return true; } eyes_leave(s);
    if (fm.up && sheet_is()) { sheet_bare(&fm.q[0]); dome_quiet(true); rows_of(s, fm.shot[0].px, 0, FILM_W); dome_quiet(false); } else if (!begun) display_picture(fm.shot[0].px); if (!begun && eyes_from()) eyes_out_of(s, fm.shot[0].px, eyes_from());
    if (fm.up && !fm.g.on) { const scene_t *q = &fm.q[0]; if (q->arc && lv_obj_is_valid(q->arc_o)) { memcpy(fm.shot[0].px + FILM_W * FILM_W, fm.shot[0].px + (FILM_W - ARC_ROWS) * FILM_W, 2 * FILM_W * ARC_ROWS); hides(&fm.q[0].arc_o, 1, true); if (lv_obj_get_style_bg_image_src(s, 0) == &sheen_img) sheen_fill(q->top, q->low); dome_quiet(true); rows_of(s, fm.shot[0].px, FILM_W - ARC_ROWS, ARC_ROWS); dome_quiet(false); } fm.shot[0].row = 0; }   /* the sheet, and its arc by itself */
    lv_screen_load(fm.scr); lv_inv_area(NULL, NULL); if (!begun) film_show();   /* not through LVGL: both cores draw it */
    return true;
}
static void film_to(lv_obj_t *s) {                           /* the screen at the other end */
    if (fm.to && fm.to != s) { lv_obj_delete_async(fm.to); fm.shot[2].s = NULL; fm.fall = 0; }
    fm.to = s; fm.known = true; mm_rest(s); drops_done(s); arc_out(0); if (fm.home) return; scene_of(s, &fm.q[1]); const scene_t *q = &fm.q[1]; if (fm.up && q->map) look_door();   /* back on Home he looks at the circle you come out of */
    if (fm.net) { fm.flat[fm.up] = flat_of(q->top, q->low, q->arc, q->to.bg, q->arc_top); return; }
    if (fm.from) { lv_obj_delete_async(fm.from); fm.from = NULL; } dome_now(s); lv_inv_area(NULL, NULL);
    if (!fm.up && sheet_is()) sheet_bare(q);
    if (!fm.up) door_put(q->cb, q->to.bg, fm.g.x, fm.g.y, fm.g.on ? fm.g.r : 0); shot_open(&fm.shot[1], s); if (fm.g.on && fm.up && !fm.turns) { if (q->map) door_at(&fm.g.x, &fm.g.y, &fm.g.r); if (!under_find(fm.q[0].cb, fm.door.bg)) shot_rows(1, 0); }
    if (!fm.up && !fm.stiff && !fm.turns && q->map && q->n && shot_open(&fm.shot[2], s)) fm.shot[1].bare = true;
    eyes_come(s);
}
static void film_run(bool down, float v) {
    if (fm.g.on) { fm.w.goes = down; fm.w.there = false; fm.g.from = fm.w.p; fm.g.t = 0; fm.g.T = (fm.turns ? STY_TURN_S * 1000 : down ? STY_GROW_IN_MS : STY_GROW_BACK_MS) / 1000.0f * LV_MAX(.35f, down ? 1 - fm.w.p : fm.w.p); fm.g.goes = LV_ABS(v) > .2f; } else sheet_run(&fm.w, down, v);
    fm.last = lv_tick_get(); fm.pulled = false;
    if (!fm.timer) fm.timer = lv_timer_create(film_step, 16, NULL);
}
static bool film_goes(lv_obj_t *s) {
    if (fm.on) { film_to(s); return true; }                 /* pushed off by the finger, or another screen came up on the way */
    if (came.how == CAME_NOWHERE || film_at > 1 || (arc.scr == s && arc.same)) return false;
    turn_next = s == ab_scr && lv_screen_active() == ap_scr && ap_scr; const came_t c = came; const bool begun = film_at >= 0; if (!film_open(&c)) return false;
    film_to(s); if (begun) { fm.pulled = true; film_show(); } else film_run(!fm.up, 0); return true;
}
static uint32_t home_since;                                  /* when the last way back was over */
static void film_end(void) {
    if (fm.timer) { lv_timer_delete(fm.timer); fm.timer = NULL; }
    const bool in = fm.w.goes != fm.up || fm.home, plain = fm.net; lv_obj_t *s = in && fm.to ? fm.to : fm.from ? fm.from : fm.to; if (plain) { display_as_told(false); lv_obj_delete(fm.net); fm.net = fm.disc = NULL; if (in && fm.from) lv_obj_delete_async(fm.from); } else if (in && !fm.up && !fm.home) under_keep();
    for (int k = 0; k < 3; k++) fm.shot[k].s = NULL; fm.on = false; fm.from = fm.to = NULL; left.scr = NULL; if (!s) return;
    if (plain && in && !fm.up && !fm.swipe && !fm.tap) { arrive(s); arr_still(); }   /* the page is there; now its circles fall */
    dome_now(s); lv_screen_load(s); eyes_again(); if (!in) { mm_wake(); jp_goes(); }
    if (in && (fm.up || fm.home)) home_since = lv_tick_get();
    if (fm.home) { fm.home = false; return; }
    if (in && fm.swipe) pull_arc(); else if (in && fm.tap) film_tapped(s, fm.tap_at);
}
static void film_step(lv_timer_t *t) {
    if (!fm.on || fm.pulled) return;
    const float dt = LV_MIN(lv_tick_elaps(fm.last), 60u) / 1000.0f * (fm.tap ? 1.8f : 1); fm.last = lv_tick_get(); if (dt <= 0) return;   /* a slow frame, as the one that makes a screen, is not skipped over; a tap that waits hurries it */
    if (fm.g.on) {
        const float was = fm.g.t; fm.g.t = LV_MIN(fm.g.T, fm.g.t + dt); const float u = fm.g.t / fm.g.T, a = 1 - u, e = fm.g.goes ? 1 - a * a * a : u < .5f ? 4 * u * u * u : 1 - 4 * a * a * a, p = fm.g.from + ((fm.w.goes ? 1 : 0) - fm.g.from) * e;
        if (!fm.up && fm.w.goes && fm.known && fm.shot[1].row && p > (fm.turns ? .45f : STY_GROW_PAGE_FROM)) fm.g.t = was; else { fm.w.p = p; fm.w.there = u >= 1; }   /* its picture isn't all there yet: the circle waits a moment */
    } else sheet_moves(&fm.w, dt);
    const bool falls = film_falls(); if (falls && fm.w.p >= (fm.g.on ? STY_GROW_DROPS : STY_SHEET_FALLS)) fm.fall += dt;
    film_show(); if (fm.w.there && (!falls || fm.fall * 1000 >= STY_MAP_DROP_MS)) film_end();
}
/* What was pressed, for the screen it opens */
static lv_obj_t *label_of(lv_obj_t *o) { for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *c = lv_obj_get_child(o, (int32_t)i); if (lv_obj_check_type(c, &lv_label_class) && !lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) return c; } return NULL; }
static lv_color_t own_bg(lv_obj_t *o) { lv_style_value_t v; return lv_obj_get_local_style_prop(o, LV_STYLE_BG_COLOR, &v, 0) == LV_STYLE_RES_FOUND ? v.color : lv_obj_get_style_bg_color(o, 0); }
static came_t came_of(lv_obj_t *o) { lv_area_t a; lv_obj_get_coords(o, &a); return (came_t){ .how = CAME_IN, .bg = own_bg(o), .x = (a.x1 + a.x2 + 1) / 2.0f, .y = (a.y1 + a.y2 + 1) / 2.0f, .r = LV_MIN(lv_area_get_width(&a), lv_area_get_height(&a)) / 2.0f }; }
static came_t came_arc(void) {
    if (arc.own) { const arc_to t = arc_leads(arc.cb, lv_obj_get_style_bg_color(arc.scr, 0)); return (came_t){ .how = CAME_BACK, .bg = t.bg, .ink = t.ink, .cb = arc.cb }; }   /* the way back is a circle at the side here */
    return (came_t){ .how = CAME_BACK, .bg = arc.to.bg, .ink = arc.to.ink, .cb = arc.cb };
}
#define ROUND_NEAR 14                                       /* so far beside a circle a finger may lift, px */
static void came_note(lv_event_t *e) {                      /* before the press does anything */
    lv_obj_t *o = lv_event_get_target(e);
    const bool pulled = pull_was && o == pull_o; if (!pulled || lv_event_get_code(e) == LV_EVENT_CLICKED) pull_was = false; if (pulled) { lv_event_stop_processing(e); return; }   /* the finger pulled: no tap, neither the short click nor the one that follows it */
    lv_indev_t *const in = lv_indev_active(); if (in && lv_indev_get_type(in) == LV_INDEV_TYPE_POINTER) { lv_point_t p; lv_indev_get_point(in, &p); lv_area_t a; lv_obj_get_coords(o, &a); if (hypotf(p.x - (a.x1 + a.x2 + 1) / 2.0f, p.y - (a.y1 + a.y2 + 1) / 2.0f) > lv_area_get_width(&a) / 2.0f + ROUND_NEAR) { lv_event_stop_processing(e); return; } }   /* lifted beside it: no tap */
    came_t c; if (o == arc.o || o == side_back) c = came_arc(); else c = came_of(o);
    came_by(&c);
}
/* ---------------- a screen arrives ----------------
   With no way there, as when the puck starts: the arc and the circles at the edge push in, each from its own side, and what lies inside drops in. */
static struct { lv_obj_t *scr; uint32_t t0, last; bool first, circles, still; lv_timer_t *timer; } arr;   /* still: its arc is in its place */
static lv_obj_t *mm_scr_now(void); static bool mm_arrive(uint32_t ms);      /* the circles, ms after they start; true while they go on */
static void arr_gone(lv_event_t *e) { if (lv_event_get_target(e) == arr.scr) { arr.scr = NULL; if (arr.timer) { lv_timer_delete(arr.timer); arr.timer = NULL; } } }
static void arrive_step(uint32_t ms) {
    arc_out(arc.scr == arr.scr && !arc.same && !arr.still ? ARC_HIDDEN * (1 - ease_soft((float)ms / STY_MAP_AGAIN_MS)) : 0);
    const bool more = arr.circles && mm_arrive(ms);
    if (ms >= STY_MAP_AGAIN_MS && !more && arr.timer) { lv_timer_delete(arr.timer); arr.timer = NULL; }
}
static void arr_still(void) { if (!arr.scr || arc.scr != arr.scr) return; arr.still = true; arc_out(0); }
static void draw_now(void) { if (ROOMY) lv_refr_now(NULL); }   /* one step, one picture; without outside memory whatever else moves goes into the same one, since a picture takes longer there */
static void arrive_tick(lv_timer_t *t) {
    if (!arr.scr) return;
    uint32_t gone = lv_tick_elaps(arr.last); arr.last = lv_tick_get(); if (arr.first) { arr.first = false; arr.t0 = arr.last; } else if (gone > 60) arr.t0 += gone - 60;   /* a slow frame, as the first one of a new screen, is not skipped over */
    arrive_step(lv_tick_elaps(arr.t0)); draw_now();
}
static void arrive(lv_obj_t *s) {
    if (arr.scr) lv_obj_remove_event_cb(arr.scr, arr_gone);
    if (arr.timer) lv_timer_delete(arr.timer);
    arr.scr = s; arr.first = true; arr.still = false; arr.circles = s == mm_scr_now(); arr.t0 = arr.last = lv_tick_get(); lv_obj_add_event_cb(s, arr_gone, LV_EVENT_DELETE, NULL);
    if (arr.circles) mm_arrive(0);
    arr.timer = lv_timer_create(arrive_tick, 16, NULL);
}
/* ---------------- a finger moves the page ----------------
   One up, from anywhere on a page, pushes that page up: Back. One down from the upper half of Home, or from the top edge of any other page, pulls Settings down over it.
   Past a part of the way, or with a flick, it goes on by itself; else it goes back. */
static struct { bool on, no, own, high; float most; lv_point_t p0; float y0, e0, p, v, pv; uint32_t t, t0; } pull;   /* high: down from the top, e0 being where the sheet's edge was; p: how far it is pushed, most: the furthest it was; v: its pace, pv: the finger's own, ways a second; own: from the arc, or so low */
static bool pull_back(lv_obj_t *o, float uy);               /* is that a push up, on a page that has a way back? */
static void pull_go(int k);                                 /* opens circle k, as its tap does; -1: Back */
static bool pull_runs(void) { return pull.on; }
static float pull_first(void) { return pull.p0.y > LCD_R + STY_MAP_F_LOW * LCD_R ? LV_MIN(STY_MAP_F_START * LCD_R, STY_MAP_F_ARC_PX) : STY_MAP_F_START * LCD_R; }   /* so far a finger goes before it means something */
static struct { bool on; lv_obj_t *o; lv_timer_t *t; } low;   /* on: it may still become one of these */
static void low_tick(lv_timer_t *t);
static bool at_foot(lv_point_t p) { return p.y > LCD_R + STY_MAP_F_FOOT * LCD_R; }   /* the strip at the very bottom, where a swipe up is the page's over a circle too. Anywhere else a circle goes with the finger that touches it */
static bool foot_waits(void) { return low.on && !pull.high && at_foot(pull.p0); }   /* it isn't known yet which way a finger there goes: the circle stays where it is until then */
static bool pull_begin(lv_obj_t *o, lv_point_t p) {
    const float dx = p.x - pull.p0.x, dy = p.y - pull.p0.y; came_left(); const came_t c = came_arc(); if (!pull_back(o, dy / LV_MAX(1.0f, hypotf(dx, dy)))) { pull.no = true; return false; }
    if (unfold_back()) { pull.no = pull_was = true; lv_indev_t *const in = lv_indev_active(); if (in) lv_indev_wait_release(in); return false; }
    if (set_bar && bar_on) hb.much = 1;   /* on the page that goes up it goes along */
    if (!film_open(&c)) { pull.no = pull_was = true; lv_indev_t *const in = lv_indev_active(); if (in) lv_indev_wait_release(in); came_by(&c); pull_go(-1); return false; }   /* no room for the way there: it goes back at once, without one */
    lv_indev_t *const in = lv_indev_active(); if (in && !low.t) { lv_indev_wait_release(in); low.on = false; low.t = lv_timer_create(low_tick, 10, in); lv_obj_send_event(o, LV_EVENT_PRESS_LOST, in); }   /* from here on it is followed there: the page it began on may go under it, when another one comes up by itself */
    pull.on = fm.pulled = pull_was = true; pull.high = false; pull.y0 = p.y; pull.p = pull.v = pull.pv = 0; pull.t = lv_tick_get(); return true;
}
static void high_move(lv_point_t p); static void high_end(lv_point_t p, bool let_go);
static void pull_move(lv_point_t p) {
    if (pull.high) { high_move(p); return; }
    const float ms = LV_MAX(4u, lv_tick_elaps(pull.t)), q = LV_CLAMP(0.0f, (pull.y0 - p.y) / (2 * LCD_R), 1.0f), s = LV_MIN(q, .999f);
    if (q == pull.p && ms < 60) return;
    pull.v += ((s - (1 - fm.w.p)) * 1000 / ms - pull.v) * .6f; pull.pv += ((q - pull.p) * 1000 / ms - pull.pv) * .6f; pull.t = lv_tick_get(); pull.p = q; pull.most = LV_MAX(pull.most, q); fm.w.p = 1 - s; film_show();
}
static void pull_end(lv_point_t p, bool let_go);
/* A finger that starts in the lower part of a page and goes up is Back wherever it starts there: on a circle, on a row of numbers, on a page's own words. On Home one that goes down from the upper half is the sheet's, whatever
   is under it but a circle. The finger has been the page's own until then: it is taken from it, which it takes for a finger gone astray, and followed here to its end. shared/styles.js map.finger low, low_page, sheet */
static bool circle_moves(const lv_obj_t *o), low_mine(lv_obj_t *o, lv_point_t p);                          /* a finger there is for something else: the arc, the screen itself, which has it already, a coin on its way */
static bool high_mine(lv_obj_t *o, lv_point_t p), high_begin(lv_point_t p, float uy);
static void low_tick(lv_timer_t *t) {
    lv_indev_t *in = lv_timer_get_user_data(t); lv_point_t p; lv_indev_get_point(in, &p); const bool down = lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED;
    if (pull.on && !low.on) { if (pull.high && !fm.on && !quick_on(lv_screen_active())) pull.on = false; else if (down) { pull_move(p); return; } else pull_end(p, true); }   /* another page came up over the sheet: it is gone with the page it hung over */
    else if (down && low.on && !fm.on && lv_obj_is_valid(low.o) && lv_obj_get_screen(low.o) == lv_screen_active()) {
        const float dx = p.x - pull.p0.x, dy = p.y - pull.p0.y, L = hypotf(dx, dy); if (L < pull_first()) return; if (!pull.high && carousel_held_low() && -dy < STY_MAP_F_SLANT * L) return;   /* one on a wheel down there is Back's to its end, whichever way it went first */
        low.on = false; if (pull.high ? LV_ABS(dy) >= STY_SHEET_SLANT * L : -dy >= STY_MAP_F_SLANT * L) { lv_obj_send_event(low.o, LV_EVENT_PRESS_LOST, in); if (!fm.on && (pull.high ? high_begin(p, dy / L) : pull_begin(arc.scr, p))) { lv_indev_wait_release(in); return; } }
    }
    lv_timer_delete(t); low.t = NULL; low.on = pull.high = false;
}
static float bar_finger(void) { if (!low.on || !low.t || pull.high || pull.p0.y <= LCD_R + STY_MAP_F_LOW_PAGE * LCD_R) return -1; lv_point_t p; lv_indev_get_point(lv_timer_get_user_data(low.t), &p); const float up = pull.p0.y - p.y; return up > 2 ? up : -1; }
static void low_ev(lv_event_t *e) {                         /* every finger that comes down, whatever it is on */
    lv_indev_t *in = lv_event_get_target(e); lv_point_t p; lv_indev_get_point(in, &p); lv_obj_t *const o = lv_event_get_param(e); carousel_low(false); if (low.t || !o || fm.on || !arc.o || arc.scr != lv_screen_active()) return; const bool high = high_mine(o, p);
    if (!high) { if (arc.own || !edge_ok(p)) return; const bool circle = mm_scr_now() == lv_screen_active() && lv_obj_check_type(o, &lv_button_class); if (p.y <= LCD_R + (circle ? STY_MAP_F_LOW : STY_MAP_F_LOW_PAGE) * LCD_R || low_mine(o, p)) return; carousel_low(p.y > LCD_R + STY_MAP_F_LOW_PAGE * LCD_R); }
    low.on = true; low.o = o; pull.on = pull.no = pull.own = false; pull.high = high; pull.most = 0; pull.p0 = p; pull.t0 = lv_tick_get(); low.t = lv_timer_create(low_tick, 10, in);
}
static void pull_ev(lv_event_t *e) {
    const lv_event_code_t code = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in) return;
    lv_point_t p; lv_indev_get_point(in, &p); lv_obj_t *o = lv_event_get_target(e); bool tap; const bool wheel = aw_finger(o, code, p, &tap);
    if (low.t && (pull.high || pull.on || fm.on)) return;                         /* that one is followed there */
    if (arc.edge && o == arc.scr) return;
    if (code == LV_EVENT_PRESSED) { if (o == arc.o) eyes_on(); pull.on = pull.high = false; pull.no = fm.on; pull.own = false; pull.most = 0; pull.p0 = p; pull.t0 = lv_tick_get(); pull_was = false; pull_o = o; return; }
    if (code == LV_EVENT_PRESSING) {
        if (pull.no || wheel) return;
        if (!pull.on && (hypotf(p.x - pull.p0.x, p.y - pull.p0.y) < pull_first() || !pull_begin(o, p))) return;
        pull_move(p); return;
    }
    if (!tap && !pull.on) pull_was = true;                  /* it turned the wheel, or stopped it */
    if (pull.on) pull_end(p, code == LV_EVENT_RELEASED);
}
static void pull_end(lv_point_t p, bool let_go) {
    pull.on = false; if (pull.high) { high_end(p, let_go); return; }
    const float way = pull.p0.y - p.y; const bool held = lv_tick_elaps(pull.t) > 90; float flick = held ? 0 : pull.pv; const uint32_t all = lv_tick_elaps(pull.t0); if (!held && all < 250) flick = LV_MAX(flick, way / (2 * LCD_R) * 1000 / LV_MAX(20u, all));   /* a quick one is over before its pace is known: then the whole of it counts */
    const bool yes = let_go && (pull.own ? pull.p >= .6f * pull.most && (way >= STY_MAP_F_SURE * LCD_R || all < STY_MAP_F_QUICK_MS) : flick > STY_SHEET_FLICK_BACK || (pull.p > STY_SHEET_BACK && flick > -.25f));   /* from low down a short way is enough, and so is any quick one; only a slow, tiny one or a finger that turned round drops it */
    if (fm.on && fm.known) { film_run(false, held ? 0 : -LV_CLAMP(-4.0f, LV_MAX(pull.v, flick), 4.0f)); return; }   /* another page has come up under it meanwhile: it goes on to that one */
    if (yes) { const came_t c = fm.door; came_by(&c); pull_go(-1); }
    if (fm.on) film_run(!(yes && fm.to), held ? 0 : -LV_CLAMP(-4.0f, LV_MAX(pull.v, flick), 4.0f));   /* else nothing is left to do */
}
/* ---------------- marble buttons (every screen's choices drop in like marbles) ----------------
   The choices are round buttons of different sizes, the first and biggest the way most people go. They drop
   in from the top one after another, bounce off each other and the round edge like rubber marbles in a bowl,
   and settle at the bottom. They can be tapped while they fall. The same drop every time: no randomness. */
#define MM_MAX CIRCLES_MAX                                  /* up to 7 choices sized by importance; more (coins) all alike */
/* The app's palette (PASTELS in index.html: seven colours, light and dark of each). The puck's own navy and
   light blue are Deep Blue's pair. A marble takes one pair: the light colour with the dark one for its words. */
typedef struct { lv_obj_t *b; float x, y, vx, vy, r; int t0; bool in, held, pinned, thrown, home; float r_to; uint32_t bg, ink; bool touch, lay, may_out, out, aimed; float glide, pull; float ax, ay; bool sign; bool rim, still; float sx, sy, sr, gx, gy, gr; } mm_ball;   /* home: the arc, Back; rim: a circle at the edge of the glass; still: it stays where it is, and a finger that moves on it is the page's; sx, sy, sr: where those two stand, gx, gy, gr: where one glides from */
/* The splash hands its balls to Home, which carries on with them as its marbles */
static float eye_sleep;                                  /* 0 awake, 1 with his eyelids down */
static bool mm_hand;
static EXT_RAM_BSS_ATTR mm_ball mm[MM_MAX]; static int mm_n, mm_frame, mm_still; static lv_timer_t *mm_timer; static lv_obj_t *mm_scr;
/* The marbles always settle soon. The physics follows the real clock (a slow frame takes a bigger step), and
   after 1.6 s without a finger on them they are slowed down until they stop, by 2.6 s at most. */
static uint32_t mm_t_start, mm_t_last;
/* A touch hits the brakes: moving marbles slow to a stop within a fraction of a second, where they are */
static bool mm_brake;
/* How the marbles move: shared/styles.js motion has the rule and the numbers, and the web app's step() does the same. The Simulator
   sets Glide (how far a throw slides, 1 to 5), Gravity (kept as the time from the top to the bottom, in hundredths of a second) and Bounce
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
enum { FS_GATHER, FS_SPLIT, FS_LOOK };
static bool mm_gliding, mm_handed;                          /* every circle glides to its place; straight from the opening, the circles wait until he has come in, and fall then */
static const menu_item *home_items_now(void);
/* A tunnel: one marble that takes in another one dragged or thrown onto it. Only a marble with a logo that a finger holds
   or has just thrown goes in; one that rolls or settles against it is a neighbour like any other. */
static const menu_item *mm_items;                          /* the list this screen's marbles were made from, one for one */
/* The arc and the circles at the edge stay where they are: the others bounce off them. gx, gy, gr: where one of them glides from, over glide_ms */
static uint32_t mm_glide_t; static int mm_glide_ms;   /* 0: nothing glides */
static void mm_seat(mm_ball *b) {
    const float f = mm_glide_ms ? ease_soft((float)(int32_t)(lv_tick_get() - mm_glide_t) / mm_glide_ms) : 1;
    b->vx = b->vy = 0; b->x = b->gx + (b->sx - b->gx) * f; b->y = b->gy + (b->sy - b->gy) * f; b->in = true;
    if (!b->home) b->r = b->gr + (b->sr - b->gr) * f;
}
/* What the circles of a page rest against where its home bar lies; held: how far the bottom arc has come up in its place, for a coin. As MAP.bar() in js/circle-map.js */
static void bar_stand(float held, float *x, float *y, float *r) { *r = STY_ARC_R * LCD_R; *x = LCD_R; *y = LCD_R + mixf(STY_BAR_DROP_FROM, STY_ARC_TOP - STY_ARC_NEARER, held) * LCD_R + *r; }   /* the arc that comes up while a coin is held; out of the glass, and of every circle's way, while none is */
static void mm_stand(float held) { for (int i = 0; i < mm_n; i++) if (mm[i].b == arc.o && mm[i].r > 0) { mm_ball *const b = &mm[i]; bar_stand(held, &b->sx, &b->sy, &b->r); b->x = b->gx = b->sx; b->y = b->gy = b->sy; } }
static void mm_glide_all(int ms) { mm_glide_t = lv_tick_get(); mm_glide_ms = ms; for (int i = 0; i < mm_n; i++) { mm[i].gx = mm[i].x; mm[i].gy = mm[i].y; mm[i].gr = mm[i].r; } }
static int ball_full(lv_obj_t *o) { for (int i = 0; i < mm_n; i++) if (mm[i].b == o) { return (int)(2 * LV_MAX(mm[i].r, mm[i].r_to)); } return 0; }
static lv_obj_t *mm_tunnel; static bool (*mm_tunnel_takes)(int arg); static bool mm_tunnel_open;
static int mm_tunnel_at(void) { if (mm_tunnel) for (int i = 0; i < mm_n; i++) if (mm[i].b == mm_tunnel) return i; return -1; }
static bool mm_goes(int k) { return mm_items[k].icon || mm_items[k].drops; }   /* one that can be let go into another: a coin, a person of the swap tray, a tray */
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
static float mm_nearer; static void (*mm_drops)(int k);
/* On My coins the place a coin is dropped into is the sheet that hangs at the top (quick.c): out of sight until a coin is held, then it comes down and says what a drop does. The circle above is still there for the coins to fall
   into, unseen, and sits where the sheet's edge is */
#define DRAWER_FONT (&lv_font_montserrat_16)
static bool dr_held; static float dr_from;
static bool drawer_here(int tun) { return tun >= 0 && mm_items[tun].arc == 2 && quick_on(mm_scr); }
static void drawer_holds(void) {
    if (mm_hold > 0) { if (!dr_held) { dr_from = quick_showing() ? quick_edge() : 0; if (!quick_pull()) return; dr_held = true; quick_says(mm_drop_word, DRAWER_FONT, STY_COINS_DRAWER); } dr_from *= .9f; quick_hang(mixf(dr_from, STY_COINS_DRAWER, ease_soft(mm_hold))); }
    else if (dr_held) { dr_held = false; quick_away(); quick_says(W_COMMON_DRAG_HERE_TO_REMOVE, DRAWER_FONT, STY_COINS_DRAWER); }
}   /* mm_drops: a coin let go over the bottom arc goes in there */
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
static bool loose_on(void);
static void mm_remember(void) {
    if (!mm_items || !mm_n || loose_on()) return;
    int k = mm_seen_find(mm_items, mm_n);
    if (k < 0) { static int next; k = next++ % MM_SEEN; mm_seen[k].opened = -1; }
    mm_seen[k].items = mm_items; mm_seen[k].n = mm_n; mm_seen[k].bg = mm_cur_bg; mm_seen[k].ink = mm_cur_ink; static uint32_t when; mm_seen[k].when = ++when; memcpy(mm_seen[k].name, mm_name, sizeof mm_name);
    const bool down = arc.bar && !set_bar && hb.up < 1;                 /* the home bar rests: they lie lower than the page has them when it comes again */
    for (int i = 0; i < mm_n; i++) { mm_seen[k].x[i] = (int16_t)lrintf(down ? mm[i].sx : mm[i].x); mm_seen[k].y[i] = (int16_t)lrintf(down ? mm[i].sy : mm[i].y); }
}
static void mm_gone(lv_event_t *e) { if (lv_event_get_target(e) != mm_scr) return; mm_stop(); mm_n = 0; mm_scr = NULL; }   /* the old screen goes after the new one is up */
/* One step, one frame: the picture is drawn right after the marbles have moved. On timers of their own, 16 ms for the
   marbles and 15 for the picture, a frame now and then showed no step, or two. */
static void mm_tick(lv_timer_t *t);
static bool screen_dark(void);
static void loose_end(void);
static void mm_play(lv_timer_t *t) {
    mm_tick(t); if (loose_on() && !mm_timer) loose_end(); draw_now();
}
static bool mm_hurry; static float mm_e0 = NAN;
static EXT_RAM_BSS_ATTR menu_item sim_items[8];                /* the Simulator's own circles */
static void sim_ceiling(void) {                              /* its settings are a ceiling for them */
    if (mm_items != sim_items) return; const float top = LCD_R * (1 + STY_SIM_CLEAR);
    for (int i = 0; i < mm_n; i++) { mm_ball *b = &mm[i]; if (b->home || b->rim || b->held || b->out || !b->in || mm_gliding || b->y - b->r >= top || b->vy >= 0) continue; b->y = LV_MAX(b->y, top + b->r - 2); b->vy *= -.3f; }
}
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
    float energy = 0; const float gap = circles_gap() * LCD_R, reach = cs.reach / 100.0f * LCD_R; const bool pull = cs.attract > 0 && !mm_hurry;
    /* pinned: only while a finger's touch holds them still in the air (mm_brake); let go, they fall (mm_let_fall) */
    const int tun = mm_tunnel_at(); int eat = -1;
    if (mm_drop_word) {                                     /* the circle above, or in the arc the one below, comes nearer and says what a drop does */
        bool up = mm_eating > 0; for (int i = 0; i < mm_n; i++) up |= mm[i].held && mm_goes(i);
        mm_hold = LV_CLAMP(0.0f, mm_hold + (up ? ms / 220.0f : ms / -300.0f), 1.0f); mm_nearer = roundf(ease_soft(mm_hold) * STY_ARC_NEARER * LCD_R);
        const bool drop = mm_hold > .5f; lv_obj_t *const w = tun >= 0 ? lv_obj_get_child(mm[tun].b, 0) : arc.scr == mm_scr ? arc.word : NULL; const char *t = drop ? mm_drop_word : tun >= 0 ? mm_items[tun].label : arc.at.text;
        if (drawer_here(tun)) drawer_holds(); else if (w) { if (tun >= 0) arc_name(w, t, mm_nearer); else { const float h = ease_soft(mm_hold); lv_obj_update_flag(arc.o, LV_OBJ_FLAG_HIDDEN, mm_hold <= 0); arc_out(mixf((STY_BAR_DROP_FROM - STY_ARC_TOP) * LCD_R, -STY_ARC_NEARER * LCD_R, h)); arc_word_shows(); lv_obj_invalidate(arc.bar); t = mm_drop_word; if (strcmp(lv_label_get_text(w), t)) lv_label_set_text(w, t); const float wide = text_w(t, arc.at.font); lv_obj_set_pos(w, (int)lrintf(DOME_R - wide / 2), (int)lrintf(((1 - STY_ARC_TOP) * LCD_R + mm_nearer) / 2 - arc.at.h / 2)); mm_stand(h); } lv_obj_set_style_opa(w, (lv_opa_t)(255 * (tun >= 0 ? fabsf(2 * mm_hold - 1) : mm_hold)), 0); }
    }
    for (int sub = 0; sub < subs; sub++) {
        for (int i = 0; i < mm_n; i++) {
            mm_ball *b = &mm[i]; if (b->t0 > mm_frame) continue;
            if (b->home || b->rim || mm_gliding) { mm_seat(b); if (i == tun && drawer_here(tun)) { b->x = LCD_R + quick_side(); b->y = quick_edge() - b->r; } else if (i == tun) b->y += mm_nearer;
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
            float dx = b->x - LCD_R, dy = b->y - LCD_R, d = sqrtf(dx * dx + dy * dy), lim = edge_most(b->r, LCD_R), nx, ny, by = edge_past(dx, dy, b->r, LCD_R, &nx, &ny);
            if (by > 0 && !b->home && !b->rim && !mm_gliding && !b->out && (b->in || b->y > LCD_R - 60)) {
                const float vn = b->vx * nx + b->vy * ny;
                if (b->may_out && vn > STY_MO_BREAK_OUT * LCD_R && dy < STY_MO_OUT_BELOW * LCD_R) {   /* a throw flies on past the edge, and comes back */
                    b->out = true; b->may_out = false; b->pull = LV_MAX(g, (b->vx * b->vx + b->vy * b->vy) / (2 * STY_MO_OUT_MOST_PUCK * LCD_R)); }
                else {
                    b->x -= nx * by; b->y -= ny * by;
                    bool rest = vn <= slow; b->lay |= rest; b->touch = rest;
                    if (!rest) b->may_out = false;
                    edge_back(&b->vx, &b->vy, nx, ny, rest && !ever ? 0 : e);
                }
            }
            else if (by > 0 && !b->in && b->lay && !b->home && !b->rim && !mm_gliding && !b->out && !b->held) { const float o = LV_MIN(by, (mm_hurry ? 12 : 1.2f) * dt * LCD_R); b->x -= nx * o; b->y -= ny * o; }   /* many coins: one that came to rest on the others before all of it was on the glass is pushed in, slowly */
            float ux, uy; const float deep = arc.bar && !b->home && !b->rim && !mm_gliding && !b->out && b->in ? LCD_R * circles_floor((b->x - LCD_R) / LCD_R, (b->y - LCD_R) / LCD_R, b->r / LCD_R, circles_gap(), BAR_FLOOR, &ux, &uy) : 0;
            if (deep > 0) { const float vn = -(b->vx * ux + b->vy * uy), o = mm_hurry ? deep : LV_MIN(deep, 1.2f * dt * LCD_R); const bool rest = vn <= slow; b->x += ux * o; b->y += uy * o; b->lay |= rest; b->touch |= rest; if (vn > 0) { const float ee = rest && !ever ? 0 : e; b->vx += (1 + ee) * vn * ux; b->vy += (1 + ee) * vn * uy; } }   /* the home bar is a floor; one that it comes up under is lifted, never thrown off it */
            if (b->out && d < lim) b->out = false;
            if (d < lim) b->in = true;
        }
        for (int i = 0; i < mm_n; i++) for (int j = i + 1; j < mm_n; j++) {
            mm_ball *a = &mm[i], *c = &mm[j]; if (a->t0 > mm_frame || c->t0 > mm_frame || ((a->out || c->out) && (a->home || a->rim || c->home || c->rim || i == tun || j == tun))) continue;
            if (mm_drops && ((a->home && c->held) || (c->home && a->held))) continue;   /* one under the finger may lie over the arc it is dropped into */
            float dx = c->x - a->x, dy = c->y - a->y, d2 = dx * dx + dy * dy, m = a->r + c->r + gap; if (mm_gliding || ((a->home || a->rim) && (c->home || c->rim))) continue;
            if (pull && !a->out && !c->out && !a->home && !a->rim && !c->home && !c->rim && d2 < (m + reach) * (m + reach)) {   /* Attraction: they draw each other, the nearer the harder */
                const float d = LV_MAX(sqrtf(d2), 1.0f), wa = c->r * c->r, wc = a->r * a->r, f = circles_drawn((d - m) / LCD_R) * LCD_R * dt / d / (wa + wc); if (!a->held && !a->pinned) { a->vx += dx * f * wa; a->vy += dy * f * wa; } if (!c->held && !c->pinned) { c->vx -= dx * f * wc; c->vy -= dy * f * wc; }
            }
            if (d2 < m * m) {
                if (tun >= 0 && ((i == tun && mm_flies(j)) || (j == tun && mm_flies(i)))) {   /* over the tunnel, not against it; thrown, it falls in */
                    int k = i == tun ? j : i; if (mm[k].thrown && mm_over(k, tun)) eat = k;
                    continue;
                }
                float d = LV_MAX(sqrtf(d2), 0.001f);
                float nx = dx / d, ny = dy / d, ov = m - d, ma = a->r * a->r, mc = c->r * c->r;
                bool fa = a->held || a->pinned || a->home || a->rim, fc = c->held || c->pinned || c->home || c->rim;
                if (fa || (a->out && !c->out)) ma = 1e9f;           /* a held or placed marble, or Back, pushes the others aside, and so does one on its way in from past the edge: nothing can keep it out */
                if (fc || (c->out && !a->out)) mc = 1e9f;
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
    sim_ceiling();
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
        bool hold = pull || mm_brake || mm_frame <= mm[mm_n - 1].t0 + 10; float ke = 0, pe = 0;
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
    if (mm_glide_ms) { if ((int32_t)(lv_tick_get() - mm_glide_t) >= mm_glide_ms + 20) { mm_glide_ms = 0; for (int i = 0; i < mm_n; i++) { mm[i].gx = mm[i].sx; mm[i].gy = mm[i].sy; mm[i].gr = mm[i].sr; } if (mm_gliding) { mm_gliding = false; mm_remember(); mm_stop(); } } return; }
    if (!holding && (mm_still > 20 || (lay && !ever && age > 8 * LV_MAX(1000.0f, longer)))) { mm_e0 = NAN; mm_remember(); mm_stop(); }   /* settled */
}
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
    return (came_t){ .how = CAME_IN, .bg = lv_color_hex(mm[k].bg), .ink = lv_color_hex(mm[k].ink), .x = mm[k].x, .y = mm[k].y, .r = mm[k].sign ? 0 : mm[k].r };
}
static void mm_open(int k, lv_event_t *e) {
    const menu_item *it = &mm_items[k]; if (!it->go || (mm[k].home && lv_tick_elaps(home_since) < STY_DOME_WAIT_MS)) return;   /* Back led Home a moment ago: a second tap on the same spot opens nothing (shared/styles.js bottom_arc.wait_ms) */
    const came_t c = came_ball(k); came_by(&c); mm_remember(); { const int n = mm_seen_find(mm_items, mm_n); if (n >= 0) mm_seen[n].opened = (int8_t)k; }
    scr_bg = mm[k].bg; scr_ink = mm[k].ink; menu_go(it, e);  /* app v1.1.374: the screen opens in the colour the marble showed */
    if (mm_scr && lv_screen_active() == mm_scr && !fm.on && !lv_display_get_default()->scr_to_load) { scr_bg = mm_cur_bg; scr_ink = mm_cur_ink; }   /* its tap stayed on this screen */
}
static void pull_go(int k) {
    if (k >= 0) { home_since = lv_tick_get() - STY_DOME_WAIT_MS; mm_open(k, NULL); return; }   /* a swipe is never the second half of a double tap: it needs no wait */
    if (arc.o && arc.cb && !unfold_back()) { click_play(); menu_arg = 0; arc.cb(NULL); }
}
static void pull_arc(void) { if (arc.o && !arc.own && arc.scr == lv_screen_active()) pull_go(-1); }
/* A touch that begins on a circle is the circle's, wherever it goes. Only the circle that comes up from the foot has the home bar on it, and a swipe up from there is the page's */
static bool circle_has(lv_obj_t *o, lv_point_t p) { return o != arc.o && o != arc.bar && lv_obj_check_type(o, &lv_button_class) && lv_obj_get_style_radius(o, 0) == LV_RADIUS_CIRCLE && !(o == lc.o && on_the_bar(p)); }
static bool circle_moves(const lv_obj_t *o) { if (lv_obj_has_flag(o, ROUND_RESTS)) return true; for (int i = 0; i < mm_n && mm_scr == lv_screen_active(); i++) if (mm[i].b == o) return !mm[i].rim && !mm[i].home && !mm[i].still; return false; }   /* one that a finger can carry off */
static bool low_mine(lv_obj_t *o, lv_point_t p) {
    if (kp.up > 0 || (kp.can && o == lc.o && !on_the_bar(p))) return true;   /* pulled up over the keys, and up there the text's */
    if (o == arc.o || o == arc.bar || o == lv_screen_active() || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) return true; if (circle_moves(o)) return !at_foot(p); for (int i = 0; i < mm_n && mm_scr == lv_screen_active(); i++) if (mm[i].b == o) return true; return circle_has(o, p);
}
static void signs_again(void);
static void bar_tap(lv_event_t *e) {                         /* a tap there is the circle's that lies under it */
    lv_obj_t *const s = lv_screen_active(); if (pull_was || pull.on || fm.on || arc.scr != s) return; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (LV_ABS(p.x - pull.p0.x) + LV_ABS(p.y - pull.p0.y) > 12) return;
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) {
        lv_obj_t *const o = lv_obj_get_child(s, (int32_t)i); if (o == arc.bar || o == lc.o || !circle_has(o, pull.p0) || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) || !lv_obj_has_flag(o, LV_OBJ_FLAG_CLICKABLE) || !lv_obj_hit_test(o, &pull.p0)) continue;
        for (int k = 0; mm_scr == s && k < mm_n; k++) if (mm[k].b == o) { const menu_item *it = &mm_items[k]; if (it->here && !(it->asks && it->asks())) { menu_go(it, e); signs_again(); } else mm_open(k, e); return; }
        lv_obj_send_event(o, LV_EVENT_CLICKED, NULL); return;
    }
}
static bool pull_back(lv_obj_t *o, float uy) {
    if (circle_has(o, pull.p0)) return false;
    if (!arc.o || arc.own || arc.shut || arc.scr != lv_screen_active()) return false; const bool on_arc = o == arc.o || o == arc.bar || (o == arc.scr && near_arc(pull.p0)), low_start = pull.p0.y > LCD_R + STY_MAP_F_LOW * LCD_R;
    pull.own = on_arc || low_start; if (!pull.own && mm_scr == arc.scr && mm_n > 1) return false; return -uy > (on_arc ? .35f : low_start ? STY_MAP_F_SLANT : .88f);
}
/* The sheet with Settings: a finger that comes down from the top of a page pulls all of it over that page, and one up puts it away again. The film has it, with Settings on it from the start. Without the memory for the film's
   pictures it is only on Home: quick.c moves it, bare, and what stands on it comes as it lies there */
static bool sheet_here(void) {                              /* this page has it: Home, and any page that can be made anew under it */
    lv_obj_t *const s = lv_screen_active(); if (!arc.o || arc.scr != s) return false; if (on_home()) return arc.own && arc.item >= 0 && mm_items == home_items_now();
    return !way_plain() && !arc.own && (!arc.shut || arc.pulls) && s == sheet_on.s && s != sheet_on.no && (!keep_awake || s == ap_scr || s == ab_scr);
}
static bool high_mine(lv_obj_t *o, lv_point_t p) {          /* from the upper half of Home, from the top edge of any other page; not on a circle, but for the one that peeks in at the top */
    if (p.y >= (on_home() ? LCD_R + STY_SHEET_FROM * LCD_R : STY_QUICK_FROM) || !sheet_here() || lv_obj_get_screen(o) != arc.scr) return false;
    for (int i = 0; i < mm_n && mm_scr == arc.scr; i++) if (mm[i].b == o) return mm_items[i].arc == 2; return true;
}
static void pulled_once(void), settings_over(void), high_again(void);
static void high_on(float edge) {                           /* Settings hangs over the page that is up, its edge there */
    lv_obj_t *const s = lv_screen_active(); if (!shot_open(&fm.shot[0], s)) return; if (quick_showing()) { quick_away(); if (lv_obj_get_style_bg_image_src(s, 0) == &sheen_img) sheen_fill(SHEEN_TOP, SHEEN_LOW); rows_of(s, fm.shot[0].px, 0, FILM_W); } else display_picture(fm.shot[0].px); if (eyes_seen(s)) { const eyes_t e = eyes_here(); eyes_out_of(s, fm.shot[0].px, &e); }
    film_at = edge / SHEET_H; if (on_home()) pull_go(arc.item); else settings_over(); film_at = -1;
}
static void high_all(void) { film_at = 2; pull_go(arc.item); film_at = -1; arr_still(); }   /* all of it is down, by quick.c */
static bool high_begin(lv_point_t p, float uy) {
    if (uy < 0) return false; const float had = quick_showing() ? quick_edge() : 0; tp.first = !tp.known; if (way_plain()) { if (!quick_pull()) { tp.first = false; return false; } } else { high_on(had); if (!fm.on) { tp.first = false; return false; } }   /* first: before the page that comes down is made */
    pull.on = pull.high = pull_was = true; pulled_once(); pull.y0 = p.y; pull.e0 = had; pull.p = had / SHEET_H; pull.v = 0; pull.t = lv_tick_get(); return true;
}
static void high_move(lv_point_t p) {                       /* the sheet's edge comes under the finger, softly at first */
    const float ms = LV_MAX(4u, lv_tick_elaps(pull.t)), d = p.y - pull.y0, e = LV_CLAMP(0.0f, d > 0 ? mixf(pull.e0 + d, LV_MAX(pull.e0 + d, p.y), ease_soft(d / (STY_SHEET_CATCH * LCD_R))) : pull.e0 + d, SHEET_H - .4f), q = e / SHEET_H; if (q == pull.p && ms < 60) return;
    pull.v += ((q - pull.p) * 1000 / ms - pull.v) * .6f; pull.t = lv_tick_get(); pull.p = q; if (fm.on) { fm.w.p = q; film_show(); } else quick_hang(e);
}
static void high_end(lv_point_t p, bool let_go) {           /* past a part of the way, or with a flick, it goes on down; else up again */
    const uint32_t all = lv_tick_elaps(pull.t0); const bool held = lv_tick_elaps(pull.t) > 90; const float v = held ? 0 : LV_CLAMP(-4.0f, pull.v, 4.0f), flick = !held && all < 250 && p.y > pull.p0.y ? LV_MAX(v, (p.y - pull.p0.y) / SHEET_H * 1000 / LV_MAX(20u, all)) : v;
    const bool down = let_go && (flick > STY_SHEET_FLICK || (pull.p > STY_SHEET_GO && flick > -.25f)); if (way_plain()) { quick_let(down, v); return; } if (!fm.on) return; if (down) { film_run(true, v); return; }
    shot_rows(1, 0); fm.home = true; came.how = CAME_NOWHERE; high_again(); film_run(false, v);   /* back over that page, which is made anew */
}
/* Moving the marbles: a finger can drag a marble anywhere; the others make room. Let go, it drops back
   to the pile, or slides first if it was thrown. Only a quick tap presses it: let go within 0.4 s, having moved less than 10 px. A drag never presses. */
static lv_point_t mm_p0, mm_grab, mm_pl; static uint32_t mm_t0, mm_tl; static bool mm_dragging;
static float mm_fvx, mm_fvy;                           /* the finger's speed, smoothed, for the throw */
static void mm_word(const menu_item *it, int i); static void mm_loose(void);
static void signs_again(void) { for (int i = 0; mm_scr && mm_scr == lv_screen_active() && i < mm_n; i++) if (mm[i].sign) mm_word(&mm_items[i], i); }
static void sign_tap(int k, lv_point_t p, lv_event_t *e) {
    menu_item one = mm_items[k]; if (one.asks && one.asks()) { mm_open(k, e); return; }
    if (one.over && !one.over()) return; if (one.pick_n) { if (one.at() < 0) return; one.arg = sign_choice(mm[k].b, p.x); }
    menu_go(&one, e); signs_again();
}
static bool ap_finger(lv_event_code_t c);
static void mm_touch(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *o = lv_event_get_target(e);
    int k = -1; for (int i = 0; i < mm_n; i++) if (mm[i].b == o) k = i;
    if (k < 0) return;
    mm_ball *b = &mm[k]; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p);
    if (b->still) {
        if (code == LV_EVENT_PRESSED) { mm_t0 = lv_tick_get(); pull_was = false; } const bool open = mm_scr == ap_scr, moved = open && ap_finger(code), was = pull.on; if (!open) pull_ev(e);
        if (code == LV_EVENT_RELEASED && !moved && !was && !pull_was && !fm.on && lv_tick_elaps(mm_t0) < 600) mm_open(k, e); return;
    }
    if (b->rim || b->home) {                                /* at the edge, or in the arc: a tap opens it */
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
        if (!mm_dragging && (LV_ABS(p.x - mm_p0.x) + LV_ABS(p.y - mm_p0.y) < 10 || foot_waits())) return;
        if (!mm_dragging) { mm_loose(); mm_dragging = true; mm_brake = false; for (int i = 0; i < mm_n; i++) mm[i].pinned = false; b->held = true; lv_obj_remove_state(o, LV_STATE_PRESSED); }
        float nx = p.x - mm_grab.x, ny = p.y - mm_grab.y, ox, oy; const float by = edge_past(nx - LCD_R, ny - LCD_R, b->r, LCD_R, &ox, &oy);
        if (by > 0) { nx -= ox * by; ny -= oy * by; }   /* kept on the screen */
        { float ux, uy; const float deep = arc.bar && !mm_drops ? LCD_R * circles_floor((nx - LCD_R) / LCD_R, (ny - LCD_R) / LCD_R, b->r / LCD_R, circles_gap(), BAR_FLOOR, &ux, &uy) : 0; if (deep > 0) { nx += ux * deep; ny += uy * deep; } }   /* and above the home bar */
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
/* Marble words in normal case by default; Settings > General > Developer > Capitals can switch them to capitals (key "caps") */
static int set_caps = SET_DEF_CAPS;
static void mm_screen_press(lv_event_t *e) {
    if (lv_event_get_target(e) != mm_scr) return;
    if (lv_event_get_code(e) == LV_EVENT_SHORT_CLICKED) { lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (hypotf(p.x - pull.p0.x, p.y - pull.p0.y) < STY_MAP_F_START * LCD_R) him_tapped(p); return; }   /* a finger that goes by is no tap on him */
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
   does is left out (Software update in a build without Wi-Fi), and so is one that needs a part this board hasn't got (boards.c). */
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
                    out[n] = (menu_item){ LT(sc->items[i].label), does[j].go, does[j].arg, NULL, 0, 0, (uint8_t)(sc->items[i].ci + 1), sc->items[i].inv };
                    if (sc->items[i].state[0] && does[j].on) { out[n].here = true; out[n].box = sc->items[i].box; out[n].row = sc->items[i].row; for (int u = 0; u < nd && sc->items[i].under; u++) if (!strcmp(does[u].id, sc->items[i].under)) out[n].over = does[u].on; out[n].on = does[j].on; out[n].asks = does[j].asks; }
                    if (sc->items[i].pick_n && does[j].at) { out[n].here = true; out[n].at = does[j].at; out[n].pick = sc->items[i].pick; out[n].pick_n = sc->items[i].pick_n; out[n].why = LT(sc->items[i].why); out[n].says = sc->items[i].says; } out[n].r = sc->items[i].r;
                    if (sc->items[i].sign) { out[n].here = true; out[n].sign = sc->items[i].sign; } out[n].edge = sc->items[i].edge; out[n].arc = sc->items[i].arc; out[n].id = sc->items[i].id; out[n].of = sc;
                    n++;
                }
                break;
            }
    return n;
}
static const char *menu_title(const char *key) {           /* the screen's title from the file, the word itself: it can be kept */
    const menu_screen *sc = menu_find(key); crash_page(key); const char *const t = sc ? LT(sc->title) : ""; return t[0] ? t : NULL;
}
#define MENU_N(a) ((int)(sizeof (a) / sizeof (a)[0]))
#define MENU_TITLE_SINKS 13
#define MENU_TITLE_EDGE 1.04f                               /* its corners may come so much nearer to the edge than a text's */
#define PAGE_NAME_TOP (58 + EYES_GAP)                                    /* where the name of every page begins, under his eyes */
#define SIGNS_TOP (STY_SIGNS_TOP + EYES_GAP / (float)LCD_R)                /* the first row of switches under it: lower by the same air as the name */
#define LIST_TOP (STY_SIGNS_LIST_TOP + EYES_GAP / (float)LCD_R)            /* and the first of a list */
#define PAGE_NAME_LOW (98 + EYES_GAP)                                    /* and where he stands under something that comes in from above */
#define MENU_TITLE_Y (68 + EYES_GAP)                                     /* a menu title's middle line, from the top of the glass */
/* Where a page's title stands in one row, clear of the shaded edge: a bit lower than y first, then in smaller letters */
/* The name of a page: one place and one lettering wherever it stands, on a page of circles, of switches or of wheels. As large as its row under his eyes has room for */
static void name_place(words_t *t, const char *title) {
    static const lv_font_t *const step[] = { &lv_font_montserrat_24, &lv_font_montserrat_20, &lv_font_montserrat_18 }; *t = (words_t){ 0 }; snprintf(t->text, sizeof t->text, "%s", title); t->x = LCD_R;
    for (int k = 0; k < 3; k++) { t->font = step[k]; words_size(t); t->y = PAGE_NAME_TOP + t->h * .43f; if (.93f * LCD_R - corner_far(0, t->y - LCD_R, t->w, t->h * .86f) >= .05f * LCD_R) break; }
}
static int title_at(const char *title, int gap, int y, const lv_font_t **f) {
    static const lv_font_t *const steps[] = { &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16 };
    for (int k = 0;; k++) {
        lv_point_t z; lv_text_get_size(&z, title, *f = steps[k], gap, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
        for (int at = y; at < y + MENU_TITLE_SINKS; at++) if (z.x / 2.0f <= rows_half(at - LCD_R, z.y * .3f, LCD_R * MENU_TITLE_EDGE)) return at;
        if (k == 2) return y + MENU_TITLE_SINKS;
    }
}
static lv_obj_t *menu_heading_at(lv_obj_t *s, const char *title, int top) {   /* on a page that lays itself out: the same name as on every page of circles. top: where, on a page whose top is taken; under 0: at its place */
    static words_t q; name_place(&q, lettered(title)); lv_obj_t *t = headline(s, q.text, q.font, 2 * LCD_R); lv_obj_remove_flag(t, EVEN_ROWS); lv_obj_set_style_text_color(t, LIGHT, 0);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, top < 0 ? (int)lrintf(q.y - q.h / 2) : top);
    return t;
}
static lv_obj_t *menu_heading(lv_obj_t *s, const char *title) { return menu_heading_at(s, title, -1); }
static menu_item menu_back(void (*go)(lv_event_t *)) { return (menu_item){ W_COMMON_BACK, go, 0 }; }   /* the dome, as a left arrow */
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
/* The choices of a menu that are not here (only on the web, or no part for it on this board) keep their colors too, so that each one that is here has the same color on every puck */
static void mm_missing(const menu_item *it, const menu_screen **of, int *at) {
    if (!it->of) return;
    if (*of != it->of) { *of = it->of; *at = 0; }
    for (; *at < it->of->n; ) { const menu_look *q = &it->of->items[(*at)++]; uint32_t c[2]; if (q->id == it->id) return; if (!q->acts && !q->arc) mm_look(q->ci, q->inv, c); }
}
enum { F_BROW, F_LASH, F_NOSE, F_MOUTH, F_TIE, F_PHONES, F_HAT, F_HAIR, F_EARS, F_HANDS, F_N };   /* his hands only come into his show */
static const char *const FACE_KEY[F_N] = { "brow", "lash", "nose", "mouth", "tie", "headphones", "hat", "hair", "ears", "hands" };
static int face_set[F_N] = { SET_DEF_BROW, SET_DEF_LASH, SET_DEF_NOSE, SET_DEF_MOUTH, SET_DEF_TIE, SET_DEF_HEADPHONES, SET_DEF_HAT, SET_DEF_HAIR, SET_DEF_EARS, SET_DEF_HANDS };
static void him_again(void), own_eyes(void);
static int av_who = SET_DEF_AV_WHO, av_parts = SET_DEF_AV_PARTS, set_clock = SET_DEF_SHOW_CLOCK, clock_face = SET_DEF_CLOCK_FACE, clock_secs = SET_DEF_SECS, set_secs = SET_DEF_SHOW_SECS, clock_glide = SET_DEF_GLIDE;   /* Settings > Display > Screensaver, as shared/settings.js has them: what it shows, which parts the avatars have on, a bit for each box of shared/menu.js parts, whether whoever it is stands in a clock, which clocks, how they show the seconds, whether they do, and whether those glide */
static bool saver_him = SET_DEF_SHOW_FACE;                   /* Show avatar */
static int saver_who(void) { return saver_him ? av_who : -1; }   /* under 0: nobody */
static int clock_way(void) { return ROOMY && set_clock && clock_known() ? clock_face + 1 : 0; }
static bool him_talks, hv_bare;                                      /* as the guide he has a small mouth of his own */
static lv_obj_t *him_for;                                   /* the screen he stands on, or is being put on */
static bool face_on(int k) { return false; }                /* on the pages he is his two eyes; all of him is for his show, the screensaver */
static float face_top(void) { return face_on(F_BROW) ? STY_FACE_TOPS_BROW : face_on(F_LASH) ? STY_FACE_TOPS_LASH : STY_FACE_TOPS_EYE; }
static him_has him_face_has(void) { return (him_has){ .brow = face_on(F_BROW), .lash = face_on(F_LASH), .nose = face_on(F_NOSE), .mouth = face_on(F_MOUTH) }; }
static unsigned him_owns(void) { return (face_set[F_TIE] ? HIM_TIE : 0) | (face_set[F_PHONES] ? HIM_PHONES : 0) | (face_set[F_HAT] ? HIM_HAT : 0) | (face_set[F_HAIR] ? HIM_HAIR : 0) | (face_set[F_EARS] ? HIM_EARS : 0); }   /* what is set: in his show */
static unsigned him_wears(void) { return 0; }               /* what he wears on a page: nothing */
static float face_low(void) { return face_on(F_MOUTH) ? STY_FACE_BOTTOMS_MOUTH : face_on(F_NOSE) ? STY_FACE_BOTTOMS_NOSE : STY_FACE_BOTTOMS_EYE; }
/* ---------------- where a screen's circles stand ----------------
   Nothing has a place of its own: the ones at the edge roll in first, then the ones inside fall between them, always the same way (circles.c). Then the
   screen's name goes as near the middle, and as big, as they leave room for. If there is none, the ones inside get a little smaller and it is done again. */
#define MM_SIZE(n, i) ((n) <= 7 ? mm_sizes[(n) - 1][i] : 26)
static const uint8_t mm_sizes[7][7] = { { 60 }, { 60, 44 }, { 56, 42, 34 }, { 54, 40, 34, 28 }, { 52, 38, 32, 28, 25 }, { 50, 36, 31, 27, 24, 22 }, { 48, 35, 30, 27, 24, 22, 20 } };
/* A name inside a circle of radius r px: in as few rows as fit, each of them clear of the edge; answers how big the circle has to be for it. r 0: the smallest there is */
static float name_in(words_t *q, const char *name, const lv_font_t *f, float r) {
    static EXT_RAM_BSS_ATTR char way[WAYS][64]; const int ways = words_breaks(name, way, WAYS), lh = lv_font_get_line_height(f); float best = 1e9f;
    for (int k = 0; k < ways; k++) {
        float w[4] = { 0 }; int rows = 0; for (const char *p = way[k]; rows < 4; ) { const char *e = strchr(p, '\n'); lv_point_t z; char t[64]; snprintf(t, sizeof t, "%.*s", e ? (int)(e - p) : 63, p); lv_text_get_size(&z, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); w[rows++] = z.x; if (!e) break; p = e + 1; }
        float far = 0; for (int i = 0; i < rows; i++) far = LV_MAX(far, corner_far(0, (i - (rows - 1) / 2.0f) * lh, w[i], .72f * lh)); far = words_hold(far);
        if (far < best) { best = far; if (q) { q->font = f; memcpy(q->text, way[k], sizeof way[k]); } } if (r > 0 && best <= r) break;
    }
    return best;
}
#define COIN_LEAST 24.6f                                    /* its ticker, in the smallest letters there are, clear of its edge */
static float mm_tight = 1;                                  /* how much smaller than usual the smallest may be, on a screen with more circles than fit (map_lay) */
static int mm_least(const menu_item *it) {                  /* big enough for all of its name at 16 pt, and never tiny */
    if (it->icon) return 0; static EXT_RAM_BSS_ATTR struct { uint32_t of; int r; } had[64]; const bool steps = it->of && it->of->steps; uint32_t h = 2166136261u ^ (uint32_t)(set_caps != 0) ^ (uint32_t)steps << 1; for (const char *p = it->label; *p; p++) h = (h ^ (uint8_t)*p) * 16777619u; if (!h) h = 1;
    typeof(had[0]) *const c = &had[h % 64]; if (c->of != h) { char up[64]; name_caps(up, sizeof up, it->label); c->r = (int)ceilf(name_in(NULL, up, strlen(up) > 7 && !strchr(up, ' ') ? steps ? &lv_font_montserrat_12 : &lv_font_montserrat_14 : steps ? &lv_font_montserrat_14 : &lv_font_montserrat_16, 0)); c->of = h; } return LV_MAX(c->r, (int)lrintf((it >= sim_items && it < sim_items + 8 ? MENU_SIM_LEAST : STY_MAP_WORDS_LEAST) * mm_tight * LV_MIN(1.0f, look_fill()) * LCD_R));
}
static EXT_RAM_BSS_ATTR menu_item set_items[MM_MAX];
#ifndef MENU_SETTINGS_INSIDE_NOW
#define MENU_SETTINGS_INSIDE_NOW MENU_SETTINGS_INSIDE
#endif
static float mm_share(const menu_item *items) { return items == set_items ? MENU_SETTINGS_INSIDE_NOW : items == sim_items ? STY_SIM_INSIDE : items[0].of && items[0].of->inside > 0 ? items[0].of->inside : STY_MAP_INSIDE; }   /* how much of the glass the ones inside take together; Settings is fuller (shared/menu.js inside) */
static float map_open(const menu_item *items, int n);
/* A menu whose circles get smaller one after another, in even steps, as large as the glass allows: the clearest steps with which each still holds its name (shared/styles.js map step) */
static bool mm_steps(const menu_item *items, int n, float *out) {
    if (!n || !items[0].of || !items[0].of->steps) return false; int at[MM_MAX], m = 0; for (int i = 0; i < n; i++) { out[i] = 0; if (!is_sign(&items[i]) && !in_arc(&items[i]) && !items[i].arc && !items[i].edge) at[m++] = i; }
    const float open = map_open(items, n), fill = look_fill(); for (float q = 1 - STY_MAP_STEP; ; q += .01f) {
        const bool last = q > 1 - STY_MAP_STEP_LEAST; float sum = 0, r = 1, had = 1e6f; for (int j = 0; j < m; j++, r *= q) sum += r * r; bool ok = true; r = LV_MIN(STY_MARBLE_MAX_R / (float)LCD_R, sqrtf(STY_MAP_STEP_INSIDE * open / LV_MAX(1.0f, sum))) * LCD_R * fill;
        for (int j = 0; j < m; j++, r *= q) { const float least = mm_least(&items[at[j]]); ok &= r + STY_MAP_STEP_GIVE * LCD_R >= least; out[at[j]] = had = LV_MIN(had, LV_MAX(r, least)); } if (ok || last) return true;
    }
}
static void mm_radii(const menu_item *items, int n, float *out) {   /* the ones that lie inside, by their place in the list, together their share of the glass */
    if (mm_steps(items, n, out)) return; float area = 0; int prev = 999, m = n, j = 0; for (int i = 0; i < n; i++) m -= is_sign(&items[i]); const bool alike = m < n || (n && items[0].of && items[0].of->alike);   /* the signs have rows of their own, and the circles under them are all alike */
    for (int i = 0; i < n; i++) if (!is_sign(&items[i]) && !in_arc(&items[i]) && !items[i].arc && !items[i].edge) { const float r = items == sim_items ? 60 - 5 * j : items[i].r ? items[i].r : alike ? 40 : MM_SIZE(m, j); area += r * r; j++; } j = 0;
    const float open = area > 0 ? map_open(items, n) : 1, grow = LV_MAX(sqrtf(open), sqrtf(mm_share(items) * open * LCD_R * LCD_R / LV_MAX(1.0f, area)));   /* Never this full; room to move without jostling */
    const float fill = look_fill(); int coins = 0, coin = 0; for (int i = 0; i < n; i++) coins += (items[i].icon || items[i].drops) && !items[i].r;
    for (int i = 0; i < n; i++) {
        if ((items[i].icon || items[i].drops) && !items[i].r) { out[i] = LV_MIN(STY_COINS_BASE, sqrtf(STY_COINS_SHARE / coins)) * (1 + (STY_COINS_BIGGEST - 1) * (coins > 1 ? 1 - coin / (coins - 1.0f) : 1)) * LCD_R * fill; if (items[i].icon) out[i] = LV_MAX(out[i], COIN_LEAST); coin++; continue; }   /* coins: as much of the glass together, however many; the first the biggest */
        if (is_sign(&items[i]) || in_arc(&items[i]) || items[i].arc || items[i].edge) { out[i] = 0; continue; }
        if (items == sim_items) { out[i] = LV_MAX((int)lrintf(LV_MIN((60 - 5 * j) * sqrtf(mm_share(items) * open * LCD_R * LCD_R / area), STY_MARBLE_MAX_R) * fill), mm_least(&items[i])); j++; continue; }   /* the Simulator's are nearly alike, so that each setting shows on all of them */
        if (alike) { int k = 0, seed = 0; for (int q = 0; q < n; q++) if (!is_sign(&items[q]) && !in_arc(&items[q]) && !items[q].arc && !items[q].edge && !items[q].r) { if (!k++) for (const char *c = items[q].label; c && *c; c++) seed += *c; } const int rank = (j++ + seed) % LV_MAX(k, 1);   /* under rows of switches no two are the same size, and which is the biggest goes by the page */
            const int r = (int)lrintf(LV_MIN(STY_MAP_ALIKE_MOST * LCD_R, 40 * 1.4f * grow) * fill * (1 - STY_MAP_ALIKE_STEP * rank)); out[i] = items[i].r ? LV_MAX(items[i].r, mm_least(&items[i])) : LV_MAX(r, mm_least(&items[i])); continue; }
        int r = LV_MIN((int)lrintf(MM_SIZE(m, j++) * grow * fill), (int)(STY_MARBLE_MAX_R * fill));   /* None bigger than halfway between I have a seed phrase and the old Create a seed phrase */
        r = LV_MIN(r, prev); prev = r; r = LV_MAX(r, mm_least(&items[i])); out[i] = items[i].r ? LV_MAX(items[i].r, mm_least(&items[i])) : r;
    }
}
static EXT_RAM_BSS_ATTR struct { float x[MM_MAX], y[MM_MAX], r[MM_MAX]; circle_fall fall; words_t head, foot; float eye; bool bare; } lay;   /* bare: it has no bottom arc, as Home; fall: the way the ones inside come down, in radii */
#define SPOTS (29 * 41)
static float head_top;                                      /* nothing of the block stands higher than this */
static bool head_mid;                                       /* only on the middle line from top to bottom: his eyes on Home, which are never to one side */
/* Room for a block w by h pixels: the spot nearest the middle that is clear of every circle, or nothing */
#if ROOMY
static EXT_RAM_BSS_ATTR struct { float x, y; } head_spots[SPOTS]; static bool head_spots_made;
static int spot_order(const void *a, const void *b) { const float *p = a, *q = b, d = hypotf(p[0] * 1.6f, p[1]) - hypotf(q[0] * 1.6f, q[1]); return d < 0 ? -1 : d > 0; }
static bool head_room(int n, float w, float h, float air, float *x, float *y) {
    if (!head_spots_made) { int k = 0; for (int i = -14; i <= 14; i++) for (int j = -20; j <= 20; j++) { head_spots[k].x = i * .04f; head_spots[k++].y = j * .04f - .02f; } qsort(head_spots, k, sizeof head_spots[0], spot_order); head_spots_made = true; }
    float ax, ay, ar; bar_stand(0, &ax, &ay, &ar);
    for (int s = 0; s < SPOTS; s++) {
        const float X = LCD_R + head_spots[s].x * LCD_R, Y = LCD_R + head_spots[s].y * LCD_R; if (head_mid && head_spots[s].x != 0) continue; if (Y - h / 2 < head_top || .93f * LCD_R - corner_far(X - LCD_R, Y - LCD_R, w, h) < air) continue;
        #define FAR(cx, cy, r) (hypotf(LV_MAX(0.0f, fabsf((cx) - X) - w / 2), LV_MAX(0.0f, fabsf((cy) - Y) - h / 2)) - (r))
        bool ok = (lay.bare || FAR(ax, ay, ar) >= air); for (int i = 0; i < n && ok; i++) if (lay.r[i] > 0) ok = FAR(lay.x[i], lay.y[i], lay.r[i]) >= air;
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
    float ax, ay, ar; bar_stand(0, &ax, &ay, &ar); const int W = (int)lrintf(w * 20), H = (int)lrintf(h * 20); struct { float x, y, r; int X, Y; int32_t in, out; } c[MM_MAX + 2]; int m = 0;
    for (int i = -1; i < n; i++) if (i < 0 ? !lay.bare : lay.r[i] > 0) { c[m].x = i < 0 ? ax : lay.x[i]; c[m].y = i < 0 ? ay : lay.y[i]; c[m].r = i < 0 ? ar : lay.r[i]; const int R = (int)lrintf((c[m].r + air) * 40); c[m].X = (int)lrintf(c[m].x * 40); c[m].Y = (int)lrintf(c[m].y * 40); c[m].in = LV_MAX(0, R - 2) * LV_MAX(0, R - 2); c[m++].out = (R + 2) * (R + 2); }
    const int edge = (int)lrintf((.93f * LCD_R - air) * 40);
    for (int s = 0; s < SPOTS; s++) {
        if (head_mid && head_spots[s].i) continue;
        const int X = LCD_R * 40 + head_spots[s].i * 288, Y = LCD_R * 40 + head_spots[s].j * 288 - 144, ex = LV_ABS(X - LCD_R * 40) + W, ey = LV_ABS(Y - LCD_R * 40) + H, e2 = ex * ex + ey * ey; if (e2 > (edge + 2) * (edge + 2)) continue;
        const float fx = LCD_R + head_spots[s].i * .04f * LCD_R, fy = LCD_R + (head_spots[s].j * .04f - .02f) * LCD_R; if (fy - h / 2 < head_top) continue; if (e2 > (edge - 2) * (edge - 2) && .93f * LCD_R - corner_far(fx - LCD_R, fy - LCD_R, w, h) < air) continue;
        bool ok = true; for (int i = 0; i < m && ok; i++) {
            const int dx = LV_MAX(0, LV_ABS(c[i].X - X) - W), dy = LV_MAX(0, LV_ABS(c[i].Y - Y) - H), d2 = dx * dx + dy * dy;
            ok = d2 >= c[i].out || (d2 > c[i].in && hypotf(LV_MAX(0.0f, fabsf(c[i].x - fx) - w / 2), LV_MAX(0.0f, fabsf(c[i].y - fy) - h / 2)) - c[i].r >= air);
        }
        if (ok) { *x = fx; *y = fy; return true; }
    }
    return false;
}
#endif
typedef struct tab_row tab_row; static const tab_row *foot_tabs; static int foot_tabs_n;   /* and one whose first lines under its name are in columns says so here: so many lines of foot are left empty for them (foot_columns) */
static void tabs_foot(lv_obj_t *on, const lv_font_t *f, float top, float gap);
static int foot_gap, foot_air;                             /* and one with short lines, each for itself, gives them more air, in pixels between two */
static const lv_font_t *foot_font, *foot_next;             /* a page with many lines under its name writes them smaller: it says so in foot_next before it is made */
static void foot_wrap(words_t *q, const char *t, int w) {   /* a line under a title, in rows about as long as each other and no wider than w */
    q->font = foot_font ? foot_font : &lv_font_montserrat_18; q->gap = foot_gap; snprintf(q->text, sizeof q->text, "%s", t); rows_at o = { .R = 1e6f, .lh = 1, .most = w };
    for (char *p = q->text; *p;) { char *const nl = strchr(p, '\n'), *const end = nl ? nl : p + strlen(p); rows_break(p, end, q->font, 0, &o); p = nl ? end + 1 : end; } words_size(q);   /* each line that was given as one */
}
static bool head_any, head_low;                             /* any: a page without room for its name at its place, under his eyes: anywhere then; low: something comes in from above there, and he stands under it */
static bool head_there(int n, float w, float h, float air, float *x, float *y) {   /* the same as head_room, at the one place that every page's name has */
    if (head_any) return head_room(n, w, h, air, x, y); const float X = LCD_R, Y = (head_low ? PAGE_NAME_LOW : PAGE_NAME_TOP) + h / 2; if (.93f * LCD_R - corner_far(0, Y - LCD_R, w, h) < air) return false;
    for (int i = 0; i < n; i++) if (lay.r[i] > 0 && FAR(lay.x[i], lay.y[i], lay.r[i]) < air) return false; *x = X; *y = Y; return true;
}
static bool head_fits(int n, const char *title, const char *foot) {
    lay.head.text[0] = lay.foot.text[0] = 0; lay.eye = 0; float x, y;
    if (!title) return true;
    static const lv_font_t *const step[] = { &lv_font_montserrat_24, &lv_font_montserrat_20, &lv_font_montserrat_18 }; static EXT_RAM_BSS_ATTR char way[WAYS][64]; const int ways = words_breaks(title, way, WAYS);
    for (int w = 0; w < LV_MIN(ways, 4); w++) for (int f = 0; f < 3; f++) {
        words_t t = { .font = step[f] }; memcpy(t.text, way[w], sizeof way[w]); words_size(&t); words_t u = { 0 }; static const int wrap[3] = { 250, 210, 170 };
        for (int k = 0; k < (foot ? 3 : 1); k++) {
            if (foot) foot_wrap(&u, foot, wrap[k]);
            const float W = LV_MAX(t.w, u.w), H = t.h * .86f + (foot ? 4 + u.h : 0); if (!head_there(n, W, H, .05f * LCD_R, &x, &y)) continue;
            t.x = u.x = x; t.y = y - H / 2 + t.h * .43f; u.y = y + H / 2 - u.h / 2; lay.head = t; if (foot) lay.foot = u; return true;
        }
    }
    return false;
}
static bool eyes_fit(int n) {                                /* Home: he in the middle, as big as the circles leave room for, with all that he has on */
    const him_has h = him_face_has(); const unsigned on = him_wears(); const float up = him_up(h, on), low = LV_MAX(him_down(h, on), GD_MOUTH_LOW),   /* there is room for the small mouth he speaks with */
        out = him_out(on); lay.head.text[0] = lay.foot.text[0] = 0;
    for (int words = 1; words >= 0; words--) for (float r = on ? LV_MIN(STY_MAP_EYES * LCD_R, STY_FACE_EYE_PX) : STY_MAP_EYES * LCD_R; r >= 9; r -= 1) {   /* words: with room for them over all of him */
        const float a = up * r, b = low * r; float x, y; head_top = words ? LCD_R + GD_HOME_FOOT : 0; head_mid = true; const bool ok = head_room(n, 2 * out * r, a + b, .05f * LCD_R, &x, &y); head_top = 0; head_mid = false; if (!ok) continue;
        lay.eye = r; lay.head.x = x; lay.head.y = y + (a - b) / 2; return true;
    }
    return false;
}
static float mm_in[MM_MAX];                                 /* how much further in one at the edge comes, for its name (map_edges) */
static int map_circles(const menu_item *items, int n, const float *r, float small, circle_at *c, int *at) {   /* what circles_settle is asked; at: which row each one is */
    int m = 0; memset(c, 0, MM_MAX * sizeof *c);
    for (int i = 0; i < n; i++) {
        if (in_arc(&items[i]) || is_sign(&items[i])) continue;
        if (items[i].arc) { c[m].r = STY_ARC_R; c[m].above = true; } else if (items[i].edge) c[m].edge = items[i].edge * (mm_in[i] > 1 ? mm_in[i] : 1); else c[m].r = LV_MAX(r[i] * small, LV_MAX(mm_least(&items[i]), items[i].r ? items[i].r * .85f : items[i].icon ? COIN_LEAST : items == sim_items ? 0 : 24 * LV_MIN(1.0f, look_fill()))) / LCD_R; at[m++] = i;
    }
    if (m && !at[0] && items[0].of && items[0].of->leads) for (int j = 1; j < m; j++) if (!c[j].above && !(c[j].edge > 0)) c[0].r = LV_MAX(c[0].r, c[j].r * STY_MAP_LEADS);
    lay.bare = false; for (int i = 0; i < n; i++) lay.bare |= items[i].arc == 1; c[0].bare = lay.bare; return m;
}
static float map_open(const menu_item *items, int n) { float r[MM_MAX] = { 0 }; circle_at c[MM_MAX]; int at[MM_MAX]; return LV_MIN(1.0f, circles_open(c, map_circles(items, n, r, 1, c, at)) / .7f); }   /* where many peek in there is less room inside, and the ones there are smaller for it */
static bool map_soon(const menu_item *items, int n, float small) { float r[MM_MAX]; circle_at c[MM_MAX]; int at[MM_MAX]; mm_radii(items, n, r); return circles_soon(c, map_circles(items, n, r, small, c, at)); }   /* a screen that may be opened next */
/* The signs' places, in the list's own order: rows of three, or a list. The name goes at the top, and the circles have what is left under them. layFor in js/circle.js */
static float sign_row = STY_SIGNS_ROW;                     /* from one row to the next, less on a page that is full */
static int sign_rows(const menu_item *items, int n, float *low) {
    int all = 0, k = 0; bool tall = false, list = false; for (int i = 0; i < n; i++) if (is_sign(&items[i])) { all++; tall |= items[i].says != NULL || (items[i].label && strchr(items[i].label, '\n')); list |= items[i].row; } if (!all) return 0;
    if (list) {                                             /* those that have no row of their own there stand side by side */
        float y = LIST_TOP + (items[0].row == ROW_MIDDLE ? STY_SIGNS_LIST_LOWER : 0), was = y; for (int i = 0; i < n; i++) if (is_sign(&items[i])) { int a = i, b = i; if (!items[i].row) { while (a && is_sign(&items[a - 1]) && !items[a - 1].row) a--; while (b + 1 < n && is_sign(&items[b + 1]) && !items[b + 1].row) b++; } lay.x[i] = LCD_R * (1 + (i - (a + b) / 2.0f) * STY_SIGNS_LIST_BESIDE); lay.y[i] = LCD_R * (1 + y); lay.r[i] = 0; was = y; if (i == b) y += items[i].row ? STY_SIGNS_LIST_ROW : STY_SIGNS_LIST_HIGH; }
        *low = was + STY_SIGNS_LIST_UNDER; return all;
    }
    const int rows = (all + STY_SIGNS_ACROSS_N - 1) / STY_SIGNS_ACROSS_N, each = STY_SIGNS_ACROSS_N;   /* what is over stands in the middle of the last row, where no circle climbs */
    for (int i = 0; i < n; i++) if (is_sign(&items[i])) { const int row = k / each, m = LV_MIN(each, all - row * each), c = k++ - row * each; lay.x[i] = LCD_R + (c - (m - 1) / 2.0f) * (m > 2 ? STY_SIGNS_X3 : rows > 1 ? STY_SIGNS_X2 : STY_SIGNS_X2_ONE) * LCD_R; lay.y[i] = LCD_R + (SIGNS_TOP + row * sign_row) * LCD_R; lay.r[i] = 0; }
    *low = SIGNS_TOP + (rows - 1) * sign_row + STY_SIGNS_UNDER + (tall ? .09f : 0); return all;
}
static bool sign_fits(int n, const char *title, const char *foot, int signs, float low) {   /* do the circles leave the signs alone, and the line under them? */
    lay.head = lay.foot = (words_t){ 0 }; lay.eye = 0; if (title) name_place(&lay.head, title);
    if (foot) { words_t *const u = &lay.foot; foot_wrap(u, foot, 290); u->x = LCD_R; u->y = LCD_R * (1 + low) + u->h / 2 + 2; low += (u->h + 6) / LCD_R; }
    const float wide = signs > 1 ? STY_SIGNS_WIDE : STY_SIGNS_WIDE / 2;
    for (int i = 0; i < n; i++) if (lay.r[i] > 0) { const float x = lay.x[i] / LCD_R - 1, y = lay.y[i] / LCD_R - 1, r = lay.r[i] / LCD_R; if (y - r <= low - .01f && y <= 1 && hypotf(LV_MAX(0.0f, fabsf(x) - wide), LV_MAX(0.0f, y - low)) <= r) return false; }
    return true;
}
static bool locks_now(void) { return pn.on && !pn.locked; }   /* there is a PIN, so Settings has the lock that locks at once */
static bool map_try(const menu_item *items, int n, const char *title, const char *foot, bool eyes) {
    float r[MM_MAX], low = 0; mm_tight = 1; const int signs = sign_rows(items, n, &low); mm_radii(items, n, r); float small = 1, had = -1;
    for (int k = 0; k < (set_size > SET_DEF_SIZE ? 20 : 12); k++, small *= .95f) {
        circle_at c[MM_MAX]; int at[MM_MAX]; int m; float sum; for (;;) { m = map_circles(items, n, r, small, c, at); sum = 0; for (int j = 0; j < m; j++) sum += c[j].r; if (sum != had || mm_tight < .5f) break; mm_tight *= .95f; }   /* none got smaller any more: then the smallest may be smaller too, down to what their names need */
        if (sum == had) break; had = sum; for (int i = 0; i < n; i++) lay.r[i] = 0;
        #ifdef MAP_TIME
        MAP_TIME(title, m, k);
        #endif
        circles_settle(c, m, &lay.fall); lay.fall.over = m && at[0] >= 0 && items[0].of && items[0].of->leads && (c[0].x < 0) != (cs.turned != 0);
        if (lay.fall.over) for (int j = 0; j < m; j++) c[j].x = -c[j].x;   /* the page's next step lies on the right, or on the left for a left hand */
        for (int j = 0; j < m; j++) if (at[j] >= 0) { lay.x[at[j]] = LCD_R + c[j].x * LCD_R; lay.y[at[j]] = LCD_R + c[j].y * LCD_R; lay.r[at[j]] = c[j].r * LCD_R; }
        bool all = true; for (int j = 0; j < m; j++) if (!(c[j].d > 0) && !c[j].above) all &= hypotf(c[j].x, c[j].y) + c[j].r < 1.02f;   /* one that found no way in would be missing */
        if (items == sim_items) for (int j = 0; j < m; j++) all &= c[j].y - c[j].r > STY_SIM_CLEAR;   /* under its settings */
        if (items == set_items && locks_now()) for (int j = 0; j < m; j++) all &= hypotf(c[j].x, c[j].y - STY_PIN_NOW_Y) > c[j].r + STY_PIN_NOW_CLEAR;   /* beside the lock */
        if (all && (signs ? sign_fits(n, title, foot, signs, low) : eyes ? eyes_fit(n) : head_fits(n, title, foot))) return true;
    }
    return false;
}
static const lv_font_t *const EDGE_FONTS[] = { &lv_font_montserrat_18, &lv_font_montserrat_16 };
static bool map_edges(const menu_item *items, int n, const char *title, const char *foot, bool eyes) {   /* one that peeks in comes further in where its name has no room between the shaded edges, as in js/circle.js layFor */
    bool ok = map_try(items, n, title, foot, eyes);
    for (int k = 0; ok && k < 6; k++) {
        bool more = false; char up[64]; words_t q;
        for (int i = 0; i < n; i++) if (items[i].edge && !items[i].arc && !is_sign(&items[i]) && items[i].label) { name_caps(up, sizeof up, items[i].label); if (up[0] && !words_in(&q, up, EDGE_FONTS, 2, lay.x[i], lay.y[i], lay.r[i], lay.x[i], lay.y[i], lay.r[i], false)) { mm_in[i] = LV_MAX(1.0f, mm_in[i]) * 1.07f; more = true; } }
        if (!more) break; ok = map_try(items, n, title, foot, eyes);
    }
    memset(mm_in, 0, sizeof mm_in); return ok;
}
static void map_lay(const menu_item *items, int n, const char *title, const char *foot, bool eyes) {
    title = lettered(title); head_any = head_low = false; for (int i = 0; i < n; i++) head_low |= items[i].arc;
    for (look_ease = 100; ; look_ease /= 2) { look_now(); if (map_edges(items, n, title, foot, eyes)) return; head_any = true; const bool any = !eyes && map_edges(items, n, title, foot, eyes); head_any = false; if (any) return; if (look_ease < 10 || (cs.gap <= SET_DEF_GAP && !cs.edge_gap)) break; }
    int signs = 0; for (int i = 0; i < n; i++) signs += is_sign(&items[i]); if (signs > 2 && sign_row == STY_SIGNS_ROW) { sign_row = STY_SIGNS_ROW_FULL; map_lay(items, n, title, foot, eyes); sign_row = STY_SIGNS_ROW; return; }
    #ifdef MAP_FULL
    MAP_FULL(title);                                        /* no room for it all: the test wants none of these */
    #endif
    if (foot) { map_lay(items, n, title, NULL, eyes); return; }
    if (title && !signs) name_place(&lay.head, title);   /* never another page's */
}
/* A marble's words: its name. Again when that changes. */
static void arc_name(lv_obj_t *l, const char *t, float nearer) {   /* the words on the circle above, in the middle of what shows of it; nearer: how much more of it does */
    words_t q = { 0 }; static const lv_font_t *const step[] = { &lv_font_montserrat_18, &lv_font_montserrat_16 }; snprintf(q.text, sizeof q.text, "%s", t); for (int k = 0; k < 2; k++) { q.font = step[k]; words_size(&q); if (q.w <= ARC_ROOM) break; }
    if (strcmp(lv_label_get_text(l), t) || lv_obj_get_style_text_font(l, 0) != q.font) { lv_label_set_text(l, t); lv_obj_set_style_text_font(l, q.font, 0); }
    lv_obj_set_width(l, (int)q.w + 2); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(l, (int)lrintf(DOME_R - q.w / 2) - 1, (int)lrintf(2 * DOME_R - ((1 - STY_ARC_TOP) * LCD_R + nearer) / 2 - q.h / 2));
}
static void mm_word(const menu_item *it, int i) {
    if (mm[i].sign) { sign_again(mm[i].b, set_caps != 0); return; }
    lv_obj_t *b = mm[i].b, *l = lv_obj_get_child(b, 0); int r = (int)lrintf(mm[i].rim || mm_gliding ? mm[i].sr : mm[i].r);   /* as big as it will be: on its way it can be smaller */
    static const lv_font_t *const steps[] = { &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 };   /* the last ones for a long word, as mm_least has it */
    char up[64]; name_caps(up, sizeof up, it->label); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); if (it->icon) lv_label_set_text(l, up);
    if (it->arc) { arc_name(l, up, 0); return; }
    if (mm[i].rim) {                                        /* one at the edge: clear of its own edge and of the glass's */
        words_t q; const mm_ball *m = &mm[i];
        words_in(&q, up, EDGE_FONTS, 2, m->sx, m->sy, m->sr, m->sx, m->sy, m->sr, false); lv_obj_set_width(l, LV_SIZE_CONTENT); lv_label_set_text(l, q.text); lv_obj_set_style_text_font(l, q.font, 0); lv_obj_set_align(l, LV_ALIGN_TOP_LEFT);
        lv_obj_set_pos(l, (int)lrintf(q.x - q.w / 2 - (m->sx - m->sr)), (int)lrintf(q.y - q.h / 2 - (m->sy - m->sr))); return;
    }
    lv_obj_set_width(l, LV_SIZE_CONTENT); lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    if (it->icon) { int k = r >= 70 ? 0 : r >= 50 ? 1 : 2; while (k < 2 && words_hold(corner_far(0, 0, text_w(up, steps[k]), .72f * lv_font_get_line_height(steps[k]))) > r) k++; lv_obj_set_style_text_font(l, steps[k], 0); lv_obj_center(l); return; }
    words_t q = { 0 }; for (int k = r >= 70 ? 0 : r >= 50 ? 1 : 2; k < 5 && name_in(&q, up, steps[k], r) > r; k++) ;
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
static void mm_anew(void) {                                  /* every circle of the page looks another way now: it grows back from a little smaller */
    for (int i = 0; i < mm_n; i++) if (!mm[i].home && !mm[i].sign) { mm[i].r *= STY_CHANGE_ANEW; mm_show_at(&mm[i]); } mm_glide_all(STY_CHANGE_MS); mm_gliding = true; mm_wake();
}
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
    if (!mm_n) return false;
    static uint32_t late; if (!ms) late = 0; if (mm_handed && fs_t0 && lv_tick_elaps(fs_t0) < STY_FIRST_CIRCLES) late = ms;
    ms -= late;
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
    if (u >= 1) { if (mm_falling) for (int i = 0; i < mm_n; i++) mm[i].vx = mm[i].vy = 0; mm_falling = false; if (mm_handed) { mm_handed = false; fs_t0 = 0; } }
    return u < 1;
}
static void home_arc(lv_obj_t *s);
static circle_fall fell; static lv_obj_t *fell_scr;         /* the fall of the screen of circles before this one */
static void eyes_at(float *x, float *y, float *r);
static void scene_of(lv_obj_t *s, scene_t *q) {
    memset(q, 0, sizeof *q); q->scr = s; q->map = s == mm_scr && mm_n > 0; q->arc = q->own = arc.o && arc.scr == s && arc.own && !arc.bare; q->arc_o = q->arc ? arc.o : NULL; q->arc_top = arc_top; q->to = arc.to; q->cb = arc.cb; film_page(s, &q->top, &q->low); if (!q->map) return;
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
static bool door_at(float *x, float *y, float *r) { const int n = mm_door(); if (n < 0 || mm[n].sign || mm[n].r <= 0) return false; *x = mm[n].x; *y = mm[n].y; *r = mm[n].r; return true; }
static void look_door(void) { const int n = mm_door(); if (n >= 0) look_at(mm[n].x, mm[n].y); }
static void film_tapped(lv_obj_t *s, lv_point_t p) {        /* a tap that waited for this screen */
    if (hypotf(p.x - LCD_R, p.y - LCD_R) >= LCD_R || s != lv_screen_active()) return;
    if (s == mm_scr) for (int i = mm_n - 1; i >= 0; i--) { if (mm[i].sign) { lv_area_t a; lv_obj_get_coords(mm[i].b, &a); if (p.x >= a.x1 && p.x <= a.x2 && p.y >= a.y1 && p.y <= a.y2) { sign_tap(i, p, NULL); return; } } else if (!mm[i].home && hypotf(p.x - mm[i].x, p.y - mm[i].y) < mm[i].r) { if (!mm_items[i].here) mm_open(i, NULL); return; } }
}
static int mm_loose_ones(lv_obj_t **o) { int n = 0; for (int i = 0; i < mm_n; i++) if (!mm[i].home) o[n++] = mm[i].b; if (him_stands()) o[n++] = him_stands(); return n; }
/* What lay on a solid home bar goes down to the foot of the glass with its floor. shared/styles.js home_bar sinks, rests.out_ms */
static void bar_floor(void) {
    if (mm_falling || mm_gliding || arr.timer) return; static int looks; const float was = hb.up; hb.up = ease_soft(hb.much); if (set_bar) return; if (hb.up != was) looks = 3;
    else if (looks && mm_scr == arc.scr && !mm_timer) {     /* one that lay there before the bar did, as on a page that is back again */
        for (int i = 0; i < mm_n; i++) { float ux, uy; const mm_ball *const b = &mm[i]; if (!b->home && !b->rim && !b->out && b->in && circles_floor((b->x - LCD_R) / LCD_R, (b->y - LCD_R) / LCD_R, b->r / LCD_R, circles_gap(), BAR_FLOOR, &ux, &uy) > .008f) { looks--; mm_wake(); break; } }
    }
    if (hb.up == was) return; if (mm_scr == arc.scr) mm_wake();
    for (uint32_t i = 0; i < lv_obj_get_child_count(arc.scr); i++) {
        lv_obj_t *const o = lv_obj_get_child(arc.scr, (int32_t)i); if (!lv_obj_has_flag(o, ROUND_RESTS) || lv_anim_get(o, drop_y_cb) || loose.moved == arc.scr) continue; const int r = lv_obj_get_width(o) / 2; const float x = lv_obj_get_x_aligned(o) + r - LCD_R;
        lv_obj_set_y(o, (int)lrintf(mixf(rest_at(x, r, false), rest_at(x, r, true), BAR_FLOOR)) - r);
    }
}
static void mm_loose(void) { if (!mm_falling) return; mm_falling = false; for (int i = 0; i < mm_n; i++) { mm_ball *b = &mm[i]; if (b->rim || b->home) continue; b->in = hypotf(b->x - LCD_R, b->y - LCD_R) + b->r < LCD_R; b->vx = LV_CLAMP(-900, b->vx, 900); b->vy = LV_CLAMP(-900, b->vy, 900); } mm_wake(); }   /* from here on they move by themselves */
/* The round buttons of a page that is no menu: from the moment a finger carries one off until all lie still again they are marbles as well, with the same weight, bounce and edge. A tap is theirs as ever, and a drag never one */
static EXT_RAM_BSS_ATTR menu_item loose_items[MM_MAX];
static bool loose_on(void) { return mm_scr && mm_items == loose_items; }
static void loose_end(void) { if (!loose_on()) return; mm_stop(); mm_n = 0; mm_scr = NULL; mm_items = NULL; mm_dragging = mm_brake = false; }
static void loose_begin(lv_obj_t *s) {
    mm_stop(); mm_brake = mm_falling = mm_gliding = mm_tunnel_open = false; mm_glide_ms = mm_eating = mm_still = mm_n = 0; mm_tunnel = NULL; mm_drop_word = NULL; mm_drops = NULL; mm_hold = mm_nearer = 0; mm_frame = 12; mm_e0 = NAN; mm_scr = s; mm_items = loose_items; loose.moved = s;
    for (uint32_t i = 0; i < lv_obj_get_child_count(s) && mm_n < MM_MAX; i++) {
        lv_obj_t *const o = lv_obj_get_child(s, (int32_t)i); if (!lv_obj_has_flag(o, ROUND_RESTS) || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) continue; lv_anim_delete(o, drop_y_cb);
        const float r = lv_obj_get_width(o) / 2.0f; mm_ball *const b = &mm[mm_n++]; *b = (mm_ball){ .b = o, .r = r, .r_to = r, .x = lv_obj_get_x_aligned(o) + r, .y = lv_obj_get_y_aligned(o) + r }; b->in = hypotf(b->x - LCD_R, b->y - LCD_R) + r < LCD_R;
    }
    lv_obj_remove_event_cb(s, mm_gone); lv_obj_add_event_cb(s, mm_gone, LV_EVENT_DELETE, NULL); mm_wake();
}
static void round_ev(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_obj_t *const o = lv_event_get_target(e); lv_indev_t *const in = lv_indev_active(); lv_point_t p; lv_indev_get_point(in, &p); static lv_point_t p0;
    if (c == LV_EVENT_PRESSED) { p0 = p; loose.took = false; return; }
    if (c == LV_EVENT_PRESSING && !loose.took) {
        if (LV_ABS(p.x - p0.x) + LV_ABS(p.y - p0.y) < 10 || fm.on || pull.on || foot_waits()) return; loose_begin(lv_obj_get_parent(o)); loose.took = true;
        for (int i = 0; i < mm_n; i++) if (mm[i].b == o) { mm_p0 = mm_pl = p0; mm_t0 = mm_tl = lv_tick_get(); mm_fvx = mm_fvy = 0; mm_dragging = false; mm_grab.x = (int32_t)(p0.x - mm[i].x); mm_grab.y = (int32_t)(p0.y - mm[i].y); }
    }
    if (!loose.took) return; mm_touch(e); if (c == LV_EVENT_RELEASED || c == LV_EVENT_PRESS_LOST) { loose.took = false; if (c == LV_EVENT_RELEASED) lv_indev_reset(in, NULL); }   /* it was carried, not tapped */
}
static void round_loose(lv_obj_t *b) { lv_obj_remove_event_cb(b, round_ev); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(b, round_ev, pull_when[i], NULL); }
static const float (*mm_placed)[3];                         /* for the next one: where each of its circles stands, and how big */
static float sign_room(const menu_item *items, int n, const float *x, const float *y, int i) {   /* as wide as the name under a switch may be: to those beside it, and to the glass */
    if (items[i].row == ROW_MIDDLE) return rows_half(y[i] - LCD_R, 8, LCD_R) - STY_LINES_TAB / 2.0f;
    float room = 2 * (sqrtf(LCD_R * LCD_R - (y[i] + 22 - LCD_R) * (y[i] + 22 - LCD_R)) - 10 - fabsf(x[i] - LCD_R)); for (int k = 0; k < n; k++) if (k != i && is_sign(&items[k]) && !items[k].row && fabsf(y[k] - y[i]) < 20) room = LV_MIN(room, .94f * fabsf(x[k] - x[i])); return room;
}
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
        mm_used[mm_nused++] = lv_color_to_u32(set_light ? LIGHT : NAVY) & 0xFFFFFF;   /* no marble in the screen's own colour, in the dark one's */
    }
    lv_obj_add_event_cb(s, mm_gone, LV_EVENT_DELETE, NULL);
    lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_PRESSED, NULL);   /* a touch beside the marbles brakes them too, while it lasts */
    lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_RELEASED, NULL); lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_PRESS_LOST, NULL); lv_obj_add_event_cb(s, mm_screen_press, LV_EVENT_SHORT_CLICKED, NULL);
    arc.o = NULL; const float (*const placed)[3] = mm_placed; mm_placed = NULL;   /* an address has its circles beside its code, and they stand still */
    for (int i = 0; i < n; i++) if (row_is_back(&items[i])) arc_make(s, items[i].go, false);
        else if (items[i].arc == 1) {                            /* this screen's own: a tap opens it, and so does a finger that pulls it up */
            uint32_t c[2]; mm_look(items[i].look - 1, items[i].inv, c); lv_obj_t *b = arc_action(s, items[i].label, lv_color_hex(c[0]), lv_color_hex(c[1]), NULL); arc.item = i;
            for (int k = 0; k < 4; k++) lv_obj_add_event_cb(b, mm_touch, pull_when[k], (void *)&items[i]);
            home_arc(s);
        }
    if (!arc.o) pull_on(s);
    const bool eyes = items == home_items_now(); mm_title = title; mm_foot = foot; foot_font = foot_next; foot_next = NULL; foot_gap = foot_air; foot_air = 0;
    if (placed) { memset(&lay.head, 0, sizeof lay.head); lay.foot.text[0] = 0; lay.eye = 0; memset(&lay.fall, 0, sizeof lay.fall); lay.bare = false; for (int i = 0; i < n; i++) if (!in_arc(&items[i])) { lay.x[i] = placed[i][0]; lay.y[i] = placed[i][1]; lay.r[i] = placed[i][2]; } }
    else map_lay(items, n, title, foot, eyes);
    head_scr = s; head_l = foot_l = NULL;
    if (lay.head.text[0]) { head_l = lv_label_create(s); lv_obj_set_style_text_color(head_l, LIGHT, 0); lv_obj_set_style_text_align(head_l, LV_TEXT_ALIGN_CENTER, 0); }
    head_put();
    if (lay.foot.text[0]) {
        lv_obj_t *f = foot_l = lv_label_create(s); foot_scr = s; lv_label_set_text(f, lay.foot.text); lv_obj_set_style_text_font(f, lay.foot.font, 0); lv_obj_set_style_text_line_space(f, lay.foot.gap, 0); lv_obj_set_style_text_align(f, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(f, MUTED, 0);
        lv_obj_set_pos(f, (int)lrintf(lay.foot.x - lay.foot.w / 2), (int)lrintf(lay.foot.y - lay.foot.h / 2)); lv_obj_add_flag(f, FADES); if (foot_tabs) tabs_foot(s, lay.foot.font, lay.foot.y - lay.foot.h / 2, lay.foot.gap);
    }
    int main_i = -1; for (int j = 0; j < n; j++) if (!items[j].look && !items[j].bg && !items[j].ink && !in_arc(&items[j]) && (main_i < 0 || lay.r[j] > lay.r[main_i])) main_i = j;
    const menu_screen *miss_of = NULL; int miss_at = 0;
    for (int i = 0; i < n; i++) {
        if (in_arc(&items[i])) {                            /* the arc */
            mm[i] = (mm_ball){ .b = arc.o, .r = DOME_R, .home = true, .in = true, .bg = lv_color_to_u32(arc.to.bg) & 0xFFFFFF, .ink = lv_color_to_u32(arc.to.ink) & 0xFFFFFF }; bar_stand(0, &mm[i].sx, &mm[i].sy, &mm[i].r); mm[i].x = mm[i].gx = mm[i].sx; mm[i].y = mm[i].gy = mm[i].sy; if (arc.bare) { mm[i].r = 0; mm[i].x = mm[i].sx = mm[i].gx = LCD_R; mm[i].y = mm[i].sy = mm[i].gy = -9999; } continue;
        }
        if (is_sign(&items[i])) {
            const menu_item *it = &items[i]; const sign_what w = { it->label, set_caps != 0, it->on, it->at, it->pick, it->pick_n, it->says, (sign_icon)it->sign, .box = it->box, .row = it->row, .over = it->over, .room = sign_room(items, n, lay.x, lay.y, i) }; const lv_color_t ink = LIGHT, paper = NAVY;
            lv_obj_t *b = sign_make(s, &w, lay.x[i], lay.y[i], ink, paper); for (int k = 0; k < 4; k++) lv_obj_add_event_cb(b, mm_touch, pull_when[k], (void *)it);
            if (!it->row && ((i && items[i - 1].row) || (i > 1 && items[i - 2].row) || (i > 2 && items[i - 3].row))) lv_obj_set_ext_click_area(b, -(int)(.05f * LCD_R));   /* under a row, whose finger it leaves alone */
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
        if (has_own && mm_nused < 2 * MM_MAX) mm_used[mm_nused++] = set_light ? items[i].ink : items[i].bg;
        lv_obj_set_style_bg_color(b, lv_color_hex(pc[0]), 0);
        lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_NONE, 0); if (items[i].arc) { lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_flag(b, IS_ARC); }
        lv_obj_set_style_bg_color(b, lv_color_mix(lv_color_hex(pc[1]), lv_color_hex(pc[0]), 40), LV_STATE_PRESSED);   /* pressed: a touch towards its words' colour, never white */
        lv_obj_add_flag(b, LV_OBJ_FLAG_HIDDEN); round_touch(b);
        lv_obj_remove_flag(b, LV_OBJ_FLAG_GESTURE_BUBBLE);    /* a drag on a marble is not a swipe of the screen */
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESSED, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESSING, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_RELEASED, (void *)&items[i]);
        lv_obj_add_event_cb(b, mm_touch, LV_EVENT_PRESS_LOST, (void *)&items[i]);
        lv_obj_t *l = lv_label_create(b); lv_obj_set_style_text_color(l, lv_color_hex(pc[1]), 0);
        mm[i] = (mm_ball){ .b = b, .x = lay.x[i], .y = lay.y[i], .r = r, .in = true, .rim = items[i].edge > 0 || items[i].arc, .still = placed != NULL, .bg = pc[0], .ink = pc[1] };
        mm[i].sx = mm[i].gx = mm[i].x; mm[i].sy = mm[i].gy = mm[i].y; mm[i].sr = mm[i].gr = mm[i].r_to = r;
        mm_word(&items[i], i);
    }
    mm_items = items; mm_handed = mm_hand; mm_hand = false;
    mm_remember();
    return s;
}

static void mm_note(int i, const char *t) {                  /* a small line or two under a circle's name */
    lv_obj_t *const b = mm[i].b, *l = lv_label_create(b); int rows = 1; for (const char *q = t; *q; q++) rows += *q == '\n'; lv_obj_t *const name = lv_obj_get_child(b, 0); lv_obj_update_layout(b); const int more = LV_MAX(0, lv_obj_get_height(name) - lv_font_get_line_height(lv_obj_get_style_text_font(name, 0))) / 2; lv_obj_set_style_translate_y(name, -7 * rows, 0); lv_label_set_text(l, t);
    static const lv_font_t *const step[] = { &lv_font_montserrat_16, &lv_font_montserrat_14, &lv_font_montserrat_12 }; int k = 0; const char *last = strrchr(t, '\n'); last = last ? last + 1 : t;   /* smaller where the circle is too narrow for its lowest row */
    const float r = mm[i].sr - 4, y = (rows > 1 ? 13 : 11) + more + 8.0f * rows; while (k < 2 && y < r && text_w(last, step[k]) > 2 * sqrtf(r * r - y * y)) k++;
    lv_obj_set_style_text_font(l, step[k], 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_color(l, lv_color_hex(mm[i].ink), 0); lv_obj_set_style_text_opa(l, 178, 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, (rows > 1 ? 13 : 11) + more);
}
static lv_obj_t *marble_menu(lv_obj_t *s, const char *title, const menu_item *items, int n, const char *foot);
/* How many words: every BIP-39 length, 12, 15, 18, 21 or 24, for typing, a new seed or spinning one. */
static void tw_start(int count);
static void tw_cancel(lv_event_t *e);
static void story_start(int words);
static void count_pick(lv_event_t *e) {
    int n = menu_arg;
    if (count_mode == 0) tw_start(n); else if (count_mode == 1) make_words(n); else if (count_mode == 2) spin_start(n); else story_start(n);
}
static void story_cancel(lv_event_t *e);
static void screen_have(lv_event_t *e);
static void screen_create_puck(lv_event_t *e);
static bool type_from_phone;                                /* Type the words began under Create a seed phrase > On my phone */
static void screen_testing(lv_event_t *e);
static void count_back(lv_event_t *e) {                     /* Back goes back one screen, not Home */
    if (count_mode == 0) {
        memzero(tw_words, sizeof tw_words);
        if (type_from_phone) screen_create_phone(NULL); else screen_have(NULL);
    }
    else screen_create_puck(NULL);
}
static lv_color_t pd_shade(int k), pd_ink(int k);          /* the shades between the page's two colors, as the PIN's numbers have them */
static void screen_count(int mode, const char *title, const char *foot) {
    count_mode = mode; static const menu_do does[] = { { "twelve", count_pick, 12 }, { "twentyfour", count_pick, 24 }, { "eighteen", count_pick, 18 }, { "fifteen", count_pick, 15 }, { "twentyone", count_pick, 21 } };
    static EXT_RAM_BSS_ATTR menu_item it[6]; int n = menu_from("count", does, MENU_N(does), it, 5);
    for (int i = 0; i < n; i++) { const int k = (10 - 3 * (it[i].arg / 3 - 4) * 3 / 4) % 10; it[i].bg = lv_color_to_u32(pd_shade(k)) & 0xFFFFFF; it[i].ink = lv_color_to_u32(pd_ink(k)) & 0xFFFFFF; } it[n++] = menu_back(count_back);   /* from the page's ink, for the fewest words, on toward the page */
    lv_obj_t *s = new_screen(); marble_menu(s, title, it, n, foot);
    if (mode != 2) guide_here(mode ? GD_S_SCREEN_NEW : GD_S_SCREEN_TYPE_COUNT); show(s);   /* the wheel's page asks and explains by itself */
}
static void screen_new(lv_event_t *e) { screen_count(1, PAGE_COUNT, W_MAKING_MADE_FROM_CHIPS_OWN_NOISE); }
static void screen_spin(lv_event_t *e) { screen_count(2, W_MAKING_HOW_LONG, W_MAKING_WHEEL); }
static void screen_any_text(lv_event_t *e);
static void screen_story(lv_event_t *e) { screen_any_text(e); }   /* No word count to pick */

/* ---------------- make a story, and its seed ---------------- */
/* The puck makes a story as the app does (core/story.c, out of the app's own shared/story.js), for you to write on
   paper. The story is the backup: the seed comes from it by the app's slow stretch (PBKDF2-SHA256, 200,000
   rounds), so the same story typed into the app gives the same seed. */
static EXT_RAM_BSS_ATTR char story_text[2048];
/* A poem or a story, one after the other; which one comes first is left to chance. What can be changed in a poem is kept beside its text (core/poem.c), in a story it is read out of the text itself (core/story.c) */
static EXT_RAM_BSS_ATTR poem story_poem; static bool story_is_poem;
static void story_wiped(void) {
#if SPEAKS
    alike_wipe();
#endif
    memzero(story_text, sizeof story_text); memzero(&story_poem, sizeof story_poem); }
static bool made_read(story *st) { if (!story_is_poem) return story_read(story_text, st); poem_places(&story_poem, st); return st->places > 0; }
static int made_count(const story_place *p) { return story_is_poem ? poem_count(&story_poem, p) : story_count(p); }
static bool made_word(const story *st, const story_place *p, int k, char *w, size_t n) { return story_is_poem ? poem_word(&story_poem, story_text, p, k, w, n) : story_word(st, p, k, w, n); }
static bool made_stands(const story_place *p, const char *w) { return strlen(w) == p->len && !strncasecmp(story_text + p->at, w, p->len); }   /* it is what is there now */
static void made_put(const story_place *p, const char *w) { if (story_is_poem) poem_put(&story_poem, story_text, sizeof story_text, p, w); else story_put(story_text, sizeof story_text, p, w); }
static int story_words;
static phrase_stretch story_st;
static bool ft_typed_have;                                  /* the text was typed under I have a seed phrase: check, don't write */
static lv_timer_t *story_timer;
static lv_obj_t *story_pct;
static uint32_t story_rnd(void) { return esp_random(); }
static void story_cancel(lv_event_t *e) {
    if (story_timer) { lv_timer_delete(story_timer); story_timer = NULL; }
    story_wiped(); memzero(&story_st, sizeof story_st); screen_home();
}
static void story_show(void);
static void story_again(lv_event_t *e) { story_start(story_words); }
static void story_written(lv_event_t *e);
static void story_tick(lv_timer_t *t) {                      /* the stretch, a little at a time, with the bar */
    uint8_t k[32]; int pct = 0;
    bool done = phrase_stretch_step(&story_st, 3000, &pct, k);
    meter_at(ring, pct / 100.0f); if (!ROOMY) lv_display_trigger_activity(NULL);   /* a slower chip takes longer than he stays awake */
    if (story_pct) lv_label_set_text_fmt(story_pct, "%d%%", pct);
    if (!done) return;
    lv_timer_delete(story_timer); story_timer = NULL; ring = NULL; story_pct = NULL;
    const char *m = mnemonic_from_data(k, story_words / 3 * 4);
    char *w = malloc(400);
    if (w) snprintf(w, 400, "%s", m);
    mnemonic_clear(); memzero(k, sizeof k); if (pn.on) snprintf(made_text, sizeof made_text, "%s", story_text); story_wiped();
    if (w) confirm_seed(w, ft_typed_have ? W_MAKING_SEED_FROM_TEXT : story_is_poem ? W_COMMON_POEM_SEED : W_COMMON_STORY_SEED); else screen_home();
}
static void story_stop_making(lv_event_t *e) {             /* Back while the seed is made: stop, and back to the text */
    if (story_timer) { lv_timer_delete(story_timer); story_timer = NULL; }
    memzero(&story_st, sizeof story_st); ring = NULL; story_pct = NULL;
    if (ft_typed_have) { story_wiped(); screen_have(NULL); } else if (story_text[0]) story_show(); else screen_any_text(NULL);
}
static void story_written(lv_event_t *e) {
    char n[2048];
    phrase_normalise(story_text, n, sizeof n);
    phrase_stretch_begin(&story_st, n);
    memzero(n, sizeof n);
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_WORK);
    headline(c, W_MAKING_MAKING_THE_SEED, &lv_font_montserrat_28, 240);
    story_pct = text(c, "0%", &percent_48, 200);
    ring = meter(c);
    /* Bigger and fewer words: why it takes time */
    text(c, W_MAKING_SLOW_PURPOSE_EVERY_GUESS_AT, &lv_font_montserrat_20, 240);
    add_back(s, story_stop_making);
    show(s);
    story_timer = lv_timer_create(story_tick, 10, NULL);
}
static void screen_create_puck(lv_event_t *e);
static void screen_any_text(lv_event_t *e);
static void story_drop(lv_event_t *e) { story_wiped(); screen_any_text(NULL); }
static void story_stay(lv_event_t *e) { story_show(); }
static void story_back(lv_event_t *e) { asks_leave(W_SEED_DELETE_TEXT, W_SEED_DELETE_TEXT_SAYS, story_drop, W_SEED_KEEP_IT, story_stay); }   /* one screen back, and the story is dropped: it may be on paper already */
static void lw_null_cb(lv_event_t *e) { lv_obj_t **pp = lv_event_get_user_data(e); if (pp && *pp == lv_event_get_target(e)) *pp = NULL; }
/* Change a story word: tap a word, or a few that belong together, and another of its kind stands there, wherever the story says it again too, so the story still makes sense.
   The seed is made from the story as it stands when you tap Written down, so the words you write are the seed. What can stand where is read out of the text by core/story.c. */
static story_place pe_p; static int pe_len; static EXT_RAM_BSS_ATTR char pe_opts[4096]; static lv_obj_t *pe_roll;
static char pe_line[300];
static bool pe_vowel(const char *w) { return strncasecmp(w, "uni", 3) && strncasecmp(w, "use", 3) && strncasecmp(w, "eu", 2) && strchr("aeiouAEIOU", w[0]); }
/* Another word in place of the one at at, len long, in one line of the story as it is shown: with "a" or "an" before it by its sound, as the app writes them. Answers how much further along the word is now */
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
static int pe_options(int *sel) {                            /* all that fits in the place pe_p, one a line in pe_opts, with what stands there now; answers how many */
    story st; char w[40]; size_t o = 0; int cnt = 0; *sel = 0; pe_opts[0] = 0; if (!made_read(&st)) return 0;
    for (int k = 0; k < made_count(&pe_p); k++) {
        if (!made_word(&st, &pe_p, k, w, sizeof w)) continue;
        const size_t l = strlen(w); if (o + l + 2 >= sizeof pe_opts) break;
        if (made_stands(&pe_p, w)) *sel = cnt;
        if (o) pe_opts[o++] = '\n';
        memcpy(pe_opts + o, w, l); o += l; cnt++;
    }
    pe_opts[o] = 0; memzero(&st, sizeof st); memzero(w, sizeof w); return cnt;
}
static void pe_opt(int i, char *b, size_t size) { const char *q = pe_opts; while (i-- > 0 && q) { q = strchr(q, '\n'); if (q) q++; } const size_t n = q ? LV_MIN(strcspn(q, "\n"), size - 1) : 0; if (n) memcpy(b, q, n); b[n] = 0; }
static uint32_t rnd_below(uint32_t n) { if (n < 2) return 0; const uint32_t top = UINT32_MAX - UINT32_MAX % n; uint32_t v; do v = story_rnd(); while (v >= top); return v % n; }   /* every one as likely as the next */
static int pe_other(int n, int not_) { if (n < 2) return not_; const int q = (int)rnd_below((uint32_t)n - 1); return q >= not_ ? q + 1 : q; }

/* ---- a word that changes where it stands (the web app's swap in js/circle-story.js, shared/styles.js story.swap) ----
   All on the marked word. A tap: another at random rolls in within its row, past a few others. A finger that moves up or down on it rolls through all that fit, on the carousel at the size of the story, and the rest of
   the story goes dim meanwhile. The rows stay broken where they were; the word's room grows and shrinks softly. */
static struct {
    lv_obj_t *l, *o, *clip, *wheel; lv_timer_t *t; uint32_t last, t0;
    int at, len, n, y0, lh, row, px; char was[40], seq[200]; story_place p;
    float k, k0, v, w, dim, near; bool pressed, held, rolls, tap; int last_y; uint32_t last_t;
} pw;
/* The marked word, shared/styles.js story.swap.mark: a swipe on the story always scrolls it, a tap marks a word, and only the marked one can be changed. k: which of the story's places it is, -1 none; l, at, len: its line there, and where in it */
static struct { int k, at, len; lv_obj_t *l; bool stays; } pk = { .k = -1 };
static bool story_whole; static int story_step;             /* all of it is on the page at once; which of STORY_STEPS it took */
static bool story_lay(int step); static void story_line_even(lv_obj_t *l); static void story_show(void); static void pw_parts(char *pre, char *post, size_t size);
static int story_line_at(int line) { const char *p = story_text; while (line-- > 0 && *p) { const char *g = strstr(p, "  "); if (!g) return (int)strlen(story_text); p = g; while (*p == ' ') p++; } return (int)(p - story_text); }   /* where in the story its line begins */
/* One that is too long turns, as every long text does (main/scroll_text.c): each line of it is a label as on a whole page, only unseen, and its rows are drawn where they stand on the scroll. At its middle the two are the same, and there a marked word is brought */
#define STORY_ROWS 24
static scroll_text story_scroll(lv_obj_t *l, uint16_t row[STORY_ROWS + 1]) {
    const float px = LCD_R / 180.0f; const char *const t = lv_label_get_text(l); lv_area_t a, b; lv_obj_get_coords(l, &a); lv_obj_get_coords(story_box, &b); int n = 0; row[0] = 0; for (int i = 0; t[i]; i++) if (t[i] == '\n' && n < STORY_ROWS - 1) row[++n] = (uint16_t)(i + 1); row[++n] = (uint16_t)strlen(t);
    const lv_font_t *const f = lv_obj_get_style_text_font(l, 0); scroll_text q = { .t = t, .row = row, .rows = n, .f = f, .w = 2 * LCD_R, .step = (lv_font_get_line_height(f) + lv_obj_get_style_text_line_space(l, 0)) / px, .mid = ((b.y1 + b.y2 + 1) / 2.0f - LCD_R) / px, .half = lv_area_get_height(&b) / 2.0f / px, .turns = true, .kept = true };
    q.roll = (q.mid - ((a.y1 - LCD_R) / px + q.step / 2)) / q.step; return q;
}
static void story_turns(lv_event_t *e) {
    uint16_t row[STORY_ROWS + 1]; for (int i = 0; i < (int)lv_obj_get_child_count(story_box) && story_text[story_line_at(i)]; i++) { lv_obj_t *const l = lv_obj_get_child(story_box, i); const lv_opa_t o = lv_obj_get_style_text_opa(l, 0); if (!o) continue; const scroll_text q = story_scroll(l, row); for (int r = 0; r < q.rows; r++) scroll_text_draw(lv_event_get_layer(e), &q, r, row[r], row[r + 1], LIGHT, o / 255.0f); }
}
static lv_obj_t *story_flat(lv_point_t *p) {                 /* the line a finger is on, and p where that is on the label */
    uint16_t row[STORY_ROWS + 1]; lv_obj_t *got = NULL; float least = 1e6f; lv_point_t at = *p; for (int i = 0; i < (int)lv_obj_get_child_count(story_box) && story_text[story_line_at(i)]; i++) { lv_obj_t *const l = lv_obj_get_child(story_box, i); const scroll_text q = story_scroll(l, row); const float px = LCD_R / 180.0f, y = (p->y - LCD_R) / px; const int r = scroll_text_row(&q, y); scroll_at a; if (!scroll_text_at(&q, r, &a) || fabsf(a.y - y) >= least) continue; least = fabsf(a.y - y); lv_area_t c; lv_obj_get_coords(l, &c); got = l; at = (lv_point_t){ (int)lrintf(LCD_R + (p->x - LCD_R) / a.s), (int)lrintf(c.y1 + ((r + .5f) * q.step + (y - a.y) / a.s) * px) }; }
    *p = at; return got;
}
static void story_to(lv_obj_t *l, int at) {                  /* that row of it to the middle */
    uint16_t row[STORY_ROWS + 1]; const scroll_text q = story_scroll(l, row); int r = 0; while (r < q.rows - 1 && row[r + 1] <= at) r++; lv_obj_scroll_by(story_box, 0, (int)lrintf((q.roll - r) * q.step * LCD_R / 180.0f), LV_ANIM_ON);
}
static void pw_front(char *b, size_t n) { if (pw.tap) { const char *q = strrchr(pw.seq, '\n'); snprintf(b, n, "%s", q ? q + 1 : pw.seq); } else pe_opt(LV_CLAMP(0, (int)lrintf(pw.k), pw.n - 1), b, n); }
static void pw_dims(float d) { for (uint32_t i = 0; story_box && i < lv_obj_get_child_count(story_box); i++) { lv_obj_t *c = lv_obj_get_child(story_box, (int32_t)i); if (c != pw.o && c != pw.l) lv_obj_set_style_text_opa(c, (lv_opa_t)(255 * (1 - STY_SWAP_DIM * d)), 0); } }
static void pw_put(void) {                                   /* what is in front now is the word: in the story, and in its line */
    char w[40]; pw_front(w, sizeof w); if (!w[0] || !strcmp(w, pw.was)) return;
    char l[340]; snprintf(l, sizeof l, "%s", lv_label_get_text(pw.l)); made_put(&pw.p, w); const int by = word_put(l, sizeof l, pw.at, pw.len, w);
    (lv_label_set_text)(pw.l, l); pw.at += by; pw.len = (int)strlen(w); snprintf(pw.was, sizeof pw.was, "%s", w); memzero(l, sizeof l); lv_obj_update_layout(pw.l); if (!pw.tap) click_play();
}
static void pk_find(void) {                                  /* where it stands now */
    pk.l = NULL; story st; if (pk.k < 0 || !story_box || !made_read(&st)) return;
    if (pk.k < st.places) for (int i = 0; i < (int)lv_obj_get_child_count(story_box); i++) { const int from = story_line_at(i), at = st.place[pk.k].at - from, n = st.place[pk.k].len; if (!story_text[from]) break; lv_obj_t *const l = lv_obj_get_child(story_box, i); if (at >= 0 && at + n <= (int)strlen(lv_label_get_text(l))) { pk.l = l; pk.at = at; pk.len = n; break; } }
    memzero(&st, sizeof st); lv_obj_invalidate(story_box);
}
static void pk_draw(lv_event_t *e) {                         /* a plate behind it, on each row it stands on; while it turns, as wide as what is in front */
    lv_obj_t *const l = pw.o ? pw.l : pk.l; if (!l) return; const lv_font_t *const f = lv_obj_get_style_text_font(l, 0); const int lh = lv_font_get_line_height(f), side = (int)lrintf(STY_SWAP_MARK_SIDE * lh); lv_area_t a; lv_obj_get_coords(l, &a);
    lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = d.border_color = LIGHT; d.bg_opa = (lv_opa_t)(255 * STY_SWAP_MARK_FILL); d.border_opa = (lv_opa_t)(255 * STY_SWAP_MARK_LINE); d.border_width = 1; d.radius = (int)(lh / 2.0f * STY_SWAP_MARK_ROUND) + 1;
    if (pw.o) {
        char pre[160], post[160]; pw_parts(pre, post, sizeof pre); const int wl = text_w(pre, f), wr = text_w(post, f), x = (int)lrintf(LCD_R - (wl + pw.w + wr) / 2) + wl, y = a.y1 + pw.row * pw.lh; const lv_area_t q = { x - side, y - 1, x + (int)lrintf(pw.w) + side, y + lh };
        lv_draw_rect(lv_event_get_layer(e), &d, &q); return;
    }
    const char *t = lv_label_get_text(l); uint16_t row[STORY_ROWS + 1]; const scroll_text s = story_scroll(l, row); for (int b = pk.at; b < pk.at + pk.len;) { int z = b; while (z < pk.at + pk.len && t[z] != '\n') z++;
        if (!story_whole) { int r = 0; while (r < s.rows - 1 && row[r + 1] <= b) r++; scroll_at w; if (scroll_text_at(&s, r, &w)) { const float px = LCD_R / 180.0f, x1 = LCD_R + scroll_text_x(&s, r, b) * w.s * px - side, x2 = LCD_R + scroll_text_x(&s, r, z) * w.s * px + side, y = LCD_R + w.y * px, h = (lh / 2.0f + 1) * w.s; d.bg_opa = (lv_opa_t)(255 * STY_SWAP_MARK_FILL * w.opa); d.border_opa = (lv_opa_t)(255 * STY_SWAP_MARK_LINE * w.opa); const lv_area_t c = { (int)lrintf(x1), (int)lrintf(y - h), (int)lrintf(x2) - 1, (int)lrintf(y + h) - 1 }; lv_draw_rect(lv_event_get_layer(e), &d, &c); } b = z + 1; continue; }
        lv_point_t q; lv_label_get_letter_pos(l, (uint32_t)b, &q); char v[40]; snprintf(v, sizeof v, "%.*s", z - b, t + b); const lv_area_t c = { a.x1 + q.x - side, a.y1 + q.y - 1, a.x1 + q.x + text_w(v, f) + side - 1, a.y1 + q.y + lh }; lv_draw_rect(lv_event_get_layer(e), &d, &c); b = z + 1; }
}
static void pw_gone(lv_event_t *e) { if (lv_event_get_target(e) != pw.o) return; if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); }
static void pw_others(void) {                                /* the lines that say the same word again, or she or he, follow; a line that already reads as the story does keeps its rows */
    for (uint32_t i = 0; story_box && i < lv_obj_get_child_count(story_box); i++) {
        const char *p = story_text + story_line_at((int)i); if (!*p) break;   /* what else is in the box is no line of it */
        lv_obj_t *c = lv_obj_get_child(story_box, (int32_t)i); const char *g = strstr(p, "  "), *t = lv_label_get_text(c); const size_t n = g ? (size_t)(g - p) : strlen(p); size_t k = 0;
        while (k < n && (t[k] == p[k] || (t[k] == '\n' && p[k] == ' '))) k++;
        if (k == n && !t[n]) continue;
        char l[340]; snprintf(l, sizeof l, "%.*s", (int)n, p); (lv_label_set_text)(c, l); memzero(l, sizeof l); if (!story_whole) story_line_even(c);
    }
}
static void pw_end(void) {
    if (!pw.o) return; pw_put(); lv_obj_t *const l = pw.l; pw_dims(0); lv_obj_set_style_text_opa(l, LV_OPA_COVER, 0); lv_obj_delete(pw.o);
    pw_others(); if (!story_whole) story_line_even(l); else if (!story_lay(story_step)) { pk.stays = true; story_show(); return; } pk_find();   /* a longer word may need another row, and then the lines under it have another place */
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
    const float dt = LV_CLAMP(1, lv_tick_elaps(pw.last), 50) / 1000.0f; pw.last = lv_tick_get();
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
static void pw_one_row(lv_obj_t *l) {                        /* a few words that belong together turn as one: where a row breaks between them, it breaks before or after them instead, as leaves the rows shorter */
    char t[340]; snprintf(t, sizeof t, "%s", lv_label_get_text(l)); char *const in = memchr(t + pw.at, '\n', (size_t)pw.len); if (!in) return;
    const int end = pw.at + pw.len; int a = pw.at, b = end; while (a > 0 && t[a - 1] != '\n') a--; while (t[b] && t[b] != '\n') b++;
    const bool can_a = pw.at > a, can_b = t[end] == ' '; *in = ' '; if (can_a && (!can_b || b - pw.at <= end - a)) t[pw.at - 1] = '\n'; else if (can_b) t[end] = '\n';
    (lv_label_set_text)(l, t); memzero(t, sizeof t); lv_obj_update_layout(l);
}
static void pw_up(bool tap) {                                /* the wheel comes up in the word's place */
    lv_obj_t *const l = pw.l; pw_one_row(l); const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l); pw.lh = lv_font_get_line_height(f) + lv_obj_get_style_text_line_space(l, 0); pw.px = f == &lv_font_montserrat_16 ? 16 : 14; pw.row = 0; for (int i = 0; i < pw.at; i++) pw.row += t[i] == '\n';
    lv_area_t a, b; lv_obj_get_coords(l, &a); lv_obj_get_content_coords(story_box, &b); const int sx = lv_obj_get_scroll_left(story_box), sy = lv_obj_get_scroll_top(story_box), up = STY_CAR_FIVE_R;
    pw.tap = tap; pw.w = text_w(pw.was, f); pw.t0 = pw.last = lv_tick_get();
    lv_obj_t *o = pw.o = lv_obj_create(story_box); lv_obj_remove_style_all(o); lv_obj_add_flag(o, LV_OBJ_FLAG_IGNORE_LAYOUT); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R - 8, a.y2 - a.y1 + 1 + 2 * up); lv_obj_set_pos(o, -b.x1 + 4 + sx, a.y1 - b.y1 + sy - up);
    lv_obj_add_event_cb(o, pw_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, pw_gone, LV_EVENT_DELETE, NULL); lv_obj_set_style_text_opa(l, LV_OPA_TRANSP, 0);
    const int R = (int)lrintf(STY_CAR_FIVE_R * pw.px / 28.0f), h = tap ? pw.lh + 2 : 2 * R, W = 200; lv_obj_t *c = pw.clip = lv_obj_create(o); lv_obj_remove_style_all(c); lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(c, W, h); lv_obj_set_y(c, up + pw.row * pw.lh + pw.lh / 2 - h / 2);
    pw.wheel = carousel_make(c, W / 2, h / 2, &(carousel){ .up = true, .five = true, .px = pw.px, .wide = W, .ink = LIGHT, .lines = "" }, 0); lv_obj_remove_flag(pw.wheel, LV_OBJ_FLAG_CLICKABLE); carousel_fill(pw.wheel, tap ? pw.seq : pe_opts, tap ? 0 : (int)pw.k); lv_obj_update_layout(o); pw_place();
    if (!pw.t) pw.t = lv_timer_create(pw_tick, 16, NULL);
}
static void pw_random(void) {                                /* a tap: another at random, past a few others */
    int sel; const int n = pe_options(&sel); if (n < 2) { if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); return; }
    const int to = pe_other(n, sel); size_t o = (size_t)snprintf(pw.seq, sizeof pw.seq, "%s", pw.was); pw.n = 1; char w[40];
    for (int i = STY_SWAP_THROUGH; i >= 0; i--) { const int q = ((to - i) % n + n) % n; if (q == sel || (i && q == to)) continue; pe_opt(q, w, sizeof w); if (o + strlen(w) + 2 < sizeof pw.seq) { o += (size_t)snprintf(pw.seq + o, sizeof pw.seq - o, "\n%s", w); pw.n++; } }
    pw_up(true);
}
/* One row over the next step: the sign for another text, and now and then a hint beside it. shared/styles.js story.row */
static lv_obj_t *pe_hint, *pe_sign; static lv_timer_t *pe_t; static bool pe_told; static float pe_u;
static void pe_slides(void *o, int32_t v) {                  /* 0: the sign with its name in the middle; 1000: its picture at the left, and the hint */
    if (!pe_hint || !pe_sign) return; const float u = ease_soft(v / 1000.0f), R = LCD_R; pe_u = u; sign_bare(pe_sign, LV_MIN(1.0f, 2 * u)); lv_obj_update_layout(pe_sign); const int hw = lv_obj_get_width(pe_hint), one = lv_obj_get_width(pe_sign), iw = (int)lrintf(STY_SIGNS_ICON * R / 188 * STY_SIGNS_FLAT_SIZE), all = iw + (int)(STY_STORY_ROW_APART * R) + hw;
    static int whole; if (v <= 0) whole = one; const float from = R - whole / 2.0f, to = R - all / 2.0f - (one - iw) / 2.0f; lv_obj_set_x(pe_sign, (int)lrintf(from + (to - from) * u)); lv_obj_set_x(pe_hint, (int)lrintf(R + all / 2.0f - hw)); lv_obj_set_style_opa(pe_hint, (lv_opa_t)(255 * LV_MAX(0.0f, 2 * u - 1)), 0);
}
static void pe_says(const char *t) {
    if (!pe_hint) return; lv_anim_delete(pe_hint, pe_slides); lv_label_set_text(pe_hint, t); lv_obj_update_layout(pe_hint); lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, pe_hint); lv_anim_set_exec_cb(&a, pe_slides); lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_STORY_ROW_SLIDE_MS);
    lv_anim_set_playback_duration(&a, STY_STORY_ROW_SLIDE_MS); lv_anim_set_playback_delay(&a, STY_STORY_ROW_STAY_MS); lv_anim_set_early_apply(&a, pe_u <= 0); lv_anim_start(&a);
}
static bool gd_speaks(void);
static void pe_due(lv_timer_t *t) { static uint32_t since; if (fm.on || gd_speaks()) { since = 0; return; } if (!since) since = lv_tick_get() | 1; if (lv_tick_elaps(since) < STY_STORY_ROW_WAIT_MS) return; since = 0; lv_timer_delete(t); pe_t = NULL; setting_save_int("poem_tips", setting_int("poem_tips", 0) + 1); pe_says(W_MAKING_TAP_WORD_CHANGE); }
static void pe_gone(lv_event_t *e) { if (lv_event_get_target(e) != pe_hint) return; lv_anim_delete(pe_hint, pe_slides); pe_hint = pe_sign = NULL; if (pe_t) { lv_timer_delete(pe_t); pe_t = NULL; } }
static int pe_k;                                             /* which of the story's places it found */
static bool pe_word_at(lv_obj_t *l, lv_point_t p, int *at, int *len, char *w, size_t size) {   /* the place under the finger, or the nearest a finger's width away, that can be another word */
    lv_area_t a; lv_obj_get_coords(l, &a); const char *t = lv_label_get_text(l); const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const int lh = lv_font_get_line_height(f), line = story_line_at((int)lv_obj_get_index(l)), all = (int)strlen(t); float best = 17; bool got = false;
    story st; if (!made_read(&st)) return false;
    for (int k = 0; k < st.places; k++) { const int i = st.place[k].at - line, n = st.place[k].len; if (i < 0 || i + n > all || n >= (int)size) continue;
        for (int b = i; b < i + n;) { int e = b; while (e < i + n && t[e] != '\n') e++;   /* each row it stands on */
            lv_point_t q; lv_label_get_letter_pos(l, (uint32_t)b, &q); char v[40]; snprintf(v, sizeof v, "%.*s", e - b, t + b); const int x1 = a.x1 + q.x, x2 = x1 + text_w(v, f), y1 = a.y1 + q.y, y2 = y1 + lh; const float d = hypotf(LV_MAX(0, LV_MAX(x1 - p.x, p.x - x2)), 1.3f * LV_MAX(0, LV_MAX(y1 - p.y, p.y - y2)));
            if (d < best) { best = d; got = true; pe_k = k; pe_p = st.place[k]; *at = i; *len = n; snprintf(w, size, "%.*s", n, story_text + st.place[k].at); }
            b = e + 1; } }
    memzero(&st, sizeof st); return got;
}
static int pk_waits = -1; static lv_point_t pk_from;       /* the word a finger came down on, and where */
static void pk_mark(int k) { pk.k = k; pk_find(); if (!story_whole && pk.l) story_to(pk.l, pk.at); if (!pe_told) { pe_told = true; if (pe_t) { lv_timer_delete(pe_t); pe_t = NULL; } pe_says(W_MAKING_TAP_AGAIN_OR_ROLL); } click_play(); }
static void pw_touch(lv_event_t *e) {
    lv_obj_t *l = lv_event_get_target(e); const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); static lv_obj_t *on; lv_point_t f = p; if (!story_whole) { if (c == LV_EVENT_PRESSED) { on = story_flat(&f); if (!on) on = l; } l = on; }   /* f: where it is on the label */
    if (c == LV_EVENT_PRESSED) {
        int at, len; char w[40]; if (!pe_word_at(l, f, &at, &len, w, sizeof w)) { if (pw.o) pw_end(); pk_waits = -1; return; }
        if (pe_k != pk.k) { if (pw.o) pw_end(); pk_waits = pe_k; pk_from = p; return; }   /* not marked: the finger scrolls, and a tap marks it */
        pk_waits = -1;
        lv_obj_remove_flag(story_box, LV_OBJ_FLAG_SCROLLABLE);   /* this finger is the word's */
        if (pw.o && !pw.tap && pw.l == l && at == pw.at) { pw.held = pw.pressed = true; pw.rolls = true; pw.k0 = pw.k; pw.y0 = pw.last_y = p.y; pw.last_t = lv_tick_get(); pw.v = 0; return; }
        if (pw.o) { pw_end(); if (!pe_word_at(l, f, &at, &len, w, sizeof w)) return; }
        if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); pw.l = l; pw.p = pe_p; pw.at = at; pw.len = len; snprintf(pw.was, sizeof pw.was, "%s", w); pw.y0 = pw.last_y = p.y; pw.t0 = pw.last = pw.last_t = lv_tick_get(); pw.pressed = true; pw.t = lv_timer_create(pw_tick, 16, NULL); return;
    }
    if (pk_waits >= 0) { if (c == LV_EVENT_PRESSING) return; const int k = pk_waits; pk_waits = -1; if (c == LV_EVENT_RELEASED && !lv_indev_get_scroll_obj(lv_indev_active()) && hypotf(p.x - pk_from.x, p.y - pk_from.y) < STY_SWAP_MARK_TAP) pk_mark(k); return; }
    if (!pw.pressed || pw.l != l) return;
    if (c == LV_EVENT_PRESSING) {
        if (!pw.held) { if (LV_ABS(p.y - pw.y0) < STY_SWAP_MOVE_PX) return; int sel; pw.n = pe_options(&sel); if (pw.n < 2) { pw.pressed = false; return; } pw.k = pw.k0 = sel; pw.held = pw.rolls = true; pw_up(false); }
        const uint32_t ms = lv_tick_elaps(pw.last_t); const float z = STY_CAR_FIVE_FINGER * pw.px / 28.0f; if (ms >= 8) { pw.v = .5f * pw.v - .5f * (p.y - pw.last_y) * 1000.0f / ms / z; pw.last_y = p.y; pw.last_t = lv_tick_get(); }
        pw.k = LV_CLAMP(-.4f, pw.k0 - (p.y - pw.y0) / z, pw.n - .6f); carousel_go(pw.wheel, pw.k); return;
    }
    if (c != LV_EVENT_RELEASED && c != LV_EVENT_PRESS_LOST) return;
    lv_obj_add_flag(story_box, LV_OBJ_FLAG_SCROLLABLE); pw.pressed = false; if (pw.held) { pw.held = false; if (lv_tick_elaps(pw.last_t) > 80) pw.v = 0; pw.v = LV_CLAMP(-STY_CAR_FASTEST, pw.v, STY_CAR_FASTEST); return; }
    if (c == LV_EVENT_RELEASED) pw_random(); else { if (pw.t) lv_timer_delete(pw.t); memzero(&pw, sizeof pw); }
}
/* A line too long for its row is split into rows of about equal length, not left with a word alone on the last (shared/styles.js story, as the app's): the narrowest label that still takes as few rows. */
static void story_balance(lv_obj_t *l) {
    const lv_font_t *f = lv_obj_get_style_text_font(l, 0); const char *t = lv_label_get_text(l); int w = lv_obj_get_width(l), lo = 40, hi = w;
    lv_point_t p; lv_text_get_size(&p, t, f, 0, 0, w, LV_TEXT_FLAG_NONE); int rows = p.y;
    if (rows <= f->line_height) return;                     /* it fits one row */
    while (lo < hi) { int m = (lo + hi) / 2; lv_text_get_size(&p, t, f, 0, 0, m, LV_TEXT_FLAG_NONE); if (p.y <= rows && p.x <= m) hi = m; else lo = m + 1; }
    lv_obj_set_width(l, hi);
}
#define STORY_LOOSE 268                                     /* how wide a line of one that scrolls may be: the screen's narrowest visible row */
static const struct { const lv_font_t *f; float gap; } STORY_STEPS[] = { { &lv_font_montserrat_20, 20 * STY_STORY_GAP_EM }, { &lv_font_montserrat_18, 18 * STY_STORY_GAP_EM }, { &lv_font_montserrat_18, 3 } };   /* from the most room to the least; one that needs smaller letters than that scrolls */
#define STORY_LAST ((int)(sizeof STORY_STEPS / sizeof *STORY_STEPS) - 1)
static void story_unbroken(lv_obj_t *c, int w) {           /* a line as it is before its rows are broken */
    char l[340]; snprintf(l, sizeof l, "%s", lv_label_get_text(c)); for (char *q = l; *q; q++) if (*q == '\n') *q = ' ';
    lv_obj_set_width(c, w); (lv_label_set_text)(c, l); memzero(l, sizeof l); lv_obj_update_layout(c);
}
static void story_line_even(lv_obj_t *l) {                   /* one that scrolls: its rows are broken for good, wherever on the glass it is now */
    lv_obj_remove_flag(l, EVEN_ROWS); story_unbroken(l, STORY_LOOSE); story_balance(l); lv_obj_update_layout(l); char t[340]; snprintf(t, sizeof t, "%s", lv_label_get_text(l)); lv_point_t p; int y = 0;
    for (int i = 0; t[i]; i++) if (t[i] == ' ') { lv_label_get_letter_pos(l, (uint32_t)i + 1, &p); if (p.y > y) { t[i] = '\n'; y = p.y; } }
    (lv_label_set_text)(l, t); memzero(t, sizeof t); lv_obj_update_layout(l);
}
static int story_lines(void) { int n = 0; while (n < (int)lv_obj_get_child_count(story_box) && story_text[story_line_at(n)]) n++; return n; }
static void story_sized(int step) {
    for (int i = 0, n = story_lines(); i < n; i++) lv_obj_set_style_text_font(lv_obj_get_child(story_box, i), STORY_STEPS[step].f, 0);
    lv_obj_set_style_pad_row(story_box, (int)lrintf(STORY_STEPS[step].gap), 0);
}
/* Its rows broken as they will stand on the glass, from the top down, in the first of the steps from this one on in which all of it has room. Answers whether there is one */
static bool story_lay(int step) {
    lv_obj_scroll_to_y(story_box, 0, LV_ANIM_OFF); const int n = story_lines();
    for (; step <= STORY_LAST; step++) {
        story_step = step; story_sized(step); for (int i = 0; i < n; i++) story_unbroken(lv_obj_get_child(story_box, i), 330); for (int i = 0; i < n; i++) rows_even(lv_obj_get_child(story_box, i));
        lv_obj_update_layout(story_box); if (lv_obj_get_scroll_bottom(story_box) <= 0) return true;
    }
    return false;
}
static const char *back_story(void);
static void story_right(void) { story_written(NULL); } static void story_shown(lv_event_t *e) { story_show(); }
static void story_done(lv_event_t *e) { quiz(story_text, false, story_right, story_right, story_shown); }
static void story_show(void) {
    static const uint32_t own[2] = STY_STORY_PAIR, other[2] = STY_STORY_OTHER; const bool violet = STY_STORY_OWN && pal_is_default(); if (violet) { scr_bg = own[set_light]; scr_ink = own[!set_light]; }   /* two colors of its own */
    lv_obj_t *s = new_screen(); if (!pk.stays) pk.k = -1; pk.stays = false; pk.l = NULL;
    /* No name on it: the poem is what one sees. Only his eyes, the avatar or the clock stand over it */
    story_box = lv_obj_create(s);                            /* the story, scrolling between the heading and the buttons */
    const int up = face_off() ? STY_STORY_BARE : 0; lv_obj_set_size(story_box, 2 * LCD_R, (int)lrintf(LCD_R * (1 + STY_STORY_ROW_Y - STY_STORY_ROW_AIR)) - 75 + up); lv_obj_align(story_box, LV_ALIGN_TOP_MID, 0, 75 - up);   /* the whole width: lines reach to the rim. With nothing over it, it begins higher */
    lv_obj_set_style_bg_opa(story_box, LV_OPA_TRANSP, 0); lv_obj_set_style_border_width(story_box, 0, 0);
    lv_obj_set_style_pad_all(story_box, 4, 0);
    lv_obj_set_flex_flow(story_box, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(story_box, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_scroll_dir(story_box, LV_DIR_VER); lv_obj_set_scrollbar_mode(story_box, LV_SCROLLBAR_MODE_OFF);
    char line[300]; const char *p = story_text;
    while (*p) {                                            /* one line of the story a row */
        const char *gap = strstr(p, "  ");
        size_t l = gap ? (size_t)(gap - p) : strlen(p);
        if (l >= sizeof line) l = sizeof line - 1;
        memcpy(line, p, l); line[l] = 0;
        lv_obj_t *t = text(story_box, line, &lv_font_montserrat_18, 250);
        lv_obj_set_style_text_color(t, LIGHT, 0);
        lv_obj_add_flag(t, LV_OBJ_FLAG_CLICKABLE);         /* tap a word to change it */
        static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 4; k++) lv_obj_add_event_cb(t, pw_touch, on[k], NULL); lv_obj_set_ext_click_area(t, 8);
        p += l; while (*p == ' ') p++;
    }
    memzero(line, sizeof line);
    /* One that is still too long to fit scrolls, at the width of the screen's narrowest visible row */
    lv_obj_set_style_pad_top(story_box, 2, 0); lv_obj_set_style_pad_bottom(story_box, 0, 0); const bool fits = story_whole = story_lay(0);
    if (!fits) { story_sized(1); for (int i = 0, n = story_lines(); i < n; i++) { lv_obj_t *const l = lv_obj_get_child(story_box, i); story_line_even(l); } }
    if (!fits) {                                             /* any row of it can come to the middle; at first the first one stands as far over that as can be read well */
        const int lh = lv_font_get_line_height(STORY_STEPS[1].f), half = lv_obj_get_height(story_box) / 2; lv_obj_set_style_pad_top(story_box, half - lh / 2, 0); lv_obj_set_style_pad_bottom(story_box, half - lh / 2, 0); for (int i = 0, n = story_lines(); i < n; i++) lv_obj_set_style_opa(lv_obj_get_child(story_box, i), LV_OPA_TRANSP, 0);
        lv_obj_update_layout(story_box); uint16_t row[STORY_ROWS + 1]; const scroll_text q = story_scroll(lv_obj_get_child(story_box, 0), row); lv_obj_scroll_to_y(story_box, (int)lrintf(scroll_text_clear(&q) * lh), LV_ANIM_OFF); arc_turns(1, story_box, aw_list, aw_list_to);
    }
    const sign_what again = { .label = W_MAKING_ANOTHER, .caps = set_caps != 0, .icon = SIGN_AGAIN, .flat = true }; lv_obj_t *const sign = sign_make(s, &again, LCD_R, LCD_R * (1 + STY_STORY_ROW_Y), LIGHT, NAVY); lv_obj_add_event_cb(sign, story_again, LV_EVENT_CLICKED, NULL);   /* another one is a sign, since it stays on this page */
    lv_obj_add_event_cb(story_box, pk_draw, LV_EVENT_DRAW_MAIN, NULL); if (!fits) lv_obj_add_event_cb(story_box, story_turns, LV_EVENT_DRAW_MAIN, NULL); pk_find();
    if (pe_t) { lv_timer_delete(pe_t); pe_t = NULL; } pe_hint = text(s, W_MAKING_TAP_WORD_CHANGE, &lv_font_montserrat_16, LV_SIZE_CONTENT); lv_obj_remove_flag(pe_hint, EVEN_ROWS); lv_obj_set_style_text_color(pe_hint, SOFT, 0); lv_obj_set_style_opa(pe_hint, 0, 0); pe_sign = sign; pe_u = 0; pe_told = pk.l != NULL;
    lv_obj_set_y(pe_hint, (int)lrintf(LCD_R * (1 + STY_STORY_ROW_Y)) - lv_font_get_line_height(&lv_font_montserrat_16) / 2); lv_obj_add_event_cb(pe_hint, pe_gone, LV_EVENT_DELETE, NULL); pe_slides(pe_hint, 0); if (!pk.l && setting_int("poem_tips", 0) < STY_STORY_ROW_TIMES) pe_t = lv_timer_create(pe_due, 50, NULL);
    low_next(s, W_MAKING_ITS_WRITTEN, story_done, story_back);
    guide_here(GD_S_SCREEN_STORY); show(s);
}
/* Any text: type any words at all, a sentence or a story of your own; the seed comes from it the slow way, the same as the app, as a 12-word seed */
static int ft_from;                                         /* 0 creating, 1 I have a seed phrase */
static int ft_at;                                           /* where in the text the next letter goes, while it is asked */
static void ft_drop(lv_event_t *e) { story_wiped(); if (ft_from) screen_have(NULL); else screen_any_text(NULL); }
static void ft_stay(lv_event_t *e);
static void ft_leave(lv_event_t *e) { if (!story_text[0]) { ft_drop(NULL); return; } ft_at = type_kb ? keyboard_where(type_kb) : (int)strlen(story_text); typed_leave(W_TYPING_TEXT_DELETED, ft_drop, ft_stay); }
static void ft_makes(void) { story_words = 12; ft_typed_have = ft_from == 1; story_written(NULL); }
static void ft_check(void);
static void ft_shown(lv_event_t *e) { ft_check(); }
static void ft_go(lv_event_t *e) { if (ft_from == 1) ft_makes(); else quiz(story_text, false, ft_makes, ft_makes, ft_shown); }
static lv_obj_t *ft_page(void);
static void ft_again(lv_event_t *e) { show(lv_obj_get_screen(ft_page())); }
static void ft_tap(int from) {                               /* a word on the page that shows all of it: back to the keyboard, where that word is picked, without the signs beside it */
    const char *const t = story_text; int to; from = LV_MIN(from, (int)strlen(t));
    while (from && (!t[from] || isspace((unsigned char)t[from]))) from--; while (from && !isspace((unsigned char)t[from - 1])) from--; for (to = from; t[to] && !isspace((unsigned char)t[to]);) to++;
    int a1 = from, b1 = to; while (a1 < b1 && ispunct((unsigned char)t[a1])) a1++; while (b1 > a1 && ispunct((unsigned char)t[b1 - 1])) b1--; if (a1 < b1) { from = a1; to = b1; }
    lv_obj_t *o = ft_page(); keyboard_pick(o, from, to); show(lv_obj_get_screen(o));
}
static void ft_check(void) {                                 /* all of it at once: one other letter is another wallet */
    size_t n = strlen(story_text); while (n && story_text[n - 1] == ' ') story_text[--n] = 0; if (!n) return;
    lv_obj_t *l, *s = typed_page(ft_from ? W_TYPING_COMPARE : W_TYPING_WRITE_EXACTLY, NULL, ft_again, ft_go, &l); typed_text(l, story_text, ft_tap, false, 0); show(s);
}
static lv_obj_t *ft_page(void) { return type_page((keyboard){ .title = W_TYPING_YOUR_TEXT, .hint = W_TYPING_TYPE_YOUR_TEXT, .text = story_text, .room = 1200, .least = 1, .plain = true, .done = ft_check,
#if SPEAKS
        .alike = alike_of, .took = alike_took,
#endif
    }, ft_leave); }
static void ft_stay(lv_event_t *e) { lv_obj_t *o = ft_page(); keyboard_at(o, ft_at); show(lv_obj_get_screen(o)); }
static void screen_free_text(lv_event_t *e) { ft_from = menu_arg; story_wiped(); lv_obj_t *o = ft_page(); guide_here(GD_S_SCREEN_FREE_TEXT); show(lv_obj_get_screen(o)); }
static void any_story(lv_event_t *e) { ft_typed_have = false; story_start(12); }
static void screen_any_text(lv_event_t *e) {                 /* Create a seed phrase > On this puck > Any text */
    static const menu_do does[] = { { "story", any_story }, { "type", screen_free_text } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("any", does, MENU_N(does), it, 2); it[n++] = menu_back(screen_create_puck);
    lv_obj_t *s = new_screen(); page_is(s, screen_any_text);
    marble_menu(s, menu_title("any"), it, n, W_MAKING_GIVES_12_WORD_SEED_SAME_AS_APP);
    guide_here(GD_S_SCREEN_ANY_TEXT); show(s);
}
static void story_start(int words) {
    story_words = words;
    bootloader_random_enable();                             /* the chip's true noise for every pick */
    static int turn = -1; if (turn < 0) turn = (int)(story_rnd() & 1); story_is_poem = turn; turn = !turn; story_wiped();
    const double bits = story_is_poem ? poem_make(words, story_rnd, story_text, sizeof story_text, &story_poem) : story_make(words, story_rnd, story_text, sizeof story_text);
    bootloader_random_disable();
    if (bits < 0) { screen_note(MOOD_HUH, W_MAKING_NO_TEXT, W_MAKING_TEXT_DID_NOT_FIT_TRY_AGAIN, screen_any_text); return; }
    story_show();
}
static void screen_type_count(lv_event_t *e) {
    screen_count(0, PAGE_COUNT,
                 W_MAKING_HOW_MANY_WORDS_ARE_SEED);
}
static void type_have(lv_event_t *e) { type_from_phone = false; screen_type_count(NULL); }
static void type_phone(lv_event_t *e) { type_from_phone = true; screen_type_count(NULL); }

/* ---------------- your addresses ---------------- */
/* Every coin the app shows, in its order, each a marble in the colour its project is known by (shared/styles.js coin_colours). Its address screen is that colour, with the code and the address straight on it. The eye marble
   shows the private key and its path, after a question; it hides by itself after 10 seconds. */
_Static_assert(sizeof COIN_FILL / sizeof *COIN_FILL == AC_COUNT && sizeof COIN_INK == sizeof COIN_FILL, "shared/styles.js coin_colours: one for each coin");
static int addr_coin, addr_index;
static void screen_addresses(lv_event_t *e);
static void screen_address(lv_event_t *e);
#define KEY_QR ((int)(STY_KEY_CODE + 1.5f))
static uint16_t *key_qr_buf;                             /* a private key's code; wiped when it leaves the screen */
/* a small QR drawn into a picture w wide, its box's top left corner at x0, y0; margin: the empty cells the box keeps round it */
static bool qr_into(uint16_t *buf, int w, int x0, int y0, int box, int margin, const char *t, enum qrcodegen_Ecc ecc, uint32_t ink) {
    if (!qrcodegen_encodeText(t, qr_tmp, qr_mod, ecc, 1, 10, qrcodegen_Mask_AUTO, true)) { qr_forget(); return false; }
    int n = qrcodegen_getSize(qr_mod), cell = LV_MAX(2, box / (n + 2 * margin)), at = (box - cell * n) / 2;
    uint16_t d = lv_color_to_u16(lv_color_hex(ink));
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(qr_mod, x, y))
        for (int j = 0; j < cell; j++) for (int i = 0; i < cell; i++) buf[(y0 + at + y * cell + j) * w + x0 + at + x * cell + i] = d;
    qr_forget(); return true;
}
/* The same without a picture of it, for a board with little memory: from its squares each time. What it says is wiped with it */
typedef struct { int at, side2; uint16_t bg, ink; uint8_t mod[qrcodegen_BUFFER_LEN_FOR_VERSION(10)]; } small_code;
QUICK static void small_code_paint(lv_event_t *e) {
    const small_code *q = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return;
    lv_area_t a, o; lv_obj_get_coords(lv_event_get_target(e), &o); if (!lv_area_intersect(&a, &o, &l->_clip_area)) return; const int stride = l->draw_buf->header.stride / 2;
    for (int y = a.y1; y <= a.y2; y++) { uint16_t *px = (uint16_t *)l->draw_buf->data + (y - l->buf_area.y1) * stride - l->buf_area.x1; for (int x = a.x1; x <= a.x2; x++) px[x] = q->bg; }
    squares(l, q->mod, o.x1 + q->at, o.y1 + q->at, q->side2, q->ink);
}
static void small_code_gone(lv_event_t *e) { small_code *q = lv_event_get_user_data(e); memzero(q, sizeof *q); heap_caps_free(q); }
static lv_obj_t *small_code_make(lv_obj_t *s, int box, int margin, const char *t, uint32_t bg, uint32_t ink) {   /* as qr_into() */
    small_code *q = heap_caps_malloc(sizeof *q, OUTSIDE_MEM); if (!q) return NULL;
    if (!qrcodegen_encodeText(t, qr_tmp, qr_mod, qrcodegen_Ecc_LOW, 1, 10, qrcodegen_Mask_AUTO, true)) { qr_forget(); heap_caps_free(q); return NULL; }
    const int n = qrcodegen_getSize(qr_mod), cell = LV_MAX(2, box / (n + 2 * margin)); q->side2 = 2 * cell; q->at = (box - cell * n) / 2; q->bg = lv_color_to_u16(lv_color_hex(bg)); q->ink = lv_color_to_u16(lv_color_hex(ink)); memcpy(q->mod, qr_mod, sizeof q->mod); qr_forget();
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, box, box); lv_obj_add_event_cb(o, small_code_paint, LV_EVENT_DRAW_MAIN, q); lv_obj_add_event_cb(o, small_code_gone, LV_EVENT_DELETE, q); return o;
}
static bool key_qr_draw(lv_obj_t *s, const char *t, int box, int y, uint32_t bg, uint32_t ink) {   /* box wide, on its page's own ground, which is its margin */
    if (!ROOMY) { lv_obj_t *o = small_code_make(s, box, 0, t, bg, ink); if (o) lv_obj_align(o, LV_ALIGN_TOP_MID, 0, y); return o != NULL; }
    if (!key_qr_buf) key_qr_buf = heap_caps_malloc(KEY_QR * KEY_QR * 2, OUTSIDE_MEM);
    if (!key_qr_buf) return false;
    uint16_t b = lv_color_to_u16(lv_color_hex(bg)); for (int i = 0; i < box * box; i++) key_qr_buf[i] = b;
    if (!qr_into(key_qr_buf, box, 0, 0, box, 0, t, qrcodegen_Ecc_LOW, ink)) return false;
    lv_obj_t *cv = lv_canvas_create(s);
    lv_canvas_set_buffer(cv, key_qr_buf, box, box, LV_COLOR_FORMAT_RGB565);
    lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, y);
    return true;
}
/* a long code in rows of per letters, monospaced like the app's cards; y: the first one's middle; line: from row to row */
static lv_obj_t *code_rows(lv_obj_t *s, const char *t, int per, const lv_font_t *f, float y, float line, uint32_t ink) {
    char b[260]; size_t n = strlen(t), o = 0; for (size_t i = 0; i < n && o + 2 < sizeof b; i++) { if (i && i % per == 0) b[o++] = '\n'; b[o++] = t[i]; } b[o] = 0; const int h = lv_font_get_line_height(f);
    lv_obj_t *l = lv_label_create(s); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, lv_color_hex(ink), 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_line_space(l, (int)lrintf(line) - h, 0); lv_label_set_text(l, b); memzero(b, sizeof b); lv_obj_align(l, LV_ALIGN_TOP_MID, 0, (int)lrintf(y - h / 2.0f)); return l;
}
static void wipe_label(lv_event_t *e) { char *t = lv_label_get_text(lv_event_get_target(e)); if (t) memzero(t, strlen(t)); }
static lv_obj_t *key_cv;                                  /* the key QR now on screen, if any */
static void wipe_key_qr(lv_event_t *e) { if (lv_event_get_target(e) == key_cv) { key_cv = NULL; if (key_qr_buf) memzero(key_qr_buf, KEY_QR * KEY_QR * 2); } }
/* The coins shown: a bit for each coin, kept in the settings. A new puck starts with a few, from shared/settings.js; Add
   coins puts more there. */
static uint32_t addr_pick = SET_DEF_COINS;
static EXT_RAM_BSS_ATTR menu_item addr_items[AC_COUNT + 2];
static bool coin_known(int i) { return !watching || app_addresses(i, false) > 0; }   /* a watch key has only some of the coins */
static bool coin_shown(int i) { return addr_pick >> i & 1 && coin_known(i); }
static void key_warning(lv_event_t *e);
typedef struct { uint16_t *px; int stride, x1, y1, x2, y2; } glass_pic;   /* px: where pixel 0, 0 of the glass is or would be */
static void mask_on(const glass_pic *q, const uint8_t *a, int w, int h, float x, float y, float s, uint32_t c, float opa) {   /* a mask, its middle at x, y, s times its size, never more than 1: each pixel is the mean of what lies under it */
    const int W = LV_MIN(120, (int)lrintf(w * s)), H = (int)lrintf(h * s), X0 = (int)lrintf(LCD_R + x * LCD_F - W / 2.0f), Y0 = (int)lrintf(LCD_R + y * LCD_F - H / 2.0f), o = (int)(LV_CLAMP(0.0f, opa, 1.0f) * 256); if (W < 1 || H < 1 || !o || Y0 > q->y2 || Y0 + H <= q->y1 || X0 > q->x2 || X0 + W <= q->x1) return;
    const uint32_t kx = (uint32_t)w * 256 / W, ky = (uint32_t)h * 256 / H, all = kx * ky >> 8; const uint16_t ink = lv_color_to_u16(lv_color_hex(c)); const uint32_t I = (ink | (uint32_t)ink << 16) & 0x07E0F81Fu; uint32_t line[120];
    for (int r = LV_MAX(0, q->y1 - Y0); r < H && Y0 + r <= q->y2; r++) {
        memset(line, 0, (size_t)W * sizeof *line); const uint32_t v0 = (uint32_t)r * ky, v1 = v0 + ky;
        for (uint32_t v = v0 >> 8; v < (uint32_t)h && v << 8 < v1; v++) { const uint32_t wy = LV_MIN(v1, (v + 1) << 8) - LV_MAX(v0, v << 8); const uint8_t *g = a + v * (uint32_t)w; uint32_t u0 = 0; for (int k = 0; k < W; k++, u0 += kx) for (uint32_t u = u0 >> 8; u < (uint32_t)w && u << 8 < u0 + kx; u++) if (g[u]) line[k] += g[u] * ((LV_MIN(u0 + kx, (u + 1) << 8) - LV_MAX(u0, u << 8)) * wy >> 8); }
        uint16_t *const p = q->px + (Y0 + r) * q->stride + X0; for (int k = LV_MAX(0, q->x1 - X0); k < W && X0 + k <= q->x2; k++) if (line[k]) { const uint32_t t = LV_MIN(32u, (line[k] / all * (uint32_t)o + 1024) >> 11); if (!t) continue; uint32_t d = p[k]; d = (d | d << 16) & 0x07E0F81Fu; d = (d * (32 - t) + I * t) >> 5 & 0x07E0F81Fu; p[k] = (uint16_t)(d | d >> 16); }
    }
}
/* An open coin, a page with two sides. The front: the code in the middle, straight on the coin's own colour, with its address, short, on one row under it; over them the area at the top (top_area.c) in the same two
   colours the other way round, with the coins on a carousel; at the foot what is on it, once that is known, with the coin's name, and the address's number. A finger on the page moves it, up and down to another
   address, sideways to another coin, their colours going over into each other; on the area, sideways turns the coins. Its back has the whole address, and its key. Sizes: shared/styles.js addresses */
#define AP_BOX (STY_ADR_CODE_BOTTOM - STY_ADR_CODE_TOP)
#define AP_W (AP_BOX + 8)                                   /* what turns: the code and the row under it */
#define AP_TOP (LCD_R + STY_ADR_CODE_TOP)
#define AP_ROWS ((int)(STY_ADR_SHORT_Y - LCD_R) + 14 - STY_ADR_CODE_BOTTOM)
#define AP_H (AP_BOX + AP_ROWS)
#define AP_N 8                                              /* the pages kept drawn: this one and the ones it can turn to */
static int ap_last(int coin) { return (int)app_addresses(coin, pn.on) - 1; }   /* with the keys put away some coins have only their first ones */
enum { AP_ASKED = 1, AP_CODED, AP_READY };                  /* asked for; its code is there, not its letters yet; all of it */
typedef struct { uint8_t *px; int coin, index; uint32_t used; volatile uint8_t state; char text[128]; address_ends ends; } ap_page;   /* how much ink each pixel has; the one longest unused makes room */
/* A drawn page is 56 KB. Without outside memory px holds only the code's own squares, 0.4 KB, and they and the letters are drawn each time. */
#define AP_SMALL qrcodegen_BUFFER_LEN_FOR_VERSION(10)
static EXT_RAM_BSS_ATTR ap_page ap[AP_N]; static uint32_t ap_use; static uint16_t *ap_ink; static lv_timer_t *ap_timer;
static int ap_index[AC_COUNT];                              /* each coin keeps the address it was left on */
static int ap_coins[AC_COUNT], ap_coins_n;                  /* the coins it turns through: those under Addresses, in their order */
static lv_obj_t *ap_pad, *ap_wheel, *ap_area, *ap_row, *ap_sum_l, *ap_name, *ap_line;   /* the page itself; the coins, turned on the area at the top, and what draws them; at the foot the amount where it has a row of its own, the coin's name, and the address's number */
static float ap_at[2], ap_past; static leaf_t ap_leaf, ap_side; static bool ap_turns; static uint32_t ap_tm;   /* ap_at: where the coins and the addresses stand, between two as well; ap_past: how far past the first or the last coin; ap_leaf, ap_side: the address and the coin under a finger; ap_turns: the carousel is being turned by the page, not by a finger */
static int ap_nth(int i) { return LV_CLAMP(0, i, ap_coins_n - 1); }
static int ap_coin_at(int c) { for (int i = 0; i < ap_coins_n; i++) if (ap_coins[i] == c) return i; return 0; }
static ap_page *ap_find(int coin, int index) { for (int i = 0; i < AP_N; i++) if (ap[i].px && ap[i].used && ap[i].coin == coin && ap[i].index == index) return &ap[i]; return NULL; }
/* What takes long, working out the address and its code, is done by the other half of the chip, beside all that moves: at 0.1 seconds an address it was felt in every turn. It
   touches nothing but its page, the seed, which it only reads, and buffers of its own */
static void ap_code(ap_page *p) {
    if (!app_address(&master, &edm, p->coin, (uint32_t)p->index, p->text, sizeof p->text)) snprintf(p->text, sizeof p->text, "?");   /* in the letters that coin's own rules give it: nothing here changes them */
    memset(p->px, 0, ROOMY ? AP_W * AP_H : AP_SMALL); const size_t len = qrcodegen_BUFFER_LEN_FOR_VERSION(10); uint8_t *b = heap_caps_malloc(2 * len, OUTSIDE_MEM);
    if (b && qrcodegen_encodeText(p->text, b, b + len, strlen(p->text) > 42 ? qrcodegen_Ecc_LOW : qrcodegen_Ecc_MEDIUM, 1, 10, qrcodegen_Mask_AUTO, true)) {
        if (!ROOMY) memcpy(p->px, b + len, len); else {
        const int n = qrcodegen_getSize(b + len), one = LV_MAX(2, AP_BOX / n), at = (AP_BOX - one * n) / 2;
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) if (qrcodegen_getModule(b + len, x, y)) for (int j = 0; j < one; j++) memset(p->px + (at + y * one + j) * AP_W + (AP_W - AP_BOX) / 2 + at + x * one, 255, one);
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
static float ap_code_w(const ap_page *p) { const int n = ROOMY ? 0 : qrcodegen_getSize(p->px); if (n) return code_side(AP_BOX, n) * n / 2.0f; int a = 0, b = AP_W - 1; const uint8_t *const o = p->px + AP_W * (AP_BOX / 2); int l = AP_W, r = 0; for (int y = -AP_BOX / 2; y < AP_BOX / 2; y++) for (a = 0; a < l; a++) if (o[y * AP_W + a]) { l = a; break; } for (int y = -AP_BOX / 2; y < AP_BOX / 2; y++) for (b = AP_W - 1; b > r; b--) if (o[y * AP_W + b]) { r = b; break; } return r > l ? r - l + 1 : AP_BOX; }   /* the short address is just as wide */
static void ap_letters(ap_page *p) {                        /* the letters are LVGL's to draw, so here */
    if (p->state != AP_CODED) return; address_short(&p->ends, p->text, &lv_font_montserrat_16, ap_code_w(p), STY_ADR_SHORT_LEAST); if (!ROOMY) { p->state = AP_READY; return; }
    if (!ap_ink) ap_ink = heap_caps_malloc(AP_W * AP_ROWS * 2, OUTSIDE_MEM);
    if (!ap_ink) return;
    memset(ap_ink, 0, AP_W * AP_ROWS * 2);
    static lv_draw_buf_t db; lv_draw_buf_init(&db, AP_W, AP_ROWS, LV_COLOR_FORMAT_RGB565, AP_W * 2, ap_ink, AP_W * AP_ROWS * 2); lv_obj_t *cv = lv_canvas_create(lv_layer_top()); lv_obj_add_flag(cv, LV_OBJ_FLAG_HIDDEN); lv_canvas_set_draw_buf(cv, &db); lv_layer_t la; lv_canvas_init_layer(cv, &la);
    address_short_draw(&la, &p->ends, AP_W / 2.0f, STY_ADR_SHORT_Y - LCD_R - STY_ADR_CODE_BOTTOM, lv_color_white()); lv_canvas_finish_layer(cv, &la); lv_obj_delete(cv);
    uint8_t *o = p->px + AP_BOX * AP_W; for (int i = 0; i < AP_W * AP_ROWS; i++) { const uint8_t v = (uint8_t)((ap_ink[i] >> 5 & 63) * 255 / 63); if (v) o[i] = v; }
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
    const int f = (int)floorf(ap_at[0] + 1e-4f), i = ap_nth(f), j = ap_nth(f + 1); const float t = roundf(LV_CLAMP(0.0f, ap_at[0] - f, 1.0f) * 16) / 16;
    *bg = mixc(lv_color_hex(coin_adr(ap_coins[i], 0)), lv_color_hex(coin_adr(ap_coins[j], 0)), t); *ink = mixc(lv_color_hex(coin_adr(ap_coins[i], 1)), lv_color_hex(coin_adr(ap_coins[j], 1)), t);
}
QUICK static void ap_blit(lv_layer_t *l, const ap_page *p, int dx, int dy, lv_color_t ink) {   /* dx, dy: how far it is from its place */
    if (!p || l->color_format != LV_COLOR_FORMAT_RGB565 || LV_ABS(dx) > LCD_R + AP_W / 2 || LV_ABS(dy) > 2 * LCD_R) return;
    if (!ROOMY) {
        const int n = qrcodegen_getSize(p->px), side2 = code_side(AP_BOX, n);
        address_short_draw(l, &p->ends, LCD_R + dx, STY_ADR_SHORT_Y + dy, ink); squares(l, p->px, code_at(LCD_R + dx, side2, n), code_at(AP_TOP + AP_BOX / 2 + dy, side2, n), side2, lv_color_to_u16(ink)); return;
    }
    const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int X = LCD_R - AP_W / 2 + dx, Y = AP_TOP + dy, x1 = LV_MAX(c->x1, X), x2 = LV_MIN(c->x2, X + AP_W - 1), y1 = LV_MAX(c->y1, Y), y2 = LV_MIN(c->y2, Y + AP_H - 1), w = l->draw_buf->header.stride / 2; const uint16_t k = lv_color_to_u16(ink);
    for (int y = y1; y <= y2; y++) {
        uint16_t *const o = (uint16_t *)l->draw_buf->data + (y - b->y1) * w - b->x1; const uint8_t *const a = p->px + (y - Y) * AP_W - X;
        for (int x = x1; x <= x2; x++) if (a[x] >= 8) o[x] = a[x] > 247 ? k : lv_color_16_16_mix(k, o[x], a[x]);
    }
}
static void ap_two(lv_layer_t *l, const ap_page *a, const ap_page *b, float t, bool across, lv_color_t ink) {   /* from a to b, t of the way */
    const float far = across ? STY_ADR_PAGE : STY_ADR_PAGE_DOWN; const int da = (int)lrintf(-t * far), db = (int)lrintf((1 - t) * far); ap_blit(l, a, across ? da : 0, across ? 0 : da, ink); ap_blit(l, b, across ? db : 0, across ? 0 : db, ink);
}
static const ap_page *ap_there(int coin, int i) { return i < 0 || i > ap_last(coin) ? NULL : ap_of(coin, i); }
static void ap_paint(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); lv_color_t bg, ink; ap_pair(&bg, &ink); const int i = (int)floorf(ap_at[0] + 1e-4f); const float t = ap_at[0] - i;
    if (fabsf(t) > .002f) { const int p = ap_coins[ap_nth(i)], q = i + 1 < ap_coins_n ? ap_coins[ap_nth(i + 1)] : -1; ap_two(l, ap_of(p, ap_index[p]), q < 0 ? NULL : ap_of(q, ap_index[q]), t, true, ink); return; }
    if (ap_past) { ap_blit(l, ap_of(addr_coin, ap_index[addr_coin]), (int)lrintf(-ap_past * STY_ADR_PAGE), 0, ink); return; }   /* before the first coin and after the last it gives a little */
    const int p = (int)floorf(ap_at[1] + .002f); const float s = LV_MAX(0.0f, ap_at[1] - p); ap_two(l, ap_there(addr_coin, p), s > .002f ? ap_there(addr_coin, p + 1) : NULL, s, false, ink);
}
/* The coins on the area at the top: the one in front, the ones beside it faint. A coin on its way goes from its place beside to its place in the middle, and its logo grows and gets its ink. The web app has the same in
   js/circle-wallet.js row; sizes: shared/styles.js addresses row */
static struct { int coin; float x, size, ink; } ap_logo[5]; static int ap_logos;   /* where all of it stands now */
static void ap_row_step(void) {
    const float at = ap_at[0] + ap_past, rim = sqrtf((float)LCD_R * LCD_R - (LCD_R - STY_ADR_ROW_Y) * (LCD_R - STY_ADR_ROW_Y)) - STY_ADR_ROW_RIM, off = STY_ADR_ROW_APART + STY_ADR_ROW_SIDE, next = STY_ADR_ROW_LOGO / 2 + STY_ADR_ROW_APART + STY_ADR_ROW_SIDE / 2; const int i0 = LV_CLAMP(0, (int)lrintf(at), ap_coins_n - 1);
    __typeof__(ap_logo) logo; int nl = 0; memset(logo, 0, sizeof logo);
    for (int j = LV_MAX(0, i0 - 2); j <= LV_MIN(ap_coins_n - 1, i0 + 2); j++) {
        const float d = j - at, far = fabsf(d), u = LV_MIN(1.0f, far), s = d > 0 ? 1 : -1, out = LV_MAX(0.0f, far - 1), z = mixf(STY_ADR_ROW_LOGO, STY_ADR_ROW_SIDE, u); if (out >= 1) continue;
        const float x = s * next * u + s * out * off, ink = mixf(1, STY_ADR_ROW_FAINT, u) * (1 - out) * (u > 0 ? LV_CLAMP(0.0f, (rim - fabsf(x) - z / 2) / STY_ADR_ROW_LEAVE / u, 1.0f) : 1);
        if (ink > .01f) { logo[nl].coin = ap_coins[ap_nth(j)]; logo[nl].x = roundf(x * 4) / 4; logo[nl].size = roundf(z * 4) / 4; logo[nl++].ink = ink; }
    }
    if (ap_row && (nl != ap_logos || memcmp(logo, ap_logo, sizeof logo))) { ap_logos = nl; memcpy(ap_logo, logo, sizeof logo); lv_obj_invalidate(ap_row); }
}
QUICK static void ap_row_draw(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); lv_color_t bg, ink; ap_pair(&bg, &ink); if (l->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int w = l->draw_buf->header.stride / 2; const glass_pic q = { (uint16_t *)l->draw_buf->data - b->y1 * w - b->x1, w, c->x1, c->y1, c->x2, c->y2 };
    for (int i = 0; i < ap_logos; i++) { const lv_image_dsc_t *const p = COIN_LOGO[ap_logo[i].coin]; mask_on(&q, p->data, p->header.w, p->header.h, ap_logo[i].x / LCD_F, (STY_ADR_ROW_Y - LCD_R) / LCD_F, ap_logo[i].size / p->header.h, lv_color_to_u32(bg) & 0xFFFFFF, ap_logo[i].ink); }
}
static float ap_beside(void *x) { return (STY_ADR_ROW_LOGO + STY_ADR_ROW_APART) / 2; }
/* The area itself, in the style's own two colors: bg what it is in, border the page it lies on */
static void area_draw(lv_event_t *e) {
    lv_obj_t *const o = lv_event_get_target(e); lv_layer_t *const l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return; int stride; lv_area_t c; uint16_t *const px = layer_at(e, &stride, &c); lv_area_t a; lv_obj_get_coords(o, &a);
    top_area q; top_area_set(&q, a.y1 + STY_TOP_STOP, 0, rgb_of(lv_obj_get_style_bg_color(o, 0)), rgb_of(lv_obj_get_style_border_color(o, 0)), flat ? 0 : set_dome); top_area_rows(&q, px, stride, c.x1, c.y1, c.x2, c.y2);
}
static void area_colors(lv_obj_t *o, lv_color_t c, lv_color_t page) { lv_obj_set_style_bg_color(o, c, 0); lv_obj_set_style_border_color(o, page, 0); lv_obj_invalidate(o); }
static lv_obj_t *area_make(lv_obj_t *s, lv_color_t c, lv_color_t page) {
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R, top_area_ends(STY_TOP_STOP)); lv_obj_set_pos(o, 0, 0); lv_obj_add_event_cb(o, area_draw, LV_EVENT_DRAW_MAIN, NULL); area_colors(o, c, page); return o;
}
/* At the foot: "0.1 Bitcoin", or the name, with a row over it that says why while the amount isn't known, and the address's number. An amount too wide for one row with the name has a row of its own, with fewer digits after the point where that is
   still too wide, never rounded up */
static bool ap_net;                                         /* amounts are looked up: it knows a Wi-Fi */
static uint32_t ap_said;                                    /* until when the number's place says something else */
static void row_put(lv_obj_t *l, const char *t, const lv_font_t *f, float y, float ink) {
    if (strcmp(lv_label_get_text(l), t)) lv_label_set_text(l, t); if (lv_obj_get_style_text_font(l, 0) != f) lv_obj_set_style_text_font(l, f, 0); const int at = (int)lrintf(y - LCD_R); if (lv_obj_get_y_aligned(l) != at) lv_obj_align(l, LV_ALIGN_CENTER, 0, at);
    const lv_opa_t o = (lv_opa_t)(255 * LV_CLAMP(0.0f, ink, 1.0f)); if (lv_obj_get_style_text_opa(l, 0) != o) lv_obj_set_style_text_opa(l, o, 0);
}
static void ap_foot(void) {
    const int f = (int)floorf(ap_at[0] + 1e-4f), i = ap_nth(f), j = ap_nth(f + 1), i0 = (int)floorf(ap_at[1] + .001f); const float t = LV_CLAMP(0.0f, ap_at[0] - f, 1.0f), v = LV_MAX(0.0f, ap_at[1] - i0), s = t > .002f ? t : v, much = fabsf(1 - 2 * s);   /* on the way from one to the next, the one goes out and the other comes in */
    const int c = ap_coins[t > .5f ? j : i], n = LV_CLAMP(0, t > .002f ? ap_index[c] : i0 + (v > .5f), ap_last(c)); int c_ = c; const token *const tok = token_at(&c_); char name[40], sum[24] = "", b[96]; token_place(tok, c_, name, sizeof name); bool fresh = true, three = false; const ap_page *p = ap_find(c, n); if (!p || p->state < AP_CODED || !amounts_get(amount_of(c), p->text, sum, sizeof sum, &fresh)) sum[0] = 0;
    const network *const net = network_at(c); const bool on = tok || (net && net->chain != 1); const char *const unit = tok ? tok->unit : on ? net->unit : ""; if (on && (sum[0] || tok)) { char q[32]; snprintf(q, sizeof q, sum[0] ? "%s %s" : "%s%s", sum, unit); snprintf(b, sizeof b, W_WALLET_COIN_ON_NETWORK, q, name); } else snprintf(b, sizeof b, sum[0] ? "%s %s" : "%s%s", sum, name);
    const lv_font_t *big = &lv_font_montserrat_22; if (tok && text_w(b, big) > STY_ADR_NAME_WIDE) big = &lv_font_montserrat_20;
    if (sum[0] && text_w(b, big) > STY_ADR_NAME_WIDE) { three = true; while (strchr(sum, '.') && text_w(sum, &lv_font_montserrat_18) > STY_ADR_NAME_WIDE) { char *e = sum + strlen(sum) - 1; *e = 0; if (e > sum && e[-1] == '.') e[-1] = 0; } if (on) { strncat(sum, " ", sizeof sum - strlen(sum) - 1); strncat(sum, unit, sizeof sum - strlen(sum) - 1); } }
    const int miss = !sum[0] && ap_net && p && p->state >= AP_CODED ? amounts_missing(amount_of(c), p->text) : 0; const char *const row = miss == 2 ? W_WALLET_AMOUNT_UNREAD : miss ? W_WALLET_AMOUNT_LOOKING : sum; if (miss) three = true;
    const float old = fresh ? 1 : STY_ADR_OLD; row_put(ap_sum_l, three ? row : "", miss && text_w(row, &lv_font_montserrat_18) > STY_ADR_NAME_WIDE ? &lv_font_montserrat_16 : &lv_font_montserrat_18, STY_ADR_LINE_Y - 2 * STY_ADR_THREE_GAP, much * old); if (three && !miss) strlcpy(b, name, sizeof b); if (tok) strlcat(b, " " LV_SYMBOL_RIGHT, sizeof b);   /* a tap on it changes the network: main/nets_ui.inc */
    row_put(ap_name, b, three ? &lv_font_montserrat_18 : big, STY_ADR_LINE_Y - (three ? STY_ADR_THREE_GAP : STY_ADR_NAME_GAP), much * (three ? 1 : old));
    if (ap_said && lv_tick_get() < ap_said) return; ap_said = 0; snprintf(b, sizeof b, W_WALLET_ADDRESS_N, n + 1); row_put(ap_line, b, &lv_font_montserrat_18, STY_ADR_LINE_Y, much);
}
static const char *ap_named(int c, int i, int *n) {         /* "USDC on Base", or the coin's name, and the number of the address there */
    static char b[80]; char at[40]; const token *const t = token_at(&c); *n = i + 1; token_place(t, c, at, sizeof at); if (t) snprintf(b, sizeof b, W_WALLET_COIN_ON_NETWORK, t->unit, at); else strlcpy(b, at, sizeof b); return b;
}
static bool send_can(int coin);
static bool ap_sends(int c) { if (watching) return send_can(c); return token_at(&c) || network_at(c) || coin_by_tag(APP_COINS[c].id); }   /* it can sign a payment of that coin */
static void ap_send_shows(void) { if (mm_n > 0 && mm_scr == ap_scr) { const lv_opa_t o = ap_sends(addr_coin) ? LV_OPA_COVER : (lv_opa_t)(255 * STY_ADR_OFF); if (lv_obj_get_style_opa(mm[0].b, 0) != o) lv_obj_set_style_opa(mm[0].b, o, 0); } }
static void ap_arc_step(void) { ap_row_step(); ap_foot(); ap_send_shows(); }
/* What is on the address in front is asked about once it has stood still a moment, while the page is up. The JC3636W518 joins the Wi-Fi for that, if it knows one; the ESP32-C3 notes it for its updater */
static lv_timer_t *ap_money; static uint32_t ap_quiet;   /* ap_quiet: since when nothing has moved */
static bool money_on(void) {
#if UPD_LINE
    return net_known(NULL, 0);
#elif CONFIG_PUCK_AWAY
    return net_known(NULL, 0) && setting_int("away_sums", 0);   /* its updater can do it: one of before 1.1.524 can't */
#else
    return false;
#endif
}
static void ap_money_tick(lv_timer_t *tm) {
    static uint32_t turn; static int was[2]; const bool rest = !ap_leaf.on && !ap_side.on && !fm.on && !carousel_turns(ap_wheel); const uint32_t now = lv_tick_get(); if (!rest || was[0] != addr_coin || was[1] != addr_index) { ap_quiet = now; was[0] = addr_coin; was[1] = addr_index; }
    if (turn != amounts_turn() || (ap_said && now >= ap_said)) { turn = amounts_turn(); if (ap_timer) lv_timer_resume(ap_timer); } if (!ap_net || !rest || now - ap_quiet < 500) return;
    const ap_page *p = ap_find(addr_coin, addr_index); if (p && p->state >= AP_CODED) amounts_want(amount_of(addr_coin), p->text);
#if UPD_LINE
    if (amounts_due() && !newer_online()) newer_start(NEWER_SUMS);
#endif
}
static void ap_look(void) {                                 /* the screen in the colours it has now */
    static uint32_t was; lv_color_t bg, ink; ap_pair(&bg, &ink); const uint32_t k = lv_color_to_u32(bg); if (!ap_scr) { was = 0; return; }
    if (k != was || !lv_color_eq(lv_obj_get_style_bg_color(ap_scr, 0), bg)) { was = k; lv_obj_set_style_bg_color(ap_scr, bg, 0); area_colors(ap_area, ink, bg); lv_obj_invalidate(ap_row); lv_obj_t *const l[3] = { ap_sum_l, ap_name, ap_line }; for (int i = 0; i < 3; i++) lv_obj_set_style_text_color(l[i], ink, 0); }
    if (arc.bar && arc.scr == ap_scr && !lv_color_eq(lv_obj_get_style_text_color(arc.bar, 0), ink)) lv_obj_set_style_text_color(arc.bar, ink, 0);
    const bool across = ap_past || ap_at[0] != (int)ap_at[0]; const lv_area_t a = { across ? 0 : LCD_R - AP_W / 2, across ? AP_TOP : 0, across ? 2 * LCD_R - 1 : LCD_R + AP_W / 2, across ? AP_TOP + AP_H : 2 * LCD_R - 1 }; lv_obj_invalidate_area(ap_pad, &a);   /* the pages' own part of the glass */
}
static void ap_settled(void) {                              /* the coin and the address in front are the ones open now */
    addr_index = ap_index[addr_coin]; const uint32_t bg = coin_adr(addr_coin, 0), ink = coin_adr(addr_coin, 1); scr_bg = mm_cur_bg = bg; scr_ink = mm_cur_ink = ink;
    for (int i = 0; i < MM_SEEN; i++) if (mm_seen[i].items == addr_items) mm_seen[i].opened = (int8_t)ap_coin_at(addr_coin);   /* Back goes into this coin's circle */
    if (ap_timer) lv_timer_resume(ap_timer);                /* and the ones next to it are made ready */
}
static void ap_coin_in(int i) {                              /* coin i came to the front */
    if (addr_coin == ap_coins[i]) return; addr_coin = ap_coins[i]; ap_at[1] = addr_index = ap_index[addr_coin];
}
static void ap_turned(void *x, int i, bool done) { ap_coin_in(i); if (!done) click_play(); ap_settled(); }
static void ap_rolls(void *x, float at) { if (!ap_turns) { leaf_stop(&ap_leaf); leaf_stop(&ap_side); ap_past = 0; ap_at[1] = ap_index[addr_coin]; } ap_at[0] = at; ap_look(); if (ap_timer) lv_timer_resume(ap_timer); }
static void ap_go(float at) {                               /* the address moves, and its number with it; the one nearest the middle is in front */
    ap_at[1] = at; const int i = LV_CLAMP(0, (int)lrintf(at), ap_last(addr_coin)); if (i != ap_index[addr_coin]) { ap_index[addr_coin] = addr_index = i; click_play(); } ap_look();
}
static void ap_go_side(float at) {                          /* the coin moves, and the carousel with it */
    float in = LV_CLAMP(0.0f, at, (float)(ap_coins_n - 1)); ap_past = at - in; const int i = ap_nth((int)lrintf(in)); if (ap_coins[i] != addr_coin) { ap_coin_in(i); click_play(); } ap_turns = true; carousel_go(ap_wheel, in); ap_at[0] = in; ap_turns = false; ap_look();
}
static void ap_still(void) {                                /* whatever still moves is there at once */
    if (ap_leaf.on) { leaf_stop(&ap_leaf); ap_go(ap_index[addr_coin]); } if (ap_side.on) { leaf_stop(&ap_side); ap_go_side(ap_coin_at(addr_coin)); }
}
static void aw_adr(lv_obj_t *o, turns_t *q) { const float each = STY_CAR_FINGER / LCD_F; *q = (turns_t){ ap_at[1] * each, 0, ap_last(addr_coin) * each, each }; }   /* the pad in the bottom arc: up and down the addresses */
static void aw_adr_to(lv_obj_t *o, float at, bool done) { leaf_stop(&ap_leaf); at /= STY_CAR_FINGER / LCD_F; ap_go(done ? roundf(at) : LV_CLAMP(-.45f, at, ap_last(addr_coin) + .45f)); if (done) ap_settled(); if (ap_timer) lv_timer_resume(ap_timer); }
static void ap_tick(lv_timer_t *tm) {                       /* moves on after a finger let go, then draws the ones next to it, one a step */
    if (fm.on) return;                                      /* nothing beside a move between screens: it needs the whole chip */
    const float dt = LV_MIN(lv_tick_elaps(ap_tm), 50u) / 1000.0f; ap_tm = lv_tick_get(); if (ap_leaf.on && !ap_leaf.held) { const bool over = leaf_step(&ap_leaf, dt); ap_go(ap_leaf.at); if (over) ap_settled(); }
    if (ap_side.on && !ap_side.held) { const bool over = leaf_step(&ap_side, dt); ap_go_side(ap_side.at); if (over) ap_settled(); } ap_arc_step();
    const int k = ap_coin_at(addr_coin), n = ap_index[addr_coin]; const int want[7][2] = { { addr_coin, n }, { addr_coin, n + 1 }, { addr_coin, n - 1 }, { k + 1 < ap_coins_n ? ap_coins[ap_nth(k + 1)] : -1, 0 }, { k > 0 ? ap_coins[ap_nth(k - 1)] : -1, 0 }, { addr_coin, n + 2 }, { addr_coin, n - 2 } };
    for (int i = 0; i < AP_N; i++) if (ap[i].used && ap[i].state == AP_CODED) { ap_letters(&ap[i]); lv_obj_invalidate(ap_pad); return; }
    for (int i = 0; i < 7; i++) { const int c = want[i][0], q = i < 3 || i > 4 ? want[i][1] : c < 0 ? 0 : ap_index[c]; if (c < 0 || q < 0 || q > ap_last(c)) continue; const ap_page *p = ap_ask(c, q); if (!p || p->state != AP_READY) return; }
    if (ap_leaf.on || ap_side.on || fm.on || carousel_turns(ap_wheel)) return;
    lv_timer_pause(ap_timer);                               /* all drawn and still: nothing more to do until a touch */
}
static bool ap_finger(lv_event_code_t c) {                  /* on the page up and down to another address, sideways to another coin; on the area at the top sideways turns the coins on it. True once it moves something */
    static lv_point_t p0; static bool told, wheel, side; lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const uint32_t ms = lv_tick_get(); if (ap_timer) lv_timer_resume(ap_timer);
    if (c == LV_EVENT_PRESSED) {
        p0 = p; ap_leaf.lo = ap_side.lo = 0; ap_leaf.hi = ap_last(addr_coin); ap_side.hi = ap_coins_n - 1; wheel = hypotf(p.x - LCD_R, p.y - STY_TOP_STOP + DOME_R) < DOME_R;
        if (wheel) { ap_still(); told = false; carousel_touch(ap_wheel, c, p); return false; } told = ap_leaf.on || ap_side.on; if (ap_leaf.on) { side = false; leaf_grab(&ap_leaf, ap_at[1], ms); } else if (ap_side.on) { side = true; leaf_grab(&ap_side, ap_at[0], ms); } return told;   /* one that still moves stops under the finger, and goes on the way it went */
    }
    leaf_t *q = side ? &ap_side : &ap_leaf;
    if (c == LV_EVENT_PRESSING) {
        const int X = LV_ABS(p.x - p0.x), Y = LV_ABS(p.y - p0.y);
        if (!told) { if (LV_MAX(X, Y) < STY_LEAF_START) return false; told = true; side = X > Y; q = side ? &ap_side : &ap_leaf; if (wheel && !side) { wheel = false; carousel_touch(ap_wheel, LV_EVENT_PRESS_LOST, p0); carousel_go(ap_wheel, ap_coin_at(addr_coin)); } if (!wheel) { ap_still(); leaf_grab(q, side ? ap_coin_at(addr_coin) : ap_index[addr_coin], ms); } }
        if (wheel) { carousel_touch(ap_wheel, c, p); return told; } if (!q->held) return told; const float was = q->at; leaf_drag(q, side ? (p0.x - p.x) / (float)STY_ADR_PAGE : (p0.y - p.y) / (float)STY_ADR_PAGE_DOWN, ms); if (q->at != was) (side ? ap_go_side : ap_go)(q->at); return told;
    }
    if (wheel) { wheel = false; carousel_touch(ap_wheel, c, p); return told; } if (!q->held) return told; leaf_let_go(q, c != LV_EVENT_RELEASED, ms); ap_tm = ms; return told;
}
static bool nets_under(lv_point_t p); static void nets_open(void);
static void ap_touch(lv_event_t *e) {
    static lv_point_t p0; const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); if (c == LV_EVENT_PRESSED) p0 = p; const bool told = ap_finger(c);
    if (c == LV_EVENT_RELEASED && !told && nets_under(p0) && LV_MAX(LV_ABS(p.x - p0.x), LV_ABS(p.y - p0.y)) < STY_LEAF_START) nets_open();
}
static void ap_money_end(void) {
    if (ap_money) { lv_timer_delete(ap_money); ap_money = NULL; }
#if UPD_LINE
    if (newer_online() && !newer_busy()) newer_stop();      /* it was only there for this page */
#endif
}
static void ap_gone(lv_event_t *e) { if (lv_event_get_target(e) != ap_scr) return; ap_scr = ap_pad = ap_wheel = ap_area = ap_row = ap_sum_l = ap_name = ap_line = NULL; if (ap_timer) { lv_timer_delete(ap_timer); ap_timer = NULL; } ap_money_end(); ap_hands(false); }
static void address_back(lv_event_t *e), key_hide(lv_event_t *e);
static void round_sign_draw(lv_event_t *e) { lv_obj_t *o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); sign_draw(lv_event_get_layer(e), (sign_icon)(intptr_t)lv_event_get_user_data(e), (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, lv_area_get_width(&a) / 38.0f, lv_obj_get_style_text_color(lv_obj_get_child(o, 0), 0), lv_obj_get_style_opa(o, 0)); }
static void round_sign(int i, sign_icon w) { lv_obj_add_flag(lv_obj_get_child(mm[i].b, 0), LV_OBJ_FLAG_HIDDEN); lv_obj_add_event_cb(mm[i].b, round_sign_draw, LV_EVENT_DRAW_MAIN, (void *)(intptr_t)w); lv_obj_set_style_bg_color(mm[i].b, lv_color_hex(mm[i].bg), 0); }   /* a picture in place of its name */
static void send_start(void);
static void ap_send(lv_event_t *e) {
    if (send_can(addr_coin)) { send_start(); return; } if (ap_sends(addr_coin)) { from_address = true; flow_ready(NULL); return; }
    ap_said = lv_tick_get() + 2000; row_put(ap_line, watching && addr_coin == AC_BTC && !money_on() ? W_SPEECH_NEEDS_WI_FI : W_WALLET_ONLY_RECEIVING, &lv_font_montserrat_18, STY_ADR_LINE_Y, 1); if (ap_timer) lv_timer_resume(ap_timer);
}
static void address_show(void) {
    const uint32_t bg = coin_adr(addr_coin, 0), ink = coin_adr(addr_coin, 1); scr_bg = bg; scr_ink = ink; from_address = false; ap_said = 0;
    static EXT_RAM_BSS_ATTR menu_item items[3]; const menu_do does[] = { { "send", ap_send, 0 }, { "key", address_back, 0 } };   /* shared/menu.js address: no Copy and no Share here */
    static const float at[3][3] = { { STY_ADR_SEND_X, STY_ADR_SEND_Y, STY_ADR_BIG }, { STY_ADR_EYE_X, STY_ADR_EYE_Y, STY_ADR_BIG } }; int n = menu_from("address", does, MENU_N(does), items, 2); items[n++] = menu_back(screen_addresses);
    int k = mm_seen_find(items, n); if (k >= 0) { mm_seen[k].bg = bg; mm_seen[k].ink = ink; }   /* another coin's since */
    lv_obj_t *s = new_screen(), *old = ap_scr; pad_room(); keep_awake = true; page_is(s, key_hide);   /* a code on the screen */
    if (old) { lv_obj_remove_event_cb(old, ap_gone); lv_timer_delete(ap_timer); ap_timer = NULL; if (ap_money) { lv_timer_delete(ap_money); ap_money = NULL; } }
    ap_scr = s; ap_turns = false; ap_past = 0; leaf_stop(&ap_leaf); leaf_stop(&ap_side); ap_forget(); ap_hands(true);   /* drawn anew: another seed may be open since */
    ap_coins_n = 0; for (int i = 0; i < AC_COUNT; i++) if (coin_shown(i) || i == addr_coin) ap_coins[ap_coins_n++] = i;
    ap_at[0] = ap_coin_at(addr_coin); ap_at[1] = ap_index[addr_coin];
    lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);   /* plain, as the pages move over it */
    lv_obj_add_event_cb(s, ap_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *pad = ap_pad = lv_obj_create(s); lv_obj_remove_style_all(pad); lv_obj_set_size(pad, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(pad, LV_OBJ_FLAG_GESTURE_BUBBLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(pad, ap_paint, LV_EVENT_DRAW_MAIN, NULL);
    static const lv_event_code_t on[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
    for (int i = 0; i < 4; i++) lv_obj_add_event_cb(pad, ap_touch, on[i], NULL);
    ap_area = area_make(s, lv_color_hex(ink), lv_color_hex(bg)); lv_obj_t **const rows[3] = { &ap_sum_l, &ap_name, &ap_line }; for (int i = 0; i < 3; i++) { lv_obj_t *l = *rows[i] = lv_label_create(s); lv_label_set_text(l, ""); lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_style_text_color(l, lv_color_hex(ink), 0); }
    ap_row = lv_obj_create(s); lv_obj_remove_style_all(ap_row); lv_obj_remove_flag(ap_row, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); { const int h = (int)STY_ADR_ROW_LOGO + 4; lv_obj_set_size(ap_row, 2 * LCD_R, h); lv_obj_set_pos(ap_row, 0, (int)lrintf(STY_ADR_ROW_Y - h / 2.0f)); } lv_obj_add_event_cb(ap_row, ap_row_draw, LV_EVENT_DRAW_MAIN, NULL); ap_logos = 0;
    const carousel coins = { .n = ap_coins_n, .runs = true, .bare = true, .side = ap_beside, .turned = ap_turned, .rolls = ap_rolls };
    ap_wheel = carousel_make(s, LCD_R, (int)STY_ADR_ROW_Y, &coins, ap_coin_at(addr_coin)); lv_obj_remove_flag(ap_wheel, LV_OBJ_FLAG_CLICKABLE);   /* the page's own finger turns it */
    mm_called = PAGE_ADDRESS; mm_placed = at; marble_menu(s, NULL, items, n, NULL); round_sign(0, SIGN_SEND); round_sign(1, SIGN_LOOK);
    lv_obj_remove_event_cb(s, pull_ev); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(s, ap_touch, on[i], NULL);   /* while his guide speaks the codes wait, and a finger lands on the page itself: it turns them just the same */
    ap_now(addr_coin, addr_index); ap_timer = lv_timer_create(ap_tick, 16, NULL); ap_net = money_on(); ap_quiet = lv_tick_get(); ap_money = lv_timer_create(ap_money_tick, 250, NULL); ap_arc_step(); ap_settled(); ap_look();
    arc_turns(0, ap_wheel, aw_car, aw_car_to); arc_turns(1, ap_pad, aw_adr, aw_adr_to);   /* sideways the coins, up and down the addresses */
    guide_here(GD_S_SCREEN_ADDRESS); show(s); ap_send_shows();
}
#include "nets_ui.inc"
static void address_again(lv_event_t *e) { address_show(); }
#include "send_ui.inc"
/* Its back: the whole address in groups, and a field where nothing but made-up marks is blurred, and under it the circle that shows the key. The eye turns the page like a coin, and so does a swipe up. The key is worked out only once it may be
   shown, stands alone then, with a ring that runs out, and is wiped. As in js/circle-wallet.js; sizes: shared/styles.js addresses back and key */
static struct { char text[128]; const lv_font_t *f; uint8_t *veil; int w, h, y; bool lng; } ab;   /* veil: how much ink each dot of the field has */
static void ab_gone(lv_event_t *e) { if (lv_event_get_target(e) == ab_scr) { ab_scr = NULL; heap_caps_free(ab.veil); ab.veil = NULL; } }
static void soften(uint8_t *a, int w, int h, int r, uint8_t *t) {   /* the mean of r dots to each side, across and then down */
    for (int pass = 0; pass < 2; pass++) {
        const int n = pass ? h : w, m = pass ? w : h, one = pass ? w : 1, next = pass ? 1 : w; for (int j = 0; j < m; j++) { uint8_t *const p = a + j * next; int sum = 0; for (int i = -r; i <= r; i++) sum += i >= 0 && i < n ? p[i * one] : 0; for (int i = 0; i < n; i++) { t[i] = (uint8_t)(sum / (2 * r + 1)); sum += (i + r + 1 < n ? p[(i + r + 1) * one] : 0) - (i - r >= 0 ? p[(i - r) * one] : 0); } for (int i = 0; i < n; i++) p[i * one] = t[i]; }
    }
}
static float ab_ease(float v, float from) { const float t = LV_CLAMP(0.0f, (v - from) / (1 - from), 1.0f); return t * t * (3 - 2 * t); }
static void ab_veil(void) {
    static const float ROWS[2] = STY_VEIL_ROWS; const int w = ab.w, h = ab.h, all = w * h, more = LV_MAX(w, h); uint8_t *const a = heap_caps_calloc(1, all, OUTSIDE_MEM), *const far = heap_caps_calloc(1, all + more, OUTSIDE_MEM); heap_caps_free(ab.veil); ab.veil = a; if (!a || !far) { heap_caps_free(a); heap_caps_free(far); ab.veil = NULL; return; } uint32_t s = 7;
    #define NEXT (s = (uint32_t)((uint64_t)s * 16807 % 2147483647), s / 2147483647.0f)
    for (int j = 0; j < 3; j++) for (int i = 0; i < 17; i++) { const float p = NEXT, q = NEXT; const int x = (int)(w / 2.0f - 108 + i * 13), y = (int)(h * (ROWS[0] + ROWS[1] * j) + p * 3 - 7), e = x + (int)(6 + q * 5), f = y + (int)(13 - p * 4); for (int Y = LV_MAX(0, y); Y < LV_MIN(h, f); Y++) for (int X = LV_MAX(0, x); X < LV_MIN(w, e); X++) a[Y * w + X] = 255; }
    #undef NEXT
    memcpy(far, a, all); for (int k = 0; k < 3; k++) { soften(a, w, h, (int)lrintf(STY_VEIL_BLUR * .9f), far + all); soften(far, w, h, (int)lrintf(STY_VEIL_BLUR_FAR * .9f), far + all); }
    for (int x = 0; x < w; x++) { const float e = ab_ease(fabsf(x + .5f - w / 2.0f) / (w / 2.0f), STY_VEIL_SIDES), m = LV_MIN(1.0f, 1.5f * e), n = (1 - m) * (1 - e), q = m * (1 - e); for (int y = 0; y < h; y++) { const int i = y * w + x; a[i] = (uint8_t)LV_MIN(255.0f, (a[i] * n + far[i] * q) * STY_VEIL_INK * (1 - ab_ease(fabsf(y + .5f - h / 2.0f) / (h / 2.0f), STY_VEIL_FOOT))); } }
    heap_caps_free(far);
}
static void ab_draw(lv_event_t *e) {
    int stride; lv_area_t c; lv_layer_t *const l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return; uint16_t *const px = layer_at(e, &stride, &c); lv_obj_t *const o = lv_event_get_target(e); const lv_color_t ink = lv_obj_get_style_text_color(o, 0); const uint16_t k = lv_color_to_u16(ink); const int x0 = LCD_R - ab.w / 2;
    if (ab.veil) for (int y = LV_MAX(c.y1, ab.y); y <= LV_MIN(c.y2, ab.y + ab.h - 1); y++) { uint16_t *const p = px + (y - c.y1) * stride - c.x1; const uint8_t *const a = ab.veil + (y - ab.y) * ab.w - x0; for (int x = LV_MAX(c.x1, x0); x <= LV_MIN(c.x2, x0 + ab.w - 1); x++) if (a[x]) p[x] = mix_dots(p[x], k, a[x] + (a[x] >> 7), bayer[y & 3][x & 3]); }   /* dotted, so that a soft edge has no rings */
    const float one = ab.lng ? STY_ADB_ONE_L : STY_ADB_ONE, line = ab.lng ? STY_ADB_LINE_L : STY_ADB_LINE, y0 = ab.lng ? STY_ADB_Y_L : STY_ADB_Y; const int len = (int)strlen(ab.text), h = lv_font_get_line_height(ab.f); lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = ink; d.font = ab.f; d.text_local = 1; d.align = LV_TEXT_ALIGN_CENTER;
    for (int i = 0; i * STY_ADB_PER < len; i++) { char t[STY_ADB_PER + 1]; snprintf(t, sizeof t, "%s", ab.text + i * STY_ADB_PER); d.text = t; const float x = LCD_R + (i % STY_ADB_ROW - (STY_ADB_ROW - 1) / 2.0f) * one, y = y0 + i / STY_ADB_ROW * line; const lv_area_t a = { (int)lrintf(x - one / 2), (int)lrintf(y - h / 2.0f), (int)lrintf(x + one / 2), (int)lrintf(y - h / 2.0f) + h - 1 }; lv_draw_label(l, &d, &a); }
}
static void ab_drawn(lv_event_t *e) { const int rows = ((int)strlen(ab.text) + STY_ADB_PER * STY_ADB_ROW - 1) / (STY_ADB_PER * STY_ADB_ROW); const float one = ab.lng ? STY_ADB_ONE_L : STY_ADB_ONE, h = lv_font_get_line_height(ab.f) / 2.0f, y = ab.lng ? STY_ADB_Y_L : STY_ADB_Y; hv_add(LCD_R - STY_ADB_ROW * one / 2, y - h, LCD_R + STY_ADB_ROW * one / 2, y + (rows - 1) * (ab.lng ? STY_ADB_LINE_L : STY_ADB_LINE) + h); hv_add(LCD_R - ab.w / 2.0f, ab.y, LCD_R + ab.w / 2.0f, ab.y + ab.h); }
static lv_obj_t *own_row(lv_obj_t *s, const char *t, const lv_font_t *f, float y, uint32_t ink, float rim) {   /* one row in the room there is at its height, up to rim from the middle */
    lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, t); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, lv_color_hex(ink), 0); const float up = fabsf(y - LCD_R) + .36f * lv_font_get_line_height(f); fit_line(l, (int)(2 * sqrtf(LV_MAX(0.0f, rim * rim - up * up)))); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(y - LCD_R)); return l;
}
static void ab_key(lv_event_t *e);
static void address_turn(lv_event_t *e) { const came_t c = came_arc(); came_by(&c); address_show(); }   /* the eye there does what Back does */
static void address_back(lv_event_t *e) {
    const uint32_t bg = coin_inv(addr_coin, 0), ink = coin_inv(addr_coin, 1); scr_bg = bg; scr_ink = ink; char b[64];
    static EXT_RAM_BSS_ATTR menu_item items[3]; const menu_do does[] = { { "key", address_turn, 0 } }; static const float at[3][3] = { { STY_ADB_EYE_X, STY_ADB_EYE_Y, STY_ADB_EYE_R }, { STY_ADB_SHOW_X, STY_ADB_SHOW_Y, STY_ADB_SHOW_R } }, no_key[2][3] = { { STY_ADB_EYE_X, STY_ADB_EYE_Y, STY_ADB_EYE_R } }; int n = menu_from("address", does, MENU_N(does), items, 1); if (!watching) items[n++] = (menu_item){ W_COMMON_SHOW_KEY, ab_key, 0, .bg = ink, .ink = bg }; items[n++] = menu_back(address_again);
    const int k = mm_seen_find(items, n); if (k >= 0) { mm_seen[k].bg = bg; mm_seen[k].ink = ink; }
    lv_obj_t *s = new_screen(), *old = ab_scr; if (old) lv_obj_remove_event_cb(old, ab_gone); ab_scr = s; keep_awake = true; page_is(s, address_back); lv_obj_set_style_bg_color(s, lv_color_hex(bg), 0); lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0); lv_obj_add_event_cb(s, ab_gone, LV_EVENT_DELETE, NULL);
    if (!app_address(&master, &edm, addr_coin, (uint32_t)addr_index, ab.text, sizeof ab.text)) snprintf(ab.text, sizeof ab.text, "?");
    const int len = (int)strlen(ab.text), rows = (len + STY_ADB_PER * STY_ADB_ROW - 1) / (STY_ADB_PER * STY_ADB_ROW); ab.lng = len >= STY_ADB_LONG; const float end = (ab.lng ? STY_ADB_Y_L + (rows - 1) * STY_ADB_LINE_L + STY_ADB_AFTER_L : STY_ADB_Y + (rows - 1) * STY_ADB_LINE + STY_ADB_AFTER); ab.f = address_groups(ab.text, STY_ADB_PER, ab.lng ? STY_ADB_PX_L : STY_ADB_PX, (ab.lng ? STY_ADB_ONE_L : STY_ADB_ONE) - STY_ADB_FREE); ab.w = (int)lrintf(STY_VEIL_W); ab.y = (int)lrintf(end); ab.h = (int)lrintf(STY_VEIL_LOW) - ab.y; if (!watching) ab_veil();
    lv_obj_t *all = lv_obj_create(s); lv_obj_remove_style_all(all); lv_obj_remove_flag(all, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(all, 2 * LCD_R, 2 * LCD_R); lv_obj_set_style_text_color(all, lv_color_hex(ink), 0); lv_obj_add_event_cb(all, ab_draw, LV_EVENT_DRAW_MAIN, NULL); hv_drawn(all, ab_drawn);
    int nth; const char *const named = ap_named(addr_coin, addr_index, &nth); snprintf(b, sizeof b, W_WALLET_COIN_ADDRESS_N, named, nth); const lv_font_t *f; const int ny = title_at(b, 0, (int)STY_ADB_NAME_Y, &f); own_row(s, b, f, ny, ink, .98f * LCD_R); app_path_text(addr_coin, (uint32_t)addr_index, b, sizeof b); own_row(s, b, &lv_font_montserrat_18, ny + STY_ADB_PATH_Y - STY_ADB_NAME_Y, ink, .98f * LCD_R);
    mm_called = PAGE_ADDRESS_BACK; mm_placed = watching ? no_key : at; marble_menu(s, NULL, items, n, NULL); round_sign(0, SIGN_LOOK);
    show(s);
}
static void screen_address(lv_event_t *e) {
    addr_coin = menu_arg;                                   /* always from its marble, which zooms open with no event */
    address_show();
}
static void key_hide(lv_event_t *e) { if (key_timer) { lv_timer_delete(key_timer); key_timer = NULL; } address_back(NULL); }   /* to the page's other side, with the key covered */
static lv_obj_t *key_ring; static uint32_t key_t0;
static void key_tick(lv_timer_t *t) {
    const int32_t left = STY_KEY_SHOW_S * 1000 - (int32_t)lv_tick_elaps(key_t0); if (left > 0) { lv_arc_set_value(key_ring, left / (STY_KEY_SHOW_S)); return; }
    if (fm.on) return; key_timer = NULL; lv_timer_delete(t); if (arc.o && arc.scr == lv_screen_active()) { const came_t c = came_arc(); came_by(&c); } address_back(NULL);
}
/* The private key alone, so that nobody takes one for the other: its name and path, its code and its letters */
static void key_show_now(void) {
    const uint32_t bg = coin_inv(addr_coin, 0), ink = coin_inv(addr_coin, 1); scr_bg = bg; scr_ink = ink; char k[200], b[96], path[48]; const char *kind = "hex";
    lv_obj_t *s = new_screen(); keep_awake = true; lv_obj_set_style_bg_color(s, lv_color_hex(bg), 0); lv_obj_set_style_bg_grad_dir(s, LV_GRAD_DIR_NONE, 0);
    if (!app_secret(&master, &edm, addr_coin, (uint32_t)addr_index, k, sizeof k, &kind)) snprintf(k, sizeof k, "?");
    const size_t n = strlen(k); const bool l1 = n >= STY_KEY_LONG, l2 = n >= STY_KEY_LONGEST; const float rim = STY_KEY_RING_R - .9f * STY_KEY_RING_W;
    int nth; const char *const named = ap_named(addr_coin, addr_index, &nth); snprintf(b, sizeof b, W_ADDRESSES_COIN_N_PRIVATE_KEY, named, nth); own_row(s, b, &lv_font_montserrat_18, STY_KEY_NAME_Y, ink, rim);
    app_path_text(addr_coin, (uint32_t)addr_index, path, sizeof path); { const size_t at = strlen(path); snprintf(path + at, sizeof path - at, ", %s", kind); } own_row(s, path, &lv_font_montserrat_18, STY_KEY_PATH_Y, ink, rim);
    const int box = (int)lrintf(l2 ? STY_KEY_CODE_LL : STY_KEY_CODE); if (key_qr_draw(s, k, box, (int)lrintf((l2 ? STY_KEY_CODE_Y_LL : STY_KEY_CODE_Y) - box / 2.0f), bg, ink)) { key_cv = lv_obj_get_child(s, -1); lv_obj_add_event_cb(key_cv, wipe_key_qr, LV_EVENT_DELETE, NULL); }
    lv_obj_t *r = code_rows(s, k, l1 ? STY_KEY_PER_L : STY_KEY_PER, l1 ? &mono_16 : &mono_18, l2 ? STY_KEY_TEXT_Y_LL : STY_KEY_TEXT_Y, l1 ? STY_KEY_LINE_L : STY_KEY_LINE, ink); lv_obj_add_event_cb(r, wipe_label, LV_EVENT_DELETE, NULL); memzero(k, sizeof k);
    key_ring = fill_ring(s, LCD_R, LCD_R, STY_KEY_RING_R, STY_KEY_RING_W, 270, 360, lv_color_mix(lv_color_hex(ink), lv_color_hex(bg), (uint8_t)(255 * STY_KEY_RING_TRACK))); lv_obj_set_style_arc_color(key_ring, lv_color_hex(ink), LV_PART_INDICATOR); lv_arc_set_value(key_ring, 1000);
    arc_make(s, key_hide, false); show(s); key_t0 = lv_tick_get() + 600; key_timer = lv_timer_create(key_tick, 33, NULL);   /* its time begins once it is there */
}
static void key_show(lv_event_t *e) { pin_act(act_open, key_show_now, key_hide); }
static void key_warning(lv_event_t *e) {
    if (mm_n) { scr_bg = mm[0].bg; scr_ink = mm[0].ink; }   /* in the eye's own colors */
    lv_obj_t *s = new_screen(), *b = body_with(s, BODY_MAIN, MOOD_CALM);
    headline(b, W_COMMON_SHOW_PRIVATE_KEY, &lv_font_montserrat_20, 240);
    text(b, W_COMMON_ANYONE_WHO_SEES_KEY_CAN_TAKE, &lv_font_montserrat_18, 236);
    round_main(s, W_COMMON_SHOW_KEY, key_show, LV_EVENT_CLICKED);
    add_back(s, key_hide);
    show(s);
}
static void ab_key(lv_event_t *e) { if (pn.on) key_show(e); else key_warning(e); }   /* the PIN every time; with none, the question */
static void screen_pick_coins(lv_event_t *e);
/* Coin marbles show the coin's logo, with its ticker small underneath. */
static void mm_dress_pair(const menu_item *it, int i, lv_color_t face, lv_color_t ink) {   /* with no label the logo is alone, in the middle */
    lv_obj_t *b = mm[i].b, *l = lv_obj_get_child(b, 0), *im = lv_obj_get_child(b, 1); int r = (int)lrintf(mm[i].r);
    if (!im) {
        if (l) { static const lv_font_t *const step[] = { &lv_font_montserrat_16, &lv_font_montserrat_12, &lv_font_montserrat_10 }; int k = r < 50; while (k < 2 && words_hold(corner_far(0, r * STY_COINS_NAME_Y, text_w(it->label, step[k]), .72f * lv_font_get_line_height(step[k]))) > r) k++; lv_obj_set_style_text_font(l, step[k], 0); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(r * STY_COINS_NAME_Y)); }
        im = lv_image_create(b); lv_image_set_src(im, it->icon);
        const bool alone = !it->label[0]; int px = alone ? r >= 45 ? 48 : 32 : r >= 50 ? 44 : LV_MIN(30, r * 9 / 10);    /* the logos are drawn 32 across */
        lv_image_set_scale(im, (uint32_t)(256 * px / 32));
        lv_obj_remove_flag(im, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_align(im, LV_ALIGN_CENTER, 0, alone ? 0 : (int)lrintf(r * STY_COINS_LOGO_Y));
    }
    lv_obj_set_style_bg_color(b, face, 0); lv_obj_set_style_bg_grad_color(b, lv_color_darken(face, 40), 0);
    lv_obj_set_style_image_recolor(im, ink, 0); lv_obj_set_style_image_recolor_opa(im, LV_OPA_COVER, 0);
    if (l) lv_obj_set_style_text_color(l, ink, 0);
    mm[i].bg = lv_color_to_u32(face) & 0xFFFFFF; mm[i].ink = lv_color_to_u32(ink) & 0xFFFFFF;
}
static void mm_dress_coin(const menu_item *it, int i, int c, bool picked) { mm_dress_pair(it, i, lv_color_hex(picked ? coin_inv(c, 0) : coin_own(c, 0)), lv_color_hex(picked ? coin_inv(c, 1) : coin_own(c, 1))); }   /* picked: the pair the other way round */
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
static bool coin_away(int c) {                             /* dropped into Other coins: off this screen, and there to add again */
    addr_pick &= ~(1u << c); setting_save_int("coins", (int32_t)addr_pick); click_play(); coins_soon();
    if (!addr_pick) { if (head_scr == mm_scr && head_l) lv_obj_add_flag(head_l, LV_OBJ_FLAG_HIDDEN); coins_say(mm_scr, W_ADDRESSES_PULL_DOWN_ADD_COINS); }
    return true;
}
static const char *coin_tick(int c) {                       /* under its logo: the letters it goes by */
    static EXT_RAM_BSS_ATTR char t[AC_COUNT][8]; snprintf(t[c], sizeof t[c], "%s", APP_COINS[c].id); for (char *q = t[c]; *q; q++) *q = (char)toupper((unsigned char)*q); return t[c];
}
static int addresses_rows(menu_item *to) {
    int n = 0;
    /* Marbles, each coin in its own colour; tap one for its address card. Other coins brings in the ones not here. */
    for (int i = 0; i < AC_COUNT; i++) {
        if (!coin_shown(i)) continue;
        to[n++] = (menu_item){ coin_tick(i), screen_address, i, COIN_LOGO[i], coin_own(i, 0), coin_own(i, 1) };
    }
    to[n++] = (menu_item){ W_COMMON_OTHER_COINS, screen_pick_coins, 0, .arc = 2 };   /* the circle above: unseen, where the sheet at the top hangs */
    to[n++] = (menu_item){ W_COMMON_BACK, done_cb, 0 };
    return n;
}
static void addresses_soon(lv_timer_t *t) {                 /* Home has come to rest: where the coins stand is worked out now, so that Addresses opens at once */
    if (fm.on || mm_dragging || lv_display_get_inactive_time(NULL) < 300) return;
    lv_timer_delete(t); if (mm_scr == lv_screen_active() && mm_items == home_items_now()) map_soon(addr_items, addresses_rows(addr_items), 1);
}
static int over_n_now(void); static lv_event_cb_t over_back_at(int k);
static int pick_under;                                      /* Other coins came down as the sheet over My coins: so many pages lie under it */
static void coins_pulled(lv_event_t *e) { pick_under = over_n_now(); screen_pick_coins(e); }
static lv_timer_t *peek_t;
static void coins_peek(lv_timer_t *t) {                     /* once the page is there the sheet shows a little of itself, as on the first screen */
    lv_obj_t *const s = lv_timer_get_user_data(t); if (!quick_on(s) || mm_items != addr_items) { lv_timer_delete(t); peek_t = NULL; return; }
    if (lv_screen_active() != s || film_runs() || mm_dragging || pull.on || dr_held) { lv_timer_set_period(t, 100); return; } lv_timer_delete(t); peek_t = NULL; quick_shows();
}
static void quick_here(lv_obj_t *s);
static void screen_addresses(lv_event_t *e) {
    lv_obj_t *s = new_screen(); page_is(s, screen_addresses); page_pulls(coins_pulled); pick_under = 0; dr_held = false; quick_here(s); const int n = addresses_rows(addr_items), coins = n - 2;
    if (!coins) mm_called = PAGE_ADDRESSES;
    marble_menu(s, coins ? W_COMMON_ADDRESSES : NULL, addr_items, n, coins && wal_several() ? wal_name(wal_at) : NULL); if (!coins) coins_say(s, W_ADDRESSES_PULL_DOWN_ADD_COINS);
    mm_dress_logos(addr_items, n);
    mm_tunnel = mm[n - 2].b; mm_tunnel_takes = coin_away; mm_drop_word = W_COMMON_DROP_TO_REMOVE; lv_obj_remove_flag(mm_tunnel, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_event_cb(mm_tunnel, arc_shade); lv_obj_set_style_bg_opa(mm_tunnel, LV_OPA_TRANSP, 0); lv_obj_set_style_border_width(mm_tunnel, 0, 0); lv_obj_set_style_shadow_width(mm_tunnel, 0, 0); if (lv_obj_get_child(mm_tunnel, 0)) lv_obj_add_flag(lv_obj_get_child(mm_tunnel, 0), LV_OBJ_FLAG_HIDDEN);   /* unseen: the sheet is what shows */
    quick_says(coins ? W_COMMON_DRAG_HERE_TO_REMOVE : NULL, DRAWER_FONT, STY_COINS_DRAWER); if (peek_t) { lv_timer_delete(peek_t); peek_t = NULL; } if (came.how == CAME_IN && coins) peek_t = lv_timer_create(coins_peek, STY_COINS_DRAWER_WAIT_MS, s);   /* not on the way back to it */
    guide_here(GD_S_SCREEN_ADDRESSES); show(s);
}
/* Other coins, the circle above: every coin that isn't under Addresses. A tap on one adds it: its colours turn round and it goes down through the arc, to the others
. With the last one gone it says so, and goes back by itself. */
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
    coins_say(mm_scr, W_ADDRESSES_YOUVE_ADDED_ALL_COINS); if (!pick_back) pick_back = lv_timer_create(pick_home, STY_COINS_READ_MS, NULL);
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
    lv_obj_t *s = new_screen(); page_is(s, screen_pick_coins); int n = 0;
    for (int i = 0; i < AC_COUNT; i++) {
        if (coin_shown(i) || !coin_known(i)) continue;
        pick_items[n++] = (menu_item){ coin_tick(i), pick_tap, i, COIN_LOGO[i], coin_own(i, 0), coin_own(i, 1), .here = true };
    }
    const lv_event_cb_t under = over_back_at(pick_under); pick_items[n++] = (menu_item){ W_COMMON_BACK, under ? under : pick_leave, 0 };   /* it came from the top over My coins: up it goes again */
    mm_called = W_COMMON_OTHER_COINS; marble_menu(s, NULL, pick_items, n, NULL); lv_obj_add_event_cb(s, pick_gone, LV_EVENT_DELETE, s);
    pick_line = text(s, W_COMMON_TAP_COIN_ADD, &lv_font_montserrat_18, 260); lv_obj_align(pick_line, LV_ALIGN_CENTER, 0, (int)(STY_COINS_LINE_Y * LCD_R));
    mm_dress_logos(pick_items, n); mm_drop_word = W_COMMON_DROP_TO_ADD; mm_drops = pick_drop;
    if (n < 2) pick_all();
    show(s);
}

/* ---------------- settings ---------------- */
/* Settings > Screen > Brightness, seconds after the last touch: Dim, when the light goes down (dim_on, sleep_s); Screen off, when it goes dark
   (off_on, off_s); and QR off (qr_s), before which neither happens on a screen with a code. 0 is Never, the last step of each */
static int set_sleep_s = SET_DEF_SLEEP_S, set_dim_on, set_off_on, set_off_s, set_qr_s, set_qr_ends = SET_DEF_QR_ENDS, set_saver_s = SET_DEF_SAVER_S, set_saver_on = 1; static bool set_kept;   /* set_kept: the bulb is lit, so the light stays on while he sleeps */
static int secs_near(int v) { return v <= 10 ? v : v < 23 ? (v + 2) / 5 * 5 : LV_MIN(600, (v + 5) / 10 * 10); }   /* the nearest step on the wheel */
static const float NAPS[] = SET_SLEEP_S_STEPS, OFFS[] = SET_OFF_S_STEPS, CODES[] = SET_QR_S_STEPS, SAVERS[] = SET_SAVER_S_STEPS;   /* the seconds of each row, one list from its own lowest on */
#define SECS_ROW(l) { l, (int)(sizeof l / sizeof *l) }
static const struct { const float *s; int n; } SECS[4] = { SECS_ROW(NAPS), SECS_ROW(OFFS), SECS_ROW(CODES), SECS_ROW(SAVERS) };   /* the last one is Start after, on Screensaver */
static int secs_of(int k, int i) { return i < SECS[k].n ? (int)SECS[k].s[LV_MAX(i, 0)] : 0; }   /* row k's step i: after the longest comes Never */
static int secs_at(int k, int v) { int i = 0; if (v <= 0) return SECS[k].n; while (i < SECS[k].n - 1 && SECS[k].s[i] < v) i++; return i; }   /* the step of v seconds, or the next longer one */
static bool he_naps(void) { return set_dim_on && set_sleep_s > 0; }
static int off_after(void) { const int least = LV_MAX(he_naps() ? set_sleep_s : 0, set_saver_on ? set_saver_s : 0); return set_off_s <= least ? least + 10 : set_off_s; }   /* when it goes off: always later than it dims and than the screensaver starts */
static int code_holds(void) { return !keep_awake ? 0 : set_qr_ends ? set_qr_s : 1000000; }   /* Never: as good as forever */
static bool light_goes(void) { return he_naps() || set_off_on; }   /* the light goes down or off by itself */
static bool he_rests(void) { return set_saver_on && set_saver_s > 0; }
static int rests_after(void) { return he_rests() ? set_saver_s : 0; }   /* when he falls asleep and the screensaver starts. 0: never */
static int locks_from(void) { return LV_MAX(he_naps() ? set_sleep_s : set_off_on ? off_after() : rests_after(), code_holds()); }   /* what Require PIN counts from: the light going down, or off, and where neither ever does the screensaver */
static void saver_carry(void) {                              /* until 1.1.624 show_face was the switch for the pages too, and the ball of the seconds was there twice, jumping and gliding */
    const int c = setting_int("clock_secs", -1); if (c >= 0) { setting_save_int("secs", (int[]){ 0, 1, 1, 2, 3 }[LV_MIN(c, 4)]); setting_save_int("glide", c != 1 && c != 4); setting_erase("clock_secs"); }
    const int ck = setting_int("clock_kind", -1); if (ck >= 0) { setting_save_int("clock_face", ck == 2 ? 5 : ck ? 3 : 1); setting_erase("clock_kind"); }   /* until 1.1.628: any with hands, any with digits, any */
    const int w = setting_int("secs", -1); if (w >= 0 && setting_int("show_secs", -1) < 0) { setting_save_int("show_secs", w > 0); if (!w) setting_erase("secs"); }
    if (setting_int("page_eyes", -1) < 0) { const int was = setting_int("page_who", -1), w = was >= 0 ? was : !setting_int("show_face", 1) ? 3 : setting_int("av_who", 0) == 1; setting_save_int("page_eyes", w < 2); setting_save_int("page_av", w == 1); setting_save_int("page_clock", w == 2); }
}
static void timing_carry(void) {                            /* times saved by an older version, once: shared/settings.js sleep_v */
    const int v = setting_int("sleep_v", 0); if (v >= SET_DEF_SLEEP_V) return;
    int on[3] = { SET_DEF_DIM_ON, SET_DEF_OFF_ON, 1 }, t[3] = { SET_DEF_SLEEP_S, SET_DEF_OFF_S, SET_DEF_QR_S };
    if (v >= 4) {
        static const float was[3][4] = { SET_SLEEP_V_WAS, SET_SLEEP_V_WAS_5, SET_SLEEP_V_WAS_6 }; const float *const w = was[LV_MIN(v, 6) - 4];
        on[0] = setting_int("dim_on", 1); on[1] = setting_int("off_on", 1); on[2] = setting_int("qr_on", 1);
        int nap = LV_MAX(0, setting_int("sleep_s", (int)w[0])), dim = LV_MAX(0, setting_int("dim_s", (int)w[1])), off = LV_MAX(0, setting_int("off_s", (int)w[2])), qr = LV_MAX(0, setting_int("qr_s", (int)w[3]));
        const bool same = nap == (int)w[0] && dim == (int)w[1], off0 = off == (int)w[2], qr0 = qr == (int)w[3]; on[0] = on[0] && nap && dim && dim <= NAPS[SECS[0].n - 1] && !setting_int("lit", 0); on[1] = on[1] && off; on[2] = on[2] && qr;
        if (v == 4) { off = secs_near(nap + dim + off); qr = secs_near(nap + qr); dim = secs_near(nap + dim); }   /* each counted from the one before */
        if (!same) t[0] = LV_MAX(nap, dim); if (!off0) t[1] = off; if (!qr0 && on[2]) t[2] = qr;
    }
    setting_save_int("dim_on", on[0]); setting_save_int("off_on", on[1]); setting_save_int("sleep_s", t[0]); setting_save_int("off_s", t[1]); setting_save_int("qr_s", t[2]);
    static const char *const gone[] = { "sav_on", "sav_s", "dim_s", "lit", "kept" }; for (size_t i = 0; i < MENU_N(gone); i++) setting_erase(gone[i]); setting_save_int("sleep_v", SET_DEF_SLEEP_V);
}
static void bar_reads(void) { bar_on = setting_int("bar_on", SET_DEF_BAR_ON) != 0; set_bar = !bar_on || setting_int("bar_look", SET_DEF_BAR_LOOK); cs.floor = !set_bar; }
static void lang_begin(void);
static void settings_read(void) {
    lang_begin();
    /* Once, after the 1.2 test builds: 1.2 kept its palette as pal_n,
       pl0. (light) and pd0. (dark), over the pl keys this build reads as light and dark in turn (paln, pl0, pl1...).
       Where 1.2's keys are found, every palette key goes, so the puck starts from the default palette again and
       Settings > Screen > Colors saves a new one as usual. The seed, the screen and microphone settings and the rest stay. */
    if (setting_int("pal_n", -1) != -1 || setting_int("pd0", -1) != -1) {
        char k[8];
        setting_erase("pal_n"); setting_erase("paln");
        for (int i = 0; i < 18; i++) { snprintf(k, sizeof k, "pl%d", i); setting_erase(k); snprintf(k, sizeof k, "pd%d", i); setting_erase(k); }
    }
    token_keep((uint32_t)setting_int("dollar_nets", SET_DEF_DOLLAR_NETS)); addr_pick = (uint32_t)setting_int("coins", 0); if (!addr_pick) addr_pick = SET_DEF_COINS;   /* 0: none was ever chosen */
    timing_carry(); saver_carry(); page_eyes = setting_int("page_eyes", SET_DEF_PAGE_EYES) != 0; page_av = setting_int("page_av", SET_DEF_PAGE_AV) != 0; page_clock = setting_int("page_clock", SET_DEF_PAGE_CLOCK) != 0; page_hands = setting_int("page_hands", SET_DEF_PAGE_HANDS) != 0; page_size = LV_CLAMP(0, setting_int("page_size", SET_DEF_PAGE_SIZE), MENU_PAGE_SIZES_N - 1);
    face_load(); { const int old = setting_int("circle_size", -1); if (old >= 0) { static const uint8_t was[3] = { 28, 52, 80 }; setting_save_int("edge_size", was[LV_MIN(old, 2)]); setting_erase("circle_size"); } }   /* Small, Medium and Large were before the sliders */
    sim_load(); bar_reads(); set_bar_fades = setting_int("bar_fades", SET_DEF_BAR_FADES) != 0; cs.turned = setting_int("hand", SET_DEF_HAND) != 0; look_now();
     flat = setting_int("flat", SET_DEF_FLAT); set_guide = setting_int("guide", SET_DEF_GUIDE) != 0; set_light = setting_int("light", SET_DEF_LIGHT) != 0; set_dome = board_has(HAS_OUTSIDE) ? STY_DOME_IS : 0; { static const char *const gone[] = { "screen_edge", "coin_edge", "arc_edge", "dome", "shade_light", "shade_dark", "shade_fade", "shade_curve", "sign_now" }; for (size_t i = 0; i < MENU_N(gone); i++) if (setting_int(gone[i], -99) != -99) setting_erase(gone[i]); }   /* settings there were once */ set_caps = setting_int("caps", SET_DEF_CAPS);   /* no sleep sounds */   /* the app's keys */ set_inertia = setting_int("inertia", SET_DEF_INERTIA); set_elastic = LV_CLAMP(0, setting_int("elastic", SET_DEF_ELASTIC), 10); { int was = setting_int("fall", 0); set_fall = LV_CLAMP(10, setting_int("fall_time", was && was != 10 ? was * 10 : SET_DEF_FALL_TIME), 160); }   /* "fall", in tenths, was the key until 1.1.408; 10 was its default */
    set_dim_on = setting_int("dim_on", SET_DEF_DIM_ON); set_sleep_s = secs_of(0, secs_at(0, setting_int("sleep_s", SET_DEF_SLEEP_S))); 
    set_off_on = setting_int("off_on", SET_DEF_OFF_ON); set_off_s = secs_of(1, secs_at(1, setting_int("off_s", SET_DEF_OFF_S))); set_saver_on = setting_int("saver_on", SET_DEF_SAVER_ON); set_saver_s = secs_of(3, secs_at(3, setting_int("saver_s", SET_DEF_SAVER_S))); set_kept = light_goes() && setting_int("bulb", SET_DEF_BULB) != 0; upd_carry();
    if (setting_int("paln", 0) >= 2) {                     /* a palette chosen in Settings > Screen > Colors */
        pal_n = setting_int("paln", 7); if (pal_n > PAL_MAX) pal_n = PAL_MAX;
        for (int i = 0; i < pal_n; i++) { char k[8]; snprintf(k, sizeof k, "pl%d", 2 * i); pal_c[i][0] = (uint32_t)setting_int(k, 0xC8D3EA); snprintf(k, sizeof k, "pl%d", 2 * i + 1); pal_c[i][1] = (uint32_t)setting_int(k, 0x1C2840); }
        pal_coin();
    }
    { const int q = setting_int("qr_on", -1); if (!q) setting_erase("qr_s"); if (q >= 0) setting_erase("qr_on"); } set_qr_s = secs_of(2, secs_at(2, setting_int("qr_s", SET_DEF_QR_S))); set_qr_ends = setting_int("qr_ends", SET_DEF_QR_ENDS);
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
static void angle_done(lv_event_t *e) { setting_save_int(board->turn_key, user_angle()); screen_screen(NULL); }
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
#define ANGLE_RIM 120                                       /* a finger from there out turns the mark, px from the middle */
static void angle_turn(lv_event_t *e) {
    lv_event_code_t code = lv_event_get_code(e);
    if (!lv_indev_active()) return;
    if (code == LV_EVENT_PRESSED) {
        lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); int dx = p.x - LCD_R, dy = p.y - LCD_R;
        turn_rim = dx * dx + dy * dy > ANGLE_RIM * ANGLE_RIM; turn_from = glass_angle(); turn_start = user_angle();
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
    lv_obj_t *s = new_screen(); page_is(s, screen_angle);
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
    lv_obj_t *t = menu_heading(s, W_PAGES_ROTATION);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s, angle_turn, LV_EVENT_PRESS_LOST, NULL);
    rot_wheel = carousel_make(s, LCD_R, LCD_R, &(carousel){ .n = 360 / ANGLE_STEP, .loop = true, .item = rot_item, .turned = rot_turned, .along = rot_along, .ink = LIGHT }, user_angle() / ANGLE_STEP);
    lv_obj_set_ext_click_area(rot_wheel, 30);
    add_back(s, angle_done); hv_place(s, HV_MIDDLE, NULL, NULL); hv_clear_of(ANGLE_RIM);   /* the dome, in the dial's gap at the bottom */
    show(s);
}
static void restart_clean(void);
static void again_screen(lv_event_t *e) { setting_save_screen(0); setting_save_mic(0); restart_clean(); }
static void stop_setup_timer(void);
static void screen_mic_setup(void);
static bool mic_from_settings;                              /* the microphone picked again from Developer > Sound, not at the first start */
static void again_mic(lv_event_t *e) { mic_from_settings = true; screen_mic_setup(); }
static void go_home(lv_event_t *e);
#if UPDATER
static void settings_back(lv_event_t *e) { away_home(); }
#else
static void settings_back(lv_event_t *e) { screen_settings(NULL); }
#endif
static void screen_sound_test(lv_event_t *e);
/* A page that waits for the SD card: for one to be put in, or for the one that is in to be taken out. Then it goes on by itself; a page back stays possible. One that can't be read is said to be so, and it waits for another.
   A card counts as in only when it answers twice in a row: while it is pushed in it comes and goes */
static struct { lv_obj_t *s, *title, *msg; lv_timer_t *t; bool in, odd; int seen; void (*then)(void); const char *says[2]; } cw;   /* in: it waits for one to be put in; odd: what the page says just now is that it can't be read */
static void card_says(bool odd) { cw.odd = odd; lv_label_set_text(cw.title, odd ? MENU_REC_STRANGE : cw.says[0]); lv_label_set_text(cw.msg, odd ? MENU_REC_STRANGE_SAY : cw.says[1]); }
static void card_gone(lv_event_t *e) { if (lv_event_get_target(e) != cw.s) return; lv_timer_delete(cw.t); memset(&cw, 0, sizeof cw); }
static void card_tick(lv_timer_t *t) {
    if (lv_screen_active() != cw.s || pull.on || hand_busy()) return; const bool there = sd_check(); cw.seen = there == cw.in ? cw.seen + 1 : 0; if (cw.seen > cw.in) { void (*const then)(void) = cw.then; lv_timer_pause(t); then(); return; }
    if (cw.in && !there && sd_strange() != cw.odd) card_says(!cw.odd);
}
static void card_page(bool in, int mood, const char *title, const char *msg, const char *waits, void (*then)(void), lv_event_cb_t back, lv_event_cb_t next) {   /* next: a way on that doesn't wait, or NULL */
    lv_obj_t *s = new_screen(), *c = body_with(s, next ? BODY_MAIN : STY_DOME_TOP - 6, mood); keep_awake = true; if (cw.t) lv_timer_delete(cw.t); cw.s = s; cw.in = in; cw.seen = 0; cw.then = then; cw.says[0] = title; cw.says[1] = msg;
    cw.title = headline(c, title, &lv_font_montserrat_24, 240); cw.msg = text(c, msg, &lv_font_montserrat_18, 240); if (in && sd_strange()) card_says(true); else cw.odd = false;
    lv_obj_set_style_margin_top(waits_line(c, waits, &lv_font_montserrat_16, 270), 14, 0); if (next) round_main(s, W_COMMON_NEXT, next, LV_EVENT_CLICKED); add_back(s, back); cw.t = lv_timer_create(card_tick, 700, NULL); lv_obj_add_event_cb(s, card_gone, LV_EVENT_DELETE, NULL); show(s);
}
static void card_in_page(const char *msg, void (*then)(void), lv_event_cb_t back) { card_page(true, MOOD_HUH, MENU_COPY_CARD_NONE, msg, MENU_COPY_CARD_WAIT_IN, then, back, NULL); }
static void screen_export(lv_event_t *e), load_from_card(lv_event_t *e);   /* the copies on the SD card: card_ui.inc */

/* ---------------- Settings > Screen > Colors: the palette ----------------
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
static struct { int8_t ci, inv; } pal_was[MM_SEEN + 1 + 4];
static void pal_find(int k, uint32_t bg, uint32_t ink) {
    pal_was[k].ci = -1; if (!bg) return;
    for (int c = 0; c < pal_n && pal_was[k].ci < 0; c++) for (int v = 0; v < 2; v++) if (mm_place(c)[v] == bg && mm_place(c)[!v] == ink) { pal_was[k].ci = (int8_t)c; pal_was[k].inv = (int8_t)v; }
}
static void pal_put(int k, uint32_t *bg, uint32_t *ink) {
    if (pal_was[k].ci < 0) return;
    const uint32_t *c = mm_place(pal_was[k].ci % pal_n); int v = pal_was[k].inv; *bg = c[v]; *ink = c[!v];
}
static void overs_find(void), overs_put(void), overs_turn(void);               /* the pages under Settings */
static void pal_begin(void) {                             /* before the palette changes */
    for (int i = 0; i < MM_SEEN; i++) pal_find(i, mm_seen[i].bg, mm_seen[i].ink);
    pal_find(MM_SEEN, scr_bg, scr_ink); overs_find();
}
static void pal_end(void) {                               /* after */
    for (int i = 0; i < MM_SEEN; i++) pal_put(i, &mm_seen[i].bg, &mm_seen[i].ink);
    pal_put(MM_SEEN, &scr_bg, &scr_ink); mm_cur_bg = scr_bg; mm_cur_ink = scr_ink; overs_put();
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
        it[i] = (menu_item){ c < 0 ? PRESETS[i].name : "", pal_pick, i, c < 0 ? NULL : COIN_LOGO[c], PRESETS[i].c[0][c < 0 ? set_light : !set_light], PRESETS[i].c[0][c < 0 ? !set_light : set_light], .r = big[i == on] - (c < 0 ? 0 : STY_PALETTE_COIN) };   /* a logo alone needs less room than a name */
    }
    int n = menu_from("palettes", does, 2, it + N_PRESETS, MM_MAX - N_PRESETS - 1) + N_PRESETS; for (int i = N_PRESETS; i < n; i++) it[i].r = big[0] + 4; it[n++] = menu_back(screen_screen);
    lv_obj_t *s = new_screen(); page_is(s, screen_palettes);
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
    if (myc_i == 0) lv_label_set_text_fmt(myc_lab, W_PAGES_BASE_COLOR_N_ALL, 1, pal_n);
    else lv_label_set_text_fmt(myc_lab, W_COMMON_COLOR_N_ALL, myc_i + 1, pal_n);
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
    const sign_what w = { .label = label, .caps = set_caps != 0, .icon = icon, .size = size }; lv_obj_t *b = sign_make(s, &w, x, y, LIGHT, NAVY); lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL); return b;
}
/*A small Back at the upper left, where a screen has none */
static lv_obj_t *add_back(lv_obj_t *s, lv_event_cb_t cb) {   /* No small round Back anywhere: the home bar, and a swipe up */
    lv_obj_t *b = arc_make(s, cb, false); lv_obj_update_layout(s);   /* their sizes are read below */
    for (uint32_t i = 0, n = lv_obj_get_child_count(s); i < n; i++) {
        lv_obj_t *const o = lv_obj_get_child(s, (int32_t)i); if (o == b || o == lc.o) continue;
        if (!lv_obj_has_flag(o, ROUND_RESTS)) {             /* one with a place of its own: never over the home bar */
            const int w = lv_obj_get_width(o), x = lv_obj_get_x_aligned(o), y = lv_obj_get_y_aligned(o); if (!lv_obj_check_type(o, &lv_button_class) || w != lv_obj_get_height(o) || w > LCD_R || lv_obj_get_style_radius(o, 0) != LV_RADIUS_CIRCLE || lv_obj_get_style_align(o, 0) > LV_ALIGN_TOP_LEFT || x + w <= 0 || x >= 2 * LCD_R) continue;
            const int low = (int)rest_at(x + w / 2.0f - LCD_R, w / 2.0f, true) - w / 2; if (y > low && y + w < 2 * LCD_R + 4) lv_obj_set_y(o, low); continue;
        }
        lv_anim_delete(o, drop_y_cb);
        const int r0 = lv_obj_get_width(o) / 2, r = r0 == STY_ONE_R ? r0 : (int)lrintf(r0 * ROUND_REST_K); const float beside = (lv_obj_get_x_aligned(o) + r0 - LCD_R) * (r / (float)r0); lv_obj_set_size(o, 2 * r, 2 * r);
        lv_obj_t *const l = lv_obj_get_child(o, 0); if (l && lv_obj_check_type(l, &lv_label_class)) { round_words(l, r - 1); lv_obj_center(l); } round_falls(o, beside, beside > 0 ? 140 : 0);
    }
    return b;
}
/* ---------------- the color globe ----------------
   My colors > the big color. The page has the color that is his, the one in the ring in the
   globe's middle, so the page and all on it change with every turn. A finger turns the globe, which glides on; a tap brings the color under it to the middle; the slider at the right edge goes
   inward, to gray. globe.c draws it. On a board with two cores each picture goes straight to the glass, drawn by both; else LVGL draws the page again. */
static struct { lv_obj_t *scr, *o; lv_timer_t *t; globe_at at, from, to; uint32_t page[2], last, t0, h_t[5]; float x, y, x0, y0, far, vx, vy, h_x[5], h_y[5]; int h_n, how; bool goes, dirty; globe_view v; const uint16_t *sheen; } gl;   /* page: My colors' own pair; how: what the finger does; h: where it was in the last moments; vx, vy: the glide, radii a second; goes: on its way to a place that was tapped */
enum { GL_FREE, GL_SPIN, GL_SLIDE };
static void screen_my_colours(lv_event_t *e); static lv_obj_t *hv_none; static void hv_none_gone(lv_event_t *e);
static void globe_back(lv_event_t *e);
static bool gl_straight(void) { return board_has(HAS_TWO_CORES | HAS_OUTSIDE) && !arr.timer; }
static void gl_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* the whole page, past LVGL; both cores at once: only reads gl */
    const uint16_t own = lv_color_to_u16(NAVY); uint16_t *p = px; for (int y = y1; y <= y2; y++, p += stride) for (int x = x1; x <= x2; x++) p[x - x1] = gl.sheen ? gl.sheen[y * SHEEN_W + x % SHEEN_W] : own;
    dome_lay(px, stride, x1, y1, x2, y2); globe_rows(&gl.v, px, stride, x1, y1, x2, y2);
    home_bar_now(px, stride, x1, y1, x2, y2, LIGHT, NAVY);
}
static void gl_view(void) { globe_look(&gl.v, &gl.at, lv_color_to_u32(NAVY) & 0xFFFFFF, lv_color_to_u32(LIGHT) & 0xFFFFFF, flat ? 0 : set_dome); }
static void gl_draw(lv_event_t *e) {
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int stride = l->draw_buf->header.stride / 2;
    globe_rows(&gl.v, (uint16_t *)l->draw_buf->data + (c->y1 - b->y1) * stride + (c->x1 - b->x1), stride, c->x1, c->y1, c->x2, c->y2);
}
static void gl_show(void) {                                  /* the page as it is now */
    gl.dirty = false; lv_obj_t *const s = gl.scr; const bool straight = gl_straight(); lv_display_t *const d = lv_obj_get_display(s); gl_view(); if (straight) lv_display_enable_invalidation(d, false);   /* LVGL knows the new colours too, for whatever it draws next */
    page_face(s); lv_obj_set_style_text_color(s, LIGHT, 0); const arc_to a = arc_leads(globe_back, NAVY);
    if (arc.scr == s && arc.o && !lv_color_eq(a.bg, arc.to.bg)) { arc.to = a; dome_colours(arc.o, &arc.to); }   /* in his color it wouldn't show: its pair turns round */ if (arc.scr == s && arc.bar) lv_obj_set_style_text_color(arc.bar, LIGHT, 0);
    if (straight) lv_display_enable_invalidation(d, true); else { lv_obj_invalidate(s); return; }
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
static void gl_gone(lv_event_t *e) { if (lv_event_get_target(e) != gl.scr) return; if (gl.t) lv_timer_delete(gl.t); gl.t = NULL; gl.scr = gl.o = NULL; }
static void globe_back(lv_event_t *e) { gl.vx = gl.vy = 0; gl.goes = false; scr_bg = gl.page[0]; scr_ink = gl.page[1]; pal_end(); screen_my_colours(NULL); }   /* the screens that had this colour of the palette have the new one */
static void screen_globe(lv_event_t *e) {
    if (gl.t) lv_timer_delete(gl.t); memset(&gl, 0, offsetof(__typeof__(gl), v)); gl.sheen = NULL;
    pal_begin(); gl.page[0] = lv_color_to_u32(NAVY) & 0xFFFFFF; gl.page[1] = lv_color_to_u32(LIGHT) & 0xFFFFFF; scr_bg = PAL(myc_i, 0); scr_ink = PAL(myc_i, 1); globe_find(scr_bg, &gl.at); gl_view();
    lv_obj_t *s = gl.scr = new_screen(), *o = gl.o = lv_obj_create(s); sheet_none(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_add_event_cb(o, gl_draw, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, gl_hit, LV_EVENT_HIT_TEST, NULL); static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, gl_finger, when[i], NULL);
    lv_obj_add_event_cb(s, gl_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);   /* no room for his eyes beside the globe */
    add_back(s, globe_back); gl.last = lv_tick_get(); gl.t = lv_timer_create(gl_tick, 16, NULL); show(s);
}
static void myc_open(lv_event_t *e) { if (myc_far < 10) screen_globe(e); }   /* a swipe on it goes to the next colour */
static void screen_my_colours(lv_event_t *e) {
    lv_obj_t *s = new_screen(); sheet_none(s);
    myc_lab = text(s, "", &lv_font_montserrat_18, 236); lv_obj_set_style_text_color(myc_lab, SOFT, 0); lv_obj_remove_flag(myc_lab, EVEN_ROWS); lv_obj_align(myc_lab, LV_ALIGN_CENTER, 0, STY_PDOT_WORDS_Y);
    myc_big = act_base(s, STY_PDOT_BIG_R, myc_open, LV_EVENT_CLICKED, false); ball_make(myc_big, 0); lv_obj_align(myc_big, LV_ALIGN_CENTER, 0, STY_PDOT_BIG_Y); for (int i = 0; i < 2; i++) lv_obj_add_event_cb(myc_big, myc_touch, i ? LV_EVENT_RELEASED : LV_EVENT_PRESSED, NULL);   /* the big one opens the globe */
    myc_big_l = lv_label_create(myc_big); lv_label_set_text(myc_big_l, "Aa");
    lv_obj_set_style_text_font(myc_big_l, &lv_font_montserrat_28, 0); lv_obj_center(myc_big_l);
    myc_dots = lv_obj_create(s); lv_obj_remove_style_all(myc_dots); lv_obj_set_size(myc_dots, 240, 2 * (int)STY_PDOT_ON + 4); lv_obj_align(myc_dots, LV_ALIGN_CENTER, 0, STY_PDOT_Y); lv_obj_remove_flag(myc_dots, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(myc_dots, myc_dots_draw, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(s, myc_touch, LV_EVENT_PRESSED, NULL); lv_obj_add_event_cb(s, myc_touch, LV_EVENT_RELEASED, NULL);
    act_sign(s, W_COMMON_ADD, SIGN_ADD, myc_add, LCD_R - STY_PDOT_BUTTONS_X, LCD_R + STY_PDOT_BUTTONS_Y, 0); act_sign(s, W_COMMON_TAKE_AWAY, SIGN_TAKE, myc_remove, LCD_R + STY_PDOT_BUTTONS_X, LCD_R + STY_PDOT_BUTTONS_Y, 0);
    add_back(s, myc_done);                                  /* the colors stay as you left them */
    myc_paint();
    show(s);
}
static void mine_open(lv_event_t *e) { myc_i = 0; screen_my_colours(NULL); }
static void screen_advanced(lv_event_t *e);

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
static void game_exit(void) {                              /* back to Developer; the finger still down presses nothing there */
    lv_indev_t *in = lv_indev_active(); if (in) lv_indev_wait_release(in);
    screen_testing(NULL);
}
/* ---------------- Developer > Game: marbles in a bowl ----------------
   The round screen is a bowl of marbles in the palette's colours, falling at real gravity (1 g at this screen's
   7.9 px a millimetre). Drag a finger through them to push them; flick to throw them. Tap empty space for a new
   marble there, tap a marble to take it away. A long press, the finger still, goes back to Developer.
   Steady since 1.1.398: the marbles follow the real clock, where they had
   counted every frame as a sixtieth of a second however long it took; a slow touch no longer bounces, so a pile stops
   trembling; and a pile at rest stands still until something touches it. */
/* The numbers of all three, GM_, SG_, POD_ and POPUP_, are shared/styles.js game, sing, click_wheel and popup, their words shared/menu.js, for the web app too */
#define GM_MAX GM_MOST
typedef struct { lv_obj_t *o; float x, y, vx, vy, r, ax, ay; int px, py; bool touch; bool lay; } gm_ball;   /* ax, ay: where it was when the rest was last looked at; px, py: where it is drawn */
static uint32_t gm_last, gm_rest_t; static bool gm_rest;   /* the pile at rest: nothing moves until a touch */
static void gm_wake(void) { gm_rest = false; gm_rest_t = lv_tick_get(); }
static EXT_RAM_BSS_ATTR gm_ball gm[GM_MAX]; static int gm_n; static lv_timer_t *gm_timer; static lv_obj_t *gm_scr;
static void screen_testing(lv_event_t *e);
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
    const bool ever = set_elastic >= 10;                    /* the Simulator's Gravity and Bounce, as on the menus */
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
            float nx, ny; const float by = edge_past(b->x - LCD_R, b->y - LCD_R, b->r, LCD_R, &nx, &ny);
            if (by > 0) {
                b->x -= nx * by; b->y -= ny * by; const bool rest = b->vx * nx + b->vy * ny <= slow; b->touch = rest; b->lay |= rest;
                edge_back(&b->vx, &b->vy, nx, ny, rest && !ever ? 0 : e1);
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
    lv_obj_t *s = new_screen(); sheet_none(s);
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
   A long press goes back to Developer. */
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
        float nx, ny; const float by = edge_past(sg_dx[i] - LCD_R, sg_dy[i] - LCD_R, dr, LCD_R, &nx, &ny);
        if (by > 0) {
            sg_dx[i] -= nx * by; sg_dy[i] -= ny * by; edge_back(&sg_dvx[i], &sg_dvy[i], nx, ny, .3f);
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
    lv_obj_t *s = new_screen(); sheet_none(s);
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
    lv_obj_t *h = text(s, MENU_SING_HOW, &lv_font_montserrat_18, 230);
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
/* A page of rows: its words on the left, and a wheel, all of them in one column. Slide one sideways, or tap a number beside the middle; each saves as it stops */
#define SV_X (LCD_R + STY_ROWS_WHEEL_X)                     /* the wheels' middle; their words end at SV_LAB_END, from shared/styles.js wheel.rows */
#define SV_LAB_W 120                                        /* room for the words */
#define SV_LAB_END (LCD_R + STY_ROWS_WORDS_X)
static lv_obj_t *unit_word(lv_obj_t *s, int x, int y, const char *t) {   /* the word right of a wheel whose middle is at x, y */
    lv_obj_t *u = lv_label_create(s); lv_label_set_text(u, t); lv_obj_set_style_text_font(u, &lv_font_montserrat_18, 0); lv_obj_set_style_text_color(u, LIGHT, 0);
    lv_obj_set_style_text_opa(u, (lv_opa_t)(255 * STY_CAR_UNIT_INK), 0); lv_obj_align(u, LV_ALIGN_LEFT_MID, x + STY_CAR_WORDS_RIGHT, y - LCD_R); return u;
}
/* One row of such a page: its words, its wheel and the unit after it. Interaction and the clock are made of these, and nothing else */
static lv_obj_t *wheel_at(lv_obj_t *s, int y, const char *words, const char *unit, const carousel *c, int at) {
    lv_obj_t *const w = carousel_make(s, SV_X, y, c, at); if (unit) unit_word(s, SV_X, y, unit);
    lv_obj_t *l = lv_label_create(s); lv_label_set_text(l, words);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_18, 0); lv_obj_set_style_text_color(l, LIGHT, 0);
    lv_obj_set_width(l, SV_LAB_W); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_update_layout(l);
    lv_obj_set_pos(l, SV_LAB_END - SV_LAB_W, y - lv_obj_get_height(l) / 2);   /* just left of the wheel's side numbers */
    return w;
}
static lv_obj_t *wheel_row(lv_obj_t *s, int i, const char *words, const char *unit, const carousel *c, int at) { return wheel_at(s, LCD_R + STY_ROWS_FIRST_Y + STY_ROWS_STEP_Y * i, words, unit, c, at); }
/* Settings > Screen > Brightness: its few rows are bigger, with one word each. What each does: set_sleep_s above, and sleep_check */
static lv_obj_t *tm_unit[4]; static int *const tm_s[4] = { &set_sleep_s, &set_off_s, &set_qr_s, &set_saver_s }, *const tm_on[4] = { &set_dim_on, &set_off_on, &set_qr_ends, &set_saver_on }; static const char *const tm_key[4][2] = { { "sleep_s", "dim_on" }, { "off_s", "off_on" }, { "qr_s", "qr_ends" }, { "saver_s", "saver_on" } };
static void tm_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int v = secs_of((int)(intptr_t)ctx, i); if (v) snprintf(b, n, "%d", v); else strlcpy(b, MENU_TIMING_NEVER, n); }
/* Settings > Display > Brightness: how bright it is and the times, a wheel to a row, and at the foot the bulb, a sign that keeps the light on while nobody touches him. While it is lit the three times stand on Never; what was set stays. Turning one of them puts the bulb out: that one takes what it is turned to, and the others roll back */
static struct { lv_obj_t *s, *says, *bulb, *wheel[3]; lv_timer_t *t; bool kept, on; int turned; } br;   /* turned: the row that put the bulb out, plus 1, until its finger lifts; on: whether that row was on */
static void lights_keep(bool yes), screen_timing(lv_event_t *e), screen_screen(lv_event_t *e); static const char *lights_say(int i);
static bool br_holds(int k, int i, bool done);
static void tm_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx; if (br_holds(k, i, done)) return; *tm_s[k] = secs_of(k, i); *tm_on[k] = *tm_s[k] > 0; if (!done) return; setting_save_int(tm_key[k][0], *tm_s[k] ? *tm_s[k] : setting_int(tm_key[k][0], (int[]){ SET_DEF_SLEEP_S, SET_DEF_OFF_S, SET_DEF_QR_S, SET_DEF_SAVER_S }[k])); if (tm_on[k]) setting_save_int(tm_key[k][1], *tm_on[k]);
}
static void tm_rolls(void *ctx, float at) {                 /* there are no seconds beside Never */
    const int k = (int)(intptr_t)ctx; if (!tm_unit[k]) return; lv_obj_set_style_text_opa(tm_unit[k], (lv_opa_t)(255 * STY_CAR_UNIT_INK * LV_CLAMP(0.0f, SECS[k].n - at, 1.0f)), 0);
}
static void tm_gone(lv_event_t *e) { for (int k = 0; k < 4; k++) if (lv_event_get_target(e) == tm_unit[k]) tm_unit[k] = NULL; }
static const float LIGHTS[] = SET_BRIGHTNESS_VALUES;         /* per cent, the steps of its wheel */
static int light_at(void) { int i = 0; while (i < MENU_N(LIGHTS) - 1 && LIGHTS[i] < setting_brightness()) i++; return i; }
static void light_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { snprintf(b, n, "%d", (int)LIGHTS[i]); }
static void light_turned(void *ctx, int i, bool done) { display_backlight((int)LIGHTS[i]); if (done) setting_save_brightness((int)LIGHTS[i]); }   /* the light goes along with the wheel */
static void br_bulb(lv_event_t *e) {
    lv_obj_t *const o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); sign_draw(lv_event_get_layer(e), set_kept ? SIGN_BULB_LIT : SIGN_BULB, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_BRIGHT_SIGN, LIGHT, lv_obj_has_state(o, LV_STATE_PRESSED) ? LV_OPA_50 : LV_OPA_COVER);
}
static void br_shows(void) { const char *const t = set_kept || !light_goes() ? MENU_SHOW_KEEPS : he_naps() ? MENU_SHOW_RESTS : MENU_SHOW_GOES; if (!says_now(br.says, t)) lv_label_set_text(br.says, t); lv_obj_invalidate(br.bulb); }
static int tm_at(int k) { return secs_at(k, !*tm_on[k] ? 0 : *tm_s[k]); }   /* where row k's wheel stands, by what is set */
static void br_rolls(void *o, int32_t v) { carousel_go(o, v / 256.0f); }
static void br_rolled(lv_anim_t *a) { for (int k = 0; k < 3; k++) if (br.wheel[k] == a->var) { carousel_set(a->var, set_kept ? SECS[k].n : tm_at(k)); } }
static void br_roll(int not) {                              /* the bulb was turned on or off: the times roll to Never, or back to what was set */
    br.kept = set_kept; for (int k = 0; k < 3; k++) {
        lv_obj_t *const o = br.wheel[k]; if (k == not || !o) continue;
        const float from = carousel_pos(o), by = (set_kept ? SECS[k].n : tm_at(k)) - from; if (fabsf(by) < .01f) continue;
        lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, br_rolls); lv_anim_set_values(&a, (int)lrintf(from * 256), (int)lrintf((from + by) * 256)); lv_anim_set_duration(&a, STY_BRIGHT_ROLL_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); lv_anim_set_completed_cb(&a, br_rolled); lv_anim_start(&a);
    }
}
static bool br_holds(int k, int i, bool done) {             /* a finger turned row k to i. true: it stands on Never because of the bulb, and nothing is set */
    if (k > 2 || !br.s) return false; const bool never = i >= SECS[k].n;
    if (set_kept) { if (never) return true; lights_keep(false); br.turned = k + 1; br.on = *tm_on[k]; br_roll(k); br_shows(); }
    else if (done && never && (br.turned == k + 1 || !(*tm_on[(k + 1) % 3] || *tm_on[(k + 2) % 3]))) {   /* back on Never under the same finger, or the last of the three to go there: that is the bulb. What was set before is there again once it is out */
        for (int i = 0; i < 3; i++) if (br.turned != k + 1) { *tm_on[i] = 1; setting_save_int(tm_key[i][1], 1); } else if (i == k) *tm_on[i] = br.on;
        *tm_s[k] = setting_int(tm_key[k][0], (int[]){ SET_DEF_SLEEP_S, SET_DEF_OFF_S, SET_DEF_QR_S }[k]); br.turned = 0; for (int i = 0; i < 3; i++) if (!*tm_s[i]) *tm_s[i] = setting_int(tm_key[i][0], (int[]){ SET_DEF_SLEEP_S, SET_DEF_OFF_S, SET_DEF_QR_S }[i]); lights_keep(true); br_roll(k); br_shows(); return true;
    }
    if (done) br.turned = 0; return false;
}
static void br_tap(lv_event_t *e) { click_play(); lights_keep(!set_kept); br_shows(); br_roll(-1); }
static void br_tick(lv_timer_t *t) { if (br.s == lv_screen_active()) { br_shows(); if (br.kept != (set_kept != 0)) br_roll(-1); } }
static void br_gone(lv_event_t *e) { if (lv_event_get_target(e) == br.s) { lv_timer_delete(br.t); memset(&br, 0, sizeof br); } }
/* One row of a page about the light or the screensaver: its words, its wheel and the unit after it. y: how far down its middle is, from the middle of the glass */
static lv_obj_t *big_row(lv_obj_t *s, int y, const char *words, const char *unit, const carousel *c, int at, lv_obj_t **wheel) {   /* wheel: where to keep it, or NULL */
    const int x = LCD_R + (int)lrintf(STY_BRIGHT_WHEEL_X * LCD_R);
    lv_obj_t *const o = carousel_make(s, x, LCD_R + y, c, at); if (wheel) *wheel = o;
    lv_obj_t *const l = lv_label_create(s); lv_label_set_text(l, words); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_set_style_text_font(l, STY_BRIGHT_WORD_FONT, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_RIGHT_MID, (int)lrintf(STY_BRIGHT_WORDS_X * LCD_R) - LCD_R, y);
    lv_obj_t *const u = lv_label_create(s); lv_label_set_text(u, unit); lv_obj_set_style_text_font(u, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(u, LIGHT, 0); lv_obj_set_style_text_opa(u, (lv_opa_t)(255 * STY_CAR_UNIT_INK), 0); lv_obj_align(u, LV_ALIGN_LEFT_MID, x + (int)lrintf(STY_BRIGHT_UNIT_X * LCD_R), y); return u;
}
static void secs_row(lv_obj_t *s, int y, int k, const char *words) {   /* row k of SECS */
    void *const ctx = (void *)(intptr_t)k; const int at = set_kept ? SECS[k].n : tm_at(k);
    tm_unit[k] = big_row(s, y, words, MENU_TIMING_UNIT, &(carousel){ .n = SECS[k].n + 1, .px = (int)STY_BRIGHT_PX, .word = STY_CAR_WORD, .item = tm_item, .turned = tm_turned, .rolls = tm_rolls, .ctx = ctx, .ink = LIGHT }, at, &br.wheel[k]);
    lv_obj_add_event_cb(tm_unit[k], tm_gone, LV_EVENT_DELETE, NULL); tm_rolls(ctx, at);
}
static void screen_timing(lv_event_t *e) {
    lv_obj_t *const s = new_screen(); if (br.t) lv_timer_delete(br.t); memset(&br, 0, sizeof br); br.kept = set_kept != 0; menu_heading(s, menu_title("timing")); const float top = STY_BRIGHT_ROWS_Y * LCD_R, step = STY_BRIGHT_STEP * LCD_R;
    big_row(s, (int)lrintf(top), MENU_TIMING_LIGHT, MENU_TIMING_LIGHT_UNIT, &(carousel){ .n = MENU_N(LIGHTS), .runs = true, .px = (int)STY_BRIGHT_PX, .item = light_item, .turned = light_turned, .ink = LIGHT }, light_at(), NULL);
    for (int k = 0; k < 3; k++) secs_row(s, (int)lrintf(top + step * (k + 1)), k, LT(MENU_TIMING_WORDS[k]));
    br.says = text(s, "", &lv_font_montserrat_16, 260); lv_obj_set_style_text_color(br.says, SOFT, 0); lv_obj_align(br.says, LV_ALIGN_CENTER, 0, (int)lrintf(STY_BRIGHT_SAYS_Y * LCD_R));
    br.bulb = sign_only(s, LCD_R, LCD_R + (int)lrintf(STY_BRIGHT_BULB_Y * LCD_R), (int)lrintf(STY_BRIGHT_BULB_R * LCD_R), br_tap, br_bulb);
    br.s = s; br.t = lv_timer_create(br_tick, 250, NULL); lv_obj_add_event_cb(s, br_gone, LV_EVENT_DELETE, NULL); br_shows(); add_back(s, screen_screen); show_here(s, screen_timing); show(s);
}
#if SPEAKS
static void screen_speech(lv_event_t *e);
#endif
static void screen_set_sound(lv_event_t *e) {
    static const menu_do does[] = { { "microphone", again_mic, 0 }, { "sound_test_puck", screen_sound_test, 0 },
#if SPEAKS
        { "speech", screen_speech, 0 },
#endif
        { "setup_again", again_screen, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("sound", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(screen_testing);
    lv_obj_t *s = new_screen(); page_is(s, screen_set_sound); marble_menu(s, menu_title("sound"), it, n, NULL); show(s);
}
static void screen_set_seed(lv_event_t *e);
/* Save seed to device memory, a switch, kept turned round as the setting "forget": off, a seed lives in working memory only and is gone at a restart.
   Turning it off deletes the seed kept on the device, so with one kept it asks first; every other change is at once. The first setup asks the same (keep_where) */
static bool forget_on(void) { return setting_int("forget", 0) != 0; }
static bool seed_saved(void) { return !forget_on(); }
static bool forget_asks(void) { return !forget_on() && (pn.on || puck_seed_exists(-1)); }
static void forget_set(bool on) {
    bool ok = true;
    if (on) {                                             /* first all of them are here, then none is there */
        for (int k = 0; k < SEEDS && ok; k++) if (wal[k].kept && !(have_seed && k == wal_at)) { char *w = calloc(1, 300), *p = calloc(1, 260); ok = w && p && kept_read(k, w, 300, p, 260); if (ok) { wal[k].words = w; wal[k].pass = p; } else { free(w); free(p); } }
        ok = ok && ((!pn.on && !puck_seed_exists(-1)) || kept_wipe(-1)); pn.on = pin_is_on(NULL); if (ok) for (int k = 0; k < SEEDS; k++) wal[k].kept = false;
    } else for (int k = 0; k < SEEDS; k++) if (wal[k].on && !wal[k].kept) { const bool open = have_seed && k == wal_at; const bool one = kept_save(k, open ? seed_words : wal[k].words, open ? seed_pass : wal[k].pass); wal[k].kept = one; ok &= one; }
    for (int k = 0; k < SEEDS; k++) if (wal[k].kept) { drop_text(&wal[k].words); drop_text(&wal[k].pass); }
    seed_once = have_seed && !wal[wal_at].kept;
    if (!ok) { screen_note(MOOD_CARE, W_SEED_NOT_CHANGED, on ? W_SEED_KEPT_SEED_COULD_NOT_DELETED : W_SEED_SEED_COULD_NOT_KEPT_INSIDE_2, screen_set_seed); return; }
    setting_save_int("forget", on);
}
static void forget_go(void) { forget_set(true); if (forget_on()) screen_set_seed(NULL); }
static void forget_yes(lv_event_t *e) { pin_act(have_seed ? act_open : NULL, forget_go, screen_set_seed); }
static void forget_flip(lv_event_t *e) {
    if (!forget_asks()) { forget_set(!forget_on()); return; }
    lv_obj_t *s = new_screen(), *c = body(s, BODY_MAIN);
    headline(c, W_SEED_FORGET_ON_RESTART, &lv_font_montserrat_20, 240);
    text(c, wal_several() ? MENU_WIPE_FORGET_MORE : W_SEED_DELETES_SEED_KEPT_PUCK_WORKS, &lv_font_montserrat_18, 236); if (pn.on) { lv_obj_set_style_pad_row(c, 2, 0); text(c, MENU_PIN_FORGET_TOO, &lv_font_montserrat_18, 236); }
    round_main(s, W_SEED_TURN_OFF, forget_yes, LV_EVENT_CLICKED);
    add_back(s, screen_set_seed);
    show(s);
}
/* Wallets, with two or more: each is a circle, and a tap opens it. Another wallet: the same two ways in as Home */
static void screen_wallets(lv_event_t *e); static void screen_create(lv_event_t *e), wal_delete(lv_event_t *e);
static int wal_to; static bool wal_goes(void) { return wal_open(wal_to); }
static void wal_gone(void) { if (!pn.on) wal_goes(); if (wal_at != wal_to) { screen_note(MOOD_CARE, W_SEED_NOT_OPENED, W_SEED_WALLET_COULD_NOT_READ_ONE, screen_wallets); return; } him_tell(wal_name(wal_at), MOOD_GOOD); screen_wallets(NULL); }
static char wal_typed[WAL_NAME];
static void wal_name_done(void) { char *a = wal_typed, *z; while (*a == ' ') a++; z = a + strlen(a); while (z > a && z[-1] == ' ') *--z = 0; if (*a && !wal_has_name(a, wal_at)) wal_named(wal_at, a); screen_wallets(NULL); }
static void wal_tap(lv_event_t *e) { const int k = menu_arg; if (k == wal_at) { snprintf(wal_typed, sizeof wal_typed, "%s", wal_name(k)); show(lv_obj_get_screen(type_page((keyboard){ .title = MENU_MANY_NAME, .word = MENU_PIN_OK, .hint = wal_name(k), .text = wal_typed, .room = sizeof wal_typed, .least = 1, .done = wal_name_done }, screen_wallets))); return; } wal_to = k; pin_act(wal_goes, wal_gone, screen_wallets); }
static void wal_create(lv_event_t *e) { wal_adding = true; screen_create(NULL); }
static void wal_have(lv_event_t *e) { wal_adding = true; screen_have(NULL); }
static void screen_another(lv_event_t *e) {
    static const menu_do does[] = { { "create", wal_create }, { "have", wal_have } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("another", does, MENU_N(does), it, 2); it[n++] = menu_back(wal_several() ? screen_wallets : screen_set_seed); wal_adding = false;
    lv_obj_t *s = new_screen(); page_is(s, screen_another); marble_menu(s, menu_title("another"), it, n, MENU_MANY_SUB); show(s);
}
static void screen_wallets(lv_event_t *e) {
    static EXT_RAM_BSS_ATTR menu_item it[SEEDS + 3]; const menu_do does[] = { { "delete_wallet", wal_delete }, { "add_wallet", wal_count() < SEEDS ? screen_another : NULL } }; int n = 0, open = 0; wal_adding = false;
    for (int k = 0; k < SEEDS; k++) if (wal[k].on) { static char name[SEEDS][WAL_NAME]; snprintf(name[k], sizeof name[k], "%s", wal_name(k)); if (k == wal_at) open = n; it[n++] = (menu_item){ name[k], wal_tap, k, .look = (uint8_t)(1 + MENU_MANY_LOOKS[k % MENU_N(MENU_MANY_LOOKS)]), .inv = k != wal_at, .here = k != wal_at, .r = 58 }; }
    n += menu_from("wallets", does, MENU_N(does), it + n, 2); it[n++] = menu_back(screen_set_seed); lv_obj_t *s = new_screen(); page_is(s, screen_wallets); marble_menu(s, menu_title("wallets"), it, n, NULL);
    for (int i = 0; i < n; i++) if (it[i].go == wal_tap) { char t[60] = ""; if (i == open) snprintf(t, sizeof t, "%s%s", MENU_MANY_OPEN, copy_lacks(it[i].arg) ? "\n" : ""); if (copy_lacks(it[i].arg)) strlcat(t, MENU_COPY_NONE_SHORT, sizeof t); if (t[0]) mm_note(i, t); }
    show(s);
}
static void screen_pin(lv_event_t *e), pin_holds(lv_obj_t *s), asks_again(lv_event_t *e);
static bool card_wants(void); static void card_flip(lv_event_t *e);
static void screen_security_wallets(lv_event_t *e) {}      /* stands for one of the two, see below */
static void screen_set_seed(lv_event_t *e) {
    static const menu_do does[] = { { "pin", screen_pin, 0 }, { "backup", screen_export, 0 }, { "forget", forget_flip, 0, seed_saved, forget_asks }, { "keep_card", card_flip, 0, card_wants }, { "add_wallet", screen_security_wallets }, { "reset", reset_open, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("security", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back); wal_adding = false;
    for (int i = 0; i < n; i++) if (it[i].go == screen_security_wallets) { if (!have_seed) { memmove(&it[i], &it[i + 1], (size_t)(--n - i) * sizeof *it); break; } it[i].go = wal_several() ? screen_wallets : screen_another; if (wal_several()) it[i].label = menu_title("wallets"); }
    lv_obj_t *s = new_screen(); page_is(s, screen_set_seed); marble_menu(s, menu_title("security"), it, n, NULL); for (int i = 0; i < n; i++) if (it[i].go == screen_pin) mm_note(i, pn.on ? MENU_PIN_ON : MENU_PIN_OFF); else if (it[i].go == screen_export && copy_lacking() >= 0) mm_note(i, MENU_COPY_NONE_SHORT); show(s);
}
static void screen_testing(lv_event_t *e);
static void home_logo(lv_obj_t *s, int cx, int cy);
static bool fps_on(void); static void fps_toggle(lv_event_t *e);
/* The one way a day and a time are written, everywhere: 31 Dec 2026, and 31 Dec 2026, 3:26 PM. The time is the clock's here, as its 24-hour switch has it, and no zone is named */
static int day_says(char *b, size_t n, const struct tm *t) { return snprintf(b, n, "%d" NB "%s" NB "%d", t->tm_mday, LT(MENU_MONTHS[(t->tm_mon % 12 + 12) % 12]), t->tm_year + 1900); }
static int when_says(char *b, size_t n, const struct tm *t) { char d[28], hm[14]; day_says(d, sizeof d, t); clock_hm(hm, sizeof hm, t); return snprintf(b, n, "%s," NB "%s", d, hm); }
static uint64_t flash_unused(uint64_t *all) {               /* the part of the flash that nothing has: neither this version, nor the room for the next one, nor the settings */
    uint32_t size = 0, end = 0; esp_flash_get_size(NULL, &size); esp_partition_iterator_t it = esp_partition_find(ESP_PARTITION_TYPE_ANY, ESP_PARTITION_SUBTYPE_ANY, NULL);
    for (; it; it = esp_partition_next(it)) { const esp_partition_t *p = esp_partition_get(it); end = LV_MAX(end, p->address + p->size); } *all = size; return size > end ? size - end : 0;
}
/* Rows of three columns, all of them as one block in the middle: the names end on one line, what is said of each begins right beside it, and what comes last, the time of a day or how much there is in all, begins on a line of its own. Each row is an object of its own, as wide
   as the block. The room between the columns: shared/styles.js lines tab */
enum { TAB_SAYS, TAB_WHEN, TAB_SIZE };
struct tab_row { char cell[5][40]; int kind; };      /* the name; then a line, or the day, the month and the year, and the time, or how much, its words, of how much, and the unit */
static void tab_parts(const tab_row *r, char a[90], char z[90]) {   /* what stands in the second column and in the third */
    z[0] = 0; if (r->kind == TAB_SAYS) snprintf(a, 90, "%s", r->cell[1]); else { snprintf(a, 90, "%s" NB "%s", r->cell[1], r->cell[2]); if (r->kind == TAB_WHEN) snprintf(z, 90, "%s", r->cell[3]); else snprintf(z, 90, "%s" NB "%s", r->cell[3], r->cell[4]); }
}
static int tab_last(const tab_row *r, int n, const lv_font_t *f) { int w = 0; char a[90], z[90]; for (int i = 0; i < n; i++) { tab_parts(&r[i], a, z); if (z[0]) w = LV_MAX(w, text_w(a, f)); } return w + STY_LINES_TAB; }   /* how far from the second column the third begins */
static lv_obj_t *tab_cell(lv_obj_t *o, const char *t, const lv_font_t *f, int x, lv_color_t ink, float opa) { lv_obj_t *const l = text(o, t, f, text_w(t, f) + 2); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_LEFT, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_opa(l, (lv_opa_t)lrintf(255 * opa), 0); lv_obj_set_pos(l, x, 0); return l; }
static void tab_turn(lv_obj_t *o, int wide) {             /* in a language from right to left: the same row in a mirror */
    if (lang_right()) for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) { lv_obj_t *const l = lv_obj_get_child(o, (int32_t)i); lv_obj_set_x(l, wide - lv_obj_get_style_x(l, 0) - lv_obj_get_style_width(l, 0)); lv_obj_set_style_text_align(l, lv_obj_get_style_text_align(l, 0) == LV_TEXT_ALIGN_LEFT ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT, 0); }
}
static bool when_row(tab_row *r, const char *word, int64_t at) {   /* false: that is not known */
    if (!at) return false; struct tm t; clock_shows(at, &t); memset(r, 0, sizeof *r); r->kind = TAB_WHEN; snprintf(r->cell[0], sizeof *r->cell, "%s", word); snprintf(r->cell[1], sizeof *r->cell, "%d", t.tm_mday); snprintf(r->cell[2], sizeof *r->cell, "%s %d", LT(MENU_MONTHS[(t.tm_mon % 12 + 12) % 12]), t.tm_year + 1900); clock_hm(r->cell[3], sizeof *r->cell, &t); return true;
}
static tab_row says_row(const char *name, const char *says) { tab_row r = { .kind = TAB_SAYS }; snprintf(r.cell[0], sizeof *r.cell, "%s", name); snprintf(r.cell[1], sizeof *r.cell, "%s", says); return r; }
static tab_row size_row(const char *name, uint64_t used, uint64_t all) {   /* 4.5 used of 8.3 MB: both in one unit, with one figure behind the point */
    const bool much = all >= 1000ull << 20; const double one = much ? 1073741824.0 : 1048576.0; tab_row r = { .kind = TAB_SIZE }; snprintf(r.cell[0], sizeof *r.cell, "%s", name); snprintf(r.cell[1], sizeof *r.cell, "%.1f", used / one); snprintf(r.cell[2], sizeof *r.cell, "%s", MENU_ABOUT_USED); snprintf(r.cell[3], sizeof *r.cell, "%.1f", all / one); snprintf(r.cell[4], sizeof *r.cell, "%s", much ? "GB" : "MB"); return r;
}
static void tabs_make(lv_obj_t *on, const tab_row *r, int n, const lv_font_t *f, lv_color_t ink, float opa, lv_obj_t **out) {
    int name = 0, all = 0; const int last = tab_last(r, n, f); char a[90], z[90]; for (int i = 0; i < n; i++) name = LV_MAX(name, text_w(r[i].cell[0], f)); const int at = name + STY_LINES_TAB;
    for (int i = 0; i < n; i++) { tab_parts(&r[i], a, z); all = LV_MAX(all, at + (z[0] ? last + text_w(z, f) : text_w(a, f))); }
    for (int i = 0; i < n; i++) {
        lv_obj_t *const o = out[i] = lv_obj_create(on); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, all + 2, lv_font_get_line_height(f)); lv_obj_set_style_text_font(o, f, 0);
        tab_parts(&r[i], a, z); tab_cell(o, r[i].cell[0], f, name - text_w(r[i].cell[0], f), ink, opa); tab_cell(o, a, f, at, ink, opa); if (z[0]) tab_cell(o, z, f, at + last, ink, opa); tab_turn(o, all + 2);
    }
}
/* The same rows where the glass's middle is the line at which each name ends and what is said of it begins; they spread outwards from there, and the third column is there where there is room for it. What is too long for its half goes on in a second row under itself. Each pair is
   an object of its own, as wide as the glass. The room between the two: shared/styles.js lines tab */
static const char *mid_says(const tab_row *r, char b[90]) { if (r->kind == TAB_WHEN) snprintf(b, 90, "%s" NB "%s, %s", r->cell[1], r->cell[2], r->cell[3]); else snprintf(b, 90, "%s", r->cell[1]); return b; }   /* a day and its time in one */
static float mid_half(float y, float h, float lh) { return LV_MAX(40.0f, rows_half(LV_MAX(fabsf(y + lh / 2 - LCD_R), fabsf(y + h - lh / 2 - LCD_R)), lh * .33f, LCD_R) - STY_LINES_TAB / 2.0f); }   /* how wide one half is, from y on the glass, so high, in rows of lh */
static int mid_high(const tab_row *r, const lv_font_t *f, float y, int *w) {   /* as many rows as it needs there, in pixels */
    const int lh = lv_font_get_line_height(f); char b[90]; int h = lh; for (int k = 0; k < 3; k++) { *w = (int)mid_half(y, h, lh); lv_point_t a, z; lv_text_get_size(&a, r->cell[0], f, 0, 0, *w, LV_TEXT_FLAG_NONE); lv_text_get_size(&z, mid_says(r, b), f, 0, 0, *w, LV_TEXT_FLAG_NONE); const int now = LV_MAX(a.y, z.y); if (now <= h) break; h = now; } return h;
}
static float mids_make(lv_obj_t *on, const tab_row *r, int n, const lv_font_t *f, lv_color_t ink, float opa, float y, float up, float gap, lv_obj_t **out) {   /* y: where the first begins on the glass, up: where on begins there; gap: from one to the next. Answers where they end */
    const int last = tab_last(r, n, f); char a[90], z[90]; bool three = true; { float at = y; for (int i = 0, w; i < n; i++) { at += mid_high(&r[i], f, at, &w) + gap; tab_parts(&r[i], a, z); if (z[0] && last + text_w(z, f) > w) three = false; } }
    for (int i = 0; i < n; i++) {
        int w; char b[90]; const int h = mid_high(&r[i], f, y, &w); lv_obj_t *const o = out[i] = lv_obj_create(on); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R, h); lv_obj_set_pos(o, 0, (int)lrintf(y - up)); lv_obj_set_style_text_font(o, f, 0);
        tab_parts(&r[i], a, z); const bool own = three && z[0]; const float mid = LCD_R + STY_LINES_TAB / 2.0f; if (own) { tab_cell(o, a, f, (int)lrintf(mid), ink, opa); tab_cell(o, z, f, (int)lrintf(mid) + last, ink, opa); }
        for (int c = 0; c < (own ? 1 : 2); c++) { lv_obj_t *const l = text(o, c ? mid_says(&r[i], b) : r[i].cell[0], f, w); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_width(l, w); lv_obj_set_style_text_align(l, c ? LV_TEXT_ALIGN_LEFT : LV_TEXT_ALIGN_RIGHT, 0); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_opa(l, (lv_opa_t)lrintf(255 * opa), 0); lv_obj_set_pos(l, (int)lrintf(LCD_R + (c ? STY_LINES_TAB / 2.0f : -STY_LINES_TAB / 2.0f - w)), 0); }
        tab_turn(o, 2 * LCD_R); y += h + gap;
    }
    return y - gap;
}
#define FOOT_TABS_Y (LCD_R - 30)                            /* about where the lines under a page's switches begin */
static void tabs_foot(lv_obj_t *on, const lv_font_t *f, float top, float gap) { lv_obj_t *o[6]; mids_make(on, foot_tabs, foot_tabs_n, f, MUTED, 1, top, 0, gap, o); for (int i = 0; i < foot_tabs_n; i++) lv_obj_add_flag(o[i], FADES); foot_tabs = NULL; }
static const char *foot_columns(const tab_row *r, int n, const char *more, char *b, size_t cap) {   /* before marble_menu: these first under its name, then more, each of whose lines begins with a new line */
    foot_tabs = r; foot_tabs_n = n; size_t at = 0; int w, rows = 0; const lv_font_t *const f = foot_next ? foot_next : &lv_font_montserrat_18; const int lh = lv_font_get_line_height(f); for (int i = 0; i < n; i++) rows += mid_high(&r[i], f, FOOT_TABS_Y + rows * lh, &w) / lh;
    for (int i = 0; i < rows && at + 2 < cap; i++) { if (i) b[at++] = '\n'; b[at++] = ' '; } snprintf(b + at, cap - at, "%s", more + (!at && *more)); return b;
}
static bool about_when(tab_row *r) {                  /* when this version was signed, in the time zone of the clock here; nothing until that is known here */
#if CONFIG_PUCK_DEV_UPDATE
    const int64_t at = newer_signed();
#else
    const int64_t at = 0;
#endif
    return when_row(r, MENU_ABOUT_SIGNED, at);
}
static bool upd_when(tab_row *r) {                    /* when the device changed over to this version; nothing where it never did, or that is not known */
    const int64_t at = setting_int("upd_at_v", 0) == (int)release_number(PUCK_VERSION) ? setting_int("upd_at", 0) : 0; return when_row(r, W_UPDATE_UPDATED_WORD, at);
}
static int whens(tab_row r[2]) { int n = 0; n += about_when(&r[n]); n += upd_when(&r[n]); return n; }   /* signed then, and here since then: on the page after an update and in About */
static bool upd_of_about;                                    /* Software update was opened from About */
static void screen_general(lv_event_t *e);
static struct { him_pic *p; float from, k; bool on; int64_t last; float every, most; int n; } sh;   /* from: where the line begins now, on its way to where this clock wants it; k: how much of them is there; every, most: ms from one picture to the next, for About */
#include "about.inc"
#include "lang_ui.inc"
static void hand_put(lv_event_t *e, float x, float y, float turn, int side, float U, uint32_t ink, uint32_t page);
#include "tray_ui.inc"
#if ROOMY                                                   /* a board without outside memory has no microphone either */
#include "recorder_ui.inc"
#endif
/* ---------------- Developer > Line stories: the fellow who is one line acts out poems made on the spot ----------------
   He himself is line.c, his poems line_poem.c, what happens in them the app's shared/line-story.js. This is the page: the picture, the words under the ground, a tap for another
   story, a long press to leave. The same as js/circle-line.js. */
static struct { lv_obj_t *scr, *o, *row[3]; lv_timer_t *t; uint32_t last, over; int alone; bool ended; } ls;
static const lv_font_t *ls_font;
static int ls_wide(const char *s, int n) { return (int)lv_text_get_width(s, (uint32_t)n, ls_font, 0); }
static void ls_say(const char *s) {                          /* the words, in as few rows as they need */
    int at[3] = { 0 }, n = 0; static const lv_font_t *const size[2] = { &lv_font_montserrat_20, &lv_font_montserrat_18 }; if (s) for (int i = 0; i < 2 && !n; i++) { ls_font = size[i]; n = line_rows(s, ls_wide, at); } if (s && !n) n = 1;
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
    swp_page(false); lv_obj_t *s = new_screen(); sheet_none(s); if (ls.scr) { if (ls.t) lv_timer_delete(ls.t); memset(&ls, 0, sizeof ls); line_close(); }
    if (!line_open(!ROOMY)) { screen_note(MOOD_CARE, W_COMMON_NOT_ENOUGH_MEMORY, W_PAGES_NEEDS_MOMENT, screen_testing); return; }
    ls.scr = s; no_back(s, "line"); lv_obj_add_event_cb(s, ls_gone, LV_EVENT_DELETE, NULL); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);   /* he has eyes of his own */
    lv_obj_add_flag(s, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(s, LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_event_cb(s, ls_leave, LV_EVENT_LONG_PRESSED, NULL); lv_obj_add_event_cb(s, ls_tap, LV_EVENT_SHORT_CLICKED, NULL);
    lv_obj_t *o = ls.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_event_cb(o, ls_draw, LV_EVENT_DRAW_MAIN, NULL);
    for (int i = 0; i < 3; i++) { ls.row[i] = lv_label_create(s); lv_obj_set_style_text_color(ls.row[i], LIGHT, 0); lv_obj_remove_flag(ls.row[i], LV_OBJ_FLAG_CLICKABLE); }
    game_popup(s); ls_start(); ls_show(true); ls.last = lv_tick_get(); ls.t = lv_timer_create(ls_tick, 8, NULL); show(s);
}
#if ROOMY
/* ---------------- pages of the web app itself ----------------
   Create another avatar is js/circle-avatar.js, the same lines as in the web app (js/jspage.h). Here is only its place on the glass: its newest picture, the finger, and Back. */
static void no_eyes(lv_obj_t *s);
static struct { lv_obj_t *scr, *o; lv_timer_t *t; const uint16_t *pic; const char *file, *page; uint32_t since, saved; bool under, rests; void (*back)(lv_event_t *); } jp;   /* under: it goes behind a page of ui.c, live_ui.inc; rests: the screensaver has its room meanwhile */
static void jp_draw(lv_event_t *e) {
    lv_layer_t *const la = lv_event_get_layer(e); if (!jp.pic || la->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_area_t *c = &la->_clip_area, *bf = &la->buf_area; const int stride = la->draw_buf->header.stride / 2, x1 = LV_MAX(c->x1, 0), x2 = LV_MIN(c->x2, 2 * LCD_R - 1);
    if (x2 >= x1) for (int y = LV_MAX(c->y1, 0); y <= LV_MIN(c->y2, 2 * LCD_R - 1); y++) memcpy((uint16_t *)la->draw_buf->data + (y - bf->y1) * stride + x1 - bf->x1, jp.pic + y * 2 * LCD_R + x1, (x2 - x1 + 1) * 2);
}
static bool jp_look(void) { bool fresh; const uint16_t *p = jspage_picture(&fresh); if (fresh) jp.pic = p; return fresh; }
static bool jp_bare(void) {                                 /* nothing stands over his picture: it can go straight to the glass */
    if (jp.under || jp.scr != lv_screen_active() || show_on() || ((bar_on || hb.goes) && hb.much + hb.lit + hb.rise > 0)) return false;
    for (uint32_t i = 0, n = lv_obj_get_child_count(jp.scr); i < n; i++) { lv_obj_t *const o = lv_obj_get_child(jp.scr, (int32_t)i); if (o != jp.o && o != arc.bar && !lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) return false; }
    lv_obj_t *const top = lv_layer_top(); for (uint32_t i = 0, n = lv_obj_get_child_count(top); i < n; i++) if (!lv_obj_has_flag(lv_obj_get_child(top, (int32_t)i), LV_OBJ_FLAG_HIDDEN)) return false; return true;
}
static void jp_tick(lv_timer_t *t) {
    if (display_sleeping() || jp.rests || display_direct_busy()) return; static uint32_t film_t; if (fm.on || pull.on) film_t = lv_tick_get(); int b[4]; const bool film = lv_tick_elaps(film_t) < 500; if (jp_look() && jspage_new(b)) { if (film) lv_obj_invalidate(jp.o); else if (!jp_bare() || !display_direct(jp.pic, b[0], b[1], b[2], b[3])) lv_obj_invalidate_area(jp.o, &(lv_area_t){ b[0], b[1], b[2], b[3] }); } if (jspage_uses()) { click_play(); setting_save_int("show_face", saver_him = true); setting_save_int("av_who", av_who = 1); } jspage_used(saver_him && av_who == 1);   /* the check mark on Create another avatar */
    if (lv_tick_elaps(jp.saved) > 1000) { jp.saved = lv_tick_get(); jspage_keep(); }
    if (!jp.under && ((!jp.pic && lv_tick_elaps(jp.since) > 5000) || jspage_full())) { jp.since = lv_tick_get(); screen_note(MOOD_CARE, W_COMMON_NOT_ENOUGH_MEMORY, W_PAGES_NEEDS_MOMENT, jp.back); }
}
static void jp_finger(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p = { 0 }; lv_indev_t *d = lv_indev_active(); if (d) lv_indev_get_point(d, &p); static lv_point_t was; if (c == LV_EVENT_PRESSING && p.x == was.x && p.y == was.y) return; was = p;
    jspage_finger(c == LV_EVENT_PRESSED ? 0 : c == LV_EVENT_PRESSING ? 1 : 2, p.x, p.y);
}
static void jp_gone(lv_event_t *e) { if (lv_event_get_target(e) != jp.scr) return; lv_timer_delete(jp.t); jspage_close(); memset(&jp, 0, sizeof jp); own_eyes(); }
static void jp_ends(void) { if (jp.scr) { lv_timer_delete(jp.t); jspage_close(); memset(&jp, 0, sizeof jp); } }
static uint32_t jp_was[2];                                  /* the two colors of the page it came from */
static lv_obj_t *jp_new(const char *file, const char *page, bool light) {   /* a page with its picture behind everything on it */
    jp_was[0] = scr_bg; jp_was[1] = scr_ink; swp_page(light); lv_obj_t *const s = new_screen(); jp_ends(); jp.scr = s; jp.file = file; jp.page = page; lv_obj_add_event_cb(s, jp_gone, LV_EVENT_DELETE, NULL); no_eyes(s);
    lv_obj_t *o = jp.o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); lv_obj_add_event_cb(o, jp_draw, LV_EVENT_DRAW_MAIN, NULL); return s;   /* a swipe up from low down is Back all the same (low_ev) */
}
static bool jp_starts(void) {                               /* its first picture is there before it comes in */
    jspage_used(saver_him && av_who == 1); jp.since = jp.saved = lv_tick_get(); const bool yes = jspage_open(jp.file, jp.page, 2 * LCD_R); if (yes) while (!jp_look() && lv_tick_elaps(jp.since) < 600) vTaskDelay(1); if (!jp.t) jp.t = lv_timer_create(jp_tick, 8, NULL); return yes;
}
static lv_obj_t *jp_under(const char *file, const char *page, bool light) { lv_obj_t *const s = jp_new(file, page, light); jp.under = true; return s; }
static void jp_rest(void) { if (!jp.under || jp.rests) return; jp.rests = true; jp.pic = NULL; jspage_close(); }   /* the screensaver needs the room */
static void live_stage(void), live_room(void); static bool jp_still(void) { return jp.scr && jp.scr == lv_screen_active() && !jp.rests && jspage_still(); }
static void jp_goes(void) { if (!jp.scr || jp.scr != lv_screen_active() || jp.rests || !jspage_stands()) return; jp.pic = NULL; if (jp.under) { live_stage(); live_room(); } jp_starts(); lv_obj_invalidate(jp.o); }
static void jp_again(void) { if (!jp.under || !jp.rests) return; jp.rests = false; live_stage(); live_room(); jp_starts(); lv_obj_invalidate(jp.o); }
static void jp_shows(void (*back)(lv_event_t *)) { add_back(jp.scr, back); show(jp.scr); scr_bg = jp_was[0]; scr_ink = jp_was[1]; }   /* the page it came from keeps its colors */
static void jp_open(const char *file, const char *page, bool light, void (*back)(lv_event_t *)) {
    lv_obj_t *const s = jp_new(file, page, light); sheet_none(s); jp.back = back; static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(jp.o, jp_finger, when[i], NULL);
    if (jp_starts()) { jp_shows(back); return; } scr_bg = jp_was[0]; scr_ink = jp_was[1]; lv_obj_delete(s); screen_note(MOOD_CARE, W_COMMON_NOT_ENOUGH_MEMORY, W_PAGES_NEEDS_MOMENT, back);
}
static lv_event_cb_t avatar_back;                           /* the page that Create another avatar was opened from */
static void screen_avatar(lv_event_t *e) { jp_open("CIRCLE_AVATAR", "avatar", true, avatar_back); }
#endif
#if SPEAKS
static void screen_speech(lv_event_t *e);
#endif
static void screen_timing(lv_event_t *e);
static void screen_sim(lv_event_t *e);
#if UPDATES
static void upd_both(bool look, bool goes) { upd_said(look, goes); for (int i = 0; i < mm_n; i++) if (mm[i].sign) sign_again(mm[i].b, set_caps != 0); }
#if !UPDATER
/* Without a Wi-Fi both show as off, whatever is set, and turning one on leads to the Wi-Fi first */
static bool upd_looks(void) { return net_there() && upd_look_on(); }
static bool upd_autos(void) { return net_there() && upd_auto_on(); }
static void upd_look_flip(lv_event_t *e) { if (!net_there()) { net_wants = WANTS_LOOK; screen_net_new(NULL); return; } const bool on = !upd_look_on(); upd_both(on, on && upd_auto_on()); }
static void upd_auto_flip(lv_event_t *e) { if (!net_there()) { net_wants = WANTS_AUTO; screen_net_new(NULL); return; } const bool on = !upd_auto_on(); upd_both(on || upd_look_on(), on); }
static int upd_off_s(void);
static void upd_why(char *b, size_t n) {                    /* why no new version comes by itself, when that is so */
    if (!upd_look_on()) snprintf(b, n, "\n%s", W_UPDATE_WHY_NO_LOOK); else if (!net_known(NULL, 0)) snprintf(b, n, "\n%s", W_UPDATE_WHY_NO_WIFI); else if (setting_int("upd_skip", 0) && setting_int("upd_skip", 0) == (int)release_number(newer()->version)) snprintf(b, n, "\n%s", W_UPDATE_WHY_SKIPPED);
    else if (upd_off_s() > 0) b[0] = 0; else if (upd_would_lose()) snprintf(b, n, "\n%s", W_UPDATE_WHY_NO_COPY); else if (!upd_auto_on()) snprintf(b, n, "\n%s", W_UPDATE_WHY_ASKS); else if (upd_needs_pin()) snprintf(b, n, "\n%s", W_UPDATE_WHY_PIN);
}
static void news_again(lv_event_t *e);
static void screen_upd(lv_event_t *e) {
    wifi_own = false; static const menu_do does[] = { { "upd_look", upd_look_flip, 0, upd_looks }, { "upd_auto", upd_auto_flip, 0, upd_autos }, { "look_now", screen_look, 0 }, { "whats_new", news_again, 0 }, { "from_file", screen_update, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("update", does, MENU_N(does), it, MM_MAX - 1);
    it[n++] = menu_back(upd_of_about ? screen_about : screen_general);
    lv_obj_t *s = new_screen(); page_is(s, screen_upd); static char say[400]; char why[400] = "", v[40]; const newer_t *w = newer(); const bool there = w->version[0] && release_newer(w->version, PUCK_VERSION); static EXT_RAM_BSS_ATTR tab_row r[4]; int m = 0;
    const bool newest = !there && (w->state == NEWER_LATEST || setting_int("look_for", 0) == (int)release_number(newer_have())); const char *const have = newer_have();
    const int left = there ? upd_off_s() : 0; if (!there) upd_why(why, sizeof why);   /* three lines are what there is room for: with a version to be had, that one, since when, and then the one that is here or until when it is put off */
    const bool own = *have && strcmp(have, "0.0.0") && left <= 0; if (own && newest) {
        const int at = setting_int("look_at", 0); struct tm t; char w_[48] = ""; if (at) { clock_shows(at, &t); when_says(w_, sizeof w_, &t); } snprintf(why, sizeof why, "%s" NB "v%s\n%s%s%s", MENU_UPD_HAVE, have, MENU_UPD_NEWEST, at ? "," NB : "", w_);   /* three lines, all that there is room for */
    } else if (own) { snprintf(v, sizeof v, "v%s", have); r[m++] = says_row(MENU_UPD_HAVE, v); } if (there) { snprintf(v, sizeof v, "v%s", w->version); r[m++] = says_row(MENU_UPD_CAN_GET, v); if (left <= 0) m += when_row(&r[m], MENU_UPD_RELEASED, newer_when()); }
    { if (left > 0) { struct tm t; char at[24]; clock_soon(left, &t); clock_hm(at, sizeof at, &t); r[m++] = says_row(MENU_UPD_PUT_OFF, at); } } foot_next = &lv_font_montserrat_16; if (m) foot_columns(r, m, why, say, sizeof say); else snprintf(say, sizeof say, "%s", why + (why[0] == '\n')); foot_air = STY_MAP_LINES; marble_menu(s, menu_title("update"), it, n, say); foot_tabs = NULL; show(s);
}
#endif
#endif
static void reset_open(lv_event_t *e);
/* Settings > General > Restart: at once; only where a wallet would go with it, which is kept nowhere, it asks first */
static void restart_clean(void);
static void restart_due(lv_timer_t *t) { if (!film_runs()) restart_clean(); }
static void restart_now(lv_event_t *e) { lv_obj_t *const s = new_screen(); keep_awake = true; lv_indev_enable(NULL, false); lv_obj_center(waits_line(s, MENU_UPD_RESTARTS, &lv_font_montserrat_28, 300)); show(s); lv_timer_create(restart_due, 1200, NULL); }
static void screen_restart(lv_event_t *e) {
    if (!upd_would_lose()) { restart_now(NULL); return; } lv_obj_t *const s = new_screen(), *const c = body_with(s, BODY_MAIN, MOOD_REST); headline(c, W_UPDATE_RESTART_ASK, &lv_font_montserrat_24, 250); text(c, W_UPDATE_RESTART_LOSES, &lv_font_montserrat_18, 250);
    round_choice(button(s, W_UPDATE_RESTART_NOT, screen_general, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_UPDATE_RESTART, restart_now, LV_EVENT_CLICKED, false), true, false); add_back(s, screen_general); show(s);
}
static void screen_general(lv_event_t *e) {
    upd_of_about = false;
    const menu_do does[] = { { "about", screen_about, 0 },
#if UPDATES
                                    { "update", NEWER_ON ? screen_upd : screen_update, 0 },
#endif
                                    { "clock", screen_clock, 0 }, { "language", lang_count() > 1 ? screen_lang : NULL, 0 }, { "advanced", MENU_TESTING ? screen_advanced : NULL, 0 }, { "restart", screen_restart, 0 }, { "testing", tests_shown() ? screen_testing : NULL, 0 } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("general", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); page_is(s, screen_general); marble_menu(s, menu_title("general"), it, n, NULL); show(s);
}
static bool light_on(void), flat_on(void), hand_on(void); static void light_flip(lv_event_t *e), flat_flip(lv_event_t *e), hand_flip(lv_event_t *e);
static void screen_screen(lv_event_t *e) {                  /* all about how it looks */
    static const menu_do does[] = { { "face", screen_face, 0 }, { "flat", flat_flip, 0, flat_on }, { "light", light_flip, 0, light_on }, { "hand", hand_flip, 0, hand_on }, { "colors", screen_palettes, 0 }, { "page_face", screen_page_face, 0 }, { "timing", screen_timing, 0 }, { "rotation", screen_angle, 0 }, { "guide", guide_flip, 0, guide_on } };
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("screen", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(settings_back);
    lv_obj_t *s = new_screen(); page_is(s, screen_screen); marble_menu(s, menu_title("screen"), it, n, NULL); show(s);
}
static const menu_do set_does[] = { { "general", screen_general, 0 }, { "avatars", screen_avatars, 0 }, { "security", screen_set_seed, 0 },
#if UPDATES && !UPDATER
                                      { "wifi", screen_net, 0 },
#endif
                                      { "screen", screen_screen, 0 } };   /* Settings: what each circle in shared/menu.js opens */
static EXT_RAM_BSS_ATTR menu_item set_items[MM_MAX]; static int set_n;
/* Frame rate: a small count in the corner of every screen, frames sent each second, to tune scrolling by. */
static lv_obj_t *fps_label; static lv_timer_t *fps_timer; static uint32_t fps_last, fps_busy;   /* the ms: drawing and sending one frame */
static void fps_tick(lv_timer_t *t) {
    uint32_t f = display_frames(), b = display_busy_us(), n = f - fps_last;
    if (fps_label) { if (n) lv_label_set_text_fmt(fps_label, W_ABOUT_FPS_MS, (int)n, (int)(((b - fps_busy) / n + 500) / 1000)); else lv_label_set_text_fmt(fps_label, W_ABOUT_FPS, 0); }
    fps_last = f; fps_busy = b;
}
static void fps_toggle(lv_event_t *e) {
    if (fps_label) { lv_obj_delete(fps_label); fps_label = NULL; lv_timer_delete(fps_timer); fps_timer = NULL; return; }
    fps_label = lv_label_create(lv_layer_top());
    lv_obj_set_style_text_font(fps_label, &lv_font_montserrat_16, 0);   /* like the app's other numbers: no box, the base blues */
    lv_obj_set_style_text_color(fps_label, lv_color_mix(LIGHT, NAVY, 150), 0);   /* a mid blue that reads on the navy and on the light disc */
    lv_label_set_text_fmt(fps_label, W_ABOUT_FPS, 0);
    lv_obj_align(fps_label, LV_ALIGN_TOP_MID, 0, 8);
    lv_obj_remove_flag(fps_label, LV_OBJ_FLAG_CLICKABLE);
    fps_last = display_frames(); fps_busy = display_busy_us();
    fps_timer = lv_timer_create(fps_tick, 1000, NULL);
}
/* Letters and Flat look, toggles: a tap changes the marbles on this very screen */
static bool letters_on(void) { return set_caps != 0; }
static void screen_advanced(lv_event_t *e);
static void letters_flip(lv_event_t *e) { set_caps = !set_caps; setting_save_int("caps", set_caps); mm_again(); mm_anew(); }
static bool hand_on(void) { return cs.turned != 0; }           /* Held in: in the left hand every screen's circles stand the other way round, left and right */
static void hand_flip(lv_event_t *e) { cs.turned = !cs.turned; setting_save_int("hand", cs.turned); look_now(); mm_again(); }
static bool flat_on(void) { return flat != 0; }
static void flat_flip(lv_event_t *e) { flat = !flat; setting_save_int("flat", flat); page_face(mm_scr); shade_tree(mm_scr); dome_now(mm_scr); mm_anew(); }
static bool light_on(void) { return set_light != 0; }
static void turn_pair(uint32_t *bg, uint32_t *ink) { const uint32_t t = *bg; *bg = *ink; *ink = t; }   /* 0, 0, the base pair, stays 0, 0 */
static void light_turn(void) {                              /* every screen that has been open, all at once */
    set_light = !set_light; setting_save_int("light", set_light);
    for (int i = 0; i < MM_SEEN; i++) turn_pair(&mm_seen[i].bg, &mm_seen[i].ink); overs_turn();
    turn_pair(&scr_bg, &scr_ink); turn_pair(&mm_cur_bg, &mm_cur_ink);
}
static void light_flip(lv_event_t *e) {                      /* the page that is up is made anew, in its place: no fade */
    if (lv_screen_active() != mm_scr || sheet_on.s != mm_scr || fm.on) return; const lv_event_cb_t go = sheet_on.go;
    if (mm_cur_bg) { scr_bg = mm_cur_bg; scr_ink = mm_cur_ink; }   /* this screen's, not the tapped circle's */
    light_turn(); mm_cur_bg = scr_bg; mm_cur_ink = scr_ink; go(NULL); if (sheet_on.go == go && mm_scr == lv_screen_active()) mm_anew();
}
static bool fps_on(void) { return fps_label != NULL; }
static void say_pull(char *b, size_t n, int v) {            /* as the web app's pullText: 1 is the default */
    float g = 2500.0f / (v * v); int c = (int)lrintf(g * 100); if (g < 0.995f) snprintf(b, n, "0.%02d", c); else if (g < 9.95f) snprintf(b, n, "%d.%d", (int)lrintf(g * 10) / 10, (int)lrintf(g * 10) % 10); else snprintf(b, n, "%d", (int)lrintf(g));
}
/* ---------------- General > Developer > Simulator ----------------
   Every setting of how the circles move and lie, tried on the circles of its own page: one at a time over them, a swipe on its name brings the next, and Defaults sets all of them back. What
   changes how they fly tosses them up, the rest puts them where they lie now. js/circle-sim.js, with the sizes in shared/styles.js sim. */
static struct { const char *key; int *at; int def, lo, hi, steps; char toss; } SIMS[MENU_SIM_N] = {   /* lo, hi: what it is at either end of its slider; toss: 1 up, 2 sideways too */
    [MENU_SIM_GRAVITY] = { "fall_time", &set_fall, SET_DEF_FALL_TIME, 160, 10, 30, 1 }, [MENU_SIM_BOUNCE] = { "elastic", &set_elastic, SET_DEF_ELASTIC, 0, 10, 10, 1 }, [MENU_SIM_GLIDE] = { "inertia", &set_inertia, SET_DEF_INERTIA, 1, 5, 4, 2 },
    [MENU_SIM_ATTRACT] = { "attract", &cs.attract, SET_DEF_ATTRACT, 0, 100, 100, 1 }, [MENU_SIM_REACH] = { "reach", &cs.reach, SET_DEF_REACH, SET_LO_REACH, 100, 100 - SET_LO_REACH, 1 }, [MENU_SIM_GAP] = { "gap", &cs.gap, SET_DEF_GAP, 0, 100, 100, 0 }, [MENU_SIM_SIZE] = { "size", &set_size, SET_DEF_SIZE, 0, 100, 100, 0 },
    [MENU_SIM_EDGE_SIZE] = { "edge_size", &cs.size, SET_DEF_EDGE_SIZE, 0, 100, 100, 0 }, [MENU_SIM_EDGE_DEEP] = { "edge_deep", &cs.deep, SET_DEF_EDGE_DEEP, SET_LO_EDGE_DEEP, 100, 100 - SET_LO_EDGE_DEEP, 0 }, [MENU_SIM_EDGE_GAP] = { "edge_gap", &cs.edge_gap, SET_DEF_EDGE_GAP, 0, 100, 100, 0 }, [MENU_SIM_GLASS] = { "glass", &set_glass, SET_DEF_GLASS, 0, 100, 20, 0 } };
static void sim_load(void) { for (int i = 0; i < MENU_SIM_N; i++) { const int a = LV_MIN(SIMS[i].lo, SIMS[i].hi), b = LV_MAX(SIMS[i].lo, SIMS[i].hi); *SIMS[i].at = LV_CLAMP(a, setting_int(SIMS[i].key, SIMS[i].def), b); } }
static struct { lv_obj_t *scr, *names, *dots, *slide; lv_timer_t *t; int at, due; float seen, by; lv_point_t p0; uint32_t tossed, last; bool held; } sim;   /* seen: which one stands there now, on its way to at; by: as far as a finger has moved it */
static void sim_text(int k, char *b, size_t n) { const int v = *SIMS[k].at; if (k == MENU_SIM_GRAVITY) say_pull(b, n, v); else snprintf(b, n, "%d", k == MENU_SIM_BOUNCE ? 10 * v : v); }
static void sim_glass(void) { const uint32_t page = mm_cur_bg ? mm_cur_bg : PAL(0, 1), ink = mm_cur_bg ? mm_cur_ink : PAL(0, 0); for (int i = 0; i < mm_n; i++) if (!mm[i].home) glass_make(mm[i].b, mm[i].bg, mm[i].ink, page, ink); }
static void sim_done(int k) { if (k == MENU_SIM_GLASS) sim_glass(); else if (SIMS[k].toss) sim.due = SIMS[k].toss; else { look_now(); mm_now(); } }
static float sim_get(void *x) { return (*SIMS[sim.at].at - SIMS[sim.at].lo) / (float)(SIMS[sim.at].hi - SIMS[sim.at].lo); }
static void sim_set(void *x, float v, bool done) {
    const int k = sim.at, to = SIMS[k].lo + (int)lrintf(v * SIMS[k].steps) * (SIMS[k].hi - SIMS[k].lo) / SIMS[k].steps;
    if (*SIMS[k].at != to) { *SIMS[k].at = to; if (SIMS[k].toss) look_now(); sim_done(k); lv_obj_invalidate(sim.names); } if (done) setting_save_int(SIMS[k].key, to);
}
static void sim_toss(void) {                                 /* all of them up, as high as there is room under the settings; for Glide sideways too, from the side with the most room */
    if (!sim.due || mm_dragging || fm.on || lv_tick_elaps(sim.tossed) < STY_SIM_TOSS_MS) return; const bool side = sim.due == 2; sim.due = 0; sim.tossed = lv_tick_get(); mm_loose(); mm_brake = false; const float g = mo_gravity();
    for (int i = 0; i < mm_n; i++) { mm_ball *b = &mm[i]; if (b->home || b->rim) continue; const float up = LV_MAX(STY_SIM_TOSS_LEAST * LCD_R, (b->y - b->r - LCD_R * (1 + STY_SIM_CLEAR)) * STY_SIM_TOSS), x = b->x / LCD_R - 1;
        b->pinned = b->thrown = b->out = b->touch = false; b->in = true; b->vy = -sqrtf(2 * g * up); b->vx = (side ? x < 0 ? 1 : -1 : -.4f * x) * STY_SIM_PUSH * LCD_R; }
    mm_wake();
}
static void sim_tick(lv_timer_t *t) {
    const float dt = LV_MIN(lv_tick_elaps(sim.last), 60u) / 1000.0f; sim.last = lv_tick_get(); if (lv_screen_active() != sim.scr) return; sim_toss();
    if (sim.seen != sim.at && !sim.held) { sim.seen += (sim.at - sim.seen) * LV_MIN(1.0f, dt * STY_SIM_PACE); if (fabsf(sim.at - sim.seen) < .004f) sim.seen = sim.at; lv_obj_invalidate(sim.names); }
}
static void sim_names(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(o, &a); const float off = sim.seen + sim.by; const lv_font_t *f = &lv_font_montserrat_16; const int h = lv_font_get_line_height(f), y = (a.y1 + a.y2 + 1) / 2 - h / 2;
    for (int i = 0; i < MENU_SIM_N; i++) {
        const float d = i - off, ink = (1 - fabsf(d) * STY_SIM_DIM) * (fabsf(d) < .5f ? 1 : .8f); if (fabsf(d) >= 1.3f || ink <= .02f) continue; char b[40], v[12]; sim_text(i, v, sizeof v); snprintf(b, sizeof b, fabsf(d) < .5f ? "%s  %s" : "%s", LT(MENU_SIM_NAMES[i]), v);
        lv_draw_label_dsc_t q; lv_draw_label_dsc_init(&q); q.font = f; q.color = LIGHT; q.opa = (lv_opa_t)(255 * LV_MIN(1.0f, ink)); q.align = LV_TEXT_ALIGN_CENTER; q.text = b; q.text_local = 1; q.flag = LV_TEXT_FLAG_EXPAND;
        const int x = (int)lrintf(LCD_R + (STY_SIM_X + d * STY_SIM_APART) * LCD_R); const lv_area_t at = { x - 90, y, x + 90, y + h }; lv_draw_label(l, &q, &at);
    }
}
static void sim_dots(lv_event_t *e) {                        /* which of them it is */
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); const float r = LV_MAX(1.8f, STY_SIM_DOT_R * LCD_R), y = (a.y1 + a.y2) / 2.0f; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.radius = LV_RADIUS_CIRCLE; d.bg_color = LIGHT;
    for (int i = 0; i < MENU_SIM_N; i++) { const float x = LCD_R + (STY_SIM_X + (i - (MENU_SIM_N - 1) / 2.0f) * STY_SIM_DOT) * LCD_R; d.bg_opa = i == sim.at ? LV_OPA_COVER : 90; const lv_area_t b = { (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r), (int)lrintf(y + r) }; lv_draw_rect(l, &d, &b); }
}
static void sim_turn(lv_event_t *e) {                        /* a finger on the name or on the dots: a swipe brings the next, a tap beside the name too, and one on the dots the one there */
    const lv_event_code_t c = lv_event_get_code(e); lv_indev_t *in = lv_indev_active(); if (!in) return; lv_point_t p; lv_indev_get_point(in, &p);
    if (c == LV_EVENT_PRESSED) { sim.held = true; sim.p0 = p; sim.by = 0; return; } if (!sim.held) return;
    if (c == LV_EVENT_PRESSING) { const float by = (sim.p0.x - p.x) / (STY_SIM_APART * LCD_R); if (by != sim.by) { sim.by = by; lv_obj_invalidate(sim.names); } return; }
    sim.held = false; const float by = sim.by, side = sim.p0.x / LCD_R - 1 - STY_SIM_X; sim.seen += by; sim.by = 0; const int was = sim.at;
    if (c == LV_EVENT_RELEASED) sim.at = LV_CLAMP(0, fabsf(by) < .06f ? lv_event_get_target(e) == sim.dots ? (int)lrintf(side / STY_SIM_DOT + (MENU_SIM_N - 1) / 2.0f) : sim.at + (fabsf(side) < STY_SIM_APART * .5f ? 0 : side < 0 ? -1 : 1) : (int)lrintf(sim.at + by + (by < 0 ? -.3f : .3f)), MENU_SIM_N - 1);
    if (sim.at != was) { slider_again(sim.slide); lv_obj_invalidate(sim.dots); }
}
static void sim_reset(lv_event_t *e) {
    click_play(); int toss = 0; for (int i = 0; i < MENU_SIM_N; i++) { if (*SIMS[i].at != SIMS[i].def) toss |= SIMS[i].toss; *SIMS[i].at = SIMS[i].def; setting_save_int(SIMS[i].key, SIMS[i].def); }
    look_now(); mm_now(); sim_glass(); if (toss) sim.due = 1; slider_again(sim.slide); lv_obj_invalidate(sim.names);
}
static void sim_gone(lv_event_t *e) { if (lv_event_get_target(e) != sim.scr) return; if (sim.t) lv_timer_delete(sim.t); memset(&sim, 0, sizeof sim); }
static void sim_none(lv_event_t *e) {}
static lv_obj_t *sim_band(lv_obj_t *s, float x0, float x1, float y0, float y1, lv_event_cb_t draw) {
    lv_obj_t *o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_set_pos(o, (int)lrintf(LCD_R * (1 + x0)), (int)lrintf(LCD_R * (1 + y0))); lv_obj_set_size(o, (int)lrintf(LCD_R * (x1 - x0)), (int)lrintf(LCD_R * (y1 - y0))); lv_obj_add_event_cb(o, draw, LV_EVENT_DRAW_MAIN, NULL); return o;
}
static void screen_sim(lv_event_t *e) {
    static const char *const word[] = MENU_SIM_DEMO; static const uint8_t look[] = { 1, 3, 4, 5, 6, 2 }; int n = 0; for (int i = 0; i < 6; i++) sim_items[n++] = (menu_item){ .label = LT(word[i]), .go = sim_none, .look = look[i] + 1, .inv = i % 2 > 0, .here = true, .edge = i < 4 ? 0 : .9f }; sim_items[n++] = menu_back(screen_advanced);
    lv_obj_t *s = new_screen(); sheet_none(s); mm_called = menu_title("sim"); marble_menu(s, NULL, sim_items, n, NULL); sim_glass(); if (sim.t) lv_timer_delete(sim.t); memset(&sim, 0, sizeof sim); sim.scr = s; sim.last = sim.tossed = lv_tick_get(); lv_obj_add_event_cb(s, sim_gone, LV_EVENT_DELETE, NULL);
    lv_obj_t *t = text(s, menu_title("sim"), &lv_font_montserrat_18, 160); lv_obj_update_layout(t); lv_obj_align(t, LV_ALIGN_CENTER, 0, (int)(STY_SIM_TITLE_Y * LCD_R));
    static const float at[2] = STY_SIM_RESET; act_sign(s, MENU_SIM_RESET, SIGN_AGAIN, sim_reset, LCD_R * (1 + at[0]), LCD_R * (1 + at[1]) - 6, .8f);
    sim.dots = sim_band(s, STY_SIM_X - .3f, STY_SIM_X + .3f, STY_SIM_DOTS_Y - .02f, STY_SIM_DOTS_Y + .02f, sim_dots); sim.names = sim_band(s, -.72f, at[0] - .19f, STY_SIM_NAME_Y - .1f, (STY_SIM_NAME_Y + STY_SIM_Y) / 2 + .01f, sim_names);
    lv_obj_set_ext_click_area(sim.dots, (int)(STY_SIM_DOTS_TOUCH * LCD_R)); lv_obj_t *const by[2] = { sim.names, sim.dots }; static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 2; k++) { lv_obj_add_flag(by[k], LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(by[k], sim_turn, when[i], NULL); }
    sim.slide = slider_make(s, (int)lrintf(LCD_R * (1 + STY_SIM_X)), (int)lrintf(LCD_R * (1 + STY_SIM_Y)), (int)(STY_SIM_LEN * LCD_R), &(slider){ .get = sim_get, .set = sim_set, .ink = LIGHT, .reach = STY_SIM_REACH });
    sim.t = lv_timer_create(sim_tick, 16, NULL); show(s);
}
/* ---------------- the clock ----------------
   Two pages. Clock: the time and the date, the time zone and summer time, as shared/styles.js clock_page. Set by hand: a row each for the year, the month, the day, the hour and the minute, as Brightness has them; what is turned to is the time at once.
   The first setup shows the first one, and the second only where there is no Wi-Fi to say what time it is. */
enum { CK_YEAR, CK_MONTH, CK_DAY, CK_HOUR, CK_MINUTE, CK_N };
static struct { lv_obj_t *s, *wheel[CK_N], *summer, *full, *half, *colon, *date, *autom, *gmt, *zone; lv_timer_t *t, *moves; void (*next)(void); uint32_t since; float autos, halves, swell, zone_w, from[CK_N], by[CK_N], roll[CK_N]; } ck;   /* half: AM or PM, beside the hour, where the hours go to 12. moves: what a switch changes is on its way: autos, how far the time is one that comes by itself; halves, how far AM or PM is there; swell, from 1 down; zone_w: how wide the number beside GMT is; roll: the same for a wheel that goes by so many on, from where it stood */
static bool ck_zoned(void) { return ck.colon; }              /* the page with the two wheels and the switches */
static void ck_half(int hour) { if (!ck.half) return; const char *const w = !clock_half() ? ck_zoned() ? NULL : "" : hour < 12 ? "AM" : "PM"; if (w && strcmp(w, lv_label_get_text(ck.half))) lv_label_set_text(ck.half, w); }
static void ck_half_at(lv_obj_t *s, const lv_font_t *f, int x, int y) { lv_obj_t *const l = ck.half = lv_label_create(s); lv_label_set_text(l, ""); lv_obj_set_style_text_font(l, f, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, x, y - LCD_R); }
static int month_days(int mon, int year) { static const uint8_t d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; const int y = year + 1900; return d[mon] + (mon == 1 && y % 4 == 0 && (y % 100 || y % 400 == 0)); }
static int ck_of(int k, const struct tm *t) { return k == CK_YEAR ? LV_CLAMP(0, t->tm_year + 1900 - clock_first(), CLOCK_LAST - clock_first()) : k == CK_MONTH ? t->tm_mon : k == CK_DAY ? t->tm_mday - 1 : k == CK_HOUR ? t->tm_hour : t->tm_min; }
static void ck_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int k = (int)(intptr_t)ctx; if (k == CK_MONTH) snprintf(b, n, "%s", LT(MENU_MONTHS[i])); else if (k == CK_HOUR) clock_hour(b, n, i); else snprintf(b, n, "%02d", k == CK_YEAR ? clock_first() + i : k == CK_DAY ? i + 1 : i); }
static void ck_turned(void *ctx, int i, bool done) {
    const int k = (int)(intptr_t)ctx; struct tm t; clock_now(&t); if (k == CK_HOUR) ck_half(i); if (ck_of(k, &t) == i && !done) return;
    if (k == CK_YEAR) t.tm_year = clock_first() + i - 1900; else if (k == CK_MONTH) t.tm_mon = i; else if (k == CK_DAY) t.tm_mday = i + 1; else if (k == CK_HOUR) t.tm_hour = i; else t.tm_min = i;
    const int most = month_days(t.tm_mon, t.tm_year); if (t.tm_mday > most) { t.tm_mday = most; if (ck.wheel[CK_DAY]) carousel_set(ck.wheel[CK_DAY], most - 1); } if (!done) return;
    clock_set(&t);
}
static void ck_date_shows(void);
static float ck_short(int hour) { const int h = (hour + 24) % 12; return h > 0 && h < 10; }
static void zn_item(void *ctx, int i, char *b, size_t n, const lv_image_dsc_t **pic) { const int m = clock_zones[i], a = abs(m); if (!m) strlcpy(b, "0", n); else if (a % 60) snprintf(b, n, "%c%d:%02d", m < 0 ? '-' : '+', a / 60, a % 60); else snprintf(b, n, "%c%d", m < 0 ? '-' : '+', a / 60); }
static int zn_wide(void) { char t[12]; zn_item(NULL, clock_zone(), t, sizeof t, NULL); return text_w(t, &lv_font_montserrat_28); }
/* Where everything in the row of the time stands on the page with the switches, and how big it is, on the way too: the time with AM or PM, and GMT with its number, are two groups with the same room at the left, between them and at the right */
static void ck_put(void) {
    if (!ck_zoned()) return; const float a = ease_soft(ck.autos), h = ease_soft(ck.halves), big = 1 + (STY_CLOCK_TIME_PX / (float)STY_CLOCK_WHEEL_PX - 1) * a, more = 1 + STY_CHANGE_SWELL * sinf(3.14159f * ck.swell), step = STY_CLOCK_PAIR_STEP * LCD_R, two = STY_CLOCK_DIGIT * STY_CLOCK_WHEEL_PX * big;   /* two: half of two digits */
    const float on = carousel_pos(ck.wheel[CK_HOUR]), low = floorf(on), near_by = !clock_half() ? 0 : a * .5f * two * mixf(ck_short((int)low), ck_short((int)low + 1), on - low);   /* an hour of one digit stands at the colon, where nothing stands over and under it */
    const float half = h * (STY_CLOCK_HALF_GAP * LCD_R + text_w("PM", STY_CLOCK_HALF_FONT)), time = 2 * two + step + half - 2 * near_by, gap = STY_CLOCK_ZONE_GAP * LCD_R, word = lv_obj_get_width(ck.gmt), room = (2 * STY_CLOCK_SIDE * LCD_R - time - word - gap - ck.zone_w) / 3, left = LCD_R * (1 - STY_CLOCK_SIDE) + room;
    const float hour = left + two - 2 * near_by, minute = hour + step, zone = left + time + room;
    for (int k = CK_HOUR; k < CK_N; k++) { lv_obj_set_x(ck.wheel[k], (int)lrintf(k == CK_HOUR ? hour + near_by : minute) - lv_obj_get_width(ck.wheel[k]) / 2); carousel_look(ck.wheel[k], big * more, 1 - a); }
    lv_obj_set_x(ck.colon, (int)lrintf((hour + minute) / 2 - lv_obj_get_width(ck.colon) / 2.0f)); grown(ck.half, h); lv_obj_set_x(ck.half, (int)lrintf(minute + two + STY_CLOCK_HALF_GAP * LCD_R));
    lv_obj_set_x(ck.gmt, (int)lrintf(zone)); lv_obj_set_x(ck.zone, (int)lrintf(zone + word + gap + ck.zone_w / 2) - lv_obj_get_width(ck.zone) / 2); if (ck.date) lv_obj_set_style_text_color(ck.date, lv_color_mix(SOFT, LIGHT, (uint8_t)lrintf(255 * a)), 0);
}
static void ck_to(float *v, float goal, float by, bool *on) { if (*v == goal) return; *v = *v < goal ? LV_MIN(goal, *v + by) : LV_MAX(goal, *v - by); *on = true; }
static void ck_moves(lv_timer_t *q) {
    const float by = lv_tick_elaps(ck.since) / (float)STY_CHANGE_MS; ck.since = lv_tick_get(); bool on = false; ck_to(&ck.autos, clock_auto(), by, &on); ck_to(&ck.halves, clock_half(), by, &on); ck_to(&ck.swell, 0, by, &on); if (ck.gmt) ck_to(&ck.zone_w, zn_wide(), by * 40, &on);
    for (int k = 0; k < CK_N; k++) if (ck.wheel[k] && ck.roll[k] > 0) { ck_to(&ck.roll[k], 0, by, &on); if (carousel_turns(ck.wheel[k])) ck.roll[k] = 0; else carousel_go(ck.wheel[k], ck.from[k] + ck.by[k] * (1 - ease_soft(ck.roll[k]))); }
    ck_put(); if (!on) { lv_timer_delete(ck.moves); ck.moves = NULL; }
}
static void ck_change(void) { if (ck.moves) return; ck.since = lv_tick_get(); ck.moves = lv_timer_create(ck_moves, 16, NULL); }
static void ck_rolls(int k, int to) {                       /* a wheel goes on to another number the short way round, so that one sees it change */
    lv_obj_t *const o = ck.wheel[k]; const int n = carousel_n(o), was = carousel_at(o); int by = to - was; if (carousel_loops(o) && abs(by) > n / 2) by += by < 0 ? n : -n; if (ck.roll[k] > 0 && lrintf(ck.from[k] + ck.by[k]) == was + by) return;
    if (lv_obj_get_screen(o) != lv_screen_active()) { carousel_set(o, to); return; } ck.from[k] = carousel_pos(o); ck.by[k] = was + by - ck.from[k]; ck.roll[k] = 1; ck_change();
}
static void ck_shows(void) {                                /* the rows that are not being turned show what time it is */
    struct tm t; clock_now(&t); ck_date_shows();
    for (int k = 0; k < CK_N; k++) if (ck.wheel[k] && carousel_turns(ck.wheel[k])) return; ck_half(t.tm_hour); for (int k = 0; k < CK_N; k++) if (ck.wheel[k] && ck.roll[k] <= 0 && carousel_at(ck.wheel[k]) != ck_of(k, &t)) ck_rolls(k, ck_of(k, &t));
}
static void ck_tick(lv_timer_t *q) { ck_shows(); }           /* it goes on while the page is open */
static void ck_gone(lv_event_t *e) { if (lv_event_get_target(e) != ck.s) return; lv_timer_delete(ck.t); if (ck.moves) lv_timer_delete(ck.moves); memset(&ck, 0, sizeof ck); }
static void ck_starts(lv_obj_t *s, void (*next)(void)) { if (ck.t) lv_timer_delete(ck.t); if (ck.moves) lv_timer_delete(ck.moves); memset(&ck, 0, sizeof ck); ck.s = s; ck.next = next; ck.t = lv_timer_create(ck_tick, 1000, NULL); lv_obj_add_event_cb(s, ck_gone, LV_EVENT_DELETE, NULL); }
static void ck_next(lv_event_t *e) { void (*f)(void) = ck.next; clock_taken(); if (f) f(); }   /* what was turned is set already. To take the hour that stood there for one set by hand made a wrong time zone of it once the Wi-Fi knew the right one */
static void clock_zone_page(void (*next)(void)); static void (*clock_setup)(void);   /* where the first setup goes on after Date & Time, while the date is set; NULL in Settings */
static void clock_date_left(lv_event_t *e) { clock_zone_page(clock_setup); }   /* back to the page it was opened from, with its Next */
static void clock_rows(void (*next)(void), lv_event_cb_t back, const char *word, void (*top)(lv_obj_t *s), int rows) {   /* by hand. next: the setup or a screen that asked goes on there, with word on its circle; back: and it has a way back; top: what stands in the title's place; rows: all five, or the three of the date */
    lv_obj_t *s = new_screen(); if (top) top(s); else menu_heading(s, rows < CK_N ? MENU_CLOCK_DATE : menu_title("clock")); ck_starts(s, next); struct tm t; clock_now(&t);
    const int n[CK_N] = { CLOCK_LAST - clock_first() + 1, 12, 31, 24, 60 };
    if (rows < CK_N) { static const float x[3] = STY_CLOCK_DATE_X, w[3] = STY_CLOCK_DATE_WIDE; static const int of[3] = { CK_DAY, CK_MONTH, CK_YEAR };   /* the date alone: day, month and year side by side, each a wheel that turns up and down, as the time's */
        for (int i = 0; i < 3; i++) { const int k = of[i]; ck.wheel[k] = carousel_make(s, LCD_R + (int)lrintf(x[i] * LCD_R), LCD_R + (int)lrintf(STY_CLOCK_DATE_Y * LCD_R), &(carousel){ .n = n[k], .up = true, .wide = (int)lrintf(w[i] * LCD_R), .px = STY_CLOCK_WHEEL_PX, .loop = k != CK_YEAR, .runs = true, .item = ck_item, .turned = ck_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, ck_of(k, &t)); }
    } else for (int k = 0; k < rows; k++) ck.wheel[k] = wheel_at(s, LCD_R + STY_ROWS_FIVE_Y + STY_ROWS_FIVE_STEP * (k + (CK_N - rows) / 2), LT(MENU_CLOCK_WORDS[k]), NULL, &(carousel){ .n = n[k], .loop = k != CK_YEAR, .runs = true, .item = ck_item, .turned = ck_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, ck_of(k, &t));
    if (rows == CK_N) { ck_half_at(s, &lv_font_montserrat_18, SV_X + (int)lrintf(STY_CLOCK_HALF_X * LCD_R), LCD_R + STY_ROWS_FIVE_Y + STY_ROWS_FIVE_STEP * CK_HOUR); ck_half(t.tm_hour); }
    if (next) low_next(s, word, ck_next, back); else add_back(s, clock_date_left);
    show(s);
}
static void clock_page(void (*next)(void), lv_event_cb_t back, const char *word, void (*top)(lv_obj_t *s)) { clock_rows(next, back, word, top, CK_N); }
static void clock_date(lv_event_t *e) { clock_setup = ck.next; clock_rows(NULL, NULL, NULL, NULL, CK_HOUR); }   /* from Date & Time: the three rows of the date */
static void zn_turned(void *ctx, int i, bool done) { if (done) clock_zone_to(i); ck_shows(); if (done) ck_change(); }
static void summer_flip(lv_event_t *e) { click_play(); clock_summer_to(!clock_summer()); sign_again(ck.summer, set_caps != 0); ck_shows(); }
/* By hand: the wheels can be turned, and a tap on the date, which then has a line under it, opens its own page */
static void ck_hands(void) {
    const bool by = !clock_auto(); lv_obj_t *const o[3] = { ck.wheel[CK_HOUR], ck.wheel[CK_MINUTE], ck.date }; for (int i = 0; i < 3; i++) (by ? lv_obj_add_flag : lv_obj_remove_flag)(o[i], LV_OBJ_FLAG_CLICKABLE); lv_obj_set_style_text_decor(ck.date, by ? LV_TEXT_DECOR_UNDERLINE : LV_TEXT_DECOR_NONE, 0);
}
static void auto_flip(lv_event_t *e) { click_play(); clock_auto_to(!clock_auto()); if (clock_auto() && net_connected() && !newer_busy()) newer_start(NEWER_LOOK); sign_again(ck.autom, set_caps != 0); ck_hands(); ck_change(); ck_shows(); }   /* on, and on a Wi-Fi, it asks at once, and the answer brings the time */
static bool full_on(void) { return !clock_half(); }
static void full_flip(lv_event_t *e) { click_play(); clock_half_to(!clock_half()); sign_again(ck.full, set_caps != 0); if (!clock_half()) ck.swell = 1; carousel_set(ck.wheel[CK_HOUR], carousel_at(ck.wheel[CK_HOUR])); ck_half(carousel_at(ck.wheel[CK_HOUR])); ck_change(); ck_shows(); }   /* its numbers drawn anew at once: 16 is 4 now */
static lv_obj_t *ck_switch(lv_obj_t *s, const char *word, bool (*on)(void), int x, int y, bool beside, int *wide) {   /* a switch of this page with its words: under it, its middle at x; or before it on one row, which begins at x. wide: how wide that row is, also for one that is not made (s NULL) */
    const int sw = (int)lrintf(STY_CLOCK_SWITCH * LCD_R), gap = 10, lw = (int)text_w(word, &lv_font_montserrat_16); if (wide) *wide = lw + gap + sw; if (!s) return NULL;
    if (!beside) { const sign_what w = { .label = word, .caps = set_caps != 0, .on = on, .room = 116 }; return sign_make(s, &w, x, y, LIGHT, NAVY); }
    lv_obj_t *const l = lv_label_create(s); lv_label_set_text(l, word); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_update_layout(l); lv_obj_set_pos(l, x, y - lv_obj_get_height(l) / 2);
    const sign_what w = { .label = "", .on = on }; return sign_make(s, &w, x + lw + gap + sw / 2, y, LIGHT, NAVY);
}
static void ck_date_shows(void) { if (!ck.date) return; struct tm t; clock_now(&t); char b[24]; day_says(b, sizeof b, &t); if (strcmp(b, lv_label_get_text(ck.date))) lv_label_set_text(ck.date, b); }
static void clock_zone_page(void (*next)(void)) {           /* one page for Settings and for the first setup, which goes on at next and has no way back. From the top: Set Automatically; the date; the time and the zone in one row, each wheel turning up and down: the hour and the minute side by side, a colon between them; with Set Automatically on they are larger and nothing of them can be turned; GMT and its number beside them, always by hand; under it 24-hour and summer time. Nothing is left for the foot, where the next step has its circle */
    lv_obj_t *s = new_screen(); menu_heading(s, menu_title("clock")); ck_starts(s, next); struct tm t; clock_now(&t); static const float row[4] = STY_CLOCK_ROWS, pair[2] = STY_CLOCK_PAIR_X; ck.autos = clock_auto(); ck.halves = clock_half();
    const int ay = LCD_R + (int)lrintf(row[0] * LCD_R), py = LCD_R + (int)lrintf(row[1] * LCD_R), y0 = LCD_R + (int)lrintf(row[2] * LCD_R), dy = LCD_R + (int)lrintf(row[3] * LCD_R), wide = (int)lrintf(STY_CLOCK_WHEEL_WIDE * LCD_R);
    int aw; ck_switch(NULL, MENU_CLOCK_AUTO, NULL, 0, 0, true, &aw); ck.autom = ck_switch(s, MENU_CLOCK_AUTO, clock_auto, LCD_R - aw / 2, ay, true, NULL); const float out = next ? STY_CLOCK_PAIR_OUT * LCD_R : 0; ck.full = ck_switch(s, MENU_CLOCK_FULL, full_on, LCD_R + (int)lrintf(pair[0] * LCD_R - out), py, false, NULL); ck.summer = ck_switch(s, MENU_CLOCK_SUMMER, clock_summer, LCD_R + (int)lrintf(pair[1] * LCD_R + out), py, false, NULL);   /* out: further apart where a circle rests between their names */
    lv_obj_add_event_cb(ck.autom, auto_flip, LV_EVENT_CLICKED, NULL); lv_obj_add_event_cb(ck.full, full_flip, LV_EVENT_CLICKED, NULL); lv_obj_add_event_cb(ck.summer, summer_flip, LV_EVENT_CLICKED, NULL);
    for (int k = CK_HOUR; k < CK_N; k++) ck.wheel[k] = carousel_make(s, LCD_R, y0, &(carousel){ .n = k == CK_HOUR ? 24 : 60, .up = true, .wide = wide, .px = STY_CLOCK_WHEEL_PX, .loop = true, .runs = true, .item = ck_item, .turned = ck_turned, .ctx = (void *)(intptr_t)k, .ink = LIGHT }, ck_of(k, &t));   /* runs: each rolls on when let go, to get far fast */
    lv_obj_t *const c = ck.colon = lv_label_create(s); lv_label_set_text(c, ":"); lv_obj_set_style_text_font(c, STY_CLOCK_TIME_FONT, 0); lv_obj_set_style_text_color(c, LIGHT, 0); lv_obj_align(c, LV_ALIGN_LEFT_MID, 0, y0 - LCD_R - 2); ck_half_at(s, STY_CLOCK_HALF_FONT, 0, y0); lv_label_set_text(ck.half, t.tm_hour < 12 ? "AM" : "PM");
    ck.zone = carousel_make(s, LCD_R, y0, &(carousel){ .n = clock_zones_n, .up = true, .wide = wide, .px = STY_CLOCK_WHEEL_PX, .runs = true, .item = zn_item, .turned = zn_turned, .ink = LIGHT }, clock_zone());   /* the zone is set by hand always: nothing asks a server where the device is */
    lv_obj_t *const g = ck.gmt = lv_label_create(s); lv_label_set_text(g, MENU_CLOCK_GMT); lv_obj_set_style_text_font(g, STY_CLOCK_WORDS_FONT, 0); lv_obj_set_style_text_color(g, LIGHT, 0); lv_obj_align(g, LV_ALIGN_LEFT_MID, 0, y0 - LCD_R); ck.zone_w = zn_wide();
    ck.date = lv_label_create(s); lv_label_set_text(ck.date, ""); lv_obj_set_style_text_font(ck.date, &lv_font_montserrat_18, 0); lv_obj_align(ck.date, LV_ALIGN_CENTER, 0, dy - LCD_R); lv_obj_set_ext_click_area(ck.date, 14); lv_obj_add_event_cb(ck.date, clock_date, LV_EVENT_CLICKED, NULL); ck_hands();
    if (next) { low_button(s, W_COMMON_NEXT, ck_next); no_back(s, "setup_clock"); } else { add_back(s, screen_general); show_here(s, screen_clock); }
    lv_obj_update_layout(s); ck_shows(); ck_put(); show(s);
}
static void clock_ask(void (*next)(void)) { clock_zone_page(next); }
static void screen_clock(lv_event_t *e) { clock_zone_page(NULL); }
static inline uint16_t mix32(uint16_t a, uint16_t b, uint32_t m) {   /* m: how much of b, 0 to 32 */
    const uint32_t p = (a | (uint32_t)a << 16) & 0x07E0F81F, q = (b | (uint32_t)b << 16) & 0x07E0F81F, r = (p + ((q - p) * m >> 5)) & 0x07E0F81F; return (uint16_t)(r | r >> 16);
}
typedef struct { const char *key, *label, *his; int8_t bit; bool fixed; } check_box; static const check_box parts_box[MENU_CHECKS_PARTS_N] = MENU_CHECKS_PARTS;
static void him_unclothe(void), him_off(void), hv_put(lv_obj_t *s);
/* A switch with its words beside it: shared/styles.js keep_page. How far it is over, 0 to 256, is kept with it */
static void flip_draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); switch_draw(lv_event_get_layer(e), a.x1 + STY_SIGNS_SWITCH_W * STY_KEEP_SWITCH * STY_GLASS / 2, (a.y1 + a.y2 + 1) / 2.0f, STY_KEEP_SWITCH, (intptr_t)lv_obj_get_user_data(o) / 256.0f, lv_event_get_user_data(e) ? lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * STY_CHECK_FIXED)) : LIGHT, NAVY, lv_obj_get_style_opa_recursive(o, 0));
}
static void flip_goes(void *o, int32_t v) { lv_obj_set_user_data(o, (void *)(intptr_t)v); lv_obj_set_style_text_opa(lv_obj_get_child(o, 0), (lv_opa_t)(255 * (STY_KEEP_OFF + (1 - STY_KEEP_OFF) * v / 256)), 0); lv_obj_invalidate(o); }
static void flip_to(lv_obj_t *o, bool on) { lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, flip_goes); lv_anim_set_values(&a, (int)(intptr_t)lv_obj_get_user_data(o), on ? 256 : 0); lv_anim_set_duration(&a, STY_KEEP_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out); lv_anim_start(&a); }
static void flip_shakes(void *o, int32_t v) { lv_obj_set_style_translate_x(o, (int32_t)lrintf(STY_KEEP_WIGGLE_PX * sinf(v / 1000.0f * 6 * (float)M_PI) * (1 - v / 1000.0f)), 0); }
static void flip_wiggle(lv_obj_t *o) { lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, flip_shakes); lv_anim_set_values(&a, 0, 1000); lv_anim_set_duration(&a, STY_KEEP_WIGGLE_MS); lv_anim_start(&a); }
static void flip_comes(void *o, int32_t v) { lv_obj_set_style_opa(o, (lv_opa_t)v, 0); lv_obj_set_style_translate_x(o, -(int32_t)lrintf(STY_KEEP_COME_PX * (1 - v / 255.0f)), 0); lv_obj_update_flag(o, LV_OBJ_FLAG_HIDDEN, !v); }
static void flip_shows(lv_obj_t *o, bool on) { const int now = lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) ? 0 : lv_obj_get_style_opa(o, 0); lv_obj_update_flag(o, LV_OBJ_FLAG_CLICKABLE, on); lv_anim_t a; lv_anim_init(&a); lv_anim_set_var(&a, o); lv_anim_set_exec_cb(&a, flip_comes); lv_anim_set_values(&a, now, on ? 255 : 0); lv_anim_set_duration(&a, STY_KEEP_COME_MS); lv_anim_set_path_cb(&a, lv_anim_path_ease_out); lv_anim_start(&a); }
static int flip_words(void) { return (int)lrintf(STY_SIGNS_SWITCH_W * STY_KEEP_SWITCH * STY_GLASS) + STY_KEEP_GAP; }   /* where they start */
static void flip_fits(lv_obj_t *o) { lv_obj_t *const l = lv_obj_get_child(o, 0); lv_obj_update_layout(l); lv_obj_set_height(o, LV_MAX(STY_KEEP_ROW, lv_obj_get_height(l) + 2)); }   /* as high as its words, which may take two lines and more */
static lv_obj_t *flip_row(lv_obj_t *p, int i, const char *label, bool on, lv_event_cb_t cb, int in) {   /* a switch with its words, a row of a page that scrolls; they take the tap too. i: which; 0 is always on and looks it: its track half way between the page's colors. in: so much further right than the others */
    const int words = flip_words(), room = STY_KEEP_W - in;
    lv_obj_t *o = lv_obj_create(p); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_OVERFLOW_VISIBLE); lv_obj_set_width(o, room); lv_obj_set_style_margin_left(o, in, 0);
    lv_obj_add_event_cb(o, flip_draw, LV_EVENT_DRAW_MAIN, (void *)(intptr_t)!i); lv_obj_add_event_cb(o, cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    lv_obj_t *l = lv_label_create(o); lv_obj_set_width(l, room - words); lv_label_set_text(l, LT(label)); lv_obj_set_style_text_font(l, STY_KEEP_FONT, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, words, 0); flip_fits(o); flip_goes(o, on ? 256 : 0); return o;
}
static int face_key(const char *key) { int k = 0; while (k < F_N && strcmp(FACE_KEY[k], key)) k++; return k; }
static void face_keep(void) { for (int i = 0; i < F_N; i++) setting_save_int(FACE_KEY[i], face_set[i]); }   /* all of them, so that what he didn't touch stays as it was then, whatever a new version starts with */
static void name_mid(lv_obj_t *s, const char *id, float y) { lv_obj_t *const t = menu_heading_at(s, menu_title(id), 0); lv_obj_align(t, LV_ALIGN_CENTER, 0, (int)lrintf(y)); }   /* a page's name with its middle at y */
static void no_eyes(lv_obj_t *s) { hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL); }
static void him_fits(void);
static void own_eyes(void) {                                /* what stands where his eyes would, on every page: with no avatar made they are Jonemo's, and so they are while the time isn't known */
    jspage_look e = { -1 }; if (!page_eyes || !page_av || !jspage_eyes(&e)) e.kind = -1; him_eyes(e.kind, e.rgb, e.size); struct tm t; clock_now(&t); him_clock(!page_clock || !clock_known() ? -1 : clock_half() ? (t.tm_hour + 11) % 12 + 1 : t.tm_hour, t.tm_min, !clock_half(), page_hands, page_size, page_eyes); him_again(); him_fits();
}
static bool part_is_on(const char *key) { const int k = face_key(key); return k < F_N && face_set[k]; }
static jspage_who saver_is(void) { return (jspage_who){ .who = saver_who(), .parts = av_parts, .clock = clock_way(), .seconds = set_secs ? clock_secs : 0, .glide = clock_glide, .on = part_is_on }; }
static lv_obj_t *round_ball(lv_obj_t *s, const char *word, float x, float y, float r_, lv_color_t bg, lv_color_t ink, lv_event_cb_t go) {   /* a circle that opens a page, on a page that lays itself out; x, y and r_ in parts of the glass */
    const int r = (int)lrintf(r_ * LCD_R); lv_obj_t *b = act_base(s, r, go, LV_EVENT_CLICKED, false); const arc_to to = { word, bg, ink }; dome_colours(b, &to); lv_obj_set_pos(b, (int)lrintf(LCD_R * (1 + x)) - r, (int)lrintf(LCD_R * (1 + y)) - r);
    lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, came_note, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL); lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, word); lv_obj_set_style_text_color(l, ink, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); round_words(l, r); lv_obj_center(l); return b;
}
static bool show_on(void); static void show_now(void);
#include "live_ui.inc"
#if SPEAKS
/* Developer > Sound > Speech: one page. On it stands what the last speaking took (hear.c) and what the last Speed check measured. Speak opens the same keyboard with its microphone, and nothing of
   what stands there is kept; Speed check measures with nobody speaking: ms for one second of the same sound and for three, by one core, by both, and by both while the page draws as it does when it
   listens. Both come back to this page, which then shows what they found */
static void screen_advanced(lv_event_t *e); static void screen_speech(lv_event_t *e); static EXT_RAM_BSS_ATTR char try_text[400];
static void try_leave(lv_event_t *e) { memzero(try_text, sizeof try_text); screen_speech(NULL); }
static void try_done(void) { try_leave(NULL); }
static void speech_speak(lv_event_t *e) { memzero(try_text, sizeof try_text); show(lv_obj_get_screen(type_page((keyboard){ .title = W_SPEECH_SPEECH, .hint = W_TYPING_TYPE_YOUR_TEXT, .text = try_text, .room = sizeof try_text, .plain = true, .word = W_SPEECH_DONE, .done = try_done }, try_leave))); }
static struct { lv_obj_t *s, *says; lv_timer_t *t; bool goes, draws; int at; } sc;
static int sc_wave(int16_t *o) { static int n; n++; for (int i = 0; i < STRING_POINTS; i++) o[i] = (int16_t)(6000 * sinf(i * .7f + n * .3f) * sinf(i * .101f)); return n; }
static void sc_gone(lv_event_t *e) { if (lv_event_get_target(e) != sc.s) return; if (sc.t) lv_timer_delete(sc.t); const bool went = sc.goes; memset(&sc, 0, sizeof sc); if (went) say_drops(); }
static void sc_tick(lv_timer_t *t) {
    if (!sc.goes) { if (newer_online()) newer_stop(); ui_spare(); if (!hear_check()) { screen_note(MOOD_CARE, menu_title("speech"), W_COMMON_NOT_ENOUGH_MEMORY, screen_speech); return; } sc.goes = true; sc.at = -1; }   /* the page shows first: the measuring leaves the drawing little time */
    hear_check_ms c; const int at = hear_checked(&c); lv_display_trigger_activity(NULL); if (at == HEAR_CHECKS - 1 && !sc.draws) { sc.draws = true; live_wave(sc.s, LIGHT, sc_wave, STY_TYPING_HEAR_WAVE_W, .45f, STY_TYPING_HEAR_WAVE_H); lv_timer_set_period(lw.t, 60); }
    if (at >= HEAR_CHECKS) { screen_speech(NULL); return; } if (at != sc.at) { sc.at = at; char b[80]; const int m = snprintf(b, sizeof b, "%s\n", W_SPEECH_CHECK_GOES); snprintf(b + m, sizeof b - m, W_SPEECH_CHECK_STEP, at + 1, HEAR_CHECKS); lv_label_set_text(sc.says, b); }
}
static void screen_speech_check(lv_event_t *e) {
    if (!speech_there()) { screen_note(MOOD_CARE, menu_title("speech"), W_SPEECH_NOT_THERE, screen_speech); return; }
    lv_obj_t *const s = new_screen(), *const c = body_with(s, STY_DOME_TOP - 6, MOOD_GOOD); headline(c, W_SPEECH_CHECK, &lv_font_montserrat_28, 240); memset(&sc, 0, sizeof sc); sc.says = text(c, W_SPEECH_CHECK_GOES, &lv_font_montserrat_18, 240); sc.s = s; sc.t = lv_timer_create(sc_tick, 300, NULL); lv_obj_add_event_cb(s, sc_gone, LV_EVENT_DELETE, NULL); keep_awake = true; add_back(s, screen_speech); show(s);
}
static void screen_speech(lv_event_t *e) {
    static const menu_do does[] = { { "speak", speech_speak, 0 }, { "speech_check", screen_speech_check, 0 } }; static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from("speech", does, MENU_N(does), it, MM_MAX - 1); it[n++] = menu_back(screen_set_sound);
    static char say[300]; const hear_times t = hear_measured(); hear_check_ms c; const bool checked = hear_checked(&c) >= HEAR_CHECKS && c.ms[0][0]; int m = 0; say[0] = 0;
    if (t.looks) { m += snprintf(say + m, sizeof say - m, W_SPEECH_TIME_LOOK, t.look_ms / 1000, t.look_ms / 100 % 10, t.most_ms / 1000, t.most_ms / 100 % 10); m += snprintf(say + m, sizeof say - m, "\n"); m += snprintf(say + m, sizeof say - m, W_SPEECH_TIME_BEHIND, t.behind_ms / 1000, t.behind_ms / 100 % 10, t.behind_most_ms / 1000, t.behind_most_ms / 100 % 10); m += snprintf(say + m, sizeof say - m, "\n");
        m += snprintf(say + m, sizeof say - m, W_SPEECH_TIME_PARTS, t.sound, t.model, t.words, t.frame_ms); m += snprintf(say + m, sizeof say - m, "\n"); m += snprintf(say + m, sizeof say - m, W_SPEECH_TIME_HELPED, t.helped, t.fast, t.inside_kb); m += snprintf(say + m, sizeof say - m, "\n"); m += snprintf(say + m, sizeof say - m, W_SPEECH_TIME_NEAR, t.near_kb / 1024, t.near_kb * 10 / 1024 % 10, t.flash_mb_s); }
    if (checked) { m += snprintf(say + m, sizeof say - m, "%s", m ? "\n" : ""); m += snprintf(say + m, sizeof say - m, W_SPEECH_CHECK_ONE, c.ms[0][0], c.ms[0][1]); m += snprintf(say + m, sizeof say - m, "\n"); m += snprintf(say + m, sizeof say - m, W_SPEECH_CHECK_BOTH, c.ms[1][0], c.ms[1][1]); m += snprintf(say + m, sizeof say - m, "\n"); m += snprintf(say + m, sizeof say - m, W_SPEECH_CHECK_DRAWS, c.ms[2][0], c.ms[2][1], c.lines); }
    if (!m) snprintf(say, sizeof say, "%s", W_SPEECH_TIME_NONE);
    lv_obj_t *s = new_screen(); page_is(s, screen_speech); foot_next = m ? &lv_font_montserrat_14 : NULL; marble_menu(s, menu_title("speech"), it, n, say); show(s);
}
#endif
#if CONFIG_PUCK_DEV_UPDATE
/* Where the time of the last update went: waiting for the line, clearing the flash, writing it (newer.c) */
static void screen_load_times(lv_event_t *e) {
    static const char *const KEY[NEWER_TIMES] = { "upd_ms_f", "upd_ms_c", "upd_ms_w" }; const char *const SAY[NEWER_TIMES] = { W_UPDATE_TIME_FETCHED, W_UPDATE_TIME_CLEARED, W_UPDATE_TIME_WRITTEN }; const int kb = setting_int("upd_kb", 0); char b[200] = ""; int n = 0;
    for (int k = 0; k < NEWER_TIMES && kb; k++) { const int ms = setting_int(KEY[k], 0); n += snprintf(b + n, sizeof b - n, SAY[k], ms / 1000, ms / 100 % 10); n += snprintf(b + n, sizeof b - n, "\n"); if (!k) n += snprintf(b + n, sizeof b - n, MENU_UPD_SPEED_KB, (int)((int64_t)kb * 1000 / LV_MAX(ms, 1))), n += snprintf(b + n, sizeof b - n, "\n"); }
    screen_note(MOOD_GOOD, W_UPDATE_LAST, kb ? b : W_UPDATE_TIME_NONE, screen_testing);
}
#endif
static bool bar_there(void) { return bar_on; }
static bool bar_is_solid(void) { return !set_bar; }
static bool bar_fades_on(void) { return set_bar_fades; }
static void bar_over(lv_obj_t *s) { if (arc.scr == s && arc.bar && set_bar) lv_obj_move_foreground(arc.bar); }   /* a see-through one lies over the circles */
static void bar_is(const char *key, int v) { setting_save_int(key, v); bar_reads(); hb.t = 0; hb.goes = !bar_on; hb.much = bar_on ? 0 : 1; bar_over(mm_scr); }   /* it comes in anew, or goes before one's eyes */
static void bar_on_flip(lv_event_t *e) { bar_is("bar_on", !bar_on); mm_again(); }
static void bar_look_flip(lv_event_t *e) { bar_is("bar_look", !set_bar); mm_again(); }
static void bar_fades_flip(lv_event_t *e) { set_bar_fades = !set_bar_fades; setting_save_int("bar_fades", set_bar_fades); hb.t = hb.much = 0; mm_again(); }
static void keys_move_flip(lv_event_t *e) { setting_save_int("keys_move", !keys_move_on()); mm_again(); }
static void menu_page(const char *key, const menu_do *does, int nd, void (*self)(lv_event_t *), void (*back)(lv_event_t *)) {
    static EXT_RAM_BSS_ATTR menu_item it[MM_MAX]; int n = menu_from(key, does, nd, it, MM_MAX - 1); it[n++] = menu_back(back); lv_obj_t *const s = new_screen(); page_is(s, self); marble_menu(s, menu_title(key), it, n, NULL); show(s);
}
static void screen_testing(lv_event_t *e) {
    static const menu_do does[] = {
#if ROOMY
        { "recorder", screen_recorder, 0 },
#endif
#if CONFIG_PUCK_DEV_UPDATE
        { "load_times", screen_load_times, 0 },
#endif
        { "swap", screen_swaps, 0 }, { "line", screen_line, 0 }, { "simulator", screen_sim, 0 }, { "sound", screen_set_sound, 0 }, { "game", screen_game, 0 }, { "ipod", screen_wheel, 0 }, { "sing", screen_sing, 0 } };
    menu_page("testing", does, MENU_N(does), screen_testing, screen_general);
}
static bool tests_shown(void) { return MENU_TESTING && setting_int("show_tests", SET_DEF_SHOW_TESTS); }
static void screen_advanced(lv_event_t *e);
static void upd_free_goes(void) { setting_save_int("upd_no_pin", 1); screen_advanced(NULL); }
static void upd_free_flip(lv_event_t *e) { if (!upd_free_on()) { pin_act(NULL, upd_free_goes, screen_advanced); return; } setting_save_int("upd_no_pin", 0); mm_again(); }   /* on only with the PIN, off at once */
static void tests_flip(lv_event_t *e) { setting_save_int("show_tests", !tests_shown()); mm_again(); }
#if SET_TESTING
static bool crash_on(void) { return setting_int("crash_send", SET_DEF_CRASH_SEND); }
static void crash_flip(lv_event_t *e) { setting_save_int("crash_send", !crash_on()); if (!crash_on()) crash_went(); }   /* off: what waited stays here */
#endif
static void screen_advanced(lv_event_t *e) {
    const menu_do does[] = { { "bar_on", bar_on_flip, 0, bar_there }, { "bar_look", bar_look_flip, 0, bar_is_solid }, { "bar_fades", bar_fades_flip, 0, bar_fades_on }, { "letters", letters_flip, 0, letters_on }, { "keys_move", keys_move_flip, 0, keys_move_on }, 
        { "fps", fps_toggle, 0, fps_on },
#if SET_TESTING
        { "crash_send", MENU_TESTING ? crash_flip : NULL, 0, crash_on },
#endif
        { "upd_no_pin", MENU_TESTING && pn.on && !pn.unread ? upd_free_flip : NULL, 0, upd_free_on },
        { "show_tests", MENU_TESTING ? tests_flip : NULL, 0, tests_shown } }; menu_page("advanced", does, MENU_N(does), screen_advanced, screen_general);
}
/* ---------------- Settings > Security > Reset, and a wallet's own Delete ----------------
   Switches for what goes, and one button; then a page that says what that means, with two circles that bounce about, each to be held; then a countdown that can be called off. Nothing is erased
   before it is over, so a power cut until then changes nothing. Words and rows: shared/menu.js reset, numbers: shared/styles.js erase. The web app's is js/circle-reset.js.
   The kept seed is overwritten with the whole of the settings' memory. An SD card moves its blocks about inside, so an old copy may still sit in its chips: for full certainty, keep the card safe or destroy it. */
static void forget_keys(void) {
    seen_aside();
    memzero(&master, sizeof master); memzero(&edm, sizeof edm);
    have_seed = false; fingerprint = 0; seed_once = false; him_tell(NULL, 0);   /* no news of a wallet that is gone */
    memzero(seed_words, sizeof seed_words); memzero(seed_pass, sizeof seed_pass);
    drop_text(&pending_text); seed_forget();
}
static void restart_clean(void) { forget_keys(); for (int k = 0; k < SEEDS; k++) { drop_text(&wal[k].words); drop_text(&wal[k].pass); } esp_restart(); }   /* nothing of a wallet is left in the memory for the next start */
static bool wal_forget(void) {                               /* the open wallet goes, and the next one that is here opens. false: a kept one is still in the flash */
    const int k = wal_at; if (wal[k].kept && !kept_wipe(k)) return false; drop_text(&wal[k].words); drop_text(&wal[k].pass); wal[k].on = wal[k].kept = false; wal_named(k, ""); copy_lacks_set(k, false); forget_keys(); amounts_forget();
    for (int i = 1; i <= SEEDS; i++) { const int n = (k + i) % SEEDS; if (wal[n].on && wal_open(n)) break; } if (pn.on && !have_seed && wal_count()) pn.locked = true; keys_away(); return true;
}
#if !ROOMY
static const char *rec_too(void) { return ""; }
#endif
enum { RS_MEMORY = 1, RS_CARD = 2, RS_SEED = 4 };           /* the switches, in the order of their rows; the last is a wallet's Delete */
static struct { int what, had, shown; float seen[2], dim, left; bool pin, card, copy, counts, pressed, over; lv_obj_t *s, *row[2], *btn, *c, *in, *lose; lv_timer_t *t; uint32_t last; } rs;   /* seen: how far each switch has slid; dim: how much of the button is lit; copy: the card has a backup of a seed; pin: it was opened by Forgot PIN, and leads back there, had: with what was asked before it, or the way back from there would lead here again; pressed: a press that began in the countdown, the only kind that calls it off */
static void rs_gone(lv_event_t *e) { if (lv_event_get_target(e) != rs.s) return; if (rs.t) lv_timer_delete(rs.t); rs.t = NULL; rs.s = NULL; }
static void rs_page(lv_obj_t *s, lv_timer_cb_t tick) { if (rs.t) lv_timer_delete(rs.t); rs.s = s; rs.last = lv_tick_get(); rs.t = lv_timer_create(tick, 16, NULL); lv_obj_add_event_cb(s, rs_gone, LV_EVENT_DELETE, NULL); }
static float rs_dt(void) { const float dt = LV_MIN(.05f, lv_tick_elaps(rs.last) / 1000.0f); rs.last = lv_tick_get(); return dt; }
static bool rs_none(int i) { return i && !rs.card; }        /* that row has nothing to erase: no card is in */
static void rs_row_draw(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); const int i = (int)(intptr_t)lv_event_get_user_data(e); lv_area_t a; lv_obj_get_coords(o, &a);
    switch_draw(lv_event_get_layer(e), LCD_R * (1 + STY_ERASE_ROWS_X1), (a.y1 + a.y2 + 1) / 2.0f, STY_ERASE_ROWS_SWITCH, rs.seen[i], LIGHT, NAVY, rs_none(i) ? (lv_opa_t)(255 * STY_ERASE_ROWS_OFF) : LV_OPA_COVER);
}
static void rs_rows(void) {                                 /* the card may have come or gone */
    const char *const word[2] = { MENU_RESET_MEMORY_LABEL, MENU_RESET_CARD_LABEL };
    for (int i = 0; i < 2; i++) if (rs.row[i]) { lv_obj_t *l = lv_obj_get_child(rs.row[i], 0); const char *const t = rs_none(i) ? MENU_RESET_CARD_NONE : word[i]; lv_label_set_text(l, t); lv_obj_set_style_text_font(l, row_font(t, STY_ERASE_ROWS_FONT, (STY_ERASE_ROWS_X1 - STY_ERASE_ROWS_X0) * LCD_R - 50), 0); lv_obj_set_style_text_opa(l, rs_none(i) ? (lv_opa_t)(255 * STY_ERASE_ROWS_OFF) : LV_OPA_COVER, 0); if (rs_none(i)) { rs.what &= ~RS_CARD; rs.seen[i] = 0; } lv_obj_invalidate(rs.row[i]); }
}
static void rs_flip(lv_event_t *e) {
    const int i = (int)(intptr_t)lv_event_get_user_data(e); if (i) { const bool had = rs.card; rs.card = sd_check(); if (had != rs.card) { rs_rows(); return; } if (!rs.card) return; } rs.what ^= 1 << i; click_play();
}
static float nearer_to(float a, float b, float by) { return fabsf(b - a) < .005f ? b : a + (b - a) * LV_MIN(1.0f, by); }
static lv_color_t round_light(float on) { const float k = STY_ERASE_BUTTON_OFF + (1 - STY_ERASE_BUTTON_OFF) * on; return lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * k)); }   /* of a round button: gray at 0, where there is nothing for it to do */
static void rs_dim(void) { lv_obj_set_style_bg_color(rs.btn, round_light(rs.dim), 0); }
static void rs_slides(lv_timer_t *t) {
    const float dt = rs_dt(); for (int i = 0; i < 2; i++) if (rs.row[i]) { const float to = rs.what >> i & 1, v = nearer_to(rs.seen[i], to, dt * 14); if (v != rs.seen[i]) { rs.seen[i] = v; lv_obj_invalidate(rs.row[i]); } }
    const float v = nearer_to(rs.dim, rs.what ? 1 : 0, dt * 12); if (v != rs.dim) { rs.dim = v; rs_dim(); }
}
static lv_obj_t *rs_button(lv_obj_t *s, float y, float r, const char *word) {   /* a round button of the page's pair turned round, with the edge every circle has */
    const int R = (int)lrintf(r * LCD_R); lv_obj_t *b = act_base(s, R, NULL, LV_EVENT_CLICKED, false); lv_obj_set_pos(b, LCD_R - R, LCD_R + (int)lrintf(y * LCD_R) - R); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_t *l = lv_label_create(b); lv_label_set_text(l, word); lv_obj_set_style_text_color(l, NAVY, 0); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); if (strchr(word, '\n')) lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); else round_words(l, R); lv_obj_center(l); return b;
}
/* Where the button stands that calls the countdown off, and its ring */
#define HOLD_OUT (STY_ERASE_HOLD_R + STY_ERASE_RING_OUT)
#define HOLD_BODY ((int)(LCD_R * (1 + STY_ERASE_HOLD_Y - HOLD_OUT - STY_ERASE_RING_W)))   /* a page's words end over it */
static float words_end(lv_obj_t *c) {                       /* how low the words in it go, in px of the 360 glass from its middle */
    lv_obj_update_layout(c); int y = 0; for (uint32_t i = 0; i < lv_obj_get_child_count(c); i++) { lv_obj_t *const o = lv_obj_get_child(c, i); if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) continue; lv_area_t a; lv_obj_get_coords(o, &a); y = LV_MAX(y, a.y2 + 1); } return (y - LCD_R) / GLASS_PX;
}
static void roam_shows(lv_obj_t *o, const roam_ball *b) { lv_obj_set_pos(o, LCD_R + (int)lrintf(b->x * GLASS_PX) - lv_obj_get_style_width(o, 0) / 2, LCD_R + (int)lrintf(b->y * GLASS_PX) - lv_obj_get_style_height(o, 0) / 2); }   /* its middle there */
static lv_obj_t *hold_ring(lv_obj_t *s) { return fill_ring(s, LCD_R, LCD_R + (int)lrintf(STY_ERASE_HOLD_Y * LCD_R), HOLD_OUT * LCD_R, STY_ERASE_RING_W * LCD_R, 270, 360, lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * STY_ERASE_RING_TRACK))); }
/* Two circles that bounce about over the whole glass, and each is to be held for a while, one after the other: for what can't be undone. A ring fills up round the finger that holds one, with the seconds left in a small disc on it; the page and the other circle stay as they are, and that one
   bounces off the ring. Let go too soon it starts again. One that is done stands still with a check mark; when the second takes too long, the first starts again */
enum { BOTH_RING = 2, BOTH_DISC, BOTH_BALLS };              /* the ring and the disc are balls too, which stand still while there are any */
typedef struct { lv_obj_t *o[2], *hide, *ring, *count; roam_ball b[BOTH_BALLS]; float left, hold_s, held; int got, on, shown; bool over; } both_t;   /* got: the ones that are done; left: how long the first still counts; on: the one under the finger, or -1, held for so long */
static const float BOTH_R[2] = STY_ROAM_BOTH_R;
/* The page under them: a question and one short line, since they fly over it. What has to be known first stands on a page before this one */
static lv_obj_t *both_words(lv_obj_t *s, const char *ask, const char *line) { lv_obj_t *const c = body_with(s, HOLD_BODY, MOOD_CALM); lv_obj_add_flag(c, BODY_WHOLE); headline(c, ask, &lv_font_montserrat_24, 260); text(c, line, &lv_font_montserrat_20, 260); return c; }
static void both_sign(lv_event_t *e) {
    const both_t *q = lv_event_get_user_data(e); lv_obj_t *const o = lv_event_get_target(e); const int i = o == q->o[1]; if (!(q->got >> i & 1)) return;
    lv_area_t a; lv_obj_get_coords(o, &a); sign_draw(lv_event_get_layer(e), SIGN_CHECK, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_ROAM_BOTH_CHECK * BOTH_R[i] / BOTH_R[0] * GLASS_PX, lv_obj_get_style_text_color(lv_obj_get_child(o, 0), 0), LV_OPA_COVER);
}
static void both_shows(both_t *q) {
    const int on = q->on; lv_obj_update_flag(q->ring, LV_OBJ_FLAG_HIDDEN, on < 0); lv_obj_update_flag(q->count, LV_OBJ_FLAG_HIDDEN, on < 0); q->b[BOTH_RING].gone = q->b[BOTH_DISC].gone = on < 0;
    for (int i = 0; i < 2; i++) { lv_obj_update_flag(lv_obj_get_child(q->o[i], 0), LV_OBJ_FLAG_HIDDEN, q->got >> i & 1); lv_obj_invalidate(q->o[i]); } if (on < 0) return; lv_label_set_text_fmt(q->count, "%d", q->shown); lv_arc_set_value(q->ring, (int)(1000 * LV_MIN(1.0f, q->held / q->hold_s)));
}
static int both_clear(const both_t *q, roam_box *b, int most) {   /* what the disc is not to lie on: each row of words, as wide as it is, and his eyes */
    int n = 0; lv_obj_t *const s = lv_obj_get_screen(q->hide); if (eyes_seen(s)) { const eyes_t e = eyes_here(); const float r = e.r / GLASS_PX, x = (e.x - LCD_R) / GLASS_PX, y = (e.y - LCD_R) / GLASS_PX; b[n++] = (roam_box){ x - 2.6f * r, y - 1.2f * r, x + 2.6f * r, y + 1.2f * r }; }
    for (uint32_t i = 0; i < lv_obj_get_child_count(q->hide); i++) {
        lv_obj_t *const l = lv_obj_get_child(q->hide, (int32_t)i); if (!lv_obj_check_type(l, &lv_label_class) || lv_obj_has_flag(l, LV_OBJ_FLAG_HIDDEN)) continue; lv_area_t a; lv_obj_get_coords(l, &a); const lv_font_t *const f = lv_obj_get_style_text_font(l, 0); const int lh = lv_font_get_line_height(f); int y = a.y1;
        for (const char *t = lv_label_get_text(l); *t && n < most; y += lh) { const size_t k = strcspn(t, "\n"); char row[96]; snprintf(row, sizeof row, "%.*s", (int)k, t); const float w = text_w(row, f) / 2 / GLASS_PX, x = ((a.x1 + a.x2 + 1) / 2.0f - LCD_R) / GLASS_PX, y0 = (y - LCD_R) / GLASS_PX; b[n++] = (roam_box){ x - w, y0, x + w, y0 + lh / GLASS_PX }; t += k + (t[k] == '\n'); }
    } return n;
}
static void both_round(both_t *q) {                         /* the ring round the one that is held, and the disc on it */
    const roam_ball *const b = &q->b[q->on]; const int R = (int)lrintf((STY_ROAM_OUT_R + STY_ROAM_OUT_W / 2) * GLASS_PX); lv_obj_set_pos(q->ring, LCD_R + (int)lrintf(b->x * GLASS_PX) - R, LCD_R + (int)lrintf(b->y * GLASS_PX) - R);
    roam_box clear[20]; const int n = both_clear(q, clear, 20); const float a = roam_beside(b->x, b->y, STY_ROAM_OUT_R, STY_ROAM_OUT_DISC, STY_ROAM_OUT_EDGE, clear, n); roam_ball *const d = &q->b[BOTH_DISC], *const r = &q->b[BOTH_RING];
    *r = (roam_ball){ .x = b->x, .y = b->y, .r = b->r, .still = true }; *d = (roam_ball){ .x = b->x + STY_ROAM_OUT_R * cosf(a), .y = b->y + STY_ROAM_OUT_R * sinf(a), .r = 0, .still = true }; roam_shows(q->count, d);
}
static void both_press(lv_event_t *e) {
    both_t *const q = lv_event_get_user_data(e); const int i = lv_event_get_target(e) == q->o[1]; const bool down = lv_event_get_code(e) == LV_EVENT_PRESSED; if (q->over || q->got >> i & 1 || (down ? q->on >= 0 : q->on != i)) return;
    q->b[i].still = down; q->on = down ? i : -1; q->held = 0; q->shown = (int)ceilf(q->hold_s); if (down) both_round(q); both_shows(q);
}
static void both_make(lv_obj_t *s, both_t *q, lv_obj_t *hide, bool soon) {   /* hide: the page's words, which go once both are done; soon: the lighter questions */
    static const float at[2][2] = STY_ROAM_BOTH_AT; memset(q, 0, sizeof *q); q->hide = hide; q->on = -1; q->hold_s = soon ? STY_ROAM_BOTH_SOON_S : STY_ROAM_BOTH_HOLD_S;
    q->ring = fill_ring(s, LCD_R, LCD_R, (STY_ROAM_OUT_R + STY_ROAM_OUT_W / 2) * GLASS_PX, STY_ROAM_OUT_W * GLASS_PX, 270, 360, lv_color_mix(LIGHT, NAVY, (uint8_t)(255 * STY_ROAM_OUT_TRACK)));
    for (int i = 0; i < 2; i++) {
        lv_obj_t *const o = q->o[i] = act_base(s, (int)lrintf(BOTH_R[i] * GLASS_PX), NULL, LV_EVENT_CLICKED, i); static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 3; k++) lv_obj_add_event_cb(o, both_press, on[k], q);
        lv_obj_add_event_cb(o, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, both_sign, LV_EVENT_DRAW_POST, q); lv_obj_set_ext_click_area(o, (int)(STY_ROAM_BOTH_SLACK * GLASS_PX));
        lv_obj_t *const l = lv_label_create(o); lv_label_set_text(l, MENU_RESET_KEEP); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); round_words(l, (int)BOTH_R[i] - 1); lv_obj_set_style_text_color(l, i ? LIGHT : NAVY, 0); lv_obj_center(l); roam_put(&q->b[i], at[i][0], at[i][1], BOTH_R[i], STY_ROAM_CALM); roam_shows(o, &q->b[i]);
        const uint32_t page = lv_color_to_u32(NAVY) & 0xFFFFFF, light = lv_color_to_u32(LIGHT) & 0xFFFFFF; glass_make(o, lv_color_to_u32(lv_obj_get_style_bg_color(o, 0)) & 0xFFFFFF, i ? light : page, page, light);
    }
    lv_obj_t *const d = q->count = lv_label_create(s); const int D = (int)lrintf(2 * STY_ROAM_OUT_DISC * GLASS_PX); lv_obj_set_size(d, D, D); lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(d, LIGHT, 0); lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0); lv_obj_set_style_text_color(d, NAVY, 0);
    lv_obj_set_style_text_font(d, STY_ROAM_OUT_FONT, 0); lv_obj_set_style_text_align(d, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_pad_top(d, (D - lv_font_get_line_height(STY_ROAM_OUT_FONT)) / 2, 0); both_shows(q);
}
static bool both_runs(both_t *q, float dt) {                 /* whether both were held, once */
    if (q->over) return false; if (q->got == 3) { q->over = true; for (int i = 0; i < 2; i++) lv_obj_add_flag(q->o[i], LV_OBJ_FLAG_HIDDEN); lv_obj_add_flag(q->hide, LV_OBJ_FLAG_HIDDEN); return true; }
    if (q->on >= 0) {                                       /* while one is held the other's time stands still */
        const int i = q->on, n = LV_MAX(1, (int)ceilf(q->hold_s - (q->held += dt))); if (q->held >= q->hold_s) { q->got |= 1 << i; q->on = -1; q->left = STY_ROAM_BOTH_STAYS_S; click_play(); } q->shown = n; both_shows(q);
    } else if (q->got && (q->left -= dt) <= 0) { for (int i = 0; i < 2; i++) if (q->got >> i & 1) q->b[i].still = false; q->got = 0; both_shows(q); }
    roam_ball *const r = &q->b[BOTH_RING], *const d = &q->b[BOTH_DISC]; if (!r->gone) { r->r = LV_MIN(STY_ROAM_OUT_R + STY_ROAM_OUT_W / 2, r->r + STY_ROAM_OUT_GROWS * dt); d->r = LV_MIN(STY_ROAM_OUT_DISC, d->r + STY_ROAM_OUT_GROWS * dt); }   /* it pushes the other away as it grows */
    roam_step(q->b, BOTH_BALLS, dt, -LCD_R, LCD_R); for (int i = 0; i < 2; i++) if (!q->b[i].still) roam_shows(q->o[i], &q->b[i]); return false;
}
static both_t rs_both; static lv_obj_t *rs_ring;            /* rs_ring: round Press to cancel reset, once it counts */
static void rs_ask(void);
static void rs_pre(lv_event_t *e) { if (rs.what) came_note(e); else lv_event_stop_processing(e); }   /* dim: it does nothing */
static void rs_back(lv_event_t *e);
static void rs_warn(void);
static void rs_go(lv_event_t *e) { rs.pin = false; pin_act(NULL, rs_warn, rs_back); }   /* a PIN that is set is asked for before anything here goes on */
static void screen_reset(lv_event_t *e) {
    rs.what &= RS_MEMORY | RS_CARD; rs.card = board_has(HAS_CARD) && sd_check(); lv_obj_t *s = new_screen(); menu_heading(s, menu_title("reset")); const int n = board_has(HAS_CARD) ? 2 : 1; rs.row[0] = rs.row[1] = NULL;
    for (int i = 0; i < n; i++) {                          /* one alone stands halfway between where two do */
        lv_obj_t *o = rs.row[i] = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); const int h = (int)(STY_ERASE_ROWS_STEP * LCD_R), x = (int)(LCD_R * (1 + STY_ERASE_ROWS_X0));
        lv_obj_set_size(o, 2 * (LCD_R - x) + 8, h); lv_obj_set_pos(o, x - 4, (int)lrintf(LCD_R * (1 + STY_ERASE_ROWS_Y + (i + (2 - n) / 2.0f) * STY_ERASE_ROWS_STEP)) - h / 2);
        lv_obj_add_event_cb(o, rs_row_draw, LV_EVENT_DRAW_MAIN, (void *)(intptr_t)i); lv_obj_add_event_cb(o, rs_flip, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        lv_obj_t *l = lv_label_create(o); lv_obj_set_style_text_font(l, STY_ERASE_ROWS_FONT, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_obj_align(l, LV_ALIGN_LEFT_MID, 4, 0); rs.seen[i] = rs.what >> i & 1;
    }
    rs_rows(); rs.btn = rs_button(s, STY_ERASE_BUTTON_Y, STY_ERASE_BUTTON_R, MENU_RESET_BUTTON); lv_obj_add_event_cb(rs.btn, rs_pre, LV_EVENT_CLICKED | LV_EVENT_PREPROCESS, NULL); lv_obj_add_event_cb(rs.btn, rs_go, LV_EVENT_CLICKED, NULL); rs.dim = rs.what ? 1 : 0; rs_dim();
    add_back(s, screen_set_seed); round_falls(rs.btn, 0, 60); rs_page(s, rs_slides); show_here(s, screen_reset); show(s);
}
static void reset_open(lv_event_t *e) { rs.what = 0; rs.pin = false; screen_reset(e); }   /* from Security: all switches off */
static void rs_back(lv_event_t *e) { if (rs.pin) { rs.pin = false; rs.what = rs.had; asks_again(NULL); } else if (rs.what == RS_SEED) screen_wallets(NULL); else screen_reset(NULL); }   /* the way back calls it off too */
static void rs_erase(void) {                                /* the countdown is over */
    const int what = rs.what; amounts_forget(); lv_obj_add_flag(rs.lose, LV_OBJ_FLAG_HIDDEN); lv_label_set_text(rs.in, MENU_RESET_NOW); lv_obj_add_flag(rs.btn, LV_OBJ_FLAG_HIDDEN); lv_refr_now(NULL);
    if (what == RS_SEED) {
        if (!wal_forget()) { screen_note(MOOD_CARE, MENU_RESET_FAILED, W_PAGES_SEED_COULD_NOT_DELETED_FROM, screen_wallets); return; }
        char b[90]; snprintf(b, sizeof b, "%s", W_PAGES_KEYS_ARE_GONE_FROM_PUCK); if (have_seed) snprintf(b, sizeof b, MENU_MANY_NOW, wal_name(wal_at)); screen_note(MOOD_GOOD, MENU_MANY_WIPED, b, wal_several() ? screen_wallets : screen_set_seed); return;
    }
    if (what & RS_CARD && !(sd_check() && sd_format())) { screen_note(MOOD_CARE, MENU_RESET_FAILED, MENU_RESET_FAILED_CARD, screen_reset); return; }   /* the card first: if it can't be done, all is as it was */
    if (!(what & RS_MEMORY)) { rs.what = 0; screen_note(MOOD_GOOD, MENU_RESET_DONE, MENU_RESET_CARD_DONE, screen_reset); return; }
    if (!puck_settings_reset()) { screen_note(MOOD_CARE, MENU_RESET_FAILED, MENU_RESET_FAILED_MEMORY, screen_reset); return; }
    forget_keys(); for (int k = 0; k < SEEDS; k++) { drop_text(&wal[k].words); drop_text(&wal[k].pass); }
    lv_obj_t *s = new_screen(), *c = body_with(s, STY_DOME_TOP - 6, MOOD_WORK); headline(c, MENU_RESET_DONE, &lv_font_montserrat_28, 240); text(c, MENU_RESET_RESTARTS, &lv_font_montserrat_18, 240);
    no_back(s, "restarting"); show(s); lv_refr_now(NULL); vTaskDelay(pdMS_TO_TICKS(1200)); restart_clean();
}
static const char *rs_lose(void) {                          /* what is lost for good without another copy */
    const bool seed = have_seed || kept_there(-1); return rs.what == RS_SEED || (rs.what & RS_MEMORY && seed) ? rs.what != RS_SEED && wal_several() ? MENU_RESET_LOSE_MORE : MENU_RESET_LOSE : rs.what & RS_CARD && rs.copy ? MENU_RESET_LOSE_CARD : "";
}
static void rs_tick(lv_timer_t *t) {
    const float dt = rs_dt(); if (rs.over) return; if (film_runs() || lv_screen_active() != rs.s) { rs.pressed = false; return; } lv_display_trigger_activity(NULL);   /* lit all the while */
    if (!rs.counts) {
        if (!both_runs(&rs_both, dt)) return;
        rs.counts = true; rs.left = STY_ERASE_COUNT_S; lv_obj_remove_flag(rs.in, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(rs.lose, LV_OBJ_FLAG_HIDDEN); lv_label_set_text(rs.lose, rs_lose()); lv_obj_remove_flag(rs.btn, LV_OBJ_FLAG_HIDDEN); lv_obj_remove_flag(rs_ring, LV_OBJ_FLAG_HIDDEN);
    } else rs.left -= dt;
    const int n = LV_MAX(0, (int)ceilf(rs.left)); lv_arc_set_value(rs_ring, (int)(1000 * LV_MAX(0.0f, rs.left / STY_ERASE_COUNT_S))); if (n && n != rs.shown) { rs.shown = n; lv_label_set_text_fmt(rs.in, "%s %d", MENU_RESET_IN, n); }
    if (rs.left <= 0) { rs.over = true; rs_erase(); }
}
static void rs_press(lv_event_t *e) {
    const lv_event_code_t c = lv_event_get_code(e); if (rs.over || !rs.counts) return; if (c == LV_EVENT_PRESSED) { rs.pressed = true; return; }
    const bool off = c == LV_EVENT_RELEASED && rs.pressed; rs.pressed = false; if (!off) return; rs.over = true; click_play(); const came_t w = came_arc(); came_by(&w); rs_back(NULL);
}
static bool rs_bare(void) { return !have_seed && !kept_there(-1); }   /* no seed phrase is on the device */
static const char *rs_asks(void) { static char b[60]; snprintf(b, sizeof b, MENU_RESET_SEED_ASK, wal_name(wal_at)); return rs.what == RS_SEED ? b : rs.what == RS_CARD ? MENU_RESET_CARD_ASK : rs.what == RS_MEMORY ? MENU_RESET_MEMORY_ASK : MENU_RESET_BOTH_ASK; }
static void rs_on(lv_event_t *e) { rs_ask(); }
static void rs_again(lv_event_t *e) { rs_warn(); }
static void rs_keyed(lv_obj_t *s) { if (rs.what == RS_SEED) pin_holds(s); }   /* the wallet that opens in the place of one that is deleted needs the key too */
static void rs_warn(void) {                                 /* what goes, on a page that stands still; then the two circles */
    const bool seed = !rs_bare(), more = wal_several(); const int k = rs.what; char say[300];
    snprintf(say, sizeof say, k == RS_SEED ? MENU_RESET_SEED_SAYS : k == RS_CARD ? MENU_RESET_CARD_SAYS : k == RS_MEMORY ? !seed ? MENU_RESET_MEMORY_BARE : more ? MENU_RESET_MEMORY_MORE : MENU_RESET_MEMORY_SAYS : !seed ? MENU_RESET_BOTH_BARE : more ? MENU_RESET_BOTH_MORE : MENU_RESET_BOTH_SAYS, k == RS_CARD ? rec_too() : "");
    lv_obj_t *const s = new_screen(), *const c = body_with(s, BODY_MAIN, MOOD_CALM); sheet_none(s); headline(c, rs_asks(), &lv_font_montserrat_24, 250); text(c, say, &lv_font_montserrat_18, 260); round_main(s, W_COMMON_NEXT, rs_on, LV_EVENT_CLICKED); add_back(s, rs_back); rs_keyed(s); show(s);
}
static void rs_ask(void) {
    const int k = rs.what; lv_obj_t *s = new_screen(); sheet_none(s); keep_awake = true;
    lv_obj_t *c = rs.c = both_words(s, rs_asks(), k == RS_SEED ? MENU_RESET_SEED_LINE : k == RS_CARD ? MENU_RESET_CARD_LINE : k == RS_MEMORY ? rs_bare() ? MENU_RESET_MEMORY_BARE_LINE : MENU_RESET_MEMORY_LINE : MENU_RESET_BOTH_LINE);
    rs_ring = hold_ring(s); lv_obj_add_flag(rs_ring, LV_OBJ_FLAG_HIDDEN); rs.btn = rs_button(s, STY_ERASE_HOLD_Y, STY_ERASE_HOLD_R, MENU_RESET_CANCEL); lv_obj_add_flag(rs.btn, LV_OBJ_FLAG_HIDDEN); both_make(s, &rs_both, c, false); static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 3; i++) lv_obj_add_event_cb(rs.btn, rs_press, on[i], NULL);
    rs.in = text(s, "", STY_ERASE_COUNT_FONT, 300); lv_obj_align(rs.in, LV_ALIGN_TOP_MID, 0, (int)lrintf((1 + STY_ERASE_COUNT_Y) * LCD_R) - lv_font_get_line_height(STY_ERASE_COUNT_FONT) / 2); lv_obj_add_flag(rs.in, LV_OBJ_FLAG_HIDDEN);
    rs.lose = text(s, "", STY_ERASE_COUNT_LOSE_FONT, (int)(STY_ERASE_COUNT_LOSE_W * LCD_R)); lv_obj_align(rs.lose, LV_ALIGN_TOP_MID, 0, (int)lrintf((1 + STY_ERASE_COUNT_LOSE_Y) * LCD_R) - lv_font_get_line_height(STY_ERASE_COUNT_LOSE_FONT) / 2); lv_obj_add_flag(rs.lose, LV_OBJ_FLAG_HIDDEN);
    rs.copy = k & RS_CARD && card_copies_any(); rs.left = 0; rs.shown = 0; rs.counts = rs.pressed = rs.over = false; add_back(s, rs_again); rs_page(s, rs_tick); rs_keyed(s); show(s);   /* he is quiet here: the page says it all */
}
static void rs_seed(void) { rs_warn(); }   /* the wallet that opens in its place needs the key too */
static void wal_delete(lv_event_t *e) { rs.what = RS_SEED; rs.pin = false; pin_act(NULL, rs_seed, rs_back); }

/* The pages that Settings was pulled down over, each with its colours and how far it was turned: its way back is the last one. Home forgets them */
#define OVERS 4
static struct { lv_event_cb_t go; uint32_t bg, ink; int part, at; } over[OVERS]; static int over_n;
static void over_to(int k) {
    over_n = k; scr_bg = over[k].bg; scr_ink = over[k].ink; menu_arg = 0; over[k].go(NULL);
    lv_obj_t *const o = over[k].at > 0 && arc.scr ? lv_obj_get_child(arc.scr, over[k].part) : NULL; if (o) { lv_obj_update_layout(o); lv_obj_scroll_to_y(o, over[k].at, LV_ANIM_OFF); }
}
static void over_0(lv_event_t *e) { over_to(0); }
static void over_1(lv_event_t *e) { over_to(1); }
static void over_2(lv_event_t *e) { over_to(2); }
static void over_3(lv_event_t *e) { over_to(3); }
static const lv_event_cb_t over_back[OVERS] = { over_0, over_1, over_2, over_3 };
static int over_n_now(void) { return over_n; }
static lv_event_cb_t over_back_at(int k) { return k > 0 && k <= over_n && k <= OVERS ? over_back[k - 1] : NULL; }
static int settings_rows(menu_item *to) { int n = menu_from("settings", set_does, MENU_N(set_does), to, MM_MAX - 1); to[n++] = menu_back(over_n ? over_back[over_n - 1] : done_cb); return n; }
/* Its circles are as large as the room under its name lets them be, which map_lay finds by trying: five times over, 0.9 seconds in all. So it is worked out during the opening, one size at a time, beside everything else */
static void settings_soon(lv_timer_t *t) {
    static float small = 1; static int k; if (map_soon(set_items, set_n = settings_rows(set_items), small)) { small *= .95f; if (++k > 5) lv_timer_delete(t); }
}
static lv_event_cb_t over_here(lv_event_cb_t go) {          /* the page that is up waits under the next one; go: what makes it anew */
    if (over_n == OVERS) memmove(over, over + 1, sizeof over[0] * (size_t)--over_n); lv_obj_t *const s = lv_screen_active(); const int k = over_n++; over[k].go = go; over[k].bg = scr_bg; over[k].ink = scr_ink; over[k].at = 0;
    for (int i = 0; i < (int)lv_obj_get_child_count(s) && !over[k].at; i++) { over[k].part = i; over[k].at = lv_obj_get_scroll_y(lv_obj_get_child(s, i)); }
    return over_back[k];
}
static void settings_over(void) {                           /* over the page that is up */
    const lv_event_cb_t own = sheet_on.pull; uint32_t q[2]; sheet_pair(q); over_here(sheet_on.go); scr_bg = q[0]; scr_ink = q[1]; const came_t c = { .how = CAME_IN, .bg = lv_color_hex(scr_bg), .ink = lv_color_hex(scr_ink) }; came_by(&c); click_play(); if (own) own(NULL); else screen_settings(NULL);
}
static bool over_is(lv_event_cb_t cb) { for (int i = 0; i < OVERS; i++) if (over_back[i] == cb) return true; return false; }
static void overs_find(void) { for (int i = 0; i < OVERS; i++) pal_find(MM_SEEN + 1 + i, i < over_n ? over[i].bg : 0, over[i].ink); }
static void overs_put(void) { for (int i = 0; i < over_n; i++) pal_put(MM_SEEN + 1 + i, &over[i].bg, &over[i].ink); }
static void overs_turn(void) { for (int i = 0; i < over_n; i++) turn_pair(&over[i].bg, &over[i].ink); }
static bool steps_pulled; static void steps_stay(lv_obj_t *s), steps_told(lv_obj_t *s);   /* the first steps go on over Settings */
static bool up_says(void) {                                 /* twice in all, first steps or not, and never again; made twice for one pull it counts once */
    static uint32_t at; static bool was; if (at && lv_tick_elaps(at) < 2000) return was; const int n = setting_int("up_says", 0); at = LV_MAX(lv_tick_get(), 1u); if ((was = n < STY_SWIPES_TIMES)) setting_save_int("up_says", n + 1); return was;
}
static void pin_lock_now(void);
/* The lock on Settings stands open, since the device is. A tap shuts it, and when that was to be seen the screensaver comes with the shut one at its foot, and the device is locked under it; where there is none to come, it is locked at once */
static struct { lv_obj_t *o; lv_timer_t *t; uint32_t t0; } shuts;   /* o: until its page is gone */
static bool show_start_rests(void);
static void lock_sign(lv_event_t *e) {
    lv_obj_t *const o = lv_event_get_target(e); lv_area_t a; lv_obj_get_coords(o, &a); const float open = shuts.o ? 1 - ease_soft(LV_MIN(1.0f, lv_tick_elaps(shuts.t0) / (STY_PIN_SHUTS_S * 1000))) : 1;
    lock_sign_draw(lv_event_get_layer(e), open, (a.x1 + a.x2 + 1) / 2.0f, (a.y1 + a.y2 + 1) / 2.0f, STY_PIN_NOW_SIGN, LIGHT, lv_obj_has_state(o, LV_STATE_PRESSED) ? LV_OPA_50 : LV_OPA_COVER);
}
static void lock_shuts(lv_timer_t *t) {
    lv_obj_invalidate(shuts.o); if (lv_tick_elaps(shuts.t0) < (STY_PIN_SHUTS_S + STY_PIN_SHUT_S) * 1000) return; shuts.t = NULL; lv_timer_delete(t); if (locks_now() && !pn.busy) { show_start_rests(); pin_lock_now(); }
}
static void lock_gone(lv_event_t *e) { if (lv_event_get_target(e) != shuts.o) return; if (shuts.t) lv_timer_delete(shuts.t); shuts.t = NULL; shuts.o = NULL; }
static void lock_tap(lv_event_t *e) { if (shuts.t || !locks_now() || pn.busy || !wal_aside()) return; click_play(); shuts.o = lv_event_get_target(e); shuts.t0 = lv_tick_get(); shuts.t = lv_timer_create(lock_shuts, 16, NULL); }   /* a wallet that is kept nowhere stays here, behind the lock */
static void high_again(void) { if (over_n) over_to(over_n - 1); else done_cb(NULL); }
static void screen_settings(lv_event_t *e) {
    if (!scr_bg) {                                          /* swiped to from Home: the colours of Home's Settings marble, as when it is tapped */
        const menu_screen *h = menu_find(have_seed ? "home_kept" : watching ? "home_watch" : "home");
        for (int i = 0; h && i < h->n; i++) if (!strcmp(h->items[i].id, "settings")) {
            const uint32_t *c = mm_place(h->items[i].ci); bool v = h->items[i].inv; scr_bg = c[v ^ set_light]; scr_ink = c[!v ^ set_light]; }
    }
    lv_obj_t *s = new_screen();
    set_n = settings_rows(set_items);
    const bool up = (steps_pulled || tp.first) && up_says(); marble_menu(s, up && steps_pulled ? MENU_SWIPES_HERE : menu_title("settings"), set_items, set_n, up ? MENU_SWIPES_ON : NULL); if (up) (steps_pulled ? steps_stay : steps_told)(s);   /* how it goes away again */
    if (locks_now()) { lv_obj_t *const o = sign_only(s, LCD_R, LCD_R + (int)lrintf(STY_PIN_NOW_Y * LCD_R), (int)lrintf(STY_PIN_NOW_R * LCD_R), lock_tap, lock_sign); lv_obj_add_event_cb(o, lock_gone, LV_EVENT_DELETE, NULL); round_pulls(under_circles(o)); }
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
static float fs_at(int k) { static const float AT[3][2] = STY_FIRST_AT; return fs_t0 ? LV_CLAMP(0.0f, ((float)lv_tick_elaps(fs_t0) - AT[k][0]) / (AT[k][1] - AT[k][0]), 1.0f) : 1; }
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
        lv_obj_add_flag(mk.ring, LV_OBJ_FLAG_HIDDEN); for (int k = 0; k < SV_N; k++) mk.small[k] = sv_o[k] && !lv_obj_has_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN) && !mk.out; fs_t0 = now ? now : 1; tp.due = true;
        mk.two = lv_obj_create(lv_obj_get_parent(mk.ball)); lv_obj_remove_style_all(mk.two); lv_obj_set_style_radius(mk.two, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(mk.two, LIGHT, 0); lv_obj_set_style_bg_opa(mk.two, LV_OPA_COVER, 0); lv_obj_add_flag(mk.two, LV_OBJ_FLAG_HIDDEN);
    }
    if (mk.t1) {
        const float g = ease_soft(fs_at(FS_GATHER)), h = ease_soft(fs_at(FS_SPLIT)), X = face_off() ? LCD_R : lay.head.x, Y = face_off() ? LCD_R : lay.head.y, E = face_off() ? 0 : lay.eye, r = mixf(mk.br, E, .5f * g + .5f * h);
        for (int k = 0; k < SV_N; k++) if (sv_o[k]) { const float q = sv_r[k] * (1 - .7f * g); lv_obj_update_flag(sv_o[k], LV_OBJ_FLAG_HIDDEN, !mk.small[k] || g >= 1); lv_obj_set_size(sv_o[k], (int)lrintf(2 * q), (int)lrintf(2 * q)); lv_obj_set_pos(sv_o[k], (int)lrintf(mixf(sv_x[k], X, g) - q), (int)lrintf(mixf(sv_y[k], Y, g) - q)); }
        lv_obj_t *const both[2] = { mk.ball, mk.two }; lv_obj_update_flag(mk.two, LV_OBJ_FLAG_HIDDEN, h <= 0); for (int k = 0; k < 2; k++) { lv_obj_set_size(both[k], (int)lrintf(2 * r), (int)lrintf(2 * r)); lv_obj_set_pos(both[k], (int)lrintf(mixf(mk.bx, X, g) + (k ? 1 : -1) * STY_FACE_APART * E * h - r), (int)lrintf(mixf(mk.by, Y, g) - r)); }
        if (h < 1 && !(face_off() && g >= 1)) return;
        lv_timer_delete(mk.timer); mk.timer = NULL;
        mm_hand = true; mk.t1 = 0; eye_sleep = 0;
        show_anim = LV_SCR_LOAD_ANIM_NONE;                 /* no fade: one movement from the splash into Home */
        lv_display_trigger_activity(NULL);                 /* the time to the screensaver starts now, not at power on: it began a second after the opening */
        screen_home();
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
        uint32_t c[2] = { PAL((k + 1) % pal_n, 0) }; const menu_item *h = home_items_now() + k; if (!loop && h->look) { if (!k) { mm_nused = 0; mm_used[mm_nused++] = lv_color_to_u32(NAVY) & 0xFFFFFF; mm_used[mm_nused++] = lv_color_to_u32(LIGHT) & 0xFFFFFF; } mm_look(h->look - 1, h->inv, c); }   /* the opening's have the colours of Home's circles, as on the web */
        lv_obj_set_style_bg_color(o, lv_color_hex(c[0]), 0); ball_make(o, (int)(2 * sv_r[k]));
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
static void home_ready(void), lock_page(void), card_start(void); static bool card_asks(void); static lv_obj_t *hv_none;       /* a screen without him: the opening */
static void hv_none_gone(lv_event_t *e) { if (hv_none == lv_event_get_target(e)) hv_none = NULL; }   /* else a later screen that gets its place in the memory would be without him */
static void screen_splash(void) {
    home_ready();   /* where Home's circles come to rest takes 70 ms the first time: now, and not in the middle of the opening */
    lv_obj_t *s = new_screen(); sheet_none(s);
    no_back(s, "splash");
    mk_make(s, false, pn.locked ? lock_page : card_asks() ? card_start : screen_home); hv_none = s; lv_obj_add_event_cb(s, hv_none_gone, LV_EVENT_DELETE, NULL);
    show(s); wake_first = true;
}

/* ---------------- the guided flow (docs/FLOW.md) ----------------
   Each step says at the top where the next thing happens, on Jonemo or on the phone, then the one thing to
   do, with one main button. */
static lv_obj_t *step_label(lv_obj_t *s, const char *where) {
    lv_obj_t *l = headline(s, where, &lv_font_montserrat_18, 200);
    lv_obj_set_style_text_letter_space(l, set_caps ? 2 : 0, 0);
    lv_obj_set_style_text_color(l, SOFT, 0);
    lv_obj_align(l, LV_ALIGN_TOP_MID, 0, 54 + EYES_GAP);   /* his eyes stand over it, below the shine at the edge */
    foot_l = l; foot_scr = s;                              /* it makes way while he speaks, as the line under a name does */
    return l;
}
static lv_obj_t *step_screen(const char *where, const char *title, const char *line) {
    lv_obj_t *s = new_screen();
    step_label(s, where);
    lv_obj_t *c = body(s, PILL_Y - 6);
    lv_obj_set_style_pad_top(c, 27, 0);
    headline(c, title, &lv_font_montserrat_28, 240);
    text(c, line, &lv_font_montserrat_18, 272);
    return s;
}
static void flow_ready(lv_event_t *e);
static void flow_wipe_ask(lv_event_t *e);
/* The end of the setup, and then Home by itself, or at a tap */
static lv_obj_t *set_page; static void set_home(lv_timer_t *t) { if (set_page && set_page == lv_screen_active() && !film_runs()) { set_page = NULL; screen_home(); } }
static void set_gone(lv_event_t *e) { if (lv_event_get_target(e) == set_page) set_page = NULL; }
static void all_set(lv_event_t *e) { him_tell(NULL, 0); screen_note(MOOD_GOOD, W_SEED_ALL_SET, W_SEED_ALL_SET_SAYS, done_cb); set_page = arc.scr; lv_obj_add_event_cb(set_page, set_gone, LV_EVENT_DELETE, NULL); lv_timer_set_repeat_count(lv_timer_create(set_home, STY_SET_SHOWS_MS, NULL), 1); }
static void flow_ready(lv_event_t *e) {
    lv_obj_t *s = step_screen(W_SIGNING_ON_THE_PHONE, W_SIGNING_SIGN_A_TRANSACTION, W_SIGNING_JONEMO_PHONE_CREATE_TAP_PLAY);
    if (seed_once) pill(s, W_SIGNING_WIPE_PUCK, flow_wipe_ask, LV_EVENT_CLICKED);   /* a kept seed has Listen alone: Back is Home */
    round_main(s, W_SIGNING_LISTEN, listen_pay, LV_EVENT_CLICKED);
    add_back(s, from_address ? address_again : done_cb);    /* a way back, to where it was opened from */
    guide_here(GD_S_FLOW_READY); show(s);
}
static void flow_empty(void) {
    lv_obj_t *s = step_screen(W_COMMON_ON_PUCK, W_SIGNING_PUCK_IS_EMPTY, W_SIGNING_SEED_WIPED_FROM_PUCK_CAN);
    add_back(s, done_cb);                                   /* the wipe is done: Back is Home, to start again */
    show(s);
}
static void flow_wipe(lv_event_t *e) { wal_forget(); if (!have_seed) { flow_empty(); return; } char b[60]; snprintf(b, sizeof b, MENU_MANY_NOW, wal_name(wal_at)); screen_note(MOOD_GOOD, MENU_MANY_WIPED, b, done_cb); }
static void (*wipe_ask_back)(lv_event_t *) = NULL;      /* one screen back: Sign a payment, or Home when it was asked from there */
static void wipe_ask(void) {
    lv_obj_t *s = step_screen(W_COMMON_ON_PUCK, W_SIGNING_WIPE_PUCK_2, W_SIGNING_WIPES_SEED_FROM_PUCKS_MEMORY);
    round_main(s, W_SIGNING_WIPE_PUCK, flow_wipe, LV_EVENT_CLICKED);
    add_back(s, wipe_ask_back);
    show(s);
}
static void flow_wipe_ask(lv_event_t *e) { wipe_ask_back = flow_ready; wipe_ask(); }
static void home_wipe_ask(lv_event_t *e) { wipe_ask_back = done_cb; wipe_ask(); }
static void flow_after_sign(lv_event_t *e) {
    if (seed_once) {
        lv_obj_t *s = step_screen(W_SIGNING_ON_THE_PHONE, W_SIGNING_SENT, W_SIGNING_ONCE_APP_HAS_SENT_TRANSACTION);
        pill(s, W_SIGNING_ANOTHER_TRANSACTION, flow_ready, LV_EVENT_CLICKED);
        round_main(s, W_SIGNING_WIPE_PUCK, flow_wipe, LV_EVENT_CLICKED);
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
static void screen_create(lv_event_t *e) {                /* Create a seed phrase: where the seed is made */
    wal_next[0] = 0; seed_made_here = true;
    static const menu_do does[] = { { "on_puck", screen_create_puck }, { "on_phone", screen_create_phone } }; static EXT_RAM_BSS_ATTR menu_item it[3]; int n = menu_from("create", does, MENU_N(does), it, 2); it[n++] = menu_back(wal_adding ? screen_another : go_home);
    lv_obj_t *s = new_screen(); page_is(s, screen_create);
    marble_menu(s, menu_title("create"), it, n, W_MAKING_WHERE_SHOULD_SEED_MADE);
    guide_here(GD_S_SCREEN_CREATE); show(s);
}
static void screen_create_puck(lv_event_t *e) {
    static const menu_do does[] = { { "any", screen_any_text }, { "spin", screen_spin }, { "mnem", screen_new } }; static EXT_RAM_BSS_ATTR menu_item it[4]; int n = menu_from("ways", does, MENU_N(does), it, 3); it[n++] = menu_back(screen_create);
    lv_obj_t *s = new_screen(); page_is(s, screen_create_puck);
    marble_menu(s, W_COMMON_ON_PUCK, it, n, W_MAKING_HOW_SHOULD_MADE_WRITE_PAPER);
    guide_here(GD_S_SCREEN_CREATE_PUCK); show(s);
}
#define PHONE_QR 150                                        /* six points to a square: no room is lost round it, the page is one plain color */
static void screen_create_phone(lv_event_t *e) {           /* a code that opens the web app at Create a seed phrase, its address under it; then the two ways to bring it here, at the sides */
    const uint32_t was_bg = scr_bg, was_ink = scr_ink; scr_bg = lv_color_to_u32(CODE_LIGHT) & 0xFFFFFF; scr_ink = lv_color_to_u32(CODE_DARK) & 0xFFFFFF;   /* dark on light, light mode or not: every camera reads that */
    lv_obj_t *s = new_screen(); sheet_none(s); lv_obj_t *a = text(s, MENU_PHONE_SCAN, &lv_font_montserrat_18, 260); lv_obj_align(a, LV_ALIGN_TOP_MID, 0, 46);
    static uint16_t *px; if (!px && ROOMY) px = heap_caps_malloc(PHONE_QR * PHONE_QR * 2, OUTSIDE_MEM);
    if (!ROOMY) { lv_obj_t *o = small_code_make(s, PHONE_QR, 0, MENU_APP_CREATE, scr_bg, scr_ink); if (o) lv_obj_align(o, LV_ALIGN_TOP_MID, 0, 78); }
    if (px) {
        const uint16_t bg = lv_color_to_u16(lv_color_hex(scr_bg)); for (int i = 0; i < PHONE_QR * PHONE_QR; i++) px[i] = bg;
        if (qr_into(px, PHONE_QR, 0, 0, PHONE_QR, 0, MENU_APP_CREATE, qrcodegen_Ecc_LOW, scr_ink)) { lv_obj_t *cv = lv_canvas_create(s); lv_canvas_set_buffer(cv, px, PHONE_QR, PHONE_QR, LV_COLOR_FORMAT_RGB565); lv_obj_align(cv, LV_ALIGN_TOP_MID, 0, 78); }
    }
    lv_obj_t *b = text(s, MENU_APP_ADDRESS, &lv_font_montserrat_20, 260); lv_obj_align(b, LV_ALIGN_TOP_MID, 0, 78 + PHONE_QR + 5);
    lv_obj_t *c = text(s, MENU_PHONE_BRING, &lv_font_montserrat_18, 260); lv_obj_align(c, LV_ALIGN_TOP_MID, 0, 78 + PHONE_QR + 31);
    if (board_has(HAS_MIC)) side_circle(s, true, false, STY_SIDE_Y, MENU_PHONE_SOUND, LIGHT, NAVY, listen_seed_phone); side_circle(s, false, false, STY_SIDE_Y, MENU_PHONE_TYPE, LIGHT, NAVY, type_phone);
    add_back(s, screen_create); guide_here(GD_S_SCREEN_CREATE_PHONE); show(s); scr_bg = was_bg; scr_ink = was_ink;
}
static void screen_have(lv_event_t *e) {                  /* I have a seed phrase: bring its seed */
    wal_next[0] = 0; seed_made_here = false;
    const menu_do does[] = { { "type_text", screen_free_text, 1 }, { "type_words", type_have }, { "sound", board_has(HAS_MIC) ? listen_seed : NULL }, { "hear_watch", board_has(HAS_MIC) && !wal_adding ? listen_watch : NULL }, { "sd", sd_check() && card_copies_any() ? load_from_card : NULL } };   /* type_words: a 12 to 24 word mnemonic phrase */
    static EXT_RAM_BSS_ATTR menu_item it[6]; int n = menu_from("have", does, MENU_N(does), it, 5); it[n++] = menu_back(wal_adding ? screen_another : go_home);
    lv_obj_t *s = new_screen(); page_is(s, screen_have);
    marble_menu(s, menu_title("have"), it, n, W_MAKING_BRING_SEED_FROM_PAPER);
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
    if (!down && quick_showing()) { look_tx = quick_side() * STY_TOP_LOOK_X; look_ty = STY_TOP_LOOK_Y; eye_next = now + 300; }
    else if (!down && guide_looks(&look_tx, &look_ty)) eye_next = now + 400;   /* as the guide he looks at what he speaks of */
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
/* The rest of him: eyebrows, eyelashes, a nose and a mouth, each on or off under Settings > Display > Screensaver.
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
QUICK static void him_into(lv_event_t *e, const him_pic *p, lv_opa_t opa) {
    lv_layer_t *l = lv_event_get_layer(e); lv_area_t a; if (l->color_format != LV_COLOR_FORMAT_RGB565 || opa < 8 || !him_covers(p, &a) || !lv_area_intersect(&a, &a, &l->_clip_area)) return;
    while (l->draw_task_head) { lv_draw_dispatch_wait_for_request(); lv_draw_dispatch(); }   /* what lies under him is there first */
    const int st = (int)(l->draw_buf->header.stride / 2); uint16_t *out = (uint16_t *)l->draw_buf->data + (a.y1 - l->buf_area.y1) * st + (a.x1 - l->buf_area.x1);
    if (opa >= LV_OPA_MAX) { him_rows(p, out, st, a.x1, a.y1, a.x2, a.y2); return; }
    static uint16_t row[2 * LCD_R]; const int w = lv_area_get_width(&a);
    for (int y = a.y1; y <= a.y2; y++, out += st) {
        memcpy(row, out, 2 * (size_t)w); him_rows(p, row, w, a.x1, y, a.x2, y);
        for (int i = 0; i < w; i++) if (row[i] != out[i]) out[i] = lv_color_16_16_mix(row[i], out[i], opa);
    }
}
static float bar_open;                                      /* how far he is stretched out into a bar */
static void him_draw(lv_event_t *e) {
    if (face_off() || (!him_p && !(him_p = him_new(false)))) return;
    if (him_new_p) { him_new_p = false; const him_has h = him_face_has(); him_clock_away(bar_open > .02f); him_begin(him_p, eye_ink, eye_bg); him_face(him_p, him_x, eye_at, eye_r, &him_was, h, !h.brow && !h.lash && !h.nose && !h.mouth && !him_c); him_finish(him_p); }
    him_into(e, him_p, LV_OPA_COVER);
}
static void him_worn_draw(lv_event_t *e) {
    if (face_off() || (!him_cp && !(him_cp = him_new(false)))) return;
    if (him_new_c) { him_new_c = false; him_begin(him_cp, eye_ink, eye_bg); him_dressed(him_cp, him_x, eye_at, eye_r, him_wears(), him_face_has(), &him_was); him_finish(him_cp); }
    him_into(e, him_cp, him_worn_opa);
}
static void him_again(void) { him_new_p = true; if (him_o) lv_obj_invalidate(him_o); }
static void him_look_again(void) {                          /* drawn anew when anything about him is another than it was */
    const him_pose q = him_now(); if (!memcmp(&q, &him_was, sizeof q)) return;
    const bool lips = q.mc != him_was.mc || q.mo != him_was.mo; him_was = q; him_again(); if (him_c && lips) { him_new_c = true; lv_obj_invalidate(him_c); }   /* his bow tie makes way for an open mouth */
}
/* The eyes sleep while the screen is dimmed or the screensaver runs: the lids close slowly, and open
   quickly on the waking touch */
static lv_obj_t *bar_o, *bar_l; static bool bar_want; static uint32_t home_at;   /* the bar he stretches out into, further down; home_at: when Home opened */
static int sleep_stage; static uint32_t eye_last; static bool eyes_asleep;   /* eye_blink: when a blink began, 0 for none */    /* eyes_asleep: set by sleep_check */
static void him_step(uint32_t gone);
static bool eyes_where(float *x, float *y, const float **own) {
    if (him_o && !face_off()) { *x = him_x; *y = eye_at; static float w[2]; if (face_mood != MOOD_REST && face_mood != MOOD_HEAR) { w[0] = MOODS[face_mood].px; w[1] = MOODS[face_mood].py; *own = w; } return true; }
    return false;
}
static void him_guides(uint32_t ms); static bool guide_busy(void), gd_talks_here(void); static void top_step(float dt), top_here(lv_obj_t *s);
static void eye_tick(lv_timer_t *t) {
    if (show_on()) { eye_last = lv_tick_get(); return; }     /* his show has his eyes */
    him_guides(LV_MIN(lv_tick_elaps(eye_last), 100u));
    const bool him = him_o != NULL; if (!him && !fm.on && !guide_busy()) { if (lv_tick_elaps(eye_last) > 5000) { lv_timer_delete(eye_timer); eye_timer = NULL; } return; }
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
    if (!fm.on) top_step(gone / 1000.0f);
    if (him && !fm.on) him_step(gone);                      /* on the way film.c draws his eyes */
    if (!sleepy) look_step(gone);
    if (him && !fm.on) him_look_again();
}
static void eyes_again(void) { if (eye_timer) eye_tick(eye_timer); }   /* at once, as he looks now */
static lv_obj_t *him_stands(void) { return him_light ? him_o : NULL; }   /* on a circle */
static lv_obj_t *him_on(lv_obj_t *s) { return him_o && lv_obj_get_screen(him_o) == s ? him_o : NULL; }   /* he, when he is on that screen */
static eyes_t eyes_here(void) { return (eyes_t){ lv_obj_get_screen(him_o), him_x, eye_at, eye_r, eye_ink, eye_bg, him_c != NULL }; }
/* There is one of him: when a page changes, or the words on it do, he goes from where he is to where he belongs. gl: that way on a page that is up; on the way from page to page film.c's pictures are without him and
   he is drawn over them, by where fe says he comes from and goes to. A page without room for him he leaves over the top edge, and comes back from there */
static struct { bool on, out; eyes_t from, to; uint32_t t0; lv_timer_t *t; } hg; static bool gl_puts;
static eyes_t eyes_away(eyes_t e) { e.y = -2 * e.r - 6; return e; }
static void him_put(int cx, int cy, int r), him_make(lv_obj_t *s, int cx, int cy, int r), him_off(void); static bool hv_bare;
static bool is_home(lv_obj_t *s) { return s == mm_scr && mm_items == home_items_now(); }
static void him_stays(void) { hg.on = hg.out = false; if (hg.t) { lv_timer_delete(hg.t); hg.t = NULL; } }
static void glide_step(lv_timer_t *t) {
    if (!him_o || lv_obj_get_screen(him_o) != hg.to.s) { him_stays(); return; } if (fm.on) { if (hg.out) him_stays(); else him_put((int)lrintf(hg.to.x), (int)lrintf(hg.to.y), (int)lrintf(hg.to.r)); return; }   /* cut short: he is where he belongs, not where he was on the way */
    const float u = LV_MIN(1.0f, lv_tick_elaps(hg.t0) / (float)STY_HOVER_GLIDE_MS), e = ease_soft(u); gl_puts = true; him_put((int)lrintf(mixf(hg.from.x, hg.to.x, e)), (int)lrintf(mixf(hg.from.y, hg.to.y, e)), (int)lrintf(mixf(hg.from.r, hg.to.r, e))); gl_puts = false; if (u < 1) return; if (hg.out) him_off(); else him_stays();
}
static void him_glides(eyes_t from) {                       /* he is where he belongs: from there to here, on the page that is up */
    if (!him_o || face_off() || eyes_asleep) return; him_stays(); hg.from = from; hg.to = eyes_here(); if (fabsf(hg.from.x - hg.to.x) + fabsf(hg.from.y - hg.to.y) + fabsf(hg.from.r - hg.to.r) < 1.5f) return;
    hg.on = true; hg.t0 = lv_tick_get(); hg.t = lv_timer_create(glide_step, 16, NULL); glide_step(NULL);
}
static void him_goes(lv_obj_t *s, eyes_t from) {             /* a page without room for him came up with no way there: he leaves it over the top edge */
    if (him_o || face_off() || eyes_asleep || !ROOMY) return; him_make(s, (int)from.x, (int)from.y, (int)from.r); hv_bare = true; eye_ink = from.ink; eye_bg = from.bg; him_glides(from); hg.from = from; hg.to = eyes_away(from); hg.to.s = s; hg.on = hg.out = true; hg.t0 = lv_tick_get(); if (!hg.t) hg.t = lv_timer_create(glide_step, 16, NULL);
}
static struct { bool was, is, on, laid; eyes_t from, to, now; float k0; bool dressed; int edge; } fe;   /* was, is: the page he comes from and the one he goes to have him; now: where he is; k0: how much of the page's way was over when it was known where he goes; laid: he is in the new page's picture by now */
static bool eyes_seen(lv_obj_t *s) { return him_on(s) && !face_off() && !lv_obj_has_flag(him_o, LV_OBJ_FLAG_HIDDEN); }
static float film_way(void) { return LV_CLAMP(0.0f, fm.up ? 1 - fm.w.p : fm.w.p, 1.0f); }
static void eyes_leave(lv_obj_t *s) {                       /* the page that he comes from: he may be on the next one by now */
    memset(&fe, 0, sizeof fe); if (eyes_seen(s)) { fe.was = true; fe.from = eyes_here(); } else if (!him_on(s) && hv_at.s == s && !face_off()) { fe.was = true; fe.from = hv_at; fe.from.worn = hv_worn == s; } hv_at.s = hv_worn = NULL; him_stays(); fe.now = fe.to = fe.from;
}
static void eyes_out_of(lv_obj_t *s, uint16_t *px, const eyes_t *e) {   /* that page's picture without him */
    lv_obj_t *hid[2] = { eyes_seen(s) ? him_o : NULL, him_c && lv_obj_get_screen(him_c) == s ? him_c : NULL }; const him_has h = him_face_has(); const unsigned on = e->worn ? him_wears() : 0;
    const int y0 = LV_MAX(0, (int)(e->y - (him_up(h, on) + .5f) * e->r) - 5), y1 = LV_MIN(FILM_W, (int)(e->y + (him_down(h, on) + 1.2f) * e->r) + 6); if (y1 <= y0) return;
    lv_color_t top, low; film_page(s, &top, &low); if (lv_obj_get_style_bg_image_src(s, 0) == &sheen_img) sheen_fill(top, low); hides(hid, 2, true); rows_of(s, px, y0, y1 - y0); hides(hid, 2, false);
}
static void eyes_come(lv_obj_t *s) {                        /* and the one he goes to */
    fe.is = eyes_seen(s); if (fe.is) { fe.to = eyes_here(); if (!fe.was) { fe.now = eyes_away(fe.to); fe.was = true; } } else if (fe.was) fe.to = eyes_away(fe.now); fe.from = fe.now; fe.k0 = LV_MIN(film_way(), .98f); fe.laid = false;
}
/* Whether he is over the page that he goes to by now: he has the colours of what is under him */
static float eyes_over(float x, float y) {   /* more than 0: how far in */
    if (fm.turns) return film_way() - .5f; const film_grow *const g = &fm.f->grow; const float w = x - LCD_R, in = fm.g.on ? g->on ? g->r - hypotf(x - g->x, y - g->y) : fm.w.p >= 1 ? 99 : -99 : LCD_R + fm.f->top.dy + sqrtf(LV_MAX(0.0f, LCD_F * LCD_F - w * w)) - y; return fm.up ? -in : in;
}
static void eyes_move(void) {                               /* for the next picture on the way */
    fe.on = fe.was && !fe.laid && !face_off() && (him_p || (him_p = him_new(false))); if (!fe.on) return; const float t = fm.known ? ease_soft(LV_CLAMP(0.0f, (film_way() - fe.k0) / (1 - fe.k0), 1.0f)) : 0; const eyes_t *const a = &fe.from, *const b = &fe.to;
    fe.now = (eyes_t){ NULL, mixf(a->x, b->x, t), mixf(a->y, b->y, t), mixf(a->r, b->r, t), a->ink, a->bg, t < .5f ? a->worn : b->worn }; if (fm.known && eyes_over(fe.now.x, fe.now.y) > 0) { fe.now.ink = b->ink; fe.now.bg = b->bg; } fe.edge = 0;
    if (sheet_is() && fm.known) {                           /* the sheet comes down over him, and has him at its own top once it is nearly down: he never crosses the circles that lie on it */
        const float s = LV_CLAMP(0.0f, fm.w.p, 1.0f); const eyes_t *const its = fm.up ? a : b, *const page = fm.up ? b : a; fe.now = *(s > STY_SHEET_EYES ? its : page);
        if (s > STY_SHEET_EYES) fe.now.y = mixf(eyes_away(*its).y, its->y, ease_soft((s - STY_SHEET_EYES) / (1 - STY_SHEET_EYES))); else { const float w = fe.now.x - LCD_R; fe.edge = LV_MAX(0, (int)lrintf(LCD_R + fm.f->top.dy + sqrtf(LV_MAX(0.0f, LCD_F * LCD_F - w * w)))); }
    }
    const him_has h = him_face_has(); const him_pose q = him_now(); him_new_p = him_new_c = true; fe.dressed = fe.now.worn && (him_cp || (him_cp = him_new(false)));
    him_begin(him_p, fe.now.ink, fe.now.bg); him_face(him_p, fe.now.x, fe.now.y, fe.now.r, &q, h, !h.brow && !h.lash && !h.nose && !h.mouth && !fe.dressed); him_finish(him_p);
    if (fe.dressed) { him_begin(him_cp, fe.now.ink, fe.now.bg); him_dressed(him_cp, fe.now.x, fe.now.y, fe.now.r, him_wears(), h, &q); him_finish(him_cp); }
}
static const eyes_t *eyes_from(void) { return fe.was ? &fe.from : NULL; }
static lv_obj_t *him_hides(lv_obj_t *s, int k) { return !eyes_seen(s) ? NULL : !k ? him_o : him_c && lv_obj_get_screen(him_c) == s && !lv_obj_has_flag(him_c, LV_OBJ_FLAG_HIDDEN) ? him_c : NULL; }
static void eyes_part(const him_pic *p, uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* on both cores at once: only reads */
    lv_area_t a; if (!him_covers(p, &a)) return; a.x1 = LV_MAX(a.x1, x1); a.y1 = LV_MAX(a.y1, y1); a.x2 = LV_MIN(a.x2, x2); a.y2 = LV_MIN(a.y2, y2); if (a.x1 <= a.x2 && a.y1 <= a.y2) him_rows(p, px + (a.y1 - y1) * stride + a.x1 - x1, stride, a.x1, a.y1, a.x2, a.y2);
}
QUICK static void eyes_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) { if (!fe.on) return; if (y1 < fe.edge) { px += (fe.edge - y1) * stride; y1 = fe.edge; if (y1 > y2) return; } if (fe.dressed) eyes_part(him_cp, px, stride, x1, y1, x2, y2); eyes_part(him_p, px, stride, x1, y1, x2, y2); }
static void eyes_land(void) {                               /* the page is there and its circles still fall: he belongs behind them, so he is in its picture from now on */
    if (fe.laid || !fe.is || !fm.to || !him_on(fm.to) || !fm.shot[1].px || fm.shot[1].row) return; fe.laid = true; lv_obj_t *hid[24]; const int n = mm_loose_ones(hid); int k = 0; for (int i = 0; i < n; i++) if (hid[i] != him_o) hid[k++] = hid[i]; lv_area_t a; lv_obj_get_coords(him_c ? him_c : him_o, &a); const scene_t *const q = &fm.q[1]; if (lv_obj_get_style_bg_image_src(fm.to, 0) == &sheen_img) sheen_fill(q->top, q->low);
    const int y0 = LV_MAX(0, a.y1), y1 = LV_MIN(FILM_W, a.y2 + 1); if (y1 <= y0) return; him_was = him_now(); him_new_p = him_new_c = true; hides(hid, k, true); rows_of(fm.to, fm.shot[1].px, y0, y1 - y0); hides(hid, k, false);
}
static void eyes_on(void) { if (!eye_timer) { eye_last = lv_tick_get(); eye_timer = lv_timer_create(eye_tick, 33, NULL); } }
static void him_gone(lv_event_t *e) {
    lv_obj_t *o = lv_event_get_target(e); if (o == him_c) { him_c = NULL; if (!ROOMY) { him_free(him_cp); him_cp = NULL; } } if (o != him_o) return;   /* the list of what he wears takes 22 KB, and only Home has it */
   
    him_o = NULL; bar_o = bar_l = NULL; bar_open = 0; bar_want = false;
}
static void him_box(lv_obj_t *o, float cx, float cy, float r, unsigned on) {   /* the part of the screen he can take there */
    const him_has h = him_face_has(); const int w = (int)ceilf((LV_MAX(him_out(on), 2 * STY_FACE_APART + .6f) + .5f) * r) + 3, up = (int)ceilf((him_up(h, on) + .5f) * r) + 3, low = (int)ceilf((him_down(h, on) + (on ? 1.2f : .5f)) * r) + 3;
    int W = w, U = up, L = low; if (him_clock_is()) { float cw, chh; him_clock_box(him_clock_is() > 1 ? LV_MIN(r, (float)STY_LIVE_SMALL_UNIT) : r, &cw, &chh); W = LV_MAX(W, (int)ceilf(cw) + 4); if (him_clock_is() > 1) L = LV_MAX(L, (int)ceilf(him_clock_low(r, h)) + 4); else { U = LV_MAX(U, (int)ceilf(chh) + 4); L = LV_MAX(L, (int)ceilf(chh) + 4); } }   /* the time in his place, or under him */
    lv_obj_set_size(o, 2 * W, U + L); lv_obj_set_pos(o, (int)lrintf(cx) - W, (int)lrintf(cy) - U); lv_obj_invalidate(o);
}
static void him_fits(void) { if (him_o && eye_r > 0 && !hg.on) him_box(him_o, him_x, eye_at, eye_r, 0); }   /* the time has come under him, or gone, or is another size */
/* Puts him there, at that size: his eyes' middle at cx, cy and an eye r across to its edge. */
static void him_put(int cx, int cy, int r) {
    if (!gl_puts) him_stays(); if (!him_o || (r == eye_r && cy == eye_at && cx == him_x)) return;
    him_x = cx; eye_at = cy; eye_r = r; him_was = him_now(); him_new_p = true; him_box(him_o, cx, cy, r, 0); if (him_c) { him_new_c = true; him_box(him_c, cx, cy, r, him_wears()); }   /* all he has on goes with him: he is one */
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
static bool smile_begin(lv_color_t ink, lv_color_t page) { if (!him_p && !(him_p = him_new(false))) return false; him_new_p = true; him_begin(him_p, ink, page); return true; }   /* made anew each time, in the list of his face, which is then made anew too */
static void smile_done(lv_event_t *e, lv_opa_t opa) { him_finish(him_p); him_into(e, him_p, opa); }
static void home_gone(lv_event_t *e) { if (lv_event_get_target(e) == smi.scr) smi.scr = NULL; }
static void home_arc(lv_obj_t *s) {                         /* Home has no arc: what sticks out at an edge can be pulled there, and nothing comes up from below on Home */
    arc.bare = true; lv_obj_add_flag(arc.o, LV_OBJ_FLAG_HIDDEN); if (smi.scr != s) lv_obj_add_event_cb(s, home_gone, LV_EVENT_DELETE, NULL); smi.scr = s; smi.ink = LIGHT; smi.page = NAVY; top_here(s);
}
static bool smi_named(void), gd_open_here(void), gd_to_come(void);
/* The top of Home: a home bar turned over, which says that something comes from there and rests after a while, and an arrow while he says so. shared/styles.js home_top; topBar() and pullSign() in js/circle.js */
/* tp, at: seconds since the arrow came, sign: how much of that shows; said: he has said it since the start; due: the sheet is to show itself; known: it was pulled down before */
#define TOP_W 236                                          /* room for the bar, and for the arrow under it */
#define TOP_H 84
static void pulled_once(void) { if (tp.known) return; tp.known = 1; setting_save_int("pulled", 1); }
static bool gd_pulls(void) { return !tp.known && !tp.said; }
static void top_bar(lv_event_t *e, lv_color_t ink, lv_color_t page, float up) {
    lv_layer_t *l = lv_event_get_layer(e); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; if (l->color_format != LV_COLOR_FORMAT_RGB565) return; const int w = l->draw_buf->header.stride / 2;
    for (int y = c->y1; y <= c->y2 && y < TOP_H; y++) home_bar_rows((uint16_t *)l->draw_buf->data + (y - b->y1) * w + c->x1 - b->x1, w, c->x1, 2 * LCD_R - 1 - y, c->x2, 2 * LCD_R - 1 - y, ink, page, up, 0, 1, -1);
}
static void top_draw(lv_event_t *e) {
    if (hb.much > .001f) top_bar(e, smi.ink, smi.page, ease_soft(hb.much));
    if (tp.sign <= .01f || !smile_begin(smi.ink, smi.page)) return;
    const float u = fmodf(tp.at, STY_TOP_ARROW_S) / STY_TOP_ARROW_S, y = LCD_R + mixf(STY_TOP_ARROW_Y0, STY_TOP_ARROW_Y1, ease_soft(u * 1.3f)), h = STY_TOP_ARROW_HEAD0, much = tp.sign * LV_MIN(1.0f, u * 5) * (u > .8f ? (1 - u) * 5 : 1);
    him_line(him_p, (const float[2][2]){ { LCD_R, y + STY_TOP_ARROW_SHAFT0 }, { LCD_R, y + STY_TOP_ARROW_SHAFT1 } }, 2, STY_TOP_ARROW_LINE, HIM_INK); him_line(him_p, (const float[3][2]){ { LCD_R - h, y + STY_TOP_ARROW_HEAD1 }, { LCD_R, y + STY_TOP_ARROW_HEAD2 }, { LCD_R + h, y + STY_TOP_ARROW_HEAD1 } }, 3, STY_TOP_ARROW_LINE, HIM_INK); smile_done(e, (lv_opa_t)(255 * much));
}
static void top_here(lv_obj_t *s) { lv_obj_t *const o = smi.top = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(o, LCD_R - TOP_W / 2, 0); lv_obj_set_size(o, TOP_W, TOP_H); lv_obj_add_event_cb(o, top_draw, LV_EVENT_DRAW_MAIN, NULL); tp.at = tp.sign = 0; }
static bool top_hides(void) { return fs_t0 || tp.due || quick_showing(); }
static lv_obj_t *top_now(void) { return smi.scr && smi.scr == lv_screen_active() ? smi.top : NULL; }
static bool top_quiet(void) { const int p = guide_is()->phase; return !fs_t0 && !show_on() && !arr.timer && !mm_glide_ms && !mm_falling && !mm_handed && !mm_dragging && !sleep_stage && !bar_o && !pull.on && !low.on && (p == GUIDE_OFF || p == GUIDE_IDLE); }
static void top_step(float dt) {
    if (!smi.scr || smi.scr != lv_screen_active()) return; if (tp.due && top_quiet()) tp.due = false;   /* the sheet no longer shows itself before he has spoken of it */
    const float sign = tp.sign; const bool named = smi_named(); if (named) tp.said = true;
    tp.sign = LV_CLAMP(0.0f, tp.sign + (named ? dt : -dt) * 5, 1.0f); tp.at = tp.sign > 0 ? tp.at + dt : 0; if (!named) tp.hang = STY_TOP_HANG_AFTER_S;
    else if (tp.at >= tp.hang && !quick_showing() && !fm.on && !pull.on && !low.on && !arr.timer && !mm_dragging && !sleep_stage) { tp.hang = tp.at + STY_TOP_HANG_EVERY_S; quick_shows(); }   /* with the arrow, each time he says it */
    if (tp.sign != sign || tp.sign > 0) lv_obj_invalidate(smi.top);
}
static void hv_keep(void);
static void him_unclothe(void) { if (!him_c) return; if (lv_obj_get_screen(him_c) == lv_screen_active()) hv_worn = lv_obj_get_screen(him_c); lv_obj_delete(him_c); }
static void him_off(void) { hv_keep(); hv_bare = false; him_stays(); if (him_o) lv_obj_delete(him_o); }
/* What he wears, on Home and on the Face page: shared/styles.js clothes. On Home it is behind the circles; while the bar is open it is put away. */
static void him_clothe(lv_obj_t *s) {
    him_unclothe(); if (!him_wears()) return;
    him_c = him_layer(s, him_worn_draw); him_worn_opa = LV_OPA_COVER; him_new_c = true; him_box(him_c, him_x, eye_at, eye_r, him_wears()); lv_obj_move_to_index(him_c, 0); him_again();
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
static int him_over(lv_obj_t *s, int mood) { home_logo(s, LCD_R, (int)STY_FACE_EYE_Y); face_mood = mood; return (int)lrintf(him_y0 + face_low() * him_r0) + 2 + EYES_GAP; }

/* ---------------- the bar he stretches out into ----------------
   His face and a few words in one pill, from
   shared/styles.js face.bar, as js/circle-face.js bar() draws it: news on Home, and what goes on while the puck listens. It never covers a title, a marble
   or anything to read: on Home it waits until the marbles are out of its way and shuts if one comes, and while listening it stands in the line's place. */
static float bar_cx, bar_my, bar_wide, bar_hh; static uint32_t bar_at; static char bar_say[40]; static int bar_e;
static char news[40]; static int news_mood; static uint32_t news_t;
static float bar_face(float e) { return face_off() ? (STY_FACE_BAR_PAD - 2 * STY_FACE_BAR_GAP) / 2 : STY_FACE_BAR_FACE_W * e; }   /* how much of a bar is his; without him the words stand in its middle */
static float bar_mix(float a, float b) { return a + (b - a) * bar_open; }
static void bar_draw(lv_event_t *e) {                       /* its edge */
    lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); a.x1 += 3; a.x2 -= 3; a.y1 += 3; a.y2 -= 3;
    lv_draw_rect_dsc_t b; lv_draw_rect_dsc_init(&b); b.bg_opa = LV_OPA_TRANSP; b.radius = LV_RADIUS_CIRCLE; b.border_width = LV_MAX(1, (int)lrintf(STY_FACE_BAR_LINE)); b.border_color = eye_ink; b.border_opa = (lv_opa_t)(255 * lid_cover(bar_open * 1.5f)); lv_draw_rect(lv_event_get_layer(e), &b, &a);
}
static void bar_lay(void) {                                 /* the pill, the words and him, as far open as it is now */
    const float e = bar_mix(him_r0, bar_e), fw = bar_face(e), span = face_top() + face_low(), full = bar_face(bar_e) + lv_obj_get_width(bar_l) + STY_FACE_BAR_PAD,
                w = bar_mix(fw + 6, full), h = bar_mix(LV_MIN(bar_hh, span * e + 6), bar_hh),
                y = bar_mix(him_y0 + (face_low() - face_top()) / 2 * him_r0, bar_my), x = bar_mix(him_x0, bar_cx) - w / 2;
    lv_obj_set_size(bar_o, (int)lrintf(w) + 6, (int)lrintf(h) + 6); lv_obj_set_pos(bar_o, (int)lrintf(x) - 3, (int)lrintf(y - h / 2) - 3); lv_obj_invalidate(bar_o);
    lv_obj_set_pos(bar_l, (int)lrintf(x + fw + STY_FACE_BAR_GAP), (int)lrintf(y - lv_obj_get_height(bar_l) / 2.0f)); lv_obj_set_style_opa(bar_l, (lv_opa_t)(255 * lid_cover(bar_open * 4 - 3)), 0);
    him_put((int)lrintf(x + fw / 2 + bar_mix(3, 4)), (int)lrintf(y - (face_low() - face_top()) / 2 * e), LV_MAX(4, (int)lrintf(e)));
}
static bool bar_set(lv_obj_t *s, const char *t, float my, float h) {   /* the words, in the biggest letters that fit there; false when none do */
    static const lv_font_t *const step[] = { &lv_font_montserrat_18, &lv_font_montserrat_16 }; int k = 0, tw = 0;
    bar_e = (int)LV_MIN(STY_FACE_BAR_EYE_PX, STY_FACE_BAR_ROOM * h / STY_FACE_BAR_H / (face_top() + face_low()));
    for (; k < 2; k++) { const float all = (tw = text_w(t, step[k])) + bar_face(bar_e) + STY_FACE_BAR_PAD; if (head_room(mm_n, all, h, 4, &bar_cx, &my)) break; }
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
static void him_behind(void) { if (him_o) lv_obj_move_to_index(him_o, him_c ? 1 : 0); }   /* he is one piece: a circle that a finger takes over him passes in front of his eyes too */
static void face_logo(lv_obj_t *s) {                        /* him as he is set now, with what he wears: on Home and on the Face page */
    if (head_scr == s && head_eye > 0) {                    /* Home: in the middle, where the circles leave him room */
        him_unclothe(); him_off(); face_mood = MOOD_REST; face_now = pose_of(MOOD_REST); him_x0 = (int)lrintf(head_at.x); him_y0 = (int)lrintf(head_at.y); him_r0 = (int)lrintf(head_eye); him_make(s, him_x0, him_y0, him_r0); him_clothe(s); him_behind(); return;
    }
    him_worn = true; home_logo(s, LCD_R, (int)STY_FACE_EYE_Y); him_clothe(s); him_worn = false; him_behind();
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
    const int buds = setting_int("buds", -1); if (buds >= 0) { if (setting_int("ears", -1) < 0) setting_save_int("ears", buds > 0); setting_erase("buds"); }   /* until 1.1.535 his ears came with ear buds in them */
    static const char *const SHOW[2] = { "show_buds", "show_headphones" }; for (int i = 0; i < 2; i++) if (setting_int(SHOW[i], -1) >= 0) setting_erase(SHOW[i]);
    bool been = setting_int("smile", -1) >= 0; int v[F_N]; for (int i = 0; i < F_N; i++) { v[i] = setting_int(FACE_KEY[i], -1); been |= v[i] >= 0 && i != F_HANDS; }
    if (v[F_HANDS] >= 0) face_set[F_HANDS] = v[F_HANDS] > 0; av_who = LV_CLAMP(0, setting_int("av_who", SET_DEF_AV_WHO), MENU_FACE_WHO_N - 1); saver_him = setting_int("show_face", SET_DEF_SHOW_FACE) != 0; av_parts = setting_int("av_parts", SET_DEF_AV_PARTS); own_eyes();
    set_clock = setting_int("show_clock", SET_DEF_SHOW_CLOCK) != 0; clock_face = LV_CLAMP(0, setting_int("clock_face", SET_DEF_CLOCK_FACE), MENU_CLOCKS_N - 1); clock_secs = LV_CLAMP(1, setting_int("secs", SET_DEF_SECS), MENU_CLOCK_SECS_N - 1); set_secs = setting_int("show_secs", SET_DEF_SHOW_SECS) != 0; clock_glide = setting_int("glide", SET_DEF_GLIDE) != 0;
    if (!been) return;
    for (int i = 0; i < F_HANDS; i++) face_set[i] = v[i] > 0;   /* the mouth's Smile of 1.1.424, a 2, is a mouth too */
    if (setting_int("smile", 0) == 1) { face_set[F_MOUTH] = 1; setting_save_int("smile", 0); face_keep(); }
}
/* ---------------- his eyes on every screen ----------------
   A screen with no
   face of its own has his two eyes, over whatever is there, shut while the screensaver is on. They have three places: near the top on the middle line, at the right on the middle line, and the very middle; a page has one of them as its own, the top
   if it says nothing else (hv_place). They are as big as the room lets them be and never cover a word: they get smaller first, then take the next of the three that is free, then stand on a circle; where that has no room they are wherever there is some. They choose once, when the page is laid out. On the way to another screen they stay in sight. Only his eyes,
   without what he wears. */
#define HV_C (MM_MAX + 24)                                   /* more than any page has */
typedef struct { float x1, y1, x2, y2; } hv_box;
static EXT_RAM_BSS_ATTR struct { hv_box b[72]; int n; struct { float x, y, r; uint32_t bg, ink; bool full; } c[HV_C]; int circles; float rim; } hv;   /* what is in the way: words and things; circles, and which of them have no room on them; how far out the glass is free */
static void hv_add(float x1, float y1, float x2, float y2) { if (hv.n < 72 && x2 > x1 && y2 > y1) hv.b[hv.n++] = (hv_box){ x1 - LCD_R, y1 - LCD_R, x2 - LCD_R, y2 - LCD_R }; }
static uint32_t hv_ask;                                      /* the event an object as large as the glass gets that draws words or things itself: it adds them */
static void hv_drawn(lv_obj_t *o, lv_event_cb_t adds) { if (!hv_ask) hv_ask = lv_event_register_id(); lv_obj_add_event_cb(o, adds, (lv_event_code_t)hv_ask, NULL); }
static void hv_ring(float x, float y, float r) { if (hv.circles < HV_C) { hv.c[hv.circles].x = x; hv.c[hv.circles].y = y; hv.c[hv.circles].full = true; hv.c[hv.circles++].r = r; } }
static void hv_words(lv_obj_t *l, const lv_area_t *in) {    /* only as wide as its words are */
    lv_area_t a; lv_obj_get_coords(l, &a); lv_point_t z; const int w = lv_area_get_width(&a); lv_text_get_size(&z, l == hv_own.l && lv_obj_get_screen(l) == hv_own.s ? hv_own.most : lv_label_get_text(l), lv_obj_get_style_text_font(l, 0), lv_obj_get_style_text_letter_space(l, 0), lv_obj_get_style_text_line_space(l, 0), LV_MAX(w, 1), LV_TEXT_FLAG_NONE);
    if (z.x < 8) z.x = LV_MIN(w, 60);                        /* nothing there yet */
    const int al = lv_obj_get_style_text_align(l, 0); const float x = al == LV_TEXT_ALIGN_CENTER ? (a.x1 + a.x2 + 1 - z.x) / 2.0f : al == LV_TEXT_ALIGN_RIGHT ? a.x2 + 1 - z.x : a.x1;
    hv_add(x, LV_MAX(a.y1, in->y1), x + z.x, LV_MIN(a.y2, in->y2) + 1);
}
static void hv_look(lv_obj_t *o, const lv_area_t *in, int deep) {
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) && !lv_obj_has_flag(o, WAITS)) return; if (hv_ask) lv_obj_send_event(o, (lv_event_code_t)hv_ask, NULL);
    lv_area_t a, k; lv_obj_get_coords(o, &a); if (!lv_area_intersect(&k, &a, in) && !(!deep && lv_obj_has_flag(o, ROUND_RESTS))) return;
    if (lv_obj_check_type(o, &lv_label_class)) { hv_words(o, in); return; }
    const int w = lv_area_get_width(&a), h = lv_area_get_height(&a); const int falls = !deep && lv_obj_has_flag(o, ROUND_RESTS) ? lands_at(o) - a.y1 : 0;
    if (lv_obj_check_type(o, &lv_arc_class)) {                /* a band along the rim, where it passes the top */
        const float from = lv_arc_get_bg_angle_start(o), to = lv_arc_get_bg_angle_end(o); if (w < 2 * LCD_R - 60 || (from <= to ? !(from < 315 && to > 225) : !(from < 315 || to > 225))) return;
        hv.rim = LV_MIN(hv.rim, w / 2.0f - lv_obj_get_style_arc_width(o, LV_PART_MAIN) - (lv_obj_has_flag(o, LV_OBJ_FLAG_CLICKABLE) ? 14 : 3)); return;   /* one to turn has a knob */
    }
    if (is_code(o) && w >= 2 * LCD_R) { hv_add(LCD_R - qr_side / 2, LCD_R - qr_side / 2 - code_up, LCD_R + qr_side / 2, LCD_R + qr_side / 2 - code_up); return; }   /* a code that fills the glass */
    if (lv_obj_get_style_radius(o, 0) == LV_RADIUS_CIRCLE && w == h && w >= 24 && (lv_obj_get_style_bg_opa(o, 0) > 100 || lv_obj_has_flag(o, IS_BALL)) && hv.circles < HV_C) {
        hv.c[hv.circles].x = (a.x1 + a.x2 + 1) / 2.0f - LCD_R; hv.c[hv.circles].y = (a.y1 + a.y2 + 1) / 2.0f - LCD_R + falls; hv.c[hv.circles].r = w / 2.0f; hv.c[hv.circles].bg = lv_color_to_u32(own_bg(o)) & 0xFFFFFF; hv.c[hv.circles++].ink = lv_color_to_u32(lv_obj_get_style_text_color(o, 0)) & 0xFFFFFF;
    } else if (w < 2 * LCD_R - 4 && (!lv_obj_get_child_count(o) || lv_obj_get_style_bg_opa(o, 0) > 100 || lv_obj_check_type(o, &lv_canvas_class) || lv_obj_check_type(o, &lv_image_class))) { hv_add(k.x1, k.y1, k.x2 + 1, k.y2 + 1); return; }
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_SCROLLABLE) && w < 2 * LCD_R - 4 && lv_obj_get_scroll_bottom(o) + lv_obj_get_scroll_top(o) > 4) { hv_add(k.x1, k.y1, k.x2 + 1, k.y2 + 1); return; }   /* its words go by there */
    if (deep < 4 && !falls) for (uint32_t i = 0; i < lv_obj_get_child_count(o); i++) hv_look(lv_obj_get_child(o, (int32_t)i), &k, deep + 1);
}
typedef struct { float w, up, down; bool round; } hv_piece;   /* what stands there, round the middle of his eyes: half as wide, how far up, how far down; round: only his two eyes, whose corners are free */
static hv_piece hv_shape(float r) {                           /* hvShape in js/circle.js */
    const float two = (STY_FACE_APART + 1) * r; float w, h; if (!him_clock_is()) return (hv_piece){ two, r, r, true };
    if (him_clock_is() < 2) { him_clock_box(r, &w, &h); return (hv_piece){ w, h, h, false }; } const float e = LV_MIN(r, (float)STY_LIVE_SMALL_UNIT); him_clock_box(e, &w, &h); return (hv_piece){ LV_MAX(two, w), r, r + STY_LIVE_SMALL_UNDER * e + 2 * h, false };
}
static float hv_free(float x, float Y, float r, bool over, int *on) {   /* how much room there is round them, or less than 0; over: they may stand on a circle, clear of its words */
    const hv_piece B = hv_shape(r); const float w = B.w, h = (B.up + B.down) / 2, y = Y + (B.down - B.up) / 2, cw = B.round ? r * .3f : 0, ch = B.round ? r * .2f : 0; float m = hv.rim - hypotf(fabsf(x) + w - cw, fabsf(y) + h - ch); *on = -1;
    for (int i = 0; i < hv.n && m > -1; i++) m = LV_MIN(m, LV_MAX(LV_MAX(hv.b[i].x1 - (x + w), x - w - hv.b[i].x2), LV_MAX(hv.b[i].y1 - (y + h), y - h - hv.b[i].y2)) - 2);
    for (int i = 0; i < hv.circles && m > -1; i++) {
        const float dx = hv.c[i].x - x, dy = hv.c[i].y - y, out = hypotf(LV_MAX(0.0f, fabsf(dx) - w), LV_MAX(0.0f, fabsf(dy) - h)) - hv.c[i].r - 2, in = hv.c[i].r - 9 - hypotf(fabsf(dx) + w - cw, fabsf(dy) + h - ch);
        if (over && in > 0 && !hv.c[i].full) { *on = i; m = LV_MIN(m, in); } else m = LV_MIN(m, out);
    }
    return m;
}
static float hv_room(float x, float y, float r, bool over, int *on) { const float m = hv_free(x, y, r, over, on); return LV_MIN(m, 9.0f); }   /* a little air is better than none; more than that is no better */
static bool hv_line(int g, float *X, float *Y, float *R, int *on) {   /* on the middle line: near the top, as big as they can be; else lower */
    static const struct { uint8_t from, to; bool over; int16_t low; } go[] = STY_HOVER_TRIES;
    for (int r = go[g].from; r >= go[g].to; r--) {
        float best = -1; int at;
        for (int y = -LCD_R + (int)ceilf(hv_shape(r).up) + 4; y <= go[g].low; y += 2) {
            const float m = hv_room(0, y, r, go[g].over, &at); if (m < 0) continue;
            const float v = m - (y + LCD_R) * .1f + 30; if (v > best) { best = v; *X = LCD_R; *Y = LCD_R + y; *R = r; *on = at; }
        }
        if (best >= 0) return true;
    }
    return false;
}
static bool hv_spot(int place, float *X, float *Y, float *R, int *on) {
    static const float at[2][2] = STY_HOVER_PLACES; static const uint8_t size[2] = STY_HOVER_PLACES_R; const float *const p = at[place - HV_RIGHT]; for (int r = size[0]; r >= size[1]; r--) if (hv_room(p[0], p[1], r, false, on) >= 0) { *X = LCD_R + p[0]; *Y = LCD_R + p[1]; *R = r; *on = -1; return true; } return false;
}
static bool hv_find(lv_obj_t *s, float *X, float *Y, float *R, int *on) {
    const int own = s == hv_own.s ? hv_own.place : HV_TOP; for (int k = -1; k <= HV_MIDDLE; k++) { const int place = k < 0 ? own : k; if (k == own) continue; if (place == HV_TOP ? hv_line(0, X, Y, R, on) : hv_spot(place, X, Y, R, on)) return true; }
    if (hv_line(1, X, Y, R, on)) return true;                /* on a circle */
    static const uint8_t any[2] = STY_HOVER_ANY;             /* no room there: the best place anywhere, near the top and the middle where it can be */
    for (int r = any[0]; r >= any[1]; r--) {
        float best = -1e9f; int at; for (int y = -LCD_R + (int)ceilf(hv_shape(r).up) + 4; y < LCD_R - (int)ceilf(hv_shape(r).down); y += 3) for (int x = 0; x < LCD_R; x += 4) for (int k = 0; k < (x ? 2 : 1); k++) {
            const int q = k ? -x : x; const float m = hv_room(q, y, r, false, &at); if (m < 0) continue; const float v = m * 6 - x * .5f - (y + LCD_R) * .25f; if (v > best) { best = v; *X = LCD_R + q; *Y = LCD_R + y; *R = r; *on = at; }
        }
        if (best > -1e9f) return true;
    }
    return false;
}
static void him_turned(void) { if (him_light) { const lv_color_t c = eye_bg; eye_bg = eye_ink; eye_ink = c; } else { eye_bg = NAVY; eye_ink = LIGHT; } him_new_p = him_new_c = true; }   /* the page under him changed to light or dark */
static void hv_keep(void) { if (him_o && lv_obj_get_screen(him_o) == lv_screen_active()) hv_at = eyes_here(); }
static void hv_put(lv_obj_t *s) {                            /* a screen is made: if it has no face of its own, his eyes come over it */
    if (s == hv_none || (face_off() && !him_on(s))) { him_off(); him_unclothe(); return; }
    if (him_on(s) && !hv_bare) return;
    lv_obj_update_layout(s); memset(&hv, 0, sizeof hv); hv.rim = s == hv_own.s && hv_own.held ? LV_MIN(STY_HOVER_RIM, hv_own.held - 4) : STY_HOVER_RIM; const lv_area_t all = { 0, 0, 2 * LCD_R - 1, 2 * LCD_R - 1 };
    if (s == mm_scr) for (int i = 0; i < mm_n; i++) {        /* where its circles come to rest */
        const mm_ball *b = &mm[i]; if (b->sign) { hv_add(0, lay.y[i] - .17f * LCD_R, 2 * LCD_R, lay.y[i] + (STY_SIGNS_UNDER + .02f) * LCD_R); continue; }   /* among the signs his eyes would look like one of them */
        const float x = b->home ? b->sx : lay.x[i], y = b->home ? b->sy : lay.y[i], r = b->home ? DOME_R : lay.r[i];
        hv.c[hv.circles].x = x - LCD_R; hv.c[hv.circles].y = y - LCD_R; hv.c[hv.circles].r = r; hv.c[hv.circles].bg = b->bg; hv.c[hv.circles++].ink = b->ink;
        for (uint32_t k = 0; !b->home && k < lv_obj_get_child_count(b->b); k++) { lv_obj_t *l = lv_obj_get_child(b->b, (int32_t)k); lv_area_t a, p; lv_obj_get_coords(b->b, &p); lv_obj_get_coords(l, &a); const float dx = x - r - p.x1, dy = y - r - p.y1; hv_add(a.x1 + dx, a.y1 + dy, a.x2 + dx + 1, a.y2 + dy + 1); }
    }
    for (uint32_t i = 0; i < lv_obj_get_child_count(s); i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); bool ball = false; for (int k = 0; s == mm_scr && k < mm_n; k++) ball |= mm[k].b == o; if (ball || o == arc.o || o == him_o || o == him_c) continue; hv_look(o, &all, 0); }
    if (s == ap_scr) { hv_add(LCD_R - AP_BOX / 2, AP_TOP, LCD_R + AP_BOX / 2, AP_TOP + AP_BOX); hv_add(LCD_R - AP_W / 2, AP_TOP + AP_BOX, LCD_R + AP_W / 2, AP_TOP + AP_H); hv_add(LCD_R - 120, 0, LCD_R + 120, AP_TOP); }   /* the pages that glide by there */
    float x, y, r; int on; const bool here = s == lv_screen_active() && !fm.on, had = here && eyes_seen(s); him_off(); him_unclothe(); const eyes_t was = hv_at; if (here) hv_at.s = NULL;
    if (!hv_find(s, &x, &y, &r, &on)) {
        #ifdef MM_REPORT
        MM_REPORT(9, hv.n);                                 /* no room for him */
        #endif
        return;
    }
    const uint32_t bg = scr_bg, ink = scr_ink; const bool code = code_on;
    if (on >= 0) { scr_bg = hv.c[on].bg; scr_ink = hv.c[on].ink; code_on = false; }
    face_mood = MOOD_REST; face_now = pose_of(MOOD_REST); hv_bare = true; him_make(s, (int)lrintf(x), (int)lrintf(y), (int)r); if (on >= 0) { him_light = true; eye_bg = lv_color_hex(hv.c[on].bg); } else if (s == mm_scr) him_behind(); eyes_on();
    scr_bg = bg; scr_ink = ink; code_on = code; if (here) him_glides(had ? was : eyes_away(eyes_here()));
}

/* On the way: from where they were to where they are on the other screen */
static void hv_again(lv_obj_t *s) { if (s == lv_screen_active() && !fm.on) hv_put(s); }   /* the words on a page changed: his eyes find their place anew */
/* ---------------- he guides you ----------------
   Guide.c has the order of things, core/guide_data.h what he says, from the app's shared/guide.js, and guide_lv.c draws his words and his mouth. Here is what they
   need to know of the screens, and his eyes. A screen says with guide_here() which of his lines are its own. On a screen of circles he stands where its name is. What
   else is on a page waits for him: a code, a wheel or a story comes once he has spoken; a page of text goes down under him and comes up again.
   Off (Settings > Display > Show tips): every screen as it was without him. The place near the top is also where his eyes go to sleep. */
static struct {
    lv_obj_t *scr; int id; bool map, open, done, waits, home, lent, pale; eyes_t own; uint32_t page, ink;   /* the screen that was made last and which it is, -1 for one where he is quiet; its own colours */
    lv_obj_t *body; int body_y, body_h; float low;          /* a page of text: where it stands, and how far down it is, 0 to 1 */
    bool up; float x0, y0, r0; int eye; lv_obj_t *foot;     /* his eyes are on their way or there, and from where, and how big they get */
    float title;                                            /* how much of the name shows */
    uint32_t heard; bool told; uint8_t let_go;              /* listening: since when nothing has been heard, and has he said so; Hold to sign: how often it was let go */
} gd = { .id = -1, .title = 1 };
static int gd_id = -1; static uint8_t gd_seen[GD_SCREENS]; static bool gd_speaks(void) { return gd.waits; }
static bool guide_on(void) { return set_guide != 0; }
static void guide_here(int id) { gd_id = id; }              /* before show() */
static int gd_count(int id) { char k[8]; snprintf(k, sizeof k, "gd%d", id); if (gd_seen[id] <= GD_FIRST) setting_save_int(k, ++gd_seen[id]); return gd_seen[id]; }
static bool gd_has(int circle) { for (int i = 0; i < mm_n; i++) if (mm_items[i].id && !strcmp(mm_items[i].id, GD_CIRCLE_ID[circle])) return true; return false; }
static int gd_which(int circle) { for (int i = 0; i < mm_n; i++) if (mm_items[i].id && !strcmp(mm_items[i].id, GD_CIRCLE_ID[circle])) return i; return -1; }
static bool gd_quiet_press;                                 /* he was quiet when the finger came down */
static void fs_end(void) { if (!fs_t0 || mk.t1) return; fs_t0 = 0; if (mm_handed) arr.t0 -= STY_FIRST_CIRCLES + STY_MAP_DROP_MS; }   /* a press: all of the first screen is there at once */
static bool guide_talking(void) { const int p = guide_is()->phase; return gd.open && p >= GUIDE_WAIT && p <= GUIDE_BETWEEN; }
static void gd_press(lv_event_t *e) {                       /* any press, on anything: he makes way; a tap on his eyes or on the screen's name: he says it again */
    lv_indev_t *in = lv_event_get_target(e); lv_point_t p; lv_indev_get_point(in, &p); if (lv_event_get_code(e) == LV_EVENT_PRESSED) { bar_again(); tp.due = false; fs_end(); } if (!gd.open || fm.on || lv_screen_active() != gd.scr) return;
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
static bool gd_stays(void) { return gd.home && him_y0 - him_up(him_face_has(), him_wears()) * him_r0 >= LCD_R + GD_HOME_FOOT - 1; }   /* on Home he stays in the middle and the words stand over him; only where the circles leave no room for that does all of him go up, with all he has on */
static void gd_eyes(float u, float nod) {
    if (gd.pale && u <= .002f && !guide_talking()) { gd.pale = false; if (him_on(gd.scr)) { him_light = true; eye_ink = gd.own.ink; eye_bg = gd.own.bg; him_new_p = him_new_c = true; } }
    if (gd.lent && u <= .002f && !guide_talking() && gd.up) { gd.lent = gd.up = false; him_off(); return; }
    if (!him_on(gd.scr)) return;
    if (u > .002f && gd_stays()) { if (!gd.up) { gd.up = true; const eyes_t e = hg.on ? hg.to : eyes_here(); gd.x0 = e.x; gd.y0 = e.y; gd.r0 = e.r; } him_put((int)gd.x0, (int)lrintf(gd.y0 + nod * .5f), (int)gd.r0); return; }
    if (u <= 0.002f) { if (!gd.up) return; gd.up = false; him_put((int)gd.x0, (int)gd.y0, (int)gd.r0); return; }
    if (!gd.up) { gd.up = true; const eyes_t e = hg.on ? hg.to : eyes_here(); gd.x0 = e.x; gd.y0 = e.y; gd.r0 = e.r; }
    him_put((int)lrintf(mixf(gd.x0, LCD_R, u)), (int)lrintf(mixf(gd.y0, LCD_R + GD_EYES_Y, u) + nod), (int)lrintf(mixf(gd.r0, gd.eye, u)));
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
static bool smi_named(void) { return gd_talks_here() && guide_is()->line >= 0 && guide_is()->line == GD_PULL; }
static void lips_draw(lv_event_t *e, float x, float y, float r, const him_pose *q, float w, lv_color_t ink, lv_color_t page) { if (!smile_begin(ink, page)) return; him_mouth(him_p, x, y, r, q, w); smile_done(e, LV_OPA_COVER); }   /* only a mouth */
static void gd_lips(lv_event_t *e, float x, float y, float r, float mw, float mc, float mo) { if (face_off()) return; const him_pose q = { .mw = mw, .mc = mc, .mo = mo }; lips_draw(e, x, y, r, &q, GD_MOUTH_LINE, lv_color_hex(gd.ink), lv_color_hex(gd.page)); }   /* his small mouth */
static bool gd_spot(int circle, guide_circle *c) {          /* where his hand points */
    const int i = gd_which(circle); if (i < 0 || mm[i].home) return false;   /* Settings hangs over the top: the sign there shows it */
    *c = (guide_circle){ mm[i].x - LCD_R, mm[i].y - LCD_R, mm[i].r }; return true;
}
static void hand_put(lv_event_t *e, float x, float y, float turn, int side, float U, uint32_t ink, uint32_t page) {   /* the pointing hand */
    if (!him_p && !(him_p = him_new(false))) return; him_new_p = true; him_begin(him_p, lv_color_hex(ink), lv_color_hex(page)); show_hand(him_p, x, y, turn, side, U, 1, 1, 1); him_finish(him_p); him_into(e, him_p, LV_OPA_COVER);
}
static void gd_hand(lv_event_t *e, float x, float y, float turn, int side, float U) { hand_put(e, x, y, turn, side, U, gd.ink, gd.page); }
static bool gd_opens(void) {                                /* it has come to rest: he may speak. Not where a circle stands in his place */
    static guide_circle c[MM_MAX + 4]; int n = 0; lv_obj_t *const s = gd.scr; bool free_ = true;
    if (gd.map) for (int i = 0; i < mm_n; i++) c[n++] = mm[i].home ? (guide_circle){ mm[i].sx - LCD_R, mm[i].sy - LCD_R, DOME_R } : (guide_circle){ mm[i].x - LCD_R, mm[i].y - LCD_R, mm[i].r };
    else for (uint32_t i = 0; i < lv_obj_get_child_count(s) && n < MM_MAX; i++) { lv_obj_t *o = lv_obj_get_child(s, (int32_t)i); if (!gd_round(o) || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) continue; lv_area_t a; lv_obj_get_coords(o, &a); c[n++] = (guide_circle){ (a.x1 + a.x2 + 1) / 2.0f - LCD_R, (a.y1 + a.y2 + 1) / 2.0f - LCD_R, (a.x2 - a.x1 + 1) / 2.0f }; }
    for (gd.eye = GD_EYE_PX; gd.eye >= GD_EYE_LEAST; gd.eye--) { free_ = true; for (int i = 0; i < n; i++) free_ &= hypotf(LV_MAX(0.0f, fabsf(c[i].x) - (STY_FACE_APART + 1) * gd.eye), LV_MAX(0.0f, fabsf(c[i].y - GD_EYES_Y) - gd.eye)) >= c[i].r + 2; if (free_ || gd_stays()) { free_ = true; break; } }   /* smaller where a circle is near */
    gd.done = true; if (!free_) { gd_show_all(); return false; }
    if (!him_on(s)) { gd.lent = true; him_make(s, LCD_R, LCD_R + GD_EYES_Y, 2); eye_ink = lv_color_hex(gd.ink); eye_bg = lv_color_hex(gd.page); him_new_p = true; }   /* a screen without his eyes: they come with him and go again, never his mouth alone, and in the colours of his mouth and his words */
    else if (him_light && hv_bare) { gd.own = (eyes_t){ .ink = eye_ink, .bg = eye_bg }; gd.pale = true; him_light = false; eye_ink = lv_color_hex(gd.ink); eye_bg = lv_color_hex(gd.page); him_new_p = him_new_c = true; }   /* on a code's light page they have those colours only while he speaks */
    guide_open(gd.id, gd.home, arc.scr == s && !arc.own && !strcmp(arc.to.name, PAGE_HOME), (arc.scr == s && arc.own) || !gd.map, false);
    guide_lv_open(s, lv_color_hex(gd.ink), lv_color_hex(gd.page), c, n, gd_lips, gd_stays(), gd_stays() ? (float[]){ him_x, eye_at, eye_r } : (float[]){ LCD_R, LCD_R + GD_EYES_Y, gd.eye }); gd.open = true; gd.heard = lv_tick_get(); return true;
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
    if (!gd.open && gd.id >= 0 && !gd.done && !sleeps && !wake_due && !(gd.home && tp.due) && !arr.timer && !pull.on && !(gd.map && (mm_glide_ms || mm_gliding || mm_falling || mm_dragging || mm_handed)) && !(gd.home && (news[0] || bar_o))) gd_opens();
    if (gd.open) {
        if (guide_step(ms) && guide_lv_draw()) guide_press();
        static const guide_hand hand = { gd_spot, gd_hand }; guide_lv_hand(ms, &hand);
        const guide_now *g = guide_is(); const bool talks = guide_talking(); if (talks) lv_display_trigger_activity(NULL);   /* the light stays on while he speaks */
        him_talks = g->up > 0; if (gd.waits && !talks) gd_show_all();
        const float low = gd.body && talks ? 1 : 0; if (gd.low != low) { gd.low = low > gd.low ? LV_MIN(low, gd.low + ms / 350.0f) : LV_MAX(low, gd.low - ms / 350.0f); gd_body(); }
        gd_name(1 - 3 * g->up); static const int mood[5] = { MOOD_REST, MOOD_CARE, MOOD_GOOD, MOOD_HUH, MOOD_CALM }; if (gd.up && (hv_bare || gd.home)) face_mood = mood[guide_mood()];
        if ((gd.id == GD_S_SCREEN_LISTEN_A_PAYMENT || gd.id == GD_S_SCREEN_LISTEN_A_SEED) && !says.box && !gd.told && !talks) { if (lv_tick_elaps(gd.heard) > 10000) { gd.told = true; gd_event(GD_EV_QUIET); } } else if (talks) gd.heard = lv_tick_get();
        gd_eyes(g->up, g->nod);
    } else gd_eyes(0, 0);
}
static bool guide_looks(float *x, float *y) {
    if (!guide_talking()) return false;
    int c = -1; const int at = guide_look(&c); if (at < 0) return false;
    float tx = him_x, ty = eye_at; const float mid = LCD_R + STY_BAR_R * LCD_R;
    if (at == GD_LOOK_YOU) { *x = *y = 0; return true; }
    if (at == GD_LOOK_BACK || at == GD_LOOK_ACT) { tx = LCD_R; ty = mid; }
    else if (at == GD_LOOK_PAGE) { tx = LCD_R; ty = LCD_R + 60; }
    else if (at == GD_LOOK_CIRCLE && gd_which(c) >= 0) { const mm_ball *b = &mm[gd_which(c)]; tx = b->x; ty = b->y; }
    else { int n = 0; for (int i = 0; i < mm_n; i++) n += !mm[i].home; if (n && gd.map) { int k = (int)(lv_tick_get() / 700) % n; for (int i = 0; i < mm_n; i++) if (!mm[i].home && !k--) { tx = mm[i].x; ty = mm[i].y; } } else ty = LCD_R + 60; }
    const float dx = tx - him_x, dy = ty - eye_at, d = LV_MAX(1.0f, hypotf(dx, dy)); *x = dx / d; *y = dy / d; return true;
}
static void guide_let_go(void) { if (++gd.let_go == 2) { gd.let_go = 0; gd_event(GD_EV_LET_GO); } }
static void guide_flip(lv_event_t *e) { set_guide = !set_guide; setting_save_int("guide", set_guide); if (!set_guide) guide_shut(); else { tp.known = tp.said = 0; setting_save_int("pulled", 0); setting_save_int("slid", 0); setting_save_int("up_says", 0); } }
static void guide_begin(void) {
    static const guide_api api = { guide_on, gd_count, gd_has, gd_pulls, pad_up }; tp.known = setting_int("pulled", 0); guide_start(&api);
    for (int i = 0; i < GD_SCREENS; i++) { char k[8]; snprintf(k, sizeof k, "gd%d", i); gd_seen[i] = (uint8_t)LV_CLAMP(0, setting_int(k, 0), GD_FIRST + 1); }
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) { lv_indev_add_event_cb(in, low_ev, LV_EVENT_PRESSED, NULL); lv_indev_add_event_cb(in, gd_press, LV_EVENT_PRESSED, NULL); lv_indev_add_event_cb(in, gd_press, LV_EVENT_SHORT_CLICKED, NULL); }
}
static void seen_heard(char *t) {
    const bool ok = seen_take(t); if (ok) { setting_save_text("watch", t); amounts_forget(); for (int i = 0; i < AC_COUNT; i++) ap_index[i] = 0; addr_index = 0; } drop_text(&t); if (ok) note_ok(MOOD_GOOD, W_WATCH_IS_HERE, W_WATCH_IS_HERE_SAYS, done_cb); else screen_note(MOOD_HUH, W_WATCH_NOT_ONE, W_WATCH_NOT_ONE_SAYS, listen_watch);
}
static void seen_here(void) { if (have_seed || watching || pn.locked || wal_count()) return; char *const b = malloc(700); if (b && setting_text("watch", b, 700)) seen_take(b); free(b); }   /* from the settings, with no seed phrase here */
static void seen_forget(lv_event_t *e) { setting_erase("watch"); seen_aside(); amounts_forget(); screen_home(); }
static void seen_ask(lv_event_t *e) { lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN, MOOD_CALM); headline(c, W_WATCH_FORGET_ASK, &lv_font_montserrat_24, 240); text(c, W_WATCH_FORGET_SAYS, &lv_font_montserrat_18, 250); round_main(s, W_WATCH_FORGET_IT, seen_forget, LV_EVENT_CLICKED); add_back(s, done_cb); show(s); }
static void home_menu(void) {                                /* what stands on Home now */
    seen_here(); if (watching) { const menu_do does[] = { { "addresses", screen_addresses, 0 }, { "forget", seen_ask, 0 }, { "settings", screen_settings, 0 } }; home_n = menu_from("home_watch", does, MENU_N(does), home_items, 7); return; }
    if (have_seed) {                                      /* a seed kept: shared/menu.js home_kept; Wipe only for a seed used once */
        const menu_do does[] = { { "sign", flow_ready, 0 }, { "watch_key", watch_key, 0 }, { "addresses", screen_addresses, 0 },
                                 { "wipe", seed_once ? home_wipe_ask : NULL, 0 }, { "settings", screen_settings, 0 } };
        home_n = menu_from("home_kept", does, MENU_N(does), home_items, 7);
        if (watch_out(wal_at)) { const menu_item was = home_items[0]; home_items[0] = home_items[1]; home_items[1] = was; }   /* the next step is the biggest: the watch key until it was out once, and then signing */
    } else {                                              /* the first question: create a seed phrase, or bring the one you have */
        const menu_do does[] = { { "create", screen_create, 0 }, { "have", screen_have, 0 }, { "settings", screen_settings, 0 } };
        home_n = menu_from("home", does, MENU_N(does), home_items, 7);
    }
}
static void home_ready(void) { home_menu(); map_lay(home_items, home_n, NULL, NULL, true); }
static bool show_on(void);
static void lights_of(show_light *l) { l->dim_s = he_naps() ? set_sleep_s : 0; l->off_s = set_off_on ? off_after() : 0; }
static void lights_keep(bool yes) { set_kept = yes; setting_save_int("bulb", yes); }   /* a tap on the bulb of Brightness, until the next one */
static const char *bulb_says(void); static bool show_holds(void);
static const char *lights_say(int i) { return i == SAY_BULB ? bulb_says() : MENU_SHOW_WAKE; }   /* the words of wake.c; and what a tap on the bulb did, in their place for a moment */
static void quick_ground(lv_event_t *e, lv_color_t sheet, float dx, float edge) {   /* the sheet itself, in the color of its page's foot */
    int stride; lv_area_t c; uint16_t *const px = layer_at(e, &stride, &c); const lv_color_t own = sheen_of(sheet, FILM_W - 1);
    top_area q; top_area_set(&q, edge, dx, rgb_of(own), rgb_of(lv_obj_get_style_bg_color(lv_obj_get_screen(lv_event_get_target(e)), 0)), flat ? 0 : set_dome); top_area_rows(&q, px, stride, c.x1, c.y1, c.x2, c.y2);
}
static void quick_into(lv_event_t *e, const him_pic *p) { him_into(e, p, LV_OPA_COVER); }
static void quick_here(lv_obj_t *s) { static const quick_api api = { quick_into, quick_ground, high_all }; uint32_t c[2]; sheet_pair(c); quick_make(s, lv_color_hex(c[0]), lv_color_hex(c[1]), &api); if (arc.o && arc.scr == s) lv_obj_move_foreground(arc.o); }
static void show_shut(void);
static void tour_line(lv_obj_t *s);
static void screen_home(void) {
    over_n = 0; wal_adding = false; scr_bg = scr_ink = 0; if (pn.locked) { lock_page(); return; }                     /* home is always in the base pair, and so is the lock before it */
    lv_obj_t *s = new_screen();
    char b[120];
    home_menu();
    (void)b;                                                /* No question, version, dev or Wi-Fi line; the version is in Settings > General > About */
    no_back(s, "home"); tp.first = false; marble_menu(s, NULL, home_items, home_n, NULL); home_at = lv_tick_get();
    face_logo(s); quick_here(s); tour_line(s);
    if (!watching) guide_here(have_seed ? GD_S_SCREEN_HOME_A_SEED_IS_KEPT : GD_S_SCREEN_HOME); const bool wakes = wake_first && !fs_t0 && he_rests(); show(s); wake_due = wakes; if (wakes) eye_sleep = eyes_lid = 1; for (int i = 0; i < home_n; i++) if (home_items[i].go == screen_addresses) lv_timer_create(addresses_soon, 400, NULL);
}

#include "pin_ui.inc"
#include "card_ui.inc"
/* ---------------- iPod: the click wheel, after the iPod's (Settings > General > Developer > Music) ---------------- */
/* A light grey wheel with MENU at the top and the back, forward and play marks, round a small screen
   with a classic list. Slide round to move (faster spins move further), tap the middle to choose,
   tap MENU to go back; from the first list that is Developer. A long press leaves for Developer from anywhere. Just menus:
   nothing plays. */

#define W_ROWS POD_ROWS                                       /* the hint has the room of the sixth */
static const pod_list *w_path[4];                     /* shared/menu.js ipod.lists */
static int w_sel[4], w_depth;
static lv_obj_t *w_title, *w_row[W_ROWS], *w_lab[W_ROWS], *w_hint;

static const char *w_label(const pod_list *m, int i) {
    static char b[32];
    if (m->rows) return LT(m->rows[i].name);
    snprintf(b, sizeof b, "%s %d", LT(m->each), i + 1);
    return b;
}
static void w_paint(void) {
    const pod_list *m = w_path[w_depth];
    int s = w_sel[w_depth];
    int start = s - 2; if (start > m->n - W_ROWS) start = m->n - W_ROWS; if (start < 0) start = 0;
    lv_label_set_text(w_title, LT(m->title));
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
static void w_back(lv_event_t *e) {                    /* MENU: one list back; from the first list, to Developer */
    click_play();
    if (w_depth > 0) { w_depth--; w_paint(); lv_label_set_text(w_hint, MENU_POD_HOW); }
    else screen_testing(NULL);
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
    lv_obj_t *s = new_screen(); sheet_none(s);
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
    lv_obj_set_style_text_font(w_title, &lv_font_montserrat_18, 0);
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
        lv_obj_set_style_text_font(w_lab[k], &lv_font_montserrat_18, 0);
        lv_obj_align(w_lab[k], LV_ALIGN_LEFT_MID, 0, 0);
        w_row[k] = r;
    }
    w_hint = lv_label_create(scr);
    lv_obj_set_style_text_font(w_hint, &lv_font_montserrat_18, 0);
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

static lv_obj_t *mic_btn[2]; static uint32_t count_t0;
static lv_timer_t *setup_timer;
static int try_screen = 1, countdown, try_mic = 1;

static bool fresh; static void net_offer(void); static void offer_again(lv_event_t *e), clock_again(lv_event_t *e);   /* fresh: nothing was ever set on it */
static lv_obj_t *text_leads(lv_obj_t *c, const char *word, const char *t, int width) {   /* a text that begins with its answer, larger and brighter */
    if (lang_right()) { lv_obj_t *const l = lv_label_create(c); lv_obj_set_width(l, width); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0); lv_obj_set_style_text_font(l, &lv_font_montserrat_16, 0); lv_obj_set_style_text_color(l, LIGHT, 0); lv_label_set_text_fmt(l, "%s. %s", word, t); return l; }   /* LVGL's texts in two sizes only run from left to right */
    lv_obj_t *const g = lv_spangroup_create(c); lv_obj_set_width(g, width); lv_spangroup_set_align(g, LV_TEXT_ALIGN_CENTER); lv_spangroup_set_mode(g, LV_SPAN_MODE_BREAK); char b[24]; snprintf(b, sizeof b, "%s. ", word);
    lv_span_t *const w = lv_spangroup_new_span(g), *const r = lv_spangroup_new_span(g); lv_span_set_text(w, b); lv_style_set_text_font(lv_span_get_style(w), &lv_font_montserrat_20); lv_style_set_text_color(lv_span_get_style(w), LIGHT);
    lv_span_set_text(r, t); lv_style_set_text_font(lv_span_get_style(r), &lv_font_montserrat_16); lv_style_set_text_color(lv_span_get_style(r), SOFT); lv_spangroup_refr_mode(g); return g;
}
/* Two pages after Date & Time: what a seed phrase is, and where it is kept besides on paper. Not where that was answered before, or where something is kept already. The answer counts from the end of the setup on: the settings forget (not on the device),
   pin_first (a PIN goes on before the first one is kept), keep_card (each one gets a copy on an SD card, and without one here a start asks for the card) and card_open (1: that copy isn't locked, and nothing asks; 0: it is, and only with what is asked; -1: all of it is asked) */
static struct { bool on, device, card, open[2]; lv_obj_t *lock[2]; } kw;   /* on: they are part of this setup; open: kept there without a lock, on the device and on the card */
static void keep_what(lv_event_t *e), keep_where(lv_event_t *e);
static void keep_said(void) { if (!kw.on) return; setting_save_int("forget", !kw.device); setting_save_int("pin_first", kw.device && !kw.open[0]); setting_save_int("keep_card", kw.card); setting_save_int("card_open", !kw.card ? -1 : kw.open[1]); kw.on = false; }
static void first_begin(void) { fresh = true; keep_said(); setting_save_int("steps", 1); ui_start(); }   /* steps: its first steps are still to come, also after a restart */
static void keep_first(void) { if (!kw.on && (setting_int("forget", -1) >= 0 || pn.on || puck_seed_exists(-1))) { net_offer(); return; } kw.on = true; keep_what(NULL); }
static void keep_what(lv_event_t *e) {
    lv_obj_t *s = new_screen(), *c = body_with(s, LOW_AREA_TOP - 4, MOOD_REST), *h = headline(c, W_KEEP_WHAT, &lv_font_montserrat_20, 310); lv_obj_set_width(c, 320); lv_obj_remove_flag(h, EVEN_ROWS); text(c, W_KEEP_WHAT_IS, &lv_font_montserrat_20, 290); lv_obj_set_style_pad_top(text(c, W_KEEP_WHAT_LOSE, &lv_font_montserrat_20, 290), STY_LINES_GAP, 0);
    low_next(s, W_COMMON_NEXT, keep_where, clock_again); unfolds(s, c, h, READING_SEED_WORDS, MENU_N(READING_SEED_WORDS)); show(s);
}
static const char *keep_lock_says(int k) { return kw.open[k] ? k ? W_KEEP_CARD_OPEN : W_KEEP_DEVICE_OPEN : k ? W_KEEP_CARD_LOCKED : W_KEEP_DEVICE_LOCKED; }
static void keep_lock(int k) {                              /* the lock of a place, under it, while something stays there; the rows below make room */
    lv_obj_t *const o = kw.lock[k], *const l = lv_obj_get_child(o, 0); lv_label_set_text(l, keep_lock_says(k)); flip_fits(o); lv_obj_update_flag(o, LV_OBJ_FLAG_HIDDEN, !(k ? kw.card : kw.device));
}
static void keep_seen(int k) { lv_obj_t *const c = lv_obj_get_parent(kw.lock[k]); if (!lv_obj_has_flag(c, LV_OBJ_FLAG_SCROLLABLE)) { lv_obj_add_flag(c, LV_OBJ_FLAG_SCROLLABLE); soft_fade(c); } lv_obj_update_layout(c); lv_obj_scroll_to_view(kw.lock[k], LV_ANIM_ON); }   /* all of that lock stands on the page */
static void keep_tap(lv_event_t *e) {                       /* 0: on paper, and on the device until it is off; 1 and 2: a place where it stays, 3 and 4: its lock */
    lv_obj_t *const o = lv_event_get_target(e); const int i = (int)(intptr_t)lv_event_get_user_data(e); click_play(); if (!i) { flip_wiggle(o); return; } const int k = (i - 1) % 2;
    if (i > 2) { kw.open[k] = !kw.open[k]; flip_to(o, !kw.open[k]); keep_lock(k); keep_seen(k); return; }
    bool *const is = k ? &kw.card : &kw.device; *is = !*is; flip_to(o, *is); if (*is) { kw.open[k] = false; lv_anim_delete(kw.lock[k], flip_goes); flip_goes(kw.lock[k], 256); } keep_lock(k);
    if (*is) { lv_obj_set_style_opa(kw.lock[k], 1, 0); flip_shows(kw.lock[k], true); keep_seen(k); }
}
static void keep_on(lv_event_t *e) { net_offer(); }
static void keep_where(lv_event_t *e) {
    lv_obj_t *s = new_screen(), *c = body_with(s, LOW_AREA_TOP - 4, MOOD_REST), *const h = headline(c, W_KEEP_WHERE, &lv_font_montserrat_20, 320); lv_obj_set_width(c, 320); lv_obj_set_style_pad_row(c, STY_KEEP_ROW_GAP, 0); lv_obj_remove_flag(h, EVEN_ROWS); if (!board_has(HAS_CARD)) kw.card = false;
    flip_row(c, 0, W_KEEP_ON_PAPER, true, keep_tap, 0); flip_row(c, 0, W_KEEP_FOR_NOW, true, keep_tap, 0); const char *const rows[2] = { W_KEEP_ON_DEVICE, W_KEEP_ON_CARD };
    for (int k = 0; k < 1 + board_has(HAS_CARD); k++) { flip_row(c, k + 1, rows[k], k ? kw.card : kw.device, keep_tap, 0); kw.lock[k] = flip_row(c, k + 3, keep_lock_says(k), !kw.open[k], keep_tap, STY_KEEP_IN); keep_lock(k); }
    low_next(s, W_COMMON_NEXT, keep_on, keep_what); show(s);
}
/* The pages that find out how the screen and the microphone are wired lead on only; from the clock on, each page of the setup leads one back, never out of it */
static void offer_again(lv_event_t *e) { net_offer(); }
static void clock_again(lv_event_t *e) { clock_ask(keep_first); }
static void first_go(lv_event_t *e) { if (clock_sure()) first_begin(); else clock_rows(first_begin, offer_again, W_COMMON_NEXT, NULL, CK_HOUR); }   /* no Wi-Fi: the hour and the minute were set a page before, so a hand sets the date */
/* The last thing the setup asks: a Wi-Fi or none, one as good as the other */
static void net_yes(lv_event_t *e) { net_then = net_offer; screen_net_new(NULL); }
static void net_offer(void) {
#if CONFIG_PUCK_DEV_UPDATE && !UPDATER
    if (!net_there()) {
        lv_obj_t *s = new_screen(), *c = body_with(s, BODY_MAIN + BODY_AIR, MOOD_REST); lv_obj_add_flag(c, BODY_WHOLE); lv_obj_set_width(c, 330); lv_obj_set_style_pad_row(c, 1, 0);
        lv_obj_t *const h = headline(c, W_WIFI_ASK_GO, &lv_font_montserrat_18, 320); lv_obj_remove_flag(h, EVEN_ROWS);
        lv_obj_set_style_margin_top(text_leads(c, W_WIFI_ASK_NO, W_WIFI_ASK_COLD, 312), 4, 0); lv_obj_set_style_margin_top(text_leads(c, W_WIFI_ASK_YES, W_WIFI_ASK_WIFI, 300), 6, 0);
        round_choice(button(s, W_WIFI_ASK_USE, net_yes, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_WIFI_ASK_OFFLINE, first_go, LV_EVENT_CLICKED, false), true, false); add_back(s, kw.on ? keep_where : clock_again); unfolds(s, c, h, READING_ONLINE, MENU_N(READING_ONLINE));   /* two circles are never of one size or one shade: the one this page is for is bigger and on the right */ if (arc.bar) lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN); show(s); return;   /* the swipe up still leads back; its bar would only lie under the two circles */
    }
#endif
    first_begin();
}
static void stop_setup_timer(void) { if (setup_timer) { lv_timer_delete(setup_timer); setup_timer = NULL; } }
static void screen_mic_setup(void), screen_setup(void);

#define TRY_MS (STY_TRY_SHOW_S * 1000)                       /* a screen setting shows this long, then the other one */
/* The first page of all. One of the two settings is sharp and the other may be blurred, and nobody knows which, so both show the same page, and its words say when the other setting comes.
   Four circles with small numbers bounce about under the words, as those do that are held before a reset, and only tapping them in their order keeps the setting that shows: one has to read them for that. Which has which number and where it starts is another with
   each setting and after each wrong tap. A finger on one holds it. */
#define TRY_N 4
static struct { lv_obj_t *says, *btn[TRY_N]; roam_ball b[TRY_N]; int num[TRY_N], next, shown; uint32_t wrong, last; } ty;   /* num: what each has, next: the one that is to be tapped, wrong: when a wrong one was */
static void screen_mic_next(void) {
    int m = mic_auto();                  /* the puck can hear which input has a microphone */
    if (m) { setting_save_mic(m); clock_ask(keep_first); return; }  /* clear: no question. Then the time of day */
    screen_mic_setup();                                   /* not clear: you pick, by the waveform */
}
static void screen_chosen(void) { stop_setup_timer(); setting_save_screen(try_screen); if (lang_count() > 1) screen_lang_first(); else screen_mic_next(); }
static void try_words(int left) {
    const int n = ty.wrong ? -1 : left; if (n == ty.shown) return; ty.shown = n; if (n < 0) { lv_label_set_text(ty.says, W_SETUP_START_OVER); return; } char b[160]; snprintf(b, sizeof b, W_SETUP_TAP_IN_ORDER, left); lv_label_set_text(ty.says, b);
}
static void try_mix(int *v) { for (int i = TRY_N - 1; i > 0; i--) { const int k = (int)(esp_random() % (unsigned)(i + 1)), t = v[i]; v[i] = v[k]; v[k] = t; } }
static void try_deal(void) {                                 /* from 1 on, with the numbers and the places dealt anew */
    static const uint8_t r[TRY_N] = STY_TRY_R; static const int8_t at[TRY_N][2] = STY_TRY_AT; int place[TRY_N]; for (int i = 0; i < TRY_N; i++) { ty.num[i] = i + 1; place[i] = i; } try_mix(ty.num); try_mix(place); ty.next = 1;
    for (int i = 0; i < TRY_N; i++) { lv_label_set_text_fmt(lv_obj_get_child(ty.btn[i], 0), "%d", ty.num[i]); lv_obj_remove_flag(ty.btn[i], LV_OBJ_FLAG_HIDDEN); roam_put(&ty.b[i], at[place[i]][0], at[place[i]][1], r[i], STY_TRY_MUCH); roam_shows(ty.btn[i], &ty.b[i]); }
}
static void screen_tick(lv_timer_t *t) {
    const float dt = LV_MIN(.05f, lv_tick_elaps(ty.last) / 1000.0f); ty.last = lv_tick_get(); roam_step(ty.b, TRY_N, dt, STY_TRY_TOP, LCD_R / GLASS_PX); for (int i = 0; i < TRY_N; i++) if (!ty.b[i].still && !ty.b[i].gone) roam_shows(ty.btn[i], &ty.b[i]);
    if (ty.wrong && lv_tick_elaps(ty.wrong) >= STY_TRY_AGAIN_MS) ty.wrong = 0;
    if (lv_tick_elaps(count_t0) >= TRY_MS) { try_screen = try_screen == 1 ? 2 : 1; display_panel_init(try_screen); count_t0 = lv_tick_get(); ty.wrong = 0; try_deal(); }   /* the other start-up settings */
    const uint32_t gone = LV_MIN(lv_tick_elaps(count_t0), TRY_MS); try_words((int)(TRY_MS - gone + 999) / 1000);
}
static void try_press(lv_event_t *e) {
    const int i = (int)(intptr_t)lv_event_get_user_data(e); if (ty.num[i] != ty.next) { ty.wrong = lv_tick_get() | 1; try_deal(); return; } click_play(); ty.wrong = 0; if (ty.next++ == TRY_N) { screen_chosen(); return; } count_t0 = lv_tick_get(); lv_obj_add_flag(ty.btn[i], LV_OBJ_FLAG_HIDDEN); ty.b[i].gone = true;
}
static void try_finger(lv_event_t *e) { ty.b[(int)(intptr_t)lv_event_get_user_data(e)].still = lv_event_get_code(e) == LV_EVENT_PRESSED; }
static void screen_setup(void) {
    static const uint8_t r[TRY_N] = STY_TRY_R; lv_obj_t *s = new_screen(); no_back(s, "screen_setup"); memset(&ty, 0, sizeof ty); ty.shown = -9; ty.last = count_t0 = lv_tick_get();
    lv_obj_align(headline(s, W_SETUP_CAN_SEE, &lv_font_montserrat_20, STY_TRY_SAYS_W), LV_ALIGN_TOP_MID, 0, LCD_R + (int)(STY_TRY_NAME_Y * GLASS_PX)); ty.says = text(s, "", &lv_font_montserrat_18, STY_TRY_SAYS_W); lv_obj_remove_flag(ty.says, EVEN_ROWS); lv_obj_align(ty.says, LV_ALIGN_TOP_MID, 0, LCD_R + (int)(STY_TRY_SAYS_Y * GLASS_PX)); try_words(STY_TRY_SHOW_S);
    for (int i = 0; i < TRY_N; i++) {
        lv_obj_t *const b = ty.btn[i] = act_base(s, (int)lrintf(r[i] * GLASS_PX), NULL, LV_EVENT_CLICKED, false); lv_obj_remove_flag(b, LV_OBJ_FLAG_EVENT_BUBBLE); lv_obj_add_event_cb(b, arc_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(b, try_press, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int k = 0; k < 3; k++) lv_obj_add_event_cb(b, try_finger, on[k], (void *)(intptr_t)i); lv_obj_set_ext_click_area(b, (int)(STY_ROAM_BOTH_SLACK * GLASS_PX));
        lv_obj_t *const w = lv_label_create(b); lv_obj_set_style_text_color(w, NAVY, 0); lv_obj_set_style_text_font(w, STY_TRY_FONT, 0); lv_obj_center(w);
    }
    try_deal(); show(s); screen_tick(NULL); setup_timer = lv_timer_create(screen_tick, 16, NULL);
}

static int mic_string(int16_t *o) { static int n; if (mic_monitor_read(o) >= 0) n++; return n; }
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
    if (mic_from_settings) { mic_from_settings = false; screen_set_sound(NULL); } else clock_ask(keep_first);
}
static void mic_leave(lv_event_t *e) { stop_setup_timer(); mic_monitor_close(); mic_from_settings = false; screen_set_sound(NULL); }   /* the microphone stays as it was */
static void screen_mic_setup(void) {
    lv_obj_t *s = new_screen(); sheet_none(s);
    const int top = him_over(s, MOOD_HEAR);                 /* his eyes over the words, as on every page with a title, and clear of them */
    lv_obj_t *t = text(s, W_SETUP_TALK_KEEP_ONE_SHOWS_VOICE, &lv_font_montserrat_18, 240);
    lv_obj_align(t, LV_ALIGN_TOP_MID, 0, top + 2);
    live_wave(s, LIGHT, mic_string, STY_WAVE_MIC_W, STY_WAVE_MIC_Y, STY_WAVE_MIC_H);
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
    if (mic_from_settings) { round_main(s, W_COMMON_USE, mic_chosen, LV_EVENT_CLICKED); add_back(s, mic_leave); }
    else { round_main(s, W_SETUP_ONE_HEARS_ME, mic_chosen, LV_EVENT_CLICKED); no_back(s, "setup_mic"); }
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
    settings_read(); guide_begin(); screen_setup();        /* as set from the first page on: its shades, its edge */
}
#endif

/* The first steps, once, after the first setup: circles are to be tapped, then what comes from the top. Nothing goes on by itself. Each swipe has its edge's bar beside it and an arrow that goes its way.
   The swipe up is taught where it is first of use, over Settings, once that was pulled down: These are your settings, and the swipe up that puts it away goes on to the PIN. shared/menu.js swipes, shared/styles.js swipes */
enum { STEP_CIRCLES, STEP_DOWN, STEP_ON };
static struct { lv_obj_t *s, *way; lv_timer_t *t; uint32_t t0; int at; } fsteps;   /* way: where the arrow is */
static void steps_open(int at);
static void steps_draw(lv_event_t *e) {
    const bool low = fsteps.at == STEP_ON; if (!low) top_bar(e, LIGHT, NAVY, ease_soft(LV_CLAMP(0.0f, (lv_tick_elaps(fsteps.t0) - 150.0f) / STY_BAR_RISE_MS, 1.0f))); const float u = fmodf(lv_tick_elaps(fsteps.t0) / 1000.0f, STY_TOP_ARROW_S) / STY_TOP_ARROW_S, much = LV_MIN(1.0f, u * 5) * (u > .8f ? (1 - u) * 5 : 1), k = low ? -1 : 1, y = mixf(STY_SWIPES_ARROW_Y0, STY_SWIPES_ARROW_Y1, ease_soft(LV_MIN(1.0f, u * 1.3f))) * LCD_R;
    const float p[4][2] = { { 0, STY_TOP_ARROW_SHAFT0 }, { 0, STY_TOP_ARROW_SHAFT1 }, { -STY_TOP_ARROW_HEAD0, STY_TOP_ARROW_HEAD1 }, { STY_TOP_ARROW_HEAD0, STY_TOP_ARROW_HEAD1 } }; lv_draw_line_dsc_t d; lv_draw_line_dsc_init(&d); d.color = LIGHT; d.opa = (lv_opa_t)(255 * much); d.width = (int)STY_TOP_ARROW_LINE; d.round_start = d.round_end = 1;
    for (int i = 0; i < 3; i++) { const float *a = p[i ? 1 + i : 0], b = i ? STY_TOP_ARROW_HEAD2 : STY_TOP_ARROW_SHAFT1; d.p1.x = LCD_R + a[0]; d.p1.y = LCD_R + k * (y + a[1]); d.p2.x = LCD_R; d.p2.y = LCD_R + k * (y + b); lv_draw_line(lv_event_get_layer(e), &d); }
}
static void steps_over(lv_event_t *e) { steps_pulled = false; setting_save_int("steps", 0); if (!pn.on && !kept_there(-1) && setting_int("forget", -1) < 0) first_ask(); else screen_splash(); }
static void steps_next(lv_event_t *e) { if (fsteps.at == STEP_DOWN) steps_over(e); else steps_open(fsteps.at + 1); }   /* each page goes on by what it teaches, and by nothing else: a tap on the circle, the pull from the top */
static void steps_tried(lv_event_t *e) { if (fm.home) steps_open(STEP_DOWN); else steps_over(e); }   /* the page under Settings again: it was let go on the way, or it was down */
static void steps_tick(lv_timer_t *t) {
    if (fsteps.s != lv_screen_active() || film_runs()) { fsteps.t0 = lv_tick_get(); return; } lv_obj_invalidate(fsteps.way);   /* the bar at the top comes in once the one at the bottom has gone, with the page it was on */
}
static void steps_gone(lv_event_t *e) { if (lv_event_get_target(e) != fsteps.s) return; lv_timer_delete(fsteps.t); memset(&fsteps, 0, sizeof fsteps); }
static bool up_told(void) { const guide_now *const g = guide_is(); return fsteps.s ? fsteps.s == lv_screen_active() && fsteps.at == STEP_ON : gd.open && gd.scr == lv_screen_active() && g->line == GD_BACK && g->phase != GUIDE_OFF && g->phase != GUIDE_IDLE && g->phase != GUIDE_DOWN; }   /* the page of the swipe up, or he says it */
static void steps_make(lv_obj_t *s, int at) {
    if (fsteps.t) lv_timer_delete(fsteps.t); memset(&fsteps, 0, sizeof fsteps); fsteps.s = s; fsteps.at = at; lv_obj_add_event_cb(s, steps_gone, LV_EVENT_DELETE, NULL); fsteps.t0 = lv_tick_get(); fsteps.t = lv_timer_create(steps_tick, 33, NULL);
    lv_obj_t *const o = fsteps.way = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_pos(o, LCD_R - TOP_W / 2, at == STEP_ON ? 2 * LCD_R - TOP_H : 0); lv_obj_set_size(o, TOP_W, TOP_H); if (at != STEP_CIRCLES) lv_obj_add_event_cb(o, steps_draw, LV_EVENT_DRAW_MAIN, NULL);
}
/* Settings, pulled down in the first steps: its circles are quiet, and a finger anywhere can only go on, with the swipe up */
static void steps_told(lv_obj_t *s) { for (int i = 0; i < mm_n; i++) if (mm[i].b != arc.o) lv_obj_set_style_opa(mm[i].b, (lv_opa_t)(255 * STY_SWIPES_QUIET), 0); steps_make(s, STEP_ON); }   /* its circles quiet and the arrow at the foot, and no more: Settings from Home, the first time */
static void steps_stay(lv_obj_t *s) {
    for (int i = 0; i < mm_n; i++) if (mm[i].b != arc.o) lv_obj_set_style_opa(mm[i].b, (lv_opa_t)(255 * STY_SWIPES_QUIET), 0);
    lv_obj_t *const o = lv_obj_create(s); lv_obj_remove_style_all(o); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_IGNORE_LAYOUT | LV_OBJ_FLAG_FLOATING); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE); lv_obj_set_size(o, 2 * LCD_R, 2 * LCD_R); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, pull_ev, pull_when[i], NULL); steps_make(s, STEP_ON);
}
static void steps_open(int at) {
    const char *const say[2] = { MENU_SWIPES_CIRCLES, MENU_SWIPES_DOWN }, *const low[2] = { MENU_SWIPES_TAP, MENU_SWIPES_TRY }; lv_obj_t *const s = new_screen(); steps_pulled = at == STEP_DOWN; steps_make(s, at);
    lv_obj_t *const l = text(s, say[at], STY_SWIPES_FONT, 300); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_align(l, LV_ALIGN_CENTER, 0, (int)lrintf(STY_SWIPES_WORDS_Y * LCD_R)); if (low[at]) lv_obj_align(text(s, low[at], STY_SWIPES_LOW_FONT, 290), LV_ALIGN_CENTER, 0, (int)lrintf(STY_SWIPES_LOW_Y * LCD_R));
    if (at == STEP_CIRCLES) round_of(s, W_COMMON_NEXT, steps_next, LV_EVENT_CLICKED, (int)lrintf(STY_SWIPES_NEXT_R * LCD_R));
    if (at == STEP_CIRCLES) no_back(s, "steps"); else add_back(s, steps_next); if (at == STEP_DOWN) { page_is(s, steps_tried); lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN); arc.shut = arc.pulls = true; } else sheet_none(s); show(s);
}
static void first_before(lv_event_t *e) { steps_open(STEP_DOWN); }

/* ---------------- start and loop ---------------- */

#if UPDATES
/* While the puck rests: asked by sleep_check(), which knows how long nobody touched it. stage: 0 awake, 1 dim, 2 dark */
#ifndef UPD_FIRST_MS
#define UPD_LIT_MS 600000                                   /* after a new version the screen stays on until a touch, or for so long */
#define UPD_FIRST_MS 60000                                  /* the first look after the power came on */
#endif
#if CONFIG_PUCK_AWAY
#define UPD_EACH_MS 3600000u                                /* from one look to the next: there each one is a restart */
#else
#define UPD_EACH_MS 300000u                                 /* each look starts the radio and stops it again: every minute, as until 1.1.568, was more of that than a new version is worth */
#endif
#define UPD_IDLE_MS 120000                                  /* nobody uses it: no touch for so long */
#define UPD_QUIET_MS 3000                                    /* no touch for so long, and a look disturbs nobody */
#define UPD_LATER_MS (360 * 60000u)                         /* after Not now, or a swipe up; one that broke off comes again soon */
static uint32_t upd_next = UPD_FIRST_MS; static bool upd_self; static int upd_fails, upd_soons;   /* upd_self: the look that goes on now was begun here */
static uint32_t upd_after(newer_state s) {                  /* how long until the next look: longer each time one fails, up to a quarter of an hour, or an hour where each is a restart */
    if (s == NEWER_SOON && upd_soons++ < NEWER_AGAINS) return NEWER_AGAIN_MS; if (s != NEWER_SOON) upd_soons = 0;
    if (s == NEWER_FAILED) { upd_fails = LV_MIN(upd_fails + 1, 5); return LV_MAX(UPD_EACH_MS, 30000u << upd_fails); } upd_fails = 0; return UPD_EACH_MS + lv_rand(0, 5000);
}
static int upd_off_n; static uint32_t upd_off_t;           /* put off by a finger: this version, until then */
static void upd_put_off(void) { upd_off_n = (int)release_number(newer()->version); upd_off_t = lv_tick_get() + UPD_LATER_MS; }
static bool upd_is_off(void) { return upd_off_n && (int32_t)(lv_tick_get() - upd_off_t) < 0; }   /* a newer one than that comes all the same */
static int upd_off_s(void) { return upd_is_off() ? (int)(upd_off_t - lv_tick_get()) / 1000 : 0; }
static void upd_failed(void) { upd_next = lv_tick_get() + upd_after(NEWER_FAILED); }   /* one that came by itself broke off: soon again, not only after hours */
/* Nobody uses it, and nothing is lost if it starts again: on Home, or on a page whose way back is Home or Settings, so never in the middle of a phrase, a payment, a recording or a game, nor over a code */
static bool upd_alone(void) {
    return lv_display_get_inactive_time(NULL) >= UPD_IDLE_MS && !keep_awake && !hand_busy() && (on_home() || (arc.o && !arc.own && arc.scr == lv_screen_active() && (arc.cb == done_cb || arc.cb == settings_back || arc.cb == screen_general || arc.cb == screen_screen)));
}
/* At every start: it lives without a battery, so it is seldom on for long. Once Home is there it looks, and if there is a new version it shows it: on Yes it downloads at once, on Ask it waits for Update.
   Someone who has gone on to do something isn't stopped: it waits until Home is back. The version that runs stays whole until the new one is written and checked, so the power may go at any moment (newer.c) */
#ifndef UPD_UP_MS
#define UPD_UP_MS 9000                                      /* not before main.c has kept this version: until then no other can be written */
#endif
static enum { UP_DUE, UP_ON, UP_OVER } upd_up; static uint32_t upd_up_next = UPD_UP_MS; static int upd_up_tries; static bool upd_fresh; static bool upd_lit; static int upd_was;   /* upd_fresh: another version than upd_was, the last one that was seen here; upd_lit: and nobody has touched it since */
#if CONFIG_PUCK_DEV_UPDATE
static void nv_do(lv_event_t *e) {                          /* what the question was answered with: 0 go on, 1 not now, 2 never this one */
    if (newer()->held) { nv_open(); return; }               /* too late meanwhile */
    if (!menu_arg) { if (nv.page == NV_OFFER && upd_needs_pin()) { nv_pin(); return; } if (nv.page == NV_OFFER) { const bool here = newer()->state == NEWER_READY; nv.page = here ? NV_LAST : NV_LOAD; nv.left = here ? 0.05f : LAST_S; if (!here) nv_takes(); } nv_open(); return; }
    if (menu_arg == 2) setting_save_int("upd_skip", (int)release_number(newer()->version)); nv_leaves();
}
static void nv_ask(lv_event_t *e) {
    nv_touched(); static EXT_RAM_BSS_ATTR menu_item it[4]; const bool offer = nv.page == NV_OFFER; const uint32_t bg = PAL(0, 1), ink = PAL(0, 0); scr_bg = ink; scr_ink = bg;
    it[0] = (menu_item){ offer ? MENU_UPD_NOW : MENU_UPD_KEEP, nv_do, 0, .bg = bg, .ink = ink, .r = 54 }; it[1] = (menu_item){ offer ? MENU_UPD_LATER : MENU_UPD_CANCEL, nv_do, 1, .bg = bg, .ink = ink, .r = 42 }; it[2] = (menu_item){ MENU_UPD_SKIP, nv_do, 2, .bg = bg, .ink = ink, .r = 42 }; it[3] = menu_back(nv_keep);
    lv_obj_t *s = new_screen(); keep_awake = true; mm_called = PAGE_UPDATE; marble_menu(s, offer ? MENU_UPD_STOP_OFFER : MENU_UPD_STOP, it, 4, NULL); if (arc.bar && arc.scr == s) { lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN); arc.shut = true; } show(s);   /* a question: one of its answers, and no way round them */
}
#endif
#if CONFIG_PUCK_DEV_UPDATE && !UPDATER                       /* it can take a new version with nobody there; for the small puck its updater does */
#define UPD_ITSELF 1
#else
#define UPD_ITSELF 0
#endif
#if UPD_ITSELF
static void show_shut(void);
#endif
static lv_obj_t *news_s; static void news_gone(lv_event_t *e) { if (lv_event_get_target(e) == news_s) news_s = NULL; }
static bool upd_found(void) { const newer_state n = newer()->state; return n == NEWER_FOUND || n == NEWER_READY; }
#if UPD_ITSELF
/* Where it may come over the page that is there: over one that can be made anew, which it goes back to. Where someone signs, listens, types, shows a code or is in the middle of something it waits out of sight */
static bool upd_fits(void) {
    lv_obj_t *const s = lv_screen_active(); if (!s || keep_awake || lv_obj_has_flag(s, CODE_FILLS) || fm.on || mm_dragging || pull.on || hand_busy()) return false; if (on_home() || s == news_s) return true; if (pn.busy) return false; if (pn.page == s) return !pd.n; if (sheet_on.s != s && !(s == mm_scr && mm_items == set_items)) return false;
    if (s == mm_scr) for (int i = 0; i < MENU_MIDDLE_N; i++) if (!strcasecmp(mm_name, LT(MENU_MIDDLE[i]))) return false; return true;
}
#endif
#if UPD_ITSELF
static void upd_comes(void) {                               /* over the page that is there, which it goes back to */
    const lv_event_cb_t back = on_home() || pn.locked ? done_cb : over_here(sheet_on.s == lv_screen_active() ? sheet_on.go : screen_settings); const came_t c = { .how = CAME_IN, .bg = NAVY, .ink = LIGHT }; came_by(&c); nv_begin(back, true, true);
}
#endif
static bool upd_hushed(void) { const int n = (int)release_number(newer()->version); return setting_int("upd_skip", 0) == n || (upd_is_off() && n <= upd_off_n); }   /* it was to be skipped, or put off */
static bool upd_there(int stage) {                          /* one was found, and comes as soon as nothing moves and no finger is there. Never one that was to be skipped */
    if (upd_hushed()) return false;
#if UPD_ITSELF
    if (upd_needs_pin()) return false; if (!upd_fits()) return true; const bool dark = show_on() || stage; upd_up = UP_OVER; upd_self = false; upd_failed(); show_shut(); nv.full = dark; if (dark) display_backlight(100); display_wake(); sleep_stage = 0; lv_display_trigger_activity(NULL); upd_comes(); return true;
#else
    if (!on_home() || hand_busy() || stage || show_on()) return true;
    upd_up = UP_OVER; upd_self = false; upd_failed(); upd_offer(done_cb, upd_goes()); return true;
#endif
}
/* After an update, however it came: the version, the one before, and what is new: a line of each version first, the newest before the others. It stays until somebody has seen it, over a restart too */
static void news_seen(lv_event_t *e) { setting_save_int("ver_seen", (int)release_number(PUCK_VERSION)); done_cb(NULL); }
/* A list of sentences, a dot before each, all of them beginning at one edge. Each is whole: what is wider than the glass is there goes on in a row under it, and one that has no room as a whole isn't there at all. The larger letters, unless the smaller ones have room for more of them */
#define LIST_DOT 7
#define LIST_IN 18                                          /* from the list's edge to its words */
#define LIST_LOW (STY_DOME_TOP - 36)                        /* it ends there, over the OK at rest */
typedef struct { const lv_font_t *f; int n, rows, high, x, y, w[5], h[5]; float off; const char *say[5]; } list_fit;   /* so many of them, from the edge x and the height y on, each with so much room to its right; off: how far all of it is from the middle */
static list_fit list_from(const char *const say[], int n, const lv_font_t *f, int x, int top, int room) {
    const int lh = lv_font_get_line_height(f); list_fit q = { .f = f, .x = x, .y = top };
    for (int pass = 0; pass < 3; pass++) {                  /* where it begins goes by how high it is, and how wide a row may be by where it is */
        int y = q.y, right = x; q.n = q.rows = q.high = 0;
        for (int i = 0; i < n && q.n < 5; i++) for (int r = 1, half = LCD_R; r <= 3; r++) {
            const int at = y + (q.n ? STY_LINES_LIST : 0); half = LV_MIN(half, (int)rows_half(at + (r - .5f) * lh - LCD_R, lh * .33f, LCD_R)); const int w = LCD_R + half - x - LIST_IN; if (LCD_R - half > x || w < 60) break; lv_point_t p; lv_text_get_size(&p, say[i], f, 0, 0, w, LV_TEXT_FLAG_NONE); if (p.y > r * lh + 2) continue;
            const int high = at + p.y - q.y; if (high > room) break; q.w[q.n] = w; q.h[q.n] = p.y; q.say[q.n++] = say[i]; q.rows += r; q.high = high; y = at + p.y; right = LV_MAX(right, x + LIST_IN + (int)p.x); break;
        }
        q.off = fabsf((x + right) / 2.0f - LCD_R); q.y = top + (room - q.high) / 2;
    }
    return q;
}
/* As many sentences as there is room for, each row as wide as the glass is where it stands; then the fewest rows, the larger letters, and the list as near the middle as it gets */
static list_fit list_fits(const char *const say[], int n, int top, int room) {   /* over what stands at the foot of a page with an OK */
    static const lv_font_t *const step[2] = { &lv_font_montserrat_18, &lv_font_montserrat_16 }; list_fit best = { 0 };
    for (int k = 0; k < 2; k++) for (int x = 12; x < LCD_R / 2; x += 3) { const list_fit q = list_from(say, n, step[k], x, top, room); if (q.n > best.n || (q.n == best.n && (q.rows < best.rows || (q.rows == best.rows && q.f == best.f && q.off < best.off)))) best = q; }
    return best;
}
static void list_make(lv_obj_t *s, const list_fit *q) {
    for (int k = 0, y = q->y; k < q->n; k++) {
        lv_obj_t *const l = text(s, q->say[k], q->f, q->w[k]); lv_obj_remove_flag(l, EVEN_ROWS); lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_LEFT, 0); if (text_w(q->say[k], q->f) <= q->w[k]) lv_obj_set_width(l, LV_SIZE_CONTENT);
        const bool right = lv_bidi_detect_base_dir(q->say[k]) == LV_BASE_DIR_RTL; if (right) { lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0); lv_obj_align(l, LV_ALIGN_TOP_RIGHT, -(q->x + LIST_IN), y); } else lv_obj_set_pos(l, q->x + LIST_IN, y); lv_obj_t *const d = lv_obj_create(s); lv_obj_remove_style_all(d); lv_obj_remove_flag(d, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_size(d, LIST_DOT, LIST_DOT); lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0); lv_obj_set_style_bg_color(d, LIGHT, 0); lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
        lv_obj_align(d, right ? LV_ALIGN_TOP_RIGHT : LV_ALIGN_TOP_LEFT, right ? -q->x : q->x, y + (lv_font_get_line_height(q->f) - LIST_DOT) / 2); y += q->h[k] + STY_LINES_LIST;
    }
}
static void news_shown(int was, lv_event_cb_t back) {        /* was: the last version whose news were read, 0 where nobody knows: then it says only what this one brought */
    char from[16], b[48]; release_words(was, from, sizeof from); lv_obj_t *s = news_s = new_screen(), *l; lv_obj_add_event_cb(s, news_gone, LV_EVENT_DELETE, NULL); enum { MOST = 12 }; const char *say[MOST]; int n = 0;
    for (int k = 0; k < 3; k++) for (int i = 0; i < (int)(sizeof NEWS / sizeof *NEWS) && n < MOST; i++) if (NEWS[i].line[k] && (was ? release_newer(NEWS[i].v, from) && !release_newer(NEWS[i].v, PUCK_VERSION) : !strcmp(NEWS[i].v, PUCK_VERSION))) say[n++] = LT(NEWS[i].line[k]);
    snprintf(b, sizeof b, W_UPDATE_UPDATED_TO, PUCK_VERSION); lv_obj_t *const to = headline(s, b, &lv_font_montserrat_20, 240); lv_obj_align(to, LV_ALIGN_TOP_MID, 0, 56 + EYES_GAP); l = to;
    { tab_row r[3]; lv_obj_t *w[3]; int m = 0; const int ran = setting_int("ver_from", 0); if (ran) { char v[16]; release_words(ran, v, sizeof v); r[m++] = says_row(W_UPDATE_UPDATED_FROM, v); } m += whens(r + m); mids_make(s, r, m, STY_LINES_WHEN_FONT, SOFT, 1, line_under(l, STY_LINES_LIST), 0, STY_LINES_LIST, w); if (m) l = w[m - 1]; }
    const int head = lv_font_get_line_height(&lv_font_montserrat_20) + STY_LINES_GAP, top = line_under(l, STY_LINES_BLOCK), room = LIST_LOW - top - head; const list_fit q = list_fits(say, n, top + head, room);
    if (q.n) { lv_obj_align(headline(s, W_UPDATE_WHATS_NEW, &lv_font_montserrat_20, 240), LV_ALIGN_TOP_MID, 0, q.y - head); list_make(s, &q); }
    round_of(s, MENU_PIN_OK, back, LV_EVENT_CLICKED, OK_R); add_back(s, back); show(s);
}
static void news_page(void) { news_shown(upd_was, news_seen); }
static void news_again(lv_event_t *e) { news_shown(setting_int("ver_from", 0), screen_upd); }   /* Settings > General > Software update */
/* It went back to the version before, since the newer one kept crashing (safe.h) */
static void left_seen(lv_event_t *e) { safe_told(); news_seen(e); }
static void left_page(void) { char v[16], a[80], b[120]; release_words(safe_left(), v, sizeof v); snprintf(a, sizeof a, W_UPDATE_KEPT_RESTARTING, v); snprintf(b, sizeof b, upd_auto_on() ? W_UPDATE_BACK_ON : W_UPDATE_BACK_ON_ASKS, PUCK_VERSION); note_ok(MOOD_CARE, a, b, left_seen); }
static bool upd_quiet(void) { return lv_display_get_inactive_time(NULL) >= UPD_QUIET_MS && !keep_awake && !hand_busy() && display_moves() != MOTION_GAME && display_moves() != MOTION_SING; }   /* the Wi-Fi comes on between two touches, never under a finger, nor while he listens, a code is up, or Game or Sing goes on, where a stutter would show */
static bool upd_start(int stage) {                          /* true: it is at it, and the looking at rest waits */
    const newer_t *n = newer(); const bool home = on_home() && !hand_busy(); const uint32_t now = lv_tick_get();
    if (upd_fresh && home && !stage) { upd_fresh = false; if (safe_left()) left_page(); else news_page(); return true; }
    if (upd_up == UP_OVER) return false;
    if (upd_up == UP_DUE) {
        if ((int32_t)(now - upd_up_next) < 0) return true; if (stage || !upd_look_on() || !net_known(NULL, 0)) { upd_up = UP_OVER; upd_next = now; return false; }   /* nobody there any more: that is for the looking at rest */
        if ((UPD_ITSELF ? upd_quiet() : home && !keep_awake && !upd_would_lose()) && !newer_busy()) upd_up = newer_start(NEWER_LOOK) ? UP_ON : UP_OVER; return true;
    }
    if (newer_busy()) return true; if (upd_found() && upd_there(stage)) return true;
    if (n->state == NEWER_SOON && upd_soons++ < NEWER_AGAINS) { upd_up = UP_DUE; upd_up_next = now + NEWER_AGAIN_MS; return true; }   /* it is being signed: in a minute */
    if (n->state == NEWER_FAILED && ++upd_up_tries < 3) { upd_up = UP_DUE; upd_up_next = now + 30000; return true; }
    upd_up = UP_OVER; upd_soons = 0; upd_next = now + upd_after(n->state); return false;
}
#if SPEAKS
/* The speech files belong to Jonemo: whoever got it without them, over the Wi-Fi, gets them by itself, at rest and between two touches as a new version. true: it is at it */
static bool speech_rest(void) {
    static uint32_t next; const speech_state s = speech_now()->state; const uint32_t now = lv_tick_get(); if (s == SPEECH_LOOKS) return true; if (speech_there() || sa.t || !upd_quiet() || (int32_t)(now - next) < 0) return false;
    if (s == SPEECH_IDLE) { next = now + 1000; return speech_look(); } next = now + 600000; if (s == SPEECH_FAILED) { speech_look(); next = now + 3000; return true; }
    return (speech_packed() || (upd_look_on() && net_known(NULL, 0))) && speech_load();   /* packed: they came over the cable */
}
#endif
#if UPD_ITSELF
static bool upd_asks(int stage) {                           /* with a PIN nothing is written while nobody is there: one that was found waits until somebody uses the device, and then it is offered, between two touches */
    if (!upd_hand || !upd_needs_pin() || newer_busy() || !upd_found() || upd_hushed()) return false; const uint32_t idle = lv_tick_elaps(upd_hand);
    if (stage || show_on() || pn.locked || idle < UPD_QUIET_MS / 2 || idle > UPD_HERE_MS || !upd_fits()) return false; upd_self = false; upd_hand = 0; upd_comes(); return true;
}
#endif
static void upd_rest(int stage) {                           /* and from then on again and again, between two touches; on the small one while nobody uses it. The Wi-Fi is off in between, and nothing is written for a look */
#if CONFIG_PUCK_AWAY
    if (stage >= (set_off_on ? 2 : 1) && amounts_due() && upd_alone() && on_home() && !upd_would_lose() && money_on() && newer_start(NEWER_SUMS)) return;   /* what the addresses page wanted to know */
#endif
    if (upd_start(stage) || newer_busy()) return;
#if UPD_ITSELF
    if (upd_asks(stage)) return;
#endif
    const newer_t *n = newer(); const uint32_t now = lv_tick_get();
    if (upd_self) { if (upd_found() && upd_there(stage)) return; upd_self = false; upd_next = now + upd_after(n->state); }
#if SPEAKS
    if (speech_rest()) return;
#endif
    if ((int32_t)(now - upd_next) < 0 || !(UPD_ITSELF ? upd_quiet() : upd_alone())) return;
#if CONFIG_PUCK_AWAY
    if (stage < (set_off_on ? 2 : 1) || !on_home()) return;
#endif
    if ((!UPD_ITSELF && upd_would_lose()) || !upd_look_on() || !net_known(NULL, 0)) { upd_next = now + 60000; return; } if (!(upd_self = newer_start(NEWER_LOOK))) upd_next = now + upd_after(NEWER_FAILED);
}
static void upd_then(lv_timer_t *t) {                       /* once the clock is right, or after three minutes with the one there is */
    static int n; if (!clock_sure() && ++n < 90) return; upd_mark(PUCK_VERSION, clock_utc() - esp_timer_get_time() / 1000000); lv_timer_delete(t);
}
/* The first start of another version: it says so */
static void upd_begin(void) {
#if CONFIG_PUCK_AWAY
    if (ui_dark()) amounts_drop(); upd_up = UP_OVER; upd_self = ui_dark() || newer()->state == NEWER_FOUND;   /* it was just looked for, or is still to be offered. No look at the start: that would be a restart under somebody's finger */
#endif
    const int now = (int)release_number(PUCK_VERSION), was = setting_int("ver_seen", 0), ran = setting_int("ver_ran", 0); if (ran != now) { setting_save_int("ver_ran", now); if (ran || was) setting_save_int("ver_from", ran ? ran : was); }   /* ver_from: what ran here before this one, which may be later than what was read about */
    if (was == now && !safe_left()) return;
    if (was) { upd_was = was; upd_fresh = true; upd_lit = !ui_dark(); } else setting_save_int("ver_seen", now);
    if (was && setting_int("upd_at_v", 0) != now) lv_timer_create(upd_then, 2000, NULL);   /* the version before did not say when: it was when this one started */
}
#endif
#if UPDATER
static bool peeks; static uint32_t peek_t, peek_bad;        /* it looks with the screen dark, and takes what it finds; peek_bad: since when it is stuck halfway */
static void away_home(void) { newer_home(false); }
bool ui_lights(void) { return false; }
bool ui_dark(void) { const int what = setting_int("away", 0); return (what == AWAY_GLANCE || what == AWAY_SUMS) && !newer_dirty(); }
void ui_start(void) {
    settings_read(); const int what = setting_int("away", 0); setting_save_int("away", AWAY_NOTHING);   /* once: after a power cut the main one comes back */ if (!setting_int("away_sums", 0)) setting_save_int("away_sums", 1);
    if (newer_dirty()) { if (net_known(NULL, 0)) upd_offer(upd_over, true); else held_page(W_UPDATE_NEW_VERSION_DID_NOT_COME_WHOLE); return; } if (!newer_whole()) { held_page(W_UPDATE_NEW_VERSION_DID_NOT_START); return; }
    switch (what) {
    case AWAY_FILE: screen_update(NULL); break; case AWAY_WIFI: screen_net_new(NULL); break; case AWAY_LOOK: screen_look(NULL); break; case AWAY_ASK: upd_offer(upd_over, false); break; case AWAY_TAKE: upd_offer(upd_over, true); break;
    case AWAY_GLANCE: case AWAY_SUMS: peeks = newer_start(what == AWAY_SUMS ? NEWER_SUMS : NEWER_LOOK); peek_t = lv_tick_get(); if (peeks) break; /* fall through */
    default: newer_home(false);
    }
}
void ui_poll(void) {
    clock_keep(false); if (!peeks) return; const bool woken = lv_display_get_inactive_time(NULL) + 300 < lv_tick_elaps(peek_t); const newer_t *n = newer();
    if (n->held) {                                          /* the old program is gone: there is only the way on */
        if (woken) { peeks = false; display_backlight(setting_brightness()); upd_offer(upd_over, true); return; }
        if (n->state != NEWER_READY && !newer_busy()) { if (!peek_bad) peek_bad = lv_tick_get() | 1; else if (lv_tick_elaps(peek_bad) > 60000) { peek_bad = 0; newer_start(NEWER_TAKE); } return; }
    } else if (woken) { newer_stop(); newer_home(false); return; }
    if (n->state == NEWER_READY) { peeks = false; setting_save_int("away_dark", 1); upd_mark(n->version, clock_utc()); if (!newer_switch()) newer_home(true); return; } if (newer_online()) return;
    if (n->state == NEWER_FOUND && upd_goes() && setting_int("upd_skip", 0) != (int)release_number(n->version) && newer_start(NEWER_TAKE)) return; newer_home(true);
}
static bool show_on(void) { return false; }
static int lights_next(void) { return LIGHTS_STAY; }
static bool on_home(void) { return false; }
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
    /* no version on the screens: only in Settings > General > About */
    if (!sound_q) sound_q = xQueueCreate(16, sizeof(sound_event));
    bool said;                                               /* what happened to the lock stands there in place of the opening */
    {   /* only a seed the user chose to keep inside the puck; an SD card is read only on Load from the SD card */
        const pin_start was = pin_begin(&PIN_HOST); pn.on = pin_is_on(NULL); pn.unread = was == START_UNREAD; said = true;
        if (was == START_GONE) note_ok(MOOD_CARE, MENU_PIN_GONE, MENU_PIN_GONE_SAYS, done_cb); else if (pn.unread) note_ok(MOOD_CARE, MENU_PIN_UNREAD, MENU_PIN_UNREAD_SAYS, done_cb);
        else if (!wal_begin()) { screen_error(W_SEED_KEPT_SEED, W_SEED_SEED_KEPT_INSIDE_PUCK_NOT); return; } else said = false;
    }
    if (said) ; else if (ui_dark()) { home_ready(); screen_home(); sleep_stage = 2; display_sleep(2); } else if (fresh || setting_int("steps", 0)) steps_open(STEP_CIRCLES); else screen_splash();
#if UPDATES
    upd_begin();
#endif
}

/* In place of all that, once Jonemo crashed too often and there is no version to go back to: the only two ways on are its circles, and both start it again. Nothing of a seed is read here, and nothing leads to it */
static void safe_yes(lv_event_t *e) { safe_answer(true); }
static void safe_no(lv_event_t *e) { safe_answer(false); }
void ui_safe(void) {
    settings_read(); guide_begin(); if (!sound_q) sound_q = xQueueCreate(16, sizeof(sound_event));
    char t[80]; snprintf(t, sizeof t, W_UPDATE_CRASHED_TIMES, safe_asks()); lv_obj_t *const s = new_screen(), *const c = body_with(s, BODY_MAIN, MOOD_CARE); sheet_none(s); headline(c, t, &lv_font_montserrat_24, 290);
    text(c, puck_seed_exists(-1) || pin_is_on(NULL) ? W_UPDATE_CRASHED_RESET_SEED : W_UPDATE_CRASHED_RESET, &lv_font_montserrat_20, 250);
    round_choice(button(s, W_UPDATE_CRASHED_NO, safe_no, LV_EVENT_CLICKED, true), false, true); round_choice(button(s, W_UPDATE_CRASHED_YES, safe_yes, LV_EVENT_CLICKED, false), true, false); add_back(s, safe_no); lv_obj_add_flag(arc.bar, LV_OBJ_FLAG_HIDDEN); arc.shut = true; show(s);   /* one of its answers, and no way round them */
}

/* Dim the screen after a while without a touch, then turn its light off; a tap wakes it (display.c, touch.c). */
/* ---------------- his show, the screensaver ----------------
   Show.c knows what he does and what a touch means, him.c draws him; here is what the screen has to do with it, as js/circle.js does it in the app. The eyes on the screen are
   the eyes of the show: they stay where they are while all the rest fades into the page, and only then go slowly to the middle; on the way back the rest fades in round
   them. While it plays LVGL draws nothing: whole pictures go past it to the glass, by both cores, and the screen lies under it as it was. */
enum { SHOW_BEGIN = -1, SHOW_WAKE = -2 };                   /* how it starts: from the beginning, or he only wakes up; else straight at a stage */
static struct {
    bool on, glance, plain, fresh, own, here, still, waking, rest, later, eyes_too, head, av, came, mine; lv_obj_t *scr, *net; lv_color_t pair[2]; lv_timer_t *clock; show_light light;   /* own: his eyes were on the screen; here: he wakes up on the screen, at his place there, and nothing else of it changes; glance: it is only looked at, and any touch ends it; still: he is in the middle from the start; waking: he only wakes up; rest: nobody asked for it, it is the screensaver; later: the picture of the screen is made when it's needed; av: it isn't his own show, but an avatar, or a clock with or without somebody in it, on a page of its own: js/avatar-stage.js draws all of it, in page; came: his first picture is there, and until then, wait, the screen stays as it is, and idle0 is how long nobody had touched it; mine: own, had it been Jonemo */
    float x, y, e, t, out, f, u, f0, u0; int rounds; uint32_t last, idle0; uint16_t *page, *under; const uint16_t *ground; him_pic *eyes, *asks, *pic; lv_color_t ink, paper; film_word tip[SAYS]; bool on_bulb, bent, behind, locked, bare; int stay; float low, small, said, wait, bx, by, bk; uint16_t *box;   /* x, y, e: his eyes on the screen, from its middle; f: how much of the page is there; u: how far he is on his way to the middle; page: the page with nothing on it; under: the screen; bent, box, bx, by, bk: he is in the edge (bounce.c): his picture without the dent, upright in its middle as much as he is turned, his ink against his page, and how the glass lies over it; tip: how to wake him; on_bulb: the finger is on it; low, small: where he stands and how big while they are up */
} sw;
static lv_obj_t *plays; static lv_event_cb_t plays_go; static void show_here(lv_obj_t *s, lv_event_cb_t go) { plays = s; plays_go = go; page_is(s, go); }   /* a page without circles where he may play too, and what opens it */
static float show_random(void) { return esp_random() / 4294967296.0f; }
static float in_out(float t) { return ease_soft(t); }
static bool on_home(void) { return mm_scr && mm_scr == lv_screen_active() && mm_items == home_items; }
static bool show_on(void) { return sw.on; }
static bool show_bare;                                      /* the next one is a dark page with the lock alone: it was locked by hand, and there is no screensaver */
static bool show_holds(void) { return sw.on && sw.stay && !sw.out; }   /* a lit bulb: nothing locks, and the time until it does begins anew once it is off */
static void secs_say(char *b, size_t n, int s) { if (s >= 120 && s % 60 == 0) snprintf(b, n, MENU_SHOW_MINS, s / 60); else snprintf(b, n, MENU_SHOW_SECS, s); }
static const char *bulb_says(void) {                        /* the step the bulb is on, and with it off what really happens then: the times of Brightness and of Require PIN */
    static char b[96]; char x[24], y[24]; const bool locks = pn.on && !pn.locked && have_seed; if (sw.stay) return sw.stay > 1 ? locks ? MENU_SHOW_BULB_HIGH : MENU_SHOW_BULB_BRIGHT : locks ? MENU_SHOW_BULB_LOW : MENU_SHOW_BULB_DIMMED;
    const int dim = !set_kept && he_naps() ? set_sleep_s : 0, off = !set_kept && !dim && set_off_on ? off_after() : 0, lock = locks ? LV_MIN((int)STY_PIN_IDLE_S, locks_from() + setting_int("pin_wait", SET_DEF_PIN_WAIT)) : 0; secs_say(x, sizeof x, dim ? dim : off); secs_say(y, sizeof y, lock);
    if (!dim && !off && !lock) return MENU_SHOW_BULB_BRIGHT; if (!lock) snprintf(b, sizeof b, dim ? MENU_SHOW_BULB_DIMS : MENU_SHOW_BULB_OFF, x); else if (dim || off) snprintf(b, sizeof b, dim ? MENU_SHOW_BULB_DIMS_LOCKS : MENU_SHOW_BULB_OFF_LOCKS, x, y); else snprintf(b, sizeof b, MENU_SHOW_BULB_LOCKS, y); return b;
}
static bool show_wants(void) { lv_obj_t *const s = lv_screen_active(); return s && (s == mm_scr || s == plays) && (show_bare || saver_who() >= 0 || clock_way()); }   /* there is somebody or something to show, and this is a page that may give way to it */
static bool show_can(bool moving) {                         /* moving: whatever still moves there doesn't matter. Never over a screen in the middle of something (shared/menu.js middle), a code, a new version that waits for a yes, or while anything moves */
    lv_obj_t *const s = lv_screen_active(); if (!show_wants() || sw.on || fm.on || keep_awake || lv_obj_has_flag(s, CODE_FILLS) || mm_dragging || pull.on || bar_o || gd.up || gd.low > 0 || guide_talking()) return false;
    if (!moving && (arr.timer || mm_glide_ms || mm_falling)) return false;
    if (s == mm_scr) for (int i = 0; i < MENU_MIDDLE_N; i++) if (!strcasecmp(mm_name, LT(MENU_MIDDLE[i]))) return false;
    if (way_plain()) return false;                          /* his show needs both pictures */
    for (int k = 0; k < 2; k++) { if (shot_open(&fm.shot[0], NULL) && shot_open(&fm.shot[1], NULL) && (sw.pic || (sw.pic = him_new(true))) && (sw.eyes || (sw.eyes = him_new(false))) && (sw.asks || (sw.asks = him_new_short(1000)))) return true; if (!k) ui_spare(); }   /* no memory: what is only kept to be quick goes first */
    return false;
}
static void show_shut(void);
static void show_page(void) {                               /* the page alone, in the colors of the screen he comes over, with nothing on it */
    lv_obj_t *o = lv_obj_create(NULL); lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0); page_face(o); sw.paper = NAVY; sw.ink = LIGHT;
    if (sw.bare) { const lv_color_t c[2] = { lv_color_hex(PAL(0, 0)), lv_color_hex(PAL(0, 1)) }; const int dark = lv_color_brightness(c[0]) > lv_color_brightness(c[1]); sw.paper = c[dark]; sw.ink = c[!dark]; lv_obj_set_style_bg_image_src(o, NULL, 0); lv_obj_set_style_bg_grad_dir(o, LV_GRAD_DIR_NONE, 0); lv_obj_set_style_bg_color(o, sw.paper, 0); }
    lv_obj_add_event_cb(o, glass_shade, LV_EVENT_DRAW_MAIN, NULL); lv_obj_update_layout(o); rows_of(o, sw.page, 0, FILM_W); lv_obj_delete(o);
}
#define BOX 240
#if ROOMY
static bool show_bent(float x, float y, float k) {          /* with a dent in him: first he is drawn apart, then every point of the glass asks where on him it comes from. There he stands in two colors of its own: how far its red is from the ground's says how much of him is at a place, and its green how much of that is ink */
    sw.bx = LCD_R + x; sw.by = LCD_R + y; sw.bk = k; if (!bounce_on() || !bounce_ready() || bounce_far() * k > BOX / 2 - 3 || !(sw.box || (sw.box = heap_caps_malloc(BOX * BOX * 2, OUTSIDE_MEM)))) return false;
    const bool day = lv_color_brightness(sw.paper) > lv_color_brightness(sw.ink); static uint16_t key[BOX]; for (int i = 0; i < BOX; i++) key[i] = day ? 0x07FF : 0xF800;
    memset(sw.box, day ? 255 : 0, BOX * BOX * 2); him_begin(sw.pic, day ? lv_color_black() : lv_color_white(), day ? lv_color_hex(0x00FFFF) : lv_color_hex(0xFF0000)); him_ground(sw.pic, key, 0); show_at(sw.pic, BOX / 2, BOX / 2, k); him_finish(sw.pic); him_rows(sw.pic, sw.box, BOX, 0, 0, BOX - 1, BOX - 1); return true;
}
static void FAST_CODE show_bent_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {
    const bounce_place *const q = bounce_at(); const float cx = sw.bx + q->x * sw.bk, cy = sw.by + q->y * sw.bk, R = bounce_far() * sw.bk + 6, to = 1 / sw.bk; const uint16_t ink = lv_color_to_u16(sw.ink); const bool day = lv_color_brightness(sw.paper) > lv_color_brightness(sw.ink); const int none = day ? 63 : 0, bare = day ? 31 : 0;
    for (int y = LV_MAX(y1, (int)(cy - R)); y <= LV_MIN(y2, (int)(cy + R)); y++) for (int x = LV_MAX(x1, (int)(cx - R)); x <= LV_MIN(x2, (int)(cx + R)); x++) {
        float o[2]; const float rim = bounce_from((x + .5f - sw.bx) * to, (y + .5f - sw.by) * to, o); if (rim <= 0) continue; const float u = o[0] * sw.bk + BOX / 2 - .5f, v = o[1] * sw.bk + BOX / 2 - .5f; if (u < 0 || v < 0 || u >= BOX - 1 || v >= BOX - 1) continue;
        const int i = (int)u, j = (int)v; const float p = u - i, h = v - j; const uint16_t *const b = sw.box + j * BOX + i; const float g = ((b[0] >> 5 & 63) * (1 - p) + (b[1] >> 5 & 63) * p) * (1 - h) + ((b[BOX] >> 5 & 63) * (1 - p) + (b[BOX + 1] >> 5 & 63) * p) * h;
        const float d = ((b[0] >> 11) * (1 - p) + (b[1] >> 11) * p) * (1 - h) + ((b[BOX] >> 11) * (1 - p) + (b[BOX + 1] >> 11) * p) * h; uint16_t *const t = px + (y - y1) * stride + x - x1;
        const uint32_t all = (uint32_t)(fabsf(d - bare) * rim * (32 / 31.0f) + .5f), m = (uint32_t)(fabsf(g - none) * rim * (32 / 63.0f) + .5f); if (all > m) *t = mix32(*t, sw.ground[y * FILM_W + x], all); if (m) *t = mix32(*t, ink, m);
    }
}
#endif
static void show_him(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* him; while something is up over him nothing of him comes out of his own smaller circle */
    if (sw.bare) return;
#if ROOMY
    if (sw.bent) { show_bent_rows(px, stride, x1, y1, x2, y2); return; }
#endif
    if (sw.small >= 1) { him_rows(sw.pic, px, stride, x1, y1, x2, y2); return; }
    const float r = LCD_R * sw.small; for (int y = y1; y <= y2; y++) { const float d = y + .5f - LCD_R - sw.low, h = r * r - d * d; if (h <= 0) continue; const int w = (int)sqrtf(h), a = LV_MAX(x1, LCD_R - w), b = LV_MIN(x2, LCD_R + w - 1); if (a <= b) him_rows(sw.pic, px + (y - y1) * stride + a - x1, stride, a, y, b, y); }
}
#define BULB_R ((int)(STY_BULB_SIZE / 2) + 12)            /* with the room that a clock gives it */
static void show_signs(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* the bulb and the lock. An avatar is in the page's own picture, and goes in front of the bulb all the same: where he crosses the glass, or is no plain page, the picture is put back */
#if ROOMY
    const float up = LV_MAX(sw.tip[SAY_WAKE].opa, sw.tip[SAY_BULB].opa), a = LV_MAX(up, bulb_lock()); if (clock_way() && (sw.av || sw.behind) && (a > 0 || bulb_seen() > 0)) {   /* the clock gives way under the bulb, the line and the lock */
        const film_word *const w = &sw.tip[sw.tip[SAY_BULB].opa > sw.tip[SAY_WAKE].opa ? SAY_BULB : SAY_WAKE]; const float half = w->w / 2.0f + STY_WAKE_CLEARS1, soft = STY_WAKE_CLEARS2; const uint16_t *const own = fm.shot[1].px; const bounce_place *const q = bounce_at(); const float R = sw.av && saver_who() >= 0 && bounce_on() ? bounce_far() + 2 : 0;
        for (int part = a <= 0 ? 1 : 0; part < 2; part++) {   /* what stands low, down to the home bar, then the bulb */
            const float mid = LCD_R + (part ? STY_BULB_Y : STY_BULB_LOW), r = (part ? STY_BULB_SIZE : STY_BULB_LOW_SIZE) / 2 + 3, k0 = part ? bulb_seen() : bulb_lock(), wide = (part ? r : LV_MAX(half, r)) + soft; if (part && k0 <= 0) break;
            for (int y = LV_MAX(y1, (int)((part ? mid - r : w->y - STY_WAKE_CLEARS0) - soft)); y <= LV_MIN(y2, (int)(mid + r + soft + (part ? 0 : STY_BULB_LOW_SIZE))); y++) for (int x = LV_MAX(x1, LCD_R - (int)wide); x <= LV_MIN(x2, LCD_R + (int)wide); x++) {
                const float X = fabsf(x + .5f - LCD_R), Y = fabsf(y + .5f - w->y), L = hypotf(X, part ? y + .5f - mid : LV_MIN(y + .5f - mid, LV_MAX(0.0f, y + .5f - mid - STY_BULB_LOW_SIZE))), k = LV_MAX(part ? 0.0f : up * LV_CLAMP(0.0f, (half + soft - X) / soft, 1.0f) * LV_CLAMP(0.0f, (STY_WAKE_CLEARS0 + soft - Y) / soft, 1.0f), k0 * LV_CLAMP(0.0f, (r + soft - L) / soft, 1.0f));
                if (k <= 0 || (R > 0 && hypotf(x + .5f - LCD_R - q->x, y + .5f - LCD_R - q->y) < R)) continue; uint16_t *const t = px + (y - y1) * stride + x - x1; *t = mix32(*t, own[y * FILM_W + x], (uint32_t)(32 * k + .5f));
            }
        }
    }
#endif
    if (bar_on && !sw.waking) home_bar_rows(px, stride, x1, y1, x2, y2, sw.ink, sw.paper, 1, 0, LV_MAX(LV_MAX(sw.tip[SAY_WAKE].opa, sw.tip[SAY_BULB].opa), bulb_lock()), 1);   /* the home bar, where it always is: that is where the swipe begins */
    if (!bulb_there()) return; him_rows(sw.asks, px, stride, x1, y1, x2, y2);
#if ROOMY
    if (!sw.av || saver_who() < 0) return; const bool flat = !clock_way(); if (!flat && !bounce_on()) return; const int c = LCD_R + (int)STY_BULB_Y; const uint16_t page = sw.page[(2 * LCD_R - 16) * FILM_W + LCD_R]; const bounce_place *const q = bounce_at(); const float R = bounce_far() + 2;
    for (int y = LV_MAX(y1, c - BULB_R); y <= LV_MIN(y2, c + BULB_R); y++) for (int x = LV_MAX(x1, LCD_R - BULB_R); x <= LV_MIN(x2, LCD_R + BULB_R); x++) { const uint16_t p = sw.page[y * FILM_W + x]; if (flat ? p != page : hypotf(x + .5f - LCD_R - q->x, y + .5f - LCD_R - q->y) < R) px[(y - y1) * stride + x - x1] = p; }
#endif
}
static void show_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {   /* on both cores at once: only reads sw */
    const int w = x2 - x1 + 1; const uint32_t m = (uint32_t)(sw.f * 32 + .5f);
    for (int y = y1; y <= y2; y++) {
        uint16_t *const o = px + (y - y1) * stride; const uint16_t *const g = sw.page + y * FILM_W + x1, *b = sw.under + y * FILM_W + x1;
        if (sw.here) { memcpy(o, b, 2 * (size_t)w); continue; }
        if (m >= 32) { memcpy(o, g, 2 * (size_t)w); continue; }
        uint16_t row[FILM_W]; if (sw.head) { memcpy(row, b, 2 * (size_t)w); him_rows(him_cp, row, w, x1, y, x2, y); dome_over(row, w, b, w, NULL, x1, y, x2, y); b = row; }
        if (!m) memcpy(o, b, 2 * (size_t)w); else for (int x = 0; x < w; x++) o[x] = mix32(b[x], g[x], m);
        memcpy(row, o, 2 * (size_t)w); show_him(row, w, x1, y, x2, y); dome_over(row, w, o, w, sw.ground + y * FILM_W + x1, x1, y, x2, y); for (int x = 0; x < w; x++) if (row[x] != o[x]) o[x] = mix32(o[x], row[x], m);
    }
#if ROOMY
    if (sh.on && m >= 32) him_rows(sh.p, px, stride, x1, y1, x2, y2);
#endif
    const bool all = m >= 32 || sw.here; if (!all && sw.eyes_too) him_rows(sw.eyes, px, stride, x1, y1, x2, y2);
    show_signs(px, stride, x1, y1, x2, y2);
    for (int i = 0; i < SAYS; i++) if (sw.tip[i].a && sw.tip[i].opa > .02f) film_word_rows(&sw.tip[i], px, stride, x1, y1, x2, y2);
    if (all) for (int y = y1; y <= y2; y++) { uint16_t row[FILM_W], *const o = px + (y - y1) * stride; memcpy(row, o, 2 * (size_t)w); show_him(o, stride, x1, y, x2, y); if (!bounce_on()) dome_over(o, stride, row, w, sw.ground + y * FILM_W + x1, x1, y, x2, y); }   /* he goes in front of the lock and the line that says how to wake him. The glass is over him too, not only over the page, but on his way across it: there its shade would hide the very edge that he touches */
    if (all && sw.eyes_too) him_rows(sw.eyes, px, stride, x1, y1, x2, y2);
}
static void show_says(int i) { const char *const t = lights_say(i); const lv_font_t *const f = i == SAY_BULB && text_w(t, says_font(i)) > STY_BULB_SAYS_W ? &lv_font_montserrat_16 : says_font(i); heap_caps_free(sw.tip[i].a); sw.tip[i].a = NULL; film_mask(&sw.tip[i], t, (int)strlen(t), f); }   /* the bulb's longest words in smaller letters, so that the glass never cuts them */
static void show_word(int i, float y, float opa) { film_word *const t = &sw.tip[i]; t->x = LCD_R; t->y = LCD_R + y; t->opa = opa; t->ink = lv_color_to_u16(sw.ink); }
static bool clock_behind(void) { return !saver_who() && clock_way(); }   /* Jonemo plays his show over the clock, which is quieter there */
static void show_room(void) {                               /* between the bulb and the line under him, or the lock over that, he is as big as fits */
    const float k = sw.out > 0 ? sw.u0 > 0 ? sw.u / sw.u0 : 0 : 1, top = mixf(-LCD_R, STY_BULB_ROOM0, wake_much() * k), low = mixf(LCD_R, mixf(STY_WAKE_ROOM, STY_BULB_ROOM1, bulb_lock()), wake_much() * k); sw.small = LV_MIN(1.0f, (low - top) / (2 * LCD_R) / (clock_behind() ? STY_SHOW_BEHIND_SIZE : 1)); sw.low = (low + top) / 2;
}
#if ROOMY
/* Seconds that glide, over a clock that he plays over: drawn in every picture of his show, where they stand at that moment, so they go as evenly as he does. In the clock's own pictures, of which there are fewer and which come when they are done, they went by fits and starts (sh) */
static void hand_ends(void) { him_free(sh.p); sh.p = NULL; sh.on = false; sh.k = 0; sh.last = 0; }
static void hand_make(void) {
    int how; float from, s; sh.on = sw.behind && sw.f >= 1 && jspage_hand(&how, &from, &s) && (sh.p || (sh.p = him_new_short(700))); if (!sh.on) { sh.k = 0; sh.last = 0; return; }
    const int64_t now = esp_timer_get_time(); float dt = 0; if (sh.last) { const float ms = (now - sh.last) / 1000.0f; dt = ms / 1000; sh.n++; if (sh.n > 30) { sh.every += (ms - sh.every) * .03f; sh.most = LV_MAX(sh.most, ms); } else sh.every = ms; } else { sh.n = 0; sh.most = 0; } sh.last = now;
    sh.from = sh.k > 0 ? sh.from + (from - sh.from) * LV_MIN(1.0f, dt * 6) : from; sh.k = LV_MIN(1.0f, sh.k + dt * 4 + .01f); const float a = s / 60 * 2 * (float)M_PI, x = sinf(a), y = -cosf(a);
    him_pic *const p = sh.p; him_begin(p, lv_color_mix(sw.ink, sw.paper, (uint8_t)(255 * STY_SHOW_BEHIND)), sw.paper); him_ground(p, fm.shot[1].px, FILM_W); him_alpha(p, sh.k); him_shift(p, LCD_R, LCD_R);
    if (how == 1) { him_disc(p, x * 172.5f, y * 172.5f, 9, HIM_PAGE); him_disc(p, x * 172.5f, y * 172.5f, 5.5f, HIM_INK); }
    else if (how == 2) { const float a0 = s < .8f ? ease_soft(s / .8f) * 2 * (float)M_PI : 0, a1 = s < .8f ? 2 * (float)M_PI : a; float o[121][2]; const int n = LV_CLAMP(2, (int)((a1 - a0) * 19), 120) + 1; for (int i = 0; i < n; i++) { const float q = a0 + (a1 - a0) * i / (n - 1); o[i][0] = 174 * sinf(q); o[i][1] = -174 * cosf(q); } him_line(p, o, n, 6, HIM_INK); }
    else { const float o[2][2] = { { x * sh.from, y * sh.from }, { x * 168, y * 168 } }; him_line(p, o, 2, 2.6f, HIM_INK); }
    him_finish(p);
}
static void show_page_of(void) { jspage_who w = saver_is(); const float much = clock_behind() ? STY_SHOW_BEHIND : 1; w.behind = clock_behind(); if (w.behind) w.who = -1; w.ground = fm.shot[1].px; w.ink[0] = lv_color_to_u32(lv_color_mix(sw.ink, sw.paper, (uint8_t)(255 * much))) & 0xFFFFFF; w.ink[1] = lv_color_to_u32(lv_color_mix(sw.ink, sw.paper, (uint8_t)(140 * much))) & 0xFFFFFF; sw.pair[0] = sw.paper; sw.pair[1] = sw.ink; jspage_stage(&w); jspage_room(0, 0, 1); }
static void show_inks(void) {                               /* what stands over it: an avatar's page is light and has the base pair; a clock and Jonemo stand on the page he came over, in its own two colors */
    if (saver_who() <= 0 || clock_way()) { sw.paper = sw.pair[0]; sw.ink = sw.pair[1]; return; }
    const lv_color_t c[2] = { lv_color_hex(PAL(0, 0)), lv_color_hex(PAL(0, 1)) }; const bool day = lv_color_brightness(c[0]) > lv_color_brightness(c[1]); const uint16_t at = sw.page[(2 * LCD_R - 16) * FILM_W + LCD_R]; const bool light = (at >> 5 & 63) > 32; sw.paper = c[light ? !day : day]; sw.ink = c[light ? day : !day];
}
#define PAGE_WAITS 12                                       /* seconds until its first picture; without one there is no room for it */
static bool show_other(void) {                              /* the avatar who isn't Jonemo, or only a clock: true when there is another picture */
    bool fresh; const uint16_t *const p = jspage_picture(&fresh); if (p) { sw.page = (uint16_t *)p; sw.came = true; show_inks(); }
    else if (jspage_full() || sw.wait > PAGE_WAITS) { jspage_close(); sw.av = false; if (saver_who() < 0) { show_shut(); return false; } sw.own = sw.mine; sw.page = fm.shot[1].px; show_page(); }   /* there is no room for him: then Jonemo comes */
    return fresh;
}
#endif
#if ROOMY
/* Once an avatar or a clock has the whole glass and nothing stands over it but a lit bulb, a picture is only the rows of it that are new; and without a new one there is nothing to do */
static const uint16_t *plain_px; static void plain_paint(uint16_t *px, int stride, int x1, int y1, int x2, int y2) { for (int y = y1; y <= y2; y++) memcpy(px + (y - y1) * stride, plain_px + y * FILM_W + x1, 2 * (size_t)(x2 - x1 + 1)); show_signs(px, stride, x1, y1, x2, y2); }
static bool under_bulb(const int b[4]) { const int r = BULB_R, y = LCD_R + (int)STY_BULB_Y; return bulb_there() && b[0] <= LCD_R + r && b[2] >= LCD_R - r && b[1] <= y + r && b[3] >= y - r; }
static bool show_plain(void) {
    if (sw.out > 0 || sw.waking || sw.f < 1 || sw.u < 1 || !bulb_rests() || bulb_lock() > 0 || wake_much() > 0 || !sw.av || !sw.came) return sw.plain = false;
    if (!sw.plain) { sw.plain = true; return false; } int b[4]; if (sw.fresh && jspage_new(b) && (under_bulb(b) || !display_direct(sw.page, b[0], b[1], b[2], b[3]))) { plain_px = sw.page; display_paint_rows(plain_paint, b[1], b[3]); } return true;   /* the first one goes the long way, all of it */
}
#endif
static void show_picture(void) {                            /* over the screen: the page fades in, then he on it */
    float x, y, e; show_eye(&x, &y, &e); const float u = sw.u, E = mixf(sw.e, e, u), X = mixf(sw.x, x, u), Y = mixf(sw.y, y, u), k = E / e;
    show_room(); const float s = sw.small, l = sw.low; sw.bent = false; sw.ground = sw.here ? sw.under : fm.shot[1].px;
    if (sw.av) { him_begin(sw.pic, sw.ink, sw.paper); him_finish(sw.pic); him_begin(sw.eyes, sw.ink, sw.paper); him_finish(sw.eyes); sw.eyes_too = sw.head = false; const bool keeps = clock_way() && !jspage_juggles(); jspage_room(0, keeps ? 0 : l * 180 / LCD_R, keeps ? 1 : s); } else {   /* a clock keeps its size and its place, whatever comes and goes at the edges; but who juggles it stands where the lock comes */
#if ROOMY
    hand_make(); sw.bent = !sw.bare && show_bent((X - x * k) * s, (Y - y * k) * s + l, k * s);
#endif
    if (!sw.bent && !sw.bare) { him_begin(sw.pic, sw.ink, sw.paper); him_ground(sw.pic, sw.ground, FILM_W); show_draw(sw.pic, u < 1 || s < 1, (X - x * k) * s, (Y - y * k) * s + l, k * s); him_finish(sw.pic); }
    sw.eyes_too = sw.own && !sw.here && (u < 1 || sw.f < 1);            /* his eyes never fade: they are the same ones all the way. */
    const him_has has = him_face_has(); const unsigned worn = him_wears(); sw.head = sw.eyes_too && sw.f < 1 && (worn || has.brow || has.lash || has.nose || has.mouth) && (him_cp || (him_cp = him_new(false)));   /* all he has on this screen goes with his eyes, as it fades: he is one */
    if (sw.head) { him_pose q = him_was, v; show_pose(&v); q.px = v.px; q.py = v.py; q.pr = v.pr; q.lid = v.lid; q.lidR = v.lidR; const float hx = LCD_R + X * s, hy = LCD_R + Y * s + l; him_begin(him_cp, sw.ink, sw.paper); him_shift(him_cp, hx, hy); him_turn(him_cp, show_tilt()); if (worn) him_dressed(him_cp, 0, 0, E * s, worn, has, &q); him_face(him_cp, 0, 0, E * s, &q, has, false); him_finish(him_cp); }
    him_begin(sw.eyes, sw.ink, sw.paper); if (sw.eyes_too) { him_pose q; show_pose(&q); him_shift(sw.eyes, LCD_R + X * s, LCD_R + Y * s + l); him_turn(sw.eyes, show_tilt()); him_face(sw.eyes, 0, 0, E * s, &q, (him_has){ 0 }, false); } him_finish(sw.eyes); }
    him_begin(sw.asks, sw.ink, sw.paper); bulb_draw(sw.asks, lv_color_to_u16(sw.ink), lv_color_to_u16(sw.paper)); him_finish(sw.asks);   /* the bulb and the lock */
    const float said = LV_CLAMP(0.0f, sw.said / STY_BULB_FADE_S, 1.0f) * wake_much(); const float at = STY_WAKE_WORDS_Y; show_word(SAY_WAKE, at, wake_says() * LV_MAX(0.0f, 1 - 2 * said)); show_word(SAY_BULB, at, LV_MAX(0.0f, 2 * said - 1));   /* what the bulb did stands in the line's place: he is never there */
    display_paint(show_paint);
}
static void show_shut(void) {                               /* it is over, and LVGL has its screen back */
    if (!sw.on) return;
    sw.on = sw.bare = false; sw.stay = 0; bulb_ends(); wake_open(); if (sw.clock) { lv_timer_delete(sw.clock); sw.clock = NULL; } if (sw.net) { lv_obj_delete(sw.net); sw.net = NULL; }
    lv_display_enable_invalidation(NULL, true); lv_obj_invalidate(lv_screen_active()); lv_obj_invalidate(lv_layer_top()); lv_obj_invalidate(lv_layer_sys());
    for (int i = 0; i < SAYS; i++) { heap_caps_free(sw.tip[i].a); sw.tip[i].a = NULL; }
    heap_caps_free(sw.box); sw.box = NULL; him_free(sw.pic); sw.pic = NULL; him_new_p = him_new_c = true; if (sleep_stage < 2) lv_display_trigger_activity(NULL);
#if ROOMY
    hand_ends(); if (sw.av || sw.behind) { sw.av = sw.behind = false; sw.wait = 0; jspage_close(); } own_eyes(); jp_again();
#endif
}
static void show_level(int level) { if (level == sleep_stage && level == display_sleeping()) return; sleep_stage = level; if (level >= 2) clock_keep(true);   /* it goes dark: a good moment to save the time */
    display_sleep(level); }
static bool show_rests(void) { return sw.on && sw.rest && !sw.out; }   /* it plays as the screensaver, not because somebody asked for it */
static bool show_starts(void) { return show_rests() && (sw.f < 1 || sw.u < 1); }   /* and still comes out of the page */
static bool show_stays(void) { return show_rests() && sleep_stage < 2; }
static void show_moves(void) { sw.scr = lv_screen_active(); sw.own = false; sw.later = true; }   /* another page is under it from now on, and that is where he wakes up */
static void show_under(void) {                              /* the screen as it is now, without him: he is there already, and there is never a second one */
    lv_obj_t *const all[2] = { sw.own && him_o && him_on(sw.scr) ? him_o : NULL, sw.own ? him_c : NULL }; for (int i = 0; i < 2; i++) if (all[i]) lv_obj_add_flag(all[i], LV_OBJ_FLAG_HIDDEN);
    lv_obj_update_layout(sw.scr); rows_of(sw.scr, sw.under, 0, FILM_W); for (int i = 0; i < 2; i++) if (all[i]) lv_obj_remove_flag(all[i], LV_OBJ_FLAG_HIDDEN);
}
static void show_eyes_back(void) {                          /* his eyes go on as they are in the show */
    him_pose q; show_pose(&q); if (sw.own) { look_x = look_a = look_tx = q.px; look_y = look_b = look_ty = q.py; } eye_next = lv_tick_get() + 900; eye_blink = 0; eye_sleep = eyes_lid = sw.here ? LV_CLAMP(0.0f, LV_MAX(q.lid, q.lidR), 1.0f) : 0;
}
static void show_back(void) {                               /* back: his eyes to their place, and the screen round them */
    sw.out = 1e-6f; sw.f0 = sw.f; sw.u0 = sw.u; show_level(0); if (sw.later || sw.own) { sw.later = false; show_under(); } sw.last = lv_tick_get();
}
static void show_over(void) {
    if (!sw.on || sw.out > 0) return;
    if (sw.here) { show_eyes_back(); show_shut(); return; }
    show_land(); sw.light.offer = false; show_back(); lv_obj_remove_flag(sw.net, LV_OBJ_FLAG_CLICKABLE); for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in)) lv_indev_wait_release(in);   /* this touch presses nothing */
}
static void show_leave(void) { show_over(); }                /* a finger asked for the screen: it is there at once, however long it had been dark */
static void show_bulb(void) {                               /* a tap on the bulb: its next step, off, low or high, until the show is left; he plays on, and it says which for a moment */
    sw.stay = (sw.stay + 1) % 3; bulb_flips(sw.stay); lights_of(&sw.light); light_keep(&sw.light, sw.stay > 1 || (!sw.stay && set_kept)); sw.light.low = sw.stay == 1; if (sw.light.low) { sw.light.dim_s = set_sleep_s > 0 ? set_sleep_s : SET_DEF_SLEEP_S; sw.light.off_s = 0; }   /* low dims as Brightness says, also where that is switched off there */
    sw.light.offer = true; show_level(0); if (sw.stay) show_nod(); show_says(SAY_BULB); sw.said = STY_BULB_SAYS_S;
}
static void show_touched(lv_event_t *e) {
    if (!sw.on || sw.out > 0) return; const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); const float x = p.x - LCD_R, y = p.y - LCD_R; const bool lost = c == LV_EVENT_PRESS_LOST;
    if (sw.waking || sw.glance) { if (c == LV_EVENT_PRESSED) show_over(); return; }
    static float x0, y0; bool first = c == LV_EVENT_PRESSED;
    if (first && (sw.on_bulb = bulb_hit(x, y))) { x0 = x; y0 = y; } if (sw.on_bulb) {   /* a tap is the bulb's, a swipe from there one like any other */
        if (hypotf(x - x0, y - y0) <= STY_WAKE_STILL) { bulb_stays(); if (sw.light.offer) light_stay(&sw.light); if (c == LV_EVENT_PRESSED || c == LV_EVENT_PRESSING) return; sw.on_bulb = false; if (!lost) show_bulb(); return; }
        sw.on_bulb = false; if (wake_down(&sw.light, x0, y0)) { show_leave(); return; } first = false; show_level(0);
    }
    if (first && sleep_stage) show_level(0);
    if (c == LV_EVENT_PRESSED ? wake_down(&sw.light, x, y) : c == LV_EVENT_PRESSING ? wake_move(&sw.light, x, y) : wake_up(&sw.light, x, y, lost)) show_leave();
}
static void show_lit(void) {                                /* touch.c brought the light back: that touch is his too */
    if (sw.waking) { show_over(); return; } if (wake_down(&sw.light, 0, 0)) { show_leave(); return; } wake_up(&sw.light, 0, 0, true); show_level(0);
}
static void show_tick(lv_timer_t *t) {
    if (lv_screen_active() != sw.scr || fm.on) { show_shut(); return; }   /* another screen came up meanwhile */
    const float dt = LV_MIN(lv_tick_elaps(sw.last), 150u) / 1000.0f; sw.last = lv_tick_get(); if (dt <= 0) return;
    if (!sw.out && !sw.on_bulb && display_sleeping() < sleep_stage) { show_lit(); if (!sw.on) return; }
#if ROOMY
    if (sw.av && !sw.came && !sw.out) {                     /* the page is still up as it was, and a finger on it is its own: then nothing comes over it */
        sw.wait += dt; if (lv_display_get_inactive_time(NULL) < sw.idle0) { show_shut(); return; } sw.idle0 = lv_display_get_inactive_time(NULL); show_other(); if (!sw.on) return; if (sw.came || !sw.av) lv_obj_remove_flag(sw.net, LV_OBJ_FLAG_HIDDEN); if (sw.av) return;
    }
#endif
    if (sw.out > 0) {
        sw.out += dt; const float s = sw.out / (STY_SHOW_BACK_MS / 1000.0f); sw.u = sw.u0 * (1 - in_out(s / .7f)); sw.f = sw.f0 * (1 - in_out((s - .35f) / .65f));
        if (s >= 1) { show_eyes_back(); show_shut(); return; }
    } else if (sw.here) sw.t += dt; else { sw.t += dt; sw.f = in_out(sw.t * 1000 / STY_SHOW_FADE_MS); sw.u = sw.still ? 1 : in_out((sw.t * 1000 - STY_SHOW_FADE_MS) / STY_SHOW_MOVE_MS); }
    if (sw.said > 0) sw.said = LV_MAX(0.0f, sw.said - dt);
    if (!sw.out && !sw.waking) {
        light_tick(&sw.light, dt); if (pn.locked && !sw.locked) { sw.locked = true; if (!sw.bare) wake_comes(&sw.light); }   /* they come and go with the line that says how to wake him; a lit bulb stays, and so does a lock that is all there is */
        if (sw.light.offer || sw.stay) { if (!bulb_up()) bulb_comes(sw.stay); bulb_stays(); } if (pn.locked && (sw.light.offer || sw.bare)) bulb_locks();
        show_level(sw.light.level); if (sleep_stage == 2) bulb_ends(); bulb_step(dt);
    }
    if (sw.out > 0) { bulb_goes(); bulb_step(dt); }
    if (sleep_stage == 2) return;                           /* nobody can see him: he goes on when the light is back */
    for (float left = dt; left > .0005f; left -= .05f) { show_step(LV_MIN(left, .05f)); wake_step(&sw.light, LV_MIN(left, .05f)); }
    if (show_rounds() != sw.rounds) { sw.rounds = show_rounds(); light_ended(&sw.light); }
    if (sw.waking ? !show_waking() : !light_playing(&sw.light)) { show_over(); if (!sw.on) return; }
#if ROOMY
    if (sw.behind) { bool fresh; const uint16_t *const p = jspage_picture(&fresh); if (jspage_full()) { jspage_close(); sw.behind = false; sw.page = fm.shot[1].px; } else if (p) sw.page = (uint16_t *)p; }   /* no room for the clock: he goes on without it */
    if (sw.bare && sw.f >= 1 && sw.u >= 1 && !sw.out && wake_much() <= 0 && bulb_rests()) { if (sw.plain) return; sw.plain = true; } else if (sw.bare) sw.plain = false;   /* nothing moves there */
    if (sw.plain && !sw.bare && display_direct_busy()) return; if (sw.av && sw.came) { sw.fresh = show_other(); if (jspage_full()) show_over(); } if (!sw.bare && show_plain()) return;
#endif
    show_picture();
}
static bool glance;                                         /* the next one is only looked at */
static void show_start(int how, bool slept) {               /* slept: he really has, so waking up takes him longer */
    lv_obj_t *const s = lv_screen_active(); if ((how != SHOW_BEGIN && !glance && !page_eyes) || !show_wants() || fm.on || keep_awake) return; jp_rest(); if (!show_can(how == SHOW_WAKE || how >= 0)) { jp_again(); return; }
    quick_away(); guide_shut(); if (how != SHOW_WAKE) lv_refr_now(NULL); sw.on = true; sw.bare = show_bare; sw.stay = 0; sw.glance = glance; sw.scr = s; sw.page = fm.shot[1].px; sw.under = fm.shot[0].px; sw.net = NULL; sw.waking = how == SHOW_WAKE; sw.rest = how == SHOW_BEGIN; sw.still = sw.waking; sw.out = 0;
    sw.own = him_on(s) && !him_light && page_eyes && !sw.bare; sw.here = sw.waking && sw.own && !sleep_stage; sw.x = sw.own ? him_x - LCD_R : 0; sw.y = (sw.own ? eye_at : STY_FACE_EYE_Y) - LCD_R; sw.e = sw.own ? eye_r : STY_FACE_EYE_PX; sw.mine = sw.own; sw.av = sw.came = sw.plain = false; sw.wait = 0;
    const bool lit = !sw.waking || !sleep_stage; if (sw.here) show_under(); else if (lit) display_picture(sw.under); sw.later = !sw.here && (sw.waking || mm_timer || arr.timer); sw.t = lit ? 0 : 100; sw.f = sw.u = lit ? 0 : 1; show_page();
    light_init(&sw.light, rests_after(), 0, 0); lights_of(&sw.light); sw.light.sure_s = STY_SHOW_SURE_S; sw.light.stay_s = STY_WAKE_STAY_S; sw.light.idle = sw.waking ? 0 : lv_display_get_inactive_time(NULL) / 1000.0f; if (how == SHOW_BEGIN && sw.light.idle < sw.light.sleep_s + 1) sw.light.idle = sw.light.sleep_s - .01f;   /* he falls asleep now */
    wake_open(); bulb_ends(); sw.on_bulb = sw.locked = false; show_says(SAY_WAKE);
    show_look look = { .day = lv_color_brightness(sw.paper) > lv_color_brightness(sw.ink), .fall_s = mo_fall(), .random = show_random, .pic = ROOMY && (sw.waking || !saver_who()) ? sw.pic : NULL, .size = 1 };
#if ROOMY
    if (!sw.waking && clock_behind()) look.size = STY_SHOW_BEHIND_SIZE;
#endif
    look.dark = look.day ? sw.ink : sw.paper; look.light = look.day ? sw.paper : sw.ink;
    for (int i = 0; i < 5; i++) { look.marbles[i] = lv_color_to_u16(lv_color_hex(pal_def[i + 1][0])); look.deep[i] = lv_color_to_u16(lv_color_hex(pal_def[i + 1][1])); }   /* Glacier, Burgundy, Lavender, Sage, Citrus */
    if (!sw.waking) { him_eyes(-1, 0, 0); him_clock(-1, 0, false, false, 1, false); } show_open((show_parts){ (him_has){ .brow = face_set[F_BROW] != 0, .lash = face_set[F_LASH] != 0, .nose = face_set[F_NOSE] != 0, .mouth = face_set[F_MOUTH] != 0 }, face_set[F_HANDS] != 0, him_owns() }, &look); him_pose was = him_now(); was.lid = was.lidR = 0; was.pr = STY_FACE_PUPIL;
    if (sw.waking) { him_has face = sw.here ? him_face_has() : (him_has){ 0 }; show_wake(slept, face, sw.here ? him_wears() : 0); show_settled(); } else { if (how >= 0) { show_goto(how); light_play(&sw.light); } else show_begin(); if (sw.bare) light_play(&sw.light); sw.light.mine = set_kept; sw.light.kept = set_kept || how >= 0; show_settled(); show_step(1 / 60.0f); if (sw.own) show_take(&was); }
#if ROOMY
    sw.behind = false; if (!sw.waking && !sw.bare && (saver_who() || clock_way())) { show_page_of(); const bool open = jspage_open("CIRCLE_AVATAR", "stage", FILM_W); if (open && clock_behind()) sw.behind = true; else if (open) { sw.av = true; sw.own = false; } }
#endif
    sw.rounds = show_rounds(); lv_display_enable_invalidation(NULL, false); show_level(sw.light.level); if (sw.waking) lv_display_trigger_activity(NULL);
    lv_obj_t *n = sw.net = lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(n); lv_obj_set_size(n, 2 * LCD_R, 2 * LCD_R); lv_obj_add_flag(n, LV_OBJ_FLAG_CLICKABLE); lv_obj_remove_flag(n, LV_OBJ_FLAG_SCROLLABLE); for (int i = 0; i < 4; i++) lv_obj_add_event_cb(n, show_touched, pull_when[i], NULL);   /* catches every touch */
    if (sw.av) lv_obj_add_flag(n, LV_OBJ_FLAG_HIDDEN); sw.idle0 = 0; sw.last = lv_tick_get(); sw.clock = lv_timer_create(show_tick, 16, NULL); display_motion(MOTION_MENU); show_picture();
}
static bool show_start_rests(void) { guide_shut(); show_bare = !he_rests() || (saver_who() < 0 && !clock_way()); show_start(SHOW_BEGIN, false); show_bare = false; return sw.on; }   /* the screensaver, before its time; without one a dark page with the lock */
static void show_now(void) { guide_shut(); glance = true; show_start(0, false); glance = false; }   /* Preview on Screensaver */
static bool him_tapped(lv_point_t p) {                      /* a tap on his eyes on Home: he dances right away */
    if (!on_home() || !page_eyes || !him_on(mm_scr) || hypotf(p.x - him_x, p.y - eye_at) >= LV_MAX(2.4f * eye_r, 24.0f) || !show_can(true)) return false;
    show_start(show_stage("headphones"), false); return sw.on;
}
/* The light goes down and he falls asleep at one time, and the screen goes off at another, both counted from the last touch; with a code on the screen neither comes before QR's seconds. sleep_stage is
   display_sleep's level: 0 lit, 1 dimmed, 2 off. Once it is off nothing more starts. A touch brings the screen back. While his show
   plays its own rules hold (show_light in show.c). A screen where he can't play has his eyes shut meanwhile. */
static bool screen_dark(void) { return sleep_stage >= 2; }
bool ui_lights(void) { return sleep_stage && sw.on && !sw.waking && !sw.out; }
#if UPDATES && !UPD_ITSELF
bool ui_dark(void) { static int8_t was = -1; if (was < 0 && (was = setting_int("away_dark", 0) ? 1 : 0)) setting_save_int("away_dark", 0); return was; }   /* back from a look in the dark, or another version since: the screen stays so until somebody touches it */
#else
bool ui_dark(void) { return false; }                        /* a new version starts lit, and says which it is */
#endif
static bool sleep_due(bool on, int s, uint32_t idle) {
    return on && s > 0 && idle > (uint32_t)LV_MAX(s, code_holds()) * 1000;
}
static void sleep_check(void) {
    static uint32_t dark_t; bool touched = false;           /* since when it is dark */
    /* A finger held still on the screen counts as using it, so the screensaver never starts under it */
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in))
        if (lv_indev_get_type(in) == LV_INDEV_TYPE_POINTER && lv_indev_get_state(in) == LV_INDEV_STATE_PRESSED) { lv_display_trigger_activity(NULL); touched = true; }
#if UPDATES
    if (touched) upd_hand = lv_tick_get() | 1;
    if (upd_lit && (touched || lv_tick_get() > UPD_LIT_MS)) { upd_lit = false; lv_display_trigger_activity(NULL); }   /* his times count from here */
    if (NEWER_ON && !safe_asks()) upd_rest(sleep_stage);
    static bool lit; if (ui_dark() && !lit && !(lit = lv_display_get_inactive_time(NULL) + 1000 < lv_tick_get())) return;
#endif
    if (sw.on) { eyes_asleep = false; if (sleep_stage < 2) dark_t = lv_tick_get(); return; }
#if UPDATES
    if (upd_lit) return;
#endif
    const uint32_t idle = lv_display_get_inactive_time(NULL); const bool nap = sleep_due(true, rests_after(), idle);
    const int target = set_kept ? 0 : sleep_due(set_off_on, off_after(), idle) ? 2 : sleep_due(set_dim_on, set_sleep_s, idle) ? 1 : 0;
    if (wake_due && idle < 100 && lv_indev_get_next(NULL) && lv_indev_get_state(lv_indev_get_next(NULL)) == LV_INDEV_STATE_PRESSED) wake_due = false;   /* a finger is there before he has woken up: his eyes are open at once */
    if (wake_due && !page_eyes) wake_due = false;
    if (wake_due && on_home()) { if (mm_timer || !show_can(false)) return; wake_due = false; show_start(SHOW_WAKE, true); if (sw.on) return; }   /* once the opening's balls have come to rest as Home's circles */
    if (sleep_stage >= 2 && target < 2 && on_home() && he_rests()) { show_start(SHOW_WAKE, lv_tick_elaps(dark_t) >= 60000); if (sw.on) return; }
    eyes_asleep = nap; if (nap && target < 2) { if (gd.open && show_wants()) guide_shut(); show_start(SHOW_BEGIN, false); if (sw.on) return; }   /* a tip that still talks to nobody gives way */
    if (target == sleep_stage) return;
    if (target >= 2) dark_t = lv_tick_get();
    sleep_stage = target;
    if (target) display_sleep(target); else if (display_sleeping()) display_wake();   /* woken: the light comes back */
}

#include "tour.inc"
static void time_moves(void) { static int was = -1; if (!page_clock || sw.on || display_sleeping()) return; struct tm t; clock_now(&t); const int now = clock_known() ? t.tm_hour * 60 + t.tm_min : -1; if (now != was) { was = now; own_eyes(); } }   /* On every page > Clock: the next minute */
void ui_poll(void) {
    sound_event e; clock_keep(false);
    sleep_check(); pin_watch(); time_moves(); tour_l_step(); if (tour_due()) tour_opens(NULL);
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
            char part[48]; snprintf(part, sizeof part, W_COMMON_PART_N_ALL, e.have, e.count);
            if (listen_mode == LISTEN_TEST) { lv_label_set_text_fmt(listen_status, W_LISTEN_N_ALL_NOT_CHECKED, e.have, e.count); fit_low(listen_status); }
            else { listen_quiet(true); him_says(lv_obj_get_screen(listen_status), part, MOOD_HEAR, e.count ? (float)e.have / e.count : 0); }   /* in the place of the line and the wave */
        }
        if (e.kind == SOUND_PROGRESS && e.text) drop_text(&e.text); else if (e.kind == SOUND_BAD && listen_status) {
            if (listen_mode != LISTEN_TEST && gd_event(GD_EV_MISSED)) ; else if (listen_mode != LISTEN_TEST) { listen_quiet(true); him_says(lv_obj_get_screen(listen_status), W_COMMON_PLAY_IT_AGAIN, MOOD_HUH, -1); }   /* a part was missed */
            else listen_says(W_LISTEN_PART_WAS_MISSED_KEEP_PLAYING);
        } else if (e.kind == SOUND_OTHER_KEY && listen_mode == LISTEN_TEST) {
            listen_says(W_LISTEN_LOCKED_ANOTHER_KEY_SCAN_AGAIN);
        } else if (e.kind == SOUND_OTHER_KEY) {
            sound_stop(); sound_partial(false); seal_forget(); test_text = NULL; key_qr = key_hint = NULL; ring = NULL; listen_status = NULL;
            screen_note(MOOD_HUH, W_LISTEN_CANT_OPEN_IT, W_LISTEN_SOUND_WAS_LOCKED_ANOTHER_KEY, cancel_listen);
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
static const char *back_count(void) { return count_mode ? PAGE_ON_PUCK : type_from_phone ? PAGE_ON_PHONE : PAGE_HAVE; }
static const char *back_listen(void) { return listen_mode == LISTEN_TEST ? PAGE_SOUND : listen_mode == LISTEN_SEED ? (listen_from_phone ? PAGE_ON_PHONE : PAGE_HAVE) : listen_mode == LISTEN_WATCH ? PAGE_HAVE : PAGE_READY; }
static const char *back_story(void) { return story_is_poem ? PAGE_POEM : PAGE_STORY; }
static const char *back_making(void) { return ft_typed_have ? PAGE_HAVE : story_text[0] ? back_story() : PAGE_ANY; }
static const char *back_text(void) { return ft_from ? PAGE_HAVE : PAGE_ANY; }
static const char *back_letters(void) { return PAGE_COUNT; }
static const char *back_seed(void) { return seed_made ? PAGE_ON_PUCK : PAGE_HAVE; }
static const char *back_wallets(void) { return menu_title("wallets"); }
static const char *back_card(void) { return cc_name(&cc.c[cc.at]); }
static const char *back_copy(void) { return cp.all ? PAGE_PIN : PAGE_MNEM; }
static const char *back_reset(void) { return rs.pin ? PAGE_PIN : rs.what == RS_SEED ? menu_title("wallets") : PAGE_RESET; }
#if SPEAKS
static const char *back_said(void) { return sa.words ? PAGE_LETTERS : sa.k.title; }
#endif
static arc_to arc_leads(lv_event_cb_t back, lv_color_t own) {
    const struct { lv_event_cb_t back; const char *name; const char *(*says)(void); } to[] = {   /* a Back that isn't here says nothing, and tests/host/render11/walk12.c fails on it */
#if !UPDATER
        { sp_cancel, PAGE_COUNT }, { tw_cancel, NULL, back_letters }, { tw_again_last, PAGE_LETTERS }, { tw_stay, PAGE_LETTERS }, { ft_stay, W_TYPING_YOUR_TEXT }, { ft_again, W_TYPING_YOUR_TEXT }, { pass_leave, PAGE_MNEM }, { words_cancel, PAGE_COUNT }, { words_shown, PAGE_MNEM }, { confirm_again, PAGE_MNEM }, { story_stay, NULL, back_story }, { screen_type_count, PAGE_COUNT }, { count_back, NULL, back_count }, { cancel_listen, NULL, back_listen }, { story_stop_making, NULL, back_making },
        { story_back, PAGE_ANY }, { ft_leave, NULL, back_text }, { tw_list_back, PAGE_LETTERS }, { seed_drop, NULL, back_seed }, { seed_leave, NULL, back_seed },
        { screen_create, PAGE_CREATE }, { screen_create_puck, PAGE_ON_PUCK }, { screen_create_phone, PAGE_ON_PHONE }, { screen_have, PAGE_HAVE }, { screen_any_text, PAGE_ANY },
        { screen_addresses, PAGE_ADDRESSES }, { pick_leave, PAGE_ADDRESSES }, { address_again, PAGE_ADDRESS }, { key_hide, PAGE_ADDRESS_BACK },
#endif
        { settings_back, PAGE_SETTINGS },
#if CONFIG_PUCK_DEV_UPDATE
        { nv_ask, PAGE_HOME }, { news_seen, PAGE_HOME }, { nv_keep, PAGE_UPDATE },
#if !UPDATER
        { nw_leave, wifi_own ? PAGE_SETTINGS : NEWER_ON ? PAGE_UPDATE : PAGE_GENERAL }, { nw_to_list, W_WIFI_YOUR_WI_FI }, { nw_retype, W_WIFI_ENTER_PASSWORD },
#if SPEAKS
        { say_back, NULL, back_said }, { speech_back, NULL, back_said }, { try_leave, PAGE_ADVANCED },
#endif
#endif
        { upd_cancel, NEWER_ON ? PAGE_UPDATE : PAGE_GENERAL }, { upd_home, wifi_own ? PAGE_SETTINGS : NEWER_ON ? PAGE_UPDATE : PAGE_GENERAL }, { look_stop, PAGE_UPDATE }, { screen_upd, PAGE_UPDATE },
#endif
#if !UPDATER
        { angle_done, PAGE_SCREEN }, { screen_general, PAGE_GENERAL }, { screen_screen, PAGE_SCREEN }, { screen_about, PAGE_ABOUT }, { screen_face, PAGE_FACE }, { screen_avatars, PAGE_AVATARS }, { screen_clocks, PAGE_CLOCKS }, { screen_page_face, PAGE_PAGE_FACE }, { screen_reset, PAGE_RESET }, { rs_again, PAGE_RESET }, { rs_back, NULL, back_reset },
        { myc_done, PAGE_PALETTES }, { globe_back, PAGE_MYCOL }, { screen_set_sound, PAGE_SOUND }, { mic_leave, PAGE_SOUND }, { screen_testing, PAGE_TESTING }, { screen_advanced, PAGE_ADVANCED }, { screen_swaps, PAGE_SWAPS }, { swap_leave, PAGE_SWAPS }, { screen_swap, PAGE_SWAP },
#if ROOMY
        { screen_recorder, PAGE_RECORDER }, { rc_back, PAGE_RECORDER }, { rl_back, NULL, back_older }, { rv_back, PAGE_RECORDINGS }, { rv_page, NULL, back_recording }, { rc_clock_back, PAGE_RECORDING },
#endif
        { screen_set_seed, PAGE_SECURITY }, { screen_pin, PAGE_PIN }, { asks_again, PAGE_PIN }, { new_leave, PAGE_PIN }, { new_done, PAGE_PIN }, { again_back, PAGE_PIN }, { first_before, PAGE_SETTINGS }, { clock_again, menu_title("clock") }, { offer_again, W_COMMON_WI_FI }, { copy_back, PAGE_PIN_COPY }, { copy_again, PAGE_PIN_COPY }, { copy_leave, NULL, back_copy }, { cc_list_again, PAGE_CARD_WALLETS }, { screen_export, PAGE_BACKUP }, { cc_one_again, NULL, back_card }, { cc_lock_again, PAGE_CARD_LOCK }, { cc_lock_leave, PAGE_SECURITY }, { confirm_again, PAGE_MNEM }, { screen_wallets, NULL, back_wallets }, { flow_ready, PAGE_READY }, { dont_sign_cb, PAGE_READY },
#endif
    };
    if (back == done_cb
#if !UPDATER
        || back == go_home
#endif
        ) { arc_to a = { PAGE_HOME, BASE_BG, BASE_INK };   /* by name, as every page: his eyes are on every screen, and there is never a second pair */
        if (arc_hides(&a, own)) { a.bg = BASE_INK; a.ink = BASE_BG; } return arc_said = a; }
    arc_to a = { "", lv_color_hex(0), lv_color_hex(0) }; uint32_t bg = code_on ? code_bg : scr_bg, ink = code_on ? code_ink : scr_ink, when = 0;
    for (size_t i = 0; i < sizeof to / sizeof to[0]; i++) if (to[i].back == back) a.name = to[i].says ? to[i].says() : to[i].name;
    if (a.name[0]) for (int i = 0; i < MM_SEEN; i++) if (mm_seen[i].when > when && !strcasecmp(mm_seen[i].name, a.name)) { when = mm_seen[i].when; bg = mm_seen[i].bg; ink = mm_seen[i].ink; }   /* a marble screen has its own colours; any other keeps those of the screen before */
    a.bg = bg ? lv_color_hex(bg) : BASE_BG; a.ink = bg ? lv_color_hex(ink) : BASE_INK;
#if !UPDATER
    if (back == key_hide) { a.bg = lv_color_hex(coin_inv(addr_coin, 0)); a.ink = lv_color_hex(coin_inv(addr_coin, 1)); }   /* the other side of an address: its coin's, whichever was in front last */
#if ROOMY
    { uint32_t c[2]; if (rec_leads(back, c)) { a.bg = lv_color_hex(c[0]); a.ink = lv_color_hex(c[1]); } }
#endif
    if (back == globe_back) { uint32_t b = gl.page[0], i = gl.page[1]; pal_put(MM_SEEN, &b, &i); a.bg = lv_color_hex(b); a.ink = lv_color_hex(i); }   /* My colors, whose own colour may be the one that is changing */
    for (int i = 0; i < over_n; i++) if (back == over_back[i]) { a.bg = lv_color_hex(over[i].bg); a.ink = lv_color_hex(over[i].ink); a.name = W_COMMON_BACK; }
    if (back == screen_swap) { a.bg = lv_color_hex(PAL(0, 1)); a.ink = lv_color_hex(PAL(0, 0)); }   /* the wheel's page is always the base pair's dark one */
#endif
    if (arc_hides(&a, own)) { lv_color_t t = a.bg; a.bg = a.ink; a.ink = t; }
    return arc_said = a;
}
