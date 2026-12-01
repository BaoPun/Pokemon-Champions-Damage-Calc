#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "./Nature.h"
#include "./Database.h"
#include "./MainWindow.h"
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QEventLoop>
#include <QVector>
#include <QStringList>
#include <QRandomGenerator>

class Processor : public QObject{
    Q_OBJECT
private:
    // Members
    Database* database;
    MainWindow* main_window;
    QMap<QString, Move> moves;
    QMap<QString, Pokemon> pokemon;

    // Process api data
    void process_api_data(QString url, int);


    // Since we are fetching from PokeAPI, time for some network
    QNetworkAccessManager* network_access_manager;
    QNetworkReply* network_reply;
    QByteArray data_buffer;



    // Damage calculation
    double move_effectiveness_against_target(const Move&, const Pokemon&);
    double get_type_effectiveness(const TypeNamespace::Type&, const TypeNamespace::Type&);

private slots:
    void read_data_to_buffer();
    void retrieve_data(int);
    void send_attacker_data(QString);
    void send_defender_data(QString);
    void send_move_data(QString);
    void compute_damage_calculation(Pokemon, Pokemon, Move, const QVector<int>&, const QVector<int>&);

public:
    Processor();
    ~Processor();


    // Execute the main window right away
    void execute();
};

#endif // PROCESSOR_H
