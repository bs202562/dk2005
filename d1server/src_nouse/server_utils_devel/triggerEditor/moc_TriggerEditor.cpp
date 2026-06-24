/****************************************************************************
** TriggerEditor meta object code from reading C++ file 'TriggerEditor.h'
**
** Created: Thu Feb 14 13:50:58 2002
**      by: The Qt MOC ($Id:  qt/moc_yacc.cpp   3.0.1   edited Dec 12 07:57 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#undef QT_NO_COMPAT
#include "TriggerEditor.h"
#include <qmetaobject.h>
#include <qapplication.h>

#include <private/qucomextra_p.h>
#if !defined(Q_MOC_OUTPUT_REVISION) || (Q_MOC_OUTPUT_REVISION != 19)
#error "This file was generated using the moc from 3.0.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

const char *TriggerEditor::className() const
{
    return "TriggerEditor";
}

QMetaObject *TriggerEditor::metaObj = 0;
static QMetaObjectCleanUp cleanUp_TriggerEditor;

#ifndef QT_NO_TRANSLATION
QString TriggerEditor::tr( const char *s, const char *c )
{
    if ( qApp )
	return qApp->translate( "TriggerEditor", s, c, QApplication::DefaultCodec );
    else
	return QString::fromLatin1( s );
}
#ifndef QT_NO_TRANSLATION_UTF8
QString TriggerEditor::trUtf8( const char *s, const char *c )
{
    if ( qApp )
	return qApp->translate( "TriggerEditor", s, c, QApplication::UnicodeUTF8 );
    else
	return QString::fromUtf8( s );
}
#endif // QT_NO_TRANSLATION_UTF8

#endif // QT_NO_TRANSLATION

QMetaObject* TriggerEditor::staticMetaObject()
{
    if ( metaObj )
	return metaObj;
    QMetaObject* parentObject = QWidget::staticMetaObject();
    static const QUParameter param_slot_0[] = {
	{ "pItem", &static_QUType_ptr, "QListViewItem", QUParameter::In }
    };
    static const QUMethod slot_0 = {"onListViewDoubleClicked", 1, param_slot_0 };
    static const QUMethod slot_1 = {"onClickInsert", 0, 0 };
    static const QUMethod slot_2 = {"onClickUpdate", 0, 0 };
    static const QUMethod slot_3 = {"onClickDelete", 0, 0 };
    static const QMetaData slot_tbl[] = {
	{ "onListViewDoubleClicked(QListViewItem*)", &slot_0, QMetaData::Public },
	{ "onClickInsert()", &slot_1, QMetaData::Public },
	{ "onClickUpdate()", &slot_2, QMetaData::Public },
	{ "onClickDelete()", &slot_3, QMetaData::Public }
    };
    metaObj = QMetaObject::new_metaobject(
	"TriggerEditor", parentObject,
	slot_tbl, 4,
	0, 0,
#ifndef QT_NO_PROPERTIES
	0, 0,
	0, 0,
#endif // QT_NO_PROPERTIES
	0, 0 );
    cleanUp_TriggerEditor.setMetaObject( metaObj );
    return metaObj;
}

void* TriggerEditor::qt_cast( const char* clname )
{
    if ( !qstrcmp( clname, "TriggerEditor" ) ) return (TriggerEditor*)this;
    return QWidget::qt_cast( clname );
}

bool TriggerEditor::qt_invoke( int _id, QUObject* _o )
{
    switch ( _id - staticMetaObject()->slotOffset() ) {
    case 0: onListViewDoubleClicked((QListViewItem*)static_QUType_ptr.get(_o+1)); break;
    case 1: onClickInsert(); break;
    case 2: onClickUpdate(); break;
    case 3: onClickDelete(); break;
    default:
	return QWidget::qt_invoke( _id, _o );
    }
    return TRUE;
}

bool TriggerEditor::qt_emit( int _id, QUObject* _o )
{
    return QWidget::qt_emit(_id,_o);
}
#ifndef QT_NO_PROPERTIES

bool TriggerEditor::qt_property( int _id, int _f, QVariant* _v)
{
    return QWidget::qt_property( _id, _f, _v);
}
#endif // QT_NO_PROPERTIES
