//////////////////////////////////////////////////////////////////////////////
// Filename    : Treasure.cpp
// Written by  : excel96
// Description :
//////////////////////////////////////////////////////////////////////////////

#include "Treasure.h"
#include "StringStream.h"
#include "OptionInfo.h"
#include "ItemInfo.h"
#include "Utility.h"
#include <string.h>

const uint TREASURE_RATIO_MODULUS = 100000;

//////////////////////////////////////////////////////////////////////////////
// class TreasureOptionType member methods
//////////////////////////////////////////////////////////////////////////////

TreasureOptionType::TreasureOptionType()
{
	m_Ratio      = 0;
	m_OptionType = 0;
}

TreasureOptionType::~TreasureOptionType()
{
}

void TreasureOptionType::loadFromFile(ifstream& file) 
{

    file.read((char*)&m_OptionType, sizeof(int));
    file.read((char*)&m_Ratio, sizeof(int));

    OptionInfo* pInfo = g_OptionInfoManager.getOptionInfo(m_OptionType);
    if(pInfo!=NULL){
          m_OptionType = pInfo->getType();
    }
    else {
          cerr << "TreasureOptionType::loadFromFile() : Unknown Option" << endl;
	  return ;
    }
}

void TreasureOptionType::parseString(const string& text) 
{
	//cout << "OptionTypeText:" << text << endl;

	if (text.size() < 3) return;

	uint a = text.find_first_of(',', 0);

	if (a != string::npos)
	{
		string optionString = trim(text.substr(0, a));
		m_Ratio = atoi(text.substr(a+1, text.size()-a-1).c_str());

		// 옵션 스트링을 이용해서, 옵션 타입을 얻어낸다.
		OptionInfo* pOptionInfo = g_OptionInfoManager.getOptionInfo(optionString);
		if (pOptionInfo != NULL)
		{
			m_OptionType = pOptionInfo->getType();
		}
		else
		{
			cerr << "알 수 없는 옵션 타입입니다. [" << optionString << endl;
		}
	}
	else
	{
		cerr << "TreasureOptionType::parseString() : Error[" << text << "]" << endl;
	}
}

string TreasureOptionType::toString(void) const
{
	StringStream msg;
	msg << "TreasureOptionType("
		<< "OptionType:" << m_OptionType
		<< ",Ratio:" << m_Ratio
		<< ")";
	return msg.toString();
}

//////////////////////////////////////////////////////////////////////////////
// class TreasureItemType member methods
//////////////////////////////////////////////////////////////////////////////

TreasureItemType::TreasureItemType()
{
	m_ItemType = 0;
	m_Ratio    = 0;
}

TreasureItemType::~TreasureItemType()
{
	for (uint i=0; i<m_TreasureOptionTypes.size(); i++)
	{
		TreasureOptionType* pTOT = m_TreasureOptionTypes[i];
		SAFE_DELETE(pTOT);
	}

	m_TreasureOptionTypes.clear();
}

void TreasureItemType::loadFromFile(int itemClass, ifstream& file) 
{
    int OptionTypeCount = 0;

    file.read((char*)&m_ItemType, sizeof(int));
    file.read((char*)&m_Ratio, sizeof(int));
    file.read((char*)&OptionTypeCount, sizeof(int));

    for (int i=0; i<OptionTypeCount; i++)
      {
	TreasureOptionType* pTOT = new TreasureOptionType;
	pTOT->loadFromFile(file);
	m_TreasureOptionTypes.push_back(pTOT);
      }

    // 확률합계를 계산해 둔다.
    m_OptionTypeTotalRatio = 0;
    for (uint i=0; i<m_TreasureOptionTypes.size(); i++)
      {
	TreasureOptionType* pTOT = m_TreasureOptionTypes[i];
	m_OptionTypeTotalRatio += pTOT->getRatio();
      }
    
    }

