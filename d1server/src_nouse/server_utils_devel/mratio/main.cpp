//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "Treasure.h"
#include "ItemInfo.h"
#include "OptionInfo.h"
#include "MonsterInfo.h"
#include "DB.h"
#include <fstream.h>
#include <stdio.h>

void processMonsterInfo(MonsterInfo* pMonsterInfo);
void processItemType(int IClass, int MinILevel, int MaxILevel, int RatioModifier, float& TotalItemRatio, bool bDetail=false);
void processOptionType(int IClass, int MinOLevel, int MaxOLevel, int RatioModifier, float& TotaloptionRatio);

int main()
{
	////////////////////////////////////////////////////////////
	// DB 연결을 초기화
	////////////////////////////////////////////////////////////
	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005", 3306);

	////////////////////////////////////////////////////////////
	// 오브젝트를 생성
	////////////////////////////////////////////////////////////
	g_pItemInfoManager = new ItemInfoManager();
	g_pOptionInfoManager = new OptionInfoManager();
	g_pMonsterInfoManager = new MonsterInfoManager();

	////////////////////////////////////////////////////////////
	// 각종 정보들을 로드한다.
	////////////////////////////////////////////////////////////
	g_pItemInfoManager->load();
	g_pOptionInfoManager->load();
	g_pMonsterInfoManager->load();

	////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////
	/*
	hash_map<int, MonsterInfo*>& MonsterInfos = g_pMonsterInfoManager->getMonsterInfos();
	hash_map<int, MonsterInfo*>::iterator itr = MonsterInfos.begin();

	for (; itr != MonsterInfos.end(); itr++)
	{
		MonsterInfo* pMonsterInfo = itr->second;
		processMonsterInfo(pMonsterInfo);
	}
	*/

	char buf[1024];

	while (true)
	{
		memset(buf, 0, 1024);
		cout << "몬스터의 TYPE ID를 입력 (끝내기:999) >> ";
		cin >> buf;
		if (string(buf) == "999") break;

		int MonsterID = atoi(buf);
		MonsterInfo* pMonsterInfo = g_pMonsterInfoManager->getMonsterInfo(MonsterID);
		if (pMonsterInfo != NULL)
		{
			processMonsterInfo(pMonsterInfo);
		}
		else
		{
			cout << "잘못된 몬스터 TYPE ID입니다." << endl;
		}
	}

	////////////////////////////////////////////////////////////
	// 오브젝트들을 삭제
	////////////////////////////////////////////////////////////
	SAFE_DELETE(g_pItemInfoManager);
	SAFE_DELETE(g_pOptionInfoManager);
	SAFE_DELETE(g_pMonsterInfoManager);
	SAFE_DELETE(g_pConnection);

	return 1;
}

