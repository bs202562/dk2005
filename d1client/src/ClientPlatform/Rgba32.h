#pragma once

#include <cstdint>

namespace Rgba32 {

using Byte = std::uint8_t;
using Word = std::uint16_t;

struct Pixel
{
    Byte r, g, b, a;
};
static_assert(sizeof(Pixel) == 4, "RGBA8 must be tightly packed");

inline Pixel expand(Word v)
{
    const int r = v >> 11, g = (v >> 5) & 63, b = v & 31;
    return {Byte((r << 3) | (r >> 2)), Byte((g << 2) | (g >> 4)),
            Byte((b << 3) | (b >> 2)), 255};
}

inline Word pack(Pixel c)
{
    return Word((c.r >> 3) << 11 | (c.g >> 2) << 5 | (c.b >> 3));
}

inline Byte alpha32(unsigned value)
{
    return value >= 32 ? 255 : Byte((value * 255 + 16) / 32);
}

inline Pixel blend(Pixel src, Pixel dst)
{
    // The client composites onto an opaque canvas. Keep intermediate channels at 8 bits.
    const auto mix = [src](int s, int d) {
        return Byte((s * src.a + d * (255 - src.a) + 127) / 255);
    };
    return {mix(src.r, dst.r), mix(src.g, dst.g), mix(src.b, dst.b), 255};
}

inline Pixel darken(Pixel c, unsigned bits)
{
    if (bits > 8) bits = 8;
    return {Byte(c.r >> bits), Byte(c.g >> bits), Byte(c.b >> bits), c.a};
}

// Existing GDI, hit tests and direct WORD writers see a synchronized 565 mirror.
// A changed word denotes a legacy write. Never truncate an unchanged 32-bit pixel.
inline Pixel resolve(Pixel c, Word mirror)
{
    return pack(c) == mirror && c.a ? c : expand(mirror);
}

} // namespace Rgba32
