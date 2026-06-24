//////////////////////////////////////////////////////////////////////////////
// Filename    : OptionInfo.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "OptionInfo.h"
#include "DB.h"

extern Connection* g_pConnection;

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void parseReqAbility(string req, int& reqSTR, int& reqDEX, int& reqINT, int& reqSum, int& reqLev)
{
	reqSTR = 0;
	reqDEX = 0;
	reqINT = 0;
	reqSum = 0;
	reqLev = 0;

	size_t a = 0, b = 0, c = 0;

	cout << "RequiredAbility[" << req << "]" << endl;

	do
	{
		a = req.find_first_of('(', c);
		b = req.find_first_of(',', a+1);
		c = req.find_first_of(')', b+1);

		if (a > b || b > c) break;

		if (a+1>=b && b+1>=c)
		{
			cout << "shit!!!!!!!!" << endl;
			break;
		}

		string identifier = req.substr(a+1, b-a-1);
		int    reqAbility = atoi(req.substr(b+1, c-b-1).c_str());

		if (identifier == "STR")      { reqSTR = reqAbility; }
		else if (identifier == "DEX") { reqDEX = reqAbility; }
		else if (identifier == "INT") { reqINT = reqAbility; }
		else if (identifier == "LEV") { reqLev = reqAbility; }
		else if (identifier == "SUM") { reqSum = reqAbility; }
		else
		{
			cout << "====================================================================" << endl;
			cout << "[" << identifier << "] > unknown required ability!" << endl;
			cout << "====================================================================" << endl;
		}

	} while (c < req.size() -1);
}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void createOptionInfoFile(const string& filename)
{
	ofstream file(filename.c_str(), ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file[" << filename << "]" << endl;
		return;
	}
	Statement* pStmt   = g_pConnection->createStatement();
	Result*    pResult = pStmt->executeQuery("SELECT Name, HName, Class, PlusPoint, PriceMultiplier, ReqAbility, Color, PreviousOptionType, UpgradeOptionType FROM OptionInfo ORDER BY OptionType");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalOptionCount = pResult->getRowCount() + 1 + 1;	// +1 for 0번, 32번 option
	if (TotalOptionCount == 0) 
	{
		cerr << "There's no data in OptionInfo table..." << endl;
		return;
	}
	file.write((char*)&TotalOptionCount, sizeof(DWORD));

	int OptionType = 0;
	// 0번 option - client를 위해서 추가한다.
	{
		string Name            = "NONE";
		string HName           = "NONE";
		int    Class           = 0;
		int    PlusPoint       = 0;
		int    PriceMultiplier = 0;
		int    Color           = 377;
		int    previousType     = 0;
		int    upgradeType     = 0;
		int    NameLength      = Name.size();
		int    HNameLength     = HName.size();
		int    reqSTR=0, reqDEX=0, reqINT=0, reqSum=0, reqLevel=0;

		file.write((char*)&NameLength,      sizeof(int));
		file.write( Name.c_str(),    sizeof(char)*NameLength);
		file.write((char*)&HNameLength,     sizeof(int));
		file.write( HName.c_str(),   sizeof(char)*HNameLength);
		file.write((char*)&Class,           sizeof(int));
		file.write((char*)&PlusPoint,       sizeof(int));
		file.write((char*)&PriceMultiplier, sizeof(int));
		file.write((char*)&reqSTR,          sizeof(int));
		file.write((char*)&reqDEX,          sizeof(int));
		file.write((char*)&reqINT,          sizeof(int));
		file.write((char*)&reqSum,          sizeof(int));
		file.write((char*)&reqLevel,        sizeof(int));
		file.write((char*)&Color,           sizeof(int));
		file.write((char*)&upgradeType,     sizeof(int));
		file.write((char*)&previousType,    sizeof(int));

		OptionType++;
	}




	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		string Name            = pResult->getString(1);
		string HName           = pResult->getString(2);
		int    Class           = pResult->getInt(3);
		int    PlusPoint       = pResult->getInt(4);
		int    PriceMultiplier = pResult->getInt(5);
		string ReqAbility      = pResult->getString(6);
		int    Color           = pResult->getInt(7);
		int    previousType    = pResult->getInt(8);
		int    upgradeType     = pResult->getInt(9);

		int    NameLength      = Name.size();
		int    HNameLength     = HName.size();

		int    reqSTR, reqDEX, reqINT, reqSum, reqLevel;
		parseReqAbility(ReqAbility, reqSTR, reqDEX, reqINT, reqSum, reqLevel);

		file.write((char*)&NameLength,      sizeof(int));
		file.write( Name.c_str(),    sizeof(char)*NameLength);
		file.write((char*)&HNameLength,     sizeof(int));
		file.write( HName.c_str(),   sizeof(char)*HNameLength);
		file.write((char*)&Class,           sizeof(int));
		file.write((char*)&PlusPoint,       sizeof(int));
		file.write((char*)&PriceMultiplier, sizeof(int));
		file.write((char*)&reqSTR,          sizeof(int));
		file.write((char*)&reqDEX,          sizeof(int));
		file.write((char*)&reqINT,          sizeof(int));
		file.write((char*)&reqSum,          sizeof(int));
		file.write((char*)&reqLevel,        sizeof(int));
		file.write((char*)&Color,           sizeof(int));
		file.write((char*)&upgradeType,     sizeof(int));
		file.write((char*)&previousType,    sizeof(int));

		OptionType++;

		if (OptionType==32)
		{
			string Name            = "NONE";
			string HName           = "NONE";
			int    Class           = 0;
			int    PlusPoint       = 0;
			int    PriceMultiplier = 0;
			int    Color           = 377;
			int    previousType     = 0;
			int    upgradeType     = 0;
			int    NameLength      = Name.size();
			int    HNameLength     = HName.size();
			int    reqSTR=0, reqDEX=0, reqINT=0, reqSum=0, reqLevel=0;

			file.write((char*)&NameLength,      sizeof(int));
			file.write( Name.c_str(),    sizeof(char)*NameLength);
			file.write((char*)&HNameLength,     sizeof(int));
			file.write( HName.c_str(),   sizeof(char)*HNameLength);
			file.write((char*)&Class,           sizeof(int));
			file.write((char*)&PlusPoint,       sizeof(int));
			file.write((char*)&PriceMultiplier, sizeof(int));
			file.write((char*)&reqSTR,          sizeof(int));
			file.write((char*)&reqDEX,          sizeof(int));
			file.write((char*)&reqINT,          sizeof(int));
			file.write((char*)&reqSum,          sizeof(int));
			file.write((char*)&reqLevel,        sizeof(int));
			file.write((char*)&Color,           sizeof(int));
			file.write((char*)&upgradeType,     sizeof(int));
			file.write((char*)&previousType,    sizeof(int));

			OptionType ++;
		}

	}

	cout << "Total number of option is " << TotalOptionCount << "..." << endl;
	cout << "Option file creation success..." << endl;

	SAFE_DELETE(pStmt);
}
