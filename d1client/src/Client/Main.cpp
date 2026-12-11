#include "Client_PCH.h"
#include "ContentsFilter.h"


//-----------------------------------------------------------------------------
// Client.cpp
//-----------------------------------------------------------------------------


#pragma warning(disable:4786)

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0500 /* version 5.0 */
#endif /* !_WIN32_WINNT */


#include "DebugInfo.h"


//-----------------------------------------------------------------------------
// Include files
//-----------------------------------------------------------------------------
#include <Windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <io.h>
#include <direct.h>
#include <time.h>
#include <crtdbg.h>
#include <string>
#include <process.h>
#include <sys/stat.h>
#include <cerrno>
#include "Client.h"
#include "GameObject.h"
#include "VS_UI.h"
#include "MMusic.h"
#include "UIDialog.h"
#include "MZLib.h"
#include <Commctrl.h>
#include "EffectSpriteTypeDef.h"
//#include "MFileDef.h"
#include "Properties.h"
#include "ServerInfo.h"
#include "MTestDef.h"
#include "Resource.h"
#include "UserInformation.h"
#include "MFileDef.h"
#include "SoundSetting.h"
#include "OperatorOption.h"

#if !__CONTENTS(__INTERNATIONAL_UI)
#	define __USE_CRASH_REPORT
#endif

#ifdef __USE_CRASH_REPORT
#ifdef	__BUGTRAP
#include "CrashReport/CrashReport.h"
#endif //__BUGTRAP
#endif

#if __CONTENTS(__CRYPT)
#include "Crypt.h"
#endif


//#define	new			DEBUG_NEW
//#define	UPDATER_FILENAME		"Updater.exe" 
#define DIRECTORY_UPDATE		"Update"

#ifndef OUTPUT_DEBUG
	#define	USE_UPDATER
#endif

#if defined(OUTPUT_DEBUG) && defined(__METROTECH_TEST__)
//	#define	__WM_OUTPUT_DEBUG__
#endif

#ifdef OUTPUT_DEBUG
	extern CRITICAL_SECTION		g_Lock;
#endif


DWORD				g_StartTime			= timeGetTime();
DWORD				g_EndTime			= g_StartTime;

extern int					g_Dimension;

char				g_CWD[_MAX_PATH];


extern char g_FutecIP[20];

extern unsigned int g_FutecPort;

extern BYTE g_macAddress[6];

extern DWORD g_double_click_time;
extern DWORD			g_dwVideoMemory;
extern bool g_bGoodFPS;
extern bool CheckMacScreenMode();
extern BOOL GetMacAddressFromSock();

const int			g_FrameGood			= 15;

//-----------------------------------------------------------------------------
// ProgressBar
//-----------------------------------------------------------------------------
bool g_bUseProgressBar = true;
HWND g_hWndProgress = NULL;
const int progressBarWidth = 300;
const int progressBarHeight = 40;


enum DARKEDEN_LANGUAGE
{
	DARKEDEN_KOREAN = 0,
	DARKEDEN_CHINESE,
	DARKEDEN_JAPANESE,
	DARKEDEN_ENGLISH,
	DARKEDEN_TAIWAN,
	
	DARKEDEN_LANGUAGE_MAX
};

struct NETMARBLE_INFO
{
	MString ID;
	MString Password;
	int WorldID;
	int ServerID;
	bool bGore;
};



// 2004, 7, 14, sobeit add start
struct REALSERVER_INFO
{
	REALSERVER_INFO() { bMode = false;WorldID = 0;}
	bool bMode;		// 0: ¼öµ¿Á¢¼Ó, 1:Á¤»óÁ¢¼Ó
	int WorldID;	// 0: ºê¶õ, 1: Æç·¹½º
	MString ID;		// id
	MString Key;	// Key
};
// 2004, 7, 14, sobeit add end

//-----------------------------------------------------------------------
// Get Futec Address [Futec¼öÁ¤]
//-----------------------------------------------------------------------
// DarkEden.exe Futec(IP:Port)
//              01234567890123
//-----------------------------------------------------------------------
bool
GetFutecAddress(const char* pStr)
{
	const char * pFutecStr = strstr(pStr, "Futec");
	const char * pLeftParen = strchr(pStr, '(');
	const char * pSeperator = strchr(pStr, ':');
	const char * pRightParen = strchr(pStr, ')');

	if (pFutecStr==NULL
		|| pLeftParen==NULL
		|| pSeperator==NULL
		|| pRightParen==NULL
		|| !(pFutecStr < pLeftParen 
			&& pLeftParen < pSeperator
			&& pSeperator < pRightParen))
		return false;

	char str[20];

	strncpy( g_FutecIP, pLeftParen+1, pSeperator-(pLeftParen+1) );
	strncpy( str, pSeperator+1, pRightParen-(pSeperator+1) );
	g_FutecPort = atoi(str);

	return true;
}

//----------------------------------------------------------
// ÇØ»óµµ Á¤º¸¸¦ ·Îµå/¼¼ÀÌºêÇÑ´Ù.
//----------------------------------------------------------
void InitResolutionConfig()
{
	int		nResolutionX, nResolutionY;
	try
	{
		Properties ResolutionConfig;
		std::string str = g_pFileDef->getProperty("FILE_INFO_RESOLUTION");
		ResolutionConfig.load(str.c_str());

		nResolutionX	= ResolutionConfig.getPropertyInt("ResolutionX");
		nResolutionY	= ResolutionConfig.getPropertyInt("ResolutionY");
	}
	catch (...)	// ÆÄÀÏÀÌ ¾ø´Â °æ¿ì
	{
		nResolutionX = 1024;
		nResolutionY = 768;
	}

	// VS_UI¿Í Client Àü¿ª¿¡¼­ »ç¿ëµÉ Á¤º¸¸¦ ¼¼ÆÃ
	// g_pUserInformation->IsResolution1024	= ( nResolutionX == 1024 );
	g_pUserInformation->iResolution_x		= nResolutionX;
	g_pUserInformation->iResolution_y		= nResolutionY;
}


bool ParsingRealServer(const char* pCommandLine, int Dimention, REALSERVER_INFO &info)
{
	if( pCommandLine == NULL )
		return false;
	
	char szTemp[4096];
	if(strlen(pCommandLine) < 16)
		return false;

	const char *pString = strchr(pCommandLine, ' ');
	if(pString == NULL)
	{
		return false;
	}
	
	strcpy(szTemp, pString+1);
	
	int argcnt = 0;
	char* token = NULL;
	//ÇØ´ç ¹®ÀÚ¿­À» 32¹ÙÀÌÆ®·Î ´Ã¸®¸é¼­ NULL¹®ÀÚ ´©¶ôÀÌ »ý±âÁö ¾Êµµ·Ï +1 ÇØÁØ´Ù.
	char arg2[4][32+1];
	argcnt = 0;

	token = strtok(szTemp, "|");
	if(NULL == token)
		return false;
	while(token && argcnt < 4)
	{
		strcpy(arg2[argcnt], token);
		argcnt++;
		token = strtok(NULL, "|");
	//	if(NULL == token)
	//		return false;
	}
	// mode|demention|ID|key
	info.bMode = atoi(arg2[0])?1:0;
	info.WorldID = atoi(arg2[1]);
	info.ID = arg2[2];
	info.Key = arg2[3];
	
	return true;
}

static bool ReadDarkEdenLanguage(const char* line, DARKEDEN_LANGUAGE& language)
{
	int value = 0;
	if (sscanf(line, "LANGUAGE %d", &value) != 1 ||
		value < DARKEDEN_KOREAN || value >= DARKEDEN_LANGUAGE_MAX)
		return false;

	language = static_cast<DARKEDEN_LANGUAGE>(value);
	return true;
}

DARKEDEN_LANGUAGE CheckDarkEdenLanguage()
{
	// Language Á¤º¸´Â DATA\INFO\Infodata.rpk ¿¡ µé¾îÀÖ´Ù.

	CRarFile rarfile;
	
	if( g_pFileDef == NULL )
		return DARKEDEN_KOREAN;

	const std::string languageFile = g_pFileDef->getProperty("FILE_LANGUAGE_INFO");
	const std::string loosePath = "Data\\Info\\" + languageFile;
	DARKEDEN_LANGUAGE language = DARKEDEN_KOREAN;
	std::ifstream configuration(loosePath.c_str());
	std::string line;
	while (std::getline(configuration, line))
		if (ReadDarkEdenLanguage(line.c_str(), language))
			return language;

	rarfile.SetRAR(g_pFileDef->getProperty("FILE_INFO_DATA").c_str(), RPK_PASSWORD);
	rarfile.Open(languageFile.c_str());

	if( !rarfile.IsSet() )
		return DARKEDEN_KOREAN;

	char szLine[512];
	while (rarfile.GetString(szLine, sizeof(szLine)))
		if (ReadDarkEdenLanguage(szLine, language))
			break;

	rarfile.Release();
	return language;
}


