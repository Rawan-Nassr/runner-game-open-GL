#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

class Camera final
{
public:
    explicit Camera(const glm::vec3& position);

    [[nodiscard]] glm::mat4 getViewMatrix() const;
    [[nodiscard]] glm::mat4 getProjectionMatrix(float aspectRatio) const;

    void reset(const glm::vec3& position);
    void setPosition(const glm::vec3& position);
    void updateLook(float mouseDeltaX, float mouseDeltaY, float deltaTime);
    void updateRoll(float targetRollDegrees, float deltaTime);

private:
    glm::vec3 position_;

    float yawOffset_ = 0.0F;
    float pitchOffset_ = 0.0F;
    float targetYawOffset_ = 0.0F;
    float targetPitchOffset_ = 0.0F;
    float rollDegrees_ = 0.0F;
};

