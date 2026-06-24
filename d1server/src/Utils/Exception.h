//////////////////////////////////////////////////////////////////////
// 
// Filename    : Exception.h 
// Written By  : reiot@ewestsoft.com
// Description :
// 
//////////////////////////////////////////////////////////////////////

#ifndef __EXCEPTION_H__
#define __EXCEPTION_H__

// include files
#include "Types.h"
#include "StringStream.h"


#include <list>
#include <exception>

//////////////////////////////////////////////////////////////////////
//
// class Throwable
//
// Exception 과 Error 의 베이스 클래스이다. 관련 메쏘드 및 데이타를
// 구현해놓고 있다.
//
//////////////////////////////////////////////////////////////////////

class Throwable : public std::exception
{
public:

	// constructor
	Throwable() throw () {}

	// constructor
	Throwable(std::string message) throw () : m_Message(message) {}

	// destructor
	virtual ~Throwable() throw () {}

	// return class's name
	virtual std::string getName() const throw () { return "Throwable"; }

	// add function name to throwable object's function stack
	void addStack(const std::string & stackname) throw ()
	{
		m_Stacks.push_front(stackname);
	}

	// return debug std::string - throwable object's function stack trace
	std::string getStackTrace() const throw ()
	{
		StringStream buf;
		int i = 1;

		for (std::list<std::string>::const_iterator itr = m_Stacks.begin();
			itr != m_Stacks.end();
			itr++, i++) {
			for (int j = 0; j < i; j++)
				buf << " ";
			buf << *itr << '\n';
		}

		return std::string(buf.toString());
	}

	// get throwable object's message
	std::string getMessage() const throw () { return m_Message; }

	// set throwable object's message
	void setMessage(const std::string & message) throw () { m_Message = message; }

	// return debug string - throwable object's detailed information
	virtual std::string toString() const throw ()
	{
		StringStream buf;
		buf << getName() << " : " << m_Message << '\n'
			<< getStackTrace();

		return std::string(buf.toString());
	}

private:

	// message string
	std::string m_Message;

	// function stack 
	std::list<std::string> m_Stacks;
};

//--------------------------------------------------------------------------------
// macro definition
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
//
//
//--------------------------------------------------------------------------------

#ifdef NDEBUG
#define __BEGIN_TRY ((void)0);
#define __END_CATCH ((void)0);
#else
#define __BEGIN_TRY \
				try {
#define __END_CATCH \
				} catch ( Throwable &  ) { \
					throw; \
				}
#endif

//--------------------------------------------------------------------------------
//
// critical section
//
//--------------------------------------------------------------------------------
#define __ENTER_CRITICAL_SECTION(mutex) \
			mutex.lock(); \
			try {

#define __LEAVE_CRITICAL_SECTION(mutex) \
			} catch ( Throwable & t ) { \
				mutex.unlock(); \
				throw t; \
			} \
			mutex.unlock();

//--------------------------------------------------------------------------------
//
// cout debugging
//
//--------------------------------------------------------------------------------
#if defined(NDEBUG) || defined(__WIN32__)
#define __BEGIN_DEBUG ((void)0);
#define __END_DEBUG ((void)0);
#elif defined(__LINUX__) || defined(__WIN_CONSOLE__)
#define __BEGIN_DEBUG \
				try {
#define __END_DEBUG  \
				} catch ( Throwable & t ) { \
					std::cout << t.toString() << std::endl; \
					throw; \
				}
#elif defined(__MFC__)
#define __BEGIN_DEBUG \
				try {
#define __END_DEBUG \
				} catch ( Throwable & t ) { \
					throw; \
				}
#endif


//////////////////////////////////////////////////////////////////////
//
// Exception
//
//////////////////////////////////////////////////////////////////////
class Exception : public Throwable {
public:
	Exception() throw () : Throwable() {}
	Exception(std::string msg) throw () : Throwable(msg) {}
	std::string getName() const throw () { return "Exception"; }
};

class ScriptException : public Throwable {
public:
	ScriptException() throw () : Throwable() {}
	ScriptException(const std::string& msg) throw () : Throwable(msg) {}
	std::string getName() const throw () { return "ScriptException"; }
};

class CallException : public ScriptException {
public:
	CallException() throw () : ScriptException() {}
	CallException(const std::string& msg) throw () : ScriptException(msg) {}
	std::string getName() const throw () { return "CallException"; }
};

//////////////////////////////////////////////////////////////////////
//
// I/O Exception
//
//
//////////////////////////////////////////////////////////////////////
class IOException : public Exception {
public:
	IOException() throw () : Exception() {}
	IOException(std::string msg) throw () : Exception(msg) {}
	std::string getName() const throw () { return "IOException"; }
};

