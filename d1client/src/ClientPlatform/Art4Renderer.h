#pragma once
#include "Art4.h"
#include <raylib.h>

namespace ClientPlatform {

struct Art4Renderer
{
    Shader predict{}, resolve{};
    RenderTexture2D patches{}, image{};
    Texture2D mask{}, materials{}, paintings{};
    bool attempted=false, ready=false;
    Vector3 gain{1,1,1}, bias{};

    bool load();
    bool draw(Texture2D frame, const Art4::Sample* maskData);
    void close();
private:
    void releaseTargets();
};
}
