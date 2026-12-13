#include "ui.h"
#include "screens.h"

#include "../core/game.h"
#include "../simulation/actions.h"
#include "../simulation/events.h"
#include "../utils/messages.h"

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include <windows.h>

namespace {

// Windows console handles and settings needed to restore the terminal on exit.
struct Terminal {
    std::string previousFrame;
    HANDLE input;
    HANDLE output;
    DWORD inputMode;
    DWORD outputMode;
    int repeatedKey;
    int repeatsLeft;
};

// Save the console settings before enabling live input and ANSI output.
bool openTerminal(Terminal& terminal) {
    terminal.input = GetStdHandle(STD_INPUT_HANDLE);
    terminal.output = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleMode(terminal.input, &terminal.inputMode) ||
        !GetConsoleMode(terminal.output, &terminal.outputMode)) {
        return false;
    }
    const DWORD displayMode = terminal.outputMode | ENABLE_PROCESSED_OUTPUT |
                              ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(terminal.output, displayMode)) {
        return false;
    }
    // Keep Ctrl+C in the input queue and avoid Quick Edit pausing the shift.
    const DWORD gameInput = (terminal.inputMode | ENABLE_EXTENDED_FLAGS) &
                            ~(ENABLE_PROCESSED_INPUT | ENABLE_QUICK_EDIT_MODE |
                              ENABLE_VIRTUAL_TERMINAL_INPUT);
    if (!SetConsoleMode(terminal.input, gameInput)) {
        SetConsoleMode(terminal.output, terminal.outputMode);
        return false;
    }
    // Switch to a clean screen and hide the cursor while the game draws.
    std::cout << "\x1b[?1049h\x1b[?25l\x1b[2J" << std::flush;
    return true;
}

// Return to the original screen and restore the cursor and console settings.
void closeTerminal(const Terminal& terminal) {
    std::cout << "\x1b[0m\x1b[?25h\x1b[?1049l" << std::flush;
    SetConsoleMode(terminal.input, terminal.inputMode);
    SetConsoleMode(terminal.output, terminal.outputMode);
}

// Measure the visible window so the menu stays centered after a resize.
int terminalColumns(const Terminal& terminal) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(terminal.output, &info)) {
        return info.srWindow.Right - info.srWindow.Left + 1;
    }
    return 80;
}

// Poll without waiting for input. Return 0 for no key or 3 for Ctrl+C or a read failure.
int readKey(Terminal& terminal) {
    // Windows can group several presses of the same key into one event.
    if (terminal.repeatsLeft > 0) {
        terminal.repeatsLeft--;
        return terminal.repeatedKey;
    }

    DWORD pending;
    while (true) {
        if (!GetNumberOfConsoleInputEvents(terminal.input, &pending)) {
            return 3;
        }
        if (pending == 0) {
            return 0;
        }
        INPUT_RECORD record;
        DWORD count;
        if (!ReadConsoleInputW(terminal.input, &record, 1, &count) || count == 0) {
            return 3;
        }
        // The console also reports mouse events, key releases, and special keys.
        if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown) {
            WCHAR ch = record.Event.KeyEvent.uChar.UnicodeChar;
            if (ch > 0 && ch < 128) {
                terminal.repeatedKey = ch;
                terminal.repeatsLeft = record.Event.KeyEvent.wRepeatCount - 1;
                return ch;
            }
        }
    }
}

// Skip identical frames to avoid repainting the same text.
void drawFrame(Terminal& terminal, const std::string& frame) {
    if (frame == terminal.previousFrame) {
        return;
    }
    // Move to the first row and clear any leftover text at the end of each line.
    std::string redraw = "\x1b[H";
    for (char ch : frame) {
        if (ch == '\n') {
            redraw += "\x1b[K";
        }
        redraw += ch;
    }
    std::cout << redraw << "\x1b[J" << std::flush;
    terminal.previousFrame = frame;
}

