#pragma once

#include "Frame32.h"
#include "FrameHandle32.h"
#include "vfstream.h"

namespace Sprite32 {

// Keep the original scanlines available for picking, outlines and old WORD
// writers. Retain their exact lengths so the RGBA decoder can check each run.
inline bool loadRows(ivfstream& file, Word& width, Word& height, Word**& rows, Handle& handle)
{
    const auto read = [&file](void* p, int bytes) {
        file.read(static_cast<char*>(p),bytes);
        return file.gcount() == bytes;
    };
    Word w = 0, h = 0;
    width = height = 0;
    if (!read(&w,2) || !read(&h,2)) return false;
    if (!w || !h) return true;
    if (!dimensions(w,h)) return false;

    handle.lengths.resize(h);
    auto result = new Word*[h]{};
    for (unsigned y = 0; y < h; ++y)
    {
        auto& n = handle.lengths[y];
        if (read(&n,2) && n && n <= 1u + 6u * w + 8u)
        {
            result[y] = new Word[n];
            if (read(result[y],2*n)) continue;
        }
        for (unsigned i = 0; i <= y; ++i) delete[] result[i];
        delete[] result;
        handle = {};
        return false;
    }
    width = w;
    height = h;
    rows = result;
    return true;
}

} // namespace Sprite32
