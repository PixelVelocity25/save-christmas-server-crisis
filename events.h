#pragma once

#include "types.h"

void scheduleNextEvent(GameState& state);
void updateEvents(GameState& state, double dt);
void generateRandomEvent(GameState& state);
bool submitRecoveryCode(GameState& state, const std::string& code);
