#include "Frame32.h"
#include "MZLib/zlib.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace Sprite32 {

bool dimensions(unsigned w, unsigned h)
{
    return w && h && w <= 16384 && h <= 16384 && w * h <= MaxPixels;
}

Key fingerprint(const Source& src)
{
    // Content keys allow patches and split packs to coexist. No dependency on
    // filenames, object addresses or a specific edition of the data files.
    Key hash = 14695981039346656037ull;
    auto add = [&](unsigned v) { hash = (hash ^ v) * 1099511628211ull; };
    add(unsigned(src.kind));
    add(src.width);
    add(src.height);
    const bool bytes = src.kind == Kind::PalAlpha || src.kind == Kind::PalColor;
    for (auto row : src.rows)
    {
        add(row.length);
        auto p = static_cast<const Byte*>(row.data);
        unsigned count = row.length * (bytes ? 1 : 2);
        while (count >= 4)
        {
            std::uint32_t v;
            std::memcpy(&v, p, 4);
            add(v);
            p += 4;
            count -= 4;
        }
        while (count--) add(*p++);
    }
    return hash;
}

// A byte-sized run in old EffectScreen packs can wrap at 256. Use the
// independent row byte count to disambiguate, never cross a row boundary.
static int wrappedRun(const Byte* data, unsigned length, unsigned width)
{
    if (length < 259 || width < 256) return -1;
    for (int wrap = -1; wrap < data[0]; ++wrap)
    {
        unsigned pos = 1, x = 0;
        int r = 0;
        for (; r < data[0] && pos + 2 <= length; ++r)
        {
            unsigned n = data[pos + 1] + (wrap == r ? 256 : 0);
            x += data[pos] + n;
            pos += 2 + n;
        }
        if (pos == length && r == data[0] && (wrap < 0 || x <= width)) return wrap;
    }
    return -1;
}

template<class T>
static bool decode(Row row, unsigned width, Kind kind, Pixel* dest)
{
    if (!row.data || !row.length) return false;
    const auto data = static_cast<const T*>(row.data);
    unsigned pos = 0, x = 0;
    if (kind == Kind::Palette)
    {
        if (row.length != width) return false;
        // The one-byte palette size leaves its WORD entries unaligned on disk.
        for (; x < width; ++x)
        {
            Word color;
            std::memcpy(&color, static_cast<const Byte*>(row.data) + x * 2, 2);
            dest[x] = expand(color);
        }
        return true;
    }
    const unsigned runs = data[pos++];
    const int wrap = kind == Kind::PalColor ?
        wrappedRun(static_cast<const Byte*>(row.data), row.length, width) : -1;
    for (unsigned r = 0; r < runs; ++r)
    {
        if (pos + 2 > row.length) return false;
        x += data[pos++];
        if (kind == Kind::Indexed)
        {
            const unsigned n = data[pos++];
            if (pos + n >= row.length) return false;
            for (unsigned i = 0; i < n; ++i)
            {
                const unsigned ref = data[pos++];
                if (x < width) dest[x++] = {Byte(ref >> 8), Byte(ref), Dye, 0};
            }
        }
        const unsigned count = data[pos++] + (wrap == int(r) ? 256 : 0);
        const unsigned step = kind == Kind::Shadow ? 0 :
            (kind == Kind::Alpha || kind == Kind::PalAlpha ? 2 : 1);
        if (pos + count * step > row.length) return false;
        // Some original Effect.spk runs contain padding outside the frame
        // (e.g. frame 170). Consume the entire run but clip the visible part.
        const unsigned visible = x < width ? (std::min)(count, width - x) : 0;
        for (unsigned i = 0; i < visible; ++i)
        {
            Pixel c{0, 0, 0, 255};
            switch (kind)
            {
            case Kind::Shadow: break;
            case Kind::PalAlpha:
            case Kind::PalColor:
                c = {Byte(data[pos + step - 1]), kind == Kind::PalAlpha ?
                    alpha32(data[pos]) : Byte(255), Pal, 0};
                break;
            case Kind::Alpha:
                c = expand(data[pos + 1]);
                c.a = alpha32(data[pos] >> 8);
                if (!c.a) c = {};
                break;
            default: c = expand(data[pos]); break;
            }
            dest[x++] = c;
            pos += step;
        }
        pos += (count - visible) * step;
    }
    return pos == row.length;
}

