//----------------------------------------------------------------------
// MCreatureTable.cpp
//----------------------------------------------------------------------
#include "Client_PCH.h"
#include "ResourceTableReader.h"
#include "MCreatureTable.h"
#include "MEffectStatusDef.h"
#include "DebugInfo.h"
#include "EffectSpriteTypeDef.h"
//#include "../ClientInfo/initInfo.h"

//----------------------------------------------------------------------
// Global
//----------------------------------------------------------------------
CREATURE_TABLE*		g_pCreatureTable = NULL;

CreatureSpriteTypeMapper* g_pCreatureSpriteTypeMapper = NULL;


//----------------------------------------------------------------------
//
// ITEM_WEARINFO
//
//----------------------------------------------------------------------
ITEM_WEARINFO::ITEM_WEARINFO()
{
	skinColor = 0;
	hairColor = 0;		
	jacketColor = 0;
	pantsColor = 0;
	helmetColor = 0;
	weaponColor = 0;
	shieldColor = 0;
	motorcycleColor = 0;
		
	hair = 0;		
	jacket = 0;
	pants = 0;
	helmet = 0;
	weapon = 0;
	shield = 0;
	motorcycle = 0;	
}

//----------------------------------------------------------------------
// operator =
//----------------------------------------------------------------------
void		
ITEM_WEARINFO::operator = (const ITEM_WEARINFO& info)
{
	skinColor = info.skinColor;
	hairColor = info.hairColor;		
	jacketColor = info.jacketColor;
	pantsColor = info.pantsColor;
	helmetColor = info.helmetColor;
	weaponColor = info.weaponColor;
	shieldColor = info.shieldColor;
	motorcycleColor = info.motorcycleColor;
		
	hair = info.hair;		
	jacket = info.jacket;
	pants = info.pants;
	helmet = info.helmet;
	weapon = info.weapon;
	shield = info.shield;
	motorcycle = info.motorcycle;
}

//----------------------------------------------------------------------
// Save To File
//----------------------------------------------------------------------
void		
ITEM_WEARINFO::SaveToFile(std::ofstream& file)
{
	file.write((const char*)&skinColor, 2);
	file.write((const char*)&hairColor, 2);
	file.write((const char*)&jacketColor, 2);
	file.write((const char*)&pantsColor, 2);
	file.write((const char*)&helmetColor, 2);
	file.write((const char*)&weaponColor, 2);
	file.write((const char*)&shieldColor, 2);
	file.write((const char*)&motorcycleColor, 2);
	
	file.write((const char*)&hair, 1);
	file.write((const char*)&jacket, 1);
	file.write((const char*)&pants, 1);
	file.write((const char*)&helmet, 1);
	file.write((const char*)&weapon, 1);
	file.write((const char*)&shield, 1);
	file.write((const char*)&motorcycle, 1);	
}

//----------------------------------------------------------------------
// Load From File
//----------------------------------------------------------------------
void		
ITEM_WEARINFO::LoadFromFile(ivfstream& file)
{
	file.read((char*)&skinColor, 2);
	file.read((char*)&hairColor, 2);
	file.read((char*)&jacketColor, 2);
	file.read((char*)&pantsColor, 2);
	file.read((char*)&helmetColor, 2);
	file.read((char*)&weaponColor, 2);
	file.read((char*)&shieldColor, 2);
	file.read((char*)&motorcycleColor, 2);
	
	file.read((char*)&hair, 1);
	file.read((char*)&jacket, 1);
	file.read((char*)&pants, 1);
	file.read((char*)&helmet, 1);
	file.read((char*)&weapon, 1);
	file.read((char*)&shield, 1);
	file.read((char*)&motorcycle, 1);
}


