 // NewUpdater2Dlg.cpp : implementation file
//

#pragma warning(disable:4786)

#include "stdafx.h"
#include "NewUpdater2.h"
#include "NewUpdater3Dlg.h"

#include <io.h>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <winsock.h>
#include <process.h>
#include <MMSystem.h>
#include <direct.h>
#include <string>

#include "ProgressST.h"
#include "CMessageArray.h"
#include "UpdateClientPlayer.h"
#include "Properties.h"
#include "CUBeginUpdate.h"
#include "CUEndUpdate.h"
#include "Update.h"
#include "UpdateManager.h"
#include "UpdateUtility.h"
#include "Updater.h"

#ifdef __TEST_CODE__
	#include "UCUpdateList.h"
#endif 
//#include "DebugInfo.h"


// WebServer를 통해서 다운을 받는다.
extern HRESULT InitFail(LPCTSTR szError,...);
extern bool	MessageLoop();
extern std::string GetSeperator(int num);
extern void SendBeginUpdate();
extern LONG	InitSocketThreadProc(LPVOID lpParameter);

extern BOOL		g_bHttpPatch;
extern CProgressST	g_Progress;
extern CProgressST	g_ProgressTotal;
extern CString		g_StatusString, g_VersionString;
extern BOOL		g_bWinNT;
extern char		g_CWD[_MAX_PATH];	
extern HANDLE		g_hSocketCheck;
extern bool		g_bNoFreeDisk;
extern std::string	g_FutecString;						//char g_FutecString[128] = {0, };
extern BYTE		g_Key[10];
extern RECT		g_statusRect;
RECT		g_TotaldownRect = {250, 166, 390, 178};

// [Futec수정]

//#define HTTP_PATCH_VERSION_PLUS				1000
//-----------------------------------------------------------------------------
// 긴급 updater.exe 패치를 위한 버전 수정..
// 2000이하이면 updater.exe를 무조건 받는다.
//-----------------------------------------------------------------------------
//#define HTTP_PATCH_VERSION_PLUS				2000

// 상용화 하면서 새버전으로 나가기 위해서!!
#define HTTP_PATCH_VERSION_PLUS				3000


#ifdef	OUTPUT_DEBUG
	CMessageArray*		g_pDebugMessage = NULL;
#endif
 
//-----------------------------------------------------------------------------
// Global
//-----------------------------------------------------------------------------
extern HWND				g_hWnd;
extern UpdateClientPlayer* g_pSocket;

extern bool				g_bActiveApp;
extern bool				g_bActiveUpdate;
extern DWORD				g_CurrentTime;

extern CMessageArray		g_Message;

extern HANDLE				g_hMutex;

extern bool				g_bHasUpdate;
extern bool				g_bUpdateOK;

//void				Release();

extern DWORD				g_UpdateStartTime;

//bool				g_bFake = false;
extern bool				g_bPatcher;

extern bool				g_bWSAStart;

extern HANDLE g_hMessageThread;

extern HANDLE g_hConnectThread;
extern HANDLE g_hConnectCheck;

extern bool CheckDarkEdenFile();
extern bool	MovePIMFile(class PatchInfoManager &pim, int version);
extern class PatchInfoManager g_pim;

extern int g_version;
int g_guildversion = -1;


//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif
/**********************************************************
		Mode Setting by 2004, 7, 29 sobeit added
**********************************************************/
extern bool 	g_bNetmarble;
extern bool 	g_bTestServer;

extern bool	g_bWebLoginMode;
extern bool	g_bOpenWeppage;
extern BYTE	g_Dimention;
/**********************************************************
		Mode Setting
**********************************************************/


/////////////////////////////////////////////////////////////////////////////
// CNewUpdater3Dlg dialog

CNewUpdater3Dlg::CNewUpdater3Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNewUpdater3Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNewUpdater3Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CNewUpdater3Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNewUpdater3Dlg)
//	DDX_Control(pDX, IDC_EXPLORER1, m_Explorer);
	DDX_Control(pDX, IDC_PROGRESS1, g_Progress);
	DDX_Control(pDX, IDC_PROGRESS2, g_ProgressTotal);
//	DDX_Control(pDX, IDC_EXPLORER2, m_ExplorerBanner);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CNewUpdater3Dlg, CDialog)
	//{{AFX_MSG_MAP(CNewUpdater3Dlg)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNewUpdater3Dlg message handlers
bool
CNewUpdater3Dlg::ParsingRealServer(const char* pCommandLine)
{
	if( pCommandLine == NULL )
		return false;
	
//	AfxMessageBox(pCommandLine);
	char szTemp[1024];
	if(strlen(pCommandLine) < 16)
		return false;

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
	m_nDimention = atoi(arg2[1]);
	
	return true;
} 
BOOL CNewUpdater3Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

		
//	// TODO: Add extra initialization here
//	// 현재 directory를 저장해둔다.
////	strcpy(g_CWD, __argv[0]);
// 	GetModuleFileName(NULL, g_CWD, _MAX_PATH);
//	char *tempCut = strrchr(g_CWD, '\\');
//	if(tempCut == NULL)
//		return FALSE;
//
//	*tempCut = '\0';
//
////	GetCurrentDirectory( _MAX_PATH, g_CWD );
//
//	SetCurrentDirectory(g_CWD);
	
	SetRect(&g_statusRect, 27, 108, 390, 120);


	m_nDimention = 0;
#ifdef _DEBUG
	AfxMessageBox(__targv[1]);
#endif
	//AfxMessageBox(__targv[2]);
		// 넷마블용
	// 요거 안되네..-_-
//	if(-1 != _access(FILE_INFO_NETMARBLE, 0))
//	{
//		Properties NetmarbleConfig;
//		
//		NetmarbleConfig.load(FILE_INFO_NETMARBLE);			
//		g_bNetmarble = NetmarbleConfig.getPropertyInt("Netmarble") != 0;
//	}
#ifdef _DEBUG
	if(g_bNetmarble)
		AfxMessageBox("넷마블용");
	else
		AfxMessageBox("본섭용");
#endif
	if(false == g_bNetmarble)
	{
		bool ErrorMsg = false;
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
//			std::string str = __targv[1];
//			str += ' ';
//			str += __targv[2];
			//AfxMessageBox(szBuf1);
			ErrorMsg = ParsingRealServer( szBuf1);
			if(false == ErrorMsg)
			{
				#ifdef NDEBUG
				AfxMessageBox("다크에덴은 홈페이지를 통해서만 실행이 가능합니다.");
				if(g_bTestServer)
					ShellExecute(NULL, NULL, "www.darkeden.com/testServer", NULL, NULL, SW_SHOW);
				else
					ShellExecute(NULL, NULL, "www.darkeden.com", NULL, NULL, SW_SHOW);
				OnCancel();
				#endif
			}
			if(false == g_bWebLoginMode)
			{
				ShellExecute(NULL, NULL, "Updater2R.exe", NULL, NULL, SW_SHOW);
				OnCancel();
			}

		}
//		else
//			ErrorMsg = false;
//
//		if(false == ErrorMsg)
//		{
//	#ifdef NDEBUG
//			AfxMessageBox("다크에덴은 홈페이지를 통해서만 실행이 가능합니다.");
//			if(m_bTestServer)
//				ShellExecute(NULL, NULL, "www.darkeden.com/testServer", NULL, NULL, SW_SHOW);
//			else
//				ShellExecute(NULL, NULL, "www.darkeden.com", NULL, NULL, SW_SHOW);
//			OnCancel();
//	#endif
//		}
	}
	else	// 넷마블 일때
	{
		if(__argc > 1)
		{
			if (strncmp(__targv[1], "PATCHER", 6)==0)
			{
				g_bPatcher = true;
	//			AfxMessageBox("아하하");
			}
			else
			{	
				if(__targv[2])
					g_FutecString = __targv[2];
				else
					g_FutecString = __targv[1];
				//MessageBox(NULL, g_FutecString.c_str(), "", MB_OK);// ??
#ifdef _DEBUG
				AfxMessageBox( g_FutecString.c_str() );
#endif
			}
		}
	}
	
	if (_access(PATCHER_NEW_FILENAME, 0) == 0)
	{	
		// 예전 Patcher를 지우고..
		if (remove( PATCHER_FILENAME )==0)
		{
			// 새것을 예전걸로 rename
			if (rename( PATCHER_NEW_FILENAME, PATCHER_FILENAME )==0)
			{
			}
		}
	}	
	
