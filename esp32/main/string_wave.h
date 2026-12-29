/* A piece of sound as the string that is drawn for it: STRING_POINTS places, in each the sample that is furthest out, the microphone's own offset taken off. shared/styles.js wave */
#pragma once
#include <stdint.h>
#define STRING_POINTS 32
#define STRING_PICK(in, n, out) do { \
    const int each_ = (int)(n) / STRING_POINTS; long long sum_ = 0; if (each_ < 1) break; for (int i_ = 0; i_ < (int)(n); i_++) sum_ += (in)[i_]; const int32_t mid_ = (int32_t)(sum_ / (int)(n)); \
    for (int i_ = 0; i_ < STRING_POINTS; i_++) { int32_t far_ = 0; for (int j_ = 0; j_ < each_; j_++) { const int32_t v_ = (int32_t)(in)[i_ * each_ + j_] - mid_; if ((v_ < 0 ? -v_ : v_) > (far_ < 0 ? -far_ : far_)) far_ = v_; } (out)[i_] = (int16_t)(far_ > 32767 ? 32767 : far_ < -32767 ? -32767 : far_); } \
} while (0)
