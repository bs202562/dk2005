#include <memory>
#include <thread>
#include <stdio.h>
#include <chrono>

#include "DB.h"
#include "Properties.h"
#include "Timeval.h"

#include "DBExecuteManager.h"

DBExecuteManager g_GameDBExecuteManager;

DBExecuteUnit::DBExecuteUnit(int iIndex)
{
	m_QueryQueueMutex.setName("DBExecuteUnit.QueryQueue");
	m_iIndex = iIndex;
	
	m_bRunning = false;
	m_pConnection = NULL;
	
	m_iReferCount = 0;
	
	m_iRequestQueryCount = 0;
	m_iExecuteQueryCount = 0;
}

DBExecuteUnit::~DBExecuteUnit() throw()
{
}

void DBExecuteUnit::SetConnection(Connection *pConnection)
{
	m_pConnection = pConnection;	
}

void DBExecuteUnit::RequestExecQuery(const string& strQuery)
{
	try
	{
		__ENTER_CRITICAL_SECTION(m_QueryQueueMutex)
		
		m_QueryQueue.push_back(strQuery);
		
		m_QueryQueueCond.notify_one();
		
		__LEAVE_CRITICAL_SECTION(m_QueryQueueMutex)
	}
	catch(Throwable& t)
	{
		cout << t.toString() << endl;
	}
	
}

void DBExecuteUnit::ProcessExecQuery()
{
	char logName[32];
	sprintf(logName, "DBExecute.%d.log", GetIndex());

	bool checkIdleConnection = true;
	for (;;)
	{
		string query;
		{
			std::lock_guard<std::mutex> lock(*m_QueryQueueMutex.getMutex());
			if (!m_QueryQueue.empty())
			{
				query = m_QueryQueue.front();
				m_QueryQueue.pop_front();
			}
		}

		if (query.empty())
		{
			if (checkIdleConnection)
				g_pDatabaseManager->executeDummyQuery(m_pConnection);
			return;
		}
		checkIdleConnection = false;

		try
		{
			std::unique_ptr<Statement> statement(m_pConnection->createStatement());
			statement->executeQuery(query);
			filelog(logName, "Index=%d Query=%s", m_iIndex, query.c_str());
		}
		catch (const SQLDatabaseUnavailable& error)
		{
			if (!error.mayHaveExecuted())
			{
				{
					std::lock_guard<std::mutex> lock(*m_QueryQueueMutex.getMutex());
					m_QueryQueue.push_front(query);
				}
				std::this_thread::sleep_for(std::chrono::seconds(1));
				return;
			}
			filelog(logName, "Database write outcome unknown, skipped replay: %s", error.toString().c_str());
		}
		catch (const Throwable& error)
		{
			filelog(logName, "Database statement failed: %s", error.toString().c_str());
		}
	}
}

int DBExecuteUnit::GetQueueCount()
{
	int iQueueCount;
	
	__ENTER_CRITICAL_SECTION(m_QueryQueueMutex)
	iQueueCount = (int)m_QueryQueue.size();
	__LEAVE_CRITICAL_SECTION(m_QueryQueueMutex)
	
	return iQueueCount;
}

void DBExecuteUnit::run ()
{
	__BEGIN_TRY

	m_bRunning = true;
	
	while( m_bRunning )
	{
		const auto timeout = std::chrono::system_clock::now() + std::chrono::minutes(5);
		    
	    try
	    {
			std::unique_lock<std::mutex> lock(*m_QueryQueueMutex.getMutex());
			m_QueryQueueCond.wait_until(lock, timeout, [this] { return !m_bRunning || !m_QueryQueue.empty(); });
		}
	    catch (CondVarException & t)
	    {
	    	// timeout 발생
			throw t;
	    }
		catch (Throwable & t) 
		{
			cerr << t.toString() << endl;
			throw;
		}
		
		if (m_bRunning)
		{
			ProcessExecQuery();
		}
	}
	
	__END_CATCH
}

void DBExecuteUnit::stop () throw ( Error )
{
	try
	{
		__ENTER_CRITICAL_SECTION(m_QueryQueueMutex)
		m_bRunning = false;
		m_QueryQueueCond.notify_one();
		__LEAVE_CRITICAL_SECTION(m_QueryQueueMutex)
	}
	catch(Throwable& t)
	{
		cout << t.toString() << endl;
	}
}

DBExecuteManager::DBExecuteManager()
{
	m_DBExecuteUnitListMutex.setName("DBExecuteManager.DBExecuteUnitListMutex");
}

DBExecuteManager::~DBExecuteManager()
{
	Term();
}

void DBExecuteManager::Init(int iUnitCount)
{
	m_iUnitCount = iUnitCount;
	
	DBExecuteUnit *pDBExecuteUnit;
	Connection* pConnection;
	
	for(int i = 0; i < m_iUnitCount; ++i)
	{
		pDBExecuteUnit = new DBExecuteUnit(i);
		pConnection = new Connection(m_strHost, m_strDBName, m_strUser, m_strPassword, m_uiPort);
		
		pDBExecuteUnit->SetConnection(pConnection);
		
		m_DBExecuteUnitList.push_back(pDBExecuteUnit);
	}
	
	TDBExecuteUnitList::iterator iter;
	iter = m_DBExecuteUnitList.begin();
	for( ; iter != m_DBExecuteUnitList.end(); ++iter )
	{
		pDBExecuteUnit = (DBExecuteUnit *)(*iter);
		pDBExecuteUnit->start();
	}

}

