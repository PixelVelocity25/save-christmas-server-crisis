#include "messages.h"

std::string getServerName(int index) {
    switch (index) {
    case 0:
        return "Cooling & Power";
    case 1:
        return "Firewall";
    case 2:
        return "Main Database";
    case 3:
        return "Sleigh Navigation";
    default:
        return "Unknown server";
    }
}

std::string getDifficultyName(Difficulty difficulty) {
    switch (difficulty) {
    case Normal:
        return "Normal";
    case Overclocked:
        return "Overclocked";
    case Nightmare:
        return "Nightmare";
    default:
        return "Unknown difficulty";
    }
}

std::string getRankDescription(char rank) {
    switch (rank) {
    case 'S':
        return "S - Christmas saved! Average durability was at least 90%.";
    case 'A':
        return "A - Christmas saved! Average durability was 75% to under 90%.";
    case 'B':
        return "B - Christmas saved! Average durability was 60% to under 75%.";
    case 'C':
        return "C - Christmas saved! Average durability was below 60%.";
    case 'F':
        return "F - The gift lists could not be restored in time or a required server failed.";
    default:
        return "Unknown rank";
    }
}

std::string getHelpText() {
    return
        "Restore the gift lists from 22:00 to midnight (6 real minutes).\n"
        "At midnight, reach 100% recovery and keep the Main Database and Sleigh Navigation online. "
        "If the Main Database reaches 0% durability, the game ends immediately.\n\n"
        "Higher database load speeds up recovery and generates more heat. "
        "Keep Cooling & Power healthy and keep the Firewall online to help block DDoS attacks.\n"
        "Spend action points (AP) to raise load (1 AP), cool a server (1 AP), "
        "repair it (1 AP), or restart it (2 AP). Lowering load is free. "
        "AP recharge over time, up to 3.\n"
        "If the port locks, enter the recovery code to resume recovery. The clock keeps running.\n\n"
        "Normal gives you a cool start and the fastest AP recharge.\n"
        "Overclocked starts hotter with weaker servers, slower AP recharge, and more events.\n"
        "Nightmare has the hottest start, weakest servers, slowest AP recharge, and most events.";
}
