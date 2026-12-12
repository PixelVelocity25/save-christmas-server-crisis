#include "screens.h"

#include "../core/game.h"
#include "../simulation/servers.h"
#include "../utils/messages.h"

#include <cmath>
#include <iomanip>
#include <sstream>

// ANSI codes color the text and reset it to the terminal's default.
const std::string reset = "\x1b[0m";
const std::string red = "\x1b[91m";
const std::string green = "\x1b[92m";

const Command commands[commandCount] = {
    {'+', "Raise load", 1},
    {'-', "Lower load", 0},
    {'C', "Cool", 1},
    {'R', "Repair", 1},
    {'T', "Restart", 2},
};

namespace {
const std::string gold = "\x1b[93m";
const std::string ice = "\x1b[96m";

// Draw a gold key label followed by its description in the default color.
void shortcut(std::ostream& out, const std::string& key, const std::string& label) {
    out << gold << '[' << key << ']' << reset << ' ' << label;
}

// Add half the unused space before the text to center it in the console.
void centerIndent(std::ostream& out, int columns, std::size_t width) {
    const int padding = (columns - static_cast<int>(width)) / 2;
    if (padding > 0) {
        out << std::string(padding, ' ');
    }
}

// Center a colored line using its text width, before adding any ANSI codes.
void centered(std::ostream& out, int columns, const std::string& text, const std::string& color) {
    centerIndent(out, columns, text.size());
    out << color << text << reset << '\n';
}

// Draw the decoration shared by the headings. A width of zero keeps it left-aligned.
void snowFlurry(std::ostream& out, int columns) {
    const std::string flakes = ".     *        +     .       *       .     +        *     .";
    centerIndent(out, columns, flakes.size());
    for (char flake : flakes) {
        if (flake == '*') {
            out << gold << flake << reset;
        } else if (flake == '+') {
            out << red << flake << reset;
        } else {
            out << flake;
        }
    }
    out << '\n';
}

// Draw the title and decoration for screens outside the main menu.
void heading(std::ostream& out, const std::string& title, const std::string& color) {
    out << color << title << reset << '\n';
    snowFlurry(out, 0);
}

// Build the centered main menu with ASCII art and difficulty choices.
void showMenu(std::ostream& out, int columns) {
    // Raw strings let the banner and tree contain backslashes as drawn.
    const std::string banner[] = {
        R"(.---    ^   |   | +----   .---- |   | +--.  --- .---  ----- |\ /|   ^   .--- )",
        R"(|      / \  |   | |       |     |   | |   |  |  |       |   | V |  / \  |    )",
        R"('---. /---\ \   / +---    |     +---+ +--'   |  '---.   |   |   | /---\ '---.)",
        R"(    | |   |  \ /  |       |     |   | |  \   |      |   |   |   | |   |     |)",
        R"(----' |   |   V   +----   '---- |   | |   \ --- ----'   |   |   | |   | ----')",
    };
    const std::string tree[] = {
        "*",
        R"(/^\)",
        R"(/ o \)",
        R"(/ +   @ \)",
        R"(/___o_____\)",
        R"(/ @   *   o \)",
        R"(/ o   +   @   + \)",
        R"(/____+______o_____\)",
        "|_|",
    };
    centered(out, columns, "NORTH POLE  /  CHRISTMAS EVE", green);
    snowFlurry(out, columns);
    // Use the short title when the full banner would wrap.
    const std::size_t bannerWidth = banner[0].size();
    if (columns > static_cast<int>(bannerWidth)) {
        for (const std::string& row : banner) {
            centerIndent(out, columns, bannerWidth);
            out << ice << row << reset << '\n';
        }
    } else {
        centered(out, columns, "SAVE CHRISTMAS", ice);
    }
    centered(out, columns, "~  Server Crisis  ~", green);
    snowFlurry(out, columns);

    // Color each ornament while keeping every row centered.
    for (const std::string& row : tree) {
        centerIndent(out, columns, row.size());
        for (char symbol : row) {
            if (symbol == 'o' || symbol == '@') {
                out << red;
            } else if (symbol == '*' || symbol == '+' || symbol == '|') {
                out << gold;
            } else {
                out << green;
            }
            out << symbol;
        }
        out << reset << '\n';
    }
    centered(out, columns, "Restore Santa's gift lists and ready the sleigh.", reset);

    // Give all difficulty choices the same indent so their keys line up.
    const std::string options[] = {
        "Normal        Cool start / Fast recharge",
        "Overclocked   Warmer racks / More faults",
        "Nightmare     Hot start / Frequent faults",
    };
    const std::size_t optionsWidth = 4 + options[2].size();  // Include "[3] ".
    for (int i = 0; i < 3; ++i) {
        centerIndent(out, columns, optionsWidth);
        shortcut(out, std::to_string(i + 1), options[i]);
        out << '\n';
    }
    const std::string footer = "[H] How to play    [Q] Quit";
    centerIndent(out, columns, footer.size());
    shortcut(out, "H", "How to play");
    out << "    ";
    shortcut(out, "Q", "Quit");
    out << '\n';
}

// Light one bulb for every four percentage points of gift-list recovery.
void recoveryLights(std::ostream& out, double progress) {
    const int bulbCount = 25;
    const std::string colors[] = {green, red, gold};
    const int lit = static_cast<int>(progress) / (100 / bulbCount);
    out << '[';
    for (int i = 0; i < bulbCount; ++i) {
        if (i < lit) {
            out << colors[i % 3] << 'o' << reset;
        } else {
            out << '.';
        }
    }
    out << "] ";
    if (lit == bulbCount) {
        out << green;
    } else {
        out << gold;
    }
    out << static_cast<int>(progress) << '%' << reset;
}

// Show readiness with both a word and a color so either cue is enough.
void readiness(std::ostream& out, const std::string& label, bool ready) {
    out << label << ' ';
    if (ready) {
        out << green << "ready";
    } else {
        out << red << "unready";
    }
    out << reset;
}

// Show the live clock, recovery, server status, controls, and latest events.
void showDashboard(std::ostream& out, const GameState& state, int selected,
                   const std::string& feedback) {
    // The shift starts at 22:00. Three real seconds equal one game minute.
    const int minutes = (1320 + static_cast<int>(state.elapsedSeconds / 3)) % 1440;
    heading(out, "WORKSHOP CONTROL  /  Christmas Eve  /  " + getDifficultyName(state.difficulty),
            green);
    out << gold << std::setfill('0') << std::setw(2) << minutes / 60 << ':'
        << std::setw(2) << minutes % 60 << std::setfill(' ')
        << reset << " / midnight     AP " << state.actionPoints << " / 3  ["
        << green << std::string(state.actionPoints, '*') << reset
        << std::string(3 - state.actionPoints, '.') << ']';
    if (state.actionPoints < 3) {
        out << " (+1 in " << std::ceil(state.apRechargeInterval - state.apRechargeTimer) << "s)";
    }
    out << '\n';

    // Show total progress, current recovery speed, and the unlock shortcut when needed.
    out << "Gift lists ";
    recoveryLights(out, state.recoveryProgress);
    out << "   " << ice << std::fixed << std::setprecision(2) << calculateRecoveryRate(state)
        << "% / s" << reset << '\n';
    if (state.portLocked) {
        shortcut(out, "E", "");
        out << red << "Port locked. Unlock it to resume recovery." << reset << '\n';
    }

    // Use fixed-width columns to keep each server's values aligned.
    out << '\n' << ice << "    Server                  Status   Load    Heat  Durability"
        << reset << '\n';
    for (int i = 0; i < 4; ++i) {
        const Server& server = state.nodes[i];
        if (i == selected) {
            out << gold << "> ";
        } else {
            out << "  ";
        }
        out << i + 1 << ' ' << std::left << std::setw(24) << getServerName(i) << reset;
        if (server.online) {
            out << green << std::setw(8) << "ONLINE";
        } else {
            out << red << std::setw(8) << "OFFLINE";
        }
        out << reset << std::right << std::setw(5) << static_cast<int>(server.load) << '%';
        if (server.temperature > 80) {
            out << red;
        } else if (server.temperature >= 70) {
            out << gold;
        }
        out << std::setw(6) << static_cast<int>(server.temperature) << " C" << reset;
        if (server.durability < 50) {
            out << red;
        }
        out << std::setw(9) << static_cast<int>(server.durability) << '%' << reset << '\n';
    }
    // Show whether the two services are ready and which server receives commands.
    readiness(out, "DDoS defense", isFirewallReady(state));
    out << "     ";
    readiness(out, "Midnight launch", isNavigationReady(state));
    out << "\n\n";
    shortcut(out, "1-4", "Select server");
    out << "    Target " << gold << getServerName(selected) << reset
        << '\n' << ice << "Commands (AP cost)" << reset << '\n';
    for (const Command& command : commands) {
        shortcut(out, std::string(1, command.key), command.label);
        out << " (" << command.cost << ")  ";
        if (command.key == 'C') {
            out << '\n';
        }
    }
    // Put action feedback above the two most recent workshop events.
    out << '\n' << feedback << "\n\n" << ice << "WORKSHOP WIRE" << reset << '\n';
    if (state.eventLog.empty()) {
        out << "All four servers are online.\n";
    }
    for (std::size_t offset = 0; offset < 2 && offset < state.eventLog.size(); ++offset) {
        out << state.eventLog[state.eventLog.size() - 1 - offset] << '\n';
    }
    shortcut(out, "Q", "Quit");
    out << '\n';
}

// Explain the win conditions, controls, heat warnings, and port locks.
void showGuide(std::ostream& out) {
    heading(out, "WORKSHOP FIELD GUIDE", green);
    out << "You have six real minutes from 22:00 to midnight. Restore 100% of\n"
        << "the gift lists, keep the Main Database online, and have Sleigh\n"
        << "Navigation ready at launch. A destroyed database ends the shift.\n\n"
        << "Press 1-4 to select a server, then press a command key to act.\n"
        << "Action points (AP) recharge over time. Lowering load is free.\n"
        << "Cooling removes 35 C. Repair restores 20 durability.\n"
        << "Restart an intact offline server at 80 C or below to set 50% load.\n\n"
        << "Higher database load speeds up recovery and generates more heat.\n"
        << "Firewall and Navigation support recovery best at 60% load or more.\n"
        << "For defense and launch they must be online, with at least 50% load,\n"
        << "50% durability, and a temperature of 80 C or lower.\n"
        << "Keep Cooling & Power healthy. Heat turns " << gold << "gold" << reset
        << " at 70 C. Above\n"
        << "80 C it turns " << red << "red" << reset
        << " and damages servers. They shut down at 100 C.\n\n"
        << "If the port locks, press E and enter the recovery code shown.\n"
        << "The shift clock keeps running while you enter the code.\n\n";
    shortcut(out, "Enter", "Back to menu");
    out << "    ";
    shortcut(out, "Q", "Quit");
    out << '\n';
}

// Show the required code, the player's current entry, and the time left in the shift.
void showRecoveryCode(std::ostream& out, const GameState& state,
                      const std::string& digits, const std::string& feedback) {
    heading(out, "WORKSHOP CONTROL  /  PORT LOCKED", red);
    const int secondsLeft = static_cast<int>(std::ceil(state.durationSeconds - state.elapsedSeconds));
    out << "Enter the workshop code " << gold << state.recoveryCode << reset
        << " to resume gift list recovery.\n"
        << "Time left " << secondsLeft << "s\n\n"
        << "Code [" << ice << digits << reset << std::string(4 - digits.size(), '_') << "]\n"
        << feedback << "\n\n";
    shortcut(out, "Enter", "Send");
    out << "    ";
    shortcut(out, "Backspace", "Delete digit");
    out << "    ";
    shortcut(out, "E", "Return to shift");
    out << '\n';
    shortcut(out, "Q", "Quit");
    out << '\n';
}

// Show the outcome, rank, recovery total, and any known reason the launch failed.
void showResults(std::ostream& out, const GameState& state) {
    if (state.victory) {
        heading(out, "CHRISTMAS SAVED!", green);
    } else {
        heading(out, "SHIFT ENDED", red);
    }
    out << getRankDescription(calculateRank(state)) << "\n\nGift lists recovered ";
    recoveryLights(out, state.recoveryProgress);
    out << '\n';
    if (!state.victory && state.nodes[2].durability <= 0) {
        out << "The Main Database was destroyed.\n";
    } else if (!state.victory && !state.nodes[2].online) {
        out << "The Main Database was offline at midnight.\n";
    } else if (!state.victory && !isNavigationReady(state)) {
        out << "Sleigh Navigation was unready at midnight.\n";
    }
    out << '\n';
    shortcut(out, "Enter", "Play again");
    out << "    ";
    shortcut(out, "Q", "Quit");
    out << '\n';
}

}

std::string makeScreen(Page page, const GameState& state, int selected,
                       const std::string& digits, const std::string& feedback, int columns) {
    // Collect a complete screen as a string before writing it to the terminal.
    std::ostringstream out;
    if (page == Menu) {
        showMenu(out, columns);
    } else if (page == Guide) {
        showGuide(out);
    } else if (page == Shift) {
        showDashboard(out, state, selected, feedback);
    } else if (page == RecoveryCode) {
        showRecoveryCode(out, state, digits, feedback);
    } else if (page == Results) {
        showResults(out, state);
    }
    return out.str();
}
