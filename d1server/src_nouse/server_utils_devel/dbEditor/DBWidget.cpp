////////////////////////////////////////////////////////////////////////////////
// FileName    : DBWidget.cpp
// Written By  : 김성민
// Description : 
// DB를 DB에서 불러와 보여주고, 추가/삭제/수정을 할 수 있게 해주는
// 위젯이다.
////////////////////////////////////////////////////////////////////////////////

#include <qwidget.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qlineedit.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qdatetime.h>
#include <qfont.h>
#include <assert.h>
#include <stdlib.h>
#include <fstream.h>
#include "DB.h"
#include "TableDesc.h"
#include "DBWidget.h"

#define LOG_FILENAME "BACKUP_DB.log"

DBWidget::DBWidget(TableDesc* pDesc, QWidget* pParent, const char* name)
	: QWidget(pParent, name)
{
	m_pTableDesc = pDesc;
	setIcon(QPixmap("document.xpm"));
	initLayout();

	cout << ".";
}

DBWidget::~DBWidget()
{
	if (m_pTableDesc)
	{
		delete m_pTableDesc;
		m_pTableDesc = NULL;
	}
}

string DBWidget::getName(void) const
{
	if (m_pTableDesc) return m_pTableDesc->getTableName();
	return "";
}

void DBWidget::load()
{
	m_pListView->clear();

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	assert(pConn != NULL);
	Statement* pStmt = pConn->createStatement();
	assert(pStmt != NULL);
	Result* pResult = pStmt->executeQuery("SELECT * FROM %s", m_pTableDesc->getTableName().c_str());
	assert(pResult != NULL);

	while (pResult->next())
	{
		QListViewItem* pItem = new QListViewItem(m_pListView);
		for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
			pItem->setText(i, pResult->getString(i+1).c_str());
		pItem->invalidateHeight();
	}
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;
}

void DBWidget::clearAllEdit()
{
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
		m_ppEdit[i]->clear();
}

void DBWidget::generateSQL(const char* szFilename)
{
	cout << "SQL 파일을 만듭니다." << endl;

	ofstream file(szFilename, ios::out | ios::trunc);
	if (!file)
	{
		cerr << "generateSQL() : 파일을 쓰기용으로 열 수가 없습니다." << endl;
		return;
	}

	cout << "CREATE 구문을 만듭니다." << endl;

	// CREATE TABLE 구문을 만든다.
	int maxLength = m_pTableDesc->getFieldNameMaxLength();
	int curLength = 0, i, j;

	file << "CREATE TABLE " << m_pTableDesc->getTableName() << " (" << endl;
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		file << "\t" << m_pTableDesc->getFieldName(i) << " ";
		curLength = m_pTableDesc->getFieldName(i).size();
		for (int j=0; j<maxLength-curLength; j++) file << " ";
		file << m_pTableDesc->getDetailFieldType(i) << "," << endl;
	}

	cout << "프라이머리키를 만듭니다." << endl;

	file << "\tPRIMARY KEY (" << m_pTableDesc->getPrimaryKey() << ")\n);" << endl;

	cout << "INSERT 구문을 만듭니다." << endl;

	// INSERT INTO 구문을 만든다.
	QListViewItemIterator itr(m_pListView);
	for (; itr.current(); ++itr)
	{
		// INSERT INTO...
		file << endl << endl;
		file << "INSERT INTO " << m_pTableDesc->getTableName() << "(";
		for (i=0; i<m_pTableDesc->getFieldCount(); i++)
		{
			if (i == m_pTableDesc->getFieldCount()-1) file << m_pTableDesc->getFieldName(i);
			else                                      file << m_pTableDesc->getFieldName(i) << ",";
		}
		file << ")\nVALUES (" << endl;
		
		// 주석 처리를 예쁘게 하기 위해서 필드 중에서 가장 긴 길이를 
		// 가진 놈의 길이를 알아낸다.
		maxLength = 0;
		for (i=0; i<m_pTableDesc->getFieldCount(); i++)
			if (itr.current()->text(i).length() > (uint)maxLength)
				maxLength = (int)(itr.current()->text(i).length());
		maxLength += 2;

		// 실제값들을...
		for (i=0; i<m_pTableDesc->getFieldCount(); i++)
		{
			if (m_pTableDesc->getFieldType(i) == FTYPE_INT)
			{
				file << "\t" << itr.current()->text(i);
				if (i == m_pTableDesc->getFieldCount()-1) file << " ";
				else                                      file << ",";
				curLength = (int)(itr.current()->text(i).length());
				for (j=0;	j<maxLength-curLength; j++) file << " ";
				file << "# " << m_pTableDesc->getFieldName(i) << endl;
			}
			else
			{
				file << "\t'" << itr.current()->text(i);
				if (i == m_pTableDesc->getFieldCount()-1) file << "' ";
				else                                      file << "',";
				curLength = (int)(itr.current()->text(i).length());
				for (j=0;	j<maxLength-curLength-2; j++) file << " ";
				file << "# " << m_pTableDesc->getFieldName(i) << endl;
			}
		}

		file << ");" << endl;
	}
	
	cout << "SQL 파일 만들기를 완료했습니다." << endl;
}

