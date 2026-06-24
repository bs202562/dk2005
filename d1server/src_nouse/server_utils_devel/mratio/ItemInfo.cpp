//////////////////////////////////////////////////////////////////////////////
// Filename    : ItemInfo.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "ItemInfo.h"
#include "DB.h"
#include "StringStream.h"

//////////////////////////////////////////////////////////////////////////////
// 전역 변수
//////////////////////////////////////////////////////////////////////////////
ItemInfoManager* g_pItemInfoManager = NULL;

//////////////////////////////////////////////////////////////////////////////
// utility function
//////////////////////////////////////////////////////////////////////////////

string getOptionName(int optionType)
{
	switch (optionType)
	{
		case  0: return "No Option";
		case  1: return "STR+1";
		case  2: return "STR+2";
		case  3: return "STR+3";
		case  4: return "STR+4";
		case  5: return "STR+5";
		case  6: return "DEX+1";
		case  7: return "DEX+2";
		case  8: return "DEX+3";
		case  9: return "DEX+4";
		case 10: return "DEX+5";
		case 11: return "INT+1";
		case 12: return "INT+2";
		case 13: return "INT+3";
		case 14: return "INT+4";
		case 15: return "INT+5";
		case 16: return "HP+3";
		case 17: return "HP+6";
		case 18: return "HP+9";
		case 19: return "HP+12";
		case 20: return "HP+15";
		case 21: return "MP+3";
		case 22: return "MP+6";
		case 23: return "MP+9";
		case 24: return "MP+12";
		case 25: return "MP+15";
		case 26: return "HPSTEAL+1%";
		case 27: return "HPSTEAL+2%";
		case 28: return "HPSTEAL+3%";
		case 29: return "MPSTEAL+1%";
		case 30: return "MPSTEAL+2%";
		case 31: return "MPSTEAL+3%";
		case 32: return "HPREGEN+1%";
		case 33: return "HPREGEN+3%";
		case 34: return "HPREGEN+5%";
		case 35: return "MPREGEN+1%";
		case 36: return "MPREGEN+3%";
		case 37: return "MPREGEN+5%";
		case 38: return "TOHIT+1";
		case 39: return "TOHIT+2";
		case 40: return "TOHIT+3";
		case 41: return "TOHIT+4";
		case 42: return "TOHIT+5";
		case 43: return "DEFENSE+1";
		case 44: return "DEFENSE+2";
		case 45: return "DEFENSE+3";
		case 46: return "DEFENSE+4";
		case 47: return "DEFENSE+5";
		case 48: return "DAMAGE+1";
		case 49: return "DAMAGE+2";
		case 50: return "DAMAGE+3";
		case 51: return "DAMAGE+4";
		case 52: return "DAMAGE+5";
		case 53: return "PROTECTION+1";
		case 54: return "PROTECTION+2";
		case 55: return "PROTECTION+3";
		case 56: return "PROTECTION+4";
		case 57: return "PROTECTION+5";
		case 58: return "DURABILITY+120%";
		case 59: return "DURABILITY+140%";
		case 60: return "DURABILITY+160%";
		case 61: return "DURABILITY+180%";
		case 62: return "DURABILITY+200%";
		case 63: return "POISON+5";
		case 64: return "POISON+10";
		case 65: return "POISON+15";
		case 66: return "ACID+5";
		case 67: return "ACID+10";
		case 68: return "ACID+15";
		case 69: return "CURSE+5";
		case 70: return "CURSE+10";
		case 71: return "CURSE+15";
		case 72: return "BLOOD+5";
		case 73: return "BLOOD+10";
		case 74: return "BLOOD+15";
		case 75: return "VISION+1";
		case 76: return "VISION+2";
		case 77: return "VISION+3";
		case 78: return "ATTACKSPEED+5";
		case 79: return "ATTACKSPEED+10";
		case 80: return "ATTACKSPEED+15";
		case 81: return "ATTACKSPEED+20";
		case 82: return "ATTACKSPEED+25";
		default:  return "Unknown";
	}
	return "Unknown";
}

//////////////////////////////////////////////////////////////////////////////
// class ItemInfo member methods
//////////////////////////////////////////////////////////////////////////////

