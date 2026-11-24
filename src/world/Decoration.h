#pragma once

#include "graphics/Mesh.h"
#include "graphics/ModelLoader.h"
#include "graphics/Shader.h"

#include <glm/vec3.hpp>

#include <memory>

class Decoration final
{
public:
    Decoration(
        std::shared_ptr<Model> model,
        const glm::vec3& position,
        const glm::vec3& rotationDegrees,
        const glm::vec3& scale,
        const glm::vec3& color,
        bool rotates);
    Decoration(
        std::shared_ptr<Mesh> mesh,
        const glm::vec3& position,
        const glm::vec3& rotationDegrees,
        const glm::vec3& scale,
        const glm::vec3& color,
        bool rotates);

    void update(float deltaTime);
    void draw(Shader& shader) const;

    [[nodiscard]] float getZ() const;

private:
    std::shared_ptr<Model> model_;
    std::shared_ptr<Mesh> mesh_;
    glm::vec3 position_;
    glm::vec3 rotationDegrees_;
    glm::vec3 scale_;
    glm::vec3 color_;
    bool rotates_ = false;
};