//	if(__argc > 1)
//	{
//		if (strncmp(__targv[1], "PATCHER", 6)==0)
//		{
//			g_bPatcher = true;
////			AfxMessageBox("아하하");
//		}
//		else
//		{	
////			strcpy(g_FutecString, __targv[1]);
//			g_FutecString = __targv[1];
//			//MessageBox(NULL, g_FutecString.c_str(), "", MB_OK);// ??
//		//	AfxMessageBox( g_FutecString.c_str() );
//		}
//		
////		// [Futec수정]
////		if (strncmp(__targv[1], "UPDATE", 6)==0)
////		{
////			MessageBox("다크에덴을 업데이트합니다.", NULL, MB_OK);
////			
////			if(__argc > 2)
////			{
////				strcpy(g_FutecString, __targv[3]);
////			}
////		}
////		// [Futec수정]
////		else if (strncmp(__targv[1], "PATCHER", 6)==0)
////		{
////			MessageBox("다크에덴을 업데이트합니다.", NULL, MB_OK);
////			
////			if(__argc > 2)
////			{
////				strcpy(g_FutecString, __targv[3]);
////			}
////		}
////		else if (strncmp(__targv[1], "FAKE", 4)==0)
////		{
////			if(__argc > 2)
////			{
////				strcpy(g_FutecString, __targv[2]);
////			}
////			g_bFake = true;
////		}
////		else
////		{	
////			strcpy(g_FutecString, __targv[1]);
////		}
//	}
	

	g_hWnd = GetSafeHwnd();

	// Add "About..." menu item to system menu.
	LOGFONT lf;

	lf.lfHeight = 12; // 0 = default
	lf.lfWidth = 0; // 0 = 높이에 기준하여 자동으로 설정됨.
	lf.lfEscapement = 0; // 방향설정 (900, 2700)
	lf.lfOrientation = 0;
	lf.lfWeight = FW_BOLD;
	lf.lfItalic = 0; // 0 아닌 값이면 italic이다.
	lf.lfUnderline = 0;
	lf.lfStrikeOut = 0;
	lf.lfCharSet = HANGUL_CHARSET;//*/JOHAB_CHARSET;
	lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	lf.lfQuality = DEFAULT_QUALITY;
	lf.lfPitchAndFamily = DEFAULT_PITCH|FF_DONTCARE;
	strcpy(lf.lfFaceName, "돋움체");
	
	m_hStatusFont.CreateFontIndirect(&lf);

	lf.lfWeight = FW_NORMAL;
	m_hStatusFont2.CreateFontIndirect(&lf);

	lf.lfHeight = 20; // 0 = default
	lf.lfWidth = 0; // 0 = 높이에 기준하여 자동으로 설정됨.
	lf.lfEscapement = 0; // 방향설정 (900, 2700)
	lf.lfOrientation = 0;
	lf.lfWeight = FW_BOLD;
	lf.lfItalic = 0; // 0 아닌 값이면 italic이다.
	lf.lfUnderline = 0;
	lf.lfStrikeOut = 0;
	lf.lfCharSet = HANGUL_CHARSET;//*/JOHAB_CHARSET;
	lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	lf.lfQuality = DEFAULT_QUALITY;
	lf.lfPitchAndFamily = DEFAULT_PITCH|FF_DONTCARE;
	strcpy(lf.lfFaceName, "HY견명조");
	
	m_hVersionFont.CreateFontIndirect(&lf);

	m_bFocusExit = false;
	m_bPushExit = false;
	SetRect(&m_rtFocusExit, EXITBACK_X, EXITBACK_Y, EXITBACK_X+16, EXITBACK_Y+16);
	
//	m_bFocusStart = false;
//	SetRect(&m_rtFocusStart, STARTBACK_X+60, STARTBACK_Y+15, STARTBACK_X+120, STARTBACK_Y+75);
//
//	m_bFocusBran = false;
//	SetRect(&m_rtFocusBran, STARTBACK_X+20, STARTBACK_Y+45, STARTBACK_X+65, STARTBACK_Y+92);
//	
//	m_bFocusPeles = false;
//	SetRect(&m_rtFocusPeles, STARTBACK_X+65, STARTBACK_Y+15, STARTBACK_X+120, STARTBACK_Y+75);
	
	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

//	CMenu* pSysMenu = GetSystemMenu(FALSE);
//	if (pSysMenu != NULL)
//	{
//		CString strAboutMenu;
//		strAboutMenu.LoadString(IDS_ABOUTBOX);
//		if (!strAboutMenu.IsEmpty())
//		{
//			pSysMenu->AppendMenu(MF_SEPARATOR);
//			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
//		}
//	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	
//	// TODO: Add extra initialization here
//	// 현재 directory를 저장해둔다.
////	strcpy(g_CWD, __argv[0]);
// 	GetModuleFileName(NULL, g_CWD, _MAX_PATH);
//	char *tempCut = strrchr(g_CWD, '\\');
//	if(tempCut == NULL)
//		return FALSE;
//
//	*tempCut = '\0';
//
////	GetCurrentDirectory( _MAX_PATH, g_CWD );
//
//	SetCurrentDirectory(g_CWD);



	if(g_bNetmarble)
	{
//		m_Explorer.DestroyWindow();
//		m_ExplorerBanner.DestroyWindow();
	}
	else
	{
//		AfxMessageBox("아하");
//		if(m_bTestServer)
//		{
//			if(g_bPatcher)
//				m_Explorer.Navigate(URL_NAVIGATE_TEST_PATCH, 0, NULL, NULL, NULL);
//			else
//				m_Explorer.Navigate(URL_NAVIGATE_TEST, 0, NULL, NULL, NULL);
//		}
//		else
//		{
//			if(g_bPatcher)
//				m_Explorer.Navigate(URL_NAVIGATE_PATCH, 0, NULL, NULL, NULL);
//			else
//				m_Explorer.Navigate(URL_NAVIGATE, 0, NULL, NULL, NULL);
//		}
//		m_ExplorerBanner.Navigate(URL_NAVIGATE_BANNER, 0, NULL, NULL, NULL);
	}
		
	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->Add("Before Init");
		}
	#endif	

	if (!Init())
	{
		return FALSE;
	}

	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->Add("Show Window");
		}
	#endif

//	if (FindWindow("Updater", "Updater")!=NULL)
//	{
//		MessageBox(NULL, "이미 실행중입니다.", "DarkEden Updater", MB_OK);
//		return 0L;
//	}

	SetWindowText(PROGRAM_TITLE);

	// 현재 디렉토리를 얻어서 저장해둔다.
