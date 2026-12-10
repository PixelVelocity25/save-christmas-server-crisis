#pragma once

#include "types.h"

GameState initializeGame(Difficulty difficulty);
// Advance by dt real seconds, stopping at the deadline or on database destruction.
void updateGame(GameState& state, double dt);
void checkGameOver(GameState& state);
// Rank a victory by the average durability of all four servers.
char calculateRank(const GameState& state);
