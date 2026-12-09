#include "actions.h"

bool increasePower(GameState& state, int index) {

    if (state.gameOver) {
        return false;
    }
    if (index < 0 || index >= 4) {
        return false;
    }
    if (state.actionPoints < 1) {
        return false;
    }
    if (!state.nodes[index].online ||
        state.nodes[index].durability <= 0 ||
        state.nodes[index].load >= 100) {
        return false;
    }
    state.nodes[index].load += 10;
    if (state.nodes[index].load > 100) {
        state.nodes[index].load = 100;
    }

    state.actionPoints--;

    return true;
}
bool decreasePower(GameState& state, int index) {

    if (state.gameOver) {
        return false;
    }
    if (index < 0 || index >= 4) {
        return false;
    }
    if (!state.nodes[index].online ||
        state.nodes[index].durability <= 0 ||
        state.nodes[index].load <= 0) {
        return false;
    }
    state.nodes[index].load -= 10;
    if (state.nodes[index].load < 0) {
        state.nodes[index].load = 0;
    }

    return true;
}


bool coolServer(GameState& state, int index) {

    if (state.gameOver) {
        return false;
    }
    if (index < 0 || index >= 4) {
        return false;
    }
    if (state.actionPoints < 1) {
        return false;
    }
    if (state.nodes[index].durability <= 0 ||
        state.nodes[index].temperature <= 20) {
        return false;
    }
    state.nodes[index].temperature -= 20;
    if (state.nodes[index].temperature < 20) {
        state.nodes[index].temperature = 20;
    }
    state.actionPoints--;

    return true;
}
bool repairServer(GameState& state, int index) {

    if (state.gameOver) {
        return false;
    }
    if (index < 0 || index >= 4) {
        return false;
    }
    if (state.actionPoints < 1) {
        return false;
    }
    if (state.nodes[index].durability <= 0 ||
        state.nodes[index].durability >= 100) {
        return false;
    }
    state.nodes[index].durability += 15;
    if (state.nodes[index].durability > 100) {
        state.nodes[index].durability = 100;
    }

    state.actionPoints--;

    return true;
}
bool restartServer(GameState& state, int index) {

    if (state.gameOver) {
        return false;
    }

    if (index < 0 || index >= 4) {
        return false;
    }

    if (state.actionPoints < 2) {
        return false;
    }

    if (state.nodes[index].online ||
        state.nodes[index].durability <= 0 ||
        state.nodes[index].temperature > 80) {
        return false;
    }

    state.nodes[index].online = true;
    state.nodes[index].load = 0;

    state.actionPoints -= 2;

    return true;
}

void regenerateActionPoints(GameState& state, double dt) {

    if (state.gameOver || dt <= 0) {
        return;
    }

    if (state.actionPoints < 0) {
        state.actionPoints = 0;
    }

    if (state.actionPoints > 3) {
        state.actionPoints = 3;
    }

    if (state.actionPoints == 3) {
        state.apRechargeTimer = 0;
        return;
    }

    if (state.apRechargeInterval <= 0) {
        return;
    }

    state.apRechargeTimer += dt;

    while (state.apRechargeTimer >= state.apRechargeInterval &&
           state.actionPoints < 3) {

        state.apRechargeTimer -= state.apRechargeInterval;
        state.actionPoints++;
    }

    if (state.actionPoints == 3) {
        state.apRechargeTimer = 0;
    }
}