//////////////////////////////////////////////////////////////////////
//
// Filename    : Timeval.cpp
// Written By  : Reiot
// Description : struct timeval 에 관련된 operator 들을 모아놓은 파일
//
//////////////////////////////////////////////////////////////////////

// include files
#include "Timeval.h"
#include "stdlib.h"
#include "StringStream.h"

void getCurrentTime(Timeval &t) {
#ifdef __WINDOWS__
	SYSTEMTIME sys_time;
	::GetLocalTime(&sys_time);

	struct tm tm;
	tm.tm_sec = sys_time.wSecond;
	tm.tm_min = sys_time.wMinute;
	tm.tm_hour = sys_time.wHour;
	tm.tm_mday = sys_time.wDay;
	tm.tm_mon = sys_time.wMonth - 1;
	tm.tm_year = sys_time.wYear - 1900;
	tm.tm_isdst = -1;

	t.tv_sec = (long)mktime(&tm);
	t.tv_usec = sys_time.wMilliseconds * 1000;
#else
	gettimeofday(&t, nullptr);
#endif
}

void setCurrentTime() {
	getCurrentTime(gCurrentTime);
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
bool operator > ( const Timeval & left , const Timeval & right )
{
	return left.tv_sec > right.tv_sec || 
		( left.tv_sec == right.tv_sec && left.tv_usec > right.tv_usec );
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
bool operator >= ( const Timeval & left , const Timeval & right )
{
	return left.tv_sec > right.tv_sec || 
		( left.tv_sec == right.tv_sec && left.tv_usec > right.tv_usec ) ||
		( left.tv_sec == right.tv_sec && left.tv_usec == right.tv_usec );
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
bool operator == ( const Timeval & left , const Timeval & right )
{
	return left.tv_sec == right.tv_sec && left.tv_usec == right.tv_usec;
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
bool operator <= ( const Timeval & left , const Timeval & right )
{
	return left.tv_sec < right.tv_sec || 
		( left.tv_sec == right.tv_sec && left.tv_usec < right.tv_usec ) ||
		( left.tv_sec == right.tv_sec && left.tv_usec == right.tv_usec );
}


//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
bool operator < ( const Timeval & left , const Timeval & right )
{
	return left.tv_sec < right.tv_sec || 
		( left.tv_sec == right.tv_sec && left.tv_usec < right.tv_usec );
}


//--------------------------------------------------------------------------------
// timediff의 결과값끼리 더할 경우에 사용한다.
// (사실 현재 시간끼리 더한다는 것은 우스운 짓이다. - -; )
//--------------------------------------------------------------------------------
Timeval operator + ( const Timeval & left , const Timeval & right )
{
	Timeval result;

	result.tv_sec  = left.tv_sec  + right.tv_sec;
	result.tv_usec = left.tv_usec + right.tv_usec;

	if ( result.tv_usec > 1000000 ) {
		result.tv_sec ++;
		result.tv_usec -= 1000000;
	}

	return result;
}


//--------------------------------------------------------------------------------
// 두 Timeval 간의 시간차를 구한다. 
//--------------------------------------------------------------------------------
Timeval timediff ( const Timeval & left , const Timeval & right )
{
	Timeval result;
 
	if ( left.tv_sec > right.tv_sec ) {
		result.tv_sec  = left.tv_sec  - right.tv_sec;
		result.tv_usec = left.tv_usec - right.tv_usec;
		if ( result.tv_usec < 0 ) {
			result.tv_sec --;
			result.tv_usec = 1000000 + result.tv_usec;
		}
	} else if ( left.tv_sec == right.tv_sec ) {
		result.tv_sec = 0;
		result.tv_usec = left.tv_usec - right.tv_usec;
		if ( result.tv_usec < 0 ) {
			result.tv_usec = - result.tv_usec;
		}
	} else {	// left.tv_sec < right.tv_sec
		result.tv_sec  = right.tv_sec  - left.tv_sec;
		result.tv_usec = right.tv_usec - left.tv_usec;
		if ( result.tv_usec < 0 ) {
			result.tv_sec --;
			result.tv_usec = 1000000 + result.tv_usec;
		}
	}

    return result;
}

void getCurrentYearTime ( unsigned long int & currentYearTime )
{
	int tmpyear, tmpmonth, tmpday;

#ifdef __WINDOWS__
	SYSTEMTIME sys_time;
	::GetLocalTime(&sys_time);

	tmpyear = sys_time.wYear - 1900;
	tmpmonth = sys_time.wMonth - 1;
	tmpday = sys_time.wDay;
#else
	time_t cur_time = time(NULL);
	tm     cur_tm;
	localtime_r(&cur_time, &cur_tm);

	tmpyear = cur_tm.tm_year + 1900;
	tmpmonth = cur_tm.tm_mon + 1;
	tmpday = cur_tm.tm_mday;
#endif


	StringStream stime;
	stime << tmpyear << tmpmonth << tmpday;
	currentYearTime = atoi(stime.toString().c_str());
}

Timeval gCurrentTime = Timeval();
