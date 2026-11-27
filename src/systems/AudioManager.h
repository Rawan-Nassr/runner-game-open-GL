#pragma once

#include <memory>

class AudioManager final
{
public:
    AudioManager();
    ~AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;
    AudioManager(AudioManager&&) = delete;
    AudioManager& operator=(AudioManager&&) = delete;

    void setSpeedFactor(float currentSpeed);
    void update(float deltaTime);
    void pause();
    void restart();
    void toggleMute();

private:
    // Pimpl keeps the large single-header audio API out of every file that includes
    // Game.h and ensures MINIAUDIO_IMPLEMENTATION appears in exactly one source file.
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
