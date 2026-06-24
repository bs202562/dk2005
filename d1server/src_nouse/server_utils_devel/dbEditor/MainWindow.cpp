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
#include "DB.h"
#include "MainWindow.h"
#include "DBWidget.h"
#include "TableDesc.h"
#include "WidgetDialog.h"
#include "AboutDialog.h"
#include "Wood.h"

MainWindow::MainWindow()
	: QMainWindow(0, "MonsterInfo Editor")
{

	initLayout();
	initWidget();
	m_CurrentFont = font();
}

MainWindow::~MainWindow()
{
	cout << "Finalizing DB Widgets : " << endl;
	if (m_ppDBWidget)
	{
		for (int i=0; i<m_nDBWidgetCount; i++)
		{
			if (m_ppDBWidget[i])
			{
				delete m_ppDBWidget[i];
				m_ppDBWidget[i] = NULL;
				cout << ".";
			}
		}
		delete [] m_ppDBWidget;
		m_ppDBWidget = NULL;	
	}
	cout << "Finished." << endl;
	if (m_pWidgetDialog) delete m_pWidgetDialog;
	if (m_pWindowMenu) delete m_pWindowMenu;
}

void MainWindow::initWidget()
{
	m_nDBWidgetCount = 0;

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	Result* pResult = pStmt->executeQuery("show tables");

	m_ppDBWidget = new DBWidget*[pResult->getRowCount()-20];

	cout << "Initializing DB Widgets : " << endl;

	while (pResult->next())
	{
		string name    = pResult->getString(1);
		string caption = name + " Editor";

		if (name == "BombInfo")                cout << "";
		else if (name == "BombObject")         cout << "";
		else if (name == "BombMaterialInfo")   cout << ""; 
		else if (name == "BombMaterialObject") cout << "";
		else if (name == "ETCInfo")            cout << "";
		else if (name == "ETCObject")          cout << "";
		else if (name == "DarkLightInfo")      cout << "";
		else if (name == "GameServerInfo")     cout << "";
		else if (name == "LearningItemInfo")   cout << "";
		else if (name == "LearningItemObject") cout << "";
		else if (name == "MineInfo")           cout << "";
		else if (name == "MineObject")         cout << "";
		else if (name == "Monitor")            cout << "";
		else if (name == "STRBalanceInfo")     cout << "";
		else if (name == "DEXBalanceInfo")     cout << "";
		else if (name == "INTBalanceInfo")     cout << "";
		else if (name == "Triggers")           cout << "";
		else if (name == "WeatherInfo")        cout << "";
		else if (name == "ZoneGroupInfo")      cout << "";
		else if (name == "ZoneInfo")           cout << "";
		else
		{
			TableDesc* pDesc = new TableDesc(name);
			m_ppDBWidget[m_nDBWidgetCount] = new DBWidget(pDesc, m_pWS);
			m_ppDBWidget[m_nDBWidgetCount]->setCaption(caption.c_str());
			m_ppDBWidget[m_nDBWidgetCount]->load();
			m_ppDBWidget[m_nDBWidgetCount]->hide();
			m_nDBWidgetCount++;
		}
	}
	cout << "Finished. " << endl;
	
	if (pConn) delete pConn;
	if (pStmt) delete pStmt;

	/////////////////////////////////////////////////////////////////////
	// 위젯 다이얼로그 생성
	/////////////////////////////////////////////////////////////////////
	m_pWidgetDialog = new WidgetDialog(this);
	CHECK_PTR(m_pWidgetDialog);

}

void MainWindow::initLayout(void)
{
	setCaption("DARKEDEN DATABASE MANAGER");

	// 폰트 세팅
	QFont font("clean", 8, QFont::Normal, false);
	setFont(font);
	m_CurrentFont = font;

	//qApp->setStyle(new QPlatinumStyle);
	qApp->setStyle(new WoodStyle);

	// 파일 메뉴 생성
	QPopupMenu* m_pFileMenu = new QPopupMenu(this);
	CHECK_PTR(m_pFileMenu);
	m_pFileMenu->insertItem("Open Table", this, SLOT(onFileOpenTable()), CTRL+Key_O);
	m_pFileMenu->insertSeparator();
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

	// 윈도우 메뉴 생성
	m_pWindowMenu = new QPopupMenu(this);
	m_pWindowMenu->setCheckable(TRUE);
	connect(m_pWindowMenu, SIGNAL(aboutToShow()), this, SLOT(windowsMenuAboutToShow()));
	m_pWindowMenu->setFont(font);

	// 도움말 메뉴 생성
	QPopupMenu* m_pHelpMenu = new QPopupMenu(this);
	CHECK_PTR(m_pFileMenu);
	m_pHelpMenu->insertItem("&About", this, SLOT(onHelpAbout()));
	m_pHelpMenu->setFont(font);

	// 메뉴바 생성
	menuBar()->insertItem("&File",   m_pFileMenu);
	menuBar()->insertItem("&Edit",   m_pEditMenu);
	menuBar()->insertItem("&Option", m_pOptionMenu);
	menuBar()->insertItem("&Window", m_pWindowMenu);
	menuBar()->insertItem("&Help",   m_pHelpMenu);
	menuBar()->setSeparator(QMenuBar::InWindowsStyle);

	// 프레임 및 워크 스페이스 세팅
	QVBox* vbox = new QVBox(this);
	vbox->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
	m_pWS = new QWorkspace(vbox);
	setCentralWidget(vbox);

	statusBar()->message("Ready");
}