//-----------------------------------------------------------------------------
// Name: WindowProc()
// Desc: The Main Window Procedure
//-----------------------------------------------------------------------------
LRESULT __stdcall WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	//MINMAXINFO      *pMinMax;

    switch (message)
    {
	// zzi	-  20071010 ÇÑ±ÛÀÔ·Â °­Á¦ Â÷´Ü.
	//			IME ¸ðµå º¯È­ ¸Þ¼¼Áö¸¦ ¹Þ¾Æ¼­~~~ °­Á¦·Î.. NONCONVERSION ½ÃÄÑº¸¾Ò´Ù.
	//		¼öÁ¤ÇÏ±â Àü¿¡´Â WM_IME_NOTIFY Ã³¸® case¹®ÀÌ ÁÖ¼®À¸·Î Ã³¸®µÇ¾î ÀÖ¾úÀ¸¸ç, ³»¿ëÀº ¾ø¾ú´Ù. 
#if !__CONTENTS (__LANGUAGE_CHANGE)
	case WM_IME_NOTIFY:
		{
			if ((DWORD)wParam == IMN_SETCONVERSIONMODE )
			{
				HIMC hImc = ImmGetContext( hWnd );
				if (hImc)
				{
					// Get current IME status
					DWORD dwConvMode, dwSentMode;
					ImmGetConversionStatus( hImc, &dwConvMode, &dwSentMode );
					// notify ime mode change
					bool nativeMode = ((dwConvMode & IME_CMODE_NATIVE) != 0);
					
//					if( nativeMode )
//						dwConvMode |= IME_CMODE_NATIVE;
//					else
//						dwConvMode &= ~IME_CMODE_NATIVE;

					dwConvMode = IME_CMODE_NOCONVERSION;

					ImmSetConversionStatus( hImc, dwConvMode, dwSentMode );
					// Release input context
					ImmReleaseContext(hWnd,hImc);
				}
			}
		}
		return 0;
#endif
		//---------------------------------------------------------------
		//
		//						MM_MCINOTIFY
		//
		//---------------------------------------------------------------
		case MM_MCINOTIFY :
		{
			// Mid°¡ ´Ù ¿¬ÁÖµÇ¾ú´Ù´Â ¸»ÀÌ´Ù.
			if (wParam==MCI_NOTIFY_SUCCESSFUL)
			{
				// Opening µ¿¿µ»óÀÌ ³¡³­ °æ¿ì
				if (g_pAvi!=NULL && (DWORD)lParam==g_pAvi->dwID) 
				{ 
					g_pAvi->bEndFlag=true; 
					g_pAvi->Close(); 

					// Login È­¸éÀ¸·Î...
					SetMode( MODE_MAINMENU );
				}				
				// À½¾Ç ¿¬ÁÖ°¡ ³¡³­ °æ¿ì
				else
				{
					/*
					// ¹Ýº¹ ¿¬ÁÖ ¾ÈÇÑ´Ù.
					if (g_pUserOption->PlayMusic)//g_Music.IsPause())	// °ú¿¬ ÇÊ¿äÇÒ±î.. - -;
					{
						if (g_pUserOption->PlayWaveMusic)
						{
							g_pDXSoundStream->Play( FALSE );
						}
						else
						{
							g_Music.RePlay();						
						}
					}
					*/
					//else
					//{
						// ¹Ýº¹ÇØ¼­ ¿¬ÁÖÇÑ´Ù.
					//	g_Music.RePlay();
					//}
//					if(g_pMP3->IsLoop())
//						g_pMP3->Play(true);
				}
			}
		}
		return 0L;

		//---------------------------------------------------------------
		//
		//	WM_SYSCOMMAND
		// 
		//---------------------------------------------------------------
		case WM_SYSCOMMAND:
            // Prevent moving/sizing and power loss in fullscreen mode
            switch( wParam )
            {
				case SC_HOTKEY:
				case SC_KEYMENU:
				case SC_TASKLIST:
#if !defined(OUTPUT_DEBUG) && !defined(__DEBUG_OUTPUT__)
				case SC_PREVWINDOW:
				case SC_NEXTWINDOW:
#endif
					return 1;

				case SC_CLOSE:
				case SC_MOVE:
                case SC_SIZE:
                case SC_MAXIMIZE:
                case SC_MONITORPOWER:
				case SC_SCREENSAVE :
                    if( CDirectDraw::IsFullscreen() )
                        return 1;
                    break;
            }
        break;//return 0L;


		//---------------------------------------------------------------
		//
		//							WM_ACTIVATE
		//
		//---------------------------------------------------------------
		/*
		case WM_ACTIVATE :		
		{
			#ifdef __WM_OUTPUT_DEBUG__
					DEBUG_ADD("[WM_ACTIVATE]");
			#endif

					/*
			//WORD fActive = LOWORD(wParam);           // activation flag 
			//BOOL fMinimized = (BOOL) HIWORD(wParam); // minimized flag 

			// activeµÆ°í minimized°¡ ¾Æ´Ñ »óÅÂ°¡ ActiveGameÀÌ´ç..
			//BOOL bActive = (fActive==WA_ACTIVE) || (fActive==WA_CLICKACTIVE);
			//				//&& !fMinimized;

			//g_double_click_time = GetDoubleClickTime();

			//if (g_bActiveApp)
			{
			//	CheckActivate(bActive);
			
			//	g_bActiveGame = bActive;			
			}			
		
			BOOL bActive = (wParam == WA_ACTIVE) || (wParam == WA_CLICKACTIVE);        
			
			if (g_pDXInput!=NULL)
			{
				// acquire
				g_pDXInput->SetAcquire(bActive);
				
				// ÀÔ·ÂÀ» ÃÊ±âÈ­ÇÑ´Ù.
				g_pDXInput->Clear();
			}
		}
		break;//return 0L;
		*/

		//---------------------------------------------------------------
		//
		//							WM_ACTIVATEAPP
		//
		//---------------------------------------------------------------
		///*
//		case WM_ACTIVATE :
		case WM_ACTIVATEAPP :
		{
			#ifdef __WM_OUTPUT_DEBUG__
					DEBUG_ADD("[WM_ACTIVATEAPP]");
			#endif

            // Pause if minimized or not the top window
			//WORD fActive = LOWORD(wParam);
			//WORD fMinimized = (BOOL) HIWORD(wParam); 
            //g_bActiveGame = (fActive == WA_ACTIVE) || (fActive == WA_CLICKACTIVE);

			g_double_click_time = GetDoubleClickTime();

			BOOL bActiveGame = (BOOL)wParam;

			//if (g_bActiveApp)
			{
				CheckActivate(bActiveGame);
				// 
				g_bActiveGame = bActiveGame;
			}

			gC_vs_ui.CloseGameMenu();
		}
        break;//return 0L;
		//*/

		/*
		case WM_SIZE :
		{
			BOOL bActive;

			// Check to see if we are losing our window...
            if( SIZE_MAXHIDE==wParam || SIZE_MINIMIZED==wParam )
                bActive = FALSE;
            else
                bActive = TRUE;

            g_double_click_time = GetDoubleClickTime();

			if (g_bActiveApp)
			{
				CheckActivate(bActive);
			
				g_bActiveGame = bActive;			
			}
		}
		break;
		*/
		
		//---------------------------------------------------------------
		//
		//							WM_SIZE
		//
		//---------------------------------------------------------------
		//case WM_SIZE:
            // Check to see if we are losing our window...
            //if (SIZE_MAXHIDE==wParam || SIZE_MINIMIZED==wParam)
              //  g_bActiveGame = FALSE;
            //else
              //  g_bActiveGame = TRUE;
        //return 0L;
		
		//---------------------------------------------------------------
		//
		//							WM_DESTROY
		//
		//---------------------------------------------------------------
        case WM_DESTROY:
            // Clean up and close the app            
            PostQuitMessage(0);
        return 0L;

		case WM_GETMINMAXINFO:
		{
            // Fix the size of the window to 640x480 (client size)
			MINMAXINFO* pMinMax = (MINMAXINFO *)lParam;
			
			//if( g_pUserInformation->IsResolution1024 )
			//{
				pMinMax->ptMinTrackSize.x = SURFACE_WIDTH+GetSystemMetrics(SM_CXSIZEFRAME)*2;
				pMinMax->ptMinTrackSize.y = SURFACE_HEIGHT+GetSystemMetrics(SM_CYSIZEFRAME)*2
											   +GetSystemMetrics(SM_CYMENU);
			//}
			//else
			//{
			//	pMinMax->ptMinTrackSize.x = 800+GetSystemMetrics(SM_CXSIZEFRAME)*2;
			//	pMinMax->ptMinTrackSize.y = 600+GetSystemMetrics(SM_CYSIZEFRAME)*2
			//		                           +GetSystemMetrics(SM_CYMENU);
			//}
            pMinMax->ptMaxTrackSize.x = pMinMax->ptMinTrackSize.x;
            pMinMax->ptMaxTrackSize.y = pMinMax->ptMinTrackSize.y;
		}
        break;
		
		/*
		case WM_PAINT:
			if (g_bActiveApp)
				CDirectDraw::OnPaint();
			return 0L;
		*/
	
		//---------------------------------------------------------------
		//
		//							WM_MOVE
		//
		//---------------------------------------------------------------
		case WM_MOVE :			
			if (g_bActiveApp && !CDirectDraw::IsFullscreen())
				CDirectDraw::OnMove();
		break;

		/*
		case WM_MOUSEMOVE :		
			//fwKeys = wParam;        // key flags 
			//g_x = LOWORD(lParam);  // horizontal position of cursor 
			//g_y = HIWORD(lParam);  // vertical position of cursor 
			
			return 0L;
		*/

		//---------------------------------------------------------------
		//
		//							WM_KEYDOWN
		//
		//---------------------------------------------------------------
        case WM_KEYDOWN:
			#ifdef __WM_OUTPUT_DEBUG__
				DEBUG_ADD("[WM_KEYDOWN]");
			#endif

			if (g_Mode==MODE_OPENING)
			{
				// OpeningÀ» ³¡³½´Ù.
				if (wParam==VK_ESCAPE || wParam==VK_RETURN || wParam==VK_SPACE)
				{	
					if (g_pAvi!=NULL)
					{
						g_pAvi->Close();
					}
					SetMode( MODE_MAINMENU );					
				}
				return 0L;
			}

			gC_vs_ui.KeyboardControl(message, wParam, lParam);
            // Handle any non-accelerated key commands

			switch (wParam)
			{
				//-----------------------------------------------
				// Screen Shot
				//-----------------------------------------------
				case VK_SCROLL :	

					if (!g_pOperatorOption->bSlideScreenShot)
					{
						MakeScreenShot();
					}

// 					#ifdef OUTPUT_DEBUG
// 						if (!g_pOperatorOption->bSlideScreenShot)
// 						{
// 							MakeScreenShot();
// 						}
// 					#else
// 						MakeScreenShot();
// 					#endif
					
				return 0L;
				//case VK_F11 : 
				//		g_UpdateDelay = (g_UpdateDelay==1)? DELAY_UPDATE_GAME : 1;
				//		return 0L;

				//-----------------------------------------------
				// Toggle Music
				//-----------------------------------------------
				/*
				case VK_F3 :
					//if (g_Music.IsPlay())
					if (g_DXMusic.IsPlay())
					{
						//g_Music.Pause();
						g_DXMusic.Pause();
					}
					else
					{						
						//g_Music.Resume();
						g_DXMusic.Resume();
					}										
				return 0L;
				*/

				//-----------------------------------------------
				// Volume Á¶Àý
				//-----------------------------------------------
				/*
				case VK_F5 :
					{
						g_pMasterVolume->SetCurrentVolume(
								g_pMasterVolume->GetCurrentVolume() - 0x1000
							);
					}
					//if (g_pPlayer->IsExistAddon(MCreatureWear::ADDON_COAT))
					//	g_pPlayer->SetAddonNULL(MCreatureWear::ADDON_COAT); 
					//else g_pPlayer->SetAddon(MCreatureWear::ADDON_COAT, 0);						

				
				return 0L;
	
				case VK_F6 :		
					{
						//g_DXMusic.AddVolume( 0xF000 );
						g_pMasterVolume->SetCurrentVolume(
								g_pMasterVolume->GetCurrentVolume() + 0x1000
							);
					}
					//if (g_pPlayer->IsExistAddon(MCreatureWear::ADDON_TROUSER))
					//	g_pPlayer->SetAddonNULL(MCreatureWear::ADDON_TROUSER); 
					//else g_pPlayer->SetAddon(MCreatureWear::ADDON_TROUSER, 1);
				return 0L;
				*/

				//-----------------------------------------------
				//
				//				Debug Mode ¿ë
				//
				//-----------------------------------------------
				#if defined(OUTPUT_DEBUG)
				
					case VK_PAUSE :
						g_bActiveApp = !g_bActiveApp;					

						if(g_bActiveApp)
						{
							g_lGameRunBreakTime	= timeGetTime() - g_CurrentTime;
						}

					return 0L;

					//-----------------------------------------------
					// Toggle ActiveMode
					//-----------------------------------------------
					//case VK_F1 :
					//	g_bActiveApp = !g_bActiveApp;
					//	return 0L;	

					//-----------------------------------------------
					// ¿òÁ÷ÀÌ´Â ¹æ¹ý ¼³Á¤
					//-----------------------------------------------
					/*
					case VK_F2 :
					{					
						if (g_pPlayer->IsStop())
						{
							// ¿òÁ÷ÀÌ´Â ÇüÅÂ ¹Ù²Ù±â
							//if (g_pPlayer->GetMoveDevice()==MCreature::MOVE_DEVICE_NULL)
							//{
							//	g_pPlayer->SetMoveDevice( MCreature::MOVE_DEVICE_MOTOR1 );
							//}/
							//else
							//{
								//g_pPlayer->SetMoveDevice( MCreature::MOVE_DEVICE_NULL );
							//}
						
							g_pPlayer->SetAction( ACTION_STAND );

							int type = g_pPlayer->GetCreatureType();

							type++;

							if (type==g_CreatureTable.GetSize())
							{							
								g_pPlayer->SetCreatureType( 0 );
							}
							else
							{
								g_pPlayer->SetCreatureType( type );
							}

							// ³²ÀÚ Slayer
							if (g_pPlayer->GetCreatureType()==0)
							{
								g_pPlayer->RemoveAddon( ADDON_COAT );	
								g_pPlayer->RemoveAddon( ADDON_TROUSER );

								MCoat		coat1;	
								MTrouser	trouser1;	

								coat1.SetItemType( 0 ); coat1.SetItemOption( 0 );
								trouser1.SetItemType( 0 ); trouser1.SetItemOption( 0 );

								g_pPlayer->SetAddonHair(ADDONID_HAIR1_MALE, 0);		// type, color
								g_pPlayer->SetAddonItem( &coat1 );	
								g_pPlayer->SetAddonItem( &trouser1 );
							}
							else if (g_pPlayer->GetCreatureType()==1)
							{
								g_pPlayer->RemoveAddon( ADDON_COAT );	
								g_pPlayer->RemoveAddon( ADDON_TROUSER );

								MCoat		coat1;	
								MTrouser	trouser1;	

								coat1.SetItemType( 0 ); coat1.SetItemOption( 0 );
								trouser1.SetItemType( 0 ); trouser1.SetItemOption( 0 );

								g_pPlayer->SetAddonHair(ADDONID_HAIR1_FEMALE, 0);		// type, 

color
								g_pPlayer->SetAddonItem( &coat1 );	
								g_pPlayer->SetAddonItem( &trouser1 );
							}
							else
							{
								g_pPlayer->RemoveAddon( ADDON_COAT );	
								g_pPlayer->RemoveAddon( ADDON_TROUSER );
							}
							

							// ¹øÂ½~~
							g_pTopView->SetFadeStart(1, 31, 10,  31,0,0);
						}							
					}		
					return 0L;
					*/		

					
					/*
					case VK_F7 :
						//{
						//	pWaveVolume->SetCurrentVolume(
						//			pWaveVolume->GetCurrentVolume() - 0x1000
						//		);
						//}
						//if (g_pPlayer->IsExistAddon(MCreatureWear::ADDON_SHOES))
							//g_pPlayer->SetAddonNULL(MCreatureWear::ADDON_SHOES); 
						//else g_pPlayer->SetAddon(MCreatureWear::ADDON_SHOES, 2);					
						
						// °ø°Ý ¸ðµå ÀüÈ¯
						if (g_pPlayer->IsAttackModeAggress())
						{
							g_pPlayer->SetAttackModePeace();
						}
						else if (g_pPlayer->IsAttackModePeace())
						{
							g_pPlayer->SetAttackModeNormal();
						}
						else if (g_pPlayer->IsAttackModeNormal())
						{
							g_pPlayer->SetAttackModeAggress();
						}

					return 0L;
					*/

					/*
					case VK_F8 :
					{
						//{
							////g_DXMusic.AddVolume( 0xF000 );
							//pWaveVolume->SetCurrentVolume(
									//pWaveVolume->GetCurrentVolume() + 0x1000
								//);
						//}
						//if (g_pPlayer->IsExistAddon(MCreatureWear::ADDON_HELM))
						//	g_pPlayer->SetAddonNULL(MCreatureWear::ADDON_HELM); 
						//else g_pPlayer->SetAddon(MCreatureWear::ADDON_HELM, 3);
						static int a = 0;

						if (a==0)
						{
							gC_vs_ui.ChangeToVampireInterface();
							a = 1;
						}
						else
						{
							gC_vs_ui.ChangeToSlayerInterface();
							a = 0;
						}
					}
					return 0L;					
					*/

					//-----------------------------------------------
					// Frame Fixing
					//-----------------------------------------------
					case VK_F11 : 
						#if defined(_DEBUG)
							if (g_pDXInput->KeyDown(DIK_LCONTROL) || g_pDXInput->KeyDown(DIK_RCONTROL))
							{
								g_UpdateDelay = (g_UpdateDelay==1)? DELAY_UPDATE_GAME : 1;
							}
						#endif
						return 0L;

					//-----------------------------------------------
					// debug ¸Þ¼¼Áö
					//-----------------------------------------------
					case VK_F12 : 
						g_bPutMessage = !g_bPutMessage;
						return 0L;				
					
					//-----------------------------------------------
					// Debug Message Ã»¼Ò~ÇÏ±â
					//-----------------------------------------------
					case VK_DELETE :
						{
							#ifdef	OUTPUT_DEBUG
								if (g_pDebugMessage!=NULL)
										g_pDebugMessage->Clear();
							#endif
						}
						return 0L;						

				#endif
			}		
			
		return 0L; 
// 		case WM_TIMER :			
// 			//for (loop = 0; loop < STREAM_MAX; ++loop)
// //					if (g_pOGG[loop] ) 
// #ifndef __USE_MP3__
// 			if( g_DXSound.IsInit() && g_pOGG != NULL )
// 				g_pOGG->streamUpdate (g_pOGG);
// #endif
// 			break;

		//---------------------------------------------------------------
		//
		//							WM_CHAR
		//
		//---------------------------------------------------------------
		case WM_CHAR :
		{
			#ifdef __WM_OUTPUT_DEBUG__
				DEBUG_ADD("[WM_CHAR]");
			#endif

			/*
			{
				std::ofstream file("inputtest.txt", ios::app);
				file << "input!" << (char)wParam << endl;
				file.close();
			}
			*/
			gC_vs_ui.KeyboardControl(message, wParam, lParam);


			#ifdef __WM_OUTPUT_DEBUG__
				DEBUG_ADD("UI KeyCtrl OK");
			#endif

			TCHAR ch = (TCHAR)wParam;    // character code 	
			
			//switch (ch)
			//{
			//	case '`' : g_bDrawMinimap = !g_bDrawMinimap;
			//	return 0L;
			//}

			#if defined(OUTPUT_DEBUG) && defined(_DEBUG)
				if (g_Mode==MODE_GAME)
				switch (ch)
				{					
					///*
					case '5' :
					{
						/*
						for (int i=0; i<g_MaxNPC; i++)
						{
							MCreature* pCreature = g_pZone->GetCreature(1000+i);
							if (pCreature != NULL)
							{
								if (pCreature->IsDead())
								{
									pCreature->SetAlive();
								}
								else
								{
									pCreature->SetDead();
								}
							}
						}
						*/
						if (g_pDXInput->KeyDown(DIK_LCONTROL) || g_pDXInput->KeyDown(DIK_RCONTROL) )
						{
							if (g_pPlayer->IsDead())
							{						
								g_pPlayer->SetAlive();
								g_pTopView->SetFadeEnd();
							}
							else
							{
								// Á×Àº °æ¿ì..
								g_pPlayer->SetDead();						
							}
						}
					}
					return 0L;
					//*/

					// [ TEST CODE ]
					case '/' :
					{
						// »óÅÂ º¯°æ
						/*
						int newHP = g_pPlayer->GetHP() - 5;
						int newMP = g_pPlayer->GetMP() - 3;

						if (newHP < 0) newHP = 0;
						if (newMP < 0) newMP = 0;

						MStatus* pStatus = new MStatus;
						pStatus->SetStatus(MODIFY_HP, newHP);
						pStatus->SetStatus(MODIFY_MP, newMP);
						
						// UIº¯°æ					
						gC_vs_ui.SetHP(newHP, 100);
						gC_vs_ui.SetMP(newMP, 100);

						// °á°ú¿¡ HP°¡ º¯ÇÏµµ·Ï ¼³Á¤
						MActionResult *pResult = new MActionResult;					
						pResult->Add( new MActionResultNodeChangeStatus(g_pPlayer->GetID(), pStatus) );

						// °á°ú Action µî·Ï
						//g_pPlayer->PacketSpecialActionResult( SKILL_ATTACK_MELEE );
						g_pPlayer->PacketSpecialActionResult( RESULT_VAMPIRE_DIE );

						// °á°ú ³»¿ë µî·Ï(effectID°¡ ÀÖ¾î¾ß µÇ´Âµ¥..)
						g_pPlayer->PacketAddActionResult(0, pResult);					
						
						
						//switch (rand()%6)
						//{
						//	case 0 : g_pPlayer->SetChatString("huk!"); break;
						//	case 1 : g_pPlayer->SetChatString("kek!"); break;
						//	case 2 : g_pPlayer->SetChatString("uk!"); break;
						//	case 3 : g_pPlayer->SetChatString("-_-!"); break;
						//	case 4 : g_pPlayer->SetChatString("!!!"); break;
						//	case 5 : g_pPlayer->SetChatString("*_*;"); break;
						//}	
						*/
					}
					return 0L;
					//*/

					// »ìÂ¦ ºÓ°Ô º¯ÇÏ±â
					case '6' :
					{
						g_pTopView->SetFadeStart(25, 31, 2, 31,0,0);					
					}
					break;

					// ¹ø°³
					case '7' :
					{
						SetLightning(rand()%4*500+500);					
					}
					break;
					

					case '.' :
					{
						do {
							int newActionInfo;
							
							if (g_pPlayer->GetSpecialActionInfo()==ACTIONINFO_NULL)
							{
								newActionInfo = MAGIC_LIGHT;
							}
							else
							{
								newActionInfo = g_pPlayer->GetSpecialActionInfo()+1;
							}

							if (newActionInfo >= (*g_pActionInfoTable).GetMinResultActionInfo())
								newActionInfo = 0;

							int maxPlayerAction = g_pPlayer->GetActionMax();
							int newActionInfoAction = (*g_pActionInfoTable)[newActionInfo].GetAction();
							
							g_pPlayer->SetSpecialActionInfo( newActionInfo );

							// player¿¡ ÀÖ´Â actionÀÎ °æ¿ì..
							if (newActionInfoAction <= maxPlayerAction)
								break;
						} while (1);					
					}
					return 0L;

					case ',' :
					{
						do {
							int newActionInfo;
							
							if (g_pPlayer->GetSpecialActionInfo()==ACTIONINFO_NULL)
							{
								newActionInfo = MAGIC_LIGHT;
							}
							else
							{
								newActionInfo = g_pPlayer->GetSpecialActionInfo()-1;
							}

							if (newActionInfo < 0)
								newActionInfo = (*g_pActionInfoTable).GetMinResultActionInfo() - 1;

							int maxPlayerAction = g_pPlayer->GetActionMax();
							int newActionInfoAction = (*g_pActionInfoTable)[newActionInfo].GetAction();
							
							g_pPlayer->SetSpecialActionInfo( newActionInfo );

							// player¿¡ ÀÖ´Â actionÀÎ °æ¿ì..
							if (newActionInfoAction <= maxPlayerAction)
								break;
						} while (1);
					}
					return 0L;
					case 'L' :
						g_pPlayer->AddEffectStatus(EFFECTSTATUS_SHRINE_SHIELD,0xffff);
						return 0L;			
						
				}					
			#endif
		}
		return 0L;	
				

		/*
        case WM_SETCURSOR:
            // Turn off the cursor since this is a full-screen app
            //if (CDirectDraw::IsActive() )//&& CDirectDraw::IsFullscreen())
			{
				//SetCursor(LoadCursor(NULL, IDC_ARROW));
				//SetCursor(LoadCursorFromFile("Cursor2.cur"));
				//SetCursor(LoadCursor(g_hInstance, MAKEINTRESOURCE(IDC_MYCROSS)));			
				
				//SetCursor(LoadCursorFromFile("Mono.cur"));
				//SetCursor( LoadCursor(g_hInstance, MAKEINTRESOURCE(IDC_TEST)) );

				//SetCursor( LoadIcon(NULL, IDI_ERROR) );

				SetCursor(NULL);
				
				SetCapture(g_hWnd);
			}
            return TRUE;
		*/		
		// `ÇÑ±ÛÀÔ·Â½Ã IMEÇ¥½Ã°¡ ³ª¿ÀÁö ¸øÇÏµµ·Ï ÇÑ´Ù.
		//

		//---------------------------------------------------------------
		//
		//				WM_KEYUP
		//				WM_IME_COMPOSITION
		//				WM_IME_STARTCOMPOSITION
		//				WM_IME_ENDCOMPOSITION
		//
		//---------------------------------------------------------------
		case WM_KEYUP:
		 case WM_IME_COMPOSITION:
		 case WM_IME_STARTCOMPOSITION:
		 case WM_IME_ENDCOMPOSITION:
			 
			#ifdef __WM_OUTPUT_DEBUG__
				switch (message)
				{
					case WM_KEYUP:
						DEBUG_ADD("[WM_KEYUP]");
					break;

					 case WM_IME_COMPOSITION:
						 DEBUG_ADD("[WM_IME_COMPOSITION]");
					break;

					 case WM_IME_STARTCOMPOSITION:
						 DEBUG_ADD("[WM_IME_STARTCOMPOSITION]");
					break;

					 case WM_IME_ENDCOMPOSITION:
						 DEBUG_ADD("[WM_IME_ENDCOMPOSITION]");
					break;
				}	
			#endif

				if(((wParam == 244  || wParam == 243 || wParam == 240)  &&  message == 257)  ||
					((wParam == 256)  &&  message == 257) ||
					((wParam == 28)  &&  message == 257  && !gC_ci->IsEngInput() && gC_ci->IsJapanese()))
				{
					if(wParam == 240 || wParam == 28)
					{
						gC_ci->SetComposion(false) ; 
					}
					bool	bComposion = gC_ci->GetComposion() ; 
					gC_ci->SetComposion(!bComposion) ; 
				} 

			gC_vs_ui.KeyboardControl(message, wParam, lParam);

			#ifdef __WM_OUTPUT_DEBUG__
				DEBUG_ADD("[WM_IME_....] OK");
			#endif

			if (message == WM_IME_STARTCOMPOSITION)
				return 0;

			break; // ! break!!!!

    }

	#ifdef __WM_OUTPUT_DEBUG__
		DEBUG_ADD("[WM_....]");
	#endif

    return DefWindowProc(hWnd, message, wParam, lParam);
}

