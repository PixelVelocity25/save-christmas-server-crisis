#include "events.h"
#include "servers.h"
#include "../utils/messages.h"
#include "../utils/utils.h"

void scheduleNextEvent(GameState& state) {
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
        // Count any time after this event toward the next one.
        double remainingTime = -state.nextEventTimer;

        generateRandomEvent(state);
        scheduleNextEvent(state);

        state.nextEventTimer -= remainingTime;
    }
}

void generateRandomEvent(GameState& state) {
    std::uniform_int_distribution<int> eventDistribution(0, 5);
    int event = eventDistribution(state.rng);

    switch (event) {
    case 0:
        if (!isFirewallReady(state)) {
            state.recoveryProgress = clampValue(state.recoveryProgress - 8.0, 0.0, 100.0);
            state.eventLog.push_back("DDoS attack! Firewall unready. Recovery fell by 8 points.");
        }
        else {
            state.eventLog.push_back("Firewall blocked a DDoS attack and heated up by 12 C.");
        }
        applyHeatSpike(state.nodes[1], 12.0);
        break;

    case 1:
    case 2: {
        int targets[4];
        int targetCount = 0;
        for (int i = 0; i < 4; ++i) {
            if (state.nodes[i].online) {
                targets[targetCount++] = i;
            }
        }
        if (targetCount == 0) {
            break;
        }

        std::uniform_int_distribution<int> targetDistribution(0, targetCount - 1);
        int index = targets[targetDistribution(state.rng)];
        Server& server = state.nodes[index];
        bool surge = event == 2;
        int damage = surge ? 15 : 10;
        server.durability = clampValue(server.durability - damage, 0.0, 100.0);
        if (server.durability == 0.0) {
            server.online = false;
            server.load = 0.0;
        }
        if (surge) {
            applyHeatSpike(server, 10.0);
        }
        state.eventLog.push_back(std::string(surge ? "Power surge! " : "Server failure! ") +
                                 getServerName(index) + " lost " + std::to_string(damage) +
                                 (surge ? " durability and gained 10 C." : " durability."));
        break;
    }

    case 3:
        for (Server& server : state.nodes) {
            applyHeatSpike(server, 12.0);
        }

        state.eventLog.push_back(
            "Cooling system failure! Online servers heated up by 12 C."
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
