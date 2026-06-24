//////////////////////////////////////////////////////////////////////////////
// Filename    : Geometry.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __GEOMETRY_H__
#define __GEOMETRY_H__

#include "Types.h"
#include <list>

uint getPointsFromLine(int x1, int y1, int x2, int y2, list<IPOINT>& rList);
uint getPointsFromVLine(int y1, int y2, int X, list<IPOINT>& rList);
uint getPointsFromHLine(int x1, int x2, int Y, list<IPOINT>& rList);

uint getPointsFromLineEx(int x1, int y1, int x2, int y2, int range, list<IPOINT>& rList);
uint getPointsFromVLineEx(int y1, int y2, int X, int range, list<IPOINT>& rList);
uint getPointsFromHLineEx(int x1, int x2, int Y, int range, list<IPOINT>& rList);

#endif
