#pragma once
#include "lvgl.h"
/* tour.c: the pictures of the guide What is Jonemo?, drawn as js/circle-tour.js draws them. What is in them: shared/tour.js, by tools/tour_data.mjs in core/tour_data.h. Its pages are main/tour.inc */
typedef struct { uint8_t kind, color; uint16_t at, n; } tour_shape;      /* kind: a place in "clbaq"; at, n: its numbers */
typedef struct { uint16_t first, n; float reach; } tour_pic;
typedef struct { int8_t pic; uint8_t ink; const char *text; const lv_font_t *font; float r, w; bool eyes; float loop, shut; uint16_t at, ats, to, tos; } tour_item;   /* r, w: of a ring, or how large his eyes are; at: where it is when; to: how full the ring is, or where he looks */
typedef struct { const char *say[7]; uint8_t rows; const char *all; float s, move[3]; const char *link; int8_t page; uint16_t first, n; } tour_scene;
typedef struct { lv_color_t c[5]; } tour_colors;                         /* the page, its ink, between them, his eyes' ball, and what looks out of it */
void tour_draw(lv_layer_t *l, const lv_area_t *on, int scene, float t, const tour_colors *c, float much);
void tour_moved(lv_obj_t *o, int scene, float was, float t);             /* asks for what looks different now to be drawn again */
