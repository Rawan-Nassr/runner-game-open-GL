#include "systems/SceneryManager.h"

#include "core/Config.h"
#include "graphics/MeshFactory.h"

#include <algorithm>
#include <filesystem>

namespace
{
std::mt19937::result_type chooseScenerySeed()
{
    if (Config::useFixedScenerySeed)
    {
        return Config::sceneryRandomSeed;
    }
    return std::random_device{}();
}

float randomInRange(
    std::mt19937& engine,
    const float minimum,
    const float maximum)
{
    return std::uniform_real_distribution<float>(minimum, maximum)(engine);
}
} // namespace

SceneryManager::SceneryManager()
    : randomEngine_(chooseScenerySeed())
{
    // Every load happens once here. Decorations retain shared pointers and never
    // reparse OBJ files or recreate their GPU meshes.
    addModelAsset("tree-snow-c.obj", {0.72F, 0.86F, 0.78F}, 6.0F, 8.0F, 6.0, Placement::RandomYaw);
    addModelAsset("tree-decorated.obj", {0.18F, 0.52F, 0.28F}, 5.0F, 6.0F, 4.0, Placement::RandomYaw);
    addModelAsset("wreath-decorated.obj", {0.20F, 0.55F, 0.28F}, 2.0F, 3.0F, 1.0, Placement::NearRoad);
    addModelAsset("nutcracker.obj", {0.72F, 0.18F, 0.16F}, 5.0F, 6.0F, 2.0, Placement::FaceRoad);
    addModelAsset("snowman-hat.obj", {0.92F, 0.94F, 0.98F}, 2.5F, 3.0F, 2.0, Placement::RandomYaw);
    addModelAsset("candy-cane-green.obj", {0.20F, 0.70F, 0.38F}, 3.0F, 4.0F, 2.0, Placement::RandomYaw);
    addModelAsset("present-a-round.obj", {0.78F, 0.20F, 0.32F}, 3.0F, 5.0F, 2.0, Placement::RandomYaw);

    // The inventory contains present-b-round.mtl but no matching OBJ. Loading is
    // attempted once to produce the required clear non-fatal missing-file error.
    addModelAsset("present-b-round.obj", {0.20F, 0.48F, 0.82F}, 3.0F, 5.0F, 2.0, Placement::RandomYaw);

    addModelAsset("lights-colored.obj", {1.0F, 0.72F, 0.20F}, 1.0F, 2.0F, 1.0, Placement::NearRoad);
    addModelAsset("snowflake-a.obj", {0.78F, 0.90F, 1.0F}, 1.0F, 2.0F, 1.0, Placement::Floating);

    assets_.push_back({nullptr, std::make_shared<Mesh>(MeshFactory::createPrism()), 1.5F, 3.0F, 2.0, Placement::Procedural, {0.30F, 0.88F, 0.92F}});
    assets_.push_back({nullptr, std::make_shared<Mesh>(MeshFactory::createStar3D()), 1.5F, 3.0F, 2.0, Placement::Procedural, {1.0F, 0.34F, 0.62F}});
    assets_.push_back({nullptr, std::make_shared<Mesh>(MeshFactory::createPyramid()), 1.5F, 3.0F, 2.0, Placement::Procedural, {0.72F, 0.42F, 1.0F}});

    trainModel_ = ModelLoader::load(
        std::filesystem::path("assets/models/train-wagon-short.obj"),
        glm::vec3(0.34F, 0.42F, 0.55F));
}

void SceneryManager::reset()
{
    // Decorations are per-run instances, but the asset definitions and shared GPU
    // models remain loaded. This avoids reparsing models during a restart while
    // ensuring no old roadside object survives into the new run.
    decorations_.clear();
    nextSceneryZ_ = -25.0F;
    randomEngine_.seed(chooseScenerySeed());
}

