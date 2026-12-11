#pragma once

#include "../core/types.h"

void scheduleNextEvent(GameState& state);
void updateEvents(GameState& state, double dt);
void generateRandomEvent(GameState& state);
// Return true only if the submitted code unlocks the port.
bool submitRecoveryCode(GameState& state, const std::string& code);
