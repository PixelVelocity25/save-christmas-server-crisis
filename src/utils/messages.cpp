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
        return "F - The shift ended before all launch requirements were met.";
    default:
        return "Unknown rank";
    }
}
