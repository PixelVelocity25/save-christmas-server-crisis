#pragma once
#include "../core/types.h"

// Simulate dt real seconds of heating, cooling, wear, and recovery.
void updateServers(GameState& state, double dt);
double calculateRecoveryRate(const GameState& state);
bool isFirewallReady(const GameState& state);
bool isNavigationReady(const GameState& state);
void applyHeatSpike(Server& server, double degrees);
