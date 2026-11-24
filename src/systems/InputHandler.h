#pragma once

#include <vector>

class Window;
struct GLFWwindow;

class InputHandler final
{
public:
    explicit InputHandler(const Window& window);

    // update() takes one keyboard snapshot. Game calls it exactly once per frame so
    // transitions have an unambiguous frame in which they occurred.
    void update();

    [[nodiscard]] bool isKeyDown(int key) const;
    [[nodiscard]] bool wasKeyPressed(int key) const;

private:
    [[nodiscard]] bool isValidKey(int key) const;

    GLFWwindow* window_ = nullptr;
    std::vector<unsigned char> currentKeys_;
    std::vector<unsigned char> pressedKeys_;
};

