#include "core/Game.h"

#include "core/Config.h"
#include "systems/Collision.h"

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/vec3.hpp>

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace
{
const char* laneName(const int lane)
{
    switch (lane)
    {
    case 0:
        return "left";
    case 2:
        return "right";
    default:
        return "middle";
    }
}

const char* playerStateName(const PlayerState state)
{
    switch (state)
    {
    case PlayerState::Jumping:
        return "Jumping";
    case PlayerState::Sliding:
        return "Sliding";
    default:
        return "Running";
    }
}
} // namespace

Game::Game()
    : window_(Config::windowWidth, Config::windowHeight, Config::windowTitle),
      input_(window_),
      audio_(),
      shader_("shaders/basic.vert", "shaders/basic.frag"),
      sky_(),
      uiRenderer_(),
      player_(),
      camera_(glm::vec3(
          Config::laneCenterX(1),
          Config::cameraEyeHeight,
          0.0F)),
      track_(),
      spawnManager_(),
      sceneryManager_()
{
    // Depth testing keeps farther track geometry from overwriting nearer geometry.
    // It remains necessary even though the track is made from flat planes.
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
        // Polling first gives InputHandler the newest GLFW state. Taking exactly one
        // snapshot after the poll makes pressed edges consistent for this frame.
        window_.pollEvents();
        input_.update();
        if (window_.shouldClose())
        {
            break;
        }

        const auto currentFrameTime = Clock::now();
        const std::chrono::duration<float> frameDuration =
            currentFrameTime - previousFrameTime;
        // Limiting a single step prevents a pause, breakpoint, or lag spike from
        // integrating one very large distance jump when rendering resumes.
        const float deltaTime = std::min(frameDuration.count(), 0.05F);
        previousFrameTime = currentFrameTime;

        // Muting is available in both states and does not alter playback position,
        // player movement, collision state, or any other gameplay value.
        if (input_.wasKeyPressed(GLFW_KEY_M))
        {
            audio_.toggleMute();
        }

        if (state_ == GameState::Playing)
        {
            handlePlayingInput();
            updatePlaying(deltaTime);

            // enterGameOver updates the title immediately. Normal status text is
            // updated only while play continues, so it cannot overwrite that message.
            if (state_ == GameState::Playing)
            {
                titleUpdateTimer += deltaTime;
                if (titleUpdateTimer >= 0.25F)
                {
                    updatePlayingTitle();
                    titleUpdateTimer = 0.0F;
                }
            }
        }
        else if (input_.wasKeyPressed(GLFW_KEY_R))
        {
            restart();
            updatePlayingTitle();
            titleUpdateTimer = 0.0F;
        }

        // GameOver owns its title on every frame. Keeping this outside the timed
        // Playing-title branch prevents any delayed status update from replacing
        // the restart prompt after a collision.
        if (state_ == GameState::GameOver)
        {
            updateGameOverTitle();
        }

        // State changes affect updates, not rendering. A game-over frame therefore
        // continues drawing the exact player, camera, obstacles, coins, and scenery
        // that were visible at the collision moment.
        const glm::vec3 playerPosition = player_.getPosition();

        // The full-screen sky supplies every color pixel, so only the depth buffer
        // needs clearing before it is drawn with depth writes disabled.
        glClear(GL_DEPTH_BUFFER_BIT);
        sky_.draw();

        shader_.use();
        shader_.setBool("useTexture", false);
        shader_.setVec3("tintColor", glm::vec3(1.0F));
        shader_.setVec3("cameraPosition", glm::vec3(
            playerPosition.x,
            player_.getEyeHeight(),
            playerPosition.z));
        shader_.setVec3("fogColor", glm::vec3(0.94F, 0.72F, 0.68F));
        shader_.setFloat("fogStart", Config::fogStart);
        shader_.setFloat("fogEnd", Config::fogEnd);
        shader_.setMat4("view", camera_.getViewMatrix());
        shader_.setMat4(
            "projection",
            camera_.getProjectionMatrix(window_.aspectRatio()));
        shader_.setVec3("lightDirection", glm::vec3(-0.5F, -1.0F, -0.3F));
        shader_.setFloat("ambientStrength", 0.35F);
        track_.draw(shader_, player_.getDistance());
        spawnManager_.draw(shader_);
        sceneryManager_.draw(shader_);

        if (state_ == GameState::GameOver)
        {
            uiRenderer_.drawGameOver(
                player_.getCoinCount(),
                window_.framebufferWidth(),
                window_.framebufferHeight());
        }
        else
        {
            uiRenderer_.drawPlaying(
                player_.getCoinCount(),
                window_.framebufferWidth(),
                window_.framebufferHeight());
        }

        window_.swapBuffers();
    }
}

