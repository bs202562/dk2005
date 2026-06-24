#include "PatchInfo.h"
#include "CTypeTable.h"
#include "UpdateUtility.h"
#include <fstream.h>
#include <string>

void	PatchInfo::SaveToFile(class ofstream& file)
{
	URL.SaveToFile(file);
	LocalFileName.SaveToFile(file);
	file.write((const char *)&FileSize, 4);
	file.write((const char *)&Version, 4);
};

void	PatchInfo::LoadFromFile(class ifstream& file)
{
	URL.LoadFromFile(file);
	LocalFileName.LoadFromFile(file);
	file.read((char *)&FileSize, 4);
	file.read((char *)&Version, 4);
};

bool	LoadPIMFile(const char* Filename, PatchInfoManager &pim)
{
	ifstream pimFile(Filename, ios::binary);
	if(!pimFile)
	{
		return false;
	}
	else
	{
		pim.LoadFromFile(pimFile);
		pimFile.close();
	}

	return true;
}

bool	SavePIMFile(const char* Filename, PatchInfoManager &pim)
{
	ofstream pimFile(Filename, ios::binary);
	if(!pimFile)
	{
		return false;
	}
	else
	{
		pim.SaveToFile(pimFile);
		pimFile.close();
	}

	return true;
}

// 위에서 하면 ifstream이 stl이랑 아닌거랑 섞여서 에러난다-ㅅ-
#include "Properties.h"

bool	MovePIMFile(PatchInfoManager &pim, int version)
{
	for(int patch = 0; patch < pim.GetSize(); patch++)
	{
		if(pim[patch].Version < version)
			continue;

		const char *pfilename = strrchr(pim[patch].LocalFileName.GetString(), '\\');
		if(pfilename == NULL)
			pfilename = pim[patch].LocalFileName.GetString();
		else
			pfilename++;

		std::string filename = g_pConfig->getProperty("TempDir");
		filename += "\\";
		filename += pfilename;
		
		if(UUFMoveFile(filename.c_str(), pim[patch].LocalFileName.GetString()) == false)
		{
			return false;
		}
	}
	return true;
}