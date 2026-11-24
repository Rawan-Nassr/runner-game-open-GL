#pragma once

// The project has only a handful of immutable settings, so a plain struct keeps them
// discoverable without introducing a configuration system that is not needed yet.
struct Config final
{
    static constexpr int windowWidth = 1280;
    static constexpr int windowHeight = 720;
    static constexpr const char* windowTitle = "Three-Lane Runner - Phase 4";

    static constexpr int laneCount = 3;
    static constexpr float laneWidth = 2.0F;
    static constexpr float cameraEyeHeight = 1.6F;
    static constexpr float fovDegrees = 70.0F;
    static constexpr float nearPlane = 0.1F;
    static constexpr float farPlane = 200.0F;
    static constexpr float trackSegmentLength = 10.0F;
    static constexpr int visibleSegments = 20;

    // Smaller values make lane switches feel snappier; larger values make the same
    // movement take longer.
    static constexpr float laneChangeDuration = 0.18F;

    // Lane indices increase from left to right. Centering the index range around
    // zero guarantees that lane 1 is at x = 0 for the required three-lane track.
    static constexpr float laneCenterX(const int laneIndex)
    {
        return (static_cast<float>(laneIndex) -
                static_cast<float>(laneCount - 1) * 0.5F) *
               laneWidth;
    }

    // In v = a*t*(1 + sin(b*t)), a controls the maximum speed and b controls how
    // often the speed rises and falls. Both values can be edited easily here.
    static constexpr float speedA = 0.5F;
    static constexpr float speedB = 1.0F;
};

