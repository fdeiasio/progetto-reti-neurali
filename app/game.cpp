#include "raylib.h"
#include "game/core.hpp"
#include "render/rendering.hpp"

static const RngFactory rngFactory{kMasterSeed};

int main() {
    const Renderer gameWindow;

    Rng landerRng = rngFactory.Create(kStreamPlay);
    Lander lander = RandomLander(landerRng);

    while (!gameWindow.ShouldClose()) {
        const GameInput input = {IsKeyDown(KEY_LEFT), IsKeyDown(KEY_RIGHT), IsKeyDown(KEY_SPACE)};

        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(landerRng);
            continue;
        }

        lander.Update(input);
        gameWindow.Draw(lander);
    }
}
