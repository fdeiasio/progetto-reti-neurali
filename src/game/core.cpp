#include <algorithm>
#include <cmath>

#include "core.hpp"

namespace {

constexpr float kDegToRad = 3.14159265358979f / 180.0f;

// ==== PHYSICS ====
void Rotate(Lander& l, GameInput input) {
    if (input.left)  { l.theta -= kTorque; }
    if (input.right) { l.theta += kTorque; }

    l.theta = std::clamp(l.theta, -kMaxAngle, kMaxAngle);
}

void Move(Lander& l, GameInput input) {
    const float thrust  = input.thrust && l.HasFuel() ? kThrust : 0;
    const float radians = l.theta * kDegToRad;
    const float ax      = thrust * std::sin(radians);
    const float ay      = kGravity - thrust * std::cos(radians);

    l.vx += ax * kDeltaTime;
    l.vy += ay * kDeltaTime;

    if (l.vy >  kMaxSpeed) { l.vy =  kMaxSpeed; }
    if (l.vy < -kMaxSpeed) { l.vy = -kMaxSpeed; }
    if (l.vx >  kMaxSpeed) { l.vx =  kMaxSpeed; }
    if (l.vx < -kMaxSpeed) { l.vx = -kMaxSpeed; }
    
    l.x  += l.vx * kDeltaTime;
    l.y  += l.vy * kDeltaTime;

    // Rest on the ground instead of sinking into it
    l.y = std::min(l.y, kGroundHeight);
}

void UpdateFuel(Lander& l, GameInput input) { 
    if (input.thrust && l.HasFuel()) { --l.fuel; } 
}

// ==== STATUS ====
Status NextStatus(const Lander& l, GameInput input) {
    if (l.IsOutOfBounds()) { return Status::Lost; }

    if (l.HasTouchedDown()) {
        if (l.IsTooFast())   { return Status::Lost; }
        if (l.IsTooAngled()) { return Status::Lost; }
        if (!l.IsOnPad())    { return Status::Lost; }
        return Status::Won;
    }

    if (input.thrust && l.HasFuel()) { return Status::Active; }
    return Status::Idle;
}

} // namespace

bool Lander::IsFinished() const     { return status == Status::Won || status == Status::Lost; }
bool Lander::HasFuel() const        { return fuel > 0; }
bool Lander::HasTouchedDown() const { return y >= kGroundHeight; }
bool Lander::IsOnPad() const        { return x > kWinStart && x < kWinEnd; }
bool Lander::IsOutOfBounds() const  { return x < 0 || x > kWorldWidth || y < 0; }
bool Lander::IsTooFast() const      { return std::hypot(vx, vy) >= kVelThreshold; }
bool Lander::IsTooAngled() const    { return std::fabs(theta) >= kAngleThreshold; }

Lander RandomLander(Rng& rng) {
    const float x = rng.Uniform(kLanderMinX, kLanderMaxX);
    const float y = rng.Uniform(kLanderMinY, kLanderMaxY);
    return Lander{x, y};
}

void Lander::Update(GameInput input) {
    if (IsFinished()) return;

    Rotate(*this, input);
    Move(*this, input);
    UpdateFuel(*this, input);
    status = NextStatus(*this, input);
}

void Lander::Update(GameInput input, int frames) {
    for (int i = 0; i < frames; i++) Update(input);
}
