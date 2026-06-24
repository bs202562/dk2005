//////////////////////////////////////////////////////////////////////////////
// Filename    : ServerItemInfo.cpp
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "ServerItemInfo.h"
#include "DB.h"
#include "Utility.h"
#include "StringStream.h"
#include <list>

extern Connection* g_pConnection;

unordered_map<string, int> 	g_OptionNicknames;
ITEM_STYLE_MAP 			g_ItemStyles;

string ItemStyleToString[ITEM_STYLE_MAX] =
{
	"Normal",
	"Unique"
};


void initOptionNicknames()
{
	g_OptionNicknames.clear();

	StringStream sql;

	Statement* pStmt = g_pConnection->createStatement();

	Result* pResult = pStmt->executeQuery("SELECT OptionType, Nickname FROM OptionInfo");
	
	while (pResult->next())
	{
		int optionType = pResult->getInt(1);
		string nickname = pResult->getString(2);

		g_OptionNicknames[nickname] = optionType;
	}

	SAFE_DELETE(pStmt);
}

int getOptionType(const string& nickname)
{
	unordered_map<string, int>::const_iterator iInt = g_OptionNicknames.find(nickname);

	if (iInt!=g_OptionNicknames.end())
	{
		return iInt->second;
	}

	return 0;
}

void initItemStyles()
{
	Statement* pStmt = NULL;

	pStmt = g_pConnection->createStatement();

	// DB에서 현재의 값을 읽어온다.
	Result* pResult = pStmt->executeQuery(
		"SELECT ItemClass, ItemType FROM UniqueItemInfo");

	// 지정된 itemClas, itemType을 Unique Item으로 설정한다.
	while (pResult->next())
	{
		int itemClass = pResult->getInt(1);
		int itemType  = pResult->getInt(2);

		g_ItemStyles[itemClass][itemType] = ITEM_STYLE_UNIQUE;
	}

	SAFE_DELETE(pStmt);
}

ItemStyle getItemStyle(int itemClass, int itemType)
{
	ITEM_STYLE_MAP::const_iterator iStyleMap = g_ItemStyles.find( itemClass );

	if (iStyleMap==g_ItemStyles.end())
		return ITEM_STYLE_NORMAL;

	STYLE_MAP::const_iterator iStyle = g_ItemStyles[itemClass].find( itemType );

	if (iStyle==g_ItemStyles[itemClass].end())
		return ITEM_STYLE_NORMAL;

	return iStyle->second;
}

