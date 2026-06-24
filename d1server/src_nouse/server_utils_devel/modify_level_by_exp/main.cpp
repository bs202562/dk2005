#include "DB.h"

typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;


enum Type
{
	STR = 0,
	DEX,
	INT, 
	VAMPIRE,
	MAX
};


class BalanceInfo
{
public:
	int m_Type;
	int m_Level;
	DWORD m_GoalExp;
	DWORD m_AccumExp;
};

class BalanceInfoManager
{
public:
	void init();
//	BalanceInfo* getBalanceInfo( BYTE balanceType, BYTE level ) { return m_BalanceInfos[balancetype][level]; }
	BalanceInfo* getBalanceInfo( int balanceType, DWORD exp );
	DWORD findLevel( int balanceType, DWORD exp, int left, int right );

private:
	BalanceInfo* m_BalanceInfos[4][201];
};

BalanceInfoManager* g_pBalanceInfoManager = NULL;

void BalanceInfoManager::init()
{
	Statement* pStmt = NULL;
	Result* pResult = NULL;

	pStmt = g_pConnection->createStatement();

	pResult = pStmt->executeQuery( "SELECT Level, GoalExp, AccumExp from STRBalanceInfo" );

	while ( pResult->next() )
	{
		BalanceInfo* pBalanceInfo = new BalanceInfo();
		int i = 0;

		pBalanceInfo->m_Type = 0;
		pBalanceInfo->m_Level = pResult->getInt( ++i );
		pBalanceInfo->m_GoalExp = pResult->getInt( ++i );
		pBalanceInfo->m_AccumExp = pResult->getInt( ++i );

		m_BalanceInfos[pBalanceInfo->m_Type][pBalanceInfo->m_Level] = pBalanceInfo;
	}

	pResult = pStmt->executeQuery( "SELECT Level, GoalExp, AccumExp from DEXBalanceInfo" );

	while ( pResult->next() )
	{
		BalanceInfo* pBalanceInfo = new BalanceInfo();
		int i = 0;

		pBalanceInfo->m_Type = 1;
		pBalanceInfo->m_Level = pResult->getInt( ++i );
		pBalanceInfo->m_GoalExp = pResult->getInt( ++i );
		pBalanceInfo->m_AccumExp = pResult->getInt( ++i );

		m_BalanceInfos[pBalanceInfo->m_Type][pBalanceInfo->m_Level] = pBalanceInfo;
	}

	pResult = pStmt->executeQuery( "SELECT Level, GoalExp, AccumExp from INTBalanceInfo" );

	while ( pResult->next() )
	{
		BalanceInfo* pBalanceInfo = new BalanceInfo();
		int i = 0;

		pBalanceInfo->m_Type = 2;
		pBalanceInfo->m_Level = pResult->getInt( ++i );
		pBalanceInfo->m_GoalExp = pResult->getInt( ++i );
		pBalanceInfo->m_AccumExp = pResult->getInt( ++i );

		m_BalanceInfos[pBalanceInfo->m_Type][pBalanceInfo->m_Level] = pBalanceInfo;
	}

	pResult = pStmt->executeQuery( "SELECT Level, GoalExp, AccumExp from VampEXPBalanceInfo" );

	while ( pResult->next() )
	{
		BalanceInfo* pBalanceInfo = new BalanceInfo();
		int i = 0;

		pBalanceInfo->m_Type = 3;
		pBalanceInfo->m_Level = pResult->getInt( ++i );
		pBalanceInfo->m_GoalExp = pResult->getInt( ++i );
		pBalanceInfo->m_AccumExp = pResult->getInt( ++i );

		m_BalanceInfos[pBalanceInfo->m_Type][pBalanceInfo->m_Level] = pBalanceInfo;
	}
	delete pStmt; pStmt = NULL;

}

BalanceInfo* BalanceInfoManager::getBalanceInfo( int balanceType, DWORD exp )
{
	if ( balanceType == 3 )
		return m_BalanceInfos[balanceType][findLevel(balanceType, exp, 1, 99)];

	return m_BalanceInfos[balanceType][findLevel(balanceType, exp, 1, 199)];
}

