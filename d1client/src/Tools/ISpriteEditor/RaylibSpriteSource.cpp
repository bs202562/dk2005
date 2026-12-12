#include "RaylibSpriteSource.h"

#include "ClientPlatform/FrameBuffer.h"
#include "SpriteLib/CSpritePack.h"
#include "SpriteLib/CSprite565.h"

struct SpriteSource::Pack
{
    CSpritePack sprites;
    std::string path;
    std::string indexPath;
};

SpriteSource::SpriteSource() { CFrameBuffer::InitMask(true); }
SpriteSource::~SpriteSource() = default;

bool SpriteSource::Open(const char* path)
{
    auto pack = std::make_unique<Pack>();
    pack->path = path;
    pack->indexPath = pack->path + 'i';
    if (!pack->sprites.LoadFromFileRunning(path, true) || pack->sprites.GetSize() == 0)
        return false;
    m_pack = std::move(pack);
    return true;
}

int SpriteSource::Count() const { return m_pack ? m_pack->sprites.GetSize() : 0; }

bool SpriteSource::Read(int index, int& width, int& height, std::vector<std::uint16_t>& pixels)
{
    if (index < 0 || index >= Count())
        return false;

    auto& pack = m_pack->sprites;
    if (!pack.LoadFromFilePart(index, index) &&
        !pack.LoadFromFileData(index, index, m_pack->path.c_str(), m_pack->indexPath.c_str()))
        return false;

    auto* sprite = dynamic_cast<CSprite565*>(&pack.Get(index));
    if (!sprite)
        return false;
    width = sprite->GetWidth();
    height = sprite->GetHeight();
    if (width <= 0 || height <= 0 || width > 4096 || height > 4096)
        return false;
    pixels.assign(static_cast<std::size_t>(width) * height, 0);
    sprite->Blt(pixels.data(), width * sizeof(std::uint16_t));
    return true;
}
