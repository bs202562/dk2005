//////////////////////////////////////////////////////////////////////////////
// Filename    : OptionInfo.h
// Written By  : 김성민
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __OPTIONINFO_H__
#define __OPTIONINFO_H__

#include "Types.h"
#include <vector>
#include <hash_map>
 
//////////////////////////////////////////////////////////////////////////////
// 옵션 레벨의 맥스
//////////////////////////////////////////////////////////////////////////////
const uint OPTION_LEVEL_MAX = 100;


//////////////////////////////////////////////////////////////////////////////
// 옵션의 적용 부위 종류
//////////////////////////////////////////////////////////////////////////////
enum OptionClass
{
	OPTION_STR = 0,      // increase STR
	OPTION_DEX,          // increase DEX 
	OPTION_INT,          // increase INT 
	OPTION_HP,           // increase HP 
	OPTION_MP,           // increase MP 
	OPTION_HP_STEAL,     // steal HP 
	OPTION_MP_STEAL,     // steal MP 
	OPTION_HP_REGEN,     // regenerate hp over time
	OPTION_MP_REGEN,     // regenerate mp over time
	OPTION_TOHIT,        // increase tohit
	OPTION_DEFENSE,      // increase defense
	OPTION_DAMAGE,       // increase damage 
	OPTION_PROTECTION,   // increase protection
	OPTION_DURABILITY,   // increase item durability
	OPTION_POISON,       // increase poison resistence
	OPTION_ACID,         // increase acid resistence
	OPTION_CURSE,        // increase curse resistence
	OPTION_BLOOD,        // increase blood resistence
	OPTION_VISION,       // increase vision range
	OPTION_ATTACK_SPEED, // increase attack speed

	OPTION_MAX
};

const string OptionClass2String[] =
{
	"STR",
	"DEX",
	"INT",
	"HP",
	"MP",
	"HP_STEAL",
	"MP_STEAL",
	"HP_REGEN",
	"MP_REGEN",
	"TOHIT",
	"DEFENSE",
	"DAMAGE",
	"PROTECTION",
	"DURABILITY",
	"POISON",
	"ACID",
	"CURSE",
	"BLOOD",
	"VISION",
	"ATTACK_SPEED",

	"MAX"
};

//////////////////////////////////////////////////////////////////////////////
// Class OptionInfo
//////////////////////////////////////////////////////////////////////////////

class OptionInfo 
{

///// Member methods /////
	
public:
	OptionInfo();
	~OptionInfo();

public:
	int getType(void) const { return m_OptionType; }
	void setType(int type) { m_OptionType = type; }

	int getClass(void) const { return m_OptionClass; }
	void setClass(int OClass) { m_OptionClass = OClass; }

	string getHName(void) const { return m_HName; }
	void setHName(const string& hname) { m_HName = hname; }

	int getLevel(void) const { return m_Level; }
	void setLevel(int level) { m_Level = level; }

	int getRatio(void) const { return m_Ratio; }
	void setRatio(int ratio) { m_Ratio = ratio; }

	string toString() const;


///// Member data /////

private :
	int      m_OptionType;      // 옵션 타입
	int      m_OptionClass;     // 옵션의 종류
	string   m_HName;           // 한글 이름
	int      m_Level;           // 옵션의 레벨
	int      m_Ratio;           // 옵션 나오는 확률

};

//////////////////////////////////////////////////////////////////////////////
// class OptionInfoSet
// 각각의 옵션 클래스마다 레벨 별로 그 옵션 타입을 저장하고 있는 클래스.
//////////////////////////////////////////////////////////////////////////////

class OptionInfoSet
{

public:
	OptionInfoSet();
	~OptionInfoSet();

public:
	void addOptionType(uint level, int type);

	void getPossibleOptionTypes(uint minLevel, uint maxLevel, vector<int>& rOptionVector);

	string toString(void) const;

private:
	hash_map<uint, int> m_OptionTypes;
};


//////////////////////////////////////////////////////////////////////////////
// class OptionInfoManager
//////////////////////////////////////////////////////////////////////////////

class OptionInfoManager 
{

///// Member methods /////
	
public:
	OptionInfoManager();
	~OptionInfoManager();

public:
	void init();
	void load();
	
	OptionInfo* getOptionInfo(int OptionType);
	vector<int> getPossibleOptionVector(int IClass, uint minLevel, uint maxLevel);

	void addOptionInfo(OptionInfo * pOptionInfo);

private:
	uint                       m_nOptionCount;
	hash_map<int, OptionInfo*> m_OptionInfos;
	OptionInfoSet              m_OptionInfoSet[OPTION_MAX];
};


//////////////////////////////////////////////////////////////////////////////
// global varibles
//////////////////////////////////////////////////////////////////////////////
extern OptionInfoManager* g_pOptionInfoManager;


#endif	
