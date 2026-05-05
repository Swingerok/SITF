#include "bullet.h"


Bullet::Bullet(Scene *scene, const QPointF &startPos, qreal angle, QList<Unit*> *targetsList, const BulletParams &p) :
    TempItem{4, p.image, scene, 10000},
    damage(p.damage), speed(p.speed)
{
    if (targetsList) {
        _targetsList.reserve(targetsList->size());
        for (Unit* u : *targetsList) {
            _targetsList.push_back(QPointer<Unit>(u));
        }
    }
    setup(startPos, angle);
}

Bullet::Bullet(Scene *scene, const QPointF &startPos, qreal angle, Unit *target, const BulletParams &p) :
    TempItem{4, p.image, scene, 10000},
    damage(p.damage), speed(p.speed)
{
    if (target) {
        _targetsList.push_back(QPointer<Unit>(target)); // одиночная цель
    }
    setup(startPos, angle);
}


void Bullet::setup(const QPointF &startPos, const qreal &angle)
{
    setPos(startPos);
    setRotation(angle);

    timer = new QTimer(this);

    connect(timer, &QTimer::timeout, this, &Bullet::slotTimer);

    timer->start(10);
}


Bullet::~Bullet()
{
    delete timer;
}

void Bullet::slotTimer()
{
    setPos(mapToParent(speed, 0));

    for (const auto unit : _targetsList) {

        if (!unit) {
            continue;
        }

        if (collidesWithItem(unit)) {
            unit->receive_damage(damage);

            deleteLater();
            return;
        }
    }

}
