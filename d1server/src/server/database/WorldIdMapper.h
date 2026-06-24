#ifndef __WorldIdMapper__
#define __WorldIdMapper__

#include "Types.h"
#include "Exception.h"

class WorldIdMapper {
public:
	ThreadID addWorldThreadId(WorldID_t newWorldId);

	ThreadID getWorldThreadId(WorldID_t newWorldId) throw (Error);

private:
	unordered_map<WorldID_t, ThreadID> m_worldIdMapper;
};

#endif