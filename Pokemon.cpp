#include "Pokemon.h"

Pokemon::Pokemon(
    int id,
    QString name,
    QString type_1, QString type_2,
    int hp, int atk, int def, int sp_atk, int sp_def, int speed) {
    this->id = id;
    this->name = name;
    this->type_1 = get_type_from_string(type_1);
    this->type_2 = get_type_from_string(type_2);
    this->hp = hp;
    this->atk = atk;
    this->def = def;
    this->sp_atk = sp_atk;
    this->sp_def = sp_def;
    this->speed = speed;

    // Set others to 0
    this->atk_stage = 0;
    this->def_stage = 0;
    this->sp_atk_stage = 0;
    this->sp_def_stage = 0;
    this->speed_stage = 0;
    this->hp_ev = 0;
    this->atk_ev = 0;
    this->def_ev = 0;
    this->sp_atk_ev = 0;
    this->sp_def_ev = 0;
    this->speed_ev = 0;
    this->nature = NatureNamespace::Nature::Error;
    this->nature_modifier["hp"] = 1.0;
    this->nature_modifier["atk"] = 1.0;
    this->nature_modifier["def"] = 1.0;
    this->nature_modifier["sp_atk"] = 1.0;
    this->nature_modifier["sp_def"] = 1.0;
    this->nature_modifier["speed"] = 1.0;
}

Pokemon::Pokemon(const Pokemon& pokemon){
    this->id = pokemon.id;
    this->name = pokemon.name;
    this->type_1 = pokemon.type_1;
    this->type_2 = pokemon.type_2;
    this->hp = pokemon.hp;
    this->atk = pokemon.atk;
    this->def = pokemon.def;
    this->sp_atk = pokemon.sp_atk;
    this->sp_def = pokemon.sp_def;
    this->speed = pokemon.speed;
    this->atk_stage = pokemon.atk_stage;
    this->def_stage = pokemon.def_stage;
    this->sp_atk_stage = pokemon.sp_atk_stage;
    this->sp_def_stage = pokemon.sp_def_stage;
    this->speed_stage = pokemon.speed_stage;
    this->hp_ev = pokemon.hp_ev;
    this->atk_ev = pokemon.atk_ev;
    this->def_ev = pokemon.def_ev;
    this->sp_atk_ev = pokemon.sp_atk_ev;
    this->sp_def_ev = pokemon.sp_def_ev;
    this->speed_ev = pokemon.speed_ev;
    this->nature = pokemon.nature;
    this->nature_modifier["hp"] = pokemon.nature_modifier["hp"];
    this->nature_modifier["atk"] = pokemon.nature_modifier["atk"];
    this->nature_modifier["def"] = pokemon.nature_modifier["def"];
    this->nature_modifier["sp_atk"] = pokemon.nature_modifier["sp_atk"];
    this->nature_modifier["sp_def"] = pokemon.nature_modifier["sp_def"];
    this->nature_modifier["speed"] = pokemon.nature_modifier["speed"];
}

Pokemon& Pokemon::operator=(const Pokemon& pokemon){
    this->id = pokemon.id;
    this->name = pokemon.name;
    this->type_1 = pokemon.type_1;
    this->type_2 = pokemon.type_2;
    this->hp = pokemon.hp;
    this->atk = pokemon.atk;
    this->def = pokemon.def;
    this->sp_atk = pokemon.sp_atk;
    this->sp_def = pokemon.sp_def;
    this->speed = pokemon.speed;
    this->atk_stage = pokemon.atk_stage;
    this->def_stage = pokemon.def_stage;
    this->sp_atk_stage = pokemon.sp_atk_stage;
    this->sp_def_stage = pokemon.sp_def_stage;
    this->speed_stage = pokemon.speed_stage;
    this->hp_ev = pokemon.hp_ev;
    this->atk_ev = pokemon.atk_ev;
    this->def_ev = pokemon.def_ev;
    this->sp_atk_ev = pokemon.sp_atk_ev;
    this->sp_def_ev = pokemon.sp_def_ev;
    this->speed_ev = pokemon.speed_ev;
    this->nature = pokemon.nature;
    this->nature_modifier["hp"] = pokemon.nature_modifier["hp"];
    this->nature_modifier["atk"] = pokemon.nature_modifier["atk"];
    this->nature_modifier["def"] = pokemon.nature_modifier["def"];
    this->nature_modifier["sp_atk"] = pokemon.nature_modifier["sp_atk"];
    this->nature_modifier["sp_def"] = pokemon.nature_modifier["sp_def"];
    this->nature_modifier["speed"] = pokemon.nature_modifier["speed"];
    return *this;
}

int Pokemon::get_id() const{
    return this->id;
}

QString Pokemon::get_name() const{
    return this->name;
}

QString Pokemon::get_type_1() const{
    return QMetaEnum::fromType<TypeNamespace::Type>().valueToKey(static_cast<int>(this->type_1));
}

QString Pokemon::get_type_2() const{
    return QMetaEnum::fromType<TypeNamespace::Type>().valueToKey(static_cast<int>(this->type_2));
}

int Pokemon::get_hp() const{
    return this->hp;
}

int Pokemon::get_atk() const{
    return this->atk;
}

int Pokemon::get_def() const{
    return this->def;
}

int Pokemon::get_sp_atk() const{
    return this->sp_atk;
}

int Pokemon::get_sp_def() const{
    return this->sp_def;
}

int Pokemon::get_speed() const{
    return this->speed;
}

void Pokemon::set_hp_evs(int hp_ev){
    this->hp_ev = hp_ev;
}

void Pokemon::set_atk_evs(int atk_ev){
    this->atk_ev = atk_ev;
}

