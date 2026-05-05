#include "fireball.h"

FireBall::FireBall(Scene *scene, Hand *hand) :
    TempItem{2, QPixmap(":/stuff/kal.png"), scene, 1500},
    _direction(hand->direction())
{
    if (_direction) {
        setRotation(hand->rotation());
    } else {
        setRotation(-1 * hand->rotation());
    }
    setPos(hand->fingers());

    timer = new QTimer();

    connect(timer, &QTimer::timeout, this, &FireBall::slotTimer);

    timer->start(20);
}

FireBall::~FireBall()
{
    delete timer;
}

void FireBall::slotTimer()
{
    if (_direction) {
        setPos(mapToParent(5, 0));
    } else {
        setPos(mapToParent(-5, 0));
    }

    QList<QGraphicsItem *> enemies = _scene->items(QPolygonF() << mapToScene(0, 0) << mapToScene(-20, -20) << mapToScene(20, -20));

    foreach (QGraphicsItem *item, enemies) {
        if (item == this) {
            continue;
        }
        emit signalCheckItem(this, item);
        return;
    }
}