//////////////////////////////////////////////////////////////////////////////
// 이름으로서 아이템 인포 테이블의 특정 컬럼 이름을 알아내고, 이에 맞는
// 필드 ID 값을 리턴한다.
//////////////////////////////////////////////////////////////////////////////
int getFieldNameID(string name)
{
	for (int i=0; i<ITEM_INFO_FIELD_MAX; i++)
		if (name == FieldName[i]) return i;
	return -1;
}

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체를 초기화한다.
//////////////////////////////////////////////////////////////////////////////
void initItemInfo(ITEM_INFO& info)
{
	info.HNameSize       = 0;
	info.HName           = "";
	info.ENameSize       = 0;
	info.EName           = "";
	info.DescriptionSize = 0;
	info.Description     = "";
	info.Weight          = -1;
	info.Price           = -1;
	info.Durability      = -1;
	info.GridWidth       = -1;
	info.GridHeight      = -1;
	info.Defense         = -1;
	info.MinDamage       = -1;
	info.MaxDamage       = -1;
	info.MPPlus          = -1;
	info.Range           = -1;
	info.Bullet          = -1;
	info.ToHitBonus      = -1;
	info.MotorCarry      = -1;
	info.HPRecover       = -1;
	info.MPRecover       = -1;
	info.Pocket          = -1;
	info.ReqS            = 0;
	info.ReqD            = 0;
	info.ReqI            = 0;
	info.ReqSum          = 0;
	info.ReqL            = 0;
	info.ReqG            = 0;
	info.MaxSilver       = -1;
	info.Speed           = -1;
	info.Protection      = -1;
	info.MaxCharge       = -1;
	info.CriticalBonus   = -1;
	info.DefaultOptionSize   = 0;
	info.DefaultOptions.clear();
	info.UpgradeCrashPercent = 0;
	info.ItemStyle = (int)ITEM_STYLE_NORMAL;
	info.ElementalType = 0;
	info.Elemental = 0;
	info.Race = 0;
}

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체 내용을 표준 출력에다가 출력한다.
//////////////////////////////////////////////////////////////////////////////
void outputItemInfo(ITEM_INFO& info)
{
	cout << "HNameSize:" << info.HNameSize;
	cout << " HName:" << info.HName;
	cout << " ENameSize:" << info.ENameSize;
	cout << " EName:" << info.EName;
	cout << " DescriptionSize:" << info.DescriptionSize;
	cout << " Description:" << info.Description;
	cout << " Weight:" << info.Weight;
	cout << " Price:" << info.Price;
	cout << " Durability:" << info.Durability;
	cout << " GridWidth:" << info.GridWidth;
	cout << " GridHeight:" << info.GridHeight;
	cout << " Defense:" << info.Defense;
	cout << " MinDamage:" << info.MinDamage;
	cout << " MaxDamage:" << info.MaxDamage;
	cout << " MPPlus:" << info.MPPlus;
	cout << " Range:" << info.Range;
	cout << " Bullet:" << info.Bullet;
	cout << " ToHitBonus:" << info.ToHitBonus;
	cout << " Motorcarry:" << info.MotorCarry;
	cout << " HPRecover:" << info.HPRecover;
	cout << " MPRecover:" << info.MPRecover;
	cout << " Pocket:" << info.Pocket;
	cout << " ReqSTR:" << info.ReqS;
	cout << " ReqDEX:" << info.ReqD;
	cout << " ReqINT:" << info.ReqI;
	cout << " ReqSum:" << info.ReqSum;
	cout << " ReqLevel:" << info.ReqL;
	cout << " ReqGender:" << info.ReqG;
	cout << " MaxSilver:" << info.MaxSilver;
	cout << " Speed:" << info.Speed;
	cout << " Protection:" << info.Protection;
	cout << " MaxCharge:" << info.MaxCharge;
	cout << " CriticalBonus:" << info.CriticalBonus;

	if (info.DefaultOptionSize!=0)
	{
		cout << " DefaultOptions[" << info.DefaultOptionSize << "] = ";
		list<int>::const_iterator iInt;
		for (iInt=info.DefaultOptions.begin(); iInt!=info.DefaultOptions.end(); iInt++)
		{
			int option = *iInt;
			cout << " " << option;
		}
		cout << endl;
	}

	cout << " UpgradeCrashPercent:" << info.UpgradeCrashPercent << endl;
	cout << " ItemStyle:" << ItemStyleToString[info.ItemStyle];
}

