#include "RaylibWindow.h"
#include "World3D.h"

#include <raylib.h>
#include <rlgl.h>
#include "DisplayViewport.h"
#include <fstream>
#include <future>
#include <chrono>
#include <cstdio>
#include <string>
#include <ctime>

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace ClientPlatform {
namespace {

Texture2D frameTexture{};

// Screen readback stays on the GL thread. Keep only one uncompressed image
// in flight, even when the capture key repeats on a large display.
std::future<bool> savingScreen;
bool finishScreen(bool wait)
{
    if(!savingScreen.valid()) return true;
    if(!wait && savingScreen.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)
        return false;
    if(!savingScreen.get()) TraceLog(LOG_WARNING,"Screenshot PNG write failed");
    return true;
}

bool saveScreen(Image screen,const std::string& path)
{
    // This PNG encoder operates on the private RGBA buffer. No GL, raylib
    // text formatting buffers or application logging callbacks on the worker.
    int size=0;
    unsigned char* png=ExportImageToMemory(screen,".png",&size);
    UnloadImage(screen);
    if(!png) return false;
    bool ok=false;
    if(auto* file=std::fopen(path.c_str(),"wb")) {
        ok=size>0 && std::fwrite(png,1,size,file)==std::size_t(size);
        ok=std::fclose(file)==0 && ok;
    }
    MemFree(png);
    return ok;
}

std::array<std::uint16_t, 65536> gammaTable;
bool applyGamma = false;
#include "DisplayOptions.inl"

}

bool MapPointer(long& x,long& y)
{
    if(!IsWindowReady() || !canvasW || !canvasH) return true;
    auto view=currentView();
    x=long(std::floor(view.logicalX(float(x)+.5f)));
    y=long(std::floor(view.logicalY(float(y)+.5f)));
    return worldVisible || (x>=0 && y>=0 && x<canvasW && y<canvasH);
}
bool DisplayPanelOpen() { return panel; }
void ToggleDisplayPanel() { panel=!panel; pressed=-1; }
void ToggleDisplayMode() { action=1; }
void DisplayMouse(int x,int y,int button) {
    pointer={float(x),float(y)};
    if(!panel) return;
    if(button==1) pressed=hovered();
    if(button==2) {
        if(pressed==hovered()) action=pressed;
        pressed=-1;
    }
}
bool RequestCapture() {
    return capture=worldVisible;
}

void* OpenWindow(int width, int height, const char* title)
{
    canvasW=width;canvasH=height;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(width, height, title);
    if (!IsWindowReady())
        return nullptr;

    SetWindowMinSize(640,480);
    readSettings();
    SetExitKey(KEY_NULL);
    HideCursor();
    return GetWindowHandle();
}

void CloseWindow()
{
    finishScreen(true);
    if (!IsWindowReady())
        return;

    saveSettings();
    if(uiFont.texture.id) UnloadFont(uiFont);
    if(grade.id) UnloadShader(grade);
    uiFont={};grade={};
    if (IsTextureValid(frameTexture))
        UnloadTexture(frameTexture);
    World3D::Shutdown();
    frameTexture = {};
    overlay.clear();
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
    levels[0]=r*.01f; levels[1]=g*.01f; levels[2]=b*.01f;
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

    canvasW=width; canvasH=height;
    const auto world=World3D::ConsumeFrame(width,height);
    worldVisible=world.texture!=0;
    const auto stride=pitch/sizeof(*pixels);
    overlay.resize(size_t(width)*height);
    for(int y=0;y<height;++y) {
        auto row=pixels+y*stride;
        auto dst=overlay.data()+width*y;
        auto base=worldVisible?world.background+width*y:nullptr;
        for(int x=0;x<width;++x) {
            auto p=row[x];
            if(base && base[x]==p) { dst[x]={};continue; }
            if(applyGamma) p=gammaTable[p];
            dst[x]={static_cast<unsigned char>((p>>11)*255/31),
                    static_cast<unsigned char>(((p>>5)&63)*255/63),
                    static_cast<unsigned char>((p&31)*255/31),255};
        }
    }
    if(frameTexture.id && (frameTexture.width!=width || frameTexture.height!=height)) {
        UnloadTexture(frameTexture);
        frameTexture={};
    }
    if(!frameTexture.id) {
        frameTexture=LoadTextureFromImage({overlay.data(),width,height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        if(!frameTexture.id) return false;
        SetTextureFilter(frameTexture,TEXTURE_FILTER_POINT);
    } else UpdateTexture(frameTexture,overlay.data());

    BeginDrawing();
    ClearBackground(BLACK);
    if(worldVisible) {
        if(applyGamma) {
            if(!grade.id) grade=LoadShaderFromMemory(nullptr,R"(#version 330
                in vec2 fragTexCoord;
                uniform sampler2D texture0;
                uniform vec3 levels;
                out vec4 result;
                void main(){
                    vec3 c=texture(texture0,fragTexCoord).rgb;
                    result=vec4(c*min(levels,vec3(1))+(1-c)*max(levels-1,vec3(0)),1);
                })");
            SetShaderValue(grade,GetShaderLocation(grade,"levels"),levels,SHADER_UNIFORM_VEC3);
            BeginShaderMode(grade);
        }
        Texture2D scene{world.texture,world.width,world.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        DrawTexturePro(scene,{0,0,float(world.width),-float(world.height)},
            {0,0,float(GetScreenWidth()),float(GetScreenHeight())},{},0,WHITE);
        if(applyGamma) EndShaderMode();
    }
    auto view=currentView();
    Rectangle hud{view.x,view.y,width*view.scale,height*view.scale};
    DrawTexturePro(frameTexture,{0,0,float(width),float(height)},hud,{},0,WHITE);
    if(panel) drawOptions();
    if(panel || !CheckCollisionPointRec(pointer,hud)) drawPointer();
    if(finishScreen(false) && capture) {
        capture=false;
        rlDrawRenderBatchActive();
        int w=GetRenderWidth(),h=GetRenderHeight();
        Image screen{rlReadScreenPixels(w,h),w,h,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        if(screen.data) {
            std::string path=TextFormat("ScreenShot/DarkEden3D_%lld_%d.png",
                static_cast<long long>(std::time(nullptr)),int(GetTime()*1000)%1000);
            try {
                savingScreen=std::async(std::launch::async,saveScreen,screen,path);
            } catch(const std::system_error&) {
                if(!saveScreen(screen,path)) TraceLog(LOG_WARNING,"Screenshot PNG write failed");
            }
        }
    }
    EndDrawing();
    SwapScreenBuffer();
    updateSettings();
    return true;
}

}
