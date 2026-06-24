//////////////////////////////////////////////////////////////////////////////////////
// TableDesc.h
//////////////////////////////////////////////////////////////////////////////////////

#ifndef __TABLEDESC_H__
#define __TABLEDESC_H__

#include "Types.h"

//////////////////////////////////////////////////////////////////////////////////////
// 상수들...
//////////////////////////////////////////////////////////////////////////////////////

#define FTYPE_INT    0 
#define FTYPE_STR    1
#define FTYPE_ERROR -1

#define TABLEDESC_MAX       100


//////////////////////////////////////////////////////////////////////////////////////
// class TableDesc
//////////////////////////////////////////////////////////////////////////////////////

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


#endif

