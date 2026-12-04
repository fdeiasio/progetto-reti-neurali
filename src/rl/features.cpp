#include <cmath>

#include "features.hpp"
#include "shared/math.hpp"

Features Normalize(const Lander& l) {
    const float h = kGroundHeight - l.y;

    const float landRange  = 1000;
    const float landTime   = (-l.vy + std::sqrt(l.vy * l.vy + 2 * kGravity * h)) / kGravity;
    const float landOffset = l.x + l.vx * landTime - kPadCenter;

    return {
        math::Warp(landOffset, -landRange,  landRange,     math::SignedSqrt),
        math::Warp(h,                   0,  kGroundHeight, math::Sqrt),
        math::Warp(l.vx,       -kMaxSpeed,  kMaxSpeed,     math::SignedSqrt),
        math::Warp(l.vy,       -kMaxSpeed,  kMaxSpeed,     math::SignedSqrt),
        math::Warp(l.theta,    -kMaxAngle,  kMaxAngle,     math::SignedSqrt),
    };
}

Features NormalizeSigned(const Lander& l) {
    Features features = Normalize(l);
    for (float& value : features) value = 2.0f * value - 1.0f;
    return features;
}
