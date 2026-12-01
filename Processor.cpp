#include "Processor.h"

Processor::Processor() {
    // Set up database connection and windows
    this->database = new Database("pokemon_database.db");
    this->main_window = new MainWindow();

    // Set up network connection to https
    this->network_access_manager = new QNetworkAccessManager();
    this->network_reply = nullptr;
    this->data_buffer.clear();
}

Processor::~Processor(){
    if(this->database != nullptr){
        delete this->database;
        this->database = nullptr;
        qDebug() << "Database deleted.";
    }
    if(this->main_window != nullptr){
        this->main_window->close();
        delete this->main_window;
        this->main_window = nullptr;
        qDebug() << "Main window deleted.";
    }
    if(this->network_access_manager != nullptr){
        delete this->network_access_manager;
        this->network_access_manager = nullptr;
        qDebug() << "Network access manager deleted.";
    }
}

void Processor::execute(){
    // TODO: process pokemon and moves

    // Moves first: do this via a loop
    // 919 moves according to bulbapedia: https://bulbapedia.bulbagarden.net/wiki/List_of_moves
    if(this->database->get_num_moves_from_table() == 0){
        qDebug() << "No entries in database.  Inserting into Move table";
        for(qsizetype i = 1; i <= 920; i++){
            QEventLoop event_loop;
            this->process_api_data("https://pokeapi.co/api/v2/move/" + QString::number(i), 2);
            this->connect(this->network_reply, &QNetworkReply::finished, &event_loop, &QEventLoop::quit);
            event_loop.exec();
        }
        // After retrieving all moves, add to the database
        this->database->insert_into_move_table(this->moves);
    }
    else{
        this->database->select_all_moves_from_table(this->moves);
    }

    // Now, do pokemon.
    // Regular pokemon: 1-1025
    // Alternate form:  10001-10326
    if(this->database->get_num_pokemon_from_table() == 0){
        qDebug() << "No entries in database.  Inserting into Pokemon table";
        for(qsizetype i = 1; i <= 1025; i++){
            QEventLoop event_loop;
            this->process_api_data("https://pokeapi.co/api/v2/pokemon/" + QString::number(i), 1);
            this->connect(this->network_reply, &QNetworkReply::finished, &event_loop, &QEventLoop::quit);
            event_loop.exec();
        }
        for(qsizetype i = 10001; i <= 10326; i++){
            QEventLoop event_loop;
            this->process_api_data("https://pokeapi.co/api/v2/pokemon/" + QString::number(i), 1);
            this->connect(this->network_reply, &QNetworkReply::finished, &event_loop, &QEventLoop::quit);
            event_loop.exec();
        }

        // After retrieving all pokemon, add them all to the database
        this->database->insert_into_pokemon_table(this->pokemon);
    }
    else{
        this->database->select_all_pokemon_from_table(this->pokemon);
    }


    // qDebug() << "Total number of moves:" << this->moves.size();
    // qDebug() << "Total number of pokemon:" << this->pokemon.size();

    // Add these moves to the dropdown list
    QStringListModel* moves_list_model = new QStringListModel();
    QStringList moves_list;
    // https://stackoverflow.com/questions/8517853/iterating-over-a-qmap-with-for
    for(auto [name, move] : this->moves.asKeyValueRange()){
        moves_list.append(move.get_name());
    }
    moves_list_model->setStringList(moves_list);

    // Add pokemon to both dropdown lists
    QStringListModel* pokemon_list_model = new QStringListModel();
    QStringList pokemon_list;
    for(auto [name, pokemon] : this->pokemon.asKeyValueRange()){
        pokemon_list.append(pokemon.get_name());
    }
    pokemon_list_model->setStringList(pokemon_list);

    // Add nature to both dropdown lists
    QStringListModel* nature_list_model = new QStringListModel();
    QStringList nature_list;
    for(int i = 0; i < 25; i++){
        NatureNamespace::Nature nature = get_nature_from_string(QMetaEnum::fromType<NatureNamespace::Nature>().valueToKey(i));
        nature_list.append(QMetaEnum::fromType<NatureNamespace::Nature>().valueToKey(static_cast<int>(nature)));
    }
    nature_list_model->setStringList(nature_list);

    this->main_window->show_window(moves_list_model, pokemon_list_model, nature_list_model);

    // After showing the window, set up connections
    this->connect(this->main_window, SIGNAL(signal_attacker(QString)), this, SLOT(send_attacker_data(QString)), Qt::UniqueConnection);
    this->connect(this->main_window, SIGNAL(signal_defender(QString)), this, SLOT(send_defender_data(QString)), Qt::UniqueConnection);
    this->connect(this->main_window, SIGNAL(signal_move(QString)), this, SLOT(send_move_data(QString)), Qt::UniqueConnection);
    this->connect(this->main_window, SIGNAL(signal_damage_calculation(Pokemon,Pokemon,Move,const QVector<int>&, const QVector<int>&)), this, SLOT(compute_damage_calculation(Pokemon,Pokemon,Move,const QVector<int>&,const QVector<int>&)), Qt::UniqueConnection);
}

