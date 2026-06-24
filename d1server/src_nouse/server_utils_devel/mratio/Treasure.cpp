//////////////////////////////////////////////////////////////////////////////
// Filename    : Treasure.cpp
// Written by  : excel96
// Description : 
// 몬스터가 죽을 경우, 몬스터 시체에 들어가는 보물의 리스트를 위한
// 클래스이다.
//////////////////////////////////////////////////////////////////////////////

#include "Treasure.h"
#include "StringStream.h"

Treasure::Treasure()
{
	m_ItemClass            = 0;
	m_MinItemLevel         = 0;
	m_MaxItemLevel         = 0;
	m_MinOptionLevel       = 0;
	m_MaxOptionLevel       = 0;
	m_ItemRatioModifier    = 0;
	m_OptionRatioModifier  = 0;
}

Treasure::Treasure(int IClass, 
	uint minItemLevel, uint maxItemLevel,
	uint minOptionLevel, uint maxOptionLevel, 
	WORD ItemRatioModifier, WORD OptionRatioModifier)
{
	m_ItemClass           = IClass;
	m_MinItemLevel        = minItemLevel;
	m_MaxItemLevel        = maxItemLevel;
	m_MinOptionLevel      = minOptionLevel;
	m_MaxOptionLevel      = maxOptionLevel;
	m_ItemRatioModifier   = ItemRatioModifier;
	m_OptionRatioModifier = OptionRatioModifier;
}

Treasure::~Treasure()
{
}

string Treasure::toString(void) const
{
	StringStream msg;
	msg << "Treasure(" 
		<< m_ItemClass
		<< "," << m_MinItemLevel
		<< "," << m_MaxItemLevel
		<< "," << m_MinOptionLevel
		<< "," << m_MaxOptionLevel
		<< "," << m_ItemRatioModifier
		<< "," << m_OptionRatioModifier
		<< ")";
	return msg.toString();

/*
	StringStream msg;
	msg << "Treasure(" 
		<< "IClass:"         << m_ItemClass
		<< ",MinILevel:"     << m_MinItemLevel
		<< ",MaxILevel:"     << m_MaxItemLevel
		<< ",MinOLevel:"     << m_MinOptionLevel
		<< ",MaxOLevel:"     << m_MaxOptionLevel
		<< ",ItemRatioModifier:" << m_ItemRatioModifier
		<< ",OptionRatioModifier:" << m_OptionRatioModifier
		<< ")";
	return msg.toString();
*/
}