bool convert(const Source& src, Frame& out)
{
    if (!dimensions(src.width, src.height) || src.rows.size() != src.height) return false;
    out.assign(src.width * src.height, Pixel{});
    const bool bytes = src.kind == Kind::PalAlpha || src.kind == Kind::PalColor;
    for (unsigned y = 0; y < src.height; ++y)
    {
        auto dest = out.data() + y * src.width;
        auto fn = bytes ? decode<Byte> : decode<Word>;
        if (!fn(src.rows[y], src.width, src.kind, dest)) return false;
    }
    if (src.kind == Kind::Color || src.kind == Kind::Indexed || src.kind == Kind::Alpha)
        restoreGradients(out, src.width);
    return true;
}

// Recover sub-step values only within low-contrast ramps. Limit each change
// to half a source quantization interval. Never bleed into holes, dye masks,
// other sprites, or across a silhouette. Read from an immutable source.
void restoreGradients(Frame& frame, unsigned width)
{
    if (!width || frame.size() % width) return;
    const auto input = frame;
    for (size_t i = 0; i < input.size(); ++i)
    {
        const auto p = input[i];
        if (!p.a || (!p.r && !p.g && !p.b) || (p.r == 255 && p.g == 255 && p.b == 255))
            continue;
        int r = 0, g = 0, b = 0, count = 2;
        const auto sample = [&](Pixel q) {
            if (q.a != p.a || std::abs(p.r - q.r) > 17 ||
                std::abs(p.g - q.g) > 13 || std::abs(p.b - q.b) > 17) return;
            r += q.r - p.r;
            g += q.g - p.g;
            b += q.b - p.b;
            ++count;
        };
        if (i % width) sample(input[i - 1]);
        if ((i + 1) % width) sample(input[i + 1]);
        if (i >= width) sample(input[i - width]);
        if (i + width < input.size()) sample(input[i + width]);
        const auto adjust = [count](int v, int delta, int limit) {
            if (!v || v == 255) return Byte(v);
            const int rounded = (std::abs(delta) + count / 2) / count;
            return Byte(v + (delta < 0 ? -1 : 1) * (std::min)(limit, rounded));
        };
        frame[i] = {adjust(p.r,r,4), adjust(p.g,g,2), adjust(p.b,b,4), p.a};
    }
}

Archive::~Archive()
{
    if (file) std::fclose(file);
}

bool Archive::open(const char* path, unsigned format)
{
    if (file) std::fclose(file);
    records.clear();
    file = nullptr;
    if (fopen_s(&file, path, "rb") != 0) return false;
    unsigned magic, count;
    std::uint64_t index;
    if (std::fread(&magic, 4, 1, file) != 1 || magic != format ||
        std::fread(&count, 4, 1, file) != 1 || count > 2000000 ||
        std::fread(&index, 8, 1, file) != 1 || index < 16 ||
        _fseeki64(file, 0, SEEK_END) || index > std::uint64_t(_ftelli64(file)) ||
        count * sizeof(Record) != std::uint64_t(_ftelli64(file)) - index ||
        _fseeki64(file, index, SEEK_SET)) return false;

    std::unordered_map<Key, Record> valid;
    for (unsigned i = 0; i < count; ++i)
    {
        Record rec;
        if (std::fread(&rec, sizeof rec, 1, file) != 1 ||
            rec.offset < 16 || rec.offset > index || !rec.pixels || rec.pixels > MaxPixels ||
            !rec.length || rec.length > index - rec.offset ||
            rec.length > compressBound(rec.pixels * 4) || !valid.emplace(rec.key,rec).second)
            return false;
    }
    records.swap(valid);
    return true;
}

bool Archive::read(Key key, unsigned pixels, Frame& out)
{
    const auto found=records.find(key);
    if (found==records.end() || pixels!=found->second.pixels || pixels>MaxPixels) return false;
    out.resize(pixels);
    return unpack(key,pixels,reinterpret_cast<Byte*>(out.data()),pixels*sizeof(Pixel));
}

bool Archive::readMask(Key key, unsigned pixels, std::vector<Byte>& mask)
{
    if (!pixels || pixels>MaxPixels) return false;
    mask.resize(pixels+3); // material IDs followed by head X, top + 16 and chest X
    if (unpack(key,pixels,mask.data(),pixels+3)) return true;
    mask.clear();
    return false;
}

bool Archive::unpack(Key key, unsigned pixels, Byte* out, unsigned bytes)
{
    const auto it = records.find(key);
    if (it == records.end() || pixels != it->second.pixels) return false;
    const auto rec = it->second;
    std::vector<Byte> packed(rec.length);
    if (_fseeki64(file, rec.offset, SEEK_SET) ||
        std::fread(packed.data(), 1, packed.size(), file) != packed.size()) return false;
    uLongf length = bytes;
    return uncompress(out,&length,packed.data(),rec.length)==Z_OK && length==bytes;
}

} // namespace Sprite32
