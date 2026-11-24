#pragma once

#include <glm/vec3.hpp>

class Player final
{
public:
    Player();

    void update(float deltaTime);
    void moveLeft();
    void moveRight();

    [[nodiscard]] float getSpeed() const;
    [[nodiscard]] float getDistance() const;
    [[nodiscard]] float getElapsedTime() const;
    [[nodiscard]] glm::vec3 getPosition() const;
    [[nodiscard]] int getCurrentLane() const;
    [[nodiscard]] float getLateralX() const;
    [[nodiscard]] float getLaneChangeDirection() const;

private:
    void beginLaneChange(int newTargetLane);

    float elapsedTime_ = 0.0F;
    float currentSpeed_ = 0.0F;
    float distanceZ_ = 0.0F;

    int currentLane_ = 1;
    int targetLane_ = 1;
    float lateralX_ = 0.0F;
    float laneChangeStartX_ = 0.0F;
    float laneChangeElapsed_ = 0.0F;
    bool laneChangeInProgress_ = false;
};

