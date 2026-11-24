#include "world/Obstacle.h"

#include "core/Config.h"
#include "graphics/MeshFactory.h"

#include <glm/ext/matrix_transform.hpp>

namespace
{
constexpr float lowWidth = 1.6F;
constexpr float lowHeight = 0.6F;
constexpr float lowDepth = 0.5F;

constexpr float highWidth = 1.6F;
constexpr float highDepth = 0.5F;
constexpr float highBarBottom = 1.0F;
constexpr float highBarTop = 2.0F;
constexpr float highPostWidth = 0.14F;

constexpr float bigWidth = 1.8F;
constexpr float bigHeight = 3.0F;
constexpr float bigDepth = 6.0F;

glm::mat4 makeBoxModel(const glm::vec3& center, const glm::vec3& size)
{
    glm::mat4 model(1.0F);
    model = glm::translate(model, center);
    return glm::scale(model, size);
}

Bounds makeBounds(
    const float centerX,
    const float centerZ,
    const float width,
    const float minimumY,
    const float maximumY,
    const float depth)
{
    return Bounds{
        glm::vec3(centerX - width * 0.5F, minimumY, centerZ - depth * 0.5F),
        glm::vec3(centerX + width * 0.5F, maximumY, centerZ + depth * 0.5F)};
}
} // namespace

Obstacle::Obstacle(
    const ObstacleType type,
    const int laneIndex,
    const float zPosition,
    const Bounds bounds)
    : type_(type),
      laneIndex_(laneIndex),
      zPosition_(zPosition),
      bounds_(bounds)
{
}

ObstacleType Obstacle::getType() const
{
    return type_;
}

int Obstacle::getLaneIndex() const
{
    return laneIndex_;
}

float Obstacle::getZ() const
{
    return zPosition_;
}

const Bounds& Obstacle::getBounds() const
{
    return bounds_;
}

LowObstacle::LowObstacle(const int laneIndex, const float zPosition)
    : Obstacle(
          ObstacleType::Low,
          laneIndex,
          zPosition,
          makeBounds(
              Config::laneCenterX(laneIndex),
              zPosition,
              lowWidth,
              0.0F,
              lowHeight,
              lowDepth)),
      body_(MeshFactory::createBox(glm::vec3(0.95F, 0.78F, 0.12F)))
{
}

void LowObstacle::draw(Shader& shader) const
{
    const glm::vec3 center(
        Config::laneCenterX(laneIndex_),
        lowHeight * 0.5F,
        zPosition_);
    shader.setMat4(
        "model",
        makeBoxModel(center, glm::vec3(lowWidth, lowHeight, lowDepth)));
    body_.draw();
}

HighObstacle::HighObstacle(const int laneIndex, const float zPosition)
    : Obstacle(
          ObstacleType::High,
          laneIndex,
          zPosition,
          makeBounds(
              Config::laneCenterX(laneIndex),
              zPosition,
              highWidth,
              highBarBottom,
              highBarTop,
              highDepth)),
      bar_(MeshFactory::createBox(glm::vec3(0.95F, 0.40F, 0.08F))),
      post_(MeshFactory::createBox(glm::vec3(0.20F, 0.18F, 0.16F)))
{
}

void HighObstacle::draw(Shader& shader) const
{
    const float laneX = Config::laneCenterX(laneIndex_);
    const float barHeight = highBarTop - highBarBottom;
    shader.setMat4(
        "model",
        makeBoxModel(
            glm::vec3(laneX, highBarBottom + barHeight * 0.5F, zPosition_),
            glm::vec3(highWidth, barHeight, highDepth)));
    bar_.draw();

    // The posts make the gate readable but are intentionally excluded from the
    // collision bounds. Only the overhead bar tests whether the player slid low
    // enough to pass through the center opening.
    const float postOffset = highWidth * 0.5F - highPostWidth * 0.5F;
    constexpr float sides[] = {-1.0F, 1.0F};
    for (const float side : sides)
    {
        shader.setMat4(
            "model",
            makeBoxModel(
                glm::vec3(laneX + side * postOffset, 1.0F, zPosition_),
                glm::vec3(highPostWidth, 2.0F, highDepth)));
        post_.draw();
    }
}

BigObstacle::BigObstacle(const int laneIndex, const float zPosition)
    : Obstacle(
          ObstacleType::Big,
          laneIndex,
          zPosition,
          makeBounds(
              Config::laneCenterX(laneIndex),
              zPosition,
              bigWidth,
              0.0F,
              bigHeight,
              bigDepth)),
      body_(MeshFactory::createBox(glm::vec3(0.28F, 0.40F, 0.52F)))
{
}

void BigObstacle::draw(Shader& shader) const
{
    const glm::vec3 center(
        Config::laneCenterX(laneIndex_),
        bigHeight * 0.5F,
        zPosition_);
    shader.setMat4(
        "model",
        makeBoxModel(center, glm::vec3(bigWidth, bigHeight, bigDepth)));
    body_.draw();
}

