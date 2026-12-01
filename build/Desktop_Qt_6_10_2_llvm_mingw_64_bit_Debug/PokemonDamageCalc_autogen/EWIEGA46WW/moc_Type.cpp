/****************************************************************************
** Meta object code from reading C++ file 'Type.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../Type.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Type.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN13TypeNamespaceE_t {};
} // unnamed namespace

template <> constexpr inline auto TypeNamespace::qt_create_metaobjectdata<qt_meta_tag_ZN13TypeNamespaceE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TypeNamespace",
        "Type",
        "Normal",
        "Fire",
        "Water",
        "Electric",
        "Grass",
        "Ice",
        "Fighting",
        "Poison",
        "Ground",
        "Flying",
        "Psychic",
        "Bug",
        "Rock",
        "Ghost",
        "Dragon",
        "Dark",
        "Steel",
        "Fairy",
        "None"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'Type'
        QtMocHelpers::EnumData<Type>(1, 1, QMC::EnumIsScoped).add({
            {    2, Type::Normal },
            {    3, Type::Fire },
            {    4, Type::Water },
            {    5, Type::Electric },
            {    6, Type::Grass },
            {    7, Type::Ice },
            {    8, Type::Fighting },
            {    9, Type::Poison },
            {   10, Type::Ground },
            {   11, Type::Flying },
            {   12, Type::Psychic },
            {   13, Type::Bug },
            {   14, Type::Rock },
            {   15, Type::Ghost },
            {   16, Type::Dragon },
            {   17, Type::Dark },
            {   18, Type::Steel },
            {   19, Type::Fairy },
            {   20, Type::None },
        }),
    };
    return QtMocHelpers::metaObjectData<void, qt_meta_tag_ZN13TypeNamespaceE_t>(QMC::PropertyAccessInStaticMetaCall, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}

static constexpr auto qt_staticMetaObjectContent_ZN13TypeNamespaceE =
    TypeNamespace::qt_create_metaobjectdata<qt_meta_tag_ZN13TypeNamespaceE_t>();
static constexpr auto qt_staticMetaObjectStaticContent_ZN13TypeNamespaceE =
    qt_staticMetaObjectContent_ZN13TypeNamespaceE.staticData;
static constexpr auto qt_staticMetaObjectRelocatingContent_ZN13TypeNamespaceE =
    qt_staticMetaObjectContent_ZN13TypeNamespaceE.relocatingData;

Q_CONSTINIT const QMetaObject TypeNamespace::staticMetaObject = { {
    nullptr,
    qt_staticMetaObjectStaticContent_ZN13TypeNamespaceE.stringdata,
    qt_staticMetaObjectStaticContent_ZN13TypeNamespaceE.data,
    nullptr,
    nullptr,
    qt_staticMetaObjectRelocatingContent_ZN13TypeNamespaceE.metaTypes,
    nullptr
} };

QT_WARNING_POP