void Processor::process_api_data(QString url, int index){
    // Set up network request
    QNetworkRequest request{
        QUrl(url)
    };

    // After setting up the request, get the reply from the network
    this->network_reply = this->network_access_manager->get(request);

    // Then, set up a connection to read into data buffer and process the data
    this->connect(this->network_reply, &QNetworkReply::readyRead, this, &Processor::read_data_to_buffer, Qt::UniqueConnection);
    this->connect(this->network_reply, &QNetworkReply::finished, this, [=]{ retrieve_data(index); });
}

void Processor::read_data_to_buffer(){
    this->data_buffer.append(this->network_reply->readAll());
}

void Processor::retrieve_data(int index){
    // First, check to see if there was an error
    if(this->network_reply->error() != QNetworkReply::NoError){
        qDebug() << "There was an error:" << this->network_reply->errorString();
    }

    // Then, check which type of data did we read from?
    // Pokemon = 1, Moves = 2, Abilities = 3
    if(index == 1){
        QJsonObject pokemon_object = QJsonDocument::fromJson(this->data_buffer).object();
        int id = pokemon_object["id"].toInt();
        QString name = pokemon_object["name"].toString();
        QString type_1 = pokemon_object["types"].toArray()[0].toObject()["type"].toObject()["name"].toString();
        QString type_2 = pokemon_object["types"].toArray().size() == 1 ? "none" : pokemon_object["types"].toArray()[1].toObject()["type"].toObject()["name"].toString();
        int hp = pokemon_object["stats"].toArray()[0].toObject()["base_stat"].toInt();
        int atk = pokemon_object["stats"].toArray()[1].toObject()["base_stat"].toInt();
        int def = pokemon_object["stats"].toArray()[2].toObject()["base_stat"].toInt();
        int sp_atk = pokemon_object["stats"].toArray()[3].toObject()["base_stat"].toInt();
        int sp_def = pokemon_object["stats"].toArray()[4].toObject()["base_stat"].toInt();
        int speed = pokemon_object["stats"].toArray()[5].toObject()["base_stat"].toInt();

        // Add the pokemon to the vector
        this->pokemon.insert(name, Pokemon(id, name, type_1, type_2, hp, atk, def, sp_atk, sp_def, speed));
    }
    else if(index == 2){
        qDebug() << "Move was read.";

        QJsonObject move_object = QJsonDocument::fromJson(this->data_buffer).object();
        int id = move_object["id"].toInt();
        QString name = "N/A";
        QJsonArray move_names = move_object["names"].toArray();
        for(qsizetype i = move_names.size() - 1; i >= 0; i--){
            // Check if the language is "en"
            // If so, take the name
            if(move_names[i].toObject()["language"].toObject()["name"].toString() == "en"){
                name = move_names[i].toObject()["name"].toString();
                break;
            }
        }
        QString damage_class = move_object["damage_class"].toObject()["name"].toString();
        QString description = "N/A";
        QJsonArray flavor_texts = move_object["flavor_text_entries"].toArray();
        for(qsizetype i = flavor_texts.size() - 1; i >= 0; i--){
            // Same as before: check for en
            if(flavor_texts[i].toObject()["language"].toObject()["name"].toString() == "en"){
                description = flavor_texts[i].toObject()["flavor_text"].toString();
                break;
            }
        }
        QString type = move_object["type"].toObject()["name"].toString();
        int power = move_object["power"].isNull() ? 0 : move_object["power"].toInt();

        // Send all to move object
        Move move(id, name, damage_class, description, type, power);
        // qDebug() << "ID of move:" << move.get_id();
        // qDebug() << "Name of move:" << move.get_name();
        // qDebug() << "Damage class:" << move.get_damage_class();
        // qDebug() << "Description:" << move.get_description();
        // qDebug() << "Type:" << move.get_type();
        // qDebug() << "Power:" << move.get_power() << Qt::endl;

        // Add move object to vector if the damage class is either physical or special
        if(move.get_damage_class() == "physical" || move.get_damage_class() == "special"){
            this->moves.insert(name, move);//[name] = move;
        }
    }


    // After we are done, clear the data buffer and the network reply
    this->data_buffer.clear();
    this->network_reply->deleteLater();
}

