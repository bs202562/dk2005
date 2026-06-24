//////////////////////////////////////////////////////////////////////////////
// Filename    : ItemInfo.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __ITEMINFO_H__
#define __ITEMINFO_H__

#include "Types.h"
#include <hash_map>
#include <vector>

//////////////////////////////////////////////////////////////////////////////
// Item Class
//////////////////////////////////////////////////////////////////////////////
enum
{
	ITEM_CLASS_MOTORCYCLE,            //  0
	ITEM_CLASS_POTION,                //  1
	ITEM_CLASS_WATER,                 //  2
	ITEM_CLASS_HOLYWATER,             //  3
	ITEM_CLASS_MAGAZINE,              //  4
	ITEM_CLASS_BOMB_MATERIAL,         //  5
	ITEM_CLASS_ETC,                   //  6
	ITEM_CLASS_KEY,                   //  7
	ITEM_CLASS_RING,                  //  8
	ITEM_CLASS_BRACELET,              //  9
	ITEM_CLASS_NECKLACE,              // 10
	ITEM_CLASS_COAT,                  // 11
	ITEM_CLASS_TROUSER,               // 12
	ITEM_CLASS_SHOES,                 // 13
	ITEM_CLASS_SWORD,                 // 14
	ITEM_CLASS_BLADE,                 // 15
	ITEM_CLASS_SHIELD,                // 16
	ITEM_CLASS_CROSS,                 // 17
	ITEM_CLASS_GLOVE,                 // 18
	ITEM_CLASS_HELM,                  // 19
	ITEM_CLASS_SG,                    // 20
	ITEM_CLASS_SMG,                   // 21
	ITEM_CLASS_AR,                    // 22
	ITEM_CLASS_SR,                    // 23
	ITEM_CLASS_BOMB,                  // 24
	ITEM_CLASS_MINE,                  // 25
	ITEM_CLASS_BELT,                  // 26
	ITEM_CLASS_LEARNINGITEM,          // 27
	ITEM_CLASS_MONEY,                 // 28
	ITEM_CLASS_CORPSE,                // 29
	ITEM_CLASS_VAMPIRE_RING,          // 30
	ITEM_CLASS_VAMPIRE_BRACELET,      // 31
	ITEM_CLASS_VAMPIRE_NECKLACE,      // 32
	ITEM_CLASS_VAMPIRE_COAT,          // 33
	ITEM_CLASS_SKULL,                 // 34
	ITEM_CLASS_MACE,                  // 35
	ITEM_CLASS_SERUM,                 // 36
	ITEM_CLASS_VAMPIRE_ETC,           // 37

	ITEM_CLASS_MAX                    // 38
};

//////////////////////////////////////////////////////////////////////////////
// Item Class 문자열
//////////////////////////////////////////////////////////////////////////////
const string ItemClass2String[] =
{
	"Motorcycle",
	"Potion",
	"Water",
	"HolyWater",
	"Magazine",
	"BombMaterial",
	"ETC",
	"Key",
	"Ring",
	"Bracelet",
	"Nacklace",
	"Coat",
	"Trouser",
	"Shoes",
	"Sword",
	"Blade",
	"Shield",
	"Cross",
	"Glove",
	"Helm",
	"SG",
	"SMG",
	"AR",
	"SR",
	"Bomb",
	"Mine",
	"Belt",
	"LearningItem",
	"Money",
	"Corpse",
	"VampireRing",
	"VampireBracelet",
	"VampireNecklace",
	"VampireCoat",
	"Skull",
	"Mace",
	"Serum",
	"VampireETC"
};

//////////////////////////////////////////////////////////////////////////////
// Item 테이블 이름
//////////////////////////////////////////////////////////////////////////////

const string ItemClassTableName[] =
{
	"MotorcycleInfo",
	"PotionInfo",
	"WaterInfo",
	"HolyWaterInfo",
	"MagazineInfo",
	"BombMaterialInfo",
	"ETCInfo",
	"KeyInfo",
	"RingInfo",
	"BraceletInfo",
	"NecklaceInfo",
	"CoatInfo",
	"TrouserInfo",
	"ShoesInfo",
	"SwordInfo",
	"BladeInfo",
	"ShieldInfo",
	"CrossInfo",
	"GloveInfo",
	"HelmInfo",
	"SGInfo",
	"SMGInfo",
	"ARInfo",
	"SRInfo",
	"BombInfo",
	"MineInfo",
	"BeltInfo",
	"LearningItemInfo",
	"MoneyInfo",
	"", // CorpseInfo가 없다.
	"VampireRingInfo",
	"VampireBraceletInfo",
	"VampireNecklaceInfo",
	"VampireCoatInfo",
	"SkullInfo",
	"MaceInfo",
	"SerumInfo",
	"VampireETCInfo"
};

//////////////////////////////////////////////////////////////////////////////
// utility function
//////////////////////////////////////////////////////////////////////////////
string getOptionName(int optionType);

//////////////////////////////////////////////////////////////////////////////
// class ItemInfo
//////////////////////////////////////////////////////////////////////////////

class ItemInfo
{
///// Member methods /////
public:
	ItemInfo() { m_ItemClass = ITEM_CLASS_MAX; m_ItemType = 0; m_Ratio = 0; m_Name = ""; }
	~ItemInfo() {}

public:
	int getItemClass(void) const { return m_ItemClass; }
	void setItemClass(int IClass) { m_ItemClass = IClass; }

	int getItemType(void) const { return m_ItemType; }
	void setItemType(int type) { m_ItemType = type; }

	int getItemLevel(void) const { return m_ItemLevel; }
	void setItemLevel(int level) { m_ItemLevel = level; }
	
	int getRatio(void) const { return m_Ratio; }
	void setRatio(int type) { m_Ratio = type; }

	string getName(void) const { return m_Name; }
	void setName(string name) { m_Name = name; }

	string toString(void) const;

///// Member data /////
protected:
	int    m_ItemClass;
	int    m_ItemType;
	int    m_ItemLevel;
	int    m_Ratio;
	string m_Name;

};

//////////////////////////////////////////////////////////////////////////////
// class ItemInfoSet
//////////////////////////////////////////////////////////////////////////////

class ItemInfoSet
{
///// Member methods /////
public:
	ItemInfoSet(int IClass);
	~ItemInfoSet();

public:
	int getItemClass(void) const { return m_ItemClass; }
	int getItemCount(void) const { return m_Infos.size(); } 

	void load(void);

	ItemInfo* getItemInfo(int type);
	void addItemInfo(ItemInfo* pItemInfo);

///// Member data /////
protected:
	int                      m_ItemClass;
	hash_map<int, ItemInfo*> m_Infos;
};

//////////////////////////////////////////////////////////////////////////////
// class ItemInfoManager
//////////////////////////////////////////////////////////////////////////////

class ItemInfoManager
{
///// Member methods /////
public:
	ItemInfoManager();
	~ItemInfoManager();

public:
	void init(void);
	void load(void);

	ItemInfoSet* getItemInfoSet(int IClass);
	void addItemInfoSet(ItemInfoSet* pItemInfoSet);
	
	ItemInfo* getItemInfo(int IClass, int IType);

	bool canLoot(int IClass) const;
	vector<int> getPossibleItemTypes(int IClass, int minLevel, int maxLevel);
	int getPossibleItemClassCount(void) { return m_PossibleItems.size(); }

///// Member data /////
protected:
	hash_map<int, ItemInfoSet*> m_InfoSets;
	vector<int>                 m_PossibleItems;
};

// 전역 변수
extern ItemInfoManager* g_pItemInfoManager;



#endif
