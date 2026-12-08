#pragma once

#include "types.h"
#include <string>
#include <random>
using namespace std;

void scheduleNextEvent(GameState& state);
void updateEvents(GameState& state, double dt);
void generateRandomEvent(GameState& state);
bool submitRecoveryCode(GameState& state, const string& code);