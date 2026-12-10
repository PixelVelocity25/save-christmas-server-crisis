#pragma once

#include <string>
#include <vector>
#include <random>

enum Difficulty {
    Normal,
    Overclocked,
    Nightmare
};

struct Server {
    double load;
    double temperature;
    double durability;
    bool online;
};

struct GameState {
    Server nodes[4];

    Difficulty difficulty;

    double recoveryProgress;
    double elapsedSeconds;
    double durationSeconds;

    int actionPoints;

    double apRechargeTimer;
    double apRechargeInterval;

    double heatMultiplier;
    double eventMinInterval;
    double eventMaxInterval;

    double nextEventTimer;

    bool portLocked;

    std::string recoveryCode;
    std::vector<std::string> eventLog; // A list that grows as events happen.

    std::mt19937 rng; // Random number generator for this game.

    bool gameOver;
    bool victory;
};
