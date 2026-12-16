#include "RaylibWindow.h"

#include <raylib.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace ClientPlatform {
namespace {

Texture2D frameTexture{};
std::vector<Rgba32::Pixel> packedFrame;
std::array<Rgba32::Pixel, 256> gammaTable;
bool applyGamma = false;

}

void* OpenWindow(int width, int height, const char* title)
{
    InitWindow(width, height, title);
    if (!IsWindowReady())
        return nullptr;

    SetExitKey(KEY_NULL);
    HideCursor();
    return GetWindowHandle();
}

void CloseWindow()
{
    if (!IsWindowReady())
        return;

    if (IsTextureValid(frameTexture))
        UnloadTexture(frameTexture);
    frameTexture = {};
    packedFrame.clear();
    ::CloseWindow();
}

void SetFullscreen(bool fullscreen)
{
    if (IsWindowReady() && IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE) != fullscreen)
        ToggleBorderlessWindowed();
}

void SetFrameGamma(int level, int red, int green, int blue)
{
    const auto channelLevel = [level](int offset) {
        const int base = std::max(0, std::min(200, level));
        const int amount = std::max(-100, std::min(100, offset));
        return base + (amount >= 0 ? 200 - base : base) * amount / 100;
    };
    const int r = channelLevel(red), g = channelLevel(green), b = channelLevel(blue);
    applyGamma = r != 100 || g != 100 || b != 100;
    if (!applyGamma)
        return;

    const auto adjust = [](int value, int maximum, int intensity) {
        return intensity <= 100 ? value * intensity / 100 :
            value + (maximum - value) * (intensity - 100) / 100;
    };
    for (unsigned i = 0; i < gammaTable.size(); ++i)
        gammaTable[i] = {Rgba32::Byte(adjust(i, 255, r)), Rgba32::Byte(adjust(i, 255, g)),
                         Rgba32::Byte(adjust(i, 255, b)), 255};
}

bool PresentRgba32(const Rgba32::Pixel* pixels, int width, int height)
{
    if (!IsWindowReady() || !pixels || width <= 0 || height <= 0)
        return false;
    if (applyGamma)
    {
        packedFrame.resize(static_cast<std::size_t>(width) * height);
        std::transform(pixels, pixels + packedFrame.size(), packedFrame.begin(), [](Rgba32::Pixel p) {
            return Rgba32::Pixel{gammaTable[p.r].r, gammaTable[p.g].g, gammaTable[p.b].b, p.a};
        });
        pixels = packedFrame.data();
    }

    if (IsTextureValid(frameTexture) && (frameTexture.width != width || frameTexture.height != height))
    {
        UnloadTexture(frameTexture);
        frameTexture = {};
    }

    if (!IsTextureValid(frameTexture))
    {
        const Image frame{const_cast<Rgba32::Pixel*>(pixels), width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        frameTexture = LoadTextureFromImage(frame);
        if (!IsTextureValid(frameTexture))
            return false;
        SetTextureFilter(frameTexture, TEXTURE_FILTER_POINT);
    }
    else
    {
        UpdateTexture(frameTexture, pixels);
    }

    BeginDrawing();
    const Rectangle source{0, 0, static_cast<float>(width), static_cast<float>(height)};
    const Rectangle destination{0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
    DrawTexturePro(frameTexture, source, destination, {}, 0, WHITE);
    EndDrawing();
    SwapScreenBuffer();
    return true;
}

}
