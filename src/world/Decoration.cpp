#include "world/Decoration.h"

#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

Decoration::Decoration(
    std::shared_ptr<Model> model,
    const glm::vec3& position,
    const glm::vec3& rotationDegrees,
    const glm::vec3& scale,
    const glm::vec3& color,
    const bool rotates)
    : model_(std::move(model)),
      position_(position),
      rotationDegrees_(rotationDegrees),
      scale_(scale),
      color_(color),
      rotates_(rotates)
{
}

Decoration::Decoration(
    std::shared_ptr<Mesh> mesh,
    const glm::vec3& position,
    const glm::vec3& rotationDegrees,
    const glm::vec3& scale,
    const glm::vec3& color,
    const bool rotates)
    : mesh_(std::move(mesh)),
      position_(position),
      rotationDegrees_(rotationDegrees),
      scale_(scale),
      color_(color),
      rotates_(rotates)
{
}

void Decoration::update(const float deltaTime)
{
    if (rotates_)
    {
        rotationDegrees_.y += 18.0F * deltaTime;
    }
}

void Decoration::draw(Shader& shader) const
{
    glm::mat4 transform(1.0F);
    transform = glm::translate(transform, position_);
    transform = glm::rotate(
        transform,
        glm::radians(rotationDegrees_.x),
        glm::vec3(1.0F, 0.0F, 0.0F));
    transform = glm::rotate(
        transform,
        glm::radians(rotationDegrees_.y),
        glm::vec3(0.0F, 1.0F, 0.0F));
    transform = glm::rotate(
        transform,
        glm::radians(rotationDegrees_.z),
        glm::vec3(0.0F, 0.0F, 1.0F));
    transform = glm::scale(transform, scale_);

    shader.setMat4("model", transform);
    shader.setVec3("tintColor", color_);
    if (model_ != nullptr)
    {
        model_->draw(shader);
    }
    else if (mesh_ != nullptr)
    {
        shader.setBool("useTexture", false);
        mesh_->draw();
    }

    // Restore shared shader defaults so later procedural gameplay meshes retain
    // their vertex colors even after a textured or tinted decoration.
    shader.setBool("useTexture", false);
    shader.setVec3("tintColor", glm::vec3(1.0F));
}

float Decoration::getZ() const
{
    return position_.z;
}

