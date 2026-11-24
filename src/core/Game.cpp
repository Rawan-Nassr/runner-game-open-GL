#include "core/Game.h"

#include "core/Config.h"
#include "graphics/MeshFactory.h"

#include <glad/gl.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <chrono>

Game::Game()
    : window_(Config::windowWidth, Config::windowHeight, Config::windowTitle),
      shader_("shaders/basic.vert", "shaders/basic.frag"),
      cube_(MeshFactory::createCube())
{
    // Depth testing keeps fragments from hidden cube faces from overwriting closer
    // fragments. A 3D mesh would otherwise appear in the order triangles are drawn.
    glEnable(GL_DEPTH_TEST);

    // Phase 1 uses the configured dimensions directly. A later phase can introduce
    // resize handling when the project needs a responsive viewport.
    glViewport(0, 0, Config::windowWidth, Config::windowHeight);
}

void Game::run()
{
    using Clock = std::chrono::steady_clock;

    // steady_clock cannot jump when the operating-system clock is corrected, so it
    // provides stable frame durations for frame-rate-independent rotation.
    auto previousFrameTime = Clock::now();
    float rotationAngle = 0.0F;

    // The view places a temporary camera above and in front of the origin. The
    // projection gives the scene normal perspective with a 45-degree field of view.
    const glm::mat4 view = glm::lookAt(
        glm::vec3(2.5F, 2.0F, 4.0F),
        glm::vec3(0.0F, 0.0F, 0.0F),
        glm::vec3(0.0F, 1.0F, 0.0F));
    const glm::mat4 projection = glm::perspective(
        glm::radians(45.0F),
        static_cast<float>(Config::windowWidth) /
            static_cast<float>(Config::windowHeight),
        0.1F,
        100.0F);

    while (!window_.shouldClose())
    {
        const auto currentFrameTime = Clock::now();
        const std::chrono::duration<float> frameDuration =
            currentFrameTime - previousFrameTime;
        const float deltaTime = frameDuration.count();
        previousFrameTime = currentFrameTime;

        rotationAngle += glm::radians(45.0F) * deltaTime;
        const glm::mat4 model = glm::rotate(
            glm::mat4(1.0F),
            rotationAngle,
            glm::normalize(glm::vec3(0.4F, 1.0F, 0.2F)));

        // Both buffers must be cleared each frame. The color clear resets the
        // background, while the depth clear removes visibility data from the prior
        // frame before drawing the cube at its new rotation.
        glClearColor(0.025F, 0.055F, 0.12F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader_.use();
        shader_.setMat4("model", model);
        shader_.setMat4("view", view);
        shader_.setMat4("projection", projection);
        shader_.setVec3("lightDirection", glm::vec3(-0.5F, -1.0F, -0.3F));
        shader_.setFloat("ambientStrength", 0.25F);
        cube_.draw();

        window_.swapBuffers();
        window_.pollEvents();
    }
}

