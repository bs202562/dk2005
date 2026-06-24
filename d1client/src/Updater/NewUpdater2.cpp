// NewUpdater2.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "NewUpdater2.h"

#include "NewUpdater2Dlg.h"
#include "NewUpdater3Dlg.h"
#include <string>
#include "IO.H"
#include "Updater.h"
#include "Packet\\Properties.h"

extern HANDLE				g_hMutex;

//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif

/////////////////////////////////////////////////////////////////////////////
// CNewUpdater2App

BEGIN_MESSAGE_MAP(CNewUpdater2App, CWinApp)
	//{{AFX_MSG_MAP(CNewUpdater2App)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewUpdater2App construction

CNewUpdater2App::CNewUpdater2App()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CNewUpdater2App object

CNewUpdater2App theApp;

extern bool	g_bWebLoginMode;
extern std::string	g_FutecString;
extern BYTE	g_Dimention;
extern bool g_bNetmarble;
extern char		g_CWD[_MAX_PATH];	
/////////////////////////////////////////////////////////////////////////////
// CNewUpdater2App initialization
bool
CNewUpdater2App::ParsingRealServer(const char* pCommandLine)
{
	if( pCommandLine == NULL )
		return false;
	
//	AfxMessageBox(pCommandLine);
	char szTemp[1024];
//	if(strlen(pCommandLine) < 9)
//		return false;

	const char *pString = strchr(pCommandLine, ' ');
//	AfxMessageBox(pString);
	if(pString == NULL)
	{
		strcpy(szTemp, pCommandLine);
	}
	else
		strcpy(szTemp, pString+1);

	g_FutecString = szTemp;

	int argcnt = 0;
	char* token = NULL;
	char arg2[4][32];
	argcnt = 0;

	token = strtok(szTemp, "|");
	if(NULL == token)
		return false;
	while(token && argcnt < 4)
	{
		strcpy(arg2[argcnt], token);
		argcnt++;
		token = strtok(NULL, "|");
	}
	// mode|world|ID|key
	g_bWebLoginMode = atoi(arg2[0])?1:0;
	g_Dimention = atoi(arg2[1]);
	
	return true;
} 
BOOL CNewUpdater2App::InitInstance()
{
	//----------------------------------------------------------
	// 하나의 application만 실행시킨다.
	//----------------------------------------------------------
	// 값 대충 넣기.. --;
	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = FALSE;

	g_hMutex = CreateMutex(&sa, FALSE, "<<<Updater>>>");   

	if (GetLastError()==ERROR_ALREADY_EXISTS)
	{
		#ifdef OUTPUT_DEBUG
			if (g_pDebugMessage!=NULL)
			{
				DEBUG_ADD("Updater is Already Running..."); 
				DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
				delete g_pDebugMessage;	
				g_pDebugMessage = NULL;
			}
		#endif

		ReleaseMutex( g_hMutex );
		
		return FALSE;

//		#ifndef _DEBUG
//			return FALSE;
//			return -1;
//		#endif
	}
 


	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	GetModuleFileName(NULL, g_CWD, _MAX_PATH);
	char *tempCut = strrchr(g_CWD, '\\');
	if(tempCut == NULL)
		return FALSE;

	*tempCut = '\0';

	SetCurrentDirectory(g_CWD);
	if(!_access(FILE_INFO_NETMARBLE, 0))
	{
		Properties NetmarbleConfig;
		
		NetmarbleConfig.load(FILE_INFO_NETMARBLE);			
		g_bNetmarble = NetmarbleConfig.getPropertyInt("Netmarble") != 0;
	}

	if(__argc > 1)
	{
		char szBuf1[256];
		char szBuf2[256];
		strcpy(szBuf1, __targv[1]);
		if(__targv[2])
		{
			//AfxMessageBox("__targv[2]가 있다");
			strcpy(szBuf2, __targv[2]);
			if(strlen(szBuf2)>0)
			{
				strcat(szBuf1, " ");
				strcat(szBuf1,szBuf2);
			}
		}
		
		//MessageBox( NULL, ::GetCommandLine(), "NewUpdate", 0 );
		
		ParsingRealServer( szBuf1);
	}
	if(false == g_bWebLoginMode && g_bNetmarble == false)
	{
		CNewUpdater2Dlg dlg;
		m_pMainWnd = &dlg;
		int nResponse = dlg.DoModal();
		if (nResponse == IDOK)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with OK
		}
		else if (nResponse == IDCANCEL)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with Cancel
		}
	}
	else
	{
		CNewUpdater3Dlg dlg;
		m_pMainWnd = &dlg;
		int nResponse = dlg.DoModal();
		if (nResponse == IDOK)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with OK
		}
		else if (nResponse == IDCANCEL)
		{
			// TODO: Place code here to handle when the dialog is
			//  dismissed with Cancel
		}
	}

	ReleaseMutex( g_hMutex );

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}
