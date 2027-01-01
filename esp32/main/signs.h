/* signs.h: what does its one thing right there, beside the circles, which open a screen (shared/menu.js kinds): a switch, a few choices side by side, or a sign.
   In the page's own ink with its name under it and no circle round it; pressed it gives way and springs back. Sizes: shared/styles.js signs. The web app's is drawSign in js/circle.js */
#pragma once
#include "lvgl.h"
#include <stdbool.h>
#include "sign_icons.h"                                    /* what is done at once has one of these: shared/styles.js sign_icons */
enum { ROW_EDGES = 1, ROW_MIDDLE };                         /* a switch with a row of its own: its name at one edge and the switch at the other, or both meeting at the glass's middle, as a name and what is said of it (ui.c mids_make) */
typedef struct { const char *label; bool caps; bool (*on)(void); int (*at)(void); const char *const *names; int n; const char *const *says; sign_icon icon; bool big; float size; bool box; uint8_t row; bool (*over)(void); bool flat, turned; float room; } sign_what;   /* turned: a row round the middle from right to left; room: as wide as its name may be, 0 for as it comes; a longer one, in another language, takes two rows or smaller letters. flat: its name beside its picture, in one row; row: in a list, its name at the left and the switch at the right; over: the switch that it is about: pale while that one is off;  on: a switch, or with box a check box; at: which choice, -1 while it can't be chosen; says: a line on what each choice does; big: larger, to be hit in a hurry; size: how much larger the rest are, 0 for as they are */
lv_color_t fine_ink(lv_color_t ink, lv_color_t paper, int share);   /* the ink of small writing on that paper, share of 255 of it: more of it, or a deeper or paler tone, where it would be hard to read */
lv_obj_t *sign_make(lv_obj_t *parent, const sign_what *what, float x, float y, lv_color_t ink, lv_color_t paper);   /* x, y: the middle of the sign */
void sign_again(lv_obj_t *o, bool caps);                   /* its setting may have changed, or how it is written */
void sign_face(lv_obj_t *o, const char *label, sign_icon icon);   /* it does another thing now: Play is Pause. The words have to stay */
void switch_draw(lv_layer_t *l, float x, float y, float k, float go, lv_color_t ink, lv_color_t paper, lv_opa_t opa);   /* a switch alone, its middle at x, y, k times its size; go: how far its knob is over, 0 to 1 */
void mark_draw(lv_layer_t *l, float x, float y, float side, float go, lv_color_t ink, lv_opa_t opa);   /* a check mark, its middle at x, y; go: how far it is chosen, 0 to 1. shared/styles.js checks */
void sign_bare(lv_obj_t *o, float u);                      /* a flat one: u of its name is gone; its picture stays where it is */
float sign_wide(const sign_what *w, int i);                 /* how wide choice i is */
int sign_choice(lv_obj_t *o, int32_t x);                   /* the choice under a finger at x, or the nearest to it */
void sign_draw(lv_layer_t *l, sign_icon w, float x, float y, float k, lv_color_t c, lv_opa_t opa);   /* a picture alone, its middle at x, y, k times as big as its square of 24 */
void lock_sign_draw(lv_layer_t *l, float open, float x, float y, float k, lv_color_t c, lv_opa_t opa);   /* SIGN_LOCK, so far open, 0 to 1 */
void lock_at(bool bow, float open, float *x, float *y);   /* where a point of it goes then, on its square of 24; bow: one of its bow's */
