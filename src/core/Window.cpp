#include "core/Window.h"

// glad must be included before GLFW so that OpenGL declarations come from one
// loader. GLFW_INCLUDE_NONE prevents GLFW from including a platform GL header.
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdexcept>

Window::Window(const int width, const int height, const char* const title)
{
    if (glfwInit() != GLFW_TRUE)
    {
        throw std::runtime_error("GLFW could not be initialized");
    }
    glfwInitialized_ = true;

    // A fixed 3.3 core context is broadly supported and prevents accidental use
    // of removed, legacy OpenGL functions. Forward compatibility is required by
    // macOS and harmless on the other desktop platforms.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    handle_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (handle_ == nullptr)
    {
        // A constructor that throws never reaches the destructor, so clean up the
        // already-acquired GLFW global resource before reporting the error.
        glfwTerminate();
        glfwInitialized_ = false;
        throw std::runtime_error("the GLFW window could not be created");
    }

    glfwMakeContextCurrent(handle_);

    // OpenGL functions are obtained from the active context. Loading before making
    // the context current would leave function pointers unavailable on many drivers.
    if (gladLoadGL(glfwGetProcAddress) == 0)
    {
        glfwDestroyWindow(handle_);
        handle_ = nullptr;
        glfwTerminate();
        glfwInitialized_ = false;
        throw std::runtime_error("OpenGL 3.3 functions could not be loaded");
    }

    // V-sync avoids an unbounded empty-loop frame rate during this early phase.
    glfwSwapInterval(1);

    // Framebuffer dimensions can differ from logical window dimensions on high-DPI
    // displays. Tracking the framebuffer keeps both the viewport and projection
    // aspect ratio correct for the pixels OpenGL actually renders.
    glfwSetWindowUserPointer(handle_, this);
    glfwGetFramebufferSize(handle_, &framebufferWidth_, &framebufferHeight_);
    glViewport(0, 0, framebufferWidth_, framebufferHeight_);
    glfwSetFramebufferSizeCallback(
        handle_,
        [](GLFWwindow* window, const int width, const int height)
        {
            auto* const owner = static_cast<Window*>(glfwGetWindowUserPointer(window));
            if (owner != nullptr)
            {
                owner->framebufferWidth_ = width;
                owner->framebufferHeight_ = height;
            }

            // OpenGL does not update its viewport automatically when GLFW reports a
            // resize, so the callback must keep the drawable area synchronized.
            glViewport(0, 0, width, height);
        });

    // A callback handles the key as an event and keeps input policy close to the
    // owned native window. No global Game pointer or input system is needed yet.
    glfwSetKeyCallback(
        handle_,
        [](GLFWwindow* window, const int key, int, const int action, int)
        {
            if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
            {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
        });
}

Window::~Window()
{
    // Destruction is deliberately the reverse of acquisition: first release the
    // window/context, then shut down GLFW. The guards also make cleanup robust if
    // this class is changed to support more initialization steps later.
    if (handle_ != nullptr)
    {
        glfwDestroyWindow(handle_);
        handle_ = nullptr;
    }

    if (glfwInitialized_)
    {
        glfwTerminate();
        glfwInitialized_ = false;
    }
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(handle_) == GLFW_TRUE;
}

float Window::aspectRatio() const
{
    // A minimized window can report a zero-sized framebuffer. Returning a neutral
    // aspect ratio avoids division by zero until the window is restored.
    if (framebufferWidth_ <= 0 || framebufferHeight_ <= 0)
    {
        return 1.0F;
    }

    return static_cast<float>(framebufferWidth_) /
           static_cast<float>(framebufferHeight_);
}

int Window::framebufferWidth() const
{
    return framebufferWidth_;
}

int Window::framebufferHeight() const
{
    return framebufferHeight_;
}

void Window::setTitle(const std::string& title)
{
    // GLFW copies the supplied text, so the caller can safely use a temporary
    // formatted string without extending its lifetime beyond this call.
    glfwSetWindowTitle(handle_, title.c_str());
}

void Window::swapBuffers()
{
    glfwSwapBuffers(handle_);
}

void Window::pollEvents()
{
    glfwPollEvents();
}

