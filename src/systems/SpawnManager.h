#pragma once

#include "core/Config.h"
#include "graphics/Shader.h"
#include "world/Coin.h"
#include "world/Obstacle.h"

#include <array>
#include <memory>
#include <optional>
#include <random>
#include <vector>

class SpawnManager final
{
public:
    SpawnManager();

    void reset();
    void update(float playerZ, float deltaTime);
    void draw(Shader& shader) const;

    [[nodiscard]] const std::vector<std::unique_ptr<Obstacle>>&
    getObstacles() const;
    [[nodiscard]] const std::vector<std::unique_ptr<Coin>>& getCoins() const;

private:
    struct RowInfo final
    {
        float z = 0.0F;
        std::array<bool, Config::laneCount> occupied{};
        std::array<ObstacleType, Config::laneCount> types{};
    };

    [[nodiscard]] RowInfo spawnRow(float rowZ);
    void maybeSpawnCoinLine(const RowInfo& behindRow, const RowInfo& aheadRow);
    [[nodiscard]] bool overlapsAnyObstacle(const Bounds& bounds) const;

    std::vector<std::unique_ptr<Obstacle>> obstacles_;
    std::vector<std::unique_ptr<Coin>> coins_;
    std::mt19937 randomEngine_;
    float nextRowZ_;
    std::optional<RowInfo> previousRow_;
};

