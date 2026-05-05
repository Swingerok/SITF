#ifndef BULLET_H
#define BULLET_H

#include "object.h"
#include "bulletparams.h"
#include "wise.h"
#include <QGraphicsScene>
#include <QPointer>

class Bullet : public TempItem
{
    Q_OBJECT
public:
    Bullet(Scene* scene, const QPointF& startPos, qreal angle, QList<Unit*>* targetsList,
           const BulletParams& p = {});
    Bullet(Scene* scene, const QPointF& startPos, qreal angle,
           Unit* target,
           const BulletParams& p = {});
    ~Bullet();

private:
    void setup(const QPointF& startPos, const qreal& angle);

private slots:
    void slotTimer();

signals:
    void damageWise();

private:
    QTimer *timer;
    QList<QPointer<Unit>> _targetsList;
    int damage;
    int speed;
};

#endif // BULLET_H
