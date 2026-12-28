#pragma once
#include "lvgl.h"
#include "guide.h"
/* guide_lv.c: his words and his mouth on the glass. Every word is a label of its own that is shown once, and his mouth is one small object, so a word costs only its own few pixels.
   His eyes stay ui.c's (him_put, him_look); this says where they go. */
typedef struct { float x, y, r; } guide_circle;              /* px from the middle of the glass, y down: a circle his words keep clear of, where it stands while he speaks */
typedef void (*guide_lips)(lv_event_t *e, float x, float y, float mw, float mc, float mo);   /* draws his mouth, its middle at x, y, the rest in radii of his eye; NULL: he speaks with another one */
typedef struct { bool (*spot)(int circle, guide_circle *c); void (*draw)(lv_event_t *e, float x, float y, float turn, int side, float U); } guide_hand;   /* where the circle GD_C_... is, in px from the middle; draws his hand, its middle in px from the top left */
void guide_lv_hand(uint32_t ms, const guide_hand *h);        /* every frame while he is there: the hand that points at the circle he names; h NULL: away at once */
void guide_lv_open(lv_obj_t *scr, lv_color_t ink, lv_color_t page, const guide_circle *c, int n, guide_lips lips, bool stays);   /* right after guide_open: the screen, its two colours and its circles; stays: his eyes stay in the middle, as on Home, and his words stand over them */
bool guide_lv_draw(void);                                   /* after a guide_step that said true; true: his words need room that isn't there, and are left out */
