//////////////////////////////////////////////////////////////////////////////
// Filename    : NPCShopTemplate.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "NPCShopTemplate.h"
#include "DB.h"
#include <iomanip>

extern Connection* g_pConnection;

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void createNPCShopTemplateFile(string npc_filename, string shop_filename)
{
	ofstream file;

	// NPC 파일을 위한 변수들
	int    numberOfNPC;
	int    NPCID[500];
	string NPCName[500];
	string NPCDescription[500];
	int    templateCount[500] = {0,};
	int    totalCount = 0;

	// SHOP_TEMPLATE 파일을 위한 변수들.
	uint        ID;             // 4
	BYTE        rackType;       // 1 + 4 = 5
	int         itemClass;      // 4 + 5 = 9
	WORD        minItemType;    // 2 + 9 = 11
	WORD        maxItemType;    // 2 + 11 = 13
	BYTE        minOptionLevel; // 1 + 13 = 14
	BYTE        maxOptionLevel; // 1 + 14 = 15
	DWORD       totalNumber;
	int         stCount = 0;

	/////////////////////////////////////////////////////////////////////////////////////////////
	// DB 연결을 확립한다.
	/////////////////////////////////////////////////////////////////////////////////////////////
	Statement*  pStmt   = g_pConnection->createStatement();
	Result*     pResult = NULL;

	/////////////////////////////////////////////////////////////////////////////////////////////
	// NPC 파일 만들기
	/////////////////////////////////////////////////////////////////////////////////////////////
	
	cout << "NPC 파일 만들기를 시작합니다." << endl;
	
	// 파일을 연다.
	file.open(npc_filename.c_str(), ios::out | ios::binary | ios::trunc);
	if (!file)
	{
		cerr << npc_filename << "을 열 수 없습니다." << endl;
		return;
	}

	// NPC ID 및 그 총수를 확인한다.
	pResult = pStmt->executeQuery("SELECT Name, NPCID, Description FROM NPC");
	numberOfNPC = pResult->getRowCount();
	file.write((char*)&numberOfNPC, sizeof(int));

	// 각각의 NPC ID를 일단 배열에다 저장해둔다.
	int count = 0;
	while (pResult->next())
	{
		NPCName[count]		  = pResult->getString(1);
		NPCID[count]          = pResult->getInt(2);
		NPCDescription[count] = pResult->getString(3);
		count++;
	}
	
	// 각각의 NPC에 대한 ShopTemplate 데이터를 얻어와 파일에다 쓴다.
	cout << "---------------------------------------------------------------" << endl;
	cout << "[NPCID] ShopTemplateIDs...." << endl;
	for (int i=0; i<numberOfNPC; i++)
	{
		pResult = pStmt->executeQuery("SELECT ID from ShopTemplate where ShopType in (0, 2) AND NPCID = %d", NPCID[i]);

		// NPCID를 쓴다.
		file.write((char*)&NPCID[i], sizeof(int));

		// npc name
		int namelen = NPCName[i].size();
		file.write((char*)&namelen, sizeof(int));

		// 디스크립션을 쓴다.
		file.write(NPCName[i].c_str(), namelen);

		// 샵 템플릿의 갯수를 쓴다.
		int rowCount = pResult->getRowCount();
		file.write((char*)&rowCount, sizeof(int));
		templateCount[i] = rowCount;

		cout << "[" << NPCID[i] << "] ";

		// 각각의 id를 쓴다.
		while (pResult->next())
		{
			int id = pResult->getInt(1);
			file.write((char*)&id, sizeof(uint));
			totalCount++;

			cout << id << " ";
		}
		cout << endl;

		// 디스크립션 길이를 쓴다.
		int length = NPCDescription[i].size();
		file.write((char*)&length, sizeof(int));

		// 디스크립션을 쓴다.
		file.write(NPCDescription[i].c_str(), length);

		//cout << "length:"      << length << endl;
		//cout << "Description:" << NPCDescription[i] << endl;
	}

	// 확인용 메시지 출력
	cout << "총 NPC의 숫자는 [" << numberOfNPC << "]입니다." << endl;
	cout << "각각의 NPC의 ID와 샵템플릿의 갯수는 다음과 같습니다." << endl;
	for (int i=0; i<numberOfNPC; i++)
	{
		cout << "[" << i+1 << "]번째 NPC ID : " << NPCID[i] << " >> ";
		cout << "샵템플릿 갯수 : " << templateCount[i] << endl;
	}
	cout << "총 노멀 샵템플릿의 숫자는 [" << totalCount << "]입니다." << endl;
	cout << "NPC 파일 만들기를 성공적으로 완료했습니다." << endl << endl;

	file.close();

	/////////////////////////////////////////////////////////////////////////////////////////////
	// SHOP_TEMPLATE 파일 만들기
	/////////////////////////////////////////////////////////////////////////////////////////////
	
	cout << "SHOP_TEMPLATE 파일 만들기를 시작합니다." << endl;
	
	file.open(shop_filename.c_str(), ios::out | ios::binary | ios::trunc);
	if (!file)
	{
		cerr << shop_filename << "을 열 수 없습니다." << endl;
		return;
	}

	pResult = pStmt->executeQuery("SELECT ID, ShopType, ItemClass, MinItemType, MaxItemType, MinOptionLevel, MaxOptionLevel from ShopTemplate where ShopType in (0, 2)");

	// 총 노멀 샵 템플릿 로우 갯수를 읽어들이고...
	totalNumber = pResult->getRowCount();
	if (totalNumber == 0) 
	{
		cerr << "샵템플릿 테이블이 없습니다." << endl;
		return;
	}
	file.write((char*)&totalNumber, sizeof(DWORD));

	stCount = 0;
	cout << std::setw(6)  << "####";
	cout << std::setw(8)  << "    ID";
	cout << std::setw(8)  << " RType";
	cout << std::setw(9) << " IClass";
	cout << std::setw(11) << " MinIType";
	cout << std::setw(11) << " MaxIType";
	cout << std::setw(12) << " MinOLevel";
	cout << std::setw(12) << " MaxOLevel" << endl;

	// 각각의 로우를 파일에다 쓴다.
	while (pResult->next())
	{
		ID             = pResult->getUInt(1);
		rackType       = pResult->getBYTE(2);
		itemClass      = pResult->getInt(3);
		minItemType    = pResult->getWORD(4);
		maxItemType    = pResult->getWORD(5);
		minOptionLevel = pResult->getBYTE(6);
		maxOptionLevel = pResult->getBYTE(7);
		
		file.write((char*)&ID,            sizeof(uint));
		file.write((char*)&rackType,      sizeof(BYTE));
		file.write((char*)&itemClass,     sizeof(int));
		file.write((char*)&minItemType,   sizeof(WORD));
		file.write((char*)&maxItemType,   sizeof(WORD));
		file.write((char*)&minOptionLevel, sizeof(BYTE));
		file.write((char*)&maxOptionLevel, sizeof(BYTE));

		cout << std::setw(6)  << (int)stCount+1;
		cout << std::setw(8)  << (int)ID;
		cout << std::setw(8) << (int)rackType;
		cout << std::setw(9) << (int)itemClass;
		cout << std::setw(11) << (int)minItemType;
		cout << std::setw(11) << (int)maxItemType;
		cout << std::setw(12) << (int)minOptionLevel;
		cout << std::setw(12) << (int)maxOptionLevel << endl;

		stCount++;
	}

	cout << "총 노멀 샵템플릿의 갯수는 " << totalNumber << "입니다." << endl;
	cout << "성공적으로 SHOP_TEMPLATE 파일을 생성했습니다." << endl;

	SAFE_DELETE(pStmt);

	file.close();
}

