//////////////////////////////////////////////////////////////////////////////////////
// TableDesc.cpp
//////////////////////////////////////////////////////////////////////////////////////

#include <fstream.h>
#include <string.h>
#include "DB.h"
#include "TableDesc.h"

//////////////////////////////////////////////////////////////////////////////////////
TableDesc::TableDesc(string name)
{
	m_nPrimaryKey = 0;

	//Connection* pConn = new Connection("slayer.darkeden.com", "DARKEDEN", "elcastle", "elca005");
	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	Result* pResult = pStmt->executeQuery("desc %s", name.c_str());

	int fieldCount = 0;

	while (pResult->next())
	{
		string srcName    = pResult->getString(1); // field
		string srcType    = pResult->getString(2); // type
		int    srcNull    = pResult->getInt(3);    // null
		string srcKey     = pResult->getString(4); // key
		string srcDefault = pResult->getString(5); // default
		string srcExtra   = pResult->getString(6); // extra

		int    fieldType       = FTYPE_ERROR;
		string detailFieldType = srcType;
		bool   allowNull       = false;
		bool   bPrimaryKey     = false;

		// 필드 타입 파싱
		//if (srcType.find("int") < srcType.size()) fieldType = FTYPE_INT;
		//else                                      fieldType = FTYPE_STR;
		if (strstr(srcType.c_str(), "int") != NULL) fieldType = FTYPE_INT;
		else                                        fieldType = FTYPE_STR;	

		// 프라이머리 키 파싱
		//if (srcKey == "PRI") bPrimaryKey = true;
		//else                 bPrimaryKey = false;
		if (strstr(srcKey.c_str(), "PRI") != NULL) bPrimaryKey = true;
		else                                       bPrimaryKey = false;

		// 널 여부 파싱
		if (srcNull == 0) 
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

	if (pConn) delete pConn;
	if (pStmt) delete pStmt;
}

//////////////////////////////////////////////////////////////////////////////////////
string TableDesc::getPrimaryKey(void) const
{
	if (m_nPrimaryKey == -1)
	{
		cerr << "TableDesc::getPrimaryKey() : 프라이머리 키 인덱스가 아직 정해지지 않았습니다." << endl;
		return "";
	}
	return m_pFieldName[m_nPrimaryKey];
}

//////////////////////////////////////////////////////////////////////////////////////
string TableDesc::getFieldName(int index)
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldName() : 필드 숫자가 너무 큽니다." << endl;
		return "";
	}
	return m_pFieldName[index];
}

//////////////////////////////////////////////////////////////////////////////////////
int TableDesc::getFieldType(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return FTYPE_ERROR;
	}
	return m_pFieldType[index];
}

//////////////////////////////////////////////////////////////////////////////////////
string TableDesc::getDetailFieldType(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return "";
	}
	return m_pDetailFieldType[index];
}

//////////////////////////////////////////////////////////////////////////////////////
bool TableDesc::getNull(int index) const
{
	if (index > m_nFieldCount || index > TABLEDESC_MAX)
	{
		cerr << "TableDesc::getFieldType() : 필드 숫자가 너무 큽니다." << endl;
		return false;
	}
	return m_pAllowNull[index];
}

//////////////////////////////////////////////////////////////////////////////////////
int TableDesc::getFieldNameMaxLength(void)
{
	int maxLength = 0;

	for (int i=0; i<m_nFieldCount; i++)
		if (m_pFieldName[i].size() > (uint)maxLength)
			maxLength = m_pFieldName[i].size();

	return maxLength;
}
