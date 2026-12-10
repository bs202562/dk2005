//----------------------------------------------------------------------
// MEffectSpriteTypeTable.cpp
//----------------------------------------------------------------------
#include "Client_PCH.h"
#include "MEffectSpriteTypeTable.h"
#include "ResourceTableReader.h"


//----------------------------------------------------------------------
// Global
//----------------------------------------------------------------------
EFFECTSPRITETYPE_TABLE*			g_pEffectSpriteTypeTable = NULL;
MActionEffectSpriteTypeTable*	g_pActionEffectSpriteTypeTable = NULL;

//----------------------------------------------------------------------
//
//		FRAME_TYPE
//
//----------------------------------------------------------------------
void		
FRAME_TYPE::SaveToFile(std::ofstream& file)
{
	file.write((const char*)&FrameID, SIZE_FRAMEID);
}

void		
FRAME_TYPE::LoadFromFile(ivfstream& file)
{
	file.read((char*)&FrameID, SIZE_FRAMEID);
}

//----------------------------------------------------------------------
//
//		ACTION_FRAMEID_ARRAY
//
//----------------------------------------------------------------------
ACTION_FRAMEID_ARRAY::ACTION_FRAMEID_ARRAY()
{
	Init( ACTION_MAX_SLAYER );
}

ACTION_FRAMEID_ARRAY::~ACTION_FRAMEID_ARRAY()
{
}

//----------------------------------------------------------------------
//
//		MActionEffectSpriteTypeTable
//
//----------------------------------------------------------------------
MActionEffectSpriteTypeTable::MActionEffectSpriteTypeTable()
{
}

MActionEffectSpriteTypeTable::~MActionEffectSpriteTypeTable()
{
}

//----------------------------------------------------------------------
//
//		EFFECTSPRITETYPETABLE_INFO
//
//----------------------------------------------------------------------
//----------------------------------------------------------------------
// Save
//----------------------------------------------------------------------
EFFECTSPRITETYPETABLE_INFO::EFFECTSPRITETYPETABLE_INFO()
{
	bPairFrameBack = false;
}

void			
EFFECTSPRITETYPETABLE_INFO::SaveToFile(std::ofstream& file)
{
	BYTE bt = (BYTE)BltType;
	file.write((const char*)&bt, 1);
	file.write((const char*)&FrameID, SIZE_FRAMEID);			

	BYTE flag=0;
	
	flag = ( (RepeatFrame==true)<<1 ) | ( bPairFrameBack == true );

	file.write((const char*)&flag, 1);

	file.write((const char*)&ActionEffectFrameID, SIZE_FRAMEID);
	//file.write((const char*)&PairFrameID, SIZE_FRAMEID);	
	file.write((const char*)&FemaleEffectSpriteType, SIZE_EFFECTSPRITETYPE);		

	//----------------------------------------------------------
	// Pair FrameID List
	//----------------------------------------------------------
	BYTE numPair = PairFrameIDList.size();
	file.write((const char*)&numPair, 1);

	FRAMEID_LIST::const_iterator iFrame = PairFrameIDList.begin();

	while (iFrame != PairFrameIDList.end())
	{
		TYPE_FRAMEID frameID = *iFrame;

		file.write((const char*)&frameID, SIZE_FRAMEID);

		++iFrame;
	}

	//----------------------------------------------------------
	// Color Group Map
	//----------------------------------------------------------
	BYTE numColorGroup = ColorGroupMap.size();
	file.write((const char*)&numColorGroup, 1);

	COLORGROUP_MAP::const_iterator iColorGroup = ColorGroupMap.begin();

	while (iColorGroup != ColorGroupMap.end())
	{
		Color_t color							= iColorGroup->first;
		TYPE_EFFECTSPRITETYPE effectSpriteType	= iColorGroup->second;

		file.write((const char*)&color, szColor);
		file.write((const char*)&effectSpriteType, SIZE_EFFECTSPRITETYPE);

		++iColorGroup;
	}
}

//----------------------------------------------------------------------
// Load
//----------------------------------------------------------------------
void			
EFFECTSPRITETYPETABLE_INFO::LoadFromFile(ivfstream& file, bool legacy)
{
	BYTE bt;
	file.read((char*)&bt, 1);
	BltType = (BLT_TYPE)bt;
	file.read((char*)&FrameID, SIZE_FRAMEID);	
	BYTE flag;
	
	file.read((char*)&flag, 1);
	
	RepeatFrame = (flag>>1)&0x1;
	bPairFrameBack = (flag)&0x1;

	file.read((char*)&ActionEffectFrameID, SIZE_FRAMEID);
	//file.read((char*)&PairFrameID, SIZE_FRAMEID);	
	file.read((char*)&FemaleEffectSpriteType, SIZE_EFFECTSPRITETYPE);	

	//----------------------------------------------------------
	// Pair FrameID List
	//----------------------------------------------------------
	PairFrameIDList.clear();

	BYTE numPair;	
	file.read((char*)&numPair, 1);

	TYPE_FRAMEID frameID;
	int intNumPair = numPair;
	for (int i=0; i<intNumPair; i++)
	{	
		file.read((char*)&frameID, SIZE_FRAMEID);

		PairFrameIDList.push_back( frameID );
	}


	//----------------------------------------------------------
	// Color Group Map
	//----------------------------------------------------------
	ColorGroupMap.clear();
	if (legacy)
		return;

	BYTE numColorGroup;	
	file.read((char*)&numColorGroup, 1);

	Color_t color;
	TYPE_EFFECTSPRITETYPE effectSpriteType;

	int intColorGroup = numColorGroup;

	for(int i = 0; i < numColorGroup; i++)
	{	
		file.read((char*)&color, szColor);
		file.read((char*)&effectSpriteType, SIZE_EFFECTSPRITETYPE);

		ColorGroupMap.insert( COLORGROUP_MAP::value_type(color, effectSpriteType) );
	}
}

namespace
{
bool ReadEffectSpriteLayout(ResourceTableReader& reader, bool legacy, int& count)
{
    constexpr int fieldsBeforePairCount = 1 + SIZE_FRAMEID + 1 + SIZE_FRAMEID + SIZE_EFFECTSPRITETYPE;
    if (!reader.Read(count) || count <= 0 || count > reader.Remaining() / (fieldsBeforePairCount + 1))
        return false;

    for (int i = 0; i < count; ++i)
    {
        BYTE pairs;
        if (!reader.Skip(fieldsBeforePairCount) || !reader.Read(pairs) || !reader.Skip(pairs * SIZE_FRAMEID))
            return false;

        if (!legacy)
        {
            BYTE colorGroups;
            if (!reader.Read(colorGroups) || !reader.Skip(colorGroups * (szColor + SIZE_EFFECTSPRITETYPE)))
                return false;
        }
    }
    return reader.AtEnd();
}
}

bool LoadEffectSpriteResource(EFFECTSPRITETYPE_TABLE& table, ivfstream& file)
{
    ResourceTableReader reader(file);
    int count;
    const bool legacy = !ReadEffectSpriteLayout(reader, false, count);
    if (legacy)
    {
        reader.Rewind();
        if (!ReadEffectSpriteLayout(reader, true, count))
            return false;
    }

    reader.Rewind();
    reader.Skip(sizeof(count));
    table.Release();
    table.Init(count);
    for (int i = 0; i < count; ++i)
        table[i].LoadFromFile(file, legacy);
    return true;
}
