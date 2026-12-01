#ifndef NATURE_H
#define NATURE_H

#include <QString>
#include <QMetaEnum>

// Create an enum for the 25 natures in Pokemon
// Wrap this in a separate namespace
namespace NatureNamespace{
    Q_NAMESPACE         // meta-object support for NatureNamespace
    enum class Nature{
        // Attack
        Hardy,
        Lonely,
        Adamant,
        Naughty,
        Brave,
        // Defense
        Bold,
        Docile,
        Impish,
        Lax,
        Relaxed,
        // Sp Atk
        Modest,
        Mild,
        Bashful,
        Rash,
        Quiet,
        // Sp Def
        Calm,
        Gentle,
        Careful,
        Quirky,
        Sassy,
        // Speed
        Timid,
        Hasty,
        Jolly,
        Naive,
        Serious,
        // Error
        Error
    };
    Q_ENUM_NS(Nature)   // register the Nature namespace
}

// Custom functino to convert string to enum
// Function becomes static to prevent any linkage errors
static NatureNamespace::Nature get_nature_from_string(QString nature){
    nature = nature.toLower();
    if(nature == "hardy")
        return NatureNamespace::Nature::Hardy;
    else if(nature == "lonely")
        return NatureNamespace::Nature::Lonely;
    else if(nature == "adamant")
        return NatureNamespace::Nature::Adamant;
    else if(nature == "naughty")
        return NatureNamespace::Nature::Naughty;
    else if(nature == "brave")
        return NatureNamespace::Nature::Brave;
    else if(nature == "bold")
        return NatureNamespace::Nature::Bold;
    else if(nature == "docile")
        return NatureNamespace::Nature::Docile;
    else if(nature == "impish")
        return NatureNamespace::Nature::Impish;
    else if(nature == "lax")
        return NatureNamespace::Nature::Lax;
    else if(nature == "relaxed")
        return NatureNamespace::Nature::Relaxed;
    else if(nature == "modest")
        return NatureNamespace::Nature::Modest;
    else if(nature == "mild")
        return NatureNamespace::Nature::Mild;
    else if(nature == "bashful")
        return NatureNamespace::Nature::Bashful;
    else if(nature == "rash")
        return NatureNamespace::Nature::Rash;
    else if(nature == "quiet")
        return NatureNamespace::Nature::Quiet;
    else if(nature == "calm")
        return NatureNamespace::Nature::Calm;
    else if(nature == "gentle")
        return NatureNamespace::Nature::Gentle;
    else if(nature == "careful")
        return NatureNamespace::Nature::Careful;
    else if(nature == "quirky")
        return NatureNamespace::Nature::Quirky;
    else if(nature == "sassy")
        return NatureNamespace::Nature::Sassy;
    else if(nature == "timid")
        return NatureNamespace::Nature::Timid;
    else if(nature == "hasty")
        return NatureNamespace::Nature::Hasty;
    else if(nature == "jolly")
        return NatureNamespace::Nature::Jolly;
    else if(nature == "naive")
        return NatureNamespace::Nature::Naive;
    else if(nature == "serious")
        return NatureNamespace::Nature::Serious;
    return NatureNamespace::Nature::Error;
}

#endif // NATURE_H
