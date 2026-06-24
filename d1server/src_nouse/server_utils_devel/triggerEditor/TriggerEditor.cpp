#include <qlistview.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qfont.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qdatetime.h>
#include "DB.h"
#include "TableDesc.h"
#include "TriggerEditor.h"

#define LOG_FILENAME "BACKUP_Triggers.sql"

////////////////////////////////////////////////////////////////////////////////
// class TriggerEditor
////////////////////////////////////////////////////////////////////////////////

TriggerEditor::TriggerEditor( QWidget* parent,  const char* name, WFlags fl )
	: QWidget( parent, name, fl )
{
	m_pTableDesc = new TableDesc("Triggers");
	initLayout();
}

TriggerEditor::~TriggerEditor()
{
	if (m_pTableDesc)
	{
		delete m_pTableDesc;
		m_pTableDesc = NULL;
	}
}

void TriggerEditor::load(void)
{
	m_pListView->clear();

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	//Connection* pConn = new Connection("slayer.darkeden.com", "DARKEDEN", "elcastle", "elca005");
	assert(pConn != NULL);
	Statement* pStmt = pConn->createStatement();
	assert(pStmt != NULL);
	Result* pResult = pStmt->executeQuery("SELECT * FROM %s", m_pTableDesc->getTableName().c_str());
	assert(pResult != NULL);

	while (pResult->next())
	{
		QListViewItem* pItem = new QListViewItem(m_pListView);
		REAL_STRING    realString;

		for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
		{
			string text = pResult->getString(i+1);
			string result;

			if (m_pTableDesc->getFieldName(i) == "TriggerID")       realString.TriggerID = text;
			else if (m_pTableDesc->getFieldName(i) == "Conditions") realString.Conditions = text;
			else if (m_pTableDesc->getFieldName(i) == "Actions")    realString.Actions = text;

			for (uint j=0; j<text.size(); j++)
			{
				if (text[j] == '\t' || text[j] == '\n') result += " ";
				else                                    result += text[j];
			}

			pItem->setText(i, tr(result.c_str()));
		}

		m_RealStringList.push_back(realString);
	}

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;
}

void TriggerEditor::clearAllEdit(void)
{
}

void TriggerEditor::generateSQL(const char* szFilename)
{
	ofstream file(szFilename, ios::out | ios::trunc);
	if (!file)
	{
		cerr << "generateSQL() : 파일을 쓰기용으로 열 수가 없습니다." << endl;
		return;
	}

	loadEx();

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

	file << "\tPRIMARY KEY (" << m_pTableDesc->getPrimaryKey() << ")\n);" << endl;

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

	load();
}

void TriggerEditor::initLayout(void)
{
	setCaption("Trigger Editor");

	// 메인 그리드를 초기화시킨다.
	m_pMainGrid = new QGridLayout(this, 4, 1, 3, 3); 

	// 라인에디트 그리드를 초기화시킨다.
	m_pLEGrid              = new QGridLayout(m_pMainGrid, 2, 4);
	QLabel* pLBTriggerID   = new QLabel("TriggerID", this);
	QLabel* pLBTriggerType = new QLabel("TriggerType", this);
	QLabel* pLBNPC         = new QLabel("NPC", this);
	QLabel* pLBQuestID     = new QLabel("QuestID", this);
	m_pLETriggerID         = new QLineEdit(this);
	m_pLETriggerType       = new QLineEdit(this);
	m_pLENPC               = new QLineEdit(this);
	m_pLEQuestID           = new QLineEdit(this);
	m_pLEGrid->addWidget(pLBTriggerID,     0, 0);
	m_pLEGrid->addWidget(pLBTriggerType,   0, 1);
	m_pLEGrid->addWidget(pLBNPC,           0, 2);
	m_pLEGrid->addWidget(pLBQuestID,       0, 3);
	m_pLEGrid->addWidget(m_pLETriggerID,   1, 0);
	m_pLEGrid->addWidget(m_pLETriggerType, 1, 1);
	m_pLEGrid->addWidget(m_pLENPC,         1, 2);
	m_pLEGrid->addWidget(m_pLEQuestID,     1, 3);

	// 멀티라인에디트 그리드를 초기화시킨다.
	m_pMEGrid            = new QGridLayout(m_pMainGrid, 2, 4);
	QLabel* pMECondition = new QLabel("Conditions", this);
	QLabel* pMEAction    = new QLabel("Actions", this);
	m_pMECondition       = new QMultiLineEdit(this);
	m_pMEAction          = new QMultiLineEdit(this);
	m_pMEGrid->addWidget(pMECondition,   0, 0);
	m_pMEGrid->addWidget(pMEAction,      0, 1);
	m_pMEGrid->addWidget(m_pMECondition, 1, 0);
	m_pMEGrid->addWidget(m_pMEAction,    1, 1);

	// 버튼 그리드를 초기화시킨다.
	m_pButtonGrid = new QGridLayout(m_pMainGrid, 1, 3);
	m_pBTInsert   = new QPushButton("INSERT", this);
	m_pBTUpdate   = new QPushButton("UPDATE", this);
	m_pBTDelete   = new QPushButton("DELETE", this);

	QFont font = m_pBTInsert->font();
	font.setBold(true);

	m_pBTInsert->setFont(font);
	m_pBTUpdate->setFont(font);
	m_pBTDelete->setFont(font);
	m_pButtonGrid->addWidget(m_pBTInsert, 0, 0);
	m_pButtonGrid->addWidget(m_pBTUpdate, 0, 1);
	m_pButtonGrid->addWidget(m_pBTDelete, 0, 2);

	// 리스트 뷰를 초기화시킨다.
	m_pListView = new QListView(this);
	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		m_pListView->addColumn(m_pTableDesc->getFieldName(i).c_str());
	}
	m_pMainGrid->addWidget(m_pListView, 3, 0);

	// 시그날과 슬롯 연결
	connect(m_pListView, SIGNAL(doubleClicked(QListViewItem*)), this, SLOT(onListViewDoubleClicked(QListViewItem*)));
	connect(m_pBTInsert, SIGNAL(clicked()), this, SLOT(onClickInsert()));
	connect(m_pBTUpdate, SIGNAL(clicked()), this, SLOT(onClickUpdate()));
	connect(m_pBTDelete, SIGNAL(clicked()), this, SLOT(onClickDelete()));

	adjustSize();
}

