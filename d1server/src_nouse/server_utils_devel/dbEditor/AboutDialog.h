/****************************************************************************
** Form interface generated from reading ui file 'AboutDialog.ui'
**
** Created: Wed Nov 29 04:31:57 2000
**      by:  The User Interface Compiler (uic)
**
** WARNING! All changes made in this file will be lost!
****************************************************************************/
#ifndef ABOUTWIDGET_H
#define ABOUTWIDGET_H

#include <qvariant.h>
#include <qdialog.h>
class QVBoxLayout; 
class QHBoxLayout; 
class QGridLayout; 
class QLabel;
class QPushButton;

class aboutWidget : public QDialog
{ 
    Q_OBJECT

public:
    aboutWidget( QWidget* parent = 0, const char* name = 0, bool modal = FALSE, WFlags fl = 0 );
    ~aboutWidget();

    QLabel* aboutPixmap;
    QLabel* TextLabel1;
    QPushButton* PushButton1;

protected:
    bool event( QEvent* );
};

#endif // ABOUTWIDGET_H