void TreasureItemType::parseString(int itemClass, const string& text) 
{
	////////////////////////////////////////////////////////////
	// (1,50) (STR+1,50)(STR+2,30)(STR+30)
	////////////////////////////////////////////////////////////
	
	// 먼저 item type을 읽어들인다.
	uint i = text.find_first_of('(', 0);
	uint j = text.find_first_of(',', i+1);
	uint k = text.find_first_of(')', j+1);

	if (i == string::npos || j == string::npos || k == string::npos)
	{
		cerr << "TreasureItemType::parseString() : Error" << endl;
	}

	m_ItemType    = atoi(trim(text.substr(i+1, j-i-1)).c_str());
	m_Ratio       = atoi(trim(text.substr(j+1, k-j-1)).c_str());

	/*
	// 지정된 아이템 타입이 존재하는지를 체크한다.
	if (!g_pItemInfoManager->isPossibleItem((int)itemClass, m_ItemType, 0))
	{
		StringStream msg;
		msg << "TreasureItemType::parseString() : Invalid Item Type!\n" 
			<< "ItemClass:" << ItemClass2String[itemClass] 
			<< ",ItemType:" << (int)m_ItemType << "\n";
		cerr << msg.toString();
	}
	*/

	// 옵션 정보를 읽어들인다.
	string newText = text.substr(k+1, text.size()-k-1);

	uint a = 0;
	uint b = 0;

	if (newText.size() > 0)
	{
		while (b < newText.size()-1)
		{
			////////////////////////////////////////////////////////////
			// (STR+1,50)(STR+2,30)(STR+30)
			////////////////////////////////////////////////////////////
			a = newText.find_first_of('(', b);
			b = newText.find_first_of(')', a);

			if (a == string::npos || b == string::npos) break;

			string substring = trim(newText.substr(a+1, b-a-1));

			//cout << "TIT::substring\n" << substring << endl << endl;

			TreasureOptionType* pTOT = new TreasureOptionType;
			pTOT->parseString(substring);

			m_TreasureOptionTypes.push_back(pTOT);
		}
	}

	// 파싱이 끝났으니, 확률합계를 계산해 둔다.
	m_OptionTypeTotalRatio = 0;
	for (uint i=0; i<m_TreasureOptionTypes.size(); i++)
	{
		TreasureOptionType* pTOT = m_TreasureOptionTypes[i];
		m_OptionTypeTotalRatio += pTOT->getRatio();
	}
}

bool TreasureItemType::getRandomOption(ITEM_TEMPLATE* pTemplate)
{
	if (m_OptionTypeTotalRatio == 0) 
	{
		pTemplate->OptionType = 0;
		return false;
	}
		
	int optionRatio = rand()%m_OptionTypeTotalRatio;
	int ratioSum    = 0;

	for (uint i=0; i<m_TreasureOptionTypes.size(); i++)
	{
		TreasureOptionType* pTOT = m_TreasureOptionTypes[i];

		ratioSum += pTOT->getRatio();

		if (optionRatio < ratioSum)
		{
			if (pTemplate->bCreateOption)
			{
				pTemplate->OptionType = pTOT->getOptionType();
			}
			else
			{
				pTemplate->OptionType = 0;
			}

			return true;
		}
	}

	return false;
}

string TreasureItemType::toString(void) const
{
	StringStream msg;
	msg << "\tTreasureItemType\n\t\t\t("
		<< "\n\t\t\t\tItemType:" << m_ItemType
		<< ",Ratio:" << m_Ratio << "\n";

	for (uint i=0; i<m_TreasureOptionTypes.size(); i++)
	{
		msg << "\t\t\t\t" << m_TreasureOptionTypes[i]->toString() << "\n";
	}

	msg	<< "\n\t\t\t)";
	return msg.toString();
}

//////////////////////////////////////////////////////////////////////////////
// class TreasureItemClass member methods
//////////////////////////////////////////////////////////////////////////////

