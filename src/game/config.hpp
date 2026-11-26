#pragma once

// ========================== RNG ==========================
inline constexpr int kMasterSeed = 42;

// ========================== WINDOW =======================
inline constexpr int         kWorldWidth  = 1920;
inline constexpr int         kWorldHeight = 1080;
inline constexpr const char* kWindowTitle = "Lunar Lander";
inline constexpr int         kMaxFps      = 60;

// ========================== LANDER =======================
inline constexpr float kLanderMinX      = 200;
inline constexpr float kLanderMaxX      = 1720;
inline constexpr float kLanderMinY      = 100;
inline constexpr float kLanderMaxY      = 400;
inline constexpr float kLanderInitAngle = 0;
inline constexpr int   kLanderInitFuel  = 800;

// ========================== PHYSICS ======================
inline constexpr float kDeltaTime = 1.0f / kMaxFps;
inline constexpr float kGravity   = 120;
inline constexpr float kThrust    = 200;
inline constexpr float kTorque    = 1;
inline constexpr float kMaxSpeed  = 400;
inline constexpr float kMaxAngle  = 45;

// ========================== LANDING ======================
inline constexpr float kGroundHeight   = 918;
inline constexpr float kWinStart       = 1140;
inline constexpr float kWinEnd         = 1285;
inline constexpr float kVelThreshold   = 100;
inline constexpr float kAngleThreshold = 15;

// ========================== RENDERING ====================
inline constexpr float kLanderHeight = 50;
inline constexpr float kLanderWidth  = kLanderHeight;
inline constexpr int kTitleFontSize  = 64;
inline constexpr int kTextFontSize   = 32;

// ========================== TRAINING =====================
inline constexpr int         kMaxEpisodes = 1000000;
inline constexpr int         kReportEvery = 10000;  // episodes per progress line
inline constexpr const char* kWeightsPath = "weights/agent.bin";
