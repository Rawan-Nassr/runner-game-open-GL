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

    // This direction formula uses -Z as the zero-offset forward direction. Both
    // offsets remain zero, so the camera looks straight down the track.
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
    rollDegrees_ = 0.0F;
}

void Camera::setPosition(const glm::vec3& position)
{
    position_ = position;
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

