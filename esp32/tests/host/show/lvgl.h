/* only what show.c and him.h need of LVGL, for the test of the moves */
#pragma once
#include <stdint.h>
#include <stdbool.h>
typedef struct { uint8_t blue, green, red; } lv_color_t; typedef struct { int32_t x1, y1, x2, y2; } lv_area_t;
#define LV_MIN(a, b) ((a) < (b) ? (a) : (b))
#define LV_MAX(a, b) ((a) > (b) ? (a) : (b))
#define LV_CLAMP(a, v, b) LV_MAX(a, LV_MIN(v, b))
