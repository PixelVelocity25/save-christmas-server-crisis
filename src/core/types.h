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
    // Load and durability are percentages; temperature is in degrees Celsius.
    double load;
    double temperature;
    double durability;
    bool online;
};

struct GameState {
    // Server order: Cooling & Power, Firewall, Main Database, Sleigh Navigation.
    Server nodes[4];

    Difficulty difficulty;

    // Recovery is a percentage. All clock and timer values are real seconds.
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
    std::vector<std::string> eventLog;

    std::mt19937 rng;

    bool gameOver;
    bool victory;
};