//----------------------------------------------------------------------
//
// CREATURETABLE_INFO
//
//----------------------------------------------------------------------
CREATURETABLE_INFO::CREATURETABLE_INFO()
{ 	
	MoveTimesMotor = 1;
	bMale			= true;
	ColorSet		= 0;
	m_pActionSound	= NULL; 
	m_pActionCount	= NULL;	

	bFlyingCreature = false;
	FlyingHeight	= 0;
	bHeadCut		= false;
	HPBarWidth		= 120;
	
	ChangeColorSet	= 0xFFFF;	// default는 사용하지 않는다.

	pItemWearInfo	= NULL;

	ShadowCount		= 0;
	Width			= -1 ;
	
	EffectStatus	= EFFECTSTATUS_NULL;
	EffectSpriteType = MAX_EFFECTSPRITETYPE;

	bFade			= false;
	bFadeShadow		= false;
//	CSV_NULL_VALUE	= "(null)";
//	CSV_TOKEN		= ",";
}

CREATURETABLE_INFO::~CREATURETABLE_INFO()
{
	
	if (m_pActionSound != NULL)
	{
		delete [] m_pActionSound;
		m_pActionSound = NULL;
	}
		

	if (m_pActionCount != NULL)
	{
		delete [] m_pActionCount;
		m_pActionCount = NULL;
	}

	if (pItemWearInfo!=NULL)
	{
		delete pItemWearInfo;
	}
}

//----------------------------------------------------------------------
//
// member functions
//
//----------------------------------------------------------------------
//----------------------------------------------------------------------
// Set Creature Type
//----------------------------------------------------------------------
void				
CREATURETABLE_INFO::SetCreatureTribe(enum CREATURETRIBE ct, int nMaxAction)
{ 
	m_CreatureTribe = ct; 

	InitActionType(nMaxAction); 	
}

//----------------------------------------------------------------------
// Init ActionSound Type ( m_CreatureTribe )
//----------------------------------------------------------------------
// m_CreatureType에 맞게 SoundID의 개수를 적절히 설정한다.
//----------------------------------------------------------------------
void			
CREATURETABLE_INFO::InitActionType(int nMaxAction)
{
	if (m_pActionSound!=NULL)
	{
		delete [] m_pActionSound;
		m_pActionSound = NULL;
	}

	if (m_pActionCount!=NULL)
	{
		delete [] m_pActionCount;
		m_pActionCount = NULL;
	}

	int max;
	if(0 == nMaxAction)
		max = GetActionMax();
	else 
		max = nMaxAction;

	m_pActionSound = new TYPE_SOUNDID [max];
	m_pActionCount = new int [max];

	for (int i=0; i<max; i++)
	{
		m_pActionSound[i] = SOUNDID_NULL;
		m_pActionCount[i] = 0;
	}
}

//----------------------------------------------------------------------
// Get ActionSound Max
//----------------------------------------------------------------------
namespace
{
constexpr int LegacySlayerActions = 35;

int CreatureActionCount(int tribe, int sprite, bool legacy)
{
    switch (tribe)
    {
    case CREATURETRIBE_SLAYER:
    case CREATURETRIBE_SLAYER_NPC:
        return legacy ? LegacySlayerActions : ACTION_MAX_SLAYER;
    case CREATURETRIBE_VAMPIRE:
        return sprite == 204
            ? (legacy ? 18 : ACTION_MAX_OUSTERS)
            : (legacy ? 11 : ACTION_MAX_VAMPIRE);
    case CREATURETRIBE_OUSTERS:
    case CREATURETRIBE_OUSTERS_NPC:
        return legacy ? 18 : ACTION_MAX_OUSTERS;
    case CREATURETRIBE_NPC:
        return legacy ? 11 : ACTION_MAX_VAMPIRE;
    default:
        return 0;
    }
}

bool ReadCreatureLayout(ResourceTableReader& reader, bool legacy, int& creatures)
{
    const unsigned int fixedFields = legacy ? 36 : 48;
    if (!reader.Read(creatures) || creatures < 0 ||
        static_cast<unsigned int>(creatures) > static_cast<unsigned int>(reader.Remaining()) / fixedFields)
        return false;

    for (int creature = 0; creature < creatures; ++creature)
    {
        int sprite = -1;
        unsigned int sprites = 1;
        BYTE tribe;
        if (!reader.SkipString() ||
            (!legacy && !reader.Read(sprites)) ||
            sprites > static_cast<unsigned int>(reader.Remaining()) / sizeof(int) ||
            (sprites != 0 && (!reader.Read(sprite) || !reader.Skip((sprites - 1) * sizeof(int)))) ||
            !reader.Skip(1) || !reader.Read(tribe) || !reader.Skip(fixedFields - 2))
            return false;

        const int actions = CreatureActionCount(tribe, sprite, legacy);
        BYTE hasGear;
        if (actions == 0 || !reader.Skip(actions * (SIZE_SOUNDID + sizeof(int))) ||
            !reader.Read(hasGear) || hasGear > 1 || (hasGear && !reader.Skip(23)) ||
            (!legacy && !reader.Skip(6)))
            return false;
    }
    return reader.AtEnd();
}
}

