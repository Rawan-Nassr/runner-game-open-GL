#pragma once

#include "graphics/ModelLoader.h"
#include "world/Decoration.h"

#include <memory>
#include <random>
#include <vector>

class SceneryManager final
{
public:
    SceneryManager();

    void reset();
    void update(float playerZ, float deltaTime);
    void draw(Shader& shader) const;

private:
    enum class Placement
    {
        RandomYaw,
        NearRoad,
        FaceRoad,
        Floating,
        Procedural
    };

    struct AssetDefinition final
    {
        std::shared_ptr<Model> model;
        std::shared_ptr<Mesh> mesh;
        float minimumHeight = 1.0F;
        float maximumHeight = 1.0F;
        double weight = 1.0;
        Placement placement = Placement::RandomYaw;
        glm::vec3 color{1.0F};
    };

    void addModelAsset(
        const char* fileName,
        const glm::vec3& fallbackColor,
        float minimumHeight,
        float maximumHeight,
        double weight,
        Placement placement);
    void spawnSide(float side, float zPosition);
    void maybeSpawnTrain(float zPosition);

    std::vector<AssetDefinition> assets_;
    std::shared_ptr<Model> trainModel_;
    std::vector<Decoration> decorations_;
    std::mt19937 randomEngine_;
    float nextSceneryZ_ = -25.0F;
};

