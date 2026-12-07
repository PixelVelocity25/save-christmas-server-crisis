#include "servers.h"

double clampValue(double val, double minVal, double maxVal) {
    if (val < minVal) {
        return minVal;
    }
    if (val > maxVal) {
        return maxVal;
    }
    return val;
}

double calculateRecoveryRate(const GameState& state) {
    // Stop progress if port is locked or Main Database (nodes[2]) is offline/destroyed
    if (state.portLocked || !state.nodes[2].online || state.nodes[2].durability <= 0.0) {
        return 0.0;
    }

    // Base recovery speed (~0.55% per second at 100% load and full durability)
    double baseSpeed = 0.55;
    double loadFactor = state.nodes[2].load / 100.0;
    double dbHealthFactor = 0.5 + 0.5 * (state.nodes[2].durability / 100.0);
    double rate = baseSpeed * loadFactor * dbHealthFactor;

    // Sleigh Navigation (nodes[3]) slows down recovery if offline or hot (> 70C)
    if (!state.nodes[3].online || state.nodes[3].durability <= 0.0) {
        rate = rate * 0.4;
    } else if (state.nodes[3].temperature > 70.0) {
        rate = rate * 0.7;
    }

    return rate;
}

void updateServers(GameState& state, double dt) {
    if (dt <= 0.0) {
        return;
    }

    // Constants for simulation balance
    double ambientTemp = 20.0;
    double maxTemp = 100.0;
    double overheatThreshold = 80.0;
    double baseCoolingRate = 2.5;
    double baseHeatRate = 4.5;

    // Check Cooling & Power (nodes[0]) status
    bool coolingMalfunction = false;
    if (!state.nodes[0].online || state.nodes[0].durability < 50.0) {
        coolingMalfunction = true;
    }

    double coolingFactor = 0.2;
    if (state.nodes[0].online) {
        coolingFactor = 0.4 + 0.6 * (state.nodes[0].load / 100.0);
    }

    // Update each of the 4 servers
    for (int i = 0; i < 4; i++) {
        if (state.nodes[i].durability <= 0.0) {
            state.nodes[i].durability = 0.0;
            state.nodes[i].online = false;
            state.nodes[i].load = 0.0;
        }

        if (state.nodes[i].online) {
            // Other servers heat up 2x faster if Cooling & Power is damaged/offline
            double envMultiplier = 1.0;
            if (i != 0 && coolingMalfunction) {
                envMultiplier = 2.0;
            }

            double heatGen = (state.nodes[i].load / 100.0) * baseHeatRate * state.heatMultiplier * envMultiplier;
            double heatLoss = baseCoolingRate * coolingFactor;

            state.nodes[i].temperature += (heatGen - heatLoss) * dt;
        } else {
            // Passive cooling when server is offline
            state.nodes[i].temperature -= (baseCoolingRate * 1.5) * dt;
        }

        // Keep temperature between 20C and 100C
        state.nodes[i].temperature = clampValue(state.nodes[i].temperature, ambientTemp, maxTemp);

        // Overheating (> 80C) reduces durability
        if (state.nodes[i].online && state.nodes[i].temperature > overheatThreshold) {
            double excessTemp = state.nodes[i].temperature - overheatThreshold;
            double damageRate = 0.25 * excessTemp;
            state.nodes[i].durability -= damageRate * dt;
            state.nodes[i].durability = clampValue(state.nodes[i].durability, 0.0, 100.0);
        }

        // Shut down server if it reaches 100C or 0% durability
        if (state.nodes[i].temperature >= maxTemp || state.nodes[i].durability <= 0.0) {
            state.nodes[i].online = false;
            state.nodes[i].load = 0.0;
        }
    }

    // Update overall recovery progress
    double recoveryRate = calculateRecoveryRate(state);
    state.recoveryProgress += recoveryRate * dt;
    state.recoveryProgress = clampValue(state.recoveryProgress, 0.0, 100.0);
}