void Processor::send_attacker_data(QString pokemon_data){
    // Guaranteed that the pokemon data exists
    QMap<QString, Pokemon>::iterator found = this->pokemon.find(pokemon_data);
    if(found != this->pokemon.end())
        this->main_window->update_attacker_stats(found.value());
    else
        qDebug() << "Error, something happened on the DB side:" << pokemon_data;
}

void Processor::send_defender_data(QString pokemon_data){
    // Guaranteed that defending pokemon data exists
    this->main_window->update_defender_stats(this->pokemon.find(pokemon_data).value());
}

void Processor::send_move_data(QString move_data){
    // Guaranteed that the move exists
    QMap<QString, Move>::iterator found = this->moves.find(move_data);
    if(found != this->moves.end())
        this->main_window->update_move(found.value());
    else{
        qDebug() << "Error, something happened on the DB side:" << this->database->get_num_moves_from_table();
    }
}

void Processor::compute_damage_calculation(Pokemon attacker, Pokemon defender, Move attacking_move, const QVector<int>& attacker_stat_changes, const QVector<int>& defender_stat_changes){
    // https://bulbapedia.bulbagarden.net/wiki/Damage#Generation_V_onward
    // has multiple parts
    double level_part = 22.0;  // level = 50; (2*50/5)+2 = 20+2 = 22

    // Get attacking and defending stats
    // Adjust stats based on modifiers
    // Stat modifiers: https://bulbapedia.bulbagarden.net/wiki/Stat_modifier
    double attacking_atk = attacking_move.get_damage_class() == "physical" ? attacker.get_total_atk() : attacker.get_total_sp_atk();
    double defending_def = attacking_move.get_damage_class() == "physical" ? defender.get_total_def() : defender.get_total_sp_def();
    if(attacking_move.get_damage_class() == "physical"){
        if(attacker_stat_changes[0] < 0){
            attacking_atk *= 2. / (2 + abs(attacker_stat_changes[0]));
        }
        else{
            attacking_atk *= (2 + attacker_stat_changes[0]) / 2.;
        }

        if(defender_stat_changes[1] < 0){
            defending_def *= 2. / (2 + abs(defender_stat_changes[1]));
        }
        else{
            defending_def *= (2 + defender_stat_changes[1]) / 2.;
        }
    }
    else{
        if(attacker_stat_changes[2] < 0){
            attacking_atk *= 2. / (2 + abs(attacker_stat_changes[2]));
        }
        else{
            attacking_atk *= (2 + attacker_stat_changes[2]) / 2.;
        }

        if(defender_stat_changes[3] < 0){
            defending_def *= 2. / (2 + abs(defender_stat_changes[3]));
        }
        else{
            defending_def *= (2 + defender_stat_changes[3]) / 2.;
        }
    }

    int numerator_part = qFloor(level_part * attacking_move.get_power() * attacking_atk / defending_def);
    int parentheses_part = qFloor(numerator_part / 50.0) + 2;

    // Everything after parentheses part are extra multiplicative factors
    //float random = QRandomGenerator::global()->bounded(85, 101) / 100.0;
    float lowest_bound = 85./100.;
    float highest_bound = 100./100.;

    float effectiveness = this->move_effectiveness_against_target(attacking_move, defender);
    if(effectiveness < 1.)
        qDebug() << attacker.get_name() << "used" << attacking_move.get_name() << ", but it was not very effective against" << defender.get_name();
    else if(effectiveness > 1.)
        qDebug() << attacker.get_name() << "used" << attacking_move.get_name() << ", and it was very effective against" << defender.get_name();
    else if(effectiveness == 0.)
        qDebug() << attacker.get_name() << "used" << attacking_move.get_name() << ", but it had no effect against" << defender.get_name();

    float stab = 1.;
    if(attacking_move.get_type() == attacker.get_type_1() || attacking_move.get_type() == attacker.get_type_2()){
        stab = 1.5;
    }

    //qDebug() << parentheses_part << "x" << random << "x" << stab << "x" << effectiveness;

    int total_lowest_damage = parentheses_part * lowest_bound * stab * effectiveness;
    int total_highest_damage = parentheses_part * highest_bound * stab * effectiveness;
    qDebug().nospace() << "Damage range: [" << total_lowest_damage << ", " << total_highest_damage << "].";

    // Compute damage thresholds
    // TODO: do the same for crit
    QVector<double> damage_percentages;
    QVector<double> crit_damage_percentages;
    for(int i = 85; i <= 100; i++){
        int damage = parentheses_part * i/100. * stab * effectiveness;
        if(damage < 1)
            damage = 1;
        damage_percentages.push_back(damage * 1.0 / defender.get_total_hp());
        int crit_damage = damage * 1.5;
        crit_damage_percentages.push_back(crit_damage * 1.0 / defender.get_total_hp());
    }

    this->main_window->display_damage_calculation(damage_percentages, crit_damage_percentages);
}

