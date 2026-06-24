#include "DB.h"
#include <fstream.h>
#include <hash_map>

int main()
{
	ofstream file("zipcode.txt", ios::out | ios::trunc);
	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("211.41.73.5", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = NULL;

	pResult = pStmt->executeQuery("select ZipCode from Player");

	int count[10];
	for (int i=0; i<10; i++) count[i] = 0;

	while (pResult->next())
	{
		string zipCode = pResult->getString(1);

		if (zipCode.size() != 7)
		{
			count[0] += 1;
		}
		else
		{
			switch (zipCode[0])
			{
				case '1': count[1] += 1; break;
				case '2': count[2] += 1; break;
				case '3': count[3] += 1; break;
				case '4': count[4] += 1; break;
				case '5': count[5] += 1; break;
				case '6': count[6] += 1; break;
				case '7': count[7] += 1; break;
				case '8': count[8] += 1; break;
				case '9': count[9] += 1; break;
				default:  count[0] += 1; break;
			}
		}
	}

	for (int i=0; i<10; i++)
	{
		if (i == 0)
		{
			file << "알수 없는 넘들" << count[i] << "명" << endl;
		}
		else
		{
			file << "우편번호 맨앞자리[" << i << "] : " 
				 << count[i] << "명" << endl;
		}
	}

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
	
}
