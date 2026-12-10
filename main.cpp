#include "game.h"
#include "ui.h"

#include <chrono>

int main() {
    if (!initializeUI()) {
        return 1;
    }

    // The UI replaces this inactive state when the player starts a game.
    GameState state = {};
    state.gameOver = true;
    std::chrono::steady_clock::time_point previousTime = std::chrono::steady_clock::now();

    while (true) {
        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
        // Convert the difference between clock readings to seconds.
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
