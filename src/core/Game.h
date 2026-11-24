#pragma once

#include "core/Window.h"
#include "graphics/Mesh.h"
#include "graphics/Shader.h"

class Game final
{
public:
    Game();
    void run();

private:
    // Member order is important: the window creates the OpenGL context before GPU
    // objects are constructed, and it is destroyed after those objects release
    // their resources.
    Window window_;
    Shader shader_;
    Mesh cube_;
};

