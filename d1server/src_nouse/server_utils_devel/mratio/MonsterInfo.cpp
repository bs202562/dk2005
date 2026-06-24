//////////////////////////////////////////////////////////////////////////////
// Filename    : MonsterInfo.cpp
// Written By  : ±è¼º¹Î
// Description : 
//////////////////////////////////////////////////////////////////////////////

#include "MonsterInfo.h"
#include "Treasure.h"
#include "DB.h"
#include "StringStream.h"

//////////////////////////////////////////////////////////////////////////////
// global varible initialization
//////////////////////////////////////////////////////////////////////////////
MonsterInfoManager * g_pMonsterInfoManager = NULL;

//////////////////////////////////////////////////////////////////////////////
// class MonsterInfo member methods
//////////////////////////////////////////////////////////////////////////////

void MonsterInfo::setNormalTreasure(const string & treasures) 
{
	if (treasures.size() < 13) return;

	uint a=0, b=0, c=0, d=0, e=0, f=0, g=0, h=0;

	while (g < treasures.size() - 1)
	{

		////////////////////////////////////////////////////////////////
		// (CLASS,MINTYPE,MAXTYPE,MINOP,MAXOP,PROB ) (CLASS,MINTYPE
		// a     b       c       d     e     f     g a
		////////////////////////////////////////////////////////////////
		a = treasures.find_first_of('(',h);
		b = treasures.find_first_of(',',a+1);
		c = treasures.find_first_of(',',b+1);
		d = treasures.find_first_of(',',c+1);
		e = treasures.find_first_of(',',d+1);
		f = treasures.find_first_of(',',e+1);
		g = treasures.find_first_of(',',f+1);
		h = treasures.find_first_of(')',g+1);


		if (a > b || b > c || c > d || d > e || e > f || f > g || g > h) break;

		int IClass             = atoi( treasures.substr(a+1, b-a-1 ).c_str());
		uint MinItemLevel      = atoi( treasures.substr(b+1, c-b-1 ).c_str());
		uint MaxItemLevel      = atoi( treasures.substr(c+1, d-c-1 ).c_str());
		uint MinOptionLevel    = atoi( treasures.substr(d+1, e-d-1 ).c_str());
		uint MaxOptionLevel    = atoi( treasures.substr(e+1, f-e-1 ).c_str());
		WORD ItemRatio         = atoi( treasures.substr(f+1, g-f-1 ).c_str());
		WORD OptionRatio       = atoi( treasures.substr(f+1, h-g-1 ).c_str());

		/*
		cout << "NormalTreasure!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!111" << endl;
		cout << "IClass:" << (int)IClass << endl;
		cout << "MinItemLevel:" << MinItemLevel << endl;
		cout << "MaxItemLevel:" << MaxItemLevel << endl;
		cout << "MinOptionLevel:" << MinOptionLevel << endl;
		cout << "MaxOptionLevel:" << MaxOptionLevel << endl;
		cout << "Ratio:" << Ratio << endl;
		cout << "NormalTreasure!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!111" << endl;
		*/

		Treasure* pTreasure = new Treasure;
		pTreasure->setItemClass(IClass);
		pTreasure->setMinItemLevel(MinItemLevel);
		pTreasure->setMaxItemLevel(MaxItemLevel);
		pTreasure->setMinOptionLevel(MinOptionLevel);
		pTreasure->setMaxOptionLevel(MaxOptionLevel);
		pTreasure->setItemRatioModifier(ItemRatio);
		pTreasure->setOptionRatioModifier(OptionRatio);

		m_NormalTreasure.push_back(pTreasure);
	}
}

