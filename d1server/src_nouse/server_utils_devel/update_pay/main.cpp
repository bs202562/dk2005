//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "StringStream.h"
#include "Utility.h"
#include <vector>
#include <hash_map>
#include <iomanip.h>

//--------------------------------------------------------------------------------
// add PayDays
//--------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------
bool
addPayDays(const char* pAccount, int addDays)
{
	Statement* pStmt = g_pConnection->createStatement();

	//-----------------------------------------------------------------------
	// 현재 pay정보 출력
	//-----------------------------------------------------------------------
	Result* pResult = pStmt->executeQuery("SELECT PayType, PayPlayDate, PayPlayHours FROM Player where PlayerID='%s'", pAccount);

	if (pResult->getRowCount() > 0)
	{
		int 	payType 		= pResult->getInt(1);
		string 	payPlayDate 	= pResult->getString(2);
		int 	payPlayHours	= pResult->getInt(3);
		cout << setw(10) << payType << " "	
				<< setw(20) << payPlayDate.c_str() << " "
				<< setw(15) << payPlayHours
				<< " : add " << addDays << " days [y/n]?";

		char str[128]; 
		cin >> str;

		if (str[0]=='y' || str[0]=='Y')
		{
			pStmt->executeQuery("UPDATE Player SET PayPlayDate=DATE_ADD(now(), INTERVAL 30 DAY) WHERE PlayerID='%s'", pAccount);
		}

		SAFE_DELETE(pStmt);
	}
	else
	{
		cout << "[Error] Not Exist Account : " << pAccount << endl;

		SAFE_DELETE(pStmt);
		return false;
	}

	return true;
}

//--------------------------------------------------------------------------------
// main
//--------------------------------------------------------------------------------
int main(int argc, char **argv)
{
	if (argc<3)
	{
		cout << "ex) " << argv[0] << " AddDays account1 .... accountN" << endl;
		return 1;
	}

	g_pConnection = new Connection("61.78.53.245", "DARKEDEN", "elcastle", "elca005");

	int addDays = atoi( argv[1] );

	cout << setw(10) << "PayType" << " "	
			<< setw(20) << "PayPlayDate" << " "
			<< setw(15) << "PayPlayHours"
			<< " : add " << addDays << " days [y/n]?";

	for (int i=2; i<argc; i++)
	{
		addPayDays( argv[i], addDays );
	}

	return 1;
}










