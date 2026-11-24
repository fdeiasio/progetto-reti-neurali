// Live SOM viewer: reloads som.bin (written by SelfOrganizingMap::Dump) every frame and
// draws the neuron grid at each neuron's (x, y) weight in world coordinates.
#include <array>
#include <cstdio>

#include "raylib.h"
#include "som.hpp"

inline constexpr float kViewScale = 0.5f;  // world drawn at half size

int main() {
    InitWindow(static_cast<int>(kWorldWidth * kViewScale), static_cast<int>(kWorldHeight * kViewScale), "SOM");
    SetTargetFPS(30);

    std::array<Weight, kSomDim * kSomDim> w{};
    const Camera2D cam{{0, 0}, {0, 0}, 0, kViewScale};

    while (!WindowShouldClose()) {
        if (FILE* f = std::fopen("som.bin", "rb")) {
            decltype(w) next{};
            // a short read (file from a different kSomDim) keeps the last good frame
            if (std::fread(next.data(), sizeof(Weight), next.size(), f) == next.size()) w = next;
            std::fclose(f);
        }

        const auto p = [&](int r, int c) {
            const Weight& n = w[r * kSomDim + c];
            return Vector2{n.x * kWorldWidth, n.y * kGroundHeight};
        };

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(cam);
        DrawLine(0, static_cast<int>(kGroundHeight), kWorldWidth, static_cast<int>(kGroundHeight), DARKGRAY);
        for (int r = 0; r < kSomDim; r++) {
            for (int c = 0; c < kSomDim; c++) {
                if (c + 1 < kSomDim) DrawLineV(p(r, c), p(r, c + 1), GRAY);
                if (r + 1 < kSomDim) DrawLineV(p(r, c), p(r + 1, c), GRAY);
                DrawCircleV(p(r, c), 4, RED);
            }
        }
        EndMode2D();
        EndDrawing();
    }
    CloseWindow();
}
