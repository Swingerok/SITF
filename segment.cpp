#include "segment.h"

Segment::Segment(const QPixmap &image, Scene *scene, Wise *wise, const int &id) :
    Enemy{7, scene, 3, image, wise},
    id(id)
{

    setTransformOriginPoint(Object::boundingRect().center());

    lookTimer = new QTimer(this);
    shotTimer = new QTimer(this);

    connect(lookTimer, &QTimer::timeout, this, &Segment::lookAtWise);
    connect(shotTimer, &QTimer::timeout, this, &Segment::shot);

    lookTimer->start(10);
    shotTimer->start(1700);



}

Segment::~Segment()
{
    lookTimer->stop();
    shotTimer->stop();
    disconnect(lookTimer, &QTimer::timeout, this, &Segment::lookAtWise);
    disconnect(shotTimer, &QTimer::timeout, this, &Segment::shot);
    delete lookTimer;
    delete shotTimer;
    emit destroyed(id);
}


void Segment::lookAtWise()
{
    QLineF lineToTarget(QPoint(0, 0), mapFromScene(target->pos().x() + 60, target->pos().y() + 120));

    qreal angleToTarget = -lineToTarget.angle();

    setRotation(rotation() + angleToTarget);
}

void Segment::shot()
{
    Bullet *bullet = new Bullet(_scene, mapToScene(boundingRect().center()), rotation(), target,
                                BulletParams{.image = QPixmap(":/stuff/raspberry.png"), .damage = 1, .speed = 3});

    _scene->addItem(bullet);
}