//-----------------------------------------------------------------------------
// Name: InitApp()
// Desc: Do work required for every instance of the application:
//          Create the window, initialize data
//-----------------------------------------------------------------------------
BOOL
InitApp(int nCmdShow)
{
	WNDCLASS                    wc;

    // Set up and register window class
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc.lpfnWndProc = WindowProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = g_hInstance;
    wc.hIcon = LoadIcon(g_hInstance, MAKEINTRESOURCE(IDI_DARKEDEN));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH )GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;//NAME;
    wc.lpszClassName = PROGRAM_NAME;
    RegisterClass(&wc);
	
	// Calculate the proper size for the window given a client of 640x480
    int cx,cy;	
	DWORD style = 0;
	DWORD exStyle = 0;

#ifdef __WEB_BROWSER__
	CoInitialize(NULL);
	if (HRESULT hr = FAILED(CoCreateInstance(CLSID_InternetExplorer,NULL,
			CLSCTX_LOCAL_SERVER, IID_IWebBrowser2,(LPVOID*)&g_pWebBrowser))) 
		{
			MessageBox(NULL, "IWebBrowser2 Create failed", "ERROR", MB_OK);
			return FALSE;
		}
#endif

	
	memset( g_macAddress, 0, 6*sizeof(BYTE) );
	//if(GetMacAddressFromSock())

	// MacAddress Operator Check
	if(GetMacAddressFromNetBIOS(g_macAddress))
	{
		bool bMacAddressCheck = CheckMacScreenMode();
		g_pUserInformation->attrOperator.SetAttr(OPERATORTYPE_MACADDRESS, bMacAddressCheck);
	}

	// RelaseLog Operator Check
