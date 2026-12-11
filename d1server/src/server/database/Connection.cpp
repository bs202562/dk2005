//////////////////////////////////////////////////////////////////////

//

// File Name	: Connection.cpp

// Written by	: Gday29@ewestsoft.com

// Description	: 커넥션 클래스 구현

//

//////////////////////////////////////////////////////////////////////



// include files

#include "Connection.h"

#include "Statement.h"
#include "Utility.h"



//////////////////////////////////////////////////////////////////////

//

// constructor

//

// 데이터 베이스와 연결하고, 데이터베이스를 선택한다.

// 예외를 던지는 부분은 수정해야 한다.

//

//////////////////////////////////////////////////////////////////////



Connection::Connection ()

	throw ( Error )

: m_bConnected(false), m_Port(0), m_bBusy(false)

{

	__BEGIN_TRY



	m_Mutex.setName("Connection");



	// MYSQL 객체를 초기화한다.

	if ( mysql_init(&m_Mysql) == NULL ) {

		throw Error( mysql_error(&m_Mysql) );

	}



	m_bInitialized = true;

	__END_CATCH

}



//////////////////////////////////////////////////////////////////////

//

// *CAUTION*

//

// connect()를 호출할 때 port 를 명시하지 않을 경우, 디폴트값인 0 이 사용되며

// 이때 MYSQL의 디폴트 포트가 사용된다. 그렇지만, 보안을 위해서 MYSQL을 다른

// 포트에다가 띄워놔야 할 것이다. 따라서, 포트를 지정할 필요가 있다.

//

//////////////////////////////////////////////////////////////////////



Connection::Connection ( string host , string db , string user , string password , uint port )

	throw ( SQLConnectException , Error )

: Connection()
{
	// A delegating constructor also closes the handle when this connect fails.
	connect(host, db, user, password, port);
}



//////////////////////////////////////////////////////////////////////

//

//	destructor

//

//////////////////////////////////////////////////////////////////////



Connection::~Connection() 

	throw ( Error )

{

	__BEGIN_TRY

		

	// 연결되어 있을 경우, 연결을 끊는다.

	if (m_bInitialized)
		mysql_close(&m_Mysql);


	__END_CATCH

}



//////////////////////////////////////////////////////////////////////

//

// connect()	

//

// Connection 객체가 생성될 때, 어디에 연결할 지 알지 못할 경우

// 일단 default constructor 를 사용해서 객체를 생성한 다음, 

// 연결할 때 값을 받아서 내부 데이터멤버들을 초기화한 후 연결한다. 

//

// *CAUTION*

//

// connect()를 호출할 때 port 를 명시하지 않을 경우, 디폴트값인 0 이 사용되며

// 이때 MYSQL 의 디폴트 포트가 사용된다. 그렇지만, 보안을 위해서 MYSQL을 다른

// 포트에다가 띄워놔야 할 것이다.

//

// 디폴트 파라미터를 사용해야 하기 때문에, 포트 파라미터가 맨 뒤로 갔다.. *_*;

//

// ex> Connection conn;

//     conn.connect( "vampire.ewestsoft.com" , "bbs" , "bbsuser" , "bbspassword" );

//

//////////////////////////////////////////////////////////////////////



void Connection::connect ( string host , string db , string user , string password , uint port )

	throw ( SQLConnectException )

{

	__BEGIN_TRY



	m_Host = host;

	m_Port = port;

	m_Database = db;

	m_User = user;

	m_Password = password;



	connect();



	__END_CATCH

}

	

//////////////////////////////////////////////////////////////////////

//

// connect()	

//

// 생성자에서 직접  정보를 입력받을 경우, 바로 이 메쏘드를 호출해서

// 연결을 시도한다.

//

//////////////////////////////////////////////////////////////////////



void Connection::connect ()

	throw ( SQLConnectException )

