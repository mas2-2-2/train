/****************************************************************************
** Meta object code from reading C++ file 'mmrotmech.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "ImitationModel/Mech/mmrotmech.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mmrotmech.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MMRotMech_t {
    QByteArrayData data[5];
    char stringdata0[55];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MMRotMech_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MMRotMech_t qt_meta_stringdata_MMRotMech = {
    {
QT_MOC_LITERAL(0, 0, 9), // "MMRotMech"
QT_MOC_LITERAL(1, 10, 15), // "mechRoutineWork"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 12), // "pullBrakesUp"
QT_MOC_LITERAL(4, 40, 14) // "pushBrakesDown"

    },
    "MMRotMech\0mechRoutineWork\0\0pullBrakesUp\0"
    "pushBrakesDown"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MMRotMech[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x08 /* Private */,
       3,    0,   30,    2, 0x08 /* Private */,
       4,    0,   31,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MMRotMech::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MMRotMech *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->mechRoutineWork(); break;
        case 1: _t->pullBrakesUp(); break;
        case 2: _t->pushBrakesDown(); break;
        default: ;
        }
    }
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject MMRotMech::staticMetaObject = { {
    QMetaObject::SuperData::link<IGenericMech::staticMetaObject>(),
    qt_meta_stringdata_MMRotMech.data,
    qt_meta_data_MMRotMech,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MMRotMech::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MMRotMech::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MMRotMech.stringdata0))
        return static_cast<void*>(this);
    return IGenericMech::qt_metacast(_clname);
}

int MMRotMech::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = IGenericMech::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
