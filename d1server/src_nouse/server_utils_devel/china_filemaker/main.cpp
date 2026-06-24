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

int main()
{
	g_pConnection = new Connection("61.78.53.207", "DARKEDEN", "elcastle", "elca005");
	//g_pTransilConnection = new Connection("61.78.53.230", "DARKEDEN", "elcastle", "elca005");
	//g_pWalaConnection = new Connection("61.78.53.234", "DARKEDEN", "elcastle", "elca005");
	//g_pMoldaConnection = new Connection("61.78.53.227", "DARKEDEN", "elcastle", "elca005");

	// 아이템 정보 파일을 생성한다.
	createServerItemInfoFile("./inf/ServerItemInfo.inf");

	// 옵션 정보 파일을 생성한다.
	createOptionInfoFile("./inf/itemOption.inf");

	// NPC 파일과 shop 템플릿 파일을 생성한다.
	createNPCShopTemplateFile("./inf/NPC.inf", "./inf/ShopTemplate.inf");

	// 스크립트 파일을 생성한다. 
	createNPCScriptFile("./inf/NPCScript.inf");

	// 몬스터 파일을 생성한다.
	createMonsterNameFile("./inf/MonsterName.inf");

	// 길드 파일을 생성한다
	//createGuildfile("./inf/Guild.inf");

	SAFE_DELETE(g_pConnection);

	return 1;
}










