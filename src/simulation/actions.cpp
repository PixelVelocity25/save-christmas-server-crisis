#include "actions.h"
#include "../utils/utils.h"

bool increasePower(GameState& state, int index) {
    if (state.gameOver) {
        return false;
    }
    if (!isValidServerIndex(index)) {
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
    state.nodes[index].load = clampValue(state.nodes[index].load + 10, 0, 100);
    state.actionPoints--;
    return true;
}

bool decreasePower(GameState& state, int index) {
    if (state.gameOver) {
        return false;
    }
    if (!isValidServerIndex(index)) {
        return false;
    }
    if (!state.nodes[index].online ||
        state.nodes[index].durability <= 0 ||
        state.nodes[index].load <= 0) {
        return false;
    }
    state.nodes[index].load = clampValue(state.nodes[index].load - 10, 0, 100);
    return true;
}

bool coolServer(GameState& state, int index) {
    if (state.gameOver) {
        return false;
    }
    if (!isValidServerIndex(index)) {
        return false;
    }
    if (state.actionPoints < 1) {
        return false;
    }
    if (state.nodes[index].durability <= 0 ||
        state.nodes[index].temperature <= 20) {
        return false;
    }
    state.nodes[index].temperature = clampValue(state.nodes[index].temperature - 35, 20, 100);
    state.actionPoints--;

    return true;
}

bool repairServer(GameState& state, int index) {
    if (state.gameOver) {
        return false;
    }
    if (!isValidServerIndex(index)) {
        return false;
    }
    if (state.actionPoints < 1) {
        return false;
    }
    if (state.nodes[index].durability <= 0 ||
        state.nodes[index].durability >= 100) {
        return false;
    }
    state.nodes[index].durability = clampValue(state.nodes[index].durability + 20, 0, 100);
    state.actionPoints--;

    return true;
}

bool restartServer(GameState& state, int index) {
    if (state.gameOver) {
        return false;
    }
    if (!isValidServerIndex(index)) {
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
    state.nodes[index].load = 50;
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
    // Time spent at full AP does not count toward the next recharge.
    if (state.actionPoints >= 3) {
        state.actionPoints = 3;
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
