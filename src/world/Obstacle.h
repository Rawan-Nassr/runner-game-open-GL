#pragma once

#include "graphics/Mesh.h"
#include "graphics/Shader.h"
#include "systems/Collision.h"

enum class ObstacleType
{
    Low,
    High,
    Big
};

class Obstacle
{
public:
    virtual ~Obstacle() = default;

    Obstacle(const Obstacle&) = delete;
    Obstacle& operator=(const Obstacle&) = delete;

    virtual void draw(Shader& shader) const = 0;

    [[nodiscard]] ObstacleType getType() const;
    [[nodiscard]] int getLaneIndex() const;
    [[nodiscard]] float getZ() const;
    [[nodiscard]] const Bounds& getBounds() const;

protected:
    Obstacle(ObstacleType type, int laneIndex, float zPosition, Bounds bounds);

    ObstacleType type_;
    int laneIndex_;
    float zPosition_;
    Bounds bounds_;
};

class LowObstacle final : public Obstacle
{
public:
    LowObstacle(int laneIndex, float zPosition);
    void draw(Shader& shader) const override;

private:
    Mesh body_;
};

class HighObstacle final : public Obstacle
{
public:
    HighObstacle(int laneIndex, float zPosition);
    void draw(Shader& shader) const override;

private:
    Mesh bar_;
    Mesh post_;
};

class BigObstacle final : public Obstacle
{
public:
    BigObstacle(int laneIndex, float zPosition);
    void draw(Shader& shader) const override;

private:
    Mesh body_;
};

