//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "StringStream.h"
#include "Utility.h"
#include <vector>
#include <map>
//#include <hash_map>

typedef std::map<uint,uint> MAP_STORAGE;
MAP_STORAGE g_SubInventory, g_Belt, g_Armsband;


const int numItemTableName = 107 - 4 - 3 - 2;
const string itemTableName[numItemTableName] = 
{
	"ARObject",                      
//	"BeltObject",     //record itemid               
	"BladeObject",                   
	"BloodBibleObject",              
	"BloodBibleSignObject",          
	"BombMaterialObject",            
	"BombObject",                    
	"BraceletObject",                
//	"BulletinBoardObject",           
	"CallNPCCardObject",            
	"CarryingReceiverObject",        
	"CastleSymbolObject",            
	"CheckMoneyObject",              
	"CoatObject",                    
	"CodeSheetObject",               
	"CommonQuestItemObject",         
	"ComposMeiObject",               
	"ContractOfBloodObject",        
	"CoreZapObject",                 
	"CoupleRingObject",              
	"CrossObject",                   
	"CueOfAdamObject",               
	"DermisObject",                  
	"DyePotionObject",               
	"ETCObject",                     
	"EffectItemObject",              
	"EtherealChainObject",           
	"EventETCObject",                
	"EventGiftBoxObject",            
	"EventItemObject",               
	"EventStarObject",               
	"EventTreeObject",               
	"FasciaObject",                  
	"GQuestItemObject",              
	"GloveObject",                   
//	"GoodsListObject",               
	"HelmObject",                    
	"HolyWaterObject",               
	"KeyObject",                     
                  
	"LearningItemObject",            
	"LuckyBagObject",                
	"MaceObject",                    
	"MagazineObject",                
	"MineObject",                    
	"MittenObject",                  
	"MixingItemObject",              
	"MoneyObject",                   
	"MoonCardObject",                
	"MotorcycleObject",              
	"NecklaceObject",                
      
//	"PCRoomLottoObject",             
	"PersonaObject",                 
	"PetEnchantItemObject",          
	"PetFoodObject",                 
	"PetItemObject",               
	"PotionObject",                                     
	"QuestItemObject",               
	"RelicObject",                   
	"ResurrectItemObject",           
	"RingObject",                    
	"SGObject",                      
	"SMGObject",                     
	"SMSItemObject",                 
	"SRObject",                      
	            
	"ShieldObject",                  
	"ShoesObject",                   
	"ShoulderArmorObject",          
	"SkillBookObject",               
	"SkullObject",                   
	"SlayerPortalItemObject",        
	"SlayerTunningItemObject",       
//	"SubInventoryObject",         //record itemid   
	"SweeperObject",                 
	"SwordObject",                   
	"TrapItemObject",                
	"TrouserObject",                 
      
	"WarItemObject",                 
	"WaterObject",     

	"VampireAmuletObject",           
	"VampireBraceletObject",         
	"VampireCoatObject",             
	"VampireCoupleRingObject",       
	"VampireETCObject",              
	"VampireEarringObject",          
	"VampireNecklaceObject",         
	"VampirePortalItemObject",       
	"VampireRingObject",             
	"VampireTunningItemObject",      
	"VampireWeaponObject",           
	"VampireWingItemObject",
	"SerumObject",       

//	"OustersArmsbandObject",         //record itemid
	"OustersBootsObject",            
	"OustersChakramObject",          
	"OustersCircletObject",          
	"OustersCoatObject",             
	"OustersHarmonicPendentObject",  
	"OustersPendentObject",          
	"OustersRingObject",             
	"OustersStoneObject",            
	"OustersSummonItemObject",       
	"OustersTunningItemObject",      
	"OustersWingItemObject",         
	"OustersWristletObject",    
//	"LarvaObject", 
//	"PupaObject", 

//	"WeekItemListObject",     need deal with OwnerID ,Name        
};


void string_replace(string & strBig, const string & strsrc, const string &strdst)
{        
	string::size_type pos=0;        
	string::size_type srclen=strsrc.size();        
	string::size_type dstlen=strdst.size();        
	while( (pos=strBig.find(strsrc, pos)) != string::npos)
	{                
		strBig.replace(pos, srclen, strdst);                
		pos += dstlen;        
	}
}

//--------------------------------------------------------------------------------
// copy Charactes
//--------------------------------------------------------------------------------
// 종족에 따라서.. 카피할 필요가 없네. - -;
// Slayer, Vampire 두 테이블의 것을 모두 카피해야한다.
//
// sourceCharacterName의 것을 
// newCharacterName, targetAccountName, emptySlot으로...
//--------------------------------------------------------------------------------

