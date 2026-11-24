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

    Rng lander_rng = MakeRng(kStreamLander);
    Rng som_rng    = MakeRng(kStreamSom);
    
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