#if defined(OUTPUT_DEBUG) || defined(_DEBUG) || defined(__DEBUG_OUTPUT__)
	bool bReleaseLogCheck = true;
	g_pUserInformation->attrOperator.SetAttr(OPERATORTYPE_RELEASELOG, bReleaseLogCheck);
#endif

	g_bFullScreen = false;

// 2004, 8, 27, sobeit add end - mac address Ã¼Å© ¹×, mac screen mode Ã¼Å©
	if (g_bFullScreen)
	{
		exStyle = WS_EX_TOPMOST;// | WS_EX_APPWINDOW;
		//style = WS_POPUP;
		style = WS_POPUP|WS_CLIPCHILDREN;
	//	style = WS_POPUP|WS_CLIPCHILDREN| WS_CLIPSIBLINGS;
		cx = GetSystemMetrics(SM_CXSCREEN);
		cy = GetSystemMetrics(SM_CYSCREEN);				  
	}
	else
	{
		// 16ºñÆ® ¸ðµå·Î È­¸é ÀüÈ¯
		//*
		DEVMODE devModeScreen;
		memset( &devModeScreen, 0, sizeof(devModeScreen));
		devModeScreen.dmSize		= sizeof(DEVMODE);
		devModeScreen.dmFields		= DM_BITSPERPEL;
		devModeScreen.dmPelsWidth = SURFACE_WIDTH;
		devModeScreen.dmPanningHeight = SURFACE_HEIGHT;
		devModeScreen.dmBitsPerPel	= 16;
		
		LONG retCode = ChangeDisplaySettings(&devModeScreen, CDS_TEST);
		if (retCode == DISP_CHANGE_SUCCESSFUL) {
			ChangeDisplaySettings(&devModeScreen, 0);
		}
		else {
			
		}
		//*/
		
		exStyle = WS_EX_APPWINDOW;
		style = (WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN) & ~WS_MAXIMIZEBOX;
		RECT windowRect = {0, 0, SURFACE_WIDTH, SURFACE_HEIGHT};
		if (!AdjustWindowRectEx(&windowRect, style, FALSE, exStyle))
			return FALSE;
		cx = windowRect.right - windowRect.left;
		cy = windowRect.bottom - windowRect.top;
	}

	// Create a window
    g_hWnd = CreateWindowEx(exStyle,//0,
                          PROGRAM_NAME,
                          PROGRAM_TITLE,
						  style,
                          CW_USEDEFAULT,
                          CW_USEDEFAULT,
						  cx,
						  cy,
                          NULL,
                          NULL,
                          g_hInstance,
                          NULL);

    if (!g_hWnd)
	{
        return FALSE;
	}

	SetCursor(NULL);
	ShowCursor( FALSE );

	// window¸¦ º¸¿©ÁØ´Ù.
	ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);
    SetFocus(g_hWnd);

	//---------------------------------------------------
	// Init Game
	//---------------------------------------------------
	return InitGame();
}


