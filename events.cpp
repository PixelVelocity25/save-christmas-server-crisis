#include "events.h"
#include "utils.h"

void scheduleNextEvent(GameState& state) {
    // Pick a random delay between the two limits for this difficulty.
    std::uniform_real_distribution<double> interval(
        state.eventMinInterval,
        state.eventMaxInterval
    );
    state.nextEventTimer = interval(state.rng);
}

void updateEvents(GameState& state, double dt) {
    if (state.gameOver || dt <= 0.0) {
        return;
    }
    if (state.nextEventTimer <= 0.0) {
        scheduleNextEvent(state);
    }

    state.nextEventTimer -= dt;

    while (state.nextEventTimer <= 0.0 && !state.gameOver) {
        // Carry over the time that passed after the event was due.
        double remainingTime = -state.nextEventTimer;

        generateRandomEvent(state);
        scheduleNextEvent(state);

        state.nextEventTimer -= remainingTime;
    }
}

void generateRandomEvent(GameState& state) {
    std::uniform_int_distribution<int> eventDistribution(0, 5);
    std::uniform_int_distribution<int> serverDistribution(0, 3);

    int event = eventDistribution(state.rng);
    int server = serverDistribution(state.rng);

    switch (event) {
    case 0:
        if (!state.nodes[1].online || state.nodes[1].durability < 50.0) {
            state.recoveryProgress = clampValue(state.recoveryProgress - 10.0, 0.0, 100.0);
            state.eventLog.push_back(
                "DDoS attack! Weak firewall allowed the attack through. Recovery progress decreased by 10%."
            );
        }
        else {
            state.eventLog.push_back(
                "DDoS attack blocked by the firewall."
            );
        }
        break;

    case 1:
    case 2: {
        double damage = 10.0;
        std::string message = "Server failure! One server has lost 10% durability.";
        if (event == 2) {
            damage = 15.0;
            message = "Power surge! One server has lost 15% durability.";
        }
        state.nodes[server].durability = clampValue(state.nodes[server].durability - damage, 0.0, 100.0);
        if (state.nodes[server].durability == 0.0) {
            state.nodes[server].online = false;
        }
        state.eventLog.push_back(message);
        break;
    }

    case 3:
        for (int i = 0; i < 4; i++) {
            state.nodes[i].temperature = clampValue(state.nodes[i].temperature + 15.0, 20.0, 100.0);
        }

        state.eventLog.push_back(
            "Cooling system failure! All servers have increased in temperature."
        );
        break;

    case 4:
        if (state.actionPoints < 3) {
            state.actionPoints++;

            state.eventLog.push_back(
                "Bonus event! You received 1 Action Point."
            );
        }
        else {
            state.eventLog.push_back(
                "Bonus event! Your Action Points are already full."
            );
        }
        break;

    case 5:
        if (!state.portLocked) {
            std::uniform_int_distribution<int> codeDistribution(1000, 9999);
            int code = codeDistribution(state.rng);
            state.recoveryCode = std::to_string(code);
            state.portLocked = true;

            state.eventLog.push_back(
                "PORT LOCK! Enter the recovery code to unlock the system."
            );
        }
        else {
            state.eventLog.push_back(
                "Port Lock event skipped because the port is already locked."
            );
        }
        break;
    }
}

bool submitRecoveryCode(GameState& state, const std::string& code) {
    if (!state.portLocked) {
        return false;
    }

    if (code == state.recoveryCode) {
        state.portLocked = false;
        state.recoveryCode = "";

        state.eventLog.push_back(
            "Correct recovery code! The port has been unlocked."
        );

        return true;
    }

    state.eventLog.push_back(
        "Incorrect recovery code! The port is still locked."
    );

    return false;
}
