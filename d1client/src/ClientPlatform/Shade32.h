#pragma once
#include "Rgba32.h"

namespace Rgba32 {

// The original light scale is 0..32. Eight fractional bits keep gradients
// intact between light samples and until the final rounding per channel.
inline Pixel shade(Pixel p, unsigned level)
{
    if (level >= 32 * 256) return p;
    const auto scale = [level](unsigned v) { return Byte((v * level + 4096) >> 13); };
    return {scale(p.r),scale(p.g),scale(p.b),p.a};
}

} // namespace Rgba32