// Use a steady clock so changing the system time cannot affect the shift.
double currentSeconds() {
    return std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

// Pause briefly between frames so the loop does not constantly poll for input.
void waitForNextFrame() {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

// Send the key to the matching game action and report whether it succeeded.
bool applyCommand(GameState& state, int selected, char key) {
    if (key == '+') {
        return increasePower(state, selected);
    } else if (key == '-') {
        return decreasePower(state, selected);
    } else if (key == 'C') {
        return coolServer(state, selected);
    } else if (key == 'R') {
        return repairServer(state, selected);
    } else if (key == 'T') {
        return restartServer(state, selected);
    }
    return false;
}

// Update the simulation, draw the active page, and handle keys until the player quits.
void playGame(Terminal& terminal) {
    double previous = currentSeconds();
    Page page = Menu;
    GameState state = {};
    int selected = 2;
    std::string digits;
    std::string feedback;

    while (true) {
        const double now = currentSeconds();
        // The shift advances during play and code entry, and pauses on other pages.
        if (page == Shift || page == RecoveryCode) {
            updateGame(state, now - previous);
            if (state.gameOver) {
                page = Results;
            }
        }
        previous = now;

        int columns = 0;
        if (page == Menu) {
            columns = terminalColumns(terminal);
        }
        drawFrame(terminal, makeScreen(page, state, selected, digits, feedback, columns));

        // Limit input per tick so a flood of keystrokes can't stop the clock.
        for (int i = 0; i < 16; ++i) {
            int key = readKey(terminal);
            if (key == 0) {
                break;
            }
            // Let the player use either lowercase or uppercase shortcuts.
            if (key >= 'a' && key <= 'z') {
                key += 'A' - 'a';
            }
            if (key == 3 || key == 'Q') {
                return;
            }

            const bool enter = key == '\r' || key == '\n';
            if (page == Menu) {
                // Start a new shift at the chosen difficulty or open the guide.
                if (key >= '1' && key <= '3') {
                    state = initializeGame(static_cast<Difficulty>(key - '1'));
                    previous = currentSeconds();
                    selected = 2;
                    feedback.clear();
                    page = Shift;
                } else if (key == 'H') {
                    page = Guide;
                }
            } else if (page == Guide || page == Results) {
                if (enter) {
                    page = Menu;
                }
            } else if (page == Shift) {
                // Choose a server, open the locked port, or act on the current server.
                if (key >= '1' && key <= '4') {
                    selected = key - '1';
                    feedback.clear();
                } else if (key == 'E' && state.portLocked) {
                    digits.clear();
                    feedback.clear();
                    page = RecoveryCode;
                } else {
                    // The unshifted key for '+' also raises the load.
                    if (key == '=') {
                        key = '+';
                    }
                    for (const Command& command : commands) {
                        if (key == command.key) {
                            if (applyCommand(state, selected, command.key)) {
                                feedback = green + command.label + " applied to " +
                                           getServerName(selected) + "." + reset;
                            } else {
                                feedback = red + command.label + " unavailable for " +
                                           getServerName(selected) +
                                           ". Check AP and server condition." + reset;
                            }
                            break;
                        }
                    }
                }
            } else if (page == RecoveryCode) {
                // Return to the shift, submit the entry, or edit its four digits.
                if (key == 'E') {
                    feedback.clear();
                    page = Shift;
                } else if (enter) {
                    if (submitRecoveryCode(state, digits)) {
                        feedback = green + "Port unlocked." + reset;
                        page = Shift;
                    } else {
                        feedback = red + "Code mismatch. Try again." + reset;
                    }
                    digits.clear();
                } else if ((key == 8 || key == 127) && !digits.empty()) {
                    digits.pop_back();
                } else if (key >= '0' && key <= '9' && digits.size() < 4) {
                    digits += static_cast<char>(key);
                }
            }
        }
        waitForNextFrame();
    }
}
}

// Set up the console before play and restore it after the game loop returns.
int runTerminalGame() {
    Terminal terminal = {};
    if (!openTerminal(terminal)) {
        std::cerr << "Run Save Christmas directly in an interactive terminal.\n";
        return 1;
    }
    playGame(terminal);
    closeTerminal(terminal);
    return 0;
}