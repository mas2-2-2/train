/****************************************************************************
** Meta object code from reading C++ file 'modelmp.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "ImitationModel/modelmp.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'modelmp.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_modelMP_t {
    QByteArrayData data[9];
    char stringdata0[132];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_modelMP_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_modelMP_t qt_meta_stringdata_modelMP = {
    {
QT_MOC_LITERAL(0, 0, 7), // "modelMP"
QT_MOC_LITERAL(1, 8, 8), // "procData"
QT_MOC_LITERAL(2, 17, 0), // ""
QT_MOC_LITERAL(3, 18, 17), // "pullFAGExtBrakeUp"
QT_MOC_LITERAL(4, 36, 19), // "pushFAGExtBrakeDown"
QT_MOC_LITERAL(5, 56, 17), // "pullARGExtBrakeUp"
QT_MOC_LITERAL(6, 74, 19), // "pushARGExtBrakeDown"
QT_MOC_LITERAL(7, 94, 17), // "pullTVMExtBrakeUp"
QT_MOC_LITERAL(8, 112, 19) // "pushTVMExtBrakeDown"

    },
    "modelMP\0procData\0\0pullFAGExtBrakeUp\0"
    "pushFAGExtBrakeDown\0pullARGExtBrakeUp\0"
    "pushARGExtBrakeDown\0pullTVMExtBrakeUp\0"
    "pushTVMExtBrakeDown"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_modelMP[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x08 /* Private */,
       3,    0,   50,    2, 0x08 /* Private */,
       4,    0,   51,    2, 0x08 /* Private */,
       5,    0,   52,    2, 0x08 /* Private */,
       6,    0,   53,    2, 0x08 /* Private */,
       7,    0,   54,    2, 0x08 /* Private */,
       8,    0,   55,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void modelMP::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<modelMP *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->procData(); break;
        case 1: _t->pullFAGExtBrakeUp(); break;
        case 2: _t->pushFAGExtBrakeDown(); break;
        case 3: _t->pullARGExtBrakeUp(); break;
        case 4: _t->pushARGExtBrakeDown(); break;
        case 5: _t->pullTVMExtBrakeUp(); break;
        case 6: _t->pushTVMExtBrakeDown(); break;
        default: ;
        }
    }
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject modelMP::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_modelMP.data,
    qt_meta_data_modelMP,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *modelMP::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *modelMP::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_modelMP.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int modelMP::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
