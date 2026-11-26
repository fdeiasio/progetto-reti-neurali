#include "raylib.h"
#include "game/core.hpp"
#include "render/rendering.hpp"

class KeyboardController : public Controller {
public:
    GameInput GetInput(const Lander&) const override {
        return { IsKeyDown(KEY_LEFT), IsKeyDown(KEY_RIGHT), IsKeyDown(KEY_SPACE) };
    }
};

static const KeyboardController controller;

int main() {
    const Renderer gameWindow;

    const RngFactory rngs{kMasterSeed};
    Rng lander_rng = rngs.Create(kStreamLander);
    Lander lander = RandomLander(lander_rng);

    while (!gameWindow.ShouldClose()) {
        GameInput input = controller.GetInput(lander);

        if (lander.IsFinished() && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }

        lander.Update(input);
        gameWindow.Draw(lander);
    }
}
