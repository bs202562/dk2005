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
#include <iostream.h>
#include "Exception.h"

const int MaxCount = 1000000;

int main()//int argc, char** argv)
{
	try {
		throw Error("TestErrorException");
	} catch (Error& er) {
		filelog("ErrorLog.txt", "%s", er.toString().c_str());
	}
	return 0;

	/*
	if (argc != 2)
	{
		cout << "need parameter" << endl;
		return -1;
	}
	*/

	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");

	Statement* pStmt = g_pConnection->createStatement();

	// LOGON이 아니면 LOGOFF로 바꾼다.
	pStmt->executeQuery("UPDATE Player SET LogOn='LOGOFF' WHERE PlayerID='sigi' AND LogOn<>'LOGON'");

	cout << "Affected Row count : " << pStmt->getAffectedRowCount() << endl;
	cout << "Error : " << pStmt->getError().c_str() << endl;

	/*
	VSTime time1 = VSTime::currentTime();

	for (int i=0; i<atoi(argv[1]); i++)
	{
		pStmt->executeQuery("INSERT INTO TestTable VALUES ('초변태', '초변태', 'This is content')");
	}

	cout << "Database log Elapsed Time : " << time1.elapsed() << endl;

	SAFE_DELETE(pStmt);
	SAFE_DELETE(g_pConnection);

	ofstream outfile("test.log", ios::out | ios::app);

	VSTime time2 = VSTime::currentTime();

	for (int i=0; i<atoi(argv[1]); i++)
	{
		outfile << "[초변태], [초변태], [This is content]" << endl;
	}

	cout << "File log Elapsed Time : " << time2.elapsed() << endl;

	*/
	return 1;
}










