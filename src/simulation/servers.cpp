#include "servers.h"
#include "../utils/utils.h"

namespace {
constexpr double minimumServiceLoad = 50.0;
constexpr double ambientTemp = 20.0;
constexpr double maxTemp = 100.0;
constexpr double warningTemperature = 70.0;
constexpr double overheatThreshold = 80.0;

bool isServiceReady(const Server& server) {
    return server.online && server.load >= minimumServiceLoad &&
           server.durability >= 50.0 && server.temperature <= overheatThreshold;
}

double supportFactor(const Server& server) {
    if (!server.online) {
        return 0.25;
    }

    double capacity = clampValue(server.load / 60.0, 0.0, 1.0);
    double health = clampValue(server.durability / 75.0, 0.0, 1.0);
    double thermalEfficiency =
        1.0 - clampValue((server.temperature - warningTemperature) / 50.0, 0.0, 0.6);
    return 0.25 + 0.75 * capacity * health * thermalEfficiency;
}

void checkShutdown(Server& server) {
    if (server.temperature >= maxTemp || server.durability <= 0.0) {
        server.online = false;
        server.load = 0.0;
    }
}
}

bool isFirewallReady(const GameState& state) {
    return isServiceReady(state.nodes[1]);
}

bool isNavigationReady(const GameState& state) {
    return isServiceReady(state.nodes[3]);
}

void applyHeatSpike(Server& server, double degrees) {
    if (server.online) {
        server.temperature = clampValue(server.temperature + degrees, ambientTemp, maxTemp);
        checkShutdown(server);
    }
}

double calculateRecoveryRate(const GameState& state) {
    if (state.portLocked || !state.nodes[2].online || state.nodes[2].durability <= 0.0) {
        return 0.0;
    }

    // The base rate is measured in percentage points per real second.
    const double baseSpeed = 0.53;
    double loadFactor = state.nodes[2].load / 100.0;
    double dbHealthFactor = 0.5 + 0.5 * (state.nodes[2].durability / 100.0);
    return baseSpeed * loadFactor * dbHealthFactor *
           supportFactor(state.nodes[1]) * supportFactor(state.nodes[3]);
}

void updateServers(GameState& state, double dt) {
    if (dt <= 0.0) {
        return;
    }

    const double baseCoolingRate = 2.5;
    const double idleHeatRate = 1.0;
    const double loadHeatRates[4] = {2.22, 2.58, 2.57, 2.48};

    double coolingFactor = 0.2;
    if (state.nodes[0].online) {
        const Server& cooling = state.nodes[0];
        double healthFactor = 0.5 + 0.5 * (cooling.durability / 100.0);
        // The cooling plant is less efficient above its rated 70% load.
        double ratedLoad = clampValue(cooling.load, 0.0, 70.0);
        double effectiveLoad = ratedLoad + 0.3 * (cooling.load - ratedLoad);
        coolingFactor = (0.4 + 0.6 * (effectiveLoad / 100.0)) * healthFactor;
    }
    double heatLoss = baseCoolingRate * coolingFactor;
    double offlineCooling = baseCoolingRate * 1.5;

    for (int i = 0; i < 4; i++) {
        checkShutdown(state.nodes[i]);

        if (state.nodes[i].online) {
            double loadFactor = state.nodes[i].load / 100.0;
            double heatGain = (idleHeatRate + loadFactor * loadHeatRates[i]) * state.heatMultiplier;
            state.nodes[i].temperature += (heatGain - heatLoss) * dt;
        } else {
            state.nodes[i].temperature -= offlineCooling * dt;
        }

        state.nodes[i].temperature = clampValue(state.nodes[i].temperature, ambientTemp, maxTemp);

        if (state.nodes[i].online && state.nodes[i].temperature > overheatThreshold) {
            double excessTemp = state.nodes[i].temperature - overheatThreshold;
            double damageRate = 0.25 * excessTemp;
            state.nodes[i].durability -= damageRate * dt;
            state.nodes[i].durability = clampValue(state.nodes[i].durability, 0.0, 100.0);
        }

        checkShutdown(state.nodes[i]);
    }

    double recoveryRate = calculateRecoveryRate(state);
    state.recoveryProgress += recoveryRate * dt;
    state.recoveryProgress = clampValue(state.recoveryProgress, 0.0, 100.0);
}