void processMonsterInfo(MonsterInfo* pMonsterInfo)
{
	if (pMonsterInfo == NULL) return;

	list<Treasure*>           NT        = pMonsterInfo->getNormalTreasureList();
	list<Treasure*>           DT        = pMonsterInfo->getDetailTreasureList();
	list<Treasure*>::iterator itr       = NULL;
	Treasure*                 pTreasure = NULL;

	int IClass, MinILevel, MaxILevel, MinOLevel, MaxOLevel, ItemRatioModifier, OptionRatioModifier;
	float TotalItemRatio, TotalOptionRatio;

	cout << "MonsterType:" << pMonsterInfo->getMonsterType() << ","
		<< "MonsterName:" << pMonsterInfo->getHName() << endl;

	cout << "NormalTreasures:" << endl;
	for (itr = NT.begin(); itr != NT.end(); itr++)
	{
		pTreasure = *itr;

		MinILevel           = pTreasure->getMinItemLevel(); 
		MaxILevel           = pTreasure->getMaxItemLevel();
		MinOLevel           = pTreasure->getMinOptionLevel();
		MaxOLevel           = pTreasure->getMaxOptionLevel();
		ItemRatioModifier   = pTreasure->getItemRatioModifier();
		OptionRatioModifier = pTreasure->getOptionRatioModifier();

		TotalItemRatio   = 0.0;
		TotalOptionRatio = 0.0;

		cout << "PossibleItems:" << endl;
		for (int i=0; i<ITEM_CLASS_MAX; i++)
		{
			if (g_pItemInfoManager->canLoot(i))
			{
				processItemType(i, MinILevel, MaxILevel, ItemRatioModifier, TotalItemRatio, false);
			}
		}

		cout << "PossibleOptions:" << endl;
		processOptionType(ITEM_CLASS_RING, MinOLevel, MaxOLevel, OptionRatioModifier, TotalOptionRatio);

		cout << "<<< TotalItemRatio : " << TotalItemRatio << "% >>> " <<  endl;
		cout << "<<< TotalOptionRatio : " << TotalOptionRatio << "% >>> " <<  endl;
	}

	cout << "DetailTreasures:" << endl;
	for (itr = DT.begin(); itr != DT.end(); itr++)
	{
		pTreasure = *itr;

		IClass              = pTreasure->getItemClass();
		MinILevel           = pTreasure->getMinItemLevel(); 
		MaxILevel           = pTreasure->getMaxItemLevel();
		MinOLevel           = pTreasure->getMinOptionLevel();
		MaxOLevel           = pTreasure->getMaxOptionLevel();
		ItemRatioModifier   = pTreasure->getItemRatioModifier();
		OptionRatioModifier = pTreasure->getOptionRatioModifier();

		TotalItemRatio   = 0.0;
		TotalOptionRatio = 0.0;

		cout << "PossibleItemTypes:" << endl;
		processItemType(IClass, MinILevel, MaxILevel, ItemRatioModifier, TotalItemRatio, true);
		cout << "PossibleOptionTypes:" << endl;
		processOptionType(IClass, MinOLevel, MaxOLevel, OptionRatioModifier, TotalOptionRatio);

		cout << "<<< TotalItemRatio : " << TotalItemRatio << "% >>> " <<  endl;
		cout << "<<< TotalOptionRatio : " << TotalOptionRatio << "% >>> " <<  endl;
	}

	cout << "******************************************************************************" << endl;
}

void processItemType(int IClass, int MinILevel, int MaxILevel, int RatioModifier, float& TotalItemRatio, bool bDetail)
{
	vector<int> possibleItemTypes = g_pItemInfoManager->getPossibleItemTypes(IClass, MinILevel, MaxILevel);
	int ItemCount = possibleItemTypes.size();

	if (ItemCount > 0)
	{
		for (int i=0; i<ItemCount; i++)
		{
			int IType = possibleItemTypes[i];
			ItemInfo* pItemInfo = g_pItemInfoManager->getItemInfo(IClass, IType);
			if (pItemInfo != NULL)
			{
				int ratio = (int)((float)pItemInfo->getRatio() * (float)RatioModifier / 100.0);
				
				ratio = min(ratio, 1000000);

				float finalRatio = (float)ratio/1000000.0/(float)ItemCount*100.0;

				if (!bDetail) finalRatio = finalRatio/(float)(g_pItemInfoManager->getPossibleItemClassCount());
				
				cout << "\t" << ItemClass2String[IClass] << "(" 
					 << IType << ")\t" 
					 << pItemInfo->getName() << "\t";

				printf("%f%%\n", finalRatio);

				TotalItemRatio += finalRatio;
			}
		}
	}
}

void processOptionType(int IClass, int MinOLevel, int MaxOLevel, int RatioModifier, float& TotalOptionRatio)
{
	vector<int> possibleOptionTypes = g_pOptionInfoManager->getPossibleOptionVector(IClass, MinOLevel, MaxOLevel);
	int OptionCount = possibleOptionTypes.size();

	if (OptionCount > 0)
	{
		for (int i=0; i<OptionCount; i++)
		{
			int OType = possibleOptionTypes[i];
			OptionInfo* pOptionInfo = g_pOptionInfoManager->getOptionInfo(OType);
			if (pOptionInfo != NULL)
			{
				int   ratio      = (int)((float)pOptionInfo->getRatio() * (float)RatioModifier / 100.0);

				ratio = min(ratio, 1000000);

				float finalRatio = (float)ratio/1000000.0*100.0/(float)OptionCount;

				cout << "\t" << getOptionName(OType) << "\t"; 
				printf("%f%%\n", finalRatio);

				TotalOptionRatio += finalRatio;
			}
		}
	}
}
