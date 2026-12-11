//////////////////////////////////////////////////////////////////////////////
// Filename    : CGRequestInfo.cpp
// Written By  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include <algorithm>
#include <memory>
#include "CGRequestInfo.h"

#ifdef __GAME_SERVER__
	#include "GamePlayer.h"
	#include "CreatureUtil.h"
	#include "VisionInfo.h"
	#include "Monster.h"
	#include "Zone.h"
	#include "Slayer.h"
	#include "Vampire.h"
	#include "Ousters.h"
	#include "Gpackets/GCOtherModifyInfo.h"
	#include "Gpackets/GCOtherGuildName.h"
	#include "Gpackets/GCNoticeEvent.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// 뭔가에 대한 정보를 요청하는 경우이다.
//////////////////////////////////////////////////////////////////////////////
void CGRequestInfoHandler::execute (CGRequestInfo* pPacket , Player* pPlayer)
	 throw (ProtocolException , Error)
{
	__BEGIN_TRY __BEGIN_DEBUG_EX

#ifdef __GAME_SERVER__

	Assert(pPacket != NULL);
	Assert(pPlayer != NULL);

	GamePlayer* pGamePlayer = dynamic_cast<GamePlayer*>(pPlayer);
	Assert(pGamePlayer!=NULL);

	switch (pPacket->getCode())
	{
		case CGRequestInfo::REQUEST_VISIBLE_MONSTER:
		{
			Creature* viewer = pGamePlayer->getCreature();
			Zone* zone = viewer ? viewer->getZone() : NULL;
			Creature* target = zone ? zone->getCreature(pPacket->getValue()) : NULL;
			if (!target || !target->isMonster() || target->isDead() || viewer->getVisionState(target->getX(), target->getY()) < IN_SIGHT)
				break;
			std::unique_ptr<Packet> packet(zone->createMonsterAddPacket(static_cast<Monster*>(target), viewer));
			if (packet) pGamePlayer->sendPacket(packet.get());
			break;
		}
		case CGRequestInfo::REQUEST_VISIBLE_MONSTERS:
		{
			Creature* viewer = pGamePlayer->getCreature();
			const Zone* zone = viewer ? viewer->getZone() : NULL;
			if (!zone || zone->getZoneID() != pPacket->getValue())
				break;

			const int x = viewer->getX(), y = viewer->getY();
			const int left = std::max<int>(0, x - maxViewportWidth);
			const int top = std::max<int>(0, y - maxViewportUpperHeight);
			const int right = std::min<int>(zone->getWidth(), x + maxViewportWidth + 1);
			const int bottom = std::min<int>(zone->getHeight(), y + maxViewportLowerHeight + 1);
			std::string monsters;
			for (int row = top; row < bottom; ++row)
			{
				for (int col = left; col < right; ++col)
				{
					if (viewer->getVisionState(col, row) < IN_SIGHT)
						continue;
					for (Object* object : zone->getTile(col, row).getObjectList())
					{
						if (object->getObjectClass() != Object::OBJECT_CLASS_CREATURE)
							continue;
						Creature* target = static_cast<Creature*>(object);
						if (!target->isMonster() || target->isDead() || !canSee(viewer, target))
							continue;
						const ObjectID_t id = target->getObjectID();
						monsters.append(reinterpret_cast<const char*>(&id), sizeof(id));
					}
				}
			}
			if (monsters.size() > ZoneSafetyWire::MaxBytes)
				break;

			GCNoticeEvent notice;
			notice.setCode(NOTICE_EVENT_VISIBLE_MONSTERS);
			notice.setParameter(zone->getZoneID() | (static_cast<uint>(monsters.size() / szObjectID) << 16));
			notice.setNoticeData(monsters);
			pGamePlayer->sendPacket(&notice);
			break;
		}
		case CGRequestInfo::REQUEST_ZONE_SAFETY:
		{
			const Creature* creature = pGamePlayer->getCreature();
			const Zone* zone = creature ? creature->getZone() : NULL;
			if (!zone || zone->getZoneID() != pPacket->getValue())
				break;

			const unsigned int width = zone->getWidth(), height = zone->getHeight();
			if (!width || !height || width > ZoneSafetyWire::MaxDimension || height > ZoneSafetyWire::MaxDimension)
				break;

			const uint header = ZoneSafetyWire::header(zone->getZoneID(), width, height);
			std::string tiles(ZoneSafetyWire::bytes(header), '\0');
			for (unsigned int y = 0; y < height; ++y)
			{
				for (unsigned int x = 0; x < width; ++x)
				{
					const unsigned int tile = y * width + x;
					tiles[tile / 2] |= static_cast<char>(ZoneSafetyWire::encode(zone->getZoneLevel(x, y)) << ((tile % 2) * 4));
				}
			}
			GCNoticeEvent notice;
			notice.setCode(NOTICE_EVENT_ZONE_SAFETY);
			notice.setParameter(header);
			notice.setNoticeData(tiles);
			pGamePlayer->sendPacket(&notice);
			break;
		}
		//------------------------------------------------------------
		// 다른 캐릭터의 정보를 요청하는 경우
		//------------------------------------------------------------
		case CGRequestInfo::REQUEST_CHARACTER_INFO :
		{
			Creature* pCreature = pGamePlayer->getCreature();
			Assert(pCreature!=NULL);

			Zone* pZone = pCreature->getZone();
			Assert(pZone!=NULL);

			Creature* pTargetCreature = pZone->getCreature( pPacket->getValue() );

			if (pTargetCreature!=NULL 
				&& pTargetCreature->isPC())
			{
				// 볼려는 대상이 운영자 모양이 아닌 경우만 된다.
				if (pTargetCreature->isSlayer())
				{
					Slayer* pSlayer = dynamic_cast<Slayer*>(pTargetCreature);
					if (pSlayer->getCompetenceShape()!=1)
						return;
				}
				else if (pTargetCreature->isVampire())
				{
					Vampire* pVampire = dynamic_cast<Vampire*>(pTargetCreature);
					if (pVampire->getCompetenceShape()!=1)
						return;
				}
				else if (pTargetCreature->isOusters())
				{
					Ousters* pOusters = dynamic_cast<Ousters*>(pTargetCreature);
					if (pOusters->getCompetenceShape()!=1)
						return;
				}

				bool bSendInfo = false;

				if (pZone==NULL) return;

				GCOtherModifyInfo gcOtherModifyInfo;
				GCOtherGuildName gcOtherGuildName;

				// 값 설정 부분
				// 같은 종족만 보여준다.
				if (( pCreature->isSlayer() || pCreature->getCompetenceShape() != 1) && pTargetCreature->isSlayer())
				{
					Slayer* pSlayer = dynamic_cast<Slayer*>(pTargetCreature);

					gcOtherModifyInfo.addShortData( MODIFY_BASIC_STR, pSlayer->getSTR(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_STR, pSlayer->getSTR(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_DEX, pSlayer->getDEX(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_DEX, pSlayer->getDEX(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_INT, pSlayer->getINT(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_INT, pSlayer->getINT(ATTR_CURRENT) );
					gcOtherModifyInfo.addLongData( MODIFY_FAME, pSlayer->getFame() );
					gcOtherModifyInfo.addShortData( MODIFY_SWORD_DOMAIN_LEVEL, pSlayer->getSkillDomainLevel(SKILL_DOMAIN_SWORD) );
					gcOtherModifyInfo.addShortData( MODIFY_BLADE_DOMAIN_LEVEL, pSlayer->getSkillDomainLevel(SKILL_DOMAIN_BLADE) );
					gcOtherModifyInfo.addShortData( MODIFY_HEAL_DOMAIN_LEVEL, pSlayer->getSkillDomainLevel(SKILL_DOMAIN_HEAL) );
					gcOtherModifyInfo.addShortData( MODIFY_ENCHANT_DOMAIN_LEVEL, pSlayer->getSkillDomainLevel(SKILL_DOMAIN_ENCHANT) );
					gcOtherModifyInfo.addShortData( MODIFY_GUN_DOMAIN_LEVEL, pSlayer->getSkillDomainLevel(SKILL_DOMAIN_GUN) );
					gcOtherModifyInfo.addLongData( MODIFY_ALIGNMENT, pSlayer->getAlignment() );
					gcOtherModifyInfo.addShortData( MODIFY_GUILDID, pSlayer->getGuildID() );
					gcOtherModifyInfo.addShortData( MODIFY_RANK, pSlayer->getRank() );

					bSendInfo = true;
				}
				else if ((pCreature->isVampire() || pCreature->getCompetenceShape() != 1) && pTargetCreature->isVampire())
				{
					Vampire* pVampire = dynamic_cast<Vampire*>(pTargetCreature);

					gcOtherModifyInfo.addShortData( MODIFY_BASIC_STR, pVampire->getSTR(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_STR, pVampire->getSTR(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_DEX, pVampire->getDEX(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_DEX, pVampire->getDEX(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_INT, pVampire->getINT(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_INT, pVampire->getINT(ATTR_CURRENT) );
					gcOtherModifyInfo.addLongData( MODIFY_FAME, pVampire->getFame() );
					gcOtherModifyInfo.addShortData( MODIFY_LEVEL, pVampire->getLevel() );
					gcOtherModifyInfo.addLongData( MODIFY_ALIGNMENT, pVampire->getAlignment() );
					gcOtherModifyInfo.addShortData( MODIFY_GUILDID, pVampire->getGuildID() );
					gcOtherModifyInfo.addShortData( MODIFY_RANK, pVampire->getRank() );

					bSendInfo = true;
				}
				else if ((pCreature->isOusters() || pCreature->getCompetenceShape() != 1) && pTargetCreature->isOusters())
				{
					Ousters* pOusters = dynamic_cast<Ousters*>(pTargetCreature);

					gcOtherModifyInfo.addShortData( MODIFY_BASIC_STR, pOusters->getSTR(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_STR, pOusters->getSTR(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_DEX, pOusters->getDEX(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_DEX, pOusters->getDEX(ATTR_CURRENT) );
					gcOtherModifyInfo.addShortData( MODIFY_BASIC_INT, pOusters->getINT(ATTR_BASIC) );
					gcOtherModifyInfo.addShortData( MODIFY_CURRENT_INT, pOusters->getINT(ATTR_CURRENT) );
					gcOtherModifyInfo.addLongData( MODIFY_FAME, pOusters->getFame() );
					gcOtherModifyInfo.addShortData( MODIFY_LEVEL, pOusters->getLevel() );
					gcOtherModifyInfo.addLongData( MODIFY_ALIGNMENT, pOusters->getAlignment() );
					gcOtherModifyInfo.addShortData( MODIFY_GUILDID, pOusters->getGuildID() );
					gcOtherModifyInfo.addShortData( MODIFY_RANK, pOusters->getRank() );

					bSendInfo = true;
				}

				if (bSendInfo)
				{
					gcOtherModifyInfo.setObjectID( pPacket->getValue() );

					pGamePlayer->sendPacket( &gcOtherModifyInfo );
					
					if ( pTargetCreature->isPC() )
					{
						PlayerCreature* pPC = dynamic_cast<PlayerCreature*>(pTargetCreature);

						if ( pPC != NULL && pPC->getGuildID() != pPC->getCommonGuildID() )
						{
							gcOtherGuildName.setObjectID( pPC->getObjectID() );
							gcOtherGuildName.setGuildID( pPC->getGuildID() );
							gcOtherGuildName.setGuildName( pPC->getGuildName() );

							pGamePlayer->sendPacket( &gcOtherGuildName );
						}
					}
				}
			}
		}
		break;
	}
#endif

	__END_DEBUG_EX __END_CATCH
}