bool LoadCreatureResource(CREATURE_TABLE& creatures, ivfstream& file)
{
    ResourceTableReader reader(file);
    int count;
    const bool legacy = !ReadCreatureLayout(reader, false, count);
    if (legacy)
    {
        reader.Rewind();
        if (!ReadCreatureLayout(reader, true, count))
            return false;
    }

    reader.Rewind();
    reader.Skip(sizeof(count));
    creatures.Release();
    creatures.Init(count);
    for (int i = 0; i < count; ++i)
        creatures[i].LoadFromFile(file, legacy);
    return true;
}

int
CREATURETABLE_INFO::GetActionMax() const
{
    return CreatureActionCount(m_CreatureTribe,
        SpriteTypes.GetSize() > 0 ? SpriteTypes[0] : -1, false);
}

//----------------------------------------------------------------------
// Save To File
//----------------------------------------------------------------------
void			
CREATURETABLE_INFO::SaveToFile(std::ofstream& file)
{
	Name.SaveToFile( file );

	int stcnt = SpriteTypes.GetSize();
	file.write((const char*)&stcnt, 4);
	for(int st = 0; st < stcnt; st++)
	{
//		file.write((const char*)&SpriteTypes[stcnt-(st+1)], 4);
		file.write((const char*)&SpriteTypes[st], 4);
	}
	
	file.write((const char*)&bMale, 1);
	BYTE ct = m_CreatureTribe;
	file.write((const char*)&ct, 1);
	file.write((const char*)&MoveTimes, 1);
	file.write((const char*)&MoveRatio, 1);
	file.write((const char*)&MoveTimesMotor, 1);
	file.write((const char*)&Height, 4);
	file.write((const char*)&Width, 4);
	file.write((const char*)&DeadHeight, 4);
	file.write((const char*)&DeadActionInfo, SIZE_ACTIONINFO);
	file.write((const char*)&ColorSet, 4);
	file.write((const char*)&bFlyingCreature, 1);
	file.write((const char*)&FlyingHeight, 4);
	file.write((const char*)&bHeadCut, 4);
	file.write((const char*)&HPBarWidth, 4);
	file.write((const char*)&ChangeColorSet, 2);
	file.write((const char*)&ShadowCount, 2);
	file.write((const char*)&EffectStatus, 4);
	file.write((const char*)&Level, 4);
	
	// 각각의 soundID를 저장한다.
	int max = GetActionMax();
	for (int i=0; i<max; i++)
	{
		file.write((const char*)&m_pActionSound[i], SIZE_SOUNDID);
	}

	// 각각의 CountID를 저장한다.
	for (int i=0; i<max; i++)
	{
		file.write((const char*)&m_pActionCount[i], 4);
	}

	//---------------------------------------------------------------
	// 슬레이어 NPC 복장 정보
	//---------------------------------------------------------------
	bool bExistItemWearInfo = (pItemWearInfo!=NULL);
	
	file.write((const char*)&bExistItemWearInfo, 1);

	if (bExistItemWearInfo)
	{
		pItemWearInfo->SaveToFile( file );
	}
	file.write((const char*)&bFade, 1);
	file.write((const char*)&bFadeShadow, 1);

	file.write((const char*)&EffectSpriteType, 4);// 몬스터 몸에 붙는 이팩트 스프라이트
}

