//////////////////////////////////////////////////////////////////////////////
// Filename    : DB.h
// Written by  : excel96
// Description : MYSQL DB 액세스를 위한 클래스 및 함수들
//////////////////////////////////////////////////////////////////////////////

#include "DB.h"
#include <stdio.h>
#include <stdarg.h>
#include <assert.h>
#include <fstream>

//////////////////////////////////////////////////////////////////////////////
//
// 전역개체의 초기화
//
//////////////////////////////////////////////////////////////////////////////

Connection* g_pConnection = NULL;


//////////////////////////////////////////////////////////////////////////////
//
// class Connection
// 
//////////////////////////////////////////////////////////////////////////////

Connection::Connection ()
{
	m_bConnected = false;
	
	// MYSQL 객체를 초기화한다.
	if ( mysql_init(&m_Mysql) == NULL ) 
	{
		cout << mysql_error(&m_Mysql);
		return;
	}
}

Connection::Connection (string host, string db, string user, 
												string password, uint port)
{
	m_bConnected = false;
 	m_Host       = host;
	m_Port       = port;
	m_Database   = db;
	m_User       = user;
	m_Password   = password;

	// MYSQL 객체를 초기화한다.
	if ( mysql_init(&m_Mysql) == NULL )
	{
		cout << mysql_error(&m_Mysql);
		return;
	}

	// 바로 연결을 시도한다.
	connect(m_Host, m_Database, m_User, m_Password, m_Port);
}

Connection::~Connection() 
{
	if ( m_bConnected ) 
	{
		close();
	}
}

void Connection::connect(string host, string db, string user, string password, uint port)
{
	m_Host     = host;
	m_Port     = port;
	m_Database = db;
	m_User     = user;
	m_Password = password;

	connect();
}
	
void Connection::connect ()
{
	// 연결을 하려구 하는데 이미 연결이 되어있다면 에러다.
	if ( m_bConnected ) 
	{
		// 이럴 경우, 연결은 닫아 주고 예외를 던져야 할 것이다.
		close();
		cout << "Already Connected"; 
		return;
	}

	// 에러가 생기는지 체크해야 함...
	m_bConnected = (mysql_real_connect(&m_Mysql, m_Host.c_str(), 
									m_User.c_str(), m_Password.c_str(), m_Database.c_str(), 
									m_Port , 0, 0 ) != NULL);
	
	// 연결상태가 아니라면 에러다.
	if(!m_bConnected) 
	{
		cout << mysql_error(&m_Mysql);
		return;
	}
}

void Connection::close () 
{
	if(!m_bConnected)
	{
		cout << "Not Connected" << endl;
		return;
	}
	mysql_close(&m_Mysql);
	m_bConnected = false;
}

Statement* Connection::createStatement ()
{
	// 새로운 Statement 객체를 만든다.
	Statement* pStatement = new Statement();
	
	// 만든 객체의 커넥션 값을 이 커넥션 객체로 하고..
	pStatement->setConnection(this);
	
	// 리턴한다.
	return pStatement;
}

//////////////////////////////////////////////////////////////////////////////
// 
// class Statement
//
//////////////////////////////////////////////////////////////////////////////

Statement::Statement() 
{
	m_pConnection   = NULL;
	m_pResult       = NULL;
	m_nAffectedRows = 0;
}

Statement::Statement ( char * fmt , ... ) 
{
	// variable argument list
	va_list valist;
	
	va_start( valist , fmt );
	
	char buffer[2048];
	
	int nchars = vsnprintf( buffer, 2048, fmt, valist );

	// 만약 버퍼 크기가 부족하게 되면, 에러를 던져서 수동으로 값을 증가시켜야 한다.
	if ( nchars == -1 || nchars > 2048 )
	{
		cout << "more buffer size needed for SQL statement buffer...";
		return;
	}
	
	va_end(valist);
	
	// string 이므로 대입해도 안전하다. 
	// 만약 char * 였다면, local variable을 포인팅하는 것은 위험하다.
	m_Statement = buffer;
}

Statement::~Statement() 
{
	if (m_pResult != NULL)
	{
		delete m_pResult;
		m_pResult = NULL;
	}
}

Result* Statement::executeQuery()
{
	assert( m_pConnection != NULL );

	// 어플리케이션에서 Result 를 삭제하지 않은 경우,
	if ( m_pResult != NULL ) 
	{
		delete m_pResult;
		m_pResult = NULL;
	}

	if (mysql_real_query(m_pConnection->getMYSQL(), m_Statement.c_str(), m_Statement.size()) != 0)
	{
		cout << getError() << endl;
		return NULL;
	}
	
	MYSQL_RES* pResult = mysql_store_result( m_pConnection->getMYSQL() );
	
	// 쿼리 결과값이 NULL일 경우는 update문이거나 에러이다.
	if ( pResult )
	{
		m_pResult = new Result( pResult );
	}
	else 
	{
		//if ( mysql_num_fields( m_pConnection->getMYSQL() ) != 0 )
		if ( mysql_field_count ( m_pConnection->getMYSQL() ) != 0 )
		{
			ofstream file("Error.txt", ios::out | ios::app);
			file << getError() << endl;
			return NULL;
		}
		else
		{
			m_nAffectedRows = mysql_affected_rows( m_pConnection->getMYSQL() );
		}
	}

	return m_pResult;
}

Result* Statement::executeQuery ( string sqlStatement )
{
	m_Statement = sqlStatement;
	return executeQuery();
}	
	
