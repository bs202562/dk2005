//////////////////////////////////////////////////////////////////////////////
// Filename    : OptionInfo.h
// Written by  : excel96
// Description : 
//////////////////////////////////////////////////////////////////////////////

#ifndef __OPTIONINFO_H__
#define __OPTIONINFO_H__

#include "Types.h"
#include <hash_map>

//////////////////////////////////////////////////////////////////////////////
// class OptionInfo
//////////////////////////////////////////////////////////////////////////////
class OptionInfo
{
public:
	OptionInfo();

public:
	int getType(void) const { return m_Type; }
	void setType(int type) { m_Type = type; }

	string getName(void) const { return m_Name; }
	void setName(const string& name) { m_Name = name; }

protected:
	int    m_Type;
	string m_Name;
};

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
class OptionInfoManager
{
public:
	OptionInfoManager();
	~OptionInfoManager();

public:
	void load(void);

	OptionInfo* getOptionInfo(int type) const;
	OptionInfo* getOptionInfo(const string& name) const;
	void addOptionInfo(OptionInfo* pOptionInfo);

protected:
	hash_map<int, OptionInfo*> m_TypeMap;
	hash_map<string, OptionInfo*> m_NameMap;
};

extern OptionInfoManager g_OptionInfoManager;

#endif