//----------------------------------------------------------------------
// Load From File
//----------------------------------------------------------------------
void			
CREATURETABLE_INFO::LoadFromFile(ivfstream& file, bool legacy)
{
	Name.LoadFromFile( file );

	int stcount = 1;
	if (!legacy)
		file.read((char*)&stcount, 4);
#ifndef __INIT_INFO_
	SpriteTypes.Init(stcount);
#endif
	for(int st = 0; st < stcount; st++) 
	{	
		file.read((char*)&SpriteTypes[st], 4);
	}

	file.read((char*)&bMale, 1);

	BYTE ct;	
	file.read((char*)&ct, 1);
	SetCreatureTribe((enum CREATURETRIBE)ct);		// soundID array초기화

	file.read((char*)&MoveTimes, 1);
	file.read((char*)&MoveRatio, 1);
	file.read((char*)&MoveTimesMotor, 1);
	file.read((char*)&Height, 4);
	if (!legacy)
		file.read((char*)&Width, 4);
	file.read((char*)&DeadHeight, 4);
	file.read((char*)&DeadActionInfo, SIZE_ACTIONINFO);
	file.read((char*)&ColorSet, 4);
	file.read((char*)&bFlyingCreature, 1);
	file.read((char*)&FlyingHeight, 4);
	file.read((char*)&bHeadCut, 4);
	file.read((char*)&HPBarWidth, 4);
	file.read((char*)&ChangeColorSet, 2);
	file.read((char*)&ShadowCount, 2);
	Level = 0;
	if (!legacy)
	{
		file.read((char*)&EffectStatus, 4);
		file.read((char*)&Level, 4);
	}

	// 각각의 SoundID를 load한다.
	const int max = GetActionMax();
	if (legacy)
	{
		const int legacyActions = CreatureActionCount(ct, SpriteTypes[0], true);
		TYPE_SOUNDID sounds[LegacySlayerActions];
		int counts[LegacySlayerActions];
		file.read(reinterpret_cast<char*>(sounds), legacyActions * SIZE_SOUNDID);
		file.read(reinterpret_cast<char*>(counts), legacyActions * sizeof(int));

		// These indices follow the two Slayer action enumerations. Other tribes
		// retain the original indices and append the newer actions at the end.
		static constexpr int slayerOrder[] = {
			0, 1, 2, 3, 4, 5, 6, 7, 8, 13, 14, 9, 10, 15, 16, 12, 18,
			19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34
		};
		if (IsSlayer())
		{
			for (int i = 0; i < static_cast<int>(sizeof(slayerOrder) / sizeof(slayerOrder[0])) && i < max; ++i)
			{
				m_pActionSound[i] = sounds[slayerOrder[i]];
				m_pActionCount[i] = counts[slayerOrder[i]];
			}
		}
		else
		{
			const int commonActions = (std::min)(legacyActions, max);
			std::copy_n(sounds, commonActions, m_pActionSound);
			std::copy_n(counts, commonActions, m_pActionCount);
		}
	}
	else
	{
		file.read(reinterpret_cast<char*>(m_pActionSound), max * SIZE_SOUNDID);
		file.read(reinterpret_cast<char*>(m_pActionCount), max * sizeof(int));
	}

	// 각각의 SoundID를 load한다.
	//---------------------------------------------------------------
	// 슬레이어 NPC 복장 정보
	//---------------------------------------------------------------
	if (pItemWearInfo!=NULL)
	{
		delete pItemWearInfo;
		pItemWearInfo = NULL;
	}

	bool bExistItemWearInfo;
	
	file.read((char*)&bExistItemWearInfo, 1);

	if (bExistItemWearInfo)
	{
		pItemWearInfo = new ITEM_WEARINFO;
		pItemWearInfo->LoadFromFile( file );
	}
	if (legacy)
		return;

	file.read((char*)&bFade, 1);
	file.read((char*)&bFadeShadow, 1);

	file.read((char*)&EffectSpriteType, 4);// 몬스터 몸에 붙는 이팩트 스프라이트
}

