#include "MainWindow.h"
#include "./ui_MainWindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow){
    this->ui->setupUi(this);
    this->ui->centralwidget->setFocus();
    this->setMaximumSize(this->width(), this->height());
    this->setMinimumSize(this->width(), this->height());
    this->ui->move_selector->setEditable(true);
    this->ui->attack_pokemon_selector->setEditable(true);
    this->ui->defend_pokemon_selector->setEditable(true);
    this->ui->move_selector->setEditable(true);
    this->ui->nature_attacker_selector->setEditable(true);
    this->ui->nature_defender_selector->setEditable(true);

    // Preset all nature modifiers to a 1.0x.
    this->reset_nature_modifiers_attacker();
    this->reset_nature_modifiers_defender();

    // Install event filters
    this->ui->centralwidget->installEventFilter(this);
    this->ui->attack_pokemon_selector->installEventFilter(this);
    this->ui->defend_pokemon_selector->installEventFilter(this);
    this->ui->nature_attacker_selector->installEventFilter(this);
    this->ui->nature_defender_selector->installEventFilter(this);
    this->ui->move_selector->installEventFilter(this);
}

MainWindow::~MainWindow(){
    delete this->ui;
}

void MainWindow::reset_nature_modifiers_attacker(){
    // Preset all nature modifiers (for attacker) to 1.0x.
    this->nature_modifier_attacker["atk"] = 1.0;
    this->nature_modifier_attacker["def"] = 1.0;
    this->nature_modifier_attacker["sp_atk"] = 1.0;
    this->nature_modifier_attacker["sp_def"] = 1.0;
    this->nature_modifier_attacker["speed"] = 1.0;
}

void MainWindow::reset_nature_modifiers_defender(){
    // Preset all nature modifiers (for defender) to 1.0x.
    this->nature_modifier_defender["atk"] = 1.0;
    this->nature_modifier_defender["def"] = 1.0;
    this->nature_modifier_defender["sp_atk"] = 1.0;
    this->nature_modifier_defender["sp_def"] = 1.0;
    this->nature_modifier_defender["speed"] = 1.0;
}