TreasureItemClass::TreasureItemClass()
{
	m_ItemClass = ITEM_CLASS_MAX;
	m_Ratio     = 0;
}

TreasureItemClass::~TreasureItemClass()
{
	for (uint i=0; i<m_TreasureItemTypes.size(); i++)
	{
		TreasureItemType* pTIT = m_TreasureItemTypes[i];
		SAFE_DELETE(pTIT);
	}

	m_TreasureItemTypes.clear();
}

void TreasureItemClass::loadFromFile(ifstream& file) 
{
    int ItemTypeCount = 0;
    file.read((char*)&m_ItemClass, sizeof(int));
    file.read((char*)&m_Ratio, sizeof(int));
    file.read((char*)&ItemTypeCount, sizeof(int));

    for (int i=0; i<ItemTypeCount; i++) {
          TreasureItemType* pTIT = new TreasureItemType;
	  pTIT->loadFromFile(m_ItemClass, file);
	  m_TreasureItemTypes.push_back(pTIT);
    }

    // 전체 확률의 합을 계산해 둔다.
    m_ItemTypeTotalRatio = 0;
    for (uint i=0; i<m_TreasureItemTypes.size(); i++)
    {
          TreasureItemType* pTIT = m_TreasureItemTypes[i];
	  m_ItemTypeTotalRatio += pTIT->getRatio();
    }
    
}
 
void TreasureItemClass::parseString(const string& text) 
{
	////////////////////////////////////////////////////////////
	// (SWORD, 50)
	// <(1,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	// <(2,30) (STR+1,50)(STR+2,30)(STR+3,20)>
	// <(3,20) (STR+1,50)(STR+2,30)(STR+3,20)>
	////////////////////////////////////////////////////////////
	
	// 아이템 클래스 및 확률을 읽어들인다. 
	uint i = text.find_first_of('(', 0);
	uint j = text.find_first_of(',', i+1);
	uint k = text.find_first_of(')', j+1);

	string itemClassString = trim(text.substr(i+1, j-i-1));
	m_Ratio = atoi(trim(text.substr(j+1, k-j-1)).c_str());

	// 문자열로부터 아이템 클래스를 얻어낸다.
	m_ItemClass = getItemClassFromString(itemClassString);

	string newText = text.substr(k+1, text.size()-k-1);

	//cout << "TIC::newText\n" << newText << endl << endl;

	uint a = 0;
	uint b = 0;

	while (b < newText.size()-1)
	{
		////////////////////////////////////////////////////////////
		// <(1,50,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(2,30,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(3,20,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		////////////////////////////////////////////////////////////
		a = newText.find_first_of('<', b);
		b = newText.find_first_of('>', a);

		if (a == string::npos || b == string::npos) break;

		string substring = trim(newText.substr(a+1, b-a-1));

		//cout << "TIC::substring\n" << substring << endl << endl;

		TreasureItemType* pTIT = new TreasureItemType;
		pTIT->parseString(m_ItemClass, substring);

		m_TreasureItemTypes.push_back(pTIT);
	}
	
	// 파싱이 끝났으면, 전체 확률의 합을 계산해 둔다.
	m_ItemTypeTotalRatio = 0;
	for (uint i=0; i<m_TreasureItemTypes.size(); i++)
	{
		TreasureItemType* pTIT = m_TreasureItemTypes[i];
		m_ItemTypeTotalRatio += pTIT->getRatio();
	}
}

bool TreasureItemClass::getRandomItem(ITEM_TEMPLATE* pTemplate)
{
	int itemTypeRatio = rand()%m_ItemTypeTotalRatio;
	int ratioSum      = 0;

	for (uint i=0; i<m_TreasureItemTypes.size(); i++)
	{
		TreasureItemType* pTIT = m_TreasureItemTypes[i];

		ratioSum += pTIT->getRatio();

		if (itemTypeRatio < ratioSum)
		{
			pTemplate->ItemType = pTIT->getItemType();
			pTIT->getRandomOption(pTemplate);
			return true;
		}
	}

	return false;
}