//----------------------------------------------------------------------
// assign operator = 
//----------------------------------------------------------------------
void				
CREATURETABLE_INFO::operator = (const CREATURETABLE_INFO& creatureInfo)
{
	Name		= creatureInfo.Name;
	SpriteTypes.Init(creatureInfo.SpriteTypes.GetSize());

	for(int st = 0; st< creatureInfo.SpriteTypes.GetSize(); st++)
		SpriteTypes[st] = creatureInfo.SpriteTypes[st];

	bMale		= creatureInfo.bMale;
	SetCreatureTribe( creatureInfo.m_CreatureTribe );

	MoveTimes		= creatureInfo.MoveTimes;
	MoveRatio		= creatureInfo.MoveRatio;
	MoveTimesMotor	= creatureInfo.MoveTimesMotor;
	Height			= creatureInfo.Height;
	Width			= creatureInfo.Width;
	DeadHeight		= creatureInfo.DeadHeight;
	DeadActionInfo	= creatureInfo.DeadActionInfo;
	ColorSet		= creatureInfo.ColorSet;
	bFlyingCreature = creatureInfo.bFlyingCreature;
	FlyingHeight	= creatureInfo.FlyingHeight;
	bHeadCut		= creatureInfo.bHeadCut;
	HPBarWidth		= creatureInfo.HPBarWidth;
	ChangeColorSet = creatureInfo.ChangeColorSet;
	ShadowCount		= creatureInfo.ShadowCount;
	EffectStatus	= creatureInfo.EffectStatus;
	Level			= creatureInfo.Level;
	bFade			= creatureInfo.bFade;
	bFadeShadow		= creatureInfo.bFadeShadow;
	EffectSpriteType = creatureInfo.EffectSpriteType;

	// 각각의 SoundID를 load한다.
	int max = GetActionMax();
	for (int i=0; i<max; i++)
	{
		m_pActionSound[i] = creatureInfo.m_pActionSound[i];
	}

	// 각각의 SoundID를 load한다.
	for (int i=0; i<max; i++)
	{
		m_pActionCount[i] = creatureInfo.m_pActionCount[i];
	}

	if (pItemWearInfo!=NULL)
	{
		delete pItemWearInfo;
		pItemWearInfo = NULL;
	}

	if (creatureInfo.pItemWearInfo!=NULL)
	{
		pItemWearInfo = new ITEM_WEARINFO;
		
		*pItemWearInfo = *(creatureInfo.pItemWearInfo);
	}	
}
//void
//CREATURETABLE_INFO::SaveToCSVFile(std::ofstream& file, unsigned int CreatureID)
//{
//	SaveNumberToCSVFile(file, CreatureID);
//	SaveStringToCSVFile(file, Name);
//}

//----------------------------------------------------------------------
//
// constructor / destructor
// 
//----------------------------------------------------------------------
CreatureSpriteTypeMapper::CreatureSpriteTypeMapper()
{
}

CreatureSpriteTypeMapper::~CreatureSpriteTypeMapper()
{
}

//----------------------------------------------------------------------
// Init
//----------------------------------------------------------------------
void	
CreatureSpriteTypeMapper::Init(int numSpriteTypes)
{
	Release();

	m_CreatureSpriteTypes.resize( numSpriteTypes );

	for (int i=0; i<numSpriteTypes; i++)
	{
		m_CreatureSpriteTypes[i] = NULL;
	}
}

//----------------------------------------------------------------------
// Release
//----------------------------------------------------------------------
void	
CreatureSpriteTypeMapper::Release()
{
	int numSpriteTypes = m_CreatureSpriteTypes.capacity();

	for (int i=0; i<numSpriteTypes; i++)
	{
		if (m_CreatureSpriteTypes[i] != NULL)
		{
			delete m_CreatureSpriteTypes[i];
			m_CreatureSpriteTypes[i] = NULL;
		}
	}
}