void SaveResolutionConfig()
{
	if(g_pUserOption)
	{
		std::string str = g_pFileDef->getProperty("FILE_INFO_RESOLUTION");
		std::ofstream file(str.c_str());
		if(file.is_open())
		{
			file << "ResolutionX: " << g_pUserInformation->iResolution_x << std::endl;
			file << "ResolutionY: " << g_pUserInformation->iResolution_y << std::endl;
		}
	}
}


//-----------------------------------------------------------------------------
// Init Config
//-----------------------------------------------------------------------------
BOOL
InitClientConfig()
{
	// Debug Message
	DEBUG_ADD("[ InitGame ]  ClientConfig");
	
	//---------------------------------------------------------------------
	// ¸Þ¸ð¸® Àâ±â
	//---------------------------------------------------------------------
	if (g_pClientConfig==NULL)
	{
		g_pClientConfig = new ClientConfig;
	}

	//---------------------------------------------------------------------
	//
	//			Client Config ¼³Á¤
	//
	//---------------------------------------------------------------------
	///*
	//---------------------------------------------------------------------
	// Load
	//---------------------------------------------------------------------
	if (!g_pClientConfig->LoadFromFile(g_pFileDef->getProperty("FILE_INFO_CLIENTCONFIG").c_str()))
	{
		DEBUG_ADD_FORMAT("[Error] File Open Error : [%s]", g_pFileDef->getProperty("FILE_INFO_CLIENTCONFIG").c_str());
		//InitFail("[Error] File Open Error : [%s]", FILE_INFO_CLIENTCONFIG);
		
		//return FALSE;
	}

	// ´Ù½Ã ÇÑ ¹ø ÀúÀåÇØµÐ´Ù.
	g_pClientConfig->SaveToFile(g_pFileDef->getProperty("FILE_INFO_CLIENTCONFIG").c_str());

	return TRUE;
}



