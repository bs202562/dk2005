#include "Art4Renderer.h"
#include <rlgl.h>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>

namespace ClientPlatform {
namespace {

struct Atlas
{
    Image atlas;
    explicit Atlas(int size) : atlas(GenImageColor(size,size,BLACK)) {}
    ~Atlas() { UnloadImage(atlas); }
    bool add(const char* name,int x,int y,int w,int h)
    {
        char file[128];
        std::snprintf(file,sizeof(file),"HD/%s.png",name);
        Image img=LoadImage(file);
        if (!IsImageValid(img)) return false;
        ImageDraw(&atlas,img,{0,0,float(img.width),float(img.height)},
                  {float(x),float(y),float(w),float(h)},WHITE);
        UnloadImage(img);
        return true;
    }
};

bool shaderReady(Shader s)
{
    return IsShaderValid(s) && s.id!=rlGetShaderIdDefault();
}

Rectangle rect(int width,int height)
{
    return {0,0,float(width),float(height)};
}

} // namespace

bool Art4Renderer::load()
{
    attempted=true;
    if (std::getenv("DK_CLASSIC") || !FileExists("HD/subpixel.bin")) return false;
    std::array<float,352*4> weights;
    std::ifstream file("HD/subpixel.bin",std::ios::binary);
    if (!file.read(reinterpret_cast<char*>(weights.data()),sizeof(weights))) return false;
    for (float v:weights) if (!std::isfinite(v)) return false;
    predict=LoadShader(nullptr,"HD/predict.fs");
    resolve=LoadShader(nullptr,"HD/resolve.fs");
    if (!shaderReady(predict) || !shaderReady(resolve)) return false;
    const int k=GetShaderLocation(predict,"k[0]");
    if (k<0) return false;
    SetShaderValueV(predict,k,weights.data(),SHADER_UNIFORM_VEC4,352);
    {
        Atlas a(2048);
        if (!a.add("earth",0,0,1024,1024) || !a.add("masonry",1024,0,1024,1024) ||
            !a.add("regalia",0,1024,1024,1024) || !a.add("arcana",1024,1024,1024,1024)) return false;
        materials=LoadTextureFromImage(a.atlas);
        if (!IsTextureValid(materials)) return false;
        GenTextureMipmaps(&materials);
        SetTextureFilter(materials,TEXTURE_FILTER_TRILINEAR);
    }
    {
        Atlas a(4096);
        if (!a.add("title",0,0,1448,1086) || !a.add("cathedral",1448,0,1448,1086) ||
            !a.add("party",2900,0,1080,1368)) return false;
        for (int i=0;i<6;i++)
        {
            char name[16];
            std::snprintf(name,sizeof(name),"npc%d",i);
            if (!a.add(name,(i%3)*1088,1400+(i/3)*1344,1088,i==5?1320:1344)) return false;
        }
        if (!a.add("hero0",3272,1400,800,532) || !a.add("hero1",3272,1932,800,532) ||
            !a.add("hero2",3272,2464,800,532)) return false;
        if (!a.add("buttons",3272,3000,810,486) || !a.add("relics",3272,3500,396,396)) return false;
        if (!a.add("pets",3672,3500,420,280)) return false;
        paintings=LoadTextureFromImage(a.atlas);
        if (!IsTextureValid(paintings)) return false;
        SetTextureFilter(paintings,TEXTURE_FILTER_BILINEAR);
    }
    TraceLog(LOG_INFO,"HD4: loaded 4x network, 16 materials, two backgrounds and 104 portraits");
    ready=true;
    return true;
}

void Art4Renderer::releaseTargets()
{
    if (patches.id) UnloadRenderTexture(patches);
    if (image.id) UnloadRenderTexture(image);
    if (mask.id) UnloadTexture(mask);
    patches={}; image={}; mask={};
}

void Art4Renderer::close()
{
    releaseTargets();
    if (shaderReady(predict)) UnloadShader(predict);
    if (shaderReady(resolve)) UnloadShader(resolve);
    if (materials.id) UnloadTexture(materials);
    if (paintings.id) UnloadTexture(paintings);
    *this={};
}

bool Art4Renderer::draw(Texture2D frame, const Art4::Sample* maskData)
{
    if (!maskData || frame.width>2048 || frame.height>2048) return false;
    if (!attempted && !load())
        TraceLog(LOG_WARNING,"HD4: using classic RGBA output");
    if (!ready) return false;
    const int w=frame.width,h=frame.height;
    if (mask.width!=w || mask.height!=h)
    {
        releaseTargets();
        mask=LoadTextureFromImage({const_cast<Art4::Sample*>(maskData),w,h,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8});
        patches=LoadRenderTexture(2*w,2*h);
        image=LoadRenderTexture(4*w,4*h);
        if (!IsTextureValid(mask) || !IsRenderTextureValid(patches) || !IsRenderTextureValid(image))
        {
            releaseTargets();
            ready=false;
            return false;
        }
        SetTextureFilter(image.texture,TEXTURE_FILTER_BILINEAR);
    }
    else UpdateTexture(mask,maskData);

    SetTextureFilter(frame,TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(frame,TEXTURE_WRAP_CLAMP);
    BeginTextureMode(patches);
    rlDisableColorBlend(); // the fourth channel stores a prediction, not opacity
    BeginShaderMode(predict);
    DrawTexturePro(frame,rect(w,h),rect(w*2,h*2),{},0,WHITE);
    EndShaderMode();
    rlEnableColorBlend();
    EndTextureMode();

    BeginTextureMode(image);
    BeginShaderMode(resolve);
    SetShaderValueTexture(resolve,GetShaderLocation(resolve,"prediction"),patches.texture);
    SetShaderValueTexture(resolve,GetShaderLocation(resolve,"mask"),mask);
    SetShaderValueTexture(resolve,GetShaderLocation(resolve,"materials"),materials);
    SetShaderValueTexture(resolve,GetShaderLocation(resolve,"paintings"),paintings);
    SetShaderValue(resolve,GetShaderLocation(resolve,"gain"),&gain,SHADER_UNIFORM_VEC3);
    SetShaderValue(resolve,GetShaderLocation(resolve,"bias"),&bias,SHADER_UNIFORM_VEC3);
    DrawTexturePro(frame,rect(w,h),rect(w*4,h*4),{},0,WHITE);
    EndShaderMode();
    EndTextureMode();
    return true;
}

}
