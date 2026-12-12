#include "game.h"

#include "../simulation/actions.h"
#include "../simulation/events.h"
#include "../simulation/servers.h"

GameState initializeGame(Difficulty difficulty) {
    GameState state = {};
    state.difficulty = difficulty;
    state.durationSeconds = 360.0;
    state.actionPoints = 3;

    double startingTemperature = 20.0;
    double startingDurability = 100.0;

    switch (difficulty) {
    case Overclocked:
        startingTemperature = 30.0;
        startingDurability = 95.0;
        state.heatMultiplier = 1.06;
        state.apRechargeInterval = 9.5;
        state.eventMinInterval = 20.0;
        state.eventMaxInterval = 35.0;
        break;
    case Nightmare:
        startingTemperature = 40.0;
        startingDurability = 90.0;
        state.heatMultiplier = 1.08;
        state.apRechargeInterval = 9.5;
        state.eventMinInterval = 15.0;
        state.eventMaxInterval = 25.0;
        break;
    default:
        state.heatMultiplier = 1.0;
        state.apRechargeInterval = 9.0;
        state.eventMinInterval = 30.0;
        state.eventMaxInterval = 50.0;
        break;
    }

    const double startingLoads[4] = {70.0, 60.0, 70.0, 60.0};
    for (int i = 0; i < 4; i++) {
        state.nodes[i].load = startingLoads[i];
        state.nodes[i].temperature = startingTemperature;
        state.nodes[i].durability = startingDurability;
        state.nodes[i].online = true;
    }

    std::random_device seed;
    state.rng.seed(seed());
    scheduleNextEvent(state);
    return state;
}

void updateGame(GameState& state, double dt) {
    if (state.gameOver || dt <= 0.0) {
        return;
    }

    checkGameOver(state);
    double targetTime = state.elapsedSeconds + dt;
    if (targetTime > state.durationSeconds) {
        targetTime = state.durationSeconds;
    }

    // Limit each step so a slow frame still checks for overheating and failure.
    const double maxStep = 0.125;
    while (!state.gameOver && state.elapsedSeconds < targetTime) {
        double stepEnd = state.elapsedSeconds + maxStep;
        if (stepEnd > targetTime) {
            stepEnd = targetTime;
        }
        double step = stepEnd - state.elapsedSeconds;

        updateServers(state, step);
        state.elapsedSeconds = stepEnd;
        // Database destruction ends the game before AP or events can change the state.
        if (state.nodes[2].durability > 0.0) {
            regenerateActionPoints(state, step);
            updateEvents(state, step);
        }
        checkGameOver(state);
    }
}

void checkGameOver(GameState& state) {
    if (state.gameOver) {
        return;
    }
    if (state.nodes[2].durability <= 0.0) {
        state.gameOver = true;
        state.victory = false;
        return;
    }
    if (state.elapsedSeconds >= state.durationSeconds) {
        state.gameOver = true;
        state.victory = state.recoveryProgress >= 100.0 &&
                        state.nodes[2].online && isNavigationReady(state);
    }
}

char calculateRank(const GameState& state) {
    if (!state.victory) {
        return 'F';
    }

    double totalDurability = 0.0;
    for (int i = 0; i < 4; i++) {
        totalDurability += state.nodes[i].durability;
    }
    double average = totalDurability / 4.0;
    if (average >= 90.0) {
        return 'S';
    }
    if (average >= 75.0) {
        return 'A';
    }
    if (average >= 60.0) {
        return 'B';
    }
    return 'C';
}