string TreasureItemClass::toString(void) const
{
	StringStream msg;
	msg << "\tTreasureItemClass\n\t\t(" 
		<< "\n\t\t\tItemClass:" << m_ItemClass
		<< ",Ratio:" << m_Ratio << "\n";

	for (uint i=0; i<m_TreasureItemTypes.size(); i++)
	{
		msg << "\t\t" << m_TreasureItemTypes[i]->toString() << "\n";
	}
	
	msg << "\n\t\t)";
	return msg.toString();
}

int TreasureItemClass::getItemClassFromString(const string& text) 
{
	for (int i=0; i<ITEM_CLASS_MAX; i++)
	{
		if (strcasecmp(text.c_str(), ItemClass2ShortString[i].c_str()) == 0)
		{
			return (int)i;
		}
	}

	StringStream msg;
	msg << "TreasureItemClass::getItemClassFromString() : Unknown String[" << text << "]";
	cerr << msg.toString() << endl;

	return ITEM_CLASS_MAX;
}

//////////////////////////////////////////////////////////////////////////////
// class Treasure member methods
//////////////////////////////////////////////////////////////////////////////

Treasure::Treasure()
{
	m_ItemRatio           = 0;
	m_OptionRatio         = 0;
	m_ItemClassTotalRatio = 0;
}

Treasure::~Treasure()
{
	for (uint i=0; i<m_TreasureItemClasses.size(); i++)
	{
		TreasureItemClass* pTIC = m_TreasureItemClasses[i];
		SAFE_DELETE(pTIC);
	}

	m_TreasureItemClasses.clear();
}

void Treasure::loadFromFile(ifstream& file) 
{
    int ItemClassCount = 0;

    file.read((char*)&m_ItemRatio, sizeof(int));
    file.read((char*)&m_OptionRatio, sizeof(int));
    file.read((char*)&ItemClassCount, sizeof(int));

    for (int i=0; i<ItemClassCount; i++) {
          TreasureItemClass* pTIC = new TreasureItemClass;
	  pTIC->loadFromFile(file);
	  m_TreasureItemClasses.push_back(pTIC);
    }

    // 확률 합계를 계산해 둔다.
    m_ItemClassTotalRatio = 0;
    for (uint i=0; i<m_TreasureItemClasses.size(); i++)
    {
          TreasureItemClass* pTIC = m_TreasureItemClasses[i];
	  m_ItemClassTotalRatio += pTIC->getRatio();
    }

}

