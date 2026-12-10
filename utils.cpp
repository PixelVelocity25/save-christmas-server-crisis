#include "utils.h"

bool isValidServerIndex(int index) {
    if (index < 0 || index >= 4) {
        return false;
    }
    return true;
}

double clampValue(double value, double min, double max) {
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}
