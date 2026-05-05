#include "wise.h"
#include <iostream>
#include <QDebug>

Wise::Wise(Scene *scene, const QPoint& start)
    : Unit{0, scene, 4, QPixmap(":/stuff/wise.png")}, Camera(),
      _direction(1), _attacked(false), _diflected(false)
{
    QPixmap px(":/stuff/wise.png");
    setPos(start);

    attackedTimer = new QTimer(this);
    diflectedTimer = new QTimer(this);

    connect(attackedTimer, &QTimer::timeout, this, &Wise::enableAttack);
    connect(diflectedTimer, &QTimer::timeout, this, &Wise::enableDiflect);
}

Wise::~Wise()
{
    delete _hand;
    delete attackedTimer;
    delete diflectedTimer;
}

const bool &Wise::direction()
{
    return _direction;
}

void Wise::rotate(const bool& direction)
{
    setRotation(-rotation());
}

void Wise::move(QKeyEvent *event)
{
    bool direction;
    prepareGeometryChange();

    switch (event->key()) {
        case Qt::Key_A: {
            direction = 0;
            rotate(direction);
            move(-10);
            break;
        }
        case Qt::Key_D: {
            direction = 1;
            rotate(direction);
            move(10);
            break;
        }
    }

}

void Wise::move(const int &pix)
{
  if ((pix < 0 && left) || (pix >= 0 && right)) {
      setPos(mapToParent(pix, 0));
      _hand->moveBy(pix, 0);
  }
}

void Wise::moveBy(qreal dx, qreal dy)
{
    QGraphicsItem::moveBy(dx, dy);
    _hand->moveBy(dx, dy);
}

void Wise::enableAttack()
{
    if (_attacked) {
        _attacked = false;
        attackedTimer->stop();
    }
}

void Wise::enableDiflect()
{
    if (_diflected) {
        _diflected = false;
        diflectedTimer->stop();
    }
}

const bool &Wise::diflected() const
{
    return _diflected;
}

void Wise::diflect()
{
    _diflected = true;
    diflectedTimer->start(1850);
}

void Wise::receive_damage(const int &value)
{
    emit damaged(value);
    Unit::receive_damage(value);
}

const bool &Wise::attacked() const
{
    return _attacked;
}

void Wise::attack()
{
    _attacked = true;
    attackedTimer->start(1000);
}

void Wise::setHand(Hand *newHand)
{
    _hand = newHand;
}

const Hand *Wise::hand()
{
    return _hand;
}
