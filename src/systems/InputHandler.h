#pragma once

#include <vector>

class Window;
struct GLFWwindow;

class InputHandler final
{
public:
    explicit InputHandler(const Window& window);
    ~InputHandler();

    InputHandler(const InputHandler&) = delete;
    InputHandler& operator=(const InputHandler&) = delete;

    // update() takes one keyboard snapshot. Game calls it exactly once per frame so
    // key transitions and mouse movement belong to one unambiguous frame.
    void update();

    [[nodiscard]] bool isKeyDown(int key) const;
    [[nodiscard]] bool wasKeyPressed(int key) const;
    [[nodiscard]] float getMouseDeltaX() const;
    [[nodiscard]] float getMouseDeltaY() const;
    void resetMouseTracking();

private:
    static void cursorPositionCallback(
        GLFWwindow* window,
        double xPosition,
        double yPosition);
    void recordCursorPosition(double xPosition, double yPosition);
    [[nodiscard]] bool isValidKey(int key) const;

    GLFWwindow* window_ = nullptr;
    std::vector<unsigned char> currentKeys_;
    std::vector<unsigned char> pressedKeys_;
    double lastCursorX_ = 0.0;
    double lastCursorY_ = 0.0;
    double pendingMouseDeltaX_ = 0.0;
    double pendingMouseDeltaY_ = 0.0;
    float frameMouseDeltaX_ = 0.0F;
    float frameMouseDeltaY_ = 0.0F;
    bool hasCursorPosition_ = false;
};

