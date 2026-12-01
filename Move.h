#ifndef MOVE_H
#define MOVE_H

#include "./Type.h"
#include <QString>
#include <QObject>

class Move : public QObject{
    Q_OBJECT
private:
    //int accuracy;
    //int effect_chance;
    int id;
    QString name;           // from names, most recent english
    QString damage_class;   // physical or special
    QString description;
    TypeNamespace::Type type;
    int power;

    //int pp;
    //int priority;







public:
    Move(int = -1, QString = "", QString = "", QString = "", QString = "", int = -1);
    Move(const Move&);
    Move& operator=(const Move&);

    QString get_damage_class() const;
    QString get_description() const;
    QString get_name() const;
    QString get_type() const;
    int get_power() const;
    int get_id() const;
};

#endif // MOVE_H
