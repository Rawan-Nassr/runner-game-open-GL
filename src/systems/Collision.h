#pragma once

#include <glm/vec3.hpp>

struct Bounds final
{
    glm::vec3 min;
    glm::vec3 max;
};

class Collision final
{
public:
    [[nodiscard]] static bool aabbOverlap(const Bounds& a, const Bounds& b);
};

