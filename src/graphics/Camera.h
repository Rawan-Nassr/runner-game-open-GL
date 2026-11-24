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
    void updateRoll(float targetRollDegrees, float deltaTime);

private:
    glm::vec3 position_;

    // These offsets remain zero in Phase 2. Keeping them in the camera establishes
    // the orientation representation needed by a later mouse-look phase without
    // adding input behavior now.
    float yawOffset_ = 0.0F;
    float pitchOffset_ = 0.0F;
    float rollDegrees_ = 0.0F;
};