//////////////////////////////////////////////////////////////////////////////
// ITEM_INFO 구조체 내용을 파일에다가 쓴다.
//////////////////////////////////////////////////////////////////////////////
void writeItemInfo(ofstream& file, ITEM_INFO& info)
{
	file.write((char*)&(info.HNameSize          ), sizeof(int));
	file.write( (info.HName.c_str()      ), info.HNameSize);
	file.write((char*)&(info.ENameSize          ), sizeof(int));
	file.write( (info.EName.c_str()      ), info.ENameSize);
	file.write((char*)&(info.DescriptionSize    ), sizeof(int));
	file.write( (info.Description.c_str()), info.DescriptionSize);
	file.write((char*)&(info.Weight             ), sizeof(int));
	file.write((char*)&(info.Price              ), sizeof(int));
	file.write((char*)&(info.Durability         ), sizeof(int));
	file.write((char*)&(info.GridWidth          ), sizeof(int));
	file.write((char*)&(info.GridHeight         ), sizeof(int));
	file.write((char*)&(info.Defense            ), sizeof(int));
	file.write((char*)&(info.MinDamage          ), sizeof(int));
	file.write((char*)&(info.MaxDamage          ), sizeof(int));
	file.write((char*)&(info.MPPlus             ), sizeof(int));
	file.write((char*)&(info.Range              ), sizeof(int));
	file.write((char*)&(info.Bullet             ), sizeof(int));
	file.write((char*)&(info.ToHitBonus         ), sizeof(int));
	file.write((char*)&(info.MotorCarry         ), sizeof(int));
	file.write((char*)&(info.HPRecover          ), sizeof(int));
	file.write((char*)&(info.MPRecover          ), sizeof(int));
	file.write((char*)&(info.Pocket             ), sizeof(int));
	file.write((char*)&(info.ReqS               ), sizeof(int));
	file.write((char*)&(info.ReqD               ), sizeof(int));
	file.write((char*)&(info.ReqI               ), sizeof(int));
	file.write((char*)&(info.ReqSum             ), sizeof(int));
	file.write((char*)&(info.ReqL               ), sizeof(int));
	file.write((char*)&(info.ReqG               ), sizeof(int));
	file.write((char*)&(info.ReqAdvL			), sizeof(int));
	file.write((char*)&(info.MaxSilver          ), sizeof(int));
	file.write((char*)&(info.Speed              ), sizeof(int));
	file.write((char*)&(info.Protection         ), sizeof(int));
	file.write((char*)&(info.MaxCharge          ), sizeof(int));
	file.write((char*)&(info.CriticalBonus      ), sizeof(int));
	file.write((char*)&(info.UpgradeCrashPercent  ), sizeof(int));

	file.write((char*)&(info.DefaultOptionSize  ), sizeof(int));

	list<int>::const_iterator iInt;
	for (iInt=info.DefaultOptions.begin(); iInt!=info.DefaultOptions.end(); iInt++)
	{
		int option = *iInt;
		file.write((char*)&option, sizeof(int));
	}

	file.write((char*)&(info.ItemStyle  ), sizeof(int));

	file.write((char*)&(info.ElementalType), sizeof(int));
	file.write((char*)&(info.Elemental), sizeof(int));
	file.write((char*)&(info.Race), sizeof(int));

	file.write((char*)&(info.TuningItmeClass), sizeof(int));
	file.write((char*)&(info.TuningItmeType), sizeof(int));
	file.write((char*)&(info.MagicProtection), sizeof(int));
}

//////////////////////////////////////////////////////////////////////////////
// 아이템 인포 컬럼 중, ReqAbility 문자열 컬럼을 파싱해서
// 필요한 능력치를 알아낸다.
//////////////////////////////////////////////////////////////////////////////
void parseReqAbility(string req, int&reqSTR, int& reqDEX, int& reqINT, int& reqSum, int& reqLevel, int& reqAdvLevel, int& reqGender)
{
	size_t a = 0, b = 0, c = 0;
	
	reqSTR    = 0;
	reqDEX    = 0;
	reqINT    = 0;
	reqSum    = 0;
	reqLevel  = 0;
	reqGender = 0;

	cout << "Requirements[" << req << "]" << endl;

	while (c < req.size() - 1)
	{
		a = req.find_first_of('(', c);
		b = req.find_first_of(',', a+1);
		c = req.find_first_of(')', b+1);

		////////////////////////////////////////////////////////
		//           11111
		// 012345678901234
		// (GEN,1)(SUM,30)
		//        a   b  c       
		////////////////////////////////////////////////////////

		if (a > b || b > c) break;

		string identifier = req.substr(a+1, b-a-1);
		int reqAbility = atoi(req.substr(b+1, c-b-1).c_str());

		if (identifier == "STR") { reqSTR = reqAbility; }
		else if (identifier == "DEX") { reqDEX = reqAbility; }
		else if (identifier == "INT") { reqINT = reqAbility; }
		else if (identifier == "SUM") { reqSum = reqAbility; }
		else if (identifier == "LEV") { reqLevel = reqAbility; }
		else if (identifier == "GEN") { reqGender = reqAbility; }
		else if (identifier == "ADV") {	reqLevel = 150; reqAdvLevel = reqAbility;}
		else
		{
			cout << "========================================================" << endl;
			cout << "unknown required ability!" << endl;
			cout << "========================================================" << endl;
		}
	}
}

