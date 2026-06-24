////////////////////////////////////////////////////////////////////////////////
// FileName    : WidgetDialog.cpp
// Written By  : 김성민
// Description : 
// DB를 DB에서 불러와 보여주고, 추가/삭제/수정을 할 수 있게 해주는
// 위젯이다.
////////////////////////////////////////////////////////////////////////////////

#include <qwidget.h>
#include <qlayout.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qcheckbox.h>
#include <qradiobutton.h>
#include <qbuttongroup.h>
#include <qvbox.h>
#include "WidgetDialog.h"
#include "DB.h"

WidgetDialog::WidgetDialog(QWidget* pParent, const char* name, bool bModal)
	: QDialog(pParent, name, bModal)
{
	setCaption("Select Table");
	initLayout();
}

WidgetDialog::~WidgetDialog()
{
	if (m_pRBCascade) 
	{
		delete m_pRBCascade;
		m_pRBCascade = NULL;
	}

	if (m_pRBTile) 
	{
		delete m_pRBTile;
		m_pRBTile = NULL;
	}
	cout << "Finalizing Widget Dialog : " << endl;
	if (m_ppCheckBox)
	{
		for (int i=0; i<m_nCheckCount;i++)
		{
			delete [] m_ppCheckBox;
			m_ppCheckBox = NULL;
			cout << ".";
		}
	}
	cout << "Finished." << endl;
}

bool WidgetDialog::isChecked(int i)
{
	if (i < 0 || i >= m_nCheckCount) return false;

	return m_ppCheckBox[i]->isChecked();
}

void WidgetDialog::setCheck(int i, bool value)
{
	if (i < 0 || i >= m_nCheckCount) return;

	m_ppCheckBox[i]->setChecked(value);
}

bool WidgetDialog::isTile(void)
{
	return m_pRBTile->isChecked();
}

void WidgetDialog::initLayout(void)
{

	m_nCheckCount = 0;

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	Result* pResult = pStmt->executeQuery("show tables");

	// check grid
	m_pCheckGrid = new QGridLayout((pResult->getRowCount()-20)/4, 4);
	m_ppCheckBox = new QCheckBox*[(pResult->getRowCount()-20)];

	cout << "Initializing Widget Dialog : " << endl;
	
	while (pResult->next())
	{
		string name = pResult->getString(1);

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
			m_ppCheckBox[m_nCheckCount] = new QCheckBox(name.c_str(), this);
			int rowPos = m_nCheckCount/4;
			int colPos = m_nCheckCount%4;
			m_pCheckGrid->addWidget(m_ppCheckBox[m_nCheckCount], rowPos, colPos);
			m_nCheckCount++;
			cout << ".";
		}
	}

	if (pConn) delete pConn;
	if (pStmt) delete pStmt;

	cout << "Finished." << endl;

	// radio grid
	QButtonGroup* pButtonGroup = new QButtonGroup("Windows Positioning", this);
	QGridLayout*  pGrid        = new QGridLayout(pButtonGroup, 1, 2);
	m_pRBCascade               = new QRadioButton("Cascade", pButtonGroup);
	m_pRBTile                  = new QRadioButton("Tile", pButtonGroup);
	pGrid->addWidget(m_pRBCascade, 0, 0);
	pGrid->addWidget(m_pRBTile, 0, 1);

	m_pRBTile->setChecked(TRUE);

	// button grid
	m_pButtonGrid = new QGridLayout(1, 2);
	QPushButton* pButtonOK = new QPushButton("OK", this);
	QPushButton* pButtonCancel = new QPushButton("Cancel", this);
	m_pButtonGrid->addWidget(pButtonOK, 0, 0);
	m_pButtonGrid->addWidget(pButtonCancel, 0, 1);

	m_pMainGrid = new QGridLayout(this, 3, 1, 3, 3);
	m_pMainGrid->addLayout(m_pCheckGrid,  0, 0);
	m_pMainGrid->addWidget(pButtonGroup,  1, 0);
	m_pMainGrid->addLayout(m_pButtonGrid, 2, 0);

	connect(pButtonOK, SIGNAL(clicked()), this, SLOT(onClickOK()));
	connect(pButtonCancel, SIGNAL(clicked()), this, SLOT(onClickCancel()));
}

void WidgetDialog::onClickOK()
{
	done(1);
}

void WidgetDialog::onClickCancel()
{
	done(0);
}
