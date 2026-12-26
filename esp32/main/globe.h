#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "dome.h"
/* globe.c: the color globe, Settings > Colors > My colors > the big color (Ofir 2026-12-26 09:24: "could I create like a sphere object that I can move around it like a globe, like I move
   around Google Earth... But for the colors"). Every color the screen has is somewhere in it: round its equator the most vivid ones, north toward white, south toward black, and inward, by the
   slider at the edge, toward gray, each color as light as it was. Numbers: shared/styles.js globe; the web app's js/circle-globe.js is the same, and core/globe_table.h, all its colors
   worked out ahead, is made with that very file (tools/globe_data.mjs). Drawn in whole numbers, so both boards can: a pixel needs no angle, no root and no division. */
typedef struct { float lon, lat, vivid; } globe_at;          /* a place on it: radians, and 1 on the surface to 0 at the gray core */
uint32_t globe_color(const globe_at *a);                     /* 0xRRGGBB */
void globe_find(uint32_t rgb, globe_at *a);                  /* where a color is; a gray has no hue, so it keeps a's lon */
bool globe_under(const globe_at *a, float x, float y, globe_at *to);   /* the place under a finger at x, y, in radii of the glass from its middle, on the globe turned so that a faces you */
float globe_size(const globe_at *a);                         /* its radius on the glass, in radii of it */
typedef struct {                                             /* one picture of the page */
    int32_t cx2, cy2, m[3][3]; int vivid; float R; dome_rim rim; int32_t gray[3], way[3]; uint16_t ink, line; float kx, ky;
} globe_view;
void globe_look(globe_view *g, const globe_at *a, uint32_t own, uint32_t ink, int dome);   /* own, ink: the page's color and its writing's; dome: Display > Dome, 0 to 3 */
void globe_rows(const globe_view *g, uint16_t *px, int stride, int x1, int y1, int x2, int y2);   /* the globe, the slider and the ring over the page's own ground; px: the pixel x1, y1. The rows don't need each other, so two cores share them */
