#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "level.h"
#include "training.h"
#include "bosslevel.h"
#include "practice.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void level_end(Level *level);

private slots:
    void on_level1button_clicked();

    void on_level2button_clicked();

    void on_exitButton_clicked();

    void on_level3button_clicked();

private:
    Ui::MainWindow *ui;
    Training *training; //тренировочный уровень
    Practice *practice; //практический уровень
    BossLevel *boss;    //босс-уровень

};
#endif // MAINWINDOW_H