//	GetCurrentDirectory( _MAX_PATH, g_CWD );

	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage!=NULL)
		{
			delete g_pDebugMessage;		
		}
		g_pDebugMessage = new CMessageArray;

		//---------------------------------------------------
		// Debug Log File Init...
		//---------------------------------------------------
		if (g_pDebugMessage!=NULL)
		{
			char logFile[128];
			sprintf(logFile, "Log\\ULog%d.txt", timeGetTime());			
		
			g_pDebugMessage->Init(20, 256, logFile);

			g_pDebugMessage->AddFormat("[ Compile Time : %s ]", __TIMESTAMP__);
		}
	#endif

	OSVERSIONINFO        osVer;

	// First get the windows platform
	osVer.dwOSVersionInfoSize = sizeof(osVer);
	if( !GetVersionEx( &osVer ) )
	{
		// -_-;
		//return 0;		
	}
	
	g_bWinNT = (osVer.dwPlatformId == VER_PLATFORM_WIN32_NT);

//	MSG                    msg;
	
	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->Add("Before InitApp");
		}
	#endif

	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->Add("Before Loop");
		}
	#endif

	g_Progress.SetRange32(0, 0);
//	g_Progress.SetPos(0);
	g_ProgressTotal.SetRange32(0, 0);
//	g_ProgressTotal.SetPos(0);
	
	int version = 0;

	ifstream versionFile(FILE_INFO_VERSION, ios::binary);
	versionFile.read((char*)&version, 4);
	versionFile.close();

	char szTemp[512];
	if(g_bTestServer && g_bNetmarble == false)
		sprintf(szTemp, "TestServer Ver %1.2f", (float)version/100+3);
	else
		sprintf(szTemp, "Ver %1.2f", (float)version/100+3);

//	g_Progress.SetText(szTemp);
	g_VersionString = szTemp;
	
	g_Progress.SetColor(RGB(255, 255, 255));
	g_Progress.SetBackColor(RGB(142, 108, 84));
	g_ProgressTotal.SetColor(RGB(255, 255, 255));
	g_ProgressTotal.SetBackColor(RGB(116, 108, 100));
//	g_Progress.SetWindowPos(NULL, 40, 372, 316, 11, 0);
//	g_ProgressTotal.SetWindowPos(NULL, 40, 394, 316, 11, 0);
	g_Progress.SetWindowPos(NULL, 24, 126, 316, 11, 0);
	g_ProgressTotal.SetWindowPos(NULL, 24, 148, 316, 11, 0);
	
//	g_Progress.SetBitmap(IDB_PROGRESS_BAR);
//	g_Progress.SetBackgroundBitmap(IDB_PROGRESS_BACK_FILE);
//	g_ProgressTotal.SetBitmap(IDB_PROGRESS_BAR);
//	g_ProgressTotal.SetBackgroundBitmap(IDB_PROGRESS_BACK_TOTAL);

	//AfxMessageBox( __targv[1] );
	
	
//	Connect(m_nDimention);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

//
//
//void CNewUpdater3Dlg::OnSysCommand(UINT nID, LPARAM lParam)
//{
//	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
//	{
//		CAboutDlg dlgAbout;
//		dlgAbout.DoModal();
//	}
//	else
//	{
//		CDialog::OnSysCommand(nID, lParam);
//	}
//}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CNewUpdater3Dlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	static bool bFirst = true;

	if(bFirst)
	{
		// Detach any previuos bitmap
		m_bmBackground.Detach();
		
		
		// Load new bitmap
//		if (nBitmapId != NULL)
		{
			CProgressST::GetBitmapAndPalette(IDB_NEW_MAIN, m_bmBackground, m_BackgroundPalette, m_nBackground);
		//	if(m_bNetmarble)
		//		SetWindowPos(NULL, 0, 0, m_nBackground.cx, m_nBackground.cy-68, SWP_NOMOVE);
		//	else
				SetWindowPos(NULL, 0, 0, m_nBackground.cx, m_nBackground.cy, SWP_NOMOVE);
			
			CProgressST::GetBitmapAndPalette(IDB_NEW_EXIT_BUTTON_PUSH, m_bmExitBackPush, m_ExitBackPushPalette, m_nExitBackPush);
			CProgressST::GetBitmapAndPalette(IDB_NEW_EXIT_BUTTON_HILI, m_bmExitBackFocus, m_ExitBackFocusPalette, m_nExitBackFocus);
//			CProgressST::GetBitmapAndPalette(IDB_EXIT, m_bmExit, m_ExitPalette, m_nExit);
//			CProgressST::GetBitmapAndPalette(IDB_EXIT_FOCUS, m_bmExitFocus, m_ExitFocusPalette, m_nExitFocus);
//			CProgressST::GetBitmapAndPalette(IDB_STARTBACK, m_bmStartBack, m_StartBackPalette, m_nStartBack);

//			// 테섭과 START버튼
//			if(m_bTestServer)
//			{
//				CProgressST::GetBitmapAndPalette(IDB_STARTBACK_FOCUS, m_bmStartBackFocus, m_StartBackFocusPalette, m_nStartBackFocus);
//				CProgressST::GetBitmapAndPalette(IDB_START, m_bmStart, m_StartPalette, m_nStart);
//				CProgressST::GetBitmapAndPalette(IDB_START_FOCUS, m_bmStartFocus, m_StartFocusPalette, m_nStartFocus);
//			}
//			else if(m_bNetmarble == false)
//			// 본섭은 브란과 펠레스 버튼
//			{
//				CProgressST::GetBitmapAndPalette(IDB_BRANBACK_FOCUS, m_bmBranBackFocus, m_BranBackFocusPalette, m_nBranBackFocus);
//				CProgressST::GetBitmapAndPalette(IDB_PELESBACK_FOCUS, m_bmPelesBackFocus, m_PelesBackFocusPalette, m_nPelesBackFocus);
//				CProgressST::GetBitmapAndPalette(IDB_BRAN, m_bmBran, m_BranPalette, m_nBran);
//				CProgressST::GetBitmapAndPalette(IDB_PELES, m_bmPeles, m_PelesPalette, m_nPeles);
//				CProgressST::GetBitmapAndPalette(IDB_BRAN_FOCUS, m_bmBranFocus, m_BranFocusPalette, m_nBranFocus);
//				CProgressST::GetBitmapAndPalette(IDB_PELES_FOCUS, m_bmPelesFocus, m_PelesFocusPalette, m_nPelesFocus);
//			}
		}

		bFirst = false;
	}
	RECT clientRect;
	GetClientRect(&clientRect);

	CDC bufferDC;
	bufferDC.CreateCompatibleDC(&dc);

	CBitmap bmpBuffer;
	bmpBuffer.CreateCompatibleBitmap(&dc, clientRect.right - clientRect.left, clientRect.bottom - clientRect.top);

	CBitmap* pOldBufferBitmap = bufferDC.SelectObject(&bmpBuffer);

	CDC tempDC;
	tempDC.CreateCompatibleDC(&bufferDC);

	CBitmap* pOldTempBitmap = tempDC.SelectObject(&m_bmBackground);

	bufferDC.BitBlt(0, 0, m_nBackground.cx, m_nBackground.cy, &tempDC, 0, 0, SRCCOPY);

//	if(m_bNetmarble)
//	{
//		bufferDC.BitBlt(0, clientRect.bottom-clientRect.top-4, m_nBackground.cx, 4, &tempDC, 0, m_nBackground.cy-4, SRCCOPY);
//	}
	// EXIT
	if(m_bFocusExit == true)
	{
		if(m_bPushExit)
			tempDC.SelectObject(&m_bmExitBackPush);
		else
			tempDC.SelectObject(&m_bmExitBackFocus);
			
		bufferDC.BitBlt(EXITBACK_X, EXITBACK_Y, m_nExitBackPush.cx, m_nExitBackPush.cy, &tempDC, 0, 0, SRCCOPY);
	}
	else
	{
	//	tempDC.SelectObject(&m_bmExitBack);
	}
	//bufferDC.BitBlt(EXITBACK_X, EXITBACK_Y, m_nExitBack.cx, m_nExitBack.cy, &tempDC, 0, 0, SRCCOPY);

