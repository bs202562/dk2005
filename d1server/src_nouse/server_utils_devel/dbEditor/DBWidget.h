////////////////////////////////////////////////////////////////////////////////
// FileName    : DBWidget.h
// Written By  : 김성민
// Description : 
// DB를 DB에서 불러와 보여주고, 추가/삭제/수정을 할 수 있게 해주는
// 위젯이다.
////////////////////////////////////////////////////////////////////////////////

#ifndef __MONSTERINFOWIDGET_H__
#define __MONSTERINFOWIDGET_H__

#include <qwidget.h>
#include <string>

////////////////////////////////////////////////////////////////////////////////
// class DBWidget
////////////////////////////////////////////////////////////////////////////////

class QMenuBar;
class QGridLayout;
class QListView;
class QListViewItem;
class QLineEdit;
class TableDesc;

class DBWidget : public QWidget
{
	Q_OBJECT

///// Member methods /////

public:
	DBWidget(TableDesc* pTableDesc, QWidget* pParent=0, const char* name=0);
	~DBWidget();

public:
	string getName(void) const;
	void   load();
	void   clearAllEdit();
	void   generateSQL(const char* szFilename);

protected:
	void initLayout(void);

public slots:
	void onListViewDoubleClicked(QListViewItem* pItem);
	void onClickInsert();
	void onClickUpdate();
	void onClickDelete();

///// Member data /////
	
private:
	TableDesc*   m_pTableDesc;
	QGridLayout* m_pMainGrid;
	QGridLayout* m_pInputGrid;
	QGridLayout* m_pButtonGrid;
	QListView*   m_pListView;
	QLineEdit**  m_ppEdit;

};


#endif