/**
 * @brief Returns whether the given move is super effective against the Pokemon in question
 * @param move - the move chosen.  Specifically, we will extract the type.
 * @param pokemon - the pokemon being attacked by the move.
 * @return
 */
double Processor::move_effectiveness_against_target(const Move& move, const Pokemon& pokemon){
    double effectiveness = 1.0;

    TypeNamespace::Type move_type = get_type_from_string(move.get_type());
    TypeNamespace::Type pokemon_type_1 = get_type_from_string(pokemon.get_type_1());
    TypeNamespace::Type pokemon_type_2 = get_type_from_string(pokemon.get_type_2());

    // Use another helper function to compute type effectiveness
    effectiveness *= this->get_type_effectiveness(move_type, pokemon_type_1);
    effectiveness *= this->get_type_effectiveness(move_type, pokemon_type_2);

    return effectiveness;
}

double Processor::get_type_effectiveness(const TypeNamespace::Type& type_1, const TypeNamespace::Type& type_2){
    // Default: if either is None type, return a 1.0 multiplier
    if(type_1 == TypeNamespace::Type::None || type_2 == TypeNamespace::Type::None)
        return 1.;

    // Normal type
    if(type_1 == TypeNamespace::Type::Normal){
        // Super effective
        // Not every effective
        if(type_2 == TypeNamespace::Type::Rock || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Ghost)
            return 0.;
    }
    // Fire type
    if(type_1 == TypeNamespace::Type::Fire){
        // Super effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Ice
            || type_2 == TypeNamespace::Type::Bug || type_2 == TypeNamespace::Type::Steel)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Water
            || type_2 == TypeNamespace::Type::Rock || type_2 == TypeNamespace::Type::Dragon)
            return 0.5;
        // Immune
    }
    // Water type
    if(type_1 == TypeNamespace::Type::Water){
        // Super effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Ground
            || type_2 == TypeNamespace::Type::Rock)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Water || type_2 == TypeNamespace::Type::Grass
            || type_2 == TypeNamespace::Type::Dragon)
            return 0.5;
        // Immune
    }
    // Electric type
    if(type_1 == TypeNamespace::Type::Electric){
        // Super effective
        if(type_2 == TypeNamespace::Type::Water || type_2 == TypeNamespace::Type::Flying)
            return 2.;
        // Not every effective
        if(type_2 == TypeNamespace::Type::Electric || type_2 == TypeNamespace::Type::Grass
            || type_2 == TypeNamespace::Type::Dragon)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Ground)
            return 0.;
    }
    // Grass type
    if(type_1 == TypeNamespace::Type::Grass){
        // Super effective
        if(type_2 == TypeNamespace::Type::Water || type_2 == TypeNamespace::Type::Ground
            || type_2 == TypeNamespace::Type::Rock)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Grass
            || type_2 == TypeNamespace::Type::Poison || type_2 == TypeNamespace::Type::Flying
            || type_2 == TypeNamespace::Type::Bug || type_2 == TypeNamespace::Type::Dragon
            || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
    }
    // Ice type
    if(type_1 == TypeNamespace::Type::Ice){
        // Super effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Ground
            || type_2 == TypeNamespace::Type::Flying || type_2 == TypeNamespace::Type::Dragon)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Water
            || type_2 == TypeNamespace::Type::Ice || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
    }
    // Fighting type
    if(type_1 == TypeNamespace::Type::Fighting){
        // Super effective
        if(type_2 == TypeNamespace::Type::Normal || type_2 == TypeNamespace::Type::Ice
            || type_2 == TypeNamespace::Type::Rock || type_2 == TypeNamespace::Type::Dark
            || type_2 == TypeNamespace::Type::Steel)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Poison || type_2 == TypeNamespace::Type::Flying
            || type_2 == TypeNamespace::Type::Psychic || type_2 == TypeNamespace::Type::Bug
            || type_2 == TypeNamespace::Type::Fairy)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Ghost)
            return 0.;
    }
    // Poison type
    if(type_1 == TypeNamespace::Type::Poison){
        // Super effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Fairy)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Poison || type_2 == TypeNamespace::Type::Ground
            || type_2 == TypeNamespace::Type::Rock || type_2 == TypeNamespace::Type::Ghost)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Steel)
            return 0.;
    }
    // Ground type
    if(type_1 == TypeNamespace::Type::Ground){
        // Super effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Electric
            || type_2 == TypeNamespace::Type::Poison || type_2 == TypeNamespace::Type::Rock
            || type_2 == TypeNamespace::Type::Steel)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Bug)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Flying)
            return 0.;
    }
    // Flying type
    if(type_1 == TypeNamespace::Type::Flying){
        // Super effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Fighting
            || type_2 == TypeNamespace::Type::Bug)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Electric || type_2 == TypeNamespace::Type::Rock
            || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
    }
    // Psychic type
    if(type_1 == TypeNamespace::Type::Psychic){
        // Super effective
        if(type_2 == TypeNamespace::Type::Fighting || type_2 == TypeNamespace::Type::Poison)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Psychic || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Dark)
            return 0.;
    }
    // Bug type
    if(type_1 == TypeNamespace::Type::Bug){
        // Super effective
        if(type_2 == TypeNamespace::Type::Grass || type_2 == TypeNamespace::Type::Psychic
            || type_2 == TypeNamespace::Type::Dark)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Fighting
            || type_2 == TypeNamespace::Type::Poison || type_2 == TypeNamespace::Type::Flying
            || type_2 == TypeNamespace::Type::Ghost || type_2 == TypeNamespace::Type::Steel
            || type_2 == TypeNamespace::Type::Fairy)
            return 0.5;
        // Immune
    }
    // Rock type
    if(type_1 == TypeNamespace::Type::Rock){
        // Super effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Ice
            || type_2 == TypeNamespace::Type::Flying || type_2 == TypeNamespace::Type::Bug)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fighting || type_2 == TypeNamespace::Type::Ground
            || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
    }
    // Ghost type
    if(type_1 == TypeNamespace::Type::Ghost){
        // Super effective
        if(type_2 == TypeNamespace::Type::Psychic || type_2 == TypeNamespace::Type::Ghost)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Dark)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Normal)
            return 0.;
    }
    // Dragon type
    if(type_1 == TypeNamespace::Type::Dragon){
        // Super effective
        if(type_2 == TypeNamespace::Type::Dragon)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
        if(type_2 == TypeNamespace::Type::Fairy)
            return 0.;
    }
    // Steel type
    if(type_1 == TypeNamespace::Type::Steel){
        // Super effective
        if(type_2 == TypeNamespace::Type::Ice || type_2 == TypeNamespace::Type::Rock
            || type_2 == TypeNamespace::Type::Fairy)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Water
            || type_2 == TypeNamespace::Type::Electric || type_2 == TypeNamespace::Type::Steel)
            return 0.5;
        // Immune
    }
    // Fairy type
    if(type_1 == TypeNamespace::Type::Fairy){
        // Super effective
        if(type_2 == TypeNamespace::Type::Fighting || type_2 == TypeNamespace::Type::Dark
            || type_2 == TypeNamespace::Type::Dragon)
            return 2.;
        // Not very effective
        if(type_2 == TypeNamespace::Type::Fire || type_2 == TypeNamespace::Type::Steel
            || type_2 == TypeNamespace::Type::Poison)
            return 0.5;
        // Immune
    }

    return 1.;
}