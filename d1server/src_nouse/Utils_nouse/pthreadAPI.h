//////////////////////////////////////////////////////////////////////
//
// pthreadAPI.h
//
// by Reiot
//
//////////////////////////////////////////////////////////////////////

#ifndef __PTHREAD_API_H__
#define __PTHREAD_API_H__

//////////////////////////////////////////////////
// include files
//////////////////////////////////////////////////
#include "Exception.h"


//////////////////////////////////////////////////
// type redefinition
//////////////////////////////////////////////////
typedef std::thread::id TID;

namespace pthreadAPI {
	
//
// exception version of pthread_create()
//
void pthread_create_ex ( std::thread* &thread, void * (*start_routine)(void *), void * arg ) throw ( Error );

//
// exception version of pthread_join()
//
void pthread_join_ex (std::thread &th ) throw ( Error );

//
// exception version of pthread_detach()
//
void pthread_detach_ex (std::thread &th)
	throw ( Error );

//
// exception version of pthread_self()
//
TID pthread_self_ex () throw ();
   
//
// exception version of pthread_mutex_lock()
//
void pthread_mutex_lock_ex (std::mutex &mutex) 
	throw ( MutexException , Error );
			 
//
// exception version of pthread_mutex_unlock()
//
void pthread_mutex_unlock_ex (std::mutex &mutex)
	throw ( MutexException , Error );
							  
//
// exception version of pthread_mutex_trylock()
//
void pthread_mutex_trylock_ex (std::mutex &mutex)
	throw ( MutexException , Error );

}//end of namespace pthreadAPI

#endif