{

	__BEGIN_TRY

		

	// 연결을 하려구 하는데 이미 연결이 되어있다면 에러다.

	if ( m_bConnected ) 

	{

		// 이럴 경우, 연결은 닫아 주고 예외를 던져야 할 것이다.

		close();



		throw SQLConnectException("Already Connected"); 

	}



	//--------------------------------------------------

	// 에러가 생기는지 체크해야 함...

	//--------------------------------------------------

	if (!m_bInitialized)
	{
		if (!mysql_init(&m_Mysql))
			throw SQLConnectException("Could not initialize a MySQL connection");
		m_bInitialized = true;
	}

	// Reconnect explicitly so the client library never replays a write.
	const my_bool reconnect = 0;
	const unsigned int connectTimeout = 2;
	const unsigned int readTimeout = 10;
	const unsigned int writeTimeout = 5;
	mysql_options(&m_Mysql, MYSQL_OPT_RECONNECT, &reconnect);
	mysql_options(&m_Mysql, MYSQL_OPT_CONNECT_TIMEOUT, &connectTimeout);
	mysql_options(&m_Mysql, MYSQL_OPT_READ_TIMEOUT, &readTimeout);
	mysql_options(&m_Mysql, MYSQL_OPT_WRITE_TIMEOUT, &writeTimeout);

	m_bConnected = mysql_real_connect(&m_Mysql, m_Host.c_str(), m_User.c_str(),
		m_Password.c_str(), m_Database.c_str(), m_Port, NULL, 0) != NULL;
	if (!m_bConnected)
	{
		const string message = mysql_error(&m_Mysql);
		mysql_close(&m_Mysql);
		m_bInitialized = false;
		throw SQLConnectException(message);
	}

	m_LastUse = Clock::now();
	m_LastConnectionError.clear();


	__END_CATCH

}



//////////////////////////////////////////////////////////////////////

//	

//	close()

//

//	연결을 끊는다.

//

//////////////////////////////////////////////////////////////////////



void Connection::close () 

	throw ( SQLConnectException , Error )

{

	__BEGIN_TRY

		

    if( ! m_bConnected ) 

	{

		throw SQLConnectException("Not Connected");

    }

	

	// void 이므로 무시.. - -;

	mysql_close(&m_Mysql);
	m_bInitialized = false;
	m_bConnected = false;


	__END_CATCH

}



//////////////////////////////////////////////////////////////////////

//	

//	createStatement

//

//	새로운 Statement 객체를 만들어 그 객체의 포인터를 리턴한다.

//

//////////////////////////////////////////////////////////////////////



Statement * Connection::createStatement ()

	throw ()

{

	__BEGIN_TRY

		

	// 새로운 Statement 객체를 만든다.

	Statement * pStatement = new Statement();

	

	// 만든 객체의 커넥션 값을 이 커넥션 객체로 하고..

	pStatement->setConnection(this);

	

	// 리턴한다.

	return pStatement;

	

	__END_CATCH

}


void Connection::loseConnection(const string& reason)
{
	m_LastConnectionError = reason;
	if (m_bInitialized)
		mysql_close(&m_Mysql);
	m_bInitialized = false;
	m_bConnected = false;
	m_ReconnectAfter = Clock::time_point();
	filelog("DBReconnect.log", "Lost MySQL connection to %s:%u/%s: %s",
		m_Host.c_str(), m_Port, m_Database.c_str(), reason.c_str());
}

void Connection::ensureConnected()
{
	const auto now = Clock::now();
	if (m_bConnected)
	{
		// Check idle sockets before sending a command. Busy connections are
		// already checked by their regular traffic.
		if (now - m_LastUse < std::chrono::seconds(15) || mysql_ping(&m_Mysql) == 0)
		{
			m_LastUse = Clock::now();
			return;
		}
		loseConnection(mysql_error(&m_Mysql));
	}

	if (now >= m_ReconnectAfter)
	{
		try
		{
			connect();
			filelog("DBReconnect.log", "Reconnected to MySQL %s:%u/%s",
				m_Host.c_str(), m_Port, m_Database.c_str());
			return;
		}
		catch (const SQLConnectException& error)
		{
			m_LastConnectionError = error.toString();
			m_ReconnectAfter = Clock::now() + std::chrono::seconds(2);
			filelog("DBReconnect.log", "MySQL reconnect failed for %s:%u/%s: %s",
				m_Host.c_str(), m_Port, m_Database.c_str(), m_LastConnectionError.c_str());
		}
	}
	throw SQLDatabaseUnavailable(m_LastConnectionError, false);
}