string ItemInfo::toString(void) const
{
	StringStream msg;
	msg << "ItemInfo("
		<< ItemClass2String[m_ItemClass]
		<< ",Type:" << m_ItemType
		<< ",Name:" << m_Name
		<< ",Level:" << m_ItemLevel
		<< ",Ratio:" << m_Ratio
		<< ")";
	return msg.toString();
}

//////////////////////////////////////////////////////////////////////////////
// class ItemInfoSet member methods
//////////////////////////////////////////////////////////////////////////////
ItemInfoSet::ItemInfoSet(int IClass)
{
	m_ItemClass = IClass;
}

ItemInfoSet::~ItemInfoSet()
{
	hash_map<int, ItemInfo*>::iterator itr = m_Infos.begin();

	for (; itr != m_Infos.end(); itr++)
	{
		ItemInfo* pItemInfo = itr->second;
		SAFE_DELETE(pItemInfo);
	}

	m_Infos.clear();
}

void ItemInfoSet::load(void)
{
	StringStream sql;
	sql << "SELECT ItemType, ItemLevel, Ratio, Name FROM " << ItemClassTableName[m_ItemClass];

	Statement* pStmt   = g_pConnection->createStatement();
	Result*    pResult = pStmt->executeQuery(sql.toString());

	while (pResult->next())
	{
		ItemInfo* pItemInfo = new ItemInfo();

		pItemInfo->setItemClass(m_ItemClass);
		pItemInfo->setItemType(pResult->getInt(1));
		pItemInfo->setItemLevel(pResult->getInt(2));
		pItemInfo->setRatio(pResult->getInt(3));
		pItemInfo->setName(pResult->getString(4));

		addItemInfo(pItemInfo);
	}

	SAFE_DELETE(pStmt);
}

ItemInfo* ItemInfoSet::getItemInfo(int type)
{
	hash_map<int, ItemInfo*>::const_iterator itr = m_Infos.find(type);

	if (itr != m_Infos.end())
	{
		return itr->second;
	}

	cout << "ItemInfoSet::getItemInfo() : no such element" << endl;
	return NULL;
}

void ItemInfoSet::addItemInfo(ItemInfo* pItemInfo)
{
	hash_map<int, ItemInfo*>::iterator itr = m_Infos.find(pItemInfo->getItemType());

	if (itr == m_Infos.end())
	{
		m_Infos[pItemInfo->getItemType()] = pItemInfo;
	}
	else
	{
		cout << "ItemInfoSet::addItemInfo() : duplicated item info" << endl;
		return;
	}
}




//////////////////////////////////////////////////////////////////////////////
// class ItemInfoManager member methods
//////////////////////////////////////////////////////////////////////////////

ItemInfoManager::ItemInfoManager()
{
	init();
}

ItemInfoManager::~ItemInfoManager()
{
	hash_map<int, ItemInfoSet*>::iterator itr = m_InfoSets.begin();

	for (; itr != m_InfoSets.end(); itr++)
	{
		ItemInfoSet* pItemInfoSet = itr->second;
		SAFE_DELETE(pItemInfoSet);
	}

	m_InfoSets.clear();
}

void ItemInfoManager::init(void)
{
	m_PossibleItems.clear();

	m_PossibleItems.push_back(ITEM_CLASS_POTION);
	m_PossibleItems.push_back(ITEM_CLASS_MAGAZINE);
	m_PossibleItems.push_back(ITEM_CLASS_RING);
	m_PossibleItems.push_back(ITEM_CLASS_BRACELET);
	m_PossibleItems.push_back(ITEM_CLASS_NECKLACE);
	m_PossibleItems.push_back(ITEM_CLASS_COAT);
	m_PossibleItems.push_back(ITEM_CLASS_TROUSER);
	m_PossibleItems.push_back(ITEM_CLASS_SHOES);
	m_PossibleItems.push_back(ITEM_CLASS_SWORD);
	m_PossibleItems.push_back(ITEM_CLASS_BLADE);
	m_PossibleItems.push_back(ITEM_CLASS_SHIELD);
	m_PossibleItems.push_back(ITEM_CLASS_CROSS);
	m_PossibleItems.push_back(ITEM_CLASS_GLOVE);
	m_PossibleItems.push_back(ITEM_CLASS_HELM);
	m_PossibleItems.push_back(ITEM_CLASS_SG);
	m_PossibleItems.push_back(ITEM_CLASS_SMG);
	m_PossibleItems.push_back(ITEM_CLASS_AR);
	m_PossibleItems.push_back(ITEM_CLASS_SR);
	m_PossibleItems.push_back(ITEM_CLASS_BELT);
	m_PossibleItems.push_back(ITEM_CLASS_VAMPIRE_RING);
	m_PossibleItems.push_back(ITEM_CLASS_VAMPIRE_BRACELET);
	m_PossibleItems.push_back(ITEM_CLASS_VAMPIRE_NECKLACE);
	m_PossibleItems.push_back(ITEM_CLASS_VAMPIRE_COAT);
	m_PossibleItems.push_back(ITEM_CLASS_MACE);
}

