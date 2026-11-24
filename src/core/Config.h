#pragma once

// The project has only a handful of immutable settings, so a plain struct keeps them
// discoverable without introducing a configuration system that is not needed yet.
struct Config final
{
    static constexpr int windowWidth = 1280;
    static constexpr int windowHeight = 720;
    static constexpr const char* windowTitle = "Three-Lane Runner - Phase 1";

    // These values are placeholders for a later movement phase. They document the
    // intended formula v = a*t*(1 + sin(b*t)) without implementing movement early.
    static constexpr float speedA = 1.0F;
    static constexpr float speedB = 1.0F;
};

