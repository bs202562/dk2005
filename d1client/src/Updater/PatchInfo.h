#ifndef __PATCH_INFO_MANAGER__
#define __PATCH_INFO_MANAGER__

#include "MString.h"
#include "CTypeTable.h"
//template <class Type>
//class CTypeTable;

// Download URL
// 다운받을 상대경로
// 파일 Size
// 파일 Version

class ifstream;
class ofstream;

class PatchInfo
{
public:
	//-------------------------------------------------------
	// File I/O
	//-------------------------------------------------------
	void			SaveToFile(class ofstream& file);
	void			LoadFromFile(class ifstream& file);

	//-------------------------------------------------------
	// Variable
	//-------------------------------------------------------
	MString			URL;
	MString			LocalFileName;
	unsigned int	FileSize;
	int				Version;
};

class PatchInfoManager:public CTypeTable<PatchInfo>
{
};

extern bool	LoadPIMFile(const char* Filename, PatchInfoManager &pim);
extern bool	SavePIMFile(const char* Filename, PatchInfoManager &pim);

#endif