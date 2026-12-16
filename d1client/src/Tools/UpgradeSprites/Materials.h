#pragma once
#include "ClientPlatform/Art4.h"
#include "SpriteLib/Frame32.h"
#include <string>

namespace Art4 {

// Bake a stable, sprite-local material selection before lighting, compositing
// and dye changes. Keep the original coverage, including empty and palette runs.
inline Byte group(const std::string& file, bool ui, unsigned i, const Sprite32::Source& src)
{
    using Sprite32::Kind;
    if (src.kind==Kind::Shadow) return Shadow;
    if (file=="tile.spk") return Soil;
    if (file=="imageobject.spk" || file=="interactionobject.spk") return Masonry;
    if (file=="title.spk" && i==0 && src.width==800 && src.height==600) return Title;
    if (file=="title_1024.spk" && i==0 && src.width==1024 && src.height==768) return Cathedral;
    if (file=="titlemenudefault.spk" && i<4) return Byte(Button+i);
    if (file=="titlemenuselect.spk" && i<4) return Byte(Button+4+i);
    if (file=="skillicon.spk" && src.width==36 && src.height==36) return Byte(Skill+(i/96)%4);
    if (i<9 && (file=="face.spk" || file=="facemake.spk" || file=="faceparty.spk")) return Byte(Party+i);
    if (file=="petface.spk" && i<5) return Byte(133+i);
    if (file=="npcface.spk" && i>0 && i<=90) return Byte(Npc+i-1);
    if (file.find("effect")!=std::string::npos || file=="weather.spk" ||
        src.kind==Kind::PalAlpha || src.kind==Kind::PalColor) return Arcane;
    if (file.find("item")!=std::string::npos || file.find("icon")!=std::string::npos) return Icon;
    if (ui || file=="ui.spk") return Interface;
    return Body;
}

inline Byte material(Byte kind, Rgba32::Pixel p)
{
    const int r=p.r,g=p.g,b=p.b;
    if (!p.a && !p.b) return None;
    if (kind==Soil)
    {
        if (g>b*1.13 && g>=r*.92) return Grass;
        if (r>b+9) return Soil;
        return b>r+6 || g>110 ? Slabs : Road;
    }
    if (kind==Masonry)
    {
        if (g>r*1.05 && g>b+6) return Grass;
        if (r>b+14 && r>g+6) return Timber;
        return b>r+9 ? Slate : g<48 ? Iron : Masonry;
    }
    if (kind==Body)
    {
        if (!p.a && p.b==Sprite32::Dye) return Dye;
        if (r>g+8 && g>b && b>r*.48 && r>72) return Skin;
        if (r>g && g>b+20 && r>95) return Gold;
        if (g>87 && std::abs(r-b)<23) return Steel;
        return r>g+6 && r>b+6 && r<100 ? Leather : Cloth;
    }
    return kind;
}

inline void bake(const Sprite32::Frame& frame, Byte kind, std::vector<Byte>& mask)
{
    mask.resize(frame.size());
    for (size_t i=0;i<frame.size();++i) mask[i]=material(kind,frame[i]);
}
} // namespace Art4
