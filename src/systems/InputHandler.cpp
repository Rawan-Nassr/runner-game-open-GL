#include "systems/InputHandler.h"

#include "core/Window.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <unordered_map>

namespace
{
// GLFW callbacks are C functions and cannot capture a C++ object. This small lookup
// connects each native window to its InputHandler without replacing Window's GLFW
// user pointer, which is already used by the framebuffer-size callback.
std::unordered_map<GLFWwindow*, InputHandler*> handlersByWindow;
} // namespace

InputHandler::InputHandler(const Window& window)
    : window_(window.handle_),
      currentKeys_(GLFW_KEY_LAST + 1, 0),
      pressedKeys_(GLFW_KEY_LAST + 1, 0)
{
    handlersByWindow[window_] = this;
    glfwSetCursorPosCallback(window_, &InputHandler::cursorPositionCallback);

    // Disabled cursor mode captures relative movement and prevents the pointer from
    // leaving the game window while the player looks around.
    glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

InputHandler::~InputHandler()
{
    if (window_ != nullptr)
    {
        glfwSetCursorPosCallback(window_, nullptr);
        glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        handlersByWindow.erase(window_);
    }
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

    // Cursor callbacks can run several times during one event poll. Combining those
    // events produces one stable delta for the current rendered frame.
    frameMouseDeltaX_ = static_cast<float>(pendingMouseDeltaX_);
    frameMouseDeltaY_ = static_cast<float>(pendingMouseDeltaY_);
    pendingMouseDeltaX_ = 0.0;
    pendingMouseDeltaY_ = 0.0;
}

bool InputHandler::isKeyDown(const int key) const
{
    return isValidKey(key) && currentKeys_[key] != 0;
}

bool InputHandler::wasKeyPressed(const int key) const
{
    return isValidKey(key) && pressedKeys_[key] != 0;
}

float InputHandler::getMouseDeltaX() const
{
    return frameMouseDeltaX_;
}

float InputHandler::getMouseDeltaY() const
{
    return frameMouseDeltaY_;
}

void InputHandler::resetMouseTracking()
{
    // The next callback establishes a new reference point. Ignoring that first
    // position prevents recapture or restart from creating a sudden head turn.
    hasCursorPosition_ = false;
    pendingMouseDeltaX_ = 0.0;
    pendingMouseDeltaY_ = 0.0;
    frameMouseDeltaX_ = 0.0F;
    frameMouseDeltaY_ = 0.0F;
}

void InputHandler::cursorPositionCallback(
    GLFWwindow* const window,
    const double xPosition,
    const double yPosition)
{
    const auto handler = handlersByWindow.find(window);
    if (handler != handlersByWindow.end() && handler->second != nullptr)
    {
        handler->second->recordCursorPosition(xPosition, yPosition);
    }
}

void InputHandler::recordCursorPosition(
    const double xPosition,
    const double yPosition)
{
    if (!hasCursorPosition_)
    {
        lastCursorX_ = xPosition;
        lastCursorY_ = yPosition;
        hasCursorPosition_ = true;
        return;
    }

    pendingMouseDeltaX_ += xPosition - lastCursorX_;
    pendingMouseDeltaY_ += yPosition - lastCursorY_;
    lastCursorX_ = xPosition;
    lastCursorY_ = yPosition;
}

bool InputHandler::isValidKey(const int key) const
{
    return key >= GLFW_KEY_SPACE && key <= GLFW_KEY_LAST;
}

