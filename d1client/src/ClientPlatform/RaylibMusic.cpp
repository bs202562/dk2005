#include "RaylibMusic.h"
#include "AudioDevice.h"

#include <raylib.h>

#include <chrono>
#include <cmath>
#include <condition_variable>
#include <mutex>
#include <system_error>
#include <thread>

namespace ClientPlatform {
namespace {

class MusicPlayer {
public:
    ~MusicPlayer() { Close(); }

    bool Open()
    {
        Close();
        if (!AcquireAudioDevice())
            return false;

        active = true;
        try
        {
            worker = std::thread([this] { Update(); });
        }
        catch (const std::system_error&)
        {
            Close();
            return false;
        }
        return true;
    }

    void Close()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex);
            if (!active)
                return;
            active = false;
        }
        changed.notify_one();
        if (worker.joinable())
            worker.join();

        const std::lock_guard<std::mutex> lock(mutex);
        Unload();
        ReleaseAudioDevice();
    }

    bool Play(const char* path)
    {
        const std::lock_guard<std::mutex> lock(mutex);
        if (!active || !path || !*path)
            return false;

        Unload();
        music = LoadMusicStream(path);
        if (!IsMusicValid(music))
            return false;

        music.looping = true;
        ApplyVolume();
        PlayMusicStream(music);
        UpdateMusicStream(music);
        return true;
    }

    bool Stop()
    {
        const std::lock_guard<std::mutex> lock(mutex);
        Unload();
        return active;
    }

    void SetVolume(int level)
    {
        const std::lock_guard<std::mutex> lock(mutex);
        if (level < -10000 || level > 0)
            return;
        volume = level;
        if (IsMusicValid(music))
            ApplyVolume();
    }

    int GetVolume()
    {
        const std::lock_guard<std::mutex> lock(mutex);
        return volume;
    }

private:
    void ApplyVolume()
    {
        ::SetMusicVolume(music, volume == -10000 ? 0.0f : std::pow(10.0f, volume / 2000.0f));
    }

    void Update()
    {
        std::unique_lock<std::mutex> lock(mutex);
        while (!changed.wait_for(lock, std::chrono::milliseconds(20), [this] { return !active; }))
        {
            if (IsMusicValid(music))
                UpdateMusicStream(music);
        }
    }

    void Unload()
    {
        if (!IsMusicValid(music))
            return;
        StopMusicStream(music);
        UnloadMusicStream(music);
        music = {};
    }

    std::mutex mutex;
    std::condition_variable changed;
    std::thread worker;
    Music music{};
    int volume = 0;
    bool active = false;
};

MusicPlayer& Player()
{
    static MusicPlayer player;
    return player;
}

}

bool OpenMusicPlayer() { return Player().Open(); }
void CloseMusicPlayer() { Player().Close(); }
bool PlayMusicFile(const char* path) { return Player().Play(path); }
bool StopMusicFile() { return Player().Stop(); }
void SetMusicVolume(int centibels) { Player().SetVolume(centibels); }
int GetMusicVolume() { return Player().GetVolume(); }

}
