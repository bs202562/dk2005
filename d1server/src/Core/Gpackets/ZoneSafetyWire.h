#pragma once

namespace ZoneSafetyWire
{
constexpr unsigned int MaxDimension = 256;
constexpr unsigned int MaxBytes = MaxDimension * MaxDimension / 2;

constexpr unsigned int header(unsigned int zone, unsigned int width, unsigned int height)
{
    return zone | ((width - 1) << 16) | ((height - 1) << 24);
}

constexpr unsigned int zone(unsigned int value) { return value & 0xffff; }
constexpr unsigned int width(unsigned int value) { return ((value >> 16) & 0xff) + 1; }
constexpr unsigned int height(unsigned int value) { return (value >> 24) + 1; }
constexpr unsigned int bytes(unsigned int value) { return (width(value) * height(value) + 1) / 2; }

// Keep the four race/common protection flags, without the separate no-PK flag.
constexpr unsigned int encode(unsigned int flags) { return (flags & 7) | ((flags & 16) >> 1); }
constexpr unsigned int decode(unsigned int nibble) { return (nibble & 7) | ((nibble & 8) << 1); }
}
