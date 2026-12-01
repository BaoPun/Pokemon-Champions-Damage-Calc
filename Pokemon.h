#ifndef POKEMON_H
#define POKEMON_H

#include "./Nature.h"
#include "./Type.h"
#include <QString>
#include <QMetaEnum>

class Pokemon
{
private:
    int id;
    QString name;
    TypeNamespace::Type type_1;
    TypeNamespace::Type type_2;
    int hp, atk, def, sp_atk, sp_def, speed;

    // Other parameters not from API that are adjustable
    // All of these will be set to 0 by default
    int atk_stage, def_stage, sp_atk_stage, sp_def_stage, speed_stage;  // -6 to 6
    int hp_ev, atk_ev, def_ev, sp_atk_ev, sp_def_ev, speed_ev;          // 0 to 32; total must add up to 66

    // Nature of the pokemon, as well as the applicable stat modifier
    // TODO: move from MainWindow to here
    NatureNamespace::Nature nature;
    QMap<QString, double> nature_modifier;

public:
    Pokemon(int = -1, QString = "", QString = "", QString = "", int = -1, int = -1, int = -1, int = -1, int = -1, int = -1);
    Pokemon(const Pokemon&);
    Pokemon& operator=(const Pokemon&);

    int get_id() const;
    QString get_name() const;
    QString get_type_1() const;
    QString get_type_2() const;
    int get_hp() const;
    int get_atk() const;
    int get_def() const;
    int get_sp_atk() const;
    int get_sp_def() const;
    int get_speed() const;

    // set the evs
    void set_hp_evs(int);
    void set_atk_evs(int);
    void set_def_evs(int);
    void set_sp_atk_evs(int);
    void set_sp_def_evs(int);
    void set_speed_evs(int);

    // set the nature
    void set_nature(NatureNamespace::Nature);

    // Compute the actual stats after factoring in the evs
    int get_total_hp(bool = true) const;
    int get_total_atk(bool = true) const;
    int get_total_def(bool = true) const;
    int get_total_sp_atk(bool = true) const;
    int get_total_sp_def(bool = true) const;
    int get_total_speed(bool = true) const;
};

#endif // POKEMON_H
