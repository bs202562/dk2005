#include "AudioDevice.h"

#include <raylib.h>

namespace ClientPlatform {
namespace {
unsigned deviceUsers = 0;
}

bool AcquireAudioDevice()
{
    if (!deviceUsers)
    {
        InitAudioDevice();
        if (!IsAudioDeviceReady())
            return false;
    }
    ++deviceUsers;
    return true;
}

void ReleaseAudioDevice()
{
    if (deviceUsers && --deviceUsers == 0)
        CloseAudioDevice();
}

}
