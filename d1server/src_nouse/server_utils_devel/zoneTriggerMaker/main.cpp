#include <iostream.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void
printUsage()
{
	cout << endl
		<< "usage> zoneTriggerMaker BaseTriggerID ZoneID x1 y1 x2 y2 dir "
		<< "TargetZoneID TargetX1 TargetY1 TargetX2 TargetY2" << endl << endl;

	cout << "restriction :" << endl;
	cout << "  * dir = 'width' or 'height'" << endl;
	cout << "  * TargetX1==TargetX2 || TargetY2==TargetY2" << endl << endl;
}

// [parameter]
// BaseTriggerID ZoneID x1 y1 x2 y2 {width/height} 
// 					TargetZoneID TargetX1 TargetY1 TargetX2 TargetY2
int
main( int argc, char *argv[] )
{
	if (argc!=13)
	{
		cout << "argc!=13" << endl;
		printUsage();
		return 0;
	}

	int baseTriggerID 	= atoi(argv[1]);
	int zoneID 			= atoi(argv[2]);
	int x1 				= atoi(argv[3]);
	int y1 				= atoi(argv[4]);
	int x2 				= atoi(argv[5]);
	int y2 				= atoi(argv[6]);
	const char* pDir	= argv[7];
	int targetZoneID 	= atoi(argv[8]);
	int targetX1 		= atoi(argv[9]);
	int targetY1 		= atoi(argv[10]);
	int targetX2 		= atoi(argv[11]);
	int targetY2 		= atoi(argv[12]);

	if (targetX1!=targetX2 && targetY1!=targetY2
		|| strcmp(pDir, "width")!=0 && strcmp(pDir, "height")!=0)
	{
		cout << "targetX1!=targetX2 && targetY1!=targetY2 || pDir is not 'width'/'height'" << endl;
		printUsage();
		return 0;
	}


	char str[1024];
	int triggerID = baseTriggerID;
	bool bWidth = strcmp(pDir, "width")==0;

	// 가로로 설정되는 포탈이면 목적지의 Y좌표는 같아야 한다. 
	// 세로로 설정되는 포탈이면 목적지의 X좌표는 같아야 한다.
	// 인접한 영역의 길이도 같아야한다.
	if (bWidth)
	{
		if (targetY1!=targetY2 || (x2-x1)!=(targetX2-targetX1))
		{
			cout << " if (targetY1!=targetY2 || (x2-x1)!=(targetX2-targetX1))" << endl;
			printUsage();
			return 0;
		}
	}
	else
	{
		if ((targetX1!=targetX2) || (y2-y1)!=(targetY2-targetY1))
		{
			cout << "if ((targetX1!=targetX2) || (y2-y1)!=(targetY2-targetY1))" << endl;
			printUsage();
			return 0;
		}

	}

	int c, dx, dy, dxStep, dyStep, len;

	if (bWidth)
	{
		c   = x1;
		len = x2-x1;
		dx = targetX1;
		dy = targetY1;
		dxStep = 1;
		dyStep = 0;
	}
	else
	{
		c   = y1;
		len = y2-y1;
		dx = targetX1;
		dy = targetY1;
		dxStep = 0;
		dyStep = 1;
	}

	for (int i=0; i<=len; i++)
	{
		// WIDTH
		if (bWidth)
		{
			sprintf(str, "INSERT INTO ZoneTriggers VALUES (%d,'QUEST', %3d,%3d,%3d,%3d,%3d, 'ConditionType : PayPlay\\n\\t ', 'ActionType : ActivatePortal\\n\\t ZoneID : %d\\n\\t X : %d\\n\\t Y : %d', 'ActionType : SystemMessage\\n\\t Content : 요금을 안내고는 들어갈 수 없습니다.');",
							triggerID, zoneID, c, y1, c, y2, targetZoneID, dx, dy);
		}
		else
		{
			sprintf(str, "INSERT INTO ZoneTriggers VALUES (%d,'QUEST', %3d,%3d,%3d,%3d,%3d, 'ConditionType : PayPlay\\n\\t ', 'ActionType : ActivatePortal\\n\\t ZoneID : %d\\n\\t X : %d\\n\\t Y : %d', 'ActionType : SystemMessage\\n\\t Content : 요금을 안내고는 들어갈 수 없습니다.');",
							triggerID, zoneID, x1, c, x2, c, targetZoneID, dx, dy);
		}

		cout << str << endl;

		c ++;
		triggerID++;
		dx += dxStep;
		dy += dyStep;
	}

	return 0;
}

