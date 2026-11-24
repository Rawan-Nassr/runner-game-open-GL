#include "core/Game.h"

#include "core/Config.h"

#include <glad/gl.h>
#include <glm/vec3.hpp>

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>

Game::Game()
    : window_(Config::windowWidth, Config::windowHeight, Config::windowTitle),
      shader_("shaders/basic.vert", "shaders/basic.frag"),
      player_(),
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

    // A steady clock measures simulation time without being affected by wall-clock
    // corrections. The title timer is separate so text changes are not sent to the
    // operating system every rendered frame.
    auto previousFrameTime = Clock::now();
    float titleUpdateTimer = 0.25F;

    while (!window_.shouldClose())
    {
        const auto currentFrameTime = Clock::now();
        const std::chrono::duration<float> frameDuration =
            currentFrameTime - previousFrameTime;
        // Limiting a single step prevents a pause, breakpoint, or lag spike from
        // integrating one very large distance jump when rendering resumes.
        const float deltaTime = std::min(frameDuration.count(), 0.05F);
        previousFrameTime = currentFrameTime;

        player_.update(deltaTime);
        camera_.setPosition(
            player_.getPosition() +
            glm::vec3(0.0F, Config::cameraEyeHeight, 0.0F));

        titleUpdateTimer += deltaTime;
        if (titleUpdateTimer >= 0.25F)
        {
            // Four updates per second keep the values readable while avoiding the
            // unnecessary platform work of changing the title every frame.
            std::ostringstream title;
            title << std::fixed << std::setprecision(2)
                  << Config::windowTitle
                  << " | Time: " << player_.getElapsedTime() << " s"
                  << " | Speed: " << player_.getSpeed()
                  << " | Distance: " << player_.getDistance();
            window_.setTitle(title.str());
            titleUpdateTimer = 0.0F;
        }

        // The light sky blue is a temporary background for the untextured Phase 3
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
        track_.draw(shader_, player_.getDistance());

        window_.swapBuffers();
        window_.pollEvents();
    }
}

