#ifndef LEVEL_H
#define LEVEL_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <iostream>
#include <QTimer>
#include <QKeyEvent>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QPainter>
#include <QDesktopWidget>
#include "wise.h"
#include "map.h"
#include "scene.h"
#include "fireball.h"
#include "bullet.h"
#include "diflector.h"
#include "commonenemy.h"
#include "weakenemy.h"
#include "strongenemy.h"

namespace Ui {
class Level;
}

class Level : public QMainWindow
{
    Q_OBJECT

public:
    explicit Level(QWidget *parent = nullptr);
    ~Level();

    bool victory();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void moveBack(QKeyEvent *event);
    void cameraHandle(const int& left, const int& right);
    void setBorders(const int& left, const int& right);
    void paintStuff(QPainter& painter);
    void handleDiflect();
    void handleAttack();
    void addWeakEnemy(const QPoint& pos);
    void addStrongEnemy(const QPoint& pos);
    void finishGame();


public slots:
    void damageWise(const int &val);
    void addBullet(Bullet *bullet);
    void removeBullet(QGraphicsItem *item);

protected slots:
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *e) override;
    void slotDamageEnemy(FireBall *fireball, QGraphicsItem *target);
    void distanceToEnemySender();
    void victoryCheckSlot();

signals:
    void enableDiflect();
    void closed(Level *level);
    void destroy();

protected:
    Ui::Level *ui;
    QTimer *timer;
    QTimer *victoryTimer;
    Scene *scene;
    Wise *wise;
    Hand *hand;
    Map back;
    QPoint start;
    QList<QGraphicsItem *> enemies;
    QRect display;
    bool _victory;
};

#endif // LEVEL_H
