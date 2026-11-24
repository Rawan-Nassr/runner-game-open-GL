#include "core/Game.h"

#include "core/Config.h"

#include <glad/gl.h>
#include <glm/vec3.hpp>

#include <chrono>

Game::Game()
    : window_(Config::windowWidth, Config::windowHeight, Config::windowTitle),
      shader_("shaders/basic.vert", "shaders/basic.frag"),
      camera_(glm::vec3(
          Config::laneCenterX(1),
          Config::cameraEyeHeight,
          0.0F)),
      track_()
{
    // Depth testing keeps farther track geometry from overwriting nearer geometry.
    // It remains necessary even though the Phase 2 track is made from flat planes.
    glEnable(GL_DEPTH_TEST);
}

void Game::run()
{
    using Clock = std::chrono::steady_clock;

    // Frame timing remains ready for later movement, but Phase 2 deliberately keeps
    // the player and camera fixed.
    auto previousFrameTime = Clock::now();
    constexpr float playerZ = 0.0F;

    while (!window_.shouldClose())
    {
        const auto currentFrameTime = Clock::now();
        const std::chrono::duration<float> frameDuration =
            currentFrameTime - previousFrameTime;
        const float deltaTime = frameDuration.count();
        previousFrameTime = currentFrameTime;
        (void)deltaTime;

        // The light sky blue is a temporary background for the untextured Phase 2
        // track. No sky geometry or environment system is introduced yet.
        glClearColor(0.53F, 0.78F, 0.95F, 1.0F);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader_.use();
        shader_.setMat4("view", camera_.getViewMatrix());
        shader_.setMat4(
            "projection",
            camera_.getProjectionMatrix(window_.aspectRatio()));
        shader_.setVec3("lightDirection", glm::vec3(-0.5F, -1.0F, -0.3F));
        shader_.setFloat("ambientStrength", 0.35F);
        track_.draw(shader_, playerZ);

        window_.swapBuffers();
        window_.pollEvents();
    }
}

