#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "./Move.h"
#include "./Pokemon.h"
#include <QCompleter>
#include <QStringListModel>
#include <QKeyEvent>
#include <QMainWindow>
#include <QtMath>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;

    // Get the current attacking/defending pokemon
    // and get the current move
    Pokemon attacking_pokemon;
    Pokemon defending_pokemon;
    Move attacking_move;

    // Get the nature modifiers
    QMap<QString, double> nature_modifier_attacker;
    void reset_nature_modifiers_attacker();
    void determine_nature_multipliers_attacker();

    QMap<QString, double> nature_modifier_defender;
    void reset_nature_modifiers_defender();
    void determine_nature_multipliers_defender();

    // Function to determine total number of allocated points
    // and to determine if we need to adjust maximum cap
    void adjust_slider_capacity_attacker(int);
    void adjust_slider_capacity_defender(int);

    // Event filter
    bool eventFilter(QObject*, QEvent*) override;

signals:
    void signal_attacker(QString);
    void signal_defender(QString);
    void signal_move(QString);
    void signal_damage_calculation(Pokemon, Pokemon, Move, const QVector<int>&, const QVector<int>&);

private slots:
    void send_attacker_to_processor();
    void send_defender_to_processor();

    void send_move_to_processor();

    void update_attacker_stat_display();
    void update_defender_stat_display();

    void update_attacker_hp();
    void update_attacker_atk();
    void update_attacker_def();
    void update_attacker_sp_atk();
    void update_attacker_sp_def();
    void update_attacker_speed();

    void update_defender_hp();
    void update_defender_atk();
    void update_defender_def();
    void update_defender_sp_atk();
    void update_defender_sp_def();
    void update_defender_speed();

    void send_damage_calculation_to_processor();

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;


    void show_window(QStringListModel*, QStringListModel*, QStringListModel*);


    // Functions invoked by processor once this window sends a signal
    void update_attacker_stats(Pokemon);
    void update_defender_stats(Pokemon);
    void update_move(Move);
    void display_damage_calculation(const QVector<double>&, const QVector<double>&);

};
#endif // MAINWINDOW_H
