////////////////////////////////////////////////////////////////////////////////
// FileName    : MainWindow
// Written By  : ±è¼º¹Î
// Description : 
////////////////////////////////////////////////////////////////////////////////

#ifndef __MAINWINDOW_H__
#define __MAINWINDOW_H__

#include <qmainwindow.h>
#include <qfont.h>
#include <string>

////////////////////////////////////////////////////////////////////////////////
// class MainWindow
////////////////////////////////////////////////////////////////////////////////

class QMenuBar;
class QWorkspace;
class QPopupMenu;
class DBWidget;
class WidgetDialog;

class MainWindow : public QMainWindow
{
	Q_OBJECT

///// Member methods /////

public:
	MainWindow();
	~MainWindow();

protected:
	void initWidget(void);
	void initLayout(void);

public slots:
	void onFileOpenTable();
	void onFileLoad();
	void onFileClose();
	void onEditClearAll();
	void onEditGenerateSQL();
	void onOptionFont();
	void onHelpAbout();
	void windowsMenuAboutToShow();
	void windowsMenuActivated(int id);

///// Member data /////
	
private:
	QWorkspace*    m_pWS;
	QFont          m_CurrentFont;
	QPopupMenu*    m_pFileMenu;
	QPopupMenu*    m_pEditMenu;
	QPopupMenu*    m_pOptionMenu;
	QPopupMenu*    m_pWindowMenu;
	QPopupMenu*    m_pHelpMenu;
	DBWidget**     m_ppDBWidget;
	int            m_nDBWidgetCount;
	WidgetDialog*  m_pWidgetDialog;

};


#endif



