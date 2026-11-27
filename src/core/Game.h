#pragma once

#include "core/Window.h"
#include "graphics/Camera.h"
#include "graphics/Shader.h"
#include "systems/AudioManager.h"
#include "systems/InputHandler.h"
#include "systems/SceneryManager.h"
#include "systems/SpawnManager.h"
#include "ui/UiRenderer.h"
#include "world/Player.h"
#include "world/Sky.h"
#include "world/Track.h"

enum class GameState
{
    Playing,
    GameOver
};

class Game final
{
public:
    Game();
    void run();

private:
    void handlePlayingInput();
    void updatePlaying(float deltaTime);
    [[nodiscard]] bool playerOverlapsObstacle() const;
    void enterGameOver();
    void restart();
    void updatePlayingTitle();
    void updateGameOverTitle();

    // Member order is important: the window creates the OpenGL context before GPU
    // objects are constructed, and it is destroyed after those objects release
    // their resources.
    Window window_;
    InputHandler input_;
    AudioManager audio_;
    Shader shader_;
    Sky sky_;
    UiRenderer uiRenderer_;
    Player player_;
    Camera camera_;
    Track track_;
    SpawnManager spawnManager_;
    SceneryManager sceneryManager_;
    GameState state_ = GameState::Playing;
};

