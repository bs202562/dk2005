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
#include <fstream>
#include <iomanip.h>

int main(int argc, char** argv)
{
	if (argc != 4)
	{
		cerr << "Usage : " << argv[0] << " [-t2b/-b2t]  [Input Filename] [Output Filename]" << endl;
		return -1;
	}

	string convertMode = string(argv[1]);
	string filename = string(argv[2]);
	string output_filename = string(argv[3]);

	ifstream input(filename.c_str(), ios::in | ios::nocreate);

	if (!input)
	{
		cerr << "Error : can't open " << filename << " to read..." << endl;
		return -1;
	}

	g_pConnection = new Connection("192.168.1.203", "DARKEDEN", "elcastle", "fuckhack123");
	g_OptionInfoManager.load();
	SAFE_DELETE(g_pConnection);


	if(convertMode == "-t2b") {

	      string text = "";
	      while (!input.eof()){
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
	      return 0;
	}
	else if(convertMode == "-b2t") {
 	      TreasureList* pTreasureList = new TreasureList;

	      pTreasureList->loadFromFile( input );

	      pTreasureList->saveTreasureText(output_filename);
	      

              cout << setw(30) << output_filename
                   << setw(30) << pTreasureList->getTreasures().size() << endl;

              delete pTreasureList;
              return 0;
	  
	}else{
	      cerr << "Usage : " << argv[0] << " [-t2b/-b2t]  [Input Filename] [Output Filename]" << endl;
	      return -1;
	}

	return 0;
}