void Treasure::parseString(const string& text) 
{
	////////////////////////////////////////////////////////////
	// (50,50)
	// BEGIN_ITEM_CLASS (SWORD, 50)
	// <(1,50)(STR+1,50)(STR+2,30)(STR+3,20)>
	// <(2,30)(STR+1,50)(STR+2,30)(STR+3,20)>
	// <(3,20)(STR+1,50)(STR+2,30)(STR+3,20)>
	// END_ITEM_CLASS
	// BEGIN_ITEM_CLASS (BLADE, 50)
	// <(1,50)(STR+1,50)(STR+2,30)(STR+3,20)>
	// <(2,30)(STR+1,50)(STR+2,30)(STR+3,20)>
	// <(3,20)(STR+1,50)(STR+2,30)(STR+3,20)>
	// END_ITEM_CLASS
	////////////////////////////////////////////////////////////
	
	// 먼저 아이템 자체가 나올 확률과, 그 아이템에 옵션이 붙을 확률을 읽어들인다.
	uint i = text.find_first_of('(');
	uint j = text.find_first_of(',');
	uint k = text.find_first_of(')');

	if (i == string::npos || j == string::npos || k == string::npos) 
	{
		cerr << "Treasure::parseString() : Error" << endl;
	}

	m_ItemRatio = atoi(trim(text.substr(i+1, j-i-1)).c_str());
	m_OptionRatio = atoi(trim(text.substr(j+1, k-j-1)).c_str());

	// 아이템 자체가 나올 확률을 읽어들였으니, 잘라낸다.
	string newText = trim(text.substr(k+1, text.size()-k-1));

	string btoken = "BEGIN_ITEMCLASS";
	string etoken = "END_ITEMCLASS";
	uint   BTOKENSIZE = btoken.size();

	uint a = 0;
	uint b = 0;

	while (b < newText.size()-1)
	{
		////////////////////////////////////////////////////////////
		// BEGIN_ITEM_CLASS (SWORD, 50)
		// <(1,50,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(2,30,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(3,20,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// END_ITEM_CLASS
		// BEGIN_ITEM_CLASS (BLADE, 50)
		// <(1,50,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(2,30,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// <(3,20,50) (STR+1,50)(STR+2,30)(STR+3,20)>
		// END_ITEM_CLASS
		////////////////////////////////////////////////////////////
		a = newText.find(btoken, b);
		b = newText.find(etoken, a+1);
	
		if (a == string::npos || b == string::npos) break;

		string substring = 
			trim(newText.substr(a+BTOKENSIZE, b-a-BTOKENSIZE));

		TreasureItemClass* pTIC = new TreasureItemClass;
		pTIC->parseString(substring);

		m_TreasureItemClasses.push_back(pTIC);
	}

	// 파싱이 끝났으면, 전체 확률을 계산한다.
	m_ItemClassTotalRatio = 0;
	for (uint i=0; i<m_TreasureItemClasses.size(); i++)
	{
		TreasureItemClass* pTIC = m_TreasureItemClasses[i];
		m_ItemClassTotalRatio += pTIC->getRatio();
	}
}

bool Treasure::getRandomItem(ITEM_TEMPLATE* pTemplate)
{
	// 먼저 아이템이 나올지 안 나올지에 대한 확률체크를 시행한다.
	int ItemRatio = rand()%TREASURE_RATIO_MODULUS;

	//cout << "Item확률 체크 : " << ItemRatio << " < " << m_ItemRatio << endl;

	// 아이템이 나오기로 결정되었다면...
	if (ItemRatio < m_ItemRatio)
	{
		int OptionRatio = rand()%TREASURE_RATIO_MODULUS;

		if (OptionRatio < m_OptionRatio)
		{
			pTemplate->bCreateOption = true;
		}
		else
		{
			pTemplate->bCreateOption = false;
		}

		//cout << "옵션 확률 체크 : " << OptionRatio << " < " << m_OptionRatio << endl;

		int itemClassRatio = rand()%m_ItemClassTotalRatio;
		int ratioSum       = 0;

		//cout << "아이템 클래스 확률 : " << itemClassRatio << " / " << m_ItemClassTotalRatio << endl;

		for (uint i=0; i<m_TreasureItemClasses.size(); i++)
		{
			TreasureItemClass* pTIC = m_TreasureItemClasses[i];

			ratioSum += pTIC->getRatio();

			if (itemClassRatio < ratioSum)
			{
				pTemplate->ItemClass = pTIC->getItemClass();
				pTIC->getRandomItem(pTemplate);
				return true;
			}
		}
	}

	return false;
}

string Treasure::toString(void) const
{
	StringStream msg;
	msg << "\tTreasure\n\t("
		<< "\n\t\tItemRatio:" << m_ItemRatio
		<< "\n\t\tOptionRatio:" << m_ItemRatio << "\n";

	for (uint i=0; i<m_TreasureItemClasses.size(); i++)
	{
		msg << "\t" << m_TreasureItemClasses[i]->toString() << "\n";
	}

	msg	<< "\n\t)";
	return msg.toString();
}

//////////////////////////////////////////////////////////////////////////////
// class TreasureList member methods
//////////////////////////////////////////////////////////////////////////////

TreasureList::TreasureList()
{
}

