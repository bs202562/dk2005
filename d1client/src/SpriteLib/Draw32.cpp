#include <algorithm>
#include <list>
#include <cstdlib>
#include "Draw32.h"
#include "CAlphaSprite.h"
#include "CIndexSprite.h"
#include "CShadowSprite.h"
#include "CSprite.h"
#include "CFilter.h"

namespace Sprite32 {
namespace {

Kind type(CSprite&)         { return Kind::Color; }
Kind type(CIndexSprite&)    { return Kind::Indexed; }
Kind type(CAlphaSprite&)    { return Kind::Alpha; }
Kind type(CShadowSprite&)   { return Kind::Shadow; }
Kind type(CSpritePal&)      { return Kind::PalColor; }
Kind type(CAlphaSpritePal&) { return Kind::PalAlpha; }

template<class T>
unsigned length(T& sprite, unsigned y)
{
    return y < sprite.image32.lengths.size() ? sprite.image32.lengths[y] : 0;
}
unsigned length(CSpritePal& sprite, unsigned y) { return sprite.GetLineLength(WORD(y)); }
unsigned length(CAlphaSpritePal& sprite, unsigned y) { return sprite.GetLineLength(WORD(y)); }

// Keep only recently drawn frames in this Win32 process. No sprite pointers
// are retained, and content keys survive zone changes and pack reloading.
class Cache
{
    using Order = std::list<Key>;
    struct Item { Frame frame; std::vector<Byte> mask; Order::iterator position; };
    Archive archive, masks;
    std::unordered_map<Key, Item> entries;
    Order order;
    size_t bytes = 0;
public:
    Cache()
    {
        archive.open("Sprites.d32");
        if (!std::getenv("DK_CLASSIC")) masks.open("Sprites.hd4",MaterialFormat);
    }

    const Byte* mask(Key key) const
    {
        const auto it=entries.find(key);
        return it!=entries.end() && !it->second.mask.empty() ? it->second.mask.data() : nullptr;
    }

    const Frame* find(Key key)
    {
        auto it = entries.find(key);
        if (it == entries.end()) return nullptr;
        order.splice(order.begin(), order, it->second.position);
        return &it->second.frame;
    }

