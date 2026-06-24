//////////////////////////////////////////////////////////////////////////////
// Filename    : Treasure.h
// Written By  : 김성민
// Description :
// 몬스터가 죽을 경우, 몬스터 시체에 들어가는 보물의 리스트를 위한 
// 클래스이다. (무슨 말이야... -_-)
//////////////////////////////////////////////////////////////////////////////

#ifndef __TREASURE_H__
#define __TREASURE_H__

#include "Types.h"

//////////////////////////////////////////////////////////////////////////////
// class Treasure;
// 이 클래스는 몬스터가 죽을 경우, 생성해내는 아이템의 리스트를 의미한다.
// MonsterInfo.Treasure 컬럼(TEXT)을 파싱해서 데이타로 저장해둔다.
//////////////////////////////////////////////////////////////////////////////

class Treasure 
{
public:
	Treasure();
	Treasure(int IClass, 
			uint minItemLevel, uint maxItemLevel,
			uint minOptionLevel, uint maxOptionLevel,
			WORD ItemRatioModifier, WORD OptionRatioModifier);
	~Treasure();

public:
	int getItemClass(void) const { return m_ItemClass; }
	void setItemClass(int IClass) { m_ItemClass = IClass; }

	uint getMinItemLevel(void) const { return m_MinItemLevel; }
	void setMinItemLevel(uint level) { m_MinItemLevel = level; }

	uint getMaxItemLevel(void) const { return m_MaxItemLevel; }
	void setMaxItemLevel(uint level) { m_MaxItemLevel = level; }

	uint getMinOptionLevel(void) const { return m_MinOptionLevel; }
	void setMinOptionLevel(uint type) { m_MinOptionLevel = type; }

	uint getMaxOptionLevel(void) const { return m_MaxOptionLevel; }
	void setMaxOptionLevel(uint type) { m_MaxOptionLevel = type; }

	WORD getItemRatioModifier(void) const { return m_ItemRatioModifier; }
	void setItemRatioModifier(WORD mod) { m_ItemRatioModifier = mod; }

	WORD getOptionRatioModifier(void) const { return m_OptionRatioModifier; }
	void setOptionRatioModifier(WORD mod) { m_OptionRatioModifier = mod; }

	string toString(void) const;

private:
	int  m_ItemClass;
	uint m_MinItemLevel;
	uint m_MaxItemLevel;
	uint m_MinOptionLevel;
	uint m_MaxOptionLevel;
	WORD m_ItemRatioModifier;
	WORD m_OptionRatioModifier;
};

#endif
