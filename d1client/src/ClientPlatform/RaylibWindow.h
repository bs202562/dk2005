#pragma once

#include "Rgba32.h"

namespace ClientPlatform {

void* OpenWindow(int width, int height, const char* title);
void CloseWindow();
void SetFullscreen(bool fullscreen);
void SetFrameGamma(int level, int red, int green, int blue);
bool PresentRgba32(const Rgba32::Pixel* pixels, int width, int height);

}