void MainWindow::show_window(QStringListModel* move_model, QStringListModel* pokemon_model, QStringListModel* nature_model){
    QCompleter* move_completer = new QCompleter(move_model, this);
    move_completer->setCaseSensitivity(Qt::CaseInsensitive);
    move_completer->setFilterMode(Qt::MatchContains);
    move_completer->setCompletionMode(QCompleter::PopupCompletion);
    this->ui->move_selector->setCompleter(move_completer);

    QCompleter* pokemon_completer_1 = new QCompleter(pokemon_model, this);
    pokemon_completer_1->setCaseSensitivity(Qt::CaseInsensitive);
    pokemon_completer_1->setFilterMode(Qt::MatchContains);
    pokemon_completer_1->setCompletionMode(QCompleter::PopupCompletion);
    this->ui->attack_pokemon_selector->setCompleter(pokemon_completer_1);

    QCompleter* pokemon_completer_2 = new QCompleter(pokemon_model, this);
    pokemon_completer_2->setCaseSensitivity(Qt::CaseInsensitive);
    pokemon_completer_2->setFilterMode(Qt::MatchContains);
    pokemon_completer_2->setCompletionMode(QCompleter::PopupCompletion);
    this->ui->defend_pokemon_selector->setCompleter(pokemon_completer_2);

    QCompleter* nature_completer_1 = new QCompleter(nature_model, this);
    nature_completer_1->setCaseSensitivity(Qt::CaseInsensitive);
    nature_completer_1->setFilterMode(Qt::MatchContains);
    nature_completer_1->setCompletionMode(QCompleter::PopupCompletion);
    this->ui->nature_attacker_selector->setCompleter(nature_completer_1);

    QCompleter* nature_completer_2 = new QCompleter(nature_model, this);
    nature_completer_2->setCaseSensitivity(Qt::CaseInsensitive);
    nature_completer_2->setFilterMode(Qt::MatchContains);
    nature_completer_2->setCompletionMode(QCompleter::PopupCompletion);
    this->ui->nature_defender_selector->setCompleter(nature_completer_2);

    // Connections on pokemon completers
    // Autopopulate base stats
    this->connect(this->ui->attack_pokemon_selector->completer(), SIGNAL(activated(QString)), this, SLOT(send_attacker_to_processor()), Qt::UniqueConnection);
    this->connect(this->ui->defend_pokemon_selector->completer(), SIGNAL(activated(QString)), this, SLOT(send_defender_to_processor()), Qt::UniqueConnection);

    // Update the chosen attacking move
    this->connect(this->ui->move_selector->completer(), SIGNAL(activated(QString)), this, SLOT(send_move_to_processor()), Qt::UniqueConnection);

    // Connections on natures
    this->connect(this->ui->nature_attacker_selector->completer(), SIGNAL(activated(QString)), this, SLOT(update_attacker_stat_display()), Qt::UniqueConnection);
    this->connect(this->ui->nature_defender_selector->completer(), SIGNAL(activated(QString)), this, SLOT(update_defender_stat_display()), Qt::UniqueConnection);

    // Connections on sliders
    // Slider changes on the attacking pokemon
    this->connect(this->ui->hp_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_hp()), Qt::UniqueConnection);
    this->connect(this->ui->atk_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_atk()), Qt::UniqueConnection);
    this->connect(this->ui->def_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_def()), Qt::UniqueConnection);
    this->connect(this->ui->sp_atk_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_sp_atk()), Qt::UniqueConnection);
    this->connect(this->ui->sp_def_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_sp_def()), Qt::UniqueConnection);
    this->connect(this->ui->speed_slider_attacker, SIGNAL(valueChanged(int)), this, SLOT(update_attacker_speed()), Qt::UniqueConnection);

    // Slider changes on defending pokemon
    this->connect(this->ui->hp_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_hp()), Qt::UniqueConnection);
    this->connect(this->ui->atk_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_atk()), Qt::UniqueConnection);
    this->connect(this->ui->def_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_def()), Qt::UniqueConnection);
    this->connect(this->ui->sp_atk_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_sp_atk()), Qt::UniqueConnection);
    this->connect(this->ui->sp_def_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_sp_def()), Qt::UniqueConnection);
    this->connect(this->ui->speed_slider_defender, SIGNAL(valueChanged(int)), this, SLOT(update_defender_speed()), Qt::UniqueConnection);

    // Slider changes on button
    this->connect(this->ui->damage_button, SIGNAL(clicked()), this, SLOT(send_damage_calculation_to_processor()), Qt::UniqueConnection);

    this->show();
}

void MainWindow::send_attacker_to_processor(){
    QString value = this->ui->attack_pokemon_selector->currentText();
    qDebug() << value;
    Q_EMIT signal_attacker(value);
}

void MainWindow::send_defender_to_processor(){
    QString value = this->ui->defend_pokemon_selector->currentText();
    qDebug() << value;
    Q_EMIT signal_defender(value);
}

void MainWindow::send_move_to_processor(){
    QString value = this->ui->move_selector->currentText();
    Q_EMIT signal_move(value);
}

void MainWindow::send_damage_calculation_to_processor(){
    // Emit a signal if all fields are filled out.
    if(this->attacking_pokemon.get_id() != -1 && this->defending_pokemon.get_id() != -1 && this->attacking_move.get_id() != -1){
        qDebug() << "Button clicked.  Moving to processor so that it can compute damage.";

        // TODO: also pass in the stat modifiers as vectors
        QVector<int> attacking_stat_changes, defending_stat_changes;
        attacking_stat_changes.resize(5);
        defending_stat_changes.resize(5);

        attacking_stat_changes[0] = this->ui->atk_attacking_stage->value();
        attacking_stat_changes[1] = this->ui->def_attacking_stage->value();
        attacking_stat_changes[2] = this->ui->sp_atk_attacking_stage->value();
        attacking_stat_changes[3] = this->ui->sp_def_attacking_stage->value();
        attacking_stat_changes[4] = this->ui->speed_attacking_stage->value();
        defending_stat_changes[0] = this->ui->atk_defending_stage->value();
        defending_stat_changes[1] = this->ui->def_defending_stage->value();
        defending_stat_changes[2] = this->ui->sp_atk_defending_stage->value();
        defending_stat_changes[3] = this->ui->sp_def_defending_stage->value();
        defending_stat_changes[4] = this->ui->speed_defending_stage->value();

        Q_EMIT signal_damage_calculation(this->attacking_pokemon, this->defending_pokemon, this->attacking_move, attacking_stat_changes, defending_stat_changes);
    }
    else{
        qDebug() << "Error, at least one field is not filled out.";
    }
}

