#include "DB.h"

int SkillDomainInfoFactory();
int SkillInfoFactory();
int	VampireExpInfoFactory();
int RankBonusInfoFactory();
int SlayerRankExpFactory();
int VampireRankExpFactory();

int main()
{

	SkillDomainInfoFactory();
	SkillInfoFactory();
	VampireExpInfoFactory();
	RankBonusInfoFactory();
	SlayerRankExpFactory();
	VampireRankExpFactory();

}

int SkillDomainInfoFactory() {

	ofstream file("DomainExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT DomainType, Level, GoalExp, AccumExp FROM SkillDomainInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in SkillDomainInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    DomainType      = pResult->getInt(1);
		int    Level		   = pResult->getInt(2);
		int    GoalExp         = pResult->getInt(3);
		unsigned int    AccumExp        = pResult->getInt(4);

		file.write((char *)&DomainType,    sizeof(int));
		file.write((char *)&Level,         sizeof(int));
		file.write((char *)&GoalExp,       sizeof(int));
		file.write((char *)&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of Level is " << TotalLevelCount << "..." << endl;
	cout << "SkillDomainInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int SkillInfoFactory() 
{
	ofstream file("SkillInfo.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery(
	"SELECT Type, Level, Domain, Name, HName, MinDam, MaxDam, MinDelay, MaxDelay, MinDur, MaxDur, Mana, MinRange, MaxRange, SubExp FROM SkillBalance");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in SkillInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    SkillType       = pResult->getInt(1);
		int    Level		   = pResult->getInt(2);
		int    DomainType      = pResult->getInt(3);
		string SkillName 	   = pResult->getString(4);
		string SkillHName	   = pResult->getString(5);
		int	   minDamage	   = pResult->getInt(6);
		int    maxDamage       = pResult->getInt(7);
		int    minDelay        = pResult->getInt(8);
		int    maxDelay        = pResult->getInt(9);
		//int    minCastingTime  = pResult->getInt(9);
		//int    maxCastingTime  = pResult->getInt(10);
		int    minCastingTime  = 0;
		int    maxCastingTime  = 0;
		int    minDuration     = pResult->getInt(10);
		int    maxDuration     = pResult->getInt(11);
		int    ConsumeMP       = pResult->getInt(12);
		int    minRange        = pResult->getInt(13);
		int    maxRange        = pResult->getInt(14);
		int    maxExp          = pResult->getInt(15);

		int NameLength = SkillName.size();
		int HNameLength = SkillHName.size();

		file.write((char *)&SkillType,     		 sizeof(int));
		file.write((char *)&Level,			  	 sizeof(int));
		file.write((char *)&DomainType,    		 sizeof(int));
	    file.write((char *)&NameLength,          sizeof(int));
	    file.write(SkillName.c_str(),    sizeof(char)*NameLength);
		file.write((char *)&HNameLength, sizeof(int));
		file.write(SkillHName.c_str(), sizeof(char)*HNameLength);
		file.write((char *)&minDamage,    		 sizeof(int));
		file.write((char *)&maxDamage,    		 sizeof(int));
		file.write((char *)&minDelay,    		 sizeof(int));
		file.write((char *)&maxDelay,    		 sizeof(int));
		//file.write((char *)&minCastingTime,  	 sizeof(int));
		//file.write((char *)&maxCastingTime,  	 sizeof(int));
		file.write((char *)&minDuration,	  	 sizeof(int));
		file.write((char *)&maxDuration,	  	 sizeof(int));
		file.write((char *)&ConsumeMP,		  	 sizeof(int));
		file.write((char *)&minRange,		  	 sizeof(int));
		file.write((char *)&maxRange,		  	 sizeof(int));
		file.write((char *)&maxExp,			  	 sizeof(int));
	}

	cout << "Total number of SkillDomainLevel is " << TotalLevelCount << "..." << endl;
	cout << "SkillInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;


	return 1;
}

int VampireExpInfoFactory() {

	ofstream file("VampireExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM VampEXPBalanceInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in VampExpInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write((char *)&Level,         sizeof(int));
		file.write((char *)&GoalExp,       sizeof(int));
		file.write((char *)&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of Level is " << TotalLevelCount << "..." << endl;
	cout << "VampExpInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int RankBonusInfoFactory()
{
	ofstream file("ServerRankBonus.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Type, Name, Rank, Race, Point FROM RankBonusInfo");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in VampExpInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int		Type			= pResult->getInt(1);
		string	Name			= pResult->getString(2);
		int		Rank			= pResult->getInt(3);
		int		Race			= pResult->getInt(4);
		int		Point			= pResult->getInt(5);

		int NameLength = Name.size();

		file.write((char *)&Type,			sizeof(int));
		file.write((char *)&NameLength,		sizeof(int));
		file.write((char *)Name.c_str(),	sizeof(char)*NameLength);
		file.write((char *)&Rank,			sizeof(int));
		file.write((char *)&Race,			sizeof(int));
		file.write((char *)&Point,			sizeof(int));
	}

	cout << "Total number of RankBonus is " << TotalLevelCount << "..." << endl;
	cout << "ServerRankBonus.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int SlayerRankExpFactory()
{
	ofstream file("SlayerRankExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM RankEXPInfo where RankType = 0");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in RankExpInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write((char *)&Level,         sizeof(int));
		file.write((char *)&GoalExp,       sizeof(int));
		file.write((char *)&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of Level is " << TotalLevelCount << "..." << endl;
	cout << "SlayerRankExpInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}

int VampireRankExpFactory()
{
	ofstream file("VampireRankExp.inf", ios::out | ios::binary | ios::trunc);

	if (!file)
	{
		cerr << "Could not open file for write...!" << endl;
		return -1;
	}

	Connection* pConn   = new Connection("127.0.0.1", "DARKEDEN", "elcastle", "qldkdzk", 3306);
	Statement*  pStmt   = pConn->createStatement();
	Result*     pResult = pStmt->executeQuery("SELECT Level, GoalExp, AccumExp FROM RankEXPInfo WHERE RankType = 1");
			
	// 옵션의 총 갯수를 얻어내어 파일에다 쓴다.
	DWORD TotalLevelCount = pResult->getRowCount();
	if (TotalLevelCount == 0) 
	{
		cerr << "There's no data in VampExpInfo table..." << endl;
		return -1;
	}

	file.write((char *)&TotalLevelCount, sizeof(DWORD));

	// 각각의 옵션을 파일에다 쓴다.
	while (pResult->next())
	{
		int    Level		   = pResult->getInt(1);
		int    GoalExp         = pResult->getInt(2);
		unsigned int    AccumExp        = pResult->getInt(3);

		file.write((char *)&Level,         sizeof(int));
		file.write((char *)&GoalExp,       sizeof(int));
		file.write((char *)&AccumExp,      sizeof(unsigned int));

	}

	cout << "Total number of Level is " << TotalLevelCount << "..." << endl;
	cout << "VampireRankExpInfo.inf file creation success..." << endl;

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	return 1;
}
