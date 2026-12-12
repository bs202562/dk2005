#include "SoundEffects.h"
#include "AudioDevice.h"

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

extern "C" void SetGameSoundLooping(Sound sound, bool loop);

namespace {

struct Sample
{
    explicit Sample(Sound sound) : pcm(sound) {}
    ~Sample() { UnloadSound(pcm); }
    Sound pcm;
};

long LimitVolume(long volume) { return std::max(-10000L, std::min(0L, volume)); }

float Gain(long volume)
{
    return volume <= -10000 ? 0.0f : std::pow(10.0f, volume / 2000.0f);
}

}

struct GameSound::Voice
{
    explicit Voice(std::shared_ptr<Sample> sharedSample)
        : sample(std::move(sharedSample)), handle(LoadSoundAlias(sample->pcm)) {}

    ~Voice()
    {
        if (IsSoundValid(handle))
            UnloadSoundAlias(handle);
    }

    void SetVolume(long level)
    {
        volume = LimitVolume(level);
        SetSoundVolume(handle, Gain(volume));
    }

    void SetPan(int balance)
    {
        pan = std::max(-10000, std::min(10000, balance));
        const float quiet = Gain(-std::abs(pan));
        SetSoundPan(handle, pan >= 0 ? (1.0f - quiet) : (quiet - 1.0f));
    }

    std::shared_ptr<Sample> sample;
    Sound handle;
    long volume = 0;
    int pan = 0;
};

SoundEffects g_SoundEffects;

GameSound::GameSound(std::unique_ptr<Voice> voice) : m_voice(std::move(voice)) {}
GameSound::~GameSound() = default;
void GameSound::Stop() { StopSound(m_voice->handle); }

SoundEffects::SoundEffects() = default;
SoundEffects::~SoundEffects() { Release(); }

bool SoundEffects::Init()
{
    if (!m_active)
        m_active = ClientPlatform::AcquireAudioDevice();
    return m_active;
}

void SoundEffects::Release()
{
    ReleaseDuplicateBuffer();
    if (m_active)
        ClientPlatform::ReleaseAudioDevice();
    m_active = false;
}

GameSound* SoundEffects::LoadWav(const char* path)
{
    if (!m_active || !path || !*path)
        return nullptr;
    Sound sound = LoadSound(path);
    if (!IsSoundValid(sound))
        return nullptr;
    auto owner = std::make_shared<Sample>(sound);
    auto voice = std::make_unique<GameSound::Voice>(std::move(owner));
    return IsSoundValid(voice->handle) ? new GameSound(std::move(voice)) : nullptr;
}

GameSound* SoundEffects::LoadPcm(const void* samples, std::size_t bytes, unsigned sampleRate,
    unsigned bits, unsigned channels)
{
    if (!m_active || !samples || !sampleRate || (bits != 8 && bits != 16) ||
        (channels != 1 && channels != 2))
        return nullptr;
    const unsigned frameSize = bits / 8 * channels;
    const auto frames = bytes / frameSize;
    if (!frames || bytes % frameSize || frames > (std::numeric_limits<unsigned>::max)())
        return nullptr;
    const Wave wave{static_cast<unsigned>(frames), sampleRate, bits, channels, const_cast<void*>(samples)};
    Sound sound = LoadSoundFromWave(wave);
    if (!IsSoundValid(sound))
        return nullptr;
    auto owner = std::make_shared<Sample>(sound);
    auto voice = std::make_unique<GameSound::Voice>(std::move(owner));
    return IsSoundValid(voice->handle) ? new GameSound(std::move(voice)) : nullptr;
}

GameSound* SoundEffects::DuplicateSoundBuffer(GameSound* sound, bool autoRelease)
{
    if (!m_active || !sound)
        return nullptr;
    const auto& source = sound->m_voice;
    auto voice = std::make_unique<GameSound::Voice>(source->sample);
    if (!IsSoundValid(voice->handle))
        return nullptr;
    voice->SetVolume(source->volume);
    voice->SetPan(source->pan);
    auto* copy = new GameSound(std::move(voice));
    if (autoRelease)
        m_duplicates.emplace_back(copy);
    return copy;
}

void SoundEffects::ReleaseDuplicateBuffer() { m_duplicates.clear(); }

void SoundEffects::ReleaseTerminatedDuplicateBuffer()
{
    m_duplicates.erase(std::remove_if(m_duplicates.begin(), m_duplicates.end(),
        [this](const std::unique_ptr<GameSound>& sound) { return !IsPlay(sound.get()); }), m_duplicates.end());
}

bool SoundEffects::IsPlay(GameSound* sound) const
{
    return m_active && sound && IsSoundPlaying(sound->m_voice->handle);
}

bool SoundEffects::Play(GameSound* sound, bool loop, bool duplicate)
{
    if (!m_active || m_muted || !sound)
        return false;
    if (IsPlay(sound) && loop)
        return true;
    if (IsPlay(sound) && duplicate)
        sound = DuplicateSoundBuffer(sound);
    if (!sound)
        return false;
    const Sound handle = sound->m_voice->handle;
    StopSound(handle);
    SetGameSoundLooping(handle, loop);
    PlaySound(handle);
    return true;
}

void SoundEffects::Stop(GameSound* sound)
{
    if (sound)
        sound->Stop();
}

void SoundEffects::SetVolumeLimit(long volume) { m_volume = LimitVolume(volume); }
void SoundEffects::SetMaxVolume(GameSound* sound) { SubVolumeFromMax(sound, 0); }
void SoundEffects::AddVolume(GameSound* sound, int amount)
{
    if (sound)
        sound->m_voice->SetVolume(std::min(m_volume, sound->m_voice->volume + amount));
}
void SoundEffects::SubVolumeFromMax(GameSound* sound, int attenuation)
{
    if (sound)
        sound->m_voice->SetVolume(m_volume - attenuation);
}
void SoundEffects::CenterPan(GameSound* sound) { CenterToRightPan(sound, 0); }
void SoundEffects::CenterToRightPan(GameSound* sound, int amount)
{
    if (sound)
        sound->m_voice->SetPan(amount);
}
void SoundEffects::CenterToLeftPan(GameSound* sound, int amount) { CenterToRightPan(sound, -amount); }