//----------------------------------------------------------------------
// Add CreatureType
//----------------------------------------------------------------------
void	
CreatureSpriteTypeMapper::AddCreatureType(TYPE_SPRITEID spriteID, WORD creatureType)
{
	if (m_CreatureSpriteTypes[spriteID]==NULL)
	{
		CREATURE_TYPES* pCreatureTypes = new CREATURE_TYPES;
		pCreatureTypes->push_back( creatureType );

		m_CreatureSpriteTypes[spriteID] = pCreatureTypes;
	}
	else
	{
		m_CreatureSpriteTypes[spriteID]->push_back( creatureType );
	}
}

//----------------------------------------------------------------------
// Get Random CreatureType
//----------------------------------------------------------------------
int		
CreatureSpriteTypeMapper::GetRandomCreatureType(TYPE_SPRITEID spriteID) const
{
	const int defaultCreatureType = 28;

	if (spriteID > m_CreatureSpriteTypes.capacity())
	{
		// 블러드 워록 default - -;
		return defaultCreatureType;
	}

	const CREATURE_TYPES* pCreatureTypes = m_CreatureSpriteTypes[spriteID];

	int numCreatures = pCreatureTypes->capacity();

	if (numCreatures==0)
	{
		return defaultCreatureType;
	}

	int selectNum = rand()%numCreatures;

	return (*pCreatureTypes)[selectNum];
}

//----------------------------------------------------------------------
// Save To File
//----------------------------------------------------------------------
void				
CreatureSpriteTypeMapper::SaveToFile(std::ofstream& file)
{
	int numSpriteTypes = m_CreatureSpriteTypes.capacity();

	file.write((const char*)&numSpriteTypes, 4);

	for (int i=0; i<numSpriteTypes; i++)
	{
		CREATURE_TYPES* pCreatureTypes = m_CreatureSpriteTypes[i];

		if (pCreatureTypes==NULL)
		{
			int numCreatureTypes = 0;
			file.write((const char*)&numCreatureTypes, 4);
		}
		else
		{
			int numCreatureTypes = pCreatureTypes->size();

			file.write((const char*)&numCreatureTypes, 4);

			for (int j=0; j<numCreatureTypes; j++)
			{
				WORD num = (*pCreatureTypes)[j];
				file.write((const char*)&num, 2);
			}
		}
	}
}

//----------------------------------------------------------------------
// Load From File
//----------------------------------------------------------------------
void				
CreatureSpriteTypeMapper::LoadFromFile(ivfstream& file)
{
	int numSpriteTypes;
	
	file.read((char*)&numSpriteTypes, 4);
	
	Init( numSpriteTypes );

	for (int i=0; i<numSpriteTypes; i++)
	{
		CREATURE_TYPES* pCreatureTypes = new CREATURE_TYPES;
		
		m_CreatureSpriteTypes[i] = pCreatureTypes;

		int numCreatureTypes;
		
		file.read((char*)&numCreatureTypes, 4);

		pCreatureTypes->resize( numCreatureTypes );

		for (int j=0; j<numCreatureTypes; j++)
		{
			WORD creatureType;
			file.read((char*)&creatureType, 2);

			(*pCreatureTypes)[j] = creatureType;
		}
	}
}
//--------------------------------------------------------------------------
// Save String To Text File
//--------------------------------------------------------------------------
//void 
//CREATURETABLE_INFO::SaveStringToCSVFile(std::ofstream& file, const MString& value)
//{
//	int length = value.GetLength();
//	if(length)
//	{
//		char* szCSVBuf = new char[length + 1];
//		strcpy(szCSVBuf, value.GetString());
//		for(int i = 0; i < length; ++i)
//			if(szCSVBuf[i] == ',' || szCSVBuf[i] == '\n') szCSVBuf[i] = ' ';		// 콤마를 공백으로 변환
//		file << szCSVBuf;	
//		delete [] szCSVBuf;
//	}
//	else
//	{
//		file << CSV_NULL_VALUE;	
//	}
//	file << ',';
//	file << '\n';
//}
//--------------------------------------------------------------------------
// Save Number To Text File
//--------------------------------------------------------------------------
//void 
//CREATURETABLE_INFO::SaveNumberToCSVFile(std::ofstream& file, int value, int null)
//{
//	if(null == value)
//		file << CSV_NULL_VALUE;
//	else
//		file << (int)value;
//	file << ',';
//}