//////////////////////////////////////////////////////////////////////////////
// 아이템 인포 컬럼 중 Effect 컬럼을 파싱해서
// 아이템의 효과를 알아낸다.
//////////////////////////////////////////////////////////////////////////////
void parseEffect(string effect, int& hp, int& mp)
{
	if (effect.size() < 6) return;

	size_t a = 0, b = 0, c = 0, d = 0, e  = 0;
	
	hp = 0;
	mp = 0;

	while (e < effect.size() - 1)
	{
		a = effect.find_first_of('(', e);
		b = effect.find_first_of(',', a+1);
		c = effect.find_first_of(',', b+1);
		d = effect.find_first_of(',', c+1);
		e = effect.find_first_of(')', d+1);

		if (a > b || b > c || c > d || d > e) break;

		string recover =       effect.substr(a+1, b-a-1);
		uint   amount  = atoi( effect.substr(b+1, c-b-1).c_str() );
		uint   delay   = atoi( effect.substr(c+1, d-c-1).c_str() );
		uint   unit    = atoi( effect.substr(d+1, e-d-1).c_str() );

		delay = delay; // warning 방지
		unit = unit;

		if (recover == "HP")      hp = (int)amount;
		else if (recover == "MP") mp = (int)amount;
	}
}

void parseDefaultOptions(const string& options, list<int>& intList)
{
	size_t a = 0, b = 0;

	intList.clear();

	//////////////////////////////////////////////
	// DEX+1,INT+2
	// a     ba     b
	//////////////////////////////////////////////
	if (options.size()<=1)
	{
		return;
	}

	do
	{
		b = options.find_first_of(',', a);

		string  optionName = trim( options.substr(a, b-a) );

		int optionType;
		
		optionType = getOptionType( optionName );

		if (optionType!=0)
			intList.push_back( optionType );

		a = b+1;

	} while (b!=string::npos && b < options.size() -1);
}

