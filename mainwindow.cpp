#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <chrono>
#include <thread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->centralwidget->setFixedSize(1920, 1080);
    QPixmap back(":stuff/menu.png");
    if (!back) {
        qDebug("back not swag");
    } else {
        qDebug("back is swag");
    }
    QPalette palette;
    palette.setBrush(backgroundRole(), QBrush(back));
    setPalette(palette);
    setAutoFillBackground(true);
    ui->level1button->setStyleSheet("background-color: red; color: black; font-size: 25px");
    ui->level2button->setStyleSheet("background-color: red; color: black; font-size: 25px");
    ui->level3button->setStyleSheet("background-color: red; color: black; font-size: 25px");
    ui->exitButton->setStyleSheet("background-color: red; color: black; font-size: 25px");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::level_end(Level *level)
{
    QFont font = ui->resultText->font();
    font.setPointSize(36);
    ui->resultText->setFont(font);
    if (level->victory()) {
        ui->resultText->setStyleSheet("QLabel { color : green; }");
        ui->resultText->setText("Вы победили");
    } else {
        ui->resultText->setStyleSheet("QLabel { color : red; }");
        ui->resultText->setText("Вы проиграли");
    }
    QTimer::singleShot(1000, level, &QWidget::close);
    QTimer::singleShot(1000, this,  &MainWindow::showFullScreen);
}

void MainWindow::on_level1button_clicked()
{
    training = new Training(this);
    connect(training, &Level::closed, this, &MainWindow::level_end);
    training->showFullScreen();
    hide();
}

void MainWindow::on_level2button_clicked()
{
    practice = new Practice(this);
    connect(practice, &Level::closed, this, &MainWindow::level_end);
    practice->showFullScreen();
    hide();
}


void MainWindow::on_exitButton_clicked()
{
    close();
}


void MainWindow::on_level3button_clicked()
{
    boss = new BossLevel(this);
    connect(boss, &Level::closed, this, &MainWindow::level_end);
    boss->showFullScreen();
    hide();
}