void Pokemon::set_def_evs(int def_ev){
    this->def_ev = def_ev;
}

void Pokemon::set_sp_atk_evs(int sp_atk_ev){
    this->sp_atk_ev = sp_atk_ev;
}

void Pokemon::set_sp_def_evs(int sp_def_ev){
    this->sp_def_ev = sp_def_ev;
}

void Pokemon::set_speed_evs(int speed_ev){
    this->speed_ev = speed_ev;
}

void Pokemon::set_nature(NatureNamespace::Nature nature){
    this->nature = nature;
    QString value = QMetaEnum::fromType<NatureNamespace::Nature>().valueToKey(static_cast<int>(this->nature));

    // Reset modifiers back to normal
    this->nature_modifier["hp"] = 1.0;
    this->nature_modifier["atk"] = 1.0;
    this->nature_modifier["def"] = 1.0;
    this->nature_modifier["sp_atk"] = 1.0;
    this->nature_modifier["sp_def"] = 1.0;
    this->nature_modifier["speed"] = 1.0;

    // Determine new multipliers based on nature
    // Attack
    if(value == "Lonely"){
        this->nature_modifier["atk"] = 1.1;
        this->nature_modifier["def"] = 0.9;
    }
    else if(value == "Adamant"){
        this->nature_modifier["atk"] = 1.1;
        this->nature_modifier["sp_atk"] = 0.9;
    }
    else if(value == "Naughty"){
        this->nature_modifier["atk"] = 1.1;
        this->nature_modifier["sp_def"] = 0.9;
    }
    else if(value == "Brave"){
        this->nature_modifier["atk"] = 1.1;
        this->nature_modifier["speed"] = 0.9;
    }

    // Defense
    else if(value == "Bold"){
        this->nature_modifier["def"] = 1.1;
        this->nature_modifier["atk"] = 0.9;
    }
    else if(value == "Impish"){
        this->nature_modifier["def"] = 1.1;
        this->nature_modifier["sp_atk"] = 0.9;
    }
    else if(value == "Lax"){
        this->nature_modifier["def"] = 1.1;
        this->nature_modifier["sp_def"] = 0.9;
    }
    else if(value == "Relaxed"){
        this->nature_modifier["def"] = 1.1;
        this->nature_modifier["speed"] = 0.9;
    }
    // Sp atk
    else if(value == "Modest"){
        this->nature_modifier["sp_atk"] = 1.1;
        this->nature_modifier["atk"] = 0.9;
    }
    else if(value == "Mild"){
        this->nature_modifier["sp_atk"] = 1.1;
        this->nature_modifier["def"] = 0.9;
    }
    else if(value == "Rash"){
        this->nature_modifier["sp_atk"] = 1.1;
        this->nature_modifier["sp_def"] = 0.9;
    }
    else if(value == "Quiet"){
        this->nature_modifier["sp_atk"] = 1.1;
        this->nature_modifier["speed"] = 0.9;
    }
    // Sp def
    else if(value == "Calm"){
        this->nature_modifier["sp_def"] = 1.1;
        this->nature_modifier["atk"] = 0.9;
    }
    else if(value == "Gentle"){
        this->nature_modifier["sp_def"] = 1.1;
        this->nature_modifier["def"] = 0.9;
    }
    else if(value == "Careful"){
        this->nature_modifier["sp_def"] = 1.1;
        this->nature_modifier["sp_atk"] = 0.9;
    }
    else if(value == "Sassy"){
        this->nature_modifier["sp_def"] = 1.1;
        this->nature_modifier["speed"] = 0.9;
    }
    // Speed
    else if(value == "Timid"){
        this->nature_modifier["speed"] = 1.1;
        this->nature_modifier["atk"] = 0.9;
    }
    else if(value == "Hasty"){
        this->nature_modifier["speed"] = 1.1;
        this->nature_modifier["def"] = 0.9;
    }
    else if(value == "Jolly"){
        this->nature_modifier["speed"] = 1.1;
        this->nature_modifier["sp_atk"] = 0.9;
    }
    else if(value == "Naive"){
        this->nature_modifier["speed"] = 1.1;
        this->nature_modifier["sp_def"] = 0.9;
    }
}

int Pokemon::get_total_hp(bool include_evs) const{
    return include_evs ? this->hp + this->hp_ev + 75 : this->hp + 75;
}

int Pokemon::get_total_atk(bool include_evs) const{
    return include_evs ? qFloor((this->atk + this->atk_ev + 20) * this->nature_modifier["atk"]) : qFloor((this->atk + 20) * this->nature_modifier["atk"]);
}

int Pokemon::get_total_def(bool include_evs) const{
    return include_evs ? qFloor((this->def + this->def_ev + 20) * this->nature_modifier["def"]) : qFloor((this->def + 20) * this->nature_modifier["def"]);
}

int Pokemon::get_total_sp_atk(bool include_evs) const{
    return include_evs ? qFloor((this->sp_atk + this->sp_atk_ev + 20) * this->nature_modifier["sp_atk"]) : qFloor((this->sp_atk + 20) * this->nature_modifier["sp_atk"]);
}

int Pokemon::get_total_sp_def(bool include_evs) const{
    return include_evs ? qFloor((this->sp_def + this->sp_def_ev + 20) * this->nature_modifier["sp_def"]) : qFloor((this->sp_def + 20) * this->nature_modifier["sp_def"]);
}

int Pokemon::get_total_speed(bool include_evs) const{
    return include_evs ? qFloor((this->speed + this->speed_ev + 20) * this->nature_modifier["speed"]) : qFloor((this->speed + 20) * this->nature_modifier["speed"]);
}