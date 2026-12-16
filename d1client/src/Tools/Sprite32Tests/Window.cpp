#include "ClientPlatform/RaylibWindow.h"
#include <raylib.h>
#include <cstdio>
#include <vector>

bool writeRgba(const char* path, const Rgba32::Pixel* pixels, int width, int height)
{
    const Image image{const_cast<Rgba32::Pixel*>(pixels),width,height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    return ExportImage(image,path);
}

bool beginHD()
{
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    return ClientPlatform::OpenWindow(127,83,"HD4 test")!=nullptr;
}

bool measureHD(const char* path,const Rgba32::Pixel* pixels,int w,int h,const Art4::Sample* mask)
{
    SetWindowSize(1200,900);
    for (int i=0;i<3;++i) if (!ClientPlatform::PresentRgba32(pixels,w,h,mask)) return false;
    const double t=GetTime();
    for (int i=0;i<24;++i) if (!ClientPlatform::PresentRgba32(pixels,w,h,mask)) return false;
    Image img=LoadImageFromScreen();
    std::printf("HD4 GPU presentation %dx%d -> %dx%d: %.2f ms/frame including final readback\n",
        w,h,img.width,img.height,(GetTime()-t)*1000./24.);
    if (!IsImageValid(img)) return false;
    bool ok=ExportImage(img,path);
    UnloadImage(img);
    return ok;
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
