#include "core/game.h"
#include "ui/ui.h"

#include <chrono>

int main() {
    if (!initializeUI()) {
        return 1;
    }

    // Keep the simulation paused on the start menu until the UI creates a game.
    GameState state = {};
    state.gameOver = true;
    std::chrono::steady_clock::time_point previousTime = std::chrono::steady_clock::now();

    while (true) {
        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = currentTime - previousTime;
        previousTime = currentTime;

        updateGame(state, elapsed.count());
        if (!processUI(state)) {
            break;
        }
        renderUI(state);
    }

    shutdownUI();
    return 0;
}
