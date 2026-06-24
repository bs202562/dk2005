////////////////////////////////////////////////////////////////////////////////
// FileName    : WidgetDialog.h
// Written By  : ±è¼º¹Î
// Description : 
////////////////////////////////////////////////////////////////////////////////

#ifndef __WIDGETDIALOG_H__
#define __WIDGETDIALOG_H__

#include <qdialog.h>

////////////////////////////////////////////////////////////////////////////////
// class WidgetDialog
////////////////////////////////////////////////////////////////////////////////

class QGridLayout;
class QCheckBox;
class QRadioButton;

class WidgetDialog : public QDialog
{
	Q_OBJECT

///// Member methods /////

public:
	WidgetDialog(QWidget* pParent=0, const char* name=0, bool bModal=true);
	~WidgetDialog();

public:
	bool isChecked(int index);
	void setCheck(int index, bool value);
	bool isTile(void);

protected:
	void initLayout(void);

public slots:
	void onClickOK();
	void onClickCancel();

///// Member data /////
	
private:
	QGridLayout*  m_pMainGrid;
	QGridLayout*  m_pCheckGrid;
	QGridLayout*  m_pRadioGrid;
	QGridLayout*  m_pButtonGrid;
	QCheckBox**   m_ppCheckBox;
	int           m_nCheckCount;
	QRadioButton* m_pRBCascade;
	QRadioButton* m_pRBTile;

};


#endif
