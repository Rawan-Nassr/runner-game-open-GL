#include "systems/Collision.h"

bool Collision::aabbOverlap(const Bounds& a, const Bounds& b)
{
    // Two axis-aligned boxes overlap only when their intervals overlap on every
    // axis. Inclusive comparisons count touching faces as a collision, which avoids
    // missing contact because of tiny floating-point differences.
    return a.min.x <= b.max.x && a.max.x >= b.min.x &&
           a.min.y <= b.max.y && a.max.y >= b.min.y &&
           a.min.z <= b.max.z && a.max.z >= b.min.z;
}