void MainWindow::onFileOpenTable()
{
	// 현재 보이는 창은 다이얼로그에 체크 표시가 나타나도록 한다.
	for (int i=0; i<m_nDBWidgetCount; i++)
	{
		if (m_ppDBWidget[i]->isVisible()) m_pWidgetDialog->setCheck(i, true);
		else                              m_pWidgetDialog->setCheck(i, false);
	}

	// 다이얼로그를 띄운다.
	int result = m_pWidgetDialog->exec();

	// 사용자가 OK를 눌렀다면...
	if (result == 1)
	{
		for (int i=0; i<m_nDBWidgetCount; i++)
		{
			// 체크 표시되어 있는 윈도우를 띄운다.
			if (m_pWidgetDialog->isChecked(i))
			{
				if (m_ppDBWidget[i]->isVisible()) statusBar()->message("Already opened...", 3000);
				else                              m_ppDBWidget[i]->show();
			}
			else m_ppDBWidget[i]->hide();
		}

		// 사용자가 입력한 정렬 방식에 따라 윈도우를 정렬한다.
		if (m_pWidgetDialog->isTile()) m_pWS->tile();
		else                           m_pWS->cascade();
	}
}

void MainWindow::onFileLoad()
{
	DBWidget* pDBWidget = (DBWidget*)m_pWS->activeWindow();
	if (pDBWidget)
	{
		pDBWidget->load();
	}
	else statusBar()->message("SELECT any window first...", 2000);
}

void MainWindow::onFileClose()
{
	close();
}

void MainWindow::onEditClearAll()
{
	DBWidget* pDBWidget = (DBWidget*)m_pWS->activeWindow();
	if (pDBWidget)
	{
		if (pDBWidget->isVisible())
		{
			pDBWidget->clearAllEdit();
			statusBar()->message("All fields cleared...", 2000);
		}
	}
	else statusBar()->message("SELECT any window first...", 2000);
}

void MainWindow::onEditGenerateSQL()
{
	DBWidget* pDBWidget = (DBWidget*)m_pWS->activeWindow();
	if (pDBWidget)
	{
		if (pDBWidget->isVisible())
		{
			QString filename = QFileDialog::getSaveFileName(QString::null, "*.sql", this);
			if (!filename.isEmpty())
			{
				pDBWidget->generateSQL(filename);
				statusBar()->message("SQL file generated...", 2000);
			}
		}
	}
	else statusBar()->message("SELECT any window first...", 2000);
}

void MainWindow::onOptionFont()
{
	DBWidget* pDBWidget = (DBWidget*)m_pWS->activeWindow();
	if (pDBWidget)
	{
		bool ok;
		QFont font = QFontDialog::getFont(&ok, m_CurrentFont);
		if (ok)
		{
			m_CurrentFont = font;
			setFont(font);
			pDBWidget->setFont(font);
			statusBar()->message("FONT changed...", 2000);
		}
	}
	else statusBar()->message("SELECT any window first...", 2000);
}

void MainWindow::onHelpAbout()
{
	aboutWidget dlg(this, 0, TRUE);
	dlg.exec();
}

void MainWindow::windowsMenuAboutToShow()
{
	m_pWindowMenu->clear();
	int cascadeID = m_pWindowMenu->insertItem("&Cascade", m_pWS, SLOT(cascade()));
	int tileID = m_pWindowMenu->insertItem("&Tile", m_pWS, SLOT(tile()));
	if (m_pWS->windowList().isEmpty())
	{
		m_pWindowMenu->setItemEnabled(cascadeID, FALSE);
		m_pWindowMenu->setItemEnabled(tileID, FALSE);
	}
	m_pWindowMenu->insertSeparator();
	QWidgetList windows = m_pWS->windowList();
	for (int i=0; i<int(windows.count()); ++i)
	{
		int id = m_pWindowMenu->insertItem(windows.at(i)->caption(), this, SLOT(windowsMenuActivated(int)));
		m_pWindowMenu->setItemParameter(id, i);
		m_pWindowMenu->setItemChecked(id, m_pWS->activeWindow() == windows.at(i));
	}
}

void MainWindow::windowsMenuActivated(int id)
{
	QWidget* widget = m_pWS->windowList().at(id);
	if (widget) widget->setFocus();
}
