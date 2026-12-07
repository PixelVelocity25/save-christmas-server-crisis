
#pragma once

#include <string>
#include <vector>
#include <random>

using namespace std;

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

    string recoveryCode;
    vector<string> eventLog;

    mt19937 rng;

    bool gameOver;
    bool victory;
};
