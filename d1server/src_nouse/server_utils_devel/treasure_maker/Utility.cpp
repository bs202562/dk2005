#include "Utility.h"

// 숫자, 문자열로 바꾸기
string itos(int value)
{
	char buf[100] = {0, };
	sprintf(buf, "%d", value);
	return string(buf);
}

// get line from big-string
// pos 값은 \n 의 인덱스값이 된다.
string getline ( const string & str , uint & pos )
{
	if (pos > str.size()) return "";

	uint oldpos = pos;
	pos = str.find_first_of('\n',oldpos);

	if (pos == string::npos) pos = str.size()+1;
	else                     pos = pos+1;

	return str.substr( oldpos , ( pos - 1 ) - oldpos );
}

// strip whitespace from the beginning and end of a string
string trim ( const string & str )
{
	if (str.size() == 0) return "";

	static const char * WhiteSpaces = " \t\n\r";
	uint begin = str.find_first_not_of( WhiteSpaces );
	uint end = str.find_last_not_of( WhiteSpaces );

	if (begin == string::npos) begin = 0;
	if (end   == string::npos) end   = str.size();

	return str.substr( begin , end - begin + 1 );
}