//	if(m_bFocusExit == true)
//	{
//		tempDC.SelectObject(&m_bmExitFocus);
//	}
//	else
//	{
//		tempDC.SelectObject(&m_bmExit);
//	}
//	bufferDC.BitBlt(EXIT_X, EXIT_Y, m_nExit.cx, m_nExit.cy, &tempDC, 0, 0, SRCCOPY);
	
	// 테섭은 스타트 버튼
//	if(m_bTestServer)
//	{
//		// START
//		if(m_bFocusStart == true)
//		{
//			tempDC.SelectObject(&m_bmStartBackFocus);
//		}
//		else
//		{
//			tempDC.SelectObject(&m_bmStartBack);
//		}
//		bufferDC.BitBlt(STARTBACK_X, STARTBACK_Y, m_nStartBack.cx, m_nStartBack.cy, &tempDC, 0, 0, SRCCOPY);
//
//		if(m_bFocusStart == true)
//		{
//			tempDC.SelectObject(&m_bmStartFocus);
//		}
//		else
//		{
//			tempDC.SelectObject(&m_bmStart);
//		}
//		bufferDC.BitBlt(START_X, START_Y, m_nStart.cx, m_nStart.cy, &tempDC, 0, 0, SRCCOPY);
//	}
//	// 본섭은 브란 펠레스 버튼
//	else if(m_bNetmarble == false)
//	{
//		if(m_bFocusBran)
//		{
//			tempDC.SelectObject(&m_bmBranBackFocus);
//		}
//		else if(m_bFocusPeles)
//		{
//			tempDC.SelectObject(&m_bmPelesBackFocus);
//		}
//		else
//		{
//			tempDC.SelectObject(&m_bmStartBack);
//		}
//		bufferDC.BitBlt(STARTBACK_X, STARTBACK_Y, m_nStartBack.cx, m_nStartBack.cy, &tempDC, 0, 0, SRCCOPY);
//
//		if(m_bFocusBran)
//		{
//			tempDC.SelectObject(&m_bmBranFocus);
//		}
//		else
//		{
//			tempDC.SelectObject(&m_bmBran);
//		}
//		bufferDC.BitBlt(BRAN_X, BRAN_Y, m_nBran.cx, m_nBran.cy, &tempDC, 0, 0, SRCCOPY);
//
//		if(m_bFocusPeles)
//		{
//			tempDC.SelectObject(&m_bmPelesFocus);
//		}
//		else
//		{
//			tempDC.SelectObject(&m_bmPeles);
//		}
//		bufferDC.BitBlt(PELES_X, PELES_Y, m_nPeles.cx, m_nPeles.cy, &tempDC, 0, 0, SRCCOPY);
//	}

	bufferDC.SetBkMode(TRANSPARENT);

	CFont *oldFont = bufferDC.SelectObject(&m_hStatusFont);
	bufferDC.SetTextColor(RGB(255, 180, 0));
	bufferDC.DrawText(g_StatusString, &g_statusRect, DT_SINGLELINE);

	bool bGuildMark = false;
	if(g_StatusString == "길드마크를 업데이트하고 있습니다.")
	{
		bGuildMark = true;
	}

	SetTextAlign(bufferDC.GetSafeHdc(), TA_RIGHT);
	bufferDC.SelectObject(m_hStatusFont2);
	bufferDC.SetTextColor(RGB(255, 255, 255));
	int Lower, Upper;

	g_Progress.GetRange(Lower, Upper);
	if(Upper > 0 && bGuildMark == false)
	{
		CString tempString;
		RECT tempRect = g_statusRect;
		swap(tempRect.left, tempRect.right);
		tempRect.top = 108;
		tempRect.bottom = tempRect.top + 12;
		tempString.Format("%sKB/%sKB", GetSeperator(g_Progress.GetPos()/1024).c_str(), GetSeperator(Upper/1024).c_str());
		bufferDC.DrawText(tempString, &tempRect, DT_SINGLELINE);
	}

	g_ProgressTotal.GetRange(Lower, Upper);
	if(Upper > 0)
	{
		CString tempString;
		RECT tempRect = g_TotaldownRect;

		//RECT tempRect = {300, 170, 395, 182};
		swap(tempRect.left, tempRect.right);
	//	tempRect.top = 170;
	//	tempRect.bottom = tempRect.top + 12;
		if(bGuildMark)
			tempString.Format("%s/%s", GetSeperator(g_ProgressTotal.GetPos()).c_str(), GetSeperator(Upper).c_str());
		else
			tempString.Format("%sKB/%sKB", GetSeperator(g_ProgressTotal.GetPos()/1024).c_str(), GetSeperator(Upper/1024).c_str());
		bufferDC.DrawText(tempString, &tempRect, DT_SINGLELINE);
	}
	
	//bufferDC.SelectObject(&m_hVersionFont);
	RECT textRect = {5, 5, 300, 100};
	bufferDC.SetTextColor(RGB(255, 255, 255));
	SetTextAlign(bufferDC.GetSafeHdc(), TA_LEFT);
	bufferDC.DrawText(g_VersionString, &textRect, DT_SINGLELINE);
	SetTextAlign(bufferDC.GetSafeHdc(), TA_RIGHT);

	bufferDC.SelectObject(oldFont);

	tempDC.SelectObject(pOldTempBitmap);

	dc.BitBlt(0, 0, clientRect.right-clientRect.left, clientRect.bottom-clientRect.top, &bufferDC, 0, 0, SRCCOPY);

	bufferDC.SelectObject(pOldBufferBitmap);

	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}

	static bool bFirstConnect = true;
	if(g_bNetmarble)
	{
	//	static bool bFirstConnect = true;
		
		if(bFirstConnect)
		{
			bFirstConnect = false;
			Connect(0);
		}
	}
	else
	{

		
		if(bFirstConnect)
		{
			bFirstConnect = false;
			Connect(m_nDimention);
		}
	}

}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
//HCURSOR CNewUpdater3Dlg::OnQueryDragIcon()
//{
//	return (HCURSOR) m_hIcon;
//}

//-----------------------------------------------------------------------------
// Release
//-----------------------------------------------------------------------------
void
CNewUpdater3Dlg::Release()
{
	g_bActiveUpdate = FALSE;

	if (g_pConfig!=NULL)
	{
		delete g_pConfig;
		g_pConfig = NULL;		
	}

//	if(g_hMessageThread != NULL)
//	{
//		TerminateThread( g_hMessageThread, 0 );
//		CloseHandle( g_hMessageThread );
//
//		CloseHandle( g_hSocketCheck );
//	}
//
//	if(g_hConnectThread != NULL)
//	{
//		TerminateThread( g_hConnectThread, 0 );
//		CloseHandle( g_hConnectThread );
//		CloseHandle( g_hConnectCheck );
//	}

	if (g_pSocket!=NULL)
	{
		try {
 			g_pSocket->disconnect();
		} catch (Throwable&) {
		}
 		
		try {
			delete g_pSocket;
		} catch (Throwable&) {
		}
		g_pSocket = NULL;
	}

//	DestroyWindow();

	if(g_bWSAStart)
	{
		WSACleanup();
		g_bWSAStart = false;
	}
}

BOOL CNewUpdater3Dlg::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->Add("End Loop");

			g_pDebugMessage->Add("--------------- Delete DebugMessageArray --------------");		
			delete g_pDebugMessage;	
			g_pDebugMessage = NULL;
		}
	#endif
		
	Release();

	
	return CDialog::DestroyWindow();
}
//
////-----------------------------------------------------------------------------
//// MessageLoop
////-----------------------------------------------------------------------------
//LONG					
//InitSocketThreadProc(LPVOID lpParameter)
//{
//	CNewUpdater3Dlg::InitSocket((int)lpParameter);
//	
//	SetEvent( g_hSocketCheck );
//
//	return 0L;
//}

