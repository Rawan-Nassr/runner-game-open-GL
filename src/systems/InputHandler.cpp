#include "systems/InputHandler.h"

#include "core/Window.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

InputHandler::InputHandler(const Window& window)
    : window_(window.handle_),
      currentKeys_(GLFW_KEY_LAST + 1, 0),
      pressedKeys_(GLFW_KEY_LAST + 1, 0)
{
}

void InputHandler::update()
{
    // GLFW_KEY_SPACE is the first valid keyboard key code. Querying only GLFW's
    // documented range avoids generating invalid-key errors for unused lower codes.
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key)
    {
        const bool wasDown = currentKeys_[key] != 0;
        const bool isDown = glfwGetKey(window_, key) == GLFW_PRESS;

        currentKeys_[key] = static_cast<unsigned char>(isDown);
        pressedKeys_[key] = static_cast<unsigned char>(isDown && !wasDown);
    }
}

bool InputHandler::isKeyDown(const int key) const
{
    return isValidKey(key) && currentKeys_[key] != 0;
}

bool InputHandler::wasKeyPressed(const int key) const
{
    return isValidKey(key) && pressedKeys_[key] != 0;
}

bool InputHandler::isValidKey(const int key) const
{
    return key >= GLFW_KEY_SPACE && key <= GLFW_KEY_LAST;
}