void MainWindow::determine_nature_multipliers_attacker(){
    // First, reset all nature values back to 1.0
    this->reset_nature_modifiers_attacker();

    QString value = this->ui->nature_attacker_selector->currentText();
    this->attacking_pokemon.set_nature(static_cast<NatureNamespace::Nature>(QMetaEnum::fromType<NatureNamespace::Nature>().keyToValue(value.toUtf8().constData())));
}

void MainWindow::determine_nature_multipliers_defender(){
    // First, reset all nature values back to 1.0
    this->reset_nature_modifiers_defender();

    QString value = this->ui->nature_defender_selector->currentText();
    this->defending_pokemon.set_nature(static_cast<NatureNamespace::Nature>(QMetaEnum::fromType<NatureNamespace::Nature>().keyToValue(value.toUtf8().constData())));
}

void MainWindow::update_attacker_stats(Pokemon pokemon){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // HP: base + stat_points + 75
    // Other stats: floor((base + stat_points + 20) * alignment)
    qDebug() << "WTF";

    // First, update the current pokemon
    this->attacking_pokemon = pokemon;

    // Reset sliders
    this->ui->hp_slider_attacker->setValue(0);
    this->ui->atk_slider_attacker->setValue(0);
    this->ui->def_slider_attacker->setValue(0);
    this->ui->sp_atk_slider_attacker->setValue(0);
    this->ui->sp_def_slider_attacker->setValue(0);
    this->ui->speed_slider_attacker->setValue(0);

    // Update hp, atk, def, sp atk, sp def, speed stats
    this->update_attacker_stat_display();
}

void MainWindow::update_defender_stats(Pokemon pokemon){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // HP: base + stat_points + 75
    // Other stats: floor((base + stat_points + 20) * alignment)

    // First, update the current pokemon
    this->defending_pokemon = pokemon;

    // Reset sliders
    this->ui->hp_slider_defender->setValue(0);
    this->ui->atk_slider_defender->setValue(0);
    this->ui->def_slider_defender->setValue(0);
    this->ui->sp_atk_slider_defender->setValue(0);
    this->ui->sp_def_slider_defender->setValue(0);
    this->ui->speed_slider_defender->setValue(0);

    // Update hp, atk, def, sp atk, sp def, speed stats
    this->update_defender_stat_display();
}

void MainWindow::update_move(Move move){
    // Update the main attacking move
    this->attacking_move = move;
}

void MainWindow::display_damage_calculation(const QVector<double>& damage_percentages, const QVector<double>& crit_damage_percentages){
    // Compute how many 1 hit kos it will take
    int num_ohkos = 0;
    int num_thkos = 0;

    for(qsizetype i = 0; i < damage_percentages.size(); i++){
        // Check if percentages are above 1.  If so, that's an ohko
        // otherwise, check if percentages are above 2.  If so, that's a thko
        if(damage_percentages[i] >= 1.)
            num_ohkos++;
        else if(damage_percentages[i] >= 0.5)
            num_thkos++;
    }

    this->ui->damage_calculation_display->setText(
        this->attacking_pokemon.get_name() + " attacks " + this->defending_pokemon.get_name() + " with " + this->attacking_move.get_name() + ".\n\n"
      + "Damage thresholds: [" + QString::number(damage_percentages[0] * 100., 'f', 2) + "% - " + QString::number(damage_percentages[15] * 100., 'f', 2) + "%]\n"
      + "Crit threshholds: [" + QString::number(crit_damage_percentages[0] * 100., 'f', 2) + "% - " + QString::number(crit_damage_percentages[15] * 100., 'f', 2) + "%]\n"
      + QString::number(num_ohkos * 1.0 / 16. * 100., 'f', 2) + "% chance to one hit ko.\n"
      + QString::number(num_thkos * 1.0 / 16. * 100., 'f', 2) + "% chance to two hit ko."
    );
}

