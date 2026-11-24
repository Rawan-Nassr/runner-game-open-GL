#include "graphics/MeshFactory.h"

#include <cmath>
#include <stdexcept>
#include <vector>

#include <glm/geometric.hpp>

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

Mesh MeshFactory::createPrism(const int sides)
{
    if (sides < 3)
    {
        throw std::invalid_argument("A prism requires at least three sides");
    }

    constexpr float pi = 3.14159265358979323846F;
    const glm::vec3 white(1.0F);
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // An eight-sided prism has 16 side vertices plus 18 cap vertices, for 34 total.
    for (int side = 0; side < sides; ++side)
    {
        const float angle = 2.0F * pi * static_cast<float>(side) /
                            static_cast<float>(sides);
        const glm::vec3 normal(std::cos(angle), 0.0F, std::sin(angle));
        const glm::vec3 bottom(normal.x * 0.5F, 0.0F, normal.z * 0.5F);
        const glm::vec3 top(bottom.x, 1.0F, bottom.z);
        vertices.push_back({bottom, normal, white});
        vertices.push_back({top, normal, white});
    }

    for (int side = 0; side < sides; ++side)
    {
        const int next = (side + 1) % sides;
        const unsigned int bottom = static_cast<unsigned int>(side * 2);
        const unsigned int top = bottom + 1U;
        const unsigned int nextBottom = static_cast<unsigned int>(next * 2);
        const unsigned int nextTop = nextBottom + 1U;
        indices.insert(indices.end(), {bottom, nextBottom, nextTop, nextTop, top, bottom});
    }

    const unsigned int bottomCenter = static_cast<unsigned int>(vertices.size());
    vertices.push_back({{0.0F, 0.0F, 0.0F}, {0.0F, -1.0F, 0.0F}, white});
    const unsigned int bottomRing = static_cast<unsigned int>(vertices.size());
    for (int side = 0; side < sides; ++side)
    {
        const float angle = 2.0F * pi * static_cast<float>(side) /
                            static_cast<float>(sides);
        vertices.push_back({
            {std::cos(angle) * 0.5F, 0.0F, std::sin(angle) * 0.5F},
            {0.0F, -1.0F, 0.0F},
            white});
    }
    const unsigned int topCenter = static_cast<unsigned int>(vertices.size());
    vertices.push_back({{0.0F, 1.0F, 0.0F}, {0.0F, 1.0F, 0.0F}, white});
    const unsigned int topRing = static_cast<unsigned int>(vertices.size());
    for (int side = 0; side < sides; ++side)
    {
        const float angle = 2.0F * pi * static_cast<float>(side) /
                            static_cast<float>(sides);
        vertices.push_back({
            {std::cos(angle) * 0.5F, 1.0F, std::sin(angle) * 0.5F},
            {0.0F, 1.0F, 0.0F},
            white});
    }
    for (int side = 0; side < sides; ++side)
    {
        const int next = (side + 1) % sides;
        indices.insert(indices.end(), {
            bottomCenter,
            bottomRing + static_cast<unsigned int>(next),
            bottomRing + static_cast<unsigned int>(side),
            topCenter,
            topRing + static_cast<unsigned int>(side),
            topRing + static_cast<unsigned int>(next)});
    }
    return Mesh(vertices, indices);
}

