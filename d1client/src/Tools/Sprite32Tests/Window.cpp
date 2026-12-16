#include "ClientPlatform/RaylibWindow.h"
#include <raylib.h>
#include <cstdio>
#include <vector>

bool writeRgba(const char* path, const Rgba32::Pixel* pixels, int width, int height)
{
    const Image image{const_cast<Rgba32::Pixel*>(pixels),width,height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    return ExportImage(image,path);
}

bool checkWindow()
{
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    if (!ClientPlatform::OpenWindow(127,83,"RGBA32 test")) return false;
    const Rgba32::Pixel color{113,17,139,255};
    std::vector<Rgba32::Pixel> frame(127*83,color);
    bool ok = true;
    for (int gamma : {100,50,100})
    {
        ClientPlatform::SetFrameGamma(gamma,0,0,0);
        for (int i=0;i<2;++i)
            ok &= ClientPlatform::PresentRgba32(frame.data(),127,83);
        auto image = LoadImageFromScreen();
        Color sample = GetImageColor(image,63,40);
        UnloadImage(image);
        std::printf("gamma=%d readback=(%d,%d,%d)\n",gamma,sample.r,sample.g,sample.b);
        ok &= sample.r == color.r*gamma/100 && sample.g == color.g*gamma/100 && sample.b == color.b*gamma/100;
    }
    ClientPlatform::CloseWindow();
    return ok;
}
