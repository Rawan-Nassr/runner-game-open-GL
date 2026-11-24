#pragma once

#include "graphics/Mesh.h"
#include "graphics/Shader.h"
#include "graphics/Texture.h"
#include "systems/Collision.h"

#include <glm/vec3.hpp>

#include <filesystem>
#include <memory>

class Model final
{
public:
    Model(
        Mesh mesh,
        std::unique_ptr<Texture> texture,
        const glm::vec3& fallbackDiffuseColor,
        const Bounds& bounds);

    void draw(Shader& shader) const;

    [[nodiscard]] float normalizeToHeight(float wantedHeight) const;
    [[nodiscard]] const Bounds& getBounds() const;

private:
    Mesh mesh_;
    std::unique_ptr<Texture> texture_;
    glm::vec3 fallbackDiffuseColor_;
    Bounds bounds_;
};

class ModelLoader final
{
public:
    [[nodiscard]] static std::shared_ptr<Model> load(
        const std::filesystem::path& objPath,
        const glm::vec3& fallbackDiffuseColor);
};

