#include "Database.h"

Database::Database(const QString& file) {
    // Ensure specific db file exists.  Otherwise, make a new one
    if(!QFile::exists(file)){
        qDebug() << "Error," << file << "does not exist.  Creating" << file << "...";
        QFile new_file(file);
        bool success = new_file.open(QIODevice::ReadWrite | QIODevice::Text);
        if(!success){
            qDebug() << "why did opening a new file not work...";
            exit(1);
        }
        new_file.close();
    }

    // Set up database connection using file
    this->database = QSqlDatabase::addDatabase("QSQLITE");
    this->database.setDatabaseName(file);

    // Open database
    if(!this->database.open()){
        qDebug() << "Connection to SQLite database failed...";
    }
    else{
        qDebug() << "Connection to SQLite database succeeded!";
    }

    // TODO: create tables!
    this->create_move_table();
    this->create_pokemon_table();
}

Database::~Database(){
    // Close database connection
    if(this->database.open()){
        this->database.close();
        if(!this->database.isOpen()){
            qDebug() << "Database connection closed successfully";
        }
    }
}

// Table creation
void Database::create_move_table(){
    // For now, drop the table before running
    // QSqlQuery drop;
    // if(!drop.exec("drop table if exists Move")){
    //     qDebug() << "Failed to drop Move table, as it does not exist.";
    // }

    // Set up query
    QSqlQuery table_query;
    QString query = "create table if not exists Move("
                    "id integer primary key, "
                    "name varchar(100) not null, "
                    "damage_class varchar(20) not null, "
                    "description varchar(500) not null, "
                    "type varchar(100) not null, "
                    "power integer not null"
                    ");";

    // Execute the query
    if(!table_query.exec(query)){
        qDebug() << "Error with creating the \"Move\" table:" << table_query.lastError().text();
    }
    else{
        qDebug() << "\"Move\" table was created successfully.";
    }
}

void Database::create_ability_table(){
    // Set up query
    QSqlQuery table_query;
    QString query = "create table if not exists"

        ;

    // Execute the query
    if(!table_query.exec(query)){
        qDebug() << "Error with creating the \"Ability\" table:" << table_query.lastError().text();
    }
    else{
        qDebug() << "\"Ability\" table was created successfully.";
    }
}

void Database::create_pokemon_table(){
    // For now, drop the table before running
    // QSqlQuery drop;
    // if(!drop.exec("drop table if exists Pokemon")){
    //     qDebug() << "Failed to drop Pokemon table, as it does not exist.";
    // }
    // Set up query
    QSqlQuery table_query;
    QString query = "create table if not exists Pokemon("
                    "id integer primary key, "
                    "name varchar(100) not null, "
                    "type_1 varchar(100) not null, "
                    "type_2 varchar(100), "
                    "hp integer not null, "
                    "atk integer not null, "
                    "def integer not null, "
                    "sp_atk integer not null, "
                    "sp_def integer not null, "
                    "speed integer not null);"
    ;

    // Execute the query
    if(!table_query.exec(query)){
        qDebug() << "Error with creating the \"Pokemon\" table:" << table_query.lastError().text();
    }
    else{
        qDebug() << "\"Pokemon\" table was created successfully.";
    }
}

// Insertion queries
void Database::insert_into_move_table(const QMap<QString, Move>& moves){
    // Inserting into the move table with a bunch of moves
    // = use a QVariantList to batch run the query
    QVariantList ids, names, damage_classes, descriptions, types, powers;
    QSqlQuery insert_move_query;
    insert_move_query.prepare(
        "insert into Move (id, name, damage_class, description, type, power)"
        "values ("
        ":id, :name, :damage_class, :description, :type, :power);"
    );

    // Iterate through each move in the moves list, and output each move
    // onto the variant list
    for(auto [name, move] : moves.asKeyValueRange()){
        ids << move.get_id();
        names << move.get_name();
        damage_classes << move.get_damage_class();
        descriptions << move.get_description();
        types << move.get_type();
        powers << move.get_power();
    }

    // Bind the variant lists to the query
    insert_move_query.addBindValue(ids);
    insert_move_query.addBindValue(names);
    insert_move_query.addBindValue(damage_classes);
    insert_move_query.addBindValue(descriptions);
    insert_move_query.addBindValue(types);
    insert_move_query.addBindValue(powers);

    // Run the query
    if(!insert_move_query.execBatch()){
        qDebug() << "Encountered an error while inserting into the Move table:" << insert_move_query.lastError().text();
    }
}

