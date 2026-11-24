#include "graphics/MeshFactory.h"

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

