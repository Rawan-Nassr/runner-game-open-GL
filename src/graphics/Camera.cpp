#include "graphics/Camera.h"

#include "core/Config.h"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

Camera::Camera(const glm::vec3& position)
    : position_(position)
{
}

glm::mat4 Camera::getViewMatrix() const
{
    const float yaw = glm::radians(yawOffset_);
    const float pitch = glm::radians(pitchOffset_);

    // This direction formula uses -Z as the zero-offset forward direction. Both
    // offsets are zero in Phase 2, so the camera looks straight down the track.
    const glm::vec3 forward(
        glm::sin(yaw) * glm::cos(pitch),
        glm::sin(pitch),
        -glm::cos(yaw) * glm::cos(pitch));

    return glm::lookAt(
        position_,
        position_ + forward,
        glm::vec3(0.0F, 1.0F, 0.0F));
}

glm::mat4 Camera::getProjectionMatrix(const float aspectRatio) const
{
    return glm::perspective(
        glm::radians(Config::fovDegrees),
        aspectRatio,
        Config::nearPlane,
        Config::farPlane);
}

void Camera::setPosition(const glm::vec3& position)
{
    position_ = position;
}