TreasureList::~TreasureList()
{
}

void TreasureList::loadFromFile(ifstream& file) 
{
      // 기존에 있던걸 지워준다.
      list<Treasure*>::iterator itr = m_Treasures.begin();
      for (; itr!=m_Treasures.end(); itr++){
    	    Treasure* pTreasure = *itr;
	    SAFE_DELETE(pTreasure);
      }
      m_Treasures.clear();


      // 다시 로딩
      int TreasureCount = 0;
      file.read((char*)&TreasureCount, sizeof(int));

      for (int i=0; i<TreasureCount; i++) {
   	    Treasure* pTreasure = new Treasure;
	    pTreasure->loadFromFile(file);
	    addTreasure(pTreasure);
      }

}


void TreasureList::parseString(const string& text) 
{
	////////////////////////////////////////////////////////////
	// BEGIN_TREASURE (50)
	//   BEGIN_ITEM_CLASS (SWORD, 50)
	//     <(1,50,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//     <(2,30,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//     <(3,20,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//   END_ITEM_CLASS
	//   BEGIN_ITEM_CLASS (BLADE, 50)
	//     <(2,50,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//     <(3,30,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//     <(4,20,50) (STR+1,50)(STR+2,30)(STR+3,20)>
	//   END_ITEM_CLASS
	// END_TREASURE
	////////////////////////////////////////////////////////////
	
	string bToken = "BEGIN_TREASURE";
	string eToken = "END_TREASURE";
	uint   BTOKENSIZE = bToken.size();

	uint a = 0;
	uint b = 0;

	int count = 0;

	while (b < text.size())
	{
		a = text.find(bToken, b);
		b = text.find(eToken, a+1);

		if (a == string::npos || b == string::npos) break;

		string substring = trim(text.substr(a+BTOKENSIZE, b-a-BTOKENSIZE));

		//cout << "TreasureList SubString:\n" << substring << endl << endl;

		Treasure* pTreasure = new Treasure;
		pTreasure->parseString(substring);
		addTreasure(pTreasure);

		count += 1;
	}
}

void TreasureList::addTreasure(Treasure* pTreasure)
{
	m_Treasures.push_back(pTreasure);
}

string TreasureList::toString(void) const 
{
	StringStream msg;
	msg << "TreasureList\n(\n";

	list<Treasure*>::const_iterator itr = m_Treasures.begin();
	for (; itr != m_Treasures.end(); itr++)
	{
		msg << (*itr)->toString() << "\n";
	}

	msg << "\n)";
	return msg.toString();
}



//////////////////////////////////////////////////////////////////////////////
// functions
//////////////////////////////////////////////////////////////////////////////