//////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////
class NonBlockingIOException : public IOException {
public:
	NonBlockingIOException() throw () : IOException() {}
	NonBlockingIOException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "NonBlockingIOException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Interrupted I/O Exception
//////////////////////////////////////////////////////////////////////
class InterruptedIOException : public IOException {
public:
	InterruptedIOException() throw () : IOException() {}
	InterruptedIOException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "InterruptedIOException"; }
};

//////////////////////////////////////////////////////////////////////
//
// EOF Exception
//
//
//////////////////////////////////////////////////////////////////////
class EOFException : public IOException {
public:
	EOFException() throw () : IOException() {}
	EOFException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "EOFException"; }
};

//////////////////////////////////////////////////////////////////////
//
// File Not Opened Exception 
//
//////////////////////////////////////////////////////////////////////
class FileNotOpenedException : public IOException {
public:
	FileNotOpenedException() throw () : IOException() {}
	FileNotOpenedException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "FileNotOpenedException"; }
};

//////////////////////////////////////////////////////////////////////
//
// File Already Exist Exception
//
//////////////////////////////////////////////////////////////////////
class FileAlreadyExistException : public IOException {
public:
	FileAlreadyExistException() throw () : IOException() {}
	FileAlreadyExistException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "FileAlreadyExistException"; }
};

