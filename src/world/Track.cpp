#include "world/Track.h"

#include "core/Config.h"
#include "graphics/MeshFactory.h"

#include <glm/ext/matrix_transform.hpp>

#include <cmath>

namespace
{
glm::mat4 makePlaneModel(const glm::vec3& position, const glm::vec3& scale)
{
    // The factory plane is centered and one unit wide. Translation chooses its
    // track location, while scaling gives it the required width and segment length.
    glm::mat4 model(1.0F);
    model = glm::translate(model, position);
    return glm::scale(model, scale);
}
} // namespace

Track::Track()
    : roadEven_(MeshFactory::createPlane(glm::vec3(0.18F, 0.20F, 0.22F))),
      roadOdd_(MeshFactory::createPlane(glm::vec3(0.22F, 0.24F, 0.26F))),
      divider_(MeshFactory::createPlane(glm::vec3(0.88F, 0.86F, 0.72F))),
      sideStrip_(MeshFactory::createPlane(glm::vec3(0.24F, 0.52F, 0.20F)))
{
}

void Track::draw(Shader& shader, const float playerDistance) const
{
    const float roadWidth =
        static_cast<float>(Config::laneCount) * Config::laneWidth;
    const float halfRoadWidth = roadWidth * 0.5F;
    const float sideStripWidth = Config::laneWidth * 2.0F;
    const float dividerWidth = 0.08F;

    // Segment zero starts at z = 0 and extends forward along -Z. Distance is positive
    // while world Z is negative, so the positive distance directly selects the
    // segment that currently contains the player.
    const int playerSegment = static_cast<int>(
        std::floor(playerDistance / Config::trackSegmentLength));

    for (int visibleIndex = 0;
         visibleIndex < Config::visibleSegments;
         ++visibleIndex)
    {
        // Starting one segment before the player's segment keeps a complete piece
        // of road behind the camera and prevents a visible gap at the near edge.
        const int segmentIndex = playerSegment - 1 + visibleIndex;
        const float segmentCenterZ =
            -(static_cast<float>(segmentIndex) + 0.5F) *
            Config::trackSegmentLength;

        const glm::mat4 roadModel = makePlaneModel(
            glm::vec3(0.0F, 0.0F, segmentCenterZ),
            glm::vec3(roadWidth, 1.0F, Config::trackSegmentLength));
        shader.setMat4("model", roadModel);

        // Alternating shades make forward movement visible without introducing
        // textures or other systems outside Phase 3.
        if (segmentIndex % 2 == 0)
        {
            roadEven_.draw();
        }
        else
        {
            roadOdd_.draw();
        }

        for (int dividerIndex = 1;
             dividerIndex < Config::laneCount;
             ++dividerIndex)
        {
            const float dividerX =
                -halfRoadWidth +
                static_cast<float>(dividerIndex) * Config::laneWidth;
            const glm::mat4 dividerModel = makePlaneModel(
                glm::vec3(dividerX, 0.01F, segmentCenterZ),
                glm::vec3(dividerWidth, 1.0F, Config::trackSegmentLength));
            shader.setMat4("model", dividerModel);
            divider_.draw();
        }

        const float sideCenterDistance =
            halfRoadWidth + sideStripWidth * 0.5F;
        constexpr float sides[] = {-1.0F, 1.0F};
        for (const float side : sides)
        {
            const glm::mat4 sideModel = makePlaneModel(
                glm::vec3(side * sideCenterDistance, 0.0F, segmentCenterZ),
                glm::vec3(sideStripWidth, 1.0F, Config::trackSegmentLength));
            shader.setMat4("model", sideModel);
            sideStrip_.draw();
        }
    }
}

