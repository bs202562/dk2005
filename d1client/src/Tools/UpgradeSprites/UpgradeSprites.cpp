#include "SpriteLib/Frame32.h"
#include "MZLib/zlib.h"
#include "Materials.h"
#include "Actors.h"
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_set>

using namespace Sprite32;
namespace fs = std::filesystem;

namespace {

class Pack
{
    std::vector<Byte> data;
    size_t offset = 0;
    std::vector<unsigned> starts;

    const Byte* take(size_t n)
    {
        if (n > data.size() - offset) throw std::runtime_error("truncated record");
        auto p = data.data() + offset;
        offset += n;
        return p;
    }

    template<typename T> T next()
    {
        T result;
        std::memcpy(&result, take(sizeof(T)), sizeof(T));
        return result;
    }

public:
    unsigned count;

    Pack(const fs::path& path, bool useIndex)
    {
        std::ifstream input(path, std::ios::binary | std::ios::ate);
        if (!input || input.tellg() < 2 || input.tellg() > 512 * 1024 * 1024)
            throw std::runtime_error("invalid pack size");
        data.resize(size_t(input.tellg()));
        input.seekg(0);
        if (!input.read(reinterpret_cast<char*>(data.data()), data.size()))
            throw std::runtime_error("could not read pack");
        count = next<Word>();
        // Some UI packs contain abandoned records between active sprites.
        // Follow the same index as the client, including the last Item.ispk
        // frame which would otherwise be displaced by an unreferenced frame.
        std::ifstream index;
        if (useIndex) index.open(path.string()+"i",std::ios::binary);
        if (index.is_open())
        {
            Word size = 0;
            index.read(reinterpret_cast<char*>(&size),sizeof(size));
            starts.resize(size);
            if (size != count || !index.read(reinterpret_cast<char*>(starts.data()),size*4) ||
                (size && (starts.front() < 2 || starts.back() >= data.size())) ||
                !std::is_sorted(starts.begin(),starts.end()))
                throw std::runtime_error("invalid UI sprite index: " + path.string());
        }
    }

    size_t remaining() const { return data.size() - offset; }

    Source read(Kind kind, unsigned i)
    {
        if (!starts.empty()) offset = starts.at(i);
        Source src{kind};
        if (kind == Kind::Palette)
        {
            src.width = next<Byte>();
            src.height = 1;
            src.rows.push_back({take(src.width * 2), src.width});
            return src;
        }
        const bool pal = kind == Kind::PalColor || kind == Kind::PalAlpha;
        const unsigned bytes = pal ? next<unsigned>() : 0;
        src.width = next<Word>();
        src.height = next<Word>();
        if (src.width && src.height && !dimensions(src.width,src.height))
            throw std::runtime_error("invalid dimensions");
        if (!pal && (!src.width || !src.height)) return src;
        src.rows.reserve(src.height);
        const auto first = take(bytes);
        unsigned used = 0;
        for (unsigned y = 0; y < src.height; ++y)
        {
            const unsigned n = next<Word>();
            if (!pal) src.rows.push_back({take(n * 2), n});
            else
            {
                if (n > bytes - used) throw std::runtime_error("bad row offset");
                src.rows.push_back({first + used, n});
                used += n;
            }
        }
        if (used != bytes) throw std::runtime_error("bad row lengths");
        return src;
    }
};

struct Writer
{
    std::ofstream out;
    std::unordered_set<Key> keys;
    std::vector<Record> records;
    unsigned packs = 0, entries = 0, empty = 0;

    bool hd;
    unsigned format;
    std::uint64_t pixels=0;
    unsigned groups[256]{}, fitted=0;
    explicit Writer(const fs::path& path, bool details)
        : hd(details),format(details ? MaterialFormat : Format)
    {
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(path, std::ios::binary | std::ios::trunc);
        out.write("                ", 16);
    }

    void add(const Source& src, const std::string& name, bool ui, unsigned i,const Art4::Poses& poses)
    {
        ++entries;
        if (!src.width || !src.height) { ++empty; return; }
        const auto key = fingerprint(src);
        if (!keys.insert(key).second) return;
        Frame frame;
        if (!convert(src, frame)) throw std::runtime_error("invalid RLE");
        const Byte group=Art4::group(name,ui,i,src);
        ++groups[group];
        pixels+=frame.size();
        std::vector<Byte> mask;
        if (hd)
        {
            Art4::bake(frame,group,mask);
            mask.resize(frame.size()+3);
            if (i<poses.size() && Art4::registerPose(poses[i],src.width,src.height,mask))
                ++fitted;
        }
        const unsigned length = hd ? unsigned(mask.size()) : unsigned(frame.size())*sizeof(Pixel);
        const auto* data=hd ? mask.data() : reinterpret_cast<Byte*>(frame.data());
        uLongf size = compressBound(length);
        std::vector<Byte> compressed(size);
        if (compress2(compressed.data(), &size, data,
                      length, Z_BEST_SPEED) != Z_OK)
            throw std::runtime_error("compression failed");
        records.push_back({key, std::uint64_t(out.tellp()), size, unsigned(frame.size())});
        out.write(reinterpret_cast<char*>(compressed.data()), size);
    }