//////////////////////////////////////////////////////////////////////
//
// File Not Exist Exception
//
//////////////////////////////////////////////////////////////////////
class FileNotExistException : public IOException {
public:
	FileNotExistException() throw () : IOException() {}
	FileNotExistException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "FileNotExistException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Time out Exception
//
//
//////////////////////////////////////////////////////////////////////
class TimeoutException : public IOException {
public:
	TimeoutException() throw () : IOException() {}
	TimeoutException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "TimeoutException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Socket Exception
//
//
//////////////////////////////////////////////////////////////////////
class SocketException : public IOException {
public:
	SocketException() throw () : IOException() {}
	SocketException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "SocketException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Bind Exception
//
//
//////////////////////////////////////////////////////////////////////
class BindException : public SocketException {
public:
	BindException() throw () : SocketException() {}
	BindException(std::string msg) throw () : SocketException(msg) {}
	std::string getName() const throw () { return "BindException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Connect Exception
//
//////////////////////////////////////////////////////////////////////
class ConnectException : public SocketException {
public:
	ConnectException() throw () : SocketException() {}
	ConnectException(std::string msg) throw () : SocketException(msg) {}
	std::string getName() const throw () { return "ConnectException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Protocol Exception
//
//
//////////////////////////////////////////////////////////////////////
class ProtocolException : public IOException {
public:
	ProtocolException() throw () : IOException() {}
	ProtocolException(std::string msg) throw () : IOException(msg) {}
	std::string getName() const throw () { return "ProtocolException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Idle Exception
//
//
//////////////////////////////////////////////////////////////////////
class IdleException : public ProtocolException {
public:
	IdleException() throw () : ProtocolException() {}
	IdleException(std::string msg) throw () : ProtocolException(msg) {}
	std::string getName() const throw () { return "IdleException"; }
};


//////////////////////////////////////////////////////////////////////
//
// Invalid Protocol Exception
//
//
//////////////////////////////////////////////////////////////////////
class InvalidProtocolException : public ProtocolException {
public:
	InvalidProtocolException() throw () : ProtocolException() {}
	InvalidProtocolException(std::string msg) throw () : ProtocolException(msg) {}
	std::string getName() const throw () { return "InvalidProtocolException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Insufficient Data Exception
//
//
//////////////////////////////////////////////////////////////////////
class InsufficientDataException : public ProtocolException {
public:
	InsufficientDataException(UINT size = 0) throw () : ProtocolException(), m_Size(size) {}
	InsufficientDataException(std::string msg, UINT size = 0) throw () : ProtocolException(msg), m_Size(size) {}
	std::string getName() const throw () { return "InsufficientDataException"; }
	UINT getSize() const throw () { return m_Size; }
	std::string toString() const throw ()
	{
		StringStream buf;
		buf << getName() << " : " << getMessage();
		if (m_Size > 0) {
			buf << " ( lack of " << m_Size << " bytes )\n";
		}
		buf << getStackTrace();

		return buf.toString();
	}

private:
	UINT m_Size;
};

//////////////////////////////////////////////////////////////////////
// 
// 
//////////////////////////////////////////////////////////////////////
class DisconnectException : public ProtocolException {
public:
	DisconnectException() throw () : ProtocolException() {}
	DisconnectException(std::string msg) throw () : ProtocolException(msg) {}
	std::string getName() const throw () { return "DisconnectException"; }
};

//////////////////////////////////////////////////////////////////////
// 
// 
//////////////////////////////////////////////////////////////////////
class IgnorePacketException : public ProtocolException {
public:
	IgnorePacketException() throw () : ProtocolException() {}
	IgnorePacketException(std::string msg) throw () : ProtocolException(msg) {}
	std::string getName() const throw () { return "IgnorePacketException"; }
};


//////////////////////////////////////////////////////////////////////
//
// Thread Exception
//
//
//////////////////////////////////////////////////////////////////////
class ThreadException : public Exception {
public:
	ThreadException() throw () : Exception() {}
	ThreadException(std::string msg) throw () : Exception(msg) {}
	std::string getName() const throw () { return "ThreadException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Mutex Exception
//
//
//////////////////////////////////////////////////////////////////////
class MutexException : public ThreadException {
public:
	MutexException() throw () : ThreadException() {}
	MutexException(std::string msg) throw () : ThreadException(msg) {}
	std::string getName() const throw () { return "MutexException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Mutex Attribute Exception
//
//
//////////////////////////////////////////////////////////////////////
class MutexAttrException : public MutexException {
public:
	MutexAttrException() throw () : MutexException() {}
	MutexAttrException(std::string msg) throw () : MutexException(msg) {}
	std::string getName() const throw () { return "MutexAttrException"; }
};


//////////////////////////////////////////////////////////////////////
//
// Conditional Variable Exception
//
//
//////////////////////////////////////////////////////////////////////
class CondVarException : public ThreadException {
public:
	CondVarException() throw () : ThreadException() {}
	CondVarException(std::string msg) throw () : ThreadException(msg) {}
	std::string getName() const throw () { return "CondVarException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Semaphore Exception
//
//
//////////////////////////////////////////////////////////////////////
class SemaphoreException : public ThreadException {
public:
	SemaphoreException() throw () : ThreadException() {}
	SemaphoreException(std::string msg) throw () : ThreadException(msg) {}
	std::string getName() const throw () { return "SemaphoreException"; }
};


//////////////////////////////////////////////////////////////////////
//
// SQL Exception 
//
//
//////////////////////////////////////////////////////////////////////
class SQLException : public Exception {
public:
	SQLException() throw () : Exception() {}
	SQLException(std::string msg) throw () : Exception(msg) {}
	std::string getName() const throw () { return "SQLException"; }
};

//////////////////////////////////////////////////////////////////////
//
// SQL Warning
//
//
//////////////////////////////////////////////////////////////////////
class SQLWarning : public SQLException {
public:
	SQLWarning() throw () : SQLException() {}
	SQLWarning(std::string msg) throw () : SQLException(msg) {}
	std::string getName() const throw () { return "SQLWarning"; }
};


//////////////////////////////////////////////////////////////////////
//
// SQL Connect Exception
//
//
//////////////////////////////////////////////////////////////////////
class SQLConnectException : public SQLException {
public:
	SQLConnectException() throw () : SQLException() {}
	SQLConnectException(std::string msg) throw () : SQLException(msg) {}
	std::string getName() const throw () { return "SQLConnectException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Query Exception
//
//////////////////////////////////////////////////////////////////////
class SQLQueryException : public SQLException {
public:
	SQLQueryException() throw () : SQLException() {}
	SQLQueryException(std::string msg) throw () : SQLException(msg) {}
	std::string getName() const throw () { return "SQLQueryException"; }
};


//////////////////////////////////////////////////////////////////////
//
// Runtime Exception
//
//
//////////////////////////////////////////////////////////////////////
class RuntimeException : public Exception {
public:
	RuntimeException() throw () : Exception() {}
	RuntimeException(std::string msg) throw () : Exception(msg) {}
	std::string getName() const throw () { return "RuntimeException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Invalid Arguemnt Exception
//
//
//////////////////////////////////////////////////////////////////////
class InvalidArgumentException : public RuntimeException {
public:
	InvalidArgumentException() throw () : RuntimeException() {}
	InvalidArgumentException(std::string msg) throw () : RuntimeException(msg) {}
	std::string getName() const throw () { return "InvalidArgumentException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Out Of Bound Exception
//
//////////////////////////////////////////////////////////////////////
class OutOfBoundException : public RuntimeException {
public:
	OutOfBoundException() throw () : RuntimeException() {}
	OutOfBoundException(std::string msg) throw () : RuntimeException(msg) {}
	std::string getName() const throw () { return "OutOfBoundException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Interrupted Exception
//
//
//////////////////////////////////////////////////////////////////////
class InterruptedException : public RuntimeException {
public:
	InterruptedException() throw () : RuntimeException() {}
	InterruptedException(std::string msg) throw () : RuntimeException(msg) {}
	std::string getName() const throw () { return "InterruptedException"; }
};

//////////////////////////////////////////////////////////////////////
//
// No Such Element Exception
//
//
//////////////////////////////////////////////////////////////////////
class NoSuchElementException : public RuntimeException {
public:
	NoSuchElementException() throw () : RuntimeException() {}
	NoSuchElementException(std::string msg) throw () : RuntimeException(msg) {}
	std::string getName() const throw () { return "NoSuchElementException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Duplicated Exception
//
//
//////////////////////////////////////////////////////////////////////
class DuplicatedException : public RuntimeException {
public:
	DuplicatedException() throw () : RuntimeException() {}
	DuplicatedException(std::string msg) throw () : RuntimeException(msg) {}
	std::string getName() const throw () { return "DuplicatedException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Game Exception
//
//
//////////////////////////////////////////////////////////////////////
class GameException : public Exception {
public:
	GameException() throw () : Exception() {}
	GameException(std::string msg) throw () : Exception(msg) {}
	std::string getName() const throw () { return "GameException"; }
};

//////////////////////////////////////////////////////////////////////
//
// Portal Exception
//
//
//////////////////////////////////////////////////////////////////////
class PortalException : public GameException {
public:
	PortalException() throw () : GameException() {}
	PortalException(std::string msg) throw () : GameException(msg) {}
	std::string getName() const throw () { return "PortalException"; }
};

//////////////////////////////////////////////////////////////////////
//
// 특정 좌표 주위가 꽉차서 크리처를 존에 집어넣을 수 없을 때
//
//////////////////////////////////////////////////////////////////////
class EmptyTileNotExistException : public GameException {
public:
	EmptyTileNotExistException() throw () : GameException() {}
	EmptyTileNotExistException(std::string& msg) throw () : GameException(msg) {}
	std::string getName() const throw () { return "EmptyTileNotExistException"; }
};

//////////////////////////////////////////////////////////////////////
//
//
//
//////////////////////////////////////////////////////////////////////
class InventoryFullException : public GameException {
public:
	InventoryFullException() throw () : GameException() {}
	InventoryFullException(std::string& msg) throw () : GameException(msg) {}
	std::string getName() const throw () { return "InventoryFullException"; }
};


//////////////////////////////////////////////////////////////////////
//
// Error
//
//////////////////////////////////////////////////////////////////////
class Error : public Throwable {
public:
	Error() throw () : Throwable() {}
	Error(const std::string & msg) throw () : Throwable(msg) {}
	std::string getName() const throw () { return "Error"; }
};
//////////////////////////////////////////////////////////////////////
//
// Game Error
//
//////////////////////////////////////////////////////////////////////
class GameError : public Error {
public:
	GameError() throw () : Error() {}
	GameError(std::string msg) throw () : Error(msg) {}
	std::string getName() const throw () { return "GameError"; }
};

//////////////////////////////////////////////////////////////////////
//
// Assertion Error
//
//////////////////////////////////////////////////////////////////////
class AssertionError : public Error {
public:
	AssertionError() throw () : Error() {}
	AssertionError(std::string msg) throw () : Error(msg) {}
	std::string getName() const throw () { return "AssertionError"; }
};

//////////////////////////////////////////////////////////////////////
//
// Unsupported Error
//
//////////////////////////////////////////////////////////////////////
class UnsupportedError : public Error {
public:
	UnsupportedError() throw () : Error() {}
	UnsupportedError(std::string msg) throw () : Error(msg) {}
	std::string getName() const throw () { return "UnsupportedError"; }
};

//////////////////////////////////////////////////////////////////////
//
// Log Error
//
//
//////////////////////////////////////////////////////////////////////
class LogError : public Error {
public:
	LogError() throw () : Error() {}
	LogError(std::string msg) throw () : Error(msg) {}
	std::string getName() const throw () { return "LogError"; }
};

//////////////////////////////////////////////////////////////////////
//
// Unknown Error
//
//////////////////////////////////////////////////////////////////////
class UnknownError : public Error {
public:
	UnknownError() throw () : Error() {}
	UnknownError(const std::string & msg) throw () : Error(msg) {}
	UnknownError(const std::string & msg, UINT ErrorCode) throw () : Error(msg), m_ErrorCode(ErrorCode) {}
	std::string getName() const throw () { return "UnknownError"; }
	UINT getErrorCode() const throw () { return m_ErrorCode; }
	std::string toString() const throw ()
	{
		StringStream buf;
		buf << getName() << " : " << getMessage() << " ( " << getErrorCode() << " ) \n"
			<< getStackTrace();

		return buf.toString();
	}
private:
	UINT m_ErrorCode;
};

#define __BEGIN_DEBUG_EX try {
#define __END_DEBUG_EX  } catch (ProtocolException&) { throw; } catch (Error&) { throw; } catch (Exception & e) { ofstream file("packet_exception.txt", ios::out | ios::app); file << e.toString() << endl; file.close(); cout << e.toString() << endl; } 

#endif
