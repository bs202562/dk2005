//////////////////////////////////////////////////////////////////////////////
// Filename    : MonsterInfo.h
// Written By  : 김성민
// Description :
//////////////////////////////////////////////////////////////////////////////

#ifndef __MONSTERINFO_H__
#define __MONSTERINFO_H__

#include "Types.h"
#include <list>
#include <vector>
#include <hash_map>

//////////////////////////////////////////////////////////////////////////////
// class MonsterInfo
//////////////////////////////////////////////////////////////////////////////

class Treasure;

class MonsterInfo 
{
public:
	int getMonsterType () const { return m_MonsterType; }
	void setMonsterType ( int spriteType ) { m_MonsterType = spriteType; }

	// 한글 이름
	string getHName () const { return m_HName; }
	void setHName ( const string & name ) { m_HName = name; }

	// 아이템 리스트
	void setNormalTreasure(const string & treasures);
	void setDetailTreasure(const string & treasures);
	list<Treasure*> getNormalTreasureList() const { return m_NormalTreasure; }
	list<Treasure*> getDetailTreasureList() const { return m_DetailTreasure; }

	// 문자열 변환
	string toString(void) const;

private:
	int m_MonsterType;

	string m_HName;

	list<Treasure*> m_NormalTreasure;
	list<Treasure*> m_DetailTreasure;
};


//////////////////////////////////////////////////////////////////////////////
// class MonsterInfoManager
//////////////////////////////////////////////////////////////////////////////

class MonsterInfoManager 
{
public:
	MonsterInfoManager();
	~MonsterInfoManager();

public:
	int getMaxMonsterType(void) const { return m_MaxMonsterType; }

	void load();
	void addMonsterInfo(int monsterType , MonsterInfo* pMonsterInfo);
	MonsterInfo* getMonsterInfo(int monsterType) const;

	hash_map<int, MonsterInfo*>& getMonsterInfos(void) { return m_Infos; }

private:
	int                         m_MaxMonsterType;
	hash_map<int, MonsterInfo*> m_Infos;
};

extern MonsterInfoManager * g_pMonsterInfoManager;

#endif
