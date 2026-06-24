#include "DB.h"
#include <fstream.h>

int STRBalanceInfoFactory();
int DEXBalanceInfoFactory();
int INTBalanceInfoFactory();

int main()
{

	STRBalanceInfoFactory();
	DEXBalanceInfoFactory();
	INTBalanceInfoFactory();

	return 0;
}

int STRBalanceInfoFactory() {

	ofstream file("STRExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("61.78.53.220", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM STRBalanceInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in STRInfo table..." << endl;
		return -1;
	}

	file.write(&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write(&Level,         sizeof(int));
		file.write(&GoalExp,       sizeof(int));
		file.write(&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of option is " << TotalLevelCount << "..." << endl;
	cout << "STRBalaceInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int DEXBalanceInfoFactory() {

	ofstream file("DEXExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("61.78.53.220", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM DEXBalanceInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in DEXInfo table..." << endl;
		return -1;
	}

	file.write(&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write(&Level,         sizeof(int));
		file.write(&GoalExp,       sizeof(int));
		file.write(&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of option is " << TotalLevelCount << "..." << endl;
	cout << "DEXBalaceInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int INTBalanceInfoFactory() {

	ofstream file("INTExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("61.78.53.220", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM INTBalanceInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in INTInfo table..." << endl;
		return -1;
	}

	file.write(&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write(&Level,         sizeof(int));
		file.write(&GoalExp,       sizeof(int));
		file.write(&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of option is " << TotalLevelCount << "..." << endl;
	cout << "INTBalaceInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

