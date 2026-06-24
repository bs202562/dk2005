#include "DB.h"
#include <fstream.h>
#include <hash_map>

int main()
{
	ofstream file("randomPlayers.txt", ios::out | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn        = new Connection("211.41.73.5", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt        = pConn->createStatement();
	Result*     pResult      = NULL;
	string*     pPlayerNames = NULL;
	int         nTotalPlayer = 0;
	int         i            = 0;

	// 숫자를 읽어들여 메모리를 할당한다.
	pResult = pStmt->executeQuery("SELECT COUNT(*) FROM Player");
	pResult->next();
	nTotalPlayer = pResult->getInt(1)+1;
	pPlayerNames = new string[nTotalPlayer];

	if (pPlayerNames == NULL)
	{
		cout << "shit" << endl;
		return -1;
	}

	// 이름을 읽어들인다.
	pResult = pStmt->executeQuery("SELECT PlayerID FROM Player");
	i = 0;
	while (pResult->next())
	{
		pPlayerNames[i] = pResult->getString(1);
		i++;
	}

	hash_map<int, string> players;

	for (i=0; i<2000;)
	{
		int seed = rand()%nTotalPlayer;

		hash_map<int, string>::iterator itr = players.find(seed);

		// 없다면...
		if (itr == players.end())
		{
			players[seed] = pPlayerNames[seed];
			i++;
		}
		else
		{
		}
	}


	hash_map<int, string>::iterator itr = players.begin();
	i = 0;

	file << "<html>" << endl;
	file << "<body>" << endl;
	file << "<table>" << endl;

	file << "<tr>";
	file << "<td bgcolor=#FFFFFF>NO</td>";
	file << "<td bgcolor=#AAAAAA>ID</td>";
	file << "<td bgcolor=#FFFFFF>NAME</td>";
	file << "<td bgcolor=#AAAAAA>ZipCode</td>";
	file << "<td bgcolor=#FFFFFF>Address</td>";
	file << "<td bgcolor=#AAAAAA>EMail</td>";
	file << "<td bgcolor=#FFFFFF>SSN</td>";
	file << "</tr>" << endl;

	for (; itr != players.end(); itr++)
	{
		string PlayerID = itr->second;

		pResult = pStmt->executeQuery("SELECT Name, ZipCode, Address, EMail, SSN FROM Player WHERE PlayerID='%s'", PlayerID.c_str());


		while (pResult->next())
		{
			file << "<tr>";
			file << "<td bgcolor=#FFFFFF>"  << i                     << "</td>";
			file << "<td bgcolor=#AAAAAA>"  << PlayerID              << "</td>";
			file << "<td bgcolor=#FFFFFF>"  << pResult->getString(1) << "</td>";
			file << "<td bgcolor=#AAAAAA>"  << pResult->getString(2) << "</td>";
			file << "<td bgcolor=#FFFFFF>"  << pResult->getString(3) << "</td>";
			file << "<td bgcolor=#AAAAAA>"  << pResult->getString(4) << "</td>";
			file << "<td bgcolor=#FFFFFF>"  << pResult->getString(5) << "</td>";
			file << "</tr>" << endl;
			i++;
		}

	}

	file << "</table>" << endl;
	file << "</body>" << endl;
	file << "</html>" << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
	
}
