//////////////////////////////////////////////////////////////////////////////
// Filename    : OptionInfo.cpp
// Written By  : 김성민
// Description :
//////////////////////////////////////////////////////////////////////////////

#include "OptionInfo.h"
#include "DB.h"
#include "StringStream.h"
#include "ItemInfo.h"
#include <algo.h>

//////////////////////////////////////////////////////////////////////////////
// global varible initialization
//////////////////////////////////////////////////////////////////////////////
OptionInfoManager * g_pOptionInfoManager = NULL;


//////////////////////////////////////////////////////////////////////////////
// class OptionInfo member methods
//////////////////////////////////////////////////////////////////////////////

OptionInfo::OptionInfo()
{
	m_OptionType      = 0;
	m_OptionClass     = OPTION_MAX;
	m_HName           = "";
	m_Level           = 0;
	m_Ratio           = 0;
}

OptionInfo::~OptionInfo()
{
}

string OptionInfo::toString() const
{
	StringStream msg;
	msg << "OptionInfo("
		<< "Type:"  << (int)m_OptionType
		<< "Class:" << (int)m_OptionClass
		<< "HName:" << m_HName
		<< "Level:" << (int)m_Level
		<< "Ratio:" << (int)m_Ratio
		<< ")";
	return msg.toString();

}

//////////////////////////////////////////////////////////////////////////////
// class OptionInfoSet
//////////////////////////////////////////////////////////////////////////////

OptionInfoSet::OptionInfoSet()
{
}

OptionInfoSet::~OptionInfoSet()
{
	m_OptionTypes.clear();
}

// 지정된 레벨에 따라서 맵에다 옵션 타입을 집어넣는다.
void OptionInfoSet::addOptionType(uint level, int type)
{
	hash_map<uint, int>::iterator itr = m_OptionTypes.find(level);

	if (itr != m_OptionTypes.end())
	{
		cout << "OptionInfoSet::addOptionType() : duplicated" << endl;
		return;
	}

	m_OptionTypes[level] = type;
}

// 지정된 최소, 최대 레벨에 따라, 그 범위 안의 옵션을 벡터에다 집어넣는다.
void OptionInfoSet::getPossibleOptionTypes(uint minLevel, uint maxLevel, vector<int>& rOptionVector)
{
	hash_map<uint, int>::iterator itr = m_OptionTypes.begin();
	for (; itr != m_OptionTypes.end(); itr++)
	{
		uint level = itr->first;
		if (minLevel <= level && level <= maxLevel)
		{
			int OType = itr->second;
			rOptionVector.push_back(OType);
		}
	}
}

string OptionInfoSet::toString(void) const
{
	StringStream msg;

	msg << "OptionInfoSet(";

	hash_map<uint, int>::const_iterator itr = m_OptionTypes.begin();
	for (; itr != m_OptionTypes.end(); itr++)
		msg << (int)itr->first << ":" << (int)itr->second << ",";

	msg << ")";

	return msg.toString();
}



//////////////////////////////////////////////////////////////////////////////
// class OptionInfoManager member methods
//////////////////////////////////////////////////////////////////////////////

OptionInfoManager::OptionInfoManager()
{

	m_nOptionCount = 0;

}

OptionInfoManager::~OptionInfoManager()
{
	hash_map<int, OptionInfo*>::iterator itr = m_OptionInfos.begin();
	for (; itr != m_OptionInfos.end(); itr++)
	{
		OptionInfo* pInfo = itr->second;
		SAFE_DELETE(pInfo);
	}
}

void OptionInfoManager::init()
{
	load();
}