    void finish()
    {
        if (records.empty()) throw std::runtime_error("no image data");
        std::uint64_t index = out.tellp();
        const unsigned count = unsigned(records.size());
        out.write(reinterpret_cast<const char*>(records.data()), count * sizeof(Record));
        out.seekp(0);
        out.write(reinterpret_cast<const char*>(&format), 4);
        out.write(reinterpret_cast<const char*>(&count), 4);
        out.write(reinterpret_cast<const char*>(&index), 8);
        out.close();
    }
};

std::string lower(std::string s)
{
    for (auto& ch : s) if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    return s;
}

void process(Writer& writer, fs::path dir, bool supplemental)
{
    if (!fs::exists(dir)) return;
    for (const auto& entry : fs::directory_iterator(dir))
    {
        if (!entry.is_regular_file()) continue;
        const auto path = entry.path();
        const auto ext = lower(path.extension().string());
        const auto name = lower(path.filename().string());
        Kind kind;
        if (name == "effectscreen.spk") kind = Kind::PalColor;
        else if (ext == ".spk") kind = Kind::Color;
        else if (ext == ".ispk") kind = Kind::Indexed;
        else if (ext == ".sspk") kind = Kind::Shadow;
        else if (ext == ".aspk" && lower(dir.filename().string()) == "image") kind = Kind::PalAlpha;
        else if (ext == ".ppk") kind = Kind::Palette;
        else continue;
        const bool ui=lower(dir.filename().string())=="spk";
        Pack pack(path,ui);
        const auto poses=writer.hd && !ui ? Art4::poses(path,name,pack.count) : Art4::Poses{};
        for (unsigned i = 0; i < pack.count; ++i)
        {
            // A supplemental release can have an incomplete tail. Never
            // synthesize entries or accept a partial row as a valid frame.
            if (supplemental && !pack.remaining())
            {
                std::cerr << path << " ends after " << i << " complete entries, "
                    << pack.count-i << " declared entries absent.\n";
                break;
            }
            try { writer.add(pack.read(kind,i),name,ui,i,poses); }
            catch (const std::exception& error)
            {
                throw std::runtime_error(path.string() + " frame " + std::to_string(i) + ": " + error.what());
            }
        }
        if (pack.remaining()) std::cout << path << " has " << pack.remaining()
                                        << " bytes after its declared entries\n";
        ++writer.packs;
        std::cout << path << " " << pack.count << std::endl;
    }
}

} // namespace

int main(int argc, char** argv)
{
    try
    {
        if (argc < 3 || argc > 4)
        {
            std::cerr << "Usage: UpgradeSprites <Data directory> <output.d32|output.hd4> [additional Data directory]\n";
            return 2;
        }
        const fs::path root = argv[1], target = argv[2];
        const auto extension=lower(target.extension().string());
        if (extension!=".hd4" && extension!=".d32") throw std::runtime_error("expected .hd4 or .d32");
        const auto temp = target.string() + ".tmp";
        Writer writer(temp,extension==".hd4");
        process(writer, root / "Image",false);
        process(writer, root / "Ui" / "spk",false);
        if (argc == 4)
        {
            const fs::path extra = argv[3];
            process(writer,extra / "Image",true);
            process(writer,extra / "Ui" / "spk",true);
        }
        writer.finish();
        {
            Archive check;
            if (!check.open(temp.c_str(),writer.format) || check.size() != writer.records.size())
                throw std::runtime_error("index verification failed");
            Frame frame;
            std::vector<Byte> mask;
            for (const auto& record : writer.records)
                if (!(writer.hd ? check.readMask(record.key, record.pixels, mask) :
                                  check.read(record.key, record.pixels, frame)))
                    throw std::runtime_error("frame verification failed");
        }
        fs::rename(temp, target);
        if (writer.hd)
        {
            std::cout<<"Directional layers: "<<writer.fitted<<std::endl;
            for (int i=0;i<256;++i)
                if (writer.groups[i]) std::cout<<"Group "<<i<<" frames "<<writer.groups[i]<<'\n';
            std::cout<<"Logical pixels: "<<writer.pixels<<"   4x pixels: "<<writer.pixels*16<<'\n';
        }
        std::cout << "Verified " << writer.packs << " packs, " << writer.entries
            << " entries, " << writer.empty << " empty, " << writer.records.size()
            << (writer.hd ? " distinct HD4 masks, " : " distinct RGBA32 records, ") << fs::file_size(target) << " bytes.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
