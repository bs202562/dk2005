//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "ServerItemInfo.h"
#include "OptionInfo.h"
#include "NPCShopTemplate.h"
#include "NPCScript.h"
#include "MonsterName.h"
#include "Guild.h"

//////////////////////////////////////////////////////////////////////////////
// global varibles
//////////////////////////////////////////////////////////////////////////////
Connection* g_pConnection = NULL;
Connection* g_pTransilConnection = NULL;
Connection* g_pWalaConnection = NULL;
Connection* g_pMoldaConnection = NULL;

int main(int argc, char* argv[])
{
	g_pConnection  = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	//g_pTransilConnection = new Connection("61.78.53.230", "DARKEDEN", "elcastle", "elca005");
	//_pWalaConnection = new Connection("61.78.53.234", "DARKEDEN", "elcastle", "elca005");
	//g_pMoldaConnection = new Connection("61.78.53.227", "DARKEDEN", "elcastle", "elca005");

	if (argc == 2)
	{
		int argument = atoi(argv[1]);

		if (argument == 0)
		{
			// 아이템 정보 파일을 생성한다.
			createServerItemInfoFile("./inf/ServerItemInfo.inf");
		} else if (argument == 1)
		{
			// 옵션 정보 파일을 생성한다.
			createOptionInfoFile("./inf/itemOption.inf");
		} else if (argument == 2)
		{
			// NPC 파일과 shop 템플릿 파일을 생성한다.
			createNPCShopTemplateFile("./inf/ServerNPC.inf", "./inf/ShopTemplate.inf");
		} else if (argument == 3)
		{
			// 스크립트 파일을 생성한다. 
			createNPCScriptFile("./inf/NPCScript.inf");
		} else if (argument == 4)
		{
			// 몬스터 파일을 생성한다.
			createMonsterNameFile("./inf/MonsterName.inf");
		}
	}
	else
	{
			createServerItemInfoFile("./inf/ServerItemInfo.inf");
			createOptionInfoFile("./inf/itemOption.inf");
			createNPCScriptFile("./inf/NPCScript.inf");
			createNPCShopTemplateFile("./inf/ServerNPC.inf", "./inf/ShopTemplate.inf");
			createMonsterNameFile("./inf/MonsterName.inf");
	}


	// 길드 파일을 생성한다
	//createGuildfile("./inf/Guild.inf");

	SAFE_DELETE(g_pConnection);

	return 1;
}