//////////////////////////////////////////////////////////////////////////////
// ServerItemInfo.inf 파일을 생성한다.
//////////////////////////////////////////////////////////////////////////////
void createServerItemInfoFile(const string& filename)
{
	initOptionNicknames();
	initItemStyles();

	ofstream file(filename.c_str(), ios::out | ios::binary | ios::trunc);
	if (!file)
	{
		StringStream msg;
		msg << "Cannot open [" << filename << "] for write!";
		cerr << msg.toString() << endl;
		return;
	}

	Statement*  pStmt          = NULL;
	Result*     pResult        = NULL;
	int         LastFieldIndex = -1;
	bool        bFieldExist[ITEM_INFO_FIELD_MAX];
	string      sql;
	ITEM_INFO   itemInfo;
	int         itemClassMax;
	int         itemTypeMax;

	//////////////////////////////////////////////////////////////////////
	// 제일 먼저 아이템 클래스의 갯수를 적어주고...
	//////////////////////////////////////////////////////////////////////
	itemClassMax = ITEM_CLASS_MAX;
	file.write((char*)&itemClassMax, sizeof(int));
	
	for (int i=0; i<ITEM_CLASS_MAX; i++)
	{
		//////////////////////////////////////////////////////////////////////
		// 초기화할 변수들을 초기화하고...
		//////////////////////////////////////////////////////////////////////
		for (int j=0; j<ITEM_INFO_FIELD_MAX; j++)
		{
			bFieldExist[j] = false;
		}
		initItemInfo(itemInfo);
		LastFieldIndex = -1;

		//////////////////////////////////////////////////////////////////////
		// 시체에 관한 테이블은 DB에 없으므로 생략
		//////////////////////////////////////////////////////////////////////
		if (i == ITEM_CLASS_CORPSE)
		{
			itemTypeMax = 1;;
			file.write((char*)&itemTypeMax, sizeof(int));

			itemInfo.HName = "시체";
			itemInfo.HNameSize = itemInfo.HName.size();
			itemInfo.EName = "Corpse";
			itemInfo.ENameSize = itemInfo.EName.size();
			itemInfo.Description = "시체";
			itemInfo.DescriptionSize = itemInfo.Description.size();

			writeItemInfo(file, itemInfo);
			continue;
		}

		//////////////////////////////////////////////////////////////////////
		// table의 필드 이름들을 얻어온다.
		//////////////////////////////////////////////////////////////////////
		pStmt = g_pConnection->createStatement();
		pResult = pStmt->executeQuery("DESC %s", ItemClassTableName[i].c_str());

		while (pResult->next())
		{
			string name = pResult->getString(1);
			int    id   = getFieldNameID(name);

			if (id >= 0) 
			{
				bFieldExist[id] = true;
				if (id > LastFieldIndex) LastFieldIndex  = id;
			}
		}
		SAFE_DELETE(pStmt);

		//cout << "LastFieldIndex( " << ItemClassTableName[i].c_str() << " ) = " << LastFieldIndex << endl;

		//////////////////////////////////////////////////////////////////////
		// 각각의 열을 읽어온다.
		//////////////////////////////////////////////////////////////////////
		sql = "SELECT ";
		for (int k=0; k<ITEM_INFO_FIELD_MAX; k++)
		{
			if (bFieldExist[k])
			{
				sql += FieldName[k];
				if (k == LastFieldIndex) sql += " ";
				else                     sql += ",";
			}
		}
		sql += "FROM " + ItemClassTableName[i];
		cout << sql << endl;

		pStmt   = g_pConnection->createStatement();
		pResult = pStmt->executeQuery(sql);
	
		//////////////////////////////////////////////////////////////////////
		// 몇개의 타입이 이 클래스에 있는지 적어준다.
		//////////////////////////////////////////////////////////////////////
		itemTypeMax = pResult->getRowCount();
		file.write((char*)&itemTypeMax, sizeof(int));

		int itemType = 0;

		while (pResult->next())
		{
			int resultCount = 0;

			if (bFieldExist[0]) // Name
			{
				resultCount++;
				itemInfo.HName     = pResult->getString(resultCount);
				itemInfo.HNameSize = itemInfo.HName.size();
			}
			if (bFieldExist[1]) // EName
			{
				resultCount++;
				itemInfo.EName     = pResult->getString(resultCount);
				itemInfo.ENameSize = itemInfo.EName.size();
			}
			if (bFieldExist[2]) // Description
			{
				resultCount++;
				itemInfo.Description = pResult->getString(resultCount);
				itemInfo.DescriptionSize = itemInfo.Description.size();
			}
			if (bFieldExist[3]) // Weight
			{
				resultCount++;
				itemInfo.Weight = pResult->getInt(resultCount);
			}
			if (bFieldExist[4]) // Price
			{
				resultCount++;
				itemInfo.Price = pResult->getInt(resultCount);
			}
			if (bFieldExist[5]) // Durability
			{
				resultCount++;
				itemInfo.Durability = pResult->getInt(resultCount);
			}
			if (bFieldExist[6]) // Volume
			{
				resultCount++;
				int volumeType = pResult->getInt(resultCount);
				switch (volumeType)
				{
					case 0: itemInfo.GridWidth = 0; itemInfo.GridHeight = 0; break;
					case 1: itemInfo.GridWidth = 1; itemInfo.GridHeight = 1; break;
					case 2: itemInfo.GridWidth = 1; itemInfo.GridHeight = 2; break;
					case 3: itemInfo.GridWidth = 1; itemInfo.GridHeight = 3; break;
					case 4: itemInfo.GridWidth = 2; itemInfo.GridHeight = 1; break;
					case 5: itemInfo.GridWidth = 2; itemInfo.GridHeight = 2; break;
					case 6: itemInfo.GridWidth = 2; itemInfo.GridHeight = 3; break;
					default:
						cerr << "Unknown VOLUME TYPE!" << endl;
						return;
				}
			}
			if (bFieldExist[7]) // ACBonus
			{
				resultCount++;
				itemInfo.Defense = pResult->getInt(resultCount);
			}
			if (bFieldExist[8]) // minDamage
			{
				resultCount++;
				itemInfo.MinDamage = pResult->getInt(resultCount);
			}
			if (bFieldExist[9]) // maxDamage
			{
				resultCount++;
				itemInfo.MaxDamage = pResult->getInt(resultCount);
			}
			if (bFieldExist[10]) // MPBonus
			{
				resultCount++;
				itemInfo.MPPlus = pResult->getInt(resultCount);
			}
			if (bFieldExist[11]) // Range
			{
				resultCount++;
				itemInfo.Range = pResult->getInt(resultCount);
			}
			if (bFieldExist[12]) // MaxBullets
			{
				resultCount++;
				itemInfo.Bullet = pResult->getInt(resultCount);
			}
			if (bFieldExist[13]) // ToHitBonus
			{
				resultCount++;
				itemInfo.ToHitBonus = pResult->getInt(resultCount);
			}
			if (bFieldExist[14]) // CC
			{
				resultCount++;
				itemInfo.MotorCarry = pResult->getInt(resultCount);
			}
			if (bFieldExist[15]) // Effect
			{
				resultCount++;
				string effect = pResult->getString(resultCount);
				int hp, mp;
				parseEffect(effect, hp, mp);

				itemInfo.HPRecover = hp;
				itemInfo.MPRecover = mp;

				cout << "HP Recover : " << hp;
				cout << " MP Recover : " << mp << endl;
			}
			if (bFieldExist[16]) // PocketCount
			{
				resultCount++;
				itemInfo.Pocket = pResult->getInt(resultCount);
			}
			if (bFieldExist[17]) // ReqAbility
			{
				resultCount++;
				string reqability = pResult->getString(resultCount);
				int str, dex, inte, sum, level, advLevel, gender;
				parseReqAbility(reqability, str, dex, inte, sum, level, advLevel, gender);
				itemInfo.ReqS   = str;
				itemInfo.ReqD   = dex;
				itemInfo.ReqI   = inte;
				itemInfo.ReqSum = sum;
				itemInfo.ReqL   = level;
				itemInfo.ReqAdvL = advLevel;
				itemInfo.ReqG   = gender;
			}
			if (bFieldExist[18]) // MaxSilver
			{
				resultCount++;
				itemInfo.MaxSilver = pResult->getInt(resultCount);
			}
			if (bFieldExist[19]) // Speed
			{
				resultCount++;
				itemInfo.Speed = pResult->getInt(resultCount);
			}
			if (bFieldExist[20]) // Protection
			{
				resultCount++;
				itemInfo.Protection = pResult->getInt(resultCount);
			}
			if (bFieldExist[21]) // MaxCharge
			{
				resultCount++;
				itemInfo.MaxCharge = pResult->getInt(resultCount);
			}
			if (bFieldExist[22]) // CriticalBonus
			{
				resultCount++;
				itemInfo.CriticalBonus = pResult->getInt(resultCount);
			}
			if (bFieldExist[23]) // DefaultOptions
			{
				resultCount++;
				string defaultOptions = pResult->getString(resultCount);

				itemInfo.DefaultOptions.clear();
				parseDefaultOptions(defaultOptions, itemInfo.DefaultOptions);

				itemInfo.DefaultOptionSize = itemInfo.DefaultOptions.size();
			}

			itemInfo.ItemStyle = (int)getItemStyle( i, itemType );

			if (bFieldExist[25]) // ElementalType
			{
				resultCount++;
				itemInfo.ElementalType = pResult->getInt(resultCount);
			}

			if (bFieldExist[26]) // Elemental
			{
				resultCount++;
				itemInfo.Elemental = pResult->getInt(resultCount);
			}

			if (bFieldExist[27]) // Race
			{
				resultCount++;
				itemInfo.Race = pResult->getInt(resultCount);
			}

			if (bFieldExist[28]) // TuningItmeClass
			{
				resultCount++;
				itemInfo.TuningItmeClass = pResult->getInt(resultCount);
			}

			if (bFieldExist[29]) // TuningItmeType
			{
				resultCount++;
				itemInfo.TuningItmeType = pResult->getInt(resultCount);
			}

			if (bFieldExist[30]) // MagicProtection
			{
				resultCount++;
				itemInfo.MagicProtection = pResult->getInt(resultCount);
			}

			//////////////////////////////////////////////////////////////////////
			// DB에서 읽어온 내용을 파일에다 쓴다.
			//////////////////////////////////////////////////////////////////////
			writeItemInfo(file, itemInfo);
			outputItemInfo(itemInfo);

			itemType++;
		}

		SAFE_DELETE(pStmt);
	}
}










