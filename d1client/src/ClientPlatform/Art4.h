#pragma once
#include "Rgba32.h"

namespace Art4 {
using Rgba32::Byte;
// Values are shared by the offline material masks, sprite compositor and resolve.fs.
enum Material : Byte
{
    None, Soil, Road, Grass, Slabs, Slate, Masonry, Timber, Iron,
    Leather, Steel, Cloth, Gold, Fire, Mist, Sparks, Arcane,
    Skin, Interface, Icon, Shadow, Dye, Body,
    Skill = 24, Title = 32, Cathedral, Party, Npc = Party+9,
    Head = 140, Chest = 188, Button = 236
};

struct Sample
{
    Byte x, y, z, id;
};
static_assert(sizeof(Sample)==4, "RGBA8 texture");

inline Sample sample(Byte id, int x, int y, int width, int height, int tileX, int tileY)
{
    if (id>=Party && id<Npc) return {Byte(x),Byte(y),Byte(width),id};
    if (id>=Title)
    {
        // Exact sprite-space position, independent of clipping and window origin.
        const int u=(x*4096+width/2)/width, v=(y*4096+height/2)/height;
        return {Byte(u),Byte(v),Byte((u>>8)|((v>>8)<<4)),id};
    }
    if (id>=Soil && id<=Iron)
    {
        x+=tileX;
        y+=tileY;
    }
    return {Byte(x),Byte(y),0,id};
}
} // namespace Art4
