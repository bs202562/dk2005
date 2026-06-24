#include <iostream>
#include "DB.h"
#include <hash_map>

typedef hash_map<int, int> SkullPrice;
typedef hash_map<int, int>::iterator ITER;

int main()
{
	// db connect
	g_pConnection = new Connection( "localhost", "DARKEDEN", "elcastle", "elca005" );

	// get skull price
	SkullPrice skullprice;
	
	Statement* pStmt = g_pConnection->createStatement();
	Result* pResult = pStmt->executeQuery( "SELECT ItemType, Price from SkullInfo" );

	while( pResult->next() )
	{
		skullprice[ pResult->getInt(1) ] = pResult->getInt(2);
	}

	ITER iter = skullprice.begin();
	for ( ; iter != skullprice.end() ; iter++ )
	{
		int ItemType = iter->first;
		int Price = iter->second;
	}
}