void Database::insert_into_pokemon_table(const QMap<QString, Pokemon>& pokemon){
    // Inserting into the move table with a bunch of moves
    // = use a QVariantList to batch run the query
    QVariantList ids, names, type_1s, type_2s, hps, atks, defs, sp_atks, sp_defs, speeds;
    QSqlQuery insert_pokemon_query;
    insert_pokemon_query.prepare(
        "insert into Pokemon (id, name, type_1, type_2, hp, atk, def, sp_atk, sp_def, speed)"
        "values ("
        ":id, :name, :type_1, :type_2, :hp, :atk, :def, :sp_atk, :sp_def, :speed);"
    );

    // Iterate the entire list of pokemon, and output each pokemon onto the variant list
    for(auto [name, poke] : pokemon.asKeyValueRange()){
        ids << poke.get_id();
        names << poke.get_name();
        type_1s << poke.get_type_1();
        type_2s << (poke.get_type_2() == "none" ? "" : poke.get_type_2());
        hps << poke.get_hp();
        atks << poke.get_atk();
        defs << poke.get_def();
        sp_atks << poke.get_sp_atk();
        sp_defs << poke.get_sp_def();
        speeds << poke.get_speed();
    }

    // Bind the variant lists to the query
    insert_pokemon_query.addBindValue(ids);
    insert_pokemon_query.addBindValue(names);
    insert_pokemon_query.addBindValue(type_1s);
    insert_pokemon_query.addBindValue(type_2s);
    insert_pokemon_query.addBindValue(hps);
    insert_pokemon_query.addBindValue(atks);
    insert_pokemon_query.addBindValue(defs);
    insert_pokemon_query.addBindValue(sp_atks);
    insert_pokemon_query.addBindValue(sp_defs);
    insert_pokemon_query.addBindValue(speeds);

    // Run the batched query
    if(!insert_pokemon_query.execBatch()){
        qDebug() << "Encountered an error while inserting into the Pokemon table:" << insert_pokemon_query.lastError().text();
    }
}


// Select queries
void Database::select_all_moves_from_table(QMap<QString, Move>& moves){
    QSqlQuery select_move_query;
    select_move_query.prepare("select * from Move");
    if(select_move_query.exec()){
        while(select_move_query.next()){
            moves.insert(select_move_query.value(1).toString(),
                Move(
                    select_move_query.value(0).toInt(),
                    select_move_query.value(1).toString(),
                    select_move_query.value(2).toString(),
                    select_move_query.value(3).toString(),
                    select_move_query.value(4).toString(),
                    select_move_query.value(5).toInt()
                )
            );
        }
    }
}

void Database::select_all_pokemon_from_table(QMap<QString, Pokemon>& pokemon){
    QSqlQuery select_pokemon_query;
    select_pokemon_query.prepare("select * from Pokemon");
    if(select_pokemon_query.exec()){
        while(select_pokemon_query.next()){
            pokemon.insert(select_pokemon_query.value(1).toString(),
                Pokemon(
                    select_pokemon_query.value(0).toInt(),
                    select_pokemon_query.value(1).toString(),
                    select_pokemon_query.value(2).toString(),
                    select_pokemon_query.value(3).toString(),
                    select_pokemon_query.value(4).toInt(),
                    select_pokemon_query.value(5).toInt(),
                    select_pokemon_query.value(6).toInt(),
                    select_pokemon_query.value(7).toInt(),
                    select_pokemon_query.value(8).toInt(),
                    select_pokemon_query.value(9).toInt()
                )
            );
        }
        qDebug() << "Total number of pokemon added:" << pokemon.size();
    }
}



// Extraneous
int Database::get_num_moves_from_table(){
    QSqlQuery query;
    if(query.exec("select count(*) from Move")){
        if(query.next()){
            return query.value(0).toInt();
        }
    }
    return -1;  // an error = return -1
}

int Database::get_num_pokemon_from_table(){
    QSqlQuery query;
    if(query.exec("select count(*) from Pokemon")){
        if(query.next()){
            return query.value(0).toInt();
        }
    }
    return -1;
}