int min(int value1, int value2)
{
	return ((value1 < value2) ? value1 : value2);
}

#define WIDGET_PER_LINE 4

void DBWidget::initLayout(void)
{
	// 메인 그리드를 초기화시킨다.
	m_pMainGrid = new QGridLayout(this, 3, 1, 3, 3);

	// 인풋 그리드의 행과 열 수를 구한다.
	int fieldCount = m_pTableDesc->getFieldCount();
	int rows = min(1, fieldCount/WIDGET_PER_LINE)*2;
	int cols = (fieldCount < WIDGET_PER_LINE) ? fieldCount : WIDGET_PER_LINE;
	int rowPos, colPos;

	m_ppEdit = new QLineEdit*[m_pTableDesc->getFieldCount()];
	CHECK_PTR(m_ppEdit);
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
		m_ppEdit[i] = NULL;

	// 인풋 그리드를 초기화시킨다.
	m_pInputGrid = new QGridLayout(m_pMainGrid, rows, cols);
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		rowPos = i/WIDGET_PER_LINE*2;
		colPos = i%WIDGET_PER_LINE;
		string buttonLabel = m_pTableDesc->getFieldName(i);
		if (buttonLabel == m_pTableDesc->getPrimaryKey()) buttonLabel += " (PRIMARY)";
		QLabel* pLabel = new QLabel(buttonLabel.c_str(), this);
		QFont font = pLabel->font();
		font.setBold(true);
		pLabel->setFont(font);
		m_pInputGrid->addWidget(pLabel, rowPos, colPos); 
		rowPos = i/WIDGET_PER_LINE*2+1;
		colPos = i%WIDGET_PER_LINE;
		m_ppEdit[i] = new QLineEdit(this);
		m_pInputGrid->addWidget(m_ppEdit[i], rowPos, colPos);
	}

	// 버튼 그리드를 초기화시킨다.
	m_pButtonGrid = new QGridLayout(m_pMainGrid, 1, 3);
	QPushButton* pButtonInsert = new QPushButton("INSERT", this);
	CHECK_PTR(pButtonInsert);
	QPushButton* pButtonUpdate = new QPushButton("UPDATE", this);
	CHECK_PTR(pButtonUpdate);
	QPushButton* pButtonDelete = new QPushButton("DELETE", this);
	CHECK_PTR(pButtonDelete);
	QFont font = pButtonInsert->font();
	font.setBold(true);
	pButtonInsert->setFont(font);
	pButtonUpdate->setFont(font);
	pButtonDelete->setFont(font);
	m_pButtonGrid->addWidget(pButtonInsert, 0, 0);
	m_pButtonGrid->addWidget(pButtonUpdate, 0, 1);
	m_pButtonGrid->addWidget(pButtonDelete, 0, 2);

	// 리스트뷰를 초기화시킨다.
	m_pListView = new QListView(this);
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
		m_pListView->addColumn(m_pTableDesc->getFieldName(i).c_str());
	m_pListView->setSelectionMode(QListView::Single);
	m_pListView->setAllColumnsShowFocus(TRUE);
	//m_pListView->setSorting(-1);

	// 그리드에 위젯을 더한다.
	//m_pMainGrid->addLayout(m_pInputGrid,  0, 0);
	//m_pMainGrid->addLayout(m_pButtonGrid, 1, 0);
	m_pMainGrid->addWidget(m_pListView,   2, 0);

	// 시그날과 슬롯 연결
	connect(m_pListView, SIGNAL(doubleClicked(QListViewItem*)), this, SLOT(onListViewDoubleClicked(QListViewItem*)));
	connect(pButtonInsert, SIGNAL(clicked()), this, SLOT(onClickInsert()));
	connect(pButtonUpdate, SIGNAL(clicked()), this, SLOT(onClickUpdate()));
	connect(pButtonDelete, SIGNAL(clicked()), this, SLOT(onClickDelete()));
}

void DBWidget::onListViewDoubleClicked(QListViewItem* pItem)
{
	if (pItem == NULL) return;

	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		m_ppEdit[i]->setText(pItem->text(i));
	}
}

