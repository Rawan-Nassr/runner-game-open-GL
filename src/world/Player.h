#pragma once

#include "systems/Collision.h"

#include <glm/vec3.hpp>

enum class PlayerState
{
    Running,
    Jumping,
    Sliding
};

class Player final
{
public:
    Player();

    void reset();
    void update(float deltaTime);
    void moveLeft();
    void moveRight();
    void jump();
    void slide();
    void collectCoin();

    [[nodiscard]] float getSpeed() const;
    [[nodiscard]] float getDistance() const;
    [[nodiscard]] float getElapsedTime() const;
    [[nodiscard]] glm::vec3 getPosition() const;
    [[nodiscard]] int getCurrentLane() const;
    [[nodiscard]] float getLateralX() const;
    [[nodiscard]] float getLaneChangeDirection() const;
    [[nodiscard]] float getEyeHeight() const;
    [[nodiscard]] float getBodyHeight() const;
    [[nodiscard]] float getBodyBottom() const;
    [[nodiscard]] Bounds getBounds() const;
    [[nodiscard]] PlayerState getState() const;
    [[nodiscard]] int getCoinCount() const;

private:
    void beginLaneChange(int newTargetLane);

    float elapsedTime_ = 0.0F;
    float currentSpeed_ = 0.0F;
    float distanceZ_ = 0.0F;
    float verticalOffset_ = 0.0F;
    float verticalVelocity_ = 0.0F;
    float slideTimer_ = 0.0F;
    PlayerState state_ = PlayerState::Running;
    int coinCount_ = 0;

    int currentLane_ = 1;
    int targetLane_ = 1;
    float lateralX_ = 0.0F;
    float laneChangeStartX_ = 0.0F;
    float laneChangeElapsed_ = 0.0F;
    bool laneChangeInProgress_ = false;
};

