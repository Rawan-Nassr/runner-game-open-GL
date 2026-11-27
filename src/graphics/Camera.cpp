#include "graphics/Camera.h"

#include "core/Config.h"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include <algorithm>
#include <cmath>

Camera::Camera(const glm::vec3& position)
    : position_(position)
{
}

glm::mat4 Camera::getViewMatrix() const
{
    const float yaw = glm::radians(yawOffset_);
    const float pitch = glm::radians(pitchOffset_);

    // This direction formula uses -Z as the zero-offset forward direction. Yaw
    // turns left and right, while pitch raises or lowers the viewing direction.
    const glm::vec3 forward(
        glm::sin(yaw) * glm::cos(pitch),
        glm::sin(pitch),
        -glm::cos(yaw) * glm::cos(pitch));

    const glm::vec3 worldUp(0.0F, 1.0F, 0.0F);
    const glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
    const glm::vec3 baseUp = glm::normalize(glm::cross(right, forward));

    // Rotating the up vector around the forward axis produces camera roll without
    // changing where the camera looks. The dot term of Rodrigues' formula is zero
    // because baseUp is perpendicular to forward.
    const float roll = glm::radians(rollDegrees_);
    const glm::vec3 rolledUp =
        baseUp * glm::cos(roll) +
        glm::cross(forward, baseUp) * glm::sin(roll);

    return glm::lookAt(position_, position_ + forward, rolledUp);
}

glm::mat4 Camera::getProjectionMatrix(const float aspectRatio) const
{
    return glm::perspective(
        glm::radians(Config::fovDegrees),
        aspectRatio,
        Config::nearPlane,
        Config::farPlane);
}

void Camera::reset(const glm::vec3& position)
{
    // A fresh run starts with the same neutral first-person view even if the
    // collision happened during a rolled lane-change camera animation.
    position_ = position;
    yawOffset_ = 0.0F;
    pitchOffset_ = 0.0F;
    targetYawOffset_ = 0.0F;
    targetPitchOffset_ = 0.0F;
    rollDegrees_ = 0.0F;
}

void Camera::setPosition(const glm::vec3& position)
{
    position_ = position;
}

void Camera::updateLook(
    const float mouseDeltaX,
    const float mouseDeltaY,
    const float deltaTime)
{
    targetYawOffset_ += mouseDeltaX * Config::mouseSensitivity;
    targetPitchOffset_ -= mouseDeltaY * Config::mouseSensitivity;
    targetYawOffset_ = std::clamp(
        targetYawOffset_,
        -Config::maxYawDegrees,
        Config::maxYawDegrees);
    targetPitchOffset_ = std::clamp(
        targetPitchOffset_,
        -Config::maxPitchDegrees,
        Config::maxPitchDegrees);

    const bool mouseIsStill =
        std::abs(mouseDeltaX) < 0.001F && std::abs(mouseDeltaY) < 0.001F;
    if (Config::mouseReturnToCenter && mouseIsStill)
    {
        // Exponential return gives the same gradual recentering at different frame
        // rates and never changes the player's lane or collision position.
        const float returnBlend =
            1.0F - std::exp(-Config::mouseReturnSpeed * deltaTime);
        targetYawOffset_ += (0.0F - targetYawOffset_) * returnBlend;
        targetPitchOffset_ += (0.0F - targetPitchOffset_) * returnBlend;
    }

    // The current view follows the target with exponential smoothing. Large and
    // small frame steps therefore produce a similar response without visible jitter.
    const float smoothingBlend =
        1.0F - std::exp(-Config::mouseSmoothing * deltaTime);
    yawOffset_ += (targetYawOffset_ - yawOffset_) * smoothingBlend;
    pitchOffset_ += (targetPitchOffset_ - pitchOffset_) * smoothingBlend;
    yawOffset_ = std::clamp(
        yawOffset_,
        -Config::maxYawDegrees,
        Config::maxYawDegrees);
    pitchOffset_ = std::clamp(
        pitchOffset_,
        -Config::maxPitchDegrees,
        Config::maxPitchDegrees);
}

void Camera::updateRoll(const float targetRollDegrees, const float deltaTime)
{
    // The blend is smoothstep-eased so reversals and the return to zero do not snap.
    // A short response time lets the subtle roll remain visible during a 0.18-second
    // lane change without adding a separate camera animation system.
    const float linearBlend = std::clamp(deltaTime / 0.04F, 0.0F, 1.0F);
    const float easedBlend =
        linearBlend * linearBlend * (3.0F - 2.0F * linearBlend);
    rollDegrees_ += (targetRollDegrees - rollDegrees_) * easedBlend;

    if (std::abs(rollDegrees_) < 0.001F && targetRollDegrees == 0.0F)
    {
        rollDegrees_ = 0.0F;
    }
}