//-----------------------------------------------------------------------------
// Update
//-----------------------------------------------------------------------------
void
CNewUpdater3Dlg::Update(int dimesion)
{	
	g_StatusString = "업데이트 서버에 연결하는 중 입니다.";
	InvalidateRect(&g_statusRect, FALSE);
//	g_Progress.SetText("업데이트 서버에 연결하는 중 입니다. ");
//	InvalidateRect(g_hWnd, &RectText, FALSE);

	MessageLoop();

	//-----------------------------------------------------------------
	// wm message 처리할 thread
	//-----------------------------------------------------------------
	g_hSocketCheck = CreateEvent(NULL, TRUE, FALSE, NULL);	// non-signaled

	DWORD dwChildThreadID;
	g_hMessageThread = CreateThread(NULL, 
											0,	// default stack size
											(LPTHREAD_START_ROUTINE)InitSocketThreadProc,
											(LPVOID)dimesion,
											NULL,
											&dwChildThreadID);

	//-----------------------------------------------------------------
	// Update Server에 접속 시도
	//-----------------------------------------------------------------
	while (1)
	{
		if (!MessageLoop())
		{
			Release();
			exit( 0 );            
		}

		if (WaitForSingleObject(g_hSocketCheck, 0)==WAIT_OBJECT_0)
		{
			break;
		}

		Sleep( 50 );
	}

	//-----------------------------------------------------------------
	// thread 이제 안 쓴다.
	//-----------------------------------------------------------------
	TerminateThread( g_hMessageThread, 0 );
	CloseHandle( g_hMessageThread );

	CloseHandle( g_hSocketCheck );

	if (g_pSocket==NULL
		|| g_pSocket->getPlayerStatus()!=UCPS_BEGIN_SESSION)
	{
		return;
	}

	g_StatusString = "업데이트 서버에 연결되었습니다.";
	InvalidateRect(&g_statusRect, FALSE);
//	g_Progress.SetText("업데이트 서버에 연결되었습니다. ");

	ifstream versionFile(FILE_INFO_VERSION, ios::binary);
	int version;
	versionFile.read((char*)&version, 4);
	versionFile.close();

	ifstream guildversionFile(FILE_INFO_GUILD_VERSION, ios::binary );
	int guildversion;
	guildversionFile.read((char*)&guildversion, 4 );
	guildversionFile.close();
	g_version = version;
	g_guildversion = guildversion;

	#ifdef OUTPUT_DEBUG
		if (g_pDebugMessage)
		{
			g_pDebugMessage->AddFormat("Current Version=%d", version);
		}
	#endif

#ifdef __TEST_CODE__
		UCUpdateList ucUpdateList;
		
		ucUpdateList.execute( NULL );
		
		return;
#endif

	MSG msg;
	try {
		//--------------------------------------------------------------------------------
		// 가장 먼저 현재 클라이언트의 버전을 업데이트 서버로 전송한다.
		//--------------------------------------------------------------------------------
		SendBeginUpdate();
//		if(g_bNetmarble)
//		{
//			SendBeginUpdate();
//		}
//		else
//		{
//			if(g_bWebLoginMode == 0) // 웹로긴이 아닐때 업데이트 서버에 확인 패킷을 보낸다.
//			{
//				CURequestLoginMode cuRequestLoginMode;
//				
//				g_pSocket->sendPacket( &cuRequestLoginMode );
//				g_pSocket->setPlayerStatus( UCPS_WAITING_FOR_UC_REQUEST_LOGIN_MODE );
//			}
//			else
//			{
//				SendBeginUpdate();
//			}
//		}
		// 최초의 패킷을 보내기 위해서는, 버퍼를 일단 플러시해준다.
		g_pSocket->processOutput();
	
		while ( true ) {

			g_pSocket->processInput();
			g_pSocket->processCommand();
			g_pSocket->processOutput();
		}

		
	
	} catch ( DisconnectException ) {

		// End Update
		//CUEndUpdate	_CUEndUpdate;
		//g_pSocket->sendPacket( &_CUEndUpdate );
		#ifdef OUTPUT_DEBUG
			if (g_pDebugMessage)
			{
				g_pDebugMessage->Add("Disconnected");
			}
		#endif

		bool bAllOK = true;

		int nLower, nUpper;
		g_Progress.GetRange(nLower, nUpper);
				
		if (g_bHasUpdate
			&& g_Progress.GetPos() == nUpper//g_ProgressTotalMax==g_ProgressTotal
			&& nUpper != 0)//g_ProgressTotalMax!=0)
		{
			//cout << "WELL DONE!" << endl;
//			g_Progress.SetText("필요한 화일을 모두 받았습니다.");

			g_StatusString = "필요한 화일을 모두 받았습니다.";
			InvalidateRect(&g_statusRect, FALSE);

			// 다시 그려준다.
//			InvalidateRect(g_hWnd, &RectText, FALSE);
//
			if (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
			{	
				if (!GetMessage(&msg, NULL, 0, 0))
				{				
					return;
				}
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}

			// 아직 DarkEden.exe가 떠 있는지 확인한다.
			if (FindWindow("DarkEden", "DarkEden")!=NULL)
			{		
				throw Error("다크에덴이 완전히 종료되지 않았습니다. 잠시 후 다시 실행시켜주세요.");
			}

//			UpdateManager * pUpdateManager = g_pSocket->getUpdateManager();
//
//			if (!pUpdateManager->empty())
//			{ 
//				g_Progress.SetText("클라이언트를 업그레이드 합니다.");
////				g_Message.Add("잠시 기다려 주세요...");
//
//				// 다시 그려준다.
////				InvalidateRect(g_hWnd, &RectText, FALSE);
//
//				if (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
//				{	
//					if (!GetMessage(&msg, NULL, 0, 0))
//					{				
//						return;
//					}
//					TranslateMessage(&msg);
//					DispatchMessage(&msg);
//				}
//
//				Sleep( 1000 );				
//
//				class Update* pUpdate;
//				int newVersion=0;
//				do
//				{
//					pUpdate = pUpdateManager->front();
//					
//					try {
//						// update 실행
//						if (!pUpdate->execute())
//						{
//							bAllOK = false;
//							throw Error("다시 실행시켜 주세요");
//							//InitFail( "Update할 수 없습니다" );
//						}
//					} catch ( Throwable & t ) {
//						InitFail( t.toString().c_str() );
//					} 
//
//					if (pUpdate->getVersion() > newVersion)
//					{
//						newVersion = pUpdate->getVersion();
//					}
//
//					pUpdateManager->pop_front();
//
//				} while (!pUpdateManager->empty());
//
//
//
//				if (bAllOK)
//				{
//					// newVersion을 저장한다.
////					ofstream versionFile(FILE_INFO_VERSION, ios::binary);
////					versionFile.write((const char*)&newVersion, 4);
////					versionFile.close();
//
//					// Update관련 file들을 지운다.
//					UUFDeleteDirectory(g_pConfig->getProperty("TempDir").c_str());
//				}
//			}

			if(MovePIMFile(g_pim, version) == false)
			{
				bAllOK = false;
				InitFail("패치가 실패했습니다.");
				Release();
			}

			// 패쳐에서 지우쟈-ㅅ-
//			if (bAllOK)
//			{
//				// Update관련 file들을 지운다.
//				UUFDeleteDirectory(g_pConfig->getProperty("TempDir").c_str());
//			}
		}

		if (bAllOK)
		{
			g_bUpdateOK = true;

			g_StatusString = "업데이트가 완료되었습니다.";
			InvalidateRect(&g_statusRect, FALSE);
//			g_Progress.SetText("업데이트가 완료되었습니다.");
		}


	} catch ( ConnectException & ce ) {
		//InitFail( ce.toString().c_str() );
		InitFail( "업데이트 서버와 연결할 수 없습니다." );

		g_StatusString = "업데이트가 중단되었습니다.";
		InvalidateRect(&g_statusRect, FALSE);
//		g_Progress.SetText("업데이트가 중단되었습니다.");
	} catch ( Error & e ) {
		InitFail( e.toString().c_str() );
	} catch ( InterruptedException & e ) {
		if (g_bNoFreeDisk)
		{
			//InitFail( e.toString().c_str() );
			InitFail("하드 디스크의 빈 공간이 부족합니다.");
			Release();
		}
		else
		{
			InitFail( "Update를 중단합니다." );//e.toString().c_str() );
			g_StatusString = "업데이트가 중단되었습니다.";
			InvalidateRect(&g_statusRect, FALSE);
//			g_Progress.SetText("업데이트가 중단되었습니다.");

			Release();
		}		
	} catch ( Throwable & t ) {
		if(false == g_bOpenWeppage)
			InitFail( t.toString().c_str() );
		else
			InitFail( t.getMessage().c_str() );
		Release();
	} 

	// 소켓 제거
	if (g_pConfig!=NULL)
	{
		delete g_pConfig;
		g_pConfig = NULL;		
	}

	if (g_pSocket!=NULL)
	{
		try {
 			g_pSocket->disconnect();		
		} catch (Throwable&) {
		}

		try {
			delete g_pSocket;
		} catch (Throwable&) {
		}

		g_pSocket = NULL;
	}

	Release();

}
//
////-----------------------------------------------------------------------------
//// Name: InitFail()
//// Desc: This function is called if an initialization function fails
////-----------------------------------------------------------------------------
//HRESULT InitFail(LPCTSTR szError,...)
//{
////	ShowCursor( TRUE );
////	ShowWindow(g_hWnd, SW_HIDE);
//
//    char		szBuff[1024];
//    va_list		vl;
//
//    va_start(vl, szError);
//    vsprintf(szBuff, szError, vl);
//    MessageBox(g_hWnd, szBuff, PROGRAM_TITLE, MB_OK);
//    //DestroyWindow(g_hWnd);
//    va_end(vl);
//
//    return 0;
//}

//-----------------------------------------------------------------------------
// Init
//-----------------------------------------------------------------------------
bool
CNewUpdater3Dlg::Init()
{
	//-----------------------------------------------------
	// Message 초기화
	//-----------------------------------------------------
//	g_Message.Init(MAX_TEXT, 80);

	//-----------------------------------------------------
	// test timer
	//-----------------------------------------------------
	SetTimer(100, 1000, NULL);

	return true;
}

//-----------------------------------------------------------------------------
// Init Socket
//-----------------------------------------------------------------------------
bool
CNewUpdater3Dlg::InitSocket(int dimesion)
{
	
	//-----------------------------------------------------
	//
	//  Init Socket
	//  
	//-----------------------------------------------------
	//
	//
	WORD wVersionRequested;
	WSADATA wsaData;	
 
	wVersionRequested = MAKEWORD( 2, 2 );
 
	int err = WSAStartup( wVersionRequested, &wsaData );
	if ( err != 0 ) {
	    /* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
	    return false;//-1;
	}
	g_bWSAStart = true;
 
	/* Confirm that the WinSock DLL supports 2.2.*/
	/* Note that if the DLL supports versions greater    */
	/* than 2.2 in addition to 2.2, it will still return */
	/* 2.2 in wVersion since that is the version we      */
	/* requested.                                        */
 
	if ( LOBYTE( wsaData.wVersion ) != 2 || HIBYTE( wsaData.wVersion ) != 2 ) {
		/* Tell the user that we could not find a usable */
		/* WinSock DLL.                                  */
		WSACleanup( );
		g_bWSAStart = false;
		return false;//-1; 
	}
 
	try {

		if (g_pSocket!=NULL)
		{
			delete g_pSocket;		
			g_pSocket = NULL;
		}

		if (g_pConfig!=NULL)
		{
			delete g_pConfig;
			g_pConfig = NULL;
		}

        g_pConfig = new Properties();

		switch(dimesion)
		{
			case 0:
			g_pConfig->load(FILE_INFO_UPDATECLIENT);
			break;
        
			case 1:
			g_pConfig->load(FILE_INFO_UPDATECLIENT2);
			break;

			default:
				return false;
			break;
		}

        cout << g_pConfig->toString() << endl;
    } catch ( Throwable & t ) {
        cout << t.toString() << endl;
	}

	try {

		int maxAddress = 1;

		try {
			maxAddress = atoi(g_pConfig->getProperty("MaxUpdateServerAddress").c_str());
		} catch (NoSuchElementException) {
			//maxAddress = 1;
		}
		
		Socket * pSocket = NULL;
		
		for (int i=0; i<maxAddress; i++)
			{
			try {				
				string serverAddressString = "UpdateServerAddress";
				
				if (i!=0)
				{
					char str[10];
					sprintf(str, "%d", i);
					serverAddressString += str;
				}

				// 소켓을 생성하고 업데이트 서버에 연결한다.
				string ServerAddress = g_pConfig->getProperty(serverAddressString);

				// domain으로 된 주소인 경우..
				if (ServerAddress[0] < '0' || ServerAddress[0] > '9')
				{
					struct hostent* h;

					if ((h=gethostbyname(ServerAddress.c_str()))==NULL)
					{
						// -_-;
						throw ConnectException("UpdateServer의 주소를 찾을 수 없습니다.");
					}

					char* pIP = (char*)inet_ntoa(*((struct in_addr*)h->h_addr));

					ServerAddress = pIP;
				}

				pSocket = new Socket( ServerAddress , g_pConfig->getPropertyInt("UpdateServerPort") );
				pSocket->setSendBufferSize(65535);
				pSocket->setReceiveBufferSize(65535);
				
				pSocket->connect();

				// connect가 된 경우..
				break;

			} catch ( ConnectException ) {

				if (pSocket!=NULL)
				{
					delete pSocket;
					pSocket = NULL;
				}

				// 마지막 주소인 경우에만 끝이다.
				if (i==maxAddress-1)
					throw;
			}
		}

		g_pSocket = new UpdateClientPlayer ( pSocket );

		g_pSocket->setPlayerStatus( UCPS_BEGIN_SESSION );

	} catch ( ConnectException & ce ) {
		//InitFail( ce.toString().c_str() );
		if(g_bNetmarble)
			InitFail( "Server에 연결할 수 없습니다. www.netmarble.net에서 확인하세요." );
		else
			InitFail( "Server에 연결할 수 없습니다. www.darkeden.com에서 확인하세요." );

		return false;
	} catch ( NoSuchElementException & nsee ) {
		//throw Error(nsee.toString());		
 		InitFail( nsee.toString().c_str() );

		return false;
	}
	
	return true;
}

void CNewUpdater3Dlg::Connect(int dimension)
{
	g_CurrentTime = timeGetTime();

//	if(g_bFake == false)
		Update(dimension);	
//	else 
//		g_bUpdateOK = true;
	
	if (g_bUpdateOK)
	{
		// update가 끝난 상태 
		char str[255];
		//sprintf(str, "%s %d %d %d %d", 
		//"111.111.111.111",	//m_ServerIP[0], 
		//0,/					//m_bFullScreen, 
		//0,					//m_bNPC, 
		//1,					//m_bHAL, 
		//1					//m_bSWMIDI);
		//);
		
		// [Futec수정]
		//strcpy(str, "START");
		sprintf(str, "NEWSTART%d ", dimension);
		std::string parameter;

		parameter = str;
		parameter += g_FutecString;
		
		//MessageBox(g_hWnd, "OK", NULL, MB_OK);
		
		//_P_OVERLAY, 
		//_spawnl(_P_NOWAIT, DARKEDEN_FILENAME, DARKEDEN_FILENAME, 
		//		str, NULL);
		
		
		_chdir( g_CWD );

//		char szTemp[512];
//		GetCurrentDirectory(512, szTemp);
		
		Release();
		
//		int error = 0;
		
		// 2초간 다크에덴을 실행할려고 바둥거려본다. -_-;
		//for (int i=0; i<4*2; i++)
		{
			if (g_bHasUpdate)
			{
				// 새로운 Patcher실행화일이 존재하면..
				// 패치 받은게 있으면 Patcher를 실행한다.
// 				int error1 = _spawnl(_P_OVERLAY, PATCHER_FILENAME, PATCHER_FILENAME, str, NULL);	
#ifdef _DEBUG
					AfxMessageBox(parameter.c_str());
#endif
				if (_access(PATCHER_NEW_FILENAME_UPDATEFOLDER, 0) == 0)
				{	
					// 예전 Patcher를 지우고..
					if (remove( PATCHER_FILENAME )==0)
					{
						MoveFile( PATCHER_NEW_FILENAME_UPDATEFOLDER , PATCHER_FILENAME);
						// 새것을 예전걸로 rename
//						if (rename( PATCHER_NEW_FILENAME, PATCHER_FILENAME )==0)
//						{
//						}
					}
				}	
				//int error = (int)ShellExecute(g_hWnd, NULL, PATCHER_FILENAME, parameter.c_str(), NULL, SW_SHOW);
				int error = _spawnl(_P_OVERLAY, PATCHER_FILENAME, PATCHER_FILENAME, parameter.c_str(), NULL);	
				switch(error)
				{
				case 0:
					MessageBox("The operating system is out of memory or resources. ", "Updater");
					break;

				case ERROR_FILE_NOT_FOUND:
					MessageBox("The specified file was not found. ", "Updater");
					break;

				case ERROR_PATH_NOT_FOUND:
					MessageBox("The specified path was not found. ", "Updater");
					break;

				case ERROR_BAD_FORMAT:
					MessageBox("The .exe file is invalid (non-Win32® .exe or error in .exe image). ", "Updater");
					break;

				case SE_ERR_ACCESSDENIED:
					MessageBox("The operating system denied access to the specified file.  ", "Updater");
					break;

				case SE_ERR_ASSOCINCOMPLETE:
					MessageBox("The file name association is incomplete or invalid. ", "Updater");
					break;

				case SE_ERR_DDEBUSY:
					MessageBox("The DDE transaction could not be completed because other DDE transactions were being processed. ", "Updater");
					break;

				case SE_ERR_DDEFAIL:
					MessageBox("The DDE transaction failed. ", "Updater");
					break;

				case SE_ERR_DDETIMEOUT:
					MessageBox("The DDE transaction could not be completed because the request timed out. ", "Updater");
					break;

				case SE_ERR_DLLNOTFOUND:
					MessageBox("The specified dynamic-link library was not found.  ", "Updater");
					break;

//				case SE_ERR_FNF:
//					MessageBox("The specified file was not found.  ", "Updater");
//					break;
//
				case SE_ERR_NOASSOC:
					MessageBox("There is no application associated with the given file name extension. This error will also be returned if you attempt to print a file that is not printable. ", "Updater");
					break;

				case SE_ERR_OOM:
					MessageBox("There was not enough memory to complete the operation. ", "Updater");
					break;

//				case SE_ERR_PNF:
//					MessageBox("The specified path was not found. ", "Updater");
//					break;
//
				case SE_ERR_SHARE:
					MessageBox("A sharing violation occurred. ", "Updater");
					break;
				}
				OnCancel();
				return;
			}
			else
			{						
				// 패치 받은게 없으면 DarkEden을 실행한다.
// 				int error1 = _spawnl(_P_NOWAIT, DARKEDEN_FILENAME, DARKEDEN_FILENAME, str, NULL);
#ifdef NDEBUG
				if( CheckDarkEdenFile() )
#endif
				{
#ifdef _DEBUG
					AfxMessageBox(parameter.c_str());
#endif
					//int error = (int)ShellExecute(g_hWnd, NULL, DARKEDEN_FILENAME, parameter.c_str(), NULL, SW_SHOW);
					int error = _spawnl(_P_OVERLAY, DARKEDEN_FILENAME, DARKEDEN_FILENAME, parameter.c_str(), NULL);	
					switch(error)
					{
					case 0:
						MessageBox("The operating system is out of memory or resources. ", "Updater");
						break;
						
					case ERROR_FILE_NOT_FOUND:
						MessageBox("The specified file was not found. ", "Updater");
						break;
						
					case ERROR_PATH_NOT_FOUND:
						MessageBox("The specified path was not found. ", "Updater");
						break;
						
					case ERROR_BAD_FORMAT:
						MessageBox("The .exe file is invalid (non-Win32® .exe or error in .exe image). ", "Updater");
						break;
						
					case SE_ERR_ACCESSDENIED:
						MessageBox("The operating system denied access to the specified file.  ", "Updater");
						break;
						
					case SE_ERR_ASSOCINCOMPLETE:
						MessageBox("The file name association is incomplete or invalid. ", "Updater");
						break;
						
					case SE_ERR_DDEBUSY:
						MessageBox("The DDE transaction could not be completed because other DDE transactions were being processed. ", "Updater");
						break;
						
					case SE_ERR_DDEFAIL:
						MessageBox("The DDE transaction failed. ", "Updater");
						break;
						
					case SE_ERR_DDETIMEOUT:
						MessageBox("The DDE transaction could not be completed because the request timed out. ", "Updater");
						break;
						
					case SE_ERR_DLLNOTFOUND:
						MessageBox("The specified dynamic-link library was not found.  ", "Updater");
						break;
						
						//				case SE_ERR_FNF:
						//					MessageBox("The specified file was not found.  ", "Updater");
						//					break;
						//
					case SE_ERR_NOASSOC:
						MessageBox("There is no application associated with the given file name extension. This error will also be returned if you attempt to print a file that is not printable. ", "Updater");
						break;
						
					case SE_ERR_OOM:
						MessageBox("There was not enough memory to complete the operation. ", "Updater");
						break;
						
						//				case SE_ERR_PNF:
						//					MessageBox("The specified path was not found. ", "Updater");
						//					break;
						//
					case SE_ERR_SHARE:
						MessageBox("A sharing violation occurred. ", "Updater");
						break;
					}
					OnCancel();
					return;
				} 
				//else
				{
					// 다크에덴이 정상적인 실행파일이 아니다.
				}
			}
			
			Sleep( 250 );
			
			/*
			char str2[256];
			
			  strcpy(str2, "-_-");
			  
				switch (error)
				{					
				case E2BIG : strcpy(str2, "Argument list too long 7"); break;
				case EACCES  : strcpy(str2, "Permission denied 13 "); break;
				case EAGAIN  : strcpy(str2, "No more processes or not enough memory or maximum nesting level reached 11 "); break;
				case EBADF  : strcpy(str2, "Bad file number 9 "); break;
				case ECHILD  : strcpy(str2, "No spawned processes 10 "); break;
				case EDEADLOCK  : strcpy(str2, "Resource deadlock would occur 36 "); break;
				case EDOM  : strcpy(str2, "Math argument 33 "); break;
				case EEXIST : strcpy(str2, " File exists 17 "); break;
				case EINVAL  : strcpy(str2, "Invalid argument 22 "); break;
				case EMFILE  : strcpy(str2, "Too many open files 24 "); break;
				case ENOENT          : 
				{
				// 안 깔렸으면 아예 깔아버리자..
				char directory[_MAX_PATH];
				
				  // 현재 디렉토리를 얻어서 
				  GetCurrentDirectory( _MAX_PATH, directory );
				  
					sprintf(str2, "ENOENT. current=%s", directory);							
					}
					break;
					case ENOEXEC  : strcpy(str2, "Exec format error 8 "); break;
					case ENOMEM  : strcpy(str2, "Not enough memory 12 "); break;
					case ENOSPC  : strcpy(str2, "No space left on device 28 "); break;
					case ERANGE  : strcpy(str2, "Result too large 34 "); break;
					case EXDEV : strcpy(str2, "Cross-device link"); break;
					
					  default :
					  strcpy(str2, "Restart DarkEden");
					  }
					  
						
						  MessageBox(g_hWnd, str2, NULL, MB_OK);
			*/
		}
		
		// 위에서 실행되면 여기까지 안 온다.
		MessageBox("다시 실행시켜주세요.", "DarkEden", MB_OK);
	}		
	
	if(true == g_bOpenWeppage)
	{
		ShellExecute(NULL, NULL, "www.darkeden.com", NULL, NULL, SW_SHOW);
		OnCancel();
	}
}
//
//void CNewUpdater3Dlg::OnHomepage() 
//{
//	// TODO: Add your control notification handler code here
////	ShellExecute(g_hWnd, NULL, URL_HOMEPAGE, NULL, NULL, SW_MAXIMIZE);
//}
//
//void CNewUpdater3Dlg::OnNewUser() 
//{
//	// TODO: Add your control notification handler code here
////	ShellExecute(g_hWnd, NULL, URL_NEWUSER, NULL, NULL, SW_MAXIMIZE);
//	
//}

void CNewUpdater3Dlg::OnOK() 
{
	// TODO: Add extra validation here
	Release();

	CDialog::OnOK();
}

void CNewUpdater3Dlg::OnCancel() 
{
	// TODO: Add extra cleanup here
	Release();
	
	CDialog::OnCancel();
}
//
////-----------------------------------------------------------------------------
//// MessageLoop
////-----------------------------------------------------------------------------
//bool			
//MessageLoop()
//{
//	MSG msg;
//	if (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
//    {	
//        if (!GetMessage(&msg, NULL, 0, 0))
//		{				
//			return false;
//		}
//        TranslateMessage(&msg);
//        DispatchMessage(&msg);
//    }
//
//	return true;
//}

//
//bool
//CheckDarkEdenFile()
//{
//	_chdir( g_CWD );
//	FILE *fp=fopen(DARKEDEN_FILENAME, "rb");
//	fseek(fp,0,SEEK_END);
//	DWORD FileSize = ftell(fp);
//	int		seek_char[6];
//	for(int i=0;i<6;i++)
//	{
//		fseek(fp, FileSize*(i+1)/6-1, SEEK_SET);
//		seek_char[i] = fgetc(fp);
//	}
//	fclose(fp);
//	BYTE CurKey[10];
//
//	CurKey[0] = (FileSize&0xff000000)>>24;
//	CurKey[1] = (FileSize&0x00ff0000)>>16;
//	CurKey[2] = (FileSize&0x0000ff00)>>8;
//	CurKey[3] = (FileSize&0x000000ff);	
//	for(i=0;i<6;i++)
//		CurKey[4+i] = (BYTE)seek_char[i];
//
//	if(memcmp(CurKey, g_Key,10))
//	{
//		// 틀리면
//		MessageBox(g_hWnd, "정상적인 실행파일이 아닙니다. 홈페이지에서 수동 패치파일을 받아서 설치하시거나\r\n풀버전을 받아 새로 설치하세요","Execute Error",MB_OK);
//		return false;
//	}
//	return true;
//}

void CNewUpdater3Dlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	bool bRefresh = false;
	//RECT refreshRect = { min(EXITBACK_X, STARTBACK_X), min(EXITBACK_Y, STARTBACK_Y), max(EXITBACK_X+m_nExitBack.cx, STARTBACK_X+m_nStartBack.cx), max(EXITBACK_Y+m_nExitBack.cy, STARTBACK_Y+m_nStartBack.cy)};
	

	// TODO: Add your message handler code here and/or call default
	if(PtInRect(&m_rtFocusExit, point))
	{
		if(!m_bFocusExit)
		{
			bRefresh = true;
//			SetRect(&refreshRect, EXITBACK_X, EXITBACK_Y, EXITBACK_X+m_nExitBack.cx, EXITBACK_Y+m_nExitBack.cy);
		}
		m_bFocusExit = true;
	}
	else
	{
		if(m_bFocusExit)
		{
			bRefresh = true;
//			SetRect(&refreshRect, EXITBACK_X, EXITBACK_Y, EXITBACK_X+m_nExitBack.cx, EXITBACK_Y+m_nExitBack.cy);
		}
		m_bFocusExit = false;
		m_bPushExit = false;
	}

//	// 테섭은 스타트 버튼
//	if(m_bTestServer)
//	{
//		if(PtInRect(&m_rtFocusStart, point))
//		{
//			if(!m_bFocusStart)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusStart = true;
//		}
//		else
//		{
//			if(m_bFocusStart)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusStart = false;
//		}
//	}
//	else if(m_bNetmarble == false)
//	{
//		if(PtInRect(&m_rtFocusBran, point))
//		{
//			if(!m_bFocusBran)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusBran = true;
//		}
//		else
//		{
//			if(m_bFocusBran)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusBran = false;
//		}
//
//		if(PtInRect(&m_rtFocusPeles, point))
//		{
//			if(!m_bFocusPeles)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusPeles = true;
//		}
//		else
//		{
//			if(m_bFocusPeles)
//			{
//				bRefresh = true;
////				SetRect(&refreshRect, STARTBACK_X, STARTBACK_Y, STARTBACK_X+m_nStartBack.cx, STARTBACK_Y+m_nStartBack.cy);
//			}
//			m_bFocusPeles = false;
//		}
//	}
	
	if(bRefresh)
	{
		InvalidateRect(&m_rtFocusExit, FALSE);
	}
	
	CDialog::OnMouseMove(nFlags, point);
}

void CNewUpdater3Dlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	bool bRefresh = false;
	// TODO: Add your message handler code here and/or call default
	if(m_bFocusExit)
	{
		if(!m_bPushExit)
			bRefresh = true;
		m_bPushExit = true;

	}
		
	// 넷마블이나 테섭은 스타트 버튼
//	if(m_bTestServer)
//	{
//		if(m_bFocusStart)
//			Connect(0);
//	}
//	else if(m_bNetmarble == false)
//	{
//		if(m_bFocusBran)
//			Connect(0);
//		else if(m_bFocusPeles)
//			Connect(1);
//	}
	if(bRefresh)
	{
		InvalidateRect(&m_rtFocusExit, FALSE);
	}
	CDialog::OnLButtonDown(nFlags, point);
}


void CNewUpdater3Dlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	if(m_bFocusExit && m_bPushExit)
		OnCancel();
//	Connect(m_nDimention);
	CDialog::OnLButtonUp(nFlags, point);
}

void SendBeginUpdate()
{
	CUBeginUpdate cuBeginUpdate;

	if (g_bHttpPatch)
	{
		cuBeginUpdate.setVersion( g_version + HTTP_PATCH_VERSION_PLUS );
		cuBeginUpdate.setGuildVersion( g_guildversion );
	}
	else
	{
		cuBeginUpdate.setVersion( g_version );
		cuBeginUpdate.setGuildVersion( g_guildversion );
	}

	g_pSocket->sendPacket( &cuBeginUpdate );
	g_pSocket->setPlayerStatus( UCPS_WAITING_FOR_UC_UPDATE_LIST );

}
