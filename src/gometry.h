#pragma once
#include "star_loader.h"

// Squared distance between a star and a point.
// No square root: it is slower, and comparing squares gives the same order.
inline double distSq(const Star& s, double x, double y, double z) {
    double dx = s.x - x;
    double dy = s.y - y;
    double dz = s.z - z;
    return dx * dx + dy * dy + dz * dz;
}