#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>
#include "vfstream.h"

namespace Sprite32 {

// Some local expansions shipped a longer index than the actual RLE file.
// Preserve frame IDs. Only bridge a single missing block when *every*
// subsequent physical record starts at the predicted corrected offset.
bool alignPack(const char* path, int* offsets, unsigned count)
{
    if (!count || !offsets) return true;
    const char* ext = std::strrchr(path,'.');
    if (!ext || (_stricmp(ext,".ispk") && _stricmp(ext,".sspk"))) return true;
    const int bytes = iovfs_base::get_vfs()->GetFileSize(path);
    if (bytes <= 0 || offsets[count-1] < bytes) return true;

    FILE* input = nullptr;
    if (fopen_s(&input,path,"rb") != 0) return false;
    std::unique_ptr<FILE,decltype(&std::fclose)> file(input,std::fclose);
    unsigned short declared;
    if (std::fread(&declared,2,1,file.get()) != 1 || declared != count) return false;
    std::vector<int> physical;
    std::vector<unsigned short> row(65535);
    int pos = 2;
    while (pos < bytes)
    {
        physical.push_back(pos);
        unsigned short size[2];
        if (bytes-pos < 4 || std::fread(size,2,2,file.get()) != 2) return false;
        pos += 4;
        if (!size[0] || !size[1]) continue;
        for (unsigned y = 0; y < size[1]; ++y)
        {
            unsigned short length;
            if (std::fread(&length,2,1,file.get()) != 1 || !length ||
                bytes-pos < 2 + length*2 || std::fread(row.data(),2,length,file.get()) != length)
                return false;
            pos += 2 + length*2;
        }
    }

    if (physical.empty() || physical.size() >= count) return false;
    const unsigned missing = count - unsigned(physical.size());
    unsigned first = 0;
    while (first < physical.size() && physical[first] == offsets[first]) ++first;
    if (!first) return false;
    // The first missing frame shares its start with the next physical frame.
    if (first < physical.size())
    {
        --first;
        const int delta = offsets[first+missing] - offsets[first];
        if (delta <= 0) return false;
        for (unsigned i=first; i<physical.size(); ++i)
            if (offsets[i+missing] - delta != physical[i]) return false;
    }
    for (unsigned i=first; i<count; ++i)
        offsets[i] = i < first+missing ? -1 : physical[i-missing];
    return true;
}

} // namespace Sprite32
