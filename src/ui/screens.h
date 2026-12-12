#pragma once

#include <string>

struct GameState;

// The active page decides what to draw and how to interpret the keys.
enum Page { Menu, Guide, Shift, RecoveryCode, Results };

// The dashboard displays these shortcuts and their action-point costs.
struct Command {
    char key;
    std::string label;
    int cost;
};

const int commandCount = 5;
extern const Command commands[commandCount];

// Both the input loop and screen drawing use these terminal colors.
extern const std::string reset;
extern const std::string red;
extern const std::string green;

std::string makeScreen(Page page, const GameState& state, int selected,
                       const std::string& digits, const std::string& feedback, int columns);
