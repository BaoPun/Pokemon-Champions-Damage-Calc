#include "Move.h"

Move::Move(int id, QString name, QString damage_class, QString description, QString type, int power) {
    this->id = id;
    this->name = name;
    this->damage_class = damage_class;
    this->description = description;
    this->power = power;

    // Type will be enum checked
    this->type = get_type_from_string(type);
}

Move::Move(const Move& move){
    this->id = move.id;
    this->name = move.name;
    this->damage_class = move.damage_class;
    this->description = move.description;
    this->power = move.power;
    this->type = move.type;
}

Move& Move::operator=(const Move& move){
    this->id = move.id;
    this->name = move.name;
    this->damage_class = move.damage_class;
    this->description = move.description;
    this->power = move.power;
    this->type = move.type;

    return *this;
}

int Move::get_id() const{
    return this->id;
}

QString Move::get_name() const{
    return this->name;
}

QString Move::get_damage_class() const{
    return this->damage_class;
}

QString Move::get_description() const{
    return this->description;
}

QString Move::get_type() const{
    return QMetaEnum::fromType<TypeNamespace::Type>().valueToKey(static_cast<int>(this->type));
}

int Move::get_power() const{
    return this->power;
}