void DBExecuteManager::Term()
{
	DBExecuteUnit *pDBExecuteUnit;
	
	TDBExecuteUnitList::iterator iter;
	iter = m_DBExecuteUnitList.begin();
	for( ; iter != m_DBExecuteUnitList.end(); ++iter )
	{
		pDBExecuteUnit = (DBExecuteUnit *)(*iter);
		
		pDBExecuteUnit->stop();
		
		try
		{
			Thread::join(pDBExecuteUnit);
		}
		catch (Throwable & t) 
		{
			cerr << t.toString() << endl;
		}
		
		// SAFE_DELETE() 호출시 에러가 발생한다. 
		// SAFE_DELETE(pDBExecuteUnit)
	}
	
	m_DBExecuteUnitList.clear();
}

void DBExecuteManager::SetDBConnectionInfo(string strHost, string strDBName, string strUser, string strPassword, uint uiPort)
{
	m_strHost = strHost;
	m_strDBName = strDBName;
	m_strUser = strUser;
	m_strPassword = strPassword;
	m_uiPort = uiPort;
}

void DBExecuteManager::RequestExecQuery(const TDBExecuteUnitKey DBExecuteUnitKey, const string& strQuery)
{
	int iIndex;
	
	TUnitAllocMap::iterator iter;
	
	__ENTER_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
	
	iter = m_UnitAllocMap.find(DBExecuteUnitKey);
	
	if ( iter != m_UnitAllocMap.end() )
	{
		iIndex = iter->second; 
	}
	else
	{
		iIndex = AllocateExecuteUnit_NOLOCKED(DBExecuteUnitKey);
	}
		
	if ( m_DBExecuteUnitList[iIndex] != NULL )
	{
		m_DBExecuteUnitList[iIndex]->RequestExecQuery(strQuery);
	}
	
	__LEAVE_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
}

TDBExecuteUnitKey DBExecuteManager::AllocateExecuteUnit_NOLOCKED(const TDBExecuteUnitKey DBExecuteUnitKey)
{
	unsigned int iIndex;
	TDBExecuteUnitKey iMinIndex = 0;
	
	int iMinReferCount = 0;
	
	DBExecuteUnit *pDBExecuteUnit;
	
	for(iIndex = 0 ; iIndex < m_DBExecuteUnitList.size() ; ++iIndex)
	{
		pDBExecuteUnit = m_DBExecuteUnitList[iIndex];
		if ( pDBExecuteUnit == NULL )
		{
			continue;
		}
		
		if ( iIndex == 0 )
		{
			iMinReferCount = pDBExecuteUnit->GetReferCount();
			iMinIndex = iIndex;
		}
		else
		{
			if ( iMinReferCount > pDBExecuteUnit->GetReferCount() )
			{
				iMinReferCount = pDBExecuteUnit->GetReferCount();
				iMinIndex = iIndex;
			}
		}
	}
	
	pDBExecuteUnit = m_DBExecuteUnitList[iMinIndex];
	pDBExecuteUnit->IncreaseReferCount();
	
	m_UnitAllocMap[DBExecuteUnitKey] = iMinIndex;

	{
		char strFileName[32];
		sprintf(strFileName, "DBExecute.%d.log", pDBExecuteUnit->GetIndex());
		filelog(strFileName, "Allocate ExecuteUnit Key=%d UnitIndex=%d ReferCount=%d", 
			DBExecuteUnitKey, iMinIndex, pDBExecuteUnit->GetReferCount() 
		);
	}
	
	return iMinIndex;
}

TDBExecuteUnitKey DBExecuteManager::AllocateExecuteUnit(const TDBExecuteUnitKey DBExecuteUnitKey)
{
	TDBExecuteUnitKey iMinIndex = 0;
	
	__ENTER_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
	
	iMinIndex = AllocateExecuteUnit_NOLOCKED(DBExecuteUnitKey);
	
	__LEAVE_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
	
	return iMinIndex;
	
}

void DBExecuteManager::DeallocateExecuteUnit(const TDBExecuteUnitKey DBExecuteUnitKey)
{
	__ENTER_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
	
	TUnitAllocMap::iterator iter;
	
	iter = m_UnitAllocMap.find(DBExecuteUnitKey);
	
	if ( iter != m_UnitAllocMap.end() )
	{
		DBExecuteUnit *pDBExecuteUnit;
		
		pDBExecuteUnit = m_DBExecuteUnitList[iter->second];
		if ( pDBExecuteUnit != NULL )
		{
			pDBExecuteUnit->DecreaseReferCount();
			
			char strFileName[32];
			sprintf(strFileName, "DBExecute.%d.log", pDBExecuteUnit->GetIndex());
			filelog(strFileName, "Deallocate ExecuteUnit Key=%d UnitIndex=%d ReferCount=%d", 
				DBExecuteUnitKey, iter->second , pDBExecuteUnit->GetReferCount() 
			);
		}
		else
		{
			filelog("DBExecute.log", "Deallocate ExecuteUnit Key=%d UnitIndex=%d ReferCount=%s", 
				DBExecuteUnitKey, iter->second , "<unknown>" 
			);
		}
		
		m_UnitAllocMap.erase(iter);
		
	}
	
	__LEAVE_CRITICAL_SECTION(m_DBExecuteUnitListMutex);
}
