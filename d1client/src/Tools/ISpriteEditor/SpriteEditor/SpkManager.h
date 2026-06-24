#pragma once

#include "SpriteLib/SP.h"
#include "FrameLib/FR.h"

class SpkManager
{
public:
	static SpkManager* getInstance();

	// sprite lib
	DWORD getSPKSize(std::string spkPath);
	CSpritePack* loadSPK(std::string spkPath);
	CSprite565* loadSPKItem(std::string spkPath, int index);

protected:
	static SpkManager* s_sharedSpkManager;

private:
	std::map<std::string, CSpritePack*> m_SPKCache;
};