#include "RaylibSpriteSource.h"
#include <cstring>

#include "ClientPlatform/FrameBuffer.h"
#include "SpriteLib/CSpritePack.h"
#include "SpriteLib/CIndexSpritePack.h"
#include "SpriteLib/CShadowSprite.h"
#include "SpriteLib/Draw32.h"

struct SpriteSource::Pack
{
    CSpritePack sprites;
    CIndexSpritePack indexed;
    CShadowSpritePack shadows;
    CTypePack<CAlphaSpritePal> alpha;
    CTypePack<CSpritePal> screen;
    MPalettePack palettes;
    int count = 0;
};

SpriteSource::SpriteSource()
{
    CFrameBuffer::InitMask(true);
    CIndexSprite::SetColorSet();
}
SpriteSource::~SpriteSource() = default;

bool SpriteSource::Open(const char* path)
{
    auto pack = std::make_unique<Pack>();
    const std::string file(path);
    const auto dir = file.substr(0, file.find_last_of("\\/") + 1);
    const auto name = file.c_str() + dir.size();
    const auto ext = std::strrchr(name,'.');
    if (!ext) return false;

    if (!_stricmp(ext, ".ispk"))
    {
        if (!pack->indexed.LoadFromFileRunning(path, true)) return false;
        pack->count = pack->indexed.GetSize();
    }
    else if (!_stricmp(ext, ".sspk"))
    {
        if (!pack->shadows.LoadFromFileRunning(path)) return false;
        pack->count = pack->shadows.GetSize();
    }
    else if (!_stricmp(name, "effectscreen.spk"))
    {
        if (!pack->palettes.LoadFromFileRunning((dir+"EffectScreen.ppk").c_str()) ||
            !pack->screen.LoadFromFileRunning(path)) return false;
        pack->count = pack->screen.GetSize();
    }
    else if (!_stricmp(name, "effect.aspk"))
    {
        if (!pack->palettes.LoadFromFileRunning((dir+"Effect.ppk").c_str()) ||
            !pack->alpha.LoadFromFileRunning(path)) return false;
        pack->count = pack->alpha.GetSize();
    }
    else if (!_stricmp(ext, ".spk"))
    {
        if (!pack->sprites.LoadFromFileRunning(path, true)) return false;
        pack->count = pack->sprites.GetSize();
    }
    if (!pack->count) return false;
    m_pack = std::move(pack);
    return true;
}

int SpriteSource::Count() const { return m_pack ? m_pack->count : 0; }

int SpriteSource::Colors() const
{
    if (!m_pack) return 0;
    return m_pack->indexed.GetSize() ? MAX_COLORSET : m_pack->palettes.GetSize();
}

bool SpriteSource::Read(int index, int& width, int& height, std::vector<Rgba32::Pixel>& pixels, int color)
{
    if (index < 0 || index >= Count() || color < 0 || (Colors() && color >= Colors()))
        return false;
    auto& pack = *m_pack;
    const auto id = WORD(index);
    const auto read = [&](auto& sprite, auto&... pal) {
        width = sprite.GetWidth();
        height = sprite.GetHeight();
        return Sprite32::preview(sprite,pixels,pal...);
    };
    if (pack.indexed.GetSize())
    {
        CIndexSprite::SetUsingColorSet(color, (color + 15) % MAX_COLORSET);
        return read(pack.indexed[id]);
    }
    if (pack.shadows.GetSize()) return read(pack.shadows[id]);
    if (pack.alpha.GetSize()) return read(pack.alpha[id], pack.palettes[WORD(color)]);
    if (pack.screen.GetSize()) return read(pack.screen[id], pack.palettes[WORD(color)]);
    return read(pack.sprites[id]);
}