void TreasureList::saveTreasureText(const string& filename)
{
      ofstream file(filename.c_str(), ios::out | ios::binary | ios::trunc);
      if (!file){
	    cout << "Can't open " << filename << " to write!" << endl;
	    return;
      }


      list<Treasure*>::const_iterator itr = m_Treasures.begin();
      // Treasure
      for (; itr != m_Treasures.end(); itr++) {
	    Treasure* pTreasure = *itr;

	    int ItemRatio           = pTreasure->m_ItemRatio;
	    int OptionRatio         = pTreasure->m_OptionRatio;

	    file<<"BEGIN_TREASURE (" << ItemRatio << "," <<OptionRatio << ")" <<endl;


	    vector<TreasureItemClass*> TICs = pTreasure->m_TreasureItemClasses;
	    //ItemClass
	    for (uint i=0; i<TICs.size(); i++) {
	          TreasureItemClass* pTIC = TICs[i];

		  int ItemClass          = (int)pTIC->m_ItemClass;
		  int ItemClassRatio     = pTIC->m_Ratio;

		  //BEGIN_ITEMCLASS (SWORD,4000)
		  file<<"\tBEGIN_ITEMCLASS (" << ItemClass2ShortString[ItemClass] << "," << ItemClassRatio << ")" <<endl;
		  
		  vector<TreasureItemType*> TITs = pTIC->m_TreasureItemTypes;

		  // ItemType
		  for (uint j=0; j<TITs.size(); j++) {
		        TreasureItemType* pTIT = TITs[j];

			int ItemType             = pTIT->m_ItemType;
			int ItemTypeRatio        = pTIT->m_Ratio;

			file<< "\t\t<(" << ItemType << "," << ItemTypeRatio << ")" ;

			vector<TreasureOptionType*> TOTs = pTIT->m_TreasureOptionTypes;

			//OptionType
			for (uint k=0; k<TOTs.size(); k++) {
			    TreasureOptionType* pTOT = TOTs[k];
			    
			    int OptionType  = pTOT->m_OptionType;
			    int OptionRatio = pTOT->m_Ratio;

			    OptionInfo *pOptionInfo = g_OptionInfoManager.getOptionInfo( OptionType );

			    file<<"(" << pOptionInfo->getName() << "," << OptionRatio << ")" ;
			}//end for OptionType
	      
			file << ">" <<endl;
		  }// end for ItemTYpe
		  
		  
		  file << "\tEND_ITEMCLASS" <<endl;
	    }// end for ItemClass
	    
	    file << "END_TREASURE" <<endl;      
	    
      }//end for Treasure
}





//////////////////////////////////////////////////////////////////////////////
// functions
//////////////////////////////////////////////////////////////////////////////

void saveTreasure(const string& filename, TreasureList* pTreasureList)
{
	ofstream file(filename.c_str(), ios::out | ios::binary | ios::trunc);
	if (!file)
	{
		cout << "Can't open " << filename << " to write!" << endl;
		return;
	}

	const list<Treasure*>& TList = pTreasureList->getTreasures();
	int TreasureCount = TList.size();

	file.write(&TreasureCount, sizeof(int));

	list<Treasure*>::const_iterator itr = TList.begin();
	for (; itr != TList.end(); itr++)
	{
		Treasure* pTreasure = *itr;

		int ItemRatio           = pTreasure->m_ItemRatio;
		int OptionRatio         = pTreasure->m_OptionRatio;

		file.write(&ItemRatio, sizeof(int));
		file.write(&OptionRatio, sizeof(int));

		vector<TreasureItemClass*> TICs = pTreasure->m_TreasureItemClasses;
		int ItemClassCount = TICs.size();

		file.write(&ItemClassCount, sizeof(int));

		for (uint i=0; i<TICs.size(); i++)
		{
			TreasureItemClass* pTIC = TICs[i];

			int ItemClass          = (int)pTIC->m_ItemClass;
			int ItemClassRatio     = pTIC->m_Ratio;

			file.write(&ItemClass, sizeof(int));
			file.write(&ItemClassRatio, sizeof(int));

			vector<TreasureItemType*> TITs = pTIC->m_TreasureItemTypes;
			int ItemTypeCount = TITs.size();

			file.write(&ItemTypeCount, sizeof(int));

			for (uint j=0; j<TITs.size(); j++)
			{
				TreasureItemType* pTIT = TITs[j];

				int ItemType             = pTIT->m_ItemType;
				int ItemTypeRatio        = pTIT->m_Ratio;

				file.write(&ItemType, sizeof(int));
				file.write(&ItemTypeRatio, sizeof(int));

				vector<TreasureOptionType*> TOTs = pTIT->m_TreasureOptionTypes;
				int OptionTypeCount = TOTs.size();

				file.write(&OptionTypeCount, sizeof(int));

				for (uint k=0; k<TOTs.size(); k++)
				{
					TreasureOptionType* pTOT = TOTs[k];

					int OptionType  = pTOT->m_OptionType;
					int OptionRatio = pTOT->m_Ratio;

					file.write(&OptionType, sizeof(int));
					file.write(&OptionRatio, sizeof(int));
				}
			}
		}
	}
}