void DBWidget::onClickInsert()
{
	int i=0;

	// 모든 컬럼에 정상적인 값이 입력되어 있는지 검사한다.
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		// NULL이 허용되지 않고, 컬럼이 비어있다면...오류메시지를...
		if (m_pTableDesc->getNull(i) == false && m_ppEdit[i]->text().isEmpty())
		{
			QMessageBox::critical(this, "Invalid SQL", "Thers's NULL field!\nYou must enter some value...");
			m_ppEdit[i]->setFocus();
			return;
		}
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "INSERT INTO " + m_pTableDesc->getTableName() + "(";
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		if (i == m_pTableDesc->getFieldCount()-1) sql += m_pTableDesc->getFieldName(i);
		else                                      sql += m_pTableDesc->getFieldName(i) + ",";
	}
	sql += ") VALUES (";
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		if (m_pTableDesc->getFieldType(i) == FTYPE_INT)
		{
			sql += m_ppEdit[i]->text();
			if (i == m_pTableDesc->getFieldCount()-1) sql += " ";
			else                                      sql += ",";
		}
		else
		{
			sql += "'" + m_ppEdit[i]->text() + "'";
			if (i == m_pTableDesc->getFieldCount()-1) sql += " ";
			else                                      sql += ",";
		}
	}
	sql += ")";

	Connection* pConn   = NULL;
	Statement*  pStmt   = NULL;
	Result*     pResult = NULL;
	
	pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	assert(pConn != NULL);
	pStmt = pConn->createStatement();
	assert(pStmt != NULL);
	pResult = pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사를 해야쥐...
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	// 정상적으로 입력이 되었다면, 모든 라인에디트 컨트롤을 비운다.
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		m_ppEdit[i]->clear();
	}

	ofstream file(LOG_FILENAME, ios::app);
	QDate curDate = QDate::currentDate();
	QTime curTime = QTime::currentTime();
	file << "################################################################" << endl;
	file << "# " << "TABLE : " << m_pTableDesc->getTableName() << endl;
	file << "# " << curDate.toString() << endl;
	file << "# " << curTime.toString() << endl;
	file << "# RECORD INSERTION" << endl;
	file << "################################################################" << endl;
	file << sql << endl << endl;
}

void DBWidget::onClickUpdate()
{
	int i=0;
	int PK = m_pTableDesc->getPrimaryKeyIndex();

	// 모든 컬럼에 정상적인 값이 입력되어 있는지 검사한다.
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		// NULL이 허용되지 않고, 컬럼이 비어있다면...오류메시지를...
		if (m_pTableDesc->getNull(i) == false && m_ppEdit[i]->text().isEmpty())
		{
			QMessageBox::critical(this, "Invalid SQL", "Thers's NULL field!\nYou must enter some value...");
			m_ppEdit[i]->setFocus();
			return;
		}
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "UPDATE " + m_pTableDesc->getTableName() + " SET ";
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		// 필드 이름
		sql += m_pTableDesc->getFieldName(i) + "=";
		// 넣을 값.
		if (m_pTableDesc->getFieldType(i) == FTYPE_INT)
		{
			sql += m_ppEdit[i]->text();
			if (i == m_pTableDesc->getFieldCount()-1) sql += " ";
			else                                      sql += ",";
		}
		else
		{
			sql += "'" + m_ppEdit[i]->text() + "'";
			if (i == m_pTableDesc->getFieldCount()-1) sql += " ";
			else                                      sql += ",";
		}
	}
	sql += "WHERE " + m_pTableDesc->getPrimaryKey() + "=";
	if (m_pTableDesc->getFieldType(PK) == FTYPE_INT) sql += m_ppEdit[PK]->text();
	else                                             sql += "'" + m_ppEdit[PK]->text() + "'";

	Connection* pConn   = NULL;
	Statement*  pStmt   = NULL;
	Result*     pResult = NULL;
	
	pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	assert(pConn != NULL);
	pStmt = pConn->createStatement();
	assert(pStmt != NULL);
	pResult = pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사를 해야쥐...
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	// 정상적으로 입력이 되었다면, 모든 라인에디트 컨트롤을 비운다.
	for (i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		m_ppEdit[i]->clear();
	}

	ofstream file(LOG_FILENAME, ios::app);
	QDate curDate = QDate::currentDate();
	QTime curTime = QTime::currentTime();
	file << "################################################################" << endl;
	file << "# " << "TABLE : " << m_pTableDesc->getTableName() << endl;
	file << "# " << curDate.toString() << endl;
	file << "# " << curTime.toString() << endl;
	file << "# RECORD UPDATE" << endl;
	file << "################################################################" << endl;
	file << sql << endl << endl;
}

void DBWidget::onClickDelete()
{
	int PK = m_pTableDesc->getPrimaryKeyIndex();

	// 레코드를 지울 때 사용하는 프라이머리 키 값이 정상적으로 입력되어 있는지 검사한다.
	if (m_ppEdit[PK]->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "Primary key value needed to delete record from table.");
		m_ppEdit[PK]->setFocus();
		return;
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "DELETE FROM " + m_pTableDesc->getTableName() + " WHERE " + m_pTableDesc->getPrimaryKey() + "=";
	if (m_pTableDesc->getFieldType(PK) == FTYPE_INT) sql += m_ppEdit[PK]->text();
	else                                             sql += "'" + m_ppEdit[PK]->text() + "'";

	// 지운다.
	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	assert(pConn != NULL);
	Statement* pStmt = pConn->createStatement();
	assert(pStmt != NULL);
	pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사를 해야쥐...
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	ofstream file(LOG_FILENAME, ios::app);
	QDate curDate = QDate::currentDate();
	QTime curTime = QTime::currentTime();
	file << "################################################################" << endl;
	file << "# " << "TABLE : " << m_pTableDesc->getTableName() << endl;
	file << "# " << curDate.toString() << endl;
	file << "# " << curTime.toString() << endl;
	file << "# RECORD DELETION" << endl;
	file << "################################################################" << endl;
	file << sql << endl << endl;
}

