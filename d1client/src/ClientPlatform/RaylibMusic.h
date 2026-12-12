#pragma once

namespace ClientPlatform {

bool OpenMusicPlayer();
void CloseMusicPlayer();
bool PlayMusicFile(const char* path);
bool StopMusicFile();
void SetMusicVolume(int centibels);
int GetMusicVolume();

}
