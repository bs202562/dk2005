//////////////////////////////////////////////////////////////////////////////
// Filename    : main.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include "OptionInfo.h"
#include "ItemInfo.h"
#include "Treasure.h"
#include "Utility.h"
#include <iostream>
#include <fstream>



int main(int argc, char** argv)
{
	if (argc != 3)
	{
		cerr << "Usage : " << argv[0] << " [Input Filename] [Output Filename]" << endl;
		return -1;
	}

/*	string filename = string(argv[1]);
	string output_filename = string(argv[2]);

	ifstream input(filename.c_str(), ios::in | ios::nocreate);

	if (!input)
	{
		cerr << "Error : can't open " << filename << " to read..." << endl;
		return -1;
	}

	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	g_OptionInfoManager.load();
	SAFE_DELETE(g_pConnection);

	string text = "";
	while (!input.eof())
	{
		char buf[9999] = { 0, };
		input.getline(buf, 9998);

		string substring = trim(string(buf));
		if (substring.empty()) continue;

		text += substring;
	}

	TreasureList* pTreasureList = new TreasureList;
	pTreasureList->parseString(text);
	saveTreasure(output_filename, pTreasureList);

	cout << setw(30) << output_filename 
		 << setw(30) << pTreasureList->getTreasures().size() << endl;

	delete pTreasureList;
*/
	return 0;
}










