#include "systems/SpawnManager.h"

#include "core/Config.h"

#include <algorithm>
#include <array>

namespace
{
std::mt19937::result_type chooseSeed()
{
    if (Config::useFixedSpawnSeed)
    {
        return Config::spawnRandomSeed;
    }

    return std::random_device{}();
}
} // namespace

SpawnManager::SpawnManager()
    : randomEngine_(chooseSeed()),
      nextRowZ_(-Config::firstRowDistance)
{
}

void SpawnManager::update(const float playerZ)
{
    // The player runs toward negative Z, so a larger Z than this threshold is behind
    // the camera. Removing old obstacles keeps resource and draw counts bounded.
    const float despawnThreshold = playerZ + Config::despawnDistanceBehind;
    obstacles_.erase(
        std::remove_if(
            obstacles_.begin(),
            obstacles_.end(),
            [despawnThreshold](const std::unique_ptr<Obstacle>& obstacle)
            {
                return obstacle->getZ() > despawnThreshold;
            }),
        obstacles_.end());

    // Spawn every row that has entered the forward window. A loop, rather than one
    // row per frame, also fills the window correctly after a large position change.
    const float forwardLimit = playerZ - Config::spawnDistanceAhead;
    std::uniform_real_distribution<float> gapDistribution(
        Config::minRowGap,
        Config::maxRowGap);
    while (nextRowZ_ >= forwardLimit)
    {
        spawnRow(nextRowZ_);
        nextRowZ_ -= gapDistribution(randomEngine_);
    }
}

void SpawnManager::draw(Shader& shader) const
{
    for (const std::unique_ptr<Obstacle>& obstacle : obstacles_)
    {
        obstacle->draw(shader);
    }
}

const std::vector<std::unique_ptr<Obstacle>>& SpawnManager::getObstacles() const
{
    return obstacles_;
}

void SpawnManager::spawnRow(const float rowZ)
{
    std::array<int, Config::laneCount> lanes = {0, 1, 2};
    std::shuffle(lanes.begin(), lanes.end(), randomEngine_);

    // One or two occupied lanes always leave at least one of the three lanes free.
    // Shuffling first selects unique lanes without retry loops or duplicate choices.
    std::uniform_int_distribution<int> obstacleCountDistribution(1, 2);
    std::uniform_int_distribution<int> typeDistribution(0, 2);
    const int obstacleCount = obstacleCountDistribution(randomEngine_);

    for (int obstacleIndex = 0; obstacleIndex < obstacleCount; ++obstacleIndex)
    {
        const int lane = lanes[static_cast<std::size_t>(obstacleIndex)];
        switch (typeDistribution(randomEngine_))
        {
        case 0:
            obstacles_.push_back(std::make_unique<LowObstacle>(lane, rowZ));
            break;
        case 1:
            obstacles_.push_back(std::make_unique<HighObstacle>(lane, rowZ));
            break;
        default:
            obstacles_.push_back(std::make_unique<BigObstacle>(lane, rowZ));
            break;
        }
    }
}

