#include "WorldIdMapper.h"


ThreadID WorldIdMapper::addWorldThreadId(WorldID_t newWorldId)
{
	unordered_map<WorldID_t, ThreadID>::iterator itr = m_worldIdMapper.find(newWorldId);

	if (itr == m_worldIdMapper.end())
	{
		// new thread
		std::thread tmpthread([&]() {return 1 + 1; });
		ThreadID tid = tmpthread.get_id();
		tmpthread.join();
		m_worldIdMapper[newWorldId] = tid;
	}

	return m_worldIdMapper[newWorldId];
}

ThreadID WorldIdMapper::getWorldThreadId(WorldID_t newWorldId) throw (Error)
{
	unordered_map<WorldID_t, ThreadID>::iterator itr = m_worldIdMapper.find(newWorldId);

	if (itr != m_worldIdMapper.end())
	{
		return itr->second;
	}

	return addWorldThreadId(newWorldId);
}
