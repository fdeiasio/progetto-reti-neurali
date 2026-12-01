#include <cmath>

#include "reward.hpp"
#include "game/config.hpp"

namespace {

constexpr float kRewardWin   =  10;
constexpr float kRewardCrash = -10;
constexpr float kRewardStep  = -0.01f;
constexpr float kShapeDist   =  1;
constexpr float kShapeVel    =  0.5f;
constexpr float kShapeAngle  =  0.2f;

float Potential(const Lander& l) {
    const float d    = std::hypot(l.x - kPadCenter, l.y - kGroundHeight) / kWorldWidth;
    const float v    = std::hypot(l.vx, l.vy) / kMaxSpeed;
    const float a    = std::fabs(l.theta) / kMaxAngle;
    return -(kShapeDist * d + kShapeVel * v + kShapeAngle * a);
}

}  // namespace

// Reward of one decision (kFrameSkip frames); potential-based shaping: gamma^k * phi(next) - phi(prev)
float Reward(const Lander& prev, const Lander& next) {
    float r = kRewardStep * kFrameSkip + kGammaSkip * Potential(next) - Potential(prev);
    if (next.status == Status::Won)       r += kRewardWin;
    else if (next.status == Status::Lost) r += kRewardCrash;
    return r;
}
