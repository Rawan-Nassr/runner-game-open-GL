#pragma once

#include <glm/vec3.hpp>

class Player final
{
public:
    void update(float deltaTime);

    [[nodiscard]] float getSpeed() const;
    [[nodiscard]] float getDistance() const;
    [[nodiscard]] float getElapsedTime() const;
    [[nodiscard]] glm::vec3 getPosition() const;

private:
    float elapsedTime_ = 0.0F;
    float currentSpeed_ = 0.0F;
    float distanceZ_ = 0.0F;
};

