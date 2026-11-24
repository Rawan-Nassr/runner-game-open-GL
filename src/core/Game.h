#pragma once

#include "core/Window.h"
#include "graphics/Camera.h"
#include "graphics/Shader.h"
#include "systems/InputHandler.h"
#include "systems/SpawnManager.h"
#include "world/Player.h"
#include "world/Track.h"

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
    InputHandler input_;
    Shader shader_;
    Player player_;
    Camera camera_;
    Track track_;
    SpawnManager spawnManager_;
};

