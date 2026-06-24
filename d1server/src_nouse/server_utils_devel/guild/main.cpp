//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include <iostream.h>

int main()
{
//	g_pConnection = new Connection("61.78.53.230", "DARKEDEN", "elcastle", "elca005" );
	g_pConnection = new Connection("61.78.53.234", "DARKEDEN", "elcastle", "elca005" );
//	g_pConnection = new Connection("61.78.53.227", "DARKEDEN", "elcastle", "elca005" );
//	g_pConnection = new Connection("localhost", "DARKEDEN", "elcastle", "elca005" );

	Statement* pStmt1 = g_pConnection->createStatement();

	Result* pResult1 = pStmt1->executeQuery("SELECT GuildName, GuildID, GuildRace FROM GuildInfo WHERE GuildState = 0" );

	while( pResult1->next() )
	{
		string GuildName = pResult1->getString(1);
		int GuildID = pResult1->getInt(2);
		int GuildRace = pResult1->getInt(3);

		Statement* pStmt2 = g_pConnection->createStatement();

		Result* pResult2 = pStmt2->executeQuery("SELECT Name FROM GuildMember WHERE GuildID = %d AND  Rank IN ( 0, 1, 2 ) AND ExpireDate = ''", GuildID );

		while( pResult2->next() )
		{
			string Name = pResult2->getString(1);

			if ( GuildRace == 0 )
			{
				Statement* pStmt3 = g_pConnection->createStatement();

				Result* pResult3 = pStmt3->executeQuery("SELECT GuildID FROM Slayer WHERE Name = '%s'", Name.c_str() );

				if ( pResult3->next() )
				{
					int GuildID2 = pResult3->getInt(1);

					if ( GuildID != GuildID2 )
					{
						cout << "Fix " << Name << " " << GuildName << "(" << GuildID << ") " << GuildID2 << " " << GuildRace << endl;

//						pStmt3->executeQuery("UPDATE Slayer SET GuildID = %d WHERE Name = '%s'", GuildID, Name.c_str() );
					}
				}
				else
				{
					cout << "Del " << Name << endl;
					
//					pStmt3->executeQuery("DELETE FROM GuildMember WHERE Name = '%s'", Name.c_str() );
				}

				SAFE_DELETE(pStmt3);
			}
			else
			{
				Statement* pStmt3 = g_pConnection->createStatement();

				Result* pResult3 = pStmt3->executeQuery("SELECT GuildID FROM Vampire WHERE Name = '%s'", Name.c_str() );

				if ( pResult3->next() )
				{
					int GuildID2 = pResult3->getInt(1);

					if ( GuildID != GuildID2 )
					{
						cout << "Fix " << Name << " " << GuildName << "(" << GuildID << ") " << GuildID2 << " " << GuildRace << endl;

//						pStmt3->executeQuery("UPDATE Vampire SET GuildID = %d WHERE Name = '%s'", GuildID, Name.c_str() );
					}
				}
				else
				{
					cout << "Del " << Name << endl;

//					pStmt3->executeQuery("DELETE FROM GuildMember WHERE Name = '%s'", Name.c_str() );
				}

				SAFE_DELETE(pStmt3);
			}
		}

		SAFE_DELETE(pStmt2);
	}

	SAFE_DELETE(pStmt1);

	return 0;
}
