#pragma once

#include <cstddef>
#include <memory>
#include <vector>

class GameSound
{
public:
    ~GameSound();
    void Stop();
    void Release() { delete this; }

private:
    struct Voice;
    explicit GameSound(std::unique_ptr<Voice> voice);
    std::unique_ptr<Voice> m_voice;
    friend class SoundEffects;
};

class SoundEffects
{
public:
    SoundEffects();
    ~SoundEffects();
    bool Init();
    bool IsInit() const { return m_active; }
    void Release();

    GameSound* LoadWav(const char* path);
    GameSound* LoadPcm(const void* samples, std::size_t byteCount, unsigned sampleRate,
        unsigned bits, unsigned channels);
    GameSound* DuplicateSoundBuffer(GameSound* sound, bool autoRelease = true);
    void ReleaseDuplicateBuffer();
    void ReleaseTerminatedDuplicateBuffer();

    bool IsPlay(GameSound* sound) const;
    bool Play(GameSound* sound, bool loop = false, bool duplicate = true);
    void Stop(GameSound* sound);

    bool IsMute() const { return m_muted; }
    void SetMute() { m_muted = true; }
    void UnSetMute() { m_muted = false; }
    void SetVolumeLimit(long volume);
    long GetVolumeLimit() const { return m_volume; }
    void SetMaxVolume(GameSound* sound);
    void AddVolume(GameSound* sound, int amount);
    void SubVolumeFromMax(GameSound* sound, int attenuation);
    void CenterPan(GameSound* sound);
    void CenterToRightPan(GameSound* sound, int amount);
    void CenterToLeftPan(GameSound* sound, int amount);

private:
    bool m_active = false;
    bool m_muted = false;
    long m_volume = 0;
    std::vector<std::unique_ptr<GameSound>> m_duplicates;
};

extern SoundEffects g_SoundEffects;