void OptionInfoManager::load()
{
	StringStream sql;
	sql << "SELECT OptionType, Class, HName, Ratio, OptionLevel FROM OptionInfo";

	Statement* pStmt   = g_pConnection->createStatement();
	Result*    pResult = pStmt->executeQuery(sql.toString());

	while (pResult->next())
	{
		OptionInfo* pInfo = new OptionInfo;
		int         i     = 0;

		pInfo->setType(pResult->getInt(++i));
		pInfo->setClass(pResult->getInt(++i));
		pInfo->setHName(pResult->getString(++i));
		pInfo->setRatio(pResult->getInt(++i));
		pInfo->setLevel(pResult->getInt(++i));

		addOptionInfo(pInfo);

		// 옵션 클래스에 따라서 알맞은 OptionInfoSet에다가 
		// level, type을 집어넣어준다.
		uint         OClass = pInfo->getClass();
		uint         level  = pInfo->getLevel();
		int type   = pInfo->getType();

		m_OptionInfoSet[OClass].addOptionType(level, type);

		//cout << pInfo->toString() << endl;
	}

	delete pStmt;
}

void OptionInfoManager::addOptionInfo(OptionInfo * pOptionInfo)
{
	hash_map<int, OptionInfo*>::iterator itr = m_OptionInfos.find(pOptionInfo->getType());

	if (itr != m_OptionInfos.end())
	{
		cout << "OptionInfoManager::addOptionInfo() : duplicated" << endl;
		return;
	}

	m_OptionInfos[pOptionInfo->getType()] = pOptionInfo;
}

OptionInfo* OptionInfoManager::getOptionInfo( int OptionType )
{
	hash_map<int, OptionInfo*>::iterator itr = m_OptionInfos.find(OptionType);

	if (itr == m_OptionInfos.end())
	{
		cout << "OptionInfoManager::getOptionInfo() : no such element" << endl;
		return NULL;
	}

	return itr->second;
}

vector<int> OptionInfoManager::getPossibleOptionVector(int IClass, uint minLevel, uint maxLevel)
{
	vector<int> temp;

	switch (IClass)
	{
		// WEAPON
		case ITEM_CLASS_BLADE:
		case ITEM_CLASS_SWORD:
		case ITEM_CLASS_SG:
		case ITEM_CLASS_SMG:
		case ITEM_CLASS_AR:
		case ITEM_CLASS_SR:
		case ITEM_CLASS_CROSS:
		case ITEM_CLASS_MACE:
			m_OptionInfoSet[OPTION_STR].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DEX].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_INT].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP_STEAL].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP_STEAL].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_TOHIT].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DAMAGE].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DURABILITY].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_ATTACK_SPEED].getPossibleOptionTypes(minLevel, maxLevel, temp);
			break;
		// ARMOR
		case ITEM_CLASS_HELM:
		case ITEM_CLASS_COAT:
		case ITEM_CLASS_TROUSER:
		case ITEM_CLASS_SHOES:
		case ITEM_CLASS_GLOVE:
		case ITEM_CLASS_BELT:
		case ITEM_CLASS_SHIELD:
		case ITEM_CLASS_VAMPIRE_COAT:
			m_OptionInfoSet[OPTION_STR].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DEX].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_INT].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DEFENSE].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_PROTECTION].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DURABILITY].getPossibleOptionTypes(minLevel, maxLevel, temp);
			break;
		// ACCESSORY
		case ITEM_CLASS_RING:
		case ITEM_CLASS_BRACELET:
		case ITEM_CLASS_NECKLACE:
		case ITEM_CLASS_VAMPIRE_RING:
		case ITEM_CLASS_VAMPIRE_BRACELET:
		case ITEM_CLASS_VAMPIRE_NECKLACE:
			m_OptionInfoSet[OPTION_STR].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DEX].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_INT].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP_STEAL].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP_STEAL].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_HP_REGEN].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_MP_REGEN].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_TOHIT].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DAMAGE].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DEFENSE].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_PROTECTION].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_DURABILITY].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_POISON].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_ACID].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_CURSE].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_BLOOD].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_VISION].getPossibleOptionTypes(minLevel, maxLevel, temp);
			m_OptionInfoSet[OPTION_ATTACK_SPEED].getPossibleOptionTypes(minLevel, maxLevel, temp);
			break;

		default:
			break;
	}

	return temp;
}

