#include "RaylibWindow.h"
#include "Art4Renderer.h"
#include "Viewport.h"
#include <cstdlib>

#include <raylib.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace ClientPlatform {
namespace {

Art4Renderer hd;
Texture2D frameTexture{};
std::vector<Rgba32::Pixel> packedFrame;
std::array<Rgba32::Pixel, 256> gammaTable;
bool applyGamma = false;

}

void* OpenWindow(int width, int height, const char* title)
{
    const bool game=width>=640 && height>=480 && !std::getenv("DK_CLASSIC");
    if (game) SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(width, height, title);
    if (!IsWindowReady())
        return nullptr;

    if (game)
    {
        const int m=GetCurrentMonitor();
        const int mw=GetMonitorWidth(m), mh=GetMonitorHeight(m);
        const float zoom=std::max(1.f,std::min(4.f,std::min((mw-40.f)/width,(mh-100.f)/height)));
        const int w=int(width*zoom), h=int(height*zoom);
        SetWindowSize(w,h);
        SetWindowPosition((mw-w)/2,(mh-h)/2);
    }
    SetExitKey(KEY_NULL);
    HideCursor();
    return GetWindowHandle();
}

void CloseWindow()
{
    if (!IsWindowReady())
        return;

    hd.close();
    if (IsTextureValid(frameTexture))
        UnloadTexture(frameTexture);
    frameTexture = {};
    packedFrame.clear();
    applyGamma=false;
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
    auto gain=[](int n) { return 1.f-std::abs(100-n)*.01f; };
    auto bias=[](int n) { return std::max(0,n-100)*.01f; };
    hd.gain={gain(r),gain(g),gain(b)};
    hd.bias={bias(r),bias(g),bias(b)};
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

bool PresentRgba32(const Rgba32::Pixel* pixels, int width, int height, const Art4::Sample* materials)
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

    const bool enhanced=hd.draw(frameTexture,materials);
    const Texture2D output=enhanced ? hd.image.texture : frameTexture;
    // Opt-in smoke test of the real title screen before the login dialog.
    static bool capture=std::getenv("DK_HD_PROOF")!=nullptr;
    if (capture && enhanced && std::count_if(materials,materials+width*height,
        [](Art4::Sample m){ return m.id>=244; })>5000)
    {
        capture=false;
        Image shot=LoadImageFromTexture(output);
        if (IsImageValid(shot))
        {
            ImageFlipVertical(&shot);
            ExportImage(shot,"TitleClient4x.png");
            UnloadImage(shot);
        }
    }
    BeginDrawing();
    const Rectangle source{0, 0, float(output.width), enhanced ? -float(output.height) : float(output.height)};
    const auto vp=Viewport::fit(GetScreenWidth(),GetScreenHeight(),width,height);
    ClearBackground(BLACK);
    const Rectangle destination{float(vp.x),float(vp.y),float(vp.w),float(vp.h)};
    DrawTexturePro(output, source, destination, {}, 0, WHITE);
    EndDrawing();
    SwapScreenBuffer();
    return true;
}

bool ExportHD(const char* file,const Rgba32::Pixel* pixels,int width,int height,
              const Art4::Sample* materials)
{
    if (!IsWindowReady() || !pixels || !materials) return false;
    Texture2D input=LoadTextureFromImage({const_cast<Rgba32::Pixel*>(pixels),width,height,1,
                                         PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
    if (!IsTextureValid(input)) return false;
    const bool ok=hd.draw(input,materials);
    UnloadTexture(input);
    if (!ok) return false;
    Image image=LoadImageFromTexture(hd.image.texture);
    if (!IsImageValid(image)) return false;
    ImageFlipVertical(&image);
    const bool written=ExportImage(image,file);
    UnloadImage(image);
    return written;
}

}
