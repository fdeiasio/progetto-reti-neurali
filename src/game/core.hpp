#pragma once

#include <cstdint>

#include "config.hpp"
#include "rng.hpp"

enum class Status { Idle, Active, Lost, Won };

struct GameInput {
    bool left   = false;
    bool right  = false;
    bool thrust = false;
};

struct Lander {
    float    x      = 0;
    float    y      = 0;
    float    vx     = 0;
    float    vy     = 0;
    float    theta  = kLanderInitAngle;
    int      fuel   = kLanderInitFuel;
    Status   status = Status::Idle;

    Lander(float x0, float y0) : x(x0), y(y0) {}

    void Update(GameInput input);
    void Update(GameInput input, int frames);

    bool IsFinished() const;
    bool HasFuel() const;
    bool HasTouchedDown() const;
    bool IsOnPad() const;
    bool IsOutOfBounds() const;
    bool IsTooFast() const;
    bool IsTooAngled() const;
};

// Lander at a random point inside the start boundary; same seed, same sequence
Lander RandomLander(Rng& rng);