void MainWindow::update_attacker_stat_display(){
    this->determine_nature_multipliers_attacker();
    this->update_attacker_hp();
    this->update_attacker_atk();
    this->update_attacker_def();
    this->update_attacker_sp_atk();
    this->update_attacker_sp_def();
    this->update_attacker_speed();
}

void MainWindow::update_defender_stat_display(){
    this->determine_nature_multipliers_defender();
    this->update_defender_hp();
    this->update_defender_atk();
    this->update_defender_def();
    this->update_defender_sp_atk();
    this->update_defender_sp_def();
    this->update_defender_speed();
}

// Slider 1-6 for hp, atk, def, sp atk, sp def, speed
void MainWindow::adjust_slider_capacity_attacker(int slider){
    // First, get the total sum of allocated points
    int total_points = this->ui->hp_slider_attacker->value()
                        + this->ui->atk_slider_attacker->value()
                        + this->ui->def_slider_attacker->value()
                       + this->ui->sp_atk_slider_attacker->value()
                       + this->ui->sp_def_slider_attacker->value()
                       + this->ui->speed_slider_attacker->value()
        ;

    // Then, for each slider, lock it out if we reach the capacity
    if(total_points > 66){
        if(slider == 1){
            this->ui->hp_slider_attacker->setValue(this->ui->hp_slider_attacker->value() - 1);
        }
        else if(slider == 2){
            this->ui->atk_slider_attacker->setValue(this->ui->atk_slider_attacker->value() - 1);
        }
        else if(slider == 3){
            this->ui->def_slider_attacker->setValue(this->ui->def_slider_attacker->value() - 1);
        }
        else if(slider == 4){
            this->ui->sp_atk_slider_attacker->setValue(this->ui->sp_atk_slider_attacker->value() - 1);
        }
        else if(slider == 5){
            this->ui->sp_def_slider_attacker->setValue(this->ui->sp_def_slider_attacker->value() - 1);
        }
        else if(slider == 6){
            this->ui->speed_slider_attacker->setValue(this->ui->speed_slider_attacker->value() - 1);
        }
    }
}

void MainWindow::adjust_slider_capacity_defender(int slider){
    // First, get the total sum of allocated points
    int total_points = this->ui->hp_slider_defender->value()
                       + this->ui->atk_slider_defender->value()
                       + this->ui->def_slider_defender->value()
                       + this->ui->sp_atk_slider_defender->value()
                       + this->ui->sp_def_slider_defender->value()
                       + this->ui->speed_slider_defender->value()
        ;

    // Then, for each slider, lock it out if we reach the capacity
    if(total_points > 66){
        if(slider == 1){
            this->ui->hp_slider_defender->setValue(this->ui->hp_slider_defender->value() - 1);
        }
        else if(slider == 2){
            this->ui->atk_slider_defender->setValue(this->ui->atk_slider_defender->value() - 1);
        }
        else if(slider == 3){
            this->ui->def_slider_defender->setValue(this->ui->def_slider_defender->value() - 1);
        }
        else if(slider == 4){
            this->ui->sp_atk_slider_defender->setValue(this->ui->sp_atk_slider_defender->value() - 1);
        }
        else if(slider == 5){
            this->ui->sp_def_slider_defender->setValue(this->ui->sp_def_slider_defender->value() - 1);
        }
        else if(slider == 6){
            this->ui->speed_slider_defender->setValue(this->ui->speed_slider_defender->value() - 1);
        }
    }
}

