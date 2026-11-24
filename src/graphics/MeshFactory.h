#pragma once

#include "graphics/Mesh.h"

class MeshFactory final
{
public:
    // The factory owns no state; it only keeps reusable mesh construction data out
    // of Game so the render loop remains easy to read.
    static Mesh createCube();
    static Mesh createPlane(const glm::vec3& color);
    static Mesh createBox(const glm::vec3& color);
    static Mesh createCylinder(
        int segments,
        float radius,
        float height,
        const glm::vec3& color);
    static Mesh createPrism(int sides = 8);
    static Mesh createStar3D();
    static Mesh createPyramid(int sides = 6);
};

