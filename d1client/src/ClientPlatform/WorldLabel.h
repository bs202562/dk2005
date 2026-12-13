#pragma once
#include <vector>
#include <string>

namespace World3D {
// Build a glyph mask for an existing Chinese client string, on cache miss.
bool RasterizeName(const std::string& text,int& width,int& height,std::vector<unsigned char>& rgba);
}
