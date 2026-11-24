#include "core/Game.h"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        // Keeping main small gives one obvious place to report startup failures,
        // while Game remains responsible for the application's lifetime.
        Game game;
        game.run();
    }
    catch (const std::exception& exception)
    {
        // GLFW or OpenGL initialization can fail because of drivers or platform
        // support. A readable message is much more useful than a silent exit.
        std::cerr << "Runner Game failed: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}

