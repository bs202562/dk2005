#ifndef __THREAD_H__
#define __THREAD_H__


//////////////////////////////////////////////////
// include files
//////////////////////////////////////////////////

#include "Types.h"
#include "Exception.h"

//////////////////////////////////////////////////////////////////////
//
// class Thread
//
// POSIX Thread Class
//
//////////////////////////////////////////////////////////////////////

class Thread {

	//////////////////////////////////////////////////
	// constants
	//////////////////////////////////////////////////
public:

	enum ThreadStatus {
		READY,		// run ÇÒ ÁØºñ°¡ µÇ¾î ÀÖ´Â »óÅÂ
		RUNNING,	// ½ÇÁ¦·Î running ÁßÀÎ »óÅÂ
	    EXITING,	// Á¾·á Á÷Àü »óÅÂ (½ÇÁ¦·Î Ã³¸®´Â ÇÏ°í ÀÖ´Â ÁßÀÓ)
		EXIT		// ¿ÏÀüÈ÷ Á¾·áÇÑ »óÅÂ 
	};


	//////////////////////////////////////////////////
	// constructor and destructor
	//////////////////////////////////////////////////

public:

	// constructor
	Thread() throw ();

	// destructor
	virtual ~Thread() throw ();


	//////////////////////////////////////////////////
	// public methods
	//////////////////////////////////////////////////

public:

	// ¾²·¹µå°¡ ÃÖÃÊ·Î µ¿ÀÛÇÏµµ·Ï ÇØÁÖ´Â trigger ÀÇ ¿ªÇÒÀ» ÇÏ´Â ÇÔ¼ö. ¾²·¹µå 
	// °´Ã¼¸¦ »ý¼ºÇÑ ÈÄ¿¡, ÀÌ ÇÔ¼ö¸¦ È£ÃâÇÏ¸é ³»ºÎÀûÀ¸·Î derived Å¬·¡½ºÀÇ 
	// run() ¸â¹öÇÔ¼ö¸¦ È£ÃâÇÏ°Ô µÈ´Ù. 
	void start() throw (ThreadException, Error);

	// µ¿ÀÛÁßÀÎ ¾²·¹µå¸¦ Áß´Ü½ÃÅ²´Ù.
	// ³»ºÎ¿¡ ¹ÂÅØ½º¸¦ »ç¿ëÇÏ´Â ÇÏÀ§ ¾²·¹µå Å¬·¡½º¿¡¼­¸¸ °¡´ÉÇÏ´Ù.
	virtual void stop() throw (Error);

	// ¾²·¹µå°¡ Á¾·áÇÒ ¶§±îÁö ±â´Ù¸°´Ù. ¿ª½Ã ¾²·¹µå°£¿¡ »ç¿ëµÈ´Ù. º¸ÅëÀº 
	// ¾²·¹µå¸¦ »õ·Î »ý¼º½ÃÄÑ Æ¯Á¤ ÀÛ¾÷À» ½ÃÅ² ÈÄ ±× Ã³¸®°¡ ¿Ï·áµÉ ¶§±îÁö
	// »ý¼º½ÃÅ² ¾²·¹µå¸¦ ÀáÀç¿ì´Â °úÁ¤¿¡¼­ »ç¿ëµÈ´Ù. ¸ÖÆ¼ÇÁ·Î¼¼½Ì È¯°æ
	// ¿¡¼­ÀÇ join °ú °°Àº ¿ªÇÒÀ» ÇÑ´Ù.
	// 
	// ÁÖÀÇÇÒ Á¡Àº pthread_join() Àº ÇöÀç ÀÌ ÄÚµå¸¦ ½ÇÇàÇÏ´Â ¾²·¹µå°¡ 
	// ÆÄ¶ó¹ÌÅÍ·Î ÁöÁ¤¹ÞÀº ¾²·¹µå¸¦ ±â´Ù¸°´Ù´Â °ÍÀÌ´Ù. Áï, Æ¯Á¤ ¾²·¹µå°¡
	// ¶Ç´Ù¸¥ Æ¯Á¤ ¾²·¹µå¸¦ ±â´Ù¸®°Ô ÇÒ ¼ö´Â ¾ø´Ù.
	//
	// ex> Thread t;
	//     Thread::Join ( t );
	static void join(const Thread & t) throw (ThreadException, Error);
	static void join(const Thread * t) throw (ThreadException, Error);

	// ¾²·¹µå¸¦ Detached ¸ðµå·Î ¹Ù²Û´Ù.
	void detach() throw (Error);

	// ÇöÀç ¾²·¹µåµé Á¾·áÇÑ´Ù. Áï Æ¯Á¤ ¾²·¹µå¸¦ Á¾·á½ÃÅ²´Ù´Â ¸»ÀÌ ¾Æ´Ï¶ó,
	// ÀÌ ¸Þ½îµå¸¦ ¼öÇàÇÏ´Â ¾²·¹µå¸¦ Á¾·á½ÃÅ²´Ù´Â ¸»ÀÌ´Ù. ÀÌ¶§, Æ¯Á¤
	// °´Ã¼¸¦ ÆÄ¶ó¹ÌÅÍ·Î ³Ñ°ÜÁÜÀ¸·Î½á JOIN ÇÏ´Â ¾²·¹µå°¡ ±× °ªÀ» ¹Þ¾Æ³¾
	// ¼öµµ ÀÖ´Ù.
	//
	// ex> Thread::Exit();
	//     or
	//     Thread::Exit(retval);
	static void exit(void * retval = NULL) throw (Error);

	// ¾²·¹µå¿¡¼­ µ¶¸³ÀûÀ¸·Î ½ÇÇàµÇ´Â ÄÚµå°¡ µé¾î°¡´Â ºÎºÐÀÌ´Ù. Thread 
	// Å¬·¡½º¸¦ »ó¼Ó¹ÞÀº ÇÏÀ§ Å¬·¡½º´Â Ç×»ó ÀÌ ÇÔ¼ö¸¦ ÀçÁ¤ÀÇÇØÁà¾ß ÇÑ´Ù.
	virtual void run() throw () {};


	//////////////////////////////////////////////////
	// 
	//////////////////////////////////////////////////
public:

	// get current thread's tid
	static ThreadID self() throw ();

	virtual string toString() const;

	// get thread identifier
	ThreadID getTID() const throw () { return m_thread->get_id(); }

	// get/set thread's status
	ThreadStatus getStatus() const throw () { return m_Status; }
	void setStatus(ThreadStatus status) throw () { m_Status = status; }

	// get thread name
	virtual string getName() const throw () { return "Thread"; }


	//////////////////////////////////////////////////
	// data members
	//////////////////////////////////////////////////

private:
	//
	std::thread* m_thread;

	// thread status
	ThreadStatus m_Status;
};


//////////////////////////////////////////////////
// thread function used at pthread_create()
//////////////////////////////////////////////////
void * start_routine(void * derivedThread) throw ();

#endif
