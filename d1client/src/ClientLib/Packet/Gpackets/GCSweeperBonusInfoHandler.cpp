//////////////////////////////////////////////////////////////////////
//
// Filename    : GCSweeperBonusInfoHandler.cpp
// Written By  : 
//
//////////////////////////////////////////////////////////////////////

// include files
#include "Client_PCH.h"
#include "GCSweeperBonusInfo.h"
#include "ClientDef.h"
#include "MSkillManager.h"
#include "VS_UI.h" 


//////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////

void GCSweeperBonusInfoHandler::execute ( GCSweeperBonusInfo * pPacket , Player * pPlayer )
	 throw ( ProtocolException , Error )
{
	if( g_pPlayer == NULL || g_pSkillAvailable == NULL )
		return;
	
	// A packet replaces all owners, including any slots omitted by a new zone.
	for (bool& enabled : g_abSweeperBonusSkills) enabled = false;
	const int race = g_pPlayer->GetRace();
	const int value = race == RACE_SLAYER
		? g_char_slot_ingame.STR_PURE + g_char_slot_ingame.DEX_PURE + g_char_slot_ingame.INT_PURE
		: g_pPlayer->GetLEVEL();
	int grade = -1;
	if (race == RACE_SLAYER && value > 0 && value <= 300)
		grade = value <= 150 ? 0 : value <= 210 ? 1 : value <= 260 ? 2 : 3;
	else if ((race == RACE_VAMPIRE || race == RACE_OUSTERS) && value > 0 && value <= 90)
		grade = value <= 30 ? 0 : value <= 50 ? 1 : value <= 70 ? 2 : 3;

	int slot = 0;
	while (SweeperBonusInfo* info = pPacket->popFrontSweeperBonusInfoList())
	{
		if (slot < SWEEPER_BONUS_MAX)
			g_abSweeperBonusSkills[slot] = grade == slot / 3 && race == info->getRace();
		++slot;
		delete info;
	}

	g_pSkillAvailable->SetAvailableSkills();
}

