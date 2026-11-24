#include "graphics/MeshFactory.h"

#include <cmath>
#include <stdexcept>
#include <vector>

Mesh MeshFactory::createCube()
{
    // Each face has separate vertices because a cube needs a different normal on
    // either side of an edge. Sharing edge vertices would incorrectly smooth light
    // across corners that should remain sharp.
    const std::vector<Vertex> vertices = {
        // Front face: blue.
        {{-0.5F, -0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, {0.20F, 0.55F, 1.00F}},
        {{0.5F, -0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, {0.20F, 0.55F, 1.00F}},
        {{0.5F, 0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, {0.20F, 0.55F, 1.00F}},
        {{-0.5F, 0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, {0.20F, 0.55F, 1.00F}},

        // Back face: violet.
        {{0.5F, -0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, {0.55F, 0.30F, 0.95F}},
        {{-0.5F, -0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, {0.55F, 0.30F, 0.95F}},
        {{-0.5F, 0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, {0.55F, 0.30F, 0.95F}},
        {{0.5F, 0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, {0.55F, 0.30F, 0.95F}},

        // Left face: red.
        {{-0.5F, -0.5F, -0.5F}, {-1.0F, 0.0F, 0.0F}, {0.95F, 0.25F, 0.25F}},
        {{-0.5F, -0.5F, 0.5F}, {-1.0F, 0.0F, 0.0F}, {0.95F, 0.25F, 0.25F}},
        {{-0.5F, 0.5F, 0.5F}, {-1.0F, 0.0F, 0.0F}, {0.95F, 0.25F, 0.25F}},
        {{-0.5F, 0.5F, -0.5F}, {-1.0F, 0.0F, 0.0F}, {0.95F, 0.25F, 0.25F}},

        // Right face: green.
        {{0.5F, -0.5F, 0.5F}, {1.0F, 0.0F, 0.0F}, {0.20F, 0.85F, 0.45F}},
        {{0.5F, -0.5F, -0.5F}, {1.0F, 0.0F, 0.0F}, {0.20F, 0.85F, 0.45F}},
        {{0.5F, 0.5F, -0.5F}, {1.0F, 0.0F, 0.0F}, {0.20F, 0.85F, 0.45F}},
        {{0.5F, 0.5F, 0.5F}, {1.0F, 0.0F, 0.0F}, {0.20F, 0.85F, 0.45F}},

        // Top face: yellow.
        {{-0.5F, 0.5F, 0.5F}, {0.0F, 1.0F, 0.0F}, {1.00F, 0.80F, 0.20F}},
        {{0.5F, 0.5F, 0.5F}, {0.0F, 1.0F, 0.0F}, {1.00F, 0.80F, 0.20F}},
        {{0.5F, 0.5F, -0.5F}, {0.0F, 1.0F, 0.0F}, {1.00F, 0.80F, 0.20F}},
        {{-0.5F, 0.5F, -0.5F}, {0.0F, 1.0F, 0.0F}, {1.00F, 0.80F, 0.20F}},

        // Bottom face: orange.
        {{-0.5F, -0.5F, -0.5F}, {0.0F, -1.0F, 0.0F}, {1.00F, 0.45F, 0.15F}},
        {{0.5F, -0.5F, -0.5F}, {0.0F, -1.0F, 0.0F}, {1.00F, 0.45F, 0.15F}},
        {{0.5F, -0.5F, 0.5F}, {0.0F, -1.0F, 0.0F}, {1.00F, 0.45F, 0.15F}},
        {{-0.5F, -0.5F, 0.5F}, {0.0F, -1.0F, 0.0F}, {1.00F, 0.45F, 0.15F}},
    };

    const std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20,
    };

    return Mesh(vertices, indices);
}

Mesh MeshFactory::createPlane(const glm::vec3& color)
{
    // A unit plane in the XZ plane can become a road, line, or grass strip through
    // model-matrix translation and scaling. Reusing one shape avoids duplicate mesh
    // construction code for every flat track component.
    const std::vector<Vertex> vertices = {
        {{-0.5F, 0.0F, -0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{0.5F, 0.0F, -0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{0.5F, 0.0F, 0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{-0.5F, 0.0F, 0.5F}, {0.0F, 1.0F, 0.0F}, color},
    };

    const std::vector<unsigned int> indices = {
        0, 2, 1,
        2, 0, 3,
    };

    return Mesh(vertices, indices);
}

Mesh MeshFactory::createBox(const glm::vec3& color)
{
    // A box uses four vertices per face so every face keeps a sharp normal. The
    // obstacle classes scale this unit box instead of allocating custom geometry for
    // every required width, height, and depth.
    const std::vector<Vertex> vertices = {
        {{-0.5F, -0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, color},
        {{0.5F, -0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, color},
        {{0.5F, 0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, color},
        {{-0.5F, 0.5F, 0.5F}, {0.0F, 0.0F, 1.0F}, color},

        {{0.5F, -0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, color},
        {{-0.5F, -0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, color},
        {{-0.5F, 0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, color},
        {{0.5F, 0.5F, -0.5F}, {0.0F, 0.0F, -1.0F}, color},

        {{-0.5F, -0.5F, -0.5F}, {-1.0F, 0.0F, 0.0F}, color},
        {{-0.5F, -0.5F, 0.5F}, {-1.0F, 0.0F, 0.0F}, color},
        {{-0.5F, 0.5F, 0.5F}, {-1.0F, 0.0F, 0.0F}, color},
        {{-0.5F, 0.5F, -0.5F}, {-1.0F, 0.0F, 0.0F}, color},

        {{0.5F, -0.5F, 0.5F}, {1.0F, 0.0F, 0.0F}, color},
        {{0.5F, -0.5F, -0.5F}, {1.0F, 0.0F, 0.0F}, color},
        {{0.5F, 0.5F, -0.5F}, {1.0F, 0.0F, 0.0F}, color},
        {{0.5F, 0.5F, 0.5F}, {1.0F, 0.0F, 0.0F}, color},

        {{-0.5F, 0.5F, 0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{0.5F, 0.5F, 0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{0.5F, 0.5F, -0.5F}, {0.0F, 1.0F, 0.0F}, color},
        {{-0.5F, 0.5F, -0.5F}, {0.0F, 1.0F, 0.0F}, color},

        {{-0.5F, -0.5F, -0.5F}, {0.0F, -1.0F, 0.0F}, color},
        {{0.5F, -0.5F, -0.5F}, {0.0F, -1.0F, 0.0F}, color},
        {{0.5F, -0.5F, 0.5F}, {0.0F, -1.0F, 0.0F}, color},
        {{-0.5F, -0.5F, 0.5F}, {0.0F, -1.0F, 0.0F}, color},
    };

    const std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20,
    };

    return Mesh(vertices, indices);
}

Mesh MeshFactory::createCylinder(
    const int segments,
    const float radius,
    const float height,
    const glm::vec3& color)
{
    if (segments < 3 || radius <= 0.0F || height <= 0.0F)
    {
        throw std::invalid_argument("A cylinder requires valid segments and dimensions");
    }

    constexpr float pi = 3.14159265358979323846F;
    const float halfHeight = height * 0.5F;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // The cylinder axis follows Z, so its circular face stands upright and looks
    // along the running direction. Separate face and side vertices preserve the
    // sharp edge between flat coin faces and the curved rim.
    vertices.push_back(
        {{0.0F, 0.0F, halfHeight}, {0.0F, 0.0F, 1.0F}, color});
    for (int segment = 0; segment < segments; ++segment)
    {
        const float angle =
            2.0F * pi * static_cast<float>(segment) /
            static_cast<float>(segments);
        vertices.push_back({
            {std::cos(angle) * radius, std::sin(angle) * radius, halfHeight},
            {0.0F, 0.0F, 1.0F},
            color});
    }

    const unsigned int backCenter = static_cast<unsigned int>(vertices.size());
    vertices.push_back(
        {{0.0F, 0.0F, -halfHeight}, {0.0F, 0.0F, -1.0F}, color});
    const unsigned int backRing = static_cast<unsigned int>(vertices.size());
    for (int segment = 0; segment < segments; ++segment)
    {
        const float angle =
            2.0F * pi * static_cast<float>(segment) /
            static_cast<float>(segments);
        vertices.push_back({
            {std::cos(angle) * radius, std::sin(angle) * radius, -halfHeight},
            {0.0F, 0.0F, -1.0F},
            color});
    }

    const unsigned int sideStart = static_cast<unsigned int>(vertices.size());
    for (int segment = 0; segment < segments; ++segment)
    {
        const float angle =
            2.0F * pi * static_cast<float>(segment) /
            static_cast<float>(segments);
        const float x = std::cos(angle);
        const float y = std::sin(angle);
        vertices.push_back({
            {x * radius, y * radius, halfHeight},
            {x, y, 0.0F},
            color});
        vertices.push_back({
            {x * radius, y * radius, -halfHeight},
            {x, y, 0.0F},
            color});
    }

    for (int segment = 0; segment < segments; ++segment)
    {
        const int next = (segment + 1) % segments;
        const unsigned int frontCurrent = 1U + static_cast<unsigned int>(segment);
        const unsigned int frontNext = 1U + static_cast<unsigned int>(next);
        indices.insert(indices.end(), {0U, frontCurrent, frontNext});

        const unsigned int backCurrent =
            backRing + static_cast<unsigned int>(segment);
        const unsigned int backNext = backRing + static_cast<unsigned int>(next);
        indices.insert(indices.end(), {backCenter, backNext, backCurrent});

        const unsigned int sideCurrentFront =
            sideStart + static_cast<unsigned int>(segment * 2);
        const unsigned int sideCurrentBack = sideCurrentFront + 1U;
        const unsigned int sideNextFront =
            sideStart + static_cast<unsigned int>(next * 2);
        const unsigned int sideNextBack = sideNextFront + 1U;
        indices.insert(
            indices.end(),
            {sideCurrentFront,
             sideNextFront,
             sideNextBack,
             sideNextBack,
             sideCurrentBack,
             sideCurrentFront});
    }

    return Mesh(vertices, indices);
}

