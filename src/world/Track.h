#pragma once

#include "graphics/Mesh.h"
#include "graphics/Shader.h"

class Track final
{
public:
    Track();

    void draw(Shader& shader, float playerDistance) const;

private:
    // Two road meshes provide the alternating shades. The divider and grass meshes
    // are reused with different model matrices for every visible segment.
    Mesh roadEven_;
    Mesh roadOdd_;
    Mesh divider_;
    Mesh sideStrip_;
};

