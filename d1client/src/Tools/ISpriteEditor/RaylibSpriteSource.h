#pragma once

#include "ClientPlatform/Rgba32.h"
#include <memory>
#include <vector>

class SpriteSource
{
public:
    SpriteSource();
    ~SpriteSource();
    bool Open(const char* path);
    int Count() const;
    int Colors() const;
    bool Read(int index, int& width, int& height, std::vector<Rgba32::Pixel>& pixels, int color = 0);

private:
    struct Pack;
    std::unique_ptr<Pack> m_pack;
};
