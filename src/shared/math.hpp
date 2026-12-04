#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace math {

template <class T>
constexpr T Pow(T base, int exp) {
    T result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

inline float Sqrt(float t) { return std::sqrt(t); }

inline std::size_t Argmax(const std::vector<float>& values) {
    return static_cast<std::size_t>(std::max_element(values.begin(), values.end()) - values.begin());
}

inline float SignedSqrt(float t) {
    const float x = 2 * t - 1;
    return 0.5f + 0.5f * std::copysign(std::sqrt(std::fabs(x)), x);
}

template <class Curve>
float Warp(float v, float lo, float hi, Curve curve) {
    return curve(std::clamp((v - lo) / (hi - lo), 0.0f, 1.0f));
}

}  // namespace math
