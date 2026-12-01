#ifndef TYPE_H
#define TYPE_H

#include <QString>
#include <QMetaEnum>

// Create an enum for the 18 different types in Pokemon
// Wrap this in a namespace
namespace TypeNamespace{
    Q_NAMESPACE     // meta-object support for TypeNamespace
    enum class Type{
        Normal,
        Fire,
        Water,
        Electric,
        Grass,
        Ice,
        Fighting,
        Poison,
        Ground,
        Flying,
        Psychic,
        Bug,
        Rock,
        Ghost,
        Dragon,
        Dark,
        Steel,
        Fairy,
        None
    };
    Q_ENUM_NS(Type) // register the Type namespace
}

// Custom function to convert string to enum
// Function becomes static so that we prevent linkage errors
static TypeNamespace::Type get_type_from_string(QString type){
    type = type.toLower();
    if(type == "normal")
        return TypeNamespace::Type::Normal;
    else if(type == "fire")
        return TypeNamespace::Type::Fire;
    else if(type == "water")
        return TypeNamespace::Type::Water;
    else if(type == "electric")
        return TypeNamespace::Type::Electric;
    else if(type == "grass")
        return TypeNamespace::Type::Grass;
    else if(type == "ice")
        return TypeNamespace::Type::Ice;
    else if(type == "fighting")
        return TypeNamespace::Type::Fighting;
    else if(type == "poison")
        return TypeNamespace::Type::Poison;
    else if(type == "ground")
        return TypeNamespace::Type::Ground;
    else if(type == "flying")
        return TypeNamespace::Type::Flying;
    else if(type == "psychic")
        return TypeNamespace::Type::Psychic;
    else if(type == "bug")
        return TypeNamespace::Type::Bug;
    else if(type == "rock")
        return TypeNamespace::Type::Rock;
    else if(type == "ghost")
        return TypeNamespace::Type::Ghost;
    else if(type == "dragon")
        return TypeNamespace::Type::Dragon;
    else if(type == "dark")
        return TypeNamespace::Type::Dark;
    else if(type == "steel")
        return TypeNamespace::Type::Steel;
    else if(type == "fairy")
        return TypeNamespace::Type::Fairy;
    return TypeNamespace::Type::None;
}


#endif // TYPE_H
