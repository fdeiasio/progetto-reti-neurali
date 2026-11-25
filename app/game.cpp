#include <cstdio>

#include "raylib.h"
#include "core.hpp"
#include "rendering.hpp"
#include "reward.hpp"
#include "tilecoder.hpp"

namespace {

class KeyboardController : public Controller {
public:
    [[nodiscard]] GameInput GetInput(const Lander&) const override {
        return { IsKeyDown(KEY_LEFT), IsKeyDown(KEY_RIGHT), IsKeyDown(KEY_SPACE) };
    }
};

}  // namespace

static const KeyboardController controller;

int main() {
    const Renderer gameWindow;

    Rng lander_rng = MakeRng(kStreamLander);
    Lander lander = RandomLander(lander_rng);

    while (!gameWindow.ShouldClose()) {
        GameInput input = controller.GetInput(lander);

        if (IsFinished(lander.status) && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }

        lander.Update(input);
        gameWindow.Draw(lander);
    }
}
