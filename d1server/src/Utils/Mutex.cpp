#include "Mutex.h"
#include "Thread.h"
#include "LogClient.h"
#include "StringStream.h"


////////////////////////////////////////////////////////////////////////////////
//
// lock mutex
//
////////////////////////////////////////////////////////////////////////////////
void Mutex::lock () 
     throw ( Error )
{
	__BEGIN_TRY

	//filelog("lock.txt", "Thread[%d][%s] waiting lock", Thread::self(), m_Name.c_str());
	try 
	{
		ThreadID tmpTID = Thread::self();

		if (tmpTID != m_LockTID)
		{
			m_Mutex.lock();
			m_LockTID = tmpTID;
		}
		else
		{
			cerr << "Mutex::lock() : SELF DEAD LOCK [" << m_Name << "]" << endl;
			filelog("MutexError.log", "Mutex::lock() : SELF DEAD LOCK [%s]", m_Name.c_str());
			throw Error("Mutex::lock() : SELF DEAD LOCK");
		}
	} 
	catch ( MutexException & me ) 
	{
		cerr << me.toString() << endl;
		throw Error(me.toString());
	}

	//filelog("lock.txt", "Thread[%d][%s] gain lock", Thread::self(), m_Name.c_str());

	__END_CATCH
}


////////////////////////////////////////////////////////////////////////////////
//
// if mutex is locked, throw MutexException. else lock mutex
//
////////////////////////////////////////////////////////////////////////////////
void Mutex::trylock () 
     throw ( Error )
{
	__BEGIN_TRY

	//filelog("lock.txt", "Thread[%d][%s] trying to gain lock", Thread::self(), m_Name.c_str());

	try 
	{
		ThreadID tmpTID = Thread::self();

		if (tmpTID != m_LockTID)
		{
			if (m_Mutex.try_lock())
			{
				m_LockTID = tmpTID;
			}
		}
		else
		{
			cerr << "Mutex::trylock() : SELF DEAD LOCK [" << m_Name << "]" << endl;
			filelog("MutexError.log", "Mutex::trylock() : SELF DEAD LOCK [%s]", m_Name.c_str());
			throw Error("Mutex::trylock() : SELF DEAD LOCK");
		}
	} 
	catch ( MutexException & me ) 
	{
		cerr << me.toString() << endl;
		throw Error(me.toString());
	}

	//filelog("lock.txt", "Thread[%d][%s] gain lock", Thread::self(), m_Name.c_str());

	__END_CATCH
}


////////////////////////////////////////////////////////////////////////////////
//
// unlock mutex
//
////////////////////////////////////////////////////////////////////////////////
void Mutex::unlock () 
     throw ( Error )
{
	__BEGIN_TRY

	try 
	{
		m_Mutex.unlock();

		ThreadID tmpLockTID;
		m_LockTID = tmpLockTID;
	}
	catch ( MutexException & me ) 
	{
		cerr << me.toString() << endl;
		throw Error(me.toString());
	}

	//filelog("lock.txt", "Thread[%d][%s] release lock", Thread::self(), m_Name.c_str());

	__END_CATCH
}