bool
copyTable(const string TableName, bool isUnusedItemID, MAP_STORAGE& m_map)
{
	cout << "[Copying TableName:]" << TableName <<endl;

	Statement* pStmtD1 = g_pConnectionD1->createStatement();

	Statement* pStmtS2 = g_pConnectionS2->createStatement();
	StringStream tableInfo, tableFiledInfo;
	tableInfo << "SHOW FIELDS FROM " << TableName;

	Result* pResult = pStmtS2->executeQuery(tableInfo.toString());
	int count = pResult->getRowCount();
	int i = 0, ItemID_Index = -1, Storage_Index = -1, StorageID_Index = -1;
	uint MaxItemID=0;
	while(pResult->next())
	{
		string str = pResult->getString(1);
		
		if(i == count -1)
			tableFiledInfo << str;
		else
			tableFiledInfo << str << ",";

		if(str == "ItemID")
			ItemID_Index = i;
		else if(str == "Storage")
			Storage_Index = i;
		else if(str == "StorageID")
			StorageID_Index = i;

		i++;
	}

	//-------------------------------
	if(isUnusedItemID)
	{
		tableInfo.flush();
		tableInfo << "SELECT ifnull(max(ItemID),0) FROM " << TableName;
		Result* pResult3 = pStmtD1->executeQuery(tableInfo.toString());
		if(pResult3->next())
				MaxItemID = pResult3->getInt(1);
		cout << "Table[" << TableName << "] MaxItemID:" << MaxItemID << ", ItemID_Index:" << ItemID_Index << ", Storage_Index:" << Storage_Index << ", StorageID_Index:" << StorageID_Index <<endl;
	}

	
	tableInfo.flush();
	tableInfo << "SELECT " << tableFiledInfo.toString() << " FROM " << TableName;
//	cout << "tableInfo : " << tableInfo.toString() << endl;

	Result* pResult2 = pStmtS2->executeQuery(tableInfo.toString());
	while(pResult2->next())
	{
		int k = 0;
		int Storage_type = -1;
		StringStream tableValueInfo;
		for(; k<count; k++)
		{
			string str = pResult2->getString(k+1);
			string_replace(str, "'", "\\'");

			if(k == ItemID_Index && ItemID_Index != -1)
			{
				if(isUnusedItemID && MaxItemID!=0)
					tableValueInfo << "'" << ++MaxItemID << "',";
				else
					tableValueInfo << "'" << str << "',";
			}
			else if(k == Storage_Index && Storage_Index != -1)
			{
				Storage_type = atoi(str.c_str());

				tableValueInfo << "'" << str << "',";
			}
			else if(k == StorageID_Index && StorageID_Index != -1)
			{
				int StorageID = atoi(str.c_str());

				if(Storage_type == 0 && StorageID != 0)	//SubInventory
					tableValueInfo << "'" << g_SubInventory[StorageID] << "',";
				else if(Storage_type == 2 && StorageID != 0)   //Belt (Slayer or Ousters)
					tableValueInfo << "'" << m_map[StorageID] << "',";
				else
					tableValueInfo << "'" << str << "',";
			}
			else
				tableValueInfo << "'" << str << "',";

		}

		string strValueInfo = tableValueInfo.toString();
		strValueInfo.erase(strValueInfo.size() - 1, 1);
		//tableValueInfo.erase(tableValueInfo.size()-1, tableValueInfo.size());
		
		StringStream insertSql;
		insertSql << "INSERT INTO " << TableName << "(" << tableFiledInfo.toString() << ") VALUES(" << strValueInfo << ")";

		pStmtD1->executeQuery(insertSql.toString());

		//cout << "INSERT SQL:" << insertSql.toString() << endl << endl;
	}

	SAFE_DELETE(pStmtD1);
	SAFE_DELETE(pStmtS2);
	
	return true;
}

