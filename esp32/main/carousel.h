#pragma once
#include "lvgl.h"
/* carousel.c: the one carousel, the one of Settings > Screen > Backlight. Its items are numbers, words or pictures, side by side or, up, one
   above another. Its look and its feel are in shared/styles.js carousel, the same as the web app's js/carousel.js. */
typedef struct {
    int n;                                                  /* how many items */
    bool up, loop, runs;                                    /* one above another; after the last comes the first, for numbers that roll over; every list of names stops at its first and its last, gives a little and springs back; a flick runs on (long lists) */
    bool bare;                                              /* only its turning: its screen draws the items, where rolls says it stands */
    float (*side)(void *ctx);                               /* bare: how far from the middle a tap has to be to bring the one beside it, pixels */
    int high; float step_deg, beside, mag; bool band;       /* one of its own height: so high, so many degrees from one to the next, beside: the ink of those next to the one in front, which is mag times as big (0: as on every wheel, STY_CAR_MAG) and, with band, has a shade behind it */
    float soft[2];                                          /* the writing gets blurred toward the sides of the glass: from so far from its middle, in radii, until so far, where one only sees that something stands there. 0, 0: sharp everywhere */
    float word;                                             /* a word among numbers is so big, against them; 0: as big */
    bool taps;                                              /* a tap on the one in front brings the next */
    bool five, tall;                                        /* five in view, for a long list of words to look through; tall: five or six, on a wheel over twice as high; three otherwise */
    int px;                                                 /* the writing's height where it stands in a text, and all of the wheel with it; 0: the usual */
    int wide;                                               /* up: the room for a word, across */
    const char *lines;                                      /* the items, one a line, which must stay in place; or */
    void (*item)(void *ctx, int i, char *b, size_t size, const lv_image_dsc_t **pic);   /* each one's writing in b, or its picture (A8) */
    void (*turned)(void *ctx, int i, bool done);            /* item i came to the front under a finger; done: it was let go there */
    void (*tapped)(void *ctx, int i);                       /* a tap on item i, which comes to the front with it */
    void (*rolls)(void *ctx, float at);                     /* where it stands, between two items as well, each time it moves */
    float (*along)(void *ctx, bool down);                   /* where the finger is along it, for a screen that turns under it; NULL: x, or y for up; down: it just touched */
    void *ctx;
    lv_color_t ink;
} carousel;
/* An item whose text begins with CAROUSEL_BOX has a check mark before it and is as wide as the wheel, so that they stand one under the other: plus 0, not chosen, 1 and 2, going dark, 3 to 12 popping in, 13 chosen */
#define CAROUSEL_BOX 14
#define CAROUSEL_CHOSEN 13
#define CAROUSEL_LEFT 30                                    /* in place of it: no mark, but as wide as the wheel all the same, its writing from the left edge on, or to the right one with CAROUSEL_RIGHT */
#define CAROUSEL_RIGHT 29
#define CAROUSEL_FIXED 31                                   /* in place of it: one that is always chosen, its mark half way to the page's color */
lv_obj_t *carousel_make(lv_obj_t *parent, int cx, int cy, const carousel *c, int at);   /* its middle at cx, cy; item at in front */
void carousel_same(bool yes);                               /* wheels made while this is on stand still: their page is the one that was up, drawn anew, and a wheel shows that it turns only once */
void carousel_set(lv_obj_t *o, int at);                      /* another item in front, or its items changed: drawn again */
void carousel_fill(lv_obj_t *o, const char *lines, int at);  /* other lines */
void carousel_touch(lv_obj_t *o, lv_event_code_t c, lv_point_t p);   /* a finger that is on its screen, not on itself, turns it all the same */
void carousel_low(bool yes);                                /* the finger that comes down now is from the bottom edge, where a swipe goes back: no wheel has anything of it but a tap */
bool carousel_held_low(void);                               /* it lies on a wheel */
void carousel_go(lv_obj_t *o, float at);                     /* turned by its screen: there at once, between two items as well */
void carousel_roll(lv_obj_t *o, float at, bool done);        /* turned by the wheel in the bottom arc, as by a finger: item at comes to the front, between two as well, and .turned hears of it */
float carousel_pos(lv_obj_t *o); int carousel_n(lv_obj_t *o); int carousel_finger(lv_obj_t *o); bool carousel_loops(lv_obj_t *o);   /* where it stands; how many items; how far a finger goes from one to the next, pixels */
void carousel_count(lv_obj_t *o, int n, int at);             /* another number of items */
void carousel_look(lv_obj_t *o, float mag, float others);   /* all on it mag times as big, and of those beside the one in front so much to be seen, 0 to 1 */
void carousel_ink(lv_obj_t *o, lv_color_t ink);              /* in another colour */
bool carousel_turns(lv_obj_t *o);                            /* a finger is on it, or it is still running */
/* Whole pages turned one at a time by a finger anywhere on them: how it moves, the same as js/carousel.js leaf (shared/styles.js leaf). lo, hi: the first page and the last */
typedef struct { bool on, held; float at, goal, v; int lo, hi; float from, base, by, h[8][2]; int n; } leaf_t;   /* on: it is moving or held; at: where it stands, between two pages as well; goal: the page it comes to rest on */
void leaf_grab(leaf_t *q, float i, uint32_t ms);             /* i: the page in front, when nothing moves; else it is taken where it is */
void leaf_drag(leaf_t *q, float by, uint32_t ms);            /* by: how far the finger has gone since, in pages, on to the next being more */
void leaf_let_go(leaf_t *q, bool lost, uint32_t ms);
bool leaf_step(leaf_t *q, float dt);                         /* true: it has just come to rest */
void leaf_stop(leaf_t *q);
int carousel_at(lv_obj_t *o);
void carousel_rows(lv_obj_t *o, uint16_t ink, float much, uint16_t *px, int stride, int x1, int y1, int x2, int y2);   /* its rows over a picture that LVGL doesn't draw, on the big puck: only reads it */
void carousel_line(lv_obj_t *o, char *b, size_t size);       /* the line in front */
void carousel_forget(void);                                  /* nothing of what stood on one stays in memory */