DWORD BalanceInfoManager::findLevel( int balanceType, DWORD exp, int left, int right )
{
	if ( exp < m_BalanceInfos[balanceType][1]->m_AccumExp )
		return 1;

	if ( balanceType == 3 )
	{
		if ( exp >= m_BalanceInfos[balanceType][99]->m_AccumExp )
			return 100;
	}
	else
	{
		if ( exp >= m_BalanceInfos[balanceType][199]->m_AccumExp )
			return 200;
	}

	int middle = ( left + right ) / 2;

	if ( exp >= m_BalanceInfos[balanceType][middle]->m_AccumExp &&  exp < m_BalanceInfos[balanceType][middle+1]->m_AccumExp )
	{
		return middle + 1;
	}
	else if ( exp < m_BalanceInfos[balanceType][middle]->m_AccumExp )
	{
		return findLevel( balanceType, exp, left, middle-1 );
	}
	else if ( exp >= m_BalanceInfos[balanceType][middle+1]->m_AccumExp )
	{
		return findLevel( balanceType, exp, middle+1, right );
	}
	else
	{
		cout << "fucking error occurred. please correct your binary search algorithm, stupid guy" << endl;
		return 0;
	}
}

void modifyLevel( Connection* pConnection )
{
	Statement* pStmt = NULL;
	Result* pResult = NULL;

	pStmt = pConnection->createStatement();

	pResult = pStmt->executeQuery( "SELECT Name, STRExp, DEXExp, INTExp FROM Slayer" );

	while ( pResult->next() )
	{
		int i = 0;
		string Name = pResult->getString(++i);
		DWORD STRExp = pResult->getInt(++i);
		DWORD DEXExp = pResult->getInt(++i);
		DWORD INTExp = pResult->getInt(++i);

		BalanceInfo* pSTRInfo = g_pBalanceInfoManager->getBalanceInfo( 0, STRExp );
		BYTE STRNewLevel = pSTRInfo->m_Level;
		DWORD STRNewGoalExp = pSTRInfo->m_AccumExp - STRExp;

		BalanceInfo* pDEXInfo = g_pBalanceInfoManager->getBalanceInfo( 1, DEXExp );
		BYTE DEXNewLevel = pDEXInfo->m_Level;
		DWORD DEXNewGoalExp = pDEXInfo->m_AccumExp - DEXExp;

		BalanceInfo* pINTInfo = g_pBalanceInfoManager->getBalanceInfo( 2, INTExp );
		BYTE INTNewLevel = pINTInfo->m_Level;
		DWORD INTNewGoalExp = pINTInfo->m_AccumExp - INTExp;

		Statement* pUpdateStmt = pConnection->createStatement();

		pUpdateStmt->executeQuery( "UPDATE Slayer SET STR = %d, STRGoalExp = %d, DEX = %d, DEXGoalExp = %d, INTE = %d, INTGoalExp = %d WHERE Name = '%s'", STRNewLevel, STRNewGoalExp, DEXNewLevel, DEXNewGoalExp, INTNewLevel, INTNewGoalExp, Name.c_str() );

		delete pUpdateStmt; pUpdateStmt = NULL;
	}

	pResult = pStmt->executeQuery( "SELECT Name, Exp FROM Vampire" );

	while ( pResult->next() )
	{
		int i = 0;
		string Name = pResult->getString(++i);
		DWORD Exp = pResult->getInt(++i);

		BalanceInfo* pInfo = g_pBalanceInfoManager->getBalanceInfo( 3, Exp );
		BYTE NewLevel = pInfo->m_Level;
		DWORD NewGoalExp = pInfo->m_AccumExp - Exp;

		Statement* pUpdateStmt = pConnection->createStatement();

		pUpdateStmt->executeQuery( "UPDATE Vampire SET Level = %d, GoalExp = %d WHERE Name = '%s'", NewLevel, NewGoalExp, Name.c_str() );

		delete pUpdateStmt; pUpdateStmt = NULL;
	}

	delete pStmt; pStmt = NULL;
}

int main()
{
	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	g_pTConnection = new Connection("61.78.53.230", "DARKEDEN", "elcastle", "elca005");
	g_pWConnection = new Connection("61.78.53.234", "DARKEDEN", "elcastle", "elca005");
	g_pMConnection = new Connection("61.78.53.227", "DARKEDEN", "elcastle", "elca005");

	g_pBalanceInfoManager = new BalanceInfoManager();
	g_pBalanceInfoManager->init();

	modifyLevel( g_pConnection );
//	modifyLevel( g_pTConnection );
//	modifyLevel( g_pWConnection );
//	modifyLevel( g_pNConnection );

	return 0;
}
