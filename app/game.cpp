#include "raylib.h"
#include "core.hpp"
#include "rendering.hpp"
#include "som.hpp"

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

    // Independent streams derived from one master seed
    constexpr std::uint32_t kMasterSeed = 42;
    std::seed_seq lander_seed{kMasterSeed, 0u};
    std::seed_seq som_seed{kMasterSeed, 1u};
    std::mt19937 lander_rng{lander_seed};
    std::mt19937 som_rng{som_seed};
    Lander lander = RandomLander(lander_rng);
    SelfOrganizingMap som(som_rng);
    uint32_t step = 0;

    while (!gameWindow.ShouldClose()) {
        GameInput input = controller.GetInput(lander);

        if (IsFinished(lander.status) && IsKeyPressed(KEY_SPACE)) [[unlikely]] {
            lander = RandomLander(lander_rng);
            continue;
        }

        lander.Update(input);
        if (!IsFinished(lander.status)) {  // a finished lander repeats one frozen state
            som.Update(StateVector(lander), step);
            if (++step % 30 == 0) som.Dump();  // twice a second at 60 FPS, for bin/viewsom
        }
        gameWindow.Draw(lander);
    }
}
