#pragma once

// The project has only a handful of immutable settings, so a plain struct keeps them
// discoverable without introducing a configuration system that is not needed yet.
struct Config final
{
    static constexpr int windowWidth = 1280;
    static constexpr int windowHeight = 720;
    static constexpr const char* windowTitle = "Three-Lane Runner - Phase 11";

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

    // jumpVelocity is the player's initial upward speed. gravity pulls the player
    // back toward the road. Their theoretical peak is calculated with
    // maxHeight = jumpVelocity^2 / (2 * gravity), which is 1.225 world units here.
    static constexpr float jumpVelocity = 7.0F;
    static constexpr float gravity = 20.0F;

    // slideDuration controls how long the sliding state lasts. slideEyeHeight lowers
    // the first-person camera while the player's body is under an overhead space.
    static constexpr float slideDuration = 0.7F;
    static constexpr float slideEyeHeight = 0.7F;

    // These body heights describe the collision range for a standing or sliding
    // player and combine with the player's body bottom position in its AABB.
    static constexpr float standingBodyHeight = 1.8F;
    static constexpr float slidingBodyHeight = 0.8F;

    // Rows are created within this forward range and removed after passing this
    // distance behind the player. Keeping only nearby rows bounds memory and draw
    // work even though the run can continue indefinitely.
    static constexpr float spawnDistanceAhead = 80.0F;
    static constexpr float despawnDistanceBehind = 10.0F;

    // Row gaps vary within this range. The first row starts farther ahead so the
    // player has time to see the first obstacle after the game begins.
    static constexpr float minRowGap = 18.0F;
    static constexpr float maxRowGap = 30.0F;
    static constexpr float firstRowDistance = 40.0F;

    // A fixed seed reproduces the same rows for debugging. Set this option to false
    // to seed from the operating system and receive a different sequence each run.
    static constexpr bool useFixedSpawnSeed = true;
    static constexpr unsigned int spawnRandomSeed = 1337U;

    // Coins use a small upright disc. Spacing controls the distance along the run,
    // while the two heights distinguish ordinary lines from jump-guiding arcs.
    static constexpr float coinRadius = 0.35F;
    static constexpr float coinSpacing = 2.0F;
    static constexpr float coinHeightGround = 0.9F;
    static constexpr float coinHeightJump = 2.0F;

    // Each successful line receives a bounded random length. coinRowChance is the
    // probability that an interval between two obstacle rows receives a coin line.
    static constexpr int coinsPerLineMin = 4;
    static constexpr int coinsPerLineMax = 8;
    static constexpr float coinRowChance = 0.6F;

    // Scenery density controls the spacing frequency on both sides. The X range
    // keeps ordinary decorations outside the road while still near enough to read.
    static constexpr float sceneryDensity = 1.0F;
    static constexpr float sideMinX = 5.0F;
    static constexpr float sideMaxX = 14.0F;

    // Scenery uses a separate seed so decoration changes do not alter obstacle and
    // coin rows. Fixed mode makes the roadside layout reproducible for debugging.
    static constexpr bool useFixedScenerySeed = true;
    static constexpr unsigned int sceneryRandomSeed = 2027U;

    // Fog reaches the winter horizon color before decorations leave the spawn range,
    // hiding their creation instead of allowing visible distant popping.
    static constexpr float fogStart = 55.0F;
    static constexpr float fogEnd = 150.0F;

    // The assignment intentionally limits head movement to a small viewing angle.
    // Sensitivity converts mouse pixels to degrees, while smoothing removes jitter.
    static constexpr float mouseSensitivity = 0.08F;
    static constexpr float maxYawDegrees = 20.0F;
    static constexpr float maxPitchDegrees = 12.0F;
    static constexpr float mouseSmoothing = 10.0F;

    // Returning toward center keeps the forward route easy to read when the mouse
    // stops. Disable this option to preserve the last limited head direction.
    static constexpr bool mouseReturnToCenter = true;
    static constexpr float mouseReturnSpeed = 1.5F;

    // Changing playback pitch changes both tempo and tone, like speeding up tape.
    // These limits keep the music readable across the runner's changing speed.
    static constexpr float musicBasePitch = 0.8F;
    static constexpr float musicPitchPerSpeed = 0.05F;
    static constexpr float musicMinPitch = 0.8F;
    static constexpr float musicMaxPitch = 2.0F;
    static constexpr float musicVolume = 0.5F;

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

