/* digits_64.h: the ten figures, 64 px high letters (tools/digits_font.py). Each: how wide it is, and where its dots begin, row by row from the top, two to a byte */
#pragma once
#include <stdint.h>
typedef struct { uint8_t w; uint16_t at; } digit_64;
extern const int digits_64_high, digits_64_base; extern const digit_64 digits_64[10]; extern const uint8_t digits_64_dots[];