void Game::handlePlayingInput()
{
    const bool moveLeftPressed =
        input_.wasKeyPressed(GLFW_KEY_A) ||
        input_.wasKeyPressed(GLFW_KEY_LEFT);
    const bool moveRightPressed =
        input_.wasKeyPressed(GLFW_KEY_D) ||
        input_.wasKeyPressed(GLFW_KEY_RIGHT);

    // Opposite keys pressed on the same frame cancel each other instead of
    // making input order choose a surprising direction.
    if (moveLeftPressed && !moveRightPressed)
    {
        player_.moveLeft();
    }
    else if (moveRightPressed && !moveLeftPressed)
    {
        player_.moveRight();
    }

    const bool jumpPressed =
        input_.wasKeyPressed(GLFW_KEY_W) ||
        input_.wasKeyPressed(GLFW_KEY_UP);
    const bool slidePressed =
        input_.wasKeyPressed(GLFW_KEY_S) ||
        input_.wasKeyPressed(GLFW_KEY_DOWN) ||
        input_.wasKeyPressed(GLFW_KEY_LEFT_CONTROL);

    // If both actions arrive on one frame, jump is processed first and the slide
    // request is then rejected by the non-Running state. This keeps the result
    // deterministic without adding a separate combined action.
    if (jumpPressed)
    {
        player_.jump();
    }
    if (slidePressed)
    {
        player_.slide();
    }
}

void Game::updatePlaying(const float deltaTime)
{
    player_.update(deltaTime);
    audio_.setSpeedFactor(player_.getSpeed());
    audio_.update(deltaTime);

    const glm::vec3 playerPosition = player_.getPosition();
    camera_.setPosition(glm::vec3(
        playerPosition.x,
        player_.getEyeHeight(),
        playerPosition.z));
    camera_.updateRoll(
        player_.getLaneChangeDirection() * 2.0F,
        deltaTime);
    camera_.updateLook(
        input_.getMouseDeltaX(),
        input_.getMouseDeltaY(),
        deltaTime);

    spawnManager_.update(playerPosition.z, deltaTime);
    sceneryManager_.update(playerPosition.z, deltaTime);

    // Collision is checked only after all Playing-state movement and spawning for
    // this frame. The obstacle objects remain responsible for their exact bounds,
    // including the High obstacle's bar-only collision range.
    if (playerOverlapsObstacle())
    {
        enterGameOver();
        return;
    }

    // Coin collection remains part of active play. It is skipped after a collision
    // and throughout GameOver, so the frozen score cannot change behind the message.
    const Bounds playerBounds = player_.getBounds();
    for (const std::unique_ptr<Coin>& coin : spawnManager_.getCoins())
    {
        if (!coin->isCollected() &&
            Collision::aabbOverlap(playerBounds, coin->getBounds()))
        {
            coin->collect();
            player_.collectCoin();
        }
    }
}

bool Game::playerOverlapsObstacle() const
{
    const Bounds playerBounds = player_.getBounds();
    for (const std::unique_ptr<Obstacle>& obstacle :
         spawnManager_.getObstacles())
    {
        if (Collision::aabbOverlap(playerBounds, obstacle->getBounds()))
        {
            return true;
        }
    }
    return false;
}

void Game::enterGameOver()
{
    // This method is reachable only from Playing and changes the state immediately.
    // That makes the console line a one-time transition effect rather than output
    // that repeats on every frozen frame.
    state_ = GameState::GameOver;
    audio_.pause();

    std::ostringstream consoleMessage;
    consoleMessage << std::fixed << std::setprecision(2)
                   << "Game Over. Coins collected: " << player_.getCoinCount()
                   << " | Distance: " << player_.getDistance()
                   << " | Time: " << player_.getElapsedTime();

    // std::endl flushes immediately, so the one transition message is visible even
    // if the window is closed before the standard output buffer fills.
    std::cout << consoleMessage.str() << std::endl;
}

void Game::restart()
{
    // Resetting the existing owners preserves loaded shaders, meshes, and model
    // assets while their per-run state and unique_ptr collections are cleared.
    player_.reset();
    spawnManager_.reset();
    sceneryManager_.reset();
    input_.resetMouseTracking();
    camera_.reset(glm::vec3(
        Config::laneCenterX(1),
        Config::cameraEyeHeight,
        0.0F));
    audio_.restart();
    state_ = GameState::Playing;
}

void Game::updatePlayingTitle()
{
    // Four updates per second keep the values readable while avoiding unnecessary
    // platform work from changing the window title on every rendered frame.
    std::ostringstream title;
    title << std::fixed << std::setprecision(2)
          << Config::windowTitle
          << " | Time: " << player_.getElapsedTime() << " s"
          << " | Speed: " << player_.getSpeed()
          << " | Distance: " << player_.getDistance()
          << " | Lane: " << laneName(player_.getCurrentLane())
          << " | State: " << playerStateName(player_.getState())
          << " | Coins: " << player_.getCoinCount();
    window_.setTitle(title.str());
}

void Game::updateGameOverTitle()
{
    std::ostringstream title;
    title << "GAME OVER - Coins: " << player_.getCoinCount()
          << " - Press R to restart or ESC to quit";
    window_.setTitle(title.str());
}