bool
copyTable(const string& TableName, MAP_STORAGE& m_map)
{
	cout << "[Copy TableName:]" << TableName <<endl;

	Statement* pStmtD1 = g_pConnectionD1->createStatement();

	Statement* pStmtS2 = g_pConnectionS2->createStatement();
	StringStream tableInfo, tableFiledInfo;
	tableInfo << "SHOW FIELDS FROM " << TableName;

	Result* pResult = pStmtS2->executeQuery(tableInfo.toString());
	int count = pResult->getRowCount();
	int i = 0, ItemID_Index=0;
	uint MaxItemID=0;
	while(pResult->next())
	{
		string str = pResult->getString(1);

		if(i == count -1)
			tableFiledInfo << str;
		else
			tableFiledInfo << str << ",";

		if(str == "ItemID")
			ItemID_Index = i;

		i++;
	}

	//-------------------------------

	tableInfo.flush();
	tableInfo << "SELECT ifnull(max(ItemID),0) FROM " << TableName;
	Result* pResult3 = pStmtD1->executeQuery(tableInfo.toString());
	if(pResult3->next())
		MaxItemID = pResult3->getInt(1);
	cout << "Table[" << TableName << "] MaxItemID:" << MaxItemID << ", ItemID_Index:" << ItemID_Index <<endl;


	tableInfo.flush();
	tableInfo << "SELECT " << tableFiledInfo.toString() << " FROM " << TableName;
	//	cout << "tableInfo : " << tableInfo.toString() << endl;

	Result* pResult2 = pStmtS2->executeQuery(tableInfo.toString());
	while(pResult2->next())
	{
		int k = 0;
		StringStream tableValueInfo;
		for(; k<count; k++)
		{
			string str = pResult2->getString(k+1);
			string_replace(str, "'", "\\'");

			if(k == ItemID_Index)
			{
				if(k == count-1)
				{
					if(MaxItemID!=0)
					{
						tableValueInfo << "'" << ++MaxItemID << "'";
						m_map[atoi(str.c_str())] = MaxItemID;
					}
					else
						tableValueInfo << "'" << str << "'";
				}
				else
				{
					if(MaxItemID!=0)
					{
						tableValueInfo << "'" << ++MaxItemID << "',";
						m_map[atoi(str.c_str())] = MaxItemID;
					}
					else
						tableValueInfo << "'" << str << "',";
				}

			}
			else
			{
				if(k == count-1)
					tableValueInfo << "'" << str << "'";
				else
					tableValueInfo << "'" << str << "',";
			}
		}

		//tableValueInfo.erase(tableValueInfo.size()-1, tableValueInfo.size());

		StringStream insertSql;
		insertSql << "INSERT INTO " << TableName << "(" << tableFiledInfo.toString() << ") VALUES(" << tableValueInfo.toString() << ")";

		pStmtD1->executeQuery(insertSql.toString());

		//cout << "INSERT SQL:" << insertSql.toString() << endl << endl;
	}

	SAFE_DELETE(pStmtD1);
	SAFE_DELETE(pStmtS2);

	return true;
}

bool
copyCharacter(const string& TableName)
{
	cout << "[Copy TableName:]" << TableName <<endl;

	Statement* pStmtD1 = g_pConnectionD1->createStatement();

	Statement* pStmtS2 = g_pConnectionS2->createStatement();
	StringStream tableInfo, tableFiledInfo;
	tableInfo << "SHOW FIELDS FROM " << TableName;

	Result* pResult = pStmtS2->executeQuery(tableInfo.toString());
	int count = pResult->getRowCount();
	int i = 0, PlayerID_Index=-1;
	uint MaxItemID=0;
	while(pResult->next())
	{
		string str = pResult->getString(1);
	
		if(i == count -1)
			tableFiledInfo << str;
		else
			tableFiledInfo << str << ",";

		if(str == "PlayerID")
			PlayerID_Index = i;

		i++;
	}

	//-------------------------------

	tableInfo.flush();
	tableInfo << "SELECT " << tableFiledInfo.toString() << " FROM " << TableName;
//	cout << "tableInfo : " << tableInfo.toString() << endl;

	Result* pResult2 = pStmtS2->executeQuery(tableInfo.toString());
	while(pResult2->next())
	{
		int k = 0;
		StringStream tableValueInfo;
		for(; k<count; k++)
		{
			string str = pResult2->getString(k+1);
			string_replace(str, "'", "\\'");

			if(k == PlayerID_Index && PlayerID_Index != -1)
			{
				str += "@2";
				if(k == count-1)	
					tableValueInfo << "'" << str << "'";
				else
					tableValueInfo << "'" << str << "',";
			}
			else
			{
				if(k == count-1)
					tableValueInfo << "'" << str << "'";
				else
					tableValueInfo << "'" << str << "',";
			}
		}

		//tableValueInfo.erase(tableValueInfo.size()-1, tableValueInfo.size());

		StringStream insertSql;
		insertSql << "INSERT INTO " << TableName << "(" << tableFiledInfo.toString() << ") VALUES(" << tableValueInfo.toString() << ")";

		pStmtD1->executeQuery(insertSql.toString());

		//cout << "INSERT SQL:" << insertSql.toString() << endl << endl;
	}

	SAFE_DELETE(pStmtD1);
	SAFE_DELETE(pStmtS2);

	return true;
}



