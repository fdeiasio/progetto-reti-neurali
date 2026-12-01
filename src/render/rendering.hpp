#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "raylib.h"
#include "game/core.hpp"

// Owns the window and the assets: raylib needs the window open before loading textures
class Renderer {
public:
    enum Sprite {
        kSpriteIdle,
        kSpriteThrust1,
        kSpriteThrust2,
        kSpriteCrashed,
        kSpriteCount,
    };

    Renderer();
    ~Renderer();
    Renderer(const Renderer&)            = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool ShouldClose() const;
    void Draw(const Lander& lander) const;

private:
    Texture2D                            background_{};
    std::vector<Texture2D>               sprites_ = std::vector<Texture2D>(kSpriteCount);
    Font                                 font_{};
};
