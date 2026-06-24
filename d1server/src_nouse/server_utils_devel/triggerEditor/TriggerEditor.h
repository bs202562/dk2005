#ifndef TRIGGEREDITOR_H
#define TRIGGEREDITOR_H

#include <qvariant.h>
#include <qwidget.h>
#include <list>
#include <vector>
#include <string>

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////

typedef struct 
{
	string TriggerID;
	string Conditions;
	string Actions;
} REAL_STRING;

////////////////////////////////////////////////////////////////////////////////
// class TriggerEditor
////////////////////////////////////////////////////////////////////////////////

class QGridLayout; 
class QListView;
class QListViewItem;
class QMultiLineEdit;
class QPushButton;
class TableDesc;
class QLineEdit;

class TriggerEditor : public QWidget
{ 
	Q_OBJECT

public:
	TriggerEditor( QWidget* parent = 0, const char* name = 0, WFlags fl = 0 );
	~TriggerEditor();

public:
	void load(void);
	void clearAllEdit(void);
	void generateSQL(const char* szFilename);

protected:
	void initLayout(void);
	void loadEx(void);

public slots:
	void onListViewDoubleClicked(QListViewItem* pItem);
	void onClickInsert();
	void onClickUpdate();
	void onClickDelete();

protected:
	QListView*      m_pListView;

	QLineEdit*      m_pLETriggerID;
	QLineEdit*      m_pLETriggerType;
	QLineEdit*      m_pLENPC;
	QLineEdit*      m_pLEQuestID;

	QMultiLineEdit* m_pMECondition;
	QMultiLineEdit* m_pMEAction;

	QPushButton*    m_pBTUpdate;
	QPushButton*    m_pBTInsert;
	QPushButton*    m_pBTDelete;

	QGridLayout*    m_pMainGrid;
	QGridLayout*    m_pLEGrid;
	QGridLayout*    m_pMEGrid;
	QGridLayout*    m_pButtonGrid;

	TableDesc*      m_pTableDesc;

	list<REAL_STRING> m_RealStringList;

};

#endif // TRIGGEREDITOR_H
