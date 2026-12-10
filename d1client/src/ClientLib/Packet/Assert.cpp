//--------------------------------------------------------------------------------
// 
// Filename   : Assert.cpp 
// Written By : Reiot
//
//--------------------------------------------------------------------------------

// include files
#include "Client_PCH.h"
#include "Types.h"
#include "Assert.h"
#include "Exception.h"
#include <sstream>
#include <time.h>

//--------------------------------------------------------------------------------
//
// __assert__
//
// 이 함수에서는 __BEGIN_TRY , __END_CATCH로 wrapping할 필요가 없다.
//
//--------------------------------------------------------------------------------
void __assert__ ( const char * file , uint line , const char * func , const char * expr )
	throw ( AssertionError )
{
	std::ostringstream msg;
	
	msg << "Assertion Failed : " << file << " : " << line;

	if ( func )
		msg << " : " << func;

	time_t currentTime = time(0);
	
	msg << expr << " at " << ctime(&currentTime);
	
	std::ofstream ofile("assertion_failed.log", std::ios::app);
	ofile << msg.str().c_str() << std::endl;
	ofile.close();

	throw AssertionError( msg.str() );
}
