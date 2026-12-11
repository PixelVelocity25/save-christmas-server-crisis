#pragma once
#include "../core/types.h"

// Actions return false and leave the state intact if they cannot be performed.
bool increasePower(GameState& state, int index);
bool decreasePower(GameState& state, int index);
bool coolServer(GameState& state, int index);
bool repairServer(GameState& state, int index);
bool restartServer(GameState& state, int index);

void regenerateActionPoints(GameState& state, double dt);