void ItemInfoManager::load(void)
{
	ItemInfoSet* pItemInfoSet = NULL;

	for (int i=0; i<ITEM_CLASS_MAX; i++)
	{
		// 해골 같은 경우에는 정상적으로는 나올 수 없지만,
		// 디테일 트레져 안에서 나올 수 있다.
		if (i == ITEM_CLASS_SKULL)
		{
			cout << ItemClass2String[i] << " info loading begin..." << endl;

			pItemInfoSet = new ItemInfoSet(i);
			pItemInfoSet->load();
			addItemInfoSet(pItemInfoSet);

			cout << ItemClass2String[i] << " info loading end..." << endl;
		}
		else
		{
			if (canLoot(i))
			{
				cout << ItemClass2String[i] << " info loading begin..." << endl;

				pItemInfoSet = new ItemInfoSet(i);
				pItemInfoSet->load();
				addItemInfoSet(pItemInfoSet);

				cout << ItemClass2String[i] << " info loading end..." << endl;
			}
		}
	}
}

ItemInfoSet* ItemInfoManager::getItemInfoSet(int IClass)
{
	hash_map<int, ItemInfoSet*>::const_iterator itr = m_InfoSets.find(IClass);

	if (itr != m_InfoSets.end())
	{
		return itr->second;
	}

	cout << "ItemInfoManager::getItemInfoSet() : no such element (ItemClassIndex:" << IClass << ")" << endl;
	if (IClass <= ITEM_CLASS_MAX) cout << "ItemClass:" << ItemClass2String[IClass] << endl;
	return NULL;
}

ItemInfo* ItemInfoManager::getItemInfo(int IClass, int IType)
{
	ItemInfoSet* pInfoSet = getItemInfoSet(IClass);
	if (pInfoSet != NULL)
	{
		ItemInfo* pInfo = pInfoSet->getItemInfo(IType);
		if (pInfo != NULL) return pInfo;
		else
		{
			cout << "ItemInfoManager::getItemInfo() : no such info" << endl;
			return NULL;
		}
	}
	
	cout << "ItemInfoManager::getItemInfo() : no such infoset" << endl;
	return NULL;
}

void ItemInfoManager::addItemInfoSet(ItemInfoSet* pItemInfoSet)
{
	hash_map<int, ItemInfoSet*>::iterator itr = m_InfoSets.find(pItemInfoSet->getItemClass());

	if (itr == m_InfoSets.end())
	{
		m_InfoSets[pItemInfoSet->getItemClass()] = pItemInfoSet;
	}
	else
	{
		cout << "ItemInfoManager::addItemInfoSet() : duplicated item info" << endl;
		return;
	}
}

bool ItemInfoManager::canLoot(int IClass) const
{
	int nSize = m_PossibleItems.size();
	for (int i=0; i<nSize; i++)
	{
		if (m_PossibleItems[i] == IClass) return true;
	}

	return false;
}

vector<int> ItemInfoManager::getPossibleItemTypes(int IClass, int minLevel, int maxLevel)
{
	vector<int> result;
	ItemInfoSet* pItemInfoSet = getItemInfoSet(IClass);
	int ItemCount = pItemInfoSet->getItemCount();

	for (int i=0; i<ItemCount; i++)
	{
		ItemInfo* pItemInfo = pItemInfoSet->getItemInfo(i);
		if (pItemInfo != NULL)
		{
			int itemLevel = pItemInfo->getItemLevel();
			if (minLevel <= itemLevel && itemLevel <= maxLevel)
			{
				result.push_back(i);
			}
		}
	}

	return result;
}