void SceneryManager::update(const float playerZ, const float deltaTime)
{
    for (Decoration& decoration : decorations_)
    {
        decoration.update(deltaTime);
    }

    const float behindLimit = playerZ + Config::despawnDistanceBehind;
    decorations_.erase(
        std::remove_if(
            decorations_.begin(),
            decorations_.end(),
            [behindLimit](const Decoration& decoration)
            {
                return decoration.getZ() > behindLimit;
            }),
        decorations_.end());

    // Spawning at fogEnd means new scenery begins fully blended into the horizon.
    // Density shortens or lengthens row gaps without changing the side boundaries.
    const float forwardLimit = playerZ - Config::fogEnd;
    const float density = std::max(Config::sceneryDensity, 0.1F);
    while (nextSceneryZ_ >= forwardLimit)
    {
        spawnSide(-1.0F, nextSceneryZ_);
        spawnSide(1.0F, nextSceneryZ_);
        maybeSpawnTrain(nextSceneryZ_);
        nextSceneryZ_ -= randomInRange(randomEngine_, 8.0F, 14.0F) / density;
    }
}

void SceneryManager::draw(Shader& shader) const
{
    for (const Decoration& decoration : decorations_)
    {
        decoration.draw(shader);
    }
}

void SceneryManager::addModelAsset(
    const char* const fileName,
    const glm::vec3& fallbackColor,
    const float minimumHeight,
    const float maximumHeight,
    const double weight,
    const Placement placement)
{
    std::shared_ptr<Model> model = ModelLoader::load(
        std::filesystem::path("assets/models") / fileName,
        fallbackColor);
    if (model != nullptr)
    {
        assets_.push_back({model, nullptr, minimumHeight, maximumHeight, weight, placement, glm::vec3(1.0F)});
    }
}

void SceneryManager::spawnSide(const float side, const float zPosition)
{
    if (assets_.empty())
    {
        return;
    }

    std::vector<double> weights;
    weights.reserve(assets_.size());
    for (const AssetDefinition& asset : assets_)
    {
        weights.push_back(asset.weight);
    }
    const std::size_t assetIndex =
        std::discrete_distribution<std::size_t>(weights.begin(), weights.end())(
            randomEngine_);
    const AssetDefinition& asset = assets_[assetIndex];

    float minimumX = Config::sideMinX;
    float maximumX = Config::sideMaxX;
    if (asset.placement == Placement::NearRoad)
    {
        maximumX = std::min(Config::sideMaxX, Config::sideMinX + 2.0F);
    }
    const float x = side * randomInRange(randomEngine_, minimumX, maximumX);
    const float wantedHeight = randomInRange(
        randomEngine_,
        asset.minimumHeight,
        asset.maximumHeight);
    float scale = wantedHeight;
    if (asset.model != nullptr)
    {
        scale = asset.model->normalizeToHeight(wantedHeight);
    }

    float yaw = randomInRange(randomEngine_, 0.0F, 360.0F);
    if (asset.placement == Placement::FaceRoad)
    {
        yaw = side > 0.0F ? -90.0F : 90.0F;
    }
    float y = 0.0F;
    const bool rotates = asset.placement == Placement::Floating;
    if (rotates)
    {
        y = randomInRange(randomEngine_, 6.0F, 9.0F);
    }

    const glm::vec3 position(x, y, zPosition);
    const glm::vec3 rotation(0.0F, yaw, 0.0F);
    const glm::vec3 uniformScale(scale);
    if (asset.model != nullptr)
    {
        decorations_.emplace_back(
            asset.model,
            position,
            rotation,
            uniformScale,
            asset.color,
            rotates);
    }
    else
    {
        decorations_.emplace_back(
            asset.mesh,
            position,
            rotation,
            uniformScale,
            asset.color,
            rotates);
    }
}

void SceneryManager::maybeSpawnTrain(const float zPosition)
{
    if (trainModel_ == nullptr ||
        randomInRange(randomEngine_, 0.0F, 1.0F) > 0.10F)
    {
        return;
    }

    const int count = std::uniform_int_distribution<int>(1, 2)(randomEngine_);
    const float side =
        std::uniform_int_distribution<int>(0, 1)(randomEngine_) == 0 ? -1.0F : 1.0F;
    for (int index = 0; index < count; ++index)
    {
        const float x = side * randomInRange(randomEngine_, 12.0F, 16.0F);
        const float scale = trainModel_->normalizeToHeight(3.5F);
        decorations_.emplace_back(
            trainModel_,
            glm::vec3(x, 0.0F, zPosition - static_cast<float>(index) * 7.0F),
            glm::vec3(0.0F, 90.0F, 0.0F),
            glm::vec3(scale),
            glm::vec3(1.0F),
            false);
    }
}