void MainWindow::update_attacker_hp(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // HP: base + stat_points + 75
    QString base_hp = QString::number(this->attacking_pokemon.get_hp() + 75);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(1);
    this->attacking_pokemon.set_hp_evs(this->ui->hp_slider_attacker->value());

    QString total_hp = QString::number(this->attacking_pokemon.get_total_hp());
    this->ui->hp_attacker->setText(base_hp + " + " + QString::number(this->ui->hp_slider_attacker->value()) + " = " + total_hp);

    //       on all stat updates via the slider
    //       the total # of stat points across all 6 stats is 66.
    //       if the remaining points > max points on slider,
    //       then update max range of slider to be the remaining points
}

void MainWindow::update_defender_hp(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // HP: base + stat_points + 75
    QString base_hp = QString::number(this->defending_pokemon.get_hp() + 75);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(1);
    this->defending_pokemon.set_hp_evs(this->ui->hp_slider_defender->value());

    QString total_hp = QString::number(this->defending_pokemon.get_total_hp());
    this->ui->hp_defender->setText(base_hp + " + " + QString::number(this->ui->hp_slider_defender->value()) + " = " + total_hp);
}

void MainWindow::update_attacker_atk(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // ATK: floor[(base + stat_points + 20) * atk_alignment]
    // alignment: 0.9 if hindering, 1.1 if beneficial, 1.0 otherwise
    int base_atk = this->attacking_pokemon.get_total_atk(false);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(2);
    this->attacking_pokemon.set_atk_evs(this->ui->atk_slider_attacker->value());

    QString total_atk = QString::number(this->attacking_pokemon.get_total_atk());
    this->ui->atk_attacker->setText(QString::number(base_atk) + " + " + QString::number(this->ui->atk_slider_attacker->value()) + " = " + total_atk);
}

void MainWindow::update_defender_atk(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // ATK: floor[(base + stat_points + 20) * atk_alignment]
    // alignment: 0.9 if hindering, 1.1 if beneficial, 1.0 otherwise
    int base_atk = this->defending_pokemon.get_total_atk(false);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(2);
    this->defending_pokemon.set_atk_evs(this->ui->atk_slider_defender->value());

    QString total_atk = QString::number(this->defending_pokemon.get_total_atk());
    this->ui->atk_defender->setText(QString::number(base_atk) + " + " + QString::number(this->ui->atk_slider_defender->value()) + " = " + total_atk);
}

void MainWindow::update_attacker_def(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // DEF: floor[(base + stat_points + 20) * atk_alignment]
    int base_def = this->attacking_pokemon.get_total_def(false);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(3);
    this->attacking_pokemon.set_def_evs(this->ui->def_slider_attacker->value());

    QString total_def = QString::number(this->attacking_pokemon.get_total_def());
    this->ui->def_attacker->setText(QString::number(base_def) + " + " + QString::number(this->ui->def_slider_attacker->value()) + " = " + total_def);
}

void MainWindow::update_defender_def(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // DEF: floor[(base + stat_points + 20) * atk_alignment]
    int base_def = this->defending_pokemon.get_total_def(false);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(3);
    this->defending_pokemon.set_def_evs(this->ui->def_slider_defender->value());

    QString total_def = QString::number(this->defending_pokemon.get_total_def());
    this->ui->def_defender->setText(QString::number(base_def) + " + " + QString::number(this->ui->def_slider_defender->value()) + " = " + total_def);
}

void MainWindow::update_attacker_sp_atk(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SP ATK: floor[(base + stat_points + 20) * atk_alignment]
    int base_sp_atk = this->attacking_pokemon.get_total_sp_atk(false);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(4);
    this->attacking_pokemon.set_sp_atk_evs(this->ui->sp_atk_slider_attacker->value());

    QString total_sp_atk = QString::number(this->attacking_pokemon.get_total_sp_atk());
    this->ui->sp_atk_attacker->setText(QString::number(base_sp_atk) + " + " + QString::number(this->ui->sp_atk_slider_attacker->value()) + " = " + total_sp_atk);
}

