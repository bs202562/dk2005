//////////////////////////////////////////////////////////////////////////////
// Filename    : DB.h
// Written by  : excel96
// Description : MYSQL DB 액세스를 위한 클래스 및 함수들
//////////////////////////////////////////////////////////////////////////////

#ifndef __DB_H__
#define __DB_H__

#include <mysql/mysql.h>
#include "Types.h"

//////////////////////////////////////////////////////////////////////////////
// forward declaration
//////////////////////////////////////////////////////////////////////////////

class Connection;
class Statement;
class Result;

//////////////////////////////////////////////////////////////////////////////
//
// class Connection
//
// MYSQL 객체를 캡슐화한 클래스
//
//////////////////////////////////////////////////////////////////////////////

class Connection 
{

///// Member methods /////

public: // Constructor & destructor

	Connection();
	Connection(string host, string db, string user, string password, uint port);
	~Connection();

public: // Public methods

	// connect & close
	void connect();
	void connect(string host, string db, string user, string password, uint port);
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
	MYSQL   m_Mysql;       // MYSQL 객체
	bool    m_bConnected;  // 현재 연결상태인가?
	string  m_Host;        // 호스트의 주소
	uint    m_Port;        // 호스트의 포트
	string  m_Database;    // 호스트의 데이터베이스
	string  m_User;        // 사용자 이름
	string  m_Password;    // 사용자 패스워드
	string  m_Name;        // 연결의 이름

};

// 전역 개체
extern Connection* g_pConnection;


//////////////////////////////////////////////////////////////////////////////
//
// class Statement
//
//////////////////////////////////////////////////////////////////////////////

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


//////////////////////////////////////////////////////////////////////////////
//
// class Result;
//
//////////////////////////////////////////////////////////////////////////////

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

//////////////////////////////////////////////////////////////////////////////
//
// 상수들...
//
//////////////////////////////////////////////////////////////////////////////

#define FTYPE_INT       0 
#define FTYPE_STR       1
#define FTYPE_ERROR    -1

#define TABLEDESC_MAX 100

//////////////////////////////////////////////////////////////////////////////
//
// class TableDesc
//
//////////////////////////////////////////////////////////////////////////////

class TableDesc
{
public:
	TableDesc(string tableName);

public:
	string getTableName(void) { return m_TableName;}
	int    getFieldCount(void) { return m_nFieldCount;}
	string getPrimaryKey(void) const;
	int    getPrimaryKeyIndex(void) const { return m_nPrimaryKey;}
	string getFieldName(int index);
	int    getFieldType(int index) const;
	string getDetailFieldType(int index) const;
	bool   getNull(int index) const;
	int    getFieldNameMaxLength(void);

protected:
	string m_TableName;                       // 테이블 이름
	int    m_nFieldCount;                     // 테이블 컬럼 갯수
	int    m_nPrimaryKey;                     // 프라이머리 키
	string m_pFieldName[TABLEDESC_MAX];       // 컬럼 이름들
	int    m_pFieldType[TABLEDESC_MAX];       // 컬럼 타입들
	string m_pDetailFieldType[TABLEDESC_MAX]; // 컬럼 타입들 (자세한 것)
	bool   m_pAllowNull[TABLEDESC_MAX];
	
};

#endif // __DB_H__
