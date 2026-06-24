#ifndef __UTILITY_H__
#define __UTILITY_H__

#include "Types.h"
//#include <stdio.h>
//#include <stdlib.h>

// 숫자, 문자열로 바꾸기
string itos(int value);

// get line from big-string
// pos 값은 \n 의 인덱스값이 된다.
string getline ( const string & str , uint & pos );

// strip whitespace from the beginning and end of a string
string trim ( const string & str );

// 파일에다 로그 남기기
void filelog(const char* szFilename, char* fmt, ...);

#endif

