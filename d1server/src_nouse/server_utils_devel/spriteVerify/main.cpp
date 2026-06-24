#include "DB.h"
#include <fstream.h>

string trim ( const string & str )
{
	static const char * WhiteSpaces = " \t\n\r";
	uint begin = str.find_first_not_of( WhiteSpaces );
	uint end = str.find_last_not_of( WhiteSpaces );
	return str.substr( begin , end - begin + 1 );
}



int main(int argc, char** argv)
{
	if (argc < 3)
	{
		cout << "Usage : " << argv[0] << "input output" << endl;
		return -1;
	}

	ifstream ifile(argv[1], ios::in);
	ofstream ofile(argv[2], ios::out | ios::trunc);

	if (!ifile || !ofile)
	{
		cout << "file open error" << endl;
		return -1;
	}

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement*  pStmt = pConn->createStatement();

	while (!ifile.eof())
	{
		// 한 라인을 읽어들인다.
		char buffer[500+1] = { 0, };
		ifile.getline(buffer, 500);

		string text = string(buffer);
		uint a = 0, b = 0, c = 0, d = 0;

		if (text.size() <= 0) continue;

		while (d < text.size() - 1)
		{
			a = text.find_first_of('(', d);
			b = text.find_first_of(',', a+1);
			c = text.find_first_of(',', b+1);
			d = text.find_first_of(')', c+1);

			if (a > b || b > c || c > d) break;

			int    id         = atoi(text.substr(a+1, b-a-1).c_str());
			int    spritetype = atoi(text.substr(b+1, c-b-1).c_str());
			string name       = trim(text.substr(c+1, d-c-1)        ); 

			cout << "ID:"     << id         << ", "
				 << "SPRITE:" << spritetype << ", "
				 << "NAME:"   << name       << endl;

			string  sql     = "SELECT NPCID, SpriteType FROM NPC WHERE Name='" + name + "'";
			Result* pResult = pStmt->executeQuery(sql.c_str());

			if (pResult->getRowCount() != 0)
			{
				while (pResult->next())
				{
					int NPCID  = pResult->getInt(1);
					int SPRITE = pResult->getInt(2);

					if (NPCID != id || SPRITE != spritetype)
					{
						ofile << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
						ofile << "...IN DATABASE..." << endl;
						ofile << "NAME   : " << name << endl;
						ofile << "NPCID  : " << NPCID << endl;
						ofile << "SPRITE : " << SPRITE << endl;
						ofile << endl;
						ofile << "...IN FILE..." << endl;
						ofile << "NAME   : " << name << endl;
						ofile << "NPCID  : " << id << endl;
						ofile << "SPRITE : " << spritetype << endl;
						ofile << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
					}
				}
			}
			else
			{
			}

		} // while (d < text.size() - 1)
	} // while (!ifile.eof())

	if (pStmt != NULL) delete pStmt;
	if (pConn != NULL) delete pConn;

	ofile << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
	ofile << "@            END OF OUTPUT             @" << endl;
	ofile << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;

	return 1;
}
