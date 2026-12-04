#include <algorithm>
#include <cmath>

#include "reward.hpp"
#include "actions.hpp"
#include "game/config.hpp"

namespace {

constexpr float kRewardWin   =  10;
constexpr float kRewardCrash = -10;
constexpr float kRewardStep  = -0.03f;  // at -0.01 dq could get stuck hovering until the fuel ran out
constexpr float kShapeDist   =  1;
constexpr float kShapeVel    =  0.5f;
constexpr float kShapeAngle  =  0.2f;

// Zero on every winning landing (on the pad, under the speed and angle limits) and continuous everywhere
float Potential(const Lander& l) {
    const float dx   = std::max(0.0f, std::fabs(l.x - kPadCenter) - (kWinEnd - kWinStart) / 2);
    const float d    = std::hypot(dx, l.y - kGroundHeight) / kWorldWidth;
    const float v    = std::max(0.0f, std::hypot(l.vx, l.vy) - kVelThreshold) / kMaxSpeed;
    const float a    = std::max(0.0f, std::fabs(l.theta) - kAngleThreshold) / kMaxAngle;
    return -(kShapeDist * d + kShapeVel * v + kShapeAngle * a);
}

}  // namespace

float Reward(const Lander& prev, const Lander& next, float gamma_skip) {
    float r = kRewardStep * kFrameSkip + gamma_skip * Potential(next) - Potential(prev);
    if (next.status == Status::Won)       r += kRewardWin;
    else if (next.status == Status::Lost) r += kRewardCrash;
    return r;
}
