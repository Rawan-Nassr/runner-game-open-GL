#include "world/Player.h"

#include "core/Config.h"

#include <algorithm>
#include <cmath>

Player::Player()
    : lateralX_(Config::laneCenterX(1)),
      laneChangeStartX_(lateralX_)
{
}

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

    if (laneChangeInProgress_)
    {
        laneChangeElapsed_ += deltaTime;
        const float linearProgress = std::clamp(
            laneChangeElapsed_ / Config::laneChangeDuration,
            0.0F,
            1.0F);

        // smoothstep maps 0..1 to 0..1 while flattening the beginning and end. The
        // lane change therefore accelerates and decelerates instead of moving at an
        // abruptly starting and stopping constant lateral speed.
        const float easedProgress =
            linearProgress * linearProgress * (3.0F - 2.0F * linearProgress);
        const float targetX = Config::laneCenterX(targetLane_);
        lateralX_ =
            laneChangeStartX_ +
            (targetX - laneChangeStartX_) * easedProgress;

        if (linearProgress >= 1.0F)
        {
            // Assigning the exact center avoids accumulated floating-point error at
            // the end of repeated lane changes.
            lateralX_ = targetX;
            currentLane_ = targetLane_;
            laneChangeInProgress_ = false;
        }
    }
}

void Player::moveLeft()
{
    beginLaneChange(std::max(0, targetLane_ - 1));
}

void Player::moveRight()
{
    beginLaneChange(std::min(Config::laneCount - 1, targetLane_ + 1));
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
    return glm::vec3(lateralX_, 0.0F, -distanceZ_);
}

int Player::getCurrentLane() const
{
    return currentLane_;
}

float Player::getLateralX() const
{
    return lateralX_;
}

float Player::getLaneChangeDirection() const
{
    if (!laneChangeInProgress_)
    {
        return 0.0F;
    }

    const float remainingMovement =
        Config::laneCenterX(targetLane_) - lateralX_;
    if (remainingMovement < 0.0F)
    {
        return -1.0F;
    }
    if (remainingMovement > 0.0F)
    {
        return 1.0F;
    }
    return 0.0F;
}

void Player::beginLaneChange(const int newTargetLane)
{
    if (newTargetLane == targetLane_)
    {
        return;
    }

    targetLane_ = newTargetLane;

    // A new command begins at the current interpolated position rather than the old
    // lane center. Reversing direction during a transition therefore remains
    // continuous and never teleports the player sideways.
    laneChangeStartX_ = lateralX_;
    laneChangeElapsed_ = 0.0F;
    laneChangeInProgress_ = true;
}

