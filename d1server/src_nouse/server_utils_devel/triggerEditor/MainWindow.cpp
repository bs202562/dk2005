////////////////////////////////////////////////////////////////////////////////
// FileName    : MainWindow.cpp
// Written By  : 김성민
// Description : 
////////////////////////////////////////////////////////////////////////////////

#include <qwidget.h>
#include <qmessagebox.h>
#include <qmenubar.h>
#include <qkeycode.h>
#include <qfiledialog.h>
#include <qfontdialog.h>
#include <qapplication.h>
#include <qplatinumstyle.h>
#include <qvbox.h>
#include <qworkspace.h>
#include <qstatusbar.h>
#include "MainWindow.h"
#include "DB.h"
#include "TableDesc.h"
//#include "Wood.h"
#include "TriggerEditor.h"

MainWindow::MainWindow()
	: QMainWindow(0, "MonsterInfo Editor")
{

	initLayout();
	m_CurrentFont = font();
}

MainWindow::~MainWindow()
{
}

void MainWindow::initLayout(void)
{
	setCaption("DARKEDEN DATABASE MANAGER");

	// 폰트 세팅
	//QFont font("clean", 10, QFont::Normal, false);
	QFont font("courier", 10, QFont::Normal, false);
	setFont(font);
	m_CurrentFont = font;

	//qApp->setStyle(new WoodStyle);

	// 파일 메뉴 생성
	QPopupMenu* m_pFileMenu = new QPopupMenu(this);
	CHECK_PTR(m_pFileMenu);
	m_pFileMenu->insertItem("&Load", this, SLOT(onFileLoad()), CTRL+Key_L);
	m_pFileMenu->insertSeparator();
	m_pFileMenu->insertItem("&Close", this, SLOT(onFileClose()));
	m_pFileMenu->setFont(font);

	// 편집 메뉴 생성
	QPopupMenu* m_pEditMenu = new QPopupMenu(this);
	CHECK_PTR(m_pEditMenu);
	m_pEditMenu->insertItem("&Clear All", this, SLOT(onEditClearAll()), CTRL+Key_C);
	m_pEditMenu->insertItem("&Generate SQL", this, SLOT(onEditGenerateSQL()), CTRL+Key_G);
	m_pEditMenu->setFont(font);

	// 옵션 메뉴 생성
	QPopupMenu* m_pOptionMenu = new QPopupMenu(this);
	CHECK_PTR(m_pOptionMenu);
	m_pOptionMenu->insertItem("&Font", this, SLOT(onOptionFont()));
	m_pOptionMenu->setFont(font);	

	// 메뉴바 생성
	menuBar()->insertItem("&File",   m_pFileMenu);
	menuBar()->insertItem("&Edit",   m_pEditMenu);
	menuBar()->insertItem("&Option", m_pOptionMenu);
	menuBar()->setSeparator(QMenuBar::InWindowsStyle);

	m_pEditor = new TriggerEditor(this);
	setCentralWidget(m_pEditor);

	resize(800, 600);

	statusBar()->message("Ready");
}

void MainWindow::onFileLoad()
{
	m_pEditor->load();
}

void MainWindow::onFileClose()
{
	close();
}

void MainWindow::onEditClearAll()
{
	m_pEditor->clearAllEdit();
}

void MainWindow::onEditGenerateSQL()
{
	QString filename = QFileDialog::getSaveFileName(QString::null, "*.sql", this);
	if (!filename.isEmpty())
	{
		m_pEditor->generateSQL(filename);
		statusBar()->message("SQL file generated...", 2000);
	}
}

void MainWindow::onOptionFont()
{
	bool ok;

	QFont font = QFontDialog::getFont(&ok, m_CurrentFont);
	if (ok)
	{
		m_CurrentFont = font;
		setFont(font);
		m_pEditor->setFont(font);
		statusBar()->message("Font changed...", 2000);
	}
}

