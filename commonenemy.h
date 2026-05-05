#ifndef COMMONENEMY_H
#define COMMONENEMY_H

#include "enemy.h"
#include "bullet.h"

class CommonEnemy : public Enemy
{
    Q_OBJECT
public:
    CommonEnemy(const int& id, Scene *scene, Wise *wise, const QPixmap& pixmap, const int& hp, const int& detectRange, const int& speed, const int& ar);

public:
    void detect(const bool& detected); //метод для обнаружения противника

private slots:
    void walk(); //противник не обнаружен
    void attack(); //противник обнаружен

public:
    const int& detectRange();

private:
    void setup();

signals:
    void giveBullet(Bullet *bullet);

private:
    QTimer *walkTimer;
    QTimer *attackTimer;
    int _detectRange;
    int walkPos;
    int speed;
    int ar; //attack rate
    bool isAfk;
};

#endif // COMMONENEMY_H
