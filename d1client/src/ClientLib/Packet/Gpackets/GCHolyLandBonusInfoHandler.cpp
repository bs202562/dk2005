//////////////////////////////////////////////////////////////////////
//
// Filename    : GCHolyLandBonusInfoHandler.cpp
// Written By  : 
//
//////////////////////////////////////////////////////////////////////
#include "Client_PCH.h"
// include files
#include "GCHolyLandBonusInfo.h"
#include "ClientDef.h"
#include "MSkillManager.h"

//////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////
void GCHolyLandBonusInfoHandler::execute ( GCHolyLandBonusInfo * pPacket , Player * pPlayer )
	 throw ( ProtocolException , Error )
{
	__BEGIN_TRY
	
#ifdef __GAME_CLIENT__
	if(g_pPlayer == NULL || g_pSkillAvailable == NULL)
		return;

	// A packet replaces all owners, including any slots omitted by a new zone.
	for (bool& enabled : g_abHolyLandBonusSkills) enabled = false;
	int slot = 0;
	while (BloodBibleBonusInfo* info = pPacket->popFrontBloodBibleBonusInfoList())
	{
		if (slot < HOLYLAND_BONUS_MAX)
			g_abHolyLandBonusSkills[slot] = g_pPlayer->GetRace() == info->getRace();
		++slot;
		delete info;
	}

	g_pSkillAvailable->SetAvailableSkills();

#endif

	__END_CATCH
}
