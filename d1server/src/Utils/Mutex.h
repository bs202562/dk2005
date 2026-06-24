//////////////////////////////////////////////////////////////////////////////
// Filename    : Mutex.h
// Written By  : reiot@ewestsoft.com
// Description :
//////////////////////////////////////////////////////////////////////////////

#ifndef __MUTEX_H__
#define __MUTEX_H__

#include "Types.h"
#include "Thread.h"
#include "Exception.h"

//////////////////////////////////////////////////////////////////////////////
// class Mutex;
//////////////////////////////////////////////////////////////////////////////

class Mutex 
{
public:
	Mutex() throw (Error) {}
	virtual ~Mutex() throw (Error) {}

public:
	string getName(void) const { return m_Name; }
	void setName(string name) { m_Name = name; }

	void lock () throw ( Error );
	void unlock () throw ( Error );
	void trylock () throw ( Error );
	
	std::mutex* getMutex () throw () { return &m_Mutex; }
private:
	std::mutex		 	m_Mutex; 		// m_Mutex
	string 				m_Name; 		// m_Name
	ThreadID 			m_LockTID;		// m_LockTID
};

#endif
