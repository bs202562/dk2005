// NewUpdater2Dlg.h : header file
//
//{{AFX_INCLUDES()
#include "webbrowser2.h"
//}}AFX_INCLUDES

#if !defined(AFX_NEWUPDATER2DLG_H__1A5AA50F_EB7A_4E75_809E_9EAB4E225EBB__INCLUDED_)
#define AFX_NEWUPDATER2DLG_H__1A5AA50F_EB7A_4E75_809E_9EAB4E225EBB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CNewUpdater2Dlg dialog

class CNewUpdater2Dlg : public CDialog
{
// Construction
public:
	CNewUpdater2Dlg(CWnd* pParent = NULL);	// standard constructor

	void		Release();
	void		Update(int dimension);
	bool		Init();
	static bool	InitSocket(int dimension);
	void		Connect(int dimension);
//	static bool	m_bNetmarble;
//	static bool	m_bTestServer;

	CBitmap m_bmBackground;
	CPalette m_BackgroundPalette;
	SIZE m_nBackground;
	
	CBitmap m_bmExitBack;
	CBitmap m_bmExitBackFocus;
	CPalette m_ExitBackPalette;
	CPalette m_ExitBackFocusPalette;
	SIZE m_nExitBack, m_nExitBackFocus;

	CBitmap m_bmExit;
	CBitmap m_bmExitFocus;
	CPalette m_ExitPalette;
	CPalette m_ExitFocusPalette;
	SIZE m_nExit, m_nExitFocus;

	CBitmap m_bmStartBack;
	CBitmap m_bmStartBackFocus;
	CPalette m_StartBackPalette;
	CPalette m_StartBackFocusPalette;
	SIZE m_nStartBack, m_nStartBackFocus;
	
	CBitmap m_bmBranBackFocus, m_bmPelesBackFocus;
	CPalette m_BranBackFocusPalette, m_PelesBackFocusPalette;
	SIZE m_nBranBackFocus, m_nPelesBackFocus;
	
	CBitmap m_bmStart;
	CBitmap m_bmStartFocus;
	CPalette m_StartPalette;
	CPalette m_StartFocusPalette;
	SIZE m_nStart, m_nStartFocus;

	CBitmap m_bmBran;
	CBitmap m_bmBranFocus;
	CPalette m_BranPalette;
	CPalette m_BranFocusPalette;
	SIZE m_nBran, m_nBranFocus;

	CBitmap m_bmPeles;
	CBitmap m_bmPelesFocus;
	CPalette m_PelesPalette;
	CPalette m_PelesFocusPalette;
	SIZE m_nPeles, m_nPelesFocus;

	bool m_bFocusStart;
	RECT m_rtFocusStart;
	bool m_bFocusBran;
	RECT m_rtFocusBran;
	bool m_bFocusPeles;
	RECT m_rtFocusPeles;

	bool m_bFocusExit;
	RECT m_rtFocusExit;
	
	enum
	{
		EXIT_X = 560,
		EXIT_Y = 360,
		EXITBACK_X = 544,
		EXITBACK_Y = 329,

		START_X = 473,
		START_Y = 367,
		BRAN_X = 431,
		BRAN_Y = 392,
		PELES_X = 473,
		PELES_Y = 367,
		STARTBACK_X = 407,
		STARTBACK_Y = 329,
	};

	CFont m_hStatusFont, m_hStatusFont2, m_hVersionFont;

// Dialog Data
	//{{AFX_DATA(CNewUpdater2Dlg)
	enum { IDD = IDD_NEWUPDATER2_DIALOG };
	CWebBrowser2	m_Explorer;
	CWebBrowser2	m_ExplorerBanner;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNewUpdater2Dlg)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;


	// Generated message map functions
	//{{AFX_MSG(CNewUpdater2Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnHomepage();
	afx_msg void OnNewUser();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NEWUPDATER2DLG_H__1A5AA50F_EB7A_4E75_809E_9EAB4E225EBB__INCLUDED_)
