/* ears_math.h: the few sums that nearly all of the time goes into (ears.c). Whole numbers, so every machine gets the same; on the ESP32-S3 with its vector instructions, elsewhere in plain C */
#pragma once
#include <stdint.h>
/* a, b on a multiple of 16; n a multiple of 16, at most 4096 */
int32_t ears_dot(const int8_t *a, const int8_t *b, int n);
/* out[j] = the sum of a times row j of rows, both 48 long, on a multiple of 16 */
void ears_rows48(const int8_t *a, const int8_t *rows, int n, int32_t *out);
/* sixteen sums at once: out[r] = all w[k][r] * x[k]. w, x on a multiple of 16, k a multiple of 16; w within -8 to 7 */
void ears_sum16(const int8_t *w, const int8_t *x, int k, int32_t out[16]);
/* the same, and y[r] = b[r] + sum * s[r] * step */
void ears_line16(const int8_t *w, const int8_t *x, int k, const float *s, const float *b, float step, float *y);
/* the furthest that one of them is from 0; and each of them times by, as a whole number */
float ears_top(const float *x, int n);
void ears_round(const float *x, int n, float by, int8_t *out);
/* pairs of 4-bit weights, 16 rows side by side, laid out as w[2 * pairs][16] for ears_sum16 */
void ears_unpack(const uint8_t *from, int pairs, int8_t *w);
