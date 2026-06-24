//////////////////////////////////////////////////////////////////////////////
// Filename    : OptionInfo.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "OptionInfo.h"
#include "DB.h"

OptionInfoManager g_OptionInfoManager;

//////////////////////////////////////////////////////////////////////////////
// class OptionInfo member methods
//////////////////////////////////////////////////////////////////////////////
OptionInfo::OptionInfo()
{
	m_Type = 0;
	m_Name = "";
};

//////////////////////////////////////////////////////////////////////////////
// class OptionInfoManager member methods
//////////////////////////////////////////////////////////////////////////////
OptionInfoManager::OptionInfoManager()
{
}

OptionInfoManager::~OptionInfoManager()
{
	hash_map<int, OptionInfo*>::iterator itr = m_TypeMap.begin();
	for (; itr != m_TypeMap.end(); itr++)
	{
		SAFE_DELETE(itr->second);
	}

	m_TypeMap.clear();
	m_NameMap.clear();
}

void OptionInfoManager::load(void)
{
	Statement* pStmt = g_pConnection->createStatement();
	Result* pResult = pStmt->executeQuery("SELECT OptionType, Nickname FROM OptionInfo");

	while (pResult->next())
	{
		OptionInfo* pOptionInfo = new OptionInfo;
		pOptionInfo->setType(pResult->getInt(1));
		pOptionInfo->setName(pResult->getString(2));
		addOptionInfo(pOptionInfo);
	}

	SAFE_DELETE(pStmt);
}

OptionInfo* OptionInfoManager::getOptionInfo(int type) const
{
	hash_map<int, OptionInfo*>::const_iterator itr = m_TypeMap.find(type);
	if (itr == m_TypeMap.end()) return NULL;
	return itr->second;
}

OptionInfo* OptionInfoManager::getOptionInfo(const string& name) const
{
	hash_map<string, OptionInfo*>::const_iterator itr = m_NameMap.find(name);
	if (itr == m_NameMap.end()) return NULL;
	return itr->second;
}

void OptionInfoManager::addOptionInfo(OptionInfo* pOptionInfo)
{
	hash_map<int, OptionInfo*>::iterator    itr1 = m_TypeMap.find(pOptionInfo->getType());
	hash_map<string, OptionInfo*>::iterator itr2 = m_NameMap.find(pOptionInfo->getName());

	if (itr1 == m_TypeMap.end() && itr2 == m_NameMap.end())
	{
		m_TypeMap[pOptionInfo->getType()] = pOptionInfo;
		m_NameMap[pOptionInfo->getName()] = pOptionInfo;
	}
}
