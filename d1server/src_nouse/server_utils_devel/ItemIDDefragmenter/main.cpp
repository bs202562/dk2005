//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
// 특별한 프로그램은 아니고, 테이블에 존재하는 ItemID를 0부터 재배열하는
// 것이다. 벨트의 경우에는 Potion, Magazine과 연관이 있기 때문에 재배열하려면
// 약간 생각을 더해서 짜야 할 것이다.
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "StringStream.h"
#include "Utility.h"
#include "VSDateTime.h"

const string ItemTableName[] = 
{
	"",								//  0 모터사이클 및 키는 생략한다.
	"PotionObject",					//  1
	"WaterObject",					//  2
	"HolyWaterObject",				//  3
	"MagazineObject",				//  4
	"BombMaterialObject",			//  5
	"ETCObject",					//  6
	"",								//  7 모터 사이클 및 키는 생략한다.
	"RingObject",					//  8
	"BraceletObject",				//  9
	"NecklaceObject",				// 10
	"CoatObject",					// 11
	"TrouserObject",				// 12
	"ShoesObject",					// 13
	"SwordObject",					// 14
	"BladeObject",					// 15
	"ShieldObject",					// 16
	"CrossObject",					// 17
	"GloveObject",					// 18
	"HelmObject",					// 19
	"SGObject",						// 20
	"SMGObject",					// 21
	"ARObject",						// 22
	"SRObject",						// 23
	"BombObject",					// 24
	"MineObject",					// 25
	"",								// 26 벨트는 포션, 탄창이 타겟 ID를 가지고 있기 때문에 생략.
	"LearningItemObject",			// 27
	"MoneyObject",					// 28
	"",								// 29 CorpseObject가없다.
	"VampireRingObject",			// 30
	"VampireBraceletObject",		// 31
	"VampireNecklaceObject",		// 32
	"VampireCoatObject",			// 33
	"SkullObject",					// 34
	"MaceObject",					// 35
	"SerumObject",					// 36
	"VampireETCObject",				// 37
	"SlayerPortalItemObject",		// 38
	"VampirePortalItemObject",		// 39
	"EventGiftBoxObject",			// 40
	"EventStarObject"				// 41
};

const string ItemTableOriginalName[] = 
{
	"MotorcycleObject",				//  0
	"PotionObject",					//  1
	"WaterObject",					//  2
	"HolyWaterObject",				//  3
	"MagazineObject",				//  4
	"BombMaterialObject",			//  5
	"ETCObject",					//  6
	"KeyObject",					//  7
	"RingObject",					//  8
	"BraceletObject",				//  9
	"NecklaceObject",				// 10
	"CoatObject",					// 11
	"TrouserObject",				// 12
	"ShoesObject",					// 13
	"SwordObject",					// 14
	"BladeObject",					// 15
	"ShieldObject",					// 16
	"CrossObject",					// 17
	"GloveObject",					// 18
	"HelmObject",					// 19
	"SGObject",						// 20
	"SMGObject",					// 21
	"ARObject",						// 22
	"SRObject",						// 23
	"BombObject",					// 24
	"MineObject",					// 25
	"BeltObject",					// 26
	"LearningItemObject",			// 27
	"MoneyObject",					// 28
	"CorpseObject",					// 29
	"VampireRingObject",			// 30
	"VampireBraceletObject",		// 31
	"VampireNecklaceObject",		// 32
	"VampireCoatObject",			// 33
	"SkullObject",					// 34
	"MaceObject",					// 35
	"SerumObject",					// 36
	"VampireETCObject",				// 37
	"SlayerPortalItemObject",		// 38
	"VampirePortalItemObject",		// 39
	"EventGiftBoxObject",			// 40
	"EventStarObject"				// 41
};

const int ITEM_CLASS_MAX = 42;

int main(int argc, char** argv)
{
	cout << "STARTING DEFRAGMENTATION [" << VSDateTime::currentDateTime().toString() << "]" << endl;
	VSTime uptime = VSTime::currentTime();
	uptime.start();

	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");

	Statement* pSelectStmt = g_pConnection->createStatement();
	Statement* pUpdateStmt = g_pConnection->createStatement();

	for (int i=0; i<ITEM_CLASS_MAX; i++)
	{
		// ItemID 압축을 하지 않을 테이블은
		// 윗부분의 테이블 이름 문자열 배열에서 테이블 이름을
		// 빈 문자열로 만들어 주면 된다.
		if (ItemTableName[i] == "")
		{
			cout << "skipping " << ItemTableOriginalName[i] << " table..." << endl;
			continue;
		}

		cout << "STARTING " << ItemTableName[i] << " TABLE DEFRAGMENTATION..." << endl;

		StringStream selectSQL;
		selectSQL << "SELECT ItemID FROM " << ItemTableName[i] << " ORDER BY ItemID";

		// 모든 아이템 아이디들을 읽어온다.
		// 만일 테이블이 비어있다면 메시지를 출력하고, 
		// 다음 테이블로 넘어간다.
		Result* pResult = pSelectStmt->executeQuery(selectSQL.toString());
		if (pResult->getRowCount() == 0)
		{
			cout << ItemTableName[i] << " TABLE IS EMPTY..." << endl;
			continue;
		}

		DWORD NewItemID      = 0;
		DWORD OriginalItemID = 0;
		DWORD RowCount       = pResult->getRowCount();

		while (pResult->next())
		{
			OriginalItemID = pResult->getDWORD(1);
			NewItemID      = NewItemID + 1;

			StringStream updateSQL;
			updateSQL << "UPDATE " << ItemTableName[i] 
				<< " SET ItemID = " << NewItemID 
				<< " WHERE ItemID = " << OriginalItemID;

			pUpdateStmt->executeQuery(updateSQL.toString());
		}

		cout << "COMPLETED...(" << RowCount << ")" << endl;
	}

	SAFE_DELETE(pSelectStmt);
	SAFE_DELETE(pUpdateStmt);
	SAFE_DELETE(g_pConnection);

	cout << "FINISHED DEFRAGMENTATION [" << VSDateTime::currentDateTime().toString() << "]" << endl;
	cout << "TOTAL ELAPSED SECONDS = " << (uptime.elapsed()/1000) << endl;

	return 1;
}










