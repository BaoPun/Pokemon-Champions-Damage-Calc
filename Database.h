#ifndef DATABASE_H
#define DATABASE_H

#include "./Move.h"
#include "./Pokemon.h"

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QFile>
#include <QSqlError>
#include <QVariantList>
#include <QMap>

class Database{
private:
    QSqlDatabase database;

    // Database creation
    void create_move_table();
    void create_ability_table();


    void create_pokemon_table();

    // Select queries


public:
    Database(const QString&);
    ~Database();

    // DQLs

    // Insertion
    void insert_into_move_table(const QMap<QString, Move>&);
    void insert_into_pokemon_table(const QMap<QString, Pokemon>&);

    // Update

    // Delete

    // Select
    void select_all_moves_from_table(QMap<QString, Move>&);
    void select_all_pokemon_from_table(QMap<QString, Pokemon>&);


    // Extra
    int get_num_moves_from_table();
    int get_num_pokemon_from_table();
};

#endif // DATABASE_H