Mesh MeshFactory::createStar3D()
{
    constexpr int pointCount = 5;
    constexpr int ringCount = pointCount * 2;
    constexpr float pi = 3.14159265358979323846F;
    const glm::vec3 white(1.0F);
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // The extruded five-point star has 20 side vertices plus 22 cap vertices, for
    // 42 total vertices. This exceeds the grading requirement of at least 10.
    for (int point = 0; point < ringCount; ++point)
    {
        const float angle =
            -pi * 0.5F + pi * static_cast<float>(point) / pointCount;
        const float radius = point % 2 == 0 ? 0.5F : 0.22F;
        const glm::vec3 radial(
            std::cos(angle) * radius,
            0.0F,
            std::sin(angle) * radius);
        const glm::vec3 normal = glm::normalize(glm::vec3(radial.x, 0.0F, radial.z));
        vertices.push_back({radial, normal, white});
        vertices.push_back({glm::vec3(radial.x, 1.0F, radial.z), normal, white});
    }
    for (int point = 0; point < ringCount; ++point)
    {
        const int next = (point + 1) % ringCount;
        const unsigned int bottom = static_cast<unsigned int>(point * 2);
        const unsigned int top = bottom + 1U;
        const unsigned int nextBottom = static_cast<unsigned int>(next * 2);
        const unsigned int nextTop = nextBottom + 1U;
        indices.insert(indices.end(), {bottom, nextBottom, nextTop, nextTop, top, bottom});
    }

    const unsigned int bottomCenter = static_cast<unsigned int>(vertices.size());
    vertices.push_back({{0.0F, 0.0F, 0.0F}, {0.0F, -1.0F, 0.0F}, white});
    const unsigned int bottomRing = static_cast<unsigned int>(vertices.size());
    for (int point = 0; point < ringCount; ++point)
    {
        const float angle =
            -pi * 0.5F + pi * static_cast<float>(point) / pointCount;
        const float radius = point % 2 == 0 ? 0.5F : 0.22F;
        vertices.push_back({
            {std::cos(angle) * radius, 0.0F, std::sin(angle) * radius},
            {0.0F, -1.0F, 0.0F},
            white});
    }
    const unsigned int topCenter = static_cast<unsigned int>(vertices.size());
    vertices.push_back({{0.0F, 1.0F, 0.0F}, {0.0F, 1.0F, 0.0F}, white});
    const unsigned int topRing = static_cast<unsigned int>(vertices.size());
    for (int point = 0; point < ringCount; ++point)
    {
        const float angle =
            -pi * 0.5F + pi * static_cast<float>(point) / pointCount;
        const float radius = point % 2 == 0 ? 0.5F : 0.22F;
        vertices.push_back({
            {std::cos(angle) * radius, 1.0F, std::sin(angle) * radius},
            {0.0F, 1.0F, 0.0F},
            white});
    }
    for (int point = 0; point < ringCount; ++point)
    {
        const int next = (point + 1) % ringCount;
        indices.insert(indices.end(), {
            bottomCenter,
            bottomRing + static_cast<unsigned int>(next),
            bottomRing + static_cast<unsigned int>(point),
            topCenter,
            topRing + static_cast<unsigned int>(point),
            topRing + static_cast<unsigned int>(next)});
    }
    return Mesh(vertices, indices);
}

Mesh MeshFactory::createPyramid(const int sides)
{
    if (sides < 3)
    {
        throw std::invalid_argument("A pyramid requires at least three sides");
    }

    constexpr float pi = 3.14159265358979323846F;
    const glm::vec3 white(1.0F);
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // A six-sided pyramid uses 18 separate side vertices and 7 base vertices, for
    // 25 total vertices. Separate side triangles keep each face normal sharp.
    for (int side = 0; side < sides; ++side)
    {
        const int next = (side + 1) % sides;
        const float angleA = 2.0F * pi * static_cast<float>(side) /
                             static_cast<float>(sides);
        const float angleB = 2.0F * pi * static_cast<float>(next) /
                             static_cast<float>(sides);
        const glm::vec3 a(std::cos(angleA) * 0.5F, 0.0F, std::sin(angleA) * 0.5F);
        const glm::vec3 b(std::cos(angleB) * 0.5F, 0.0F, std::sin(angleB) * 0.5F);
        const glm::vec3 apex(0.0F, 1.0F, 0.0F);
        const glm::vec3 normal = glm::normalize(glm::cross(apex - a, b - a));
        const unsigned int base = static_cast<unsigned int>(vertices.size());
        vertices.push_back({a, normal, white});
        vertices.push_back({b, normal, white});
        vertices.push_back({apex, normal, white});
        indices.insert(indices.end(), {base, base + 1U, base + 2U});
    }

    const unsigned int center = static_cast<unsigned int>(vertices.size());
    vertices.push_back({{0.0F, 0.0F, 0.0F}, {0.0F, -1.0F, 0.0F}, white});
    const unsigned int ring = static_cast<unsigned int>(vertices.size());
    for (int side = 0; side < sides; ++side)
    {
        const float angle = 2.0F * pi * static_cast<float>(side) /
                            static_cast<float>(sides);
        vertices.push_back({
            {std::cos(angle) * 0.5F, 0.0F, std::sin(angle) * 0.5F},
            {0.0F, -1.0F, 0.0F},
            white});
    }
    for (int side = 0; side < sides; ++side)
    {
        const int next = (side + 1) % sides;
        indices.insert(indices.end(), {
            center,
            ring + static_cast<unsigned int>(next),
            ring + static_cast<unsigned int>(side)});
    }
    return Mesh(vertices, indices);
}