void TriggerEditor::loadEx(void)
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
		REAL_STRING    realString;

		for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
		{
			string text = pResult->getString(i+1);
			pItem->setText(i, tr(text.c_str()));
		}

		m_RealStringList.push_back(realString);
	}

	if (pStmt) delete pStmt;
	if (pConn) delete pConn;
}

void TriggerEditor::onListViewDoubleClicked(QListViewItem* pItem)
{
	if (pItem == NULL) return;

	m_pMECondition->clear();
	m_pMEAction->clear();

	string triggerID;

	for (int i=0; i<m_pTableDesc->getFieldCount(); i++)
	{
		string fname = m_pTableDesc->getFieldName(i);

		if (fname == "TriggerID")
		{
			m_pLETriggerID->setText(pItem->text(i));
			triggerID = pItem->text(i);
		}
		else if (fname == "TriggerType") m_pLETriggerType->setText(tr(pItem->text(i)));
		else if (fname == "NPC")         m_pLENPC->setText(tr(pItem->text(i)));
		else if (fname == "QuestID")     m_pLEQuestID->setText(tr(pItem->text(i)));
		else if (fname == "Conditions")
		{
			for (list<REAL_STRING>::const_iterator itr=m_RealStringList.begin(); itr != m_RealStringList.end(); itr++)
			{
				if (triggerID == (*itr).TriggerID)
					m_pMECondition->setText(tr((*itr).Conditions.c_str()));
			}
		}
		else if (fname == "Actions")
		{
			for (list<REAL_STRING>::const_iterator itr=m_RealStringList.begin(); itr != m_RealStringList.end(); itr++)
			{
				if (triggerID == (*itr).TriggerID)
					m_pMEAction->setText(tr((*itr).Actions.c_str()));
			}
		}
	}
}

