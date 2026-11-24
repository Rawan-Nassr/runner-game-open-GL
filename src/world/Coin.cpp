#include "world/Coin.h"

#include "core/Config.h"
#include "graphics/MeshFactory.h"

#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

Coin::Coin(const glm::vec3& position)
    : position_(position),
      mesh_(MeshFactory::createCylinder(
          16,
          Config::coinRadius,
          0.12F,
          glm::vec3(1.0F, 0.76F, 0.08F)))
{
}

void Coin::update(const float deltaTime)
{
    if (!collected_)
    {
        elapsedTime_ += deltaTime;
    }
}

void Coin::draw(Shader& shader) const
{
    if (collected_)
    {
        return;
    }

    // Rotation makes the thin disc readable from changing angles. Elapsed time,
    // rather than frame count, keeps the spin speed independent of frame rate.
    glm::mat4 model(1.0F);
    model = glm::translate(model, position_);
    model = glm::rotate(
        model,
        glm::radians(elapsedTime_ * 180.0F),
        glm::vec3(0.0F, 1.0F, 0.0F));
    shader.setMat4("model", model);
    mesh_.draw();
}

void Coin::collect()
{
    collected_ = true;
}

bool Coin::isCollected() const
{
    return collected_;
}

float Coin::getZ() const
{
    return position_.z;
}

const glm::vec3& Coin::getPosition() const
{
    return position_;
}

Bounds Coin::getBounds() const
{
    // A compact box is forgiving enough for collection while remaining much smaller
    // than a lane. Equal X/Z extents also cover the disc throughout its rotation.
    constexpr float horizontalHalfExtent = 0.25F;
    const glm::vec3 halfSize(
        horizontalHalfExtent,
        Config::coinRadius,
        horizontalHalfExtent);
    return Bounds{position_ - halfSize, position_ + halfSize};
}