//bool
//copyPlayerTable()
//{
//	string TableName = "Player";
//	cout << "[Copy TableName:]" << TableName << endl;
//
//	Statement* pStmtD1 = g_pConnectionD1->createStatement();
//
//	Statement* pStmtD2 = g_pConnectionS2->createStatement();
//	StringStream tableInfo, tableFiledInfo;
//	tableInfo << "SHOW FIELDS FROM " << TableName;
//
//	Result* pResult = pStmtD2->executeQuery(tableInfo.toString());
//	int count = pResult->getRowCount();
//	int i = 0, PlayerID_Index=-1;
//	uint MaxItemID=0;
//	while(pResult->next())
//	{
//		string str = pResult->getString(1);
//
//		if(i == count -1)
//			tableFiledInfo << str;
//		else
//			tableFiledInfo << str << ",";
//
//		if(str == "PlayerID")
//			PlayerID_Index = i;
//
//		i++;
//	}
//
//	//-------------------------------
//
//	tableInfo.flush();
//	tableInfo << "SELECT " << tableFiledInfo.toString() << " FROM " << TableName;
//	//	cout << "tableInfo : " << tableInfo.toString() << endl;
//
//	Result* pResult2 = pStmtD2->executeQuery(tableInfo.toString());
//	while(pResult2->next())
//	{
//		int k = 0;
//		StringStream tableValueInfo;
//		for(; k<count; k++)
//		{
//			string str = pResult2->getString(k+1);
//			string_replace(str, "'", "\\'");
//
//			if(k == PlayerID_Index && PlayerID_Index!=-1)
//			{
//				str += "@2";
//				if(k == count-1)	
//					tableValueInfo << "'" << str << "'";
//				else
//					tableValueInfo << "'" << str << "',";
//			}
//			else
//			{
//				if(k == count-1)
//					tableValueInfo << "'" << str << "'";
//				else
//					tableValueInfo << "'" << str << "',";
//			}
//		}
//
//		//tableValueInfo.erase(tableValueInfo.size()-1, tableValueInfo.size());
//
//		StringStream insertSql;
//		insertSql << "INSERT INTO " << TableName << "(" << tableFiledInfo.toString() << ") VALUES(" << tableValueInfo.toString() << ")";
//
//		pStmtD1->executeQuery(insertSql.toString());
//		//cout << "INSERT SQL:" << insertSql.toString() << endl << endl;
//	}
//
//	SAFE_DELETE(pStmtD1);
//	SAFE_DELETE(pStmtD2);
//
//	return true;
//}

//--------------------------------------------------------------------------------
// main
//--------------------------------------------------------------------------------
int main(int argc, char **argv)
{


	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "qldkdzk");

	//-----------select----
	g_pConnectionS1 = new Connection("localhost", "DARKEDEN_sx2", "elcastle", "qldkdzk");
	g_pConnectionS2 = new Connection("localhost", "DARKEDEN_sx2", "elcastle", "qldkdzk");

	//------------insert into---------------
	g_pConnectionD1 = new Connection("localhost", "DARKEDEN", "elcastle", "qldkdzk");
	g_pConnectionD2 = new Connection("localhost", "DARKEDEN", "elcastle", "qldkdzk");

	//-----------------------
	copyCharacter("Player");
	copyCharacter("Slayer");
	copyCharacter("Vampire");
	copyCharacter("Ousters");
	copyCharacter("WeekItemGive");
	copyCharacter("RedistributeAttr50Count");

	//	copyCharacter("GoodsListObject");

	//-----------------------------
	copyTable("SubInventoryObject",g_SubInventory);
	copyTable("BeltObject",g_Belt);
	copyTable("OustersArmsbandObject",g_Armsband);


	copyTable("LarvaObject", true, g_Armsband);
	copyTable("PupaObject", true, g_Armsband);

	////--------------------------------
	copyTable("SkillSave", false, g_Belt);
	copyTable("VampireSkillSave", false, g_Belt);
	copyTable("OustersSkillSave", false, g_Belt);

	copyTable("FlagSet", false, g_Belt);
	copyTable("GQuestSave", false, g_Belt);
	copyTable("GQuestGiveMax", false, g_Belt);
	copyTable("EventNewbie", false, g_Belt);
	copyTable("FriendList", false, g_Belt);
	copyTable("RankBonusData", false, g_Belt);
	copyTable("BulletinBoardObject",false, g_Belt);
	copyTable("GoodsListObject", false, g_Belt);
	copyTable("PCRoomLottoObject", false, g_Belt);
	copyTable("EffectBonusExp", false, g_Belt);
	copyTable("FriendWaitList", false, g_Belt);
	//ContributeDegree

	//-------------------------------------
	

	for(int i=0; i<numItemTableName; i++)
		copyTable(itemTableName[i], true, g_Belt);

	cout << "Data Copy Success!" <<endl;

	return 1;
}










