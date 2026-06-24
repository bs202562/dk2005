// MainFrm.cpp : implementation of the CMainFrame class
//

#pragma warning(disable:4786)

#include "stdafx.h"
#include <list>
#include <string>
#include "vfstream.h"
#include <fstream>

extern void		InitObject();
extern BOOL		InitClientConfig();
extern BOOL		InitAppendPatchInfo();
//extern BOOL		InitUserOption();
extern BOOL		InitInformation();
extern BOOL		InitHelpManager();
extern BOOL		InitHelpString();
extern BOOL		InitOustersPortal();
extern void		ReleaseObject();

extern bool		FileOpenBinary(const char* filename, ivfstream& file);

void CopyFiles();

void InitInfo()
{
	InitObject();

	BOOL bResult =  InitInformation();

	if (InitClientConfig() && bResult
	//	&& InitUserOption()		
		&& InitHelpManager()
		&& InitHelpString()
		&& InitOustersPortal()
//		&& InitAppendPatchInfo()	// 이제 이 패치 방식은 사용하지 않음. AutoPatchManager20 확인 바람
		)
	{
//		AfxMessageBox("Init OK");
		CopyFiles();		
	}
	else
	{
		printf("Init Failed!");
	}

	ReleaseObject();
}

void CopyFiles()
{
	const char* FILE_COPY_DIRECTORY = "FileCopyDirectory.inf";

	// 예전에 선택했던 디렉토리를 불러온다.
	char defaultDirectory[MAX_PATH];
	memset(defaultDirectory, 0, MAX_PATH);

	std::ifstream fileCopyDirectoryInput(FILE_COPY_DIRECTORY);
	if(fileCopyDirectoryInput.is_open())
	{
		fileCopyDirectoryInput.getline(defaultDirectory, MAX_PATH);
		fileCopyDirectoryInput.close();
	}

	// 디렉토리 선택 창을 띄운다.

	char *pszPathname = defaultDirectory;
	
	// 방금 선택한 디렉토리를 다시 저장
	std::ofstream fileCopyDirectoryOut(FILE_COPY_DIRECTORY);
	
	if(fileCopyDirectoryOut.is_open())
	{
		fileCopyDirectoryOut << pszPathname;
		fileCopyDirectoryOut.close();
	}


//	SetCurrentDirectory(pszPathname);

	std::list<std::string> CopyList;
	
	std::string filename;

	filename = "Data\\Info\\Skill.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\levelname.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\horn.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\effectstatus.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Action.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\NPC.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\CreatureSpriteManager.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\CreatureSprite.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Gps.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Creature.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Zone.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\String.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Sound.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\RankBonus.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Music.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\Item.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\EffectSpriteType.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\ActionEffectSpriteType.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\SHelpString.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\SHelp.inf";
	CopyList.push_back( filename );
	filename = "Data\\Info\\ClientConfig.inf";
	CopyList.push_back( filename );

//	filename = "Data\\Info\\Chat.inf";
//	CopyList.push_back( filename );
//	filename = "Data\\Info\\chat2.inf";
//	CopyList.push_back( filename );

//	filename = "Data\\Info\\AppendPatch.inf";
//	CopyList.push_back( filename );

// 	filename = "Data\\Image\\Effect.efpk";
// 	CopyList.push_back( filename );
// 	filename = "Data\\Image\\EffectScreen.efpk";
// 	CopyList.push_back( filename );
	

	std::list<std::string>::const_iterator Itr = CopyList.begin();
	std::list<std::string>::const_iterator endItr = CopyList.end();
	
	while( Itr != endItr )
	{
		std::string SourceFiles = *Itr;
		std::string TargetPath = pszPathname;
		//std::string TargetPath = "C:\\Program Files\\DarkEdenTest\\";
		
		TargetPath += "\\";
		TargetPath += *Itr;

		CopyFile( SourceFiles.c_str(), TargetPath.c_str(), FALSE );
		Itr++;
	}
}

int PASCAL
WinMain(HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPSTR lpCmdLine,
	int nCmdShow)
{
	InitInfo();

	return 0;
}