void MainWindow::update_defender_sp_atk(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SP ATK: floor[(base + stat_points + 20) * atk_alignment]
    int base_sp_atk = this->defending_pokemon.get_total_sp_atk(false);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(4);
    this->defending_pokemon.set_sp_atk_evs(this->ui->sp_atk_slider_defender->value());

    QString total_sp_atk = QString::number(this->defending_pokemon.get_total_sp_atk());
    this->ui->sp_atk_defender->setText(QString::number(base_sp_atk) + " + " + QString::number(this->ui->sp_atk_slider_defender->value()) + " = " + total_sp_atk);
}

void MainWindow::update_attacker_sp_def(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SP DEF: floor[(base + stat_points + 20) * atk_alignment]
    int base_sp_def = this->attacking_pokemon.get_total_sp_def(false);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(5);
    this->attacking_pokemon.set_sp_def_evs(this->ui->sp_def_slider_attacker->value());

    QString total_sp_def = QString::number(this->attacking_pokemon.get_total_sp_def());
    this->ui->sp_def_attacker->setText(QString::number(base_sp_def) + " + " + QString::number(this->ui->sp_def_slider_attacker->value()) + " = " + total_sp_def);
}

void MainWindow::update_defender_sp_def(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SP DEF: floor[(base + stat_points + 20) * atk_alignment]
    int base_sp_def = this->defending_pokemon.get_total_sp_def(false);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(5);
    this->defending_pokemon.set_sp_def_evs(this->ui->sp_def_slider_defender->value());

    QString total_sp_def = QString::number(this->defending_pokemon.get_total_sp_def());
    this->ui->sp_def_defender->setText(QString::number(base_sp_def) + " + " + QString::number(this->ui->sp_def_slider_defender->value()) + " = " + total_sp_def);
}

void MainWindow::update_attacker_speed(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SPEED: floor[(base + stat_points + 20) * atk_alignment]
    int base_speed = this->attacking_pokemon.get_total_speed(false);

    // Update slider if necessary
    this->adjust_slider_capacity_attacker(6);
    this->attacking_pokemon.set_speed_evs(this->ui->speed_slider_attacker->value());

    QString total_speed = QString::number(this->attacking_pokemon.get_total_speed());
    this->ui->speed_attacker->setText(QString::number(base_speed) + " + " + QString::number(this->ui->speed_slider_attacker->value()) + " = " + total_speed);
}

void MainWindow::update_defender_speed(){
    // https://bulbapedia.bulbagarden.net/wiki/Stat
    // SPEED: floor[(base + stat_points + 20) * atk_alignment]
    int base_speed = this->defending_pokemon.get_total_speed(false);

    // Update slider if necessary
    this->adjust_slider_capacity_defender(6);
    this->defending_pokemon.set_speed_evs(this->ui->speed_slider_defender->value());

    QString total_speed = QString::number(this->defending_pokemon.get_total_speed());
    this->ui->speed_defender->setText(QString::number(base_speed) + " + " + QString::number(this->ui->speed_slider_defender->value()) + " = " + total_speed);
}


bool MainWindow::eventFilter(QObject* object, QEvent* event){
    // If we pressed CTRL Q, then quit
    if(event->type() == QEvent::KeyPress){
        QKeyEvent* key_event = static_cast<QKeyEvent*>(event);
        if((object->inherits("QSlider") || object->inherits("QComboBox") || object == this->ui->centralwidget) && key_event->key() == Qt::Key_Q && (key_event->modifiers() & Qt::ControlModifier)){
            this->close();
            return true;
        }
        else if(key_event->key() == Qt::Key_Tab){
            if(object == this->ui->attack_pokemon_selector){
                this->ui->nature_attacker_selector->setFocus();
                return true;
            }
            if(object == this->ui->nature_attacker_selector){
                this->ui->move_selector->setFocus();
                return true;
            }
            if(object == this->ui->move_selector){
                this->ui->defend_pokemon_selector->setFocus();
                return true;
            }
            if(object == this->ui->defend_pokemon_selector){
                this->ui->nature_defender_selector->setFocus();
                return true;
            }
            if(object == this->ui->nature_defender_selector){
                this->ui->attack_pokemon_selector->setFocus();
                return true;
            }
        }

    }

    return false;
}
