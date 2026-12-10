#pragma once

#include "vfstream.h"

// The old and new .inf layouts have no version header. Probe the complete
// layout before passing the stream to a loader that trusts its record lengths.
class ResourceTableReader
{
public:
    explicit ResourceTableReader(ivfstream& file) : m_file(file), m_start(file.tellg())
    {
        file.seekg(0, std::ios::end);
        m_end = file.tellg();
        Rewind();
    }

    void Rewind() { m_file.seekg(m_start); }
    int Remaining() const { return m_end - m_file.tellg(); }
    bool AtEnd() const { return m_end >= m_start && m_file.tellg() == m_end; }

    template<class T>
    bool Read(T& value)
    {
        if (Remaining() < static_cast<int>(sizeof(T)))
            return false;
        const int start = m_file.tellg();
        m_file.read(reinterpret_cast<char*>(&value), sizeof(T));
        return m_file.tellg() == start + sizeof(T);
    }

    bool Skip(unsigned int size)
    {
        const int remaining = Remaining();
        if (remaining < 0 || size > static_cast<unsigned int>(remaining))
            return false;
        m_file.seekg(size, std::ios::cur);
        return Remaining() == remaining - static_cast<int>(size);
    }

    bool SkipString()
    {
        unsigned int size;
        return Read(size) && Skip(size);
    }

private:
    ivfstream& m_file;
    const int m_start;
    int m_end = -1;
};
