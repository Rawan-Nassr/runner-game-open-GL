#include "world/Player.h"

#include "core/Config.h"

#include <algorithm>
#include <cmath>

namespace
{
float smoothstep01(const float value)
{
    const float clamped = std::clamp(value, 0.0F, 1.0F);
    return clamped * clamped * (3.0F - 2.0F * clamped);
}
} // namespace

Player::Player()
{
    reset();
}

void Player::reset()
{
    // Reset every piece of simulation state explicitly so a restarted run cannot
    // inherit a jump, slide, lane interpolation, score, or velocity from game over.
    elapsedTime_ = 0.0F;
    currentSpeed_ = 0.0F;
    distanceZ_ = 0.0F;
    verticalOffset_ = 0.0F;
    verticalVelocity_ = 0.0F;
    slideTimer_ = 0.0F;
    state_ = PlayerState::Running;
    coinCount_ = 0;

    currentLane_ = 1;
    targetLane_ = 1;
    lateralX_ = Config::laneCenterX(1);
    laneChangeStartX_ = lateralX_;
    laneChangeElapsed_ = 0.0F;
    laneChangeInProgress_ = false;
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

    if (state_ == PlayerState::Jumping)
    {
        // Semi-implicit Euler integration updates velocity before position. Gravity
        // therefore reduces upward speed, reverses it, and accelerates the fall.
        verticalVelocity_ -= Config::gravity * deltaTime;
        verticalOffset_ += verticalVelocity_ * deltaTime;

        if (verticalOffset_ <= 0.0F)
        {
            // Clamping removes small numerical overshoot below the road and gives
            // every new jump the same stable starting conditions.
            verticalOffset_ = 0.0F;
            verticalVelocity_ = 0.0F;
            state_ = PlayerState::Running;
        }
    }
    else if (state_ == PlayerState::Sliding)
    {
        slideTimer_ = std::max(0.0F, slideTimer_ - deltaTime);
        if (slideTimer_ <= 0.0F)
        {
            state_ = PlayerState::Running;
        }
    }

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

void Player::jump()
{
    // Restricting the transition to Running prevents double jumps and keeps the
    // three-state model mutually exclusive.
    if (state_ != PlayerState::Running)
    {
        return;
    }

    verticalVelocity_ = Config::jumpVelocity;
    state_ = PlayerState::Jumping;
}

void Player::slide()
{
    // Airborne and already-sliding requests are ignored. A slide always begins from
    // a stable grounded running state in Phase 5.
    if (state_ != PlayerState::Running)
    {
        return;
    }

    slideTimer_ = Config::slideDuration;
    state_ = PlayerState::Sliding;
}

void Player::collectCoin()
{
    ++coinCount_;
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

float Player::getEyeHeight() const
{
    if (state_ != PlayerState::Sliding)
    {
        // During a jump the camera rises by the same vertical offset as the body.
        return Config::cameraEyeHeight + verticalOffset_;
    }

    const float slideProgress = std::clamp(
        1.0F - slideTimer_ / Config::slideDuration,
        0.0F,
        1.0F);

    // The first 20 percent lowers the camera quickly, the middle holds it low, and
    // the final 50 percent eases back to standing height. Smoothstep gives both
    // transitions zero slope at their ends, avoiding a visible camera snap.
    if (slideProgress < 0.20F)
    {
        const float down = smoothstep01(slideProgress / 0.20F);
        return Config::cameraEyeHeight +
               (Config::slideEyeHeight - Config::cameraEyeHeight) * down;
    }
    if (slideProgress > 0.50F)
    {
        const float up = smoothstep01((slideProgress - 0.50F) / 0.50F);
        return Config::slideEyeHeight +
               (Config::cameraEyeHeight - Config::slideEyeHeight) * up;
    }
    return Config::slideEyeHeight;
}

float Player::getBodyHeight() const
{
    return state_ == PlayerState::Sliding
               ? Config::slidingBodyHeight
               : Config::standingBodyHeight;
}

float Player::getBodyBottom() const
{
    return verticalOffset_;
}

Bounds Player::getBounds() const
{
    constexpr float halfWidth = 0.3F;
    constexpr float halfDepth = 0.3F;
    const glm::vec3 position = getPosition();
    const float bottom = getBodyBottom();

    return Bounds{
        glm::vec3(position.x - halfWidth, bottom, position.z - halfDepth),
        glm::vec3(
            position.x + halfWidth,
            bottom + getBodyHeight(),
            position.z + halfDepth)};
}

PlayerState Player::getState() const
{
    return state_;
}

int Player::getCoinCount() const
{
    return coinCount_;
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

