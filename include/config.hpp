#pragma once

#include <cstdint>

// ========================== RNG ==========================

// Every random stream is derived from this seed
inline constexpr uint32_t kMasterSeed = 42;

// ========================== WINDOW =======================

// The world fills the whole window
inline constexpr int         kWorldWidth  = 1920;
inline constexpr int         kWorldHeight = 1080;
inline constexpr const char* kWindowTitle = "Lunar Lander";
inline constexpr int         kMaxFps      = 60;

// ========================== LANDER =======================

// Start boundary: the lander starts at a random point inside it
inline constexpr float    kLanderMinX      = 200;
inline constexpr float    kLanderMaxX      = 1720;
inline constexpr float    kLanderMinY      = 100;
inline constexpr float    kLanderMaxY      = 400;
inline constexpr float    kLanderInitAngle = 0;
inline constexpr uint32_t kLanderInitFuel  = 800;

// ========================== PHYSICS ======================

inline constexpr float kDeltaTime = 0.0167f;
inline constexpr float kGravity   = 120;
inline constexpr float kThrust    = 200;
inline constexpr float kTorque    = 1;
inline constexpr float kMaxSpeed  = 600;  // per axis; the lander can never exceed it
inline constexpr float kMaxAngle  = 45;   // degrees either side of upright; the lander can never exceed it

// ========================== LANDING ======================

inline constexpr float kGroundHeight   = 918;
inline constexpr float kWinStart       = 1140;
inline constexpr float kWinEnd         = 1285;
inline constexpr float kVelThreshold   = 100;
inline constexpr float kAngleThreshold = 15;

// ========================== RENDERING ====================

inline constexpr float kLanderHeight = 50;
inline constexpr float kLanderWidth  = kLanderHeight;

inline constexpr int kTitleFontSize = 64;
inline constexpr int kTextFontSize  = 32;

// ========================== TILE CODING ==================

// Each tiling is a grid of (kTilesPerDim + 1)^5 tiles; the extra tile per dimension
// absorbs the shift between tilings. A state activates one tile per tiling.
inline constexpr int kTilings     = 8;
inline constexpr int kTilesPerDim = 8;