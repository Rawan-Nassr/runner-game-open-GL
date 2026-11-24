#include "world/Player.h"

#include "core/Config.h"

#include <cmath>

void Player::update(const float deltaTime)
{
    elapsedTime_ += deltaTime;

    currentSpeed_ =
        Config::speedA * elapsedTime_ *
        (1.0F + std::sin(Config::speedB * elapsedTime_));

    // The analytical distance for this speed is:
    // z(t) = a * (t^2/2 + sin(b*t)/b^2 - t*cos(b*t)/b)
    // This formula is the exact integral of the speed over time. The numerical
    // update below is simpler and continues to work if the speed formula changes.
    // distanceZ_ stays positive; getPosition() converts it to the running -Z axis.
    distanceZ_ += currentSpeed_ * deltaTime;
}

float Player::getSpeed() const
{
    return currentSpeed_;
}

float Player::getDistance() const
{
    return distanceZ_;
}

float Player::getElapsedTime() const
{
    return elapsedTime_;
}

glm::vec3 Player::getPosition() const
{
    return glm::vec3(Config::laneCenterX(1), 0.0F, -distanceZ_);
}

