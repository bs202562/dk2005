#pragma once
#include <cstdint>
#include <vector>

namespace Sprite32 {

// Frame data may be paged out of the original pack and the same object
// reused for another frame. A handle is reset with the RLE rows.
struct Handle
{
    std::uint64_t key = 0;
    std::vector<unsigned short> lengths;
};

} // namespace Sprite32
