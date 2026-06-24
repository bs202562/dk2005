//////////////////////////////////////////////////////////////////////
// DB.h
//////////////////////////////////////////////////////////////////////

#ifndef __DB_H__
#define __DB_H__

#include <mysql/mysql.h>
#include "Types.h"

//////////////////////////////////////////////////////////////////////
// forward declaration
//////////////////////////////////////////////////////////////////////

class Connection;
class Statement;
class Result;

//////////////////////////////////////////////////////////////////////
//
// class Connection
//
//////////////////////////////////////////////////////////////////////

class Connection 
{

///// Member methods /////

public: // Constructor & destructor

	Connection();
	Connection(string host, string db, string user, string password, uint port=0);
	~Connection();

public: // Public methods

	// connect & close
	void connect();
	void connect(string host, string db, string user, string password, uint port=0 );
	void close();
	
	// check connected
	bool isConnected() const { return m_bConnected; }
	bool operator ! () const { return m_bConnected == false; }
	
	// get the statement
	Statement* createStatement ();	

	// identity
	MYSQL* getMYSQL()             { return &m_Mysql; }
	string getHost() const        { return m_Host; }
	uint   getPort() const        { return m_Port; }
	string getDatabase() const    { return m_Database; }
	string getUser() const        { return m_User; }
	string getPassword() const    { return m_Password; }
	string getName() const        { return m_Name; }
	void   setName( string name ) { m_Name = name; }
	string getError()             { return mysql_error(&m_Mysql); }

	
///// Member data /////
	
private:

	MYSQL   m_Mysql;
	bool    m_bConnected;
	string  m_Host;
	uint    m_Port;
	string  m_Database;
	string  m_User;
	string  m_Password;
	string  m_Name;

};

//////////////////////////////////////////////////////////////////////
//
// class Statement
//
//////////////////////////////////////////////////////////////////////

class Statement 
{

///// Member data /////

public: // Constructor & destructor

	Statement(); 
	Statement(char* fmt, ... );
	~Statement() ;

public: // Public methods
	
	// 사전에 지정된 SQL 문을 가지고 쿼리한다.
	Result* executeQuery();
	
	// SQL 문을 받아서 쿼리한다.
	Result* executeQuery(char* fmt, ...);
	Result* executeQuery(string sqlStatement);
	
	// get SQL statement
	string getStatement() const { return m_Statement; }

	// SQL 문을 지정한다.
	void setStatement(char* fmt, ...);

	// get connection object
	Connection* getConnection() const { return m_pConnection; }

	// set connection object
	void setConnection(Connection* pConnection) { m_pConnection = pConnection; }

	// get warning/error string
	string getError() const { return ( m_pConnection == NULL ) ? ("Not Associated with Connection Object") :( m_pConnection->getError() ); }

	// get affected rows
	uint getAffectedRowCount() const { return m_nAffectedRows; }


///// Member data /////
	
private:

	Connection* m_pConnection;   // Connection
	string      m_Statement;     // SQL Statement�
	Result*     m_pResult;       // Query Result 
	uint        m_nAffectedRows; // 영향을 받은 row 의 개수

};


//////////////////////////////////////////////////////////////////////
//
// class Result;
//
//////////////////////////////////////////////////////////////////////

#define T_RESULT MYSQL_RES

class Result 
{
	
///// Member methods /////
	
public: // Constructor & destructor

	Result(T_RESULT*);
	~Result();

public: // Public methods

	// iteration methods
	bool next();

	// get specific field
	char*  getField(uint index); 
	char   getChar(uint index)   { return (getField(index))[0]; }
	int    getInt(uint index)    { return atoi(getField(index)); }
	uint   getUInt(uint index)   { return (uint)atoi(getField(index)); }
	BYTE   getBYTE(uint index)   { return (BYTE)atoi(getField(index)); }
	WORD   getWORD(uint index)   { return (WORD)atoi(getField(index)); }
	DWORD  getDWORD(uint index)  { return (DWORD)atoi(getField(index)); }
	string getString(uint index) 
	{ 
		if ( getField(index) == NULL )
			return "";
		return string(getField(index)); 
	}

	// get count
	uint getRowCount() const { return m_RowCount; }
	uint getFieldCount() const { return m_FieldCount; }


///// Member data /////
	
private:

	T_RESULT*  m_pResult;    // 결과값을 나타내는 MYSQL structure
	MYSQL_ROW  m_pRow;       // 현재 처리하고 있는 row
	uint       m_RowCount;   // 쿼리 결과로 얻어낸 row의 숫자
	uint       m_FieldCount;

};


//////////////////////////////////////////////////////////////////////
//
// class PropertyBuffer
//
//////////////////////////////////////////////////////////////////////

class PropertyBuffer 
{
	
public :
	
	static const char  Comment;
	static const char  Separator;
	static const char  EOL;
	static const char* WhiteSpaces;
	static const char* SpaceTab;
	
public :
	
	// constructor
	PropertyBuffer(const string & buffer);
	
	// destructor
	~PropertyBuffer();
	

public :
	
	// get/set property
	string getProperty (string key);
	int getPropertyInt (string key);

private :
	
	uint   m_Index;
	string m_Buffer;
	
};


#endif // __DB_H__
