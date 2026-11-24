#pragma once

#include "graphics/Mesh.h"
#include "graphics/Shader.h"
#include "systems/Collision.h"

#include <glm/vec3.hpp>

class Coin final
{
public:
    explicit Coin(const glm::vec3& position);

    void update(float deltaTime);
    void draw(Shader& shader) const;
    void collect();

    [[nodiscard]] bool isCollected() const;
    [[nodiscard]] float getZ() const;
    [[nodiscard]] const glm::vec3& getPosition() const;
    [[nodiscard]] Bounds getBounds() const;

private:
    glm::vec3 position_;
    bool collected_ = false;
    float elapsedTime_ = 0.0F;
    Mesh mesh_;
};

