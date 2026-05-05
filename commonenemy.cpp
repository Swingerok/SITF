#include "commonenemy.h"

CommonEnemy::CommonEnemy(const int& id, Scene *scene, Wise *wise, const QPixmap& pixmap, const int& hp, const int& detectRange, const int& speed, const int& ar) :
    Enemy{id, scene, hp, pixmap, wise},
    _detectRange(detectRange), speed(speed), ar(ar), isAfk(1), walkPos(0)
{
    setup();
}


void CommonEnemy::setup()
{
    walkTimer = new QTimer();
    attackTimer = new QTimer();

    connect(walkTimer, &QTimer::timeout, this, &CommonEnemy::walk);
    connect(attackTimer, &QTimer::timeout, this, &CommonEnemy::attack);

    walkTimer->start(10);
}

void CommonEnemy::detect(const bool &detected)
{
    isAfk = !detected;
}

void CommonEnemy::walk()
{
    if (isAfk) {
        attackTimer->stop();
        if (walkPos == 250 || walkPos == -250) {
            speed *= -1; //ходит взад/вперед, пока не увидит цель
            setTransformOriginPoint(boundingRect().center());
            setRotation(180);
        }
        walkPos += speed;
        moveBy(speed, 0);
    } else {
        if (!attackTimer->isActive()) {
            attackTimer->start(ar); //атакует в интервале, заданном в "attack rate"
        }
    }
}

void CommonEnemy::attack()
{
    if (target == nullptr) {
        return;
    }
    QLineF lineToTarget(QPoint(0, 0), mapFromScene(target->pos().x(), target->pos().y() + 100));

    qreal angleToTarget = -lineToTarget.angle(); //угол поворота к цели

    Bullet *bullet = new Bullet(_scene, mapToScene(boundingRect().center()), angleToTarget, target,
                                BulletParams{ .damage = 1});

    _scene->addItem(bullet);
}

const int &CommonEnemy::detectRange()
{
    return _detectRange;
}
