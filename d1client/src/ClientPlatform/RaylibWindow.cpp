#include "RaylibWindow.h"
#include "World3D.h"

#include <raylib.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace ClientPlatform {
namespace {

Texture2D frameTexture{};
std::vector<std::uint16_t> packedFrame;
std::array<std::uint16_t, 65536> gammaTable;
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
    World3D::Shutdown();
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
    for (unsigned pixel = 0; pixel < gammaTable.size(); ++pixel)
        gammaTable[pixel] = static_cast<std::uint16_t>((adjust(pixel >> 11, 31, r) << 11) |
            (adjust((pixel >> 5) & 63, 63, g) << 5) | adjust(pixel & 31, 31, b));
}

bool PresentRgb565(const std::uint16_t* pixels, int width, int height, int pitch)
{
    if (!IsWindowReady() || !pixels || width <= 0 || height <= 0 ||
        pitch < width * static_cast<int>(sizeof(*pixels)) || pitch % sizeof(*pixels) != 0)
        return false;

    const auto stride = pitch / sizeof(*pixels);
    if (applyGamma || stride != static_cast<std::size_t>(width))
    {
        packedFrame.resize(static_cast<std::size_t>(width) * height);
        for (int y = 0; y < height; ++y)
        {
            const auto row = pixels + y * stride;
            auto* dest = packedFrame.data() + y * static_cast<std::size_t>(width);
            if (applyGamma)
                std::transform(row, row + width, dest, [](std::uint16_t pixel) { return gammaTable[pixel]; });
            else
                std::copy_n(row, width, dest);
        }
        pixels = packedFrame.data();
    }

    if (IsTextureValid(frameTexture) && (frameTexture.width != width || frameTexture.height != height))
    {
        UnloadTexture(frameTexture);
        frameTexture = {};
    }

    if (!IsTextureValid(frameTexture))
    {
        const Image frame{const_cast<std::uint16_t*>(pixels), width, height, 1, PIXELFORMAT_UNCOMPRESSED_R5G6B5};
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
