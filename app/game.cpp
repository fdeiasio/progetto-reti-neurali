#include "raylib.h"
#include "game/core.hpp"
#include "render/rendering.hpp"

static const RngFactory rngs{kMasterSeed};

int main() {
    const Renderer gameWindow;

    Rng lander_rng = rngs.Create(kStreamLander);
    Lander lander  = RandomLander(lander_rng);

    while (!gameWindow.ShouldClose()) {
        const GameInput input = {
            IsKeyDown(KEY_LEFT),
            IsKeyDown(KEY_RIGHT),
            IsKeyDown(KEY_SPACE),
        };

        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }

        lander.Update(input);
        gameWindow.Draw(lander);
    }
}