void TriggerEditor::onClickInsert()
{
	// 모든 컬럼에 정상적인 값이 입력되어 있는지 검사한다.
	if (m_pLETriggerID->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLETriggerID->setFocus();
		return;
	}
	if (m_pLETriggerType->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLETriggerType->setFocus();
		return;
	}
	if (m_pLENPC->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLENPC->setFocus();
		return;
	}
	if (m_pMECondition->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pMECondition->setFocus();
		return;
	}
	if (m_pMEAction->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pMEAction->setFocus();
		return;
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "INSERT INTO Triggers (TriggerID, TriggerType, NPC, QuestID ) VALUES (";
	sql +=       m_pLETriggerID->text()   + " ,"; // int(10)
	sql += "'" + m_pLETriggerType->text() + "',"; // enum('NPC', 'QUEST', 'MONSTER')
	sql += "'" + m_pLENPC->text()         + "',"; // varchar(20)
	if (!m_pLEQuestID->text().isEmpty()) sql += m_pLEQuestID->text() + " ,"; // int(10)
	else                                 sql += "NULL,";
	sql += "'" + m_pMECondition->text()   + "',"; // text
	sql += "'" + m_pMEAction->text()      + "')"; // text

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사해야쥐.
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	// 정상적으로 입력이 되었다면 모든 컨트롤의 내용을 지운다.
	m_pLETriggerID->clear();
	m_pLETriggerType->clear();
	m_pLENPC->clear();
	m_pLEQuestID->clear();
	m_pMECondition->clear();
	m_pMEAction->clear();

	ofstream file(LOG_FILENAME, ios::app);
	file << "###################################################################" << endl;
	file << "# " << "TABLE : Triggers " << endl;
	file << "# " << QDate::currentDate().toString() << endl;
	file << "# " << QTime::currentTime().toString() << endl;
	file << "# RECORD INSERTION" << endl;
	file << "###################################################################" << endl;
	file << sql << endl << endl;
}

void TriggerEditor::onClickUpdate()
{
	// 모든 컬럼에 정상적인 값이 입력되어 있는지 검사한다.
	if (m_pLETriggerID->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLETriggerID->setFocus();
		return;
	}
	if (m_pLETriggerType->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLETriggerType->setFocus();
		return;
	}
	if (m_pLENPC->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLENPC->setFocus();
		return;
	}
	if (m_pMECondition->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pMECondition->setFocus();
		return;
	}
	if (m_pMEAction->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pMEAction->setFocus();
		return;
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "UPDATE Triggers SET ";
	sql += "TriggerID = ";
	sql	+= m_pLETriggerID->text();
	sql += " ,"; 
	sql += "TriggerType = ";
	sql += "'";
 	sql += m_pLETriggerType->text();
 	sql += "',";
	sql += "NPC = ";
	sql += "'";
 	sql += m_pLENPC->text();
	sql += "',";
	if (!m_pLEQuestID->text().isEmpty())
	{
		sql += "QuestID = ";
		sql += m_pLEQuestID->text();
		sql += " ,";
	}
	else
	{
		sql += "QuestID = NULL,";
	}
	sql += "Conditions = ";
	sql += "'"; 
	sql += m_pMECondition->text();
	sql += "',"; 
	sql += "Actions = ";
	sql += "'";
 	sql += m_pMEAction->text();
	sql += "' ";
	sql += "WHERE TriggerID = ";
	sql += m_pLETriggerID->text();

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사해야쥐.
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	// 정상적으로 입력이 되었다면 모든 컨트롤의 내용을 지운다.
	m_pLETriggerID->clear();
	m_pLETriggerType->clear();
	m_pLENPC->clear();
	m_pLEQuestID->clear();
	m_pMECondition->clear();
	m_pMEAction->clear();

	ofstream file(LOG_FILENAME, ios::app);
	file << "###################################################################" << endl;
	file << "# " << "TABLE : Triggers " << endl;
	file << "# " << QDate::currentDate().toString() << endl;
	file << "# " << QTime::currentTime().toString() << endl;
	file << "# RECORD UPDATE" << endl;
	file << "###################################################################" << endl;
	file << sql << endl << endl;
}

void TriggerEditor::onClickDelete()
{
	// 모든 컬럼에 정상적인 값이 입력되어 있는지 검사한다.
	if (m_pLETriggerID->text().isEmpty())
	{
		QMessageBox::critical(this, "Invalid SQL", "There's NULL field!\nYou must enter some value...");
		m_pLETriggerID->setFocus();
		return;
	}

	// 모든 컬럼 값이 정상적이라면 SQL 문을 준비한다.
	string sql = "DELETE FROM Triggers WHERE TriggerID = ";
 	sql += m_pLETriggerID->text();

	Connection* pConn = new Connection("localhost", "DARKEDEN", "elcastle", "elca005");
	Statement* pStmt = pConn->createStatement();
	pStmt->executeQuery(sql.c_str());

	// 정상적으로 입력이 되었는지 검사해야쥐.
	m_pListView->clear();
	load();

	// 메모리에서 객체들을 날린다.
	if (pStmt) delete pStmt;
	if (pConn) delete pConn;

	// 정상적으로 입력이 되었다면 모든 컨트롤의 내용을 지운다.
	m_pLETriggerID->clear();
	m_pLETriggerType->clear();
	m_pLENPC->clear();
	m_pLEQuestID->clear();
	m_pMECondition->clear();
	m_pMEAction->clear();

	ofstream file(LOG_FILENAME, ios::app);
	file << "###################################################################" << endl;
	file << "# " << "TABLE : Triggers " << endl;
	file << "# " << QDate::currentDate().toString() << endl;
	file << "# " << QTime::currentTime().toString() << endl;
	file << "# RECORD DELETION" << endl;
	file << "###################################################################" << endl;
	file << sql << endl << endl;
}

