#pragma once
#include "Frame32.h"
#include "CSpriteSurface.h"

namespace Sprite32 {

enum class Mode { Normal, Alpha, Darkness, Tint, Channels, Effect, Filter, NoClip };

template<class T>
bool draw(CSpriteSurface& surface, POINT origin, T& sprite, Mode mode = Mode::Normal,
          int value = 0, const MPalette* palette = nullptr);

bool preview(CSprite& sprite, Frame& out);
bool preview(CIndexSprite& sprite, Frame& out);
bool preview(CShadowSprite& sprite, Frame& out);
bool preview(CAlphaSpritePal& sprite, Frame& out, const MPalette& palette);
bool preview(CSpritePal& sprite, Frame& out, const MPalette& palette);
bool preview(CAlphaSprite& sprite, Frame& out);

} // namespace Sprite32
