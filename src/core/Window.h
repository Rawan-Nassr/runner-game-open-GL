#pragma once

#include <string>

// A forward declaration hides GLFW's full header from users of Window. This keeps
// third-party details at the boundary and reduces unnecessary recompilation.
struct GLFWwindow;
class InputHandler;

class Window final
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    // A native window is a unique resource. Copying it would make two objects try
    // to destroy the same GLFW handle, so copying and moving are disabled.
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    [[nodiscard]] bool shouldClose() const;
    [[nodiscard]] float aspectRatio() const;
    [[nodiscard]] int framebufferWidth() const;
    [[nodiscard]] int framebufferHeight() const;
    void setTitle(const std::string& title);
    void swapBuffers();
    void pollEvents();

private:
    // InputHandler needs the native handle to query GLFW key state. Friendship keeps
    // that handle private from the rest of the application.
    friend class InputHandler;

    GLFWwindow* handle_ = nullptr;
    bool glfwInitialized_ = false;
    int framebufferWidth_ = 1;
    int framebufferHeight_ = 1;
};

