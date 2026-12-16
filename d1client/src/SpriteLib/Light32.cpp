#include <vector>
#include "Light32.h"
#include "CFilter.h"
#include "ClientPlatform/PixelSurface.h"
#include "ClientPlatform/Shade32.h"

namespace Sprite32 {
namespace {

struct Sample
{
    int a, b, weight;
};

// Cells are not all the same size. Interpolate between their actual centers
// in half-pixel coordinates and extend the edge samples to the screen border.
std::vector<Sample> axis(int size, int cells, const int* spans)
{
    std::vector<Sample> samples(size);
    int a = 0, center = spans[0];
    for (int i = 0; i < size; ++i)
    {
        const int pos = i*2 + 1;
        while (a+1 < cells && pos > center + spans[a] + spans[a+1])
        {
            center += spans[a] + spans[a+1];
            ++a;
        }
        if (pos <= center || a+1 == cells)
            samples[i] = {a,a,0};
        else
        {
            const int step = spans[a] + spans[a+1];
            samples[i] = {a,a+1,((pos-center)*256 + step/2)/step};
        }
    }
    return samples;
}

} // namespace

void illuminate(CPixelSurface& surface, const CFilter& grid, const int* widths, const int* heights)
{
    if (!widths || !heights || grid.IsNotInit() || !grid.GetWidth() || !grid.GetHeight()) return;
    auto* pixels = surface.Canvas32();
    if (!pixels) return;
    const auto cols = axis(surface.GetWidth(),grid.GetWidth(),widths);
    const auto rows = axis(surface.GetHeight(),grid.GetHeight(),heights);
    auto* mirror = static_cast<WORD*>(surface.GetSurfacePointer());
    const int stride = surface.GetSurfacePitch()/sizeof(WORD);
    for (const auto y : rows)
    {
        const auto* top = grid.GetFilter(WORD(y.a));
        const auto* bottom = grid.GetFilter(WORD(y.b));
        for (int i = 0; i < surface.GetWidth(); ++i)
        {
            const auto x = cols[i];
            const int upper = top[x.a]*(256-x.weight) + top[x.b]*x.weight;
            const int lower = bottom[x.a]*(256-x.weight) + bottom[x.b]*x.weight;
            const int level = (upper*(256-y.weight) + lower*y.weight + 128) >> 8;
            pixels[i] = Rgba32::shade(Rgba32::resolve(pixels[i],mirror[i]),level);
            mirror[i] = Rgba32::pack(pixels[i]);
        }
        pixels += surface.GetWidth();
        mirror += stride;
    }
}

} // namespace Sprite32
