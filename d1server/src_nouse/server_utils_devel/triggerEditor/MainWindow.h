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
class TriggerEditor;

class MainWindow : public QMainWindow
{
	Q_OBJECT

///// Member methods /////

public:
	MainWindow();
	~MainWindow();

protected:
	void initLayout(void);

public slots:
	void onFileLoad();
	void onFileClose();
	void onEditClearAll();
	void onEditGenerateSQL();
	void onOptionFont();

///// Member data /////
	
private:
	QWorkspace*    m_pWS;
	QFont          m_CurrentFont;
	QPopupMenu*    m_pFileMenu;
	QPopupMenu*    m_pEditMenu;
	QPopupMenu*    m_pOptionMenu;
	TriggerEditor* m_pEditor;

};


#endif



