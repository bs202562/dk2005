#pragma once

#include "ClientPlatform/Rgba32.h"
#include <vector>
#include <cstdio>
#include <unordered_map>

namespace Sprite32 {

using namespace Rgba32;
using Key = std::uint64_t;
using Frame = std::vector<Pixel>;
enum class Kind : Byte { Color, Indexed, Shadow, Alpha, PalColor, PalAlpha, Palette };

// Transparent space is all zero. Indirect pixels carry a dye slot/ramp or
// palette index/opacity in the invisible RGB channels until the draw call.
// This keeps each frame reusable across characters, costumes and skill colors.
constexpr Byte Dye = 1, Pal = 2;

struct Row
{
    const void* data;
    unsigned length;  // bytes for paletted effects, words otherwise
};

struct Source
{
    Kind kind;
    unsigned width, height;
    std::vector<Row> rows;
};

constexpr unsigned MaxPixels = 4096 * 4096;
bool dimensions(unsigned width, unsigned height);
Key fingerprint(const Source& src);
bool convert(const Source& src, Frame& out);
void restoreGradients(Frame& frame, unsigned width);

struct Record
{
    Key key;
    std::uint64_t offset;
    std::uint32_t length, pixels;
};

constexpr unsigned Format = 0x01323344; // D32, version 1

constexpr unsigned MaterialFormat = 0x01344448; // HD4, version 1

class Archive
{
public:
    Archive() = default;
    Archive(const Archive&) = delete;
    Archive& operator=(const Archive&) = delete;
    ~Archive();
    bool open(const char* path, unsigned format=Format);
    bool readMask(Key key, unsigned pixels, std::vector<Byte>& mask);
    bool read(Key key, unsigned pixels, Frame& frame);
    size_t size() const { return records.size(); }
private:
    bool unpack(Key key, unsigned pixels, Byte* out, unsigned bytes);
    std::FILE* file = nullptr;
    std::unordered_map<Key, Record> records;
};

} // namespace Sprite32
