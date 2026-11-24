#include "systems/SpawnManager.h"

#include "core/Config.h"

#include <algorithm>
#include <array>
#include <cmath>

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

void SpawnManager::reset()
{
    // Clearing unique pointers releases every obstacle and coin immediately. The
    // row cursor and history must also return to their initial values so the new
    // run starts with the same safe distance before its first obstacle.
    obstacles_.clear();
    coins_.clear();
    nextRowZ_ = -Config::firstRowDistance;
    previousRow_.reset();
    randomEngine_.seed(chooseSeed());
}

void SpawnManager::update(const float playerZ, const float deltaTime)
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

    for (const std::unique_ptr<Coin>& coin : coins_)
    {
        coin->update(deltaTime);
    }
    coins_.erase(
        std::remove_if(
            coins_.begin(),
            coins_.end(),
            [despawnThreshold](const std::unique_ptr<Coin>& coin)
            {
                return coin->getZ() > despawnThreshold;
            }),
        coins_.end());

    // Spawn every row that has entered the forward window. A loop, rather than one
    // row per frame, also fills the window correctly after a large position change.
    const float forwardLimit = playerZ - Config::spawnDistanceAhead;
    std::uniform_real_distribution<float> gapDistribution(
        Config::minRowGap,
        Config::maxRowGap);
    while (nextRowZ_ >= forwardLimit)
    {
        RowInfo newRow = spawnRow(nextRowZ_);
        if (previousRow_.has_value())
        {
            maybeSpawnCoinLine(previousRow_.value(), newRow);
        }
        previousRow_ = newRow;
        nextRowZ_ -= gapDistribution(randomEngine_);
    }
}

void SpawnManager::draw(Shader& shader) const
{
    for (const std::unique_ptr<Obstacle>& obstacle : obstacles_)
    {
        obstacle->draw(shader);
    }
    for (const std::unique_ptr<Coin>& coin : coins_)
    {
        coin->draw(shader);
    }
}

const std::vector<std::unique_ptr<Obstacle>>& SpawnManager::getObstacles() const
{
    return obstacles_;
}

const std::vector<std::unique_ptr<Coin>>& SpawnManager::getCoins() const
{
    return coins_;
}

SpawnManager::RowInfo SpawnManager::spawnRow(const float rowZ)
{
    RowInfo row;
    row.z = rowZ;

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
        const int randomType = typeDistribution(randomEngine_);
        row.occupied[static_cast<std::size_t>(lane)] = true;
        row.types[static_cast<std::size_t>(lane)] =
            static_cast<ObstacleType>(randomType);

        switch (randomType)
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

    return row;
}

void SpawnManager::maybeSpawnCoinLine(
    const RowInfo& behindRow,
    const RowInfo& aheadRow)
{
    std::uniform_real_distribution<float> chanceDistribution(0.0F, 1.0F);
    if (chanceDistribution(randomEngine_) >= Config::coinRowChance)
    {
        return;
    }

    // The selected lane must be open in the row behind the line. At the row ahead,
    // it may be open or contain a Low obstacle that the rising line teaches the
    // player to jump. High and Big obstacles are excluded from coin-line lanes.
    std::vector<int> candidateLanes;
    for (int lane = 0; lane < Config::laneCount; ++lane)
    {
        const std::size_t index = static_cast<std::size_t>(lane);
        const bool aheadIsLow =
            aheadRow.occupied[index] && aheadRow.types[index] == ObstacleType::Low;
        if (!behindRow.occupied[index] &&
            (!aheadRow.occupied[index] || aheadIsLow))
        {
            candidateLanes.push_back(lane);
        }
    }

    if (candidateLanes.empty())
    {
        return;
    }

    std::shuffle(candidateLanes.begin(), candidateLanes.end(), randomEngine_);
    const int lane = candidateLanes.front();
    const std::size_t laneIndex = static_cast<std::size_t>(lane);
    const bool jumpLine =
        aheadRow.occupied[laneIndex] &&
        aheadRow.types[laneIndex] == ObstacleType::Low;

    std::uniform_int_distribution<int> countDistribution(
        Config::coinsPerLineMin,
        Config::coinsPerLineMax);
    const int coinCount = countDistribution(randomEngine_);

    // Anchoring the final coin at the row ahead keeps the complete line between the
    // two rows. The configured minimum row gap is larger than the longest line.
    const float firstCoinZ =
        aheadRow.z +
        Config::coinSpacing * static_cast<float>(coinCount - 1);
    constexpr float pi = 3.14159265358979323846F;

    for (int coinIndex = 0; coinIndex < coinCount; ++coinIndex)
    {
        const float progress =
            static_cast<float>(coinIndex) /
            static_cast<float>(coinCount - 1);
        float coinY = Config::coinHeightGround;
        if (jumpLine)
        {
            // A quarter-sine arc rises smoothly and ends above the Low obstacle. The
            // final coin is vertically clear of its collision box, never inside it.
            const float rise = std::sin(progress * pi * 0.5F);
            coinY +=
                (Config::coinHeightJump - Config::coinHeightGround) * rise;
        }

        auto coin = std::make_unique<Coin>(glm::vec3(
            Config::laneCenterX(lane),
            coinY,
            firstCoinZ - Config::coinSpacing * static_cast<float>(coinIndex)));

        // This final geometry check protects the invariant even if dimensions or
        // spacing settings change in a later phase.
        if (!overlapsAnyObstacle(coin->getBounds()))
        {
            coins_.push_back(std::move(coin));
        }
    }
}

bool SpawnManager::overlapsAnyObstacle(const Bounds& bounds) const
{
    for (const std::unique_ptr<Obstacle>& obstacle : obstacles_)
    {
        if (Collision::aabbOverlap(bounds, obstacle->getBounds()))
        {
            return true;
        }
    }
    return false;
}