    const Frame* load(Key& key, const Source& src)
    {
        if (!key) key = fingerprint(src);
        if (auto frame = find(key)) return frame;
        Frame decoded;
        if (!archive.read(key, src.width * src.height, decoded) && !convert(src, decoded))
            return nullptr;
        std::vector<Byte> materials;
        if (masks.size()) masks.readMask(key,unsigned(decoded.size()),materials);
        bytes += decoded.size() * sizeof(Pixel)+materials.size();
        while (bytes > 48 * 1024 * 1024 && !order.empty())
        {
            auto it = entries.find(order.back());
            bytes -= it->second.frame.size() * sizeof(Pixel)+it->second.mask.size();
            entries.erase(it);
            order.pop_back();
        }
        order.push_front(key);
        return &entries.emplace(key, Item{std::move(decoded), std::move(materials), order.begin()}).first->second.frame;
    }
};

Cache& cache()
{
    static Cache instance;
    return instance;
}

template<class T> const Frame* acquire(T& sprite)
{
    if (sprite.IsNotInit() || !dimensions(sprite.GetWidth(), sprite.GetHeight())) return nullptr;
    auto& key = sprite.image32.key;
    if (key)
        if (auto frame = cache().find(key)) return frame;

    Source src{type(sprite), sprite.GetWidth(), sprite.GetHeight()};
    src.rows.reserve(src.height);
    for (unsigned y = 0; y < src.height; ++y)
    {
        const auto n = length(sprite,y);
        if (!n) return nullptr; // procedural sprites have no pack row lengths
        src.rows.push_back({sprite.GetPixelLine(WORD(y)), n});
    }
    return cache().load(key,src);
}

struct Palette
{
    Pixel colors[256]{};
    explicit Palette(const MPalette* pal)
    {
        if (!pal || !pal->GetSize()) return;
        Source src{Kind::Palette, pal->GetSize(), 1, {{&(*pal)[0], pal->GetSize()}}};
        Key key = 0;
        if (const auto frame = cache().load(key, src))
            std::copy(frame->begin(), frame->end(), colors);
    }
};

Pixel ramp(int set, unsigned grade)
{
    if (set < 0 || set >= MAX_COLORSET || grade >= MAX_COLORGRADATION) return {};
    return CIndexSprite::ColorSet32[set][grade];
}

Pixel material(Pixel p, const Palette& pal, int tint = -1)
{
    if (!p.a)
    {
        if (p.b == Dye)
            return ramp(tint < 0 ? CIndexSprite::GetUsingColorSet(p.r) : tint, p.g);
        if (p.b == Pal)
        {
            auto c = pal.colors[p.r];
            if (c.a) c.a = p.g;
            return c;
        }
        return {};
    }
    if (tint >= 0)
    {
        const unsigned value = (p.r >> 3) + (p.g >> 3) + (p.b >> 3);
        return ramp(tint, CIndexSprite::ColorToGradation[(std::min)(value, MAX_COLOR_TO_GRADATION - 1u)]);
    }
    return p;
}

int effect(bool pal)
{
    for (int i = 0; i < CSpriteSurface::MAX_EFFECT; ++i)
    {
        if (pal ? CSpriteSurface::s_pMemcpyPalEffectFunction == CSpriteSurface::s_pMemcpyPalEffectFunctionTable[i]
                : CSpriteSurface::s_pMemcpyEffectFunction == CSpriteSurface::s_pMemcpyEffectFunctionTable[i])
            return i;
    }
    return -1;
}

Pixel applyEffect(int fx, Pixel s, Pixel d, int value)
{
    using S = CSpriteSurface;
    const auto channel = [=](int a, int b) -> Byte {
        switch (fx)
        {
        case S::EFFECT_DARKER: return Byte((a * b + 127) / 255);
        case S::EFFECT_LIGHTEN: return Byte((std::max)(a,b));
        case S::EFFECT_DARKEN: return Byte((std::min)(a,b));
        case S::EFFECT_COLOR_DODGE: return Byte((std::min)(255, (b * 256) / (256 - a)));
        case S::EFFECT_SCREEN:
        case S::EFFECT_SCREEN_ALPHA: return Byte(255 - ((255 - a) * (255 - b) + 127) / 255);
        case S::EFFECT_DODGE_BURN: return Byte((b * (255 - a) + 127) / 255);
        case S::EFFECT_DIFFERENT: return Byte(std::abs(a - b));
        case S::EFFECT_GRAY_SCALE:
        case S::EFFECT_GRAY_SCALE_VARIOUS:
        {
            int gray = (s.r + s.g + s.b) / 3;
            if (fx == S::EFFECT_GRAY_SCALE) return Byte(gray);
            return Byte(gray + (a - gray) * (std::max)(0,(std::min)(value,32)) / 32);
        }
        default: return Byte(a);
        }
    };
    return {channel(s.r,d.r), channel(s.g,d.g), channel(s.b,d.b),
            fx == S::EFFECT_SCREEN_ALPHA ? alpha32(value) : s.a};
}

template<class T>
bool previewFrame(T& sprite, Frame& out, const MPalette* palette = nullptr)
{
    Palette pal(palette);
    const auto src = acquire(sprite);
    if (!src) return false;
    out.resize(src->size());
    std::transform(src->begin(),src->end(),out.begin(),[&](Pixel p) { return material(p,pal); });
    return true;
}

} // namespace

bool preview(CSprite& s, Frame& out) { return previewFrame(s,out); }
bool preview(CIndexSprite& s, Frame& out) { return previewFrame(s,out); }
bool preview(CShadowSprite& s, Frame& out) { return previewFrame(s,out); }
bool preview(CAlphaSprite& s, Frame& out) { return previewFrame(s,out); }
bool preview(CSpritePal& s, Frame& out, const MPalette& p) { return previewFrame(s,out,&p); }
bool preview(CAlphaSpritePal& s, Frame& out, const MPalette& p) { return previewFrame(s,out,&p); }

template<class T>
bool draw(CSpriteSurface& surface, POINT origin, T& sprite, Mode mode, int value, const MPalette* palette)
{
    if (sprite.IsNotInit() || !sprite.GetWidth() || !sprite.GetHeight()) return true;
    if (!surface.Is565()) return false;
    const int width = sprite.GetWidth(), height = sprite.GetHeight();
    const int stride = surface.GetWidth(), rows = surface.GetHeight();
    const bool clip = mode != Mode::NoClip;
    const int left = clip ? (std::max)(0,surface.GetClipLeft()) : 0;
    const int top = clip ? (std::max)(0,surface.GetClipTop()) : 0;
    const int right = clip ? (std::min)(stride,surface.GetClipRight()) : stride;
    const int bottom = clip ? (std::min)(rows,surface.GetClipBottom()) : rows;
    if (origin.x >= right || origin.y >= bottom || origin.x <= left-width || origin.y <= top-height)
        return true;

    using S = CSpriteSurface;
    const int fx = mode == Mode::Effect ? effect(palette != nullptr) : -1;
    const int dyeFx = mode == Mode::Effect && type(sprite) == Kind::Indexed ? CIndexSprite::CurrentEffect() : fx;
    // The legacy outline, dissolve and mesh effects restart at a gap or a
    // change between a dye run and a direct color run.
    const auto runBased = [](int f) {
        return f == S::EFFECT_SIMPLE_OUTLINE || f == S::EFFECT_WIPE_OUT || f == S::EFFECT_NET;
    };
    const bool spans = runBased(fx) || runBased(dyeFx);
    if (mode == Mode::Effect) value = S::s_Value1;
    auto* filter = mode == Mode::Filter ? CSprite::GetFilter() : nullptr;
    if (mode == Mode::Filter && (!filter || filter->IsNotInit())) return true;

    Palette pal(palette);
    const auto* frame = acquire(sprite);
    // Only procedural sprites with no source rows need the legacy renderer.
    // A malformed packed row must not reach an unchecked scanline routine.
    if (!frame) return !sprite.image32.lengths.empty() || palette != nullptr;
    auto* canvas = surface.Canvas32();
    if (!canvas) return true;
    auto* mirror = static_cast<WORD*>(surface.GetSurfacePointer());
    const int pitch = surface.GetSurfacePitch() / sizeof(WORD);
    const int x0 = (std::max)(left, int(origin.x)), y0 = (std::max)(top, int(origin.y));
    const int x1 = (std::min)(right,int(origin.x)+width), y1 = (std::min)(bottom,int(origin.y)+height);
    const bool shadow = type(sprite) == Kind::Shadow;
    const auto* materials=cache().mask(sprite.image32.key);
    auto* dst=materials || surface.MaterialData() ? surface.Materials() : nullptr;
    const int tileX=surface.TerrainX(), tileY=surface.TerrainY();
    for (int y = y0; y < y1; ++y)
    {
        const auto* row = frame->data() + (y - origin.y) * width;
        const int fy = y - origin.y - CSprite::s_Y;
        const auto* mask = filter && fy >= 0 && fy < filter->GetHeight() ? filter->GetFilter(WORD(fy)) : nullptr;
        int begin = x0, end = x0;
        for (int x = x0; x < x1; ++x)
        {
            const int sx = x - origin.x;
            const int mx = sx - CSprite::s_X;
            if (mask && mx >= 0 && mx < filter->GetWidth() && !mask[mx]) continue;
            const auto data = row[sx];
            if (!data.a && !data.b) continue;
            const bool dyed = !data.a && data.b == Dye;
            const int op = dyed ? dyeFx : fx;
            if (spans && runBased(op))
            {
                if (x >= end)
                {
                    begin = x;
                    end = x + 1;
                    while (end < x1)
                    {
                        const auto next = row[end - origin.x];
                        if ((!next.a && !next.b) || (!next.a && next.b == Dye) != dyed) break;
                        ++end;
                    }
                }
                if (op == S::EFFECT_SIMPLE_OUTLINE && x != begin && (dyed || x != end-1)) continue;
                if (op == S::EFFECT_NET && (x-begin) % (1 + (std::max)(0,(std::min)(width,value)))) continue;
                if (op == S::EFFECT_WIPE_OUT)
                {
                    const int n = end - begin;
                    const int skip = n * (std::max)(0,(std::min)(64,value)) / 64;
                    const int start = begin + (n - skip) / 2;
                    if (x >= start && x < start + skip) continue;
                }
            }
            const bool tint = mode == Mode::Tint || op == S::EFFECT_GRADATION;
            Pixel c = material(data, pal, tint ? value : -1);
            if (!c.a) continue;
            auto& target = canvas[y*stride+x];
            auto& word = mirror[y*pitch+x];
            if (mode == Mode::Alpha) c.a = alpha32(value);
            if (mode == Mode::Channels && unsigned(value) < 6)
            {
                const auto m = CFrameBuffer::s_wMASK_RGB[value];
                if (!(m & 0xf800)) c.r = 0;
                if (!(m & 0x07e0)) c.g = 0;
                if (!(m & 0x001f)) c.b = 0;
            }
            if (mode == Mode::Darkness || (mode == Mode::Filter && value))
                c = darken(shadow ? resolve(target, word) : c, value);
            if (op >= 0) c = applyEffect(op, c, resolve(target, word), value);
            if (dst && !shadow && c.a>=48)
            {
                Byte id=materials ? materials[(y-origin.y)*width+sx] : Art4::None;
                // Evaluate palette-dependent materials after the original dye and FX tables.
                if (id==Art4::Dye)
                    id=c.r>c.b+43 && c.g>c.b+29 ? Art4::Gold :
                       c.g>104 && std::abs(c.r-c.b)<29 ? Art4::Steel : Art4::Cloth;
                if (id==Art4::Arcane)
                    id=c.r>c.b+24 ? (c.g>128 ? Art4::Sparks : Art4::Fire) :
                       c.b>c.r+9 ? Art4::Mist : Art4::Arcane;
                if (id>=Art4::Title && (id<Art4::Head || id>=Art4::Button) && (c.a!=255 || (mode!=Mode::Normal && mode!=Mode::NoClip)))
                    id=Art4::Interface;
                // Retain the title below the cut-outs of the eight new button states.
                if (id>=Art4::Button && id<Art4::Button+8 && dst[y*stride+x].id==Art4::Title)
                    id+=8;
                if (id>=Art4::Head && id<Art4::Button && (mode==Mode::Normal || mode==Mode::NoClip))
                {
                    const Byte* anchor=materials+width*height;
                    dst[y*stride+x]={Byte(128+sx-anchor[id<Art4::Chest ? 0 : 2]),
                        Byte(16+y-origin.y-anchor[1]),Byte((c.r*27+c.g*61+c.b*12)/100),id};
                }
                else dst[y*stride+x]=Art4::sample(id>=Art4::Head && id<Art4::Button ? Art4::Body : id,
                    sx,y-origin.y,width,height,tileX,tileY);
            }
            target = c.a == 255 ? c : blend(c, resolve(target,word));
            word = pack(target);
        }
    }
    return true;
}

#define INSTANTIATE(T) template bool draw<T>(CSpriteSurface&, POINT, T&, Mode, int, const MPalette*);
INSTANTIATE(CSprite)
INSTANTIATE(CIndexSprite)
INSTANTIATE(CShadowSprite)
INSTANTIATE(CAlphaSprite)
INSTANTIATE(CAlphaSpritePal)
INSTANTIATE(CSpritePal)
#undef INSTANTIATE

} // namespace Sprite32
