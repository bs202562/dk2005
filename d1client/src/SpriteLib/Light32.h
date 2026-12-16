#pragma once

class CPixelSurface;
class CFilter;

namespace Sprite32 {

void illuminate(CPixelSurface& surface, const CFilter& grid, const int* widths, const int* heights);

} // namespace Sprite32
