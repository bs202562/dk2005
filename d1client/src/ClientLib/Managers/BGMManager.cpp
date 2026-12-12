#include "Client_PCH.h"
#include "BGMManager.h"


#include "ClientPlatform/RaylibMusic.h"

namespace
{
    BGMManager s_BGMManager;
}

BGMManager::BGMManager() = default;
BGMManager::~BGMManager() = default;

bool BGMManager::Init()
{
    Destory();
    m_bInit = ClientPlatform::OpenMusicPlayer();
    return m_bInit;
}

bool BGMManager::Destory()
{
    if (m_bInit)
        ClientPlatform::CloseMusicPlayer();
    m_bInit = false;
    return true;
}

bool BGMManager::PlayMusic(LPCTSTR fileName)
{
    return m_bInit && ClientPlatform::PlayMusicFile(fileName);
}

bool BGMManager::StopMusic()
{
    return m_bInit && ClientPlatform::StopMusicFile();
}

void BGMManager::SetVolume(int volume)
{
    if (m_bInit)
        ClientPlatform::SetMusicVolume(volume);
}

int BGMManager::GetVolume()
{
    return m_bInit ? ClientPlatform::GetMusicVolume() : -1;
}
