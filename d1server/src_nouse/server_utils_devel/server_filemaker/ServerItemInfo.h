//////////////////////////////////////////////////////////////////////////////
// Filename    : ServerItemInfo.h
// Written by  : excel96
// Description : 
// 서버용 데이터를 근간으로 클라이언트용 아이템 인포 파일을 생성한다.
//////////////////////////////////////////////////////////////////////////////

#ifndef __SERVERITEMINFO_H__
#define __SERVERITEMINFO_H__

#include "Types.h"
#include <hash_map>
#include <list>

enum ItemStyle
{
	ITEM_STYLE_NORMAL,
	ITEM_STYLE_UNIQUE,

	ITEM_STYLE_MAX
};

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
enum ItemClass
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
	ITEM_CLASS_SLAYER_PORTAL_ITEM,    // 38
	ITEM_CLASS_VAMPIRE_PORTAL_ITEM,   // 39
	ITEM_CLASS_EVENT_GIFT_BOX,        // 40
	ITEM_CLASS_EVENT_STAR,            // 41
	ITEM_CLASS_VAMPIRE_EARRING,       // 42
	ITEM_CLASS_RELIC,                 // 43
	ITEM_CLASS_VAMPIRE_WEAPON,        // 44
	ITEM_CLASS_VAMPIRE_AMULET,        // 45
	ITEM_CLASS_QUEST_ITEM,        	  // 46

	ITEM_CLASS_MAX                    // 47
};

const string ItemClass2String[] = 
{
	"ITEM_CLASS_MOTORCYCLE",
	"ITEM_CLASS_POTION",
	"ITEM_CLASS_WATER",
	"ITEM_CLASS_HOLYWATER",
	"ITEM_CLASS_MAGAZINE",
	"ITEM_CLASS_BOMB_MATERIAL",
	"ITEM_CLASS_ETC",
	"ITEM_CLASS_KEY",
	"ITEM_CLASS_RING",
	"ITEM_CLASS_BRACELET",
	"ITEM_CLASS_NECKLACE",
	"ITEM_CLASS_COAT",
	"ITEM_CLASS_TROUSER",
	"ITEM_CLASS_SHOES",
	"ITEM_CLASS_SWORD",
	"ITEM_CLASS_BLADE",
	"ITEM_CLASS_SHIELD",
	"ITEM_CLASS_CROSS",
	"ITEM_CLASS_GLOVE",
	"ITEM_CLASS_HELM",
	"ITEM_CLASS_SG",
	"ITEM_CLASS_SMG",
	"ITEM_CLASS_AR",
	"ITEM_CLASS_SR",
	"ITEM_CLASS_BOMB",
	"ITEM_CLASS_MINE",
	"ITEM_CLASS_BELT",
	"ITEM_CLASS_LEARNINGITEM",
	"ITEM_CLASS_MONEY",
	"ITEM_CLASS_CORPSE",
	"ITEM_CLASS_VAMPIRE_RING",
	"ITEM_CLASS_VAMPIRE_BRACELET",
	"ITEM_CLASS_VAMPIRE_NECKLACE",
	"ITEM_CLASS_VAMPIRE_COAT",
	"ITEM_CLASS_SKULL",
	"ITEM_CLASS_MACE",
	"ITEM_CLASS_SERUM",
	"ITEM_CLASS_VAMPIRE_ETC",
	"ITEM_CLASS_SLAYER_PORTAL_ITEM",
	"ITEM_CLASS_VAMPIRE_PORTAL_ITEM", 
	"ITEM_CLASS_EVENT_GIFT_BOX",
	"ITEM_CLASS_EVENT_STAR",
	"ITEM_CLASS_VAMPIRE_EARRING",
	"ITEM_CLASS_RELIC",
	"ITEM_CLASS_VAMPIRE_WEAPON",
	"ITEM_CLASS_VAMPIRE_AMULET",
	"ITEM_CLASS_QUEST_ITEM",

	"ITEM_CLASS_MAX"
};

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
	"VampireETCInfo",
	"SlayerPortalItemInfo",
	"VampirePortalItemInfo",
	"EventGiftBoxInfo",
	"EventStarInfo",
	"VampireEarringInfo",
	"RelicInfo",
	"VampireWeaponInfo",
	"VampireAmuletInfo",
	"QuestItemInfo",
};

