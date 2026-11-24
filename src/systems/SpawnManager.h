#pragma once

#include "graphics/Shader.h"
#include "world/Obstacle.h"

#include <memory>
#include <random>
#include <vector>

class SpawnManager final
{
public:
    SpawnManager();

    void update(float playerZ);
    void draw(Shader& shader) const;

    [[nodiscard]] const std::vector<std::unique_ptr<Obstacle>>&
    getObstacles() const;

private:
    void spawnRow(float rowZ);

    std::vector<std::unique_ptr<Obstacle>> obstacles_;
    std::mt19937 randomEngine_;
    float nextRowZ_;
};

