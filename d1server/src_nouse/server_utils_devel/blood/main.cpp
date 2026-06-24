//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "StringStream.h"
#include "Utility.h"
#include "VSDateTime.h"
#include <fstream>

int main(int argc, char** argv)
{
	if (argc != 3)
	{
		cerr << "Need parameter" << endl;
	}

	ifstream input(argv[1], ios::in);
	ofstream output(argv[2], ios::trunc | ios::out);

	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	
	Statement* pStmt = g_pConnection->createStatement();

	while (!input.eof())
	{
		char buf[256];
		memset(buf, 0, 256);
		input.getline(buf, 255);

		string PlayerID = trim(string(buf));
		if (PlayerID.size() == 0) continue;

		Result* pResult = pStmt->executeQuery("SELECT * FROM SpecialEvent WHERE Name='%s'", PlayerID.c_str());

		// 현재 DB 목록에 없다면 추가해야 한다.
		if (pResult->getRowCount() == 0)
		{
			StringStream msg;
			msg << "INSERT INTO SpecialEvent VALUES ('" << PlayerID << "', 1);";
			output << msg.toString() << endl;
		}
	}

	SAFE_DELETE(pStmt);
	SAFE_DELETE(g_pConnection);

	return 1;
}