Result* Statement::executeQuery(char* fmt, ... ) 
{
	// SQL Statement 를 만들어낸다.
	va_list valist;

	va_start(valist, fmt);

	char buffer[2048+1];

	int nchars = vsnprintf( buffer, 2048, fmt, valist );

	// 만약 버퍼 크기가 부족하게 되면, 예외를 던져서 값을 증가시켜야 한다.
	if ( nchars == -1 || nchars > 2048 )
	{
		cout << "more buffer size needed for SQL statement buffer...";
		return NULL;
	}

	va_end(valist);

	m_Statement = buffer;

	return executeQuery();
}	
	
void Statement::setStatement (char* fmt, ... ) 
{
	// variable argument list
	va_list valist;
	
	va_start( valist, fmt );
	
	// buffer size = 1kb..Too big??
	char buffer[2048+1];
	
	int nchars = vsnprintf( buffer, 2048 , fmt, valist );
	
	// 만약 버퍼 크기가 부족하게 되면, 예외를 던져서 값을 증가시켜야 한다.
	if ( nchars == -1 || nchars > 2048 )
	{
		cout << "more buffer size needed for SQL statement buffer...";
		return;
	}

	va_end(valist);
	
	m_Statement = buffer;
}

//////////////////////////////////////////////////////////////////////////////
// 
// class Result
//
//////////////////////////////////////////////////////////////////////////////

Result::Result ( T_RESULT * pResult ) 
{
	m_pResult = pResult;
	m_pRow    = NULL;

	assert( m_pResult != NULL );

	// #rows 값을 지정한다.
	m_RowCount = mysql_num_rows( m_pResult );
	m_FieldCount = mysql_num_fields(m_pResult);
}

Result::~Result () 
{
	if ( m_pResult != NULL ) 
	{
		mysql_free_result( m_pResult );
		m_pResult = NULL;
	}
}

bool Result::next () 
{
	assert( m_pResult != NULL );
	return ( m_pRow = mysql_fetch_row(m_pResult) ) != NULL;
}

char * Result::getField ( uint index ) 
{
	if ( m_pRow == NULL )
	{
		cout << "please call Result::next()" << endl;
		return NULL;
	}

	if ( index == 0 || index > m_FieldCount )
	{
		cout << "Out of Bound!" << endl;
		return NULL;
	}
	
	return m_pRow[index-1];
}

//////////////////////////////////////////////////////////////////////////////
//
// class TableDesc
//
//////////////////////////////////////////////////////////////////////////////

TableDesc::TableDesc(string name)
{
	m_nPrimaryKey = 0;

	Statement* pStmt   = g_pConnection->createStatement();
	Result*    pResult = pStmt->executeQuery("desc %s", name.c_str());

	int fieldCount = 0;

	while (pResult->next())
	{
		string srcName    = pResult->getString(1); // field
		string srcType    = pResult->getString(2); // type
		string srcNull    = pResult->getString(3); // null
		string srcKey     = pResult->getString(4); // key
		string srcDefault = pResult->getString(5); // default
		string srcExtra   = pResult->getString(6); // extra

		int    fieldType       = FTYPE_ERROR;
		string detailFieldType = srcType;
		bool   allowNull       = false;
		bool   bPrimaryKey     = false;

		// 필드 타입 파싱
		if (strstr(srcType.c_str(), "int") != NULL) fieldType = FTYPE_INT;
		else                                        fieldType = FTYPE_STR;	

		// 프라이머리 키 파싱
		if (strstr(srcKey.c_str(), "PRI") != NULL) bPrimaryKey = true;
		else                                       bPrimaryKey = false;

		// 널 여부 파싱
		if (srcNull != "YES") 
		{
			detailFieldType += " NOT NULL";
			allowNull = false;
		}
		else allowNull = true;

		// 디폴트 값 파싱
		if (srcDefault.size() > 0 && srcDefault != "0")
		{
			if (fieldType == FTYPE_INT) detailFieldType += " default " + srcDefault;
			else                        detailFieldType += " default '" + srcDefault + "'";
		}

		// 엑스트라 파라미터 파싱
		if (srcExtra.size() > 1)
		{
			detailFieldType += " " + srcExtra;
		}

		// 파싱한 값 할당
		m_pFieldName[fieldCount]       = srcName;
		m_pFieldType[fieldCount]       = fieldType;
		m_pDetailFieldType[fieldCount] = detailFieldType;
		m_pAllowNull[fieldCount]       = allowNull;

		// 프라이머리 키라면...인덱스 복사
		if (bPrimaryKey) m_nPrimaryKey = fieldCount;

		// 카운트 증가
		fieldCount++;
	}

	m_TableName   = name;
	m_nFieldCount = fieldCount;

	if (pStmt) delete pStmt;
}

string TableDesc::getPrimaryKey(void) const
{
	if (m_nPrimaryKey == -1)
	{
		cerr << "TableDesc::getPrimaryKey() : 프라이머리 키 인덱스가 아직 정해지지 않았습니다." << endl;
		return "";
	}
	return m_pFieldName[m_nPrimaryKey];
}

string TableDesc::getFieldName(int index)
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldName() : 필드 숫자가 너무 큽니다." << endl;
		return "";
	}
	return m_pFieldName[index];
}

int TableDesc::getFieldType(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return FTYPE_ERROR;
	}
	return m_pFieldType[index];
}

string TableDesc::getDetailFieldType(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return "";
	}
	return m_pDetailFieldType[index];
}

bool TableDesc::getNull(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return false;
	}
	return m_pAllowNull[index];
}

int TableDesc::getFieldNameMaxLength(void)
{
	int maxLength = 0;

	for (int i=0; i<m_nFieldCount; i++)
		if (m_pFieldName[i].size() > (uint)maxLength)
			maxLength = m_pFieldName[i].size();

	return maxLength;
}
