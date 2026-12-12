#pragma once

#include <cstdint>
#include <memory>
#include <vector>

class SpriteSource
{
public:
    SpriteSource();
    ~SpriteSource();
    bool Open(const char* path);
    int Count() const;
    bool Read(int index, int& width, int& height, std::vector<std::uint16_t>& pixels);

private:
    struct Pack;
    std::unique_ptr<Pack> m_pack;
};
