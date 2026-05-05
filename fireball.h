#ifndef FIREBALL_H
#define FIREBALL_H

#include "object.h"
#include "hand.h"
#include "enemy.h"
#include <QGraphicsScene>

class FireBall : public TempItem
{
    Q_OBJECT
public:
    FireBall(Scene *scene, Hand *hand);
    ~FireBall();


signals:
   void signalCheckItem(FireBall *fireball, QGraphicsItem *item);


private slots:
    void slotTimer();

private:
    QTimer *timer;
    bool _direction;
};

#endif // FIREBALL_H
