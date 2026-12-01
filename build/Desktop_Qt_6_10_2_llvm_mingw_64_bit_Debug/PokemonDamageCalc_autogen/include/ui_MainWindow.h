/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *app_label;
    QComboBox *attack_pokemon_selector;
    QComboBox *defend_pokemon_selector;
    QComboBox *move_selector;
    QLabel *attack_pokemon_label;
    QLabel *defend_pokemon_label;
    QLabel *attack_move_label;
    QWidget *attacker_form;
    QFormLayout *formLayout;
    QLabel *hp_attacking_label;
    QLabel *hp_attacker;
    QSlider *hp_slider_attacker;
    QLabel *atk_attacking_label;
    QLabel *atk_attacker;
    QSlider *atk_slider_attacker;
    QLabel *def_attacking_label;
    QLabel *def_attacker;
    QSlider *def_slider_attacker;
    QLabel *sp_atk_attacking_label;
    QLabel *sp_atk_attacker;
    QSlider *sp_atk_slider_attacker;
    QLabel *sp_def_attacking_label;
    QLabel *sp_def_attacker;
    QSlider *sp_def_slider_attacker;
    QLabel *speed_attacking_label;
    QLabel *speed_attacker;
    QSlider *speed_slider_attacker;
    QComboBox *nature_attacker_selector;
    QLabel *attacking_nature_label;
    QLabel *defending_nature_label;
    QComboBox *nature_defender_selector;
    QWidget *defender_form;
    QFormLayout *_2;
    QLabel *hp_defender;
    QSlider *hp_slider_defender;
    QLabel *atk_defending_label;
    QLabel *atk_defender;
    QSlider *atk_slider_defender;
    QLabel *def_defending_label;
    QLabel *def_defender;
    QSlider *def_slider_defender;
    QLabel *sp_atk_defending_label;
    QLabel *sp_atk_defender;
    QSlider *sp_atk_slider_defender;
    QLabel *sp_def_defending_label;
    QLabel *sp_def_defender;
    QSlider *sp_def_slider_defender;
    QLabel *speed_defending_label;
    QLabel *speed_defender;
    QSlider *speed_slider_defender;
    QLabel *hp_defending_label;
    QPushButton *damage_button;
    QTextBrowser *damage_calculation_display;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout1;
    QSpinBox *atk_attacking_stage;
    QSpinBox *def_attacking_stage;
    QSpinBox *sp_atk_attacking_stage;
    QSpinBox *sp_def_attacking_stage;
    QSpinBox *speed_attacking_stage;
    QSpinBox *atk_defending_stage;
    QSpinBox *sp_atk_defending_stage;
    QSpinBox *def_defending_stage;
    QSpinBox *speed_defending_stage;
    QSpinBox *sp_def_defending_stage;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(874, 713);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        app_label = new QLabel(centralwidget);
        app_label->setObjectName("app_label");
        app_label->setGeometry(QRect(240, 0, 311, 31));
        app_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        attack_pokemon_selector = new QComboBox(centralwidget);
        attack_pokemon_selector->setObjectName("attack_pokemon_selector");
        attack_pokemon_selector->setGeometry(QRect(90, 80, 121, 24));
        defend_pokemon_selector = new QComboBox(centralwidget);
        defend_pokemon_selector->setObjectName("defend_pokemon_selector");
        defend_pokemon_selector->setGeometry(QRect(340, 80, 121, 24));
        move_selector = new QComboBox(centralwidget);
        move_selector->setObjectName("move_selector");
        move_selector->setGeometry(QRect(90, 190, 121, 24));
        move_selector->setEditable(true);
        attack_pokemon_label = new QLabel(centralwidget);
        attack_pokemon_label->setObjectName("attack_pokemon_label");
        attack_pokemon_label->setGeometry(QRect(90, 60, 121, 16));
        attack_pokemon_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        defend_pokemon_label = new QLabel(centralwidget);
        defend_pokemon_label->setObjectName("defend_pokemon_label");
        defend_pokemon_label->setGeometry(QRect(340, 60, 121, 16));
        defend_pokemon_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        attack_move_label = new QLabel(centralwidget);
        attack_move_label->setObjectName("attack_move_label");
        attack_move_label->setGeometry(QRect(90, 170, 121, 20));
        attack_move_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        attacker_form = new QWidget(centralwidget);
        attacker_form->setObjectName("attacker_form");
        attacker_form->setGeometry(QRect(60, 230, 201, 301));
        formLayout = new QFormLayout(attacker_form);
        formLayout->setObjectName("formLayout");
        hp_attacking_label = new QLabel(attacker_form);
        hp_attacking_label->setObjectName("hp_attacking_label");
        hp_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, hp_attacking_label);

        hp_attacker = new QLabel(attacker_form);
        hp_attacker->setObjectName("hp_attacker");
        hp_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, hp_attacker);

        hp_slider_attacker = new QSlider(attacker_form);
        hp_slider_attacker->setObjectName("hp_slider_attacker");
        hp_slider_attacker->setMaximum(32);
        hp_slider_attacker->setPageStep(4);
        hp_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        hp_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        hp_slider_attacker->setTickInterval(1);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, hp_slider_attacker);

        atk_attacking_label = new QLabel(attacker_form);
        atk_attacking_label->setObjectName("atk_attacking_label");
        atk_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, atk_attacking_label);

        atk_attacker = new QLabel(attacker_form);
        atk_attacker->setObjectName("atk_attacker");
        atk_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, atk_attacker);

        atk_slider_attacker = new QSlider(attacker_form);
        atk_slider_attacker->setObjectName("atk_slider_attacker");
        atk_slider_attacker->setMaximum(32);
        atk_slider_attacker->setPageStep(4);
        atk_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        atk_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        atk_slider_attacker->setTickInterval(1);

        formLayout->setWidget(5, QFormLayout::ItemRole::FieldRole, atk_slider_attacker);

        def_attacking_label = new QLabel(attacker_form);
        def_attacking_label->setObjectName("def_attacking_label");
        def_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(6, QFormLayout::ItemRole::FieldRole, def_attacking_label);

        def_attacker = new QLabel(attacker_form);
        def_attacker->setObjectName("def_attacker");
        def_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(7, QFormLayout::ItemRole::FieldRole, def_attacker);

        def_slider_attacker = new QSlider(attacker_form);
        def_slider_attacker->setObjectName("def_slider_attacker");
        def_slider_attacker->setMaximum(32);
        def_slider_attacker->setPageStep(4);
        def_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        def_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        def_slider_attacker->setTickInterval(1);

        formLayout->setWidget(8, QFormLayout::ItemRole::FieldRole, def_slider_attacker);

        sp_atk_attacking_label = new QLabel(attacker_form);
        sp_atk_attacking_label->setObjectName("sp_atk_attacking_label");
        sp_atk_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(9, QFormLayout::ItemRole::FieldRole, sp_atk_attacking_label);

        sp_atk_attacker = new QLabel(attacker_form);
        sp_atk_attacker->setObjectName("sp_atk_attacker");
        sp_atk_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(10, QFormLayout::ItemRole::FieldRole, sp_atk_attacker);

        sp_atk_slider_attacker = new QSlider(attacker_form);
        sp_atk_slider_attacker->setObjectName("sp_atk_slider_attacker");
        sp_atk_slider_attacker->setMaximum(32);
        sp_atk_slider_attacker->setPageStep(4);
        sp_atk_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        sp_atk_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        sp_atk_slider_attacker->setTickInterval(1);

        formLayout->setWidget(11, QFormLayout::ItemRole::FieldRole, sp_atk_slider_attacker);

        sp_def_attacking_label = new QLabel(attacker_form);
        sp_def_attacking_label->setObjectName("sp_def_attacking_label");
        sp_def_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(12, QFormLayout::ItemRole::FieldRole, sp_def_attacking_label);

        sp_def_attacker = new QLabel(attacker_form);
        sp_def_attacker->setObjectName("sp_def_attacker");
        sp_def_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(13, QFormLayout::ItemRole::FieldRole, sp_def_attacker);

        sp_def_slider_attacker = new QSlider(attacker_form);
        sp_def_slider_attacker->setObjectName("sp_def_slider_attacker");
        sp_def_slider_attacker->setMaximum(32);
        sp_def_slider_attacker->setPageStep(4);
        sp_def_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        sp_def_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        sp_def_slider_attacker->setTickInterval(1);

        formLayout->setWidget(14, QFormLayout::ItemRole::FieldRole, sp_def_slider_attacker);

        speed_attacking_label = new QLabel(attacker_form);
        speed_attacking_label->setObjectName("speed_attacking_label");
        speed_attacking_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(15, QFormLayout::ItemRole::FieldRole, speed_attacking_label);

        speed_attacker = new QLabel(attacker_form);
        speed_attacker->setObjectName("speed_attacker");
        speed_attacker->setAlignment(Qt::AlignmentFlag::AlignCenter);

        formLayout->setWidget(16, QFormLayout::ItemRole::FieldRole, speed_attacker);

        speed_slider_attacker = new QSlider(attacker_form);
        speed_slider_attacker->setObjectName("speed_slider_attacker");
        speed_slider_attacker->setMaximum(32);
        speed_slider_attacker->setPageStep(4);
        speed_slider_attacker->setOrientation(Qt::Orientation::Horizontal);
        speed_slider_attacker->setTickPosition(QSlider::TickPosition::TicksBothSides);
        speed_slider_attacker->setTickInterval(1);

        formLayout->setWidget(17, QFormLayout::ItemRole::FieldRole, speed_slider_attacker);

        nature_attacker_selector = new QComboBox(centralwidget);
        nature_attacker_selector->setObjectName("nature_attacker_selector");
        nature_attacker_selector->setGeometry(QRect(90, 130, 121, 24));
        nature_attacker_selector->setEditable(true);
        attacking_nature_label = new QLabel(centralwidget);
        attacking_nature_label->setObjectName("attacking_nature_label");
        attacking_nature_label->setGeometry(QRect(120, 110, 49, 16));
        attacking_nature_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        defending_nature_label = new QLabel(centralwidget);
        defending_nature_label->setObjectName("defending_nature_label");
        defending_nature_label->setGeometry(QRect(370, 110, 49, 16));
        defending_nature_label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        nature_defender_selector = new QComboBox(centralwidget);
        nature_defender_selector->setObjectName("nature_defender_selector");
        nature_defender_selector->setGeometry(QRect(340, 130, 121, 24));
        nature_defender_selector->setEditable(true);
        defender_form = new QWidget(centralwidget);
        defender_form->setObjectName("defender_form");
        defender_form->setGeometry(QRect(350, 230, 201, 301));
        _2 = new QFormLayout(defender_form);
        _2->setObjectName("_2");
        hp_defender = new QLabel(defender_form);
        hp_defender->setObjectName("hp_defender");
        hp_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(1, QFormLayout::ItemRole::FieldRole, hp_defender);

        hp_slider_defender = new QSlider(defender_form);
        hp_slider_defender->setObjectName("hp_slider_defender");
        hp_slider_defender->setMaximum(32);
        hp_slider_defender->setPageStep(4);
        hp_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        hp_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        hp_slider_defender->setTickInterval(1);

        _2->setWidget(2, QFormLayout::ItemRole::FieldRole, hp_slider_defender);

        atk_defending_label = new QLabel(defender_form);
        atk_defending_label->setObjectName("atk_defending_label");
        atk_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(3, QFormLayout::ItemRole::FieldRole, atk_defending_label);

        atk_defender = new QLabel(defender_form);
        atk_defender->setObjectName("atk_defender");
        atk_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(4, QFormLayout::ItemRole::FieldRole, atk_defender);

        atk_slider_defender = new QSlider(defender_form);
        atk_slider_defender->setObjectName("atk_slider_defender");
        atk_slider_defender->setMaximum(32);
        atk_slider_defender->setPageStep(4);
        atk_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        atk_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        atk_slider_defender->setTickInterval(1);

        _2->setWidget(5, QFormLayout::ItemRole::FieldRole, atk_slider_defender);

        def_defending_label = new QLabel(defender_form);
        def_defending_label->setObjectName("def_defending_label");
        def_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(6, QFormLayout::ItemRole::FieldRole, def_defending_label);

        def_defender = new QLabel(defender_form);
        def_defender->setObjectName("def_defender");
        def_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(7, QFormLayout::ItemRole::FieldRole, def_defender);

        def_slider_defender = new QSlider(defender_form);
        def_slider_defender->setObjectName("def_slider_defender");
        def_slider_defender->setMaximum(32);
        def_slider_defender->setPageStep(4);
        def_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        def_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        def_slider_defender->setTickInterval(1);

        _2->setWidget(8, QFormLayout::ItemRole::FieldRole, def_slider_defender);

        sp_atk_defending_label = new QLabel(defender_form);
        sp_atk_defending_label->setObjectName("sp_atk_defending_label");
        sp_atk_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(9, QFormLayout::ItemRole::FieldRole, sp_atk_defending_label);

        sp_atk_defender = new QLabel(defender_form);
        sp_atk_defender->setObjectName("sp_atk_defender");
        sp_atk_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(10, QFormLayout::ItemRole::FieldRole, sp_atk_defender);

        sp_atk_slider_defender = new QSlider(defender_form);
        sp_atk_slider_defender->setObjectName("sp_atk_slider_defender");
        sp_atk_slider_defender->setMaximum(32);
        sp_atk_slider_defender->setPageStep(4);
        sp_atk_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        sp_atk_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        sp_atk_slider_defender->setTickInterval(1);

        _2->setWidget(11, QFormLayout::ItemRole::FieldRole, sp_atk_slider_defender);

        sp_def_defending_label = new QLabel(defender_form);
        sp_def_defending_label->setObjectName("sp_def_defending_label");
        sp_def_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(12, QFormLayout::ItemRole::FieldRole, sp_def_defending_label);

        sp_def_defender = new QLabel(defender_form);
        sp_def_defender->setObjectName("sp_def_defender");
        sp_def_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(13, QFormLayout::ItemRole::FieldRole, sp_def_defender);

        sp_def_slider_defender = new QSlider(defender_form);
        sp_def_slider_defender->setObjectName("sp_def_slider_defender");
        sp_def_slider_defender->setMaximum(32);
        sp_def_slider_defender->setPageStep(4);
        sp_def_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        sp_def_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        sp_def_slider_defender->setTickInterval(1);

        _2->setWidget(14, QFormLayout::ItemRole::FieldRole, sp_def_slider_defender);

        speed_defending_label = new QLabel(defender_form);
        speed_defending_label->setObjectName("speed_defending_label");
        speed_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(15, QFormLayout::ItemRole::FieldRole, speed_defending_label);

        speed_defender = new QLabel(defender_form);
        speed_defender->setObjectName("speed_defender");
        speed_defender->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(16, QFormLayout::ItemRole::FieldRole, speed_defender);

        speed_slider_defender = new QSlider(defender_form);
        speed_slider_defender->setObjectName("speed_slider_defender");
        speed_slider_defender->setMaximum(32);
        speed_slider_defender->setPageStep(4);
        speed_slider_defender->setOrientation(Qt::Orientation::Horizontal);
        speed_slider_defender->setTickPosition(QSlider::TickPosition::TicksBothSides);
        speed_slider_defender->setTickInterval(1);

        _2->setWidget(17, QFormLayout::ItemRole::FieldRole, speed_slider_defender);

        hp_defending_label = new QLabel(defender_form);
        hp_defending_label->setObjectName("hp_defending_label");
        hp_defending_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        _2->setWidget(0, QFormLayout::ItemRole::FieldRole, hp_defending_label);

        damage_button = new QPushButton(centralwidget);
        damage_button->setObjectName("damage_button");
        damage_button->setGeometry(QRect(670, 320, 121, 24));
        damage_calculation_display = new QTextBrowser(centralwidget);
        damage_calculation_display->setObjectName("damage_calculation_display");
        damage_calculation_display->setGeometry(QRect(610, 60, 256, 192));
        formLayoutWidget = new QWidget(centralwidget);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(110, 540, 341, 131));
        formLayout1 = new QFormLayout(formLayoutWidget);
        formLayout1->setObjectName("formLayout1");
        formLayout1->setContentsMargins(0, 0, 0, 0);
        atk_attacking_stage = new QSpinBox(centralwidget);
        atk_attacking_stage->setObjectName("atk_attacking_stage");
        atk_attacking_stage->setGeometry(QRect(260, 310, 71, 25));
        atk_attacking_stage->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        atk_attacking_stage->setMinimum(-6);
        atk_attacking_stage->setMaximum(6);
        atk_attacking_stage->setValue(0);
        def_attacking_stage = new QSpinBox(centralwidget);
        def_attacking_stage->setObjectName("def_attacking_stage");
        def_attacking_stage->setGeometry(QRect(260, 360, 71, 25));
        def_attacking_stage->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        def_attacking_stage->setMinimum(-6);
        def_attacking_stage->setMaximum(6);
        def_attacking_stage->setValue(0);
        sp_atk_attacking_stage = new QSpinBox(centralwidget);
        sp_atk_attacking_stage->setObjectName("sp_atk_attacking_stage");
        sp_atk_attacking_stage->setGeometry(QRect(260, 410, 71, 25));
        sp_atk_attacking_stage->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        sp_atk_attacking_stage->setMinimum(-6);
        sp_atk_attacking_stage->setMaximum(6);
        sp_atk_attacking_stage->setValue(0);
        sp_def_attacking_stage = new QSpinBox(centralwidget);
        sp_def_attacking_stage->setObjectName("sp_def_attacking_stage");
        sp_def_attacking_stage->setGeometry(QRect(260, 450, 71, 25));
        sp_def_attacking_stage->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        sp_def_attacking_stage->setMinimum(-6);
        sp_def_attacking_stage->setMaximum(6);
        sp_def_attacking_stage->setValue(0);
        speed_attacking_stage = new QSpinBox(centralwidget);
        speed_attacking_stage->setObjectName("speed_attacking_stage");
        speed_attacking_stage->setGeometry(QRect(260, 500, 71, 25));
        speed_attacking_stage->setAlignment(Qt::AlignmentFlag::AlignLeading|Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);
        speed_attacking_stage->setMinimum(-6);
        speed_attacking_stage->setMaximum(6);
        speed_attacking_stage->setValue(0);
        atk_defending_stage = new QSpinBox(centralwidget);
        atk_defending_stage->setObjectName("atk_defending_stage");
        atk_defending_stage->setGeometry(QRect(550, 310, 71, 25));
        atk_defending_stage->setMinimum(-6);
        atk_defending_stage->setMaximum(6);
        atk_defending_stage->setValue(0);
        sp_atk_defending_stage = new QSpinBox(centralwidget);
        sp_atk_defending_stage->setObjectName("sp_atk_defending_stage");
        sp_atk_defending_stage->setGeometry(QRect(550, 410, 71, 25));
        sp_atk_defending_stage->setMinimum(-6);
        sp_atk_defending_stage->setMaximum(6);
        sp_atk_defending_stage->setValue(0);
        def_defending_stage = new QSpinBox(centralwidget);
        def_defending_stage->setObjectName("def_defending_stage");
        def_defending_stage->setGeometry(QRect(550, 360, 71, 25));
        def_defending_stage->setMinimum(-6);
        def_defending_stage->setMaximum(6);
        def_defending_stage->setValue(0);
        speed_defending_stage = new QSpinBox(centralwidget);
        speed_defending_stage->setObjectName("speed_defending_stage");
        speed_defending_stage->setGeometry(QRect(550, 500, 71, 25));
        speed_defending_stage->setMinimum(-6);
        speed_defending_stage->setMaximum(6);
        speed_defending_stage->setValue(0);
        sp_def_defending_stage = new QSpinBox(centralwidget);
        sp_def_defending_stage->setObjectName("sp_def_defending_stage");
        sp_def_defending_stage->setGeometry(QRect(550, 450, 71, 25));
        sp_def_defending_stage->setMinimum(-6);
        sp_def_defending_stage->setMaximum(6);
        sp_def_defending_stage->setValue(0);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 874, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        app_label->setText(QCoreApplication::translate("MainWindow", "Pokemon Champions Damage Calculator", nullptr));
        attack_pokemon_label->setText(QCoreApplication::translate("MainWindow", "Attacking Pokemon", nullptr));
        defend_pokemon_label->setText(QCoreApplication::translate("MainWindow", "Defending Pokemon", nullptr));
        attack_move_label->setText(QCoreApplication::translate("MainWindow", "Attacking Move", nullptr));
        hp_attacking_label->setText(QCoreApplication::translate("MainWindow", "HP", nullptr));
        hp_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        atk_attacking_label->setText(QCoreApplication::translate("MainWindow", "ATTACK", nullptr));
        atk_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        def_attacking_label->setText(QCoreApplication::translate("MainWindow", "DEFENSE", nullptr));
        def_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        sp_atk_attacking_label->setText(QCoreApplication::translate("MainWindow", "SP ATTACK", nullptr));
        sp_atk_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        sp_def_attacking_label->setText(QCoreApplication::translate("MainWindow", "SP DEFENSE", nullptr));
        sp_def_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        speed_attacking_label->setText(QCoreApplication::translate("MainWindow", "SPEED", nullptr));
        speed_attacker->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        attacking_nature_label->setText(QCoreApplication::translate("MainWindow", "Nature", nullptr));
        defending_nature_label->setText(QCoreApplication::translate("MainWindow", "Nature", nullptr));
        hp_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        atk_defending_label->setText(QCoreApplication::translate("MainWindow", "ATTACK", nullptr));
        atk_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        def_defending_label->setText(QCoreApplication::translate("MainWindow", "DEFENSE", nullptr));
        def_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        sp_atk_defending_label->setText(QCoreApplication::translate("MainWindow", "SP ATTACK", nullptr));
        sp_atk_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        sp_def_defending_label->setText(QCoreApplication::translate("MainWindow", "SP DEFENSE", nullptr));
        sp_def_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        speed_defending_label->setText(QCoreApplication::translate("MainWindow", "SPEED", nullptr));
        speed_defender->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        hp_defending_label->setText(QCoreApplication::translate("MainWindow", "HP", nullptr));
        damage_button->setText(QCoreApplication::translate("MainWindow", "Calculate Damage", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
