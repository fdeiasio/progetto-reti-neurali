#pragma once

#include <algorithm>
#include <cmath>

namespace math {

template <class T>
constexpr T Pow(T base, int exp) {
    T result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

// Clamps v to [lo, hi] and rescales it to [0, 1]
inline float Unit(float v, float lo, float hi) { return std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f); }

inline float Sqrt01(float v, float range)     { return std::sqrt(Unit(v, 0, range)); }
inline float SignedSqrt(float v, float range) { return 0.5f + std::copysign(0.5f * Sqrt01(std::fabs(v), range), v); }

}  // namespace math
