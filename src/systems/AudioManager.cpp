#include "systems/AudioManager.h"

#include "core/Config.h"

#define NOMINMAX
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <vector>

namespace
{
constexpr float pi = 3.14159265358979323846F;

std::filesystem::path findMusicFile()
{
    const std::array<std::filesystem::path, 2> candidates = {
        std::filesystem::path("assets/audio/music.wav"),
        std::filesystem::path("assets/audio/music.mp3")};
    for (const std::filesystem::path& candidate : candidates)
    {
        if (std::filesystem::exists(candidate))
        {
            return candidate;
        }
    }
    return {};
}
} // namespace

struct AudioManager::Impl final
{
    ma_engine engine{};
    ma_sound music{};
    ma_audio_buffer fallbackBuffer{};
    std::vector<float> fallbackSamples;
    bool engineInitialized = false;
    bool soundInitialized = false;
    bool fallbackBufferInitialized = false;
    bool muted = false;
    bool paused = false;
    float targetPitch = Config::musicBasePitch;
    float currentPitch = Config::musicBasePitch;

    ~Impl()
    {
        // Audio objects depend on the engine, so release them in reverse order.
        // The guards make partial initialization safe when hardware is unavailable.
        if (soundInitialized)
        {
            ma_sound_uninit(&music);
        }
        if (fallbackBufferInitialized)
        {
            ma_audio_buffer_uninit(&fallbackBuffer);
        }
        if (engineInitialized)
        {
            ma_engine_uninit(&engine);
        }
    }

    bool initializeGeneratedMusic()
    {
        constexpr ma_uint32 sampleRate = 48000;
        constexpr ma_uint32 channels = 1;
        constexpr float loopSeconds = 4.0F;
        const ma_uint64 frameCount =
            static_cast<ma_uint64>(sampleRate * loopSeconds);
        fallbackSamples.resize(static_cast<std::size_t>(frameCount * channels));

        // Eight half-second notes form a short repeating melody. A quiet root and
        // fifth underneath each note make a chord-like fallback without asset files.
        constexpr std::array<float, 8> notes = {
            261.63F, 329.63F, 392.00F, 523.25F,
            392.00F, 329.63F, 293.66F, 261.63F};
        for (ma_uint64 frame = 0; frame < frameCount; ++frame)
        {
            const float time =
                static_cast<float>(frame) / static_cast<float>(sampleRate);
            const int noteIndex =
                static_cast<int>(time / 0.5F) % static_cast<int>(notes.size());
            const float noteTime = std::fmod(time, 0.5F);

            // A short fade at both note edges prevents clicks where frequencies
            // change and also makes the end of the buffer join its start cleanly.
            const float fadeIn = std::min(1.0F, noteTime * 30.0F);
            const float fadeOut = std::min(1.0F, (0.5F - noteTime) * 30.0F);
            const float envelope = fadeIn * fadeOut;
            const float frequency = notes[static_cast<std::size_t>(noteIndex)];
            const float sample = envelope * (
                0.24F * std::sin(2.0F * pi * frequency * time) +
                0.08F * std::sin(2.0F * pi * 130.81F * time) +
                0.06F * std::sin(2.0F * pi * 196.00F * time));
            fallbackSamples[static_cast<std::size_t>(frame)] = sample;
        }

        const ma_audio_buffer_config bufferConfig = ma_audio_buffer_config_init(
            ma_format_f32,
            channels,
            frameCount,
            fallbackSamples.data(),
            nullptr);
        if (ma_audio_buffer_init(&bufferConfig, &fallbackBuffer) != MA_SUCCESS)
        {
            return false;
        }
        fallbackBufferInitialized = true;

        if (ma_sound_init_from_data_source(
                &engine,
                &fallbackBuffer,
                MA_SOUND_FLAG_NO_SPATIALIZATION,
                nullptr,
                &music) != MA_SUCCESS)
        {
            return false;
        }
        soundInitialized = true;
        return true;
    }
};

AudioManager::AudioManager()
    : impl_(std::make_unique<Impl>())
{
    if (ma_engine_init(nullptr, &impl_->engine) != MA_SUCCESS)
    {
        std::cerr << "Warning: audio hardware could not be initialized; music is disabled.\n";
        return;
    }
    impl_->engineInitialized = true;

    const std::filesystem::path musicPath = findMusicFile();
    if (!musicPath.empty())
    {
        const ma_result result = ma_sound_init_from_file(
            &impl_->engine,
            musicPath.string().c_str(),
            MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION,
            nullptr,
            nullptr,
            &impl_->music);
        impl_->soundInitialized = result == MA_SUCCESS;
    }

    if (!impl_->soundInitialized)
    {
        std::cerr << "Warning: no usable music.wav or music.mp3 was found; "
                     "using generated looping music.\n";
        if (!impl_->initializeGeneratedMusic())
        {
            std::cerr << "Warning: generated music could not be initialized; music is disabled.\n";
            return;
        }
    }

    ma_sound_set_looping(&impl_->music, MA_TRUE);
    ma_sound_set_volume(&impl_->music, Config::musicVolume);
    ma_sound_set_pitch(&impl_->music, impl_->currentPitch);
    if (ma_sound_start(&impl_->music) != MA_SUCCESS)
    {
        std::cerr << "Warning: background music could not be started.\n";
    }
}

AudioManager::~AudioManager() = default;

void AudioManager::setSpeedFactor(const float currentSpeed)
{
    impl_->targetPitch = std::clamp(
        Config::musicBasePitch + currentSpeed * Config::musicPitchPerSpeed,
        Config::musicMinPitch,
        Config::musicMaxPitch);
}

void AudioManager::update(const float deltaTime)
{
    if (!impl_->soundInitialized || impl_->paused)
    {
        return;
    }

    // Exponential smoothing keeps pitch changes frame-rate independent and prevents
    // small changes in the player's sinusoidal speed from making the music jitter.
    constexpr float pitchSmoothing = 6.0F;
    const float blend = 1.0F - std::exp(-pitchSmoothing * deltaTime);
    impl_->currentPitch +=
        (impl_->targetPitch - impl_->currentPitch) * blend;
    ma_sound_set_pitch(&impl_->music, impl_->currentPitch);
}

void AudioManager::pause()
{
    if (impl_->soundInitialized && !impl_->paused)
    {
        ma_sound_stop(&impl_->music);
        impl_->paused = true;
    }
}

void AudioManager::restart()
{
    if (!impl_->soundInitialized)
    {
        return;
    }

    impl_->targetPitch = Config::musicBasePitch;
    impl_->currentPitch = Config::musicBasePitch;
    ma_sound_set_pitch(&impl_->music, impl_->currentPitch);
    ma_sound_seek_to_pcm_frame(&impl_->music, 0);
    ma_sound_start(&impl_->music);
    impl_->paused = false;
}

void AudioManager::toggleMute()
{
    impl_->muted = !impl_->muted;
    if (impl_->soundInitialized)
    {
        ma_sound_set_volume(
            &impl_->music,
            impl_->muted ? 0.0F : Config::musicVolume);
    }
}
