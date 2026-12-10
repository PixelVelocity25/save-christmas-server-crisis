#pragma once

#include "types.h"

GameState initializeGame(Difficulty difficulty);
void updateGame(GameState& state, double dt);
void checkGameOver(GameState& state);
char calculateRank(const GameState& state);