struct ITEM_INFO
{
	int HNameSize; string HName; // 0
	int ENameSize; string EName; // 1
	int DescriptionSize; string Description; // 2
	int Weight; // 3
	int Price; // 4
	int Durability; // 5
	int GridWidth; int GridHeight; // 6
	int Defense; // 7
	int MinDamage; // 8
	int MaxDamage; // 9
	int MPPlus; // 10
	int Range; // 11
	int Bullet; // 12
	int ToHitBonus; // 13
	int MotorCarry; // 14
	int HPRecover; int MPRecover; // 15
	int Pocket; // 16
	int ReqS; int ReqD; int ReqI; int ReqSum; int ReqL; int ReqG; // 17
	int MaxSilver; // 18
	int Speed; // 19
	int Protection; // 20
	int MaxCharge; // 21
	int CriticalBonus; // 22
	int DefaultOptionSize; list<int> DefaultOptions;	// 23
	int UpgradeCrashPercent; // 24
	int ItemStyle; // 25
};

const int ITEM_INFO_FIELD_MAX = 25;

const string FieldName[] = 
{
	"Name",          // 0
	"EName",         // 1
	"Description",   // 2
	"Weight",        // 3
	"Price",         // 4
	"Durability",    // 5
	"Volume",        // 6
	"Defense",       // 7
	"minDamage",     // 8
	"maxDamage",     // 9
	"MPBonus",       // 10
	"Range",         // 11
	"MaxBullets",    // 12
	"ToHitBonus",    // 13
	"CC",            // 14
	"Effect",        // 15
	"PocketCount",   // 16
	"ReqAbility",    // 17
	"MaxSilver",     // 18
	"Speed",         // 19
	"Protection",    // 20
	"MaxCharge",     // 21
	"CriticalBonus", // 22
	"DefaultOption",  // 23
	"UpgradeCrashPercent"  // 24
};


//////////////////////////////////////////////////////////////////////////////
// 이름으로서 아이템 인포 테이블의 특정 컬럼 이름을 알아내고, 이에 맞는
// 필드 ID 값을 리턴한다.
//////////////////////////////////////////////////////////////////////////////
int getFieldNameID(string name);

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체를 초기화한다.
//////////////////////////////////////////////////////////////////////////////
void initItemInfo(ITEM_INFO& info);

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체 내용을 표준 출력에다가 출력한다.
//////////////////////////////////////////////////////////////////////////////
void outputItemInfo(ITEM_INFO& info);

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체 내용을 파일에다가 쓴다.
//////////////////////////////////////////////////////////////////////////////
void writeItemInfo(ofstream& file, ITEM_INFO& info);

//////////////////////////////////////////////////////////////////////////////
// 아이템 인포 컬럼 중 ReqAbility 문자열 컬럼을 파싱해서
// 필요한 능력치를 알아낸다.
//////////////////////////////////////////////////////////////////////////////
void parseReqAbility(string req, int&reqSTR, int& reqDEX, int& reqINT, int& reqSum, int& reqLevel, int& reqGender);

//////////////////////////////////////////////////////////////////////////////
// DefaultOptions string으로 optionType의 intList를 생성한다.
//////////////////////////////////////////////////////////////////////////////
void parseDefaultOptions(const string& options, list<int>& intList);

//////////////////////////////////////////////////////////////////////////////
// 아이템 인포 컬럼 중 Effect 컬럼을 파싱해서
// 아이템의 효과를 알아낸다.
//////////////////////////////////////////////////////////////////////////////
void parseEffect(string effect, int& hp, int& mp);

//////////////////////////////////////////////////////////////////////////////
// ServerItemInfo.inf 파일을 생성한다.
//////////////////////////////////////////////////////////////////////////////
void createServerItemInfoFile(const string& filename);

//////////////////////////////////////////////////////////////////////////////
// parseDefaultOptions에서 사용한다.
//////////////////////////////////////////////////////////////////////////////
void initOptionNicknames();
int getOptionType(const string& nickname);
extern hash_map<string, int> g_OptionNicknames;

//////////////////////////////////////////////////////////////////////////////
// Item Style
//////////////////////////////////////////////////////////////////////////////
void initItemStyles();
ItemStyle getItemStyle(int itemClass, int itemType);
typedef hash_map<int, ItemStyle> STYLE_MAP;
typedef hash_map<int, STYLE_MAP> ITEM_STYLE_MAP;
extern ITEM_STYLE_MAP g_ItemStyles;
extern string ItemStyleToString[ITEM_STYLE_MAX];

#endif