//-----------------------------------------------------------------------------
// Name: WinMain()
// Desc: Initialization, message loop
//-----------------------------------------------------------------------------
int PASCAL
WinMain(HINSTANCE hInstance,
        HINSTANCE hPrevInstance,
        LPSTR lpCmdLine,
        int nCmdShow)
{
//	std::string tttt = "NEWSTART ";
//	tttt += lpCmdLine;
//	lpCmdLine = (char *)tttt.c_str();

	/*
	CIndexSpritePack ISPK;
	std::ifstream ispkFile("f:\\vcpp\\clientinfo\\Data\\AppendPatch\\New18Creature.ispk", ios::binary);
	ISPK.LoadFromFile(ispkFile);
	ispkFile.close();

	std::ofstream ispkFile2("f:\\vcpp\\clientinfo\\Data\\AppendPatch\\New18Creature.ispk", ios::binary);
	std::ofstream ispkFile3("f:\\vcpp\\clientinfo\\Data\\AppendPatch\\New18Creature.ispki", ios::binary);
	ISPK.SaveToFile(ispkFile2, ispkFile3);
	ispkFile2.close();
	ispkFile3.close();
	*/


	//opfstream testTemp("Data/Test/File.txt", std::ios_base::binary);
	//testTemp.write("9", 1);
	//testTemp.close();
	
	//CCompressedTempFileIO::flush_temp_file();

	#ifdef OUTPUT_DEBUG
		InitializeCriticalSection(&g_Lock);
	#endif

	//----------------------------------------------------------
	// ÆÐÅ°Áö Á¤º¸¸¦ ·Îµå
	//----------------------------------------------------------
	//ÀÌ°Å ÁÖ¼® Ã³¸®ÇÏ¸é ÆÑ ÆÄÀÏ ÀüºÎ²¨Áü
	iovfs_base::start_vfs("data/dklegend", O_RDONLY);

	//----------------------------------------------------------
	// ÆÄÀÏ °æ·Î Á¤º¸ ·Îµå
	//----------------------------------------------------------
	g_pFileDef = new Properties;
	g_pFileDef->load(FILE_INFO_FILEDEF);


	//----------------------------------------------------------
	// À¯Àú Á¤º¸ ÃÊ±âÈ­
	//----------------------------------------------------------
	if (g_pUserInformation==NULL)
		g_pUserInformation = new UserInformation;	


	//----------------------------------------------------------
	// ¹öÀü Á¤º¸ ·Îµå
	//----------------------------------------------------------
	int version = 0;
	ivfstream versionFile;
	if(FileOpenBinary(g_pFileDef->getProperty("FILE_INFO_VERSION").c_str(), versionFile))
	{	
		versionFile.read((char*)&version, 4);
		versionFile.close();
	}

	g_pUserInformation->GameVersion = version;


#ifdef __USE_CRASH_REPORT
	//----------------------------------------------------------
	// Crash Report
	//----------------------------------------------------------
#ifdef	__BUGTRAP
	if(CrashReport::LoadOptionFile(g_pFileDef->getProperty("FILE_INFO_CRASH_REPORT").c_str()))
	{
		CrashReport::SetAppVersion(g_pUserInformation->GameVersion);
		CrashReport::Install();
	}
#endif //__BUGTRAP
#endif
	
	//----------------------------------------------------------
	// ÇØ»óµµ Á¤º¸¸¦ ·Îµå
	//----------------------------------------------------------
	InitResolutionConfig();

	
	//----------------------------------------------------------
	// ÇÏ³ªÀÇ application¸¸ ½ÇÇà½ÃÅ²´Ù.
	//----------------------------------------------------------
	// °ª ´ëÃæ ³Ö±â.. --;
	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = NULL;
    sa.bInheritHandle = FALSE;


#ifndef OUTPUT_DEBUG
	HANDLE hMutex = CreateMutex(&sa, FALSE, "<<<DarkEden>>>");   
	

	if (GetLastError()==ERROR_ALREADY_EXISTS)
	{
		#ifdef OUTPUT_DEBUG
			if (g_pDebugMessage!=NULL)
			{
				DEBUG_ADD("DarkEden is Already Running..."); 
				DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
				delete g_pDebugMessage;	
				g_pDebugMessage = NULL;
			}
		#endif

		ReleaseMutex( hMutex );

		#ifdef OUTPUT_DEBUG
			DeleteCriticalSection(&g_Lock);
		#endif

		#ifndef _DEBUG
			return -1;
		#endif
	}
	
	
	if( FindWindow( "DarkEden", "DarkEden" ) != NULL )
	{
		return -1;
	}
#endif
	
// ÇöÀç directory¸¦ ÀúÀåÇØµÐ´Ù.
//	strcpy(g_CWD, __argv[0]);
 	GetModuleFileName(NULL, g_CWD, _MAX_PATH);
	char *tempCut = strrchr(g_CWD, '\\');
	if(tempCut == NULL)
		return FALSE;

	*tempCut = '\0';

	
	SetCurrentDirectory(g_CWD);
	

	//-----------------------------------------------------------------------
	// Client ½ÃÀÛ..
	//-----------------------------------------------------------------------
	g_bNeedUpdate = FALSE;
//	OutPutClassSize();
//	return 0;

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
			sprintf(logFile, "%s\\Log\\Log%d.txt", g_CWD, timeGetTime());			

//			#include <fcntl.h>
//			char clogFile[128];
//			sprintf(clogFile, "%s\\Data\\UI\\txt\\Logc%d.txt", g_CWD, timeGetTime());			
//			CLogFile = _open(clogFile, _O_WRONLY | _O_TEXT | _O_CREAT | _O_TRUNC);


			g_pDebugMessage->Init(MAX_DEBUGMESSAGE, 256, logFile);

			DEBUG_ADD_FORMAT("[ Compile Time : %s ]", __TIMESTAMP__);
		}
	#endif


	
	//return 0;

	//g_MemLogFile = _open("memlog.txt", _O_WRONLY | _O_TEXT | _O_CREAT | _O_TRUNC);

	#ifdef _DEBUG
		const int debugFlags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
		// Retaining every freed block exhausts the address space during gameplay.
		_CrtSetDbgFlag((debugFlags & ~_CRTDBG_DELAY_FREE_MEM_DF) |
			_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

		_CrtSetReportMode ( _CRT_WARN, _CRTDBG_MODE_DEBUG );
		_CrtSetReportMode ( _CRT_ERROR,	_CRTDBG_MODE_DEBUG );
		_CrtSetReportMode ( _CRT_ASSERT,_CRTDBG_MODE_DEBUG );
	#endif	
	

	g_hInstance = hInstance;
	// random
	srand(time(NULL));

	
	

	//---------------------------------------------------
	// SpritePack Loading Test
	//---------------------------------------------------
	/*
	CSpritePack tileSPK;
	std::ifstream	fileSPK;//(FILE_ISPRITE_ADDON, ios::binary);
	if (!FileOpenBinary(FILE_SPRITE_TILE, fileSPK))
		return false;
	tileSPK.LoadFromFile(fileSPK);
	fileSPK.close();
	*/

	
	// ³Ý¸¶ºí¿ë
	bool bNetmarble = false;
	bool bNetmarbleLogin  = false ; 
	Properties NetmarbleConfig;
	try
	{
		NetmarbleConfig.load(g_pFileDef->getProperty("FILE_INFO_NETMARBLE").c_str());			
		bNetmarble = NetmarbleConfig.getPropertyInt("Netmarble") != 0;
	}
	catch (...)	// ÆÄÀÏÀÌ ¾ø°Å³ª ¹º°¡ ÀÌ»óÀÌ ÀÖ´Ù.
	{
		bNetmarble = false;
	}
	try
	{
		// ³Ý¸¶ºí ·Î±×ÀÎ Á¤º¸ ¼¼ÆÃ
		bNetmarbleLogin  = NetmarbleConfig.getPropertyInt("NetmarbleLogin") != 0;
	}
	catch (...)	// ÆÄÀÏÀÌ ¾ø°Å³ª NetmarbleLoginÀÌ Á¤ÀÇµÇÁö ¾Ê¾ÒÀ» °æ¿ì
	{
		bNetmarbleLogin = bNetmarble;	// µðÆúÆ®·Î ¼¼ÆÃ 
	}
	
#ifdef 	__DESIGNED_JAPAN
	//ÀÏº» ³Ý¸¶ºíÀ» À§ÇÑ Á¤º¸.
	bool bNetmarbleJapan = false; 
	try
	{
		// ³Ý¸¶ºí ·Î±×ÀÎ Á¤º¸ ¼¼ÆÃ
		bNetmarbleJapan  = NetmarbleConfig.getPropertyInt("NetmarbleJapan") != 0;
	}
	catch (...)	// ÆÄÀÏÀÌ ¾ø°Å³ª NetmarbleLoginÀÌ Á¤ÀÇµÇÁö ¾Ê¾ÒÀ» °æ¿ì
	{
		bNetmarbleJapan = false;	// µðÆúÆ®·Î ¼¼ÆÃ 
	}
#endif
	
	if(bNetmarble)
	{
		// -------------------------------------------------
		// read registry...
		// -------------------------------------------------
		HKEY newKey = 0;
		LONG ret = RegOpenKeyEx( HKEY_LOCAL_MACHINE, "SOFTWARE\\Netmarble\\NetmarbleDarkEden", NULL, KEY_ALL_ACCESS, &newKey);
		DWORD dwSize = MAX_PATH;
		char filepath[MAX_PATH];
		
		if( ret == ERROR_SUCCESS)
		{
			RegQueryValueEx( newKey, "RunFileName", NULL, NULL, (unsigned char*)filepath, &dwSize);

			char *pFilename = strstr(filepath, "DarkEden.exe");
			if(pFilename != NULL)
			{
				strcpy(pFilename, "Updater.exe");
				RegSetValueEx( newKey, "RunFileName", NULL, REG_SZ, 
					(unsigned char*)&filepath, strlen(filepath));
			}
		}
		RegCloseKey( newKey);
	}
//	if( bNetmarble == false )
//		return -1;


	

	//MessageBox(g_hWnd, lpCmdLine, NULL, MB_OK);
		
	//------------------------------------------------------
	// Server IP°¡ ¼³Á¤µÇ¾î ÀÖÁö ¾ÊÀº °æ¿ì --> Launcher½ÇÇà
	//------------------------------------------------------
	
	if (strlen(lpCmdLine)==0)
	{
		#if defined(USE_UPDATER)
			
#ifndef OUTPUT_DEBUG
			if (!ReleaseMutex( hMutex ))
			{
				DEBUG_ADD_FORMAT("Failed to release mutex : %d", GetLastError()); 
			}
#endif

			#ifdef OUTPUT_DEBUG
				if (g_pDebugMessage!=NULL)
				{
					DEBUG_ADD("No CommandLine --> Execute Updater.exe"); 
					DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
					delete g_pDebugMessage;	
					g_pDebugMessage = NULL;
				}
			#endif


			
			ReleaseAllObjects();			
			

			#ifdef OUTPUT_DEBUG
				DeleteCriticalSection(&g_Lock);
			#endif


			//_spawnl(_P_NOWAIT, "Updater.exe", "Updater.exe", NULL);
			_chdir( g_CWD );
			_spawnl(_P_OVERLAY, UPDATER_FILENAME, UPDATER_FILENAME, lpCmdLine, NULL);
//			ShellExecute(g_hWnd, NULL, UPDATER_FILENAME, lpCmdLine, NULL, SW_SHOW);
			return FALSE;

		#else

			//strcpy(g_ServerIP, SERVER_IP);
			g_MaxNPC		= 0;//MAX_NPC;
			
			g_bFullScreen	= true;
			g_bHAL			= true;
			g_bMusicSW		= true;		
			
		#endif
	}
	//------------------------------------------------------
	// Server IP°¡ ¼³Á¤µÇ¾î ÀÖ´Â °æ¿ì
	//------------------------------------------------------
	else
	{
		char* str = lpCmdLine;

		if (strlen(str) < 5)
		{
			#ifdef OUTPUT_DEBUG
				if (g_pDebugMessage!=NULL)
				{
					DEBUG_ADD("Too short Commandline --> Run Updater.exe"); 
					DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
					delete g_pDebugMessage;	
					g_pDebugMessage = NULL;
				}
			#endif

#ifndef OUTPUT_DEBUG
			ReleaseMutex( hMutex );
#endif

			ReleaseAllObjects();

			
			#ifdef OUTPUT_DEBUG
				DeleteCriticalSection(&g_Lock);
			#endif

			//_spawnl(_P_NOWAIT, "Updater.exe", "Updater.exe", NULL);	
			_chdir( g_CWD );
			_spawnl(_P_OVERLAY, UPDATER_FILENAME, UPDATER_FILENAME, lpCmdLine, NULL);
//			ShellExecute(g_hWnd, NULL, UPDATER_FILENAME, lpCmdLine, NULL, SW_SHOW);

			return FALSE;
		}

		bool bCheck = true;
		bool bRunUpdater = false;
		char checkStr[9] = "NEWSTART";
		//char checkStr[9] = "START";

		int i = 0;
#ifdef OUTPUT_DEBUG
		bRunUpdater = false;
#else
		for (i=0; i<strlen(checkStr); i++)
		{
			if (checkStr[i]!=str[i])
			{
				bRunUpdater = true;

				break;
			}
		}
		if(bRunUpdater == false && !bNetmarble && lpCmdLine[8] >= '0' && lpCmdLine[8] <= '9')
		{
			for( int i = 9; ; i++ )
			{
				//g_Dimension = lpCmdLine[8]-'0';
				if ( lpCmdLine[i] == NULL )
					break;
				
				if ( lpCmdLine[i] >= '0' && lpCmdLine[i] <= '9' )
				{
					continue;
				}
				else
					break;
			}
			char szDimen[10];
			memset( szDimen, 0, 10 );
			memcpy( szDimen, lpCmdLine+8, i-8 );
			g_Dimension = atoi( szDimen );
			
		//	g_Dimension = lpCmdLine[8]-'0';
		}
#endif

		#ifdef OUTPUT_DEBUG
			// Ã¢¸ðµå ½ÃÀÛ..
			g_bTestMode = true;
			char checkTestMode[] = "TestMode";
			for (i=0; i<strlen(checkTestMode); i++)
			{
				if (checkTestMode[i]!=str[i])
				{
					g_bTestMode = false;

					break;
				}
			}

			if (g_bTestMode)
			{
				bRunUpdater = false;
			}
		#endif
		
		if (bRunUpdater)
		{
			#ifdef OUTPUT_DEBUG
				if (g_pDebugMessage!=NULL)
				{
					DEBUG_ADD("Wrong Commandline --> Run Updater.exe"); 
					DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
					delete g_pDebugMessage;	
					g_pDebugMessage = NULL;
				}
			#endif			
				
#ifndef OUTPUT_DEBUG
			ReleaseMutex( hMutex );
#endif
			
			ReleaseAllObjects();

			//bCheck = false;
			
			#ifdef OUTPUT_DEBUG
				DeleteCriticalSection(&g_Lock);
			#endif

			//_spawnl(_P_NOWAIT, "Updater.exe", "Updater.exe", NULL);	
			_chdir( g_CWD );

			// ¿©±â
			// [Futec¼öÁ¤]
//			char szTemp[512];
//			sprintf(szTemp, "%s %s", UPDATER_FILENAME, lpCmdLine);
//			DWORD error = WinExec(szTemp, SW_SHOW);
//			switch(error)
//			{
//			case 0:
//				MessageBox(NULL, "The system is out of memory or resources. ", PROGRAM_TITLE, MB_OK);
//				break;
//
//			case ERROR_BAD_FORMAT:
//				MessageBox(NULL, "The .exe file is invalid (non-Win32 .exe or error in .exe image). ", PROGRAM_TITLE, MB_OK);
//				break;
//
//			case ERROR_FILE_NOT_FOUND:
//				MessageBox(NULL, "The specified file was not found. ", PROGRAM_TITLE, MB_OK);
//				break;
//
//			case ERROR_PATH_NOT_FOUND:
//				MessageBox(NULL, "The specified path was not found. ", PROGRAM_TITLE, MB_OK);
//				break;
//			}

			_spawnl(_P_OVERLAY, UPDATER_FILENAME, UPDATER_FILENAME, lpCmdLine, NULL);
//			ShellExecute(g_hWnd, NULL, UPDATER_FILENAME, lpCmdLine, NULL, SW_SHOW);

			return FALSE;
		}

		g_bFullScreen	= true;

		//strcpy(g_ServerIP, SERVER_IP);
		g_MaxNPC		= 0;//MAX_NPC;

		g_bHAL			= true;
		g_bMusicSW		= true;
	}

	// [Futec¼öÁ¤]
	GetFutecAddress(lpCmdLine);

	
	//------------------------------------------------------------------------
	// ScreenEffect »ý¼º
	//------------------------------------------------------------------------
//	ConvertScreenEffect();


	//----------------------------------------------------------------
	// Updater.exe¸¦ update ½ÃÅ²´Ù.
	//----------------------------------------------------------------
//	std::ifstream updaterNewFile(UPDATER_NEW_FILENAME, ios::binary | ios::nocreate);

	// »õ·Î¿î updater½ÇÇàÈ­ÀÏÀÌ Á¸ÀçÇÏ¸é..
	if (!_access(UPDATER_NEW_FILENAME, 0))//updaterNewFile)
	{	
//		updaterNewFile.close();

		// ¿¹Àü updater¸¦ Áö¿ì°í..
		if (remove( UPDATER_FILENAME )==0)
		{
			// »õ°ÍÀ» ¿¹Àü°É·Î rename
			if (rename( UPDATER_NEW_FILENAME, UPDATER_FILENAME )==0)
			{
				DEBUG_ADD("Update Updater.exe OK"); 
			}
		}
	}	

	//strcpy(g_ServerIP, SERVER_IP);
	//---------------------------------------------------
	// Update µð·ºÅä¸®¸¦ Áö¿öÁØ´Ù.
	//---------------------------------------------------
	// updater¿¡¼­ Áö¿ö¾ß ÇÏ´Âµ¥..»©¸Ô´Â ¹Ù¶÷¿¡.. T_T;;
	//---------------------------------------------------
	char CWD[_MAX_PATH];

	// ÇöÀç pathÀÐ±â
	if (_getcwd( CWD, _MAX_PATH )!=NULL)
	{	
		char UpdateDir[_MAX_PATH];

		int lenCWD = strlen(CWD);
		if (lenCWD > 1)
		{
			if (CWD[lenCWD-1]=='\\')
			{
				sprintf(UpdateDir, "%s%s", CWD, DIRECTORY_UPDATE);
			}
			else
			{
				sprintf(UpdateDir, "%s\\%s", CWD, DIRECTORY_UPDATE);
			}
		}
		
		if (_rmdir( UpdateDir )!=0)
		{			
			// PATH°¡ Àß¸øµÈ °æ¿ì
			if (errno==ENOENT)
			{				
			}
			// ¹º°¡ ÀÖ¾î¼­ ¾È Áö¿öÁø °æ¿ì..		
			else //if (errno==ENOTEMPTY)
			{
				// ÇöÀç directory¸¦ ±â¾ïÇØµÐ´Ù.				
				if (_chdir( UpdateDir ) == 0)
				{
					//---------------------------------------------------
					// fileÇÏ³ªÇÏ³ª¸¦ Áö¿öÁØ´Ù. T_T;
					//---------------------------------------------------
					struct _finddata_t	FileData;
					long				hFile;

					// ¸ðµç È­ÀÏÀ» ÀÐ¾î¿Â´Ù.
					if( (hFile = _findfirst( "*.*", &FileData )) != -1L )					
					{
						while (_findnext( hFile, &FileData ) == 0)
						{
							// .À¸·Î ½ÃÀÛÇÏ´Â °Ç Áö¿ï ÇÊ¿ä ¾ø´ç..
							if (FileData.name[0] != '.')
							{
								remove( FileData.name );
							}
						}

						// ³¡
						_findclose( hFile );			
					}
					
					_chdir( CWD );

					if (_rmdir( UpdateDir )==0)
					{
						// Àß Áö¿öÁ³´Ù.
					}
				}				
			}
		}
	}

	BOOL bBadTimer = FALSE;

    MSG                         msg;

	NETMARBLE_INFO NetmarbleInfo;
	REALSERVER_INFO RealServerInfo;

	{
//		 //test  mode|demention|ID|key
//		char szBuf[1024]; 
//		sprintf(szBuf, "%s", lpCmdLine); 

		if(ParsingRealServer(lpCmdLine, g_Dimension, RealServerInfo) == false)
		{
//#ifndef OUTPUT_DEBUG
//			MessageBox(NULL, "À¥ ÆäÀÌÁö ¿¡¼­ ´Ù½Ã ½ÇÇàÇØÁÖ½Ã±â ¹Ù¶ø´Ï´Ù.", PROGRAM_TITLE, MB_OK);
//			ShellExecute(NULL, NULL, "www.darkeden.com", NULL, NULL, SW_SHOW);
//			return -1;
//
//#endif
		}
	}
	// User Information¿¡ NetmarbleÁ¤º¸ ÀúÀå
	g_pUserInformation->IsNetmarble = bNetmarble;
	g_pUserInformation->IsNetmarbleLogin = bNetmarbleLogin;

	bool bTestServer = false;
	Properties TestServerConfig;
	try
	{

		TestServerConfig.load(g_pFileDef->getProperty("FILE_INFO_TESTSERVER").c_str());	
		bTestServer = TestServerConfig.getPropertyInt("TestServer") != 0;
	}
	catch (...) {}

	DARKEDEN_LANGUAGE Language = CheckDarkEdenLanguage();
	CRarFile::UseSimplifiedChinese(Language == DARKEDEN_CHINESE);
	
	switch( Language )
	{
	case DARKEDEN_CHINESE :
		gC_ci = new CI_CHINESE;
		break;
	case DARKEDEN_JAPANESE :
		{
		gC_ci =  new CI_JAPAN;
		break;
		}
	default :
		gC_ci = new CI_KOREAN;
		break;
	}

// BugTrapÀ¸·Î ±³Ã¼
// #ifndef _DEBUG
// 	if( gC_ci->IsKorean() == true )
// 		InitCrashReport();
// #endif
	
	if (InitApp(nCmdShow))
	{
		DDSCAPS2 ddsCaps2;
		DWORD dwTotal;
		DWORD dwFree;
		ZeroMemory(&ddsCaps2, sizeof(ddsCaps2)); 
		ddsCaps2.dwCaps = DDSCAPS_VIDEOMEMORY;//DDSCAPS_TEXTURE; 
		HRESULT hr = CDirectDraw::GetDD()->GetAvailableVidMem(&ddsCaps2, &dwTotal, &dwFree);

		DDCAPS	driverCaps;
		ZeroMemory( &driverCaps, sizeof(driverCaps) );
		driverCaps.dwSize = sizeof(driverCaps);

		hr = CDirectDraw::GetDD()->GetCaps( &driverCaps, NULL );
		
		g_dwVideoMemory = driverCaps.dwVidMemTotal;
//		g_dwVideoMemory = driverCaps.dwVidMemFree; 
		
		// ³Ý¸¶ºí¿ë
		if(bNetmarble)
		{
			g_pUserInformation->NetmarbleID = NetmarbleInfo.ID;  
			g_pUserInformation->NetmarblePassword = NetmarbleInfo.Password;
			g_pUserInformation->WorldID = NetmarbleInfo.WorldID;
			g_pUserInformation->ServerID = NetmarbleInfo.ServerID;
//			g_pUserInformation->GoreLevel = NetmarbleInfo.bGore;	//zzi - ³Ý¸¶ºí ÀÌ¿ëÁ¦ÇÑ UI Ã³¸® 
//			g_pUserInformation->bNetmarbleGoreLevel = NetmarbleInfo.bGore;

#ifdef __DESIGNED_JAPAN
			g_pUserInformation->IsNetmarbleJapan = bNetmarbleJapan ;
#endif
			
		}
		else
		{
			// mode|demention|ID|key
			g_pUserInformation->IsAutoLogIn			= RealServerInfo.bMode;
			if(true == g_pUserInformation->IsAutoLogIn)
			{
				g_pUserInformation->UserID				= RealServerInfo.ID;
				g_pUserInformation->AutoLogInKeyValue	= RealServerInfo.Key;
			
				g_Dimension = RealServerInfo.WorldID;

#ifdef OUTPUT_DEBUG
				char szBuf[1024];
				sprintf(szBuf, "mode = %d, id = %d,world = %s,key = %s", g_pUserInformation->IsAutoLogIn,
																		

	g_Dimension,
																		

	g_pUserInformation->UserID.GetString(),
																		

	g_pUserInformation->AutoLogInKeyValue.GetString());
				DEBUG_ADD(szBuf);
#endif
			}			
			
		
		}

		if( gC_ci->IsKorean() )
			g_pUserInformation->SetKorean();
		else if (gC_ci->IsChinese() )
			g_pUserInformation->SetChinese();
		else if (gC_ci->IsJapanese() )
			g_pUserInformation->SetJapanese();

//		#if !defined(OUTPUT_DEBUG) && !defined(__DEBUG_OUTPUT__)
//		g_hHook = SetWindowsHookEx(WH_KEYBOARD_LL,(HOOKPROC)KeyboardHook, hInstance, 0);
//
//		SystemParametersInfo(SPI_SETSCREENSAVERRUNNING, TRUE, NULL, NULL); 
//		#endif

		//static DWORD lastTime=1;
		//------------------------------
		// ÃÊ±âÈ­ µÇÁö ¾Ê¾ÒÀ¸¸é ÃÊ±âÈ­ÇÑ´Ù.
		//------------------------------
		if (!g_pTopView->IsInit())
		{
			g_pTopView->Init();			
		
		}

		g_bActiveApp = TRUE;
		//g_bActiveGame = TRUE;
		DEBUG_CMD(MIN_CLRSCR, "½ÃÀÛ");
		DEBUG_CMD(MIN_SHOWWND, "------------------------------");
		
		int iGameRunTime	= 0;	//°ÔÀÓ 
		int	iGameBreakTime	= 0;	//°ÔÀÓ ¸ØÃã ½Ã°£

		DWORD dwthread = 0;
		
		while (TRUE)
		{

			g_bActiveGame = TRUE;	// ÀÓ½Ã·Î È°¼ºÈ­ »óÅÂ·Î ¼¼ÆÃÇÑ´Ù.

			if (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
			{	
				if (!GetMessage(&msg, NULL, 0, 0))
					break;
					//return msg.wParam;
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			else if ( g_bActiveApp
#ifdef OUTPUT_DEBUG
				|| g_bTestMode
#endif
				)
			{
				#ifdef OUTPUT_DEBUG
				//	DEBUG_ADD("u-");
				#endif
				//if ( )
				{						
					//UpdateFrame();
				
					// timer
					g_CurrentTime	= timeGetTime();

					//if (g_CurrentTime - lastTime > g_UpdateDelay)
					{
						// CDirectDraw°¡ ÀÛµ¿ÁßÀÌÁö ¾ÊÀ» °æ¿ì¿¡´Â return
						//if (g_bActiveApp)// && CDirectDraw::IsActive())
						if (g_pUpdate!=NULL)
						{
							// ³ëÆÄ½É.. À¸Èì.. --;;
							CWinUpdate*	pCurrentUpdate = g_pUpdate;

							pCurrentUpdate->Update();

							#ifdef __METROTECH_TEST__
								CheckFlushLogFile();
							#endif

						}

						//lastTime = g_CurrentTime;
					}
					
					//#ifdef OUTPUT_DEBUG
						DWORD timeGap = g_CurrentTime - g_StartTime;
							
						if (timeGap > 1000)
						{
							//UpdateFrame();
					
							g_FrameRate = (g_FrameCount - g_StartFrameCount) * 1000 / timeGap;

							// 15 fps ÀÌ»ó
							g_bGoodFPS = (g_FrameRate >= g_FrameGood);
							
							g_StartTime = g_CurrentTime;
							g_StartFrameCount = g_FrameCount;
						}
					//#endif

				}

				#ifdef OUTPUT_DEBUG
				//	DEBUG_ADD("-u");
				#endif
			}
			else
			{
				// Make sure we go to sleep if we have nothing else to do
				WaitMessage();
			}
		}	
		#ifndef __OUTPUT_DEBUG__
		SystemParametersInfo(SPI_SETSCREENSAVERRUNNING, FALSE, NULL, NULL); 
		#endif
	}
	else
	{		
	//	InitFail("Initialize Failed!");        
	}

	//-----------------------------------------------------------------------------
	// Å¸ÀÌ¸Ó ÀÌ»óÀ¸·Î Á¾·áÇÏ´Â °æ¿ì
	//-----------------------------------------------------------------------------
	if (bBadTimer)
	{
		if (g_pUIDialog!=NULL)
		{
			
			while (1)
			{
				UpdateInput();
				UpdateMouse();

//				if (CDirect3D::IsHAL())
//				{
//					gC_vs_ui.Show();
//				}
//				else
				{	
					gC_vs_ui.Show();

					POINT point = { 0, 0 };
					RECT rect = { 0, 0, SURFACE_WIDTH, SURFACE_HEIGHT };
					
					g_pBack->BltNoColorkey( &point, g_pLast, &rect );	
				}
				CDirectDraw::Flip();

				if (g_pDXInput->KeyDown(DIK_ESCAPE)
					|| g_pDXInput->KeyDown(DIK_NUMPADENTER)
					|| g_pDXInput->KeyDown(DIK_RETURN)
					|| g_pDXInput->KeyDown(DIK_SPACE))
				{
					break;
				}
			}
		}
	}

	// ÇØ»óµµ Á¤º¸ ÀúÀå
	SaveResolutionConfig();

	//-----------------------------------------------------------------------------
	// ¸ðµç objectµé Á¦°Å
	//-----------------------------------------------------------------------------	
	ReleaseAllObjects();
#ifdef __WEB_BROWSER__
	if(NULL != g_pWebBrowser)
	{
		g_pWebBrowser->Quit();
		g_pWebBrowser->Release();
		DeleteObject(g_pWebBrowser);
		g_pWebBrowser= NULL;
		CoUninitialize();
	}
#endif
//#if defined(OUTPUT_DEBUG) && !defined(_DEBUG)
	delete gC_ci;
#ifdef OUTPUT_DEBUG
//	_close(CLogFile);
//	CheckCLogFile();
#endif

	// ÇØ»óµµ º¹±¸
	ChangeDisplaySettings(NULL, 0);

	#ifdef OUTPUT_DEBUG	
		if (g_bNeedUpdate)	
		{
			DEBUG_ADD("Need to Update! Run Updater.exe"); 
		}

		DEBUG_ADD("---------------[  End ReleaseAllObjects  ]---------------");
	
		if (g_pDebugMessage!=NULL)
		{
			DEBUG_ADD("--------------- Delete DebugMessageArray --------------");		
			delete g_pDebugMessage;	
			g_pDebugMessage = NULL;
		}
	#endif
	DEBUG_CMD(MIN_HIDEWND, "------------------------------");


	if (g_pClientConfig!=NULL)
	{
		delete g_pClientConfig;
		g_pClientConfig = NULL;
	}

#ifndef OUTPUT_DEBUG
	ReleaseMutex( hMutex );
#endif

	#ifdef OUTPUT_DEBUG
		DeleteCriticalSection(&g_Lock);
	#endif
	
	//----------------------------------------------------------------
	// Updater¸¦ ½ÇÇà½ÃÅ²´Ù.
	//----------------------------------------------------------------
	if (g_bNeedUpdate)
	{
		//_spawnl(_P_NOWAIT, UPDATER_FILENAME, UPDATER_FILENAME, "UPDATE", NULL);
		char szTemp[2048];
		sprintf(szTemp, "UPDATE %s", lpCmdLine);
		_chdir( g_CWD );
		_spawnl(_P_OVERLAY, UPDATER_FILENAME, UPDATER_FILENAME, szTemp, NULL);		
//		ShellExecute(g_hWnd, NULL, UPDATER_FILENAME, szTemp, NULL, SW_SHOW);
	}

	return 0;
}

//int SURFACE_WIDTH(){return 1024;}
//int SURFACE_HEIGHT(){return 768;}
