#include "SpkManager.h"

//---------------------------------------------------------------------------
// Open File
//---------------------------------------------------------------------------
bool FileOpenBinary(const char* filename, std::ifstream& file)
{
	if (file.is_open())
	{
		file.close();
	}

	file.open(filename, std::ios::binary | std::ios::in);

	if (!file.is_open())
	{
		return false;
	}

	return true;
}

// Implement FileUtils
SpkManager* SpkManager::s_sharedSpkManager = nullptr;

SpkManager* SpkManager::getInstance() {
	if (s_sharedSpkManager == nullptr)
	{
		s_sharedSpkManager = new SpkManager();
	}
	return s_sharedSpkManager;
}

DWORD SpkManager::getSPKSize(std::string spkPath) {
	CSpritePack *tmpSpk = this->loadSPK(spkPath);

	return tmpSpk->GetSize();
}

//load spk
CSpritePack* SpkManager::loadSPK(std::string spkPath)
{
	// find cache
	std::map<std::string, CSpritePack*>::iterator it;
	it = m_SPKCache.find(spkPath);

	if (it != m_SPKCache.end()) {
		return (CSpritePack*)it->second;
	}

	CSpritePack *tmpSpk = new CSpritePack();
	LPCTSTR fullPath = ((LPCTSTR)spkPath.c_str());
	tmpSpk->LoadFromFile(fullPath);

	m_SPKCache.insert(make_pair(spkPath, tmpSpk));

	return tmpSpk;
}

CSprite565* SpkManager::loadSPKItem(std::string spkPath, int index)
{
	CSpritePack *tmpSpk = this->loadSPK(spkPath);

	CSprite& tmpSprite = tmpSpk->Get(index);
	CSprite565 *retSprite = dynamic_cast<CSprite565 *>(&tmpSprite);
	if (NULL != retSprite)
	{
		return retSprite;
	}

	return NULL;
}
