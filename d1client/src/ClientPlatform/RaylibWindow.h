#pragma once

#include <cstdint>

namespace ClientPlatform {

void* OpenWindow(int width, int height, const char* title);
void CloseWindow();
void SetFullscreen(bool fullscreen);
void SetFrameGamma(int level, int red, int green, int blue);
bool PresentRgb565(const std::uint16_t* pixels, int width, int height, int pitch);

}