void MonsterInfo::setDetailTreasure ( const string & treasures ) 
{
	if (treasures.size() < 13) return;

	uint a=0, b=0, c=0, d=0, e=0, f=0, g=0, h=0;

	while (g < treasures.size() - 1)
	{

		////////////////////////////////////////////////////////////////
		// (CLASS,MINTYPE,MAXTYPE,MINOP,MAXOP,PROB ) (CLASS,MINTYPE
		// a     b       c       d     e     f     g a
		////////////////////////////////////////////////////////////////
		a = treasures.find_first_of('(',h);
		b = treasures.find_first_of(',',a+1);
		c = treasures.find_first_of(',',b+1);
		d = treasures.find_first_of(',',c+1);
		e = treasures.find_first_of(',',d+1);
		f = treasures.find_first_of(',',e+1);
		g = treasures.find_first_of(',',f+1);
		h = treasures.find_first_of(')',g+1);


		if (a > b || b > c || c > d || d > e || e > f || f > g || g > h) break;

		int IClass             = atoi( treasures.substr(a+1, b-a-1 ).c_str());
		uint MinItemLevel      = atoi( treasures.substr(b+1, c-b-1 ).c_str());
		uint MaxItemLevel      = atoi( treasures.substr(c+1, d-c-1 ).c_str());
		uint MinOptionLevel    = atoi( treasures.substr(d+1, e-d-1 ).c_str());
		uint MaxOptionLevel    = atoi( treasures.substr(e+1, f-e-1 ).c_str());
		WORD ItemRatio         = atoi( treasures.substr(f+1, g-f-1 ).c_str());
		WORD OptionRatio       = atoi( treasures.substr(f+1, h-g-1 ).c_str());

		/*
		cout << "NormalTreasure!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!111" << endl;
		cout << "IClass:" << (int)IClass << endl;
		cout << "MinItemLevel:" << MinItemLevel << endl;
		cout << "MaxItemLevel:" << MaxItemLevel << endl;
		cout << "MinOptionLevel:" << MinOptionLevel << endl;
		cout << "MaxOptionLevel:" << MaxOptionLevel << endl;
		cout << "Ratio:" << Ratio << endl;
		cout << "NormalTreasure!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!111" << endl;
		*/

		Treasure* pTreasure = new Treasure;
		pTreasure->setItemClass(IClass);
		pTreasure->setMinItemLevel(MinItemLevel);
		pTreasure->setMaxItemLevel(MaxItemLevel);
		pTreasure->setMinOptionLevel(MinOptionLevel);
		pTreasure->setMaxOptionLevel(MaxOptionLevel);
		pTreasure->setItemRatioModifier(ItemRatio);
		pTreasure->setOptionRatioModifier(OptionRatio);

		m_DetailTreasure.push_back(pTreasure);
	}
}

string MonsterInfo::toString(void) const
{
	StringStream msg;
	list<Treasure*>::const_iterator itr = NULL;

	msg << "MonsterInfo("
		<< "Type:" << m_MonsterType
		<< ",Name:" << m_HName;

	msg << ",NT(";
	for (itr = m_NormalTreasure.begin(); itr != m_NormalTreasure.end(); itr++)
	{
		Treasure* pNormalTreasure = *itr;
		msg << pNormalTreasure->toString();
	}
	msg << ")";

	msg << ",DT(";
	for (itr = m_DetailTreasure.begin(); itr != m_DetailTreasure.end(); itr++)
	{
		Treasure* pDetailTreasure = *itr;
		msg << pDetailTreasure->toString();
	}
	msg << ")";

	msg << ")";

	return msg.toString();
}



////////////////////////////////////////////////////////////////////////////////
// class MonsterInfoManager member methods
////////////////////////////////////////////////////////////////////////////////

MonsterInfoManager::MonsterInfoManager()
{
	m_MaxMonsterType = -1;
}

MonsterInfoManager::~MonsterInfoManager ()
{
	hash_map<int, MonsterInfo*>::iterator itr = m_Infos.begin();

	for (; itr != m_Infos.end(); itr++)
	{
		MonsterInfo* pMonsterInfo = itr->second;
		if (pMonsterInfo != NULL)
		{
			delete pMonsterInfo;
			pMonsterInfo = NULL;
		}
	}

	m_Infos.clear();
}

void MonsterInfoManager::load () 
{
	Statement* pStmt   = g_pConnection->createStatement();
	Result*    pResult = NULL;

	pResult = pStmt->executeQuery("SELECT MType, HName, NTreasure, DTreasure FROM MonsterInfo");

	while ( pResult->next() ) 
	{
		int i = 0;

		MonsterInfo * pMonsterInfo = new MonsterInfo();

		pMonsterInfo->setMonsterType( pResult->getInt(++i) );
		pMonsterInfo->setHName( pResult->getString(++i) );
		pMonsterInfo->setNormalTreasure( pResult->getString(++i) );
		pMonsterInfo->setDetailTreasure( pResult->getString(++i) );

		addMonsterInfo( pMonsterInfo->getMonsterType() , pMonsterInfo );

		//cout << pMonsterInfo->toString() << endl;
	}

	delete pStmt;
}

void MonsterInfoManager::addMonsterInfo ( int monsterType , MonsterInfo * pMonsterInfo ) 
{
	hash_map<int, MonsterInfo*>::iterator itr = m_Infos.find(monsterType);

	if (itr == m_Infos.end())
	{
		m_Infos[monsterType] = pMonsterInfo;

		if (monsterType > m_MaxMonsterType) m_MaxMonsterType = monsterType;
	}
	else
	{
		cout << "MonsterInfoManager::addMonsterInfo() : duplicated monster info" << endl;
		return;
	}
}

MonsterInfo* MonsterInfoManager::getMonsterInfo ( int monsterType ) const 
{
	hash_map<int, MonsterInfo*>::const_iterator itr = m_Infos.find(monsterType);

	if (itr != m_Infos.end())
	{
		return itr->second;
	}

	cout << "MonsterInfoManager::getMonsterInfo() : no such element" << endl;
	return NULL;
}



